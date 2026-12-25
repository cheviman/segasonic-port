/**
 *    Name:        port_picture.h
 *    Description: what a port asks of the picture beyond the game's own (video/picture.h): the wider frame, its own
 *                 tilemap cells, what a tile or a sprite's pixel looks like, and the rows drawn on several threads
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    None of it is on until a port asks for it: the picture is the original's, drawn by the caller alone.
 */
#ifndef VIDEO_PORT_PICTURE_H
#define VIDEO_PORT_PICTURE_H

#include "video/picture.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- the wider picture ---- */

/* A wider picture than the original's (which is never drawn so): a 320-pixel frame drawn 416 wide, its own picture in
   the middle (PICTURE_WIDE_SIDE more pixels of the planes, the bitmap and the sprites at each side; the text plane
   only where it was, so what it shows stays); a frame the game draws 416 wide stays as it is. The sprites take it
   when their list goes out and the planes when the frame is drawn: set it between frames */
#define PICTURE_WIDE_SIDE  48
void picture_set_wide(bool wide);

/* How far right the last frame drew the original's picture: PICTURE_WIDE_SIDE when it was wide, else 0 */
int picture_side(void);

/* ---- tiles and cells ---- */

/* A tilemap cell (its word: tile number, color, flips) draws nothing: its tile, in the bank the planes use now, has
   no pen but 0 */
bool picture_cell_blank(uint16_t cell);

/* The pen (0-15) of pixel 'x', 'y' (0-15) of a tile (bank << 13 | number), as the planes draw it */
int picture_tile_pen(uint32_t tile, int x, int y);

/* (the colors those pens show, and a sprite's pixels: picture_tile_pen_color and picture_sprite_pixel_color, in
   video/picture.h) */

/* A port's own cells, drawn by the planes in place of the game's, which stay as the game wrote them: by cell number
   (page << 9 | row << 5 | column), the cells whose mark is not 0 take their word from 'words'. Both have
   PICTURE_CELLS entries and are read each time a frame is drawn; NULL, none */
#define PICTURE_CELLS  0x10000
void picture_set_cells(const uint16_t *words, const uint8_t *marks);

/* ---- a frame drawn elsewhere (the GPU: ports/sdl/gl_mixer.c) ---- */

/* The port's own cells as picture_set_cells was given them ('marks' NULL: none) */
void picture_cells(const uint16_t **words, const uint8_t **marks);

/* In place of picture_draw_frame, for a frame its port draws from the lists (video/frame.h): picture_frame's width and
   picture_side are this frame's, its pixels the ones they were */
void picture_drawn_elsewhere(void);

/* ---- the rows shared among threads (runtime/src/picture_workers.c) ---- */

/* Starts 'count' threads beside the caller's (at most 7; 0 or less: none), as many as the port's machine has room
   for: each layer, and the mixing of them, is then drawn a band of rows on each. The pixels are the same with any
   count, for the rows of a frame do not depend on each other. Once: a second call does nothing */
void picture_workers_start(int count);

/* The threads started */
int picture_workers_count(void);

/* 'work' over rows 'first' to 'last' (inclusive): a band for each thread and one for the caller, which returns when
   every band is done */
typedef void (*picture_rows_work)(void *context, int first, int last);
void picture_workers_rows(picture_rows_work work, void *context, int first, int last);

#ifdef __cplusplus
}
#endif

#endif
