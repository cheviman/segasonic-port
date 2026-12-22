/**
 *    Name:        order_copies.h
 *    Description: the C's memcpy, memmove and memset told to the byte order check (s32/byte_order.h)
 *    Version:     0.1.0
 *    Created:     12-12-2026
 *    Modified:    12-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Included before everything else in the decompiled C (CMake's SONIC_BYTE_ORDER_FLAGS) of a build with
 *    S32_BYTE_ORDER_CHECK only: the compiler calls byte_order.c for every read and write, and for a structure's
 *    copy, but not for a call of these three
 */
#ifndef S32_ORDER_COPIES_H
#define S32_ORDER_COPIES_H

#include <string.h>

#include "s32/byte_order.h"

static inline void *s32_memcpy(void *to, const void *from, size_t size)
{
	s32_order_copied(to, from, size);
	return memcpy(to, from, size);
}

static inline void *s32_memmove(void *to, const void *from, size_t size)
{
	s32_order_copied(to, from, size);
	return memmove(to, from, size);
}

static inline void *s32_memset(void *to, int value, size_t size)
{
	s32_order_bytes(to, size);
	return memset(to, value, size);
}

#undef memcpy
#undef memmove
#undef memset
#define memcpy(to, from, size) s32_memcpy(to, from, size)
#define memmove(to, from, size) s32_memmove(to, from, size)
#define memset(to, value, size) s32_memset(to, value, size)

#endif
