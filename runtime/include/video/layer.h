/**
 *    Name:        layer.h
 *    Description: the video layer: what the game draws and sets of the picture, by what it means
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The picture as the game sees it: four tile planes (0 and 1 zoomed about a centre, 2 and 3 with a line table),
 *    a text plane, a bitmap plane, a backdrop colour, sprites, windows that cut the planes, a palette and the
 *    priorities and blending between them. The game (src/) sets them by these calls;
 *    runtime/src/video_layer_native.c keeps the picture's state, by what each thing is. A port draws it, or gives
 *    each frame's lists (video/frame.h) to its own hardware (Saturn: the planes to VDP2, the sprites and polygons to
 *    VDP1).
 *
 *    What the game draws it draws at a "place": a palette and a colour, a page, a column and a row, a sprite of a
 *    list. The game keeps places (they are cursors: a number only this layer reads, video/place_numbers.h) and moves
 *    them by the layer's steps (video_text_right, video_cell_down...).
 */
#ifndef VIDEO_LAYER_H
#define VIDEO_LAYER_H

#include <stdint.h>

/* The planes, and their windows: what video_planes_hide and video_planes_show take, or-ed. A plane hidden is not
   drawn; "windows on" lets the windows cut a plane, "outside" draws it outside them and not inside */
enum video_planes
{
	VIDEO_PLANE_0 = 0x0001,
	VIDEO_PLANE_1 = 0x0002,
	VIDEO_PLANE_2 = 0x0004,
	VIDEO_PLANE_3 = 0x0008,
	VIDEO_PLANE_TEXT = 0x0010,
	VIDEO_PLANE_BITMAP = 0x0020,
	VIDEO_OUTSIDE_PLANE_0 = 0x0040,
	VIDEO_OUTSIDE_PLANE_1 = 0x0080,
	VIDEO_OUTSIDE_PLANE_2 = 0x0100,
	VIDEO_OUTSIDE_PLANE_3 = 0x0200,
	VIDEO_OUTSIDE_BITMAP = 0x0400,
	VIDEO_WINDOWS_PLANE_0 = 0x0800,
	VIDEO_WINDOWS_PLANE_1 = 0x1000,
	VIDEO_WINDOWS_PLANE_2 = 0x2000,
	VIDEO_WINDOWS_PLANE_3 = 0x4000,
	VIDEO_WINDOWS_BITMAP = 0x8000
};

/* The screen's mode: what video_mode_set, video_mode_clear and video_mode take, or-ed */
enum video_mode_flags
{
	VIDEO_MODE_FLIP = 0x0200,            /* the screen turned half a turn */
	VIDEO_MODE_TILE_BANK = 0x0400,       /* the tile planes draw from the second bank of tiles */
	VIDEO_MODE_BITMAP_8BPP = 0x0800,     /* the bitmap plane 8 bits a pixel, else 4 */
	VIDEO_MODE_PLANE_2_OFF = 0x1000,
	VIDEO_MODE_PLANE_3_OFF = 0x2000,
	VIDEO_MODE_ZOOM_Y_APART = 0x4000,    /* planes 0 and 1 take a vertical zoom of their own, else the horizontal */
	VIDEO_MODE_WIDE = 0x8000             /* 416 pixels a line, else 320 */
};

/* A window's edges, for video_window_set and video_window_edge; window 4 is the bitmap plane's */
enum video_window_edges { VIDEO_WINDOW_LEFT, VIDEO_WINDOW_TOP, VIDEO_WINDOW_RIGHT, VIDEO_WINDOW_BOTTOM };
enum { VIDEO_WINDOW_OF_BITMAP = 4 };

/* the tables the calls below take, as the game and its data keep them */
struct video_scrolls                                    /* what the game latches for the next VBLANK */
{
	struct { uint32_t x, y; } plane[4];                 /* pixels and 16 bits of fraction */
	struct { uint16_t x, y; } center[4];
	uint16_t pages[4][2];                               /* quadrants 0 and 1, then 2 and 3, a byte each */
};
struct video_blending                                   /* blends, colour offsets, sprite control */
{
	uint16_t blend[6];
	uint16_t unused;
	uint16_t colour_offset_select;
	uint16_t colour_offset[2][3];                       /* red, green, blue */
	uint16_t sprite_control;
	uint16_t blending;
};
struct video_mixing_table                               /* the program's defaults (mixer_defaults) */
{
	uint16_t sprite_group[16];
	uint16_t layer[7];                                  /* text, planes 0-3, bitmap, backdrop */
	uint16_t unused;
	struct video_blending blending;
};
struct video_registers_table                            /* the program's defaults (video_setting_defaults) */
{
	uint16_t mode;
	uint16_t hidden_planes;
	uint16_t line_effects;
	uint16_t plane_windows;
	uint16_t other[4];
	uint16_t text_source;
	uint16_t backdrop_table;
	uint16_t bitmap_scroll_x;
	uint16_t bitmap_scroll_y;
	uint16_t bitmap_palette;
	uint16_t layers_off;                                /* low byte: the second switch; high byte: opaque planes */
};

/* the screen */
void video_display_on(void);
void video_display_off(void);
void video_display_reset(void);                             /* power on: the display off */
void video_tile_bank_external(uint8_t bank);               /* the cabinet's own tile bank */
void video_mode_set(uint16_t flags);
void video_mode_clear(uint16_t flags);
uint16_t video_mode(uint16_t flags);                        /* not 0 if any of them is set: the game reads it */

/* which planes are drawn, and how the windows cut them */
void video_planes_hide(uint16_t planes);
void video_planes_show(uint16_t planes);
void video_planes_set_hidden(uint16_t planes);              /* all sixteen: what is not named is shown */
void video_planes_opaque(uint8_t planes);                   /* planes 0-3 drawn with no transparent colour */
void video_plane_windows(uint16_t selection);               /* four bits a plane: which windows cut it */
void video_line_effects(uint16_t settings);                 /* planes 2 and 3: row scroll, row select, line windows */

/* a plane's place: zoom (0x200 is 1:1) and the pages of its 2x2 map; the scrolls and centres of the four, and
   their pages, as the game keeps them (applied together at VBLANK) */
void video_plane_zoom_x(uint32_t plane, uint16_t zoom);
void video_plane_zoom_y(uint32_t plane, uint16_t zoom);
void video_plane_pages(uint32_t plane, uint32_t pages);
void video_scrolls_send(const struct video_scrolls *scrolls);

/* windows 0-4: a rectangle each; the game reads an edge back to move it */
void video_window_set(uint32_t window, uint32_t edge, uint16_t value);
uint16_t video_window_edge(uint32_t window, uint32_t edge);

/* the bitmap plane's scroll */
void video_scroll_bitmap_x(uint16_t x);
void video_scroll_bitmap_y(uint16_t y);

/* the text plane: where its cells and its font are */
void video_text_source(uint16_t source);

/* the backdrop: a table of a colour a line (flags), and the colour (15 bits) */
void video_backdrop_table(uint16_t flags);
void video_backdrop_table_set(uint16_t flags);
void video_backdrop_table_clear(uint16_t flags);
void video_backdrop_colour(uint16_t colour);

/* single colours of the palette by their number: 'video_colour_other' writes one in the palette's second format */
void video_colour_other(uint32_t number, uint16_t colour);
uint16_t video_colour_at(uint32_t number);                  /* the game reads it */

/* priorities and blending: a plane's (its priority and palette), its priority taken away, the sixteen settings the
   game keeps (blends, colour offsets, sprite control) applied at VBLANK, and the defaults */
void video_plane_mixing(uint32_t planes, uint16_t settings);
void video_plane_no_priority(uint32_t planes);
void video_blending_send(const struct video_blending *settings);
void video_mixing_defaults(const struct video_mixing_table *table);

/* tile map pages filled (a page is 32 x 16 cells; 'cell' is a cell's value): the tilemaps' clears */
void video_pages_fill(uint32_t first, uint32_t count, uint32_t cell);

/* sprites: the chip's screen and which of the lists is shown */
void video_sprites_flip(uint16_t flip);
void video_sprites_wide(uint16_t wide);
void video_sprite_list_show(uint16_t list);

/* ---- places ---- */
/* each kind its own type, read by this layer only ('at'); the game keeps one where its state or its data hold a
   place, and converts it by name */
typedef struct { uint32_t at; } video_text_place;       /* a cell of the text plane */
typedef struct { uint32_t at; } video_cell_place;       /* a cell of the tile maps */
typedef struct { uint32_t at; } video_line_place;       /* an entry of a line table */
typedef struct { uint32_t at; } video_colour_place;     /* a colour of the palette */
typedef struct { uint32_t at; } video_sprite_place;     /* an entry of a sprite list */

/* ..._place_of(number) and ..._number(place): between a place and the number the game's state holds it as */
#include "video/place_numbers.h"

/* ---- a place on the bitmap plane, one byte of it: what video_bitmap_pixel and game->bitmap_address give. The C steps
   it in bytes and by these calls ---- */
typedef uint32_t video_pixel;

#define VIDEO_BITMAP_ROW_BITS  9u
#define VIDEO_BITMAP_ROW       0x200u       /* bytes from a pixel to the one below, at 8 bpp */
#define VIDEO_BITMAP_ROW_4BPP  0x100u       /* the same at 4 bpp, two pixels a byte */

static inline video_pixel video_pixel_at(video_pixel from, uint32_t x, uint32_t y)
{
	return from + x + y * VIDEO_BITMAP_ROW;
}

/* 'column' in bytes */
static inline video_pixel video_pixel_at_4bpp(video_pixel from, uint32_t column, uint32_t y)
{
	return from + column + y * VIDEO_BITMAP_ROW_4BPP;
}

static inline video_pixel video_pixel_below(video_pixel from, uint32_t rows)
{
	return from + rows * VIDEO_BITMAP_ROW;
}

/* along its 64 KB page, which the step does not leave: the original adds in 16 bits there */
static inline video_pixel video_pixel_right(video_pixel from, uint32_t bytes)
{
	return (from & 0xFFFF0000u) | (uint16_t)(from + bytes);
}

static inline video_pixel video_pixel_left(video_pixel from, uint32_t bytes)
{
	return video_pixel_right(from, 0u - bytes);
}

/* 'column' bytes into the row that starts 'row' bytes from 'from' (the column added in 16 bits, as above) */
static inline video_pixel video_pixel_in(video_pixel from, uint32_t row, uint32_t column)
{
	return from + video_pixel_right(row, column);
}

/* a palette is sixteen colours; a tile map page is 32 columns by 16 rows; the text plane 64 columns by 32 rows */
video_colour_place video_colour_of(uint32_t palette, uint32_t colour);
video_colour_place video_colour_named(uint32_t offset);              /* a colour the program's data names */
video_cell_place video_cell_at(uint32_t page, uint32_t column, uint32_t row);
video_cell_place video_cell_numbered(uint32_t number);               /* counted from the first of page 0 */
video_cell_place video_font_characters(void);                        /* the text's characters, in the tile memory */
video_line_place video_line_at(uint32_t page, uint32_t line);        /* a line table's entry */
video_text_place video_text_cell(uint32_t column, uint32_t row);
video_text_place video_text_named(uint32_t offset);                  /* a text cell the program's data names */
video_sprite_place video_sprite_named(uint32_t offset);              /* a sprite list's entry the program's data names */
video_sprite_place video_sprite_lists(void);                         /* where the sprite lists start */
video_sprite_place video_sprite_list(video_sprite_place first, uint32_t number);
video_pixel video_bitmap_pixel(uint32_t x, uint32_t y);                 /* a pixel of the 8 bpp bitmap */

/* ---- the steps of a place ---- */
#define VIDEO_PLACE_UNIT 1u     /* a place counts entries: words of a map, colours */
static inline void video_colour_next(video_colour_place *place) { place->at += VIDEO_PLACE_UNIT; }
static inline void video_colour_step(video_colour_place *place, uint32_t colours) { place->at += colours * VIDEO_PLACE_UNIT; }
static inline void video_text_right(video_text_place *place) { place->at += VIDEO_PLACE_UNIT; }
static inline void video_text_left(video_text_place *place) { place->at -= VIDEO_PLACE_UNIT; }
static inline void video_text_down(video_text_place *place) { place->at += 64u * VIDEO_PLACE_UNIT; }
static inline void video_text_move(video_text_place *place, uint32_t cells) { place->at += cells * VIDEO_PLACE_UNIT; }
static inline void video_cell_right(video_cell_place *place) { place->at += VIDEO_PLACE_UNIT; }
static inline void video_cell_down(video_cell_place *place) { place->at += 32u * VIDEO_PLACE_UNIT; }
static inline void video_cell_up(video_cell_place *place) { place->at -= 32u * VIDEO_PLACE_UNIT; }
static inline void video_cell_down_wide(video_cell_place *place) { place->at += 64u * VIDEO_PLACE_UNIT; }  /* in a map 64 columns wide */
static inline void video_cell_move(video_cell_place *place, uint32_t cells) { place->at += cells * VIDEO_PLACE_UNIT; }
static inline void video_line_next(video_line_place *place) { place->at += VIDEO_PLACE_UNIT; }
static inline void video_line_next_long(video_line_place *place) { place->at += 2u * VIDEO_PLACE_UNIT; }     /* entries of 32 bits */
static inline int32_t video_lines_between(video_line_place first, video_line_place place) { return (int32_t)(place.at - first.at) >> (VIDEO_PLACE_UNIT - 1u); }

/* the number of the colour 'colours' after a numbered one */
static inline uint32_t video_colour_number_after(uint32_t number, uint32_t colours)
{
	video_colour_place place = video_colour_place_of(number);

	video_colour_step(&place, colours);
	return video_colour_number(place);
}

/* ---- the chips' words the game writes by itself ---- */
#define VIDEO_SPRITE_END           0xFFFFu          /* a list entry's first word: the list ends */
#define VIDEO_SPRITE_PLAIN_FLAGS   0x2FFFu          /* the object's flags a sprite entry keeps when it is not zoomed by the game */
#define VIDEO_SPRITE_STRING_FLAGS  0x000Au          /* the flags of a character of a string drawn with sprites */
#define VIDEO_TILE_MARK            0x2000u          /* the palette bit stage 0x10 sets on cells to mark them */
#define VIDEO_TEXT_COLOUR(number)  ((number) << 9)  /* a text cell's colour, or-ed with its character */
#define VIDEO_TEXT_STYLE(style)    ((uint16_t)((uint32_t)(style) << 8))       /* a text cell of a style... */
#define VIDEO_TEXT_CHARACTER(cell, character)  ((uint16_t)(((cell) & ~0xFFu) | (character)))  /* ...and character */
#define VIDEO_TILE_GROUP(group)    ((uint16_t)((uint32_t)(group) << 8))       /* a tile cell of a group of tiles... */
#define VIDEO_TILE_IN_GROUP(cell, tile)  ((uint16_t)(((cell) & ~0xFFu) | (tile)))  /* ...and the tile in it */
#define VIDEO_SPRITE_FLIP_X        0x0040u          /* a sprite's flags: mirrored, upside down */
#define VIDEO_SPRITE_FLIP_Y        0x0080u
#define VIDEO_SPRITE_PART_FLAGS    0x00F0u          /* the flags an object hands on to each of its parts */
/* what an object's flags make of its entry of the list */
#define VIDEO_SPRITE_KIND            0xD000u
#define VIDEO_SPRITE_DRAWN           0x0000u        /* a sprite zoomed by the object's scale */
#define VIDEO_SPRITE_UNZOOMED        0x1000u        /* a sprite at its frame's size */
#define VIDEO_SPRITE_CLIP            0x4000u        /* the clip rectangles... */
#define VIDEO_SPRITE_CLIP_INSIDE     0x5000u        /* ...with the one drawn in */
#define VIDEO_SPRITE_ORIGIN          0x8000u        /* where those that follow are placed from */
#define VIDEO_SPRITE_SIZED           0x9000u        /* a sprite of the object's width and height */
#define VIDEO_SPRITE_PARTS           0xC000u        /* the sprites of the object's parts, zoomed by its scale... */
#define VIDEO_SPRITE_PARTS_UNZOOMED  0xD000u        /* ...or at their own size */
/* a digit's character in the text's font */
#define VIDEO_TEXT_HEX_DIGIT(digit)  ((digit) < 10u ? '0' + (digit) : 'A' - 10u + (digit))
#define VIDEO_TEXT_DIGIT(digit)      ((digit) + 1u)
/* the game's screen mode (screen_mode), and what the sprite chip takes to turn the screen */
#define VIDEO_SCREEN_WIDE            1u
#define VIDEO_SCREEN_FLIPPED         2u
#define VIDEO_SPRITES_FLIPPED        3u

/* ---- the settings' words the calls take, by their fields ---- */
/* video_line_effects: planes 2 and 3 scrolled, or their lines picked, and windows 2 and 3 cut, line by line, from
   the tables of a block of the tile memory */
#define VIDEO_LINES_SCROLL(plane)    (1u << ((plane) - 2u))
#define VIDEO_LINES_SELECT(plane)    (1u << (plane))
#define VIDEO_LINES_WINDOW(window)   (1u << ((window) + 2u))
#define VIDEO_LINES_TABLE(block)     ((uint32_t)(block) << 10)
/* video_plane_windows: the window cuts the plane */
#define VIDEO_PLANE_WINDOW(plane, window)  (1u << (4u * (plane) + (window)))
/* video_plane_pages: the pages of the plane's four quadrants */
#define VIDEO_PLANE_PAGES(first, second, third, fourth) \
	((uint32_t)(first) | ((uint32_t)(second) << 8) | ((uint32_t)(third) << 16) | ((uint32_t)(fourth) << 24))
/* video_text_source: the text's page and its font */
#define VIDEO_TEXT_SOURCE(page, font)      (((uint32_t)(page) << 4) | (font))
/* video_backdrop_table: the colours the backdrop is of */
#define VIDEO_BACKDROP_BANK(bank)          ((uint32_t)(bank) << 9)
/* video_plane_mixing: the plane's priority, its colours' bank and how its blends shift */
#define VIDEO_MIXING(priority, bank, shift)  ((uint32_t)(priority) | ((uint32_t)(bank) << 4) | ((uint32_t)(shift) << 8))

/* ---- sprites ---- */
/* A sprite of the list: the frame's pixels (source_width by source_height), drawn 'width' by 'height' at x, y in
   'palette'. 'flags' is the object's sprite_flags word (flips, what kind of entry); 'height' carries the frame's
   format bits above the lines drawn, and 'bank' the frame's graphics bank, or-ed into the width */
struct video_sprite
{
	uint16_t flags;
	uint16_t source_width;
	uint16_t source_height;
	uint16_t height;
	uint16_t width;
	uint16_t bank;
	uint16_t y;
	uint16_t x;
	uint16_t pixels;
	uint16_t palette;
};

/* a clip command: the rectangle the sprites that follow are drawn in and the one they leave alone, the command's
   own bits above the first one's top */
struct video_sprite_clip
{
	uint16_t control_top;
	uint16_t bottom;
	uint16_t left;
	uint16_t right;
	uint16_t outside_top;
	uint16_t outside_bottom;
	uint16_t outside_left;
	uint16_t outside_right;
};

/* the next entry of a list: each call writes one and moves 'entry' past it */
void video_sprite_add(video_sprite_place *entry, const struct video_sprite *sprite);
void video_sprite_add_clip(video_sprite_place *entry, const struct video_sprite_clip *clip);
void video_sprite_add_origin(video_sprite_place *entry, uint16_t x, uint16_t y);      /* the origin of those that follow */
void video_sprite_list_end(video_sprite_place entry, uint16_t command);
void video_sprites_set_up(const uint8_t settings[4]);    /* 0, how much shows through a sprite drawn through a table (two), wide */

/* ---- what the game writes at a place ---- */
void video_colour_put(video_colour_place place, uint16_t colour);
void video_colours_put(video_colour_place place, uint16_t first, uint16_t second);   /* a colour and the next */
void video_tile_word(video_cell_place place, uint16_t word);                    /* a tile cell: its tile and its palette */
void video_tile_words(video_cell_place place, uint16_t first, uint16_t second);    /* a cell and the next */
uint16_t video_tile_word_at(video_cell_place place);                            /* the game reads it */
void video_line_value(video_line_place place, uint16_t value);                  /* a line table's entry (row scroll, window) */
void video_line_long_put(video_line_place place, uint32_t value);
uint32_t video_line_long_at(video_line_place place);                            /* the game reads it: its own sums */
void video_text_word(video_text_place place, uint16_t word);                    /* a text cell: its character and its style */
void video_text_words(video_text_place place, uint16_t first, uint16_t second);    /* a cell and the next */
void video_text_clear(void);                                             /* the text plane's 28 rows of the screen */
/* 'count' words of 'value' from a place; hands back the number of the place after them */
uint32_t video_words_fill(video_cell_place place, uint32_t count, uint32_t value);
/* colours and cells of the program's data written one after the other, moving the place past them */
void video_cells_from(video_cell_place *place, const uint16_t *cells, uint32_t count);
/* 'count' halfwords of the program's data or work from 'source' copied to the palette, the tile memory or the
   sprite lists; hand back where the two ended */
video_colour_place video_program_colours(const uint16_t *source, video_colour_place dest, uint32_t count);
video_cell_place video_program_cells(const uint16_t *source, video_cell_place dest, uint32_t count);
video_sprite_place video_program_sprites(const uint16_t *source, video_sprite_place dest, uint32_t count);

/* the video's settings back to their defaults, those of the program's table among them */
void video_registers_default(const struct video_registers_table *defaults);

/* ---- the picture unpacker's marks: a bit for each pixel it has written, kept in the sprite memory (where the list
   drawn shows them as it would). 'at' is a byte of the marks ---- */
void video_picture_marks_clear(uint32_t value);                 /* all 0x1C00 halfwords of them */
uint8_t video_picture_marks(uint32_t at);                       /* eight marks, the first pixel's in bit 0 */
void video_picture_mark(uint32_t at, int bit);

/* ---- the bitmap plane's pixels, at a place (game->bitmap_address): one, two or four bytes of them ---- */
uint8_t video_bitmap_read8(video_pixel place);
uint16_t video_bitmap_read16(video_pixel place);
uint32_t video_bitmap_read32(video_pixel place);
void video_bitmap_write8(video_pixel place, uint8_t pixels);
void video_bitmap_write16(video_pixel place, uint16_t pixels);
void video_bitmap_write32(video_pixel place, uint32_t pixels);

#endif
