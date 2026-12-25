/**
 *    Name:        support.h
 *    Description: what the game's C uses besides its own state: the program's data by its links, values read by their
 *                 parts, divisions as the original's
 *    Version:     0.1.0
 *    Created:     11-10-2026
 *    Modified:    24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef GAME_SUPPORT_H
#define GAME_SUPPORT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "game/assets.h"
#include "game/data.h"
#include "game/data_order.h"
#include "game/host.h"
#include "game/platform.h"
#include "video/layer.h"

/* Functions that stop the game: the C compiler knows they do not come back */
#if defined(_MSC_VER)
#define GAME_NORETURN __declspec(noreturn)
#else
#define GAME_NORETURN _Noreturn
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* The game's state (game.h, table.c) */
struct game;
extern struct game *game;

/* A link of the program's data (game/data.h) as the place it leads to: NULL for 0. ..._if_any: NULL too for what is no
   link; data_link_at reads the link at any address of the data */
GAME_NORETURN void no_data_link(uint32_t link);

static inline const void *data_link_if_any(uint32_t link)
{
	return link - GAME_DATA_LINK < game_program_size ? game_program + (link - GAME_DATA_LINK) : NULL;
}

static inline const void *data_link(uint32_t link)
{
	if (link != 0u && link - GAME_DATA_LINK >= game_program_size)
		no_data_link(link);
	return data_link_if_any(link);
}

static inline const void *data_link_at(const void *at)
{
	uint32_t link;

	memcpy(&link, at, sizeof link);
	return data_link(link);
}

/* Reads of the program's data at another width than its values' (tools/data_order.py), on any host: the generator
   writes them (tools/core, memory.PROGRAM_JOINS). On a little-endian one each is the plain read */

/* two 16-bit values as one 32-bit value, the first its low half */
static inline uint32_t program_halves32(const void *at)
{
	const uint8_t *bytes = (const uint8_t *)at;
	uint16_t low, high;

	memcpy(&low, bytes, sizeof low);
	memcpy(&high, bytes + 2, sizeof high);
	return low | (uint32_t)high << 16;
}

/* a byte of the program's data as the pack has it, whatever the width of the value it is of */
static inline uint8_t program_byte_at(const void *at)
{
#if HOST_BIG_ENDIAN
	const uintptr_t offset = (uintptr_t)at - (uintptr_t)game_program;

	if (offset < game_program_size)
		return game_data_byte((uint32_t)offset);
#endif
	return *(const uint8_t *)at;
}

/* ---- the packed streams of the program's data (the unused picture and LZ unpackers): their bits by position, the
   low bit of a byte first ---- */

/* the 32 bits from bit 'position' on (the last position & 7 of them 0): the four bytes the position is in, the first
   the lowest on any host */
static inline uint32_t packed_bits(const uint8_t *stream, uint32_t position)
{
	const uint8_t *bytes = stream + (position >> 3);

	return (program_byte_at(bytes) | (uint32_t)program_byte_at(bytes + 1) << 8
	        | (uint32_t)program_byte_at(bytes + 2) << 16 | (uint32_t)program_byte_at(bytes + 3) << 24)
	       >> (position & 7u);
}

/* how many 1 bits there are from 'position' on, 'limit' at most */
static inline uint32_t packed_ones(const uint8_t *stream, uint32_t position, uint32_t limit)
{
	uint32_t count;

	for (count = 0; count < limit; count++)
		if (!((program_byte_at(stream + ((position + count) >> 3)) >> ((position + count) & 7u)) & 1u))
			break;
	return count;
}

/* a 16-bit value at any address, in the bytes' own order: no odd access */
static inline uint16_t read_unaligned16(const void *at)
{
	uint16_t value;

	memcpy(&value, at, sizeof value);
	return value;
}


/* A record of a table of the program's data a number of bytes into it that is not whole records */
static inline const void *record_at(const void *table, uint32_t bytes)
{
	return (const uint8_t *)table + bytes;
}

/* The original's divisions of values the code works out: a division by 0 leaves the dividend as it was, and so does the
   one quotient that does not fit (the lowest number by -1) */
static inline uint32_t divide_s16(uint32_t dividend, uint32_t divisor)
{
	const uint16_t a = (uint16_t)dividend, b = (uint16_t)divisor;

	return b == 0u || (a == 0x8000u && b == 0xFFFFu) ? dividend : (uint16_t)((int16_t)a / (int16_t)b);
}

static inline uint32_t divide_s32(uint32_t dividend, uint32_t divisor)
{
	if (divisor == 0u || (dividend == 0x80000000u && divisor == 0xFFFFFFFFu))
		return dividend;
	return (uint32_t)((int32_t)dividend / (int32_t)divisor);
}

static inline uint32_t byte_swap32(uint32_t value)
{
	return value << 24 | (value & 0xFF00u) << 8 | ((value >> 8) & 0xFF00u) | value >> 24;
}

void game_entry(void);    /* the game's first function */

/* two of the original's functions nothing calls, whose code its processor could not run: the game stops */
GAME_NORETURN void broken_code(const char *function);

/* A function of the game the console build (console/, SEGASONIC_CONSOLE) puts its own in place of: there the
   game's is original_NAME, which the console's can call; elsewhere it is the game's, as it was. The functions
   are listed in console/replaced.txt (tools/decompile.py). */
#ifdef SEGASONIC_CONSOLE
#define CONSOLE_ORIGINAL(name) original_##name
#else
#define CONSOLE_ORIGINAL(name) name
#endif

#ifdef __cplusplus
}
#endif

/* where the C never goes: past a switch whose every case returns, on an index the original's table does not
   have, which it never gives (C23's unreachable()) */
#ifndef unreachable
#if defined(_MSC_VER)
#define unreachable() __assume(0)
#else
#define unreachable() __builtin_unreachable()
#endif
#endif

#endif
