/**
 *    Name:        byte_order.c
 *    Description: where each byte of the work RAM and of the RAM the sound program shares is in the V60's
 *                 order (s32/byte_order.h), from every read and write the C makes
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Built with S32_BYTE_ORDER_CHECK only; OutRunners' runtime/src/byte_order.c, which says how a byte's place
 *    follows what the C does. The compiler's calls are ThreadSanitizer's (-fsanitize=thread on the decompiled
 *    C), one before every read and every write with its address and width; its library is not linked.
 *
 *    S32_BYTE_ORDER_WATCH=ADDRESS (hexadecimal, of the work RAM or of the sound board's RAM as the V60 sees it)
 *    says on stderr how each write over that byte placed it, and from where in the program it came
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "s32/byte_order.h"
#include "s32/machine.h"

#define WIDEST 8       /* the widest value: wider writes are blocks of bytes */
#define READS 4        /* the reads kept: a copy's write comes right after its read, or a few after (reads put
                          together before their writes); further back a value's bytes are like a read's by chance */
#define SAVED 1024     /* the reads kept by where they read, the last one before a write there */

struct read
{
	const uint8_t *place;
	size_t width;
	uint8_t bytes[WIDEST];
	int8_t places[WIDEST];
	int written;    /* (a saved read: written over since) */
};

static int8_t work_places[S32_WORK_RAM_SIZE];
static int8_t shared_places[S32_SHARED_RAM_SIZE];
static uint8_t work_image[S32_WORK_RAM_SIZE];
static uint8_t shared_image[S32_SHARED_RAM_SIZE];

static struct read reads[READS];
static unsigned next_read;
static struct read saved[SAVED];
static const uint8_t *written;    /* the write the compiler's last call came before, not settled yet */
static size_t written_width;
static const void *written_by;    /* where in the program that call came from */
static int blocks_said;
static int watching = -1;         /* S32_BYTE_ORDER_WATCH: 0 none, 1 an address (watched) */
static uint32_t watched;
static const struct read *copied; /* the read a write was taken to copy, for watch() */
static unsigned copied_back;
static const uint8_t *range_read_at;    /* the last read wider than WIDEST: its address and size, for a copy's write */
static size_t range_read_size;

/* The program's image (game/data_order.h): for each byte of a value of 2 or 4 bytes, width << 4 | its place in
   it; 0, a byte. Empty without the map (SONIC_DATA_ORDER_CHECK, or a big-endian host) */
static uint8_t program_values[S32_PROGRAM_SIZE];
static int8_t program_places[S32_PROGRAM_SIZE];    /* (its places, as the memories' below) */
static uint8_t program_said[S32_PROGRAM_SIZE / 8];
static int program_mapped;
static unsigned long long program_wrong;

static void program_total(void)
{
	fprintf(stderr, "data order: %llu reads of the program's data at another width than the map's\n", program_wrong);
}

void s32_order_program(uint32_t offset, uint32_t count, unsigned width)
{
	if (!program_mapped)
	{
		program_mapped = 1;
		atexit(program_total);
	}
	for (uint32_t at = offset; at < offset + count * width && at < S32_PROGRAM_SIZE; at++)
	{
		const unsigned index = (at - offset) % width;

		program_values[at] = (uint8_t)(width << 4 | index);
		if (S32_HOST_BIG_ENDIAN)
			program_places[at] = (int8_t)((int)width - 1 - 2 * (int)index);
	}
}

/* a read of 'width' bytes of the image at 'at': right when they are one value of the map, or one byte */
static void program_read(size_t at, size_t width, const void *by)
{
	int right;

	if (!program_mapped || at >= S32_PROGRAM_SIZE || width > 4 || at + width > S32_PROGRAM_SIZE)
		return;
	if (width == 1)
		right = !program_values[at];
	else
	{
		right = 1;
		for (size_t index = 0; index < width; index++)
			right = right && program_values[at + index] == (width << 4 | index);
	}
	if (right)
		return;
	program_wrong++;
	if (program_said[at / 8] & 1u << at % 8)
		return;
	program_said[at / 8] |= (uint8_t)(1u << at % 8);
	fprintf(stderr, "data order: frame %llu, %u bytes read at %06X, the map has", (unsigned long long)s32_board.frame,
		(unsigned)width, (unsigned)at);
	for (size_t index = 0; index < width; index++)
		fprintf(stderr, " %u:%u", program_values[at + index] ? program_values[at + index] >> 4 : 1,
			program_values[at + index] & 15);
	fprintf(stderr, " (from %p)\n", by);
}

/* the places of the bytes at 'place', when all 'width' of them are in one of the two memories; with 'memory'
   the places of the whole memory and 'size' its size */
static int8_t *places_of(const void *place, size_t width, int8_t **memory, size_t *size)
{
	const uintptr_t at = (uintptr_t)place;
	const uintptr_t work = (uintptr_t)s32_board.work_ram;
	const uintptr_t shared = (uintptr_t)s32_board.shared_ram;

	if (at >= work && at - work + width <= S32_WORK_RAM_SIZE)
	{
		*memory = work_places;
		*size = S32_WORK_RAM_SIZE;
		return &work_places[at - work];
	}
	if (at >= shared && at - shared + width <= S32_SHARED_RAM_SIZE)
	{
		*memory = shared_places;
		*size = S32_SHARED_RAM_SIZE;
		return &shared_places[at - shared];
	}
	{
		const uintptr_t program = (uintptr_t)s32_board.program;

		/* (only ever a read's or a copy's source) */
		if (program_mapped && program && at >= program && at - program + width <= S32_PROGRAM_SIZE)
		{
			*memory = program_places;
			*size = S32_PROGRAM_SIZE;
			return &program_places[at - program];
		}
	}
	return NULL;
}

/* a value of 'width' bytes in the host's order: on a big-endian processor its first byte is the V60's last */
static void value_places(int8_t *places, size_t width)
{
	for (size_t index = 0; index < width; index++)
		places[index] = S32_HOST_BIG_ENDIAN ? (int8_t)((int)width - 1 - 2 * (int)index) : 0;
}

/* true when 'places' keep each of 'width' bytes inside them: one value, or bytes of their own */
static int whole(const int8_t *places, size_t width)
{
	for (size_t index = 0; index < width; index++)
		if ((int)index + places[index] < 0 || (int)index + places[index] >= (int)width)
			return 0;
	return 1;
}

static void watch(const int8_t *memory, const int8_t *places, size_t width, const int8_t *new_places,
                  const char *how, const void *by)
{
	const uint32_t base = memory == work_places ? 0x200000u : 0x700000u;
	const uint32_t address = base + (uint32_t)(places - memory);

	if (watching < 0)
	{
		const char *text = getenv("S32_BYTE_ORDER_WATCH");
		watching = text && *text;
		watched = watching ? (uint32_t)strtoul(text, NULL, 16) : 0;
	}
	if (!watching || watched < address || watched >= address + width)
		return;
	fprintf(stderr, "byte order: frame %llu, %u bytes at %06X %s (from %p)", (unsigned long long)s32_board.frame,
		(unsigned)width, (unsigned)address, how, by);
	if (copied)
	{
		const uintptr_t from = (uintptr_t)copied->place;
		const uintptr_t work = (uintptr_t)s32_board.work_ram;
		fprintf(stderr, " read %u reads back at %06X", copied_back, (unsigned)(from - work < S32_WORK_RAM_SIZE
			? 0x200000u + (from - work) : 0x700000u + (from - (uintptr_t)s32_board.shared_ram)));
	}
	fprintf(stderr, ":");
	for (size_t index = 0; index < width; index++)
		fprintf(stderr, " %+d", new_places[index]);
	fprintf(stderr, "\n");
}

/* 'width' bytes at 'places' (of 'memory', 'size' bytes) take 'new_places': the bytes of a value they leave
   become bytes of their own */
static void place(int8_t *memory, size_t size, int8_t *places, size_t width, const int8_t *new_places,
                  const char *how, const void *by)
{
	const size_t first = (size_t)(places - memory);

	watch(memory, places, width, new_places, how, by);
	for (size_t index = 0; index < width; index++)
	{
		const ptrdiff_t old = (ptrdiff_t)(first + index) + places[index];
		const ptrdiff_t now = (ptrdiff_t)(first + index) + new_places[index];
		if (old != now && (old < (ptrdiff_t)first || old >= (ptrdiff_t)(first + width)) && old >= 0
			&& (size_t)old < size && old + memory[old] == (ptrdiff_t)(first + index))
			memory[old] = 0;
	}
	memmove(places, new_places, width);
}

/* a write at 'at' other than the bytes read there put back */
static void saved_written(const uint8_t *at)
{
	struct read *before = &saved[((uintptr_t)at >> 1) % SAVED];
	if (before->place == at)
		before->written = 1;
}

/* the per-chunk place transfer of a move: 'size' bytes from 'from_places' (or all-zero when NULL) to
   'to_places', in the memory 'to_memory' of 'to_size' bytes */
static void move_places(int8_t *to_memory, size_t to_size, int8_t *to_places,
                        const int8_t *from_places, size_t size, const char *how, const void *by)
{
	for (size_t index = 0; index < size; index += WIDEST)
	{
		const size_t part = size - index < WIDEST ? size - index : WIDEST;
		int8_t moved[WIDEST];
		if (from_places)
			memcpy(moved, from_places + index, part);
		else
			memset(moved, 0, part);
		place(to_memory, to_size, to_places + index, part, moved, how, by);
	}
}

static void settle(void)
{
	const uint8_t *at = written;
	const size_t width = written_width;
	int8_t *memory, *places;
	int8_t new_places[WIDEST];
	size_t size;

	written = NULL;
	if (!at || !(places = places_of(at, width, &memory, &size)))
		return;
	if (width > WIDEST)
	{
		/* a wide write that copies the range read right before it (the settings' backup copy, 60 bytes)
		   takes the read's places, as a board move does */
		if (range_read_at && range_read_size == width && memcmp(range_read_at, at, width) == 0)
		{
			int8_t *from_memory;
			size_t from_size;
			const int8_t *from_places = places_of(range_read_at, width, &from_memory, &from_size);
			move_places(memory, size, places, from_places, width, "as a range read's bytes", written_by);
			range_read_at = NULL;
			return;
		}
		if (!blocks_said++)
			fprintf(stderr, "byte order: a write of %u bytes at once, taken as bytes\n", (unsigned)width);
		move_places(memory, size, places, NULL, width, "as bytes", written_by);
		return;
	}
	/* a read narrower than the write after the one whose bytes it holds means the value was put together from
	   parts, whatever bytes it came out as: write_bookkeeping_credits' credits and coin units, two bytes, came
	   out as the bytes pulse_coin_meter had just read from a coin meter (two_players, frame 636); reads of the
	   write's width in between are two copies the compiler interleaved */
	for (unsigned back = 1; back <= READS; back++)
	{
		const struct read *read = &reads[(next_read - back) % READS];
		if (read->width < width)
			break;
		if (read->width == width && memcmp(read->bytes, at, width) == 0)
		{
			copied = read;
			copied_back = back;
			place(memory, size, places, width, read->places, "as a read's bytes", written_by);
			copied = NULL;
			saved_written(at);
			return;
		}
	}
	{
		struct read *before = &saved[((uintptr_t)at >> 1) % SAVED];
		if (before->place == at && before->width == width && before->written && memcmp(before->bytes, at, width) == 0)
		{
			copied = before;
			copied_back = 0;
			place(memory, size, places, width, before->places, "as the bytes read there before", written_by);
			copied = NULL;
			before->written = 0;
			return;
		}
	}
	value_places(new_places, width);
	place(memory, size, places, width, new_places, "as a value", written_by);
	saved_written(at);
}

void s32_order_loaded(const void *at, size_t width)
{
	int8_t *memory;
	const int8_t *places;
	struct read *read, *before;
	size_t size;

	if (width > WIDEST)
	{
		/* a structure's copy (game->eeprom.backup_settings = game->eeprom.settings): GCC reports the write's
		   range, then the read's, then copies with memcpy; a wide write of this width still pending is settled
		   at the next hook, after the copy, against this read */
		if (!written || written_width != width)
			settle();
		range_read_at = places_of(at, width, &memory, &size) ? at : NULL;
		range_read_size = width;
		return;
	}
	settle();
	if ((uintptr_t)at - (uintptr_t)s32_board.program < S32_PROGRAM_SIZE)
		program_read((size_t)((const uint8_t *)at - s32_board.program), width, __builtin_return_address(0));
	if (!(places = places_of(at, width, &memory, &size)))
		return;
	before = &saved[((uintptr_t)at >> 1) % SAVED];
	if (before->place != at || before->width != width || !before->written)
	{
		before->place = at;
		before->width = width;
		before->written = 0;
		memcpy(before->bytes, at, width);
		memcpy(before->places, places, width);
	}
	if (!whole(places, width))    /* (part of a wider value: copied elsewhere, it is not one) */
		return;
	read = &reads[next_read++ % READS];
	read->place = at;
	read->width = width;
	memcpy(read->bytes, at, width);
	memcpy(read->places, places, width);
}

void s32_order_stored(const void *at, size_t width)
{
	settle();
	written = at;
	written_width = width;
	written_by = __builtin_return_address(0);
	settle();
}

void s32_order_bytes(const void *at, size_t size)
{
	int8_t *memory, *places;
	int8_t none[WIDEST] = { 0 };
	size_t memory_size;

	settle();
	if (!(places = places_of(at, size, &memory, &memory_size)))
		return;
	for (size_t index = 0; index < size; index += WIDEST)
		place(memory, memory_size, places + index, size - index < WIDEST ? size - index : WIDEST, none, "as bytes",
			__builtin_return_address(0));
}

void s32_order_copied(const void *to, const void *from, size_t size)
{
	int8_t *memory, *places, *from_memory;
	const int8_t *from_places;
	size_t memory_size, from_size;

	settle();
	if (!(places = places_of(to, size, &memory, &memory_size)))
		return;
	from_places = places_of(from, size, &from_memory, &from_size);
	move_places(memory, memory_size, places, from_places, size, "copied", __builtin_return_address(0));
}

/* The bytes of the state's structures that a big-endian host's C orders the other way round (ram.h's unions under
   tools/core's memory.STATE_HOST_ORDER, the table it writes into projection.c): {offset in the work RAM, size},
   each one value in the V60's order, its bytes reversed. Without the setting there is no table */
extern const uint32_t s32_order_mirrored[][2] __attribute__((weak));
extern const uint32_t s32_order_mirrored_count __attribute__((weak));

/* the mirrored range that holds 'offset' of the work RAM, or NULL */
static const uint32_t *mirrored_at(size_t offset)
{
	if (!S32_HOST_BIG_ENDIAN || !&s32_order_mirrored_count)
		return NULL;
	for (uint32_t index = 0; index < s32_order_mirrored_count; index++)
		if (offset - s32_order_mirrored[index][0] < s32_order_mirrored[index][1])
			return s32_order_mirrored[index];
	return NULL;
}

size_t s32_order_byte(const uint8_t *memory, size_t offset)
{
	const int shared = memory == s32_board.shared_ram;
	const int8_t *places = shared ? shared_places : work_places;
	const size_t size = shared ? S32_SHARED_RAM_SIZE : S32_WORK_RAM_SIZE;
	const uint32_t *mirrored = shared ? NULL : mirrored_at(offset);

	if (mirrored)
		return mirrored[0] + mirrored[1] - 1 - (offset - mirrored[0]);
	settle();
	for (int away = -(WIDEST - 1); away < WIDEST; away++)
	{
		const size_t at = offset + (size_t)(ptrdiff_t)away;

		if (at < size && at + (size_t)(ptrdiff_t)places[at] == offset)
			return at;
	}
	return offset;
}

const uint8_t *s32_order_v70(const uint8_t *memory)
{
	const int8_t *places = memory == s32_board.shared_ram ? shared_places : work_places;
	uint8_t *image = memory == s32_board.shared_ram ? shared_image : work_image;
	const size_t size = memory == s32_board.shared_ram ? S32_SHARED_RAM_SIZE : S32_WORK_RAM_SIZE;

	settle();
	memcpy(image, memory, size);
	for (size_t at = 0; at < size; at++)
	{
		const size_t v70 = at + (size_t)(ptrdiff_t)places[at];
		if (v70 < size)
			image[v70] = memory[at];
	}
	if (S32_HOST_BIG_ENDIAN && memory != s32_board.shared_ram && &s32_order_mirrored_count)
		for (uint32_t index = 0; index < s32_order_mirrored_count; index++)
			for (uint32_t byte = 0; byte < s32_order_mirrored[index][1]; byte++)
				image[s32_order_mirrored[index][0] + byte] =
					memory[s32_order_mirrored[index][0] + s32_order_mirrored[index][1] - 1 - byte];
	return image;
}

/* ---- the compiler's calls ---- */

static void will_write(const void *at, size_t width, const void *by)
{
	settle();
	written = at;
	written_width = width;
	written_by = by;
}

#define BY __builtin_return_address(0)

void __tsan_init(void);
void __tsan_func_entry(void *caller);
void __tsan_func_exit(void);
void __tsan_read1(void *at);
void __tsan_read2(void *at);
void __tsan_read4(void *at);
void __tsan_read8(void *at);
void __tsan_read16(void *at);
void __tsan_unaligned_read2(void *at);
void __tsan_unaligned_read4(void *at);
void __tsan_unaligned_read8(void *at);
void __tsan_unaligned_read16(void *at);
void __tsan_read_range(void *at, size_t size);
void __tsan_write1(void *at);
void __tsan_write2(void *at);
void __tsan_write4(void *at);
void __tsan_write8(void *at);
void __tsan_write16(void *at);
void __tsan_unaligned_write2(void *at);
void __tsan_unaligned_write4(void *at);
void __tsan_unaligned_write8(void *at);
void __tsan_unaligned_write16(void *at);
void __tsan_write_range(void *at, size_t size);

void __tsan_init(void) {}
void __tsan_func_entry(void *caller) { (void)caller; }
void __tsan_func_exit(void) {}
void __tsan_read1(void *at) { s32_order_loaded(at, 1); }
void __tsan_read2(void *at) { s32_order_loaded(at, 2); }
void __tsan_read4(void *at) { s32_order_loaded(at, 4); }
void __tsan_read8(void *at) { s32_order_loaded(at, 8); }
void __tsan_read16(void *at) { s32_order_loaded(at, 16); }
void __tsan_unaligned_read2(void *at) { s32_order_loaded(at, 2); }
void __tsan_unaligned_read4(void *at) { s32_order_loaded(at, 4); }
void __tsan_unaligned_read8(void *at) { s32_order_loaded(at, 8); }
void __tsan_unaligned_read16(void *at) { s32_order_loaded(at, 16); }
void __tsan_read_range(void *at, size_t size) { s32_order_loaded(at, size); }
void __tsan_write1(void *at) { will_write(at, 1, BY); }
void __tsan_write2(void *at) { will_write(at, 2, BY); }
void __tsan_write4(void *at) { will_write(at, 4, BY); }
void __tsan_write8(void *at) { will_write(at, 8, BY); }
void __tsan_write16(void *at) { will_write(at, 16, BY); }
void __tsan_unaligned_write2(void *at) { will_write(at, 2, BY); }
void __tsan_unaligned_write4(void *at) { will_write(at, 4, BY); }
void __tsan_unaligned_write8(void *at) { will_write(at, 8, BY); }
void __tsan_unaligned_write16(void *at) { will_write(at, 16, BY); }
void __tsan_write_range(void *at, size_t size) { will_write(at, size, BY); }
