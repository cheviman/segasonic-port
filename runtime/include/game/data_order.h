/**
 *    Name:        data_order.h
 *    Description: the program's data in the host's order, for a big-endian host
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The C reads the program's data in place. On a big-endian processor each 16-
 *    and 32-bit value of the image is turned where it lies, once, and bytes are left alone: a read of a value's
 *    own width, and a copy of bytes, then give what they give on a little-endian one. Where the values are is
 *    tools/data_order.py's map, written when the game is built (none of its bytes in it)
 */
#ifndef GAME_DATA_ORDER_H
#define GAME_DATA_ORDER_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Where the values are, written by tools/data_order.py: runs of values of one width (2 or 4 bytes) one after the
   other, in the order of their places in the program's data and none over another. A run is two numbers, 7 bits a
   byte, the low ones first, bit 7 on all but the last: how far it starts from the end of the run before, then its
   count of values twice, one more for 32-bit ones */
extern const uint8_t game_data_map[];
extern const size_t game_data_map_size;

/* Turns the data game_data_load put in game_program, the first time it is called, on a big-endian host */
void game_data_to_host(void);

/* On a big-endian host, the byte at 'at' of the data as the pack has it */
uint8_t game_data_byte(uint32_t at);

#ifdef __cplusplus
}
#endif

#endif
