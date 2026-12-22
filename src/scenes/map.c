/**
 *    Name:        scenes/map.c
 *    Description: the map screen between stages (game mode 4): the wipe, the island map, the trail, the markers, Eggman
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Game mode 4, the map screen, by map_screen_step: 0 the window wipe in around the stage
   (map_wipe_in_windows, start_window_wipe), bit 0x4000 set in the mixer blend words, 1 the fade
   (update_fade), 2 spawns map_intro_update, 3-5 waits while the map's objects run. Its caller
   (game_mode_stage_end_fade) goes to game mode 2 at step 5. */
uint32_t run_map_screen(uint32_t bottom_speed, uint32_t object)
{
	uint32_t free_count = 0;
	const void *record = NULL;
	struct object *object_2 = NULL;

	switch (game->map_screen_step)
	{
	case 0:
	case 6:
		break;
	case 1:
		update_fade(0u);
		if (game->fade_kind < 0)
			game->map_screen_step++;
		return bottom_speed;
	case 2:
		allocate_object_outside_loop(&free_count, &object_2);
		if ((uint8_t)free_count != 0u)
		{
			object_set_handler(object_2, FUNCTION_map_intro_update);
			object_2->map_intro.timer = 0;
			object_2->animation_frame = 0u;
			object_2->map_intro.base_x = game->window_wipe_left;
			object_2->map_intro.base_y = game->window_wipe_top;
			object_2->map_intro.step_x = 0;
			object_2->map_intro.step_y = 0;
			object_2->map_intro.offset_x = 0;
			object_2->map_intro.offset_y = 0;
			game->map_screen_step++;
		}
		return bottom_speed;
	case 3:
	case 4:
	case 5:
		return bottom_speed;
	}
	game->mixer_text_blend |= 0x4000u;
	game->mixer_nbg0_blend |= 0x4000u;
	game->mixer_nbg1_blend |= 0x4000u;
	game->mixer_nbg2_blend |= 0x4000u;
	game->mixer_nbg3_blend |= 0x4000u;
	game->mixer_bitmap_blend |= 0x4000u;
	set_halves32(&game->mixer_sprite_control, program_halves32(&game->mixer_sprite_control) | (0x8000u));
	game->fade_kind = 0;
	game->fade_speed = 1u;
	game->window_wipe_closing = 0u;
	record = record_at(map_wipe_in_windows_data, game->stage * 6u);
	bottom_speed = start_window_wipe(record);
	game->map_screen_step++;
	return bottom_speed;
}

/* Unused: a step of run_map_screen that its jump table does not list: update_screen_wipe until the four
   edges are done (edges_done & 0xF = 0xF), then map_screen_step + 1. */
void run_map_screen_wait_for_wipe(uint32_t edges_done)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	update_screen_wipe(&ignored, &ignored_2, &ignored_3, &edges_done);
	if ((uint8_t)edges_done == 0xFu)
		game->map_screen_step++;
}

/* The map screen's first object, by animation_frame. Step 0 adds 4, so steps 1-3 (the icon from
   stage_map_icons flying to the corner) never run; 4 loads the island map (map_monitor_script) and
   Eggman's head (map_eggman_head_script) and starts the fade; 6 fades in over the markers, then spawns
   map_screen_update; 7 removes it. */
void map_intro_update(void)
{
	uint16_t icon_y = 0;
	uint32_t object_2 = 0, dest = 0, free_count = 0, ignored = 0, ignored_2 = 0, palette_list = 0, script = 0, stage_number = 0, step_y = 0;
	struct object *object = NULL;

	switch (current_object->animation_frame)
	{
	case 0:
	case 8:
		current_object->animation_frame++;
		current_object->animation_frame++;
		current_object->animation_frame++;
		current_object->animation_frame++;
		current_object->map_intro.timer++;
		if (current_object->map_intro.timer >= 0x1E)
			game->map_screen_active = 0xFFu;
		return;
	case 1:
		current_object->animation_frame++;
		return;
	case 2:
		step_y = (int32_t)((0x10u - (uint16_t)current_object->map_intro.base_y) << 16) / 0x3C;
		current_object->map_intro.step_x = (int32_t)((0x20u - (uint16_t)current_object->map_intro.base_x) << 16) / 0x3C;
		current_object->map_intro.step_y = step_y;
		current_object->map_intro.timer = 0x3C;
		video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP);
		video_backdrop_colour(0u);
		current_object->animation_frame++;
		stage_number = game->stage;
		game->map_stage_icon = stage_map_icons[stage_number & 0x7FFFu];
		return;
	case 3:
		move_map_stage_icon();
		return;
	case 4:
		video_display_off();
		game->display_off_frames = 2u;
		game->nbg0_scroll_x_int = 0u;
		game->nbg0_scroll_y_int = 0u;
		video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP);
		video_backdrop_colour(0u);
		video_mode_clear(VIDEO_MODE_TILE_BANK);
		game->vblank_copies_pending = 0u;
		game->vblank_copy_count = 0u;
		palette_list = tile_bank_0_palette_list_ADDRESS;
		load_palette_list(palette_list, &ignored, &dest);
		script = map_monitor_script_ADDRESS;
		run_vram_script(&ignored_2, &script, &dest);
		script = map_eggman_head_script_ADDRESS;
		game->nbg2_scroll_x = 0u;
		game->nbg2_scroll_y = 0u;
		run_vram_script(&ignored_2, &script, &dest);
		set_halves32(&game->nbg0_pages, 0x1010101u);
		set_halves32(&game->nbg2_pages, 0u);
		game->fade_kind = 2;
		game->fade_speed = 1u;
		game->fade_step = 0u;
		current_object->animation_frame++;
		game->mixer_nbg0_blend |= 0x4000u;
		game->mixer_nbg3_blend |= 0x4000u;
		update_fade((uint16_t)ignored_2);
		return;
	case 5:
		video_planes_hide(VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
		video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_2);
		current_object->animation_frame++;
		return;
	case 6:
		update_fade(0u);
		if (game->color_offset_red != 0x3Fu)
		{
			draw_map_markers_and_trail();
			return;
		}
		allocate_object_outside_loop(&free_count, &object);
		if ((uint8_t)free_count != 0u)
		{
			game->mixer_nbg0_blend &= 0xBFFFu;
			game->mixer_nbg1_blend &= 0xBFFFu;
			object_set_handler(object, FUNCTION_map_screen_update);
			icon_y = (uint16_t)(((int32_t)current_object->map_intro.offset_y >> 16) + current_object->map_intro.base_y);
			object->map_screen.base_x = ((int32_t)current_object->map_intro.offset_x >> 16) + current_object->map_intro.base_x;
			object->map_screen.base_y = icon_y;
			object->sprite_frame = game->map_stage_icon;
			object->sprite_palette = 0x6B0u;
			object->sprite_scale = 0x100u;
			object->sprite_layer = 1u;
			object->screen_x = 0x20;
			object->screen_y = 0x10;
			object->sprite_flags = 0x10Au;
			object->animation_frame = 0u;
			object->map_screen.timer = 0;
			current_object->animation_frame++;
			object_2 = address_of(object);
			object_2 = draw_map_stage_markers(address_of(object));
			draw_map_trail_dot(object_2);
		}
		return;
	case 7:
		delete_current_object();
		return;
	}
}

/* The stage icon's flight: offset + step each frame, timer - 1 (the caller's animation_frame + 1 at 0),
   drawn at base + offset blinking with sprite 0x6538 every other frame (palette 0x6B0, layer 1). At
   0x30,0x10 it stays put and only blinks. */
void move_map_stage_icon(void)
{
	uint16_t icon_x = 0, icon_y = 0;

	icon_y = (uint16_t)(((int32_t)current_object->move_map_stage_icon.offset_y >> 16) + current_object->move_map_stage_icon.base_y);
	if ((uint16_t)(((int32_t)current_object->move_map_stage_icon.offset_x >> 16) + current_object->move_map_stage_icon.base_x) == 0x30u && icon_y == 0x10u)
	{
		icon_x = (uint16_t)(((int32_t)current_object->move_map_stage_icon.offset_x >> 16) + current_object->move_map_stage_icon.base_x);
		icon_y = (uint16_t)(((int32_t)current_object->move_map_stage_icon.offset_y >> 16) + current_object->move_map_stage_icon.base_y);
		current_object->sprite_frame = game->map_stage_icon;
		current_object->move_map_stage_icon.blink_phase++;
		current_object->move_map_stage_icon.blink_phase &= 1u;
		if (current_object->move_map_stage_icon.blink_phase == 0u)
			current_object->sprite_frame = 0x6538u;
		current_object->sprite_palette = 0x6B0u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_layer = 1u;
		current_object->screen_x = icon_x;
		current_object->screen_y = icon_y;
		current_object->sprite_flags = 0x10Au;
		queue_sprite_in_layer();
		return;
	}
	current_object->move_map_stage_icon.timer--;
	if ((uint16_t)current_object->move_map_stage_icon.timer == 0u)
		current_object->animation_frame++;
	current_object->move_map_stage_icon.offset_x += current_object->move_map_stage_icon.step_x;
	current_object->move_map_stage_icon.offset_y += current_object->move_map_stage_icon.step_y;
	icon_x = (uint16_t)(((int32_t)current_object->move_map_stage_icon.offset_x >> 16) + current_object->move_map_stage_icon.base_x);
	icon_y = (uint16_t)(((int32_t)current_object->move_map_stage_icon.offset_y >> 16) + current_object->move_map_stage_icon.base_y);
	current_object->sprite_frame = game->map_stage_icon;
	current_object->move_map_stage_icon.blink_phase++;
	current_object->move_map_stage_icon.blink_phase &= 1u;
	if (current_object->move_map_stage_icon.blink_phase == 0u)
		current_object->sprite_frame = 0x6538u;
	current_object->sprite_palette = 0x6B0u;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_layer = 1u;
	current_object->screen_x = icon_x;
	current_object->screen_y = icon_y;
	current_object->sprite_flags = 0x10Au;
	queue_sprite_in_layer();
}

/* draw_map_stage_markers, then start_map_trail and draw_map_trail_dot: the markers with the trail's
   first dot, the trail starting over at every call (map_intro_update's fade-in). */
void draw_map_markers_and_trail(void)
{
	uint32_t object_2 = 0;

	object_2 = draw_map_stage_markers(0u);
	start_map_trail();
	draw_map_trail_dot(object_2);
}

/* Unused: map_screen_update's step 4 drawing alone: sprite 0x65C8, palette 0x6C0 at 0x20,0x10, zoom
   0x100, layer 0, sprite_flags 0x10A; blink_phase cycles 0-2 and timer counts down; sprite_flags gets
   0x40 while flags bit 1 (in timer's low byte) is set, else 0x80 while blink_phase bit 1 is. */
void map_screen_draw_flipping_icon(void)
{
	current_object->sprite_frame = 0x65C8u;
	current_object->sprite_palette = 0x6C0u;
	current_object->screen_x = 0x20;
	current_object->screen_y = 0x10;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_layer = 0u;
	current_object->sprite_flags = 0u;
	current_object->sprite_flags &= ~0xFFu;
	current_object->sprite_flags |= 0x10Au;
	current_object->map_screen.blink_phase++;
	if (current_object->map_screen.blink_phase >= 3)
		current_object->map_screen.blink_phase = 0;
	current_object->map_screen.timer--;
	if ((current_object->flags & 2u) == 0u)
	{
		if ((current_object->map_screen.blink_phase & 2u) != 0u)
			current_object->sprite_flags |= 0x80u;
	}
	else
		current_object->sprite_flags |= 0x40u;
	queue_sprite_in_layer();
}

/* The map's icon, by animation_frame: spawns map_eggman_update; the markers, the trail to the next
   stage, the stage name blinking; sprite 0x65C8 flipping 0x28 frames; a wipe (map_screen_step + 1); the
   next stage's icon flying to its marker (map_stage_positions); the last wipe, map_screen_step = 5, then
   step 10 for good (11 is never reached). */
void map_screen_update(void)
{
	uint16_t next_x = 0;
	uint32_t object_2 = 0, edges_done = 0, free_count = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, next_y = 0, stage_number = 0;
	const void *record_2 = NULL;
	const void *record = NULL;
	const struct map_icon_position *marker_position = NULL;
	struct object *object = NULL;

	switch (current_object->animation_frame)
	{
	case 0:
	case 12:
		allocate_object_outside_loop(&free_count, &object);
		if ((uint8_t)free_count == 0u)
			return;
		object_set_handler(object, FUNCTION_map_eggman_update);
		object->animation_frame = 0u;
		object->map_eggman.sound_step = 0u;
		current_object->animation_frame++;
		current_object->map_screen.timer = 1;
		return;
	case 1:
		current_object->map_screen.timer--;
		if ((uint8_t)current_object->map_screen.timer == 0u)
		{
			current_object->map_screen.timer = 0x64;
			current_object->animation_frame++;
		}
		current_object->map_screen.blink_phase++;
		current_object->map_screen.blink_phase &= 1u;
		object_2 = draw_map_stage_markers(0u);
		start_map_trail();
		draw_map_trail_dot(object_2);
		return;
	case 2:
		object_2 = draw_map_stage_markers(0u);
		start_map_trail();
		draw_map_trail_dot(object_2);
		object_cursor->map_screen.timer--;
		if (object_cursor->map_screen.timer <= 0)
		{
			object_cursor->map_screen.timer = 0x12C;
			object_cursor->map_screen.blink_frames = 0x154;
			object_cursor->animation_frame++;
			start_map_trail();
		}
		return;
	case 3:
		object_2 = draw_map_stage_markers(0u);
		draw_map_trail_dot(object_2);
		if ((uint16_t)current_object->map_screen.blink_frames != 0u && current_object->map_screen.trail_done < 0)
		{
			blink_current_map_marker();
			current_object->map_screen.blink_frames--;
			if (current_object->map_screen.blink_frames <= 0)
			{
				current_object->map_screen.timer = 0x28;
				current_object->animation_frame++;
			}
		}
		return;
	case 4:
		current_object->map_screen.timer--;
		if ((uint16_t)current_object->map_screen.timer == 0u)
		{
			current_object->map_screen.timer = 0x12C;
			current_object->map_screen.blink_frames = 0x154;
			current_object->animation_frame++;
			start_map_trail();
		}
		current_object->sprite_frame = 0x65C8u;
		current_object->sprite_palette = 0x6C0u;
		current_object->screen_x = 0x20;
		current_object->screen_y = 0x10;
		current_object->sprite_layer = 0u;
		current_object->sprite_flags = 0u;
		current_object->sprite_flags &= ~0xFFu;
		current_object->sprite_flags |= 0x10Au;
		current_object->map_screen.blink_phase++;
		if (current_object->map_screen.blink_phase >= 3)
			current_object->map_screen.blink_phase = 0;
		if ((current_object->flags & 2u) == 0u)
		{
			if ((current_object->map_screen.blink_phase & 2u) != 0u)
				current_object->sprite_flags |= 0x80u;
		}
		else
			current_object->sprite_flags |= 0x40u;
		queue_sprite_in_layer();
		return;
	case 5:
		stage_number = game->stage;
		game->map_stage_icon = next_stage_map_icons[stage_number & 0x7FFFu];
		game->window_wipe_closing = 0u;
		record = record_at(map_wipe_out_windows_data, game->stage * 6u);
		start_window_wipe(record);
		current_object->map_screen.base_x = 0x20;
		current_object->map_screen.base_y = 0x10;
		current_object->sprite_frame = game->map_stage_icon;
		current_object->map_screen.blink_phase++;
		current_object->map_screen.blink_phase &= 1u;
		if ((uint8_t)current_object->map_screen.blink_phase == 0u)
			current_object->sprite_frame = 0x6538u;
		current_object->sprite_palette = 0x1130u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_layer = 1u;
		current_object->screen_x = current_object->map_screen.base_x;
		current_object->screen_y = current_object->map_screen.base_y;
		current_object->sprite_flags = 0x10Au;
		queue_sprite_in_layer();
		current_object->animation_frame++;
		current_object->map_screen.timer = 0x3C;
		return;
	case 6:
		if ((uint16_t)current_object->map_screen.timer == 0u)
		{
			update_screen_wipe(&ignored, &ignored_3, &ignored_4, &edges_done);
			if ((uint8_t)edges_done != 0xFu)
			{
				current_object->sprite_frame = game->map_stage_icon;
				current_object->map_screen.blink_phase++;
				current_object->map_screen.blink_phase &= 1u;
				if ((uint8_t)current_object->map_screen.blink_phase == 0u)
					current_object->sprite_frame = 0x6538u;
				current_object->sprite_palette = 0x6B0u;
				current_object->sprite_scale = 0x100u;
				current_object->sprite_layer = 1u;
				current_object->screen_x = current_object->map_screen.base_x;
				current_object->screen_y = current_object->map_screen.base_y;
				current_object->sprite_flags = 0x10Au;
				queue_sprite_in_layer();
				return;
			}
			current_object->animation_frame++;
			game->map_screen_step++;
		}
		current_object->map_screen.timer--;
		current_object->sprite_frame = game->map_stage_icon;
		current_object->map_screen.blink_phase++;
		current_object->map_screen.blink_phase &= 1u;
		if ((uint8_t)current_object->map_screen.blink_phase == 0u)
			current_object->sprite_frame = 0x6538u;
		current_object->sprite_palette = 0x6B0u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_layer = 1u;
		current_object->screen_x = current_object->map_screen.base_x;
		current_object->screen_y = current_object->map_screen.base_y;
		current_object->sprite_flags = 0x10Au;
		queue_sprite_in_layer();
		return;
	case 7:
		video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP);
		current_object->sprite_frame = game->map_stage_icon;
		current_object->map_screen.blink_phase++;
		current_object->map_screen.blink_phase &= 1u;
		if ((uint8_t)current_object->map_screen.blink_phase == 0u)
			current_object->sprite_frame = 0x6538u;
		current_object->sprite_palette = 0x6B0u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_layer = 1u;
		current_object->screen_x = current_object->map_screen.base_x;
		current_object->screen_y = current_object->map_screen.base_y;
		current_object->sprite_flags = 0x10Au;
		queue_sprite_in_layer();
		marker_position = rom_pointer(((uint32_t)stage_map_markers[game->stage] << 2) + map_stage_positions_ADDRESS);
		next_x = marker_position->x;
		next_y = marker_position->y;
		current_object->map_screen.target_x = next_x;
		current_object->map_screen.target_y = next_y;
		next_y = (int32_t)((next_y - (uint16_t)current_object->map_screen.base_y) << 16) / 0x3C;
		current_object->map_screen.step_x = (int32_t)(((uint32_t)next_x - (uint16_t)current_object->map_screen.base_x) << 16) / 0x3C;
		current_object->map_screen.step_y = next_y;
		current_object->map_screen.timer = 0x3C;
		current_object->animation_frame++;
		return;
	case 8:
		move_map_stage_icon();
		return;
	case 9:
		game->window_wipe_closing = 1u;
		record_2 = record_at(map_wipe_next_windows_data, game->stage * 6u);
		start_window_wipe(record_2);
		video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_BITMAP);
		current_object->sprite_frame = game->map_stage_icon;
		current_object->map_screen.blink_phase++;
		current_object->map_screen.blink_phase &= 1u;
		if ((uint8_t)current_object->map_screen.marker_blink_count == 0u)
			current_object->sprite_frame = 0x6538u;
		current_object->sprite_palette = 0x6B0u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_layer = 1u;
		current_object->screen_x = current_object->map_screen.target_x;
		current_object->screen_y = current_object->map_screen.target_y;
		current_object->sprite_flags = 0x10Au;
		queue_sprite_in_layer();
		current_object->animation_frame++;
		game->map_screen_step = 5u;
		return;
	case 10:
		return;
	case 11:
		update_screen_wipe(&ignored, &ignored_3, &ignored_4, &edges_done);
		if ((uint8_t)edges_done == 0xFu)
			delete_current_object();
		return;
	}
}

/* Eggman on the map (from behind): stage_map_sounds_1; after 0x3C frames his hands
   (map_eggman_hands_update) and 0x186 frames of map_eggman_gesture_frames (sound 0x21 for gesture 7); a
   pose held 0x50 frames (stage_map_sounds_2), then a loop (stage_map_sounds_3); gone at map_screen_step
   4. Its stage 9 count for sound 0x95 only reaches 1. */
void map_eggman_update(void)
{
	uint8_t sound_id = 0;
	uint16_t gesture = 0;
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL;
	uint16_t timer = 0;

	switch (current_object->animation_frame)
	{
	case 0:
	case 4:
		current_object->sprite_frame = 0x5760u;
		current_object->sprite_palette = 0x680u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_layer = 1u;
		current_object->screen_x = 0xB7;
		current_object->screen_y = 0xDF;
		current_object->sprite_flags = 0u;
		current_object->sprite_flags &= ~0x10Fu;
		current_object->sprite_flags |= 0x107u;
		queue_sprite_in_layer();
		current_object->map_eggman.timer = 0x3Cu;
		current_object->animation_frame++;
		game->map_stage_09_sound_count = 0u;
		sound_id = stage_map_sounds_1[game->stage];
		queue_sound(sound_id, &ignored, &ignored_2);
		return;
	case 1:
		timer = current_object->map_eggman.timer;
		current_object->map_eggman.timer = timer - 1u;
		if (timer == 1u)
		{
			allocate_object_outside_loop(&free_count, &object);
			if ((uint8_t)free_count != 0u)
			{
				object_set_handler(object, FUNCTION_map_eggman_hands_update);
				object->map_eggman_hands.timer = 0xF0u;
				object->map_eggman_hands.frame_step = 0u;
				object->map_eggman_hands.frame_step_pad = 0u;
				current_object->animation_frame++;
				video_planes_hide(VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
				current_object->map_eggman.timer = 0x186u;
				current_object->kind = 0u;
				object_set_map_eggman_gesture_list(current_object, map_eggman_gesture_frames_data);
				current_object->map_eggman.unused_step = 0u;
			}
		}
		current_object->sprite_frame = 0x5760u;
		current_object->sprite_palette = 0x680u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_layer = 1u;
		current_object->screen_x = 0xB7;
		current_object->screen_y = 0xDF;
		current_object->sprite_flags = 0u;
		current_object->sprite_flags &= ~0x10Fu;
		current_object->sprite_flags |= 0x107u;
		queue_sprite_in_layer();
		return;
	case 2:
		current_object->map_eggman.timer--;
		if (current_object->map_eggman.timer == 0u)
		{
			current_object->animation_frame++;
			current_object->kind = 0u;
			current_object->map_eggman.timer = 3u;
			current_object->map_eggman.hold_frames = 0x50u;
		}
		for (;;)
		{
			if ((uint8_t)object_map_eggman_gesture_list(current_object)[current_object->kind] == 7u)
			{
				sound_id = 0x21u;
				queue_sound(sound_id, &ignored, &ignored_2);
			}
			gesture = (uint16_t)object_map_eggman_gesture_list(current_object)[current_object->kind];
			if ((int16_t)gesture >= 0)
				break;
			current_object->kind--;
		}
		current_object->sprite_frame = ((gesture - 1u) << 3) + 0x5760u;
		current_object->sprite_palette = 0x680u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_layer = 1u;
		current_object->screen_x = 0xB7;
		current_object->screen_y = 0xDF;
		current_object->sprite_flags = 0u;
		current_object->sprite_flags &= ~0x10Fu;
		current_object->sprite_flags |= 0x107u;
		queue_sprite_in_layer();
		if ((current_object->map_eggman.timer & 3u) == 3u)
		{
			current_object->kind++;
			current_object->map_eggman.unused_step++;
			if (current_object->map_eggman.unused_step == 7u)
				current_object->map_eggman.unused_step = 0u;
		}
		return;
	case 3:
		if (game->map_screen_step == 4u)
		{
			delete_current_object();
			return;
		}
		current_object->map_eggman.timer--;
		current_object->sprite_frame = 0x57C8u;
		current_object->sprite_frame += (uint32_t)current_object->kind << 3;
		if (current_object->map_eggman.timer == 0u)
		{
			current_object->kind++;
			current_object->map_eggman.timer = 3u;
			if ((int8_t)current_object->kind < 4)
			{
				draw_map_eggman();
				return;
			}
		}
		if (current_object->map_eggman.hold_frames != 0u)
		{
			if (current_object->map_eggman.sound_step == 0u)
			{
				current_object->map_eggman.sound_step = 1u;
				sound_id = stage_map_sounds_2[game->stage];
				queue_sound(sound_id, &ignored, &ignored_2);
			}
			current_object->kind = 3u;
			current_object->map_eggman.hold_frames--;
			draw_map_eggman();
			return;
		}
		if (current_object->map_eggman.sound_step == 1u)
		{
			current_object->map_eggman.sound_step = 2u;
			sound_id = stage_map_sounds_3[game->stage];
			queue_sound(sound_id, &ignored, &ignored_2);
			if (game->stage == 9u)
			{
				game->map_stage_09_sound_count++;
				if ((int8_t)game->map_stage_09_sound_count >= 0x5A)
				{
					game->map_stage_09_sound_count = 0x5Au;
					sound_id = 0x95u;
					queue_sound(sound_id, &ignored, &ignored_2);
				}
			}
		}
		if ((int16_t)(current_object->kind | ((uint32_t)(current_object->map_eggman.hold_frames & 0xFFu) << 8u)) <= 5)
		{
			draw_map_eggman();
			return;
		}
		current_object->kind = 4u;
		current_object->map_eggman.timer = 5u;
		draw_map_eggman();
		return;
	}
}

/* Eggman's hands on the map (map_eggman_update spawns them): for timer (0xF0) frames, sprite 0x5798 + 8
   * frame_step (0-5, a step every 4 frames), palette 0x690, layer 0, at 0xB7,0x9B; then the object stays
   without drawing. */
void map_eggman_hands_update(void)
{
	if (current_object->map_eggman_hands.timer != 0u)
	{
		current_object->map_eggman_hands.timer--;
		current_object->sprite_frame = ((uint32_t)current_object->map_eggman_hands.frame_step << 3) + 0x5798u;
		current_object->sprite_palette = 0x690u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_layer = 0u;
		current_object->screen_x = 0xB7;
		current_object->screen_y = 0x9B;
		current_object->sprite_flags = 0u;
		current_object->sprite_flags &= ~0xFu;
		current_object->sprite_flags |= 7u;
		queue_sprite_in_layer();
		if ((current_object->map_eggman_hands.timer & 3u) == 3u)
		{
			current_object->kind++;
			current_object->map_eggman_hands.frame_step++;
			if (current_object->map_eggman_hands.frame_step == 6u)
			{
				current_object->map_eggman_hands.frame_step = 0u;
				return;
			}
		}
	}
}

/* Unused: sprite 0x5760 (the pose before the gestures), then draw_map_eggman. */
void map_eggman_draw_plain(void)
{
	current_object->sprite_frame = 0x5760u;
	draw_map_eggman();
}

/* Unused: the same code again: sprite 0x5760, then draw_map_eggman. */
void map_eggman_draw_plain_2(void)
{
	current_object->sprite_frame = 0x5760u;
	draw_map_eggman();
}

/* Queues the map's Eggman with the sprite_frame it was given: palette 0x680, zoom 0x100, layer 1, at
   0xB7,0xDF, sprite_flags 0x107 (queue_sprite_in_layer). */
void draw_map_eggman(void)
{
	current_object->sprite_palette = 0x680u;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_layer = 1u;
	current_object->screen_x = 0xB7;
	current_object->screen_y = 0xDF;
	current_object->sprite_flags = 0u;
	current_object->sprite_flags &= ~0x10Fu;
	current_object->sprite_flags |= 0x107u;
	queue_sprite_in_layer();
}

/* Starts the trail of stage_map_trails[stage] on the current object: its first word is the frames per
   segment (segment_frames, segment_timer), then next_map_trail_segment from its first point. A stage
   without a trail (0xFFFFFFFF) sets trail_done, but that address is read all the same. */
void start_map_trail(void)
{
	uint32_t trail = 0;

	current_object->start_map_trail.trail_done = 0;
	trail = stage_map_trails[game->stage];
	if ((int32_t)trail <= 0)
		current_object->start_map_trail.trail_done = -1;
	current_object->start_map_trail.segment_frames = mem_read16(trail);
	current_object->start_map_trail.segment_timer = mem_read16(trail);
	trail += 2u;
	next_map_trail_segment(rom_pointer(trail));
}

/* Starts the trail's next segment, from the point at trail_point to the one after it (next_trail_point):
   base = start, target = end, steps = (base - target) / segment_frames in 16.16, offsets 0 (offset_y
   through z_int and the animation bytes that share it). A negative end x is the trail's end: trail_done
   = -1. */
void next_map_trail_segment(const struct screen_point *trail_point)
{
	uint16_t end_x = 0, end_y = 0, start_x = 0, start_y = 0;
	uint32_t segment_frames = 0, step_y = 0;

	start_x = (uint16_t)trail_point->x;
	start_y = (uint16_t)trail_point->y;
	trail_point++;
	end_x = (uint16_t)trail_point->x;
	end_y = (uint16_t)trail_point->y;
	current_object->next_map_trail_segment.next_trail_point = address_of(trail_point);
	if ((int16_t)end_x >= 0)
	{
		current_object->next_map_trail_segment.base_x = start_x;
		current_object->next_map_trail_segment.base_y = start_y;
		current_object->next_map_trail_segment.target_x = end_x;
		current_object->next_map_trail_segment.target_y = end_y;
		segment_frames = current_object->next_map_trail_segment.segment_frames;
		step_y = divide_s32(((uint32_t)(uint16_t)current_object->next_map_trail_segment.base_y - (uint16_t)current_object->next_map_trail_segment.target_y) << 16, segment_frames);
		current_object->next_map_trail_segment.step_x = divide_s32(((uint32_t)(uint16_t)current_object->next_map_trail_segment.base_x - (uint16_t)current_object->next_map_trail_segment.target_x) << 16, segment_frames);
		current_object->next_map_trail_segment.step_y = step_y;
		current_object->next_map_trail_segment.offset_x = 0;
		current_object->z_int = 0;
		current_object->animation_speed = 0u;
		current_object->animation_timer = 0;
	}
	else
		current_object->next_map_trail_segment.trail_done = -1;
}

/* Draws the trail's dot for object_cursor at base + offset, moving it one step along the segment while
   trail_done is clear (sprite 0x64E0, palette 0x660, layer 1, through a pool 2 block taken and freed
   again); when segment_timer runs out, the next segment (next_map_trail_segment). */
void draw_map_trail_dot(uint32_t object)
{
	struct object *object_3 = NULL;
	uint16_t dot_y = 0, object_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, next_trail_point = 0;

	allocate_object_2(&ignored, &ignored_2, &object_3);
	current_object = object_3;
	game->screen_sprite_block_address = address_of(object_3);
	if (object_cursor->draw_map_trail_dot.trail_done >= 0)
	{
		object_cursor->draw_map_trail_dot.offset_x -= object_cursor->draw_map_trail_dot.step_x;
		object_cursor->draw_map_trail_dot.offset_y -= object_cursor->draw_map_trail_dot.step_y;
	}
	dot_y = (uint16_t)(((int32_t)object_cursor->draw_map_trail_dot.offset_y >> 16) + object_cursor->draw_map_trail_dot.base_y);
	current_object->screen_x = ((int32_t)object_cursor->draw_map_trail_dot.offset_x >> 16) + object_cursor->draw_map_trail_dot.base_x;
	current_object->screen_y = dot_y;
	current_object->sprite_layer = 1u;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = 0x64E0u;
	current_object->sprite_palette = 0x660u;
	queue_sprite_in_layer();
	current_object = object_cursor;
	object_2 = (uint16_t)game->screen_sprite_block_address;
	free_object_2(object_2);
	if (object_cursor->draw_map_trail_dot.trail_done >= 0)
	{
		object_cursor->draw_map_trail_dot.segment_timer--;
		if ((uint8_t)object_cursor->draw_map_trail_dot.segment_timer == 0u)
		{
			object_cursor->draw_map_trail_dot.segment_timer = object_cursor->draw_map_trail_dot.segment_frames;
			next_trail_point = object_cursor->draw_map_trail_dot.next_trail_point;
			next_map_trail_segment(rom_pointer(next_trail_point));
		}
	}
}

/* Draws the map's 7 markers and their number badges (map_marker_layouts) from the sprite blocks at
   0x209102: those before stage_map_markers[stage] - 1 in cleared_palette, that one too once
   object_cursor's trail is done, when the stage's badge (map_number_badge_sprites) blinks every 8
   frames. Nothing for a stage with no marker. */
uint32_t draw_map_stage_markers(uint32_t badge_offset)
{
	uint8_t current_from_end = 0, current_marker = 0;
	uint32_t groups_left = 0, markers_left = 0;
	const struct map_marker_layout *layout = NULL;

	current_object = pointer_to(0x209102u);
	current_marker = stage_map_markers[game->stage];
	if ((int8_t)current_marker < 0)
		return badge_offset;
	layout = map_marker_layouts_data;
	groups_left = 2u;
	do
	{
		markers_left = 7u;
		current_from_end = (uint8_t)(uint16_t)(7u - current_marker);
		do
		{
			current_object->sprite_flags = 0xAu;
			current_object->sprite_scale = 0x100u;
			current_object->sprite_layer = layout->sprite_layer;
			current_object->screen_x = layout->screen_x;
			current_object->screen_y = layout->screen_y;
			current_object->sprite_frame = layout->sprite_frame;
			current_object->sprite_palette = layout->sprite_palette;
			if ((int8_t)current_from_end < (int8_t)markers_left && ((uint8_t)(current_from_end + 1u) != (uint8_t)markers_left || object_cursor->draw_map_stage_markers.trail_done < 0))
				current_object->sprite_palette = layout->cleared_palette;
			layout = rom_pointer(LINKED(address_of(&layout->cleared_palette), (uint16_t)(address_of(&layout->cleared_palette) + 2u)));
			if (object_cursor->draw_map_stage_markers.trail_done >= 0)
			{
				queue_sprite_in_layer();
				current_object = pointer_to(address_of(current_object) + 0x30u);
			}
			else
			{
				badge_offset = stage_map_markers[game->stage];
				if ((int8_t)badge_offset < 0)
				{
					queue_sprite_in_layer();
					current_object = pointer_to(address_of(current_object) + 0x30u);
				}
				else
				{
					badge_offset = badge_offset * 0xCu;
					if (current_object->sprite_frame != map_number_badge_sprites[badge_offset / 2u])
					{
						queue_sprite_in_layer();
						current_object = pointer_to(address_of(current_object) + 0x30u);
					}
					else
					{
						object_cursor->draw_map_stage_markers.marker_blink_count++;
						if ((object_cursor->draw_map_stage_markers.marker_blink_count & 8u) != 0u)
						{
							queue_sprite_in_layer();
							current_object = pointer_to(address_of(current_object) + 0x30u);
						}
					}
				}
			}
			markers_left--;
		} while (markers_left != 0u);
		groups_left--;
	} while (groups_left != 0u);
	current_object = object_cursor;
	return badge_offset;
}

/* While step_timer (the map screen's timer) counts down, draws the stage's name over its marker
   (map_marker_blink_sprites for stage_map_markers[stage]: layer, x, y, sprite, palette) on the frames
   its bit 3 is set, so it blinks every 8 frames. */
void blink_current_map_marker(void)
{
	uint16_t current_marker = 0;
	const struct map_marker_blink *record = NULL;

	if (current_object->blink_current_map_marker.step_timer != 0u)
	{
		current_object->blink_current_map_marker.step_timer--;
		if ((current_object->blink_current_map_marker.step_timer & 8u) != 0u)
		{
			current_marker = stage_map_markers[game->stage];
			if ((int8_t)current_marker >= 0)
			{
				record = rom_pointer(0x90000u | (uint16_t)(0x6C6Fu + ((uint32_t)current_marker << 3)));
				record = rom_pointer(LINKED(address_of(record), (uint16_t)(address_of(record) + current_marker * 2u)));
				current_object->sprite_scale = 0x100u;
				current_object->sprite_flags = 0xAu;
				current_object->sprite_layer = record->sprite_layer;
				current_object->screen_x = record->screen_x;
				current_object->screen_y = record->screen_y;
				current_object->sprite_frame = record->sprite_frame;
				current_object->sprite_palette = record->sprite_palette;
				queue_sprite_in_layer();
			}
		}
	}
}

/* Starts a window wipe: the bitmap layer as a black frame (video RAM from 0xE000 filled with 0x1111)
   whose window moves from the screen's edges to the record's (left, top, right = left + 0x100, bottom =
   top + 0x80, kept on the screen) over its frames, or out from it with window_wipe_closing
   (update_screen_wipe). */
uint32_t start_window_wipe(const struct wipe_window *record)
{
	uint16_t left = 0, right = 0, top = 0;
	uint32_t bottom = 0, frames = 0, ignored = 0, ignored_4 = 0, ignored_5 = 0;

	fill_value = (fill_value & ~0xFFFFu) | 0x1111u;
	video_pages_fill(0x38u, 0x38u, fill_value);
	video_mode_clear(VIDEO_MODE_BITMAP_8BPP);
	video_planes_hide(VIDEO_PLANE_BITMAP);
	video_planes_hide(VIDEO_WINDOWS_BITMAP);
	video_planes_hide(VIDEO_OUTSIDE_BITMAP);
	video_scroll_bitmap_x(0u);
	video_scroll_bitmap_y(0xE0u);
	video_plane_no_priority(VIDEO_PLANE_BITMAP);
	video_plane_mixing(VIDEO_PLANE_BITMAP, 0x2Fu);
	left = (uint16_t)record->left;
	top = (uint16_t)record->top;
	frames = record->frames;
	bottom = top + 0x80u;
	right = (uint16_t)(left + 0x100u);
	if ((int16_t)right >= 0x140)
		right = 0x140u;
	if ((int16_t)bottom >= 0xE0)
		bottom = 0xE0u;
	if ((int16_t)left <= 0)
		left = window_wipe_default_left;
	if ((int16_t)top <= 0)
		top = window_wipe_default_top;
	game->window_wipe_left = left;
	game->window_wipe_top = top;
	game->window_wipe_right = right;
	game->window_wipe_bottom = bottom;
	game->window_wipe_frames = frames;
	bottom = divide_s32((0u - bottom + 0xE0u) << 16, frames);
	game->window_wipe_left_speed = divide_s32((uint32_t)left << 16, frames);
	game->window_wipe_right_speed = divide_s32((0u - right + 0x140u) << 16, frames);
	game->window_wipe_top_speed = divide_s32((uint32_t)top << 16, frames);
	game->window_wipe_bottom_speed = bottom;
	game->window_wipe_left_edge = 0;
	game->window_wipe_right_edge = 0x1400000;
	game->window_wipe_top_edge = 0;
	game->window_wipe_bottom_edge = 0xE00000;
	if (game->window_wipe_closing != 0u)
	{
		game->window_wipe_left_edge_fraction = game->window_wipe_left;
		game->window_wipe_right_edge_fraction = game->window_wipe_right;
		game->window_wipe_top_edge_fraction = game->window_wipe_top;
		game->window_wipe_bottom_edge_fraction = game->window_wipe_bottom;
		game->window_wipe_left_edge = (uint32_t)game->window_wipe_left_edge << 16;
		game->window_wipe_right_edge = (uint32_t)game->window_wipe_right_edge << 16;
		game->window_wipe_top_edge = (uint32_t)game->window_wipe_top_edge << 16;
		game->window_wipe_bottom_edge = (uint32_t)game->window_wipe_bottom_edge << 16;
		game->window_wipe_left_speed = 0u - game->window_wipe_left_speed;
		game->window_wipe_right_speed = 0u - game->window_wipe_right_speed;
		game->window_wipe_top_speed = 0u - game->window_wipe_top_speed;
		game->window_wipe_bottom_speed = 0u - game->window_wipe_bottom_speed;
	}
	update_screen_wipe(&ignored, &ignored_4, &ignored_5, &frames);
	video_planes_show(VIDEO_PLANE_BITMAP);
	return bottom;
}

/* Moves the wipe's four window edges by their speeds and stops each at its end (the record's window, or
   the screen's edges with window_wipe_closing), writing them to the bitmap layer's clip window;
   edges_done gets a bit per edge that has arrived (0xF for all four). Its test for 0xFFFF, which would
   turn the layer off, never passes. */
void update_screen_wipe(uint32_t *p_clip_right, uint32_t *p_clip_top, uint32_t *p_clip_bottom, uint32_t *p_edges_done)
{
	uint16_t edges_done = (uint16_t)*p_edges_done;
	uint16_t clip_left = 0, clip_right = 0;
	uint32_t clip_bottom = 0, clip_top = 0;

	video_planes_show(VIDEO_PLANE_TEXT | VIDEO_PLANE_BITMAP | VIDEO_OUTSIDE_PLANE_0 | VIDEO_OUTSIDE_PLANE_1);
	game->window_wipe_left_edge += game->window_wipe_left_speed;
	game->window_wipe_right_edge -= game->window_wipe_right_speed;
	game->window_wipe_top_edge += game->window_wipe_top_speed;
	game->window_wipe_bottom_edge -= game->window_wipe_bottom_speed;
	clip_left = (uint16_t)((int32_t)game->window_wipe_left_edge >> 16);
	clip_right = (uint16_t)((int32_t)game->window_wipe_right_edge >> 16);
	clip_top = (int32_t)game->window_wipe_top_edge >> 16;
	clip_bottom = (int32_t)game->window_wipe_bottom_edge >> 16;
	edges_done &= ~0xFFu;
	if ((game->window_wipe_closing & 1u) != 0u)
	{
		if ((int16_t)clip_left <= 0)
		{
			edges_done |= 1u;
			clip_left = 0u;
			game->window_wipe_left_edge = 0;
		}
		if ((int16_t)clip_right >= 0x13F)
		{
			edges_done |= 2u;
			clip_right = 0x13Fu;
			game->window_wipe_right_edge = 0x13F0000;
		}
		if ((int16_t)clip_top <= 0)
		{
			edges_done |= 8u;
			clip_top = 0u;
			game->window_wipe_top_edge = 0;
		}
		if ((int16_t)clip_bottom >= 0xE0)
		{
			edges_done |= 4u;
			clip_bottom = (clip_bottom & ~0xFFFFu) | 0xDFu;
			game->window_wipe_bottom_edge = 0xDF0000;
		}
	}
	else
	{
		if ((int16_t)game->window_wipe_left <= (int16_t)clip_left)
		{
			edges_done |= 1u;
			game->window_wipe_left_edge = (uint32_t)game->window_wipe_left << 16;
			clip_left = game->window_wipe_left;
		}
		if ((int16_t)clip_right <= (int16_t)game->window_wipe_right)
		{
			edges_done |= 2u;
			game->window_wipe_right_edge = (uint32_t)game->window_wipe_right << 16;
			clip_right = game->window_wipe_right;
		}
		if ((int16_t)game->window_wipe_top <= (int16_t)clip_top)
		{
			edges_done |= 4u;
			clip_top = (uint32_t)game->window_wipe_top << 16;
			game->window_wipe_top_edge = clip_top;
			clip_top |= game->window_wipe_top;
		}
		if ((int16_t)clip_bottom <= (int16_t)game->window_wipe_bottom)
		{
			edges_done |= 8u;
			clip_bottom = (uint32_t)game->window_wipe_bottom << 16;
			game->window_wipe_bottom_edge = clip_bottom;
			clip_bottom |= game->window_wipe_bottom;
		}
	}
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_LEFT, clip_left);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_TOP, clip_top);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_RIGHT, clip_right);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_BOTTOM, clip_bottom);
	if ((uint16_t)edges_done == 0xFFFFu)
		video_planes_hide(VIDEO_PLANE_BITMAP);
	*p_clip_right = clip_right;
	*p_clip_top = clip_top;
	*p_clip_bottom = clip_bottom;
	*p_edges_done = edges_done;
}
