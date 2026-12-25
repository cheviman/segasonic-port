/**
 *    Name:        game_data.c
 *    Description: loads the game's assets pack (game/data.h)
 *    Version:     0.1.0
 *    Created:     20-10-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The pack's format is tools/make_pack.py's: "SSAP", u16 version, u16 0, u32 bytes of the program's data, u32
 *    entries, u32 names, u32 links, u32 functions; each entry a u8 kind (0 bytes, 1 fill), u8 region, u16 name
 *    length, u32 place, u32 size, the name, then the bytes or the fill byte; each name and each function a u32
 *    place, u16 length and the name; each link a u32 place and the u32 place it leads to; all little endian.
 */
#include "game/data.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PACK_VERSION   3u
#define KIND_BYTES     0u
#define KIND_FILL      1u
#define REGIONS        5u
#define PROGRAM_MOST   0x4000000u    /* (more is a damaged pack) */
#define NAMES_MOST     0x10000u

uint8_t *game_program;
uint32_t game_program_size;
uint8_t *game_tiles;
uint8_t *game_sprites;
uint8_t *game_sound;
uint8_t *game_synth;

/* (the program's data first: set when the pack says how large it is) */
static uint8_t *regions[REGIONS];
static uint32_t region_sizes[REGIONS] = { 0, GAME_TILES_SIZE, GAME_SPRITES_SIZE, GAME_SOUND_SIZE, GAME_SYNTH_SIZE };

/* the tables' names, the links and the places that hold a function, as the pack has them */
typedef struct
{
	game_data_name *rows;
	uint32_t count;
} name_list;

static name_list tables, functions;
static game_data_link *links;
static uint32_t link_count;

int game_data_regions(void)
{
	uint8_t **const names[REGIONS] = { NULL, &game_tiles, &game_sprites, &game_sound, &game_synth };

	for (size_t region = 1; region < REGIONS; region++)
	{
		if (!regions[region] && !(regions[region] = (uint8_t *)calloc(region_sizes[region], 1)))
			return 0;    /* (the ones taken stay for the next try) */
		*names[region] = regions[region];
	}
	return 1;
}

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

	if (!game_sound)
		return;    /* (no regions taken yet: nothing to mirror) */
	for (uint32_t copy = 1; copy < 4u; copy++)
		memcpy(game_sound + copy * size, game_sound, size);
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
			|| fseek(input, (long)little16(head + 2), SEEK_CUR) != 0)
			return 0;
		if (kind == KIND_FILL)
		{
			if ((fill = fgetc(input)) == EOF)
				return 0;
			memset(regions[region] + offset, fill, size);
		}
		else if (kind != KIND_BYTES || fread(regions[region] + offset, 1, size, input) != size)
			return 0;
	}
	return 1;
}

static void forget(void)
{
	name_list *const lists[] = { &tables, &functions };

	for (size_t list = 0; list < 2; list++)
	{
		for (uint32_t row = 0; row < lists[list]->count; row++)
			free((void *)lists[list]->rows[row].name);
		free(lists[list]->rows);
		*lists[list] = (name_list){ NULL, 0 };
	}
	free(links);
	links = NULL;
	link_count = 0;
	free(game_program);
	game_program = regions[0] = NULL;
	game_program_size = region_sizes[0] = 0;
}

static int read_names(FILE *input, name_list *list, uint32_t count)
{
	uint8_t head[6];

	if (count > NAMES_MOST || !(list->rows = (game_data_name *)calloc(count + 1u, sizeof *list->rows)))
		return 0;
	for (; list->count < count; list->count++)
	{
		game_data_name *row = &list->rows[list->count];
		uint32_t length;
		char *name;

		if (fread(head, 1, sizeof head, input) != sizeof head)
			return 0;
		row->place = little32(head);
		length = little16(head + 4);
		if (row->place >= game_program_size || !(name = (char *)calloc(length + 1u, 1)))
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

	if (count > NAMES_MOST || !(links = (game_data_link *)calloc(count + 1u, sizeof *links)))
		return 0;
	for (; link_count < count; link_count++)
	{
		if (fread(pair, 1, sizeof pair, input) != sizeof pair)
			return 0;
		links[link_count].place = little32(pair);
		links[link_count].target = little32(pair + 4);
		if (links[link_count].place > game_program_size - 4u || links[link_count].target >= game_program_size)
			return 0;
	}
	return 1;
}

const void *game_data_named(const char *name)
{
	for (uint32_t row = 0; row < tables.count; row++)
		if (strcmp(tables.rows[row].name, name) == 0)
			return game_program + tables.rows[row].place;
	return NULL;
}

const game_data_link *game_data_links(uint32_t *count)
{
	*count = link_count;
	return links;
}

const game_data_name *game_data_functions(uint32_t *count)
{
	*count = functions.count;
	return functions.rows;
}

game_data_result game_data_read(FILE *input)
{
	uint8_t head[28];
	int read;
	size_t region;

	forget();
	if (!game_data_regions())
		return GAME_DATA_DAMAGED;    /* (no memory for them: as good as a pack that cannot be read) */
	for (region = 1; region < REGIONS; region++)
		memset(regions[region], 0, region_sizes[region]);
	read = fread(head, 1, sizeof(head), input) == sizeof(head) && memcmp(head, "SSAP", 4) == 0
		&& little16(head + 4) == PACK_VERSION && little32(head + 8) >= 4u && little32(head + 8) <= PROGRAM_MOST;
	if (read)
	{
		game_program_size = region_sizes[0] = little32(head + 8);
		game_program = regions[0] = (uint8_t *)calloc(game_program_size, 1);
		read = game_program && read_entries(input, little32(head + 12)) && read_names(input, &tables, little32(head + 16))
			&& read_links(input, little32(head + 20)) && read_names(input, &functions, little32(head + 24));
	}
	if (!read)
	{
		forget();
		return GAME_DATA_DAMAGED;
	}
	game_data_mirror();
	return GAME_DATA_LOADED;
}

game_data_result game_data_load(const char *path)
{
	FILE *input = fopen(path, "rb");
	game_data_result result;

	if (!input)
		return GAME_DATA_MISSING;
	result = game_data_read(input);
	fclose(input);
	return result;
}
