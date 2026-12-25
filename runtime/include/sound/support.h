/**
 *    Name:        support.h
 *    Description: what the decompiled sound program uses besides its own C: its data's tables and copies
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SOUND_SUPPORT_H
#define SOUND_SUPPORT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* The tables of the program's data the C reads by name (src/sound/tables.c): sound_data_attach (runtime/src/sound_data.c) sets each
   one's pointer */
typedef struct
{
	const char *name;
	uint32_t address;
	const void **data;
} sound_table;

extern const sound_table sound_tables[];
extern const size_t sound_table_count;

/* ... those that hold links (16-bit addresses of records of the program's data): the C reads them as arrays of
   pointers, which sound_data_attach makes, as many as each count says */
extern const void **const sound_link_tables[];
extern const size_t sound_link_table_count;
extern const size_t sound_link_table_counts[];

/* count bytes of the program's data into the state */
void copy_from_data(void *place, const uint8_t *source, uint16_t count);

/* A jump through a table to an entry the table does not have: the original would run whatever is there */
void sound_invalid_jump(uint32_t address);    /* the default of a switch on a jump table's index */

#endif
