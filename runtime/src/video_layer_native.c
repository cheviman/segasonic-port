/**
 *    Name:        video_layer_native.c
 *    Description: the video layer (video/layer.h) on the picture's own state (video/native.h)
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Behavior of the palette's formats follows MAME's sega/segas32_v.cpp. The places are indices (video/place_numbers.h
 *    has the numbers the game's state holds them as) and the settings are written by name.
 */
#include "game/platform.h"
#include "game/support.h"
#include "video/layer.h"
#include "video/native.h"

#include <stddef.h>

static bool bit(uint32_t value, int number)
{
	return (value >> number) & 1u;
}

struct video video_state;

/* ---- the settings, by their names ---- */

void video_state_set_mode(uint16_t flags, bool on)
{
	struct video_settings *settings = &video_state.settings;
	int index;

	for (index = 0; index < VIDEO_PLANES; index++)
		if (bit(flags, index))
			settings->plane[index].flip = on;
	if (bit(flags, 8))
		settings->planes_flip_horizontally_only = on;
	if (flags & VIDEO_MODE_FLIP)
		settings->screen_flip = on;
	if (flags & VIDEO_MODE_TILE_BANK)
		settings->tile_bank = on;
	if (flags & VIDEO_MODE_BITMAP_8BPP)
		settings->bitmap_8bpp = on;
	if (flags & VIDEO_MODE_PLANE_2_OFF)
		settings->plane_2_off = on;
	if (flags & VIDEO_MODE_PLANE_3_OFF)
		settings->plane_3_off = on;
	if (flags & VIDEO_MODE_ZOOM_Y_APART)
		settings->zoom_y_apart = on;
	if (flags & VIDEO_MODE_WIDE)
		settings->wide = on;
}

void video_state_set_planes(uint16_t planes, bool value)
{
	struct video_visibility *layer = video_state.settings.layer;
	int index;

	for (index = 0; index < VIDEO_LAYERS; index++)
		if (planes & (VIDEO_PLANE_0 << index))
			layer[index].hidden = value;
	for (index = 0; index < VIDEO_PLANES; index++)
	{
		if (planes & (VIDEO_OUTSIDE_PLANE_0 << index))
			layer[index].outside = value;
		if (planes & (VIDEO_WINDOWS_PLANE_0 << index))
			layer[index].windowed = value;
	}
	if (planes & VIDEO_OUTSIDE_BITMAP)
		layer[VIDEO_LAYER_BITMAP].outside = value;
	if (planes & VIDEO_WINDOWS_BITMAP)
		layer[VIDEO_LAYER_BITMAP].windowed = value;
}

void video_state_set_windows_selected(uint16_t selection)
{
	int index;

	for (index = 0; index < VIDEO_PLANES; index++)
		video_state.settings.plane[index].windows_selected = (uint8_t)((selection >> (4 * index)) & 0xFu);
}

void video_state_set_line_effects(uint16_t value)
{
	struct video_settings *settings = &video_state.settings;
	int index;

	for (index = 0; index < 2; index++)
	{
		settings->lines.row_scroll[index] = bit(value, index);
		settings->lines.row_select[index] = bit(value, 2 + index);
		settings->lines.line_window[index] = bit(value, 4 + index);
	}
	settings->lines.table_block = (uint8_t)(value >> 10);
}

void video_state_set_text_source(uint16_t source)
{
	video_state.settings.text.font_bank = (uint8_t)(source & 7u);
	video_state.settings.text.page = (uint8_t)((source >> 4) & 0x1Fu);
}

void video_state_set_backdrop(uint16_t flags)
{
	video_state.settings.backdrop.word = flags;
	video_state.settings.backdrop.first = (uint16_t)(flags & 0x1FFu);
	video_state.settings.backdrop.bank = (uint8_t)((flags >> 9) & 0xFu);
	video_state.settings.backdrop.per_line = bit(flags, 15);
}

void video_state_set_layers_off(uint16_t off)
{
	struct video_visibility *layer = video_state.settings.layer;
	int index;

	layer[VIDEO_LAYER_TEXT].disabled = bit(off, 0);
	for (index = 0; index < VIDEO_PLANES; index++)
		layer[index].disabled = bit(off, 1 + index);
	layer[VIDEO_LAYER_BITMAP].disabled = bit(off, 5);
	video_state.settings.opaque_planes = (uint8_t)(off >> 8);
}

void video_state_set_pages(uint32_t plane, uint32_t half, uint16_t pages)
{
	video_state.settings.plane[plane].pages[2u * half] = (uint8_t)(pages & 0x7Fu);
	video_state.settings.plane[plane].pages[2u * half + 1u] = (uint8_t)((pages >> 8) & 0x7Fu);
}

/* ---- the tile memory ---- */

static void store_cell(uint32_t index, uint16_t word)
{
	struct video_cell *cell;

	index &= 0xFFFFu;
	cell = &video_state.page[index >> 9].cell[(index >> 5) & 15u][index & 31u];
	cell->tile = (uint16_t)(word & 0x1FFFu);
	cell->palette = (uint16_t)((word >> 4) & 0x1FFu);
	cell->mark = (uint8_t)((word >> 13) & 1u);
	cell->flip_x = (uint8_t)((word >> 14) & 1u);
	cell->flip_y = (uint8_t)(word >> 15);
}

void video_state_put_cell(uint32_t index, uint16_t word)
{
	index &= 0xFFFFu;
	store_cell(index, word);
}

/* the mixer all ones until the game sets it */
void video_power_on(void)
{
	uint32_t number;

	memset(&video_state, 0, sizeof video_state);
	video_state_set_mode(0x8000u, true);
	store_cell(VIDEO_SETTINGS_FIRST_WORD, 0x8000u);
	for (number = 0; number < sizeof(struct video_mixing_table) / sizeof(uint16_t); number++)
		video_state_put_mixer(number, 0xFFFFu);
}

/* ---- the settings as a plane sees them ---- */

/* The chip keeps these settings in the last words of the tile memory, page 127's rows 12 to 15, and a plane set to
   that page draws them as cells: the test mode does, with the pages it leaves unset. Which word each one is */
enum settings_cell
{
	CELL_OF_MODE,
	CELL_OF_HIDDEN_PLANES,
	CELL_OF_LINE_EFFECTS,
	CELL_OF_PLANE_WINDOWS,
	CELL_OF_OTHERS,                                   /* four the program's table has and nothing reads */
	CELL_OF_SCROLLS = CELL_OF_OTHERS + 4,             /* four a plane */
	CELL_OF_CENTERS = CELL_OF_SCROLLS + 16,           /* two a plane */
	CELL_OF_PAGES = CELL_OF_CENTERS + 8,              /* two a plane */
	CELL_OF_ZOOMS = CELL_OF_PAGES + 8,                /* two a plane: 0 and 1, and two more set with them */
	CELL_OF_TEXT_SOURCE = CELL_OF_ZOOMS + 6,
	CELL_OF_BACKDROP,
	CELL_OF_WINDOWS,                                  /* four a window */
	CELL_OF_BITMAP_SCROLL_X = CELL_OF_WINDOWS + 4 * VIDEO_WINDOWS,
	CELL_OF_BITMAP_SCROLL_Y,
	CELL_OF_BITMAP_PALETTE,
	CELL_OF_LAYERS_OFF
};

/* a setting put where a plane sees it as a cell (and read back, for the calls that set or clear some bits) */
static void setting_seen_as_cell(uint32_t cell, uint16_t word)
{
	store_cell(VIDEO_SETTINGS_FIRST_WORD + cell, word);
}

static uint16_t setting_cell(uint32_t cell)
{
	return video_tile_memory_word(VIDEO_SETTINGS_FIRST_WORD + cell);
}

/* ---- the palette ---- */

/* xBBBBBGGGGGRRRRR <-> xBGRBBBBGGGGRRRR, the palette's second format */
static uint16_t to_second_format(uint16_t value)
{
	const int r = value & 0x1F, g = (value >> 5) & 0x1F, b = (value >> 10) & 0x1F;

	return (uint16_t)((value & 0x8000) | ((b & 1) << 14) | ((g & 1) << 13) | ((r & 1) << 12)
		| ((b & 0x1E) << 7) | ((g & 0x1E) << 3) | ((r & 0x1E) >> 1));
}

static uint16_t from_second_format(uint16_t value)
{
	const int r = ((value >> 12) & 1) | ((value << 1) & 0x1E);
	const int g = ((value >> 13) & 1) | ((value >> 3) & 0x1E);
	const int b = ((value >> 14) & 1) | ((value >> 7) & 0x1E);

	return (uint16_t)((value & 0x8000) | (b << 10) | (g << 5) | r);
}

static void store_colour(uint32_t number, uint16_t data, uint16_t mask, bool second)
{
	uint16_t value = video_state.colour[number];

	if (second)
		value = to_second_format(value);
	value = (uint16_t)((value & ~mask) | (data & mask));
	if (second)
		value = from_second_format(value);
	video_state.colour[number] = value;
}

/* 'number' 0-0x3FFF is a colour; with VIDEO_SECOND_FORMAT, the same one given in the second format */
void video_state_put_colour(uint32_t number, uint16_t data, uint16_t mask)
{
	const bool second = (number & VIDEO_SECOND_FORMAT) != 0u;

	number &= VIDEO_COLOURS - 1u;
	store_colour(number, data, mask, second);
	/* with blending enabled, writes go to both halves of the palette */
	if (video_state.mixer.blending.both_halves)
		store_colour(number ^ (VIDEO_COLOURS / 2u), data, mask, second);
}

uint16_t video_state_colour(uint32_t number)
{
	const uint16_t value = video_state.colour[number & (VIDEO_COLOURS - 1u)];

	return (number & VIDEO_SECOND_FORMAT) ? to_second_format(value) : value;
}

/* ---- the mixer ---- */

static void set_mixing(struct video_mixing *mixing, uint16_t value)
{
	mixing->priority = (uint8_t)(value & 0xFu);
	mixing->palette_base = (uint8_t)(value & 0xF0u);
	mixing->shift = (uint8_t)((value >> 8) & 3u);
}

/* a setting's place in struct video_mixing_table, in halfwords */
#define MIXER_SETTING(member)  ((uint32_t)(offsetof(struct video_mixing_table, member) / sizeof(uint16_t)))

void video_state_put_mixer(uint32_t number, uint16_t value)
{
	struct video_mixer *mixer = &video_state.mixer;
	int index;

	if (number < MIXER_SETTING(layer))
		set_mixing(&mixer->group[number], value);
	else if (number < MIXER_SETTING(unused))
		set_mixing(&mixer->layer[number - MIXER_SETTING(layer)], value);
	else if (number >= MIXER_SETTING(blending.blend) && number < MIXER_SETTING(blending.unused))
	{
		const uint32_t blend = number - MIXER_SETTING(blending.blend);

		mixer->blend[blend].sprite_groups = (uint8_t)(value & 0x3Fu);
		mixer->blend[blend].layers = (uint8_t)((value >> 6) & 0xFFu);
		mixer->blend[blend].offset_flag = bit(value, 14);
	}
	else if (number == MIXER_SETTING(blending.colour_offset_select))
	{
		for (index = 0; index < 9; index++)
			mixer->offset_layer[index] = bit(value, index);
		mixer->offset_backdrop_flag = bit(value, 14);
		mixer->offset_by_flag = bit(value, 15);
	}
	else if (number >= MIXER_SETTING(blending.colour_offset) && number < MIXER_SETTING(blending.sprite_control))
	{
		const uint32_t offset = number - MIXER_SETTING(blending.colour_offset);

		mixer->offset[offset / 3u][offset % 3u] = (uint8_t)(value & 0x3Fu);
	}
	else if (number == MIXER_SETTING(blending.sprite_control))
	{
		mixer->sprites.grouping = (uint8_t)(value & 0xFu);
		mixer->sprites.palette_source = (uint8_t)(value & 3u);
		mixer->sprites.palette_base = (uint8_t)(value & 0xF0u);
		mixer->sprites.shadows = bit(value, 2);
		mixer->sprites.offset_flag = bit(value, 15);
	}
	else if (number == MIXER_SETTING(blending.blending))
	{
		mixer->blending.factor = (uint8_t)((value >> 8) & 7u);
		mixer->blending.on = bit(value, 11);
		mixer->blending.both_halves = (value & 0x0880u) != 0u;
	}
}

/* ---- the sprite list's memory ---- */

void video_state_put_list(uint32_t index, uint16_t data, uint16_t mask)
{
	uint16_t *word;

	index &= 0xFFFFu;
	word = &video_state.list[index >> 3].word[index & 7u];
	*word = (uint16_t)((*word & ~mask) | (data & mask));
}

/* ---- the places: an index of the state is the place's 'at' less 1 ---- */

static uint32_t cell_of(video_cell_place place) { return (place.at - 1u) & 0xFFFFu; }
static uint32_t text_of(video_text_place place) { return (VIDEO_TEXT_FIRST_WORD + place.at - 1u) & 0xFFFFu; }
static uint32_t line_of(video_line_place place) { return (place.at - 1u) & 0xFFFFu; }
static uint32_t colour_of(video_colour_place place) { return (place.at - 1u) & 0x7FFFu; }
static uint32_t entry_number(video_sprite_place place) { return (place.at - 1u) & (VIDEO_LIST_ENTRIES - 1u); }
static union video_list_entry *entry_of(video_sprite_place place) { return &video_state.list[entry_number(place)]; }

video_colour_place video_colour_of(uint32_t palette, uint32_t colour)
{
	video_colour_place place = { palette * 16u + colour + 1u };

	return place;
}

video_colour_place video_colour_named(uint32_t offset)
{
	return video_colour_place_of(video_colour_named_number(offset));
}

video_cell_place video_cell_numbered(uint32_t number)
{
	video_cell_place place = { number + 1u };

	return place;
}

video_cell_place video_cell_at(uint32_t page, uint32_t column, uint32_t row)
{
	return video_cell_numbered(page * 0x200u + row * 32u + column);
}

video_cell_place video_font_characters(void)
{
	return video_cell_numbered(0xE000u);
}

video_line_place video_line_at(uint32_t page, uint32_t line)
{
	video_line_place place = { page * 0x200u + line + 1u };

	return place;
}

video_text_place video_text_cell(uint32_t column, uint32_t row)
{
	video_text_place place = { row * 64u + column + 1u };

	return place;
}

video_text_place video_text_named(uint32_t offset)
{
	return video_text_place_of(video_text_named_number(offset));
}

video_sprite_place video_sprite_lists(void)
{
	video_sprite_place place = { 1u };

	return place;
}

video_sprite_place video_sprite_list(video_sprite_place first, uint32_t number)
{
	video_sprite_place place = { first.at + number * 0x1FFu };    /* (a list has 511 entries) */

	return place;
}

uint32_t video_bitmap_pixel(uint32_t x, uint32_t y)
{
	return video_bitmap_number(x, y);
}

/* ---- the screen ---- */

void video_display_on(void) { video_state.settings.display_on = true; }
void video_display_off(void) { video_state.settings.display_on = false; }
void video_display_reset(void) { video_state.settings.display_on = false; }
void video_tile_bank_external(uint8_t bank) { video_state.settings.external_bank = bank; }

void video_mode_set(uint16_t flags)
{
	video_state_set_mode(flags, true);
	setting_seen_as_cell(CELL_OF_MODE, (uint16_t)(setting_cell(CELL_OF_MODE) | flags));
}

void video_mode_clear(uint16_t flags)
{
	video_state_set_mode(flags, false);
	setting_seen_as_cell(CELL_OF_MODE, (uint16_t)(setting_cell(CELL_OF_MODE) & ~flags));
}

uint16_t video_mode(uint16_t flags)
{
	const struct video_settings *settings = &video_state.settings;
	const uint32_t set = (settings->screen_flip ? VIDEO_MODE_FLIP : 0u) | (settings->tile_bank ? VIDEO_MODE_TILE_BANK : 0u)
		| (settings->bitmap_8bpp ? VIDEO_MODE_BITMAP_8BPP : 0u) | (settings->plane_2_off ? VIDEO_MODE_PLANE_2_OFF : 0u)
		| (settings->plane_3_off ? VIDEO_MODE_PLANE_3_OFF : 0u)
		| (settings->zoom_y_apart ? VIDEO_MODE_ZOOM_Y_APART : 0u) | (settings->wide ? VIDEO_MODE_WIDE : 0u);

	return (uint16_t)(set & flags);
}

void video_planes_hide(uint16_t planes)
{
	video_state_set_planes(planes, true);
	setting_seen_as_cell(CELL_OF_HIDDEN_PLANES, (uint16_t)(setting_cell(CELL_OF_HIDDEN_PLANES) | planes));
}

void video_planes_show(uint16_t planes)
{
	video_state_set_planes(planes, false);
	setting_seen_as_cell(CELL_OF_HIDDEN_PLANES, (uint16_t)(setting_cell(CELL_OF_HIDDEN_PLANES) & ~planes));
}

void video_planes_set_hidden(uint16_t planes)
{
	video_state_set_planes(planes, true);
	video_state_set_planes((uint16_t)~planes, false);
	setting_seen_as_cell(CELL_OF_HIDDEN_PLANES, planes);
}

void video_planes_opaque(uint8_t planes)
{
	video_state.settings.opaque_planes = planes;
	setting_seen_as_cell(CELL_OF_LAYERS_OFF,
		(uint16_t)((setting_cell(CELL_OF_LAYERS_OFF) & 0xFFu) | ((uint32_t)planes << 8)));
}

void video_plane_windows(uint16_t selection)
{
	video_state_set_windows_selected(selection);
	setting_seen_as_cell(CELL_OF_PLANE_WINDOWS, selection);
}

void video_line_effects(uint16_t settings)
{
	video_state_set_line_effects(settings);
	setting_seen_as_cell(CELL_OF_LINE_EFFECTS, settings);
}

void video_plane_zoom_x(uint32_t plane, uint16_t zoom)
{
	video_state.settings.plane[plane].zoom_x = zoom;
	setting_seen_as_cell(CELL_OF_ZOOMS + 2u * plane + 0u, zoom);
}

void video_plane_zoom_y(uint32_t plane, uint16_t zoom)
{
	video_state.settings.plane[plane].zoom_y = zoom;
	setting_seen_as_cell(CELL_OF_ZOOMS + 2u * plane + 1u, zoom);
}

void video_plane_pages(uint32_t plane, uint32_t pages)
{
	video_state_set_pages(plane, 0u, (uint16_t)pages);
	video_state_set_pages(plane, 1u, (uint16_t)(pages >> 16));
	setting_seen_as_cell(CELL_OF_PAGES + 2u * plane, (uint16_t)pages);
	setting_seen_as_cell(CELL_OF_PAGES + 2u * plane + 1u, (uint16_t)(pages >> 16));
}

void video_scrolls_send(const struct video_scrolls *scrolls)
{
	uint32_t index;

	for (index = 0; index < VIDEO_PLANES; index++)
	{
		struct video_plane *plane = &video_state.settings.plane[index];

		plane->scroll_x_fraction = (uint16_t)scrolls->plane[index].x;
		plane->scroll_x = (uint16_t)(scrolls->plane[index].x >> 16);
		plane->scroll_y_fraction = (uint16_t)scrolls->plane[index].y;
		plane->scroll_y = (uint16_t)(scrolls->plane[index].y >> 16);
		plane->center_x = scrolls->center[index].x;
		plane->center_y = scrolls->center[index].y;
		video_state_set_pages(index, 0u, scrolls->pages[index][0]);
		video_state_set_pages(index, 1u, scrolls->pages[index][1]);
		setting_seen_as_cell(CELL_OF_SCROLLS + 4u * index, plane->scroll_x_fraction);
		setting_seen_as_cell(CELL_OF_SCROLLS + 4u * index + 1u, plane->scroll_x);
		setting_seen_as_cell(CELL_OF_SCROLLS + 4u * index + 2u, plane->scroll_y_fraction);
		setting_seen_as_cell(CELL_OF_SCROLLS + 4u * index + 3u, plane->scroll_y);
		setting_seen_as_cell(CELL_OF_CENTERS + 2u * index, plane->center_x);
		setting_seen_as_cell(CELL_OF_CENTERS + 2u * index + 1u, plane->center_y);
		setting_seen_as_cell(CELL_OF_PAGES + 2u * index, scrolls->pages[index][0]);
		setting_seen_as_cell(CELL_OF_PAGES + 2u * index + 1u, scrolls->pages[index][1]);
	}
}

void video_window_set(uint32_t window, uint32_t edge, uint16_t value)
{
	video_state.settings.window[window].edge[edge] = value;
	setting_seen_as_cell(CELL_OF_WINDOWS + 4u * window + edge, value);
}

uint16_t video_window_edge(uint32_t window, uint32_t edge)
{
	return video_state.settings.window[window].edge[edge];
}

void video_scroll_bitmap_x(uint16_t x)
{
	video_state.settings.bitmap.scroll_x = x;
	setting_seen_as_cell(CELL_OF_BITMAP_SCROLL_X, x);
}

void video_scroll_bitmap_y(uint16_t y)
{
	video_state.settings.bitmap.scroll_y = y;
	setting_seen_as_cell(CELL_OF_BITMAP_SCROLL_Y, y);
}

void video_text_source(uint16_t source)
{
	video_state_set_text_source(source);
	setting_seen_as_cell(CELL_OF_TEXT_SOURCE, source);
}

void video_backdrop_table(uint16_t flags)
{
	video_state_set_backdrop(flags);
	setting_seen_as_cell(CELL_OF_BACKDROP, flags);
}

void video_backdrop_table_set(uint16_t flags)
{
	video_backdrop_table((uint16_t)(video_state.settings.backdrop.word | flags));
}

void video_backdrop_table_clear(uint16_t flags)
{
	video_backdrop_table((uint16_t)(video_state.settings.backdrop.word & ~flags));
}

void video_registers_default(const struct video_registers_table *defaults)
{
	struct video_settings *settings = &video_state.settings;
	uint32_t index;

	video_state_set_mode(defaults->mode, true);
	video_state_set_mode((uint16_t)~defaults->mode, false);
	video_planes_set_hidden(defaults->hidden_planes);
	video_state_set_line_effects(defaults->line_effects);
	video_state_set_windows_selected(defaults->plane_windows);
	for (index = 0; index < VIDEO_PLANES; index++)
	{
		struct video_plane *plane = &settings->plane[index];

		plane->scroll_x_fraction = plane->scroll_x = plane->scroll_y_fraction = plane->scroll_y = 0u;
		plane->center_x = plane->center_y = 0u;
		video_state_set_pages(index, 0u, 0u);
		video_state_set_pages(index, 1u, 0u);
	}
	/* (the zooms of 1:1: planes 0 and 1's, and the two words after them) */
	for (index = 0; index < 2u; index++)
		settings->plane[index].zoom_x = settings->plane[index].zoom_y = 0x200u;
	settings->plane[2].zoom_x = settings->plane[2].zoom_y = 0x200u;
	video_state_set_text_source(defaults->text_source);
	video_state_set_backdrop(defaults->backdrop_table);
	for (index = 0; index < VIDEO_WINDOWS; index++)
	{
		settings->window[index].edge[VIDEO_WINDOW_LEFT] = 0u;
		settings->window[index].edge[VIDEO_WINDOW_TOP] = 0u;
		settings->window[index].edge[VIDEO_WINDOW_RIGHT] = 0x13Fu;
		settings->window[index].edge[VIDEO_WINDOW_BOTTOM] = 0xDFu;
	}
	settings->bitmap.scroll_x = defaults->bitmap_scroll_x;
	settings->bitmap.scroll_y = defaults->bitmap_scroll_y;
	settings->bitmap.palette = defaults->bitmap_palette;
	video_state_set_layers_off(defaults->layers_off);
	/* and all of them where a plane sees them */
	setting_seen_as_cell(CELL_OF_MODE, defaults->mode);
	setting_seen_as_cell(CELL_OF_HIDDEN_PLANES, defaults->hidden_planes);
	setting_seen_as_cell(CELL_OF_LINE_EFFECTS, defaults->line_effects);
	setting_seen_as_cell(CELL_OF_PLANE_WINDOWS, defaults->plane_windows);
	for (index = 0; index < 4u; index++)
		setting_seen_as_cell(CELL_OF_OTHERS + index, defaults->other[index]);
	for (index = CELL_OF_SCROLLS; index < CELL_OF_ZOOMS; index++)
		setting_seen_as_cell(index, 0u);
	for (index = CELL_OF_ZOOMS; index < CELL_OF_TEXT_SOURCE; index++)
		setting_seen_as_cell(index, 0x200u);
	setting_seen_as_cell(CELL_OF_TEXT_SOURCE, defaults->text_source);
	setting_seen_as_cell(CELL_OF_BACKDROP, defaults->backdrop_table);
	for (index = 0; index < 4u * VIDEO_WINDOWS; index++)
		setting_seen_as_cell(CELL_OF_WINDOWS + index, settings->window[index >> 2].edge[index & 3u]);
	setting_seen_as_cell(CELL_OF_BITMAP_SCROLL_X, defaults->bitmap_scroll_x);
	setting_seen_as_cell(CELL_OF_BITMAP_SCROLL_Y, defaults->bitmap_scroll_y);
	setting_seen_as_cell(CELL_OF_BITMAP_PALETTE, defaults->bitmap_palette);
	setting_seen_as_cell(CELL_OF_LAYERS_OFF, defaults->layers_off);
}

/* ---- the palette's calls ---- */

void video_backdrop_colour(uint16_t colour)
{
	video_state_put_colour(VIDEO_SECOND_FORMAT + 0x0A00u, colour, 0xFFFFu);
}

void video_colour_other(uint32_t number, uint16_t colour)
{
	video_state_put_colour(VIDEO_SECOND_FORMAT + number, colour, 0xFFFFu);
}

uint16_t video_colour_at(uint32_t number)
{
	return video_state_colour(number & 0x7FFFu);
}

void video_colour_put(video_colour_place place, uint16_t colour)
{
	video_state_put_colour(colour_of(place), colour, 0xFFFFu);
}

void video_colours_put(video_colour_place place, uint16_t first, uint16_t second)
{
	video_state_put_colour(colour_of(place), first, 0xFFFFu);
	video_state_put_colour((colour_of(place) + 1u) & 0x7FFFu, second, 0xFFFFu);
}

void video_colour_pairs_from(video_colour_place *place, const uint32_t *pairs, uint32_t count)
{
	uint32_t index;

	for (index = 0; index < count; index++, place->at += 2u)
	{
		const uint32_t pair = program_halves32(&pairs[index]);    /* two colours, each a halfword */

		video_colours_put(*place, (uint16_t)pair, (uint16_t)(pair >> 16));
	}
}

/* ---- the copies out of the program's data or work ---- */

video_colour_place video_program_colours(const void *source, video_colour_place dest, uint32_t count)
{
	const uint16_t *values = (const uint16_t *)source;
	uint32_t index;

	for (index = 0; index < count; index++)
		video_state_put_colour((colour_of(dest) + index) & 0x7FFFu, read_unaligned16(&values[index]), 0xFFFFu);
	dest.at += count;
	return dest;
}

video_cell_place video_program_cells(const void *source, video_cell_place dest, uint32_t count)
{
	const uint16_t *values = (const uint16_t *)source;
	uint32_t index;

	for (index = 0; index < count; index++)
		video_state_put_cell(cell_of(dest) + index, read_unaligned16(&values[index]));
	dest.at += count;
	return dest;
}

/* (whole entries of eight words) */
video_sprite_place video_program_sprites(const void *source, video_sprite_place dest, uint32_t count)
{
	const uint16_t *values = (const uint16_t *)source;
	uint32_t index;

	for (index = 0; index < count; index++)
		video_state_put_list(entry_number(dest) * 8u + index, read_unaligned16(&values[index]), 0xFFFFu);
	dest.at += count / 8u;
	return dest;
}

/* ---- the mixer ---- */

static uint32_t mixing_layer(uint32_t plane)
{
	switch (plane)
	{
	case VIDEO_PLANE_0: return 1u;
	case VIDEO_PLANE_1: return 2u;
	case VIDEO_PLANE_2: return 3u;
	case VIDEO_PLANE_3: return 4u;
	case VIDEO_PLANE_BITMAP: return 5u;
	default: return 0u;
	}
}

void video_plane_mixing(uint32_t planes, uint16_t settings)
{
	set_mixing(&video_state.mixer.layer[mixing_layer(planes)], settings);
}

void video_plane_no_priority(uint32_t planes)
{
	video_state.mixer.layer[mixing_layer(planes)].priority = 0u;
}

void video_blending_send(const struct video_blending *settings)
{
	const uint16_t *words = (const uint16_t *)settings;
	uint32_t index;

	for (index = 0; index < sizeof(*settings) / sizeof(uint16_t); index++)
		video_state_put_mixer(MIXER_SETTING(blending) + index, words[index]);
}

void video_mixing_defaults(const struct video_mixing_table *table)
{
	const uint16_t *words = (const uint16_t *)table;
	uint32_t index;

	for (index = 0; index < sizeof(*table) / sizeof(uint16_t); index++)
		video_state_put_mixer(index, words[index]);
}

/* ---- tile map pages ---- */

void video_pages_fill(uint32_t first, uint32_t count, uint32_t cell)
{
	uint32_t index;

	for (index = 0; index < 0x200u * count; index++)
		video_state_put_cell(0x200u * first + index, (uint16_t)cell);
}

uint32_t video_words_fill(video_cell_place place, uint32_t count, uint32_t value)
{
	uint32_t index;

	for (index = 0; index < count; index++)
		video_state_put_cell(cell_of(place) + index, (uint16_t)value);
	video_cell_move(&place, count);
	return video_cell_number(place);
}

/* ---- sprites: the chip's screen, its list shown and its settings ---- */

void video_sprites_flip(uint16_t flip)
{
	video_state.settings.sprites.flip = (uint8_t)(flip & 3u);
}

void video_sprites_wide(uint16_t wide)
{
	video_state.settings.sprites.wide = bit(wide, 0);
}

void video_sprites_set_up(const uint8_t settings[4])
{
	struct video_sprite_settings *sprites = &video_state.settings.sprites;

	sprites->see_through[0] = settings[1] & 3u;
	sprites->see_through[1] = settings[2] & 3u;
	sprites->shadows = bit(settings[2], 0);
	sprites->wide = bit(settings[3], 0);
}

/* ---- sprites ---- */

void video_sprite_list_show(uint16_t list)
{
	video_state.list[1].word[0] = list;    /* (entry 1's first word) */
}

void video_sprite_add(video_sprite_place *entry, const struct video_sprite *sprite)
{
	union video_list_entry *out = entry_of(*entry);

	out->control = sprite->flags;
	out->source_size = (uint16_t)((sprite->source_height << 8) | (((uint32_t)sprite->source_width << 6 >> 8) & 0xFFu));
	out->height = sprite->height;
	out->width = (uint16_t)(sprite->width | sprite->bank);
	out->y = sprite->y;
	out->x = sprite->x;
	out->pixels = sprite->pixels;
	out->palette = sprite->palette;
	entry->at += 1u;
}

void video_sprite_add_clip(video_sprite_place *entry, const struct video_sprite_clip *clip)
{
	union video_list_entry *out = entry_of(*entry);

	out->word[0] = clip->control_top;
	out->word[1] = clip->bottom;
	out->word[2] = clip->left;
	out->word[3] = clip->right;
	out->word[4] = clip->outside_top;
	out->word[5] = clip->outside_bottom;
	out->word[6] = clip->outside_left;
	out->word[7] = clip->outside_right;
	entry->at += 1u;
}

void video_sprite_add_origin(video_sprite_place *entry, uint16_t x, uint16_t y)
{
	union video_list_entry *out = entry_of(*entry);

	/* a jump to the next entry that sets the origin */
	out->word[0] = (uint16_t)(entry_number(*entry) - 0x7FFFu);
	out->word[1] = y;
	out->word[2] = x;
	entry->at += 1u;
}

void video_sprite_list_end(video_sprite_place entry, uint16_t command)
{
	entry_of(entry)->word[0] = command;
}

/* ---- cells, lines and text ---- */

void video_cells_from(video_cell_place *place, const uint16_t *cells, uint32_t count)
{
	/* at least one, as the original's loop */
	do
	{
		video_state_put_cell(cell_of(*place), *cells++);
		video_cell_right(place);
	} while (--count != 0u);
}

void video_tile_word(video_cell_place place, uint16_t word)
{
	video_state_put_cell(cell_of(place), word);
}

void video_tile_words(video_cell_place place, uint16_t first, uint16_t second)
{
	video_state_put_cell(cell_of(place), first);
	video_state_put_cell(cell_of(place) + 1u, second);
}

uint16_t video_tile_word_at(video_cell_place place)
{
	return video_tile_memory_word(cell_of(place));
}

void video_line_value(video_line_place place, uint16_t value)
{
	video_state_put_cell(line_of(place), value);
}

void video_line_long_put(video_line_place place, uint32_t value)
{
	video_state_put_cell(line_of(place), (uint16_t)value);
	video_state_put_cell(line_of(place) + 1u, (uint16_t)(value >> 16));
}

uint32_t video_line_long_at(video_line_place place)
{
	return video_tile_memory_word(line_of(place)) | ((uint32_t)video_tile_memory_word(line_of(place) + 1u) << 16);
}

void video_text_word(video_text_place place, uint16_t word)
{
	video_state_put_cell(text_of(place), word);
}

void video_text_words(video_text_place place, uint16_t first, uint16_t second)
{
	video_state_put_cell(text_of(place), first);
	video_state_put_cell(text_of(place) + 1u, second);
}

void video_text_clear(void)
{
	uint32_t index;

	for (index = text_of(video_text_cell(0, 0)); index != text_of(video_text_cell(0, 28)); index++)
		video_state_put_cell(index, 0u);
}

/* ---- the bitmap's pixels: bytes of the tile memory, the low pixel first ---- */

/* the marks: the sprite memory's words from the 0x80th on, a byte each half */
#define MARKS_FIRST_WORD  0x80u

void video_picture_marks_clear(uint32_t value)
{
	uint32_t word;

	for (word = 0; word < 0x1C00u; word++)
		video_state_put_list(MARKS_FIRST_WORD + word, (uint16_t)value, 0xFFFFu);
}

uint8_t video_picture_marks(uint32_t at)
{
	return (uint8_t)(video_list_word(MARKS_FIRST_WORD + (at >> 1)) >> (8u * (at & 1u)));
}

void video_picture_mark(uint32_t at, int bit)
{
	const uint16_t mark = (uint16_t)(1u << (8u * (at & 1u) + (uint32_t)bit));

	video_state_put_list(MARKS_FIRST_WORD + (at >> 1), mark, mark);
}

uint8_t video_bitmap_read8(uint32_t place)
{
	return video_tile_memory_byte(video_bitmap_byte(place));
}

uint16_t video_bitmap_read16(uint32_t place)
{
	return (uint16_t)(video_bitmap_read8(place) | (video_bitmap_read8(place + 1u) << 8));
}

uint32_t video_bitmap_read32(uint32_t place)
{
	return video_bitmap_read16(place) | ((uint32_t)video_bitmap_read16(place + 2u) << 16);
}

void video_bitmap_write8(uint32_t place, uint8_t pixels)
{
	const uint32_t byte = video_bitmap_byte(place), shift = 8u * (byte & 1u);
	const uint16_t word = video_tile_memory_word(byte >> 1);

	video_state_put_cell(byte >> 1, (uint16_t)((word & ~(0xFFu << shift)) | ((uint32_t)pixels << shift)));
}

void video_bitmap_write16(uint32_t place, uint16_t pixels)
{
	video_bitmap_write8(place, (uint8_t)pixels);
	video_bitmap_write8(place + 1u, (uint8_t)(pixels >> 8));
}

void video_bitmap_write32(uint32_t place, uint32_t pixels)
{
	video_bitmap_write16(place, (uint16_t)pixels);
	video_bitmap_write16(place + 2u, (uint16_t)(pixels >> 16));
}
