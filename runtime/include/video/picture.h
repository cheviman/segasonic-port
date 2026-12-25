/**
 *    Name:        picture.h
 *    Description: the picture of each frame, drawn pixel by pixel from the picture's state (video/native.h) and the
 *                 assets' tiles and sprites
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    picture_init hooks it to the game (game/port.h): the list of sprites is drawn into the hidden one of two buffers
 *    when it goes out, and the frame is put together when the vertical blank starts, with the state as it is then.
 *
 *    A port shows picture_frame(): 320 or 416 x 224 pixels, 0x00RRGGBB, five bits a channel in the top bits of each
 *    byte. One that draws with its own hardware takes the frame's lists (video/frame.h) in its place.
 */
#ifndef VIDEO_PICTURE_H
#define VIDEO_PICTURE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PICTURE_MAX_WIDTH  416
#define PICTURE_HEIGHT     224

/* The tiles (16x16, 128 bytes each) and the sprites' graphics (32-bit words, high byte first), as game/data.h holds
   them: the picture keeps pointers to them. Hooks the picture to the game */
void picture_init(const uint8_t *tiles, size_t tiles_size, const uint8_t *sprites, size_t sprites_size);

/* What the game calls (picture_init sets them): the list of sprites goes out, the vertical blank starts */
void picture_sprites(void);
void picture_draw_frame(void);

/* The last frame: PICTURE_MAX_WIDTH pixels a row, PICTURE_HEIGHT rows; its width is 320 or 416 */
const uint32_t *picture_frame(int *width);

/* FNV-1a hash of the last frame's visible pixels (red, green, blue bytes) */
uint64_t picture_frame_hash(void);

/* For tools that look at what the sprites are drawn with (the asset extractor's census): called for every
   sprite the list draws, before it is drawn, with its graphics' place in the sprites (32-bit words,
   bank << 20 | offset), its size in words and rows, whether it is 8 bits a pen, whether it is opaque (it
   draws the end code, all ones at a word's edges, and goes on past it), and the pixel each pen puts in the
   sprite buffer (16 or 256 of them). NULL, the default, calls nothing. */
typedef void (*picture_sprite_observer_function)(uint32_t address, int words, int rows, bool bits8, bool opaque,
	const uint16_t *pixels);
extern picture_sprite_observer_function picture_sprite_observer;

/* The color (RGB555) a pixel of the sprite buffer shows with the mixer's registers as they are now: its
   group's palette, without blending, shadow or color offsets */
uint16_t picture_sprite_pixel_color(uint16_t pixel);

/* Likewise for the tilemaps: called, when a frame is drawn, for every cell of the pages each tilemap
   (planes 0-3) that is on shows, with its tile (bank << 13 | number) and color (the cell's 9 bits). NULL,
   the default, calls nothing. */
typedef void (*picture_tile_observer_function)(int tilemap, uint32_t tile, uint16_t color);
extern picture_tile_observer_function picture_tile_observer;

/* The color (RGB555) pen 'pen' of a tile drawn with color 'color' shows on tilemap 'tilemap' (0-3), with the
   mixer's registers as they are now, without blending or color offsets */
uint16_t picture_tile_pen_color(int tilemap, uint16_t color, int pen);

#ifdef __cplusplus
}
#endif

#endif
