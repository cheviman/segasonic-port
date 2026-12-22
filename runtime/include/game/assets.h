/**
 *    Name:        assets.h
 *    Description: the tables of the program's data the C reads by name through pointers of its own
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A table of the program's data the C reads by name (NAME[i]) instead of by its ROM address: the decompiler's
 *    registry (table.c: game_tables) has its name, its address and the pointer the loader sets
 *    (runtime/src/tables.c, built with SONIC_ASSET_TABLES). The data is where game_data_load put it, the
 *    program's image; on a big-endian host its values are turned first (game/data_order.h).
 */
#ifndef GAME_ASSETS_H
#define GAME_ASSETS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
	const char *name;
	uint32_t address;
	const void **data;
} game_table;

extern const game_table game_tables[];
extern const size_t game_table_count;

/* Those of the tables that hold links (32-bit addresses of the program's data): the loader sets their pointers
   again to arrays of pointers, in the host's memory, to what each link leads to (NULL where it leads to no data).
   Only a game whose C has such tables defines them (SONIC_ASSET_LINK_TABLES) */
extern const void **const game_link_tables[];
extern const size_t game_link_table_count;

/* Sets every table's pointer, the first time it is called; s32_init has to have the program's image */
void game_tables_attach(void);

#ifdef __cplusplus
}
#endif

#endif
