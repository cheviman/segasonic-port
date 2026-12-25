/**
 *    Name:        extract.c
 *    Description: the first run: the player's ROM set into the game's assets pack (game/extract.h)
 *    Version:     0.1.0
 *    Created:     20-10-2026
 *    Modified:    20-10-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The pack is the one tools/make_pack.py writes from the assets (its format there): pack_layout.c's
 *    pieces, in its order, each with the bytes the board's memory has there or its fill byte. None of them
 *    holds the original code.
 */
#include "game/extract.h"

#include "game/data.h"

#include <stdio.h>
#include <string.h>

#define PACK_VERSION   3u

static const uint8_t *region_of(uint32_t region)
{
	const uint8_t *const regions[] = { game_rom_program, game_tiles, game_sprites, game_sound, game_synth };

	return regions[region];
}

static int put16(FILE *output, uint32_t value)
{
	const uint8_t bytes[2] = { (uint8_t)value, (uint8_t)(value >> 8) };

	return fwrite(bytes, 1, 2, output) == 2;
}

static int put32(FILE *output, uint32_t value)
{
	return put16(output, value & 0xFFFFu) && put16(output, value >> 16);
}

static int put_names(FILE *output, const pack_name *names, uint32_t count)
{
	int written = 1;

	for (uint32_t index = 0; index < count && written; index++)
	{
		const uint32_t length = (uint32_t)strlen(names[index].name);

		written = put32(output, names[index].place) && put16(output, length)
			&& fwrite(names[index].name, 1, length, output) == length;
	}
	return written;
}

const char *game_data_extract(const char *source, const char *pack)
{
	const char *problem = game_rom_set_load(source);
	FILE *output;
	uint32_t index;
	int written;

	if (problem)
		return problem;
	if (!synth_render(game_sound))
		return "the synthesizer's samples cannot be rendered";
	if (!(output = fopen(pack, "wb")))
		return "the assets pack cannot be written";
	written = fwrite("SSAP", 1, 4, output) == 4 && put16(output, PACK_VERSION) && put16(output, 0u)
		&& put32(output, pack_program_size) && put32(output, pack_piece_count) && put32(output, pack_name_count)
		&& put32(output, pack_link_count) && put32(output, pack_function_count);
	for (index = 0; index < pack_piece_count && written; index++)
	{
		const pack_piece *piece = &pack_pieces[index];
		const uint32_t name = (uint32_t)strlen(piece->name);

		written = fputc(piece->kind, output) != EOF && fputc(piece->region, output) != EOF && put16(output, name)
			&& put32(output, piece->offset) && put32(output, piece->size)
			&& fwrite(piece->name, 1, name, output) == name
			&& (piece->kind == 1 ? fputc(piece->fill, output) != EOF
				: fwrite(region_of(piece->region) + piece->source, 1, piece->size, output) == piece->size);
	}
	written = written && put_names(output, pack_names, pack_name_count);
	for (index = 0; index < pack_link_count && written; index++)
		written = put32(output, pack_links[index].place) && put32(output, pack_links[index].target);
	written = written && put_names(output, pack_functions, pack_function_count);
	if (fclose(output) != 0 || !written)
	{
		remove(pack);
		return "the assets pack cannot be written";
	}
	return NULL;
}
