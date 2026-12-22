/**
 *    Name:        stage/events.c
 *    Description: the scripted game modes run_game_mode jumps into and what they spawn: platforms, rocks, lightning, message boxes, the escape alarm and countdown
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Stage 0xB's escape alarm: on its first frame sets bit 0x4000 in the NBG0-3 and bitmap blend words (and
   in escape_alarm_stray_flags, which nothing reads), colour offsets red 0, blue and green 0x40; then
   every 2 frames blue and green swing between 0x28 and 0x3F, sound 0x19 at each end. Removed when
   escape_seconds is 0. */
void escape_alarm_flash(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (game->escape_seconds == 0u)
	{
		delete_current_object();
		return;
	}
	if (current_object->escape_alarm_flash.started == 0u)
	{
		game->mixer_nbg0_blend |= 0x4000u;
		game->mixer_nbg1_blend |= 0x4000u;
		game->mixer_nbg2_blend |= 0x4000u;
		game->mixer_nbg3_blend |= 0x4000u;
		game->mixer_bitmap_blend |= 0x4000u;
		game->escape_alarm_stray_flags |= 0x4000u;
		game->color_offset_red = 0u;
		game->color_offset_blue = 0x40u;
		game->color_offset_green = 0x40u;
		current_object->escape_alarm_flash.counting_up = 0u;
		current_object->escape_alarm_flash.step_timer = 0;
		current_object->escape_alarm_flash.started++;
	}
	current_object->escape_alarm_flash.step_timer++;
	if (current_object->escape_alarm_flash.step_timer < 2)
		return;
	current_object->escape_alarm_flash.step_timer = 0;
	if (current_object->escape_alarm_flash.counting_up != 0u)
	{
		game->color_offset_blue++;
		game->color_offset_green++;
		if (game->color_offset_blue == 0x3Fu)
		{
			current_object->escape_alarm_flash.counting_up = 0u;
			sound_id = 0x19u;
			play_sound(sound_id, &ignored, &ignored_2);
		}
	}
	else
	{
		game->color_offset_blue--;
		game->color_offset_green--;
		if (game->color_offset_blue == 0x28u)
		{
			current_object->escape_alarm_flash.counting_up = 1u;
			sound_id = 0x19u;
			play_sound(sound_id, &ignored, &ignored_2);
		}
	}
}

/* Game mode 0x0F step 0 (nothing sets that mode): scene_timer 0, scroll_mode 0 at speed 3
   (scroll_speed_low), scene_step + 1. */
void event_0f_start(void)
{
	game->scene_timer = 0;
	game->scroll_mode = 0u;
	game->scroll_speed_low = 3;
	game->scene_step++;
}

/* Game mode 0x0F step 1: scene_timer + 1; from 0x3C the scroll stops (scroll_mode 1); at 0x78
   event_0f_message_cursor = event_0f_messages, step 2 and scene_timer 0. */
void event_0f_stop_scroll(void)
{
	game->scene_timer++;
	if (game->scene_timer >= 0x3C)
		game->scroll_mode = 1u;
	if (game->scene_timer >= 0x78)
	{
		game->scene_timer = 0;
		game_set_event_0f_message_cursor(game, event_0f_messages_data);
		game->scene_step++;
	}
}

/* Game mode 0x0F step 2: scene_timer + 1, and the next event_0f_messages record whose time has come
   opens a message box (spawn_message_box with its x, y, kind and frames); at 0x258 scroll_mode 0 at
   speed 5 and game mode 3. Nothing sets game mode 0x0F. */
void event_0f_show_messages(uint32_t *p_frames, uint32_t *p_box)
{
	uint16_t frames = (uint16_t)*p_frames;
	uint16_t kind = 0, screen_x = 0, screen_y = 0;
	const struct event_0f_message *cursor = NULL;
	uint16_t show_time = 0;

	game->scene_timer++;
	cursor = game_event_0f_message_cursor(game);
	show_time = cursor->show_time;
	if ((int16_t)show_time <= game->scene_timer)
	{
		screen_x = cursor->screen_x;
		screen_y = cursor->screen_y;
		kind = cursor->kind;
		frames = cursor->frames;
		game->event_0f_message_cursor = address_of(&cursor->frames) + 2u;
		*p_box = spawn_message_box(screen_x, screen_y, kind, frames, *p_box);
	}
	if (game->scene_timer >= 0x258)
	{
		game->scroll_mode = 0u;
		game->scroll_speed_low = 5;
		game->game_mode = 3u;
	}
	*p_frames = (*p_frames & 0xFFFF0000u) | frames;
}

/* Unused: falling_rock_count rocks from falling_rocks: x, y, z, speed x and y (<< 12) and an animation
   each, palette 0x8240, sprite_flags 0x1000, animation speed 4, handler falling_rock_bounce; stops when
   no object is free. */
void spawn_falling_rocks(struct object *object)
{
	uint32_t free_count = 0, rocks_left = 0;
	const struct falling_rock *rock_record = NULL;

	rocks_left = falling_rock_count;
	rock_record = falling_rocks_data;
	do
	{
		allocate_object_outside_loop(&free_count, &object);
		if (free_count == 0u)
			break;
		object->x_int = rock_record->x;
		object->x_fraction = 0u;
		object->y_int = rock_record->y;
		object->y_fraction = 0u;
		object->z_int = rock_record->z;
		object->z_fraction = 0u;
		object->sprite_flags = 0x1000u;
		object->sprite_palette = 0x8240u;
		object->sprite_offset_x = 0;
		object->sprite_offset_y = 0;
		object->flags = 0u;
		object_set_handler(object, FUNCTION_falling_rock_bounce);
		object->speed_x = (uint32_t)rock_record->speed_x << 12;
		object->speed_y = (uint32_t)rock_record->speed_y << 12;
		object->speed_z = 0;
		object->animation_frame = 0u;
		object->animation_speed = 4u;
		object->animation_timer = 0;
		object->animation = rock_record->animation;
		rock_record++;
		rocks_left--;
	} while (rocks_left != 0u);
}

/* Unused: a rock from spawn_falling_rocks: moves by speed_x/speed_y and falls (gravity 0x6000,
   find_floor), bouncing off its floor at half the speed while that is over 0x20000, then lies still
   (flag 0x400); animated while it moves and drawn (queue_sprite) until check_left_screen sees it leave. */
void falling_rock_bounce(void)
{
	uint32_t bounce_speed = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, off_screen = 0;

	if ((current_object->flags & 0x400u) != 0u)
	{
		project_object(&ignored, &ignored_2);
		off_screen = check_left_screen();
		if (off_screen == 0u)
		{
			queue_sprite(ignored_2);
			return;
		}
		delete_current_object();
		return;
	}
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	current_object->speed_z += 0x6000u;
	current_object->z += current_object->speed_z;
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	if (current_object->z_int < current_object->floor_z_int)
	{
		animate(&ignored_2, &ignored_6, &ignored_7);
		project_object(&ignored, &ignored_2);
		off_screen = check_left_screen();
		if (off_screen == 0u)
		{
			queue_sprite(ignored_2);
			return;
		}
		delete_current_object();
		return;
	}
	current_object->z = current_object->floor_z;
	bounce_speed = (int32_t)current_object->speed_z >> 1;
	if ((int32_t)bounce_speed > 0x20000)
	{
		current_object->speed_z = 0u - bounce_speed;
		animate(&ignored_2, &ignored_6, &ignored_7);
		project_object(&ignored, &ignored_2);
		off_screen = check_left_screen();
		if (off_screen == 0u)
		{
			queue_sprite(ignored_2);
			return;
		}
		delete_current_object();
		return;
	}
	current_object->flags |= 0x400u;
	animate(&ignored_2, &ignored_6, &ignored_7);
	project_object(&ignored, &ignored_2);
	off_screen = check_left_screen();
	if (off_screen == 0u)
	{
		queue_sprite(ignored_2);
		return;
	}
	delete_current_object();
}

/* Game mode 0x0C step 0: scene_timer 0x3C, the rollers behind the door (spawn_door_rollers), scene_step
   + 1, scroll_mode 0 at scroll_speed 2. */
void event_0c_start(uint32_t *p_block_offset, uint32_t *p_slope_height, uint32_t *p_object)
{
	game->scene_timer = 0x3C;
	spawn_door_rollers(p_block_offset, p_slope_height, p_object);
	game->scene_step++;
	game->scroll_mode = 0u;
	game->scroll_speed = 2u;
}

/* Game mode 0x0C step 1: the scroll stops (scroll_mode 1) once scene_timer is down to 0x1E; at 0x3C, its
   first frame, camera_shake_active and sound 0xF; when scene_timer runs out, step 2 with scene_timer
   0x3C. */
uint32_t event_0c_first_quake(uint32_t write_index_address)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0;
	uint16_t time_left = 0;

	if (game->scene_timer <= 0x1E)
		game->scroll_mode = 1u;
	if ((uint16_t)game->scene_timer == 0x3Cu)
	{
		game->camera_shake_active = 1u;
		sound_id = 0xFu;
		play_sound(sound_id, &ignored, &write_index_address);
	}
	time_left = game->scene_timer;
	game->scene_timer = time_left - 1u;
	if ((int16_t)time_left <= 1)
	{
		game->scene_step++;
		game->scene_timer = 0x3C;
	}
	return write_index_address;
}

/* Game mode 0x0C step 2: camera_shake_active and sound 0xF at scene_timer 0x3C (its first frame),
   spawn_walls every frame; when scene_timer runs out, step 3 with scene_timer 0xA and sound 0xA. */
void event_0c_second_quake(uint32_t *p_part_size, uint32_t *p_point_y, uint32_t *p_z, uint32_t *p_wall)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t time_left = 0;

	if ((uint16_t)game->scene_timer == 0x3Cu)
	{
		game->camera_shake_active = 1u;
		sound_id = 0xFu;
		play_sound(sound_id, &ignored, p_part_size);
	}
	spawn_walls(&ignored, p_part_size, &ignored_2, p_point_y, p_z, p_wall);
	time_left = game->scene_timer;
	game->scene_timer = time_left - 1u;
	if ((int16_t)time_left <= 1)
	{
		game->scene_step++;
		game->scene_timer = 0xA;
		sound_id = 0xAu;
		play_sound(sound_id, &ignored, p_part_size);
	}
}

/* Game mode 0x0C step 3: when scene_timer runs out (0xA frames), game mode 3 and scroll_mode 7
   (following the players). */
void event_0c_finish(void)
{
	uint16_t time_left = 0;

	time_left = game->scene_timer;
	game->scene_timer = time_left - 1u;
	if ((int16_t)time_left <= 1)
	{
		game->game_mode = 3u;
		game->scroll_mode = 7u;
	}
}

/* Stage 5's end, by scene_step: 0-1 the stage frame with goal_unlocked set until check_stage_clear moves
   to game mode 0x17 (kept at 0x0A); 2 run_stage_05_switch to stage 0 and its stone platform, 0xB4
   frames; 3 Eggman's booth and a message box; 4 a 0x3C-frame quake; 5 the geyser and the rocks; 6-7
   update_stage_00_exit_scene, then game mode 2. */
void update_stage_05_event(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor, uint32_t *p_rock_y)
{
	uint8_t sound_id = 0, spawned = 0;
	uint16_t kind = 0, screen_x = 0, screen_y = 0;
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, scroll_y = 0;
	struct object *object_2 = NULL;
	const struct rock_debris_piece *piece_record = NULL;

	spawned = (uint8_t)(game->scene_step * 3u);
	switch (game->scene_step)
	{
	case 0:
	case 8:
		game->scene_timer = 0;
		game->unused_stage_05_event_long = 0u;
		game->scene_step++;
	case 1:
		update_player_summary(&speed, p_count, &ignored_2, &object);
		{
			struct object unwritten;
			struct object *made_count = &unwritten;
			struct object *made_cycle = &unwritten;
			update_scroll(&position, &speed, p_speed_value, &ignored_3, &made_count, &made_cycle, &ignored_2, &object, p_rock_y);
			if (made_count != &unwritten)
				*p_count = address_of(made_count);
			if (made_cycle != &unwritten)
				*p_cycle = address_of(made_cycle);
		}
		update_stage_tile_layers(&ignored, &position, &ignored_4, p_speed_value, &ignored_3, p_count, p_cycle, &ignored_2, &object);
		check_hits(&ignored, &position, &ignored_4, p_speed_value, &ignored_3, p_count, &ignored_5);
		check_walls((uint16_t)ignored);
		check_platforms(&ignored, &ignored_6, &ignored_4, p_speed_value, &ignored_3, p_count, p_cycle, p_list_cursor, &ignored_5);
		game->goal_unlocked = 0xFFu;
		check_stage_clear(p_count, p_list_cursor, &ignored_5);
		if (game->game_mode == 0x17u)
		{
			game->game_mode = 0xAu;
			game->scene_step++;
			game->scene_timer = 0;
			game->goal_scroll_position = 0xFFFFu;
		}
		break;
	case 2:
		if (game->stage_05_switch_step >= 0)
		{
			run_stage_05_switch(speed, &position, p_speed_value, &object);
			if ((uint8_t)game->stage_05_switch_step == 2u)
			{
				allocate_object_outside_loop(&free_count, &object_2);
				if (free_count != 0u)
					object_set_handler(object_2, FUNCTION_stage_00_platform_start);
			}
			if (game->stage_05_switch_step < 0)
				load_stage_map_pointers(&ignored, &ignored_2);
		}
		find_nearby_floor_blocks(&ignored, &ignored_4, p_speed_value, &ignored_3, p_count, &ignored_2, &ignored_5);
		check_hits(&ignored, &position, &ignored_4, p_speed_value, &ignored_3, p_count, &ignored_5);
		check_walls((uint16_t)ignored);
		check_platforms(&ignored, &ignored_6, &ignored_4, p_speed_value, &ignored_3, p_count, p_cycle, p_list_cursor, &ignored_5);
		game->scene_timer++;
		if (game->scene_timer >= 0xB4)
		{
			game->scene_step++;
			game->scene_timer = 0;
			game->stage_init_flags &= ~0x20u;
		}
		break;
	case 3:
		if ((uint16_t)game->scene_timer == 0u)
			spawn_eggman_booth(spawned, 0u, speed, &position, &object);
		if ((uint16_t)game->scene_timer == 0xAu)
		{
			kind = 0x10u;
			*p_count = (*p_count & ~0xFFFFu) | 0xB4u;
			screen_y = 0x50u;
			stage_05_event_show_message(position, screen_y, kind, object, p_speed_value, p_count, p_cycle, p_list_cursor);
			return;
		}
		stage_05_event_step_3_frame(position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	case 4:
		game->camera_shake_active = 1u;
		game->camera_shake_length = 0x200u;
		game->camera_shake_wave = 0x200u;
		scroll_y = update_camera_with_shake();
		{
			struct object unwritten;
			struct object *made_count = &unwritten;
			struct object *made_cycle = &unwritten;
			update_scroll(&scroll_y, &speed, p_speed_value, &ignored_3, &made_count, &made_cycle, &ignored_2, &object, p_rock_y);
			if (made_count != &unwritten)
				*p_count = address_of(made_count);
			if (made_cycle != &unwritten)
				*p_cycle = address_of(made_cycle);
		}
		update_stage_tile_layers(&ignored, &scroll_y, &ignored_4, p_speed_value, &ignored_3, p_count, p_cycle, &ignored_2, &object);
		check_hits(&ignored, &scroll_y, &ignored_4, p_speed_value, &ignored_3, p_count, &ignored_5);
		check_walls((uint16_t)ignored);
		check_platforms(&ignored, &ignored_6, &ignored_4, p_speed_value, &ignored_3, p_count, p_cycle, p_list_cursor, &ignored_5);
		if ((uint16_t)game->scene_timer == 1u || (uint16_t)game->scene_timer == 0x3Bu)
		{
			sound_id = 0xFu;
			play_sound(sound_id, &ignored, &ignored_6);
		}
		game->scene_timer++;
		if (game->scene_timer >= 0x3C)
			game->scene_step++;
		break;
	case 5:
		allocate_object_outside_loop(&free_count, &object_2);
		if (free_count != 0u)
		{
			object_2->flags = 0u;
			object_set_handler(object_2, FUNCTION_stage_00_geyser_rise);
			game_set_stage_00_geyser(object_2);
		}
		*p_list_cursor = LINKED(WORK_RAM, game->stage_00_platform);
		screen_x = (uint16_t)OBJECT(*p_list_cursor)->screen_x;
		*p_rock_y = (*p_rock_y & ~0xFFFFu) | (uint16_t)OBJECT(*p_list_cursor)->screen_y;
		*p_count = stage_00_rock_count;
		piece_record = stage_00_rock_pieces_data;
		do
		{
			allocate_object_outside_loop(&free_count, &object_2);
			if (free_count == 0u)
				break;
			object_2->sprite_flags = piece_record->sprite_flags;
			object_2->screen_x = screen_x;
			object_2->screen_x += piece_record->offset_x;
			object_2->screen_y = *p_rock_y;
			object_2->screen_y += piece_record->offset_y;
			object_2->speed_x_fraction = piece_record->speed_x;
			object_2->speed_y_fraction = piece_record->speed_y;
			object_set_animation(object_2, record_at(rock_debris_animations_data, piece_record->animation_offset));
			object_2->sprite_palette = 0x8240u;
			object_2->projected_x = (uint32_t)object_2->screen_x << 4;
			object_2->projected_y_fraction = (uint32_t)object_2->screen_y << 4;
			object_2->animation_frame = 0u;
			object_2->animation_speed = 4u;
			object_2->animation_timer = 0;
			object_2->flags = 0u;
			object_2->sprite_scale = 0x100u;
			object_set_handler(object_2, FUNCTION_rock_debris_fly);
			(*p_count)--;
			piece_record++;
		} while (*p_count != 0u);
		game->scene_timer = 0;
		sound_id = 6u;
		play_sound(sound_id, &ignored, &ignored_6);
		game->scene_step++;
		break;
	case 6:
		game->scene_timer++;
		if (game->scene_timer >= 0x1E)
			update_stage_00_exit_scene(object, p_speed_value, p_list_cursor);
		if ((uint16_t)game->scene_timer == 5u)
		{
			sound_id = 6u;
			play_sound(sound_id, &ignored, &ignored_6);
		}
		else if ((uint16_t)game->scene_timer == 0x30u)
		{
			sound_id = 6u;
			play_sound(sound_id, &ignored, &ignored_6);
		}
		if (game->scene_timer >= 0x186)
		{
			game->scene_step++;
			game->scene_timer = 0;
		}
		break;
	case 7:
		update_stage_00_exit_scene(object, p_speed_value, p_list_cursor);
		game->scene_timer++;
		if (game->scene_timer >= 0x12C)
			game->game_mode = 2u;
		break;
	}
}

/* Unused: like step 3's message, with message box kind 0x11 (sprite 0x65E8) at y 0x40 for 0x78 frames. */
void stage_05_event_show_message_11(uint32_t part_size, uint32_t box)
{
	uint16_t kind = 0, screen_y = 0;
	uint32_t frames = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	kind = 0x11u;
	frames = 0x78u;
	screen_y = 0x40u;
	stage_05_event_show_message(part_size, screen_y, kind, box, &ignored, &frames, &ignored_2, &ignored_3);
}

/* Unused: the same with message box kind 0x12 (sprite 0x65F0) at y 0x40 for 0x1E frames. */
void stage_05_event_show_message_12(uint32_t part_size, uint32_t box)
{
	uint16_t kind = 0, screen_y = 0;
	uint32_t frames = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	kind = 0x12u;
	frames = 0x1Eu;
	screen_y = 0x40u;
	stage_05_event_show_message(part_size, screen_y, kind, box, &ignored, &frames, &ignored_2, &ignored_3);
}

/* update_stage_05_event's step 3 at scene_timer 0xA: spawn_message_box(0xA0, screen_y, kind, frames) and
   sound 0x70, then stage_05_event_step_3_frame. */
void stage_05_event_show_message(uint32_t part_size, uint16_t screen_y, uint16_t kind, uint32_t box, uint32_t *p_sag, uint32_t *p_frames, uint32_t *p_z, uint32_t *p_platform)
{
	uint32_t sag = *p_sag;
	uint8_t sound_id = 0;
	uint16_t screen_x = 0;
	uint32_t ignored = 0;

	screen_x = 0xA0u;
	box = spawn_message_box(screen_x, screen_y, kind, (uint16_t)*p_frames, box);
	sound_id = 0x70u;
	play_sound(sound_id, &ignored, &part_size);
	stage_05_event_step_3_frame(part_size, box, &sag, p_frames, p_z, p_platform);
	*p_sag = (*p_sag & 0xFFFF0000u) | (sag & 0xFFFFu);
}

/* A frame of update_stage_05_event's step 3: spawn_walls and the contact checks (check_hits,
   check_walls, check_platforms); scene_timer + 1, and at 0xA0 the next step with scene_timer 0. */
void stage_05_event_step_3_frame(uint32_t part_size, uint32_t wall, uint32_t *p_sag, uint32_t *p_point_y, uint32_t *p_z, uint32_t *p_platform)
{
	uint32_t sag = *p_sag;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	spawn_walls(&ignored, &part_size, &ignored_2, p_point_y, p_z, &wall);
	check_hits(&ignored, &part_size, &ignored_3, &sag, &ignored_2, p_point_y, &ignored_4);
	check_walls((uint16_t)ignored);
	check_platforms(&ignored, &ignored_5, &ignored_3, &sag, &ignored_2, p_point_y, p_z, p_platform, &ignored_4);
	game->scene_timer++;
	if (game->scene_timer >= 0xA0)
	{
		game->scene_step++;
		game->scene_timer = 0;
	}
	*p_sag = (*p_sag & 0xFFFF0000u) | (sag & 0xFFFFu);
}

/* Waits while stage_05_switch_step is 2, then sets up the stone platform: sprite 0x6FF8, palette 0x9040,
   sprite_flags 0x1000, at x 0x185, y 0x1545, z 0 (project_object); stage_00_platform = it, handler
   stage_00_platform_stand. */
void stage_00_platform_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if ((uint8_t)game->stage_05_switch_step == 2u)
		return;
	current_object->sprite_flags = 0x1000u;
	current_object->sprite_frame = 0x6FF8u;
	current_object->sprite_palette = 0x9040u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->x_int = 0x185;
	current_object->x_fraction = 0u;
	current_object->y_int = 0x1545;
	current_object->y_fraction = 0u;
	current_object->z = 0;
	project_object(&ignored, &ignored_2);
	object_set_handler(current_object, FUNCTION_stage_00_platform_stand);
	game_set_stage_00_platform(current_object);
	stage_00_platform_stand();
}

/* The stone platform under the players: while game_mode is below 0x0A or scene_step below 5 it is queued
   0x3C buckets behind its depth (at most bucket 0xFF); at step 5 it takes palette 0x9030 and
   stage_00_platform_break_animation, moves (projected_x + 4, projected_y - 0x13) and goes on as
   stage_00_platform_break. */
void stage_00_platform_stand(void)
{
	uint16_t screen_y = 0;
	uint32_t bucket = 0, ignored = 0;

	if ((int8_t)(game->game_mode - 0xAu) < 0 || (int8_t)game->scene_step < 5)
	{
		update_screen_position(&bucket, &ignored);
		screen_y = (uint16_t)current_object->screen_y;
		bucket = depth_to_bucket(bucket, screen_y);
		bucket = (uint16_t)(bucket + 0x3Cu);
		if ((int16_t)bucket > 0xFF)
			bucket = 0xFFu;
		queue_sprite_in_bucket(bucket);
		return;
	}
	if (game->scene_step != 5u)
	{
		stage_00_platform_break();
		return;
	}
	current_object->sprite_palette = 0x9030u;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 2u;
	current_object->animation_timer = 0;
	object_set_animation(current_object, stage_00_platform_break_animation_data);
	current_object->projected_x += 4u;
	current_object->projected_y_int -= 0x13u;
	object_set_handler(current_object, FUNCTION_stage_00_platform_break);
	stage_00_platform_break();
}

/* The platform breaking up: animates and is queued 0x3C buckets in front of its depth (depth_to_bucket -
   0x3C); removed once screen_y reaches 0x130. */
void stage_00_platform_break(void)
{
	uint16_t screen_y = 0;
	uint32_t bucket = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	animate(&ignored, &ignored_2, &ignored_3);
	update_screen_position(&bucket, &ignored);
	if (current_object->screen_y < 0x130)
	{
		screen_y = (uint16_t)current_object->screen_y;
		bucket = depth_to_bucket(bucket, screen_y);
		bucket = (uint16_t)(bucket - 0x3Cu);
		queue_sprite_in_bucket(bucket);
		return;
	}
	delete_current_object();
}

/* The top of the water spout bursting from stage_00_platform: starts at its position, z - 8, with
   stage_00_geyser_animation, and rises by speed_z from the stage_00_geyser_speeds steps (cursor kept in
   floor_z); every 0x1C of rise, 8 times, it adds a column segment (stage_00_geyser_column_start).
   Removed below screen y 0x130. */
void stage_00_geyser_rise(void)
{
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	const struct geyser_rise_step *cursor = NULL;
	struct object *object = NULL, *object_2 = NULL;
	uint16_t speed_y_fraction = 0, speed_z_int = 0, speed_x_int = 0;
	uint32_t flags = 0;

	flags = current_object->flags;
	current_object->flags = flags | 4u;
	if ((flags & 4u) == 0u)
	{
		current_object->sprite_flags = 0x1000u;
		current_object->sprite_frame = 0x6F38u;
		current_object->sprite_palette = 0x1010u;
		current_object->sprite_offset_x = 0;
		current_object->sprite_offset_y = 0;
		object = game_stage_00_platform();
		current_object->projected_x = object->projected_x;
		current_object->projected_y = object->projected_y;
		current_object->z = object->z;
		current_object->z_int -= 8u;
		current_object->animation_frame = 0u;
		current_object->animation_speed = 2u;
		current_object->animation_timer = 2;
		object_set_animation(current_object, stage_00_geyser_animation_data);
		current_object->speed_x_int = 0x2B;
		current_object->speed_x_fraction = 8u;
		object_set_floor_z(current_object, stage_00_geyser_speeds_data);
		current_object->speed_y_fraction = 0u;
		current_object->speed_z = 0;
	}
	speed_y_fraction = current_object->speed_y_fraction;
	current_object->speed_y_fraction = speed_y_fraction - 1u;
	if ((int16_t)speed_y_fraction <= 1)
	{
		cursor = rom_pointer(current_object->floor_z);
		current_object->speed_y_fraction = cursor->frames;
		current_object->speed_z = (uint32_t)cursor->rise_speed << 12;
		current_object->floor_z = address_of(&cursor->rise_speed) + 2u;
	}
	current_object->z -= current_object->speed_z;
	if (current_object->speed_x_fraction != 0u)
	{
		speed_z_int = current_object->speed_z_int;
		speed_x_int = current_object->speed_x_int;
		current_object->speed_x_int = speed_x_int - speed_z_int;
		if ((int16_t)speed_x_int <= (int16_t)speed_z_int)
		{
			current_object->speed_x_fraction--;
			current_object->speed_x_int = 0x1C;
			allocate_object(&free_count, &object_2);
			if (free_count != 0u)
			{
				object_set_handler(object_2, FUNCTION_stage_00_geyser_column_start);
				object_set_parent(object_2, current_object);
			}
		}
	}
	update_screen_position(&ignored, &ignored_2);
	if (current_object->screen_y < 0x130)
	{
		animate(&ignored_2, &ignored_3, &ignored_4);
		queue_sprite(ignored_2);
		return;
	}
	delete_current_object();
}

/* A new column segment: sprite_flags 0x1000, palette 0x1010, at stage_00_platform's projected position
   with z + 8, then stage_00_geyser_column_rise. */
void stage_00_geyser_column_start(void)
{
	struct object *object = NULL;

	current_object->sprite_flags = 0x1000u;
	current_object->sprite_palette = 0x1010u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	object = game_stage_00_platform();
	current_object->projected_x = object->projected_x;
	current_object->projected_y = object->projected_y;
	current_object->z = object->z;
	current_object->z_int += 8u;
	object_set_handler(current_object, FUNCTION_stage_00_geyser_column_rise);
	stage_00_geyser_column_rise();
}

/* A segment of the water column under the geyser's top (parent): rises with it (z - its speed_z), takes
   stage_00_geyser_column_sprites[its animation_frame] and is drawn, until it is below screen y 0x130,
   when it is removed. */
void stage_00_geyser_column_rise(void)
{
	uint32_t ignored = 0, ignored_2 = 0;
	struct object *object = NULL;

	object = object_parent(current_object);
	current_object->z -= object->speed_z;
	current_object->sprite_frame = stage_00_geyser_column_sprites[object->animation_frame];
	update_screen_position(&ignored, &ignored_2);
	if (current_object->screen_y < 0x130)
	{
		queue_sprite(ignored_2);
		return;
	}
	delete_current_object();
}

/* A stone fragment in screen space: its 1/16-pixel position (projected_x, projected_y_fraction) moves by
   speed_x_fraction/speed_y_fraction, screen = position / 16, removed 0x20 off the screen. Pieces whose
   sprite_flags have no bits above 0xFFF grow (zoom + 0x30 a frame, removed at 0x600). Animated, bucket
   1. */
void rock_debris_fly(void)
{
	uint8_t bucket = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	current_object->projected_x += current_object->speed_x_fraction;
	current_object->screen_x = (int16_t)current_object->projected_x >> 4;
	current_object->projected_y_fraction += current_object->speed_y_fraction;
	current_object->screen_y = (int16_t)current_object->projected_y_fraction >> 4;
	if ((uint16_t)(current_object->screen_x + 0x20u) >= 0x180u || (uint16_t)(current_object->screen_y + 0x20u) >= 0x120u)
	{
		delete_current_object();
		return;
	}
	if ((current_object->sprite_flags & ~0xFFFu) == 0u)
	{
		current_object->sprite_scale += 0x30u;
		if ((int16_t)current_object->sprite_scale >= 0x600)
		{
			delete_current_object();
			return;
		}
	}
	animate(&ignored, &ignored_2, &ignored_3);
	bucket = 1u;
	queue_sprite_in_bucket(bucket);
}

/* Game mode 0x1C step 1: follow_base_speed 5, scroll_mode_low 7 (1 while no_player_in_play); at
   scroll_position 0x7E9F step 2, scene_timer 0x1E and event_1c_ride_phase 0xFF. */
void event_1c_follow(void)
{
	game->follow_base_speed = 5u;
	game->scroll_mode_low = 7u;
	if (game->no_player_in_play != 0u)
		game->scroll_mode_low = 1u;
	if (game->scroll_position >= 0x7E9Fu)
	{
		game->scene_step++;
		game->scene_timer = 0x1E;
		game->event_1c_ride_phase = 0xFFu;
	}
}

/* Game mode 0x1C step 2: follow_base_speed 0, scroll_mode_low 1 (stopped); when scene_timer runs out,
   step 3 and event_1c_riding 0xFF. */
void event_1c_stop(void)
{
	uint16_t time_left = 0;

	game->follow_base_speed = 0u;
	game->scroll_mode_low = 1u;
	time_left = game->scene_timer;
	game->scene_timer = time_left - 1u;
	if ((int16_t)time_left <= 1)
	{
		game->scene_step++;
		game->event_1c_riding = 0xFFu;
	}
}

/* Game mode 0x1C step 3: scroll_mode_low 0 at scroll_speed_low 0xF. */
void event_1c_scroll(void)
{
	game->scroll_mode_low = 0u;
	game->scroll_speed_low = 0xF;
}

/* Game mode 0x18 (stage 0x11, the ending): scene_step 0xFF on its first frame, next_stage_slot_request
   0, joining_closed 0xFF, build_ending_scene, the floor blocks, the restart point, every spawner and the
   contact checks; when every player_status is 0, game mode 7 (saved_game_mode keeps the mode). */
void update_ending(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_platform)
{
	struct object *ignored_object = NULL;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (game->scene_step == 0u)
		game->scene_step = 0xFFu;
	game->next_stage_slot_request = 0u;
	game->joining_closed = 0xFFu;
	build_ending_scene(&position, &speed, p_speed_value, p_count, p_cycle, &object);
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
	check_platforms(&ignored, &ignored_6, &ignored_4, p_speed_value, &ignored_2, p_count, p_cycle, p_platform, &ignored_5);
	if ((game->player_status[0] | game->player_2_status | game->player_3_status | game->player_status_spare) == 0u)
	{
		game->saved_game_mode = game->game_mode;
		game->game_mode = 7u;
		game->game_mode_timer = 0;
	}
}

/* Stage 6's lightning: the first call (stage_init_flags 0x1000) starts stage_06_lightning_cursor at
   stage_06_lightning_strikes; when scene_timer reaches the next record's time, a bolt at its screen x/y
   with its animation, palette 0x9110, sprite_flags 0x1008, handler stage_06_lightning_animate, and sound
   0xB. Waits while no object is free. */
void spawn_stage_06_lightning(uint32_t *p_record, uint32_t *p_bolt)
{
	uint32_t bolt = *p_bolt;
	uint8_t sound_id = 0;
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0, record = 0;
	uint16_t strike_time = 0;
	uint32_t init_flags = 0;

	init_flags = game->stage_init_flags;
	game->stage_init_flags = init_flags | 0x1000u;
	if ((init_flags & 0x1000u) == 0u)
		game_set_stage_06_lightning_cursor(game, stage_06_lightning_strikes_data);
	record = game->stage_06_lightning_cursor;
	strike_time = STAGE_06_LIGHTNING_STRIKE(record)->strike_time;
	record += 2u;
	if ((int16_t)strike_time <= game->scene_timer)
	{
		{
			struct object unwritten;
			struct object *made_bolt = &unwritten;
			allocate_object_outside_loop(&free_count, &made_bolt);
			if (made_bolt != &unwritten)
				bolt = address_of(made_bolt);
		}
		if (free_count != 0u)
		{
			OBJECT(bolt)->sprite_flags = 0x1008u;
			OBJECT(bolt)->sprite_palette = 0x9110u;
			OBJECT(bolt)->flags = 0u;
			object_set_handler(OBJECT(bolt), FUNCTION_stage_06_lightning_animate);
			OBJECT(bolt)->screen_x = STAGE_06_LIGHTNING_STRIKE(record - 0x2u)->screen_x;
			record += 2u;
			OBJECT(bolt)->screen_y = STAGE_06_LIGHTNING_STRIKE(record - 0x4u)->screen_y;
			record += 2u;
			OBJECT(bolt)->animation = STAGE_06_LIGHTNING_STRIKE(record - 0x6u)->animation;
			OBJECT(bolt)->animation_frame = 0u;
			OBJECT(bolt)->animation_timer = 0;
			OBJECT(bolt)->animation_speed = 4u;
			record += 4u;
			game->stage_06_lightning_cursor = record;
			sound_id = 0xBu;
			play_sound(sound_id, &ignored, &ignored_2);
		}
	}
	*p_record = record;
	*p_bolt = bolt;
}

/* A lightning bolt: animates and is drawn while current_game_mode is 0x10; removed at the end of its
   animation or once the game mode changes. */
void stage_06_lightning_animate(void)
{
	uint32_t at_last_step = 0, ignored = 0, ignored_2 = 0;

	if (game->current_game_mode == 0x10u)
	{
		animate(&ignored, &ignored_2, &at_last_step);
		if ((uint8_t)at_last_step == 0u)
		{
			queue_sprite(ignored);
			return;
		}
	}
	delete_current_object();
}

/* Opens a message box: allocate_object_outside_loop, then place_message_box with screen_x, screen_y,
   kind and frames; hands back the box (left as it was when no object is free). */
uint32_t spawn_message_box(uint16_t screen_x, uint16_t screen_y, uint16_t kind, uint16_t frames, uint32_t box)
{
	uint32_t free_count = 0;

	{
		struct object unwritten;
		struct object *made_box = &unwritten;
		allocate_object_outside_loop(&free_count, &made_box);
		if (made_box != &unwritten)
			box = address_of(made_box);
	}
	if (free_count == 0u)
		return box;
	place_message_box(screen_x, screen_y, kind, frames, pointer_if_any(box));
	return box;
}

/* Unused: spawn_message_box with allocate_object instead of allocate_object_outside_loop. */
void spawn_message_box_2(uint16_t screen_x, uint16_t screen_y, uint16_t kind, uint16_t frames, uint32_t box)
{
	struct object *box_2 = NULL;
	uint32_t free_count = 0;

	allocate_object(&free_count, &box_2);
	if (free_count == 0u)
		return;
	place_message_box(screen_x, screen_y, kind, frames, box_2);
}

/* Sets up box as a message box: at screen_x, screen_y, frames kept in speed_x_fraction, and from
   message_box_kinds[kind] its sprite, palette, full width (speed_x_int) and height (sprite_height);
   sprite_flags 0x9000, width 0, handler message_box_show, and sprite_scale = the word at +6 of its
   frame's record (sprite_frames). */
void place_message_box(uint16_t screen_x, uint16_t screen_y, uint32_t kind, uint16_t frames, struct object *box)
{
	box->screen_x = screen_x;
	box->screen_y = screen_y;
	box->speed_x_fraction = frames;
	kind = (uint16_t)kind * 8u + message_box_kinds_ADDRESS;
	box->sprite_frame = MESSAGE_BOX_KIND(kind)->sprite_frame;
	kind += 2u;
	box->sprite_palette = MESSAGE_BOX_KIND(kind - 0x2u)->palette;
	kind += 2u;
	box->speed_x_int = MESSAGE_BOX_KIND(kind - 0x4u)->width;
	box->sprite_height = MESSAGE_BOX_KIND(kind - 0x4u)->height;
	box->sprite_flags = 0x9000u;
	box->flags = 0u;
	box->sprite_width = 0;
	object_set_handler(box, FUNCTION_message_box_show);
	box->sprite_scale = mem_read16(LINKED(game->sprite_frames, box->sprite_frame) + 6u);
}

/* A message box: while its frames (speed_x_fraction) last, sprite_width grows 0x18 a frame up to the
   full width (speed_x_int); then it shrinks 0x18 a frame and is removed. Drawn in bucket 0, on top. */
void message_box_show(void)
{
	uint8_t bucket = 0;
	uint16_t speed_x_fraction = 0, sprite_width = 0;

	speed_x_fraction = current_object->speed_x_fraction;
	current_object->speed_x_fraction = speed_x_fraction - 1u;
	if ((int16_t)speed_x_fraction > 1)
	{
		current_object->sprite_width += 0x18u;
		if (current_object->speed_x_int < current_object->sprite_width)
			current_object->sprite_width = current_object->speed_x_int;
		bucket = 0u;
		queue_sprite_in_bucket(bucket);
		return;
	}
	current_object->speed_x_fraction = 0u;
	sprite_width = current_object->sprite_width;
	current_object->sprite_width = sprite_width - 0x18u;
	if ((int16_t)sprite_width > 0x18)
	{
		bucket = 0u;
		queue_sprite_in_bucket(bucket);
		return;
	}
	delete_current_object();
}

/* Sets up the escape's countdown: two pool 2 digit sprites (palette 0xF60, centre x 0xA0 in projected_x,
   y 0x80) into escape_tens_digit and escape_units_digit; escape_countdown_frames 0, escape_seconds 0x14
   (20), escape_started and escape_countdown_running 0. */
void start_escape_countdown(uint32_t *p_free_stack, uint32_t *p_count, uint32_t *p_digit)
{
	uint32_t digit = *p_digit;
	uint32_t count = 0, digit_slot = 0, ignored = 0;

	digit_slot = escape_tens_digit_ADDRESS;
	count = 2u;
	do
	{
		{
			struct object unwritten;
			struct object *made_digit = &unwritten;
			allocate_object_2(&ignored, p_free_stack, &made_digit);
			if (made_digit != &unwritten)
				digit = address_of(made_digit);
		}
		OBJECT(digit)->sprite_flags = 0u;
		OBJECT(digit)->sprite_palette = 0xF60u;
		OBJECT(digit)->projected_x = 0xA0;
		OBJECT(digit)->screen_y = 0x80;
		OBJECT(digit)->sprite_scale = 1u;
		mem_write16(digit_slot, digit);
		count--;
		digit_slot += 2u;
	} while (count != 0u);
	game->escape_countdown_frames = 0;
	game->escape_seconds = 0x14u;
	game->escape_started = 0u;
	game->escape_countdown_running = 0u;
	*p_count = count;
	*p_digit = digit;
}

/* While escape_started: escape_countdown_frames + 1 (held at 0x3B until escape_countdown_running is set)
   and at 0x3C escape_seconds - 1. The seconds are drawn on top as two digits (escape_countdown_digits)
   whose zoom grows with the frames (frames * 9); the tens only when not 0, the units centred then. */
void update_escape_countdown(void)
{
	uint32_t ignored = 0, seconds = 0, seconds_bcd = 0, tens_digit = 0;
	uint16_t tens = 0;

	if (game->escape_started == 0u)
		return;
	if (game->escape_countdown_running != 0u || game->escape_countdown_frames < 0x3B)
	{
		game->escape_countdown_frames++;
		if (game->escape_countdown_frames >= 0x3C)
		{
			game->escape_countdown_frames = 0;
			game->escape_seconds--;
		}
	}
	seconds = game->escape_seconds;
	convert_to_bcd(&seconds, &ignored);
	game->escape_seconds_bcd = seconds;
	game->escape_digit_scale = (uint8_t)game->escape_countdown_frames * 9u;
	current_object = game_escape_tens_digit();
	current_object->sprite_scale = game->escape_digit_scale;
	current_object->screen_x = current_object->projected_x - ((uint16_t)(current_object->sprite_scale * 0xCu) >> 8);
	seconds_bcd = game->escape_seconds_bcd;
	tens = seconds_bcd >> 4;
	tens_digit = tens;
	if (tens != 0u)
	{
		current_object->sprite_frame = escape_countdown_digits[tens_digit];
		queue_sprite_on_top();
	}
	current_object = game_escape_units_digit();
	current_object->sprite_scale = game->escape_digit_scale;
	if ((game->escape_seconds_bcd & 0xF0u) == 0u)
		current_object->screen_x = current_object->projected_x;
	else
		current_object->screen_x = ((uint16_t)(current_object->sprite_scale * 0xCu) >> 8) + current_object->projected_x;
	seconds_bcd = game->escape_seconds_bcd;
	current_object->sprite_frame = escape_countdown_digits[seconds_bcd & 0xFu];
	queue_sprite_on_top();
}

/* Spawns the escape alarm (allocate_object_outside_loop): an object with handler escape_alarm_flash,
   started 0. */
void start_escape_alarm_flash(uint32_t flash)
{
	uint32_t free_count = 0;
	struct object *object = NULL;

	allocate_object_outside_loop(&free_count, &object);
	if (free_count != 0u)
	{
		object->escape_alarm_flash.started = 0u;
		object_set_handler(object, FUNCTION_escape_alarm_flash);
	}
}
