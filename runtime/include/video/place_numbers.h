/**
 *    Name:        place_numbers.h
 *    Description: the numbers the game's state holds the video's places as, and the places they are
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game keeps some places (the sprite lists, palette cycles, queued copies, text positions, the bitmap's
 *    pixels) as the numbers the original had, and the frame by frame comparison reads them. They are made and read
 *    here and nowhere else: a game whose state holds places as they are takes this file out. Included by
 *    video/layer.h after the places' types; no one else includes it.
 */
#ifndef VIDEO_PLACE_NUMBERS_H
#define VIDEO_PLACE_NUMBERS_H

#ifdef SONIC_VIDEO_NATIVE

/* where each kind's numbers start */
#define VIDEO_NUMBERS_OF_TILES     0x300000u
#define VIDEO_NUMBERS_NAMED_TEXT   0x310000u    /* what the program's data names a text cell from */
#define VIDEO_NUMBERS_OF_TEXT      0x31F000u
#define VIDEO_NUMBERS_OF_SPRITES   0x400000u
#define VIDEO_NUMBERS_OF_SETTINGS  0x500006u
#define VIDEO_NUMBERS_OF_COLOURS   0x600000u

/* 'at' is the entry's index plus 1, so that 0 is no place (number 0); entries of 1 << shift numbers. Turned, not
   shifted: any number the game holds comes back whole */
static inline uint32_t video_place_at(uint32_t number, uint32_t first, uint32_t shift)
{
	const uint32_t offset = number - first;

	return ((offset >> shift) | (offset << (32u - shift))) + 1u;
}

static inline uint32_t video_place_number(uint32_t at, uint32_t first, uint32_t shift)
{
	if (at == 0u)
		return 0u;
	at -= 1u;
	return first + ((at << shift) | (at >> (32u - shift)));
}

#define VIDEO_PLACE_NUMBERS(kind, first, shift) \
	static inline video_##kind##_place video_##kind##_place_of(uint32_t number) \
	{ video_##kind##_place place = { video_place_at(number, first, shift) }; return place; } \
	static inline uint32_t video_##kind##_number(video_##kind##_place place) \
	{ return video_place_number(place.at, first, shift); }

VIDEO_PLACE_NUMBERS(text, VIDEO_NUMBERS_OF_TEXT, 1u)
VIDEO_PLACE_NUMBERS(cell, VIDEO_NUMBERS_OF_TILES, 1u)
VIDEO_PLACE_NUMBERS(line, VIDEO_NUMBERS_OF_TILES, 1u)
VIDEO_PLACE_NUMBERS(colour, VIDEO_NUMBERS_OF_COLOURS, 1u)
VIDEO_PLACE_NUMBERS(sprite, VIDEO_NUMBERS_OF_SPRITES, 4u)
VIDEO_PLACE_NUMBERS(setting, VIDEO_NUMBERS_OF_SETTINGS, 1u)

/* the places the program's data names by an offset */
static inline uint32_t video_text_named_number(uint32_t offset) { return VIDEO_NUMBERS_NAMED_TEXT | offset; }
static inline uint32_t video_colour_named_number(uint32_t offset) { return VIDEO_NUMBERS_OF_COLOURS | offset; }

/* the bitmap's pixels are numbers in the game (it does sums on them): a number from x, y, and the byte of the tile
   memory it is */
static inline uint32_t video_bitmap_number(uint32_t x, uint32_t y) { return VIDEO_NUMBERS_OF_TILES + y * 0x200u + x; }
static inline uint32_t video_bitmap_byte(uint32_t number) { return (number - VIDEO_NUMBERS_OF_TILES) & 0x1FFFFu; }

#else

/* the comparison build: a place is its number */
#define VIDEO_PLACE_NUMBERS(kind) \
	static inline video_##kind##_place video_##kind##_place_of(uint32_t number) \
	{ video_##kind##_place place = { number }; return place; } \
	static inline uint32_t video_##kind##_number(video_##kind##_place place) { return place.at; }

VIDEO_PLACE_NUMBERS(text)
VIDEO_PLACE_NUMBERS(cell)
VIDEO_PLACE_NUMBERS(line)
VIDEO_PLACE_NUMBERS(colour)
VIDEO_PLACE_NUMBERS(sprite)
VIDEO_PLACE_NUMBERS(setting)

#endif

#endif
