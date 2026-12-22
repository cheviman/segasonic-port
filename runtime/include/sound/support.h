/**
 *    Name:        support.h
 *    Description: what the decompiled sound program uses besides its own C: its memory, the board's ports,
 *                 and the sound board's timing model
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The program's state is its own (struct sound, src/sound/sound.h); SOUND_RAM8 is the RAM the Z80 shares with the V60
 *    (Z80 E000-FFFF), where the runtime keeps the original's bytes of it and the runtime's own. The rest of the board
 *    (the Z80's bus, its ports) is the runtime's side's.
 *
 *    The timing model (runtime/src/sound_cpu.c): every basic block of the original starts with
 *    z80_block(cycles). There the board runs what is due by the Z80's time (the YM3438 timers) and the Z80
 *    takes an interrupt if one is pending and it lets them in; then the block's accesses happen at that
 *    time, and its cycles pass. z80_cycles() adds the extra cycles of a condition that takes the longer
 *    way. EI that ends a block lets interrupts in from the block after the next start, as the Z80 waits
 *    one instruction.
 */
#ifndef SOUND_SUPPORT_H
#define SOUND_SUPPORT_H

#include "s32/machine.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SOUND_RAM8(address)  (s32_board.shared_ram[(address) & 0x1fff])

/* The tables of the program's data the C reads by name (src/sound/tables.c): sound_data_attach (sound_cpu.c) sets each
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

/* The Z80's LDIR from its ROM's data into the state: count bytes from source, a pointer into the sound ROM made from
   a 16-bit word, to place, with the LDIR's time */
void copy_from_data(void *place, const uint8_t *source, uint16_t count);

uint8_t z80_read8(uint16_t address);
void z80_write8(uint16_t address, uint8_t value);
uint8_t port_in(uint8_t port);
void port_out(uint8_t port, uint8_t value);

/* LDIR and LDDR: 'count' bytes (0 is 65536) from 'source' to 'destination', upward or downward; every
   round but the last takes 21 cycles more */
void move_block(uint16_t source, uint16_t destination, uint16_t count, bool upward);

/* A jump through a table to an entry the table does not have: the original would run whatever is there */
void sound_invalid_jump(uint32_t address);    /* the default of a switch on a jump table's index */

void z80_block(int cycles);
void z80_cycles(int cycles);
void interrupts_on(void);
void interrupts_on_after_block(void);
void interrupts_off(void);

/* 1 when the byte has an even number of bits set: the Z80's P/V after logic */
static inline uint32_t parity8(uint32_t value)
{
	value &= 0xff;
	value ^= value >> 4;
	value ^= value >> 2;
	value ^= value >> 1;
	return (~value) & 1u;
}

/* The flags of a + b + carry and a - b - borrow at 8 and 16 bits, where the program keeps them */
static inline uint32_t z80_carry_add8(uint32_t a, uint32_t b, uint32_t c) { return ((a & 0xff) + (b & 0xff) + c) >> 8 & 1u; }
static inline uint32_t z80_carry_sub8(uint32_t a, uint32_t b, uint32_t c) { return ((a & 0xff) - (b & 0xff) - c) >> 8 & 1u; }
static inline uint32_t z80_carry_add16(uint32_t a, uint32_t b, uint32_t c) { return ((a & 0xffff) + (b & 0xffff) + c) >> 16 & 1u; }
static inline uint32_t z80_carry_sub16(uint32_t a, uint32_t b, uint32_t c) { return ((a & 0xffff) - (b & 0xffff) - c) >> 16 & 1u; }
static inline uint32_t z80_overflow_add8(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t result = a + b + c;
	return ((a ^ result) & (b ^ result)) >> 7 & 1u;
}
static inline uint32_t z80_overflow_sub8(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t result = a - b - c;
	return ((a ^ b) & (a ^ result)) >> 7 & 1u;
}
static inline uint32_t z80_overflow_add16(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t result = a + b + c;
	return ((a ^ result) & (b ^ result)) >> 15 & 1u;
}
static inline uint32_t z80_overflow_sub16(uint32_t a, uint32_t b, uint32_t c)
{
	const uint32_t result = a - b - c;
	return ((a ^ b) & (a ^ result)) >> 15 & 1u;
}

#endif
