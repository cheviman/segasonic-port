/**
 *    Name:        arcade/board_memory_tests.c
 *    Description: the test mode's RAM tests of the board's chips (work, video, sprite, palette and sound RAM): they test the board
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* A RAM test takes a run of RAM_TEST_RUN values from one of ram_test_patterns, then from the next: 4, 3, 2,
   1 and over again. */
#define RAM_TEST_RUN 249u

/* the pattern of the value 'at' values into a test */
static const uint16_t *test_pattern(uint32_t at)
{
	return ram_test_patterns[4u - at / RAM_TEST_RUN % 4u];
}

/* the byte a test writes 'at' bytes into it */
static uint8_t test_pattern_byte(uint32_t at)
{
	const uint32_t place = at % RAM_TEST_RUN;

	return test_pattern(at)[place / 2u] >> (place % 2u * 8u);
}

/* the colour the palette's test writes 'at' colours into a half */
static uint16_t test_pattern_color(uint32_t at)
{
	return test_pattern(at)[at % RAM_TEST_RUN];
}

/* the colours of a palette half the test reaches: 8 times round the four patterns */
#define PALETTE_TEST_COLOURS (8u * 4u * RAM_TEST_RUN)

/* what stands for the RAM under test: there is no board to test */
static uint16_t tested_ram[0x10000];

/* What a test writes: length bytes of the patterns. */
static void fill_ram_with_patterns(uint32_t length)
{
	uint8_t *ram = (uint8_t *)tested_ram;

	for (uint32_t at = 0; at < length; at++)
		ram[at] = test_pattern_byte(at);
}

/* A palette half: a wrong low byte sets low_error in memory_test_errors, a wrong high byte high_error. */
static void test_palette_half(uint32_t low_error, uint32_t high_error)
{
	for (uint32_t at = 0; at < PALETTE_TEST_COLOURS; at++)
		tested_ram[at] = test_pattern_color(at);
	for (uint32_t at = 0; at < PALETTE_TEST_COLOURS; at++)
	{
		const uint16_t difference = tested_ram[at] ^ test_pattern_color(at);

		if ((difference & 0x00FFu) != 0u)
			game->memory_test_errors |= low_error;
		if ((difference & 0xFF00u) != 0u)
			game->memory_test_errors |= high_error;
	}
}

/* Any RAM but the palette: each wrong byte sets even_error in memory_test_errors at an even place and odd_error at an
   odd one. */
static void test_ram(uint32_t length, uint32_t even_error, uint32_t odd_error)
{
	const uint8_t *ram = (const uint8_t *)tested_ram;

	fill_ram_with_patterns(length);
	for (uint32_t at = 0; at < length; at++)
		if (ram[at] != test_pattern_byte(at))
			game->memory_test_errors |= (at & 1u) == 0u ? even_error : odd_error;
}

/* Video or sprite RAM, a nibble at a time: the errors' bits are 4 in a row from low_even_error down (low and high
   nibble of an even address, then of any address). */
static void test_picture_ram(uint32_t length, uint32_t low_even_error)
{
	const uint8_t *ram = (const uint8_t *)tested_ram;

	fill_ram_with_patterns(length);
	for (uint32_t at = 0; at < length; at++)
	{
		const uint8_t difference = ram[at] ^ test_pattern_byte(at);

		if (difference == 0u)
			continue;
		if ((at & 1u) == 0u)
		{
			if ((difference & 0x0Fu) != 0u)
				game->memory_test_errors |= low_even_error;
			if ((difference & 0xF0u) != 0u)
				game->memory_test_errors |= low_even_error >> 1;
		}
		if ((difference & 0x0Fu) != 0u)
			game->memory_test_errors |= low_even_error >> 2;
		if ((difference & 0xF0u) != 0u)
			game->memory_test_errors |= low_even_error >> 3;
	}
}

/* Work RAM: bit 0x20 of memory_test_errors for a wrong byte at an even address, 0x40 at an odd one. */
void test_work_ram(void)
{
	test_ram(0x10000u, 0x20u, 0x40u);
}

/* The tests of the video RAM and of the palette leave their patterns there. The game loads its own over them right after,
   but not over all: the rows of the text plane below the screen, the letters past the font's and their colours stay as
   the test left them, and MONITOR FLIP brings those rows to the top of the screen. */
#define VIDEO_CELLS             0x10000u
#define VIDEO_SETTINGS_CELLS    0xFF80u      /* 72 cells that show the video's settings, which are all set again after the test */
#define VIDEO_SETTINGS_END      (VIDEO_SETTINGS_CELLS + 72u)

/* The tiles' memory as its test leaves it, all but the settings' cells. */
static void leave_patterns_in_video_ram(void)
{
	for (uint32_t cell = 0; cell < VIDEO_CELLS; cell++)
		if (cell < VIDEO_SETTINGS_CELLS || cell >= VIDEO_SETTINGS_END)
			video_tile_word(video_cell_numbered(cell), test_pattern_byte(cell * 2u) | test_pattern_byte(cell * 2u + 1u) << 8);
}

/* The palette as its test leaves it, the half that starts at first_colour. */
static void leave_patterns_in_palette_half(uint32_t first_colour)
{
	for (uint32_t at = 0; at < PALETTE_TEST_COLOURS; at++)
		video_colour_put(video_colour_of(0, first_colour + at), test_pattern_color(at));
}

/* Video RAM: bits 0x10000 (low nibble) and 0x8000 (high) at an even address, 0x4000 and 0x2000 at any. */
void test_video_ram(void)
{
	test_picture_ram(0x20000u, 0x10000u);
	leave_patterns_in_video_ram();
}

/* Sprite RAM, the same way, in bits 0x1000 down to 0x200. */
void test_sprite_ram(void)
{
	test_picture_ram(0x20000u, 0x1000u);
}

/* Palette RAM, a half at a time: bits 0x100 (low byte) and 0x80 (high) for the first, 0x40000 and 0x20000 for the
   second. */
void test_palette_ram(void)
{
	test_palette_half(0x100u, 0x80u);
	leave_patterns_in_palette_half(0u);
	test_palette_half(0x40000u, 0x20000u);
	leave_patterns_in_palette_half(0x2000u);
}

/* Sound RAM: bit 0x10 for any wrong byte. */
void test_sound_ram(void)
{
	test_ram(0x2000u, 0x10u, 0x10u);
}
