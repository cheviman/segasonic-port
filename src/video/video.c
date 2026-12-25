/**
 *    Name:        video/video.c
 *    Description: the picture's settings and the screen mode, the scrolls latched as a frame starts, the layer scripts that build the tilemaps, the palette lists and the palette copies queued for VBLANK
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* A layer script's bytes: below SCRIPT_SET_CELL a cell of the script dictionary, from there a command (the
   layer_script functions). Any other byte from there up ends the script, as SCRIPT_END does. */
enum script_command
{
	SCRIPT_SET_CELL            = 128,
	SCRIPT_SKIP                = 131,
	SCRIPT_FILL                = 134,
	SCRIPT_COUNT_UP            = 137,
	SCRIPT_COUNT_DOWN          = 140,
	SCRIPT_BYTES               = 143,
	SCRIPT_WORDS               = 146,
	SCRIPT_WORDS_TO_DICTIONARY = 149,
	SCRIPT_CLEAR_PAGES         = 152,
	SCRIPT_FILL_DOWN           = 155,
	SCRIPT_FILL_DOWN_WIDE      = 158,
	SCRIPT_FILL_UP             = 161,
	SCRIPT_REPEAT              = 164,
	SCRIPT_SKIP_LONG           = 167,
	SCRIPT_END                 = 170
};

/* How load_palette_list copies an entry's source */
enum palette_copy_mode
{
	PALETTE_WITH_PEN_0      = 0,
	PALETTE_BLOCK           = 2,
	PALETTE_REPEAT          = 4,
	PALETTE_WITH_PEN_0_AS_6 = 6    /* no list has it */
};

/* the cells of a tilemap page */
#define PAGE_CELLS 512

/* the copies queued for the vertical blank */
static struct vblank_copy *vblank_copy_queue(void)
{
	return game->vblank_copy_queue;
}

/* A command's count and cell; moves the script past them. */
static const struct layer_script_cell_run *take_cell_run(const uint8_t **script)
{
	const struct layer_script_cell_run *run = &LAYER_SCRIPT_DATA(*script)->run;

	*script += sizeof *run;
	return run;
}

/* Sets up the picture: apply_latched_scrolls to run at each VBLANK, the video's default settings (no zoom,
   every clip rectangle the screen), then set_screen_mode and clear_first_page_and_scrolls. */
void init_video_settings(void)
{
	game->vblank_start_hook = apply_latched_scrolls;
	video_registers_default(video_setting_defaults_data);
	set_screen_mode(0u);
	clear_first_page_and_scrolls();
}

/* Clears tilemap page 0, the scrolls for the next frame with the opaque layers, and their latched copy but
   for the last page number. */
void clear_first_page_and_scrolls(void)
{
	video_pages_fill(0u, 1u, 0u);
	memset(&game->next_scrolls, 0, sizeof(struct video_scrolls));
	game->video_layer_opaque_shadow = 0u;
	memset(&game->latched_scrolls, 0, offsetof(struct video_scrolls, pages[3][1]));
}

/* Unused: init_video_settings, then the four tile layers off and empty_vblank_hook as
   vblank_start_hook, so what the game sets for the picture would never be shown. */
void init_video_settings_layers_off(void)
{
	init_video_settings();
	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
	game->vblank_start_hook = empty_vblank_hook;
	empty_vblank_hook();
}

/* Unused: an empty function, the vblank_start_hook init_video_settings_layers_off installs. */
void empty_vblank_hook(void)
{

}

/* Runs at VBLANK: sends the latched scrolls and opaque layers to the video, then latches those the game has
   set since (scrolls, centres, pages, opaque layers): the picture gets them a frame later. */
void apply_latched_scrolls(void)
{
	video_scrolls_send(&game->latched_scrolls);
	video_planes_opaque(game->video_layer_opaque_latched);
	game->latched_scrolls = game->next_scrolls;
	game->video_layer_opaque_latched = game->video_layer_opaque_shadow;
}

/* Sets the screen from mode: wide (416 pixels, layers and sprites), and flipped, which
   setting_monitor_flip turns around once more; screen_mode keeps the result. */
void set_screen_mode(uint16_t mode)
{
	mode ^= game->setting_monitor_flip & 2u;
	game->screen_mode = mode;
	video_sprites_wide((mode & VIDEO_SCREEN_WIDE) != 0u);
	video_mode_clear(VIDEO_MODE_FLIP | VIDEO_MODE_WIDE);
	video_sprites_flip((mode & VIDEO_SCREEN_FLIPPED) != 0u ? VIDEO_SPRITES_FLIPPED : 0u);
	video_mode_set(((mode & VIDEO_SCREEN_WIDE) != 0u ? VIDEO_MODE_WIDE : 0u) | ((mode & VIDEO_SCREEN_FLIPPED) != 0u ? VIDEO_MODE_FLIP : 0u));
}

/* Runs a layer script, which writes tilemap cells from the one its first command sets: a byte below the commands writes that cell of the
   script dictionary, the commands (set cell, skips, fills, counts, listed cells, page clears, columns, repeats)
   are the layer_script functions, SCRIPT_END ends it. */
void run_layer_script(const uint8_t *script)
{
	video_cell_place cell = {0};
	uint8_t dictionary_index = 0u;
	uint8_t code = 0;

	for (;;)
	{
		code = *script++;
		switch (code)
		{
		case SCRIPT_SET_CELL:
			layer_script_set_address(&script, &cell);
			break;
		case SCRIPT_SKIP:
			layer_script_skip(&script, &cell);
			break;
		case SCRIPT_FILL:
			layer_script_fill(&script, &cell);
			break;
		case SCRIPT_COUNT_UP:
			layer_script_count_up(&script, &cell);
			break;
		case SCRIPT_COUNT_DOWN:
			layer_script_count_down(&script, &cell);
			break;
		case SCRIPT_BYTES:
			layer_script_bytes(&script, &cell);
			break;
		case SCRIPT_WORDS:
			layer_script_words(&script, &cell);
			break;
		case SCRIPT_WORDS_TO_DICTIONARY:
			layer_script_words_to_dictionary(&script, &cell, &dictionary_index);
			break;
		case SCRIPT_CLEAR_PAGES:
			layer_script_clear_pages(&script, &cell);
			break;
		case SCRIPT_FILL_DOWN:
			layer_script_fill_down(&script, &cell);
			break;
		case SCRIPT_FILL_DOWN_WIDE:
			layer_script_fill_down_wide(&script, &cell);
			break;
		case SCRIPT_FILL_UP:
			layer_script_fill_up(&script, &cell);
			break;
		case SCRIPT_REPEAT:
			layer_script_repeat(cell, &script);
			break;
		case SCRIPT_SKIP_LONG:
			layer_script_skip_long(&script, &cell);
			break;
		default:
			if (code >= SCRIPT_SET_CELL)
				return;
			video_tile_word(cell, game->layer_script_words[code]);
			video_cell_right(&cell);
			break;
		}
	}
}

/* SCRIPT_SET_CELL: dest = the cell of the number that follows. */
void layer_script_set_address(const uint8_t **script, video_cell_place *dest)
{
	*dest = video_cell_numbered(LAYER_SCRIPT_DATA(*script)->address.cell);
	*script += sizeof(struct layer_script_address);
}

/* SCRIPT_SKIP: dest moves a few cells, forward or back. */
void layer_script_skip(const uint8_t **script, video_cell_place *dest)
{
	video_cell_move(dest, LAYER_SCRIPT_DATA(*script)->skip.cells);
	*script += sizeof(struct tilemap_skip);
}

/* SCRIPT_SKIP_LONG: dest moves many cells, forward or back. */
void layer_script_skip_long(const uint8_t **script, video_cell_place *dest)
{
	video_cell_move(dest, LAYER_SCRIPT_DATA(*script)->long_skip.cells);
	*script += sizeof(struct tilemap_long_skip);
}

/* SCRIPT_FILL: a count and a cell: that cell count times. */
void layer_script_fill(const uint8_t **script, video_cell_place *dest)
{
	const struct layer_script_cell_run *run = take_cell_run(script);
	uint32_t i = 0;

	for (i = 0; i < run->count; i++)
	{
		video_tile_word(*dest, run->cell);
		video_cell_right(dest);
	}
}

/* SCRIPT_COUNT_UP: a count and a cell: count cells, each one more than the last. */
void layer_script_count_up(const uint8_t **script, video_cell_place *dest)
{
	const struct layer_script_cell_run *run = take_cell_run(script);
	uint32_t i = 0;

	for (i = 0; i < run->count; i++)
	{
		video_tile_word(*dest, run->cell + i);
		video_cell_right(dest);
	}
}

/* SCRIPT_COUNT_DOWN: a count and a cell: count cells, each one less than the last. */
void layer_script_count_down(const uint8_t **script, video_cell_place *dest)
{
	const struct layer_script_cell_run *run = take_cell_run(script);
	uint32_t i = 0;

	for (i = 0; i < run->count; i++)
	{
		video_tile_word(*dest, run->cell - i);
		video_cell_right(dest);
	}
}

/* SCRIPT_BYTES: a count and a group of tiles, then count tiles of that group, one per cell. */
void layer_script_bytes(const uint8_t **script, video_cell_place *dest)
{
	const struct layer_script_byte_cells *run = &LAYER_SCRIPT_DATA(*script)->bytes;
	uint16_t tile = VIDEO_TILE_GROUP(run->high_byte);
	uint32_t i = 0;

	*script += sizeof *run;
	for (i = 0; i < run->count; i++)
	{
		tile = VIDEO_TILE_IN_GROUP(tile, *(*script)++);
		video_tile_word(*dest, tile);
		video_cell_right(dest);
	}
}

/* SCRIPT_WORDS: a count, then count whole cells. */
void layer_script_words(const uint8_t **script, video_cell_place *dest)
{
	const uint32_t count = LAYER_SCRIPT_DATA(*script)->words.count;

	*script += sizeof(struct layer_script_word_cells);
	video_cells_from(dest, LAYER_SCRIPT_CELLS_IN(*script), count);
	*script += count * sizeof(uint16_t);
}

/* SCRIPT_WORDS_TO_DICTIONARY: as SCRIPT_WORDS, each cell also kept in the script dictionary from
   dictionary_index, which wraps within its 128 cells. */
void layer_script_words_to_dictionary(const uint8_t **script, video_cell_place *dest, uint8_t *dictionary_index)
{
	const uint32_t count = LAYER_SCRIPT_DATA(*script)->words.count;
	uint32_t i = 0;

	*script += sizeof(struct layer_script_word_cells);
	for (i = 0; i < count; i++)
	{
		const uint16_t tile = *LAYER_SCRIPT_CELLS_IN(*script);

		*script += sizeof(uint16_t);
		video_tile_word(*dest, tile);
		video_cell_right(dest);
		game->layer_script_words[*dictionary_index] = tile;
		*dictionary_index = (*dictionary_index + 1u) & 0x7Fu;
	}
}

/* SCRIPT_CLEAR_PAGES: a cell number and a page count: clears that many pages from that cell, and leaves
   dest at it. */
void layer_script_clear_pages(const uint8_t **script, video_cell_place *dest)
{
	const struct layer_script_page_clear *clear = &LAYER_SCRIPT_DATA(*script)->clear;

	*dest = video_cell_numbered(clear->cell);
	video_words_fill(*dest, clear->pages * PAGE_CELLS, 0u);
	*script += sizeof *clear;
}

/* SCRIPT_FILL_DOWN: a count and a cell: that cell down a column of a map 32 cells wide. */
void layer_script_fill_down(const uint8_t **script, video_cell_place *dest)
{
	const struct layer_script_cell_run *run = take_cell_run(script);
	uint32_t i = 0;

	for (i = 0; i < run->count; i++)
	{
		video_tile_word(*dest, run->cell);
		video_cell_down(dest);
	}
}

/* SCRIPT_FILL_UP: a count and a cell: that cell up a column of a map 32 cells wide. */
void layer_script_fill_up(const uint8_t **script, video_cell_place *dest)
{
	const struct layer_script_cell_run *run = take_cell_run(script);
	uint32_t i = 0;

	for (i = 0; i < run->count; i++)
	{
		video_tile_word(*dest, run->cell);
		video_cell_up(dest);
	}
}

/* SCRIPT_FILL_DOWN_WIDE: a count and a cell: that cell down a column of a map 64 cells wide. */
void layer_script_fill_down_wide(const uint8_t **script, video_cell_place *dest)
{
	const struct layer_script_cell_run *run = take_cell_run(script);
	uint32_t i = 0;

	for (i = 0; i < run->count; i++)
	{
		video_tile_word(*dest, run->cell);
		video_cell_down_wide(dest);
	}
}

/* SCRIPT_REPEAT: a count and a cell: written count times to the same place, so once; dest does not move. */
void layer_script_repeat(video_cell_place dest, const uint8_t **script)
{
	video_tile_word(dest, take_cell_run(script)->cell);
}

/* Writes 0 over count cells from dest, stepping as step does. */
static void erase_cells(video_cell_place *dest, uint32_t count, void (*step)(video_cell_place *))
{
	uint32_t i = 0;

	for (i = 0; i < count; i++)
	{
		video_tile_word(*dest, 0u);
		step(dest);
	}
}

/* Unused: walks a layer script like run_layer_script but writes 0 to every cell it would draw, skipping the
   data (the script dictionary is left alone); the set-cell, skip and page-clear commands work as there. */
void erase_layer_script(const uint8_t *script, video_cell_place dest)
{
	uint32_t count = 0;
	uint8_t code = 0;

	for (;;)
	{
		code = *script++;
		switch (code)
		{
		case SCRIPT_SET_CELL:
			layer_script_set_address(&script, &dest);
			break;
		case SCRIPT_SKIP:
			layer_script_skip(&script, &dest);
			break;
		case SCRIPT_FILL:
		case SCRIPT_COUNT_UP:
		case SCRIPT_COUNT_DOWN:
			erase_cells(&dest, take_cell_run(&script)->count, video_cell_right);
			break;
		case SCRIPT_BYTES:
			count = LAYER_SCRIPT_DATA(script)->bytes.count;
			script += sizeof(struct layer_script_byte_cells) + count;
			erase_cells(&dest, count, video_cell_right);
			break;
		case SCRIPT_WORDS:
		case SCRIPT_WORDS_TO_DICTIONARY:
			count = LAYER_SCRIPT_DATA(script)->words.count;
			script += sizeof(struct layer_script_word_cells) + count * sizeof(uint16_t);
			erase_cells(&dest, count, video_cell_right);
			break;
		case SCRIPT_CLEAR_PAGES:
			layer_script_clear_pages(&script, &dest);
			break;
		case SCRIPT_FILL_DOWN:
			erase_cells(&dest, take_cell_run(&script)->count, video_cell_down);
			break;
		case SCRIPT_FILL_DOWN_WIDE:
			erase_cells(&dest, take_cell_run(&script)->count, video_cell_down_wide);
			break;
		case SCRIPT_FILL_UP:
			erase_cells(&dest, take_cell_run(&script)->count, video_cell_up);
			break;
		case SCRIPT_REPEAT:
			take_cell_run(&script);
			video_tile_word(dest, 0u);
			break;
		case SCRIPT_SKIP_LONG:
			layer_script_skip_long(&script, &dest);
			break;
		default:
			if (code >= SCRIPT_SET_CELL)
				return;
			erase_cells(&dest, 1u, video_cell_right);
			break;
		}
	}
}

/* Empties the VBLANK copies and loads default_palette_list into the palette (load_palette_list). */
void load_default_palettes(void)
{
	game->vblank_copies_pending = 0u;
	game->vblank_copy_count = 0u;
	load_palette_list(default_palette_list_data);
}

/* Loads the palette from a list: a count, then entries of a source, a palette position and an enum
   palette_copy_mode, each source running to the next entry's. */
void load_palette_list(const uint8_t *palette_list)
{
	const struct palette_load_list *list = record_at(palette_list, 0u);
	const struct palette_list_entry *entry = record_at(palette_list, sizeof *list);
	video_colour_place dest = video_colour_of(0u, 0u);
	uint32_t source = 0, size = 0, i = 0;
	uint16_t copy_mode = 0;

	for (i = 0; i < list->entry_count; i++)
	{
		source = entry->source;
		dest = video_colour_named(entry->palette_offset);
		copy_mode = entry->copy_mode;
		entry++;
		size = entry->source - source;
		switch (copy_mode)
		{
		case PALETTE_WITH_PEN_0:
		case PALETTE_WITH_PEN_0_AS_6:
			dest = copy_palettes_with_pen_0(copy_mode, size, data_link(source), dest);
			break;
		case PALETTE_BLOCK:
			dest = copy_palette_block(size, data_link(source), dest);
			break;
		case PALETTE_REPEAT:
		{
			/* this entry has the 16-colour blocks after its counts */
			const struct palette_repeat_source *repeat = record_at(entry, 0u);

			dest = repeat_palette_block(size, data_link(source), dest, data_link(repeat->palettes));
			entry = record_at(entry, sizeof *repeat);
			break;
		}
		}
	}
}

/* Writes 16-colour palettes at dest from size bytes of source colours: pen 0 is pen_0_color, pens 1-15 the
   next 15 colours of the source. Returns the colour past them. */
video_colour_place copy_palettes_with_pen_0(uint16_t pen_0_color, uint32_t size, const uint16_t *source, video_colour_place dest)
{
	const struct palette_pens_1_15 *pens = (const void *)source;
	int32_t colours_left = size >> 1;

	do
	{
		video_colour_put(dest, pen_0_color);
		video_colour_next(&dest);
		video_colour_pairs_from(&dest, &pens->pens_1_2, 7u);
		video_colour_put(dest, pens->pen_15);
		video_colour_next(&dest);
		pens++;
		colours_left -= 15;
	} while (colours_left > 0);
	return dest;
}

/* Copies size bytes of colours from source into the palette at dest; returns the colour past them. */
video_colour_place copy_palette_block(uint32_t size, const uint16_t *source, video_colour_place dest)
{
	return video_program_colours(source, dest, size >> 1);
}

/* Writes the 16-colour blocks at palettes one after another, each as many times as its count; size is the
   bytes of repeat_counts, two a block. Returns the colour past them. */
video_colour_place repeat_palette_block(uint32_t size, const uint16_t *repeat_counts, video_colour_place dest, const uint16_t *palettes)
{
	uint32_t block = 0, repeat = 0;

	for (block = 0; block < size >> 1; block++)
	{
		const uint16_t *source = palettes;

		for (repeat = 0; repeat < repeat_counts[block]; repeat++)
		{
			dest = video_program_colours(source, dest, 16u);
			palettes = source + 16;
		}
	}
	return dest;
}

/* Adds a copy of 16 colours to vblank_copy_queue for the next VBLANK: from source to dest (which also says how
   many times it is copied); vblank_copies_pending is cleared while the entry is written, then set. */
void queue_vblank_copy(const struct palette_row *source, video_colour_place dest)
{
	struct vblank_copy *entry = NULL;

	game->vblank_copies_pending = 0u;
	entry = &vblank_copy_queue()[game->vblank_copy_count];
	game->vblank_copy_count++;
	entry->source = source->colours;
	entry->dest = video_colour_number(dest);
	entry->halfwords = 16u;
	game->vblank_copies_pending = 1u;
}
