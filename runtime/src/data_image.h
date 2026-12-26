/**
 *    Name:        data_image.h
 *    Description: the program's data as the assets pack has it, while the game's tables are made from it
 *    Version:     0.1.0
 *    Created:     26-12-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The loader's own (game_data.c reads it, tables.c makes the C's tables
 *    and then lets it go): the game never sees it.
 */
#ifndef DATA_IMAGE_H
#define DATA_IMAGE_H

#include <stdint.h>

/* the pack's pieces one after another, and how many bytes they are; NULL and 0 once the tables are made */
extern uint8_t *data_image;
extern uint32_t data_image_size;

typedef struct
{
	uint32_t place;
	const char *name;
} data_name;

typedef struct
{
	uint32_t place, target;
} data_link;

#define DATA_NO_PLACE 0xFFFFFFFFu
#define DATA_IMAGE_MARGIN 64u    /* zeros after the last piece, for a short read of a record at its end */

/* where a table is by its name (symbols.txt's), DATA_NO_PLACE when the pack has none */
uint32_t data_image_named(const char *name);
/* the bytes from a place to the next table's, or to the end */
uint32_t data_image_room(uint32_t place);
/* the piece a place is in: where it starts, and its bytes */
uint32_t data_image_piece(uint32_t place, uint32_t *bytes);
/* what the places that link to others hold, and the function each that holds one names */
const data_link *data_image_links(uint32_t *count);
const data_name *data_image_functions(uint32_t *count);
void data_image_release(void);

#endif
