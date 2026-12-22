/**
 *    Name:        stage/game_modes.c
 *    Description: the game modes (run_game_mode) and what a stage frame runs: starting a stage, layer blending, the stage clear check, the player summary, stage slots and events, restart points, the player objects, the GAME OVER banner and the demo prompt
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* One frame of the game: runs the mode game_mode names (0x21, past the table, runs game_mode_start_game
   too). A mode that changes game_mode runs the new one in the same frame (run_game_mode again). */
void run_game_mode(uint16_t pressed, uint32_t position, uint32_t speed, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	uint32_t ignored = 0, ignored_2 = 0;

	switch (game->game_mode)
	{
	case 0:
	case 33:
		game_mode_start_game(p_count, p_list_cursor);
		return;
	case 1:
		game_mode_intro(position, speed, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 2:
		start_stage(next_scroll_position, &ignored, &ignored_2, p_speed_value, p_count, p_cycle, p_list_cursor, &object);
		return;
	case 3:
	case 5:
	case 6:
		game_mode_play_stage(pressed, position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 4:
		*p_speed_value = game_mode_stage_end_fade(*p_speed_value, object);
		return;
	case 7:
		game_mode_game_over(pressed, position, (uint16_t)speed, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 8:
		game_mode_stage_select(p_count, p_list_cursor);
		return;
	case 9:
		game_mode_event_09(speed, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 10:
	case 11:
		game_mode_event_0A(pressed, position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 12:
		game_mode_event_0C(position, speed, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 13:
		game_mode_event_0D(position, speed, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 14:
		game_mode_continue(position, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 15:
		game_mode_event_0F(position, speed, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 16:
		game_mode_event_10(speed, object, p_speed_value, p_cycle, p_list_cursor);
		return;
	case 17:
		game_mode_screen_wipe(position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 18:
		game_mode_event_12(pressed, position, speed, next_scroll_position, pointer_if_any(object), p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 19:
		game_mode_event_13(pressed, position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 20:
		game_mode_event_14(pressed, position, speed, next_scroll_position, pointer_if_any(object), p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 21:
		game_mode_event_15(pressed, position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 22:
		game_mode_event_16(pressed, position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 23:
		game_mode_stage_clear(position, speed, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 24:
		game_mode_event_18(position, speed, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 25:
		game_mode_event_19(pressed, position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 26:
		game_mode_event_1A(pressed, position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 27:
		game_mode_character_select(position, speed, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 28:
		game_mode_event_1C(pressed, position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 29:
		game_mode_stage_results(position, speed, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 30:
		game_mode_stage_change_fade(pressed, position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 31:
		game_mode_event_1F(pressed, position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 32:
		game_mode_you_failed(pressed, position, speed, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
}

/* Game modes 0 and 0x21, starting a game or a demo: the screen and the player blocks cleared,
   player_status 0 (the spare byte 0xFF), the player objects started. A game (game_in_progress) clears
   cleared_stages and game_frames, current_screen 6, and goes to character select (game_mode 0x1B); a
   demo takes stage from demo_input and starts it (game_mode 2, stage_start_kind 0xFF). */
void game_mode_start_game(uint32_t *p_count, uint32_t *p_list_cursor)
{
	uint8_t mode = 0, next_game_mode = 0;
	uint16_t count = 0, handler_cursor = 0;
	uint32_t control_register = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	game->display_off_frames = 2u;
	video_display_off();
	{
		video_text_place text_at = {0};
		clear_text_layer(&ignored, &ignored_2, &text_at);
	}
	clear_page_0_and_scroll();
	if ((int8_t)game->game_in_progress < 0)
	{
		mem_write16(cleared_stages_ADDRESS, 0u);
		game->current_screen = 6u;
		game->game_frames = 0u;
	}
	else
		game->stage = game_demo_input(game)->stage_number;
	game->stage_start_kind = 0u;
	game->player_status[0] = 0u;
	game->player_2_status = 0u;
	game->player_3_status = 0u;
	game->player_status_spare = 0xFFu;
	game->stage_init_flags = 0u;
	game->intro_character = -1;
	game->players_in_play = 0;
	mode = 0u;
	control_register = set_screen_mode(mode);
	count = clear_player_blocks();
	handler_cursor = start_player_objects(control_register);
	next_game_mode = 0x1Bu;
	if ((int8_t)game->game_in_progress >= 0)
	{
		next_game_mode = 2u;
		game->stage_start_kind = 0xFFu;
	}
	game->game_mode = next_game_mode;
	game->current_game_mode = 0u;
	reset_linked_objects_flag();
	*p_count = count;
	*p_list_cursor = handler_cursor;
}

/* Game mode 2, a stage starts: cleared_stages + 1 (at most 0xE) if stage_start_kind is 0, player objects
   restarted unless it is negative, contact lists and stage state cleared; blending, view (a demo's start
   section from demo_input), map, goal, floors, spawns, stage_start_sounds[stage], palette; game_mode 3.
   In a game, cabinet_events 0x15 (0x14 when cleared_stages - 2 is odd). */
void start_stage(uint32_t stage_offset, uint32_t *p_write_index_address, uint32_t *p_floor_block, uint32_t *p_bounds_offset, uint32_t *p_corners_left, uint32_t *p_palette_record, uint32_t *p_source, uint32_t *p_object)
{
	uint8_t cabinet_event = 0, sound_id = 0, stages_past = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t cleared_count = 0;

	if (game->stage_start_kind == 0u)
	{
		mem_write16(cleared_stages_ADDRESS, game->cleared_stages + 1u);
		if ((int8_t)(uint8_t)game->cleared_stages > 0xE)
			mem_write8(cleared_stages_ADDRESS, 0xEu);
	}
	if ((int8_t)game->stage_start_kind >= 0)
		*p_floor_block = start_player_objects_alt(*p_object);
	game->hitter_list = OBJECT_NONE;
	game->touchable_list = OBJECT_NONE;
	game->platform_list = OBJECT_NONE;
	game->rider_list = OBJECT_NONE;
	game->wall_list = OBJECT_NONE;
	game->zone_list = OBJECT_NONE;
	game->skip_player_summary = 0xFFu;
	game->unused_game_byte = 0u;
	game->camera_ground_speed_vx = 0u;
	game->camera_ground_speed_vy = 0u;
	game->camera_slope_speed_vx = 0u;
	game->camera_slope_speed_vy = 0u;
	game->scroll_drift_vx = 0u;
	game->scroll_drift_vy = 0u;
	game->camera_slope_speed = 0u;
	game->camera_slope_direction = 0u;
	game->scroll_drift_speed = 0u;
	game->scroll_drift_direction = 0u;
	game->camera_scroll_direction = 0u;
	game->unused_camera_speed_word = 0u;
	game->player_dropping_in = 0u;
	game->player_dropping_in_before = 0u;
	game->grey_screen_active = 0u;
	game->grey_screen_ended = 0u;
	game->player_mishap = 0u;
	game->all_players_path_request = 0u;
	game->players_finished[0] = 0u;
	game->players_finished[1] = 0u;
	game->players_finished[2] = 0u;
	game->goal_unlocked = 0u;
	game->unused_player_flags[0] = 0u;
	game->unused_player_flags[1] = 0u;
	game->unused_player_flags[2] = 0u;
	game->unused_player_flags[3] = 0u;
	game->unused_stage_byte = 0u;
	game->map_screen_active = 0u;
	game->per_player_view_mode = 0u;
	game->players_pulled = 0u;
	game->handle_rod_drop_players = 0u;
	game->stage_exit_started = 0u;
	game->chaser_object = 0u;
	game->scroll_resume_request = 0u;
	game->demo_prompt_shown = 0u;
	game->event_0d_active = 0u;
	game->players_frozen = 0u;
	game->rope_bridge_collapsing = 0u;
	game->barred_gate_closing = 0u;
	game->event_1c_riding = 0u;
	game->event_1c_ride_phase = 0u;
	game->ending_finished = 0u;
	game->event_12_fast_scroll = 0u;
	game->group_leader_0_held = 0u;
	game->group_leaders_1_3_held = 0u;
	game->sand_block_leader_active = 0u;
	game->chaser_stopped = 0u;
	game->sliding_door_opened = 0u;
	game->stage_b_sound_done = 0u;
	game->spiked_press_object = 0u;
	game->icicle_dropper_ready = 0xFFu;
	apply_stage_layer_blending(p_write_index_address, p_corners_left);
	start_stage_view(p_write_index_address, p_floor_block, p_bounds_offset, &ignored);
	if ((int8_t)game->game_in_progress >= 0)
	{
		game->stage_start_section = game_demo_input(game)->start_section;
		move_camera_to_start_section(p_write_index_address, p_floor_block, &ignored);
		game->demo_input += 0x10u;
	}
	load_stage_map_pointers(&ignored_2, &ignored_3);
	load_stage_goal();
	find_nearby_floor_blocks(&ignored_2, p_floor_block, p_bounds_offset, &ignored, p_corners_left, &ignored_3, &ignored_4);
	start_spawns_by_type();
	sound_id = stage_start_sounds[game->stage];
	play_sound(sound_id, &ignored_2, p_write_index_address);
	game->game_mode = 3u;
	game->current_game_mode = 2u;
	game->stage_start_kind = 0u;
	if (game->game_in_progress != 0u)
	{
		cleared_count = game->cleared_stages;
		stages_past = (uint8_t)(uint16_t)(cleared_count - 2u);
		if ((int16_t)cleared_count < 2)
			stages_past = 0u;
		cabinet_event = 0x14u;
		if ((stages_past & 1u) == 0u)
			cabinet_event = 0x15u;
		io_write8(cabinet_events, cabinet_event);
	}
	{
		video_colour_place colour_at = video_colour_place_of(*p_object);
		load_stage_palette(p_palette_record, p_source, &colour_at);
		*p_object = video_colour_number(colour_at);
	}
}

/* Game modes 3, 5 and 6, a frame of play: update_player_summary (on stage 0xB in a game it also closes
   joining, once); with no player left game_mode 7; then check_stage_clear, the grey screen, the scroll,
   tiles, floors, restart point, spawners and contacts, and run_stage_events. When game_mode changes it
   runs the new mode at once. */
void game_mode_play_stage(uint32_t pressed, uint32_t position, uint32_t in_play_count, uint32_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	uint32_t ignored = 0;

	game->current_game_mode = 3u;
	game->next_stage_slot_request = 0u;
	update_player_summary(&in_play_count, p_count, p_list_cursor, &object);
	if (game->game_in_progress != 0u && game->joining_closed == 0u && game->stage == 0xBu)
	{
		game->joining_closed = 0xFFu;
		game->players[0].hud_message_shown = 0u;
		game->players[1].hud_message_shown = 0u;
		game->players[2].hud_message_shown = 0u;
	}
	if ((game->player_status[0] | game->player_2_status | game->player_3_status | game->player_status_spare) != 0u)
	{
		check_stage_clear(p_count, p_list_cursor, &object);
		if (game->game_mode != 3u)
			run_game_mode((uint16_t)pressed, position, in_play_count, (uint16_t)next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		else
		{
			in_play_count = update_grey_screen();
			{
				struct object unwritten;
				struct object *made_count = &unwritten;
				struct object *made_cycle = &unwritten;
				update_scroll(&position, &in_play_count, p_speed_value, &next_scroll_position, &made_count, &made_cycle, &ignored, &object, &r14);
				if (made_count != &unwritten)
					*p_count = address_of(made_count);
				if (made_cycle != &unwritten)
					*p_cycle = address_of(made_cycle);
			}
			update_stage_tile_layers(&pressed, &position, &in_play_count, p_speed_value, &next_scroll_position, p_count, p_cycle, &ignored, &object);
			find_nearby_floor_blocks(&pressed, &in_play_count, p_speed_value, &next_scroll_position, p_count, &ignored, &object);
			continue_to_next_stage_slot(&pressed, &ignored, &object);
			*p_speed_value = update_restart_point(*p_speed_value);
			{
				struct object unwritten;
				struct object *made_pressed = &unwritten;
				spawn_objects_by_type(&made_pressed, &position, &in_play_count, p_speed_value, &next_scroll_position, p_count, &object);
				if (made_pressed != &unwritten)
					pressed = address_of(made_pressed);
			}
			spawn_ring_rows(&pressed, &position, &in_play_count, &object);
			spawn_walls(&pressed, &position, &next_scroll_position, p_count, p_cycle, &object);
			spawn_object_groups_2(&pressed, p_count, &object);
			spawn_object_groups(&pressed, &position, &in_play_count, p_count, &object);
			spawn_objects_by_handler(&pressed, &ignored, &object);
			pressed = check_zones((uint16_t)pressed);
			check_hits(&pressed, &position, &in_play_count, p_speed_value, &next_scroll_position, p_count, &object);
			pressed = check_walls((uint16_t)pressed);
			check_platforms(&pressed, &position, &in_play_count, p_speed_value, &next_scroll_position, p_count, p_cycle, &ignored, &object);
			run_stage_events(&pressed, p_list_cursor);
			if (game->game_mode != 3u)
				run_game_mode((uint16_t)pressed, position, in_play_count, (uint16_t)next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		}
	}
	else
	{
		game->saved_game_mode = game->game_mode;
		game->game_mode = 7u;
		game->game_mode_timer = 0;
		run_game_mode((uint16_t)pressed, position, in_play_count, (uint16_t)next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
	}
}

/* Game mode 1, the intro at a game's start (stage 7, how to play): set up once (stage_init_flags bit 13:
   contact lists and camera cleared, view at start section 6, map, goal, floors, spawns, palette,
   stage_start_sounds[stage]); then the stage frame without zones, until a player in play presses the
   button or game_mode_timer reaches 0x21C: game_mode 2. */
void game_mode_intro(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t p2_status = 0, p3_status = 0;
	uint32_t intro_init_flags = 0;

	intro_init_flags = game->stage_init_flags;
	game->stage_init_flags = intro_init_flags | 0x2000u;
	if ((intro_init_flags & 0x2000u) == 0u)
	{
		game->hitter_list = OBJECT_NONE;
		game->touchable_list = OBJECT_NONE;
		game->platform_list = OBJECT_NONE;
		game->rider_list = OBJECT_NONE;
		game->wall_list = OBJECT_NONE;
		game->zone_list = OBJECT_NONE;
		game->unused_game_byte = 0u;
		game->camera_ground_speed_vx = 0u;
		game->camera_ground_speed_vy = 0u;
		game->camera_slope_speed_vx = 0u;
		game->camera_slope_speed_vy = 0u;
		game->camera_slope_speed = 0u;
		game->camera_slope_direction = 0u;
		game->camera_scroll_direction = 0u;
		game->unused_camera_speed_word = 0u;
		game->player_dropping_in = 0u;
		game->player_dropping_in_before = 0u;
		game->grey_screen_active = 0u;
		game->grey_screen_ended = 0u;
		game->player_mishap = 0u;
		game->all_players_path_request = 0u;
		game->game_mode_timer = 0;
		game->players_pulled_word = 0u;
		game->stage_exit_started = 0u;
		game->stage_06_shake = 0u;
		start_stage_view(&ignored, &ignored_2, p_speed_value, &ignored_3);
		game->stage_start_section = 6u;
		move_camera_to_start_section(&position, &speed, &ignored_3);
		load_stage_map_pointers(&ignored_4, &ignored_5);
		load_stage_goal();
		find_nearby_floor_blocks(&ignored_4, &speed, p_speed_value, &ignored_3, p_count, &ignored_5, &ignored_6);
		start_spawns_by_type();
		{
			video_colour_place colour_at = video_colour_place_of(object);
			load_stage_palette(p_cycle, &ignored_5, &colour_at);
			object = video_colour_number(colour_at);
		}
		game->current_game_mode = 1u;
		sound_id = stage_start_sounds[game->stage];
		play_sound(sound_id, &ignored_4, &position);
	}
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &speed, p_speed_value, &ignored_3, &made_count, &made_cycle, &ignored_5, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored_4, &position, &speed, p_speed_value, &ignored_3, p_count, p_cycle, &ignored_5, &object);
	find_nearby_floor_blocks(&ignored_4, &speed, p_speed_value, &ignored_3, p_count, &ignored_5, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_objects_by_type(&ignored_object, &position, &speed, p_speed_value, &ignored_3, p_count, &object);
	spawn_objects_by_handler(&ignored_4, &ignored_5, &object);
	check_hits(&ignored_4, &position, &ignored_2, p_speed_value, &ignored_3, p_count, &ignored_6);
	check_walls((uint16_t)ignored_4);
	check_platforms(&ignored_4, &ignored, &ignored_2, p_speed_value, &ignored_3, p_count, p_cycle, &ignored_5, &ignored_6);
	*p_list_cursor = player_2_status_ADDRESS;
	if (game->player_status[0] != 0xFFu || (game->inputs_pressed & 0x10000u) == 0u)
	{
		p2_status = game->player_2_status;
		(*p_list_cursor)++;
		if (p2_status != 0xFFu || (game->inputs_pressed & 0x1000000u) == 0u)
		{
			p3_status = game->player_3_status;
			(*p_list_cursor)++;
			if (p3_status != 0xFFu || (game->inputs_pressed & 0x40000u) == 0u)
			{
				game->game_mode_timer++;
				if (game->game_mode_timer < 0x21C)
				{
					return;
				}
			}
		}
	}
	game->game_mode = 2u;
	game->system_mode_step = 0u;
}

/* Game mode 0xE, which nothing sets: CONTINUE ? (printed while continue_count is 9) and continue_count
   at text cell (24, 14), down 1 a second (a button press at once); after 1 the texts go and game_mode 7.
   A start pressed with credits (by cabinet_config) clears player_status and the contact lists, erases
   the texts and returns to saved_game_mode. */
void game_mode_continue(uint32_t position, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	uint32_t speed_value = *p_speed_value;
	uint8_t value = 0;
	uint16_t attribute = 0, cell = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, text = 0;
	video_text_place text_position = {0};
	uint8_t old_continue_count = 0;

	if (game->continue_count == 9u)
	{
		text = continue_text_ADDRESS;
		{
			video_text_place text_at = {0};
			print_text(&text, &text_at);
		}
	}
	game->current_game_mode = 0xEu;
	check_zones(0u);
	check_hits(&ignored_2, &position, &ignored_3, &speed_value, &ignored_4, p_count, &ignored);
	check_walls((uint16_t)ignored_2);
	check_platforms(&ignored_2, &ignored_5, &ignored_3, &speed_value, &ignored_4, p_count, p_cycle, p_list_cursor, &ignored);
	if ((game->inputs_pressed & 0x10000u) != 0u || (game->inputs_pressed & 0x1000000u) != 0u || (game->inputs_pressed & 0x40000u) != 0u)
		game->continue_second_frames = 0x3C;
	game->continue_second_frames++;
	if (game->continue_second_frames >= 0x3C)
	{
		game->continue_second_frames = 0;
		old_continue_count = game->continue_count;
		game->continue_count = old_continue_count - 1u;
		if ((int8_t)old_continue_count <= 1)
		{
			game->game_mode = 7u;
			game->game_mode_timer = 0;
			text = continue_text_ADDRESS;
			erase_text(text);
			cell = 0u;
			*p_list_cursor = continue_text_ADDRESS + 0x2u;
			text_position = video_text_cell(24, 14);
			erase_text_here(cell, p_list_cursor, &text_position);
			*p_speed_value = (*p_speed_value & 0xFFFF0000u) | (speed_value & 0xFFFFu);
			return;
		}
	}
	value = game->continue_count;
	attribute = 0u;
	text_position = video_text_cell(24, 14);
	draw_hex_2(value, attribute, text_position);
	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		if (game->p1_credits == 0u || ((game->inputs_pressed & 0x10u) == 0u && (game->inputs_pressed & 0x20u) == 0u && (game->inputs_pressed & 0x80u) == 0u))
		{
			*p_speed_value = (*p_speed_value & 0xFFFF0000u) | (speed_value & 0xFFFFu);
			return;
		}
		game->game_mode = game->saved_game_mode;
		game->player_status[0] = 0u;
		game->player_2_status = 0u;
		game->player_3_status = 0u;
		game->player_status_spare = 0xFFu;
		game->hitter_list = OBJECT_NONE;
		game->touchable_list = OBJECT_NONE;
		game->wall_list = OBJECT_NONE;
		game->rider_list = OBJECT_NONE;
		game->platform_list = OBJECT_NONE;
		game->zone_list = OBJECT_NONE;
		text = continue_text_ADDRESS;
		erase_text(text);
		cell = 0u;
		*p_list_cursor = continue_text_ADDRESS + 0x2u;
		text_position = video_text_cell(24, 14);
		erase_text_here(cell, p_list_cursor, &text_position);
		*p_speed_value = (*p_speed_value & 0xFFFF0000u) | (speed_value & 0xFFFFu);
		return;
	case 2:
		if ((game->p2_credits == 0u || (game->inputs_pressed & 0x20u) == 0u) && (game->p1_credits == 0u || (game->inputs_pressed & 0x10u) == 0u))
		{
			*p_speed_value = (*p_speed_value & 0xFFFF0000u) | (speed_value & 0xFFFFu);
			return;
		}
		game->game_mode = game->saved_game_mode;
		game->player_status[0] = 0u;
		game->player_2_status = 0u;
		game->player_3_status = 0u;
		game->player_status_spare = 0xFFu;
		game->hitter_list = OBJECT_NONE;
		game->touchable_list = OBJECT_NONE;
		game->wall_list = OBJECT_NONE;
		game->rider_list = OBJECT_NONE;
		game->platform_list = OBJECT_NONE;
		game->zone_list = OBJECT_NONE;
		text = continue_text_ADDRESS;
		erase_text(text);
		cell = 0u;
		*p_list_cursor = continue_text_ADDRESS + 0x2u;
		text_position = video_text_cell(24, 14);
		erase_text_here(cell, p_list_cursor, &text_position);
		*p_speed_value = (*p_speed_value & 0xFFFF0000u) | (speed_value & 0xFFFFu);
		return;
	case 3:
		if (game->p3_credits == 0u || (game->inputs_pressed & 0x80u) == 0u)
		{
			if ((game->p2_credits != 0u && (game->inputs_pressed & 0x20u) != 0u) || (game->p1_credits != 0u && (game->inputs_pressed & 0x10u) != 0u))
			{
				game->game_mode = game->saved_game_mode;
				game->player_status[0] = 0u;
				game->player_2_status = 0u;
				game->player_3_status = 0u;
				game->player_status_spare = 0xFFu;
				game->hitter_list = OBJECT_NONE;
				game->touchable_list = OBJECT_NONE;
				game->wall_list = OBJECT_NONE;
				game->rider_list = OBJECT_NONE;
				game->platform_list = OBJECT_NONE;
				game->zone_list = OBJECT_NONE;
				text = continue_text_ADDRESS;
				erase_text(text);
				cell = 0u;
				*p_list_cursor = continue_text_ADDRESS + 0x2u;
				text_position = video_text_cell(24, 14);
				erase_text_here(cell, p_list_cursor, &text_position);
			}
			*p_speed_value = (*p_speed_value & 0xFFFF0000u) | (speed_value & 0xFFFFu);
			return;
		}
		game->game_mode = game->saved_game_mode;
		game->player_status[0] = 0u;
		game->player_2_status = 0u;
		game->player_3_status = 0u;
		game->player_status_spare = 0xFFu;
		game->hitter_list = OBJECT_NONE;
		game->touchable_list = OBJECT_NONE;
		game->wall_list = OBJECT_NONE;
		game->rider_list = OBJECT_NONE;
		game->platform_list = OBJECT_NONE;
		game->zone_list = OBJECT_NONE;
		text = continue_text_ADDRESS;
		erase_text(text);
		cell = 0u;
		*p_list_cursor = continue_text_ADDRESS + 0x2u;
		text_position = video_text_cell(24, 14);
		erase_text_here(cell, p_list_cursor, &text_position);
		*p_speed_value = (*p_speed_value & 0xFFFF0000u) | (speed_value & 0xFFFFu);
		return;
	}
}

/* Game mode 4, between stages: on its first frame sounds 0x95 and 3; clears mixer_blend bit 11 (the
   blending), runs the island map screen (run_map_screen, map_screen_active set every frame) and starts
   the next stage (game_mode 2) once map_screen_step reaches 5. Hands back run_map_screen's bottom_speed. */
uint32_t game_mode_stage_end_fade(uint32_t bottom_speed, uint32_t object)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (game->current_game_mode != 4u)
	{
		sound_id = 0x95u;
		play_sound(sound_id, &ignored, &ignored_2);
		sound_id = 3u;
		play_sound(sound_id, &ignored, &ignored_2);
	}
	game->current_game_mode = 4u;
	game->mixer_blend &= 0xF7FFu;
	bottom_speed = run_map_screen(bottom_speed, object);
	game->map_screen_active = 0xFFu;
	if (game->map_screen_step == 5u)
		game->game_mode = 2u;
	return bottom_speed;
}

/* Game mode 0x11, the first event of stages 3, 4, 0xA, 0xC and 0x10: the stage frame (the scroll held on
   stage 4) while update_screen_wipe opens the screen's windows, then game_mode 3 once edges_done shows
   all four edges in place (0xF). */
void game_mode_screen_wipe(uint32_t position, uint32_t speed, uint32_t edges_done, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	game->current_game_mode = 0x11u;
	if (game->stage == 4u)
		game->scroll_mode = 1u;
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &speed, p_speed_value, &edges_done, &made_count, &made_cycle, &ignored, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored_2, &position, &speed, p_speed_value, &edges_done, p_count, p_cycle, &ignored, &object);
	find_nearby_floor_blocks(&ignored_2, &speed, p_speed_value, &edges_done, p_count, &ignored, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_objects_by_type(&ignored_object, &position, &speed, p_speed_value, &edges_done, p_count, &object);
	spawn_ring_rows(&ignored_2, &position, &ignored_3, &object);
	spawn_walls(&ignored_2, &position, &edges_done, p_count, p_cycle, &object);
	spawn_object_groups_2(&ignored_2, p_count, &object);
	spawn_object_groups(&ignored_2, &position, &ignored_3, p_count, &object);
	spawn_objects_by_handler(&ignored_2, &ignored, &object);
	check_zones((uint16_t)ignored_2);
	check_hits(&ignored_2, &position, &ignored_3, p_speed_value, &edges_done, p_count, &ignored_4);
	check_walls((uint16_t)ignored_2);
	check_platforms(&ignored_2, &ignored_5, &ignored_3, p_speed_value, &edges_done, p_count, p_cycle, p_list_cursor, &ignored_4);
	update_screen_wipe(&ignored_2, &ignored_5, &ignored_3, &edges_done);
	if ((uint8_t)edges_done == 0xFu)
		game->game_mode = 3u;
}

/* Game mode 0x17, a stage cleared: once, stage_clear_timer 0x14A and two banners, the stage's name
   (stage_name_banners[stage], stage_clear_banner_reveal) and CLEARED (cleared_banner_wait), with sounds
   0x94 and 0x7B; banner_break from timer 0x78. The stage frame goes on; when the timer runs out, the
   results (game_mode 0x1D). */
void game_mode_stage_clear(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint8_t sound_id = 0;
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	const struct stage_name_banner *banner_record = NULL;
	uint16_t old_clear_timer = 0;
	uint32_t stage_clear_init_flags = 0;

	stage_clear_init_flags = game->stage_init_flags;
	game->stage_init_flags = stage_clear_init_flags | 0x4000u;
	if ((stage_clear_init_flags & 0x4000u) == 0u)
	{
		game->stage_name_shown = 0u;
		game->cleared_shown = 0u;
		game->banner_break = 0u;
		game->stage_clear_timer = 0x14Au;
		game->stage_exit_started = 0u;
		{
			struct object unwritten;
			struct object *made_object = &unwritten;
			allocate_object_outside_loop(&free_count, &made_object);
			if (made_object != &unwritten)
				object = address_of(made_object);
		}
		if (free_count != 0u)
		{
			OBJECT(object)->sprite_flags = 0x1002u;
			OBJECT(object)->sprite_palette = 0x89A0u;
			object_set_handler(OBJECT(object), FUNCTION_stage_clear_banner_reveal);
			OBJECT(object)->flags = 0u;
			OBJECT(object)->stage_clear_banner.sparkle_offset = 0x10u;
			banner_record = record_at(stage_name_banners_data, stage_name_banners[(uint8_t)game->stage]);
			OBJECT(object)->screen_x = banner_record->screen_x;
			OBJECT(object)->screen_y = banner_record->screen_y;
			OBJECT(object)->animation = address_of(&banner_record->screen_y) + 2u;
			OBJECT(object)->animation_frame = 0xFFu;
			OBJECT(object)->animation_speed = 4u;
			OBJECT(object)->animation_timer = 4;
			{
				struct object unwritten;
				struct object *made_object = &unwritten;
				allocate_object_outside_loop(&free_count, &made_object);
				if (made_object != &unwritten)
					object = address_of(made_object);
			}
			if (free_count != 0u)
			{
				OBJECT(object)->sprite_flags = 0x1002u;
				OBJECT(object)->sprite_palette = 0x89A0u;
				object_set_handler(OBJECT(object), FUNCTION_cleared_banner_wait);
				OBJECT(object)->flags = 1u;
				OBJECT(object)->stage_clear_banner.sparkle_offset = 0x10u;
				OBJECT(object)->screen_x = cleared_banner_x;
				OBJECT(object)->screen_y = cleared_banner_y;
				object_set_animation(OBJECT(object), cleared_banner_animation_data);
				OBJECT(object)->animation_frame = 0xFFu;
				OBJECT(object)->animation_speed = 4u;
				OBJECT(object)->animation_timer = 4;
				sound_id = 0x94u;
				play_sound(sound_id, &ignored, &position);
				sound_id = 0x7Bu;
				play_sound(sound_id, &ignored, &position);
			}
		}
	}
	if ((int16_t)game->stage_clear_timer <= 0x78)
		game->banner_break = 0xFFu;
	game->current_game_mode = 0x17u;
	game->next_stage_slot_request = 0u;
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &speed, p_speed_value, &ignored_2, &made_count, &made_cycle, &ignored_3, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored, &position, &speed, p_speed_value, &ignored_2, p_count, p_cycle, &ignored_3, &object);
	find_nearby_floor_blocks(&ignored, &speed, p_speed_value, &ignored_2, p_count, &ignored_3, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_objects_by_type(&ignored_object, &position, &speed, p_speed_value, &ignored_2, p_count, &object);
	spawn_ring_rows(&ignored, &position, &ignored_4, &object);
	spawn_walls(&ignored, &position, &ignored_2, p_count, p_cycle, &object);
	spawn_object_groups_2(&ignored, p_count, &object);
	spawn_object_groups(&ignored, &position, &ignored_4, p_count, &object);
	spawn_objects_by_handler(&ignored, &ignored_3, &object);
	check_zones((uint16_t)ignored);
	check_hits(&ignored, &position, &ignored_4, p_speed_value, &ignored_2, p_count, &ignored_5);
	check_walls((uint16_t)ignored);
	check_platforms(&ignored, &ignored_6, &ignored_4, p_speed_value, &ignored_2, p_count, p_cycle, p_list_cursor, &ignored_5);
	old_clear_timer = game->stage_clear_timer;
	game->stage_clear_timer = old_clear_timer - 1u;
	if ((int16_t)old_clear_timer <= 1)
		game->game_mode = 0x1Du;
}

/* Game mode 7, game over: on its first frame sounds 0x94 and 0x73 (0x76 on stage 0x11) and
   cabinet_events 0x1F; then the GAME OVER banner (its text after the ending) with the contacts running;
   from 0x78 frames back to the attract screens (game_in_progress 0, blending and colour offsets off). A
   start with enough credits begins a new game. */
void game_mode_game_over(uint32_t box_edge, uint32_t position, uint16_t scale, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	uint8_t credits_needed = 0, sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if ((uint16_t)game->game_mode_timer == 0u)
	{
		sound_id = 0x94u;
		queue_sound(sound_id, &ignored, &ignored_2);
		sound_id = 0x73u;
		if (game->stage == 0x11u)
			sound_id = 0x76u;
		queue_sound(sound_id, &box_edge, &position);
		game->joining_closed = 0u;
		game->character_select_timer = 0;
		io_write8(cabinet_events, 0x1Fu);
	}
	game->current_game_mode = 7u;
	if (game->ending_finished == 0u)
		draw_game_over_banner();
	else
	{
		record = game_over_string_ADDRESS;
		queue_string_record(record, (uint16_t)box_edge, scale, &position, p_speed_value);
	}
	check_zones((uint16_t)box_edge);
	check_hits(&ignored, &position, &ignored_3, p_speed_value, &ignored_4, p_count, &ignored_5);
	check_walls((uint16_t)ignored);
	check_platforms(&ignored, &ignored_2, &ignored_3, p_speed_value, &ignored_4, p_count, p_cycle, p_list_cursor, &ignored_5);
	game->game_mode_timer++;
	if (game->game_mode_timer >= 0x78)
	{
		game->game_in_progress = 0u;
		game->attract_step = 0u;
		game->demo_prompt_shown = 0u;
		game->stage_init_flags &= ~0x8000u;
		advance_attract_screen();
		game->display_off_frames = 2u;
		video_display_off();
		game->mixer_text_blend &= 0xBFFFu;
		game->mixer_nbg0_blend &= 0xBFFFu;
		game->mixer_nbg1_blend &= 0xBFFFu;
		game->mixer_nbg2_blend &= 0xBFFFu;
		game->mixer_nbg3_blend &= 0xBFFFu;
		set_halves32(&game->mixer_sprite_control, program_halves32(&game->mixer_sprite_control) & (~0x8000u));
		game->color_offset_red = 0u;
		game->color_offset_green = 0u;
		game->color_offset_blue = 0u;
	}
	credits_needed = (uint8_t)game->credits_per_start;
	if (game->free_play != 0u)
		credits_needed = 0u;
	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		if ((uint8_t)credits_needed <= game->p1_credits && ((game->inputs_pressed & 0x10u) != 0u || (game->inputs_pressed & 0x20u) != 0u || (game->inputs_pressed & 0x80u) != 0u))
		{
			game->system_mode = 6u;
			game->game_mode = 0u;
			game->system_mode_step = 0u;
			game_mode_start_game(p_count, p_list_cursor);
		}
		return;
	case 2:
		break;
	case 3:
		if ((uint8_t)credits_needed <= game->p3_credits && (game->inputs_pressed & 0x80u) != 0u)
		{
			game->system_mode = 6u;
			game->game_mode = 0u;
			game->system_mode_step = 0u;
			game_mode_start_game(p_count, p_list_cursor);
			return;
		}
		break;
	}
	if ((game->p2_credits < (uint8_t)credits_needed || (game->inputs_pressed & 0x20u) == 0u) && (game->p1_credits < (uint8_t)credits_needed || (game->inputs_pressed & 0x10u) == 0u))
	{
		return;
	}
	game->system_mode = 6u;
	game->game_mode = 0u;
	game->system_mode_step = 0u;
	game_mode_start_game(p_count, p_list_cursor);
}

/* Game mode 0x1B, choosing characters at a game's start: set up once (stage_init_flags bit 16: contact
   lists, camera and characters_taken cleared; the stage's view, map pointers, goal, spawns and palette;
   cabinet_events 0x15), then the spawners and contacts each frame; the intro (game_mode 1) after at
   least 3 frames, once character_select_timer is 0. */
void game_mode_character_select(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint32_t character_select_init_flags = 0;

	character_select_init_flags = game->stage_init_flags;
	game->stage_init_flags = character_select_init_flags | 0x10000u;
	if ((character_select_init_flags & 0x10000u) == 0u)
	{
		game->hitter_list = OBJECT_NONE;
		game->touchable_list = OBJECT_NONE;
		game->platform_list = OBJECT_NONE;
		game->rider_list = OBJECT_NONE;
		game->wall_list = OBJECT_NONE;
		game->zone_list = OBJECT_NONE;
		game->unused_game_byte = 0u;
		game->camera_ground_speed_vx = 0u;
		game->camera_ground_speed_vy = 0u;
		game->camera_slope_speed_vx = 0u;
		game->camera_slope_speed_vy = 0u;
		game->camera_slope_speed = 0u;
		game->camera_slope_direction = 0u;
		game->camera_scroll_direction = 0u;
		game->unused_camera_speed_word = 0u;
		game->player_dropping_in = 0u;
		game->player_dropping_in_before = 0u;
		game->grey_screen_active = 0u;
		game->grey_screen_ended = 0u;
		game->player_mishap = 0u;
		game->all_players_path_request = 0u;
		game->game_mode_timer = 0;
		game->players_pulled_word = 0u;
		game->stage_exit_started = 0u;
		game->stage_06_shake = 0u;
		game->nearby_floor_block_count = 0u;
		game->characters_taken = 0u;
		start_stage_view(&position, &speed, p_speed_value, &ignored);
		load_stage_map_pointers(&ignored_2, &ignored_3);
		load_stage_goal();
		start_spawns_by_type();
		{
			video_colour_place colour_at = video_colour_place_of(object);
			load_stage_palette(p_cycle, &ignored_3, &colour_at);
			object = video_colour_number(colour_at);
		}
		game->current_game_mode = 0x1Bu;
		io_write8(cabinet_events, 0x15u);
	}
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_objects_by_type(&ignored_object, &position, &speed, p_speed_value, &ignored, p_count, &object);
	spawn_objects_by_handler(&ignored_2, &ignored_3, &object);
	check_hits(&ignored_2, &position, &ignored_4, p_speed_value, &ignored, p_count, &ignored_5);
	check_walls((uint16_t)ignored_2);
	check_platforms(&ignored_2, &ignored_6, &ignored_4, p_speed_value, &ignored, p_count, p_cycle, p_list_cursor, &ignored_5);
	game->game_mode_timer++;
	if ((uint16_t)game->game_mode_timer >= 3u && (uint16_t)game->character_select_timer == 0u)
	{
		game->game_mode = 1u;
		game->system_mode_step = 0u;
	}
}

/* Game mode 0x1D, the stage's results: once, game_mode_timer 0x1E0 and the ring tally
   (start_ring_tally); the stage frame goes on until stage_results_done is set, then game_mode 4 (the map
   screen). */
void game_mode_stage_results(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint32_t stage_results_init_flags = 0;

	stage_results_init_flags = game->stage_init_flags;
	game->stage_init_flags = stage_results_init_flags | 0x20000u;
	if ((stage_results_init_flags & 0x20000u) == 0u)
	{
		game->game_mode_timer = 0x1E0;
		{
			struct object unwritten;
			struct object *made_count = &unwritten;
			struct object *made_cycle = &unwritten;
			struct object *made_object = &unwritten;
			start_ring_tally(&position, &speed, p_speed_value, &made_count, &made_cycle, &made_object);
			if (made_count != &unwritten)
				*p_count = address_of(made_count);
			if (made_cycle != &unwritten)
				*p_cycle = address_of(made_cycle);
			if (made_object != &unwritten)
				object = address_of(made_object);
		}
	}
	game->current_game_mode = 0x1Du;
	game->next_stage_slot_request = 0u;
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &speed, p_speed_value, &ignored, &made_count, &made_cycle, &ignored_2, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored_3, &position, &speed, p_speed_value, &ignored, p_count, p_cycle, &ignored_2, &object);
	find_nearby_floor_blocks(&ignored_3, &speed, p_speed_value, &ignored, p_count, &ignored_2, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_objects_by_type(&ignored_object, &position, &speed, p_speed_value, &ignored, p_count, &object);
	spawn_ring_rows(&ignored_3, &position, &ignored_4, &object);
	spawn_walls(&ignored_3, &position, &ignored, p_count, p_cycle, &object);
	spawn_object_groups_2(&ignored_3, p_count, &object);
	spawn_object_groups(&ignored_3, &position, &ignored_4, p_count, &object);
	spawn_objects_by_handler(&ignored_3, &ignored_2, &object);
	check_zones((uint16_t)ignored_3);
	check_hits(&ignored_3, &position, &ignored_4, p_speed_value, &ignored, p_count, &ignored_5);
	check_walls((uint16_t)ignored_3);
	check_platforms(&ignored_3, &ignored_6, &ignored_4, p_speed_value, &ignored, p_count, p_cycle, p_list_cursor, &ignored_5);
	if (game->stage_results_done != 0u)
	{
		game->game_mode = 4u;
		game->game_mode_timer = 0;
	}
}

/* Game mode 0x1E (check_stage_clear on stages 0xB-0xF): fades to black (update_fade) with the stage
   frame going on, then starts the next stage (start_stage) and fades it in from black (game_mode_timer
   -1) before game_mode 3; on stage 0x11 it goes to game_mode 3 straight after start_stage. The layers'
   colour offsets are on during the fades. */
void game_mode_stage_change_fade(uint16_t delta, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if ((uint16_t)game->game_mode_timer == 0u)
	{
		game->game_mode_timer = 1;
		game->fade_step = 0u;
		game->mixer_text_blend |= 0x4000u;
		game->mixer_nbg0_blend |= 0x4000u;
		game->mixer_nbg1_blend |= 0x4000u;
		game->mixer_nbg2_blend |= 0x4000u;
		game->mixer_nbg3_blend |= 0x4000u;
		game->mixer_bitmap_blend |= 0x4000u;
		set_halves32(&game->mixer_sprite_control, program_halves32(&game->mixer_sprite_control) | (0x8000u));
	}
	if (game->game_mode_timer < 0)
	{
		game->fade_kind = 2;
		delta = update_fade(delta);
		if (game->fade_kind >= 0)
		{
			game->current_game_mode = 0x1Eu;
			game->next_stage_slot_request = 0u;
			update_player_summary(&in_play_count, p_count, &ignored, &object);
			{
				struct object unwritten;
				struct object *made_count = &unwritten;
				struct object *made_cycle = &unwritten;
				update_scroll(&position, &in_play_count, p_speed_value, &ignored_2, &made_count, &made_cycle, &ignored, &object, &r14);
				if (made_count != &unwritten)
					*p_count = address_of(made_count);
				if (made_cycle != &unwritten)
					*p_cycle = address_of(made_cycle);
			}
			update_stage_tile_layers(&ignored_3, &position, &in_play_count, p_speed_value, &ignored_2, p_count, p_cycle, &ignored, &object);
			find_nearby_floor_blocks(&ignored_3, &in_play_count, p_speed_value, &ignored_2, p_count, &ignored, &object);
			continue_to_next_stage_slot(&ignored_3, &ignored, &object);
			*p_speed_value = update_restart_point(*p_speed_value);
			spawn_objects_by_type(&ignored_object, &position, &in_play_count, p_speed_value, &ignored_2, p_count, &object);
			spawn_ring_rows(&ignored_3, &position, &ignored_4, &object);
			spawn_walls(&ignored_3, &position, &ignored_2, p_count, p_cycle, &object);
			spawn_object_groups_2(&ignored_3, p_count, &object);
			spawn_object_groups(&ignored_3, &position, &ignored_4, p_count, &object);
			spawn_objects_by_handler(&ignored_3, &ignored, &object);
			check_zones((uint16_t)ignored_3);
			check_hits(&ignored_3, &position, &ignored_4, p_speed_value, &ignored_2, p_count, &ignored_5);
			check_walls((uint16_t)ignored_3);
			check_platforms(&ignored_3, &ignored_6, &ignored_4, p_speed_value, &ignored_2, p_count, p_cycle, p_list_cursor, &ignored_5);
			return;
		}
		game->game_mode = 3u;
		game->mixer_text_blend &= 0xBFFFu;
		game->mixer_nbg0_blend &= 0xBFFFu;
		game->mixer_nbg1_blend &= 0xBFFFu;
		game->mixer_nbg2_blend &= 0xBFFFu;
		game->mixer_nbg3_blend &= 0xBFFFu;
		game->mixer_bitmap_blend &= 0xBFFFu;
		set_halves32(&game->mixer_sprite_control, program_halves32(&game->mixer_sprite_control) & (~0x8000u));
		run_game_mode(delta, position, in_play_count, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	game->fade_kind = 0;
	update_fade(delta);
	if (game->fade_kind >= 0)
	{
		game->current_game_mode = 0x1Eu;
		game->next_stage_slot_request = 0u;
		update_player_summary(&in_play_count, p_count, &ignored, &object);
		{
			struct object unwritten;
			struct object *made_count = &unwritten;
			struct object *made_cycle = &unwritten;
			update_scroll(&position, &in_play_count, p_speed_value, &ignored_2, &made_count, &made_cycle, &ignored, &object, &r14);
			if (made_count != &unwritten)
				*p_count = address_of(made_count);
			if (made_cycle != &unwritten)
				*p_cycle = address_of(made_cycle);
		}
		update_stage_tile_layers(&ignored_3, &position, &in_play_count, p_speed_value, &ignored_2, p_count, p_cycle, &ignored, &object);
		find_nearby_floor_blocks(&ignored_3, &in_play_count, p_speed_value, &ignored_2, p_count, &ignored, &object);
		continue_to_next_stage_slot(&ignored_3, &ignored, &object);
		*p_speed_value = update_restart_point(*p_speed_value);
		spawn_objects_by_type(&ignored_object, &position, &in_play_count, p_speed_value, &ignored_2, p_count, &object);
		spawn_ring_rows(&ignored_3, &position, &ignored_4, &object);
		spawn_walls(&ignored_3, &position, &ignored_2, p_count, p_cycle, &object);
		spawn_object_groups_2(&ignored_3, p_count, &object);
		spawn_object_groups(&ignored_3, &position, &ignored_4, p_count, &object);
		spawn_objects_by_handler(&ignored_3, &ignored, &object);
		check_zones((uint16_t)ignored_3);
		check_hits(&ignored_3, &position, &ignored_4, p_speed_value, &ignored_2, p_count, &ignored_5);
		check_walls((uint16_t)ignored_3);
		check_platforms(&ignored_3, &ignored_6, &ignored_4, p_speed_value, &ignored_2, p_count, p_cycle, p_list_cursor, &ignored_5);
		return;
	}
	start_stage(next_scroll_position, &position, &in_play_count, p_speed_value, p_count, p_cycle, p_list_cursor, &object);
	game->game_mode = 0x1Eu;
	game->game_mode_timer = -1;
	game->fade_step = 0u;
	game->mixer_text_blend |= 0x4000u;
	game->mixer_nbg0_blend |= 0x4000u;
	game->mixer_nbg1_blend |= 0x4000u;
	game->mixer_nbg2_blend |= 0x4000u;
	game->mixer_nbg3_blend |= 0x4000u;
	game->mixer_bitmap_blend |= 0x4000u;
	set_halves32(&game->mixer_sprite_control, program_halves32(&game->mixer_sprite_control) | (0x8000u));
	if (game->stage != 0x11u)
	{
		game->current_game_mode = 0x1Eu;
		game->next_stage_slot_request = 0u;
		update_player_summary(&in_play_count, p_count, &ignored, &object);
		{
			struct object unwritten;
			struct object *made_count = &unwritten;
			struct object *made_cycle = &unwritten;
			update_scroll(&position, &in_play_count, p_speed_value, &ignored_2, &made_count, &made_cycle, &ignored, &object, &r14);
			if (made_count != &unwritten)
				*p_count = address_of(made_count);
			if (made_cycle != &unwritten)
				*p_cycle = address_of(made_cycle);
		}
		update_stage_tile_layers(&ignored_3, &position, &in_play_count, p_speed_value, &ignored_2, p_count, p_cycle, &ignored, &object);
		find_nearby_floor_blocks(&ignored_3, &in_play_count, p_speed_value, &ignored_2, p_count, &ignored, &object);
		continue_to_next_stage_slot(&ignored_3, &ignored, &object);
		*p_speed_value = update_restart_point(*p_speed_value);
		spawn_objects_by_type(&ignored_object, &position, &in_play_count, p_speed_value, &ignored_2, p_count, &object);
		spawn_ring_rows(&ignored_3, &position, &ignored_4, &object);
		spawn_walls(&ignored_3, &position, &ignored_2, p_count, p_cycle, &object);
		spawn_object_groups_2(&ignored_3, p_count, &object);
		spawn_object_groups(&ignored_3, &position, &ignored_4, p_count, &object);
		spawn_objects_by_handler(&ignored_3, &ignored, &object);
		check_zones((uint16_t)ignored_3);
		check_hits(&ignored_3, &position, &ignored_4, p_speed_value, &ignored_2, p_count, &ignored_5);
		check_walls((uint16_t)ignored_3);
		check_platforms(&ignored_3, &ignored_6, &ignored_4, p_speed_value, &ignored_2, p_count, p_cycle, p_list_cursor, &ignored_5);
		return;
	}
	game->game_mode = 3u;
}

/* Game mode 0x20, YOU FAILED (from the stage 0xB escape): once, sound 0x94 and the colour offsets on;
   they rise to 0x1F (white) a step every 4 frames while the stage frame runs without the scroll; then
   game_mode_timer counts: sound 0x85 at 2, the YOU FAILED text from 0x78, you_failed_done at 0x12C;
   game_mode 7 once no player is left. */
void game_mode_you_failed(uint32_t box_edge, uint32_t position, uint32_t in_play_count, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	if ((uint16_t)game->game_mode_timer == 0u)
	{
		game->game_mode_timer++;
		game->current_game_mode = 0x20u;
		game->you_failed_done = 0u;
		game->you_failed_fade_red = 0u;
		game->you_failed_fade_green = 0u;
		game->you_failed_fade_blue = 0u;
		game->color_offset_red = 0u;
		game->color_offset_green = 0u;
		game->color_offset_blue = 0u;
		game->mixer_nbg0_blend |= 0x4000u;
		game->mixer_nbg1_blend |= 0x4000u;
		game->mixer_nbg2_blend |= 0x4000u;
		game->mixer_nbg3_blend |= 0x4000u;
		set_halves32(&game->mixer_sprite_control, program_halves32(&game->mixer_sprite_control) | (0x8000u));
		sound_id = 0x94u;
		queue_sound(sound_id, &box_edge, &position);
	}
	game->next_stage_slot_request = 0u;
	update_player_summary(&in_play_count, p_count, &ignored, &object);
	find_nearby_floor_blocks(&box_edge, &in_play_count, p_speed_value, &ignored_2, p_count, &ignored, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	{
		struct object unwritten;
		struct object *made_box_edge = &unwritten;
		spawn_objects_by_type(&made_box_edge, &position, &in_play_count, p_speed_value, &ignored_2, p_count, &object);
		if (made_box_edge != &unwritten)
			box_edge = address_of(made_box_edge);
	}
	spawn_ring_rows(&box_edge, &position, &in_play_count, &object);
	spawn_walls(&box_edge, &position, &ignored_2, p_count, p_cycle, &object);
	spawn_object_groups_2(&box_edge, p_count, &object);
	spawn_object_groups(&box_edge, &position, &in_play_count, p_count, &object);
	spawn_objects_by_handler(&box_edge, &ignored, &object);
	box_edge = check_zones((uint16_t)box_edge);
	check_hits(&box_edge, &position, &in_play_count, p_speed_value, &ignored_2, p_count, &ignored_3);
	box_edge = check_walls((uint16_t)box_edge);
	check_platforms(&box_edge, &position, &in_play_count, p_speed_value, &ignored_2, p_count, p_cycle, p_list_cursor, &ignored_3);
	if ((int16_t)game->color_offset_red < 0x1F)
	{
		game->you_failed_fade_red++;
		game->color_offset_red = game->you_failed_fade_red >> 2;
	}
	if ((int16_t)game->color_offset_green < 0x1F)
	{
		game->you_failed_fade_green++;
		game->color_offset_green = game->you_failed_fade_green >> 2;
	}
	if ((int16_t)game->color_offset_blue < 0x1F)
	{
		game->you_failed_fade_blue++;
		game->color_offset_blue = game->you_failed_fade_blue >> 2;
	}
	if (game->you_failed_done == 0u && (int16_t)game->color_offset_red >= 0x1F && (int16_t)game->color_offset_green >= 0x1F && (int16_t)game->color_offset_blue >= 0x1F)
		game->game_mode_timer++;
	if ((uint16_t)game->game_mode_timer == 2u)
	{
		sound_id = 0x85u;
		play_sound(sound_id, &box_edge, &position);
	}
	if (game->game_mode_timer >= 0x78)
	{
		record = you_failed_string_ADDRESS;
		queue_string_record(record, (uint16_t)box_edge, in_play_count, &position, p_speed_value);
		set_halves32(&game->mixer_sprite_control, program_halves32(&game->mixer_sprite_control) & (~0x8000u));
	}
	if (game->game_mode_timer >= 0x12C)
		game->you_failed_done = 0xFFu;
	if ((game->player_status[0] | game->player_2_status | game->player_3_status | game->player_status_spare) == 0u)
	{
		game->saved_game_mode = game->game_mode;
		game->game_mode = 7u;
		game->game_mode_timer = 0;
	}
}

/* Unused: while the service button is held (input_ports_active bit 0), player 1's button pressed sets
   game_mode 8, the debug stage select (written as the halfword game_mode_word). */
void check_stage_select_buttons(void)
{
	if ((game->input_ports_active & 1u) != 0u && (game->inputs_pressed & 0x10000u) != 0u)
		set_bytes16(&game->game_mode_word, 8u);
}

/* Game mode 8, the debug stage select (only the unused check_stage_select_buttons sets it): once, stage
   3, its texts, and video RAM from 0xE000 cleared; player 1's trackball steps stage through 0-0x11,
   drawn at text cell (24, 21); start 1 takes cleared_stages from stage_select_cleared_values[stage] and
   starts it (game_mode 2, stage_start_kind 1). */
void game_mode_stage_select(uint32_t *p_count, uint32_t *p_list_cursor)
{
	uint16_t cell = 0, value = 0;
	uint32_t attribute = 0, fill_word = 0, ignored = 0, new_stage = 0, player_number = 0, text = 0;
	video_cell_place clear_dest = {0};
	video_text_place text_position = {0};
	uint32_t stage_select_init_flags = 0;

	stage_select_init_flags = game->stage_init_flags;
	game->stage_init_flags = stage_select_init_flags | 0x40u;
	if ((stage_select_init_flags & 0x40u) == 0u)
	{
		game->stage = 3u;
		text = stage_select_mode_text_ADDRESS;
		text_position = video_text_cell(14, 20);
		print_text_here(&ignored, &text, &text_position);
		text = stage_number_text_ADDRESS;
		text_position = video_text_cell(18, 21);
		print_text_here(&ignored, &text, &text_position);
		player_number = 0u;
		reset_trackball_step(player_number);
		clear_dest = video_cell_at(0x38u, 0u, 0u);
		*p_count = 0xE00u;
		fill_word = 0u;
		do
		{
			video_tile_words(clear_dest, (uint16_t)fill_word, (uint16_t)(fill_word >> 16));
			video_cell_move(&clear_dest, 2u);
			video_tile_words(clear_dest, (uint16_t)fill_word, (uint16_t)(fill_word >> 16));
			video_cell_move(&clear_dest, 2u);
			video_tile_words(clear_dest, (uint16_t)fill_word, (uint16_t)(fill_word >> 16));
			video_cell_move(&clear_dest, 2u);
			video_tile_words(clear_dest, (uint16_t)fill_word, (uint16_t)(fill_word >> 16));
			(*p_count)--;
			video_cell_move(&clear_dest, 2u);
		} while (*p_count != 0u);
	}
	new_stage = 0u;
	read_trackball_step(&new_stage, p_list_cursor);
	if (new_stage != 0u)
	{
		new_stage = (uint16_t)(new_stage + game->stage);
		if ((int16_t)new_stage < 0)
			new_stage = 0x11u;
		if ((int16_t)new_stage > 0x11)
			new_stage = 0u;
		game->stage = new_stage;
	}
	value = game->stage;
	attribute = 0u;
	text_position = video_text_cell(24, 21);
	draw_hex_4(value, &attribute, &text_position);
	if ((game->inputs_pressed & 0x10u) == 0u)
	{
		return;
	}
	mem_write16(cleared_stages_ADDRESS, stage_select_cleared_values[game->stage]);
	game->game_mode = 2u;
	game->stage_init_flags &= ~0x40u;
	game->stage_start_kind = 1u;
	text = stage_select_mode_text_ADDRESS;
	text_position = video_text_cell(14, 20);
	cell = 0u;
	erase_text_here(cell, &text, &text_position);
	text = stage_number_text_ADDRESS;
	text_position = video_text_cell(18, 21);
	erase_text_here(cell, &text, &text_position);
	*p_list_cursor = stage_number_text_ADDRESS;
	text_position = video_text_cell(24, 21);
	erase_text_here(cell, p_list_cursor, &text_position);
}

/* Game mode 9, which no code or stage event sets: only the scroll, the tile layers,
   continue_to_next_stage_slot and the nearby floor blocks; nothing changes the mode. */
void game_mode_event_09(uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&ignored, &speed, p_speed_value, &ignored_2, &made_count, &made_cycle, p_list_cursor, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored_3, &ignored, &ignored_4, p_speed_value, &ignored_2, p_count, p_cycle, p_list_cursor, &object);
	continue_to_next_stage_slot(&ignored_3, p_list_cursor, &ignored_5);
	find_nearby_floor_blocks(&ignored_3, &ignored_4, p_speed_value, &ignored_2, p_count, p_list_cursor, &ignored_5);
}

/* Game modes 0xA and 0xB (only 0xA is ever set: stage 5's event at scroll 0x100): with a player left,
   stage 5's switch event (update_stage_05_event); with none, game_mode 7 at once, game_mode saved. */
void game_mode_event_0A(uint16_t pressed, uint32_t position, uint32_t speed, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	game->current_game_mode = 0xAu;
	if ((game->player_status[0] | game->player_2_status | game->player_3_status | game->player_status_spare) != 0u)
	{
		update_stage_05_event(position, speed, object, p_speed_value, p_count, p_cycle, p_list_cursor, &r14);
		return;
	}
	game->saved_game_mode = game->game_mode;
	game->game_mode = 7u;
	game->game_mode_timer = 0;
	run_game_mode(pressed, position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
}

/* Game mode 0xC, stage 4's event at scroll 0: by scene_step event_0c_start (also for step 4),
   event_0c_first_quake, event_0c_second_quake, event_0c_finish; then the scroll, tiles, restart point
   and the hit, wall and platform checks (no spawners). */
void game_mode_event_0C(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	game->current_game_mode = 0xCu;
	switch (game->scene_step)
	{
	case 0:
		event_0c_start(&position, &speed, &object);
		break;
	case 1:
		position = event_0c_first_quake(position);
		break;
	case 2:
		event_0c_second_quake(&position, p_count, p_cycle, &object);
		break;
	case 3:
		event_0c_finish();
		break;
	case 4:
		event_0c_start(&position, &speed, &object);
		break;
	}
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &speed, p_speed_value, &ignored, &made_count, &made_cycle, &ignored_2, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored_3, &position, &ignored_4, p_speed_value, &ignored, p_count, p_cycle, &ignored_2, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	check_hits(&ignored_3, &position, &ignored_4, p_speed_value, &ignored, p_count, &ignored_5);
	check_walls((uint16_t)ignored_3);
	check_platforms(&ignored_3, &ignored_6, &ignored_4, p_speed_value, &ignored, p_count, p_cycle, p_list_cursor, &ignored_5);
}

/* Game mode 0xD, stage 8's event at scroll 0: the players frozen (players_frozen, event_0d_active) for
   0xB4 frames (scene_timer), then the scroll runs at speed 0x1C; with the stage frame going on (no
   zones), at scroll_position 0xA00 game_mode 3, the players free and scroll mode 7. */
void game_mode_event_0D(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint16_t event_0d_timer = 0;

	game->current_game_mode = 0xDu;
	switch (game->scene_step)
	{
	case 0:
	case 3:
		game->scene_timer = 0xB4;
		game->event_0d_active = 0xFFu;
		game->players_frozen = 0xFFu;
		game->scene_step++;
		break;
	case 1:
	case 2:
		break;
	}
	if (game->scene_step == 2u)
	{
		game->scroll_mode = 0u;
		game->scroll_speed = 0x1Cu;
	}
	else
	{
		event_0d_timer = game->scene_timer;
		game->scene_timer = event_0d_timer - 1u;
		if ((int16_t)event_0d_timer <= 1)
		{
			game->scene_step++;
			game->scroll_mode = 0u;
			game->scroll_speed = 0x1Cu;
		}
	}
	find_nearby_floor_blocks(&ignored, &speed, p_speed_value, &ignored_2, p_count, &ignored_3, &object);
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &speed, p_speed_value, &ignored_2, &made_count, &made_cycle, &ignored_3, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored, &position, &speed, p_speed_value, &ignored_2, p_count, p_cycle, &ignored_3, &object);
	spawn_objects_by_type(&ignored_object, &position, &speed, p_speed_value, &ignored_2, p_count, &object);
	spawn_ring_rows(&ignored, &position, &ignored_4, &object);
	spawn_walls(&ignored, &position, &ignored_2, p_count, p_cycle, &object);
	spawn_object_groups_2(&ignored, p_count, &object);
	spawn_object_groups(&ignored, &position, &ignored_4, p_count, &object);
	spawn_objects_by_handler(&ignored, &ignored_3, &object);
	check_hits(&ignored, &position, &ignored_4, p_speed_value, &ignored_2, p_count, &ignored_5);
	check_walls((uint16_t)ignored);
	check_platforms(&ignored, &ignored_6, &ignored_4, p_speed_value, &ignored_2, p_count, p_cycle, p_list_cursor, &ignored_5);
	if (game->scroll_position >= 0xA00u)
	{
		game->game_mode = 3u;
		game->event_0d_active = 0u;
		game->players_frozen = 0u;
		game->scroll_mode = 7u;
	}
}

/* Game mode 0x1A, stage 8's event at scroll 0x3100: set up on scene_step 0, then each
   event_1a_scroll_script entry gives the scroll its mode and speed once scroll_position reaches its
   position (an 0xFFFF one: once seesaw_launched is set and scene_timer runs out). The stage frame; game
   over with no player left; at scroll 0x6080 game_mode 3, scroll mode 7, speed 5. */
void game_mode_event_1A(uint16_t pressed, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint16_t event_1a_timer = 0;

	game->current_game_mode = 0x1Au;
	if (game->scene_step == 0u)
	{
		game->scene_step++;
		game->players[0].sequence_step = 0u;
		game->players[1].sequence_step = 0u;
		game->players[2].sequence_step = 0u;
		game->event_1a_scroll_mode = event_1a_first_scroll_mode;
		game->event_1a_scroll_speed = event_1a_first_scroll_speed;
		game->seesaw_launched = 0u;
		game->scene_timer = 0x1E;
		game->scene_object = OBJECT_NONE;
		object = event_1a_scroll_script_step_1_ADDRESS;
	}
	game->next_stage_slot_request = 0u;
	update_player_summary(&in_play_count, p_count, p_list_cursor, &object);
	if ((game->player_status[0] | game->player_2_status | game->player_3_status | game->player_status_spare) == 0u)
	{
		game->saved_game_mode = game->game_mode;
		game->game_mode = 7u;
		game->game_mode_timer = 0;
		run_game_mode(pressed, position, in_play_count, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	object = event_1a_scroll_script_ADDRESS + game->scene_step * 3u * 2u;
	if (game->scroll_position < EVENT_1A_SCROLL_STEP(object)->position)
	{
		if ((int16_t)EVENT_1A_SCROLL_STEP(object)->position < 0 && game->seesaw_launched != 0u)
		{
			event_1a_timer = game->scene_timer;
			game->scene_timer = event_1a_timer - 1u;
			if ((int16_t)event_1a_timer <= 1)
			{
				game->scene_timer = 0;
				object += 2u;
				game->event_1a_scroll_mode = EVENT_1A_SCROLL_STEP(object - 0x2u)->mode;
				object += 2u;
				game->event_1a_scroll_speed = EVENT_1A_SCROLL_STEP(object - 0x4u)->speed;
				game->scene_step++;
				object += 2u;
			}
		}
	}
	else
	{
		object += 2u;
		game->event_1a_scroll_mode = EVENT_1A_SCROLL_STEP(object - 0x2u)->mode;
		object += 2u;
		game->event_1a_scroll_speed = EVENT_1A_SCROLL_STEP(object - 0x4u)->speed;
		game->scene_step++;
		object += 2u;
	}
	game->scroll_mode = game->event_1a_scroll_mode;
	game->scroll_speed = game->event_1a_scroll_speed;
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &in_play_count, p_speed_value, &ignored, &made_count, &made_cycle, &ignored_2, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored_3, &position, &in_play_count, p_speed_value, &ignored, p_count, p_cycle, &ignored_2, &object);
	find_nearby_floor_blocks(&ignored_3, &in_play_count, p_speed_value, &ignored, p_count, &ignored_2, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_objects_by_type(&ignored_object, &position, &in_play_count, p_speed_value, &ignored, p_count, &object);
	spawn_ring_rows(&ignored_3, &position, &ignored_4, &object);
	spawn_walls(&ignored_3, &position, &ignored, p_count, p_cycle, &object);
	spawn_object_groups_2(&ignored_3, p_count, &object);
	spawn_object_groups(&ignored_3, &position, &ignored_4, p_count, &object);
	spawn_objects_by_handler(&ignored_3, &ignored_2, &object);
	check_zones((uint16_t)ignored_3);
	check_hits(&ignored_3, &position, &ignored_4, p_speed_value, &ignored, p_count, &ignored_5);
	check_walls((uint16_t)ignored_3);
	check_platforms(&ignored_3, &ignored_6, &ignored_4, p_speed_value, &ignored, p_count, p_cycle, p_list_cursor, &ignored_5);
	if (game->scroll_position >= 0x6080u)
	{
		game->game_mode = 3u;
		game->scroll_speed_low = 5;
		game->scroll_mode_low = 7u;
	}
}

/* Game mode 0xF, which no code or stage event sets: by scene_step event_0f_start (also for step 3),
   event_0f_stop_scroll, event_0f_show_messages; then the scroll, tiles, restart point, spawn_walls and
   the hit, wall and platform checks. */
void game_mode_event_0F(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	game->current_game_mode = 0xFu;
	switch (game->scene_step)
	{
	case 0:
		event_0f_start();
		break;
	case 1:
		event_0f_stop_scroll();
		break;
	case 2:
		event_0f_show_messages(p_count, &object);
		break;
	case 3:
		event_0f_start();
		break;
	}
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &speed, p_speed_value, &ignored, &made_count, &made_cycle, &ignored_2, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored_3, &position, &ignored_4, p_speed_value, &ignored, p_count, p_cycle, &ignored_2, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_walls(&ignored_3, &position, &ignored, p_count, p_cycle, &object);
	check_hits(&ignored_3, &position, &ignored_4, p_speed_value, &ignored, p_count, &ignored_5);
	check_walls((uint16_t)ignored_3);
	check_platforms(&ignored_3, &ignored_6, &ignored_4, p_speed_value, &ignored, p_count, p_cycle, p_list_cursor, &ignored_5);
}

/* Game mode 0x10, stage 6's opening scene (the first of a game): by scene_step, the opening objects and
   update_stage_06_background for 0x1A4 frames (background step 3 at 0x168; the colour offsets down 1
   every 8 frames from 0xF0 to 0x12B), then background step 5, the offsets reset and 0x12C frames of
   lightning (spawn_stage_06_lightning); then game_mode 2. */
void game_mode_event_10(uint32_t random_value, uint32_t object, uint32_t *p_rolls_left, uint32_t *p_words_left, uint32_t *p_list_cursor)
{
	uint32_t ignored = 0, ignored_2 = 0;

	game->current_game_mode = 0x10u;
	switch (game->scene_step)
	{
	case 0:
	case 4:
		game->scene_step++;
		game->scene_timer = 0;
		game->scene_timer++;
		spawn_objects_by_handler(&ignored, p_list_cursor, &object);
		if ((uint16_t)game->scene_timer == 0x168u)
			game->stage_06_background_step = 3u;
		update_stage_06_background(random_value, object, p_rolls_left, p_words_left, p_list_cursor);
		if (game->scene_timer >= 0xF0 && game->scene_timer <= 0x12B && (game->scene_timer & 7u) == 0u)
		{
			set_halves32(&game->mixer_sprite_control, program_halves32(&game->mixer_sprite_control) | (0x8000u));
			game->color_offset_red--;
			game->color_offset_green--;
			game->color_offset_blue--;
		}
		if (game->scene_timer >= 0x1A4)
		{
			game->scene_step++;
			game->stage_06_background_step = 5u;
		}
		break;
	case 1:
		game->scene_timer++;
		spawn_objects_by_handler(&ignored, p_list_cursor, &object);
		if ((uint16_t)game->scene_timer == 0x168u)
			game->stage_06_background_step = 3u;
		update_stage_06_background(random_value, object, p_rolls_left, p_words_left, p_list_cursor);
		if (game->scene_timer >= 0xF0 && game->scene_timer <= 0x12B && (game->scene_timer & 7u) == 0u)
		{
			set_halves32(&game->mixer_sprite_control, program_halves32(&game->mixer_sprite_control) | (0x8000u));
			game->color_offset_red--;
			game->color_offset_green--;
			game->color_offset_blue--;
		}
		if (game->scene_timer >= 0x1A4)
		{
			game->scene_step++;
			game->stage_06_background_step = 5u;
		}
		return;
	case 2:
		game->scene_step++;
		game->scene_timer = 0;
		set_halves32(&game->mixer_sprite_control, program_halves32(&game->mixer_sprite_control) & (~0x8000u));
		game->color_offset_red = 0u;
		game->color_offset_green = 0u;
		game->color_offset_blue = 0u;
		game->scene_timer++;
		spawn_objects_by_handler(&ignored, &ignored_2, &object);
		spawn_stage_06_lightning(p_list_cursor, &object);
		update_stage_06_background(random_value, object, p_rolls_left, p_words_left, p_list_cursor);
		if (game->scene_timer >= 0x12C)
			game->game_mode = 2u;
		break;
	case 3:
		game->scene_timer++;
		spawn_objects_by_handler(&ignored, &ignored_2, &object);
		spawn_stage_06_lightning(p_list_cursor, &object);
		update_stage_06_background(random_value, object, p_rolls_left, p_words_left, p_list_cursor);
		if (game->scene_timer >= 0x12C)
			game->game_mode = 2u;
		return;
	}
}

/* Game mode 0x12, stage 9's event at scroll 0x4C00: event_12_stage_frame until scroll_position 0x80B1,
   where the scroll stops (scroll_mode 1) until every player is out of play or done drifting
   (drift_done); then a sign (kind 0xF at 0x644, 0x149E), event_12_fast_scroll cleared, scroll mode 7 and
   game_mode 3, run at once. */
void game_mode_event_12(uint32_t pressed, uint32_t position, uint32_t done_count, uint16_t next_scroll_position, struct player *object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	uint16_t kind = 0, x = 0, y = 0;
	uint8_t event_12_status = 0;

	game->current_game_mode = 0x12u;
	if (game->scroll_position < 0x80B1u)
	{
		if (game->scroll_position < 0x80B1u)
		{
			event_12_stage_frame((uint16_t)pressed, position, done_count, next_scroll_position, address_of(object), p_speed_value, p_count, p_cycle, p_list_cursor);
			return;
		}
		game->scroll_mode = 1u;
		event_12_stage_frame((uint16_t)pressed, position, done_count, next_scroll_position, address_of(object), p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	done_count &= ~0xFFu;
	object = &game->players[0];
	*p_list_cursor = player_status_ADDRESS;
	*p_count = 3u;
	do
	{
		event_12_status = mem_read8(*p_list_cursor);
		(*p_list_cursor)++;
		if (event_12_status != 0xFFu || object->drift_done != 0u)
		{
			done_count = (done_count & ~0xFFu) | (uint8_t)(done_count + 1u);
		}
		object = object + 1;
		(*p_count)--;
	} while (*p_count != 0u);
	if ((uint8_t)done_count != 3u)
	{
		if (game->scroll_position < 0x80B1u)
		{
			event_12_stage_frame((uint16_t)pressed, position, done_count, next_scroll_position, address_of(object), p_speed_value, p_count, p_cycle, p_list_cursor);
			return;
		}
		game->scroll_mode = 1u;
		event_12_stage_frame((uint16_t)pressed, position, done_count, next_scroll_position, address_of(object), p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	x = 0x644u;
	y = 0x149Eu;
	kind = 0xFu;
	*p_count = (*p_count & ~0xFFFFu) | 0x168u;
	{
		uint32_t result_object = address_of(object);
		spawn_sign(x, y, kind, (uint16_t)*p_count, &pressed, &result_object);
		object = pointer_if_any(result_object);
	}
	game->event_12_fast_scroll = 0u;
	game->scroll_mode = 7u;
	game->game_mode = 3u;
	run_game_mode((uint16_t)pressed, position, done_count, x, address_of(object), p_speed_value, p_count, p_cycle, p_list_cursor);
}

/* Game mode 0x13, stage 9's event at scroll 0: the scroll held (scroll_mode 1) for 0x78 frames
   (scene_timer) while update_screen_wipe opens the screen, then scroll mode 0; event_12_stage_frame
   every frame, and from scroll_position 0x16AC game_mode 3, run at once. */
void game_mode_event_13(uint16_t pressed, uint32_t position, uint32_t in_play_count, uint32_t edges_done, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	uint32_t clip_bottom = 0, clip_right = 0, clip_top = 0;
	uint16_t event_13_timer = 0;

	game->current_game_mode = 0x13u;
	switch (game->scene_step)
	{
	case 0:
	case 3:
		game->scene_step++;
		game->scene_timer = 0x78;
		break;
	case 1:
		break;
	case 2:
		if (game->scroll_position < 0x16ACu)
		{
			event_12_stage_frame(pressed, position, in_play_count, (uint16_t)edges_done, object, p_speed_value, p_count, p_cycle, p_list_cursor);
			return;
		}
		game->game_mode = 3u;
		run_game_mode(pressed, position, in_play_count, (uint16_t)edges_done, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	game->scroll_mode = 1u;
	event_13_timer = game->scene_timer;
	game->scene_timer = event_13_timer - 1u;
	if ((int16_t)event_13_timer <= 1)
	{
		game->scene_step++;
		game->scroll_mode = 0u;
	}
	update_screen_wipe(&clip_right, &clip_top, &clip_bottom, &edges_done);
	event_12_stage_frame((uint16_t)clip_right, clip_top, clip_bottom, (uint16_t)edges_done, object, p_speed_value, p_count, p_cycle, p_list_cursor);
}

/* Game mode 0x14, stage 9's event at scroll 0x1800, the scroll stopped: once a player is in play and
   none in state 0x25 has yet to bounce (sequence_bounced), it spawns an icicle dropper and Eggman's
   speech, and 0x12C frames later scroll mode 7 and game_mode 3; a sign (kind 0xE) at scene_timer 0x3C.
   The stage frame; game over with no player left. */
void game_mode_event_14(uint32_t pressed, uint32_t position, uint32_t unbounced_count, uint16_t x, struct object *object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	uint8_t playing_count = 0;
	uint16_t kind = 0, y = 0;
	uint32_t object_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	struct object *ignored_object = NULL;
	uint8_t event_14_status = 0;
	uint16_t event_14_timer = 0;

	game->current_game_mode = 0x14u;
	switch (game->scene_step)
	{
	case 0:
	case 3:
		game->scene_step++;
		break;
	case 1:
		unbounced_count &= ~0xFFu;
		playing_count = 3u;
		*p_list_cursor = PLAYER_BLOCK(1);
		object = pointer_to(player_status_ADDRESS);
		*p_count = 3u;
		do
		{
			event_14_status = mem_read8(address_of(object));
			object = pointer_to(address_of(object) + 1u);
			if (event_14_status == 0xFFu)
			{
				if (PLAYER(*p_list_cursor)->state == 0x25u && PLAYER(*p_list_cursor)->sequence_bounced == 0u)
					unbounced_count = (unbounced_count & ~0xFFu) | (uint8_t)(unbounced_count + 1u);
			}
			else
				playing_count--;
			*p_list_cursor += 0x200u;
			(*p_count)--;
		} while (*p_count != 0u);
		if (playing_count != 0u && (uint8_t)unbounced_count == 0u && game->free_object_stack >= 2)
		{
			game->scene_step++;
			allocate_object_outside_loop(&ignored, &object);
			object->sprite_frame = 0u;
			object_set_handler(object, FUNCTION_icicle_dropper_start);
			allocate_object_outside_loop(&ignored, &object);
			object->sprite_frame = 2u;
			object_set_handler(object, FUNCTION_eggman_speech_start);
			game->scene_timer = 0x12C;
			event_14_timer = game->scene_timer;
			game->scene_timer = event_14_timer - 1u;
			if ((int16_t)event_14_timer <= 1)
			{
				game->scroll_mode = 7u;
				game->game_mode = 3u;
				run_game_mode((uint16_t)pressed, position, unbounced_count, x, address_of(object), p_speed_value, p_count, p_cycle, p_list_cursor);
				return;
			}
		}
		break;
	case 2:
		event_14_timer = game->scene_timer;
		game->scene_timer = event_14_timer - 1u;
		if ((int16_t)event_14_timer <= 1)
		{
			game->scroll_mode = 7u;
			game->game_mode = 3u;
			run_game_mode((uint16_t)pressed, position, unbounced_count, x, address_of(object), p_speed_value, p_count, p_cycle, p_list_cursor);
			return;
		}
		break;
	}
	if ((uint16_t)game->scene_timer == 0x3Cu)
	{
		x = 0xFDEFu;
		y = 0xAF0u;
		kind = 0xEu;
		*p_count = (*p_count & ~0xFFFFu) | 0x28u;
		{
			uint32_t result_object = address_of(object);
			spawn_sign(x, y, kind, (uint16_t)*p_count, &pressed, &result_object);
			object = pointer_if_any(result_object);
		}
	}
	object_2 = address_of(object);
	update_player_summary(&unbounced_count, p_count, p_list_cursor, &object_2);
	game->scroll_mode = 1u;
	if ((game->player_status[0] | game->player_2_status | game->player_3_status | game->player_status_spare) == 0u)
	{
		game->saved_game_mode = game->game_mode;
		game->game_mode = 7u;
		game->game_mode_timer = 0;
		run_game_mode((uint16_t)pressed, position, unbounced_count, x, object_2, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &unbounced_count, p_speed_value, &ignored_2, &made_count, &made_cycle, &ignored_3, &object_2, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored_4, &position, &unbounced_count, p_speed_value, &ignored_2, p_count, p_cycle, &ignored_3, &object_2);
	find_nearby_floor_blocks(&ignored_4, &unbounced_count, p_speed_value, &ignored_2, p_count, &ignored_3, &object_2);
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_objects_by_type(&ignored_object, &position, &unbounced_count, p_speed_value, &ignored_2, p_count, &object_2);
	spawn_ring_rows(&ignored_4, &position, &ignored_5, &object_2);
	spawn_walls(&ignored_4, &position, &ignored_2, p_count, p_cycle, &object_2);
	spawn_object_groups_2(&ignored_4, p_count, &object_2);
	spawn_object_groups(&ignored_4, &position, &ignored_5, p_count, &object_2);
	spawn_objects_by_handler(&ignored_4, &ignored_3, &object_2);
	check_zones((uint16_t)ignored_4);
	check_hits(&ignored_4, &position, &ignored_5, p_speed_value, &ignored_2, p_count, &ignored_6);
	check_walls((uint16_t)ignored_4);
	check_platforms(&ignored_4, &ignored_7, &ignored_5, p_speed_value, &ignored_2, p_count, p_cycle, p_list_cursor, &ignored_6);
}

/* Game mode 0x15, stage 3's event at scroll 0xA360: the stage frame with the scroll stopped (scroll_mode
   1) until check_stage_clear changes game_mode (run at once); game over with no player left. */
void game_mode_event_15(uint16_t pressed, uint32_t position, uint32_t speed, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	game->current_game_mode = 0x15u;
	game->next_stage_slot_request = 0u;
	if ((game->player_status[0] | game->player_2_status | game->player_3_status | game->player_status_spare) == 0u)
	{
		game->saved_game_mode = game->game_mode;
		game->game_mode = 7u;
		game->game_mode_timer = 0;
		run_game_mode(pressed, position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	check_stage_clear(p_count, p_list_cursor, &object);
	if (game->game_mode != 0x15u)
	{
		run_game_mode(pressed, position, speed, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	game->scroll_mode = 1u;
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &speed, p_speed_value, &ignored, &made_count, &made_cycle, &ignored_2, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored_3, &position, &speed, p_speed_value, &ignored, p_count, p_cycle, &ignored_2, &object);
	find_nearby_floor_blocks(&ignored_3, &speed, p_speed_value, &ignored, p_count, &ignored_2, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_objects_by_type(&ignored_object, &position, &speed, p_speed_value, &ignored, p_count, &object);
	spawn_ring_rows(&ignored_3, &position, &ignored_4, &object);
	spawn_walls(&ignored_3, &position, &ignored, p_count, p_cycle, &object);
	spawn_object_groups_2(&ignored_3, p_count, &object);
	spawn_object_groups(&ignored_3, &position, &ignored_4, p_count, &object);
	spawn_objects_by_handler(&ignored_3, &ignored_2, &object);
	check_zones((uint16_t)ignored_3);
	check_hits(&ignored_3, &position, &ignored_4, p_speed_value, &ignored, p_count, &ignored_5);
	check_walls((uint16_t)ignored_3);
	check_platforms(&ignored_3, &ignored_6, &ignored_4, p_speed_value, &ignored, p_count, p_cycle, p_list_cursor, &ignored_5);
}

/* Game mode 0x16, stage 3's event at scroll 0x1B80 and 0x8610: the stage frame without the scroll or
   tile updates until scroll_resume_request is set, then scroll mode 7 and game_mode 3; game over with no
   player left. */
void game_mode_event_16(uint16_t box_edge, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	game->current_game_mode = 0x16u;
	update_player_summary(&in_play_count, p_count, p_list_cursor, &object);
	if ((game->player_status[0] | game->player_2_status | game->player_3_status | game->player_status_spare) == 0u)
	{
		game->saved_game_mode = game->game_mode;
		game->game_mode = 7u;
		game->game_mode_timer = 0;
		run_game_mode(box_edge, position, in_play_count, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	find_nearby_floor_blocks(&ignored, &in_play_count, p_speed_value, &ignored_2, p_count, &ignored_3, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_objects_by_type(&ignored_object, &position, &in_play_count, p_speed_value, &ignored_2, p_count, &object);
	spawn_ring_rows(&ignored, &position, &ignored_4, &object);
	spawn_walls(&ignored, &position, &ignored_2, p_count, p_cycle, &object);
	spawn_object_groups_2(&ignored, p_count, &object);
	spawn_object_groups(&ignored, &position, &ignored_4, p_count, &object);
	spawn_objects_by_handler(&ignored, &ignored_3, &object);
	check_zones((uint16_t)ignored);
	check_hits(&ignored, &position, &ignored_4, p_speed_value, &ignored_2, p_count, &ignored_5);
	check_walls((uint16_t)ignored);
	check_platforms(&ignored, &ignored_6, &ignored_4, p_speed_value, &ignored_2, p_count, p_cycle, p_list_cursor, &ignored_5);
	if (game->scroll_resume_request != 0u)
	{
		game->scroll_resume_request = 0u;
		game->scroll_mode = 7u;
		game->game_mode = 3u;
	}
}

/* Game mode 0x18, the last stage's (0x11) event at scroll 0: the ending (update_ending). */
void game_mode_event_18(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	game->current_game_mode = 0x18u;
	update_ending(position, speed, object, p_speed_value, p_count, p_cycle, p_list_cursor);
}

/* Game mode 0x19, stage 0x10's event at scroll 0xC80: update_player_summary (game over with no player
   left); a player in play whose x passes 0x17C sets barred_gate_closing; then
   event_19_check_rope_bridge. */
void game_mode_event_19(uint16_t pressed, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	uint32_t status_cursor = 0;
	struct object *player_object = NULL;
	struct player *player_block = NULL;
	uint8_t event_19_status = 0;

	game->current_game_mode = 0x19u;
	game->current_game_mode = 0x19u;
	game->next_stage_slot_request = 0u;
	update_player_summary(&in_play_count, p_count, p_list_cursor, &object);
	if ((game->player_status[0] | game->player_2_status | game->player_3_status | game->player_status_spare) == 0u)
	{
		game->saved_game_mode = game->game_mode;
		game->game_mode = 7u;
		game->game_mode_timer = 0;
		run_game_mode(pressed, position, in_play_count, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	status_cursor = player_status_ADDRESS;
	player_object = pointer_to(player_status_ADDRESS);
	player_block = &game->players[0];
	*p_count = 3u;
	do
	{
		event_19_status = mem_read8(status_cursor);
		status_cursor++;
		if (event_19_status == 0xFFu)
		{
			player_object = player_linked_object(player_block);
			if (player_object->x_int > 0x17C)
			{
				game->barred_gate_closing = 0xFFu;
				event_19_check_rope_bridge(position, in_play_count, address_of(player_block), p_speed_value, p_count, p_cycle, p_list_cursor);
				return;
			}
		}
		(*p_count)--;
		player_block = player_block + 1;
	} while (*p_count != 0u);
	event_19_check_rope_bridge(position, in_play_count, address_of(player_block), p_speed_value, p_count, p_cycle, p_list_cursor);
}

/* Game mode 0x1C, stage 8's riding event at scroll 0x7A8D: by scene_step event_1c_follow (steps 0, 1 and
   4), event_1c_stop, event_1c_scroll; the stage frame; game over with no player left; at scroll_position
   0x84A0 game_mode 3 at scroll speed 5, and bridge_0_plank_count 0. */
void game_mode_event_1C(uint16_t pressed, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	game->current_game_mode = 0x1Cu;
	if (game->scene_step == 0u)
	{
		game->scene_step = 1u;
		game->event_1c_riding = 0u;
	}
	game->next_stage_slot_request = 0u;
	update_player_summary(&in_play_count, p_count, p_list_cursor, &object);
	if ((game->player_status[0] | game->player_2_status | game->player_3_status | game->player_status_spare) == 0u)
	{
		game->saved_game_mode = game->game_mode;
		game->game_mode = 7u;
		game->game_mode_timer = 0;
		run_game_mode(pressed, position, in_play_count, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	switch (game->scene_step)
	{
	case 0:
		event_1c_follow();
		break;
	case 1:
		event_1c_follow();
		break;
	case 2:
		event_1c_stop();
		break;
	case 3:
		event_1c_scroll();
		break;
	case 4:
		event_1c_follow();
		break;
	}
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &in_play_count, p_speed_value, &ignored, &made_count, &made_cycle, &ignored_2, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored_3, &position, &in_play_count, p_speed_value, &ignored, p_count, p_cycle, &ignored_2, &object);
	find_nearby_floor_blocks(&ignored_3, &in_play_count, p_speed_value, &ignored, p_count, &ignored_2, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_objects_by_type(&ignored_object, &position, &in_play_count, p_speed_value, &ignored, p_count, &object);
	spawn_ring_rows(&ignored_3, &position, &ignored_4, &object);
	spawn_walls(&ignored_3, &position, &ignored, p_count, p_cycle, &object);
	spawn_object_groups_2(&ignored_3, p_count, &object);
	spawn_object_groups(&ignored_3, &position, &ignored_4, p_count, &object);
	spawn_objects_by_handler(&ignored_3, &ignored_2, &object);
	check_zones((uint16_t)ignored_3);
	check_hits(&ignored_3, &position, &ignored_4, p_speed_value, &ignored, p_count, &ignored_5);
	check_walls((uint16_t)ignored_3);
	check_platforms(&ignored_3, &ignored_6, &ignored_4, p_speed_value, &ignored, p_count, p_cycle, p_list_cursor, &ignored_5);
	if (game->scroll_position >= 0x84A0u)
	{
		game->game_mode = 3u;
		game->scroll_speed_low = 5;
		game->bridge_0_plank_count = 0u;
	}
}

/* Game mode 0x1F, stage 0xB's escape at scroll 0xF00: start_escape_countdown once; the stage frame after
   check_stage_clear (game over with no player left); with escape_started the alarm (flash, shake, sounds
   0xF and 0x7C, 0x7C again at 0x30C); the countdown runs until all have finished (the swap loop marks
   player 1's byte for player 3); at escape_seconds 0 YOU FAILED (0x20). */
void game_mode_event_1F(uint16_t pressed, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint32_t list_cursor = *p_list_cursor;
	uint8_t sound_id = 0;
	uint32_t exit_status_cursor = 0, finished_flags = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	game->current_game_mode = 0x1Fu;
	if (game->scene_step == 0u)
	{
		game->scene_step = 0xFFu;
		game->unused_escape_byte = 0u;
		game->escape_alarm_timer = 0u;
		start_escape_countdown(&position, p_count, &object);
	}
	game->next_stage_slot_request = 0u;
	update_player_summary(&in_play_count, p_count, &list_cursor, &object);
	if ((game->player_status[0] | game->player_2_status | game->player_3_status | game->player_status_spare) == 0u)
	{
		game->saved_game_mode = game->game_mode;
		game->game_mode = 7u;
		game->game_mode_timer = 0;
		*p_list_cursor = list_cursor;
		run_game_mode(pressed, position, in_play_count, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	check_stage_clear(p_count, &list_cursor, &object);
	if (game->game_mode != 0x1Fu)
	{
		*p_list_cursor = list_cursor;
		run_game_mode(pressed, position, in_play_count, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &in_play_count, p_speed_value, &ignored, &made_count, &made_cycle, &ignored_2, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored_3, &position, &in_play_count, p_speed_value, &ignored, p_count, p_cycle, &ignored_2, &object);
	find_nearby_floor_blocks(&ignored_3, &in_play_count, p_speed_value, &ignored, p_count, &ignored_2, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_objects_by_type(&ignored_object, &position, &in_play_count, p_speed_value, &ignored, p_count, &object);
	spawn_ring_rows(&ignored_3, &position, &ignored_4, &object);
	spawn_walls(&ignored_3, &position, &ignored, p_count, p_cycle, &object);
	spawn_object_groups_2(&ignored_3, p_count, &object);
	spawn_object_groups(&ignored_3, &position, &ignored_4, p_count, &object);
	spawn_objects_by_handler(&ignored_3, &ignored_2, &object);
	check_zones((uint16_t)ignored_3);
	check_hits(&ignored_3, &position, &ignored_4, p_speed_value, &ignored, p_count, &object);
	check_walls((uint16_t)ignored_3);
	check_platforms(&ignored_3, &ignored_5, &ignored_4, p_speed_value, &ignored, p_count, p_cycle, &finished_flags, &object);
	if (game->escape_started != 0u)
	{
		game->escape_alarm_timer++;
		if (game->escape_alarm_timer == 0x30Cu)
		{
			sound_id = 0x7Cu;
			play_sound(sound_id, &ignored_3, &ignored_5);
		}
		else if (game->escape_alarm_timer == 1u)
		{
			start_escape_alarm_flash(object);
			game->camera_shake_active = 1u;
			sound_id = 0xFu;
			play_sound(sound_id, &ignored_3, &ignored_5);
			sound_id = 0x7Cu;
			play_sound(sound_id, &ignored_3, &ignored_5);
		}
	}
	if (game->stage_exit_started == 0u)
	{
		if (game->no_player_in_play == 0u)
			update_escape_countdown();
	}
	else
	{
		exit_status_cursor = player_status_ADDRESS;
		finished_flags = (game->players_finished[0] | ((uint32_t)game->players_finished[1] << 8u) | ((uint32_t)game->players_finished[2] << 16u) | ((uint32_t)game->goal_unlocked << 24u));
		*p_count = (*p_count & ~0xFFu) | 3u;
		do
		{
			if ((int8_t)mem_read8(exit_status_cursor) >= 0)
				finished_flags = (finished_flags & ~0xFFu) | 0xFFu;
			finished_flags = (finished_flags & ~0xFFFFu) | (uint16_t)((finished_flags << 8) | ((uint16_t)finished_flags >> 8));
			exit_status_cursor++;
			(*p_count)--;
		} while (*p_count != 0u);
		if (finished_flags != 0xFFFFFFFFu)
		{
			if (game->no_player_in_play == 0u)
				update_escape_countdown();
		}
	}
	if (game->escape_seconds == 0u)
	{
		game->game_mode = 0x20u;
		game->game_mode_timer = 0;
	}
	*p_list_cursor = finished_flags;
}

/* The CLEARED banner, not drawn yet: once stage_name_shown is set it is revealed
   (stage_clear_banner_reveal). */
void cleared_banner_wait(void)
{
	if (game->stage_name_shown != 0u)
		object_set_handler(current_object, FUNCTION_stage_clear_banner_reveal);
}

/* Reveals a stage clear banner a step at a time (its animation), a sparkle 0x10 further along at each
   step (spawn_banner_sparkle, sparkle_offset); at the last step it holds (stage_clear_banner_hold) and
   sets stage_name_shown, or cleared_shown for the CLEARED banner (flags bit 0). */
void stage_clear_banner_reveal(void)
{
	uint16_t sparkle_offset = 0;
	uint32_t at_last_step = 0, ignored = 0, ignored_2 = 0;

	if ((uint8_t)current_object->animation_timer == current_object->animation_speed)
	{
		sparkle_offset = current_object->stage_clear_banner.sparkle_offset;
		spawn_banner_sparkle(sparkle_offset);
		current_object->stage_clear_banner.sparkle_offset += 0x10u;
	}
	animate(&ignored, &ignored_2, &at_last_step);
	if ((uint8_t)at_last_step == 0u)
	{
		stage_clear_banner_hold();
		return;
	}
	object_set_handler(current_object, FUNCTION_stage_clear_banner_hold);
	if ((current_object->flags & 1u) != 0u)
	{
		game->cleared_shown = 0xFFu;
		stage_clear_banner_hold();
		return;
	}
	game->stage_name_shown = 0xFFu;
	stage_clear_banner_hold();
}

/* A shown stage clear banner: queued at depth 0xFF until banner_break; then sound 0x1B and it splits
   into letters (banner_letter_spin): itself and new objects, as many as its animation's first word
   (banner_letters_left), 0x10 apart from 8 past its x, each with its number in kind, odd ones y-flipped
   (temp_1 is banner_letters_left). */
void stage_clear_banner_hold(void)
{
	uint8_t sound_id = 0;
	uint32_t depth = 0, free_count = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL, *ignored_object = NULL;
	uint16_t letters_left = 0;

	if (game->banner_break == 0u)
	{
		if ((int8_t)current_object->animation_frame < 0)
			return;
		depth = 0xFFu;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	sound_id = 0x1Bu;
	play_sound(sound_id, &ignored, &ignored_2);
	game->banner_letters_left = object_animation(current_object)->last_frame;
	game->banner_letter_offset_x = 8u;
	object = current_object;
	do
	{
		object->sprite_flags = 0x1000u;
		if ((game->temp_1 & 1u) != 0u)
			object->sprite_flags |= 0x80u;
		object->sprite_palette = 0x8980u;
		object->flags = 0u;
		object_set_handler(object, FUNCTION_banner_letter_spin);
		object->kind = (uint8_t)game->banner_letters_left;
		object_set_animation(object, banner_letter_animation_data);
		object->animation_frame = 0xFFu;
		object->animation_timer = 0;
		object->animation_speed = 2u;
		object->screen_x = current_object->screen_x;
		object->screen_x += game->banner_letter_offset_x;
		game->banner_letter_offset_x += 0x10u;
		object->screen_y = current_object->screen_y;
		letters_left = game->banner_letters_left;
		game->banner_letters_left = letters_left - 1u;
		if ((int16_t)letters_left <= 1)
			break;
		allocate_object(&free_count, &object);
	} while (free_count != 0u);
	if ((int8_t)current_object->animation_frame < 0)
		return;
	depth = 0xFFu;
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Spawns a ring sparkle (ring_sparkle_animation, palette 0x81B0, handler banner_sparkle_animate)
   offset_x along the banner from its screen position. */
void spawn_banner_sparkle(uint16_t offset_x)
{
	uint32_t free_count = 0;
	struct object *object = NULL;

	game->sparkle_offset_x = offset_x;
	allocate_object(&free_count, &object);
	if (free_count != 0u)
	{
		object->sprite_flags = 0x1000u;
		object->sprite_palette = 0x81B0u;
		object->flags = 0u;
		object_set_handler(object, FUNCTION_banner_sparkle_animate);
		object_set_animation(object, ring_sparkle_animation_data);
		object->animation_frame = 0xFFu;
		object->animation_timer = 0;
		object->animation_speed = 2u;
		object->screen_x = current_object->screen_x;
		object->screen_x += game->sparkle_offset_x;
		object->screen_y = current_object->screen_y;
	}
}

/* A banner sparkle: animates, queued at depth 0xFF, and is removed when its animation wraps. */
void banner_sparkle_animate(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, wrapped = 0;

	animate(&ignored, &wrapped, &ignored_2);
	if (wrapped == 0u)
	{
		depth = 0xFFu;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	delete_current_object();
}

/* A letter of a broken stage clear banner: spins through banner_letter_animation, queued at depth 0xFF,
   and is removed at its end; at step 0xC an odd letter (kind holds its number) spawns a sparkle
   (banner_sparkle_animation, y-flipped when kind bit 1 is set). */
void banner_letter_spin(void)
{
	uint32_t depth = 0, free_count = 0, ignored = 0, ignored_2 = 0, wrapped = 0;
	struct object *object = NULL, *ignored_object = NULL;

	if (current_object->animation_speed == (uint8_t)current_object->animation_timer && current_object->animation_frame == 0xCu && (current_object->kind & 1u) != 0u)
	{
		allocate_object(&free_count, &object);
		if (free_count == 0u)
		{
			animate(&ignored, &wrapped, &ignored_2);
			if (wrapped == 0u)
			{
				depth = 0xFFu;
				queue_sprite_at_depth(&ignored_object, &depth);
				return;
			}
			delete_current_object();
			return;
		}
		object->sprite_flags = 0x1000u;
		if ((current_object->kind & 2u) != 0u)
			object->sprite_flags |= 0x80u;
		object->sprite_palette = 0x8990u;
		object->flags = 0u;
		object_set_handler(object, FUNCTION_banner_sparkle_animate);
		object_set_animation(object, banner_sparkle_animation_data);
		object->animation_frame = 0xFFu;
		object->animation_timer = 0;
		object->animation_speed = 2u;
		object->screen_x = current_object->screen_x;
		object->screen_y = current_object->screen_y;
	}
	animate(&ignored, &wrapped, &ignored_2);
	if (wrapped == 0u)
	{
		depth = 0xFFu;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	delete_current_object();
}

/* Sets the stage's layer blending: clears bit 12 (blending) in the seven layer shadows from
   mixer_text_blend, then for each entry of stage_layer_blending[stage] (a count, then the entries) puts
   the entry's mask in the low 6 bits of the layer shadow it names and sets the entry's bit there, and
   its blend factor in mixer_blend with the enable bit 11. */
void apply_stage_layer_blending(uint32_t *p_layer_bit, uint32_t *p_count)
{
	uint16_t blend_mask = 0;
	uint32_t count = 0, cursor = 0, layer_shadow = 0;
	const uint8_t *cursor_2 = NULL;

	cursor = mixer_text_blend_ADDRESS;
	count = 7u;
	do
	{
		mem_write32(cursor, mem_read32(cursor) & ~0x1000u);
		cursor += 2u;
		count--;
	} while (count != 0u);
	cursor_2 = (const uint8_t *)stage_layer_blending_data + (int32_t)(stage_layer_blending[game->stage]);
	if (((const struct layer_blend_list *)cursor_2)->count != 0u)
	{
		count = ((const struct layer_blend_list *)cursor_2)->count;
		cursor_2++;
		do
		{
			blend_mask = ((const struct layer_blend_record *)cursor_2)->blend_mask;
			cursor_2++;
			*p_layer_bit = ((const struct layer_blend_record *)(cursor_2 - 0x1u))->layer_bit;
			cursor_2++;
			layer_shadow = GAME_VARIABLES + ((const struct layer_blend_record *)(cursor_2 - 0x2u))->shadow_offset;
			mem_write16(layer_shadow, mem_read16(layer_shadow) & ~0x3Fu);
			mem_write16(layer_shadow, mem_read16(layer_shadow) | blend_mask);
			mem_write32(layer_shadow, mem_read32(layer_shadow) | shl32(1u, (int)(*p_layer_bit)));
			game->mixer_blend &= ~0xF00u;
			cursor_2 += 2u;
			game->mixer_blend |= ((const struct layer_blend_record *)(cursor_2 - 0x4u))->blend_factor;
			game->mixer_blend |= 0x800u;
			count--;
			cursor_2 += 2u;
		} while (count != 0u);
	}
	*p_count = count;
}

/* Once scroll_position reaches goal_scroll_position with stage_exit_started set (and player_status_spare
   0): players_finished is set for each player not in play (player_status 0, 2, 3, 4 or 0x82), and when
   players_finished and goal_unlocked, read as one 32-bit word, are all 0xFF the stage is cleared:
   game_mode 0x17, or 0x1E on stages 0xB-0xF. */
void check_stage_clear(uint32_t *p_count, uint32_t *p_finished_flag, uint32_t *p_status)
{
	uint32_t count = *p_count;
	uint32_t finished_flag = *p_finished_flag;
	uint32_t status = *p_status;
	uint8_t next_game_mode = 0;

	if (game->goal_scroll_position <= game->scroll_position && game->player_status_spare == 0u && game->stage_exit_started != 0u)
	{
		finished_flag = players_finished_ADDRESS;
		status = player_status_ADDRESS;
		count = (count & ~0xFFu) | 3u;
		do
		{
			if (mem_read8(status) == 0u || mem_read8(status) == 0x82u || mem_read8(status) == 3u || mem_read8(status) == 4u || mem_read8(status) == 2u)
				mem_write8(finished_flag, 0xFFu);
			finished_flag++;
			status++;
			count--;
		} while (count != 0u);
		if ((game->players_finished[0] | ((uint32_t)game->players_finished[1] << 8u) | ((uint32_t)game->players_finished[2] << 16u) | ((uint32_t)game->goal_unlocked << 24u)) == 0xFFFFFFFFu)
		{
			game->game_mode_timer = 0;
			next_game_mode = 0x17u;
			if (game->stage == 0xBu || game->stage == 0xCu || game->stage == 0xDu || game->stage == 0xEu || game->stage == 0xFu)
				next_game_mode = 0x1Eu;
			game->game_mode = next_game_mode;
		}
	}
	*p_count = count;
	*p_finished_flag = finished_flag;
	*p_status = status;
}

/* Zeroes the three player blocks, 0x600 bytes from PLAYER_BLOCK(1); hands back 0. */
uint16_t clear_player_blocks(void)
{
	uint32_t count = 0, dest = 0, fill_word = 0;

	dest = PLAYER_BLOCK(1);
	count = 0x30u;
	fill_word = 0u;
	do
	{
		mem_write32(dest, fill_word);
		dest += 4u;
		mem_write32(dest, fill_word);
		dest += 4u;
		mem_write32(dest, fill_word);
		dest += 4u;
		mem_write32(dest, fill_word);
		dest += 4u;
		mem_write32(dest, fill_word);
		dest += 4u;
		mem_write32(dest, fill_word);
		dest += 4u;
		mem_write32(dest, fill_word);
		dest += 4u;
		mem_write32(dest, fill_word);
		count--;
		dest += 4u;
	} while (count != 0u);
	return count;
}

/* The grey screen while a player asks for it: with grey_screen_request set in any player block,
   grey_screen_active and mixer_offset_select bits 1-4 are set; when none asks any more they are cleared
   and grey_screen_ended is set for that one frame. */
uint32_t update_grey_screen(void)
{
	uint32_t count = 0;
	struct player *player_block = NULL;

	game->grey_screen_ended = 0u;
	count = 3u;
	do
	{
		player_block = &game->players[3u - count];
		count--;
	} while ((count != 0u) & (player_block->grey_screen_request == 0u));
	if (player_block->grey_screen_request != 0u)
	{
		game->grey_screen_active = 0xFFu;
		game->mixer_offset_select |= 0x1Eu;
		return count;
	}
	if (game->grey_screen_active != 0u)
	{
		game->grey_screen_ended = 0xFFu;
		game->grey_screen_active = 0u;
		game->mixer_offset_select &= ~0x1Eu;
	}
	return count;
}

/* Sums up the players: player_dropping_in while a player_status is 0x81 (scroll_mode 0 meanwhile, then
   saved_scroll_mode back), no_player_in_play when no status has bit 7, player_mishap when a player still
   in has its mishap_flag (all three cleared), players_in_play (also in in_play_count). With
   skip_player_summary set it only clears the three flags. */
void update_player_summary(uint32_t *p_in_play_count, uint32_t *p_count, uint32_t *p_cursor, uint32_t *p_player_object)
{
	uint8_t in_play_count = (uint8_t)*p_in_play_count;
	uint32_t count = *p_count;
	uint32_t cursor = *p_cursor;
	uint32_t player_object = *p_player_object;
	uint32_t zero = 0, negative = 0;
	uint32_t players_left = 0, status_cursor = 0;
	struct player *player_block = NULL;
	uint8_t drop_in_status = 0, in_play_status = 0, status = 0;
	uint32_t init_flags = 0;

	init_flags = game->stage_init_flags;
	game->stage_init_flags = init_flags | 0x800u;
	if ((init_flags & 0x800u) == 0u)
		game->unused_summary_byte = 0u;
	game->player_dropping_in = 0u;
	game->no_player_in_play = 0u;
	game->player_mishap = 0u;
	if (game->skip_player_summary == 0u)
	{
		status_cursor = player_status_ADDRESS;
		players_left = 3u;
		do
		{
			drop_in_status = mem_read8(status_cursor);
			zero = (uint8_t)(drop_in_status + 0x7Fu) == 0u;
			status_cursor++;
			players_left--;
		} while ((players_left != 0u) & (drop_in_status != 0x81u));
		if (zero == 0u)
		{
			if (game->player_dropping_in_before != 0u)
				game->scroll_mode = game->saved_scroll_mode;
		}
		else
		{
			game->player_dropping_in = 0xFFu;
			if (game->player_dropping_in_before == 0u || game->scroll_mode != 0u)
				game->saved_scroll_mode = game->scroll_mode;
			game->scroll_mode = 0u;
			if (game_scroll_mode_script(game)[-1].mode != 0u)
				game->scroll_speed_low = 5;
		}
		game->player_dropping_in_before = game->player_dropping_in;
		status_cursor = player_status_ADDRESS;
		players_left = 3u;
		do
		{
			in_play_status = mem_read8(status_cursor);
			negative = in_play_status >> 7;
			status_cursor++;
			players_left--;
		} while ((players_left != 0u) & ((int8_t)in_play_status >= 0));
		if (negative == 0u)
			game->no_player_in_play = 0xFFu;
		player_block = &game->players[0];
		player_object = PLAYER_BLOCK(1);
		players_left = 3u;
		for (;;)
		{
			player_object = LINKED(player_object, player_block->object);
			if ((OBJECT(player_object)->flags & 0x400u) != 0u || player_block->mishap_flag == 0u)
			{
				players_left--;
				player_block = player_block + 1;
				if (players_left == 0u)
					break;
				continue;
			}
			game->player_mishap = 0xFFu;
			game->players[0].mishap_flag = 0u;
			game->players[1].mishap_flag = 0u;
			game->players[2].mishap_flag = 0u;
			break;
		}
		count = 3u;
		in_play_count = 0u;
		cursor = player_status_ADDRESS;
		do
		{
			status = mem_read8(cursor);
			cursor++;
			if ((int8_t)status < 0)
				in_play_count++;
			count--;
		} while (count != 0u);
		game->players_in_play = in_play_count;
	}
	*p_in_play_count = (*p_in_play_count & 0xFFFFFF00u) | in_play_count;
	*p_count = count;
	*p_cursor = cursor;
	*p_player_object = player_object;
}

/* When next_stage_slot_request is set, which nothing does (it is only ever cleared): keeps the floor
   block where this stage links to the next (stage_link_points) and the one it reaches there, their x, y
   and height (stage_link_from_*, stage_link_to_*); then stage + 1, its map pointers, and
   stage_init_flags bits 0-3 cleared. */
void continue_to_next_stage_slot(uint32_t *p_table_offset, uint32_t *p_link_record, uint32_t *p_block)
{
	uint32_t block = *p_block;
	uint32_t current_stage = 0, from_block = 0, to_block = 0;
	const struct floor_block *from_record = NULL;
	const struct stage_link_point *link_point = NULL;

	if (game->next_stage_slot_request != 0u)
	{
		link_point = record_at(stage_link_points_data, stage_link_points[game->stage]);
		from_block = link_point->from_block;
		from_record = rom_pointer(game->floor_blocks + 2u + from_block);
		game->stage_link_from_block = from_block;
		game->stage_link_from_x = from_record->x_min;
		game->stage_link_from_y = from_record->y_min;
		game->stage_link_from_height = from_record->height;
		current_stage = game->stage;
		block = stage_floor_blocks_ADDRESS + stage_floor_blocks[(uint16_t)(current_stage + 1u)];
		to_block = link_point->to_block;
		block = block + 2u + to_block;
		game->stage_link_to_block = to_block;
		game->stage_link_to_x = FLOOR_BLOCK(block)->x_min;
		game->stage_link_to_y = FLOOR_BLOCK(block)->y_min;
		game->stage_link_to_height = FLOOR_BLOCK(block)->height;
		game->stage++;
		load_stage_map_pointers(p_table_offset, p_link_record);
		game->stage_init_flags &= 0xFFFFFFF0u;
	}
	*p_block = block;
}

/* Points current_restart_point, floor_blocks and floor_block_bounds at stage's lists
   (stage_restart_points, stage_floor_blocks, stage_floor_block_bounds); hands back the bounds'
   table_offset and bounds_list. */
void load_stage_map_pointers(uint32_t *p_table_offset, uint32_t *p_bounds_list)
{
	uint32_t stage_index = 0;

	game_set_current_restart_point(game, record_at(stage_restart_points_data, stage_restart_points[game->stage]));
	stage_index = game->stage;
	game_set_floor_blocks(game, record_at(stage_floor_blocks_data, stage_floor_blocks[stage_index]));
	*p_table_offset = stage_floor_block_bounds[stage_index];
	*p_bounds_list = stage_floor_block_bounds_ADDRESS + *p_table_offset;
	game->floor_block_bounds = *p_bounds_list;
}

/* The stage's events: once scroll_position reaches the next (scroll position, game mode) record of
   stage_events[stage], it switches game_mode to it (scene_step and scene_timer 0), unless the scroll is
   already 0x100 or more past it (stage 0x11 takes it anyway); the cursor moves on either way. */
void run_stage_events(uint32_t *p_table_offset, uint32_t *p_event)
{
	uint16_t distance_past = 0;
	uint32_t event = 0;
	uint32_t init_flags = 0;

	init_flags = game->stage_init_flags;
	game->stage_init_flags = init_flags | 0x100u;
	if ((init_flags & 0x100u) == 0u)
	{
		*p_table_offset = stage_events[game->stage];
		game_set_stage_event_cursor(game, record_at(stage_events_data, *p_table_offset));
	}
	event = game->stage_event_cursor;
	if (STAGE_EVENT(event)->position <= game->scroll_position)
	{
		distance_past = (uint16_t)(game->scroll_position - STAGE_EVENT(event)->position);
		event += 2u;
		if (game->stage == 0x11u || distance_past < 0x100u)
		{
			game->game_mode = STAGE_EVENT(event - 0x2u)->next_game_mode;
			game->scene_step = 0u;
			game->scene_timer = 0;
		}
		game->stage_event_cursor += 4u;
	}
	*p_event = event;
}

/* Clears trackball_step_sums[player_number] and reads the trackball once (read_trackball_step): the
   start of the debug stage select. */
void reset_trackball_step(uint32_t player_number)
{
	uint32_t ignored = 0;

	game->trackball_step_sums[player_number] = 0u;
	read_trackball_step(&player_number, &ignored);
}

/* Adds player_number's trackball x motion to trackball_step_sums (restarting the sum when the direction
   changes) and hands back in player_number a step: 1 each 0x40 counts one way, -1 the other, else 0;
   trackball comes back as the address of the trackball's motion. */
void read_trackball_step(uint32_t *p_player_number, uint32_t *p_trackball)
{
	uint32_t player_number = *p_player_number;
	uint16_t step = 0;
	uint32_t step_sum = 0;
	struct trackball_motion *trackball = NULL;

	trackball = pointer_to(trackball_1_x_ADDRESS + player_number * 4u);
	step_sum = trackball_step_sums_ADDRESS + player_number * 2u;
	if ((int16_t)(mem_read16(step_sum) ^ trackball->x) < 0)
		mem_write16(step_sum, 0u);
	mem_write16(step_sum, mem_read16(step_sum) + trackball->x);
	step = 0u;
	if ((int16_t)mem_read16(step_sum) >= 0x40)
	{
		step = 1u;
		mem_write16(step_sum, 0u);
		*p_player_number = (*p_player_number & 0xFFFF0000u) | step;
		*p_trackball = address_of(trackball);
		return;
	}
	if ((int16_t)mem_read16(step_sum) <= -0x40)
	{
		step = 0xFFFFu;
		mem_write16(step_sum, 0u);
	}
	*p_player_number = (*p_player_number & 0xFFFF0000u) | step;
	*p_trackball = address_of(trackball);
}

/* Moves current_restart_point on through the stage's 8-byte restart records to the first whose scroll
   position is past scroll_position; hands back position, its low half now scroll_position. */
uint32_t update_restart_point(uint32_t position)
{
	const struct restart_point_record *restart_point = NULL;

	restart_point = rom_pointer(game->current_restart_point - 8u);
	position = (position & ~0xFFFFu) | game->scroll_position;
	do
	{
		restart_point = restart_point + 1;
	} while (restart_point->position <= (uint16_t)position);
	game->current_restart_point = address_of(restart_point);
	return position;
}

/* Restarts the player objects for a stage: reset_objects_from_list with player_objects_alt
   (player_start_stage for each player, which it turns into player_resume or player_join as their blocks
   say, and the three shadows). Hands back player_number. */
uint32_t start_player_objects_alt(uint32_t object)
{
	uint32_t ignored = 0, player_number = 0;

	game_set_player_handler_list(game, player_objects_alt_data);
	reset_objects_from_list(object, &player_number, &ignored);
	return player_number;
}

/* Starts the player objects afresh: reset_objects_from_list with player_objects (player_1_start to
   player_3_start and the three shadows). Hands back handler_cursor. */
uint16_t start_player_objects(uint32_t object)
{
	uint32_t handler_cursor = 0, ignored = 0;

	game_set_player_handler_list(game, player_objects_data);
	reset_objects_from_list(object, &ignored, &handler_cursor);
	return handler_cursor;
}

/* Empties the object list and pools (reset_objects), then starts an object per handler of the list in
   object_handler_list (a count, then handlers), walking the player blocks (player_block_cursor):
   player_start_stage becomes player_join for a player who is_joining, or player_resume when its
   player_status is 1, 2 or 3. Stops when no object is free. */
void reset_objects_from_list(uint32_t object, uint32_t *p_player_number, uint32_t *p_handler_cursor)
{
	struct object *object_2 = NULL;
	uint8_t status = 0;
	uint32_t free_count = 0, handler_cursor = 0, handlers_left = 0, ignored = 0, player_number = 0;
	uint32_t handler_count = 0;

	game->player_block_cursor = PLAYER_BLOCK(1);
	reset_objects(&ignored, &player_number);
	handler_cursor = game->object_handler_list;
	handlers_left = OBJECT_START_LIST(handler_cursor)->count;
	handler_cursor += 2u;
	object_2 = allocate_object_or_start_list(NULL);
	object_2->handler = OBJECT_START_HANDLERS(handler_cursor)[0];
	handler_cursor += 4u;
	if (object_handler(object_2) == FUNCTION_player_start_stage)
	{
		if (mem_read8(game->player_block_cursor + 9u) == 0u)
		{
			status = game->player_status[0];
			if (status == 2u || status == 1u || status == 3u)
				object_set_handler(object_2, FUNCTION_player_resume);
		}
		else
			object_set_handler(object_2, FUNCTION_player_join);
	}
	game->player_block_cursor += 0x200u;
	handler_count = handlers_left;
	handlers_left = handler_count - 1u;
	if ((int32_t)handler_count > 1)
	{
		do
		{
			allocate_object(&free_count, &object_2);
			if (free_count == 0u)
				break;
			object_2->handler = OBJECT_START_HANDLERS(handler_cursor)[0];
			handler_cursor += 4u;
			if (object_handler(object_2) == FUNCTION_player_start_stage)
			{
				if (mem_read8(game->player_block_cursor + 9u) == 0u)
				{
					player_number = 1u;
					if (game->player_block_cursor != PLAYER_BLOCK(2))
						player_number = 2u;
					status = game->player_status[player_number];
					if (status == 2u || status == 1u || status == 3u)
						object_set_handler(object_2, FUNCTION_player_resume);
				}
				else
					object_set_handler(object_2, FUNCTION_player_join);
			}
			game->player_block_cursor += 0x200u;
			handlers_left--;
		} while (handlers_left != 0u);
	}
	*p_player_number = player_number;
	*p_handler_cursor = handler_cursor;
}

/* Draws the GAME OVER banner (sprite 0x89A0, palette 0x8970: the words with Eggman behind them) with the
   static sprite block at 0x209FC0, at screen 0xA0, 0x6C, queued on top of everything. */
void draw_game_over_banner(void)
{
	current_object = pointer_to(0x209FC0u);
	game->banner_sprite_flags = 0x1000u;
	game->banner_sprite_x = 0xA0u;
	game->banner_sprite_y = 0x6Cu;
	game->banner_sprite_frame = 0x89A0u;
	game->banner_sprite_palette = 0x8970u;
	queue_sprite_on_top();
}

/* The demos' prompt: every 0x20 frames demo_prompt_shown flips, and on showing, the static sprite block
   at 0x209FC0 is set to PUSH START BUTTON (0x89B8), or INSERT COIN(S) (0x89A8) short of credits, at
   screen 0xA0, 0x64. It is queued on top while shown in a demo (current_screen 4 or 5); otherwise bits
   2-3 of port D are cleared. */
uint16_t blink_demo_prompt(uint16_t prompt_frame, uint32_t credit_block)
{
	uint8_t port_d = 0, shown = 0;

	if ((game->frame_counter & 0x1Fu) != 0u)
	{
		if ((game->current_screen == 4u || game->current_screen == 5u) && game->demo_prompt_shown != 0u)
		{
			current_object = pointer_to(0x209FC0u);
			queue_sprite_on_top();
			return prompt_frame;
		}
		port_d = io_read8(io_port_d);
		io_write8(io_port_d, port_d & ~0xCu);
		return prompt_frame;
	}
	shown = ~game->demo_prompt_shown;
	game->demo_prompt_shown = shown;
	if (shown == 0u)
	{
		port_d = io_read8(io_port_d);
		io_write8(io_port_d, port_d & ~0xCu);
		return prompt_frame;
	}
	current_object = pointer_to(0x209FC0u);
	game->banner_sprite_flags = 0x1000u;
	game->banner_sprite_x = 0xA0u;
	game->banner_sprite_y = 0x64u;
	game->banner_sprite_palette = 0x8960u;
	prompt_frame = 0x89B8u;
	if (game->free_play == 0u && game->p1_credits < game->credits_per_start)
		prompt_frame = 0x89A8u;
	current_object->sprite_frame = prompt_frame;
	if ((game->current_screen == 4u || game->current_screen == 5u) && game->demo_prompt_shown != 0u)
	{
		current_object = pointer_to(0x209FC0u);
		queue_sprite_on_top();
		return prompt_frame;
	}
	port_d = io_read8(io_port_d);
	io_write8(io_port_d, port_d & ~0xCu);
	return prompt_frame;
}
