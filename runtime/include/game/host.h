/**
 *    Name:        host.h
 *    Description: the processor the game runs on
 *    Version:     0.1.0
 *    Created:     24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef GAME_HOST_H
#define GAME_HOST_H

/* whether it keeps a value's high byte first */
#if defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define HOST_BIG_ENDIAN 1
#else
#define HOST_BIG_ENDIAN 0
#endif

#endif
