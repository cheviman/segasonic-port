/**
 *    Name:        frame.h
 *    Description: what a frame of the native video draws, as lists without pixels: a port draws them with its own
 *                 hardware, runtime/src/video_draw.c draws them pixel by pixel
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Cells, text characters, bitmap pixels and colours are read from video_state (video/native.h) by the indices
 *    given here; tiles and sprites' graphics from the assets by number and address. Behavior as
 *    MAME's sega/segas32_v.cpp.
 *
 *    A port's wider picture (picture_set_wide) is a frame whose columns start 'side' before the original's: the lists of
 *    the planes and the bitmap are by the frame's columns, the sprites' by the original's (theirs go out before it is
 *    known how wide the frame will be), so a sprite's column in the frame is its own plus 'side'.
 */
#ifndef VIDEO_FRAME_H
#define VIDEO_FRAME_H

#include <stdbool.h>
#include <stdint.h>

#include "video/picture.h"

/* The layers in the mixer's order */
enum
{
	VIDEO_MIX_TEXT,
	VIDEO_MIX_PLANE_0,
	VIDEO_MIX_PLANE_1,
	VIDEO_MIX_PLANE_2,
	VIDEO_MIX_PLANE_3,
	VIDEO_MIX_BITMAP,
	VIDEO_MIX_SPRITES,
	VIDEO_MIX_BACKDROP,
	VIDEO_MIX_LAYERS
};

/* A rectangle with inclusive edges (the windows keep one past their right and bottom edges) */
struct video_area
{
	int left;
	int right;
	int top;
	int bottom;
};

/* Where the windows turn a layer on and off along each row: row 'y' has the list lists[list_of_row[y]], columns
   from the left edge to one past the right one */
struct video_runs
{
	bool first_drawn;           /* the first run is drawn, and they alternate from there */
	uint8_t list_of_row[256];
	uint16_t lists[256][16];
};

/* Planes 0 and 1: screen (x, y) shows the source at (x_start + x_step * x, y_start + y_step * y), in 12.20 */
struct video_zoomed
{
	uint32_t x_start;
	uint32_t x_step;
	uint32_t y_start;
	uint32_t y_step;
};

/* Planes 2 and 3, a row of the screen: the source's column at the left edge, its step, and its row */
struct video_scrolled_line
{
	int x_start;
	int x_step;
	int source_y;
};

struct video_plane_list
{
	bool drawn;
	uint8_t pages[4];           /* upper left, upper right, lower left, lower right */
	uint8_t bank;               /* of tiles: the cell's number goes below it */
	struct video_zoomed zoomed;                          /* planes 0 and 1 */
	struct video_scrolled_line line[PICTURE_HEIGHT];   /* planes 2 and 3 */
	struct video_runs runs;
};

struct video_bitmap_list
{
	bool drawn;
	bool bits8;
	int x_scroll;               /* added to the frame's column, and wrapped at 512 */
	int color;                  /* added to a pixel */
	uint32_t row[PICTURE_HEIGHT];   /* the row's first byte (8 bits a pixel) or word (4) of the tile memory */
	struct video_runs runs;
};

/* A layer in the mixer's list */
struct video_mix_layer
{
	uint16_t palette_base;
	uint16_t sprite_blend;      /* sprite groups this layer blends with */
	uint8_t blend;              /* layers this one blends with */
	uint8_t index;              /* VIDEO_MIX_ */
	uint8_t priority;           /* the setting's priority << 3 | the layer's own rank */
	uint8_t shift;              /* of the pixel, before the palette base is added */
	uint8_t offsets;            /* colour offsets 0 or 1, or none (2) */
};

struct video_mix_list
{
	/* for each sprite group, the layers from the top down, the group's sprites among them */
	struct video_mix_layer orders[16][8];
	int offsets[3][3];          /* red, green, blue */
	int blend_factor;
	int group_shift;            /* where the group is in a sprite pixel */
	int group_mask;
	int sprite_bits;
	int shadow_mask;
	int shadow_pen;
	bool sprites_flip_x;        /* the sprite buffer is scanned flipped */
	bool sprites_flip_y;
};

struct video_frame
{
	int width;                  /* 320 or 416 */
	int side;                   /* columns before the original's picture: PICTURE_WIDE_SIDE in a port's wider one, or 0 */
	struct video_plane_list plane[4];
	bool text_drawn;
	bool text_flip;
	uint8_t text_font_bank;
	uint8_t text_page;          /* of 0x800 words */
	struct video_bitmap_list bitmap;
	uint16_t backdrop[PICTURE_HEIGHT];   /* the colour of each row */
	struct video_mix_list mix;
};

/* A sprite of the list as it is drawn */
struct video_sprite_draw
{
	bool visible;               /* false: clipped whole (it is still a sprite of the list) */
	int x;                      /* the first column and row drawn, the step, and where they stop */
	int y;
	int x_delta;
	int y_delta;
	int x_end;
	int y_end;
	int x_zoom;                 /* source pixels a screen pixel, 16.16 */
	int y_zoom;
	int source_width;           /* in words of 32 bits */
	int source_height;
	bool from_ram;              /* its graphics are in the sprite list's memory */
	uint32_t bank;
	uint32_t address;
	bool bits8;
	bool indirect;              /* pens go through 'table' */
	bool shadow;                /* darkens what is under it */
	int color;
	int end_pen;                /* 0: opaque, no end code */
	int transparent_bits;       /* an indirect colour with all these set is transparent */
	uint16_t table[16];
	struct video_area inside;   /* drawn inside it */
	struct video_area outside;  /* and not inside this one */
};

typedef void (*video_sprite_sink)(const struct video_sprite_draw *sprite, void *context);

/* the wider picture is on (picture_set_wide sets it) */
extern bool video_frame_wide;

/* the layers and the mixer of the frame the state makes now */
void video_frame_list(struct video_frame *frame);

/* the sprites of the list, in the order they are drawn (a later one over an earlier one), by the sprites' settings the
   list went out with (video_state.sprites_shown); 'banks' are the graphics' banks of 4 MB */
void video_sprite_list_draws(uint32_t banks, video_sprite_sink sink, void *context);

#endif
