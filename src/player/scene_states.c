/**
 *    Name:        player/scene_states.c
 *    Description: the player's states in scenes and stage events: out of the game, continue, entering and leaving a stage, tumbling, blown away, the intro and opening scenes, stunned, choosing a character, YOU FAILED, held, stuck
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* State 0x24, out of the game: on its first frame clears its player_status and stage_rings, erases its
   name and prints GAME OVER in its HUD. A start with credits (try_join, unless joining_closed) joins
   again (player_join, rings 0, stages_reached 1); else after 0x78 frames state 0xB. GAME OVER is erased
   either way. */
void player_state_out_of_game(void)
{
	uint16_t cell = 0;
	uint32_t ignored = 0, joined = 0, player = 0, player_number = 0, text = 0;
	video_text_place text_position = {0};

	if ((uint16_t)current_player->state_timer == 0u)
	{
		game->player_status[current_object->player] = 0u;
		player = current_object->player;
		text_position = video_text_named(hud_name_positions_3p[player]);
		if ((game->cabinet_config & 1u) == 0u)
			text_position = video_text_named(hud_name_positions_2p[player]);
		text = hud_mighty_name_text_ADDRESS;
		cell = 0u;
		erase_text_here(cell, &text, &text_position);
		text = hud_game_over_text_ADDRESS;
		player_number = current_object->player;
		text_position = video_text_named(hud_game_over_positions_3p[player_number]);
		if ((game->cabinet_config & 1u) == 0u)
			text_position = video_text_named(hud_game_over_positions_2p[player_number]);
		print_text_here(&ignored, &text, &text_position);
		current_player->stage_rings = 0u;
	}
	if (game->joining_closed != 0u)
	{
		current_player->state_timer++;
		if (current_player->state_timer < 0x78)
			return;
		current_player->state = 0xBu;
	}
	else
	{
		joined = try_join();
		if (joined == 0u)
		{
			current_player->state_timer++;
			if (current_player->state_timer < 0x78)
				return;
			current_player->state = 0xBu;
			text = hud_game_over_text_ADDRESS;
			player = current_object->player;
			text_position = video_text_named(hud_game_over_positions_3p[player]);
			if ((game->cabinet_config & 1u) == 0u)
				text_position = video_text_named(hud_game_over_positions_2p[player]);
			cell = 0u;
			erase_text_here(cell, &text, &text_position);
			return;
		}
		object_set_handler(current_object, FUNCTION_player_join);
		current_player->substate = 0u;
		current_player->is_joining = 0xFFu;
		current_player->in_game = 1;
		current_player->rings = 0u;
		current_player->stages_reached = 1u;
	}
	text = hud_game_over_text_ADDRESS;
	player = current_object->player;
	text_position = video_text_named(hud_game_over_positions_3p[player]);
	if ((game->cabinet_config & 1u) == 0u)
		text_position = video_text_named(hud_game_over_positions_2p[player]);
	cell = 0u;
	erase_text_here(cell, &text, &text_position);
}

/* State 0x23, the continue countdown: on entry (continue_countdown 0x900) out of play (player_status 2,
   flag 0x400), CONTINUE in its HUD, record_player_game, its character freed. Each frame it shows the
   credits and continue_seconds; a credit (try_continue) joins again, start below 7 seconds skips one,
   and past 0 or with joining_closed state 0x2E. */
void player_state_continue(void)
{
	uint8_t cabinet_event = 0, continue_seconds = 0, cost = 0;
	uint16_t attribute = 0, cell = 0;
	uint32_t character_bit = 0, credit_block = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, joined = 0, player = 0, player_4 = 0, player_number = 0, start_bit = 0, text = 0;
	video_text_place text_position = {0};
	uint16_t saved_credits_per_start = 0;
	uint8_t continue_seconds_2 = 0;

	if (current_player->continue_countdown == 0x900u)
	{
		game->player_status[current_object->player] = 2u;
		current_object->flags |= 0x400u;
		text = hud_ring_count_blank_text_ADDRESS;
		player = current_object->player;
		text_position = video_text_named(hud_ring_count_positions_3p[player]);
		if ((game->cabinet_config & 1u) == 0u)
			text_position = video_text_named(hud_ring_count_positions_2p[player]);
		cell = 0u;
		erase_text_here(cell, &text, &text_position);
		player_number = current_object->player;
		text_position = video_text_named(hud_continue_positions_3p[player_number]);
		if ((game->cabinet_config & 1u) == 0u)
			text_position = video_text_named(hud_continue_positions_2p[player_number]);
		text = hud_continue_text_ADDRESS;
		print_text_here(&ignored, &text, &text_position);
		record_player_game();
		cabinet_event = 0u;
		if (current_object->player != 0u)
		{
			cabinet_event = 2u;
			if (current_object->player != 1u)
				cabinet_event = 4u;
		}
		io_write8(cabinet_events, cabinet_event);
		character_bit = 0u;
		if (current_object->kind != 0u)
		{
			character_bit = 1u;
			if (current_object->kind != 1u)
				character_bit = 2u;
		}
		game->characters_taken &= ~shl32(1u, (int)(character_bit));
	}
	if (game->joining_closed != 0u)
	{
		current_player->state = 0x2Eu;
		current_player->continue_countdown = 0u;
		current_player->state_timer = 0;
		text = hud_message_blank_text_ADDRESS;
		player = current_object->player;
		text_position = video_text_named(hud_text_positions_3p[player]);
		if ((game->cabinet_config & 1u) == 0u)
			text_position = video_text_named(hud_text_positions_2p[player]);
		erase_text_lines(&text, &text_position);
	}
	else
	{
		switch (game->cabinet_config)
		{
		case 0:
		case 1:
		case 4:
			credit_block = p1_coins_ADDRESS;
			break;
		case 2:
		case 3:
			credit_block = p1_coins_ADDRESS + current_object->player * 4u;
			break;
		}
		player = current_object->player;
		text_position = video_text_named(credit_positions_3p[player]);
		if ((game->cabinet_config & 1u) == 0u)
			text_position = video_text_named(credit_positions_2p[player]);
		draw_credit_count_now(pointer_if_any(credit_block), &ignored_2, &ignored_3, &ignored_4, &text_position);
		continue_seconds = (uint8_t)current_player->continue_seconds;
		attribute = 0u;
		player_4 = current_object->player;
		text_position = video_text_named(hud_continue_positions_3p[player_4]);
		if ((game->cabinet_config & 1u) == 0u)
			text_position = video_text_named(hud_continue_positions_2p[player_4]);
		video_text_move(&text_position, 10u);
		draw_hex_2(continue_seconds, attribute, text_position);
		saved_credits_per_start = game->credits_per_start;
		game->credits_per_start = 1u;
		draw_player_start_prompt();
		game->credits_per_start = saved_credits_per_start;
		if (current_player->continue_seconds < 7)
		{
			switch (current_object->player)
			{
			case 0:
			case 3:
				start_bit = 0x10u;
				break;
			case 1:
				start_bit = 0x18u;
				break;
			case 2:
				start_bit = 0x12u;
				break;
			}
			if ((game->inputs_pressed & shl32(1u, (int)(start_bit))) != 0u)
				current_player->continue_frames = 0x3C;
		}
		cost = 1u;
		joined = try_continue(cost);
		if (joined != 0u)
		{
			object_set_handler(current_object, FUNCTION_player_join);
			current_player->substate = 0u;
			current_player->is_joining = 0xFFu;
			current_player->in_game = 1;
			text = hud_message_blank_text_ADDRESS;
			player = current_object->player;
			text_position = video_text_named(hud_text_positions_3p[player]);
			if ((game->cabinet_config & 1u) == 0u)
				text_position = video_text_named(hud_text_positions_2p[player]);
			erase_text_lines(&text, &text_position);
			return;
		}
		current_player->continue_frames++;
		if (current_player->continue_frames >= 0x3C)
		{
			current_player->continue_frames = 0;
			continue_seconds_2 = current_player->continue_seconds;
			current_player->continue_seconds = continue_seconds_2 - 1u;
			if ((int8_t)continue_seconds_2 <= 1)
			{
				current_player->state = 0x2Eu;
				current_player->continue_countdown = 0u;
				current_player->state_timer = 0;
				text = hud_message_blank_text_ADDRESS;
				player = current_object->player;
				text_position = video_text_named(hud_text_positions_3p[player]);
				if ((game->cabinet_config & 1u) == 0u)
					text_position = video_text_named(hud_text_positions_2p[player]);
				erase_text_lines(&text, &text_position);
				return;
			}
		}
	}
}

/* State 0x22, in a kind 0x16 zone: on entry it stands on its floor facing direction 0x100 with its
   normal palette and controls, the first time with sign kind 0xB over it (sign_follow_player); then each
   frame check_player_contacts and, unless that hurt it (state 0xD or 0x20, run at once),
   player_in_zone_steer. */
void player_state_in_zone(uint32_t depth, uint32_t cursor)
{
	uint16_t kind = 0, x_int = 0, y_int = 0, z_int = 0;

	switch (current_player->substate)
	{
	case 0:
	case 2:
		current_player->substate++;
		current_object->z = current_object->floor_z;
		current_object->flags &= ~0x40u;
		current_object->sprite_palette = object_player_view_palette_list(current_object)->normal_palette;
		current_object->flags &= ~0x2000u;
		current_player->control_lock = 0u;
		current_object->direction = 0x100u;
		face_movement_direction(0u);
		add_player_to_lists();
		if (current_player->effect_spawned == 0u)
		{
			x_int = (uint16_t)current_object->x_int;
			y_int = (uint16_t)current_object->y_int;
			kind = 0xBu;
			z_int = (uint16_t)current_object->z_int;
			spawn_sign_2(x_int, y_int, kind, z_int, cursor);
			current_player->effect_spawned = 0xFFu;
		}
		queue_sprite_at_base(depth);
		return;
	case 1:
		check_player_contacts(&depth, &cursor);
		if (current_player->state == 0xDu || current_player->state == 0x20u)
		{
			player_dispatch_state((uint16_t)depth, cursor);
			return;
		}
		player_in_zone_steer(cursor);
		return;
	}
}

/* Steering in a zone: speed follows the square of the trackball's speed (at most 0x5000000; at once up,
   1/32 of the gap a frame down) and stops with no input below speed_int 0x20; state 0, 1, 0x13 or 0x14
   by it for player_animate, then state 0x22 again while flags bit 0x8000000 (in a zone) is set. */
void player_in_zone_steer(uint32_t cursor)
{
	uint8_t next_state = 0;
	uint16_t animation_speed_int = 0;
	uint32_t depth = 0, ignored = 0, speed_diff = 0, trackball_speed = 0, trackball_y = 0;
	uint32_t speed = 0, target_speed = 0;

	read_player_trackball();
	if ((current_player->trackball_x | current_player->trackball_y) == 0u && current_object->speed_int < 0x20)
	{
		current_object->speed = 0;
		current_player->state = 0u;
		update_screen_position(&ignored, &depth);
		update_player_blink();
		player_animate((uint16_t)depth, cursor);
		current_player->free_turn_timer = 0x10u;
		if ((current_object->flags & 0x8000000u) != 0u)
			current_player->state = 0x22u;
		add_player_to_lists();
		return;
	}
	trackball_speed = current_player->trackball_x;
	trackball_y = current_player->trackball_y;
	trackball_speed = trackball_speed * trackball_speed + trackball_y * trackball_y;
	trackball_speed = square_root(trackball_speed);
	trackball_speed &= 0xFFFFu;
	trackball_speed = trackball_speed * trackball_speed;
	if ((int32_t)trackball_speed > 0x5000000)
		trackball_speed = 0x5000000u;
	speed = current_object->speed;
	target_speed = trackball_speed;
	speed_diff = target_speed - speed;
	if ((int32_t)target_speed <= (int32_t)speed)
		current_object->speed += (int32_t)speed_diff >> 5;
	else
		current_object->speed += speed_diff;
	current_player->animation_speed = current_object->speed;
	next_state = 0u;
	animation_speed_int = (uint16_t)current_player->animation_speed_int;
	if (animation_speed_int != 0u)
	{
		next_state = 1u;
		if ((int16_t)animation_speed_int > 0x200)
		{
			next_state = 0x13u;
			if ((int16_t)animation_speed_int > 0x4F0)
				next_state = 0x14u;
		}
	}
	current_player->state = next_state;
	update_screen_position(&ignored, &depth);
	update_player_blink();
	player_animate((uint16_t)depth, cursor);
	current_player->free_turn_timer = 0x10u;
	if ((current_object->flags & 0x8000000u) != 0u)
		current_player->state = 0x22u;
	add_player_to_lists();
}

/* State 0x2A, walking in on the stage's entry path (stages 3, 4, 0xA-0x10; others return at once):
   requests stage_player_entries[stage] with flag 0x4000000 (stage 4 adds sound 0x64, 0x6B or 0x51 by
   character), clears it and enter_on_respawn once the path ends, moving as previous_state (player_move).
   Its state 0 store is overwritten at once. */
void player_state_entering_stage(uint32_t depth, uint32_t cursor)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0;

	switch (game->stage)
	{
	case 0:
	case 1:
	case 2:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
	case 17:
	case 18:
	case 19:
		return;
	case 3:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
	case 16:
		switch (current_player->entry_step)
		{
		case 0:
		case 2:
			current_player->path_request = (uint8_t)stage_player_entries[game->stage];
			current_object->flags |= 0x4000000u;
			current_player->entry_step++;
			current_player->state = current_player->previous_state;
			player_move(depth, cursor);
			return;
		case 1:
			if (current_player->path == 0u)
			{
				current_object->flags &= ~0x4000000u;
				current_player->enter_on_respawn = 0u;
				current_player->state = 0u;
				current_player->substate = 0u;
			}
			current_player->state = current_player->previous_state;
			player_move(depth, cursor);
			return;
		}
		break;
	case 4:
		switch (current_player->entry_step)
		{
		case 0:
		case 2:
			current_player->path_request = (uint8_t)stage_player_entries[game->stage];
			current_object->flags |= 0x4000000u;
			current_player->entry_step++;
			sound_id = 0x64u;
			if (current_object->kind != 0u)
			{
				sound_id = 0x6Bu;
				if (current_object->kind != 1u)
					sound_id = 0x51u;
			}
			play_sound(sound_id, &depth, &ignored);
			current_player->state = current_player->previous_state;
			player_move(depth, cursor);
			return;
		case 1:
			if (current_player->path == 0u)
			{
				current_object->flags &= ~0x4000000u;
				current_player->enter_on_respawn = 0u;
				current_player->state = 0u;
				current_player->substate = 0u;
			}
			current_player->state = current_player->previous_state;
			player_move(depth, cursor);
			return;
		}
		break;
	}
}

/* State 0x21, the stage exit: walks its goal's exit path (stage_goal_exit_paths, stage_exit_started;
   stages_reached + 1 except after stages 5 and 0xB-0xF), then sets its players_finished entry, no shadow
   (player flags 8). In stage 4: stands 0x168 frames, runs to (0x1225, 0x1439), jumps within 0xA0 of it
   (sound 0x16), falls to screen y 0xB8. */
void player_state_stage_exit(uint16_t depth, uint32_t cursor)
{
	struct object *ignored_object = NULL;
	uint8_t sound_id = 0;
	uint16_t dy = 0;
	uint32_t depth_2 = 0, goal_angle = 0, goal_dx = 0, goal_dy = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t state_timer = 0;

	switch (game->stage)
	{
	case 0:
	case 1:
	case 2:
	case 3:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
	case 16:
	case 17:
	case 18:
	case 19:
		switch (current_player->goal_step)
		{
		case 0:
		case 3:
			current_player->goal_step++;
			current_object->flags |= 0x4000000u;
			current_player->control_lock = 0u;
			current_player->path_request = stage_goal_exit_paths[stage_goals[(uint8_t)game->stage]];
			game->stage_exit_started = 0xFFu;
			if (game->stage != 5u && game->stage != 0xCu && game->stage != 0xDu && game->stage != 0xEu && game->stage != 0xFu && game->stage != 0xBu)
				current_player->stages_reached++;
			current_object->z = current_object->floor_z;
			player_move(depth, cursor);
			return;
		case 1:
			if (current_player->path_request != 0u || current_player->path != 0u)
			{
				current_player->state = current_player->previous_state;
				player_move(depth, cursor);
				return;
			}
			current_player->goal_step++;
			game->players_finished[current_object->player] = 0xFFu;
			return;
		case 2:
			current_player->flags |= 8u;
			return;
		}
		break;
	case 4:
		switch (current_player->goal_step)
		{
		case 0:
		case 5:
			current_player->goal_step++;
			current_player->state_timer = 0x168;
			game->stage_exit_started = 0xFFu;
			current_object->z = current_object->floor_z;
			current_object->sprite_palette = object_player_view_palette_list(current_object)->normal_palette;
			current_object->flags &= ~0x40u;
			current_object->flags &= ~0x2000u;
			current_object->flags &= ~0x80000u;
			current_object->flags &= 0xDFFFFFFFu;
			current_player->stages_reached++;
			goal_angle = (uint16_t)(0x1225u - current_object->x_int);
			dy = (uint16_t)(0x1439u - current_object->y_int);
			angle_of_vector(dy, &goal_angle, &ignored);
			current_object->direction = goal_angle;
			face_movement_direction(goal_angle);
			current_object->speed = 0x4000000;
			current_player->animation_speed = current_object->speed;
			set_speed_from_direction();
			current_object->animation_timer = 0;
			player_animate_standing();
			return;
		case 1:
			state_timer = current_player->state_timer;
			current_player->state_timer = state_timer - 1u;
			if ((int16_t)state_timer <= 1)
				current_player->goal_step++;
			update_screen_position(&ignored_3, &ignored_2);
			current_object->animation_timer = 2;
			player_animate_standing();
			return;
		case 2:
			current_object->x += current_object->speed_x;
			current_object->y += current_object->speed_y;
			project_object(&ignored_3, &ignored_2);
			goal_dx = (int16_t)(0x1225u - current_object->x_int);
			goal_dy = (int16_t)(0x1439u - current_object->y_int);
			if ((int32_t)(goal_dy * goal_dy + goal_dx * goal_dx) <= 0x6400)
			{
				current_player->goal_step++;
				current_object->speed_z = -0x40000;
				current_player->flags |= 8u;
				sound_id = 0x16u;
				play_sound(sound_id, &ignored_2, &ignored_4);
			}
			player_animate_running();
			return;
		case 3:
			current_object->speed_z += 0x6000u;
			current_object->z += current_object->speed_z;
			current_object->x += current_object->speed_x;
			current_object->y += current_object->speed_y;
			project_object(&ignored_3, &ignored_2);
			if (current_object->screen_y >= 0xB8)
			{
				current_player->goal_step++;
				game->players_finished[current_object->player] = 0xFFu;
			}
			if (current_object->speed_z_int >= 0)
			{
				depth_2 = 0xFFF0u;
				queue_sprite_at_depth(&ignored_object, &depth_2);
				return;
			}
			queue_sprite_at_base(ignored_2);
			return;
		case 4:
			current_player->flags |= 8u;
			return;
		}
		break;
	}
}

/* State 0x20, hurt and tumbling: substate 0 costs 4 health (not in stage 8 before scroll 0x4000) with
   invulnerable_timer 0x258, substate 1 nothing; knocked flying (player_tumbling_start), it lands,
   bounces twice and lies until it walks off after 0x1E frames, or at once on the trackball or a jump.
   Out of health: knocked-out animation, then state 0x16. */
void player_state_tumbling(uint32_t depth, uint32_t cursor)
{
	uint16_t r1 = 0, knocked_out_palette = 0;
	uint32_t at_last_step = 0, facing = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, sprite_depth = 0;
	const void *knocked_out_animations = NULL;
	const struct knocked_out_entry *knocked_out_entry = NULL;
	uint8_t hurt_contact_delay = 0, health = 0;
	uint16_t state_timer = 0, state_timer_2 = 0;

	hurt_contact_delay = current_player->hurt_contact_delay;
	current_player->hurt_contact_delay = hurt_contact_delay - 1u;
	if ((int8_t)hurt_contact_delay <= 1)
	{
		current_player->hurt_contact_delay = 0;
		check_player_contacts(&depth, &cursor);
	}
	if (game->stage != 8u || game->scroll_position >= 0x3800u)
		push_player_out_of_wall(&ignored, &ignored_2, &cursor);
	current_player->state = 0x20u;
	switch (current_player->substate)
	{
	case 0:
	case 9:
		if (game->stage != 8u || game->scroll_position >= 0x4000u)
		{
			health = current_object->health;
			current_object->health = health - 4u;
			if ((int8_t)health <= 4)
				current_object->health = 0;
		}
		current_player->invulnerable_timer = 0x258;
		current_object->flags &= ~0x1000000u;
		player_tumbling_start(cursor);
		return;
	case 1:
		current_object->flags |= 0x1000000u;
		player_tumbling_start(cursor);
		return;
	case 2:
		player_tumbling_fly();
		return;
	case 3:
	case 5:
		state_timer = current_player->state_timer;
		current_player->state_timer = state_timer - 1u;
		if ((int16_t)state_timer <= 1)
		{
			current_player->substate++;
			current_object->speed_z = -0x40000;
			current_object->animation_timer = 0;
			current_object->animation_speed = 6u;
			current_object->animation_frame = 8u;
			current_object->speed_x = (int32_t)current_object->speed_x >> 1;
			current_object->speed_y = (int32_t)current_object->speed_y >> 1;
		}
		if ((int8_t)current_object->player_view.hurt_flash_period >= 0)
			flash_hurt_palette();
		find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		project_object(&ignored, &sprite_depth);
		keep_player_on_screen(sprite_depth);
		add_player_to_lists();
		sprite_depth = queue_sprite_at_base(sprite_depth);
		current_player->draw_depth = sprite_depth;
		return;
	case 4:
		current_object->speed_z += 0x6000u;
		current_player->previous_z = current_object->z;
		current_object->z += current_object->speed_z;
		current_player->previous_x = current_object->x;
		current_player->previous_y = current_object->y;
		current_object->x += current_object->speed_x;
		current_object->y += current_object->speed_y;
		if (current_object->floor_z_int <= current_object->z_int)
		{
			current_player->substate++;
			current_object->z = current_object->floor_z;
			current_object->speed_z = -0x40000;
			current_object->animation_timer = 0;
			current_object->animation_frame = 7u;
			animate_step_with_flags(&ignored_2, &ignored_6);
			if ((int8_t)current_object->player_view.hurt_flash_period >= 0)
				flash_hurt_palette();
			find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
			project_object(&ignored, &ignored_2);
			keep_player_on_screen(ignored_2);
			add_player_to_lists();
			r1 = queue_sprite_at_floor();
			current_player->draw_depth = r1;
			return;
		}
		if ((int8_t)current_object->animation_speed < 0)
		{
			if ((int8_t)current_object->player_view.hurt_flash_period >= 0)
				flash_hurt_palette();
			find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
			project_object(&ignored, &ignored_2);
			keep_player_on_screen(ignored_2);
			add_player_to_lists();
			r1 = queue_sprite_at_floor();
			current_player->draw_depth = r1;
			return;
		}
		animate_with_flags(&ignored_2, &ignored_6);
		if (current_object->animation_frame == 9u)
			current_object->animation_frame = 5u;
		if (current_object->animation_frame != 7u)
		{
			if ((int8_t)current_object->player_view.hurt_flash_period >= 0)
				flash_hurt_palette();
			find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
			project_object(&ignored, &ignored_2);
			keep_player_on_screen(ignored_2);
			add_player_to_lists();
			r1 = queue_sprite_at_floor();
			current_player->draw_depth = r1;
			return;
		}
		current_object->animation_speed = 0xFFu;
		if ((int8_t)current_object->player_view.hurt_flash_period >= 0)
			flash_hurt_palette();
		find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		project_object(&ignored, &ignored_2);
		keep_player_on_screen(ignored_2);
		add_player_to_lists();
		r1 = queue_sprite_at_floor();
		current_player->draw_depth = r1;
		return;
	case 6:
		current_object->speed_z += 0x6000u;
		current_player->previous_z = current_object->z;
		current_object->z += current_object->speed_z;
		current_player->previous_x = current_object->x;
		current_player->previous_y = current_object->y;
		current_object->x += current_object->speed_x;
		current_object->y += current_object->speed_y;
		if (current_object->z_int < current_object->floor_z_int)
		{
			if ((int8_t)current_object->animation_frame >= 0)
			{
				animate_with_flags(&ignored_2, &at_last_step);
				if (at_last_step != 0u)
					current_object->animation_frame = 0xFFu;
			}
		}
		else
		{
			current_player->substate++;
			current_object->z = current_object->floor_z;
			current_player->mishap_flag = 0u;
			current_object->sprite_palette = object_player_view_palette_list(current_object)->normal_palette;
			current_object->player_view.hurt_flash_timer = 0x7Fu;
			current_player->state_timer = 0x1E;
			if ((current_object->flags & 0x1000000u) == 0u)
			{
				current_object->flags |= 0x20000000u;
				current_player->invulnerable_timer = 0x78;
			}
			if (current_object->health > 0)
			{
				if ((int8_t)current_object->player_view.hurt_flash_period >= 0)
					flash_hurt_palette();
				find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
				project_object(&ignored, &ignored_2);
				keep_player_on_screen(ignored_2);
				add_player_to_lists();
				r1 = queue_sprite_at_floor();
				current_player->draw_depth = r1;
				return;
			}
			current_player->substate = 8u;
			knocked_out_animations = sonic_knocked_out_animations_data;
			knocked_out_palette = 0xA90u;
			if (current_object->kind != 0u)
			{
				knocked_out_animations = ray_knocked_out_animations_data;
				knocked_out_palette = 0xAA0u;
				if (current_object->kind != 1u)
				{
					knocked_out_animations = mighty_knocked_out_animations_data;
					knocked_out_palette = 0xA80u;
				}
			}
			current_object->sprite_palette &= ~0xFFFu;
			current_object->sprite_palette |= knocked_out_palette;
			facing = current_player->facing;
			knocked_out_entry = record_at(knocked_out_animations, (facing >> 2) * 4u);
			current_object->sprite_flags &= ~0x40u;
			current_object->sprite_flags |= knocked_out_entry->sprite_flags;
			object_set_animation(current_object, record_at(knocked_out_animations, knocked_out_entry->animation_offset));
			current_object->animation_frame = 0xFFu;
			current_object->animation_timer = 0;
			current_object->animation_speed = 3u;
		}
		if ((int8_t)current_object->player_view.hurt_flash_period >= 0)
			flash_hurt_palette();
		find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		project_object(&ignored, &ignored_2);
		keep_player_on_screen(ignored_2);
		add_player_to_lists();
		r1 = queue_sprite_at_floor();
		current_player->draw_depth = r1;
		return;
	case 7:
		state_timer_2 = current_player->state_timer;
		current_player->state_timer = state_timer_2 - 1u;
		if ((int16_t)state_timer_2 > 1)
		{
			start_jump_if_pressed();
			if (current_player->state == 4u)
			{
				current_object->flags &= ~4u;
				current_player->substate = 0u;
				current_object->speed = 0;
				current_player->animation_speed = 0;
				update_player_blink();
				find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
				current_object->z = current_object->floor_z;
				project_object(&ignored, &ignored_2);
				keep_player_on_screen(ignored_2);
				add_player_to_lists();
				if ((current_object->flags & 0x80000u) != 0u)
					return;
				queue_sprite_at_base(ignored_2);
				return;
			}
			read_player_trackball();
			if ((current_player->trackball_x | current_player->trackball_y) == 0u)
			{
				update_player_blink();
				find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
				current_object->z = current_object->floor_z;
				project_object(&ignored, &ignored_2);
				keep_player_on_screen(ignored_2);
				add_player_to_lists();
				if ((current_object->flags & 0x80000u) != 0u)
					return;
				queue_sprite_at_base(ignored_2);
				return;
			}
		}
		current_player->state = 1u;
		current_object->flags &= ~4u;
		current_player->substate = 0u;
		current_object->speed = 0;
		current_player->animation_speed = 0;
		update_player_blink();
		find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		current_object->z = current_object->floor_z;
		project_object(&ignored, &ignored_2);
		keep_player_on_screen(ignored_2);
		add_player_to_lists();
		if ((current_object->flags & 0x80000u) != 0u)
			return;
		queue_sprite_at_base(ignored_2);
		return;
	case 8:
		animate(&ignored_2, &ignored_7, &at_last_step);
		if ((uint8_t)at_last_step != 0u)
		{
			current_player->state = 0x16u;
			current_player->substate = 0u;
			current_object->sprite_palette = object_player_view_palette_list(current_object)->normal_palette;
		}
		project_object(&ignored, &ignored_2);
		keep_player_on_screen(ignored_2);
		queue_sprite_at_floor();
		return;
	}
}

/* Starts the tumble (substate 2): mishap_flag, hurt_contact_delay 0x78, speed_z -0x80000, player_status
   1 when out of health. A toucher of kind 0x17 gives no push (player_tumbling_launch); others knock it
   0x40000 along their direction (0x100 on floor type 0xD): 0 y-, 0x100 x+, 0x200 y+, else x-; then
   player_tumbling_set_launch_speed. */
void player_tumbling_start(uint32_t cursor)
{
	uint16_t knock_direction = 0;
	uint32_t knock_speed_x = 0, knock_speed_y = 0;
	struct object *object = NULL;
	uint32_t push_speed_4 = 0, push_speed = 0;

	current_object->flags &= ~4u;
	current_object->flags &= ~0x40u;
	current_object->flags &= ~0x2000u;
	current_player->control_lock = 0u;
	current_player->mishap_flag = 0xFFu;
	current_player->hurt_contact_delay = 0x78;
	current_player->substate = 2u;
	current_object->sprite_flags &= ~0xFu;
	current_object->sprite_flags |= 4u;
	if ((uint8_t)current_object->health == 0u)
		game->player_status[current_object->player] = 1u;
	current_object->speed_z = -0x80000;
	object = object_touched_by(current_object);
	if (object->kind == 0x17u)
	{
		current_object->speed = 0;
		current_object->speed_x = 0;
		current_object->speed_y = 0;
		player_tumbling_launch(object, cursor);
		return;
	}
	knock_speed_x = 0x40000u;
	knock_speed_y = 0u;
	if (current_object->floor_type != 0xDu)
		knock_direction = object->direction;
	else
		knock_direction = 0x100u;
	if (knock_direction == 0u)
	{
		push_speed_4 = knock_speed_x;
		knock_speed_x = knock_speed_y;
		knock_speed_y = 0u - push_speed_4;
		current_object->speed_x = knock_speed_x;
		current_object->speed_y = knock_speed_y;
		player_tumbling_set_launch_speed(object, cursor);
		return;
	}
	if (knock_direction != 0x200u)
	{
		if (knock_direction == 0x100u)
		{
			current_object->speed_x = knock_speed_x;
			current_object->speed_y = knock_speed_y;
			player_tumbling_set_launch_speed(object, cursor);
			return;
		}
		knock_speed_x = 0u - knock_speed_x;
		current_object->speed_x = knock_speed_x;
		current_object->speed_y = knock_speed_y;
		player_tumbling_set_launch_speed(object, cursor);
		return;
	}
	push_speed = knock_speed_x;
	knock_speed_x = knock_speed_y;
	knock_speed_y = push_speed;
	current_object->speed_x = knock_speed_x;
	current_object->speed_y = knock_speed_y;
	player_tumbling_set_launch_speed(object, cursor);
}

/* Unused: takes twice the toucher's speed_x and speed_y in place of player_tumbling_start's fixed push,
   then player_tumbling_set_launch_speed. */
void player_tumbling_knock_with_toucher_speed(struct object *toucher, uint32_t effect)
{
	current_object->speed_x = toucher->speed_x;
	current_object->speed_x = (uint32_t)current_object->speed_x << 1;
	current_object->speed_y = toucher->speed_y;
	current_object->speed_y = (uint32_t)current_object->speed_y << 1;
	player_tumbling_set_launch_speed(toucher, effect);
}

/* speed = 0x4000000 for a knocked-back tumble, then player_tumbling_launch. */
void player_tumbling_set_launch_speed(struct object *toucher, uint32_t effect)
{
	current_object->speed = 0x4000000;
	player_tumbling_launch(toucher, effect);
}

/* Turns the player to the toucher's direction (0x100 on floor type 0xD) and starts the character's
   tumble animation for its facing, its normal palette with a hurt flash every 3 frames, its voice (sound
   0x3A, 0x61 or 0x6E) and spawn_tumble_effect(effect); then the first frame of player_tumbling_fly. */
void player_tumbling_launch(struct object *toucher, uint32_t effect)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_3 = 0;
	const uint16_t *tumble_animations = NULL;

	if (current_object->floor_type != 0xDu)
		current_object->direction = toucher->direction;
	else
		current_object->direction = 0x100u;
	face_movement_direction(0u);
	tumble_animations = sonic_tumble_animations_data;
	if (current_object->kind != 0u)
	{
		tumble_animations = ray_tumble_animations_data;
		if (current_object->kind != 1u)
			tumble_animations = mighty_tumble_animations_data;
	}
	current_object->animation = address_of(tumble_animations) + tumble_animations[current_player->facing];
	current_object->animation_frame = 0u;
	current_object->animation_timer = 0;
	current_object->animation_speed = 4u;
	current_object->sprite_palette = object_player_view_palette_list(current_object)->normal_palette;
	current_object->player_view.hurt_flash_period = 3u;
	current_object->player_view.hurt_flash_timer = 3u;
	current_object->player_view.hurt_flash_on = 0u;
	sound_id = 0x3Au;
	if (current_object->kind != 0u)
	{
		sound_id = 0x61u;
		if (current_object->kind != 1u)
			sound_id = 0x6Eu;
	}
	play_sound(sound_id, &ignored, &ignored_3);
	spawn_tumble_effect(effect);
	player_tumbling_fly();
}

/* The tumble's flight: gravity 0x6000 a frame, moves, and steps back where the floor is 8 or more above
   it; tumble frames while hurt_contact_delay is above 0x50 or it is in the air (frames 5 and 6 when
   falling fast). On landing substate 3, frame 7, sound 0x20. Sorted at its floor (the previous one where
   there is none). */
void player_tumbling_fly(void)
{
	uint8_t pose_frame = 0, sound_id = 0;
	uint16_t depth = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	current_object->speed_z += 0x6000u;
	current_player->previous_z = current_object->z;
	current_object->z += current_object->speed_z;
	current_player->previous_x = current_object->x;
	current_player->previous_y = current_object->y;
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	if ((int16_t)(current_object->z_int - current_object->floor_z_int) >= 8)
	{
		current_object->x = current_player->previous_x;
		current_object->y = current_player->previous_y;
		current_object->floor_block = current_object->previous_floor_block;
		current_object->floor_z = current_object->previous_floor_z;
	}
	if (current_player->hurt_contact_delay > 0x50 || current_object->z_int < current_object->floor_z_int)
	{
		if (current_object->speed_z_int < 6)
		{
			animate_with_flags(&ignored_2, &ignored_6);
			if (current_object->animation_frame == 5u)
				current_object->animation_frame = 0xFFu;
		}
		else
		{
			pose_frame = 5u;
			if (current_object->speed_z_int >= 7)
				pose_frame = 6u;
			current_object->animation_frame = pose_frame;
			animate_step_with_flags(&ignored_2, &ignored_6);
		}
	}
	else
	{
		current_player->substate++;
		current_player->state_timer = 2;
		current_object->z = current_object->floor_z;
		current_object->animation_frame = 7u;
		animate_step_with_flags(&ignored_2, &ignored_6);
		sound_id = 0x20u;
		play_sound(sound_id, &ignored_2, &ignored_3);
	}
	add_player_to_lists();
	project_object(&ignored, &ignored_2);
	keep_player_on_screen(ignored_2);
	if (current_object->floor_block >= 0)
		depth = queue_sprite_at_floor();
	else
		depth = queue_sprite_at_previous_floor();
	current_player->draw_depth = depth;
}

/* State 0x1F, blown away: on its first frame the character's tumble animation, speed_z -0x80000 and
   speed_x -0x10000, mishap_flag, its voice (sound 0x3A, 0x61 or 0x6E) and a blown_away_effect_update
   object over it. It flies under gravity to screen y 0x108, then loses 8 health: player_respawn with
   health left, else state 0x16. */
void player_state_blown_away(uint32_t cursor)
{
	uint8_t sound_id = 0;
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	struct object *object = NULL;
	const uint16_t *tumble_animations = NULL;
	uint8_t health = 0;

	if (current_player->substate == 0u)
	{
		current_player->substate = 0xFFu;
		tumble_animations = sonic_tumble_animations_data;
		if (current_object->kind != 0u)
		{
			tumble_animations = ray_tumble_animations_data;
			if (current_object->kind != 1u)
				tumble_animations = mighty_tumble_animations_data;
		}
		current_object->animation = address_of(tumble_animations) + tumble_animations[2];
		current_object->animation_frame = 0u;
		current_object->animation_speed = 4u;
		current_object->animation_timer = 0;
		current_object->speed_z = -0x80000;
		current_object->speed_x = -0x10000;
		current_object->speed_y = 0;
		current_player->mishap_flag = 0xFFu;
		sound_id = 0x3Au;
		if (current_object->kind != 0u)
		{
			sound_id = 0x61u;
			if (current_object->kind != 1u)
				sound_id = 0x6Eu;
		}
		play_sound(sound_id, &ignored, &ignored_2);
		allocate_object(&free_count, &object);
		if (free_count != 0u)
		{
			object->sprite_flags = 0x1004u;
			object->sprite_palette = 0x8360u;
			object->sprite_offset_x = 0;
			object->sprite_offset_y = 0;
			object->flags = 0u;
			object_set_handler(object, FUNCTION_blown_away_effect_update);
			object_set_animation(object, blown_away_effect_animation_data);
			object->animation_frame = 0u;
			object->animation_speed = 4u;
			object->animation_timer = 0;
			object_set_parent(object, current_object);
		}
	}
	animate_with_flags(&ignored, &ignored_3);
	if ((uint8_t)current_object->animation_timer == current_object->animation_speed && current_object->animation_frame == 5u)
		current_object->animation_frame = 0xFFu;
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	current_object->speed_z += 0x6000u;
	current_object->z += current_object->speed_z;
	project_object(&ignored_4, &ignored);
	if (current_object->screen_y < 0x108)
	{
		queue_sprite(ignored);
		return;
	}
	health = current_object->health;
	current_object->health = health - 8u;
	if ((int8_t)health > 8)
		object_set_handler(current_object, FUNCTION_player_respawn);
	else
	{
		current_object->health = 0;
		current_player->state = 0x16u;
		current_player->substate = 0u;
	}
	queue_sprite(ignored);
}

/* The effect over a blown-away player (player_state_blown_away): at its parent's screen position,
   removed once that reaches screen y 0x100; cycles steps 0-2 of its animation at depth screen_y + 0x10. */
void blown_away_effect_update(void)
{
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	struct object *object = NULL, *ignored_object = NULL;

	object = object_parent(current_object);
	current_object->screen_x = object->screen_x;
	current_object->screen_y = object->screen_y;
	if (current_object->screen_y >= 0x100)
	{
		delete_current_object();
		return;
	}
	animate(&ignored, &ignored_2, &ignored_3);
	if ((uint8_t)current_object->animation_timer == current_object->animation_speed && current_object->animation_frame == 2u)
		current_object->animation_frame = 0xFFu;
	depth = (uint16_t)(current_object->screen_y + 0x10u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* State 0x1E, the game intro: waits until intro_character is its character, then requests path 0x14 once
   and moves as previous_state (player_move). */
void player_state_intro_turn(uint16_t depth, uint32_t cursor)
{
	if ((uint8_t)game->intro_character != current_object->kind)
		return;
	if (current_player->scene_step_seen == 0u)
	{
		current_player->scene_step_seen = 0xFFu;
		current_player->path_request = 0x14u;
	}
	current_player->state = current_player->previous_state;
	player_move(depth, cursor);
}

/* State 0x1C, the opening scene (game mode 0x10), by scene_step: in steps 1 and 4 the player runs toward
   the screen from its place in opening_scene_player_positions, growing until scene_timer 0x12C, shaken
   with the stage 6 quake, its voice at 0x140; in step 3 a still frame on opening_machine_object, scaled
   with it; hidden in steps 0 and 2. */
void player_state_opening_scene(void)
{
	uint8_t sound_id = 0;
	uint16_t character_frame = 0, shake = 0, sprite_height = 0, width = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, layout_row = 0, players_left = 0, position_record = 0, sprite_scale = 0, status_cursor = 0;
	const void *opening_voice_animation = NULL;
	const void *opening_run_animation = NULL;
	struct object *object = NULL, *ignored_object = NULL;
	uint8_t status = 0;

	switch (game->scene_step)
	{
	case 0:
	case 2:
		return;
	case 1:
	case 4:
		if (current_player->scene_step_seen != game->scene_step)
		{
			current_player->scene_step_seen = game->scene_step;
			opening_run_animation = sonic_opening_run_animation_data;
			if (current_object->kind != 0u)
			{
				opening_run_animation = ray_opening_run_animation_data;
				if (current_object->kind != 1u)
					opening_run_animation = mighty_opening_run_animation_data;
			}
			object_set_animation(current_object, opening_run_animation);
			current_object->animation_frame = 0u;
			current_object->animation_speed = 2u;
			current_object->animation_timer = 0;
			status_cursor = player_status_ADDRESS;
			players_left = 3u;
			layout_row = 0xFFFFFFFFu;
			do
			{
				status = mem_read8(status_cursor);
				status_cursor++;
				if (status == 0xFFu)
					layout_row++;
				players_left--;
			} while (players_left != 0u);
			position_record = opening_scene_player_positions_ADDRESS + layout_row * 0x12u + current_object->player * 3u * 2u;
			current_object->screen_x = OPENING_SCENE_POSITION(position_record)->screen_x;
			position_record += 2u;
			current_object->projected_y_int = OPENING_SCENE_POSITION(position_record - 0x2u)->projected_y;
			current_object->projected_y_fraction = 0u;
			position_record += 2u;
			current_player->scene_zoom_int = OPENING_SCENE_POSITION(position_record - 0x4u)->zoom;
			current_player->scene_zoom_fraction = 0u;
			position_record += 2u;
			spawn_intro_marker(position_record);
		}
		if ((uint16_t)game->scene_timer < 0x12Cu)
		{
			current_player->scene_zoom += 0x6000u;
			current_object->projected_y += 0x3000u;
		}
		current_object->sprite_scale = current_player->scene_zoom_int;
		current_object->screen_y = current_object->projected_y_int;
		shake = game->stage_06_shake_pixels;
		if (game->stage_06_shake_sign < 0)
			shake = (uint16_t)(0u - shake);
		current_object->screen_y += shake;
		if ((uint16_t)game->scene_timer != 0x140u)
		{
			animate(&ignored, &ignored_3, &ignored_4);
			depth = (uint16_t)current_object->screen_y;
			if (current_object->player != 1u && (int16_t)depth >= 0xED)
				depth = 0xEDu;
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		opening_voice_animation = sonic_opening_voice_animation_data;
		if (current_object->kind != 0u)
		{
			opening_voice_animation = ray_opening_voice_animation_data;
			if (current_object->kind != 1u)
				opening_voice_animation = mighty_opening_voice_animation_data;
		}
		object_set_animation(current_object, opening_voice_animation);
		sound_id = 0x36u;
		if (current_object->kind != 0u)
		{
			sound_id = 0x46u;
			if (current_object->kind != 1u)
				sound_id = 0x77u;
		}
		play_sound(sound_id, &ignored, &ignored_2);
		animate(&ignored, &ignored_3, &ignored_4);
		depth = (uint16_t)current_object->screen_y;
		if (current_object->player != 1u && (int16_t)depth >= 0xED)
			depth = 0xEDu;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 3:
		if (current_player->scene_step_seen != game->scene_step)
		{
			current_player->scene_step_seen = game->scene_step;
			current_object->sprite_flags = 0u;
			current_object->sprite_palette = object_player_view_palette_list(current_object)->normal_palette;
			character_frame = 0x1B58u;
			if (current_object->kind != 0u)
			{
				character_frame = 0x5278u;
				if (current_object->kind != 1u)
					character_frame = 0x36C0u;
			}
			current_object->sprite_frame = character_frame;
			width = 0u;
			sprite_height = 0x30u;
			if (current_object->player != 0u)
			{
				width = 0xFFE0u;
				sprite_height = 0x2Eu;
				if (current_object->player != 1u)
				{
					width = 0x20u;
					sprite_height = 0x2Eu;
				}
			}
			current_object->sprite_width = width;
			current_object->sprite_height = sprite_height;
		}
		object = game_opening_machine_object();
		current_object->sprite_scale = object->sprite_scale;
		current_object->screen_x = object->screen_x;
		current_object->screen_y = object->screen_y;
		sprite_scale = current_object->sprite_scale;
		current_object->screen_x += (int32_t)(current_object->sprite_width * sprite_scale) >> 8;
		current_object->screen_y += (int32_t)(current_object->sprite_height * sprite_scale) >> 8;
		depth = (uint16_t)(object->screen_y - 8u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
}

/* Unused: does nothing; a lone return after player_state_opening_scene's last jump. */
void player_state_opening_scene_spare_return(void)
{
}

/* Unused: does nothing; a lone return after the opening scene's shadow code, where shadow_update jumps
   in game mode 0x10. */
void shadow_update_spare_return(void)
{
}

/* State 0x18, the stage 0 and 5 scenes by scene_step: 0 moves as usual; 1 and 8 walk scene_path, then
   its players_finished entry; 2 waits at (0x1C0, 0x154D) for stage_05_switch_step to finish, then path
   0xE; 3 stands; 4 path 5; 5-6 hop on stage_00_geyser and rise; 7 shrinks away to the screen centre
   after a delay by character, sound 0x16, voice. */
void player_state_stage_scene(uint16_t depth, uint32_t cursor)
{
	uint8_t sound_id = 0;
	uint16_t y_shift = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, kind = 0, sprite_zoom = 0, x_shift = 0;
	const void *shrink_away_animation = NULL;
	const void *geyser_hop_animation = NULL;
	const uint16_t *standing_animations = NULL;
	const struct screen_point *position_record = NULL;
	uint16_t state_timer = 0, sprite_scale = 0;

	switch (game->scene_step)
	{
	case 0:
		player_move(depth, cursor);
		return;
	case 1:
	case 8:
		if (game->scene_step == current_player->scene_step_seen)
		{
			if (current_player->path_request != 0u || current_player->path != 0u)
			{
				current_player->state = current_player->previous_state;
				player_move(depth, cursor);
				return;
			}
			game->players_finished[current_object->player] = 0xFFu;
			return;
		}
		current_player->scene_step_seen = game->scene_step;
		current_object->flags |= 0x4000000u;
		current_player->control_lock = 0u;
		current_player->path_request = current_player->scene_path;
		game->stage_exit_started = 0xFFu;
		current_object->z = current_object->floor_z;
		current_player->state = current_player->previous_state;
		player_move(depth, cursor);
		return;
	case 2:
		if (game->scene_step != current_player->scene_step_seen)
		{
			current_player->scene_step_seen = game->scene_step;
			current_player->heading = 0x280u;
			current_object->speed = 0;
			current_player->path_request = 0xEu;
			current_player->control_lock = 0u;
			current_object->x = 0x1C00000;
			current_object->y = 0x154D0000;
		}
		if (game->stage_05_switch_step < 0)
		{
			player_move(depth, cursor);
			return;
		}
		return;
	case 3:
		if (game->scene_step == current_player->scene_step_seen)
		{
			project_object(&ignored_3, &ignored);
			queue_sprite_at_base(ignored);
			return;
		}
		current_player->scene_step_seen = game->scene_step;
		standing_animations = sonic_standing_animations_data;
		if (current_object->kind != 0u)
		{
			standing_animations = ray_standing_animations_data;
			if (current_object->kind != 1u)
				standing_animations = mighty_standing_animations_data;
		}
		current_object->animation = address_of(standing_animations) + standing_animations[current_player->facing];
		current_object->animation_frame = 0xFFu;
		animate_step_with_flags(&ignored, &ignored_2);
		project_object(&ignored_3, &ignored);
		queue_sprite_at_base(ignored);
		return;
	case 4:
		if (game->scene_step != current_player->scene_step_seen)
		{
			current_player->scene_step_seen = game->scene_step;
			current_player->path_request = 5u;
		}
		player_move(depth, cursor);
		return;
	case 5:
		geyser_hop_animation = sonic_geyser_hop_animation_data;
		if (current_object->kind != 0u)
		{
			geyser_hop_animation = ray_geyser_hop_animation_data;
			if (current_object->kind != 1u)
				geyser_hop_animation = mighty_geyser_hop_animation_data;
		}
		object_set_animation(current_object, geyser_hop_animation);
		current_object->animation_frame = 0u;
		current_object->animation_speed = 4u;
		current_object->animation_timer = 0;
		current_object->sprite_palette = object_player_view_palette_list(current_object)->normal_palette;
		current_player->scene_hop_z = 0;
		current_object->speed_z = -0x30000;
		current_object->x = 0x17D0000;
		current_object->y = 0x154D0000;
		y_shift = 0u;
		if (current_object->player != 0u)
		{
			y_shift = 0x20u;
			if (current_object->player != 1u)
				y_shift = (uint16_t)(0u - y_shift);
		}
		current_object->y_int += y_shift;
		sound_id = 0x36u;
		if (current_object->kind != 0u)
		{
			sound_id = 0x46u;
			if (current_object->kind != 1u)
				sound_id = 0x77u;
		}
		play_sound(sound_id, &ignored, &ignored_4);
		project_object(&ignored_3, &ignored);
		current_player->screen_x_int = current_object->projected_x;
		current_player->screen_x_fraction = 0u;
		queue_sprite(ignored);
		return;
	case 6:
		if (game->scene_timer <= 0x90)
		{
			current_object->floor_z = game_stage_00_geyser()->z;
			current_object->floor_z_int -= 0x20u;
			current_object->z = current_object->floor_z;
			kind = current_object->kind;
			current_object->speed_z += (uint16_t)(kind << 12) + 0x6000u;
			current_player->scene_hop_z += current_object->speed_z;
			current_object->z += current_player->scene_hop_z;
			if (current_player->scene_hop_z_int >= 0)
			{
				current_object->speed_z = -0x30000;
				current_player->scene_hop_z = 0;
			}
			animate(&ignored, &ignored_5, &ignored_2);
			update_screen_position(&ignored_3, &ignored);
			queue_sprite(ignored);
			return;
		}
		x_shift = 0u;
		if (current_object->kind != 0u)
		{
			x_shift = 0xFFFF0000u;
			if (current_object->kind != 1u)
				x_shift = 0x10000u;
		}
		current_player->screen_x -= x_shift;
		current_object->projected_x = current_player->screen_x_int;
		current_object->z_int -= 0xDu;
		animate(&ignored, &ignored_5, &ignored_2);
		update_screen_position(&ignored_3, &ignored);
		queue_sprite(ignored);
		return;
	case 7:
		if (game->scene_step != current_player->scene_step_seen)
		{
			current_player->scene_step_seen = game->scene_step;
			shrink_away_animation = sonic_shrink_away_animation_data;
			if (current_object->kind != 0u)
			{
				shrink_away_animation = ray_shrink_away_animation_data;
				if (current_object->kind != 1u)
					shrink_away_animation = mighty_shrink_away_animation_data;
			}
			object_set_animation(current_object, shrink_away_animation);
			current_object->animation_frame = 0u;
			current_object->animation_timer = 0;
			current_object->animation_speed = 4u;
			current_object->sprite_flags &= ~0xCu;
			position_record = &shrink_away_positions[current_object->kind];
			current_player->screen_x = (int16_t)(position_record->x - 0xA0u);
			current_object->projected_y = (int16_t)(position_record->y - 0x70u);
			current_player->scene_zoom = 0;
			current_player->state_timer = current_object->kind * 0x1Eu + 0x3Cu;
		}
		if ((uint16_t)current_player->state_timer == 1u)
		{
			sound_id = 0x16u;
			play_sound(sound_id, &ignored, &ignored_4);
			sound_id = 0x36u;
			if (current_object->kind != 0u)
			{
				sound_id = 0x37u;
				if (current_object->kind != 1u)
					sound_id = 0x77u;
			}
			play_sound(sound_id, &ignored, &ignored_4);
		}
		state_timer = current_player->state_timer;
		current_player->state_timer = state_timer - 1u;
		if ((int16_t)state_timer > 1)
			return;
		current_player->state_timer = 0;
		if ((int16_t)current_object->sprite_scale > 0x20)
		{
			current_player->scene_zoom += 8u;
			current_object->sprite_scale = divide_s32(0x8000u, current_player->scene_zoom + 0x10u);
			sprite_zoom = current_object->sprite_scale;
			current_object->screen_x = ((int32_t)(current_player->screen_x * sprite_zoom) >> 11) + 0xA0u;
			current_object->screen_y = ((int32_t)(current_object->projected_y * sprite_zoom) >> 11) + 0x70u;
			animate(&ignored, &ignored_5, &ignored_2);
			queue_sprite(ignored);
			return;
		}
		sprite_scale = current_object->sprite_scale;
		current_object->sprite_scale = sprite_scale - 1u;
		if ((int16_t)sprite_scale <= 1)
			return;
		sprite_zoom = current_object->sprite_scale;
		current_object->screen_x = ((int32_t)(current_player->screen_x * sprite_zoom) >> 11) + 0xA0u;
		current_object->screen_y = ((int32_t)(current_object->projected_y * sprite_zoom) >> 11) + 0x70u;
		animate(&ignored, &ignored_5, &ignored_2);
		queue_sprite(ignored);
		return;
	}
}

/* State 0x2F, stunned: unless contacts hurt it (state 0xD), it loses 4 health and shows its stunned
   frame (Ray animated) for 0x3C frames on its floor, then dies (state 0x16) with no health left, or
   plays its recovery animation and stands (state 0) facing direction 0x300 with control_lock 4. */
void player_state_stunned(uint32_t depth, uint32_t cursor)
{
	uint16_t stunned_frame = 0;
	uint32_t at_last_step = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	const void *stun_recover_animation = NULL;
	uint8_t health = 0;
	uint16_t state_timer = 0;

	check_zone_contact();
	check_player_contacts(&depth, &cursor);
	if (current_player->state == 0xDu)
	{
		player_dispatch_state((uint16_t)depth, cursor);
		return;
	}
	switch (current_player->substate)
	{
	case 0:
	case 3:
		current_player->substate++;
		current_object->flags &= ~0x40u;
		current_object->sprite_flags &= 0xFFBFu;
		current_object->sprite_palette = object_player_view_palette_list(current_object)->normal_palette;
		current_object->flags &= ~0x2000u;
		current_object->speed = 0;
		current_player->animation_speed = 0;
		current_player->mishap_flag = 0xFFu;
		current_player->state_timer = 0x3C;
		stunned_frame = 0x8410u;
		if (current_object->kind != 0u)
		{
			stunned_frame = 0x8450u;
			if (current_object->kind != 1u)
				stunned_frame = 0x83D0u;
		}
		current_object->sprite_frame = stunned_frame;
		if (current_object->kind == 1u)
		{
			object_set_animation(current_object, ray_stunned_animation_data);
			current_object->animation_speed = 4u;
			current_object->animation_frame = 0u;
			current_object->animation_timer = 0;
		}
		health = current_object->health;
		current_object->health = health - 4u;
		if ((int8_t)health <= 4)
			current_object->health = 0;
		break;
	case 1:
		break;
	case 2:
		animate(&ignored, &ignored_2, &at_last_step);
		if ((uint8_t)at_last_step != 0u)
		{
			current_player->state = 0u;
			current_player->substate = 0u;
			current_player->control_lock = 4u;
			current_object->direction = 0x300u;
			face_movement_direction(0u);
		}
		find_floor(&ignored_4, &ignored, &ignored_5, &ignored_6, &ignored_7);
		current_object->z = current_object->floor_z;
		update_screen_position(&ignored_4, &ignored);
		add_player_to_lists();
		queue_sprite_at_base(ignored);
		return;
	}
	state_timer = current_player->state_timer;
	current_player->state_timer = state_timer - 1u;
	if ((int16_t)state_timer > 1)
	{
		if (current_object->kind == 1u)
			animate(&ignored, &ignored_2, &ignored_3);
		find_floor(&ignored_4, &ignored, &ignored_5, &ignored_6, &ignored_7);
		current_object->z = current_object->floor_z;
		update_screen_position(&ignored_4, &ignored);
		add_player_to_lists();
		queue_sprite_at_base(ignored);
		return;
	}
	current_player->substate++;
	if (current_object->health <= 0)
	{
		current_player->state = 0x16u;
		current_player->substate = 0u;
		if (current_object->kind == 1u)
			animate(&ignored, &ignored_2, &ignored_3);
		find_floor(&ignored_4, &ignored, &ignored_5, &ignored_6, &ignored_7);
		current_object->z = current_object->floor_z;
		update_screen_position(&ignored_4, &ignored);
		add_player_to_lists();
		queue_sprite_at_base(ignored);
		return;
	}
	stun_recover_animation = sonic_stun_recover_animation_data;
	if (current_object->kind != 0u)
	{
		stun_recover_animation = ray_stun_recover_animation_data;
		if (current_object->kind != 1u)
			stun_recover_animation = mighty_stun_recover_animation_data;
	}
	object_set_animation(current_object, stun_recover_animation);
	current_object->animation_speed = 3u;
	current_object->animation_frame = 0xFFu;
	current_object->animation_timer = 0;
	if (current_object->kind == 1u)
		animate(&ignored, &ignored_2, &ignored_3);
	find_floor(&ignored_4, &ignored, &ignored_5, &ignored_6, &ignored_7);
	current_object->z = current_object->floor_z;
	update_screen_position(&ignored_4, &ignored);
	add_player_to_lists();
	queue_sprite_at_base(ignored);
}

/* State 0x34, choosing a character: on its first frame keeps game_frames in join_time and, in game mode
   0x1B, opens its chooser (start_character_chooser). Once the game mode is not 0x1B it starts the stage
   (handler player_start_stage, is_joining 0), its character becoming intro_character if none is set yet. */
void player_state_choosing_character(uint32_t cursor)
{
	if (current_player->substate != 0u)
	{
		if (game->game_mode != 0x1Bu)
		{
			object_set_handler(current_object, FUNCTION_player_start_stage);
			current_player->is_joining = 0u;
			if (game->intro_character < 0)
				game->intro_character = current_object->kind;
		}
		return;
	}
	current_player->substate = 0xFFu;
	current_player->join_time = game->game_frames;
	if (game->game_mode != 0x1Bu)
	{
		object_set_handler(current_object, FUNCTION_player_start_stage);
		current_player->is_joining = 0u;
		if (game->intro_character < 0)
			game->intro_character = current_object->kind;
		return;
	}
	start_character_chooser(cursor);
	if (game->game_mode != 0x1Bu)
	{
		object_set_handler(current_object, FUNCTION_player_start_stage);
		current_player->is_joining = 0u;
		if (game->intro_character < 0)
			game->intro_character = current_object->kind;
	}
}

/* State 0x39, game mode 0x20 (YOU FAILED): once you_failed_done is set it starts the continue countdown
   (state 0x23 with 9 seconds, player_status 0xFF, in_game 0); drawn until game_mode_timer reaches 0x3C. */
void player_state_you_failed(void)
{
	if (game->you_failed_done != 0u)
	{
		game->player_status[current_object->player] = 0xFFu;
		current_player->previous_z_low = 0u;
		current_player->in_game = 0;
		current_player->continue_seconds = 9;
		current_player->continue_frames = 0;
		current_player->state = 0x23u;
	}
	if (game->game_mode_timer >= 0x3C)
		return;
	queue_sprite(0u);
}

/* State 0x15, held by its holder (an object of kind 8 or 0xA): while substate is 0 or the holder's
   vine_bar.holding is set it hangs at the holder's x, y - 8 and z + 0x20, a rider, drawn at depth 0xFF;
   when it lets go, state 0x17 (hopping) at speed 0, run at once. */
void player_state_held(uint16_t depth, uint32_t cursor)
{
	uint32_t depth_2 = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL, *ignored_object = NULL;

	current_object->flags |= 0x10000u;
	if (current_player->substate == 0u || player_holder(current_player)->vine_bar.holding != 0u)
	{
		current_player->substate = 1u;
		object = player_holder(current_player);
		current_object->x = object->x;
		current_object->y = object->y;
		current_object->y_int -= 8u;
		current_object->z = object->z;
		current_object->z_int += 0x20u;
		update_player_blink();
		remember_platform();
		add_to_rider_list();
		project_object(&ignored, &ignored_2);
		depth_2 = 0xFFu;
		queue_sprite_at_depth(&ignored_object, &depth_2);
		return;
	}
	current_player->state = 0x17u;
	current_object->flags |= 0x200000u;
	current_object->flags &= ~0x10000u;
	current_player->substate = 0u;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_object->speed = 0;
	current_player->animation_speed = 0;
	player_dispatch_state(depth, cursor);
}

/* State 0x1D, stuck in an object of kind 0x11: runs its substate (player_stuck_begin,
   player_stuck_wait_release, player_stuck_shake, player_stuck_jump_out), then moves with that object
   (touched_by): its speed_z, and the word at its var_80 added to screen_x; drawn at draw_depth, which
   follows only while the object is still. */
void player_state_stuck(uint32_t cursor)
{
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	struct object *object = NULL, *ignored_object = NULL;

	switch (current_player->substate)
	{
	case 0:
		player_stuck_begin(cursor);
		break;
	case 1:
		player_stuck_wait_release();
		break;
	case 2:
		player_stuck_shake();
		break;
	case 3:
		player_stuck_jump_out();
		break;
	case 4:
		player_stuck_begin(cursor);
		break;
	}
	remember_platform();
	object = object_touched_by(current_object);
	if ((uint32_t)object->speed_z == 0u)
		current_player->draw_depth = current_object->screen_y - current_object->sprite_offset_y;
	else
		current_object->z += object->speed_z;
	update_screen_position(&ignored, &ignored_2);
	current_object->screen_x += object_touched_by(current_object)->propped_board.shake_dx;
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	keep_player_on_screen(ignored_2);
	depth = current_player->draw_depth;
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Substate 0 of state 0x1D: the character's stuck frame with its normal palette, control_lock and
   escape_progress 0, a stuck_effect_update object over the player, sign kind 0xD 0x28 above it
   (sign_show_while_player_busy) and sound 0x23. */
void player_stuck_begin(uint32_t object)
{
	struct object *object_2 = NULL;
	uint8_t sound_id = 0;
	uint16_t kind = 0, stuck_frame = 0, x_int = 0, y_int = 0, z = 0;
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	current_player->substate++;
	stuck_frame = 0x1A40u;
	if (current_object->kind != 0u)
	{
		stuck_frame = 0x5180u;
		if (current_object->kind != 1u)
			stuck_frame = 0x35C8u;
	}
	current_object->sprite_frame = stuck_frame;
	current_object->sprite_flags &= 0xFFBFu;
	current_object->sprite_palette = object_player_view_palette_list(current_object)->normal_palette;
	current_object->flags &= ~0x40u;
	current_object->flags &= ~0x2000u;
	current_player->control_lock = 0u;
	current_player->escape_progress = 0;
	allocate_object(&free_count, &object_2);
	if (free_count != 0u)
	{
		object_2->sprite_flags = 0x1004u;
		object_2->sprite_palette = 0x8380u;
		object_2->flags = 0u;
		object_2->sprite_offset_x = 0;
		object_2->sprite_offset_y = 0;
		object_2->projected_y = current_object->projected_y;
		object_2->projected_y_int += 0xAu;
		object_2->projected_x = current_object->projected_x;
		object_2->projected_x += 5u;
		object_2->z = current_object->z;
		object_set_handler(object_2, FUNCTION_stuck_effect_update);
		object_set_animation(object_2, stuck_effect_animation_data);
		object_2->animation_frame = 0u;
		object_2->animation_timer = 0;
		object_2->animation_speed = 2u;
		object_2->kind = current_object->kind;
		object_2->player = current_object->player;
		object_set_parent(object_2, current_object);
	}
	x_int = (uint16_t)current_object->x_int;
	y_int = (uint16_t)current_object->y_int;
	kind = 0xDu;
	z = (uint16_t)(current_object->z_int - 0x28u);
	spawn_sign_2(x_int, y_int, kind, z, address_of(object_2));
	sound_id = 0x23u;
	play_sound(sound_id, &ignored, &ignored_2);
	project_object(&ignored_3, &ignored);
}

/* Waits until the object it is stuck in (touched_by) has its word at var_80 back to 0, then substate 2:
   its animation restarted at speed 4 and the character's voice (sound 0x35, 0x31 or 0x3D). */
void player_stuck_wait_release(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if ((uint16_t)object_touched_by(current_object)->propped_board.shake_dx != 0u)
		return;
	current_player->substate++;
	current_object->animation_frame = 0u;
	current_object->animation_timer = 0;
	current_object->animation_speed = 4u;
	sound_id = 0x35u;
	if (current_object->kind != 0u)
	{
		sound_id = 0x31u;
		if (current_object->kind != 1u)
			sound_id = 0x3Du;
	}
	play_sound(sound_id, &ignored, &ignored_2);
}

/* Shaking free: escape_progress grows by the trackball's speed_int while it pushes at speed 0x100 or
   more toward headings 0x180-0x380, back to 0 otherwise; the stuck animation at 0, else one of three
   struggle animations by progress. At 0x10000 the escape animation, sound 0x2B and substate 3. */
void player_stuck_shake(void)
{
	uint8_t sound_id = 0;
	uint16_t trackball_y_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, speed = 0, struggle_index = 0, trackball_angle = 0, trackball_y = 0;
	const void *animation_3 = NULL;
	const void *animation_2 = NULL;
	const void *animation = NULL;

	read_player_trackball();
	speed = current_player->trackball_x;
	trackball_y = current_player->trackball_y;
	speed = speed * speed + trackball_y * trackball_y;
	speed = square_root(speed);
	speed &= 0xFFFFu;
	speed = speed * speed;
	if ((int32_t)speed > 0x5000000)
		speed = 0x5000000u;
	current_object->speed = speed;
	trackball_angle = (uint16_t)current_player->trackball_x;
	trackball_y_2 = (uint16_t)current_player->trackball_y;
	angle_of_vector(trackball_y_2, &trackball_angle, &ignored);
	current_player->target_heading = trackball_angle;
	if (current_object->speed_int < 0x100 || current_player->target_heading < 0x180 || current_player->target_heading > 0x380)
		current_player->escape_progress = 0;
	else
		current_player->escape_progress += (uint16_t)current_object->speed_int;
	if ((uint32_t)current_player->escape_progress == 0u)
	{
		animation = sonic_stuck_animation_data;
		if (current_object->kind != 0u)
		{
			animation = ray_stuck_animation_data;
			if (current_object->kind != 1u)
				animation = mighty_stuck_animation_data;
		}
		object_set_animation(current_object, animation);
		animate(&ignored_2, &ignored_3, &ignored_4);
		return;
	}
	animation_2 = sonic_stuck_struggle_animations_data;
	if (current_object->kind != 0u)
	{
		animation_2 = ray_stuck_struggle_animations_data;
		if (current_object->kind != 1u)
			animation_2 = mighty_stuck_struggle_animations_data;
	}
	struggle_index = (int32_t)current_player->escape_progress / 0x5555;
	if ((int16_t)struggle_index > 2)
		struggle_index = 2u;
	current_object->animation = *(const uint32_t *)record_at(animation_2, struggle_index * 4u);
	animate(&ignored_2, &ignored_3, &ignored_4);
	if (current_player->escape_progress < 0x10000)
		return;
	current_player->substate++;
	animation_3 = sonic_stuck_escape_animation_data;
	if (current_object->kind != 0u)
	{
		animation_3 = ray_stuck_escape_animation_data;
		if (current_object->kind != 1u)
			animation_3 = mighty_stuck_escape_animation_data;
	}
	object_set_animation(current_object, animation_3);
	current_object->animation_frame = 0xFFu;
	current_object->animation_timer = 0;
	current_object->animation_speed = 3u;
	sound_id = 0x2Bu;
	play_sound(sound_id, &ignored_2, &ignored_5);
}

/* Once the escape animation ends, bounces out: the character's bounce record 1 (direction, flip,
   animation), speed 0x4000000, speed_z -0x34000, state 0xE (bouncing) substate 1 for 0x14 frames. */
void player_stuck_jump_out(void)
{
	uint32_t at_last_step = 0, ignored = 0, ignored_2 = 0;
	const void *bounce_records = NULL;
	const struct player_bounce_record *bounce_record = NULL;

	animate(&ignored, &ignored_2, &at_last_step);
	if ((uint8_t)at_last_step == 0u)
		return;
	current_player->bounce_direction = 1u;
	bounce_records = sonic_bounce_records_data;
	if (current_object->kind != 0u)
	{
		bounce_records = ray_bounce_records_data;
		if (current_object->kind != 1u)
			bounce_records = mighty_bounce_records_data;
	}
	bounce_record = record_at(bounce_records, current_player->bounce_direction * 3u * 2u);
	current_object->direction = bounce_record->direction;
	current_object->sprite_flags &= ~0x40u;
	current_object->sprite_flags |= bounce_record->sprite_flags;
	object_set_animation(current_object, record_at(bounce_records, bounce_record->animation_offset));
	face_movement_direction(0u);
	current_object->speed = 0x4000000;
	current_object->speed_z = -0x34000;
	current_player->bounce_speed_z = -0x34000;
	current_player->bounce_step = 0x1A000;
	current_player->bounce_speed_z += current_player->bounce_step;
	set_speed_from_direction();
	current_object->sprite_frame = object_animation(current_object)->frames[1];
	current_object->animation_frame = 0u;
	current_object->animation_timer = 3;
	current_object->animation_speed = 3u;
	current_player->state_timer = 0x14;
	current_player->state = 0xEu;
	current_player->substate = 1u;
}

/* The object over a stuck player: follows propped_board_object down and its shake, drawn at its
   draw_depth (screen_y - 0x20 while the board is still); removed off screen. Animated while its player
   struggles (substates 0, 1, 4), sprite 0x1AA8 in substate 2, sprite 0x1AB0 with the animation over once
   the player bounces out (state 0xE). */
void stuck_effect_update(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, off_screen = 0;

	current_object->z += game_propped_board_object()->speed_z;
	update_screen_position(&ignored, &ignored_2);
	if ((uint32_t)game_propped_board_object()->speed_z == 0u)
		current_object->stuck_effect.draw_depth = current_object->screen_y - 0x20u;
	off_screen = check_left_screen();
	if (off_screen != 0u)
	{
		delete_current_object();
		return;
	}
	if ((int8_t)current_object->animation_frame < 0)
	{
		current_object->screen_x += game_propped_board_object()->propped_board.shake_dx;
		depth = current_object->stuck_effect.draw_depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	r14 = PLAYER_BLOCK(1) + ((uint32_t)current_object->player << 9);
	switch (PLAYER(r14)->substate)
	{
	case 0:
	case 1:
	case 4:
		animate(&ignored_2, &ignored_3, &ignored_4);
		break;
	case 2:
		current_object->sprite_frame = 0x1AA8u;
		current_object->sprite_palette = 0x8390u;
		break;
	case 3:
		break;
	}
	if (PLAYER(r14)->state == 0xEu)
	{
		current_object->sprite_frame = 0x1AB0u;
		current_object->animation_frame = 0xFFu;
	}
	current_object->screen_x += game_propped_board_object()->propped_board.shake_dx;
	depth = current_object->stuck_effect.draw_depth;
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* State 0x38, the stage 0xB sequence by ending_step: walks path 0x4D, then stands facing direction 0
   (stage_b_path_done); when sliding_door_opened, restarts the scroll and walks path 0x50 (the first one
   plays sound 0x94 and its voice); once stage_trigger_bits is set and cleared it runs off on path 0x53
   (state 0x13) with escape_countdown_running. */
void player_state_stage_b_sequence(uint32_t depth, uint32_t cursor)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	const uint16_t *standing_animations = NULL;

	for (;;)
	{
		switch (current_player->ending_step)
		{
		case 0:
		case 6:
			current_player->ending_step++;
			current_player->path_request = 0x4Du;
			current_player->control_lock = 0u;
			current_object->z = current_object->floor_z;
			player_move(depth, cursor);
			return;
		case 1:
		case 3:
			break;
		case 2:
			if (game->sliding_door_opened != 0u)
			{
				current_player->ending_step++;
				current_player->path_request = 0x50u;
				game->scroll_mode = 0u;
				game->scroll_speed = 5u;
				if (game->stage_b_sound_done != 0u)
				{
					update_screen_position(&ignored, &ignored_3);
					queue_sprite(ignored_3);
					return;
				}
				game->stage_b_sound_done = 0xFFu;
				sound_id = 0x94u;
				play_sound(sound_id, &ignored_3, &ignored_4);
				sound_id = 0x58u;
				if (current_object->kind != 0u)
				{
					sound_id = 0x4Eu;
					if (current_object->kind != 1u)
						sound_id = 0x60u;
				}
				play_sound(sound_id, &ignored_3, &ignored_4);
			}
			update_screen_position(&ignored, &ignored_3);
			queue_sprite(ignored_3);
			return;
		case 4:
			if (game->stage_trigger_bits != 0u)
				current_player->ending_step++;
			update_screen_position(&ignored, &ignored_3);
			queue_sprite(ignored_3);
			return;
		case 5:
			if (game->stage_trigger_bits != 0u)
			{
				update_screen_position(&ignored, &ignored_3);
				queue_sprite(ignored_3);
				return;
			}
			current_player->ending_done = 0xFFu;
			game->escape_countdown_running = 0xFFu;
			current_player->state = 0x13u;
			current_player->path_request = 0x53u;
			update_screen_position(&ignored, &ignored_3);
			queue_sprite(ignored_3);
			return;
		}
		if (current_player->path_request != 0u || current_player->path != 0u)
		{
			current_player->state = current_player->previous_state;
			player_move(depth, cursor);
			return;
		}
		current_player->ending_step++;
		current_player->control_lock = 0u;
		current_object->direction = 0u;
		face_movement_direction(ignored);
		standing_animations = sonic_standing_animations_data;
		if (current_object->kind != 0u)
		{
			standing_animations = ray_standing_animations_data;
			if (current_object->kind != 1u)
				standing_animations = mighty_standing_animations_data;
		}
		current_object->animation = address_of(standing_animations) + standing_animations[current_player->facing];
		current_player->stage_b_path_done = 0xFFu;
		current_object->animation_frame = 0u;
		animate_step_with_flags(&depth, &ignored_2);
	}
}
