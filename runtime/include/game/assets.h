/**
 *    Name:        assets.h
 *    Description: the tables of the program's data the C reads by name through pointers of its own
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A table of the program's data the C reads by its name (NAME[i]): the game's list of them (table.c: game_tables) has
 *    each one's name and the pointer the loader sets (runtime/src/tables.c), to where the assets pack put it
 *    (game/data.h).
 */
#ifndef GAME_ASSETS_H
#define GAME_ASSETS_H

#include <stddef.h>
#include <stdint.h>

#include "game/records.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
	const char *name;
	const void **data;
	table_what what;
	const record_layout *kind;    /* the records', or what the pointers lead to */
	uint32_t count;             /* how many records or pointers, or values; 0: as many as the piece has */
	const char *base;           /* TABLE_LISTS */
	uint32_t from;              /* where in the piece it starts */
} game_table;

extern const game_table game_tables[];
extern const size_t game_table_count;

/* The functions the data names, by their number (0 is none) */
typedef struct
{
	const char *name;
	handler_function function;
} game_function;

extern const game_function game_functions[];
extern const size_t game_function_count;

/* Writes in the data what its links and functions are for the C, and sets every table's pointer; once, after
   game_data_load */
void game_tables_attach(void);

#ifdef __cplusplus
}
#endif

#endif
