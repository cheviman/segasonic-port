/**
 *    Name:        video/bitmap.c
 *    Description: the bitmap layer: clearing it, its address, scroll and window, pixels, lines, spans and rectangles; an unused packed picture decoder and LZ unpacker
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* the edges of a rectangle still inside the window, as clip_rect_to_window gives them */
#define RECT_LEFT   1u
#define RECT_RIGHT  2u
#define RECT_TOP    4u
#define RECT_BOTTOM 8u

/* the bitmap clip and the drawing window: the screen, or the whole bitmap row for the window */
#define BITMAP_ROW_PIXELS 512

/* the step to the pixel above at 8 bpp */
#define ROW_UP (-512)

/* which way draw_line goes, as line_direction_steps is numbered */
#define LINE_UPWARDS   1u
#define LINE_LEFTWARDS 2u

/* color's 4 bits where pixel x sits in its byte: an even x in the low half, an odd one in the high */
static uint8_t color_nibble(uint32_t color, uint32_t x)
{
	return (x & 1u) != 0u ? (color & 0xFu) << 4 : color & 0xFu;
}

/* color with its low byte changed. The rest, which the original leaves in a colour, shows where a level line or a row of
   blocks repeats it. */
static uint32_t with_low_byte(uint32_t color, uint8_t low)
{
	return color - (uint8_t)color + low;
}

/* pixel x of the 4 bpp bitmap, in the byte at at */
static void set_pixel_4bpp(video_pixel at, uint32_t x, uint32_t color)
{
	const uint8_t other_pixel = (x & 1u) != 0u ? 0x0Fu : 0xF0u;

	video_bitmap_write8(at, (video_bitmap_read8(at) & other_pixel) | color_nibble(color, x));
}

/* count pixels of column x of the 4 bpp bitmap, from at on, row_step bytes apart */
static void draw_vertical_line_4bpp(video_pixel at, uint32_t x, uint32_t color, uint32_t count, uint32_t row_step)
{
	uint32_t i = 0;

	for (i = 0; i < count; i++)
		set_pixel_4bpp(at + i * row_step, x, color);
}

/* The bitmap layer set up: scroll 0, 0 at the depth is_8bpp gives, bitmap_address at 0, 0, the bitmap layer
   shown, the bitmap clip the screen (wide or not), and the drawing window (set_bitmap_window). */
static void set_up_bitmap_layer(uint8_t is_8bpp)
{
	uint16_t right = SCREEN_WIDTH - 1;

	set_bitmap_scroll(0u, is_8bpp);
	get_bitmap_address();
	video_planes_show(VIDEO_PLANE_BITMAP | VIDEO_OUTSIDE_BITMAP | VIDEO_WINDOWS_BITMAP);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_LEFT, 0u);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_TOP, 0u);
	if (video_mode(VIDEO_MODE_WIDE) != 0u)
		right = SCREEN_WIDTH_WIDE - 1;
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_RIGHT, right);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_BOTTOM, SCREEN_HEIGHT - 1);
	set_bitmap_window();
}

/* Unused: draws the packed picture at picture on the bitmap layer at 8 bpp: the bitmap layer set up, the tile
   layers off (the four of them hidden), the done marks cleared and the colour cache set up, read_picture_size
   and unpack_picture_pixels, then rotate_bitmap_for_monitor_flip. */
void draw_packed_picture(const uint8_t *picture)
{
	struct picture_colour_slot *colour_cache = game->bitmap_work.colours;
	uint16_t width = 0, height = 0;
	uint32_t bit_position = 0;

	set_up_bitmap_layer(1u);
	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
	video_picture_marks_clear(0u);
	init_picture_colour_cache(colour_cache);
	read_picture_size(picture, &width, &height, &bit_position);
	unpack_picture_pixels(picture, width, height, colour_cache, bit_position);
	rotate_bitmap_for_monitor_flip();
}

/* Unused: links the 16 slots of the colour cache (next, previous, colour) into a ring: slot n's
   next is n + 1 and its previous n - 1, colours 0; slot 15's next is 0 and slot 0's previous 15. */
void init_picture_colour_cache(struct picture_colour_slot *colour_cache)
{
	uint32_t i = 0;

	for (i = 0; i < 16; i++)
	{
		colour_cache[i].next = i + 1u;
		colour_cache[i].previous = i - 1u;
		colour_cache[i].colour = 0u;
	}
	colour_cache[15].next = 0u;
	colour_cache[0].previous = 15u;
}

/* Unused: reads two 16-bit numbers from the picture's bit stream at bit_position: the width and the
   height. */
void read_picture_size(const uint8_t *stream, uint16_t *width, uint16_t *height, uint32_t *bit_position)
{
	*width = packed_bits(stream, *bit_position);
	*bit_position += 16u;
	*height = packed_bits(stream, *bit_position);
	*bit_position += 16u;
}

/* The next bit of a packed stream. */
static uint32_t read_bit(const uint8_t *stream, uint32_t *bit_position)
{
	const uint32_t bit = packed_bits(stream, *bit_position) & 1u;

	*bit_position += 1u;
	return bit;
}

/* A gamma code of a packed stream: n 1 bits (15 at most) and one more bit, then n + 1 bits of value; the number
   is that value - 1 + 2 ^ (n + 1). */
static uint32_t read_gamma_code(const uint8_t *stream, uint32_t *bit_position)
{
	const uint32_t bits = packed_ones(stream, *bit_position, 15u) + 1u;
	uint32_t low_bits = 0;

	*bit_position += bits;
	low_bits = packed_bits(stream, *bit_position) & ((1u << bits) - 1u);
	*bit_position += bits;
	return low_bits - 1u + (1u << bits);
}

/* The picture's pixel this far from the bitmap's start, painted and marked done. */
static void paint_picture_pixel(uint32_t offset, uint8_t colour)
{
	video_bitmap_write8(game->bitmap_address + offset, colour);
	video_picture_mark(offset >> 3, offset & 7u);
}

/* Where unpack_picture_pixels is in the picture: the column, the row and the bytes from the bitmap's start. */
struct picture_position
{
	int32_t x, y, offset;
};

/* One pixel on, to the start of the next row after the last column: false past the last row. */
static bool step_picture_position(struct picture_position *position, uint16_t width, uint16_t height)
{
	position->x++;
	position->offset++;
	if (position->x >= width)
	{
		position->y++;
		if (position->y >= height)
			return false;
		position->x = 0;
		position->offset += VIDEO_BITMAP_ROW - width;
	}
	return true;
}

/* Unused: paints the picture at bitmap_address, rows a whole bitmap row apart, in runs: gamma code n, n - 1 pixels in the
   current colour (a done one keeps its own, which becomes current), one in read_picture_colour's colour; then
   a 1 bit starts a chain a row down per pixel (2-bit steps: left, down, right, or 0: end, two left, two
   right). */
void unpack_picture_pixels(const uint8_t *stream, uint16_t width, uint16_t height, struct picture_colour_slot *colour_cache, uint32_t bit_position)
{
	struct picture_position position = { -1, 0, -1 };
	uint32_t pixels_left = 0;
	uint8_t colour = 0, newest_slot = 0;

	for (;;)
	{
		for (pixels_left = read_gamma_code(stream, &bit_position) - 1u; pixels_left != 0u; pixels_left--)
		{
			if (!step_picture_position(&position, width, height))
				return;
			if (((video_picture_marks(position.offset >> 3) >> (position.offset & 7)) & 1u) == 0u)
				video_bitmap_write8(game->bitmap_address + position.offset, colour);
			else
				colour = video_bitmap_read8(game->bitmap_address + position.offset);
		}
		if (!step_picture_position(&position, width, height))
			return;
		colour = read_picture_colour(stream, colour_cache, &newest_slot, &bit_position);
		paint_picture_pixel(position.offset, colour);
		if (read_bit(stream, &bit_position) != 0u)
		{
			uint32_t chain_offset = position.offset;

			for (;;)
			{
				const int32_t step = packed_bits(stream, bit_position) & 3u;
				int32_t across = 0;

				bit_position += 2u;
				if (step != 0)
					across = step - 2;
				else if (read_bit(stream, &bit_position) == 0u)
					break;
				else
					across = read_bit(stream, &bit_position) == 0u ? -2 : 2;
				chain_offset += VIDEO_BITMAP_ROW + across;
				paint_picture_pixel(chain_offset, colour);
			}
		}
	}
}

/* Unused: the next colour of the picture through its 16-slot cache: a 0 bit and 8 bits are a new colour,
   stored in the oldest slot (the one after the newest in the ring), which becomes the newest; a 1 bit
   and 4 bits name a slot, whose colour it takes, and that slot moves to the newest place. */
uint8_t read_picture_colour(const uint8_t *stream, struct picture_colour_slot *slots, uint8_t *newest_slot, uint32_t *bit_position)
{
	uint8_t newest = *newest_slot;
	uint8_t slot = 0, previous_slot = 0, next_slot = 0, oldest_slot = 0;
	uint8_t colour = 0;

	if (read_bit(stream, bit_position) == 0u)
	{
		colour = packed_bits(stream, *bit_position);
		*bit_position += 8u;
		newest = slots[newest].next;
		slots[newest].colour = colour;
	}
	else
	{
		slot = packed_bits(stream, *bit_position) & 0xFu;
		*bit_position += 4u;
		if (newest != slot)
		{
			previous_slot = slots[slot].previous;
			next_slot = slots[slot].next;
			slots[previous_slot].next = next_slot;
			slots[next_slot].previous = previous_slot;
			oldest_slot = slots[newest].next;
			slots[oldest_slot].previous = slot;
			slots[slot].next = oldest_slot;
			slots[newest].next = slot;
			slots[slot].previous = newest;
			newest = slot;
		}
		colour = slots[slot].colour;
	}
	*newest_slot = newest;
	return colour;
}

/* Unused: with setting_monitor_flip set, turns the 320 x 224 picture on the 8 bpp bitmap layer half a
   turn: each pixel of the top 112 rows swaps with its opposite one. */
void rotate_bitmap_for_monitor_flip(void)
{
	uint32_t x = 0, y = 0;

	if (game->setting_monitor_flip == 0u)
		return;
	for (y = 0; y < SCREEN_HEIGHT / 2; y++)
		for (x = 0; x < SCREEN_WIDTH; x++)
		{
			const video_pixel top = video_bitmap_pixel(x, y);
			const video_pixel bottom = video_bitmap_pixel(SCREEN_WIDTH - 1 - x, SCREEN_HEIGHT - 1 - y);
			const uint8_t top_color = video_bitmap_read8(top);

			video_bitmap_write8(top, video_bitmap_read8(bottom));
			video_bitmap_write8(bottom, top_color);
		}
}

/* Unused: unpacks the bit stream at packed into dest: a gamma code gives the byte count, then 0 and 8
   bits a literal (kept in recent_literals, a ring of 16), 10 and 4 bits a byte from recent_literals, 11
   and two gamma codes a copy of earlier output (distance, length) that can overshoot the count. */
void unpack_lz_bytes(const uint8_t *packed, uint8_t *dest)
{
	uint32_t bit_position = 0, literal_count = 0;
	int32_t bytes_left = 0, distance = 0, length = 0, i = 0;
	const uint8_t *copy_source = NULL;

	bytes_left = read_gamma_code(packed, &bit_position);
	for (;;)
	{
		if (read_bit(packed, &bit_position) == 0u)
		{
			const uint8_t literal = packed_bits(packed, bit_position);

			*dest++ = literal;
			game->bitmap_work.recent_literals[literal_count++ & 0xFu] = literal;
			bit_position += 8u;
			if (--bytes_left == 0)
				return;
		}
		else if (read_bit(packed, &bit_position) == 0u)
		{
			*dest++ = game->bitmap_work.recent_literals[packed_bits(packed, bit_position) & 0xFu];
			bit_position += 4u;
			if (--bytes_left == 0)
				return;
		}
		else
		{
			distance = read_gamma_code(packed, &bit_position);
			copy_source = dest - distance;
			length = read_gamma_code(packed, &bit_position);
			for (i = 0; i < length; i++)
				*dest++ = *copy_source++;
			if (bytes_left <= length)
				return;
			bytes_left -= length;
		}
	}
}

/* Sets the bitmap layer up (set_up_bitmap_layer) and clears it: the drawing window filled with color less its
   low 8 bits (at 4 bpp only its bottom row changes: fill_rect_unclipped). */
void clear_bitmap_layer(uint8_t is_8bpp, uint32_t color)
{
	set_up_bitmap_layer(is_8bpp != 0u);
	fill_rect_unclipped(game->bitmap_window_left, game->bitmap_window_right, game->bitmap_window_bottom, game->bitmap_window_top, color & ~0xFFu);
}

/* Sets bitmap_address to the bitmap layer's first pixel, 0, 0. */
void get_bitmap_address(void)
{
	game->bitmap_address = video_bitmap_pixel(0u, 0u);
}

/* Sets the bitmap layer's scroll, 0 across and scroll_y down, and its depth: bitmap_8bpp and the screen mode. */
void set_bitmap_scroll(uint16_t scroll_y, uint8_t is_8bpp)
{
	video_scroll_bitmap_x(0u);
	video_scroll_bitmap_y(scroll_y);
	game->bitmap_8bpp = is_8bpp;
	video_mode_clear(VIDEO_MODE_BITMAP_8BPP);
	video_mode_set(is_8bpp != 0u ? VIDEO_MODE_BITMAP_8BPP : 0);
}

/* Sets the window that draw_line, fill_rect and the pixel routines clip to: a whole bitmap row by the screen's
   height. */
void set_bitmap_window(void)
{
	game->bitmap_window_left = 0;
	game->bitmap_window_top = 0;
	game->bitmap_window_right = BITMAP_ROW_PIXELS - 1;
	game->bitmap_window_bottom = SCREEN_HEIGHT - 1;
}

/* Unused: puts left, top, right, bottom in order into the bitmap clip, with the bitmap windows on
   (clear_bitmap_layer turns them off). */
void set_bitmap_clip(int16_t left, int16_t top, int16_t right, int16_t bottom)
{
	int16_t swap = 0;

	if (right < left)
	{
		swap = left;
		left = right;
		right = swap;
	}
	if (bottom < top)
	{
		swap = top;
		top = bottom;
		bottom = swap;
	}
	video_planes_hide(VIDEO_WINDOWS_BITMAP);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_LEFT, left);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_TOP, top);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_RIGHT, right);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_BOTTOM, bottom);
}

/* Unused: puts color at x, y when it is inside the drawing window (get_point_outcode): a whole byte at 8 bpp,
   the low (even x) or high (odd x) half of one at 4 bpp. */
void draw_pixel(int16_t x, int16_t y, uint8_t color)
{
	if (get_point_outcode(x, y) != 0u)
		return;
	if (game->bitmap_8bpp != 0u)
		video_bitmap_write8(video_pixel_at(game->bitmap_address, x, y), color);
	else
		set_pixel_4bpp(video_pixel_at_4bpp(game->bitmap_address, x >> 1, y), x, color);
}

/* Unused: the pixel at x, y (8 bits at 8 bpp, 4 at 4 bpp), or -1 outside the drawing window. */
int32_t read_pixel(int16_t x, int16_t y)
{
	uint8_t pixels = 0;

	if (get_point_outcode(x, y) != 0u)
		return -1;
	if (game->bitmap_8bpp != 0u)
		return video_bitmap_read8(video_pixel_at(game->bitmap_address, x, y));
	pixels = video_bitmap_read8(video_pixel_at_4bpp(game->bitmap_address, x >> 1, y));
	return (x & 1) != 0 ? pixels >> 4 : pixels & 0xF;
}

/* A sloped line at 8 bpp from at, columns across and rows down (both counted from the first pixel), a pixel
   across column_step bytes and a row row_step. An exact diagonal draws an even number of pixels: with an odd
   count, one past its end. */
static void draw_sloped_line_8bpp(video_pixel at, uint32_t columns, uint32_t rows, uint32_t column_step, uint32_t row_step, uint8_t color)
{
	uint32_t major_step = column_step, minor_step = row_step, long_side = columns, short_side = rows;
	uint32_t pixels_left = 0, slope = 0, fraction = 0;

	if (columns == rows)
	{
		for (pixels_left = (rows + 2u) & ~1u; pixels_left != 0u; pixels_left--)
		{
			video_bitmap_write8(at, color);
			at += column_step + row_step;
		}
		return;
	}
	if (columns < rows)
	{
		major_step = row_step;
		minor_step = column_step;
		long_side = rows;
		short_side = columns;
	}
	pixels_left = long_side + 1u;
	slope = ((short_side + 1u) << 16) / pixels_left;
	for (;;)
	{
		video_bitmap_write8(at, color);
		if (--pixels_left == 0u)
			return;
		at += major_step;
		fraction += slope;
		if (fraction > 0xFFFFu)
			at += minor_step;
		fraction &= 0xFFFFu;
	}
}

/* A sloped line at 4 bpp from pixel x, in the byte at at: columns and rows are the pixels it covers each way,
   row_step the bytes to the next row. The longer side takes a step per pixel, the shorter one where the slope
   carries; an exact diagonal carries every time. */
static void draw_sloped_line_4bpp(video_pixel at, uint32_t x, uint32_t columns, uint32_t rows, uint32_t row_step, uint32_t color)
{
	const bool steep = columns <= rows;
	uint32_t pixels_left = steep ? rows : columns;
	const uint32_t slope = ((steep ? columns : rows) << 16) / pixels_left;
	uint32_t fraction = 0;

	for (;;)
	{
		set_pixel_4bpp(at, x, color);
		if (--pixels_left == 0u)
			return;
		fraction += slope;

		const bool carry = fraction > 0xFFFFu;

		fraction &= 0xFFFFu;
		if (steep || carry)
			at += row_step;
		/* the next column: a new byte after an odd pixel */
		if (!steep || carry)
		{
			if ((x++ & 1u) != 0u)
				at++;
		}
	}
}

/* draw_line at 4 bpp, for a line already inside the window: none of its coordinates is negative. */
static void draw_inside_line_4bpp(uint32_t end_x, uint32_t end_y, uint32_t start_x, uint32_t start_y, uint32_t *color)
{
	const int32_t dx = end_x - start_x, dy = end_y - start_y;
	const uint32_t columns = dx < 0 ? -dx : dx;
	const uint32_t rows = dy < 0 ? -dy : dy;
	const uint32_t line_color = *color;
	int32_t row_step = VIDEO_BITMAP_ROW_4BPP;
	video_pixel at = 0;

	if (dy == 0)
	{
		*color = fill_span_4bpp(end_x, start_x, start_y, line_color);
		return;
	}
	if (dy < 0)
		row_step = -row_step;
	if (dx == 0)
	{
		at = video_pixel_in(game->bitmap_address, start_y * VIDEO_BITMAP_ROW_4BPP, start_x >> 1);
		draw_vertical_line_4bpp(at, start_x, line_color, rows + 1u, row_step);
		*color = with_low_byte(line_color, color_nibble(line_color, start_x));
		return;
	}
	/* drawn from its left end */
	if (dx < 0)
	{
		start_x = end_x;
		start_y = end_y;
		row_step = -row_step;
	}
	at = video_pixel_at_4bpp(game->bitmap_address, start_x >> 1, start_y);
	*color = with_low_byte(line_color, color_nibble(line_color, 1u));
	draw_sloped_line_4bpp(at, start_x, columns + 1u, rows + 1u, row_step, line_color);
}

/* draw_line at 8 bpp, for a line already inside the window. */
static void draw_inside_line_8bpp(uint32_t end_x, uint32_t end_y, uint32_t start_x, uint32_t start_y, uint32_t *line_color)
{
	const int32_t dx = end_x - start_x, dy = end_y - start_y;
	const uint32_t columns = dx < 0 ? -dx : dx;
	const uint32_t rows = dy < 0 ? -dy : dy;
	const struct line_direction_step *steps = NULL;
	const uint8_t color = *line_color;
	uint32_t direction = 0;
	video_pixel at = 0;

	if (dy == 0)
	{
		at = video_pixel_at(game->bitmap_address, start_x, start_y);
		if (dx < 0)
			at -= columns;
		fill_span_8bpp(at, columns, color);
		if (columns > (at & 1u))
			*line_color = color * 0x01010101u;
		return;
	}
	if (dy < 0)
		direction = LINE_UPWARDS;
	if (dx == 0)
	{
		/* drawn from its top end */
		if (dy < 0)
			start_y = end_y;
		at = video_pixel_in(game->bitmap_address, start_y * VIDEO_BITMAP_ROW, start_x);
		draw_vertical_line_8bpp(at, color, rows, VIDEO_BITMAP_ROW);
		return;
	}
	if (dx < 0)
		direction |= LINE_LEFTWARDS;
	steps = &line_direction_steps[direction];
	at = video_pixel_at(game->bitmap_address, start_x, start_y);
	draw_sloped_line_8bpp(at, columns, rows, steps->column_step, steps->row_step, color);
}

/* Draws a line on the bitmap layer from start_x, start_y to end_x, end_y in color, clipped to the drawing
   window (get_point_outcode, clip_line_to_window; nothing when none of it is inside), at 4 or 8 bits per pixel
   (bitmap_8bpp): the CRT test's border and crosshatch. unclipped_y is written only for a line that is clipped.
   color comes back repeated for its pixels, and at 4 bpp draw_circle_polygon draws its next line with that (a bug kept). */
void draw_line(uint32_t end_x, uint32_t end_y, uint32_t start_x, uint32_t start_y, uint32_t *color, uint32_t *unclipped_y)
{
	uint32_t outcode = 0, end_outcode = 0;

	for (;;)
	{
		start_x = (int16_t)start_x;
		start_y = (int16_t)start_y;
		end_x = (int16_t)end_x;
		end_y = (int16_t)end_y;
		outcode = get_point_outcode(start_x, start_y);
		end_outcode = get_point_outcode(end_x, end_y);
		if ((outcode & end_outcode) != 0u)
			return;
		if ((outcode | end_outcode) == 0u)
			break;
		clip_line_to_window(outcode, end_outcode, &start_x, &start_y, &end_x, &end_y, unclipped_y);
	}
	if (game->bitmap_8bpp == 0u)
		draw_inside_line_4bpp(end_x, end_y, start_x, start_y, color);
	else
		draw_inside_line_8bpp(end_x, end_y, start_x, start_y, color);
}

/* length + 1 pixels of color from at to the right, on the 8 bpp bitmap; returns where the last one is (a span
   that ends at the last column of a video page comes out a page further on: a bug kept). */
video_pixel fill_span_8bpp(video_pixel at, uint32_t length, uint8_t color)
{
	uint32_t i = 0;

	for (i = 0; i < length + 1u; i++)
		video_bitmap_write8(at + i, color);
	return video_pixel_left(at + length + 1u, 1u);
}

/* Puts length + 1 pixels of color from at on, row_step bytes apart (VIDEO_BITMAP_ROW: one row down at 8 bpp):
   draw_line's vertical lines and draw_rect_outline's sides. */
void draw_vertical_line_8bpp(video_pixel at, uint8_t color, uint16_t length, int32_t row_step)
{
	uint32_t i = 0;

	for (i = 0; i <= length; i++)
		video_bitmap_write8(at + i * row_step, color);
}

/* The horizontal line of draw_line at 4 bits per pixel, between start_x and end_x on row start_y (two pixels
   a byte, the even one in the low half): a lone odd first pixel, a pair to reach an even byte, then eight
   pixels at a time and a masked rest. The runs of eight repeat the whole of color, four bits on for each pixel:
   returns what the last one wrote, or color without its bits 4 to 7 when there was none. */
uint32_t fill_span_4bpp(int16_t end_x, int16_t start_x, uint16_t start_y, uint32_t color)
{
	const bool backwards = end_x < start_x;
	const uint16_t left = backwards ? end_x : start_x;
	uint32_t pixels = (backwards ? start_x - end_x : end_x - start_x) + 1;
	video_pixel at = video_pixel_right(video_pixel_at_4bpp(game->bitmap_address, 0u, start_y), left >> 1);

	color &= ~0xF0u;
	if ((left & 1u) != 0u)
	{
		set_pixel_4bpp(at, 1u, color);
		at++;
		if (--pixels == 0u)
			return color;
	}
	if ((at & 1u) != 0u)
	{
		if (pixels == 1u)
		{
			set_pixel_4bpp(at, 0u, color);
			return color;
		}
		video_bitmap_write8(at, color_nibble(color, 0u) | color_nibble(color, 1u));
		at++;
		pixels -= 2u;
		if (pixels == 0u)
			return color;
	}
	color *= 0x11111111u;
	for (; pixels >= 8u; pixels -= 8u)
	{
		video_bitmap_write32(at, color);
		at += 4u;
	}
	if (pixels != 0u)
	{
		const uint32_t filled = ~(0xFFFFFFFFu << (pixels * 4u));

		color &= filled;
		video_bitmap_write32(at, (video_bitmap_read32(at) & ~filled) | color);
	}
	return color;
}

/* The dotted line that goes both across and down: dots pixels of an exact diagonal, else every other pixel of
   the slope. */
static void draw_dotted_slope_8bpp(video_pixel at, uint32_t columns, uint32_t rows, uint32_t dots, const struct line_direction_step *steps, uint8_t color)
{
	uint32_t major_step = steps->column_step, minor_step = steps->row_step;
	uint32_t long_side = columns, short_side = rows, slope = 0, fraction = 0, i = 0;

	if (columns == rows)
	{
		for (i = 0; i < dots; i++)
			video_bitmap_write8(at + i * ((minor_step + major_step) * 2u), color);
		return;
	}
	if (columns < rows)
	{
		major_step = steps->row_step;
		minor_step = steps->column_step;
		long_side = rows;
		short_side = columns;
	}
	slope = ((short_side + 1u) << 16) / (long_side + 1u);
	for (i = 0; i <= long_side; i++)
	{
		if ((i & 1u) == 0u)
			video_bitmap_write8(at, color);
		at += major_step;
		fraction += slope;
		if (fraction > 0xFFFFu)
			at += minor_step;
		fraction &= 0xFFFFu;
	}
}

/* Unused: draw_line's 8 bpp part for a dotted line, clipped the same way: every other pixel across or down,
   double steps on diagonals, every other one of a slope's pixels. */
void draw_dotted_line_8bpp(int16_t from_x, int16_t from_y, int16_t to_x, int16_t to_y, uint8_t color)
{
	/* the ends as clip_line_to_window takes them, sign extended */
	uint32_t start_x = from_x, start_y = from_y, end_x = to_x, end_y = to_y;
	uint32_t outcode = 0, end_outcode = 0, direction = 0, unclipped_y = 0;
	int32_t dx = 0, dy = 0;
	uint32_t columns = 0, rows = 0, dots = 0, i = 0;
	video_pixel at = 0;

	outcode = get_point_outcode(start_x, start_y);
	end_outcode = get_point_outcode(end_x, end_y);
	if ((outcode & end_outcode) != 0u)
		return;
	if ((outcode | end_outcode) != 0u)
		clip_line_to_window(outcode, end_outcode, &start_x, &start_y, &end_x, &end_y, &unclipped_y);
	dx = (int16_t)end_x - (int16_t)start_x;
	dy = (int16_t)end_y - (int16_t)start_y;
	columns = dx < 0 ? -dx : dx;
	rows = dy < 0 ? -dy : dy;
	if (dy == 0)
	{
		at = video_pixel_at(game->bitmap_address, start_x, (uint16_t)start_y);
		if (dx < 0)
			at -= columns;
		dots = (uint16_t)(columns + 1u) >> 1;
		if (dots == 0u)
			dots = 1u;
		for (i = 0; i < dots; i++)
		{
			video_bitmap_write8(at, color);
			at = video_pixel_right(at + 1u, 1u);
		}
		return;
	}
	if (dy < 0)
		direction = LINE_UPWARDS;
	dots = (uint16_t)(rows + 1u) >> 1;
	if (dots == 0u)
		dots = 1u;
	if (dx == 0)
	{
		if (dy < 0)
			start_y = end_y;
		at = video_pixel_in(game->bitmap_address, (uint16_t)start_y * VIDEO_BITMAP_ROW, start_x);
		for (i = 0; i < dots; i++)
			video_bitmap_write8(at + i * (VIDEO_BITMAP_ROW * 2u), color);
		return;
	}
	if (dx < 0)
		direction |= LINE_LEFTWARDS;
	at = video_pixel_at(game->bitmap_address, start_x, (uint16_t)start_y);
	draw_dotted_slope_8bpp(at, columns, rows, dots, &line_direction_steps[direction], color);
}

/* The edges of draw_rect_outline at 8 bpp, from the top left corner; width and height are the far corner's
   distance. */
static void draw_rect_edges_8bpp(video_pixel corner, uint32_t edges, uint32_t width, uint32_t height, uint8_t color)
{
	video_pixel bottom_corner = 0, row_end = 0;

	bottom_corner = video_pixel_below(corner, height);
	switch (edges)
	{
	case RECT_LEFT:
		draw_vertical_line_8bpp(corner, color, height, VIDEO_BITMAP_ROW);
		break;
	case RECT_RIGHT:
		draw_vertical_line_8bpp(corner + width, color, height, VIDEO_BITMAP_ROW);
		break;
	case RECT_LEFT | RECT_RIGHT:
		draw_vertical_line_8bpp(corner, color, height, VIDEO_BITMAP_ROW);
		if (height != 0u)
			draw_vertical_line_8bpp(corner + width, color, height, VIDEO_BITMAP_ROW);
		break;
	case RECT_TOP:
		fill_span_8bpp(corner, width, color);
		break;
	case RECT_TOP | RECT_LEFT:
		fill_span_8bpp(corner, width, color);
		draw_vertical_line_8bpp(corner, color, height, VIDEO_BITMAP_ROW);
		break;
	case RECT_TOP | RECT_RIGHT:
		row_end = fill_span_8bpp(corner, width, color);
		draw_vertical_line_8bpp(row_end, color, height, VIDEO_BITMAP_ROW);
		break;
	case RECT_BOTTOM:
		fill_span_8bpp(bottom_corner, width, color);
		break;
	case RECT_BOTTOM | RECT_LEFT:
		draw_vertical_line_8bpp(corner, color, height, VIDEO_BITMAP_ROW);
		fill_span_8bpp(bottom_corner, width, color);
		break;
	case RECT_BOTTOM | RECT_RIGHT:
		row_end = fill_span_8bpp(bottom_corner, width, color);
		draw_vertical_line_8bpp(row_end, color, height, ROW_UP);
		break;
	case RECT_TOP | RECT_BOTTOM:
		fill_span_8bpp(corner, width, color);
		fill_span_8bpp(bottom_corner, width, color);
		break;
	case RECT_TOP | RECT_BOTTOM | RECT_LEFT:
		fill_span_8bpp(corner, width, color);
		fill_span_8bpp(bottom_corner, width, color);
		draw_vertical_line_8bpp(corner, color, height, VIDEO_BITMAP_ROW);
		break;
	case RECT_TOP | RECT_BOTTOM | RECT_RIGHT:
		row_end = fill_span_8bpp(corner, width, color);
		if (width != 0u)
			fill_span_8bpp(bottom_corner, width, color);
		draw_vertical_line_8bpp(row_end, color, height, VIDEO_BITMAP_ROW);
		break;
	case RECT_TOP | RECT_LEFT | RECT_RIGHT:
	case RECT_BOTTOM | RECT_LEFT | RECT_RIGHT:
	case RECT_TOP | RECT_BOTTOM | RECT_LEFT | RECT_RIGHT:
		if (edges & RECT_TOP)
			fill_span_8bpp(corner, width, color);
		if (edges & RECT_BOTTOM)
			fill_span_8bpp(bottom_corner, width, color);
		draw_vertical_line_8bpp(corner, color, height, VIDEO_BITMAP_ROW);
		draw_vertical_line_8bpp(corner + width, color, height, VIDEO_BITMAP_ROW);
		break;
	}
}

/* Unused: the outline of the rectangle left, top to right, bottom in color: the edges clip_rect_to_window
   leaves inside, rows and columns (with no height, left and right alone give only the left pixel). At 4 bpp
   only a lone left or right edge, with 3 or 6 as its row step (a bug kept). */
void draw_rect_outline(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom, uint32_t color)
{
	uint32_t edges = 0, width = 0, height = 0;
	video_pixel corner = 0;

	edges = clip_rect_to_window(&left, &top, &right, &bottom);
	if (edges == 0u)
		return;
	width = right - left;
	height = bottom - top;
	if (game->bitmap_8bpp == 0u)
	{
		if (edges != RECT_LEFT && edges != RECT_RIGHT)
			return;
		corner = video_pixel_at_4bpp(game->bitmap_address, left >> 1, top);
		if (edges == RECT_RIGHT)
		{
			corner = video_pixel_right(corner, (right >> 1) - (left >> 1));
			left = right;
		}
		draw_vertical_line_4bpp(corner, left, color, height + 1u, edges * 3u);
		return;
	}
	draw_rect_edges_8bpp(video_pixel_at(game->bitmap_address, left, top), edges, width, height, color);
}

/* Fills the rectangle left, top to right, bottom with color on the bitmap layer, clipped to the drawing
   window (clip_rect_to_window, then fill_rect_unclipped); nothing when none of it is inside. The test
   mode's panels and bars. */
uint16_t fill_rect(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom, uint16_t color)
{
	if (clip_rect_to_window(&left, &top, &right, &bottom) != 0u)
		color = fill_rect_unclipped(left, right, bottom, top, color);
	return color;
}

/* The last pixels (1 to 3) of each of fill_rect_unclipped's rows at 4 bpp, from at down, in color's low four
   bits. */
static uint16_t fill_rect_end_4bpp(video_pixel at, uint32_t pixels, uint32_t rows, uint16_t color)
{
	const uint16_t kept = 0xFFFFu << (pixels * 4u);

	color = (color & 0xFu) * 0x1111u & ~kept;
	for (; rows != 0u; rows--)
	{
		video_bitmap_write16(at, (video_bitmap_read16(at) & kept) | color);
		at += VIDEO_BITMAP_ROW_4BPP;
	}
	return color;
}

/* fill_rect_unclipped at 4 bpp for a rectangle two pixels wide. */
static uint16_t fill_rect_pair_4bpp(video_pixel at, uint32_t left, uint32_t rows, uint16_t color)
{
	uint32_t row = 0;

	if ((left & 1u) == 0u)
	{
		/* both pixels in one byte: one row more than the rectangle (a bug kept) */
		color |= (color << 4) & 0xFFu;
		draw_vertical_line_8bpp(at, color, rows, VIDEO_BITMAP_ROW_4BPP);
		return color;
	}
	color *= 0x110u;
	for (row = 0; row < rows; row++)
	{
		video_bitmap_write16(at, (video_bitmap_read16(at) & 0xF00Fu) | color);
		at += VIDEO_BITMAP_ROW_4BPP;
	}
	return color;
}

/* fill_rect_unclipped at 4 bpp for a rectangle three or more pixels wide: the column before an even byte, the
   runs of four, then the rest (fill_rect_end_4bpp). */
static uint16_t fill_rect_wide_4bpp(video_pixel at, uint32_t left, uint32_t width, uint32_t rows, uint16_t color)
{
	uint32_t pixels = width + 1u, row = 0, blocks = 0;
	video_pixel block_at = 0;

	if ((left & 1u) != 0u)
	{
		draw_vertical_line_4bpp(at, left, color, rows, VIDEO_BITMAP_ROW_4BPP);
		at++;
		pixels--;
	}
	if ((at & 1u) != 0u)
	{
		const uint8_t low_pixel = color;

		/* the colour is left in the high four bits: the pixels after this column come out 0 (a bug kept) */
		color = with_low_byte(color, color << 4);
		for (row = 0; row < rows; row++)
			video_bitmap_write8(at + row * VIDEO_BITMAP_ROW_4BPP, low_pixel | color);
		at++;
		pixels -= 2u;
	}
	if (pixels >= 4u)
	{
		color *= 0x1111u;
		block_at = at + rows * VIDEO_BITMAP_ROW_4BPP;
		for (row = 0; row < rows; row++)
		{
			block_at -= VIDEO_BITMAP_ROW_4BPP;
			for (blocks = pixels >> 2; blocks != 0u; blocks--)
			{
				video_bitmap_write16(block_at, color);
				block_at += 2u;
			}
		}
		at = block_at;
		pixels &= 3u;
		if (pixels == 0u)
			return color;
	}
	return fill_rect_end_4bpp(at, pixels, rows, color);
}

/* Fills left, top to right, bottom with color, unclipped (fill_rect, clear_bitmap_layer), and returns the
   colour as the fill leaves it. At 4 bpp the rows of 4-pixel blocks go up from the bottom, each starting a row
   above where the last ended: they slant, and a full-width fill rewrites only the bottom row. */
uint16_t fill_rect_unclipped(uint16_t left, uint16_t right, uint16_t bottom, uint16_t top, uint16_t color)
{
	const uint32_t rows = bottom - top + 1;
	const uint32_t width = right - left;
	uint32_t row = 0;
	video_pixel at = 0;

	if (game->bitmap_8bpp != 0u)
	{
		at = video_pixel_in(game->bitmap_address, top * VIDEO_BITMAP_ROW, left);
		color = (color & 0xFFu) * 0x01010101u;
		for (row = 0; row < rows; row++)
			fill_span_8bpp(video_pixel_below(at, row), width, color);
		return color;
	}
	color &= ~0xF0u;
	if (bottom == top)
		return fill_span_4bpp(right, left, top, color);
	at = video_pixel_in(game->bitmap_address, top * VIDEO_BITMAP_ROW_4BPP, left >> 1);
	if (right == left)
	{
		draw_vertical_line_4bpp(at, left, color, rows, VIDEO_BITMAP_ROW_4BPP);
		return color;
	}
	if (width == 1u)
		return fill_rect_pair_4bpp(at, left, rows, color);
	return fill_rect_wide_4bpp(at, left, width, rows, color);
}
