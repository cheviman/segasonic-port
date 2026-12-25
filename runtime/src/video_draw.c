/**
 *    Name:        video_draw.c
 *    Description: the picture's pixels (video/picture.h): the lists of a frame (video/frame.h)
 *                 drawn from the native state (video/native.h) and the assets' tiles and sprites
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Behavior as MAME's sega/segas32_v.cpp (Aaron Giles), pixel for pixel.
 *    MAME's terms are in tools/reference/mame/LICENSE. Every layer draws a palette offset per pixel (0 is
 *    transparent) into a buffer of its own; the sprites were drawn before, into the hidden one of two buffers,
 *    when the list was sent; the mixer takes, pixel by pixel, the topmost layer that is not transparent.
 */
#include "video/picture.h"

#include "game/port.h"
#include "video/frame.h"
#include "video/native.h"
#include "video/port_picture.h"

#include <string.h>

#define WIDTH   PICTURE_MAX_WIDTH
#define HEIGHT  PICTURE_HEIGHT

/* What a layer drew: a palette offset per pixel, and the rows where everything is transparent */
typedef struct layer
{
	uint16_t pixels[HEIGHT][WIDTH];
	bool empty[HEIGHT];
} layer;

/* The source of one row of a layer: its pixel at a screen column */
typedef uint16_t (*pixel_source)(const void *row, int x);

static struct
{
	const uint8_t *tiles;
	uint32_t tile_count;
	const uint8_t *sprite_rom;
	uint32_t sprite_rom_words;
	uint32_t sprite_banks;                  /* of 4 MB */

	layer layers[VIDEO_MIX_LAYERS];         /* the sprites' entry is unused: they have their own buffers */
	uint16_t sprites[2][HEIGHT][WIDTH];     /* frame buffers: one is shown, the list draws into the other */
	int shown_sprites;
	uint32_t frame[HEIGHT][WIDTH];
	struct video_frame list;
	int width;
	bool wide;                              /* picture_set_wide */
	int side;                               /* the last frame's: PICTURE_WIDE_SIDE when it was wide, else 0 */
} video;

/* picture_set_cells: a port's cells, and the marks of those that take the game's place */
static const uint16_t *own_words;
static const uint8_t *own_marks;

static const uint16_t transparent_row[WIDTH] = { 0 };

picture_tile_observer_function picture_tile_observer = NULL;
picture_sprite_observer_function picture_sprite_observer = NULL;

static bool bit(uint32_t value, int number)
{
	return (value >> number) & 1;
}

/* x >> count, rounding down for negative numbers too */
static int shift_down(int value, int count)
{
	return value >= 0 ? value >> count : ~(~value >> count);
}

static uint32_t big_endian_word(const uint8_t *at)
{
	return (uint32_t)at[0] << 24 | (uint32_t)at[1] << 16 | (uint32_t)at[2] << 8 | at[3];
}

/* ---- tiles and text cells ---- */

/* The pen (0-15) of a pixel of a 16x16 tile: rows of 8 bytes, two pens a byte with the high nibble
   first, and the byte pairs of each half of the row swapped */
static int tile_pen(uint32_t tile, int x, int y)
{
	static const uint8_t byte_of_column[16] = { 0, 0, 2, 2, 1, 1, 3, 3, 4, 4, 6, 6, 5, 5, 7, 7 };
	const uint8_t value = video.tiles[(size_t)(tile % video.tile_count) * 128 + y * 8 + byte_of_column[x]];

	return (x & 1) ? (value & 0x0f) : (value >> 4);
}

/* A pixel of a tilemap page (32 x 16 cells, 512 x 256 pixels) */
static uint16_t page_pixel(int page, int bank, int y, int x)
{
	const struct video_cell *cell = &video_state.page[page].cell[y >> 4][x >> 4];
	const uint32_t tile = (uint32_t)bank << 13 | cell->tile;
	const int column = cell->flip_x ? 15 - (x & 15) : (x & 15);
	const int line = cell->flip_y ? 15 - (y & 15) : (y & 15);
	const int pen = tile_pen(tile, column, line);

	return pen ? (uint16_t)(cell->palette << 4 | pen) : 0;
}

/* A pixel of the text plane (64 x 32 cells of 8x8, a 512 x 256 map); the characters are in the tile memory too,
   32 bytes each, four bytes a row, the high nibble first */
static uint16_t text_pixel(const struct video_frame *frame, int y, int x)
{
	const uint16_t cell = video_tile_memory_word((uint32_t)frame->text_page << 11 | (uint32_t)(y >> 3) << 6
		| (uint32_t)(x >> 3));
	const uint32_t character = (uint32_t)frame->text_font_bank << 9 | (cell & 0x1ff);
	const uint8_t value = video_tile_memory_byte(character * 32 + (y & 7) * 4 + (x & 7) / 2);
	const int pen = (x & 1) ? (value & 0x0f) : (value >> 4);

	return pen ? (uint16_t)(((cell >> 9) & 0x7f) << 4 | pen) : 0;
}

/* ---- the layers ---- */

/* One row of a layer through its runs, which alternate between drawn and cleared starting with the first.
   Overlapping windows can make a run start before the last one ended: it is drawn again. */
static void draw_row(layer *out, int y, const struct video_runs *list, pixel_source pixel, const void *row)
{
	const uint16_t *runs = list->lists[list->list_of_row[y]];
	bool drawn = list->first_drawn;
	uint16_t *pixels = out->pixels[y];
	const int right = video.list.width - 1;
	int transparent = 0;

	for (;; runs++, drawn = !drawn)
	{
		if (drawn)
		{
			for (int x = runs[0]; x < runs[1] && x < WIDTH; x++)
			{
				pixels[x] = pixel(row, x);
				transparent += pixels[x] == 0;
			}
		}
		else
		{
			for (int x = runs[0]; x < runs[1] && x < WIDTH; x++)
				pixels[x] = 0;
			transparent += runs[1] - runs[0];
		}
		if (runs[1] > right)
			break;
	}
	out->empty[y] = transparent == right + 1;
}

typedef struct plane_row
{
	int pages[2];       /* left and right page of the row's half */
	int bank;
	int line;           /* the row within the pages */
	uint32_t x_start;
	uint32_t x_step;
} plane_row;

static uint16_t zoomed_pixel(const void *source, int x)
{
	const plane_row *row = (const plane_row *)source;
	const uint32_t column = row->x_start + row->x_step * (uint32_t)x;

	return page_pixel(row->pages[(column >> 29) & 1], row->bank, row->line, (column >> 20) & 0x1ff);
}

static uint16_t scrolled_pixel(const void *source, int x)
{
	const plane_row *row = (const plane_row *)source;
	const uint32_t column = row->x_start + row->x_step * (uint32_t)x;

	return page_pixel(row->pages[(column >> 9) & 1], row->bank, row->line, column & 0x1ff);
}

/* Every cell of the pages a plane shows, to picture_tile_observer */
static void observe_tilemap(int number, const struct video_plane_list *plane)
{
	for (int index = 0; index < 4; index++)
	{
		bool seen = false;

		for (int earlier = 0; earlier < index; earlier++)
			seen = seen || plane->pages[earlier] == plane->pages[index];
		if (seen)
			continue;
		for (uint32_t cell = 0; cell < 32 * 16; cell++)
		{
			const uint16_t word = video_tile_memory_word((uint32_t)plane->pages[index] << 9 | cell);

			picture_tile_observer(number, (uint32_t)plane->bank << 13 | (word & 0x1fff), (word >> 4) & 0x1ff);
		}
	}
}

static void draw_plane(int number, const struct video_plane_list *plane)
{
	uint32_t source_y = plane->zoomed.y_start;

	for (int y = 0; y < HEIGHT; y++, source_y += plane->zoomed.y_step)
	{
		plane_row row;
		int half;

		row.bank = plane->bank;
		if (number < 2)
		{
			half = (source_y >> 27) & 2;
			row.line = (source_y >> 20) & 0xff;
			row.x_start = plane->zoomed.x_start;
			row.x_step = plane->zoomed.x_step;
		}
		else
		{
			half = (plane->line[y].source_y >> 7) & 2;
			row.line = plane->line[y].source_y & 0xff;
			row.x_start = (uint32_t)plane->line[y].x_start;
			row.x_step = (uint32_t)plane->line[y].x_step;
		}
		row.pages[0] = plane->pages[half];
		row.pages[1] = plane->pages[half + 1];
		draw_row(&video.layers[VIDEO_MIX_PLANE_0 + number], y, &plane->runs, number < 2 ? zoomed_pixel : scrolled_pixel,
			&row);
	}
	if (picture_tile_observer != NULL)
		observe_tilemap(number, plane);
}

/* The text plane; the screen's flip turns the whole 512 x 256 map */
static void draw_text(const struct video_frame *frame)
{
	for (int y = 0; y < HEIGHT; y++)
		for (int x = 0; x < frame->width; x++)
			video.layers[VIDEO_MIX_TEXT].pixels[y][x] = frame->text_flip ? text_pixel(frame, 255 - y, 511 - x)
				: text_pixel(frame, y, x);
}

typedef struct bitmap_row
{
	const struct video_bitmap_list *bitmap;
	uint32_t start;
} bitmap_row;

static uint16_t bitmap_pixel(const void *source, int x)
{
	const bitmap_row *row = (const bitmap_row *)source;
	const int column = (x + row->bitmap->x_scroll) & 0x1ff;
	int pixel;

	if (row->bitmap->bits8)
	{
		pixel = video_tile_memory_byte(row->start + (uint32_t)column) + row->bitmap->color;
		return (pixel & 0xff) ? (uint16_t)pixel : 0;
	}
	pixel = ((video_tile_memory_word(row->start + (uint32_t)column / 4) >> (4 * (column & 3))) & 0x0f)
		+ row->bitmap->color;
	return (pixel & 0x0f) ? (uint16_t)pixel : 0;
}

/* (a layer not drawn is not in the mixer's lists: its buffer keeps what it had) */
static void draw_layers(const struct video_frame *frame)
{
	for (int number = 0; number < 4; number++)
		if (frame->plane[number].drawn)
			draw_plane(number, &frame->plane[number]);
	if (frame->text_drawn)
		draw_text(frame);
	if (frame->bitmap.drawn)
		for (int y = 0; y < HEIGHT; y++)
		{
			const bitmap_row row = { &frame->bitmap, frame->bitmap.row[y] };

			draw_row(&video.layers[VIDEO_MIX_BITMAP], y, &frame->bitmap.runs, bitmap_pixel, &row);
		}
	for (int y = 0; y < HEIGHT; y++)
		for (int x = 0; x < frame->width; x++)
			video.layers[VIDEO_MIX_BACKDROP].pixels[y][x] = frame->backdrop[y];
}

/* ---- sprites ---- */

static void put_sprite_pixel(const struct video_sprite_draw *sprite, uint16_t *row, bool outside_row, int x, int pen,
	int skipped_pen)
{
	int pixel;

	if (x < sprite->inside.left || x > sprite->inside.right || pen == skipped_pen)
		return;
	if (outside_row && x >= sprite->outside.left && x <= sprite->outside.right)
		return;
	if (!sprite->indirect)
	{
		if (pen == 0)
			return;
		pixel = sprite->color | pen;
	}
	else
	{
		pixel = sprite->bits8 ? sprite->table[pen >> 4] | (pen & 0x0f) : sprite->table[pen];
		if ((pixel & sprite->transparent_bits) == sprite->transparent_bits)
			return;
	}
	if (!sprite->shadow)
		row[x] = (uint16_t)pixel;
	else
		row[x] &= 0x7fff;
}

/* A 32-bit word of sprite graphics: from the ROM bank, or from the sprite list's memory (the low byte of each of
   its words first) */
static uint32_t sprite_graphics(bool from_ram, uint32_t bank, uint32_t index)
{
	if (from_ram)
	{
		const uint16_t first = video_list_word((index & 0x7fff) * 2);
		const uint16_t second = video_list_word((index & 0x7fff) * 2 + 1);
		const uint8_t bytes[4] = { (uint8_t)first, (uint8_t)(first >> 8), (uint8_t)second, (uint8_t)(second >> 8) };

		return big_endian_word(bytes);
	}
	return big_endian_word(&video.sprite_rom[(size_t)(((bank << 20) | (index & 0xfffff)) % video.sprite_rom_words) * 4]);
}

/* One row of a sprite: words of 8 pens (4 bits) or 4 (8 bits), each pen repeated or skipped by the
   zoom. The first and last pen of a word are transparent at all ones (unless the sprite is opaque),
   and a word that ends with them ends the row. */
static void draw_sprite_row(const struct video_sprite_draw *sprite, uint16_t *out, bool outside_row, uint32_t address)
{
	const int bits = sprite->bits8 ? 8 : 4;
	const int pens = 32 / bits;
	const int pen_mask = (1 << bits) - 1;
	int x_accumulator = 0;
	int x = sprite->x;

	while (x != sprite->x_end)
	{
		const uint32_t word = sprite_graphics(sprite->from_ram, sprite->bank, address++);
		int pen = 0;

		for (int index = 0; index < pens; index++)
		{
			const int skipped_pen = (index == 0 || index == pens - 1) ? sprite->end_pen : 0;

			pen = (int)(word >> (32 - bits * (index + 1))) & pen_mask;
			while (x_accumulator < 0x10000 && x != sprite->x_end)
			{
				put_sprite_pixel(sprite, out, outside_row, x, pen, skipped_pen);
				x += sprite->x_delta;
				x_accumulator += sprite->x_zoom;
			}
			x_accumulator -= 0x10000;
		}
		if (sprite->end_pen != 0 && pen == pen_mask)
			break;
	}
}

static void draw_sprite(const struct video_sprite_draw *sprite, void *context)
{
	uint32_t address = sprite->address;
	int y_accumulator = 0;

	(void)context;
	if (picture_sprite_observer != NULL && !sprite->from_ram)
	{
		/* the pixel each pen puts in the buffer, as put_sprite_pixel works it out */
		uint16_t pixels[256];
		const int pens = sprite->bits8 ? 256 : 16;

		for (int pen = 0; pen < pens; pen++)
			pixels[pen] = (uint16_t)(!sprite->indirect ? (sprite->color | pen)
				: (sprite->bits8 ? sprite->table[pen >> 4] | (pen & 0x0f) : sprite->table[pen]));
		picture_sprite_observer(sprite->bank << 20 | (address & 0xfffff), sprite->source_width,
			sprite->source_height, sprite->bits8, sprite->end_pen == 0, pixels);
	}
	if (!sprite->visible)
		return;
	for (int row = sprite->y; row != sprite->y_end; row += sprite->y_delta)
	{
		if (row >= sprite->inside.top && row <= sprite->inside.bottom)
			draw_sprite_row(sprite, video.sprites[video.shown_sprites ^ 1][row],
				row >= sprite->outside.top && row <= sprite->outside.bottom, address);
		/* the zoom steps through the source rows */
		y_accumulator += sprite->y_zoom;
		address += (uint32_t)(sprite->source_width * (y_accumulator >> 16));
		y_accumulator &= 0xffff;
	}
}

void picture_sprites(void)
{
	uint16_t *shown = &video.sprites[video.shown_sprites][0][0];

	for (size_t index = 0; index < (size_t)HEIGHT * WIDTH; index++)
		shown[index] = 0xffff;
	video.shown_sprites ^= 1;
	video_state.sprites_shown = video_state.settings.sprites;
	video_sprite_list_draws(video.sprite_banks, draw_sprite, NULL);
}

/* ---- the mixer ---- */

/* The first layer down the list that is not transparent there; the backdrop always is. A sprite pixel
   all ones lets the layers below show, and the shadow pen darkens them. */
static const struct video_mix_layer *top_layer(const struct video_mix_layer *entry, const uint16_t *const *rows,
	int x, int sprite_pixel, const struct video_mix_list *mix, int *pixel, int *shadow)
{
	for (;; entry++)
	{
		if (entry->index != VIDEO_MIX_SPRITES)
		{
			*pixel = rows[entry->index][x] & 0x1fff;
			if (*pixel != 0 || entry->index == VIDEO_MIX_BACKDROP)
				return entry;
			continue;
		}
		*pixel = sprite_pixel;
		*shadow = ~sprite_pixel & mix->shadow_mask;
		if ((sprite_pixel & 0x7fff) != 0x7fff)
		{
			*pixel = sprite_pixel & mix->sprite_bits;
			if ((*pixel & 0x7ffe) != mix->shadow_pen)
				return entry;
			*shadow = 1;
		}
	}
}

static uint16_t palette_color(const struct video_mix_layer *entry, int pixel)
{
	return video_state.colour[(entry->palette_base + ((pixel >> entry->shift) & 0xfff0) + (pixel & 0x0f)) & 0x3fff];
}

uint16_t picture_tile_pen_color(int tilemap, uint16_t color, int pen)
{
	const struct video_mixing *setting = &video_state.mixer.layer[VIDEO_MIX_PLANE_0 + tilemap];
	struct video_mix_layer layer;

	layer.palette_base = (uint16_t)(setting->palette_base << 6);
	layer.shift = setting->shift;
	return palette_color(&layer, ((color & 0x1ff) << 4 | (pen & 0x0f)) & 0x1fff);
}

uint16_t picture_sprite_pixel_color(uint16_t pixel)
{
	/* (the group's place in the pixel and its settings, as video_frame_list picks them) */
	struct video_mix_list *mix = &video.list.mix;
	const struct video_mix_layer *entry;
	int group;

	video_frame_list(&video.list);
	group = (pixel >> mix->group_shift) & mix->group_mask;
	entry = mix->orders[group];
	while (entry->index != VIDEO_MIX_SPRITES)
		entry++;
	return palette_color(entry, pixel & (((1 << mix->group_shift) - 1) & 0x3fff));
}

static void mix_frame(const struct video_frame *frame)
{
	const struct video_mix_list *mix = &frame->mix;
	const int width = frame->width;
	int sprite_y = mix->sprites_flip_y ? HEIGHT - 1 : 0;
	const int sprite_dy = mix->sprites_flip_y ? -1 : 1;

	for (int y = 0; y < HEIGHT; y++, sprite_y += sprite_dy)
	{
		const uint16_t *rows[VIDEO_MIX_LAYERS];
		int sprite_x = mix->sprites_flip_x ? width - 1 : 0;
		const int sprite_dx = mix->sprites_flip_x ? -1 : 1;

		for (int index = VIDEO_MIX_TEXT; index <= VIDEO_MIX_BITMAP; index++)
			rows[index] = video.layers[index].empty[y] ? transparent_row : video.layers[index].pixels[y];
		rows[VIDEO_MIX_SPRITES] = video.sprites[video.shown_sprites][sprite_y];
		rows[VIDEO_MIX_BACKDROP] = video.layers[VIDEO_MIX_BACKDROP].pixels[y];

		for (int x = 0; x < width; x++, sprite_x += sprite_dx)
		{
			const int sprite_pixel = rows[VIDEO_MIX_SPRITES][sprite_x];
			const int group = (sprite_pixel >> mix->group_shift) & mix->group_mask;
			int shadow = 0;
			int pixel;
			const struct video_mix_layer *first = top_layer(mix->orders[group], rows, x, sprite_pixel, mix, &pixel,
				&shadow);
			uint16_t color = palette_color(first, pixel);
			int red = (color & 0x1f) + mix->offsets[first->offsets][0];
			int green = ((color >> 5) & 0x1f) + mix->offsets[first->offsets][1];
			int blue = ((color >> 10) & 0x1f) + mix->offsets[first->offsets][2];

			if (first->blend != 0)
			{
				int below;
				const struct video_mix_layer *second = top_layer(first + 1, rows, x, sprite_pixel, mix, &below,
					&shadow);

				if (bit(first->blend, second->index)
					&& (second->index != VIDEO_MIX_SPRITES || bit(first->sprite_blend, group)))
				{
					const int factor = mix->blend_factor;

					color = palette_color(second, below);
					red = shift_down(red * (7 - factor) + ((color & 0x1f) + mix->offsets[second->offsets][0]) * (factor + 1), 3);
					green = shift_down(green * (7 - factor) + (((color >> 5) & 0x1f) + mix->offsets[second->offsets][1]) * (factor + 1), 3);
					blue = shift_down(blue * (7 - factor) + (((color >> 10) & 0x1f) + mix->offsets[second->offsets][2]) * (factor + 1), 3);
				}
			}
			if (shadow)
			{
				red = shift_down(red, 1);
				green = shift_down(green, 1);
				blue = shift_down(blue, 1);
			}
			red = red > 31 ? 31 : (red > 0 ? red : 0);
			green = green > 31 ? 31 : (green > 0 ? green : 0);
			blue = blue > 31 ? 31 : (blue > 0 ? blue : 0);
			video.frame[y][x] = (uint32_t)red << 19 | (uint32_t)green << 11 | (uint32_t)blue << 3;
		}
	}
}

/* ---- the frame ---- */

void picture_draw_frame(void)
{
	struct video_frame *frame = &video.list;

	video.width = video_state.settings.wide ? 416 : 320;
	if (!video_state.settings.display_on)
	{
		for (int y = 0; y < HEIGHT; y++)
			memset(video.frame[y], 0, (size_t)video.width * sizeof(video.frame[y][0]));
		return;
	}
	video_frame_list(frame);
	draw_layers(frame);
	mix_frame(frame);
}

static void forget_blank_tiles(void);

void picture_init(const uint8_t *tiles, size_t tiles_size, const uint8_t *sprites, size_t sprites_size)
{
	memset(&video, 0, sizeof(video));
	forget_blank_tiles();
	video.tiles = tiles;
	video.tile_count = (uint32_t)(tiles_size / 128);
	video.sprite_rom = sprites;
	video.sprite_rom_words = (uint32_t)(sprites_size / 4);
	video.sprite_banks = video.sprite_rom_words >> 20;
	video.width = 320;
	game_hooks.sprites_due = picture_sprites;
	game_hooks.frame_shown = picture_draw_frame;
}

/* ---- what a port asks (video/port_picture.h) ---- */

#define BLANK_TILES_MOST 0x8000    /* 4 banks of 8192 tiles */

static uint8_t blank_tiles[BLANK_TILES_MOST];    /* by tile: 0 not looked at yet, 1 blank, 2 drawn */

static void forget_blank_tiles(void)
{
	memset(blank_tiles, 0, sizeof(blank_tiles));
}

bool picture_cell_blank(uint16_t cell)
{
	const struct video_settings *settings = &video_state.settings;
	const uint32_t bank = (settings->external_bank & 1u) << 1 | (settings->tile_bank ? 1u : 0u);
	const uint32_t tile = (bank << 13 | (cell & 0x1fff)) % video.tile_count % BLANK_TILES_MOST;

	if (blank_tiles[tile] == 0)
	{
		const uint8_t *bytes = &video.tiles[(size_t)tile * 128];
		int index = 0;

		while (index < 128 && bytes[index] == 0)
			index++;
		blank_tiles[tile] = index == 128 ? 1 : 2;
	}
	return blank_tiles[tile] == 1;
}

int picture_tile_pen(uint32_t tile, int x, int y)
{
	return tile_pen(tile, x & 15, y & 15);
}

void picture_set_cells(const uint16_t *words, const uint8_t *marks)
{
	own_words = words;
	own_marks = words ? marks : NULL;
}

void picture_set_wide(bool wide)
{
	video.wide = wide;
}

int picture_side(void)
{
	return video.side;
}

const uint32_t *picture_frame(int *width)
{
	if (width)
		*width = video.width;
	return &video.frame[0][0];
}

uint64_t picture_frame_hash(void)
{
	uint64_t hash = 0xcbf29ce484222325ull;

	for (int y = 0; y < HEIGHT; y++)
		for (int x = 0; x < video.width; x++)
			for (int shift = 0; shift < 24; shift += 8)
				hash = (hash ^ ((video.frame[y][x] >> shift) & 0xff)) * 0x100000001b3ull;
	return hash;
}
