/**
 *    Name:        game_data.c
 *    Description: loads the game's assets pack (game/data.h)
 *    Version:     0.1.0
 *    Created:     20-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The pack's format is tools/make_pack.py's: "SSAP", u16 version, u16 0, u32 bytes of the program's data, u32
 *    entries, u32 names, u32 links, u32 functions; each entry a u8 kind (0 bytes, 1 fill, 2 bytes that go on from the piece before), u8 region, u16 name
 *    length, u32 place, u32 size, the name, then the bytes or the fill byte; each name and each function a u32
 *    place, u16 length and the name; each link a u32 place and the u32 place it leads to; all little endian.
 */
#include "game/data.h"
#include "data_image.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PACK_VERSION   4u
#define KIND_BYTES     0u
#define KIND_FILL      1u
#define KIND_MORE      2u    /* bytes that go on from the piece before */
#define REGIONS        5u
#define PROGRAM_MOST   0x4000000u    /* (more is a damaged pack) */
#define NAMES_MOST     0x10000u
#define SOUND_REGION   3u
#define SOUND_PIECES_MOST 0x1000u

uint8_t *data_image;
uint32_t data_image_size;
uint8_t game_tiles[GAME_TILES_SIZE];
uint8_t game_sprites[GAME_SPRITES_SIZE];
uint8_t game_sound[GAME_SOUND_SIZE];
uint8_t game_synth[GAME_SYNTH_SIZE];

/* (the program's data first: set when the pack says how large it is) */
static uint8_t *regions[REGIONS] = { NULL, game_tiles, game_sprites, game_sound, game_synth };
static uint32_t region_sizes[REGIONS] = { 0, GAME_TILES_SIZE, GAME_SPRITES_SIZE, GAME_SOUND_SIZE, GAME_SYNTH_SIZE };

/* the tables' names, the links and the places that hold a function, as the pack has them */
typedef struct
{
	data_name *rows;
	uint32_t count;
} name_list;

static name_list tables, functions, sounds;    /* (sounds: the pieces of the sound's data) */
static uint32_t *pieces;    /* where each piece starts, in order */
static uint32_t piece_count;
static data_link *links;
static uint32_t link_count;

static uint32_t little16(const uint8_t *bytes)
{
	return (uint32_t)bytes[0] | (uint32_t)bytes[1] << 8;
}

static uint32_t little32(const uint8_t *bytes)
{
	return little16(bytes) | little16(bytes + 2) << 16;
}

void game_data_mirror(void)
{
	const uint32_t size = 0x40000u;

	for (uint32_t copy = 1; copy < 4u; copy++)
		memcpy(game_sound + copy * size, game_sound, size);
}

/* The name of a piece that follows, kept for the sound's */
static int read_piece_name(FILE *input, uint32_t length, uint32_t region, uint32_t offset)
{
	data_name *row;
	char *name;

	if (region != SOUND_REGION)
		return fseek(input, (long)length, SEEK_CUR) == 0;
	if (sounds.count == SOUND_PIECES_MOST || (!sounds.rows && !(sounds.rows = (data_name *)calloc(SOUND_PIECES_MOST, sizeof *sounds.rows)))
		|| !(name = (char *)calloc(length + 1u, 1)))
		return 0;
	row = &sounds.rows[sounds.count++];
	row->name = name;
	row->place = offset;
	return fread(name, 1, length, input) == length;
}

const uint8_t *game_sound_named(const char *name)
{
	for (uint32_t row = 0; row < sounds.count; row++)
		if (strcmp(sounds.rows[row].name, name) == 0)
			return &game_sound[sounds.rows[row].place];
	return game_sound;
}

/* The entries of the pack at 'input', each where it goes; false when the pack is cut short or one is out
   of its region */
static int read_entries(FILE *input, uint32_t entries)
{
	uint8_t head[12];
	uint32_t entry;

	for (entry = 0; entry < entries; entry++)
	{
		uint32_t kind, region, offset, size;
		int fill;

		if (fread(head, 1, sizeof(head), input) != sizeof(head))
			return 0;
		kind = head[0];
		region = head[1];
		offset = little32(head + 4);
		size = little32(head + 8);
		if (region >= REGIONS || offset > region_sizes[region] || size > region_sizes[region] - offset
			|| !read_piece_name(input, little16(head + 2), region, offset))
			return 0;
		if (region == 0u && kind != KIND_MORE)
			pieces[piece_count++] = offset;
		if (kind == KIND_FILL)
		{
			if ((fill = fgetc(input)) == EOF)
				return 0;
			memset(regions[region] + offset, fill, size);
		}
		else if ((kind != KIND_BYTES && kind != KIND_MORE) || fread(regions[region] + offset, 1, size, input) != size)
			return 0;
	}
	return 1;
}

void data_image_release(void)
{
	free(links);
	links = NULL;
	link_count = 0;
	free(pieces);
	pieces = NULL;
	piece_count = 0;
	free(data_image);
	data_image = regions[0] = NULL;
	data_image_size = region_sizes[0] = 0;
}

static void forget(void)
{
	name_list *const lists[] = { &tables, &functions, &sounds };

	for (size_t list = 0; list < 3; list++)
	{
		for (uint32_t row = 0; row < lists[list]->count; row++)
			free((void *)lists[list]->rows[row].name);
		free(lists[list]->rows);
		*lists[list] = (name_list){ NULL, 0 };
	}
	data_image_release();
}

static int read_names(FILE *input, name_list *list, uint32_t count)
{
	uint8_t head[6];

	if (count > NAMES_MOST || !(list->rows = (data_name *)calloc(count + 1u, sizeof *list->rows)))
		return 0;
	for (; list->count < count; list->count++)
	{
		data_name *row = &list->rows[list->count];
		uint32_t length;
		char *name;

		if (fread(head, 1, sizeof head, input) != sizeof head)
			return 0;
		row->place = little32(head);
		length = little16(head + 4);
		if (row->place >= data_image_size || !(name = (char *)calloc(length + 1u, 1)))
			return 0;
		row->name = name;
		if (fread(name, 1, length, input) != length)
		{
			list->count++;
			return 0;
		}
	}
	return 1;
}

static int read_links(FILE *input, uint32_t count)
{
	uint8_t pair[8];

	if (count > NAMES_MOST || !(links = (data_link *)calloc(count + 1u, sizeof *links)))
		return 0;
	for (; link_count < count; link_count++)
	{
		if (fread(pair, 1, sizeof pair, input) != sizeof pair)
			return 0;
		links[link_count].place = little32(pair);
		links[link_count].target = little32(pair + 4);
		if (links[link_count].place > data_image_size - 4u || links[link_count].target >= data_image_size)
			return 0;
	}
	return 1;
}

uint32_t data_image_named(const char *name)
{
	for (uint32_t row = 0; row < tables.count; row++)
		if (strcmp(tables.rows[row].name, name) == 0)
			return tables.rows[row].place;
	return DATA_NO_PLACE;
}

uint32_t data_image_room(uint32_t place)
{
	uint32_t next = data_image_size;

	for (uint32_t row = 0; row < tables.count; row++)
		if (tables.rows[row].place > place && tables.rows[row].place < next)
			next = tables.rows[row].place;
	return next - place;
}

uint32_t data_image_piece(uint32_t place, uint32_t *bytes)
{
	uint32_t start = 0, end = data_image_size;

	for (uint32_t piece = 0; piece < piece_count; piece++)
	{
		if (pieces[piece] <= place && pieces[piece] > start)
			start = pieces[piece];
		if (pieces[piece] > place && pieces[piece] < end)
			end = pieces[piece];
	}
	*bytes = end - start;
	return start;
}

const data_link *data_image_links(uint32_t *count)
{
	*count = link_count;
	return links;
}

const data_name *data_image_functions(uint32_t *count)
{
	*count = functions.count;
	return functions.rows;
}

game_data_result game_data_load(const char *path)
{
	FILE *input = fopen(path, "rb");
	uint8_t head[28];
	int read;
	size_t region;

	if (!input)
		return GAME_DATA_MISSING;
	forget();
	for (region = 1; region < REGIONS; region++)
		memset(regions[region], 0, region_sizes[region]);
	read = fread(head, 1, sizeof(head), input) == sizeof(head) && memcmp(head, "SSAP", 4) == 0
		&& little16(head + 4) == PACK_VERSION && little32(head + 8) >= 4u && little32(head + 8) <= PROGRAM_MOST;
	if (read)
	{
		data_image_size = region_sizes[0] = little32(head + 8);
		data_image = regions[0] = (uint8_t *)calloc(data_image_size, 1);
		pieces = (uint32_t *)calloc(little32(head + 12) + 1u, sizeof *pieces);
		read = data_image && pieces && read_entries(input, little32(head + 12)) && read_names(input, &tables, little32(head + 16))
			&& read_links(input, little32(head + 20)) && read_names(input, &functions, little32(head + 24));
	}
	fclose(input);
	if (!read)
	{
		forget();
		return GAME_DATA_DAMAGED;
	}
	game_data_mirror();
	return GAME_DATA_LOADED;
}
