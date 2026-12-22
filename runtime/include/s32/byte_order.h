/**
 *    Name:        byte_order.h
 *    Description: the work RAM and the RAM the sound program shares as the V60 holds them, on any processor:
 *                 a check of the C on one unlike the PC's
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The two memories keep each value in the host's order at the width the C writes it (s32/machine.h), so a
 *    big-endian processor holds a halfword's bytes the other way round from the V60, and which bytes are one
 *    value's depends on what the C last did there. The state's hashes are of the memory as the V60 holds it.
 *    Built with S32_BYTE_ORDER_CHECK (CMake: SONIC_BYTE_ORDER_CHECK, GCC), the compiler calls byte_order.c
 *    before every read and write of the game's C and of the sound program's (src/), and the board calls it at
 *    its own (the bus, the protection), and it keeps, for every byte of the two memories, the place in the V60's
 *    memory of the byte it holds: a value the C works out and writes, its bytes in the host's order at the width
 *    it is written; one it writes as it read it, at the width it read it, the places the bytes had there; the
 *    bytes a copy takes along, theirs. s32_order_v70 lays a memory out by those places. Without
 *    S32_BYTE_ORDER_CHECK the calls are nothing and the memories are hashed as they are. (OutRunners' check, but
 *    for its memory test's copies in the sprite RAM and its loader's places: here the sprite RAM keeps the V60's
 *    bytes and the program's image is the board's. The names keep its s32_order_v70.)
 */
#ifndef S32_BYTE_ORDER_H
#define S32_BYTE_ORDER_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef S32_BYTE_ORDER_CHECK
/* the board wrote a value of 'width' bytes there, in the host's order */
void s32_order_stored(const void *place, size_t width);
/* the board read a value of 'width' bytes there (a write of the same bytes after it is a copy of them) */
void s32_order_loaded(const void *place, size_t width);
/* 'size' bytes written there each at its own place (a clear) */
void s32_order_bytes(const void *place, size_t size);
/* 'size' bytes the C is about to copy from 'from' to 'to': the C's memcpy and memmove (s32/order_copies.h),
   which the compiler does not call for */
void s32_order_copied(const void *to, const void *from, size_t size);
/* the work RAM or the RAM the sound program shares (s32_board's) as the V60 holds it */
const uint8_t *s32_order_v70(const uint8_t *memory);
/* where in that memory the host holds the byte at the V60's 'offset' */
size_t s32_order_byte(const uint8_t *memory, size_t offset);
/* the program's image holds 'count' values of 'width' bytes from 'offset' (game/data_order.h): a read of the
   image at another width or from inside a value is said on stderr, and on a big-endian host a copy of its bytes
   takes their places along */
void s32_order_program(uint32_t offset, uint32_t count, unsigned width);
#else
#define s32_order_stored(place, width) ((void)0)
#define s32_order_loaded(place, width) ((void)0)
#define s32_order_bytes(place, size) ((void)0)
#define s32_order_v70(memory) ((const uint8_t *)(memory))
#define s32_order_byte(memory, offset) ((size_t)(offset))
#endif

#ifdef __cplusplus
}
#endif

#endif
