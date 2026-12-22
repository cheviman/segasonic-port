/**
 *    Name:        arcade/board_memory_tests.c
 *    Description: the test mode's RAM tests of the board's chips (work, video, sprite, palette and sound RAM): they test the board
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Saves work RAM 0x200000-0x20FFFF in video RAM, fills it with ram_test_patterns and checks it
   (test_work_ram_verify, which copies it back). */
void test_work_ram(void)
{
	world_ram_begin();
	uint32_t bytes_left = 0, passes_left = 0, pattern_index = 0, ram_cursor = 0;
	const uint8_t *pattern = NULL;

	move_bytes(VIDEO_RAM, WORK_RAM, 0x10000u);
	ram_cursor = WORK_RAM;
	passes_left = 0x42u;
	do
	{
		pattern_index = 4u;
		do
		{
			pattern = rom_pointer(ram_test_patterns[pattern_index]);
			bytes_left = 0xF9u;
			do
			{
				mem_write8(ram_cursor, program_byte_at(&(pattern[0])));
				pattern++;
				ram_cursor++;
				if ((int32_t)ram_cursor >= 0x210000)
				{
					test_work_ram_verify();
					world_ram_end();
					return;
				}
				bytes_left--;
			} while (bytes_left != 0u);
			pattern_index--;
		} while (pattern_index != 0u);
		passes_left--;
	} while (passes_left != 0u);
	test_work_ram_verify();
	world_ram_end();
}

/* Compares work RAM with the patterns test_work_ram wrote: a wrong byte sets 0x20 (even address) or 0x40
   (odd) in memory_test_video_word, the saved copy of memory_test_errors, so the bits land in
   memory_test_errors when work RAM is then copied back from video RAM. */
void test_work_ram_verify(void)
{
	world_ram_begin();
	uint32_t bytes_left = 0, passes_left = 0, pattern_index = 0, ram_cursor = 0;
	const uint8_t *pattern = NULL;
	uint8_t expected = 0, actual = 0;

	ram_cursor = WORK_RAM;
	passes_left = 0x42u;
	do
	{
		pattern_index = 4u;
		do
		{
			pattern = rom_pointer(ram_test_patterns[pattern_index]);
			bytes_left = 0xF9u;
			do
			{
				expected = program_byte_at(&(pattern[0]));
				actual = mem_read8(ram_cursor);
				pattern++;
				ram_cursor++;
				if (actual != expected)
				{
					if ((ram_cursor & 1u) != 0u)
						io_write32(memory_test_video_word, io_read32(memory_test_video_word) | 0x20u);
					else
						io_write32(memory_test_video_word, io_read32(memory_test_video_word) | 0x40u);
				}
				if ((int32_t)ram_cursor >= 0x210000)
				{
					move_bytes(WORK_RAM, VIDEO_RAM, 0x10000u);
					world_ram_end();
					return;
				}
				bytes_left--;
			} while (bytes_left != 0u);
			pattern_index--;
		} while (pattern_index != 0u);
		passes_left--;
	} while (passes_left != 0u);
	move_bytes(WORK_RAM, VIDEO_RAM, 0x10000u);
	world_ram_end();
}

/* Fills video RAM 0x300000-0x31FFFF with ram_test_patterns, then test_video_ram_verify. */
void test_video_ram(void)
{
	uint32_t bytes_left = 0, passes_left = 0, pattern_index = 0, ram_cursor = 0;
	const uint8_t *pattern = NULL;

	ram_cursor = VIDEO_RAM;
	passes_left = 0x84u;
	do
	{
		pattern_index = 4u;
		do
		{
			pattern = rom_pointer(ram_test_patterns[pattern_index]);
			bytes_left = 0xF9u;
			do
			{
				mem_write8(ram_cursor, program_byte_at(&(pattern[0])));
				ram_cursor++;
				pattern++;
				if ((int32_t)ram_cursor >= 0x320000)
				{
					test_video_ram_verify();
					return;
				}
				bytes_left--;
			} while (bytes_left != 0u);
			pattern_index--;
		} while (pattern_index != 0u);
		passes_left--;
	} while (passes_left != 0u);
	test_video_ram_verify();
}

/* Compares video RAM 0x300000-0x31FFFF with the patterns: a wrong byte at an even address sets
   memory_test_errors 0x10000 (low nibble) or 0x8000 (high nibble), and any wrong byte, even ones too,
   sets 0x4000 or 0x2000. */
void test_video_ram_verify(void)
{
	uint32_t bytes_left = 0, passes_left = 0, pattern_index = 0, ram_cursor = 0;
	const uint8_t *pattern = NULL;
	uint8_t expected = 0, actual = 0;

	ram_cursor = VIDEO_RAM;
	passes_left = 0x84u;
	do
	{
		pattern_index = 4u;
		do
		{
			pattern = rom_pointer(ram_test_patterns[pattern_index]);
			bytes_left = 0xF9u;
			do
			{
				expected = program_byte_at(&(pattern[0]));
				actual = mem_read8(ram_cursor);
				ram_cursor++;
				pattern++;
				if (actual != expected)
				{
					if ((ram_cursor & 1u) != 0u)
					{
						if ((mem_read8(ram_cursor - 1u) & 0xFu) != (program_byte_at(&(pattern[-1])) & 0xFu))
							game->memory_test_errors |= 0x10000u;
						if ((mem_read8(ram_cursor - 1u) & ~0xFu) != (program_byte_at(&(pattern[-1])) & ~0xFu))
							game->memory_test_errors |= 0x8000u;
					}
					if ((mem_read8(ram_cursor - 1u) & 0xFu) != (program_byte_at(&(pattern[-1])) & 0xFu))
						game->memory_test_errors |= 0x4000u;
					if ((mem_read8(ram_cursor - 1u) & ~0xFu) != (program_byte_at(&(pattern[-1])) & ~0xFu))
						game->memory_test_errors |= 0x2000u;
				}
				if ((int32_t)ram_cursor >= 0x320000)
					return;
				bytes_left--;
			} while (bytes_left != 0u);
			pattern_index--;
		} while (pattern_index != 0u);
		passes_left--;
	} while (passes_left != 0u);
}

/* Fills sprite RAM 0x400000-0x41FFFF with ram_test_patterns, then test_sprite_ram_verify. */
void test_sprite_ram(void)
{
	uint32_t bytes_left = 0, passes_left = 0, pattern_index = 0, ram_cursor = 0;
	const uint8_t *pattern = NULL;

	ram_cursor = SPRITE_RAM;
	passes_left = 0x84u;
	do
	{
		pattern_index = 4u;
		do
		{
			pattern = rom_pointer(ram_test_patterns[pattern_index]);
			bytes_left = 0xF9u;
			do
			{
				mem_write8(ram_cursor, program_byte_at(&(pattern[0])));
				ram_cursor++;
				pattern++;
				if ((int32_t)ram_cursor >= 0x420000)
				{
					test_sprite_ram_verify();
					return;
				}
				bytes_left--;
			} while (bytes_left != 0u);
			pattern_index--;
		} while (pattern_index != 0u);
		passes_left--;
	} while (passes_left != 0u);
	test_sprite_ram_verify();
}

/* Compares sprite RAM 0x400000-0x41FFFF with the patterns: a wrong byte at an even address sets
   memory_test_errors 0x1000 (low nibble) or 0x800 (high nibble), and any wrong byte, even ones too, sets
   0x400 or 0x200. */
void test_sprite_ram_verify(void)
{
	uint32_t bytes_left = 0, passes_left = 0, pattern_index = 0, ram_cursor = 0;
	const uint8_t *pattern = NULL;
	uint8_t expected = 0, actual = 0;

	ram_cursor = SPRITE_RAM;
	passes_left = 0x84u;
	do
	{
		pattern_index = 4u;
		do
		{
			pattern = rom_pointer(ram_test_patterns[pattern_index]);
			bytes_left = 0xF9u;
			do
			{
				expected = program_byte_at(&(pattern[0]));
				actual = mem_read8(ram_cursor);
				ram_cursor++;
				pattern++;
				if (actual != expected)
				{
					if ((ram_cursor & 1u) != 0u)
					{
						if ((mem_read8(ram_cursor - 1u) & 0xFu) != (program_byte_at(&(pattern[-1])) & 0xFu))
							game->memory_test_errors |= 0x1000u;
						if ((mem_read8(ram_cursor - 1u) & ~0xFu) != (program_byte_at(&(pattern[-1])) & ~0xFu))
							game->memory_test_errors |= 0x800u;
					}
					if ((mem_read8(ram_cursor - 1u) & 0xFu) != (program_byte_at(&(pattern[-1])) & 0xFu))
						game->memory_test_errors |= 0x400u;
					if ((mem_read8(ram_cursor - 1u) & ~0xFu) != (program_byte_at(&(pattern[-1])) & ~0xFu))
						game->memory_test_errors |= 0x200u;
				}
				if ((int32_t)ram_cursor >= 0x420000)
					return;
				bytes_left--;
			} while (bytes_left != 0u);
			pattern_index--;
		} while (pattern_index != 0u);
		passes_left--;
	} while (passes_left != 0u);
}

/* Fills palette RAM from 0x600000 with ram_test_patterns, then test_palette_ram_verify_first_half. The 8
   passes of 4 * 0xF9 words end at 0x603E40, so its exit at 0x604000 is never taken and 0x603E40-0x603FFF
   goes untested (0x607E40-0x607FFF likewise in the second half). */
void test_palette_ram(void)
{
	uint32_t halfwords_left = 0, passes_left = 0, pattern_index = 0, ram_cursor = 0;
	const uint16_t *pattern = NULL;

	ram_cursor = PALETTE_RAM;
	passes_left = 8u;
	do
	{
		pattern_index = 4u;
		do
		{
			pattern = rom_pointer(ram_test_patterns[pattern_index]);
			halfwords_left = 0xF9u;
			do
			{
				mem_write16(ram_cursor, pattern[0]);
				ram_cursor += 2u;
				pattern++;
				if ((int32_t)ram_cursor >= 0x604000)
				{
					test_palette_ram_verify_first_half();
					return;
				}
				halfwords_left--;
			} while (halfwords_left != 0u);
			pattern_index--;
		} while (pattern_index != 0u);
		passes_left--;
	} while (passes_left != 0u);
	test_palette_ram_verify_first_half();
}

/* Compares palette RAM from 0x600000 (up to 0x603E40, as filled) with the patterns: a wrong low byte
   sets memory_test_errors 0x100, a wrong high byte 0x80; then test_palette_ram_fill_second_half. */
void test_palette_ram_verify_first_half(void)
{
	uint32_t halfwords_left = 0, passes_left = 0, pattern_index = 0, ram_cursor = 0;
	const uint16_t *pattern = NULL;
	uint16_t expected_first = 0, actual_first = 0;

	ram_cursor = PALETTE_RAM;
	passes_left = 8u;
	do
	{
		pattern_index = 4u;
		do
		{
			pattern = rom_pointer(ram_test_patterns[pattern_index]);
			halfwords_left = 0xF9u;
			do
			{
				expected_first = pattern[0];
				actual_first = mem_read16(ram_cursor);
				ram_cursor += 2u;
				pattern++;
				if (actual_first != expected_first)
				{
					if ((mem_read16(ram_cursor - 2u) & 0xFFu) != (pattern[-1] & 0xFFu))
						game->memory_test_errors |= 0x100u;
					if ((mem_read16(ram_cursor - 2u) & ~0xFFu) != (pattern[-1] & ~0xFFu))
						game->memory_test_errors |= 0x80u;
				}
				if ((int32_t)ram_cursor >= 0x604000)
				{
					test_palette_ram_fill_second_half();
					return;
				}
				halfwords_left--;
			} while (halfwords_left != 0u);
			pattern_index--;
		} while (pattern_index != 0u);
		passes_left--;
	} while (passes_left != 0u);
	test_palette_ram_fill_second_half();
}

/* Fills palette RAM from 0x604000 with the patterns (8 passes, up to 0x607E40), then
   test_palette_ram_verify_second_half. */
void test_palette_ram_fill_second_half(void)
{
	uint32_t halfwords_left = 0, passes_left = 0, pattern_index = 0, ram_cursor = 0;
	const uint16_t *pattern = NULL;

	ram_cursor = PALETTE_RAM + 0x4000u;
	passes_left = 8u;
	do
	{
		pattern_index = 4u;
		do
		{
			pattern = rom_pointer(ram_test_patterns[pattern_index]);
			halfwords_left = 0xF9u;
			do
			{
				mem_write16(ram_cursor, pattern[0]);
				ram_cursor += 2u;
				pattern++;
				if ((int32_t)ram_cursor >= 0x608000)
				{
					test_palette_ram_verify_second_half();
					return;
				}
				halfwords_left--;
			} while (halfwords_left != 0u);
			pattern_index--;
		} while (pattern_index != 0u);
		passes_left--;
	} while (passes_left != 0u);
	test_palette_ram_verify_second_half();
}

/* Compares palette RAM from 0x604000 (up to 0x607E40, as filled) with the patterns: a wrong low byte
   sets memory_test_errors 0x40000, a wrong high byte 0x20000. */
void test_palette_ram_verify_second_half(void)
{
	uint32_t halfwords_left = 0, passes_left = 0, pattern_index = 0, ram_cursor = 0;
	const uint16_t *pattern = NULL;
	uint16_t expected_second = 0, actual_second = 0;

	ram_cursor = PALETTE_RAM + 0x4000u;
	passes_left = 8u;
	do
	{
		pattern_index = 4u;
		do
		{
			pattern = rom_pointer(ram_test_patterns[pattern_index]);
			halfwords_left = 0xF9u;
			do
			{
				expected_second = pattern[0];
				actual_second = mem_read16(ram_cursor);
				ram_cursor += 2u;
				pattern++;
				if (actual_second != expected_second)
				{
					if ((mem_read16(ram_cursor - 2u) & 0xFFu) != (pattern[-1] & 0xFFu))
						game->memory_test_errors |= 0x40000u;
					if ((mem_read16(ram_cursor - 2u) & ~0xFFu) != (pattern[-1] & ~0xFFu))
						game->memory_test_errors |= 0x20000u;
				}
				if ((int32_t)ram_cursor >= 0x608000)
					return;
				halfwords_left--;
			} while (halfwords_left != 0u);
			pattern_index--;
		} while (pattern_index != 0u);
		passes_left--;
	} while (passes_left != 0u);
}

/* Saves sound RAM 0x700000-0x701FFF in video RAM and fills it with ram_test_patterns, then
   test_sound_ram_verify. */
void test_sound_ram(void)
{
	uint32_t bytes_left = 0, passes_left = 0, pattern_index = 0, ram_cursor = 0;
	const uint8_t *pattern = NULL;

	move_halfwords(VIDEO_RAM, SOUND_RAM, 0x1000u);
	ram_cursor = SOUND_RAM;
	passes_left = 9u;
	do
	{
		pattern_index = 4u;
		do
		{
			pattern = rom_pointer(ram_test_patterns[pattern_index]);
			bytes_left = 0xF9u;
			do
			{
				mem_write8(ram_cursor, program_byte_at(&(pattern[0])));
				pattern++;
				ram_cursor++;
				if ((int32_t)ram_cursor >= 0x702000)
				{
					test_sound_ram_verify();
					return;
				}
				bytes_left--;
			} while (bytes_left != 0u);
			pattern_index--;
		} while (pattern_index != 0u);
		passes_left--;
	} while (passes_left != 0u);
	test_sound_ram_verify();
}

/* Compares sound RAM 0x700000-0x701FFF with the patterns (any wrong byte sets memory_test_errors 0x10),
   then copies the saved contents back from video RAM. */
void test_sound_ram_verify(void)
{
	uint32_t bytes_left = 0, passes_left = 0, pattern_index = 0, ram_cursor = 0;
	const uint8_t *pattern = NULL;
	uint8_t expected = 0, actual = 0;

	ram_cursor = SOUND_RAM;
	passes_left = 9u;
	do
	{
		pattern_index = 4u;
		do
		{
			pattern = rom_pointer(ram_test_patterns[pattern_index]);
			bytes_left = 0xF9u;
			do
			{
				expected = program_byte_at(&(pattern[0]));
				actual = mem_read8(ram_cursor);
				pattern++;
				ram_cursor++;
				if (actual != expected)
					game->memory_test_errors |= 0x10u;
				if ((int32_t)ram_cursor >= 0x702000)
				{
					move_bytes(SOUND_RAM, VIDEO_RAM, 0x2000u);
					return;
				}
				bytes_left--;
			} while (bytes_left != 0u);
			pattern_index--;
		} while (pattern_index != 0u);
		passes_left--;
	} while (passes_left != 0u);
	move_bytes(SOUND_RAM, VIDEO_RAM, 0x2000u);
}
