/**
 *    Name:        arcade/test_mode.c
 *    Description: the test mode: the menu, the memory, input and sound tests, the CRT test, the game and coin assignments, the bookkeeping screen, the backup clear, the output test, the exit
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* test_screen: what run_test_mode runs */
enum test_screen
{
	SCREEN_MENU,
	SCREEN_CONTINUE_MODE,
	SCREEN_MEMORY,
	SCREEN_INPUTS,
	SCREEN_SOUND,
	SCREEN_CRT,
	SCREEN_GAME_ASSIGNMENTS,
	SCREEN_COIN_ASSIGNMENTS,
	SCREEN_BOOKKEEPING,
	SCREEN_BACKUP_CLEAR,
	SCREEN_OUTPUTS,
	SCREEN_EXIT,
	SCREEN_MENU_AGAIN,
};

/* test_cursor on the menu (item n opens test_screen n + 1) */
enum menu_item
{
	MENU_ITEM_OUTPUTS = 9,
	MENU_ITEM_EXIT = 10,
};

/* test_cursor on the GAME ASSIGNMENTS screen; the last one is past the cursor's list */
enum assignment_item
{
	ASSIGN_DIFFICULTY,
	ASSIGN_VITALITY,
	ASSIGN_ADVERTISE_SOUND,
	ASSIGN_MONITOR_FLIP,
	ASSIGN_CABINET_TYPE,
	ASSIGN_START_BUTTONS,
	ASSIGN_MOVING_SEAT,
	ASSIGN_EXIT,
	ASSIGN_SMALL_LARGE,
};

/* test_cursor on the BACKUP DATA CLEAR screen */
enum backup_clear_item
{
	BACKUP_CLEAR_YES,
	BACKUP_CLEAR_NO,
	BACKUP_CLEAR_YES_AGAIN,
};

/* test_screen_ready on the C.R.T. TEST */
enum crt_test_step
{
	CRT_TEST_START,
	CRT_TEST_DRAW_BARS,
	CRT_TEST_SHOW_BARS,
	CRT_TEST_DRAW_LINES,
	CRT_TEST_SHOW_LINES,
};


#define SOUND_TEST_LAST 140

/* Draws the list of texts at place. */
static void show_text(const void *place)
{
	draw_text_list(place);
}

/* Back to the TEST MODE menu, the cursor on the item the screen was opened from. */
static void return_to_test_menu(void)
{
	game->test_cursor = game->test_menu_item;
	game->test_screen = SCREEN_MENU;
	game->test_screen_ready = 1u;
	draw_test_menu();
}

/* Back to the TEST MODE menu, the cursor on EXIT. */
static void return_to_menu_at_exit(void)
{
	game->test_cursor = MENU_ITEM_EXIT;
	game->test_screen = SCREEN_MENU;
	game->test_screen_ready = 1u;
	draw_test_menu();
}

/* The screen after this one, from its first frame. */
static void next_test_screen(void)
{
	game->test_screen++;
	game->test_screen_ready = 0u;
}

/* A screen is done: in continue mode on to the next test, else back to the menu. */
static void leave_test_screen(void)
{
	if (game->test_continue_mode != 0u)
		next_test_screen();
	else
		return_to_test_menu();
}

/* No colour offset, neither of the two: the picture with its own colours. */
static void clear_color_offsets(void)
{
	game->color_offset_red = 0u;
	game->color_offset_blue = 0u;
	game->color_offset_green = 0u;
	game->color_offset_2_red = 0u;
	game->color_offset_2_blue = 0u;
	game->color_offset_2_green = 0u;
}

/* The bitmap layer in 8 bpp, all of it colour 9. */
static void fill_bitmap_background(void)
{
	video_mode_set(VIDEO_MODE_BITMAP_8BPP);
	video_pages_fill(0u, 112u, 0x909u);
}

/* The colour as the last fill_test_rect or line repeated it for its pixels */
static uint32_t test_fill_color;

/* fill_rect, the rectangle mirrored about the screen's centre on a flipped screen. */
static void fill_test_rect(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom, uint32_t color)
{
	if (video_mode(VIDEO_MODE_FLIP) != 0u)
		test_fill_color = fill_rect(320u - left, 224u - top, 320u - right, 224u - bottom, color);
	else
		test_fill_color = fill_rect(left, top, right, bottom, color);
}

/* test_cursor's column and row in positions, the cursor going back to 0 past the list's end (a negative
   column). */
static void place_test_cursor(const struct text_cell_position *positions)
{
	while (positions[game->test_cursor].column < 0)
		game->test_cursor = 0u;
	game->test_cursor_column = positions[game->test_cursor].column;
	game->test_cursor_row = positions[game->test_cursor].row;
}

/* Enters the test mode: display off, show_eeprom_write_count when service is held, palettes, the
   picture's settings, sprites, init_sound and every player stopped, objects reset, text and bitmap layers cleared
   (8 bpp, colour 9), the
   moving seat's outputs and colour offsets off, test_mode on, on the menu; then the first run_test_mode. */
void start_test_mode(void)
{
	video_display_off();
	game->show_eeprom_write_count = 0u;
	if ((game->input_ports_active & INPUT_TEST_MOVE) != 0u)
		game->show_eeprom_write_count = 1u;
	game->display_off_frames = 20u;
	load_default_palettes();
	init_video_settings();
	init_sprites();
	init_sound();
	platform_outputs_set(platform_outputs() & ~8u);
	queue_sound(SOUND_STOP_ALL);
	wait_for_frames();
	reset_objects();
	clear_sprite_buckets();
	set_screen_mode(0u);
	video_text_clear();
	clear_bitmap_layer(0u, 0u);
	test_fill_color = 0u;
	video_planes_set_hidden(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
	set_bitmap_scroll(0u, 1u);
	game->test_mode = 0xFFu;
	game->test_screen = SCREEN_MENU;
	game->test_cursor = 0u;
	game->test_continue_mode = 0u;
	game->test_screen_ready = 0u;
	platform_outputs_set(platform_outputs() & ~0xCu);
	clear_color_offsets();
	game->backup_clear_timer = 0u;
	video_plane_mixing(VIDEO_PLANE_BITMAP, VIDEO_MIXING(0x1u, 2u, 0u));
	fill_bitmap_background();
	run_test_mode();
}

/* One frame of the test mode: the screen test_screen names. */
void CONSOLE_ORIGINAL(run_test_mode)(void)
{
	switch (game->test_screen)
	{
	case SCREEN_MENU:
	case SCREEN_MENU_AGAIN:
		test_menu();
		break;
	case SCREEN_CONTINUE_MODE:
		toggle_test_continue_mode();
		break;
	case SCREEN_MEMORY:
		test_memory();
		break;
	case SCREEN_INPUTS:
		test_inputs();
		break;
	case SCREEN_SOUND:
		test_sound();
		break;
	case SCREEN_CRT:
		test_crt();
		break;
	case SCREEN_GAME_ASSIGNMENTS:
		test_game_assignments();
		break;
	case SCREEN_COIN_ASSIGNMENTS:
		test_coin_assignments();
		break;
	case SCREEN_BOOKKEEPING:
		test_bookkeeping();
		break;
	case SCREEN_BACKUP_CLEAR:
		test_backup_clear();
		break;
	case SCREEN_OUTPUTS:
		test_outputs();
		break;
	case SCREEN_EXIT:
		exit_test_mode();
		break;
	}
}

/* The TEST MODE menu: drawn on its first frame with the cursor on EXIT; the move switch takes the cursor
   down the items, wrapping, past OUTPUT TEST without a moving seat; the pick switch opens the item. */
void test_menu(void)
{
	erase_test_cursor(test_menu_cursor_positions_data);
	if (game->test_screen_ready == 0u)
	{
		game->test_screen_ready++;
		video_text_clear();
		game->test_cursor = MENU_ITEM_EXIT;
		draw_test_menu();
		return;
	}
	if ((game->inputs_pressed & INPUT_TEST_MOVE) != 0u)
	{
		game->test_cursor++;
		if (platform_saved_moving_seat() == 0u && game->test_cursor == MENU_ITEM_OUTPUTS)
			game->test_cursor++;
	}
	place_test_cursor(test_menu_cursor_positions_data);
	blink_test_cursor();
	if ((game->inputs_pressed & INPUT_TEST_PICK) != 0u)
	{
		game->test_screen = game->test_cursor + 1u;
		game->test_menu_item = game->test_cursor;
		game->test_screen_ready = 0u;
	}
}

/* Prints the TEST MODE menu on a cleared text layer, its OUTPUT TEST line only with a moving seat, and
   the EEPROM's write count (decimal, at 31,26) when show_eeprom_write_count is set. */
void draw_test_menu(void)
{
	game->test_cursor_positions = test_menu_cursor_positions_data;
	video_text_clear();
	if (game->show_eeprom_write_count != 0u)
		draw_hex_8(to_bcd((uint16_t)game->eeprom_write_count), video_text_cell(31, 26));
	show_text(test_menu_text_data);
	if (platform_saved_moving_seat() != 0u)
		show_text(test_menu_output_test_text_data);
}

/* The menu's first item: switches between INDIVIDUAL MODE and CONTINUE MODE, printing which, and is back
   on the menu at once. In continue mode each test goes on to the next instead of the menu. */
void toggle_test_continue_mode(void)
{
	game->test_continue_mode = ~game->test_continue_mode;
	show_text(game->test_continue_mode != 0u ? continue_mode_text_data : individual_mode_text_data);
	game->test_screen = SCREEN_MENU;
	game->test_screen_ready = 1u;
}

/* MEMORY TEST, all on its first frame: with the sound program held, the
   work, video, sprite, palette and sound RAM tests; then video and sound set up again
   and the 19 results printed from memory_test_errors.
   Bug kept: clearing memory_test_errors also clears show_eeprom_write_count. */
void test_memory(void)
{
	if (game->test_screen_ready == 0u)
	{
		uint32_t font_pixels = 0, test = 0;

		game->test_screen_ready++;
		video_text_clear();
		show_text(memory_test_text_data);
		show_text(memory_test_dashes_text_data);
		game->memory_test_errors = 0u;
		game->show_eeprom_write_count = 0u;
		platform_sound_hold(1u);
		test_work_ram();
		test_video_ram();
		test_sprite_ram();
		test_palette_ram();
		test_sound_ram();
		video_display_off();
		game->display_off_frames = 120u;
		load_default_palettes();
		font_pixels = load_text_font();
		init_video_settings();
		reset_objects();
		init_sound();
		init_sprites();
		clear_sprite_buckets();
		set_screen_mode(0u);
		video_text_clear();
		clear_bitmap_layer(0u, font_pixels);
		video_planes_set_hidden(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
		set_bitmap_scroll(0u, 1u);
		fill_bitmap_background();
		clear_color_offsets();
		show_text(memory_test_text_data);
		show_text(memory_test_done_text_data);
		show_text(memory_test_dashes_text_data);
		if (game->memory_test_errors != 0u)
			show_text(memory_test_error_text_data);
		for (test = 0; test < 19u; test++)
		{
			const uint16_t *text_offsets = memory_test_good_offsets_data;

			if ((game->memory_test_errors & (1u << test)) != 0u)
				text_offsets = memory_test_bad_offsets_data;
			show_text(record_at(memory_test_result_texts_data, text_offsets[test]));
		}
	}
	if ((game->inputs_pressed & INPUT_TEST_PICK) != 0u)
		leave_test_screen();
}

/* The INPUT TEST's first frame: its texts, a panel a player on the bitmap layer (the third for 3 players)
   and the three cursors. */
static void start_input_test(void)
{
	struct object *cursor = game->input_test_cursors;

	game->test_screen_ready = 1u;
	game->input_test_switch_pressed = 0u;
	game->input_test_switch_released = 0u;
	video_text_clear();
	video_plane_mixing(VIDEO_PLANE_BITMAP, VIDEO_MIXING(0x1u, 2u, 0u));
	show_text(input_test_text_data);
	if (game->setting_cabinet_type != 0u)
		show_text(input_test_text_3p_data);
	show_text(input_test_chute_2_text_data);
	if (game->setting_coin_chute_type != 0u && game->setting_cabinet_type != 0u)
		show_text(input_test_chute_3_text_data);
	if (game->setting_no_start_buttons != 0u)
		show_text(input_test_start_erase_text_data);
	fill_test_rect(160u, 48u, 312u, 96u, 2u);
	fill_test_rect(160u, 104u, 312u, 152u, 0xEu);
	if (game->setting_cabinet_type != 0u)
		fill_test_rect(160u, 160u, 312u, 208u, 6u);
	current_object = allocate_piece();
	game->screen_sprite_block = current_object;
	cursor[0].screen_x = 236;
	cursor[0].screen_y = 72;
	cursor[0].sprite_frame = 0x1120u;
	cursor[0].sprite_palette = 0x130u;
	cursor[0].sprite_scale = 128;
	cursor[0].sprite_layer = 0u;
	cursor[0].sprite_flags = 0u;
	cursor[1].screen_x = 236;
	cursor[1].screen_y = 128;
	cursor[1].sprite_frame = 0x1120u;
	cursor[1].sprite_palette = 0x140u;
	cursor[1].sprite_scale = 128;
	cursor[1].sprite_layer = 0u;
	cursor[1].sprite_flags = 0u;
	cursor[2].screen_x = 236;
	cursor[2].screen_y = 184;
	cursor[2].sprite_frame = 0x1120u;
	cursor[2].sprite_palette = 0x150u;
	cursor[2].sprite_scale = 128;
	cursor[2].sprite_layer = 0u;
	cursor[2].sprite_flags = 0u;
	game->trackball_1_quadrants = 0u;
	game->trackball_2_quadrants = 0u;
	game->trackball_3_quadrants = 0u;
}

/* Every switch's ON or OFF text, by input_ports_active. */
static void show_input_switches(void)
{
	uint32_t switches = 0, i = 0;
	const uint32_t *on_texts = NULL, *off_texts = NULL;
	const uint8_t *input_bits = NULL;

	if (game->setting_no_start_buttons != 0u)
	{
		switches = 6u;
		input_bits = input_test_bits_no_start_2p_data;
		on_texts = input_test_on_texts_no_start_2p_data;
		off_texts = input_test_off_texts_no_start_2p_data;
		if (game->setting_cabinet_type != 0u)
		{
			switches = 7u;
			input_bits = input_test_bits_no_start_3p_data;
			on_texts = input_test_on_texts_no_start_3p_data;
			off_texts = input_test_off_texts_no_start_3p_data;
		}
	}
	else
	{
		switches = 8u;
		input_bits = input_test_bits_2p_data;
		on_texts = input_test_on_texts_2p_data;
		off_texts = input_test_off_texts_2p_data;
		if (game->setting_cabinet_type != 0u)
		{
			switches = 10u;
			input_bits = input_test_bits_3p_data;
			on_texts = input_test_on_texts_3p_data;
			off_texts = input_test_off_texts_3p_data;
		}
	}
	for (i = switches; i-- > 0u;)
	{
		const uint32_t *texts = (game->input_ports_active & (1u << input_bits[i])) != 0u ? on_texts : off_texts;

		show_text(data_link(texts[i]));
	}
	show_text((game->input_ports_active & INPUT_COIN_1) != 0u ? input_test_coin_1_on_text_data : input_test_coin_1_off_text_data);
	show_text((game->input_ports_active & INPUT_COIN_2) != 0u ? input_test_coin_2_on_text_data : input_test_coin_2_off_text_data);
	if (game->setting_cabinet_type != 0u && game->setting_coin_chute_type != 0u)
		show_text((game->input_ports_active & INPUT_COIN_3) != 0u ? input_test_coin_3_on_text_data : input_test_coin_3_off_text_data);
}

/* Leaves the INPUT TEST once test is let go after being pressed; a test held from the menu counts only
   after it was let go. */
static void check_input_test_exit(void)
{
	if ((game->input_ports_active & INPUT_TEST_PICK) != 0u && game->input_test_switch_released == 0u)
		return;
	game->input_test_switch_released = 1u;
	if ((game->input_ports_active & INPUT_TEST_PICK) != 0u)
		game->input_test_switch_pressed = 1u;
	else if (game->input_test_switch_pressed != 0u)
	{
		free_piece(game->screen_sprite_block);
		init_sprites();
		fill_bitmap_background();
		leave_test_screen();
	}
}

/* INPUT TEST: set up on its first frame; then every frame each switch shows ON or OFF and the trackballs
   move the cursors. Test, pressed and released, leaves. */
void test_inputs(void)
{
	if (game->test_screen_ready == 0u)
	{
		start_input_test();
		return;
	}
	show_input_switches();
	move_input_test_cursors();
	check_input_test_exit();
}

/* Queues and draws the input test's cursors (the third for 3 players), prints GOOD for each trackball that
   has moved all four ways, then moves each cursor by its trackball / 4, within x 165-306 and its panel's
   rows. */
void move_input_test_cursors(void)
{
	const int16_t *bottom_limits = input_test_cursor_bottom_limits_data;
	const int16_t *top_limits = input_test_cursor_top_limits_data;
	struct object *cursor = game->input_test_cursors;
	int16_t trackball_dx = 0, trackball_dy = 0;
	uint32_t n = 0;

	for (n = 0; n < 2; n++)
	{
		current_object = &cursor[n];
		queue_sprite_in_layer();
	}
	if (game->trackball_1_quadrants == 0xFu)
		show_text(input_test_trackball_1_good_text_data);
	if (game->trackball_2_quadrants == 0xFu)
		show_text(input_test_trackball_2_good_text_data);
	if (game->setting_cabinet_type != 0u)
	{
		current_object = &cursor[2];
		queue_sprite_in_layer();
		if (game->trackball_3_quadrants == 0xFu)
			show_text(input_test_trackball_3_good_text_data);
	}
	draw_queued_strings(build_sprite_list());
	current_object = game->screen_sprite_block;
	trackball_dx = game->trackballs[0].x;
	trackball_dy = game->trackballs[0].y;
	game->trackball_1_quadrants |= get_trackball_quadrant(trackball_dx, trackball_dy);
	cursor[0].screen_x += trackball_dx >> 2;
	cursor[0].screen_y += trackball_dy >> 2;
	trackball_dx = game->trackballs[1].x;
	trackball_dy = game->trackballs[1].y;
	game->trackball_2_quadrants |= get_trackball_quadrant(trackball_dx, trackball_dy);
	cursor[1].screen_x += trackball_dx >> 2;
	cursor[1].screen_y += trackball_dy >> 2;
	trackball_dx = game->trackballs[2].x;
	trackball_dy = game->trackballs[2].y;
	game->trackball_3_quadrants |= get_trackball_quadrant(trackball_dx, trackball_dy);
	cursor[2].screen_x += trackball_dx >> 2;
	cursor[2].screen_y += trackball_dy >> 2;
	for (n = 0; n < 3; n++)
	{
		if (cursor[n].screen_x <= 165)
			cursor[n].screen_x = 165;
		if (cursor[n].screen_x >= 306)
			cursor[n].screen_x = 306;
		/* the limits' entries run backwards, from 3 */
		if (bottom_limits[3u - n] <= cursor[n].screen_y)
			cursor[n].screen_y = bottom_limits[3u - n];
		if (cursor[n].screen_y <= top_limits[3u - n])
			cursor[n].screen_y = top_limits[3u - n];
	}
}

/* The direction bit of a trackball move: 1 (dx and dy not negative), 2 (dy negative), 4 (dx negative)
   or 8 (both negative); a trackball at rest counts as 1. */
uint8_t get_trackball_quadrant(int8_t dx, int8_t dy)
{
	if (dx < 0)
		return dy < 0 ? 8u : 4u;
	return dy < 0 ? 2u : 1u;
}

/* Prints sound_test_number in decimal at 20,12. */
static void draw_sound_test_number(void)
{
	draw_test_hex_4(to_bcd(game->sound_test_number), video_text_cell(20, 12));
}

/* SOUND TEST: sound_test_number shown at 20,12; service steps it 0-140 (wrapping) and plays it after
   stopping the players and the voices (number 0: nothing more); test stops the players and leaves. */
void test_sound(void)
{
	uint8_t sound_id = 0;

	if (game->test_screen_ready == 0u)
	{
		video_text_clear();
		game->sound_test_number = 0u;
		show_text(sound_test_text_data);
		game->test_screen_ready++;
		queue_sound(SOUND_STOP_ALL);
		draw_sound_test_number();
		return;
	}
	if ((game->inputs_pressed & INPUT_TEST_PICK) != 0u)
	{
		queue_sound(SOUND_STOP_ALL);
		leave_test_screen();
		return;
	}
	if ((game->inputs_pressed & INPUT_TEST_MOVE) == 0u)
		return;
	game->sound_test_number++;
	queue_sound(SOUND_STOP_ALL);
	queue_sound(SOUND_STOP_VOICES);
	wrap_sound_test_number();
	sound_id = game->sound_test_number;
	if (sound_id == 0u)
	{
		queue_sound(SOUND_STOP_ALL);
		sound_id = SOUND_STOP_VOICES;
	}
	queue_sound(sound_id);
	draw_sound_test_number();
}

/* sound_test_number past SOUND_TEST_LAST goes back to 0. */
void wrap_sound_test_number(void)
{
	if (game->sound_test_number > SOUND_TEST_LAST)
		game->sound_test_number = 0u;
}

/* Unused: sound_test_number past SOUND_TEST_LAST (0 stepped down gives 0xFF) becomes SOUND_TEST_LAST, the
   downward twin of wrap_sound_test_number; test_sound only steps up. */
void wrap_sound_test_number_down(void)
{
	if (game->sound_test_number > SOUND_TEST_LAST)
		game->sound_test_number = SOUND_TEST_LAST;
}

/* Four rows of 32 colour bars, 8 pixels wide and 32 high. */
static void draw_crt_color_bars(void)
{
	const struct crt_test_color_bar_row *bar_row = crt_test_color_bars_data;
	uint32_t row = 0, bar = 0;

	for (row = 0; row < 4u; row++, bar_row++)
	{
		game->crt_test_x = bar_row->x;
		game->crt_test_y = bar_row->y;
		game->crt_test_color = bar_row->first_color;
		for (bar = 0; bar < 32u; bar++)
		{
			const uint32_t left = game->crt_test_x, top = game->crt_test_y;

			/* the original's bug: a bar keeps all but the low byte of the last bar's colour, which mixes both in it */
			fill_test_rect(left, top, left + 7u, top + 31u, (test_fill_color & ~0xFFu) | game->crt_test_color);
			game->crt_test_x += 8u;
			game->crt_test_color++;
		}
	}
}

/* The border (crt_test_border_lines) and a crosshatch of lines every 8 pixels, in colour 0x7E. The original's
   bugs: draw_line keeps its own count in lines_left when it clips a line, which no line is on the whole screen
   (the border's four have their own count here: past them there is no line to read), and the border's colour has the high byte of what was drawn before it. */
static void draw_crt_grid(void)
{
	const struct crt_test_line *line = crt_test_border_lines_data;
	uint32_t lines_left = 0, border_lines = 0;

	for (border_lines = 4u; border_lines != 0u; border_lines--, line++)
	{
		test_fill_color = (test_fill_color & ~0xFFu) | 0x7Eu;
		draw_line(line->end_x, line->end_y, line->start_x, line->start_y, &test_fill_color, &lines_left);
	}
	game->crt_test_x = 0u;
	game->crt_test_y = 0u;
	for (lines_left = 28u; lines_left != 0u; lines_left--)
	{
		test_fill_color = (test_fill_color & ~0xFFFFu) | 0x7Eu;
		draw_line(319u, game->crt_test_x, 0u, game->crt_test_x, &test_fill_color, &lines_left);
		game->crt_test_x += 8u;
	}
	for (lines_left = 40u; lines_left != 0u; lines_left--)
	{
		test_fill_color = (test_fill_color & ~0xFFFFu) | 0x7Eu;
		draw_line(game->crt_test_y, 223u, game->crt_test_y, 0u, &test_fill_color, &lines_left);
		game->crt_test_y += 8u;
	}
}

/* C.R.T. TEST: page 1/2 is four rows of colour bars on the bitmap layer; the pick switch shows 2/2, a
   border and a crosshatch; pressed again it fills the bitmap with colour 9 and leaves. */
void test_crt(void)
{
	if (game->test_screen_ready == CRT_TEST_START)
	{
		game->test_screen_ready = CRT_TEST_DRAW_BARS;
		video_text_clear();
		show_text(crt_test_1_text_data);
	}
	switch (game->test_screen_ready)
	{
	case CRT_TEST_DRAW_BARS:
		draw_crt_color_bars();
		game->test_screen_ready++;
		break;
	case CRT_TEST_SHOW_BARS:
		if ((game->inputs_pressed & INPUT_TEST_PICK) != 0u)
		{
			video_text_clear();
			game->test_screen_ready++;
		}
		break;
	case CRT_TEST_DRAW_LINES:
		video_mode_set(VIDEO_MODE_BITMAP_8BPP);
		video_pages_fill(0u, 112u, 0u);
		show_text(crt_test_2_text_data);
		draw_crt_grid();
		game->test_screen_ready++;
		break;
	case CRT_TEST_SHOW_LINES:
		if ((game->inputs_pressed & INPUT_TEST_PICK) != 0u)
		{
			fill_bitmap_background();
			leave_test_screen();
		}
		break;
	}
}

/* Prints whether the sound of the attract mode is on. */
static void show_advertise_sound_setting(void)
{
	show_text(game->setting_advertise_sound != 0u ? advertise_sound_on_text_data : advertise_sound_off_text_data);
}

/* Prints whether the start buttons are in use. */
static void show_start_button_setting(void)
{
	show_text(game->setting_no_start_buttons != 0u ? start_button_no_use_text_data : start_button_use_text_data);
}

/* Prints whether the moving seat is in use. */
static void show_moving_seat_setting(void)
{
	show_text(game->setting_moving_seat != 0u ? moving_seat_use_text_data : moving_seat_no_use_text_data);
}

/* The GAME ASSIGNMENTS screen's first frame: every setting's text, the cursor on EXIT. */
static void show_game_assignments(void)
{
	game->test_settings_changed = 0u;
	game->test_screen_ready++;
	video_text_clear();
	show_text(game_assignments_text_data);
	game->test_cursor_positions = game_assignments_cursor_positions_data;
	game->test_cursor = ASSIGN_EXIT;
	draw_difficulty_setting();
	draw_vitality_setting();
	game->setting_advertise_sound &= 1u;
	show_advertise_sound_setting();
	show_text((game->setting_monitor_flip & 2u) != 0u ? monitor_flip_reverse_text_data
	                                                  : monitor_flip_normal_text_data);
	show_text(data_link(cabinet_type_texts[game->setting_cabinet_type & 1u]));
	game->setting_no_start_buttons &= 1u;
	show_start_button_setting();
	if ((game->setting_cabinet_type & 1u) != 0u && game->setting_moving_seat != 0u)
	{
		game->setting_moving_seat = 0u;
		game->test_settings_changed = 1u;
	}
	show_moving_seat_setting();
	if (platform_saved_moving_seat() == 0u)
		show_text(moving_seat_erase_text_data);
}

/* MONITOR FLIP changed: the screen set up again the other way round. */
static void flip_the_monitor(void)
{
	game->test_settings_changed = 1u;
	game->setting_monitor_flip += 2u;
	game->setting_monitor_flip &= 2u;
	show_text(game->setting_monitor_flip != 0u ? monitor_flip_reverse_text_data
	                                           : monitor_flip_normal_text_data);
	fill_bitmap_background();
	set_screen_mode(0u);
	draw_difficulty_setting();
	draw_vitality_setting();
}

/* CABINET TYPE changed: a 3-player cabinet has no moving seat. */
static void change_cabinet_type(void)
{
	game->test_settings_changed = 1u;
	game->setting_cabinet_type++;
	game->setting_cabinet_type &= 1u;
	show_text(data_link(cabinet_type_texts[game->setting_cabinet_type]));
	if (platform_saved_moving_seat() != 0u && game->setting_cabinet_type != 0u)
	{
		game->test_settings_changed = 1u;
		game->setting_moving_seat = 0u;
		show_moving_seat_setting();
	}
}

/* Test on the GAME ASSIGNMENTS screen: changes the setting under the cursor; EXIT saves the EEPROM when a
   setting changed and leaves. */
static void change_game_assignment(void)
{
	switch (game->test_cursor)
	{
	case ASSIGN_DIFFICULTY:
		game->test_settings_changed = 1u;
		game->setting_difficulty++;
		draw_difficulty_setting();
		break;
	case ASSIGN_VITALITY:
		game->test_settings_changed = 1u;
		game->setting_initial_vitality++;
		draw_vitality_setting();
		break;
	case ASSIGN_ADVERTISE_SOUND:
		game->test_settings_changed = 1u;
		game->setting_advertise_sound++;
		game->setting_advertise_sound &= 1u;
		show_advertise_sound_setting();
		break;
	case ASSIGN_MONITOR_FLIP:
		flip_the_monitor();
		break;
	case ASSIGN_CABINET_TYPE:
		change_cabinet_type();
		break;
	case ASSIGN_START_BUTTONS:
		game->test_settings_changed = 1u;
		game->setting_no_start_buttons++;
		game->setting_no_start_buttons &= 1u;
		show_start_button_setting();
		break;
	case ASSIGN_MOVING_SEAT:
		if (game->setting_cabinet_type == 0u)
		{
			game->test_settings_changed = 1u;
			game->setting_moving_seat++;
			game->setting_moving_seat &= 1u;
			show_moving_seat_setting();
		}
		break;
	case ASSIGN_EXIT:
		game->setting_cabinet_config = game->setting_cabinet_type | (game->setting_coin_chute_type << 1);
		if (game->test_settings_changed != 0u)
			eeprom_save();
		fill_bitmap_background();
		leave_test_screen();
		break;
	case ASSIGN_SMALL_LARGE:
		game->test_settings_changed = 1u;
		game->setting_small_large++;
		game->setting_small_large &= 1u;
		show_text(data_link(small_large_texts[game->setting_small_large]));
		break;
	}
}

/* GAME ASSIGNMENTS: service moves the cursor (past MOVING SEAT without the moving seat), test changes
   difficulty, vitality, advertise sound, monitor flip, cabinet type (type 1 turns the moving seat off),
   start buttons or moving seat, or leaves. Item SMALL/LARGE is past the cursor list. */
void test_game_assignments(void)
{
	if (game->test_screen_ready == 0u)
		show_game_assignments();
	erase_test_cursor(game_assignments_cursor_positions_data);
	if ((game->inputs_pressed & INPUT_TEST_MOVE) != 0u)
	{
		game->test_cursor++;
		if (game->test_cursor == ASSIGN_MOVING_SEAT && platform_saved_moving_seat() == 0u)
			game->test_cursor++;
		set_test_cursor();
	}
	blink_test_cursor();
	if ((game->inputs_pressed & INPUT_TEST_PICK) != 0u)
		change_game_assignment();
}

/* Draws setting_initial_vitality (0-3, back to 0 when out of range) as its vitality_setting_numbers
   value at text cell 25,9 and as a bar on the bitmap layer: colour 0x17 from x 120 to 248, then colour
   0x49 over (n + 1) * 32 pixels, rows 88-96; flipped on a flipped screen. */
void draw_vitality_setting(void)
{
	if (game->setting_initial_vitality > 3u)
		game->setting_initial_vitality = 0u;
	draw_test_hex_4(vitality_setting_numbers[game->setting_initial_vitality], video_text_cell(25, 9));
	fill_test_rect(120u, 88u, 248u, 96u, 0x17u);
	fill_test_rect(120u, 88u, 120u + (game->setting_initial_vitality + 1u) * 32u, 96u, 0x49u);
}

/* Draws setting_difficulty (0-3, back to 0 when out of range) as its number + 1 at text cell 27,5 and as
   a bar on the bitmap layer: colour 0x17 from x 120 to 248, then colour 0x49 over (n + 1) * 32 pixels,
   rows 56-64; flipped on a flipped screen. */
void draw_difficulty_setting(void)
{
	if (game->setting_difficulty > 3u)
		game->setting_difficulty = 0u;
	draw_test_hex_2(game->setting_difficulty + 1u, video_text_cell(27, 5));
	fill_test_rect(120u, 56u, 248u, 64u, 0x17u);
	fill_test_rect(120u, 56u, 120u + (game->setting_difficulty + 1u) * 32u, 64u, 0x49u);
}

/* COIN ASSIGNMENTS: service moves the cursor, test acts on the item: chute type (COMMON/INDIVIDUAL;
   setting 1 again unless manual), credits to start (1 or 2), the next coin/credit setting
   (apply_coin_setting), MANUAL SETTING (test_coin_assignments_manual_page while coin_manual_page is set)
   or EXIT, saving the EEPROM if test_settings_changed. */
void test_coin_assignments(void)
{
	uint8_t mode = 0, value = 0;
	uint16_t attribute = 0;
	uint32_t credits_to_start = 0;
	const uint8_t *text = NULL;
	video_text_place text_position = {0};

	if (game->test_screen_ready == 0u)
	{
		game->test_screen_ready++;
		game->test_settings_changed = 0u;
		game->test_cursor = 4u;
		test_coin_assignments_draw_main_page();
		return;
	}
	if (game->coin_manual_page != 0u)
	{
		test_coin_assignments_manual_page();
		return;
	}
	erase_test_cursor(coin_assignments_cursor_positions_data);
	if ((0x1001u & game->inputs_pressed) != 0u)
	{
		game->test_cursor++;
		set_test_cursor();
	}
	blink_test_cursor();
	if ((0x2002u & game->inputs_pressed) == 0u)
		return;
	switch (game->test_cursor)
	{
	case 0:
	case 5:
		game->test_settings_changed = 1u;
		game->setting_coin_chute_type++;
		game->setting_coin_chute_type &= 1u;
		text = coin_chute_type_individual_text_data;
		if (game->setting_coin_chute_type == 0u)
			text = coin_chute_type_common_text_data;
		text = draw_text_list(text);
		if (game->setting_coin_number < 0)
		{
			text = coin_setting_erase_text_data;
			text = draw_text_list(text);
			text = coin_chute_2_label_erase_text_data;
			text = draw_text_list(text);
			text = coin_setting_number_manual_text_data;
			text = draw_text_list(text);
			if (game->setting_coin_chute_type == 0u)
			{
				text = coin_setting_text_manual_data;
				text = draw_text_list(text);
				text = coin_chute_labels_text_data;
				text = draw_text_list(text);
			}
			else
			{
				text = coin_setting_text_manual_individual_data;
				text = draw_text_list(text);
			}
			return;
		}
		text = coin_setting_erase_text_data;
		text = draw_text_list(text);
		text = coin_chute_2_label_erase_text_data;
		text = draw_text_list(text);
		value = 1u;
		text_position = video_text_cell(31, 9);
		attribute = 0x1200u;
		draw_hex_2(value, attribute, text_position);
		if (game->setting_coin_chute_type == 0u)
		{
			text = coin_chute_labels_text_data;
			text = draw_text_list(text);
			text = coin_setting_text_1_data;
			text = draw_text_list(text);
			game->setting_coin_number = 0;
		}
		else
		{
			text = coin_setting_text_1_individual_data;
			text = draw_text_list(text);
			game->setting_coin_number_individual = 0;
		}
		apply_coin_setting();
		return;
	case 1:
		game->test_settings_changed = 1u;
		game->setting_credits_to_start++;
		if (game->setting_credits_to_start == 3u)
			game->setting_credits_to_start = 1u;
		credits_to_start = game->setting_credits_to_start;
		text = data_link(credits_to_start_texts[credits_to_start >> 1]);
		text = draw_text_list(text);
		return;
	case 2:
		game->setting_coin_number++;
		game->setting_coin_number_individual++;
		apply_coin_setting();
		return;
	case 3:
		game->test_settings_changed = 1u;
		game->coin_manual_page++;
		game->test_screen_ready = 0u;
		mode = 1u;
		set_screen_mode(mode);
		video_mode_set(VIDEO_MODE_WIDE);
		test_coin_assignments_manual_page();
		return;
	case 4:
		game->setting_cabinet_config = game->setting_cabinet_type | (game->setting_coin_chute_type << 1);
		if (game->test_settings_changed != 0u)
			eeprom_save();
		if (game->test_continue_mode != 0u)
		{
			game->test_screen++;
			game->test_screen_ready = 0u;
			return;
		}
		game->test_cursor = game->test_menu_item;
		game->test_screen = 0u;
		game->test_screen_ready = 1u;
		draw_test_menu();
		return;
	}
	unreachable();
}

/* Draws the COIN ASSIGNMENTS main page (coin_manual_page 0): clamps setting_coins_per_credit,
   setting_bonus_adder and the chute multipliers to 1-9 (an adder of 1 then becomes 0), then prints the
   chute type, the coin/credit setting and its number (MANUAL SETTING when setting_coin_number is
   negative) and the credits to start. */
void test_coin_assignments_draw_main_page(void)
{
	uint16_t attribute = 0;
	uint32_t credits_to_start = 0, setting_number = 0;
	const uint8_t *text = NULL;
	video_text_place print_position = {0};

	{
		video_text_clear();
	}
	game->coin_manual_page = 0u;
	game->test_cursor_positions = coin_assignments_cursor_positions_data;
	if (game->setting_coin_number < 0)
		game->setting_coin_number_individual = 0;
	clamp_coin_setting(&game->setting_coins_per_credit);
	clamp_coin_setting(&game->setting_bonus_adder);
	if (game->setting_bonus_adder == 1u)
		game->setting_bonus_adder = 0u;
	clamp_coin_setting(&game->setting_chute_1_multiplier);
	clamp_coin_setting(&game->setting_chute_2_multiplier);
	if (game->setting_coin_chute_type == 0u)
	{
		text = coin_chute_type_common_text_data;
		text = draw_text_list(text);
		text = coin_assignments_common_text_data;
		text = draw_text_list(text);
		if (game->setting_coin_number >= 0)
		{
			text = data_link(coin_setting_texts[(uint8_t)game->setting_coin_number]);
			text = draw_text_list(text);
			setting_number = (uint8_t)game->setting_coin_number;
			setting_number = (uint8_t)(setting_number + 1u);
			setting_number = to_bcd(setting_number);
			print_position = video_text_cell(31, 9);
			attribute = 0x1200u;
			draw_hex_2(setting_number, attribute, print_position);
		}
	}
	else
	{
		text = coin_chute_type_individual_text_data;
		text = draw_text_list(text);
		text = data_link(coin_setting_texts_individual[(uint8_t)game->setting_coin_number_individual]);
		text = draw_text_list(text);
		text = coin_assignments_text_data;
		text = draw_text_list(text);
		setting_number = individual_coin_setting_numbers[(uint8_t)game->setting_coin_number_individual];
		setting_number = to_bcd(setting_number);
		print_position = video_text_cell(31, 9);
		attribute = 0x1200u;
		draw_hex_2(setting_number, attribute, print_position);
	}
	credits_to_start = game->setting_credits_to_start;
	text = data_link(credits_to_start_texts[credits_to_start >> 1]);
	text = draw_text_list(text);
	if (game->setting_coin_number >= 0)
		return;
	game->setting_coin_number_individual = -1;
	text = coin_setting_erase_text_data;
	text = draw_text_list(text);
	text = coin_setting_number_manual_text_data;
	text = draw_text_list(text);
	text = coin_setting_text_manual_data;
	if (game->setting_coin_chute_type != 0u)
		text = coin_setting_text_manual_individual_data;
	text = draw_text_list(text);
}

/* Unused: a second return right after the end of test_coin_assignments' credits-to-start item; nothing
   jumps to it. */
void test_coin_assignments_spare_return(void)
{

}

/* Applies the chosen coin/credit setting: setting_coin_number wraps past 0x19 and
   setting_coin_number_individual past 0xE to 0; prints its text and number (common or individual chutes)
   and copies its 4 bytes of coin_setting_values into setting_coins_per_credit, setting_bonus_adder and
   the two chute multipliers. test_settings_changed = 1. */
void apply_coin_setting(void)
{
	uint32_t coin_setting = 0, setting_number = 0;
	const uint8_t *text = NULL;
	const struct coin_setting_value *values_record = NULL;

	game->test_settings_changed = 1u;
	text = coin_setting_number_erase_text_data;
	text = draw_text_list(text);
	text = coin_setting_erase_text_data;
	text = draw_text_list(text);
	if (game->setting_coin_number > 0x19)
		game->setting_coin_number = 0;
	if (game->setting_coin_number_individual > 0xE)
		game->setting_coin_number_individual = 0;
	if (game->setting_coin_chute_type != 0u)
	{
		text = data_link(coin_setting_texts_individual[(uint8_t)game->setting_coin_number_individual]);
		text = draw_text_list(text);
		setting_number = individual_coin_setting_numbers[(uint8_t)game->setting_coin_number_individual];
		draw_coin_setting_number(setting_number);
		coin_setting = individual_coin_setting_numbers[(uint8_t)game->setting_coin_number_individual];
	}
	else
	{
		text = data_link(coin_setting_texts[(uint8_t)game->setting_coin_number]);
		text = draw_text_list(text);
		coin_setting = (uint8_t)game->setting_coin_number;
		coin_setting = (uint8_t)(coin_setting + 1u);
		draw_coin_setting_number(coin_setting);
		coin_setting = (uint8_t)game->setting_coin_number;
		coin_setting = (uint8_t)(coin_setting + 1u);
	}
	values_record = &coin_setting_values[(uint8_t)(coin_setting - 1u)];
	game->setting_coins_per_credit = values_record->coins_per_credit;
	game->setting_bonus_adder = values_record->bonus_coins;
	game->setting_chute_1_multiplier = values_record->chute_1_coin_value;
	game->setting_chute_2_multiplier = values_record->chute_2_coin_value;
}

/* Prints setting_number in decimal (to_bcd, draw_hex_2) at text cell 31,9 with attribute 0x1200. */
void draw_coin_setting_number(uint32_t setting_number)
{
	uint16_t attribute = 0;
	video_text_place text_position = {0};

	setting_number = to_bcd(setting_number);
	text_position = video_text_cell(31, 9);
	attribute = 0x1200u;
	draw_hex_2(setting_number, attribute, text_position);
}

/* The MANUAL SETTING page, printed on its first frame: coins per credit (1-9), bonus adder (0 or 2-9)
   and the chute multipliers (1-9, chute 2 only with common chutes), each changed by test
   (setting_coin_number -1: manual) with the credit table redrawn; EXIT goes back to the main page. */
void test_coin_assignments_manual_page(void)
{
	uint8_t mode = 0, value = 0;
	uint16_t attribute = 0;
	const uint8_t *text = NULL;
	video_text_place text_position = {0};

	if (game->test_screen_ready == 0u)
	{
		game->test_screen_ready++;
		video_text_clear();
		game->test_cursor_positions = coin_manual_cursor_positions_data;
		game->test_cursor = 4u;
		text = coin_manual_page_common_text_data;
		if (game->setting_coin_chute_type != 0u)
			text = coin_manual_page_text_data;
		text = draw_text_list(text);
		text = data_link(coins_per_credit_texts[game->setting_coins_per_credit]);
		text = draw_text_list(text);
		text = data_link(bonus_adder_texts[game->setting_bonus_adder]);
		text = draw_text_list(text);
		value = game->setting_chute_1_multiplier;
		text_position = video_text_cell(30, 12);
		attribute = 0x1200u;
		draw_hex_2(value, attribute, text_position);
		text = chute_1_coin_text_data;
		if (game->setting_chute_1_multiplier != 1u)
			text = chute_1_coins_text_data;
		text = draw_text_list(text);
		draw_coin_credit_table();
		if (game->setting_coin_chute_type != 0u)
			return;
		value = game->setting_chute_2_multiplier;
		text_position = video_text_cell(30, 18);
		attribute = 0x1200u;
		draw_hex_2(value, attribute, text_position);
		text = chute_2_coin_text_data;
		if (game->setting_chute_2_multiplier != 1u)
			text = chute_2_coins_text_data;
		text = draw_text_list(text);
		return;
	}
	erase_test_cursor(coin_manual_cursor_positions_data);
	if ((0x1001u & game->inputs_pressed) != 0u)
	{
		game->test_cursor++;
		if (game->setting_coin_chute_type != 0u && game->test_cursor == 3u)
			game->test_cursor++;
		set_test_cursor();
	}
	blink_test_cursor();
	if ((0x2002u & game->inputs_pressed) == 0u)
		return;
	switch (game->test_cursor)
	{
	case 0:
	case 5:
		game->setting_coin_number = -1;
		game->setting_coins_per_credit++;
		if ((int8_t)game->setting_coins_per_credit > 9)
			game->setting_coins_per_credit = 1u;
		text = data_link(coins_per_credit_texts[game->setting_coins_per_credit]);
		text = draw_text_list(text);
		text = coin_credit_rows_erase_text_data;
		text = draw_text_list(text);
		draw_coin_credit_table();
		return;
	case 1:
		game->setting_coin_number = -1;
		game->setting_bonus_adder++;
		if ((int8_t)game->setting_bonus_adder > 9)
			game->setting_bonus_adder = 0u;
		if (game->setting_bonus_adder == 1u)
			game->setting_bonus_adder = 2u;
		text = data_link(bonus_adder_texts[game->setting_bonus_adder]);
		text = draw_text_list(text);
		text = coin_credit_rows_erase_text_data;
		text = draw_text_list(text);
		draw_coin_credit_table();
		return;
	case 2:
		game->setting_coin_number = -1;
		game->setting_chute_1_multiplier++;
		if ((int8_t)game->setting_chute_1_multiplier > 9)
			game->setting_chute_1_multiplier = 1u;
		value = game->setting_chute_1_multiplier;
		text_position = video_text_cell(30, 12);
		attribute = 0x1200u;
		draw_hex_2(value, attribute, text_position);
		text = chute_1_coin_text_data;
		if (game->setting_chute_1_multiplier != 1u)
			text = chute_1_coins_text_data;
		text = draw_text_list(text);
		text = coin_credit_rows_erase_text_data;
		text = draw_text_list(text);
		draw_coin_credit_table();
		return;
	case 3:
		game->setting_coin_number = -1;
		game->setting_chute_2_multiplier++;
		if ((int8_t)game->setting_chute_2_multiplier > 9)
			game->setting_chute_2_multiplier = 1u;
		value = game->setting_chute_2_multiplier;
		text_position = video_text_cell(30, 18);
		attribute = 0x1200u;
		draw_hex_2(value, attribute, text_position);
		text = chute_2_coin_text_data;
		if (game->setting_chute_2_multiplier != 1u)
			text = chute_2_coins_text_data;
		text = draw_text_list(text);
		text = coin_credit_rows_erase_text_data;
		text = draw_text_list(text);
		draw_coin_credit_table();
		return;
	case 4:
		game->test_cursor = 3u;
		mode = 0u;
		set_screen_mode(mode);
		test_coin_assignments_draw_main_page();
		return;
	}
	unreachable();
}

/* Unused: a second return right after the end of the manual page's coins-per-credit item
   (test_coin_assignments_manual_page); nothing jumps to it. */
void test_coin_assignments_spare_return_2(void)
{

}

/* Keeps the setting byte at setting within 1-9. */
void clamp_coin_setting(uint8_t *setting)
{
	if ((int8_t)*setting <= 0)
		*setting = 1u;
	if ((int8_t)*setting > 9)
		*setting = 9u;
}

/* The manual page's "1 COIN COUNTS AS" table: draw_coin_credit_cell for 9 down to 1 coins in chute 1
   and, with common chutes (setting_coin_chute_type 0), in chute 2. */
void draw_coin_credit_table(void)
{
	uint16_t multiplier = 0;
	const struct text_cell_position *cell_position = NULL;
	uint32_t coins = 0;

	coins = 9u;
	cell_position = chute_1_credit_cell_positions_data;
	for (; coins != 0; coins--)
	{
		multiplier = game->setting_chute_1_multiplier;
		cell_position = draw_coin_credit_cell(multiplier, coins, cell_position);
	}
	if (game->setting_coin_chute_type != 0u)
		return;
	coins = 9u;
	cell_position = chute_2_credit_cell_positions_data;
	for (; coins != 0; coins--)
	{
		multiplier = game->setting_chute_2_multiplier;
		cell_position = draw_coin_credit_cell(multiplier, coins, cell_position);
	}
}

/* Prints the credits for coins (the count) in a chute with multiplier, by setting_coins_per_credit and
   setting_bonus_adder: the whole credits, 9 at most, and any part as a fraction over
   setting_coins_per_credit (draw_fraction), at the cell cell_position names; hands back the next cell. */
const struct text_cell_position *draw_coin_credit_cell(uint16_t multiplier, uint16_t coins, const struct text_cell_position *cell_position)
{
	uint8_t attribute = 0;
	uint16_t value_attribute = 0;
	uint32_t adder_setting = 0, coin_count = 0, coins_per_credit = 0, fraction_coins = 0, value = 0;
	int32_t whole_credits = 0;
	video_text_place text_position = {0};

	coin_count = coins;
	coins_per_credit = game->setting_coins_per_credit;
	adder_setting = game->setting_bonus_adder;
	if (adder_setting == 0u)
		coin_count = divide_s32((coin_count * multiplier) << 16, coins_per_credit);
	else
	{
		multiplier *= coin_count;
		coin_count = divide_s32((multiplier + multiplier * adder_setting) << 16, coins_per_credit * adder_setting);
		coins_per_credit = game->setting_coins_per_credit;
	}
	whole_credits = coin_count >> 16;
	coin_count &= 0xFFFFu;
	fraction_coins = divide_s32(0x10000u, coins_per_credit) & 0xFFFFu;
	if (fraction_coins == 0u || coin_count == 0u)
		fraction_coins = 0u;
	else
		fraction_coins = divide_s32(coin_count, fraction_coins);
	if (whole_credits >= 9)
	{
		whole_credits = 9u;
		fraction_coins = 0u;
	}
	text_position = video_text_cell((uint8_t)cell_position->column, cell_position->row);
	attribute = 2u;
	cell_position++;
	if (fraction_coins != 0u)
	{
		draw_fraction(attribute, &fraction_coins, &coins_per_credit, &text_position);
		video_text_move(&text_position, (uint32_t)-2);
	}
	value = whole_credits;
	video_text_left(&text_position);
	value = to_bcd(value);
	value_attribute = 0x200u;
	draw_hex_2(value, value_attribute, text_position);
	return cell_position;
}

/* draw_hex_4 of value at text_position in text colour 1. */
void draw_test_hex_4(uint16_t value, video_text_place text_position)
{
	draw_hex_4(value, VIDEO_TEXT_COLOUR(1u), text_position);
}

/* draw_hex_2 of value at text_position in text colour 1. */
void draw_test_hex_2(uint8_t value, video_text_place text_position)
{
	draw_hex_2(value, VIDEO_TEXT_COLOUR(1u), text_position);
}

/* BOOKKEEPING, printed once from the bookkeeping: the coins per chute (chute 3 only for
   individual chutes on a 3-player cabinet) and their total, coin, service and total credits, games, then
   the total, play, average, longest and shortest times (split_frame_count). Test leaves. */
void test_bookkeeping(void)
{
	uint32_t average_hours = 0, average_minutes = 0, average_seconds = 0, chute_3_coins = 0, days = 0, frames = 0, frames_high = 0, hours = 0, ignored = 0, minutes = 0, seconds = 0, shortest_game_frames = 0, shortest_hours = 0, shortest_minutes = 0, shortest_seconds = 0, time_high = 0, total_coins = 0, value = 0;
	const uint8_t *text = NULL;
	video_text_place text_position = {0};
	struct saved_bookkeeping saved;

	if (game->test_screen_ready == 0u)
	{
		game->test_screen_ready++;
		video_text_clear();
		text = bookkeeping_text_data;
		text = draw_text_list(text);
		game->test_cursor_positions = bookkeeping_cursor_positions_data;
		game->test_cursor = 0u;
		platform_bookkeeping_load(SAVED_BLOCK, &saved);
		if (game->setting_coin_chute_type == 0u)
			text = bookkeeping_chute_3_erase_text_data;
		if (game->setting_cabinet_type == 0u)
			text = bookkeeping_chute_3_erase_text_data;
		text = draw_text_list(text);
		value = saved.coin_chutes[0];
		value = to_bcd(value);
		text_position = video_text_cell(26, 3);
		draw_test_hex_4(value, text_position);
		value = saved.coin_chutes[1];
		value = to_bcd(value);
		text_position = video_text_cell(26, 4);
		draw_test_hex_4(value, text_position);
		if (game->setting_coin_chute_type != 0u && game->setting_cabinet_type != 0u)
		{
			value = saved.coin_chutes[2];
			value = to_bcd(value);
			text_position = video_text_cell(26, 5);
			draw_test_hex_4(value, text_position);
		}
		chute_3_coins = saved.coin_chutes[2];
		total_coins = saved.coin_chutes[0] + saved.coin_chutes[1];
		if (game->setting_coin_chute_type != 0u && game->setting_cabinet_type != 0u)
			total_coins += chute_3_coins;
		total_coins = to_bcd(total_coins);
		text_position = video_text_cell(26, 7);
		draw_test_hex_4(total_coins, text_position);
		value = saved.coin_credits;
		value = to_bcd(value);
		text_position = video_text_cell(26, 9);
		draw_test_hex_4(value, text_position);
		value = saved.service_credits;
		value = to_bcd(value);
		text_position = video_text_cell(26, 10);
		draw_test_hex_4(value, text_position);
		value = saved.coin_credits + saved.service_credits;
		value = to_bcd(value);
		text_position = video_text_cell(26, 11);
		draw_test_hex_4(value, text_position);
		value = saved.games;
		value = to_bcd(value);
		text_position = video_text_cell(26, 13);
		draw_test_hex_4(value, text_position);
		frames = saved.power_on_time;
		frames_high = saved.power_on_time_high;
		split_frame_count(frames, frames_high, &seconds, &minutes, &hours, &days);
		value = days;
		value = to_bcd(value);
		text_position = video_text_cell(21, 15);
		draw_test_hex_4(value, text_position);
		value = hours;
		value = to_bcd(value);
		text_position = video_text_cell(26, 15);
		draw_test_hex_2(value, text_position);
		value = minutes;
		value = to_bcd(value);
		text_position = video_text_cell(29, 15);
		draw_test_hex_2(value, text_position);
		value = seconds;
		value = to_bcd(value);
		text_position = video_text_cell(32, 15);
		draw_test_hex_2(value, text_position);
		frames = saved.play_time;
		frames_high = saved.play_time_high;
		split_frame_count(frames, frames_high, &seconds, &minutes, &hours, &days);
		value = days;
		value = to_bcd(value);
		text_position = video_text_cell(21, 16);
		draw_test_hex_4(value, text_position);
		value = hours;
		value = to_bcd(value);
		text_position = video_text_cell(26, 16);
		draw_test_hex_2(value, text_position);
		value = minutes;
		value = to_bcd(value);
		text_position = video_text_cell(29, 16);
		draw_test_hex_2(value, text_position);
		value = seconds;
		value = to_bcd(value);
		text_position = video_text_cell(32, 16);
		draw_test_hex_2(value, text_position);
		average_seconds = 0u;
		average_minutes = 0u;
		average_hours = 0u;
		if (saved.games != 0u)
		{
			frames = saved.player_time;
			time_high = saved.player_time_high;
			frames = (uint32_t)((int64_t)((uint64_t)time_high << 32 | frames) / saved.games);
			frames_high = 0u;
			split_frame_count(frames, frames_high, &average_seconds, &average_minutes, &average_hours, &ignored);
		}
		value = average_hours;
		value = to_bcd(value);
		text_position = video_text_cell(26, 17);
		draw_test_hex_2(value, text_position);
		value = average_minutes;
		value = to_bcd(value);
		text_position = video_text_cell(29, 17);
		draw_test_hex_2(value, text_position);
		value = average_seconds;
		value = to_bcd(value);
		text_position = video_text_cell(32, 17);
		draw_test_hex_2(value, text_position);
		frames = saved.longest_game;
		frames_high = 0u;
		split_frame_count(frames, frames_high, &seconds, &minutes, &hours, &ignored);
		value = hours;
		value = to_bcd(value);
		text_position = video_text_cell(26, 18);
		draw_test_hex_2(value, text_position);
		value = minutes;
		value = to_bcd(value);
		text_position = video_text_cell(29, 18);
		draw_test_hex_2(value, text_position);
		value = seconds;
		value = to_bcd(value);
		text_position = video_text_cell(32, 18);
		draw_test_hex_2(value, text_position);
		shortest_seconds = 0u;
		shortest_minutes = 0u;
		shortest_hours = 0u;
		frames_high = 0u;
		shortest_game_frames = saved.shortest_game;
		if (((int8_t)0xFFu & shortest_game_frames) + 1u != 0u)
			split_frame_count(shortest_game_frames, frames_high, &shortest_seconds, &shortest_minutes, &shortest_hours, &ignored);
		value = shortest_hours;
		value = to_bcd(value);
		text_position = video_text_cell(26, 19);
		draw_test_hex_2(value, text_position);
		value = shortest_minutes;
		value = to_bcd(value);
		text_position = video_text_cell(29, 19);
		draw_test_hex_2(value, text_position);
		value = shortest_seconds;
		value = to_bcd(value);
		text_position = video_text_cell(32, 19);
		draw_test_hex_2(value, text_position);
	}
	if ((0x2002u & game->inputs_pressed) == 0u)
		return;
	if (game->test_continue_mode != 0u)
	{
		game->test_screen++;
		game->test_screen_ready = 0u;
		return;
	}
	game->test_cursor = game->test_menu_item;
	game->test_screen = 0u;
	game->test_screen_ready = 1u;
	draw_test_menu();
}

/* BACKUP DATA CLEAR is done: back to the menu; in continue mode on to OUTPUT TEST with a moving seat,
   else to the menu on EXIT. */
static void leave_backup_clear(void)
{
	if (game->test_continue_mode == 0u)
		return_to_test_menu();
	else if (platform_saved_moving_seat() != 0u)
		next_test_screen();
	else
		return_to_menu_at_exit();
}

/* BACKUP DATA CLEAR: the move switch goes between YES and NO; the pick switch on YES prints COMPLETED,
   clears the bookkeeping and the ranking and leaves 120 frames later, on NO at once. */
void test_backup_clear(void)
{
	if (game->test_screen_ready == 0u)
	{
		game->test_screen_ready++;
		video_text_clear();
		show_text(backup_clear_text_data);
		game->test_cursor_positions = backup_clear_cursor_positions_data;
		game->test_cursor = BACKUP_CLEAR_NO;
		game->backup_clear_timer = 0u;
	}
	if (game->backup_clear_timer != 0u)
	{
		game->backup_clear_timer++;
		if (game->backup_clear_timer >= 120u)
			leave_backup_clear();
		return;
	}
	erase_test_cursor(backup_clear_cursor_positions_data);
	if ((game->inputs_pressed & INPUT_TEST_MOVE) != 0u)
	{
		game->test_cursor++;
		set_test_cursor();
	}
	blink_test_cursor();
	if ((game->inputs_pressed & INPUT_TEST_PICK) == 0u)
		return;
	switch (game->test_cursor)
	{
	case BACKUP_CLEAR_YES:
	case BACKUP_CLEAR_YES_AGAIN:
		show_text(backup_clear_completed_text_data);
		reset_bookkeeping();
		reset_ranking();
		show_text(backup_clear_done_text_data);
		game->backup_clear_timer++;
		return;
	case BACKUP_CLEAR_NO:
		leave_backup_clear();
		return;
	}
	unreachable();
}

/* OUTPUT TEST: prints whether the moving seat is in use; every frame outputs 4 and 8 are turned off and,
   with the moving seat, held 1P and 2P jump turn them on, with ON/OFF texts. The pick switch goes
   back to the menu (in continue mode on EXIT, with CONTINUE MODE printed). */
void test_outputs(void)
{
	const void *text = NULL;

	if (game->test_screen_ready == 0u)
	{
		game->test_screen_ready++;
		video_text_clear();
		show_text(output_test_text_data);
		show_text(game->setting_moving_seat != 0u ? output_test_seat_text_data : output_test_no_use_text_data);
		return;
	}
	platform_outputs_set(platform_outputs() & ~0xCu);
	if ((game->inputs_pressed & INPUT_TEST_PICK) != 0u)
	{
		if (game->test_continue_mode == 0u)
		{
			return_to_test_menu();
			return;
		}
		return_to_menu_at_exit();
		show_text(continue_mode_text_data);
		return;
	}
	if (game->setting_moving_seat == 0u)
		return;
	text = output_test_1p_off_text_data;
	if ((game->input_ports_active & INPUT_1P_JUMP) != 0u)
	{
		platform_outputs_set(platform_outputs() | 4u);
		text = output_test_1p_on_text_data;
	}
	show_text(text);
	text = output_test_2p_off_text_data;
	if ((game->input_ports_active & INPUT_2P_JUMP) != 0u)
	{
		platform_outputs_set(platform_outputs() | 8u);
		text = output_test_2p_on_text_data;
	}
	show_text(text);
}

/* Takes back the three players' credits and bonus coins and leaves the test mode. */
static void end_test_mode(void)
{
	game->credit_blocks[0].bonus_coins = 0u;
	game->credit_blocks[0].credits = 0u;
	game->credit_blocks[1].bonus_coins = 0u;
	game->credit_blocks[1].credits = 0u;
	game->credit_blocks[2].bonus_coins = 0u;
	game->credit_blocks[2].credits = 0u;
	game->test_mode = 0u;
}

/* EXIT: clears the three players' credits and bonus coins and test_mode, leaving the test mode; when
   the EEPROM has been written 10000 times or more it first shows the EEPROM caution and waits for the pick
   switch. */
void exit_test_mode(void)
{
	if (game->test_screen_ready == 0u)
	{
		if ((int16_t)game->eeprom_write_count < 10000)
		{
			end_test_mode();
			return;
		}
		video_text_clear();
		show_text(eeprom_caution_text_data);
		game->test_screen_ready++;
	}
	if ((game->inputs_pressed & INPUT_TEST_PICK) != 0u)
		end_test_mode();
}

/* Draws the blinking '>' at test_cursor_column/test_cursor_row. */
void blink_test_cursor(void)
{
	draw_blinking_test_cursor(test_cursor_arrow_data);
}

/* Writes cursor_char's character at test_cursor_column/test_cursor_row, or a blank while
   test_cursor_blink, counted down at each call, is below 1; the count goes back to 30 at -15. */
void draw_blinking_test_cursor(const uint8_t *cursor_char)
{
	if (game->test_cursor_blink-- < 1)
		cursor_char = test_cursor_space_data;
	if (game->test_cursor_blink <= -15)
		game->test_cursor_blink = 30;
	video_text_word(video_text_cell(game->test_cursor_column, game->test_cursor_row), VIDEO_TEXT_COLOUR(1u) | cursor_char[0]);
}

/* Writes a blank at test_cursor's place in cursor_positions (test_cursor_column/test_cursor_row loaded
   from it), through draw_blinking_test_cursor, which also counts test_cursor_blink down. */
void erase_test_cursor(const struct text_cell_position *cursor_positions)
{
	const struct text_cell_position *entry = &cursor_positions[game->test_cursor];

	game->test_cursor_column = entry->column;
	game->test_cursor_row = entry->row;
	draw_blinking_test_cursor(test_cursor_space_data);
}

/* place_test_cursor in the current screen's list (test_cursor_positions). */
void set_test_cursor(void)
{
	place_test_cursor(game->test_cursor_positions);
}

/* Reads the moving seat DIP switch; when it differs from the saved one it is saved, with
   setting_moving_seat (an on switch also sets setting_cabinet_type 0, and setting_cabinet_config with
   it), and the EEPROM is written. */
void check_moving_seat_dip(void)
{
	/* the DIP switch reads low when it is on */
	const uint8_t seat_dip_on = (platform_buttons(PLATFORM_PORT_F) & 1u) ^ 1u;

	if ((platform_saved_moving_seat() & 1u) == seat_dip_on)
		return;
	game->setting_moving_seat = seat_dip_on;
	platform_saved_moving_seat_set(seat_dip_on);
	if (seat_dip_on != 0u)
	{
		game->setting_cabinet_type = 0u;
		game->setting_cabinet_config = game->setting_coin_chute_type << 1;
	}
	eeprom_save();
}
