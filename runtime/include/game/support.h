/**
 *    Name:        support.h
 *    Description: what the game's C uses besides its own state: the program's data by its links, values read by their
 *                 parts, divisions as the original's
 *    Version:     0.1.0
 *    Created:     11-10-2026
 *    Modified:    26-12-2026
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

/* ---- the packed streams of the program's data (the unused picture and LZ unpackers): their bits by position, the
   low bit of a byte first ---- */

/* the 32 bits from bit 'position' on (the last position & 7 of them 0): the four bytes the position is in, the first
   the lowest on any host */
static inline uint32_t packed_bits(const uint8_t *stream, uint32_t position)
{
	const uint8_t *bytes = stream + (position >> 3);

	return (bytes[0] | (uint32_t)bytes[1] << 8 | (uint32_t)bytes[2] << 16 | (uint32_t)bytes[3] << 24)
	       >> (position & 7u);
}

/* how many 1 bits there are from 'position' on, 'limit' at most */
static inline uint32_t packed_ones(const uint8_t *stream, uint32_t position, uint32_t limit)
{
	uint32_t count;

	for (count = 0; count < limit; count++)
		if (((stream[(position + count) >> 3] >> ((position + count) & 7u)) & 1u) == 0u)
			break;
	return count;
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
