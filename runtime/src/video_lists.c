/**
 *    Name:        video_lists.c
 *    Description: from the native video's state to a frame's lists (video/frame.h): planes, windows, priorities,
 *                 blending and sprites, no pixels
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Behavior as MAME's sega/segas32_v.cpp (Aaron Giles), pixel for pixel.
 *    MAME's terms are in tools/reference/mame/LICENSE.
 *
 *    What is visible is an area in the original's columns: 0 to 319 or to 415, and -48 to 367 in a port's wider
 *    picture, whose lists are then by the frame's columns (video/frame.h).
 */
#include "video/frame.h"
#include "video/native.h"
#include "video/port_picture.h"

#include <string.h>

#define HEIGHT  PICTURE_HEIGHT

bool video_frame_wide;

static bool bit(uint32_t value, int number)
{
	return (value >> number) & 1;
}

static int sign_extend(uint32_t value, int bits)
{
	const uint32_t sign = 1u << (bits - 1);
	return (int)((value & ((sign << 1) - 1)) ^ sign) - (int)sign;
}

static void clip_area(struct video_area *target, const struct video_area *bounds)
{
	if (bounds->left > target->left)
		target->left = bounds->left;
	if (bounds->right < target->right)
		target->right = bounds->right;
	if (bounds->top > target->top)
		target->top = bounds->top;
	if (bounds->bottom < target->bottom)
		target->bottom = bounds->bottom;
}

/* ---- windows ---- */

/* A window as wide as the original's picture is as wide as the port's wider one (in the original's picture it has
   that already) */
static void widen_window(const struct video_area *visible, struct video_area *window)
{
	if (window->left <= 0 && window->right >= visible->left + visible->right + 1)
	{
		if (window->left > visible->left)
			window->left = visible->left;
		if (window->right < visible->right + 1)
			window->right = visible->right + 1;
	}
}

/* The screen's flip turns the columns about the original's picture, which is in the middle of what is visible */
static void flip_columns(const struct video_area *visible, struct video_area *window, int left, int right)
{
	window->left = visible->left + visible->right + 1 - right;
	window->right = visible->left + visible->right + 1 - left;
}

/* Window 0-4, with one past its right and bottom edges */
static void window_of(int number, const struct video_area *visible, struct video_area *window)
{
	const uint16_t *edge = video_state.settings.window[number].edge;
	const int left = edge[0] & 0x1ff;
	const int top = edge[1] & 0xff;
	const int right = (edge[2] & 0x1ff) + 1;
	const int bottom = (edge[3] & 0xff) + 1;

	if (!video_state.settings.screen_flip)
	{
		window->left = left;
		window->right = right;
		window->top = top;
		window->bottom = bottom;
	}
	else
	{
		flip_columns(visible, window, left, right);
		window->top = visible->bottom + 1 - bottom;
		window->bottom = visible->bottom + 1 - top;
	}
	widen_window(visible, window);
}

static void sort_by_left(const struct video_area *windows, int *order)
{
	for (int index = 1; index < 5; index++)
	{
		const int key = order[index];
		int place = index - 1;

		while (place >= 0 && windows[order[place]].left > windows[key].left)
		{
			order[place + 1] = order[place];
			place--;
		}
		order[place + 1] = key;
	}
}

/* The list for a set of windows, by the frame's columns: taken from left to right, a window that starts inside the
   last run stretches it */
static void merge_windows(uint16_t *list, const struct video_area *windows, const int *order, int set,
	const struct video_area *edges)
{
	uint16_t *end = list;

	*end++ = 0;
	for (int index = 0; index < 5; index++)
	{
		const int left = windows[order[index]].left - edges->left;
		const int right = windows[order[index]].right - edges->left;

		if (!bit((uint32_t)set, order[index]))
			continue;
		if (end != list + 1 && left <= end[-1])
		{
			if (right > end[-1])
				end[-1] = (uint16_t)right;
		}
		else
		{
			*end++ = (uint16_t)left;
			*end++ = (uint16_t)right;
		}
	}
	*end = (uint16_t)(edges->right - edges->left);
}

/* Windows 2 and 3 can take their columns from the line table instead, row by row (0xFFFF: none) */
static void line_window(int number, int line, const struct video_area *visible, uint32_t table,
	const struct video_area *edges, struct video_area *window, int *crossing)
{
	const uint16_t left = video_tile_memory_word(table + 0x100 * (uint32_t)(number - 2) + (uint32_t)line);
	const uint16_t right = video_tile_memory_word(table + 0x200 + 0x100 * (uint32_t)(number - 2) + (uint32_t)line);

	if (left == 0xffff || right == 0xffff)
		*crossing &= ~(1 << number);
	else if (!video_state.settings.screen_flip)
	{
		window->left = left & 0x1ff;
		window->right = (right & 0x1ff) + 1;
	}
	else
		flip_columns(visible, window, left & 0x1ff, (right & 0x1ff) + 1);
	widen_window(visible, window);
	clip_area(window, edges);
	if (window->left >= window->right)
		*crossing &= ~(1 << number);
}

/* A layer's runs: 'selected' picks windows 0-4. The first run of each row is drawn when the layer draws
   outside its windows (or has them off), and the runs alternate from there. */
static void find_runs(const struct video_area *visible, bool enabled, bool outside, int selected,
	struct video_runs *runs)
{
	const bool flip = video_state.settings.screen_flip;
	const bool line_windows = video_state.settings.lines.line_window[0] || video_state.settings.lines.line_window[1];
	const struct video_area edges = { visible->left, visible->right + 1, visible->top, visible->bottom + 1 };
	struct video_area windows[5];
	int order[5];

	memset(runs, 0, sizeof(*runs));
	runs->lists[0][1] = (uint16_t)(edges.right - edges.left);
	runs->first_drawn = true;
	if (!enabled)
		return;

	for (int number = 0; number < 5; number++)
	{
		window_of(number, visible, &windows[number]);
		clip_area(&windows[number], &edges);
		order[number] = number;
	}
	sort_by_left(windows, order);
	for (int set = 1; set < 32; set++)
		if (set & selected)
			merge_windows(runs->lists[set], windows, order, set, &edges);

	for (int y = edges.top; y < edges.bottom; y++)
	{
		int crossing = 0;
		struct video_area row_windows[5];
		int row_order[5];

		for (int number = 0; number < 5; number++)
			if (bit((uint32_t)selected, number) && y >= windows[number].top && y < windows[number].bottom)
				crossing |= 1 << number;
		if (!line_windows)
		{
			runs->list_of_row[y] = (uint8_t)crossing;
			continue;
		}

		for (int number = 0; number < 5; number++)
		{
			row_windows[number] = windows[number];
			row_order[number] = number;
		}
		for (int number = 2; number <= 3; number++)
			if (video_state.settings.lines.line_window[number - 2] && bit((uint32_t)selected, number))
				line_window(number, flip ? visible->bottom - y : y, visible,
					(uint32_t)video_state.settings.lines.table_block * 0x400, &edges, &row_windows[number],
					&crossing);
		sort_by_left(row_windows, row_order);
		merge_windows(runs->lists[32 + y], row_windows, row_order, crossing, &edges);
		runs->list_of_row[y] = (uint8_t)(32 + y);
	}
	runs->first_drawn = outside;
}

/* ---- the planes ---- */

/* The screen's flip against a plane's own; the planes can be kept from flipping vertically */
static void flips_of(int number, bool *flip_x, bool *flip_y)
{
	const bool screen_flip = video_state.settings.screen_flip;
	const bool layer_flip = video_state.settings.plane[number].flip;

	*flip_x = layer_flip ? !screen_flip : screen_flip;
	*flip_y = (layer_flip && !video_state.settings.planes_flip_horizontally_only) ? !screen_flip : screen_flip;
}

/* Planes 0 and 1: scrolled (with a fraction) and zoomed about a center. The steps are screen pixels per
   source pixel (0x200 = 1); the source moves by their reciprocal, in 12.20. */
static void list_zoomed(int number, const struct video_area *visible, struct video_plane_list *out)
{
	const struct video_plane *plane = &video_state.settings.plane[number];
	bool flip_x;
	bool flip_y;
	int x_zoom = plane->zoom_x & 0xfff;
	int y_zoom = video_state.settings.zoom_y_apart ? plane->zoom_y & 0xfff : x_zoom;
	uint32_t x_step;
	uint32_t y_step;
	uint32_t x_start;
	uint32_t source_y;

	flips_of(number, &flip_x, &flip_y);
	if (x_zoom < 0x80)
		x_zoom = 0x80;
	if (y_zoom < 0x80)
		y_zoom = 0x80;
	x_step = (0x200u << 20) / (uint32_t)x_zoom;
	y_step = (0x200u << 20) / (uint32_t)y_zoom;

	/* the scroll with its fraction, less the center (one bit more of it while zoomed) */
	x_start = (uint32_t)(plane->scroll_x & 0x3ff) << 20;
	x_start += (uint32_t)(plane->scroll_x_fraction & 0xff00) << 4;
	source_y = (uint32_t)(plane->scroll_y & 0x1ff) << 20;
	source_y += (uint32_t)(plane->scroll_y_fraction & 0xfe00) << 4;
	x_start -= (uint32_t)sign_extend(plane->center_x, x_zoom != 0x200 ? 10 : 9) * x_step;
	source_y -= (uint32_t)sign_extend(plane->center_y, y_zoom != 0x200 ? 10 : 9) * y_step;
	x_start += (uint32_t)visible->left * x_step;
	source_y += (uint32_t)visible->top * y_step;
	if (flip_y)
	{
		source_y += (uint32_t)(visible->bottom - 2 * visible->top) * y_step;
		y_step = 0u - y_step;
	}
	if (flip_x)
	{
		x_start += (uint32_t)(visible->right - visible->left) * x_step;
		x_step = 0u - x_step;
	}
	out->zoomed.x_start = x_start;
	out->zoomed.x_step = x_step;
	out->zoomed.y_start = source_y;
	out->zoomed.y_step = y_step;
}

/* Planes 2 and 3: scrolled, and row by row the line table can add to the column (row scroll) or pick
   the source row (row select) */
static void list_scrolled(int number, const struct video_area *visible, struct video_plane_list *out)
{
	const struct video_plane *plane = &video_state.settings.plane[number];
	const uint32_t table = (uint32_t)video_state.settings.lines.table_block * 0x400 + 0x100 * (uint32_t)(number - 2);
	const bool line_windows = video_state.settings.lines.line_window[number - 2];
	const bool row_scroll = video_state.settings.lines.row_scroll[number - 2] && !line_windows;
	const bool row_select = video_state.settings.lines.row_select[number - 2] && !line_windows;
	const int x_scroll = (plane->scroll_x & 0x3ff) - (plane->center_x & 0x1ff);
	const int y_scroll = plane->scroll_y & 0x1ff;
	bool flip_x;
	bool flip_y;

	flips_of(number, &flip_x, &flip_y);
	for (int y = visible->top; y <= visible->bottom; y++)
	{
		const int line = flip_y ? visible->bottom - y : y;
		int source_y = y_scroll + line;
		int x_start = (flip_x ? visible->right : visible->left) + x_scroll;

		if (row_scroll)
			x_start += video_tile_memory_word(table + (uint32_t)line) & 0x3ff;
		if (row_select)
			source_y = (y_scroll + video_tile_memory_word(table + 0x200 + (uint32_t)line)) & 0x1ff;
		out->line[y].x_start = x_start;
		out->line[y].x_step = flip_x ? -1 : 1;
		out->line[y].source_y = source_y;
	}
}

static void list_plane(int number, const struct video_area *visible, uint8_t tile_bank, struct video_plane_list *out)
{
	const struct video_visibility *layer = &video_state.settings.layer[number];
	const struct video_plane *plane = &video_state.settings.plane[number];

	out->drawn = !layer->hidden && !layer->disabled
		&& !(number == 2 && video_state.settings.plane_2_off) && !(number == 3 && video_state.settings.plane_3_off);
	if (!out->drawn)
		return;
	memcpy(out->pages, plane->pages, sizeof(out->pages));
	out->bank = (uint8_t)((tile_bank & 1) << 1 | (video_state.settings.tile_bank ? 1 : 0));
	find_runs(visible, layer->windowed, layer->outside, plane->windows_selected, &out->runs);
	if (number < 2)
		list_zoomed(number, visible, out);
	else
		list_scrolled(number, visible, out);
}

/* The bitmap: 512 pixels a row from the start of the tile memory; window 4 clips it */
static void list_bitmap(const struct video_area *visible, struct video_bitmap_list *out)
{
	const struct video_visibility *layer = &video_state.settings.layer[VIDEO_LAYER_BITMAP];
	const bool bits8 = video_state.settings.bitmap_8bpp;
	const int y_scroll = video_state.settings.bitmap.scroll_y & 0x1ff;

	out->drawn = !layer->hidden && !layer->disabled;
	if (!out->drawn)
		return;
	out->bits8 = bits8;
	out->x_scroll = (video_state.settings.bitmap.scroll_x & 0x1ff) + visible->left;
	out->color = (video_state.settings.bitmap.palette << 4) & 0x1fff0 & ~((1 << (bits8 ? 8 : 4)) - 1);
	find_runs(visible, layer->windowed, layer->outside, 0x10, &out->runs);
	for (int y = visible->top; y <= visible->bottom; y++)
		out->row[y] = bits8 ? 512 * (uint32_t)((y + y_scroll) & 0xff) : 128 * (uint32_t)((y + y_scroll) & 0x1ff);
}

/* ---- the mixer ---- */

/* Which colour offset a layer takes (the settings' by-flag and the layer's bit pick how its own flag counts) */
static uint8_t color_offsets(bool layer_bit, bool layer_flag)
{
	switch ((video_state.mixer.offset_by_flag ? 2 : 0) | (layer_bit ? 1 : 0))
	{
		case 1: return 2;
		case 2: return layer_flag ? 0 : 2;
		default: return layer_flag ? 0 : 1;
	}
}

/* The sprite groups a layer blends with: the group equal to a value, at most it, at least it, or all */
static uint16_t sprite_blend(int encoding)
{
	const int value = encoding & 0x0f;

	switch ((encoding >> 4) & 3)
	{
		case 0: return (uint16_t)(1 << value);
		case 1: return (uint16_t)((1 << value) | ((1 << value) - 1));
		case 2: return (uint16_t)(~((1 << value) - 1) & 0xffff);
		default: return 0xffff;
	}
}

/* Where the group is in a sprite pixel, and the first group's setting, by the grouping */
static const struct { uint8_t shift; uint8_t mask; uint8_t base; } groupings[16] = {
	{ 14, 0x00, 0x01 }, { 14, 0x01, 0x02 }, { 13, 0x03, 0x04 }, { 12, 0x07, 0x08 },
	{ 14, 0x01, 0x00 }, { 13, 0x03, 0x00 }, { 12, 0x07, 0x00 }, { 11, 0x0f, 0x00 },
	{ 14, 0x01, 0x00 }, { 13, 0x03, 0x00 }, { 12, 0x07, 0x00 }, { 11, 0x0f, 0x00 },
	{ 13, 0x01, 0x00 }, { 12, 0x03, 0x00 }, { 11, 0x07, 0x00 }, { 10, 0x0f, 0x00 }
};

/* The layers that are on and have a priority and the backdrop from the top down, and for each sprite group the
   same with its sprites above the first layer of a lower priority */
static void list_mix(const bool *drawn, struct video_mix_list *out)
{
	const struct video_mixer *mixer = &video_state.mixer;
	const int grouping = mixer->sprites.grouping;
	struct video_mix_layer sorted[8];
	int count = 0;

	out->blend_factor = mixer->blending.factor;
	out->group_shift = groupings[grouping].shift;
	out->group_mask = groupings[grouping].mask;
	out->sprite_bits = ((1 << out->group_shift) - 1) & 0x3fff;
	out->shadow_mask = mixer->sprites.shadows ? 0x8000 : 0;
	out->shadow_pen = 0x7ffe & out->sprite_bits;
	for (int channel = 0; channel < 3; channel++)
	{
		out->offsets[0][channel] = sign_extend(mixer->offset[0][channel], 6);
		out->offsets[1][channel] = sign_extend(mixer->offset[1][channel], 6);
		out->offsets[2][channel] = 0;
	}

	for (int index = VIDEO_MIX_TEXT; index <= VIDEO_MIX_BITMAP; index++)
	{
		const struct video_mixing *layer = &mixer->layer[index];

		if (!drawn[index] || layer->priority == 0)
			continue;
		sorted[count].index = (uint8_t)index;
		sorted[count].priority = (uint8_t)(layer->priority << 3 | (6 - index));
		sorted[count].palette_base = (uint16_t)(layer->palette_base << 6);
		sorted[count].shift = layer->shift;
		sorted[count].blend = mixer->blending.on ? mixer->blend[index].layers : 0;
		sorted[count].sprite_blend = sprite_blend(mixer->blend[index].sprite_groups);
		sorted[count].offsets = color_offsets(mixer->offset_layer[index], mixer->blend[index].offset_flag);
		count++;
	}
	sorted[count].index = VIDEO_MIX_BACKDROP;
	sorted[count].priority = 1 << 3;
	sorted[count].palette_base = (uint16_t)(mixer->layer[6].palette_base << 6);
	sorted[count].shift = mixer->layer[6].shift;
	sorted[count].blend = 0;
	sorted[count].sprite_blend = 0;
	sorted[count].offsets = color_offsets(mixer->offset_layer[8], mixer->offset_backdrop_flag);
	count++;
	for (int index = 0; index < count; index++)
		for (int other = index + 1; other < count; other++)
			if (sorted[other].priority > sorted[index].priority)
			{
				const struct video_mix_layer swap = sorted[other];

				sorted[other] = sorted[index];
				sorted[index] = swap;
			}

	for (int group = 0; group <= out->group_mask; group++)
	{
		const struct video_mixing *setting = &mixer->group[groupings[grouping].base | group];
		const int priority = setting->priority << 3 | 7;
		int place = count;
		int copied = 0;
		struct video_mix_layer *sprites;

		for (int index = 0; index < count; index++)
		{
			if (priority > sorted[index].priority && place == count)
				place = copied++;
			out->orders[group][copied++] = sorted[index];
		}
		sprites = &out->orders[group][place];
		sprites->index = VIDEO_MIX_SPRITES;
		sprites->priority = (uint8_t)priority;
		sprites->palette_base = (uint16_t)(((mixer->sprites.palette_source != 3) ? setting->palette_base
			: mixer->sprites.palette_base) << 6);
		sprites->shift = setting->shift;
		sprites->blend = 0;
		sprites->sprite_blend = 0;
		sprites->offsets = color_offsets(mixer->offset_layer[6], mixer->sprites.offset_flag);
	}
}

/* ---- the frame ---- */

void video_frame_list(struct video_frame *frame)
{
	const struct video_settings *settings = &video_state.settings;
	/* (a frame the game draws 416 wide has no room at its sides) */
	const int side = video_frame_wide && !settings->wide ? PICTURE_WIDE_SIDE : 0;
	const struct video_area visible = { -side, (settings->wide ? 416 : 320) + side - 1, 0, HEIGHT - 1 };
	bool drawn[VIDEO_MIX_LAYERS] = { false };

	for (int number = 0; number < 4; number++)
	{
		list_plane(number, &visible, video_state.settings.external_bank, &frame->plane[number]);
		drawn[VIDEO_MIX_PLANE_0 + number] = frame->plane[number].drawn;
	}
	/* the text plane: no scroll and no windows */
	frame->text_drawn = !settings->layer[VIDEO_LAYER_TEXT].hidden && !settings->layer[VIDEO_LAYER_TEXT].disabled;
	frame->text_flip = settings->screen_flip;
	frame->text_font_bank = settings->text.font_bank;
	frame->text_page = settings->text.page;
	drawn[VIDEO_MIX_TEXT] = frame->text_drawn;
	list_bitmap(&visible, &frame->bitmap);
	drawn[VIDEO_MIX_BITMAP] = frame->bitmap.drawn;
	/* the backdrop: one colour for the screen, or one per line, wrapping at 511 */
	for (int y = visible.top; y <= visible.bottom; y++)
		frame->backdrop[settings->screen_flip ? visible.bottom - y : y] = (uint16_t)((settings->backdrop.bank << 9)
			+ (settings->backdrop.per_line ? (settings->backdrop.first + y) & 0x1ff : 0));
	list_mix(drawn, &frame->mix);
	frame->mix.sprites_flip_x = bit(video_state.sprites_shown.flip, 0);
	frame->mix.sprites_flip_y = bit(video_state.sprites_shown.flip, 1);
	frame->width = visible.right - visible.left + 1;
	frame->side = side;
}

/* ---- sprites ---- */

/* A sprite entry (8 words): flags, source height and width, screen height (and bank bits), screen
   width, y, x, the graphics' offset in the bank, and the color. Hands back how many more entries it
   takes: an indirect table kept in the list takes two. */
static int list_sprite(uint32_t number, int x_offset, int y_offset, const struct video_area *inside,
	const struct video_area *outside, uint32_t banks, video_sprite_sink sink,
	void *context)
{
	const struct video_sprite_settings *settings = &video_state.sprites_shown;
	static const uint16_t transparent_bits[4][4] = {
		{ 0x7fff, 0x3fff, 0x1fff, 0x0fff },
		{ 0x3fff, 0x1fff, 0x0fff, 0x07ff },
		{ 0x3fff, 0x1fff, 0x0fff, 0x07ff },
		{ 0x1fff, 0x0fff, 0x07ff, 0x03ff }
	};
	const union video_list_entry *entry = &video_state.list[number & 0x1fff];
	const uint16_t flags = entry->control;
	const bool table_inline = bit(flags, 12);
	const bool flip_y = bit(flags, 7);
	const bool flip_x = bit(flags, 6);
	const int height = entry->height & 0x3ff;
	const int width = entry->width & 0x3ff;
	const int taken = (bit(flags, 13) && table_inline) ? 2 : 0;
	struct video_sprite_draw sprite = { 0 };
	int x;
	int y;
	int x_delta = 1;
	int y_delta = 1;
	int x_end;

	sprite.from_ram = bit(flags, 10);
	sprite.source_height = entry->source_size >> 8;
	sprite.bank = ((entry->width & 0x0800) >> 11 | (entry->width & 0x4000) >> 13) % (banks ? banks : 1);
	sprite.address = entry->pixels | (uint32_t)(entry->height & 0xf000) << 4;
	sprite.inside = *inside;
	sprite.outside = *outside;
	sprite.indirect = bit(flags, 13);
	sprite.shadow = bit(flags, 11) && settings->shadows;
	sprite.bits8 = bit(flags, 9);
	sprite.color = 0x8000 | (entry->palette & (sprite.bits8 ? 0x7f00 : 0x7ff0));
	sprite.source_width = sprite.bits8 ? (entry->source_size & 0x3f) : ((entry->source_size >> 1) & 0x3f);
	sprite.end_pen = bit(flags, 8) ? 0 : (sprite.bits8 ? 0xff : 0x0f);
	if (sprite.source_width == 0 || sprite.source_height == 0 || width == 0 || height == 0)
		return taken;

	sprite.transparent_bits = transparent_bits[settings->see_through[0]][settings->see_through[1]];
	if (sprite.bits8)
		sprite.transparent_bits &= 0xfff0;
	if (sprite.indirect)
	{
		/* the table follows the entry, or is an entry of the list picked by the color word */
		const uint32_t table = table_inline ? 8 * (number & 0x1fff) + 8 : 8 * (uint32_t)(entry->palette & 0x1fff);

		for (int index = 0; index < 16; index++)
			sprite.table[index] = (uint16_t)((video_list_word(table + (uint32_t)index) & (sprite.bits8 ? 0xfff0 : 0xffff))
				| (settings->shadows ? 0x8000 : 0));
	}

	sprite.x_zoom = (((sprite.bits8 ? 4 : 8) * sprite.source_width) << 16) / width;
	sprite.y_zoom = (sprite.source_height << 16) / height;

	/* place it: the list's offset, then its alignment (0 or 3 centered, 1 by the far edge, 2 by the near) */
	x = sign_extend(entry->x, 12) + (bit(flags, 4) ? x_offset : 0);
	y = sign_extend(entry->y, 12) + (bit(flags, 5) ? y_offset : 0);
	switch (flags & 3)
	{
		case 0:
		case 3: x -= (width - 1) / 2; break;
		case 1: x -= width - 1; break;
		default: break;
	}
	switch ((flags >> 2) & 3)
	{
		case 0:
		case 3: y -= (height - 1) / 2; break;
		case 1: y -= height - 1; break;
		default: break;
	}
	if (flip_x)
	{
		x += width - 1;
		x_delta = -1;
	}
	if (flip_y)
	{
		y += height - 1;
		y_delta = -1;
	}
	x_end = x + x_delta * width;
	sprite.visible = true;
	sprite.x = x;
	sprite.y = y;
	sprite.x_delta = x_delta;
	sprite.y_delta = y_delta;
	sprite.y_end = y + y_delta * height;

	/* rows end at the sprite's width, or at the clip. (MAME tests a flipped sprite's end against the clip's
	   right edge instead of its left one: see runtime/src/video.c.) */
	if (x_delta > 0 && x_end > inside->right)
	{
		x_end = inside->right + 1;
		if (x >= x_end)
			sprite.visible = false;
	}
	if (x_delta < 0 && x_end < inside->left)
	{
		x_end = inside->left - 1;
		if (x <= x_end)
			sprite.visible = false;
	}
	sprite.x_end = x_end;
	sink(&sprite, context);
	return taken;
}

/* The list, its command in the top two bits of each entry's first word: draw a sprite, set the clips (bit 12 the
   one to draw in, bit 13 the one to leave alone), jump (and with bit 13, set the offset sprites can add), or end */
void video_sprite_list_draws(uint32_t banks, video_sprite_sink sink, void *context)
{
	/* (in the wider picture, its sides too; the frame may still turn out to be one the game draws 416 wide) */
	const int side = video_frame_wide ? PICTURE_WIDE_SIDE : 0;
	const struct video_area screen = { -side, video_state.sprites_shown.wide ? 415 : 319 + side, 0, HEIGHT - 1 };
	struct video_area inside = screen;
	struct video_area outside = { 0, -1, 0, -1 };
	int x_offset = 0;
	int y_offset = 0;
	int number = 0;

	for (int entries = 0; entries < VIDEO_LIST_ENTRIES; entries++)
	{
		const union video_list_entry *entry = &video_state.list[number & 0x1fff];
		const uint16_t command = entry->control;

		switch (command >> 14)
		{
			case 0:
				number += 1 + list_sprite((uint32_t)number, x_offset, y_offset, &inside, &outside, banks, sink,
					context);
				break;
			case 1:
				if (bit(command, 12))
				{
					inside.left = sign_extend(entry->word[2], 12);
					inside.right = sign_extend(entry->word[3], 12);
					inside.top = sign_extend(command, 12);
					inside.bottom = sign_extend(entry->word[1], 12);
					/* a clip as wide as the original's picture is as wide as the port's */
					if (side != 0 && inside.left <= 0 && inside.right >= 319)
					{
						inside.left = screen.left;
						if (!video_state.sprites_shown.wide)
							inside.right = screen.right;
					}
					clip_area(&inside, &screen);
				}
				if (bit(command, 13))
				{
					outside.left = sign_extend(entry->word[6], 12);
					outside.right = sign_extend(entry->word[7], 12);
					outside.top = sign_extend(entry->word[4], 12);
					outside.bottom = sign_extend(entry->word[5], 12);
				}
				number++;
				break;
			case 2:
				if (bit(command, 13))
				{
					y_offset = sign_extend(entry->word[1], 12);
					x_offset = sign_extend(entry->word[2], 12);
				}
				number = command & 0x1fff;
				break;
			default:
				return;
		}
	}
}
