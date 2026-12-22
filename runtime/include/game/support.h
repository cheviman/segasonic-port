/**
 *    Name:        support.h
 *    Description: what the decompiled game program uses besides memory: the processor status, the frame
 *                 loop and its interrupts, calls by address, and the V60's string and bit-string moves
 *                 and searches
 *    Version:     0.1.0
 *    Created:     11-10-2026
 *    Modified:    20-10-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Behavior follows MAME's V60 core (src/devices/cpu/v60, Farfetch'd, R. Belmont) where the program
 *    leans on the processor: its status word, interrupt entry and exit, MOVCU/MOVCFU/MOVCD,
 *    MOVBSD/MOVBSU and SCH0BSU/SCH1BSU. The condition flags are variables of the decompiled functions;
 *    'psw' keeps the rest.
 */
#ifndef GAME_SUPPORT_H
#define GAME_SUPPORT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "game/assets.h"
#include "s32/bus.h"
#include "s32/byte_order.h"
#include "s32/machine.h"
#include "s32/program.h"
#include "v60/arith.h"
#include "game/platform.h"
#include "video/layer.h"

/* Functions that stop the game: the C compiler knows they do not come back */
#if defined(_MSC_VER)
#define GAME_NORETURN __declspec(noreturn)
#else
#define GAME_NORETURN _Noreturn
#endif

/* What only the C of a later step of the decompilation takes, each off until tools/game_profile.py turns it on
   and CMake's option of the same name with it: the variables the C keeps in the host's memory (struct world),
   the state's handlers as functions' numbers, and the tables the game loads into C pointers (game/assets.h) */
#ifndef SONIC_HOST_WORLD
#define SONIC_HOST_WORLD 0
#endif
#ifndef SONIC_ASSET_TABLES
#define SONIC_ASSET_TABLES 0
#endif
#ifndef SONIC_ASSET_LINK_TABLES
#define SONIC_ASSET_LINK_TABLES 0
#endif
#ifndef SONIC_CODE_NUMBERS
#define SONIC_CODE_NUMBERS 0
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* The game's state as ram.h's struct game, where the C reaches it so: the board's work RAM */
struct game;
extern struct game *game;

#if SONIC_HOST_WORLD
/* the game's variables the C keeps in the host's memory (ram.h's struct world, generated with these three):
   cleared with the work RAM, put into it at their places for the state's hash and for the code that reaches
   memory by its address (world_project), and taken back (world_unproject) */
struct world;
extern struct world *world;
void world_clear(void);
void world_project(void);
void world_unproject(void);
/* (runtime/src/game.c) while code reaches memory by its address: the variables in the work RAM */
void world_ram_begin(void);
void world_ram_end(void);
/* (runtime/src/game.c) a clear of the state's bytes that covers a variable or a host part's member in part */
GAME_NORETURN void host_cleared_in_part(const void *place);
#endif

/* Work RAM holds the game's variables, at the addresses the original program used, so its state compares
   byte for byte with the original. A variable is an lvalue of its type at its address; ram.h (written
   by tools/decompile.py) names them. The V60 is little endian and lets a halfword or word sit at any
   address, like the targets this runs on; the build turns strict aliasing off for this code. */

/* a structure pointer that is not in work RAM: in the program ROM (a link left at 0 in an object a
   scenario crafted), the bus reads the ROM there and drops writes, so it gets a copy of the ROM to read
   and write; anywhere else the program stops */
uint8_t *ram_outside(uint32_t address);

static inline uint8_t *ram(uint32_t address)
{
	if ((address & 0xf00000) != 0x200000)
		return ram_outside(address);
	return &s32_board.work_ram[address & 0xffff];
}

#define RAM8(address)   (*(uint8_t *)ram(address))
#define RAM16(address)  (*(uint16_t *)ram(address))
#define RAM32(address)  (*(uint32_t *)ram(address))
#define RAM8S(address)  (*(int8_t *)ram(address))
#define RAM16S(address) (*(int16_t *)ram(address))
#define RAM32S(address) (*(int32_t *)ram(address))

/* The program ROM, which the game's code also reads as data (tables): the user's ROM image, as the board
   maps it (the first 2 MB, and the first 1 MB again from 0xF00000). A pointer the code sets to the ROM
   can hold a work RAM address instead (a list the game was poked to read from RAM): the read goes there,
   as the bus would send it */
GAME_NORETURN void rom_outside(uint32_t address);

static inline const uint8_t *rom(uint32_t address)
{
	if ((address & 0xf00000) == 0xf00000)
		return &s32_board.program[address & 0xfffff];
	if ((address & 0xffffff) < 0x200000)
		return &s32_board.program[address & 0x1fffff];
	if ((address & 0xf00000) != 0x200000)
		rom_outside(address);
	return ram(address);
}

/* Reads of the program's data at another width than its values' (tools/data_order.py), on any host: the generator
   writes them (tools/core, memory.PROGRAM_JOINS). On a little-endian one each is the plain read */

/* two halfwords as one 32-bit value, the first its low half */
static inline uint32_t program_halves32(const void *at)
{
	const uint8_t *bytes = (const uint8_t *)at;
	uint16_t low, high;

	s32_order_loaded(bytes, 2);
	memcpy(&low, bytes, sizeof low);
	s32_order_loaded(bytes + 2, 2);
	memcpy(&high, bytes + 2, sizeof high);
	return low | (uint32_t)high << 16;
}

/* the same by the program's address */
static inline uint32_t mem_read32_halves(uint32_t address)
{
	const uint32_t low = mem_read16(address);

	return low | (uint32_t)mem_read16(address + 2u) << 16;
}

static inline void mem_write32_halves(uint32_t address, uint32_t value)
{
	mem_write16(address, (uint16_t)value);
	mem_write16(address + 2u, (uint16_t)(value >> 16));
}

/* a byte of the program's data as the chips hold it (not one of the order check's reads: it is the chips' byte
   whatever width the map says) */
#if defined(S32_BYTE_ORDER_CHECK) && defined(__GNUC__)
__attribute__((no_sanitize_thread))
#endif
static inline uint8_t program_byte_at(const void *at)
{
	const uintptr_t offset = (uintptr_t)at - (uintptr_t)s32_board.program;

	if (s32_board.program_byte && offset < S32_PROGRAM_SIZE)
		return s32_board.program_byte((uint32_t)offset);
	return *(const uint8_t *)at;
}

/* The names of the state read and written by their parts (memory.STATE_HOST_SPLIT): a long by its halves, a word by its
   bytes, the low one first, each part in the host's order */
static inline void set_halves32(void *at, uint32_t value)
{
	uint8_t *bytes = (uint8_t *)at;
	const uint16_t low = (uint16_t)value, high = (uint16_t)(value >> 16);

	memcpy(bytes, &low, sizeof low);
	s32_order_stored(bytes, 2);
	memcpy(bytes + 2, &high, sizeof high);
	s32_order_stored(bytes + 2, 2);
}

static inline uint16_t state_bytes16(const void *at)
{
	const uint8_t *bytes = (const uint8_t *)at;

	s32_order_loaded(bytes, 1);
	s32_order_loaded(bytes + 1, 1);
	return (uint16_t)(bytes[0] | bytes[1] << 8);
}

static inline void set_bytes16(void *at, uint16_t value)
{
	uint8_t *bytes = (uint8_t *)at;

	bytes[0] = (uint8_t)value;
	s32_order_stored(bytes, 1);
	bytes[1] = (uint8_t)(value >> 8);
	s32_order_stored(bytes + 1, 1);
}

/* The reads of what is saved (the EEPROM's words, the checksums over it, the bookkeeping and the ranking), which
   are the V60's bytes on any host; the generator writes them too (memory.PROGRAM_JOINS). On a little-endian host
   they are mem_read8 and mem_read16. A big-endian one finds the bytes through the order check's places
   (S32_BYTE_ORDER_CHECK): without it, not yet */
static inline uint8_t saved_read8(uint32_t address)
{
	const uint8_t byte = mem_read8(address);

#if S32_HOST_BIG_ENDIAN
	const uint32_t at = address & 0xffffff;

	if ((at >> 20) == 2)
		return s32_board.work_ram[s32_order_byte(s32_board.work_ram, at & (S32_WORK_RAM_SIZE - 1))];
	if ((at >> 20) == 7)
		return s32_board.shared_ram[s32_order_byte(s32_board.shared_ram, at & (S32_SHARED_RAM_SIZE - 1))];
	if (at < S32_PROGRAM_SIZE)
		return program_byte_at(s32_board.program + at);
#endif
	return byte;
}

static inline uint16_t saved_read16(uint32_t address)
{
#if S32_HOST_BIG_ENDIAN
	const uint16_t low = saved_read8(address);

	return (uint16_t)(low | saved_read8(address + 1u) << 8);
#else
	return mem_read16(address);
#endif
}

#define ROM8(address)  (*(const uint8_t *)rom(address))
#define ROM8S(address)  (*(const int8_t *)rom(address))
#if !S32_HOST_BIG_ENDIAN
#define ROM16(address) (*(const uint16_t *)rom(address))
#define ROM32(address) (*(const uint32_t *)rom(address))
#define ROM16S(address) (*(const int16_t *)rom(address))
#define ROM32S(address) (*(const int32_t *)rom(address))
#else
/* (the program image's values are turned into the host's order when the game loads, game/data_order.h, and the
   work RAM keeps its values so: a read takes its bytes as they are) */
static inline uint32_t rom_value(const uint8_t *at, unsigned width)
{
	uint32_t value = 0;

	s32_order_loaded(at, width);
	if (width == 2)
	{
		uint16_t half;

		memcpy(&half, at, sizeof half);
		return half;
	}
	memcpy(&value, at, sizeof value);
	return value;
}

#define ROM16(address) ((uint16_t)rom_value(rom(address), 2))
#define ROM32(address) rom_value(rom(address), 4)
#define ROM16S(address) ((int16_t)rom_value(rom(address), 2))
#define ROM32S(address) ((int32_t)rom_value(rom(address), 4))
#endif

/* ---- pointers the C keeps, and the addresses the original holds for them ---- */

/* The address the original holds for the place a pointer points at: in the work RAM, the program's data, a memory
   of the board or a copy of the ROM ram_outside made; NULL, 0 (address_outside: all but the work RAM's). And the
   pointer for an address: a place of the work RAM or of the board's plain memories, a copy of the ROM, NULL for 0 */
uint32_t address_outside(const void *pointer);
void *pointer_to(uint32_t address);

/* The same for a pointer into the program's data, which nothing writes through: the data at a ROM address, read
   in place; ..._if_any: NULL where the address is no place of the data; place_if_any: of the data or the work RAM */
const void *rom_pointer(uint32_t address);
const void *rom_pointer_if_any(uint32_t address);
const void *place_if_any(uint32_t address);

/* A record of a table of the program's data a number of bytes into it that is not whole records */
static inline const void *record_at(const void *table, uint32_t bytes)
{
	return (const uint8_t *)table + bytes;
}

static inline uint32_t address_of(const void *pointer)
{
	const uintptr_t offset = (uintptr_t)pointer - (uintptr_t)s32_board.work_ram;

	if (offset < S32_WORK_RAM_SIZE)
		return 0x200000u + (uint32_t)offset;
	return address_outside(pointer);
}

/* The data at an address of the program's data, and what reads it */
#define data_at(address) rom(address)
#define DATA8(address)   ROM8(address)
#define DATA16(address)  ROM16(address)
#define DATA32(address)  ROM32(address)
#define DATA8S(address)  ROM8S(address)
#define DATA16S(address) ROM16S(address)
#define DATA32S(address) ROM32S(address)

/* A table read with another width than its elements': 'offset' bytes into it */
#define TABLE8(table, offset)  (*(const uint8_t *)((const uint8_t *)table##_data + (offset)))
#define TABLE16(table, offset) (*(const uint16_t *)((const uint8_t *)table##_data + (offset)))
#define TABLE32(table, offset) (*(const uint32_t *)((const uint8_t *)table##_data + (offset)))

/* The game links its objects by the low halfword of their addresses: the object 'link' names, in the
   page of work RAM 'base' points into */
#define LINKED(base, link) (((base) & 0xFFFF0000u) | (link))
/* the other way: the link the game keeps of the record 'p' points at, the low halfword of its address (0 for none) */
#define LOW_LINK(p) ((uint16_t)address_of(p))
/* a place 'offset' bytes on from 'base' in its 64 KB page: the original adds them in 16 bits, which wrap
   there (the ring of the road's segments at screen + 0x2000u) */
#define PAGE_ADD(base, offset) (((base) & 0xFFFF0000u) | (uint16_t)((base) + (offset)))

/* A place in the 256-byte page 'base' points into, 'low' bytes from its start (another port of the I/O chip
   'base' points at) */
#define IN_PAGE(base, low) (((base) & ~0xFFu) | (low))

/* the board's devices, as the C reads and writes them: through the bus */
#define io_read8(address)          mem_read8(address)
#define io_read16(address)         mem_read16(address)
#define io_read32(address)         mem_read32(address)
#define io_write8(address, data)   mem_write8(address, data)
#define io_write16(address, data)  mem_write16(address, data)
#define io_write32(address, data)  mem_write32(address, data)

/* the board's memories (addresses the code computes into them) */
#define WORK_RAM          0x200000u
#define PLAYER_BLOCK(number) (0x208400u + ((number) - 1u) * 0x200u)    /* players 1-3: struct player */
#define VIDEO_RAM         0x300000u
#define TEXT_LAYER        0x31F000u    /* the text layer: 64 x 32 cells of a halfword (MAME segas32_v) */
#define TEXT_CELL(column, row) (TEXT_LAYER + ((row) * 64u + (column)) * 2u)
#define SPRITE_RAM        0x400000u
#define SPRITE_CONTROL    0x500000u
#define PALETTE_RAM       0x600000u
#define MIXER_REGISTERS   0x610000u
#define SOUND_RAM         0x700000u
#define IO_PORTS          0xC00000u
#define INTERRUPT_CONTROL 0xD00000u
#define RANDOM_GENERATOR  0xD80000u

/* A variable read with another width than its own, or a part of one */
#define AS8(variable)  (*(uint8_t *)&(variable))
#define AS16(variable) (*(uint16_t *)&(variable))
#define AS32(variable) (*(uint32_t *)&(variable))
#define AT8(variable, offset)  (*(uint8_t *)((uint8_t *)&(variable) + (offset)))
#define AT16(variable, offset) (*(uint16_t *)((uint8_t *)&(variable) + (offset)))
#define AT32(variable, offset) (*(uint32_t *)((uint8_t *)&(variable) + (offset)))

/* Processor status word: interrupt enable (bit 18), stacks and levels; the flags (bits 0-3) are local
   variables of the code, merged in when the program reads the whole word */
extern uint32_t psw;

#define PSW_INTERRUPTS (1u << 18)    /* maskable interrupts enabled */

uint32_t psw_read(uint32_t z, uint32_t s, uint32_t ov, uint32_t cy);
void psw_write(uint32_t value);
uint32_t psw_update(uint32_t current, uint32_t value, uint32_t mask);   /* UPDPSW; gives the new word */

/* The program turns the interrupts off around what they must not cut in on (the EEPROM, the protection) */
static inline void interrupts_off(void)
{
	psw_update(psw, 0, PSW_INTERRUPTS);
}

static inline void interrupts_on(void)
{
	psw_update(psw, PSW_INTERRUPTS, PSW_INTERRUPTS);
}

/* Arithmetic the code does with values it computes, the way the game's processor does it:
   - a division by 0 leaves the dividend as it was, and so does the one quotient that does not fit (the
     lowest number divided by -1); by a constant the C divides with / and %;
   - a shift or rotation by a computed count takes the count's low byte as signed: left when positive,
     right when negative; 'bits' is the width of the value */
static inline uint32_t divide_s8(uint32_t a, uint32_t b) { return v60_div_value8(a, b); }
static inline uint32_t divide_s16(uint32_t a, uint32_t b) { return v60_div_value16(a, b); }
static inline uint32_t divide_s32(uint32_t a, uint32_t b) { return v60_div_value32(a, b); }
static inline uint32_t divide_u8(uint32_t a, uint32_t b) { return v60_divu_value8(a, b); }
static inline uint32_t divide_u16(uint32_t a, uint32_t b) { return v60_divu_value16(a, b); }
static inline uint32_t divide_u32(uint32_t a, uint32_t b) { return v60_divu_value32(a, b); }
static inline uint32_t remainder_s8(uint32_t a, uint32_t b) { return v60_rem_value8(a, b); }
static inline uint32_t remainder_s16(uint32_t a, uint32_t b) { return v60_rem_value16(a, b); }
static inline uint32_t remainder_s32(uint32_t a, uint32_t b) { return v60_rem_value32(a, b); }
static inline uint32_t remainder_u8(uint32_t a, uint32_t b) { return v60_remu_value8(a, b); }
static inline uint32_t remainder_u16(uint32_t a, uint32_t b) { return v60_remu_value16(a, b); }
static inline uint32_t remainder_u32(uint32_t a, uint32_t b) { return v60_remu_value32(a, b); }
static inline uint32_t shift_by(uint32_t value, uint32_t count, int bits) { return v60_shl_value(value, count, bits); }
static inline uint32_t shift_signed_by(uint32_t value, uint32_t count, int bits) { return v60_sha_value(value, count, bits); }
static inline uint32_t rotate_by(uint32_t value, uint32_t count, int bits) { return v60_rot_value(value, count, bits); }
static inline uint32_t rotate_with_carry_by(uint32_t value, uint32_t count, uint32_t carry, int bits)
{
	return v60_rotc_value(value, count, carry, bits);
}
static inline uint32_t byte_swap32(uint32_t value) { return v60_byte_swap(value); }

/* LDPR: the privileged registers (the system base register says where the interrupt vectors are) */
void load_privileged(uint32_t number, uint32_t value);

/* The frame loop: while the program waits for a frame, the board runs its next event; then the
   program takes the interrupts that event raised; when the wait is over, a frame is done */
void frame_wait(uint32_t frames_to_wait);
void take_interrupts(void);
void frame_end(void);

/* HALT: the V60 stops until an interrupt comes. MAME's core goes on with the next instruction at once,
   and so does the game here (the program's only halts start int_default and int_vector_02, the handlers
   of the interrupts it does not expect, where two checks for states that should not happen jump too:
   build_sprite_list's and delete_object_and_children's) */
static inline void halt(void)
{
}

/* Calls through addresses the program keeps in memory (object handlers, interrupt hooks) */
typedef struct game_code_entry
{
	uint32_t address;
	void (*function)(void);
} game_code_entry;

extern const game_code_entry game_code[];      /* sorted by address; written by tools/decompile.py */
extern const size_t game_code_count;
void game_entry(void);                          /* the code at the reset vector */

/* The registers the whole program shares (table.c), as a task of the game would keep a copy of them */
typedef struct
{
	void *variable;     /* the C's global for it */
	uint8_t pointer;    /* a pointer into the game's state, where the original holds its address; else a
	                       32-bit number */
} game_register;
extern const game_register game_context[];
extern const uint8_t game_context_registers[];  /* the V60 register each one is */
extern const size_t game_context_count;

#if SONIC_CODE_NUMBERS
/* Calls through slots of the state that hold a function's number (object handlers, interrupt hooks):
   game_functions[number], 0 and past the table refused. And the interrupts' handlers by vector, as numbers */
extern void (*const game_functions[])(void);    /* written by tools/decompile.py (table.c) */
extern const size_t game_function_count;
void call_function(uint32_t number);
void set_interrupt_table(const uint32_t *handlers);
#endif

void call_code(uint32_t address);
GAME_NORETURN void unknown_code(uint32_t address);    /* a jump or call to an address no code was found at */
/* the default of a switch on a jump table's index: the original checks nothing, and an index past the table
   would jump to 'address', which no case handles */
GAME_NORETURN void invalid_jump(uint32_t address);
GAME_NORETURN void invalid_operand(uint32_t address); /* an instruction the V60 cannot run (code the game never calls) */

/* With tools/decompile.py --trace, every function calls game_trace when it starts (the calls go to stderr)
   and every block of code game_trace_block (the V60 addresses of the blocks that ran are written to
   blocks_run.txt when the program ends) */
void game_trace(uint32_t address);
void game_trace_block(uint32_t address);

/* MOVCU / MOVCFU / MOVCD: 'fill' is the fill value (R26); they leave in 'dest_end' and 'source_end'
   (R27, R28) the addresses past the last element moved */
void move_string(uint32_t source, uint32_t source_length, uint32_t dest, uint32_t dest_length, uint32_t element_size,
                 uint32_t fill_rest, uint32_t downward, uint32_t fill, uint32_t *dest_end, uint32_t *source_end);

/* the string moves the game makes most, when nothing reads the end addresses: 'count' elements copied
   from the first one up, or from the last one down (MOVCD), and 'count' elements set to 'value' */
void move_bytes(uint32_t dest, uint32_t source, uint32_t count);
void move_halfwords(uint32_t dest, uint32_t source, uint32_t count);
void move_bytes_backward(uint32_t dest, uint32_t source, uint32_t count);
void move_halfwords_backward(uint32_t dest, uint32_t source, uint32_t count);
uint32_t set_bytes(uint32_t dest, uint32_t count, uint32_t value);       /* (they give the address past the last) */
uint32_t set_halfwords(uint32_t dest, uint32_t count, uint32_t value);

/* The string moves out of the program's data: 'count' values of a table of it, each one written whole where the
   original's bytes of it go. From the first value up (copy_table gives the address past the last one), or from
   the last one down */
uint32_t copy_table_bytes(uint32_t dest, const uint8_t *table, uint32_t count);
uint32_t copy_table_halfwords(uint32_t dest, const uint16_t *table, uint32_t count);
uint32_t copy_table_signed_halfwords(uint32_t dest, const int16_t *table, uint32_t count);
uint32_t copy_table_words(uint32_t dest, const uint32_t *table, uint32_t count);
void copy_table_backward(uint32_t dest, const uint16_t *table, uint32_t count);
#define copy_table(dest, table, count) _Generic((table), \
	const uint8_t *: copy_table_bytes, \
	const uint16_t *: copy_table_halfwords, \
	const int16_t *: copy_table_signed_halfwords, \
	const uint32_t *: copy_table_words)((dest), (table), (count))

/* MOVBSD / MOVBSU: bit strings, the offsets already split into byte address and bit */
void move_bits_down(uint32_t source, uint32_t source_offset, uint32_t dest, uint32_t dest_offset, uint32_t length,
                    uint32_t *dest_end, uint32_t *source_end);
void move_bits_up(uint32_t source, uint32_t source_offset, uint32_t dest, uint32_t dest_offset, uint32_t length,
                  uint32_t *dest_end, uint32_t *source_end);

/* SCH0BSU / SCH1BSU: how many of the 'length' bits up from the bit string's start come before the first
   one equal to 'bit' ('length' when none is); 'work' (R28) is left at the byte of the last bit looked at */
uint32_t search_bits_up(uint32_t address, uint32_t offset, uint32_t length, uint32_t bit, uint32_t *work);

/* DIVX / DIVUX into a register pair: the 64-bit dividend is high:low, the quotient goes to low and the
   remainder to high */
void divx_pair(uint32_t divisor, uint32_t *low, uint32_t *high);
void divux_pair(uint32_t divisor, uint32_t *low, uint32_t *high);

/* A function of the game the board puts its own in place of, in every build (runtime/replaced.txt,
   tools/decompile.py): the game's is original_NAME, the runtime's is NAME (runtime/src/game.c) */
#define BOARD_ORIGINAL(name) original_##name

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
