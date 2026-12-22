/**
 *    Name:        video_board.c
 *    Description: the board's map of the native picture's state (video/native.h): its memories by address
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game's video layer (video_layer_native.c) has no address of the board's. What is left that does: the test
 *    mode's memory tests (arcade/), which write and read the board's memories, and a write of the tile memory's last
 *    words, where the chip keeps its settings. Both come here. A port with no board leaves this file out.
 */
#include "s32/machine.h"
#include "video/layer.h"
#include "video/native.h"

#include <string.h>

#define MIXER_WORDS  0x40u

/* a setting by its offset from the first of them */
static void set_setting(uint32_t offset, uint16_t value)
{
	struct video_settings *settings = &video_state.settings;

	if (offset == 0x00u)
	{
		video_state_set_mode(value, true);
		video_state_set_mode((uint16_t)~value, false);
	}
	else if (offset == 0x02u)
	{
		video_state_set_planes(value, true);
		video_state_set_planes((uint16_t)~value, false);
	}
	else if (offset == 0x04u)
		video_state_set_line_effects(value);
	else if (offset == 0x06u)
		video_state_set_windows_selected(value);
	else if (offset >= 0x10u && offset < 0x30u)
	{
		struct video_plane *plane = &settings->plane[(offset - 0x10u) >> 3];

		switch (offset & 6u)
		{
		case 0: plane->scroll_x_fraction = value; break;
		case 2: plane->scroll_x = value; break;
		case 4: plane->scroll_y_fraction = value; break;
		default: plane->scroll_y = value; break;
		}
	}
	else if (offset >= 0x30u && offset < 0x40u)
	{
		struct video_plane *plane = &settings->plane[(offset - 0x30u) >> 2];

		if (offset & 2u)
			plane->center_y = value;
		else
			plane->center_x = value;
	}
	else if (offset >= 0x40u && offset < 0x50u)
		video_state_set_pages((offset - 0x40u) >> 2, (offset >> 1) & 1u, value);
	else if (offset >= 0x50u && offset < 0x58u)
	{
		struct video_plane *plane = &settings->plane[(offset - 0x50u) >> 2];

		if (offset & 2u)
			plane->zoom_y = value;
		else
			plane->zoom_x = value;
	}
	else if (offset == 0x5Cu)
		video_state_set_text_source(value);
	else if (offset == 0x5Eu)
		video_state_set_backdrop(value);
	else if (offset >= 0x60u && offset < 0x88u)
		settings->window[(offset - 0x60u) >> 3].edge[((offset - 0x60u) >> 1) & 3u] = value;
	else if (offset == 0x88u)
		settings->bitmap.scroll_x = value;
	else if (offset == 0x8Au)
		settings->bitmap.scroll_y = value;
	else if (offset == 0x8Cu)
		settings->bitmap.palette = value;
	else if (offset == 0x8Eu)
		video_state_set_layers_off(value);
}

void video_board_setting(uint32_t index, uint16_t word)
{
	set_setting(2u * (index - VIDEO_SETTINGS_FIRST_WORD), word);
}

/* ---- s32_board.video_read/write: the board's 0x3, 0x4 and 0x6 regions ---- */

static uint16_t board_read(uint32_t address)
{
	switch (address >> 20)
	{
	case 0x3: return video_tile_memory_word((address & 0x1FFFFu) >> 1);
	case 0x4: return video_list_word((address & 0x1FFFFu) >> 1);
	default:
		/* (the mixer's settings are not read back: nothing does) */
		if (address & 0x10000u)
			return 0xFFFFu;
		return video_state_colour((address >> 1) & 0x7FFFu);
	}
}

static void put_cell(uint32_t index, uint16_t data, uint16_t mask)
{
	video_state_put_cell(index, (uint16_t)((video_tile_memory_word(index) & ~mask) | (data & mask)));
}

static void board_write(uint32_t address, uint16_t data, uint16_t mask)
{
	switch (address >> 20)
	{
	case 0x3: put_cell((address & 0x1FFFFu) >> 1, data, mask); break;
	case 0x4: video_state_put_list((address & 0x1FFFFu) >> 1, data, mask); break;
	default:
		if (address & 0x10000u)
		{
			if (mask == 0xFFFFu)    /* (the game writes the mixer by halfwords) */
				video_state_put_mixer((address >> 1) & (MIXER_WORDS - 1u), data);
		}
		else
			video_state_put_colour((address >> 1) & 0x7FFFu, data, mask);
		break;
	}
}

void video_native_attach(void)
{
	uint32_t number;

	memset(&video_state, 0, sizeof(video_state));
	/* power-on contents, as in MAME's video start */
	video_state_put_cell(VIDEO_SETTINGS_FIRST_WORD, 0x8000u);
	for (number = 0; number < MIXER_WORDS; number++)
		video_state_put_mixer(number, 0xFFFFu);
	s32_board.video_read = board_read;
	s32_board.video_write = board_write;
}
