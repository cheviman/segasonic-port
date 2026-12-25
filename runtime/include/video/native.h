/**
 *    Name:        native.h
 *    Description: the picture's own state: what video/layer.h's calls set, in the host's order
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    runtime/src/video_layer_native.c sets it; runtime/src/video_lists.c makes each frame's lists of it (video/frame.h).
 */
#ifndef VIDEO_NATIVE_H
#define VIDEO_NATIVE_H

#include <stdbool.h>
#include <stdint.h>

#define VIDEO_PAGES          128      /* tile map pages */
#define VIDEO_PAGE_ROWS      16
#define VIDEO_PAGE_COLUMNS   32
#define VIDEO_COLOURS        0x4000
#define VIDEO_LIST_ENTRIES   0x2000
#define VIDEO_PLANES         4
#define VIDEO_LAYERS         6        /* the planes 0-3, the text plane, the bitmap plane */
#define VIDEO_LAYER_TEXT     4
#define VIDEO_LAYER_BITMAP   5
#define VIDEO_WINDOWS        5        /* window 4 is the bitmap plane's */
#define VIDEO_SECOND_FORMAT  0x4000u  /* a colour's number with it: the same colour, its bits in the other order */
#define VIDEO_TEXT_FIRST_WORD    0xF800u   /* the text plane's cells in the tile memory */
#define VIDEO_SETTINGS_FIRST_WORD 0xFF80u  /* the last words of the tile memory are the chip's settings */

/* A cell of a tile map. 'palette' is the number's bits 4-12, as the tiles were made to be coloured. The text plane,
   the line tables, the text's characters and the bitmap are in the same memory: they are read as the cell's word
   (video_cell_word), which these fields give back whole */
struct video_cell
{
	uint16_t tile;                    /* 13 bits, the tile bank goes above them */
	uint16_t palette;                 /* 9 bits */
	uint8_t flip_x;
	uint8_t flip_y;
	uint8_t mark;                     /* VIDEO_TILE_MARK: not drawn, the game reads it */
};

struct video_page
{
	struct video_cell cell[VIDEO_PAGE_ROWS][VIDEO_PAGE_COLUMNS];
};

/* An entry of the sprite list: a sprite, or by 'control' a clip, a jump or the end; or 8 colours of the table of a
   sprite drawn through one. The names are a sprite's */
union video_list_entry
{
	struct
	{
		uint16_t control;
		uint16_t source_size;
		uint16_t height;
		uint16_t width;
		uint16_t y;
		uint16_t x;
		uint16_t pixels;
		uint16_t palette;
	};
	uint16_t word[8];
};

/* A tile plane: scrolls (the fraction in the top bits of its halfword), the zoom centre, zoom (0x200 is 1:1), the
   pages of its 2x2 map, which of windows 0-3 cut it, and its own flip */
struct video_plane
{
	uint16_t scroll_x_fraction;
	uint16_t scroll_x;
	uint16_t scroll_y_fraction;
	uint16_t scroll_y;
	uint16_t center_x;
	uint16_t center_y;
	uint16_t zoom_x;                  /* planes 0 and 1 */
	uint16_t zoom_y;
	uint8_t pages[4];
	uint8_t windows_selected;
	bool flip;
};

struct video_visibility
{
	bool hidden;                      /* video_planes_hide */
	bool outside;                     /* drawn outside its windows */
	bool windowed;                    /* its windows cut it */
	bool disabled;                    /* the chip's second switch */
};

/* the sprites' screen, apart from the planes': the list of a frame is drawn with these as they are when it goes out */
struct video_sprite_settings
{
	uint8_t flip;                     /* bit 0: left to right, bit 1: top to bottom */
	bool wide;
	bool shadows;                     /* a sprite may darken what is under it */
	uint8_t see_through[2];           /* 0-3 each: how many colours of a sprite drawn through a table let it through */
};

struct video_settings
{
	bool screen_flip;
	bool planes_flip_horizontally_only;
	bool tile_bank;
	bool bitmap_8bpp;
	bool plane_2_off;
	bool plane_3_off;
	bool zoom_y_apart;
	bool wide;
	bool display_on;
	uint8_t external_bank;            /* the cabinet's own tile bank */
	uint8_t opaque_planes;            /* planes 0-3 with no transparent colour */
	struct video_plane plane[VIDEO_PLANES];
	struct video_visibility layer[VIDEO_LAYERS];
	struct
	{
		bool row_scroll[2];           /* planes 2 and 3 */
		bool row_select[2];
		bool line_window[2];          /* windows 2 and 3 */
		uint8_t table_block;          /* where the line tables are, 0x400 words each */
	} lines;
	struct { uint16_t edge[4]; } window[VIDEO_WINDOWS];
	struct { uint8_t font_bank; uint8_t page; } text;
	struct { uint16_t word; uint16_t first; uint8_t bank; bool per_line; } backdrop;    /* 'word' as set */
	struct { uint16_t scroll_x; uint16_t scroll_y; uint16_t palette; } bitmap;
	struct video_sprite_settings sprites;
};

/* A priority and palette setting of the mixer; 'palette_base' is its bits 4-7 in place */
struct video_mixing
{
	uint8_t priority;
	uint8_t palette_base;
	uint8_t shift;                    /* of the pixel before the palette is added */
};

struct video_mixer
{
	struct video_mixing group[16];    /* sprite groups */
	struct video_mixing layer[7];     /* text, planes 0-3, bitmap, backdrop: the mixer's order */
	struct { uint8_t sprite_groups; uint8_t layers; bool offset_flag; } blend[6];
	bool offset_layer[9];             /* which colour offset each takes: text, planes, bitmap, sprites, -, backdrop */
	bool offset_backdrop_flag;
	bool offset_by_flag;
	uint8_t offset[2][3];             /* 6 bits, signed: red, green, blue */
	struct
	{
		uint8_t grouping;
		uint8_t palette_source;
		uint8_t palette_base;
		bool shadows;
		bool offset_flag;
	} sprites;
	struct { uint8_t factor; bool on; bool both_halves; } blending;
};

struct video
{
	struct video_page page[VIDEO_PAGES];
	uint16_t colour[VIDEO_COLOURS];   /* 555, red in the low bits (bit 15 as written) */
	union video_list_entry list[VIDEO_LIST_ENTRIES];
	struct video_settings settings;
	struct video_mixer mixer;
	struct video_sprite_settings sprites_shown;    /* those the list shown now was drawn with */
};

extern struct video video_state;

/* the picture as it is when the game starts */
void video_power_on(void);

/* video_layer_native.c's writes: a word of the tile memory, a colour of the palette
   ('number' with VIDEO_SECOND_FORMAT: given in the second format), a word of the sprite list, a setting of the
   mixer by its place in struct video_mixing_table (video/layer.h) */
void video_state_put_cell(uint32_t index, uint16_t word);
void video_state_put_colour(uint32_t number, uint16_t data, uint16_t mask);
uint16_t video_state_colour(uint32_t number);
void video_state_put_list(uint32_t index, uint16_t data, uint16_t mask);
void video_state_put_mixer(uint32_t number, uint16_t value);
/* the settings a word of flags stands for */
void video_state_set_mode(uint16_t flags, bool on);
void video_state_set_planes(uint16_t planes, bool hidden);
void video_state_set_windows_selected(uint16_t selection);
void video_state_set_line_effects(uint16_t settings);
void video_state_set_text_source(uint16_t source);
void video_state_set_backdrop(uint16_t flags);
void video_state_set_layers_off(uint16_t off);
void video_state_set_pages(uint32_t plane, uint32_t half, uint16_t pages);

/* the tile memory as words and bytes (the low byte of a word first) */
static inline uint16_t video_cell_word(const struct video_cell *cell)
{
	return (uint16_t)(cell->tile | (cell->mark << 13) | (cell->flip_x << 14) | (cell->flip_y << 15));
}

static inline const struct video_cell *video_cell_of_word(uint32_t index)
{
	index &= 0xFFFFu;
	return &video_state.page[index >> 9].cell[(index >> 5) & 15u][index & 31u];
}

static inline uint16_t video_tile_memory_word(uint32_t index)
{
	return video_cell_word(video_cell_of_word(index));
}

static inline uint8_t video_tile_memory_byte(uint32_t place)
{
	return (uint8_t)(video_tile_memory_word(place >> 1) >> (8u * (place & 1u)));
}

static inline uint16_t video_list_word(uint32_t index)
{
	index &= 0xFFFFu;
	return video_state.list[index >> 3].word[index & 7u];
}

#endif
