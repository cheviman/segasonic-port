/**
 *    Name:        tables.c
 *    Description: the loader of the program's tables into the C's pointers (game/assets.h)
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A table is read where the pack's piece lies in memory. The 32-bit values of the data that lead to another place of
 *    it become that place's link (GAME_DATA_LINK, followed by data_link), and the ones that hold a function its number.
 */
#include "game/assets.h"
#include "game/data.h"
#include "game/data_order.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef SONIC_DATA_ORDER
#define SONIC_DATA_ORDER 0
#endif

static uint32_t function_number(const char *name)
{
	for (uint32_t number = 1; number < game_function_count; number++)
		if (strcmp(game_functions[number].name, name) == 0)
			return number;
	fprintf(stderr, "The assets name a function the game does not have: %s\n", name);
	exit(3);
}

void game_tables_attach(void)
{
	static int attached;
	const game_data_link *links;
	const game_data_name *functions;
	uint32_t count, index;

	if (attached)
		return;
	attached = 1;
#if SONIC_DATA_ORDER
	game_data_to_host();
#endif
	links = game_data_links(&count);
	for (index = 0; index < count; index++)
	{
		const uint32_t link = GAME_DATA_LINK + links[index].target;

		memcpy(game_program + links[index].place, &link, sizeof link);
	}
	functions = game_data_functions(&count);
	for (index = 0; index < count; index++)
	{
		const uint32_t number = function_number(functions[index].name);

		memcpy(game_program + functions[index].place, &number, sizeof number);
	}
	for (index = 0; index < game_table_count; index++)
		if (!(*game_tables[index].data = game_data_named(game_tables[index].name)))
		{
			fprintf(stderr, "The assets have no %s\n", game_tables[index].name);
			exit(3);
		}
}
