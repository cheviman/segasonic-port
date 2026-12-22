/**
 *    Name:        video_layer.c
 *    Description: the comparison build's back-end of the video layer (video/layer.h): the board's words
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Each call writes the board where and when the original did, so that the frames compare (the renderer reads the
 *    video memory, the palette and the mixer at VBLANK, and the sprite list after it). Not part of a
 *    SONIC_VIDEO_NATIVE build: video_layer_native.c is its layer.
 */
#include "game/platform.h"
#include "game/support.h"
#include "video/layer.h"

#define VIDEO_MEMORY       0x300000u
#define VIDEO_REGISTERS    0x31FF00u
#define SPRITE_MEMORY      0x400000u
#define SPRITE_CONTROLLER  0x500000u
#define PALETTE            0x600000u
#define MIXER              0x610000u
#define IO_CHIP            0xC00000u
#define TEXT_MEMORY        0x31F000u
#define TEXT_NAMES         0x310000u    /* what the program's data names a text cell from */
#define SPRITE_LIST_BYTES  0x1FF0u
#define BOARD_COLOUR(number)  (PALETTE + (number) * 2u)
#define BOARD_CELL(number)    (VIDEO_MEMORY + (number) * 2u)    /* a page is 0x200 words */

static uint16_t video_register(uint32_t offset)
{
	return mem_read16(VIDEO_REGISTERS + offset);
}

static void video_register_write(uint32_t offset, uint16_t value)
{
	mem_write16(VIDEO_REGISTERS + offset, value);
}

void video_display_on(void)
{
	mem_write8(IO_CHIP + 0x1Cu, mem_read8(IO_CHIP + 0x1Cu) | 2u);
}

void video_display_off(void)
{
	mem_write8(IO_CHIP + 0x1Cu, mem_read8(IO_CHIP + 0x1Cu) & ~2u);
}

void video_mode_set(uint16_t flags)
{
	video_register_write(0x00u, video_register(0x00u) | flags);
}

void video_mode_clear(uint16_t flags)
{
	video_register_write(0x00u, (uint16_t)(video_register(0x00u) & ~flags));
}

uint16_t video_mode(uint16_t flags)
{
	return video_register(0x00u) & flags;
}

void video_planes_hide(uint16_t planes)
{
	video_register_write(0x02u, video_register(0x02u) | planes);
}

void video_planes_show(uint16_t planes)
{
	video_register_write(0x02u, (uint16_t)(video_register(0x02u) & ~planes));
}

void video_planes_set_hidden(uint16_t planes)
{
	video_register_write(0x02u, planes);
}

void video_planes_opaque(uint8_t planes)
{
	mem_write8(VIDEO_REGISTERS + 0x8Fu, planes);
}

void video_plane_windows(uint16_t selection)
{
	video_register_write(0x06u, selection);
}

void video_line_effects(uint16_t settings)
{
	video_register_write(0x04u, settings);
}

void video_plane_zoom_x(uint32_t plane, uint16_t zoom)
{
	video_register_write(0x50u + 4u * plane, zoom);
}

void video_plane_zoom_y(uint32_t plane, uint16_t zoom)
{
	video_register_write(0x52u + 4u * plane, zoom);
}

void video_plane_pages(uint32_t plane, uint32_t pages)
{
	mem_write32(VIDEO_REGISTERS + 0x40u + 4u * plane, pages);
}

void video_scrolls_send(const struct video_scrolls *scrolls)
{
	const uint16_t *words = (const uint16_t *)scrolls;
	uint32_t index;

	for (index = 0; index < 0x20u; index++)
		mem_write16(VIDEO_REGISTERS + 0x10u + 2u * index, words[index]);
}

void video_window_set(uint32_t window, uint32_t edge, uint16_t value)
{
	video_register_write(0x60u + 8u * window + 2u * edge, value);
}

uint16_t video_window_edge(uint32_t window, uint32_t edge)
{
	return video_register(0x60u + 8u * window + 2u * edge);
}

void video_scroll_bitmap_x(uint16_t x)
{
	video_register_write(0x88u, x);
}

void video_scroll_bitmap_y(uint16_t y)
{
	video_register_write(0x8Au, y);
}

void video_text_source(uint16_t source)
{
	video_register_write(0x5Cu, source);
}

void video_backdrop_table(uint16_t flags)
{
	video_register_write(0x5Eu, flags);
}

void video_backdrop_table_set(uint16_t flags)
{
	video_register_write(0x5Eu, video_register(0x5Eu) | flags);
}

void video_backdrop_table_clear(uint16_t flags)
{
	video_register_write(0x5Eu, (uint16_t)(video_register(0x5Eu) & ~flags));
}

void video_backdrop_colour(uint16_t colour)
{
	mem_write16(PALETTE + 0x9400u, colour);
}

void video_colour_other(uint32_t number, uint16_t colour)
{
	mem_write16(PALETTE + 0x8000u + 2u * number, colour);
}

uint16_t video_colour_at(uint32_t number)
{
	return mem_read16(PALETTE + 2u * number);
}

/* the mixer's register of a plane (video_planes, one plane's bit): text, 0-3, bitmap */
static uint32_t mixing_register(uint32_t plane)
{
	switch (plane)
	{
	case VIDEO_PLANE_0: return MIXER + 0x22u;
	case VIDEO_PLANE_1: return MIXER + 0x24u;
	case VIDEO_PLANE_2: return MIXER + 0x26u;
	case VIDEO_PLANE_3: return MIXER + 0x28u;
	case VIDEO_PLANE_BITMAP: return MIXER + 0x2Au;
	default: return MIXER + 0x20u;
	}
}

void video_plane_mixing(uint32_t planes, uint16_t settings)
{
	mem_write16(mixing_register(planes), settings);
}

void video_plane_no_priority(uint32_t planes)
{
	mem_write16(mixing_register(planes), mem_read16(mixing_register(planes)) & ~0xFu);
}

void video_blending_send(const struct video_blending *settings)
{
	const uint16_t *words = (const uint16_t *)settings;
	uint32_t index;

	for (index = 0; index < 0x10u; index++)
		mem_write16(MIXER + 0x30u + 2u * index, words[index]);
}

void video_mixing_defaults(const struct video_mixing_table *table)
{
	const uint16_t *words = (const uint16_t *)table;
	uint32_t index;

	/* from the last to the first, as the original copies it */
	for (index = 0x28u; index-- != 0u;)
		mem_write16(MIXER + 2u * index, words[index]);
}

void video_pages_fill(uint32_t first, uint32_t count, uint32_t cell)
{
	set_halfwords(VIDEO_MEMORY + 0x400u * first, 0x200u * count, cell);
}

void video_sprites_flip(uint16_t flip)
{
	mem_write8(SPRITE_CONTROLLER + 4u, (uint8_t)flip);
}

void video_sprites_wide(uint16_t wide)
{
	mem_write8(SPRITE_CONTROLLER + 0xCu, (uint8_t)wide);
}

void video_sprite_list_show(uint16_t list)
{
	mem_write16(SPRITE_MEMORY + 0x10u, list);
}

uint8_t video_sprites_status(void)
{
	return mem_read8(SPRITE_CONTROLLER + 2u);
}

void video_display_reset(void)
{
	mem_write8(IO_CHIP + 0x1Cu, 0x80u);
}

void video_tile_bank_external(uint8_t bank)
{
	mem_write8(IO_CHIP + 0x0Eu, bank);
}

/* ---- the places ---- */
video_colour_place video_colour_of(uint32_t palette, uint32_t colour)
{
	return video_colour_place_of(BOARD_COLOUR(palette * 16u + colour));
}

video_colour_place video_colour_named(uint32_t offset)
{
	return video_colour_place_of(PALETTE | offset);
}

video_cell_place video_cell_at(uint32_t page, uint32_t column, uint32_t row)
{
	return video_cell_numbered(page * 0x200u + row * 32u + column);
}

video_cell_place video_cell_numbered(uint32_t number)
{
	return video_cell_place_of(BOARD_CELL(number));
}

video_cell_place video_font_characters(void)
{
	return video_cell_numbered(0xE000u);
}

video_line_place video_line_at(uint32_t page, uint32_t line)
{
	return video_line_place_of(BOARD_CELL(page * 0x200u + line));
}

video_text_place video_text_cell(uint32_t column, uint32_t row)
{
	return video_text_place_of(TEXT_MEMORY + (row * 64u + column) * 2u);
}

video_text_place video_text_named(uint32_t offset)
{
	return video_text_place_of(TEXT_NAMES | offset);
}

video_sprite_place video_sprite_lists(void)
{
	return video_sprite_place_of(SPRITE_MEMORY);
}

video_sprite_place video_sprite_list(video_sprite_place first, uint32_t number)
{
	return video_sprite_place_of(first.at + number * SPRITE_LIST_BYTES);
}

video_setting_place video_sprite_settings(void)
{
	return video_setting_place_of(SPRITE_CONTROLLER + 6u);
}

uint32_t video_bitmap_pixel(uint32_t x, uint32_t y)
{
	return VIDEO_MEMORY + y * 0x200u + x;
}

void video_colours_copy(video_colour_place dest, uint32_t source, uint32_t count)
{
	move_halfwords(dest.at, source, count);
}

/* ---- sprites: the list's entry is eight words of the sprite chip's ---- */
static void sprite_words(uint32_t entry, const uint16_t words[8])
{
	uint32_t index;

	for (index = 0; index < 8u; index++)
		mem_write16(entry + 2u * index, words[index]);
}

void video_sprite_add(video_sprite_place *entry, const struct video_sprite *sprite)
{
	uint16_t words[8];

	words[0] = sprite->flags;
	words[1] = (uint16_t)((sprite->source_height << 8) | (((uint32_t)sprite->source_width << 6 >> 8) & 0xFFu));
	words[2] = sprite->height;
	words[3] = (uint16_t)(sprite->width | sprite->bank);
	words[4] = sprite->y;
	words[5] = sprite->x;
	words[6] = sprite->pixels;
	words[7] = sprite->palette;
	sprite_words(entry->at, words);
	entry->at += 16u;
}

void video_sprite_add_clip(video_sprite_place *entry, const struct video_sprite_clip *clip)
{
	uint16_t words[8];

	words[0] = clip->control_top;
	words[1] = clip->bottom;
	words[2] = clip->left;
	words[3] = clip->right;
	words[4] = clip->outside_top;
	words[5] = clip->outside_bottom;
	words[6] = clip->outside_left;
	words[7] = clip->outside_right;
	sprite_words(entry->at, words);
	entry->at += 16u;
}

void video_sprite_add_origin(video_sprite_place *entry, uint16_t x, uint16_t y)
{
	/* a jump to the next entry that sets the origin */
	mem_write16(entry->at, (uint16_t)((entry->at >> 4) - 0x7FFFu));
	mem_write16(entry->at + 2u, y);
	mem_write16(entry->at + 4u, x);
	entry->at += 16u;
}

void video_sprite_list_end(video_sprite_place entry, uint16_t command)
{
	mem_write16(entry.at, command);
}

void video_sprite_setting(video_setting_place setting, uint16_t value)
{
	mem_write16(setting.at, value);
}

/* ---- the video memories' words at their places ---- */
void video_colour_put(video_colour_place place, uint16_t colour)
{
	mem_write16(place.at, colour);
}

void video_colours_put(video_colour_place place, uint16_t first, uint16_t second)
{
	mem_write32(place.at, first | ((uint32_t)second << 16));
}

void video_colour_pairs_from(video_colour_place *place, const uint32_t *pairs, uint32_t count)
{
	uint32_t index;

	for (index = 0; index < count; index++, place->at += 4u)
		mem_write32(place->at, program_halves32(&pairs[index]));    /* two colours, each a halfword */
}

void video_cells_from(video_cell_place *place, const uint16_t *cells, uint32_t count)
{
	/* at least one, as the original's loop */
	do
	{
		mem_write16(place->at, *cells++);
		place->at += 2u;
	} while (--count != 0u);
}

void video_tile_word(video_cell_place place, uint16_t word)
{
	mem_write16(place.at, word);
}

void video_tile_words(video_cell_place place, uint16_t first, uint16_t second)
{
	mem_write32(place.at, first | ((uint32_t)second << 16));
}

uint16_t video_tile_word_at(video_cell_place place)
{
	return mem_read16(place.at);
}

void video_line_value(video_line_place place, uint16_t value)
{
	mem_write16(place.at, value);
}

void video_line_long_put(video_line_place place, uint32_t value)
{
	mem_write32(place.at, value);
}

uint32_t video_line_long_at(video_line_place place)
{
	return mem_read32(place.at);
}

void video_text_word(video_text_place place, uint16_t word)
{
	mem_write16(place.at, word);
}

void video_text_words(video_text_place place, uint16_t first, uint16_t second)
{
	mem_write32(place.at, first | ((uint32_t)second << 16));
}

void video_text_clear(void)
{
	uint32_t place;

	for (place = video_text_cell(0, 0).at; place != video_text_cell(0, 28).at; place += 4u)
		mem_write32(place, 0u);
}

void video_registers_default(const struct video_registers_table *defaults)
{
	const uint16_t *words = (const uint16_t *)defaults;
	uint32_t place = VIDEO_REGISTERS, index;

	/* 16 bytes of the program's table, 64 of zeros, six zooms of 1:1, the text's and backdrop's word of the
	   table, five windows of the whole screen, the table's bitmap scroll and control: as the original writes them */
	for (index = 0; index < 4u; index++, place += 4u)
		mem_write32(place, words[2u * index] | ((uint32_t)words[2u * index + 1u] << 16));
	for (index = 0; index < 16u; index++, place += 4u)
		mem_write32(place, 0u);
	place = set_halfwords(place, 6u, 0x200u);
	mem_write32(place, words[8] | ((uint32_t)words[9] << 16));
	place += 4u;
	for (index = 0; index < 5u; index++, place += 8u)
	{
		mem_write32(place, 0u);
		mem_write32(place + 4u, 0xDF013Fu);
	}
	mem_write32(place, words[10] | ((uint32_t)words[11] << 16));
	mem_write32(place + 4u, words[12] | ((uint32_t)words[13] << 16));
}

uint8_t video_bitmap_read8(uint32_t place)
{
	return mem_read8(place);
}

uint16_t video_bitmap_read16(uint32_t place)
{
	return mem_read16(place);
}

uint32_t video_bitmap_read32(uint32_t place)
{
	return mem_read32(place);
}

void video_bitmap_write8(uint32_t place, uint8_t pixels)
{
	mem_write8(place, pixels);
}

void video_bitmap_write16(uint32_t place, uint16_t pixels)
{
	mem_write16(place, pixels);
}

void video_bitmap_write32(uint32_t place, uint32_t pixels)
{
	mem_write32(place, pixels);
}

uint32_t video_words_fill(video_cell_place place, uint32_t count, uint32_t value)
{
	return set_halfwords(place.at, count, value);
}

static uint32_t program_copy(uint32_t source, uint32_t dest, uint32_t count, uint32_t *source_end)
{
	uint32_t dest_end;

	move_string(source, count, dest, count, 2u, 0u, 0u, 0u, &dest_end, source_end);
	return dest_end;
}

void video_program_colours(uint32_t source, video_colour_place dest, uint32_t count, video_colour_place *dest_end,
	uint32_t *source_end)
{
	dest_end->at = program_copy(source, dest.at, count, source_end);
}

void video_program_cells(uint32_t source, video_cell_place dest, uint32_t count, video_cell_place *dest_end,
	uint32_t *source_end)
{
	dest_end->at = program_copy(source, dest.at, count, source_end);
}

void video_program_sprites(uint32_t source, video_sprite_place dest, uint32_t count, video_sprite_place *dest_end,
	uint32_t *source_end)
{
	dest_end->at = program_copy(source, dest.at, count, source_end);
}
