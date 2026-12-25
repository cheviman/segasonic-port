/**
 *    Name:        video_draw.c
 *    Description: the picture's pixels (video/picture.h): the lists of a frame (video/frame.h)
 *                 drawn from the native state (video/native.h) and the assets' tiles and sprites
 *    Version:     0.2.0
 *    Created:     22-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Behavior as MAME's sega/segas32_v.cpp (Aaron Giles), pixel for pixel.
 *    MAME's terms are in tools/reference/mame/LICENSE. Every layer draws a palette offset per pixel (0 is
 *    transparent); the sprites were drawn before, into the hidden one of two buffers, when the list was sent; the
 *    mixer takes, pixel by pixel, the topmost layer that is not transparent.
 *
 *    A row of the frame needs nothing of the others: its layers are drawn into rows of pixels of its own and mixed at
 *    once, so what the mixer reads is still in the processor's nearest cache, and the rows can be shared among threads
 *    (picture_workers.c). The planes and the text are drawn a cell at a time, and the palette is turned into the
 *    frame's colours before the rows, when it changed.
 */
#include "video/picture.h"

#include "game/port.h"
#include "video/frame.h"
#include "video/native.h"
#include "video/port_picture.h"

#include <string.h>

#define WIDTH   PICTURE_MAX_WIDTH
#define HEIGHT  PICTURE_HEIGHT

/* The sprites' buffers have room at the left for the wider picture's side: the column 0 of the original's picture is
   SPRITES_LEFT whether the picture is wide or not */
#define SPRITES_LEFT   PICTURE_WIDE_SIDE
#define SPRITES_WIDTH  (SPRITES_LEFT + WIDTH)
#define NO_SPRITE      0xffff

#define COLOUR_OFFSETS  3       /* sets of them: the mixer's two, and none */

/* The palette as the frame's pixels, with each set of the mixer's colour offsets, and what each was made of */
struct lit_palette
{
	uint32_t colour[COLOUR_OFFSETS * VIDEO_COLOURS];
	struct
	{
		bool made;
		int offsets[3];
		uint16_t palette[VIDEO_COLOURS];
	} from[COLOUR_OFFSETS];
};

/* A row of the frame as its layers drew it: a palette offset per pixel, and the layers with nothing in it */
struct row_layers
{
	uint16_t pixels[VIDEO_MIX_LAYERS][WIDTH];    /* (the sprites' is unused: they have their own buffers) */
	bool empty[VIDEO_MIX_LAYERS];
};

/* The source of one row of a layer: 'count' of its pixels from the frame's column 'x' on into 'pixels' */
typedef void (*pixel_source)(const void *row, int x, int count, uint16_t *pixels);

static struct
{
	const uint8_t *tiles;
	uint32_t tile_count;
	const uint8_t *sprite_rom;
	uint32_t sprite_rom_words;
	uint32_t sprite_banks;                  /* of 4 MB */

	uint16_t sprites[2][HEIGHT][SPRITES_WIDTH];    /* one is shown, the list draws into the other */
	int sprites_screen[2];                  /* how wide the sprites' screen was for the list drawn in it: 320 or 416 */
	int shown_sprites;
	uint32_t frame[HEIGHT][WIDTH];
	struct video_frame list;
	struct lit_palette lit;
	int width;                              /* the last frame's, and how far right the original's picture is in it */
	int side;
} video;

/* picture_set_cells: a port's cells, and the marks of those that take the game's place */
static const uint16_t *own_words;
static const uint8_t *own_marks;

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

/* ---- tiles ---- */

/* A row of a 16x16 tile is 8 bytes, two pens a byte with the high nibble first, and the byte pairs of each half of the
   row swapped: the byte each pair of pens is in */
static const uint8_t byte_of_pens[8] = { 0, 2, 1, 3, 4, 6, 5, 7 };

static const uint8_t *tile_row(uint32_t tile, int y)
{
	if (tile >= video.tile_count)    /* (no tile is, with the game's: a division a cell is worth leaving out) */
		tile %= video.tile_count;
	return &video.tiles[(size_t)tile * 128 + (size_t)y * 8];
}

/* A byte's two pens as two pixels, and which of them take the cell's colour (all ones: pen 0 is transparent); then the
   same with the right one first, for the cells turned left to right */
static struct pen_pair
{
	uint16_t pens[2];
	uint16_t drawn[2];
} pen_pairs[2][256];

static void make_pen_pairs(void)
{
	for (uint32_t byte = 0; byte < 256; byte++)
		for (uint32_t place = 0; place < 2; place++)
		{
			const uint16_t pen = place == 0 ? (uint16_t)(byte >> 4) : (uint16_t)(byte & 0x0f);

			for (uint32_t turned = 0; turned < 2; turned++)
			{
				pen_pairs[turned][byte].pens[place ^ turned] = pen;
				pen_pairs[turned][byte].drawn[place ^ turned] = pen ? 0xffff : 0;
			}
		}
}

/* (a cell's row with nothing in it: a copy of a known size is a few stores where a memset is a call) */
static const uint16_t no_pixels[16];

/* ('colors' is the color twice, one a pixel) */
static void put_pen_pair(uint16_t *pixels, const struct pen_pair *pair, uint32_t colors)
{
	uint32_t pens;
	uint32_t drawn;

	memcpy(&pens, pair->pens, sizeof(pens));
	memcpy(&drawn, pair->drawn, sizeof(drawn));
	pens |= drawn & colors;
	memcpy(pixels, &pens, sizeof(pens));
}

/* ---- the planes ---- */

typedef struct plane_row
{
	uint32_t first_cell[2];    /* the row of cells in the left and the right page of the row's half, by cell number */
	uint32_t bank;             /* of tiles, above the cell's */
	int line;                  /* the row within the cells */
	uint32_t x_start;          /* the source's column at the frame's left edge and its step, in 12.20 */
	uint32_t x_step;
} plane_row;

/* The 16 pixels of a cell in a plane's row; 'place' is the cell's column in the two pages, 0 to 63 */
static void cell_pixels(const plane_row *row, uint32_t place, uint16_t *pixels)
{
	const uint32_t number = row->first_cell[place >> 5] + (place & 31);
	struct video_cell cell = *video_cell_of_word(number);
	const struct pen_pair *pairs;
	const uint8_t *bytes;
	uint32_t colors;
	uint32_t turn;

	if (own_marks != NULL && own_marks[number] != 0)
	{
		cell.tile = own_words[number] & 0x1fff;
		cell.palette = (own_words[number] >> 4) & 0x1ff;
		cell.flip_x = (own_words[number] >> 14) & 1;
		cell.flip_y = (uint8_t)(own_words[number] >> 15);
	}
	bytes = tile_row(row->bank | cell.tile, cell.flip_y ? 15 - row->line : row->line);
	if ((bytes[0] | bytes[1] | bytes[2] | bytes[3] | bytes[4] | bytes[5] | bytes[6] | bytes[7]) == 0)
	{
		memcpy(pixels, no_pixels, 16 * sizeof(*pixels));
		return;
	}
	colors = ((uint32_t)cell.palette << 4) * 0x10001u;
	pairs = pen_pairs[cell.flip_x ? 1 : 0];
	turn = cell.flip_x ? 7 : 0;
	for (uint32_t pair = 0; pair < 8; pair++)
		put_pen_pair(&pixels[2 * pair], &pairs[bytes[byte_of_pens[pair ^ turn]]], colors);
}

/* A row of a plane: the pages are 32 x 16 cells, 512 x 256 pixels, one beside the other */
static void plane_pixels(const void *source, int x, int count, uint16_t *pixels)
{
	const plane_row *row = (const plane_row *)source;
	const uint32_t step = row->x_step;
	uint32_t column = row->x_start + step * (uint32_t)x;

	while (count > 0)
	{
		const uint32_t place = (column >> 24) & 0x3f;
		uint16_t cell[16];

		if (step == 1u << 20 && ((column >> 20) & 15) == 0 && count >= 16)
		{
			/* (a whole cell, as nearly all are) */
			cell_pixels(row, place, pixels);
			pixels += 16;
			count -= 16;
			column += 16u << 20;
			continue;
		}
		cell_pixels(row, place, cell);
		do
		{
			*pixels++ = cell[(column >> 20) & 15];
			column += step;
		} while (--count > 0 && ((column >> 24) & 0x3f) == place);
	}
}

static bool all_transparent(const uint16_t *pixels, int count)
{
	uint64_t four;

	for (; count >= 4; count -= 4, pixels += 4)
	{
		memcpy(&four, pixels, sizeof(four));
		if (four != 0)
			return false;
	}
	while (count > 0 && pixels[count - 1] == 0)
		count--;
	return count == 0;
}

/* The runs go from the left edge to the right one and never back, as they do unless a window ends before it starts or
   starts past the edge */
static bool runs_in_order(const uint16_t *runs, int width)
{
	while (runs[1] >= runs[0] && runs[1] < width)
		runs++;
	return runs[1] == width && runs[0] <= width;
}

/* One row of a layer through its runs, which alternate between drawn and cleared starting with the first.
   Overlapping windows can make a run start before the last one ended: it is drawn again. Hands back whether all of it
   is transparent. With runs out of order MAME's count is kept: a pixel drawn twice counts twice, and the layer is left
   out when the count comes to the row's width */
static bool draw_row(uint16_t *pixels, int y, int width, const struct video_runs *list, pixel_source source,
	const void *row)
{
	const uint16_t *runs = list->lists[list->list_of_row[y]];
	const bool in_order = runs_in_order(runs, width);
	bool drawn = list->first_drawn;
	int transparent = 0;

	for (;; runs++, drawn = !drawn)
	{
		const int count = (runs[1] < WIDTH ? runs[1] : WIDTH) - runs[0];
		uint16_t *run = &pixels[runs[0]];

		if (count > 0 && drawn)
			source(row, runs[0], count, run);
		else if (count > 0)
			memset(run, 0, (size_t)count * sizeof(*run));
		if (!drawn)
			transparent += runs[1] - runs[0];
		else if (!in_order)
			for (int x = 0; x < count; x++)
				transparent += run[x] == 0;
		if (runs[1] >= width)
			break;
	}
	return in_order ? all_transparent(pixels, width) : transparent == width;
}

static bool draw_plane_row(int number, const struct video_plane_list *plane, int y, int width, uint16_t *pixels)
{
	plane_row row;
	uint32_t half;
	uint32_t source_y;    /* in the half's pages */

	if (number < 2)
	{
		const uint32_t at = plane->zoomed.y_start + plane->zoomed.y_step * (uint32_t)y;

		half = (at >> 27) & 2;
		source_y = (at >> 20) & 0xff;
		row.x_start = plane->zoomed.x_start;
		row.x_step = plane->zoomed.x_step;
	}
	else
	{
		const struct video_scrolled_line *line = &plane->line[y];

		half = ((uint32_t)line->source_y >> 7) & 2;
		source_y = (uint32_t)line->source_y & 0xff;
		row.x_start = (uint32_t)line->x_start << 20;
		row.x_step = (uint32_t)line->x_step << 20;
	}
	for (uint32_t side = 0; side < 2; side++)
		row.first_cell[side] = (uint32_t)plane->pages[half + side] << 9 | (source_y >> 4) << 5;
	row.bank = (uint32_t)plane->bank << 13;
	row.line = source_y & 15;
	return draw_row(pixels, y, width, &plane->runs, plane_pixels, &row);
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

/* ---- the text and the bitmap ---- */

/* 'count' pixels of row 'y' of the text plane from its left, a cell at a time: 64 x 32 cells of 8x8, a 512 x 256 map.
   The characters are in the tile memory too, 32 bytes each, four bytes a row, the high nibble first. Hands back
   whether all of them are transparent */
static bool text_pixels(const struct video_frame *frame, uint32_t y, int count, uint16_t *pixels)
{
	const uint32_t cells = (uint32_t)frame->text_page << 11 | (y >> 3) << 6;
	uint32_t any = 0;

	for (int x = 0; x < count; x += 8, pixels += 8)
	{
		const uint16_t cell = video_tile_memory_word(cells | (uint32_t)(x >> 3));
		const uint32_t character = (uint32_t)frame->text_font_bank << 9 | (cell & 0x1ff);
		const uint32_t colors = ((uint32_t)((cell >> 9) & 0x7f) << 4) * 0x10001u;
		uint16_t words[2];

		words[0] = video_tile_memory_word(character * 16 + (y & 7) * 2);
		words[1] = video_tile_memory_word(character * 16 + (y & 7) * 2 + 1);
		if ((words[0] | words[1]) == 0)
		{
			memcpy(pixels, no_pixels, 8 * sizeof(*pixels));
			continue;
		}
		any = 1;
		for (int half = 0; half < 2; half++)
		{
			put_pen_pair(&pixels[4 * half], &pen_pairs[0][words[half] & 0xff], colors);
			put_pen_pair(&pixels[4 * half + 2], &pen_pairs[0][words[half] >> 8], colors);
		}
	}
	return any == 0;
}

/* The text plane, in the original's picture alone; the screen's flip turns the whole 512 x 256 map */
static bool draw_text_row(const struct video_frame *frame, int y, uint16_t *pixels)
{
	const int width = frame->width - 2 * frame->side;
	bool empty;

	if (frame->side != 0)
	{
		memset(pixels, 0, (size_t)frame->side * sizeof(*pixels));
		memset(&pixels[frame->side + width], 0, (size_t)frame->side * sizeof(*pixels));
		pixels += frame->side;
	}
	if (frame->text_flip)
	{
		uint16_t row[512];

		empty = text_pixels(frame, (uint32_t)(255 - y), 512, row);
		for (int x = 0; x < width; x++)
			pixels[x] = row[511 - x];
	}
	else
		empty = text_pixels(frame, (uint32_t)y, width, pixels);
	return empty;
}

typedef struct bitmap_row
{
	const struct video_bitmap_list *bitmap;
	uint32_t start;
} bitmap_row;

static void bitmap_pixels(const void *source, int x, int count, uint16_t *pixels)
{
	const bitmap_row *row = (const bitmap_row *)source;
	const struct video_bitmap_list *bitmap = row->bitmap;

	for (int index = 0; index < count; index++)
	{
		const uint32_t column = (uint32_t)(x + index + bitmap->x_scroll) & 0x1ff;
		int pixel;

		if (bitmap->bits8)
		{
			pixel = video_tile_memory_byte(row->start + column) + bitmap->color;
			pixels[index] = (pixel & 0xff) ? (uint16_t)pixel : 0;
			continue;
		}
		pixel = ((video_tile_memory_word(row->start + column / 4) >> (4 * (column & 3))) & 0x0f) + bitmap->color;
		pixels[index] = (pixel & 0x0f) ? (uint16_t)pixel : 0;
	}
}

/* ---- sprites ---- */

#define NO_PIXEL 0x10000u

/* The pixel each of a sprite's pens puts in the buffer, or NO_PIXEL: in the middle of a word of its graphics, where pen
   0 is transparent, and at the word's ends, where the end code is in its place (0 for an opaque sprite, with none) */
struct sprite_pens
{
	uint32_t middle[256];
	uint32_t end[256];
};

static uint16_t sprite_pen_pixel(const struct video_sprite_draw *sprite, int pen)
{
	if (!sprite->indirect)
		return (uint16_t)(sprite->color | pen);
	return (uint16_t)(sprite->bits8 ? sprite->table[pen >> 4] | (pen & 0x0f) : sprite->table[pen]);
}

static void find_sprite_pens(const struct video_sprite_draw *sprite, struct sprite_pens *out)
{
	const int pens = sprite->bits8 ? 256 : 16;

	for (int pen = 0; pen < pens; pen++)
	{
		const uint16_t pixel = sprite_pen_pixel(sprite, pen);
		const bool transparent = sprite->indirect
			? (pixel & sprite->transparent_bits) == sprite->transparent_bits : pen == 0;

		out->middle[pen] = transparent || pen == 0 ? NO_PIXEL : pixel;
		out->end[pen] = transparent || pen == sprite->end_pen ? NO_PIXEL : pixel;
	}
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
   and a word that ends with them ends the row. 'out' is the buffer's row at the original's column 0 */
static void draw_sprite_row(const struct video_sprite_draw *sprite, const struct sprite_pens *pens, uint16_t *out,
	bool outside_row, uint32_t address)
{
	const int bits = sprite->bits8 ? 8 : 4;
	const int last = 32 / bits - 1;
	const int word_end = (last + 1) << 16;
	const uint32_t pen_mask = (1u << bits) - 1;
	const int left = sprite->inside.left;
	const int right = sprite->inside.right;
	const int x_end = sprite->x_end;
	const int x_delta = sprite->x_delta;
	/* nearly all: a pixel a pen from left to right, over what is there, a word with nothing in it left out ('x_end' is
	   not past the clip) */
	const bool plain = sprite->x_zoom == 0x10000 && x_delta == 1 && !sprite->bits8 && !sprite->shadow && !outside_row
		&& pens->end[0] == NO_PIXEL;
	int at = 0;     /* the pen of the word the next pixel shows, 16.16 */
	int x = sprite->x;

	while (x != x_end)
	{
		const uint32_t word = sprite_graphics(sprite->from_ram, sprite->bank, address++);

		if (plain && x >= left && x_end - x >= 8)
		{
			if (word != 0)
				for (int index = 0; index < 8; index++)
				{
					const uint32_t pen = (word >> (28 - 4 * index)) & 0x0f;
					const uint32_t pixel = index == 0 || index == 7 ? pens->end[pen] : pens->middle[pen];

					if (pixel != NO_PIXEL)
						out[x + index] = (uint16_t)pixel;
				}
			x += 8;
			if (sprite->end_pen != 0 && (word & 0x0f) == 0x0f)
				break;
			continue;
		}
		for (; at < word_end && x != x_end; at += sprite->x_zoom, x += x_delta)
		{
			const int index = at >> 16;
			const uint32_t pen = (word >> (bits * (last - index))) & pen_mask;
			const uint32_t pixel = index == 0 || index == last ? pens->end[pen] : pens->middle[pen];

			if (pixel == NO_PIXEL || x < left || x > right)
				continue;
			if (outside_row && x >= sprite->outside.left && x <= sprite->outside.right)
				continue;
			if (!sprite->shadow)
				out[x] = (uint16_t)pixel;
			else
				out[x] &= 0x7fff;
		}
		at -= word_end;
		if (sprite->end_pen != 0 && (word & pen_mask) == pen_mask)
			break;
	}
}

static void draw_sprite(const struct video_sprite_draw *sprite, void *context)
{
	const struct video_area *inside = &sprite->inside;
	struct sprite_pens pens;
	uint32_t address = sprite->address;
	int y_accumulator = 0;

	(void)context;
	if (picture_sprite_observer != NULL && !sprite->from_ram)
	{
		uint16_t pixels[256];

		for (int pen = 0; pen < (sprite->bits8 ? 256 : 16); pen++)
			pixels[pen] = sprite_pen_pixel(sprite, pen);
		picture_sprite_observer(sprite->bank << 20 | (address & 0xfffff), sprite->source_width,
			sprite->source_height, sprite->bits8, sprite->end_pen == 0, pixels);
	}
	if (!sprite->visible)
		return;
	/* (none of its rows in the clip: nothing to draw) */
	if (sprite->y_delta > 0 ? sprite->y > inside->bottom || sprite->y_end <= inside->top
		: sprite->y < inside->top || sprite->y_end >= inside->bottom)
		return;
	find_sprite_pens(sprite, &pens);
	for (int row = sprite->y; row != sprite->y_end; row += sprite->y_delta)
	{
		if (row >= inside->top && row <= inside->bottom)
			draw_sprite_row(sprite, &pens, &video.sprites[video.shown_sprites ^ 1][row][SPRITES_LEFT],
				row >= sprite->outside.top && row <= sprite->outside.bottom, address);
		/* the zoom steps through the source rows */
		y_accumulator += sprite->y_zoom;
		address += (uint32_t)(sprite->source_width * (y_accumulator >> 16));
		y_accumulator &= 0xffff;
	}
}

void picture_sprites(void)
{
	memset(video.sprites[video.shown_sprites], 0xff, sizeof(video.sprites[0]));    /* (NO_SPRITE) */
	video.shown_sprites ^= 1;
	video_state.sprites_shown = video_state.settings.sprites;
	video.sprites_screen[video.shown_sprites ^ 1] = video_state.sprites_shown.wide ? 416 : 320;
	video_sprite_list_draws(video.sprite_banks, draw_sprite, NULL);
}

/* The buffer's row by the frame's columns: scanned as the sprites' flips say ('turned' holds it when it is not the
   buffer's own) */
static const uint16_t *sprites_row(const struct video_frame *frame, int y, uint16_t *turned)
{
	const uint16_t *row = &video.sprites[video.shown_sprites][frame->mix.sprites_flip_y ? HEIGHT - 1 - y : y]
		[SPRITES_LEFT - frame->side];
	/* (a list that went out for the wider picture, in a frame the game draws 416 wide after all: what is past the
	   sprites' screen was drawn for a side it does not have) */
	const int end = frame->side == 0 ? video.sprites_screen[video.shown_sprites] : frame->width;

	if (!frame->mix.sprites_flip_x && end >= frame->width)
		return row;
	for (int x = 0; x < frame->width; x++)
	{
		const int from = frame->mix.sprites_flip_x ? frame->width - 1 - x : x;

		turned[x] = from < end ? row[from] : NO_SPRITE;
	}
	return turned;
}

/* ---- the mixer ---- */

/* What the rows of a frame are drawn from */
struct frame_work
{
	const struct video_frame *frame;
	uint32_t listed;            /* the layers in the mixer's lists, by VIDEO_MIX_: the others need no pixels */
};

/* A layer of a row's list, and its row of pixels (NULL: the sprites) */
struct listed_layer
{
	const struct video_mix_layer *layer;
	const uint16_t *pixels;
};

static uint32_t palette_index(const struct video_mix_layer *entry, int pixel)
{
	return (uint32_t)(entry->palette_base + ((pixel >> entry->shift) & 0xfff0) + (pixel & 0x0f)) & 0x3fff;
}

static uint16_t palette_color(const struct video_mix_layer *entry, int pixel)
{
	return video_state.colour[palette_index(entry, pixel)];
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

/* A colour as a pixel of the frame, its channels kept between 0 and 31 */
static uint32_t frame_pixel(int red, int green, int blue)
{
	red = red > 31 ? 31 : (red > 0 ? red : 0);
	green = green > 31 ? 31 : (green > 0 ? green : 0);
	blue = blue > 31 ? 31 : (blue > 0 ? blue : 0);
	return (uint32_t)red << 19 | (uint32_t)green << 11 | (uint32_t)blue << 3;
}

/* The palette with a set of colour offsets, for the pixels that are nothing but their layer's colour. It changes in few
   frames and in few colours: a block that is as it was, with the offsets as they were, is not made again */
static void light_palette(int set, const int *offsets)
{
	enum { BLOCK = 256 };
	const uint16_t *palette = video_state.colour;
	uint32_t *colour = &video.lit.colour[set * VIDEO_COLOURS];
	uint16_t *from = video.lit.from[set].palette;
	const size_t offsets_size = sizeof(video.lit.from[set].offsets);
	const bool same_offsets = video.lit.from[set].made && memcmp(video.lit.from[set].offsets, offsets, offsets_size) == 0;

	for (int first = 0; first < VIDEO_COLOURS; first += BLOCK)
	{
		if (same_offsets && memcmp(&from[first], &palette[first], BLOCK * sizeof(*palette)) == 0)
			continue;
		memcpy(&from[first], &palette[first], BLOCK * sizeof(*palette));
		for (int index = first; index < first + BLOCK; index++)
			colour[index] = frame_pixel((palette[index] & 0x1f) + offsets[0], ((palette[index] >> 5) & 0x1f) + offsets[1],
				((palette[index] >> 10) & 0x1f) + offsets[2]);
	}
	memcpy(video.lit.from[set].offsets, offsets, offsets_size);
	video.lit.from[set].made = true;
}

/* A pixel of a painted row: where its colour is in the lit palette, or that it has to be mixed, or that no layer shows */
#define BLENDS   0xffff
#define NOTHING  0xfffe

/* A layer over those a row has. All of its pixels at once, which the compilers turn into vectors: finding each pixel's
   first layer from the top down is a jump a pixel nobody can foresee */
static void paint_layer(const struct listed_layer *entry, int width, uint16_t *at)
{
	const uint32_t base = entry->layer->palette_base;
	const uint32_t set = (uint32_t)entry->layer->offsets * VIDEO_COLOURS;
	const int shift = entry->layer->shift;
	const uint16_t *pixels = entry->pixels;

	if (entry->layer->blend != 0)
		for (int x = 0; x < width; x++)
			at[x] = (pixels[x] & 0x1fff) != 0 ? BLENDS : at[x];
	else
		for (int x = 0; x < width; x++)
		{
			const uint16_t pixel = pixels[x] & 0x1fff;
			const uint16_t place = (uint16_t)(((base + ((pixel >> shift) & 0xfff0) + (pixel & 0x0f)) & 0x3fff) + set);

			at[x] = pixel != 0 ? place : at[x];
		}
}

/* A sprite group's part in a row */
struct group_row
{
	struct listed_layer layers[VIDEO_MIX_LAYERS];    /* from the top down to the backdrop, without the empty ones */
	int count;
	int over;                   /* how many of them are over the group's sprites: all, when those are under the backdrop */
	uint32_t palette_base;      /* the sprites' */
	uint32_t set;
	int shift;
	uint16_t above[WIDTH];      /* the layers over the sprites, painted */
};

static void find_group_row(const struct video_mix_list *mix, int group, const struct row_layers *layers,
	struct group_row *out)
{
	const struct video_mix_layer *layer = mix->orders[group];

	out->count = 0;
	out->over = -1;
	out->palette_base = 0;
	out->set = 0;
	out->shift = 0;
	for (;; layer++)
	{
		struct listed_layer *entry = &out->layers[out->count];
		const bool is_sprites = layer->index == VIDEO_MIX_SPRITES;

		if (!is_sprites && layers->empty[layer->index])
			continue;
		if (is_sprites)
		{
			out->over = out->count;
			out->palette_base = layer->palette_base;
			out->set = (uint32_t)layer->offsets * VIDEO_COLOURS;
			out->shift = layer->shift;
		}
		entry->layer = layer;
		entry->pixels = is_sprites ? NULL : layers->pixels[layer->index];
		out->count++;
		if (layer->index == VIDEO_MIX_BACKDROP)
			break;
	}
	if (out->over < 0)
		out->over = out->count;
}

/* The first 'count' layers of a row without the sprites, one over the other from the last up */
static void paint_layers(const struct listed_layer *layers, int count, int width, uint16_t *at)
{
	uint16_t under = NOTHING;

	if (count > 0 && layers[count - 1].layer->index == VIDEO_MIX_BACKDROP)
	{
		/* (one colour, and never transparent) */
		const struct listed_layer *backdrop = &layers[--count];

		under = (uint16_t)(palette_index(backdrop->layer, backdrop->pixels[0] & 0x1fff)
			+ (uint32_t)backdrop->layer->offsets * VIDEO_COLOURS);
	}
	for (int x = 0; x < width; x++)
		at[x] = under;
	while (--count >= 0)
		if (layers[count].pixels != NULL)
			paint_layer(&layers[count], width, at);
}

/* The first layer down the list that is not transparent there; the backdrop always is. A sprite pixel
   all ones lets the layers below show, and the shadow pen darkens them. */
static const struct listed_layer *top_layer(const struct video_mix_list *mix, const struct listed_layer *entry, int x,
	int sprite_pixel, int *pixel, int *shadow)
{
	for (;; entry++)
	{
		if (entry->pixels != NULL)
		{
			*pixel = entry->pixels[x] & 0x1fff;
			if (*pixel != 0 || entry->layer->index == VIDEO_MIX_BACKDROP)
				return entry;
			continue;
		}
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

/* A pixel whose layer may blend with the one below it, or that is in a shadow */
static uint32_t blended_pixel(const struct video_mix_list *mix, const struct listed_layer *top, int x, int sprite_pixel,
	int pixel, int shadow)
{
	const struct video_mix_layer *first = top->layer;
	const int *offsets = mix->offsets[first->offsets];
	uint16_t color = palette_color(first, pixel);
	int red = (color & 0x1f) + offsets[0];
	int green = ((color >> 5) & 0x1f) + offsets[1];
	int blue = ((color >> 10) & 0x1f) + offsets[2];

	if (first->blend != 0)
	{
		const int group = (sprite_pixel >> mix->group_shift) & mix->group_mask;
		const struct video_mix_layer *second = top_layer(mix, top + 1, x, sprite_pixel, &pixel, &shadow)->layer;

		if (bit(first->blend, second->index)
			&& (second->index != VIDEO_MIX_SPRITES || bit(first->sprite_blend, group)))
		{
			const int above = 7 - mix->blend_factor;
			const int below = mix->blend_factor + 1;

			offsets = mix->offsets[second->offsets];
			color = palette_color(second, pixel);
			red = shift_down(red * above + ((color & 0x1f) + offsets[0]) * below, 3);
			green = shift_down(green * above + (((color >> 5) & 0x1f) + offsets[1]) * below, 3);
			blue = shift_down(blue * above + (((color >> 10) & 0x1f) + offsets[2]) * below, 3);
		}
	}
	if (shadow)
	{
		red = shift_down(red, 1);
		green = shift_down(green, 1);
		blue = shift_down(blue, 1);
	}
	return frame_pixel(red, green, blue);
}

/* The pixels of a row from 'x' to 'width' while they have no sprite and do not blend: 'clear' says where their colours
   are. Hands back the first it leaves. (What these two loops read is in locals: the compiler cannot know that a pixel
   written is not one of the mixer's settings, and would read them all again for each) */
static int show_clear(const uint16_t *clear, const uint16_t *sprites, int x, int width, uint32_t *to)
{
	const uint32_t *lit = video.lit.colour;

	while (x < width)
	{
		uint64_t four = 0;

		/* four at a time where they have no sprite (NO_SPRITE each), as most do */
		if (x + 4 <= width)
			memcpy(&four, &sprites[x], sizeof(four));
		if (four == ~(uint64_t)0 && clear[x] != BLENDS && clear[x + 1] != BLENDS && clear[x + 2] != BLENDS
			&& clear[x + 3] != BLENDS)
		{
			to[x] = lit[clear[x]];
			to[x + 1] = lit[clear[x + 1]];
			to[x + 2] = lit[clear[x + 2]];
			to[x + 3] = lit[clear[x + 3]];
			x += 4;
			continue;
		}
		if (sprites[x] != NO_SPRITE || clear[x] == BLENDS)
			break;
		to[x] = lit[clear[x]];
		x++;
	}
	return x;
}

/* The pixels of a row from 'x' to 'width' while their sprites are of group 'group', solid and in no shadow, or under a
   layer that does not blend. Hands back the first it leaves */
static int show_sprites(const struct video_mix_list *mix, const struct group_row *row, int group,
	const uint16_t *sprites, int x, int width, uint32_t *to)
{
	const uint32_t *lit = video.lit.colour;
	const uint32_t base = row->palette_base;
	const uint32_t set = row->set;
	const int shift = row->shift;
	const uint32_t bits = (uint32_t)mix->sprite_bits;
	const uint32_t shadow_pen = (uint32_t)mix->shadow_pen;
	const uint32_t shadow_mask = (uint32_t)mix->shadow_mask;
	const uint32_t group_bits = (uint32_t)mix->group_mask << mix->group_shift;
	const uint32_t of_group = (uint32_t)group << mix->group_shift;

	for (; x < width; x++)
	{
		const uint32_t sprite = sprites[x];
		const uint32_t pixel = sprite & bits;
		uint32_t at = row->above[x];

		if ((sprite & group_bits) != of_group || at == BLENDS)
			break;
		if (at == NOTHING)
		{
			if ((sprite & 0x7fff) == 0x7fff || (pixel & 0x7ffe) == shadow_pen || (~sprite & shadow_mask) != 0)
				break;
			at = ((base + ((pixel >> shift) & 0xfff0) + (pixel & 0x0f)) & 0x3fff) + set;
		}
		to[x] = lit[at];
	}
	return x;
}

/* A row of the frame from its layers. A pixel with no sprite, or with a solid one, is a colour of the lit palette unless
   its layer blends: those that blend, or are in a shadow, are mixed one by one from the group's list */
static void mix_row(const struct video_frame *frame, int y, const struct row_layers *layers)
{
	const struct video_mix_list *mix = &frame->mix;
	const int width = frame->width;
	uint32_t *to = video.frame[y];
	uint16_t turned[WIDTH];
	const uint16_t *sprites = sprites_row(frame, y, turned);
	uint16_t clear[WIDTH];
	struct group_row groups[16];
	uint32_t made = 0;    /* the groups found */
	int x;

	find_group_row(mix, 0, layers, &groups[0]);
	paint_layers(groups[0].layers, groups[0].count, width, clear);
	x = show_clear(clear, sprites, 0, width, to);
	while (x < width)
	{
		const int group = (sprites[x] >> mix->group_shift) & mix->group_mask;
		struct group_row *row = &groups[group];
		const int from = x;

		if (!bit(made, group))
		{
			find_group_row(mix, group, layers, row);
			paint_layers(row->layers, row->over, width, row->above);
			made |= 1u << group;
		}
		x = show_sprites(mix, row, group, sprites, x, width, to);
		if (x == from)
		{
			int shadow = 0;
			int pixel;
			const struct listed_layer *top = top_layer(mix, row->layers, x, sprites[x], &pixel, &shadow);

			to[x] = blended_pixel(mix, top, x, sprites[x], pixel, shadow);
			x++;
		}
		x = show_clear(clear, sprites, x, width, to);
	}
}

/* ---- the frame ---- */

/* Rows 'first' to 'last': each one's layers, and the mixing of them */
static void draw_rows(void *context, int first, int last)
{
	const struct frame_work *work = (const struct frame_work *)context;
	const struct video_frame *frame = work->frame;
	const int width = frame->width;
	struct row_layers layers;

	memset(layers.empty, 0, sizeof(layers.empty));
	for (int y = first; y <= last; y++)
	{
		for (int number = 0; number < 4; number++)
			if (bit(work->listed, VIDEO_MIX_PLANE_0 + number))
				layers.empty[VIDEO_MIX_PLANE_0 + number] = draw_plane_row(number, &frame->plane[number], y, width,
					layers.pixels[VIDEO_MIX_PLANE_0 + number]);
		if (bit(work->listed, VIDEO_MIX_TEXT))
			layers.empty[VIDEO_MIX_TEXT] = draw_text_row(frame, y, layers.pixels[VIDEO_MIX_TEXT]);
		if (bit(work->listed, VIDEO_MIX_BITMAP))
		{
			const bitmap_row row = { &frame->bitmap, frame->bitmap.row[y] };

			layers.empty[VIDEO_MIX_BITMAP] = draw_row(layers.pixels[VIDEO_MIX_BITMAP], y, width, &frame->bitmap.runs,
				bitmap_pixels, &row);
		}
		for (int x = 0; x < width; x++)
			layers.pixels[VIDEO_MIX_BACKDROP][x] = frame->backdrop[y];
		mix_row(frame, y, &layers);
	}
}

void picture_drawn_elsewhere(void)
{
	video.side = video_frame_wide && !video_state.settings.wide ? PICTURE_WIDE_SIDE : 0;
	video.width = (video_state.settings.wide ? 416 : 320) + 2 * video.side;
}

void picture_draw_frame(void)
{
	struct video_frame *frame = &video.list;
	struct frame_work work = { frame, 0 };
	uint32_t offsets_used = 0;

	picture_drawn_elsewhere();    /* (its width) */
	if (!video_state.settings.display_on)
	{
		memset(video.frame, 0, sizeof(video.frame));
		return;
	}
	video_frame_list(frame);
	for (int number = 0; number < 4 && picture_tile_observer != NULL; number++)
		if (frame->plane[number].drawn)
			observe_tilemap(number, &frame->plane[number]);

	/* (the groups' lists have the same layers, but for the sprites' settings) */
	for (int group = 0; group <= frame->mix.group_mask; group++)
		for (const struct video_mix_layer *layer = frame->mix.orders[group];; layer++)
		{
			work.listed |= 1u << layer->index;
			offsets_used |= 1u << layer->offsets;
			if (layer->index == VIDEO_MIX_BACKDROP)
				break;
		}
	for (int set = 0; set < COLOUR_OFFSETS; set++)
		if (bit(offsets_used, set))
			light_palette(set, frame->mix.offsets[set]);
	picture_workers_rows(draw_rows, &work, 0, HEIGHT - 1);
}

/* ---- what a port asks (video/port_picture.h) ---- */

#define BLANK_TILES_MOST 0x8000    /* 4 banks of 8192 tiles */

static uint8_t blank_tiles[BLANK_TILES_MOST];    /* by tile: 0 not looked at yet, 1 blank, 2 drawn */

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
	const uint8_t pens = tile_row(tile, y & 15)[byte_of_pens[(x & 15) >> 1]];

	return (x & 1) ? pens & 0x0f : pens >> 4;
}

void picture_set_cells(const uint16_t *words, const uint8_t *marks)
{
	own_words = words;
	own_marks = words ? marks : NULL;
}

void picture_cells(const uint16_t **words, const uint8_t **marks)
{
	*words = own_words;
	*marks = own_marks;
}

void picture_set_wide(bool wide)
{
	video_frame_wide = wide;
}

int picture_side(void)
{
	return video.side;
}

/* ---- the picture ---- */

void picture_init(const uint8_t *tiles, size_t tiles_size, const uint8_t *sprites, size_t sprites_size)
{
	memset(&video, 0, sizeof(video));
	memset(blank_tiles, 0, sizeof(blank_tiles));
	make_pen_pairs();
	video_frame_wide = false;
	video.tiles = tiles;
	video.tile_count = (uint32_t)(tiles_size / 128);
	video.sprite_rom = sprites;
	video.sprite_rom_words = (uint32_t)(sprites_size / 4);
	video.sprite_banks = video.sprite_rom_words >> 20;
	video.width = 320;
	video.sprites_screen[0] = video.sprites_screen[1] = 416;
	game_hooks.sprites_due = picture_sprites;
	game_hooks.frame_shown = picture_draw_frame;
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
