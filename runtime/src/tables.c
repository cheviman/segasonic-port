/**
 *    Name:        tables.c
 *    Description: the loader of the program's tables into the C's pointers (game/assets.h)
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A table is read where it lies in the program's image. A table of links becomes an array of pointers, as
 *    long as the rest of the piece of the assets pack that holds it (pack_layout.c): a link that leads into the
 *    program's data points there, one into the work RAM at it, any other value is none.
 */
#include "game/support.h"
#include "game/extract.h"
#include "game/data_order.h"

#include <stdio.h>
#include <stdlib.h>

#ifndef SONIC_DATA_ORDER
#define SONIC_DATA_ORDER 0
#endif

#if SONIC_ASSET_TABLES

#if SONIC_ASSET_LINK_TABLES
/* the bytes from 'address' to the end of the piece of the program's data that holds it */
static uint32_t piece_rest(uint32_t address)
{
	for (uint32_t index = 0; index < pack_piece_count; index++)
	{
		const pack_piece *piece = &pack_pieces[index];

		if (piece->region == 0 && address >= piece->offset && address - piece->offset < piece->size)
			return piece->size - (address - piece->offset);
	}
	fprintf(stderr, "No piece of the assets holds the table at %06X\n", (unsigned)address);
	exit(3);
}

static const void *link_array(const uint8_t *table, uint32_t address)
{
	const uint32_t count = piece_rest(address) / 4;
	const void **links = (const void **)calloc(count ? count : 1, sizeof(*links));

	if (!links)
	{
		fprintf(stderr, "No memory for the table at %06X\n", (unsigned)address);
		exit(3);
	}
	for (uint32_t number = 0; number < count; number++)
	{
		uint32_t value;    /* (the image's values are in the host's order) */

		memcpy(&value, table + 4 * number, sizeof value);
		links[number] = place_if_any(value);
	}
	return links;
}
#endif

void game_tables_attach(void)
{
	static int attached;

	if (attached)
		return;
	attached = 1;
#if SONIC_DATA_ORDER
	game_data_to_host();
#elif S32_HOST_BIG_ENDIAN
#error "a big-endian host needs the program's data in its order: SONIC_DATA_ORDER (CMake sets it)"
#endif
	for (size_t index = 0; index < game_table_count; index++)
		*game_tables[index].data = rom(game_tables[index].address);
#if SONIC_ASSET_LINK_TABLES
	for (size_t index = 0; index < game_link_table_count; index++)
		for (size_t table = 0; table < game_table_count; table++)
			if (game_tables[table].data == game_link_tables[index])
				*game_link_tables[index] = link_array(rom(game_tables[table].address), game_tables[table].address);
#endif
}

#endif
