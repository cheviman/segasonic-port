/**
 *    Name:        game.c
 *    Description: runtime of the decompiled game program: processor status, the frame loop and its
 *                 interrupts, calls by address, the V60's string and bit-string moves and searches, and
 *                 the functions the board puts its own in place of (runtime/replaced.txt)
 *    Version:     0.1.0
 *    Created:     11-10-2026
 *    Modified:    20-10-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Behavior follows MAME's V60 core (src/devices/cpu/v60/v60.cpp, op12.hxx, op7a.hxx;
 *    Farfetch'd, R. Belmont) and the frame timing of tools/reference/s32ref.cpp.
 */
#ifdef SONIC_VIDEO_NATIVE
#include "video/native.h"
#endif
#include "game/support.h"
#include "s32/byte_order.h"

#include <stdio.h>
#include <stdlib.h>

#define PSW_IE        (1u << 18)    /* maskable interrupts enabled */
#define PSW_IS        (1u << 28)    /* running on the interrupt stack */
#define PRIVILEGED    29            /* LDPR numbers 0-28 */
#define SBR           5             /* system base register: the vector table, in 4 KB steps */

uint32_t psw;
void (*program_frame_done)(void);

/* the game's state where the C reaches it as ram.h's struct game: the board's work RAM */
struct game *game = (struct game *)s32_board.work_ram;

static uint32_t privileged[PRIVILEGED];
#if SONIC_CODE_NUMBERS
static const uint32_t *interrupt_table;    /* the handlers' numbers, by vector (set_interrupt_table) */
#endif
static bool irq_line;
static uint64_t frames;
static uint32_t interrupts;

/* ---- processor status ---- */

uint32_t psw_read(uint32_t z, uint32_t s, uint32_t ov, uint32_t cy)
{
	return (psw & 0xfffffff0u) | z | (s << 1) | (ov << 2) | (cy << 3);
}

void psw_write(uint32_t value)
{
	psw = value;
}

uint32_t psw_update(uint32_t current, uint32_t value, uint32_t mask)
{
	const uint32_t changed = mask & 0xffffffu;

	psw = (current & ~changed) | (value & changed);
	return psw;
}

void load_privileged(uint32_t number, uint32_t value)
{
	if (number >= PRIVILEGED)
	{
		fprintf(stderr, "LDPR to privileged register %u (frame %llu)\n", number, (unsigned long long)frames);
		exit(3);
	}
	privileged[number] = value;
}

#if SONIC_CODE_NUMBERS
void set_interrupt_table(const uint32_t *handlers)
{
	interrupt_table = handlers;
}
#endif

/* ---- the variables the C keeps in the host's memory ---- */

#if SONIC_HOST_WORLD
/* The work RAM holds them while code reaches memory by its address (the memory test, a checksum, a copy, the
   string moves): world_ram_begin puts them there, world_ram_end takes back what that code left, and a frame that
   ends in between hashes them as it left them */
static unsigned world_ram_depth;

void world_ram_begin(void)
{
	if (world_ram_depth++ == 0)
		world_project();
}

void world_ram_end(void)
{
	if (--world_ram_depth == 0)
		world_unproject();
}

GAME_NORETURN void host_cleared_in_part(const void *place)
{
	fprintf(stderr, "A clear of the work RAM covers in part what struct world keeps of its bytes at %06X\n",
		(unsigned)address_of(place));
	exit(3);
}
#define WINDOW_BEGIN() world_ram_begin()
#define WINDOW_END()   world_ram_end()
#else
#define WINDOW_BEGIN() ((void)0)
#define WINDOW_END()   ((void)0)
#endif

/* ---- the frame loop and its interrupts ---- */

void frame_wait(uint32_t frames_to_wait)
{
	if ((int8_t)mem_read8(frames_to_wait) >= 0)
		s32_wait();
}

void take_interrupts(void)
{
	/* the interrupt cycle asks the controller for its vector, as MAME's v60_try_irq does; the handler
	   runs at level 0 on the interrupt stack with interrupts off, and RETIS puts the status back. A
	   handler that leaves another source pending is followed by the next one */
	while (irq_line && (psw & PSW_IE))
	{
		const uint32_t vector = s32_irq_acknowledge() + 0x40u;
		const uint32_t saved = psw;
		const uint32_t handler = mem_read32((privileged[SBR] & ~0xfffu) + vector * 4);

		interrupts++;
		psw &= ~((3u << 24) | (1u << 18) | (1u << 16) | (1u << 27) | (1u << 17) | (1u << 29));
		psw |= PSW_IS | (1u << 31);
#if SONIC_CODE_NUMBERS
		if (interrupt_table)
			call_function(interrupt_table[vector]);
		else
#endif
			call_code(handler);
		psw = saved;
	}
}

void frame_end(void)
{
	frames++;
#if SONIC_HOST_WORLD
	if (world_ram_depth == 0)
		world_project();    /* (the port hashes the state and dumps it there) */
#endif
	if (program_frame_done)
		program_frame_done();
#if SONIC_HOST_WORLD
	if (world_ram_depth == 0)
		world_unproject();    /* (the game goes on with its own values: the functions' numbers) */
#endif
}

/* ---- calls by address ---- */

void call_code(uint32_t address)
{
	const uint32_t key = address & 0xffffff;
	size_t low = 0;
	size_t high = game_code_count;

	while (low < high)
	{
		const size_t middle = (low + high) / 2;
		if (game_code[middle].address < key)
			low = middle + 1;
		else
			high = middle;
	}
	if (low < game_code_count && game_code[low].address == key)
	{
		game_code[low].function();
		return;
	}
	unknown_code(address);
}

static void print_recent_calls(void);

/* the copies of the ROM ram_outside hands out, each with the address it copied from: a few, so that a pointer
   the C keeps into one outlives the copies other reads make */
#define OUTSIDE_COPIES 4
static uint8_t outside_copy[OUTSIDE_COPIES][0x200];    /* as large as the largest structure (struct player) */
static uint32_t outside_address[OUTSIDE_COPIES];
static bool outside_used[OUTSIDE_COPIES];
static unsigned outside_next;

uint8_t *ram_outside(uint32_t address)
{
	unsigned copy;

	if ((address & 0xffffff) < 0x200000 || (address & 0xf00000) == 0xf00000)
	{
		/* the copy of the same place again (what was written to it goes, as the bus drops it), or the
		   oldest one */
		for (copy = 0; copy < OUTSIDE_COPIES && !(outside_used[copy] && outside_address[copy] == address); copy++)
			;
		if (copy == OUTSIDE_COPIES)
		{
			copy = outside_next;
			outside_next = (outside_next + 1) % OUTSIDE_COPIES;
		}
		for (uint32_t index = 0; index < sizeof outside_copy[copy]; index++)
			outside_copy[copy][index] = *rom(address + index);
		outside_address[copy] = address;
		outside_used[copy] = true;
		return outside_copy[copy];
	}
	fprintf(stderr, "Work RAM access at %06X (frame %llu)\n", address & 0xffffff, (unsigned long long)frames);
	print_recent_calls();
	exit(3);
}

void *pointer_to(uint32_t address)
{
	if (address == 0)
		return NULL;
	switch ((address >> 20) & 0xf)
	{
	case 0x3:
		return &s32_board.video_ram[address & (S32_VIDEO_RAM_SIZE - 1)];
	case 0x4:
		return &s32_board.sprite_ram[address & (S32_SPRITE_RAM_SIZE - 1)];
	case 0x7:
		return &s32_board.shared_ram[address & (S32_SHARED_RAM_SIZE - 1)];
	default:
		return ram(address);
	}
}

const void *rom_pointer(uint32_t address)
{
	const uint32_t area = (address >> 20) & 0xf;

	if (address != 0 && (area < 0x2 || area == 0xf))
		return rom(address);
	return pointer_to(address);
}

const void *rom_pointer_if_any(uint32_t address)
{
	const uint32_t area = (address >> 20) & 0xf;

	return address != 0 && (area < 0x2 || area == 0xf) ? rom(address) : NULL;
}

const void *place_if_any(uint32_t address)
{
	if (((address >> 20) & 0xf) == 0x2)
		return &s32_board.work_ram[address & 0xffff];
	return rom_pointer_if_any(address);
}

uint32_t address_outside(const void *pointer)
{
	const uintptr_t place = (uintptr_t)pointer;

	if (pointer == NULL)
		return 0;
	if (place - (uintptr_t)s32_board.video_ram < S32_VIDEO_RAM_SIZE)
		return 0x300000u + (uint32_t)(place - (uintptr_t)s32_board.video_ram);
	if (place - (uintptr_t)s32_board.sprite_ram < S32_SPRITE_RAM_SIZE)
		return 0x400000u + (uint32_t)(place - (uintptr_t)s32_board.sprite_ram);
	if (place - (uintptr_t)s32_board.shared_ram < S32_SHARED_RAM_SIZE)
		return 0x700000u + (uint32_t)(place - (uintptr_t)s32_board.shared_ram);
	if (place - (uintptr_t)s32_board.program < S32_PROGRAM_SIZE)
		return (uint32_t)(place - (uintptr_t)s32_board.program);
	for (unsigned copy = 0; copy < OUTSIDE_COPIES; copy++)
	{
		const uintptr_t offset = place - (uintptr_t)outside_copy[copy];

		if (offset < sizeof outside_copy[copy])
			return outside_address[copy] + (uint32_t)offset;
	}
	/* one past the work RAM's last byte, where a walk over it ends */
	if (place == (uintptr_t)s32_board.work_ram + S32_WORK_RAM_SIZE)
		return 0x200000u + S32_WORK_RAM_SIZE;
	fprintf(stderr, "A pointer into the game's state points outside it (frame %llu)\n", (unsigned long long)frames);
	print_recent_calls();
	exit(3);
}

GAME_NORETURN void rom_outside(uint32_t address)
{
	fprintf(stderr, "Program ROM read at %06X (frame %llu)\n", address & 0xffffff, (unsigned long long)frames);
	print_recent_calls();
	exit(3);
}

GAME_NORETURN void unknown_code(uint32_t address)
{
	fprintf(stderr, "No code at %06X (frame %llu)\n", address & 0xffffff, (unsigned long long)frames);
	print_recent_calls();
	exit(3);
}

/* The MEMORY TEST's ROM part (runtime/replaced.txt): the game's, original_check_rom_checksums, sums the
   board's ROM chips against rom_checksums; the decompiled game has no chips to measure, so it finds no
   error there, as a board with good chips does */
void check_rom_checksums(void)
{
}

#if SONIC_CODE_NUMBERS
/* A call through a slot that holds a function's number (enum game_function): a number that is no function's
   (NO_FUNCTION, or past the table) is reported and stops the program, never called */
void call_function(uint32_t number)
{
	if (number == 0 || number >= game_function_count)
	{
		fprintf(stderr, "No function has number %u (frame %llu)\n", (unsigned)number, (unsigned long long)frames);
		print_recent_calls();
		exit(3);
	}
	game_functions[number]();
}
#endif

GAME_NORETURN void invalid_jump(uint32_t address)
{
	fprintf(stderr, "Jump to %06X, past its table (frame %llu)\n", address & 0xffffff, (unsigned long long)frames);
	print_recent_calls();
	exit(3);
}

GAME_NORETURN void invalid_operand(uint32_t address)
{
	fprintf(stderr, "Instruction the V60 cannot run at %06X (frame %llu)\n", address & 0xffffff,
		(unsigned long long)frames);
	print_recent_calls();
	exit(3);
}

static uint8_t *blocks_run;

static void write_blocks_run(void)
{
	FILE *output = fopen("blocks_run.txt", "w");

	if (!output)
		return;
	for (uint32_t address = 0; address < 0x1000000u; address++)
		if (blocks_run[address >> 3] & (1u << (address & 7)))
			fprintf(output, "%06X\n", address);
	fclose(output);
}

void game_trace_block(uint32_t address)
{
	if (!blocks_run)
	{
		blocks_run = (uint8_t *)calloc(0x1000000u / 8, 1);
		if (!blocks_run)
			return;
		atexit(write_blocks_run);
	}
	address &= 0xffffff;
	blocks_run[address >> 3] |= (uint8_t)(1u << (address & 7));
}

/* --trace: the calls so far, and the last 16 of them */
static uint64_t calls;
static uint32_t recent[16];

static void print_recent_calls(void)
{
	if (!calls)
		return;
	fprintf(stderr, "the last calls:");
	for (int index = 0; index < 16; index++)
		fprintf(stderr, " %06X", recent[(calls + index) % 16]);
	fprintf(stderr, "\n");
}

void game_trace(uint32_t address)
{
	/* the first calls one by one, then every millionth with the last few before it */
	recent[calls % 16] = address;
	calls++;
	if (calls <= 20000)
		fprintf(stderr, "call %06X frame %llu\n", address, (unsigned long long)frames);
	else if (calls % 1000000 == 0)
	{
		fprintf(stderr, "call %llu frame %llu, the last ones:", (unsigned long long)calls, (unsigned long long)frames);
		for (int index = 0; index < 16; index++)
			fprintf(stderr, " %06X", recent[(calls + index) % 16]);
		fprintf(stderr, "\n");
	}
}

/* ---- MOVCU / MOVCFU / MOVCD (op7a.hxx opMOVSTRUB/UH/DB/DH with bStop = 0) ---- */

static uint32_t read_element(uint32_t address, uint32_t size)
{
	return size == 1 ? mem_read8(address) : mem_read16(address);
}

static void write_element(uint32_t address, uint32_t value, uint32_t size)
{
	if (size == 1)
		mem_write8(address, (uint8_t)value);
	else
		mem_write16(address, (uint16_t)value);
}

static void move_string_in_place(uint32_t source, uint32_t source_length, uint32_t dest, uint32_t dest_length,
                                 uint32_t element_size, uint32_t fill_rest, uint32_t downward, uint32_t fill,
                                 uint32_t *dest_end, uint32_t *source_end)
{
	const uint32_t count = source_length < dest_length ? source_length : dest_length;
	const uint32_t step = element_size;
	uint32_t i;

	if (!downward)
	{
		for (i = 0; i < count; i++)
			write_element(dest + i * step, read_element(source + i * step, element_size), element_size);
		*source_end = source + i * step;
		*dest_end = dest + i * step;
		if (fill_rest && source_length < dest_length)
		{
			for (; i < dest_length; i++)
				write_element(dest + i * step, fill, element_size);
			*dest_end = dest + i * step;
		}
		return;
	}

	for (i = 0; i < count; i++)
		write_element(dest + (count - i - 1) * step, read_element(source + (count - i - 1) * step, element_size), element_size);
	*source_end = source + (source_length - i - 1) * step;
	*dest_end = dest + (dest_length - i - 1) * step;
	if (fill_rest && source_length < dest_length)
	{
		/* MAME's byte and halfword versions differ here; the byte one offsets by the copied count */
		for (; i < dest_length; i++)
		{
			if (element_size == 1)
				write_element(dest + count + (dest_length - i - 1), fill, 1);
			else
				write_element(dest + (dest_length - i - 1) * step, fill, 2);
		}
		*dest_end = dest + (dest_length - i - 1) * step;
	}
}

void move_string(uint32_t source, uint32_t source_length, uint32_t dest, uint32_t dest_length, uint32_t element_size,
                 uint32_t fill_rest, uint32_t downward, uint32_t fill, uint32_t *dest_end, uint32_t *source_end)
{
	WINDOW_BEGIN();
	move_string_in_place(source, source_length, dest, dest_length, element_size, fill_rest, downward, fill,
		dest_end, source_end);
	WINDOW_END();
}

void move_bytes(uint32_t dest, uint32_t source, uint32_t count)
{
	uint32_t dest_end, source_end;

	move_string(source, count, dest, count, 1, 0, 0, 0, &dest_end, &source_end);
}

void move_halfwords(uint32_t dest, uint32_t source, uint32_t count)
{
	uint32_t dest_end, source_end;

	move_string(source, count, dest, count, 2, 0, 0, 0, &dest_end, &source_end);
}

void move_bytes_backward(uint32_t dest, uint32_t source, uint32_t count)
{
	uint32_t dest_end, source_end;

	move_string(source, count, dest, count, 1, 0, 1, 0, &dest_end, &source_end);
}

void move_halfwords_backward(uint32_t dest, uint32_t source, uint32_t count)
{
	uint32_t dest_end, source_end;

	move_string(source, count, dest, count, 2, 0, 1, 0, &dest_end, &source_end);
}

uint32_t set_bytes(uint32_t dest, uint32_t count, uint32_t value)
{
	uint32_t dest_end, source_end;

	move_string(0, 0, dest, count, 1, 1, 0, value, &dest_end, &source_end);
	return dest + count;
}

uint32_t set_halfwords(uint32_t dest, uint32_t count, uint32_t value)
{
	uint32_t dest_end, source_end;

	move_string(0, 0, dest, count, 2, 1, 0, value, &dest_end, &source_end);
	return dest + 2 * count;
}

/* ---- the string moves out of the program's data ---- */

/* 'count' values of 'width' bytes of a table, each one whole at its place from 'dest' (game/support.h) */
static uint32_t copy_values(uint32_t dest, const void *table, uint32_t width, uint32_t count, int backward)
{
	const uint8_t *values = (const uint8_t *)table;

	WINDOW_BEGIN();
	for (uint32_t number = 0; number < count; number++)
	{
		const uint32_t place = (backward ? count - number - 1 : number) * width;
		const void *value = values + place;

		if (width == 1)
			mem_write8(dest + place, *(const uint8_t *)value);
		else if (width == 2)
			mem_write16(dest + place, *(const uint16_t *)value);
		else
			mem_write32(dest + place, *(const uint32_t *)value);
	}
	WINDOW_END();
	return dest + count * width;
}

uint32_t copy_table_bytes(uint32_t dest, const uint8_t *table, uint32_t count)
{
	return copy_values(dest, table, sizeof(*table), count, 0);
}

uint32_t copy_table_halfwords(uint32_t dest, const uint16_t *table, uint32_t count)
{
	return copy_values(dest, table, sizeof(*table), count, 0);
}

uint32_t copy_table_signed_halfwords(uint32_t dest, const int16_t *table, uint32_t count)
{
	return copy_values(dest, table, sizeof(*table), count, 0);
}

uint32_t copy_table_words(uint32_t dest, const uint32_t *table, uint32_t count)
{
	return copy_values(dest, table, sizeof(*table), count, 0);
}

void copy_table_backward(uint32_t dest, const uint16_t *table, uint32_t count)
{
	copy_values(dest, table, sizeof(*table), count, 1);
}

/* ---- MOVBSD / MOVBSU (op7a.hxx) ---- */

static void move_bits_down_in_place(uint32_t source, uint32_t source_offset, uint32_t dest, uint32_t dest_offset, uint32_t length,
                    uint32_t *dest_end, uint32_t *source_end)
{
	uint8_t source_data;
	uint8_t dest_data;

	source_offset += length - 1;
	dest_offset += length - 1;
	source += source_offset / 8;
	dest += dest_offset / 8;
	source_offset &= 7;
	dest_offset &= 7;
	source_data = mem_read8(source);
	dest_data = mem_read8(dest);
	for (uint32_t i = 0; i < length; i++)
	{
		*source_end = source;
		*dest_end = dest;
		dest_data &= (uint8_t)~(1u << dest_offset);
		dest_data |= (uint8_t)(((source_data >> source_offset) & 1) << dest_offset);
		if (source_offset == 0)
		{
			source_offset = 8;
			source--;
			source_data = mem_read8(source);
		}
		if (dest_offset == 0)
		{
			mem_write8(dest, dest_data);
			dest_offset = 8;
			dest--;
			dest_data = mem_read8(dest);
		}
		source_offset--;
		dest_offset--;
	}
	if (dest_offset != 7)
		mem_write8(dest, dest_data);
}

static void move_bits_up_in_place(uint32_t source, uint32_t source_offset, uint32_t dest, uint32_t dest_offset, uint32_t length,
                  uint32_t *dest_end, uint32_t *source_end)
{
	uint8_t source_data;
	uint8_t dest_data;

	source += source_offset / 8;
	dest += dest_offset / 8;
	source_offset &= 7;
	dest_offset &= 7;
	source_data = mem_read8(source);
	dest_data = mem_read8(dest);
	for (uint32_t i = 0; i < length; i++)
	{
		*source_end = source;
		*dest_end = dest;
		dest_data &= (uint8_t)~(1u << dest_offset);
		dest_data |= (uint8_t)(((source_data >> source_offset) & 1) << dest_offset);
		source_offset++;
		dest_offset++;
		if (source_offset == 8)
		{
			source_offset = 0;
			source++;
			source_data = mem_read8(source);
		}
		if (dest_offset == 8)
		{
			mem_write8(dest, dest_data);
			dest_offset = 0;
			dest++;
			dest_data = mem_read8(dest);
		}
	}
	if (dest_offset != 0)
		mem_write8(dest, dest_data);
}

void move_bits_down(uint32_t source, uint32_t source_offset, uint32_t dest, uint32_t dest_offset, uint32_t length,
                    uint32_t *dest_end, uint32_t *source_end)
{
	WINDOW_BEGIN();
	move_bits_down_in_place(source, source_offset, dest, dest_offset, length, dest_end, source_end);
	WINDOW_END();
}

void move_bits_up(uint32_t source, uint32_t source_offset, uint32_t dest, uint32_t dest_offset, uint32_t length,
                  uint32_t *dest_end, uint32_t *source_end)
{
	WINDOW_BEGIN();
	move_bits_up_in_place(source, source_offset, dest, dest_offset, length, dest_end, source_end);
	WINDOW_END();
}

/* ---- SCH0BSU / SCH1BSU (op7a.hxx, opSCHBS) ---- */

static uint32_t search_bits_up_in_place(uint32_t address, uint32_t offset, uint32_t length, uint32_t bit,
                                        uint32_t *work)
{
	uint8_t data;
	uint32_t count;

	address += offset / 8;
	data = mem_read8(address);
	offset &= 7;
	for (count = 0; count < length; count++)
	{
		*work = address;
		if (((data >> offset) & 1u) == bit)
			break;
		offset++;
		if (offset == 8)
		{
			offset = 0;
			address++;
			data = mem_read8(address);
		}
	}
	return count;
}

uint32_t search_bits_up(uint32_t address, uint32_t offset, uint32_t length, uint32_t bit, uint32_t *work)
{
	uint32_t result;

	WINDOW_BEGIN();
	result = search_bits_up_in_place(address, offset, length, bit, work);
	WINDOW_END();
	return result;
}

/* ---- DIVX / DIVUX ---- */

static void division_by_zero(void)
{
	fprintf(stderr, "V60 division by zero (frame %llu)\n", (unsigned long long)frames);
	exit(3);
}

void divx_pair(uint32_t divisor, uint32_t *low, uint32_t *high)
{
	const int64_t dividend = (int64_t)(((uint64_t)*high << 32) | *low);
	const int32_t by = (int32_t)divisor;

	if (by == 0)
		division_by_zero();
	*low = (uint32_t)(int32_t)(dividend / by);
	*high = (uint32_t)(int32_t)(dividend % by);
}

void divux_pair(uint32_t divisor, uint32_t *low, uint32_t *high)
{
	const uint64_t dividend = ((uint64_t)*high << 32) | *low;

	if (divisor == 0)
		division_by_zero();
	*low = (uint32_t)(dividend / divisor);
	*high = (uint32_t)(dividend % divisor);
}

/* ---- the program as a port runs it (s32/program.h) ---- */

void program_reset(void)
{
	for (int number = 0; number < PRIVILEGED; number++)
		privileged[number] = 0;
	privileged[9] = 0x00006000;     /* PIR */
	privileged[7] = 0x00000070;     /* SYCW */
	privileged[8] = 0x0000e000;     /* TKCW */
	privileged[15] = 0x0000f002;    /* PSW2 */
	psw = PSW_IS;
	irq_line = false;
	frames = 0;
	interrupts = 0;
#if SONIC_CODE_NUMBERS
	interrupt_table = NULL;
#endif
#if SONIC_HOST_WORLD
	world_clear();
	world_ram_depth = 0;
#endif
#if SONIC_ASSET_TABLES
	game_tables_attach();    /* (s32_init has the program's image by now) */
#endif
#ifdef SONIC_VIDEO_NATIVE
	/* (after s32_init: the board's video is not the game's) */
	video_native_attach();
#endif
}

void program_run(void)
{
	game_entry();
}

void program_irq_line(bool asserted)
{
	irq_line = asserted;
}

uint64_t program_frames(void)
{
	return frames;
}

uint32_t program_interrupts(void)
{
	return interrupts;
}
