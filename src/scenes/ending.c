/**
 *    Name:        scenes/ending.c
 *    Description: stage 0x11, the ending: the runners, the tower and the explosions, the flash to white, the credits (portraits, name plates, scrolling blocks), Eggman flying away and the three running across
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Builds the ending by ending_scene_step: 0 sets up the screen (display off for 0x10 frames, layers and
   palettes, sound 0x94, colour offsets 0x20, pages and scrolls, clip rectangle 1 cleared, six vram
   scripts) and goes to 1; 1 spawns the tower, the horizon, the three runners and the road (then 2); 2
   and 3 do nothing. */
void build_ending_scene(uint32_t *p_write_index_address, uint32_t *p_tile_bank_bits, uint32_t *p_color, uint32_t *p_row_pairs_left, uint32_t *p_blocks_per_row, uint32_t *p_scene_actor)
{
	uint32_t scene_actor = *p_scene_actor;
	uint8_t is_8bpp = 0, sound_id = 0;
	uint32_t ignored = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, script = 0;

	is_8bpp = (uint8_t)(game->ending_scene_step * 3u);
	switch (game->ending_scene_step)
	{
	case 0:
		video_display_off();
		game->display_off_frames = 0x10u;
		*p_color = set_stage_layer_mixing();
		clear_sprite_buckets();
		clear_bitmap_layer(is_8bpp, &ignored, p_color, &ignored_3, p_row_pairs_left, p_blocks_per_row, &ignored_4);
		init_video_registers();
		load_stage_palette_set(p_tile_bank_bits, &scene_actor);
		sound_id = 0x94u;
		queue_sound(sound_id, &ignored, p_write_index_address);
		game->color_offset_red = 0x20u;
		game->color_offset_blue = 0x20u;
		game->color_offset_green = 0x20u;
		video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP);
		set_halves32(&game->nbg0_pages, 0x3020100u);
		set_halves32(&game->nbg1_pages, 0x1211100Fu);
		set_halves32(&game->nbg2_pages, 0xD0C0B0Au);
		set_halves32(&game->nbg3_pages, 0x8070605u);
		game->nbg0_scroll_x_int = 0u;
		game->nbg0_scroll_y_int = 0u;
		game->nbg1_scroll_x_int = 0u;
		game->nbg1_scroll_y_int = 0u;
		game->nbg2_scroll_x = 0u;
		game->nbg2_scroll_y = 0u;
		game->nbg3_scroll_x = 0u;
		game->nbg3_scroll_y = 0u;
		game->ending_scene_step = 1u;
		game->ending_first_scene_done = 0u;
		game->mixer_text_blend &= 0xBFFFu;
		game->mixer_nbg0_blend &= 0xBFFFu;
		game->mixer_nbg1_blend &= 0xBFFFu;
		game->mixer_nbg2_blend &= 0xBFFFu;
		game->mixer_nbg3_blend &= 0xBFFFu;
		game->mixer_bitmap_blend &= 0xBFFFu;
		set_halves32(&game->mixer_sprite_control, program_halves32(&game->mixer_sprite_control) & (~0x8000u));
		video_mode_clear(VIDEO_MODE_PLANE_2_OFF);
		video_mode_clear(VIDEO_MODE_PLANE_3_OFF);
		video_mode_clear(VIDEO_MODE_ZOOM_Y_APART);
		video_plane_zoom_x(0u, 0x200u);
		video_plane_zoom_y(0u, 0x200u);
		video_plane_zoom_x(1u, 0x200u);
		video_plane_zoom_y(1u, 0x200u);
		game->nbg0_center_x = 0u;
		game->nbg0_center_y = 0u;
		game->nbg1_center_x = 0u;
		game->nbg1_center_y = 0u;
		video_window_set(1u, VIDEO_WINDOW_LEFT, 0u);
		video_window_set(1u, VIDEO_WINDOW_RIGHT, 0u);
		video_window_set(1u, VIDEO_WINDOW_TOP, 0u);
		video_window_set(1u, VIDEO_WINDOW_BOTTOM, 0u);
		script = blue_sky_script_ADDRESS;
		run_vram_script(&ignored, &script, &scene_actor);
		script = aerial_city_script_ADDRESS;
		run_vram_script(&ignored, &script, &scene_actor);
		script = sonic_head_pattern_script_ADDRESS;
		run_vram_script(&ignored, &script, &scene_actor);
		script = ending_eggman_machine_script_ADDRESS;
		run_vram_script(&ignored, &script, &scene_actor);
		script = ending_logo_script_ADDRESS;
		run_vram_script(&ignored, &script, &scene_actor);
		script = ending_bars_script_ADDRESS;
		run_vram_script(&ignored, &script, &scene_actor);
		set_halves32(&game->nbg0_pages, 0x8080707u);
		set_halves32(&game->nbg1_pages, 0x1010101u);
		set_halves32(&game->nbg2_pages, 0x5050505u);
		break;
	case 1:
		{
			struct object unwritten;
			struct object *made_scene_actor = &unwritten;
			allocate_object_outside_loop(&ignored_5, &made_scene_actor);
			if (made_scene_actor != &unwritten)
				scene_actor = address_of(made_scene_actor);
		}
		object_set_handler(OBJECT(scene_actor), FUNCTION_ending_tower_animate);
		init_ending_scene_object(pointer_if_any(scene_actor));
		{
			struct object unwritten;
			struct object *made_scene_actor = &unwritten;
			allocate_object_outside_loop(&ignored_5, &made_scene_actor);
			if (made_scene_actor != &unwritten)
				scene_actor = address_of(made_scene_actor);
		}
		object_set_handler(OBJECT(scene_actor), FUNCTION_ending_horizon_show);
		init_ending_scene_object(pointer_if_any(scene_actor));
		{
			struct object unwritten;
			struct object *made_scene_actor = &unwritten;
			allocate_object_outside_loop(&ignored_5, &made_scene_actor);
			if (made_scene_actor != &unwritten)
				scene_actor = address_of(made_scene_actor);
		}
		object_set_handler(OBJECT(scene_actor), FUNCTION_ending_sonic_run_forward);
		init_ending_scene_object(pointer_if_any(scene_actor));
		{
			struct object unwritten;
			struct object *made_scene_actor = &unwritten;
			allocate_object_outside_loop(&ignored_5, &made_scene_actor);
			if (made_scene_actor != &unwritten)
				scene_actor = address_of(made_scene_actor);
		}
		object_set_handler(OBJECT(scene_actor), FUNCTION_ending_ray_run_forward);
		init_ending_scene_object(pointer_if_any(scene_actor));
		{
			struct object unwritten;
			struct object *made_scene_actor = &unwritten;
			allocate_object_outside_loop(&ignored_5, &made_scene_actor);
			if (made_scene_actor != &unwritten)
				scene_actor = address_of(made_scene_actor);
		}
		object_set_handler(OBJECT(scene_actor), FUNCTION_ending_mighty_run_forward);
		init_ending_scene_object(pointer_if_any(scene_actor));
		{
			struct object unwritten;
			struct object *made_scene_actor = &unwritten;
			allocate_object_outside_loop(&ignored_5, &made_scene_actor);
			if (made_scene_actor != &unwritten)
				scene_actor = address_of(made_scene_actor);
		}
		object_set_handler(OBJECT(scene_actor), FUNCTION_ending_road_scroll);
		init_ending_scene_object(pointer_if_any(scene_actor));
		break;
	case 2:
	case 3:
		break;
	}
	*p_scene_actor = scene_actor;
}

/* Clears the flags_low_byte (started), step and timer of object, a new scene object, and sets
   ending_scene_step to 2. */
void init_ending_scene_object(struct object *object)
{
	object->flags_low_byte = 0u;
	object->step = 0u;
	object->timer = 0;
	game->ending_scene_step = 2u;
}

/* The tower behind the runners: the first frame runs cloudy_horizon_script and turns NBG3 on; sprite and
   palette from ending_tower_frames by its timer (standing, then collapsing), layer 7, and every frame
   run_timed_spawns_2 starts the debris, blasts, explosion and flash on time. Removed at the end of the
   list. */
void ending_tower_animate(void)
{
	uint32_t ignored = 0, script = 0, spawned_object = 0;
	const struct ending_tower_frame *frame_record = NULL;

	if (current_object->ending.started == 0u)
	{
		script = cloudy_horizon_script_ADDRESS;
		run_vram_script(&ignored, &script, &spawned_object);
		video_planes_show(VIDEO_PLANE_3);
		set_halves32(&game->nbg3_pages, 0u);
		current_object->ending.list_index = 0u;
		current_object->timer = 0;
		current_object->ending.started++;
	}
	current_object->sprite_layer = 7u;
	current_object->screen_x = 0xA0;
	current_object->screen_y = 0x6B;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_flags = 0u;
	frame_record = ending_tower_frames_data;
	for (;;)
	{
		if ((uint16_t)frame_record->end_time == 0xFFFFu)
		{
			if (frame_record->sprite_palette != 0xFFFFu)
			{
				current_object->timer++;
				run_timed_spawns_2(spawned_object);
				return;
			}
			delete_current_object();
			return;
		}
		if (current_object->timer < frame_record->end_time)
			break;
		frame_record = frame_record + 1;
	}
	current_object->sprite_frame = frame_record->sprite_frame;
	current_object->sprite_palette = frame_record->sprite_palette;
	queue_sprite_in_layer();
	if (frame_record->sprite_palette != 0xFFFFu)
	{
		current_object->timer++;
		run_timed_spawns_2(spawned_object);
		return;
	}
	delete_current_object();
}

/* A burning chunk flying off the tower top (from the tower's timed list): sound 0xB on its first frame,
   then animate_ending_debris along ending_debris_1_path with sprite flags 9. */
void ending_debris_1_fly(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	const void *path = NULL;

	if (current_object->ending.started == 0u)
	{
		sound_id = 0xBu;
		queue_sound(sound_id, &ignored, &ignored_2);
		current_object->ending.started++;
		current_object->timer = 0;
	}
	path = ending_debris_1_path_data;
	current_object->sprite_flags = 0u;
	current_object->sprite_flags |= 9u;
	animate_ending_debris(path);
}

/* The second chunk: sound 0xB, then animate_ending_debris along ending_debris_2_path with sprite flags
   0xA. */
void ending_debris_2_fly(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	const void *path = NULL;

	if (current_object->ending.started == 0u)
	{
		sound_id = 0xBu;
		queue_sound(sound_id, &ignored, &ignored_2);
		current_object->ending.started++;
		current_object->timer = 0;
	}
	path = ending_debris_2_path_data;
	current_object->sprite_flags = 0u;
	current_object->sprite_flags |= 0xAu;
	animate_ending_debris(path);
}

/* The third chunk: sound 0xB, then animate_ending_debris along ending_debris_3_path with sprite flags 9. */
void ending_debris_3_fly(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	const void *path = NULL;

	if (current_object->ending.started == 0u)
	{
		sound_id = 0xBu;
		queue_sound(sound_id, &ignored, &ignored_2);
		current_object->ending.started++;
		current_object->timer = 0;
	}
	path = ending_debris_3_path_data;
	current_object->sprite_flags = 0u;
	current_object->sprite_flags |= 9u;
	animate_ending_debris(path);
}

/* A blast at the tower's base (from the tower's timed list): sound 0xA and start_ending_blast on its
   first frame, at (0x90, 0xA0), animate_tower_blast. */
void ending_tower_blast_1(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started == 0u)
	{
		sound_id = 0xAu;
		queue_sound(sound_id, &ignored, &ignored_2);
		start_ending_blast();
	}
	current_object->screen_x = 0x90;
	current_object->screen_y = 0xA0;
	animate_tower_blast();
}

/* The second tower blast, at (0xA1, 0x98): as ending_tower_blast_1. */
void ending_tower_blast_2(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started == 0u)
	{
		sound_id = 0xAu;
		queue_sound(sound_id, &ignored, &ignored_2);
		start_ending_blast();
	}
	current_object->screen_x = 0xA1;
	current_object->screen_y = 0x98;
	animate_tower_blast();
}

/* The third tower blast, at (0xAE, 0xA0): as ending_tower_blast_1. */
void ending_tower_blast_3(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started == 0u)
	{
		sound_id = 0xAu;
		queue_sound(sound_id, &ignored, &ignored_2);
		start_ending_blast();
	}
	current_object->screen_x = 0xAE;
	current_object->screen_y = 0xA0;
	animate_tower_blast();
}

/* A blast along the horizon (from the tower's timed list): sound 9 and start_ending_blast on its first
   frame, at (0x35, 0xAA), animate_horizon_blast. */
void ending_horizon_blast_1(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started == 0u)
	{
		sound_id = 9u;
		queue_sound(sound_id, &ignored, &ignored_2);
		start_ending_blast();
	}
	current_object->screen_x = 0x35;
	current_object->screen_y = 0xAA;
	animate_horizon_blast();
}

/* The second horizon blast, at (0x52, 0xA8): as ending_horizon_blast_1. */
void ending_horizon_blast_2(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started == 0u)
	{
		sound_id = 9u;
		queue_sound(sound_id, &ignored, &ignored_2);
		start_ending_blast();
	}
	current_object->screen_x = 0x52;
	current_object->screen_y = 0xA8;
	animate_horizon_blast();
}

/* The third horizon blast, at (0x73, 0xA5): as ending_horizon_blast_1. */
void ending_horizon_blast_3(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started == 0u)
	{
		sound_id = 9u;
		queue_sound(sound_id, &ignored, &ignored_2);
		start_ending_blast();
	}
	current_object->screen_x = 0x73;
	current_object->screen_y = 0xA5;
	animate_horizon_blast();
}

/* The fourth horizon blast, at (0x93, 0xA0): as ending_horizon_blast_1. */
void ending_horizon_blast_4(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started == 0u)
	{
		sound_id = 9u;
		queue_sound(sound_id, &ignored, &ignored_2);
		start_ending_blast();
	}
	current_object->screen_x = 0x93;
	current_object->screen_y = 0xA0;
	animate_horizon_blast();
}

/* The fifth horizon blast, at (0xAD, 0x9E): as ending_horizon_blast_1. */
void ending_horizon_blast_5(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started == 0u)
	{
		sound_id = 9u;
		queue_sound(sound_id, &ignored, &ignored_2);
		start_ending_blast();
	}
	current_object->screen_x = 0xAD;
	current_object->screen_y = 0x9E;
	animate_horizon_blast();
}

/* The sixth horizon blast, at (0xC6, 0xA2): as ending_horizon_blast_1. */
void ending_horizon_blast_6(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started == 0u)
	{
		sound_id = 9u;
		queue_sound(sound_id, &ignored, &ignored_2);
		start_ending_blast();
	}
	current_object->screen_x = 0xC6;
	current_object->screen_y = 0xA2;
	animate_horizon_blast();
}

/* The seventh horizon blast, at (0xCF, 0xAF): as ending_horizon_blast_1. */
void ending_horizon_blast_7(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started == 0u)
	{
		sound_id = 9u;
		queue_sound(sound_id, &ignored, &ignored_2);
		start_ending_blast();
	}
	current_object->screen_x = 0xCF;
	current_object->screen_y = 0xAF;
	animate_horizon_blast();
}

/* The eighth horizon blast, at (0xE4, 0xAC): as ending_horizon_blast_1. */
void ending_horizon_blast_8(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started == 0u)
	{
		sound_id = 9u;
		queue_sound(sound_id, &ignored, &ignored_2);
		start_ending_blast();
	}
	current_object->screen_x = 0xE4;
	current_object->screen_y = 0xAC;
	animate_horizon_blast();
}

/* The ninth horizon blast: as ending_horizon_blast_1, but only its first frame is at (0xF8, 0xB0); later
   frames are at (0xE4, 0xAC), the eighth blast's spot. */
void ending_horizon_blast_9(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started != 0u)
	{
		current_object->screen_x = 0xE4;
		current_object->screen_y = 0xAC;
		animate_horizon_blast();
		return;
	}
	sound_id = 9u;
	queue_sound(sound_id, &ignored, &ignored_2);
	start_ending_blast();
	current_object->screen_x = 0xF8;
	current_object->screen_y = 0xB0;
	animate_horizon_blast();
}

/* Starts a blast: started 1, frame_index 0, timer 0. */
void start_ending_blast(void)
{
	current_object->start_ending_blast.started = 1u;
	current_object->start_ending_blast.frame_index = 0u;
	current_object->timer = 0;
}

/* The big explosion at the tower (from its timed list): at (0xA1, 0x62) in layer 9 with a second-pool
   part kept in speed_x, sound 7; frames from ending_big_explosion_frames and the part's from
   ending_big_explosion_frames_2, the next every 6 frames; at the 0xFFFF end the part is freed and it is
   removed. */
void ending_big_explosion(void)
{
	struct object *object = NULL;
	uint8_t sound_id = 0;
	uint16_t speed_x = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	const struct ending_explosion_frame *frame_record = NULL, *second_frame_record = NULL;

	if (current_object->ending.started == 0u)
	{
		current_object->ending.frame_index = 0u;
		current_object->timer = 0;
		current_object->ending.started = 1u;
		current_object->step = 0u;
		current_object->screen_x = 0xA1;
		current_object->screen_y = 0x62;
		current_object->sprite_layer = 9u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_palette = 0x1100u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->speed_x = address_of(object);
		current_object = object;
		current_object->screen_x = 0xA1;
		current_object->screen_y = 0x62;
		current_object->sprite_layer = 9u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_palette = 0x1100u;
		sound_id = 7u;
		queue_sound(sound_id, &ignored_3, &ignored_2);
	}
	current_object = object_cursor;
	frame_record = record_at(ending_big_explosion_frames_data, current_object->ending.frame_index * 4u);
	second_frame_record = record_at(ending_big_explosion_frames_2_data, current_object->ending.frame_index * 4u);
	if (frame_record->sprite_frame == 0xFFFFu)
	{
		speed_x = (uint16_t)object_cursor->speed_x;
		free_object_2(speed_x);
		delete_current_object();
		return;
	}
	current_object->sprite_frame = frame_record->sprite_frame;
	current_object->sprite_flags = frame_record->sprite_flags;
	queue_sprite_in_layer();
	if (second_frame_record->sprite_frame != 0xFFFFu)
	{
		current_object = pointer_if_any(current_object->speed_x);
		current_object->sprite_frame = second_frame_record->sprite_frame;
		current_object->sprite_flags = second_frame_record->sprite_flags;
		queue_sprite_in_layer();
		current_object = object_cursor;
	}
	current_object->timer++;
	if (current_object->timer >= 6)
	{
		current_object->timer = 0;
		current_object->ending.frame_index++;
	}
}

/* The flash to white (from the tower's timed list): mixer_offset_select 0x80FF and the second colour
   offsets up from 0 by 1 every 3 frames; at 0x1F it sets ending_first_scene_done, starts
   ending_credits_fade_in and is removed. */
void ending_flash_to_white(void)
{
	uint32_t ignored = 0;
	struct object *object = NULL;

	if (current_object->ending.started == 0u)
	{
		current_object->ending.started = 1u;
		game->mixer_offset_select = 0x80FFu;
		game->color_offset_2_red = 0u;
		game->color_offset_2_blue = 0u;
		game->color_offset_2_green = 0u;
		current_object->timer = 0;
	}
	current_object->timer++;
	if (current_object->timer >= 3)
	{
		game->color_offset_2_red++;
		game->color_offset_2_blue++;
		game->color_offset_2_green++;
		current_object->timer = 0;
	}
	if (game->color_offset_2_red != 0x1Fu)
		return;
	game->ending_first_scene_done = 1u;
	allocate_object_outside_loop(&ignored, &object);
	object_set_handler(object, FUNCTION_ending_credits_fade_in);
	object->ending.started = 0u;
	delete_current_object();
}

/* Draws the next ending_horizon_blast_frames frame (draw_ending_blast_frame); removed at the 0xFFFF end. */
void animate_horizon_blast(void)
{
	const uint16_t *frame_entry = NULL;

	frame_entry = record_at(ending_horizon_blast_frames_data, current_object->animate_horizon_blast.frame_index * 2u);
	if (frame_entry[0] != 0xFFFFu)
	{
		draw_ending_blast_frame(address_of(frame_entry));
		return;
	}
	delete_current_object();
}

/* Unused: the same code as draw_ending_blast_frame. */
void draw_ending_blast_frame_copy(uint32_t frame_entry)
{
	current_object->sprite_frame = ENDING_SPRITE_FRAMES(frame_entry)[0];
	current_object->sprite_layer = 6u;
	current_object->sprite_flags = 0u;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_palette = 0x10B0u;
	queue_sprite_in_layer();
	current_object->timer++;
	if (current_object->timer >= 6)
	{
		current_object->draw_ending_blast_frame.frame_index++;
		current_object->timer = 0;
	}
}

/* Draws the next ending_tower_blast_frames frame (draw_ending_blast_frame); removed at the 0xFFFF end. */
void animate_tower_blast(void)
{
	const uint16_t *frame_entry = NULL;

	frame_entry = record_at(ending_tower_blast_frames_data, current_object->animate_tower_blast.frame_index * 2u);
	if (frame_entry[0] != 0xFFFFu)
	{
		draw_ending_blast_frame(address_of(frame_entry));
		return;
	}
	delete_current_object();
}

/* Draws the blast frame at frame_entry (layer 6, palette 0x10B0, scale 0x100) and steps frame_index
   every 6 frames. */
void draw_ending_blast_frame(uint32_t frame_entry)
{
	current_object->sprite_frame = ENDING_SPRITE_FRAMES(frame_entry)[0];
	current_object->sprite_layer = 6u;
	current_object->sprite_flags = 0u;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_palette = 0x10B0u;
	queue_sprite_in_layer();
	current_object->timer++;
	if (current_object->timer >= 6)
	{
		current_object->draw_ending_blast_frame.frame_index++;
		current_object->timer = 0;
	}
}

/* Moves a piece of debris along path: the first record whose end_time is above the object's timer gives
   its screen x, y and sprite (palette 0x10C0, layer 6); removed at the 0xFFFF record. Only timer_low
   (timer's low byte) counts up, so timer wraps at 0x100. */
void animate_ending_debris(const struct debris_path_step *path)
{
	current_object->animate_ending_debris.timer_low++;
	for (;;)
	{
		if ((uint16_t)path->end_time == 0xFFFFu)
		{
			delete_current_object();
			return;
		}
		if (current_object->timer < path->end_time)
			break;
		path = path + 1;
	}
	current_object->sprite_palette = 0x10C0u;
	current_object->sprite_layer = 6u;
	current_object->screen_x = path->screen_x;
	current_object->screen_y = path->screen_y;
	current_object->sprite_frame = path->sprite_frame;
	current_object->sprite_scale = 0x100u;
	queue_sprite_in_layer();
}

/* One step of timed_spawns_2 for the tower: once the next record's time is reached (the object's timer)
   it starts an object whose handler is the record's offset from ending_debris_1_fly, and moves on
   (list_index); the 0xFFFF end does nothing. object is only scratch. */
void run_timed_spawns_2(uint32_t object)
{
	uint32_t ignored = 0;
	struct object *object_2 = NULL;
	const struct timed_spawn *spawn_record = NULL;

	spawn_record = record_at(timed_spawns_2_data, current_object->run_timed_spawns.list_index * 4u);
	current_object->z = spawn_record->handler_offset;
	if (current_object->z_fraction != 0xFFFFu && spawn_record->time <= current_object->timer)
	{
		allocate_object_outside_loop(&ignored, &object_2);
		current_object->z += function_address(FUNCTION_ending_debris_1_fly);
		object_2->handler = current_object->z;
		object_2->flags_low_byte = 0u;
		current_object->run_timed_spawns.list_index++;
	}
}

/* The dark hills under the tower (sprite 0x9AC0, palette 0x10F0, layer 5) at (0x9E, 0xBE); after 0x258
   frames it starts ending_dust_cloud_rise once; removed once ending_first_scene_done is 1. */
void ending_horizon_show(void)
{
	uint32_t ignored = 0;
	struct object *object = NULL;

	if (current_object->ending.started == 0u)
	{
		current_object->ending.started++;
		current_object->timer = 0;
	}
	if (game->ending_first_scene_done == 1u)
	{
		delete_current_object();
		return;
	}
	current_object->sprite_layer = 5u;
	current_object->screen_x = 0x9E;
	current_object->screen_y = 0xBE;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_frame = 0x9AC0u;
	current_object->sprite_flags = 0u;
	current_object->sprite_palette = 0x10F0u;
	queue_sprite_in_layer();
	current_object->timer++;
	if ((int16_t)current_object->flags_low <= 1 && current_object->timer >= 0x258)
	{
		allocate_object_outside_loop(&ignored, &object);
		object_set_handler(object, FUNCTION_ending_dust_cloud_rise);
		object->ending.started = 0u;
		current_object->ending.started = 2u;
	}
}

/* The dust cloud along the horizon after the collapse: at x 0x9E (palette 0x10D0, layer 6), every 7
   frames the next (screen y, sprite) of ending_dust_cloud_frames, whose place it keeps in z; removed
   once ending_first_scene_done is 1. */
void ending_dust_cloud_rise(void)
{
	const struct dust_cloud_frame *frame_pointer = NULL;

	if (current_object->ending.started == 0u)
	{
		object_set_z(current_object, ending_dust_cloud_frames_data);
		current_object->ending.started = 1u;
		current_object->timer = 0;
	}
	if (game->ending_first_scene_done == 1u)
	{
		delete_current_object();
		return;
	}
	current_object->timer++;
	current_object->sprite_layer = 6u;
	current_object->screen_x = 0x9E;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_flags = 0u;
	current_object->sprite_palette = 0x10D0u;
	frame_pointer = rom_pointer(current_object->z);
	if ((uint16_t)frame_pointer->screen_y != 0xFFFFu && current_object->timer >= 7)
	{
		current_object->screen_y = frame_pointer->screen_y;
		current_object->sprite_frame = frame_pointer->sprite_frame;
		current_object->z = address_of(&frame_pointer->sprite_frame) + 2u;
		current_object->timer = 0;
	}
	queue_sprite_in_layer();
}

/* Sonic, the centre runner of the first scene: at x 0xA0 from y 0xC0, scale 0x40, palette 0x130, 1 pixel
   up every 0x20 frames; animate_ending_runner with ending_sonic_run_frames. */
void ending_sonic_run_forward(void)
{
	const uint8_t *frame_entry = NULL;

	if (current_object->ending.started == 0u)
	{
		current_object->ending.started++;
		current_object->ending.frame_index = 0u;
		current_object->sprite_scale = 0x40u;
		current_object->screen_y = 0xC0;
		current_object->timer = 0;
		current_object->ending.cycle_count = 0;
	}
	frame_entry = (const uint8_t *)ending_sonic_run_frames_data + (int32_t)(current_object->ending.frame_index * 2u);
	current_object->sprite_palette = 0x130u;
	current_object->sprite_layer = 0u;
	current_object->screen_x = 0xA0;
	current_object->ending.cycle_count++;
	if ((uint16_t)current_object->ending.cycle_count == 0x20u)
	{
		current_object->screen_y--;
		current_object->ending.cycle_count = 0;
	}
	animate_ending_runner(frame_entry);
}

/* Ray, the left runner of the first scene: from (0x90, 0xC0) at scale 0x40, palette 0x140, 2 pixels left
   and 1 up every 0x20 frames; animate_ending_runner with ending_ray_run_frames. */
void ending_ray_run_forward(void)
{
	const uint8_t *frame_entry = NULL;

	if (current_object->ending.started == 0u)
	{
		current_object->ending.started++;
		current_object->ending.frame_index = 0u;
		current_object->sprite_scale = 0x40u;
		current_object->screen_y = 0xC0;
		current_object->screen_x = 0x90;
		current_object->timer = 0;
		current_object->ending.cycle_count = 0;
	}
	frame_entry = (const uint8_t *)ending_ray_run_frames_data + (int32_t)(current_object->ending.frame_index * 2u);
	current_object->sprite_palette = 0x140u;
	current_object->sprite_layer = 1u;
	current_object->ending.cycle_count++;
	if ((uint16_t)current_object->ending.cycle_count == 0x20u)
	{
		current_object->screen_x--;
		current_object->screen_x--;
		current_object->screen_y--;
		current_object->ending.cycle_count = 0;
	}
	animate_ending_runner(frame_entry);
}

/* Mighty, the right runner of the first scene: from (0xB0, 0xC0) at scale 0x40, palette 0x150, 2 pixels
   right and 1 up every 0x20 frames; animate_ending_runner with ending_mighty_run_frames. */
void ending_mighty_run_forward(void)
{
	const uint8_t *frame_entry = NULL;

	if (current_object->ending.started == 0u)
	{
		current_object->ending.started++;
		current_object->ending.frame_index = 0u;
		current_object->sprite_scale = 0x40u;
		current_object->screen_y = 0xC0;
		current_object->screen_x = 0xB0;
		current_object->timer = 0;
		current_object->ending.cycle_count = 0;
	}
	frame_entry = (const uint8_t *)ending_mighty_run_frames_data + (int32_t)(current_object->ending.frame_index * 2u);
	current_object->sprite_palette = 0x150u;
	current_object->sprite_layer = 1u;
	current_object->ending.cycle_count++;
	if ((uint16_t)current_object->ending.cycle_count == 0x20u)
	{
		current_object->screen_x++;
		current_object->screen_x++;
		current_object->screen_y--;
		current_object->ending.cycle_count = 0;
	}
	animate_ending_runner(frame_entry);
}

/* The road under the runners (palette 0x12B0, layer 2) at (0x9F, 0xD4): the next of the 5
   ending_road_frames every frame; removed once ending_first_scene_done is 1. */
void ending_road_scroll(void)
{
	if (current_object->ending.started == 0u)
	{
		current_object->ending.started++;
		current_object->ending.frame_index = 0u;
		current_object->sprite_scale = 0x100u;
		current_object->screen_y = 0xD4;
		current_object->screen_x = 0x9F;
		current_object->sprite_layer = 2u;
		current_object->sprite_flags = 0u;
		current_object->sprite_palette = 0x12B0u;
		current_object->timer = 0;
		current_object->ending.cycle_count = 0;
	}
	current_object->ending.cycle_count++;
	if (game->ending_first_scene_done == 1u)
	{
		delete_current_object();
		return;
	}
	if (current_object->ending.cycle_count > 4)
		current_object->ending.cycle_count = 0;
	current_object->sprite_frame = ending_road_frames[(uint16_t)current_object->ending.cycle_count];
	queue_sprite_in_layer();
}

/* Back from white for the credits: the first frame loads the credits palettes, sets the second colour
   offsets to 0x1F, starts ending_credits_spawner_run and sets up the layers, the backdrop colour
   (0x5FD2) and the scrolls; after 0x78 frames it starts ending_music_play once and lowers the offsets by
   1 every 3 frames, removed at 0. */
void ending_credits_fade_in(void)
{
	uint32_t dest = 0, ignored = 0;
	struct object *object = NULL;

	if (current_object->ending.started == 0u)
	{
		dest = load_credits_palettes();
		game->color_offset_2_red = 0x1Fu;
		game->color_offset_2_blue = 0x1Fu;
		game->color_offset_2_green = 0x1Fu;
		allocate_object_outside_loop(&ignored, &object);
		object_set_handler(object, FUNCTION_ending_credits_spawner_run);
		object->ending.started = 0u;
		video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_WINDOWS_PLANE_1 | VIDEO_WINDOWS_PLANE_2 | VIDEO_WINDOWS_PLANE_3 | VIDEO_WINDOWS_BITMAP);
		video_planes_hide(VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP | VIDEO_OUTSIDE_PLANE_1 | VIDEO_WINDOWS_PLANE_1);
		video_backdrop_table_set(0x200u);
		video_backdrop_colour(0x5FD2u);
		game->nbg2_scroll_x = 0u;
		game->nbg2_scroll_y = 0u;
		game->nbg1_scroll_x_int = 0u;
		game->nbg1_scroll_y_int = 0u;
		game->mixer_blend &= 0x1F00u;
		current_object->ending.cycle_count = 0;
		current_object->timer = 0;
		current_object->ending.started = 1u;
		current_object->step = 0u;
	}
	current_object->timer++;
	if (current_object->timer < 0x78)
		return;
	current_object->timer = 0x79;
	if (current_object->step == 0u)
	{
		allocate_object_outside_loop(&ignored, &object);
		object_set_handler(object, FUNCTION_ending_music_play);
		object->ending.started = 0u;
		current_object->step = 1u;
	}
	if (game->color_offset_2_red == 0u)
	{
		delete_current_object();
		return;
	}
	current_object->ending.cycle_count++;
	if (current_object->ending.cycle_count >= 3)
	{
		game->color_offset_2_red--;
		game->color_offset_2_blue--;
		game->color_offset_2_green--;
		current_object->ending.cycle_count = 0;
	}
}

/* The credits' timer object: counts its timer and runs run_timed_spawns_3, which starts the portrait,
   the name plate and the seven credit blocks. */
void ending_credits_spawner_run(void)
{
	if (current_object->ending.started == 0u)
	{
		current_object->ending.started = 1u;
		current_object->timer = 0;
		current_object->ending.list_index = 0u;
	}
	current_object->timer++;
	run_timed_spawns_3();
}

/* Sets bit 0x400 of video_control (the tile bank bit), drops the pending vblank copies and loads
   tile_bank_1_palette_list. */
uint32_t load_credits_palettes(void)
{
	uint32_t dest = 0, ignored = 0, palette_list = 0;

	video_mode_clear(VIDEO_MODE_TILE_BANK);
	video_mode_set(VIDEO_MODE_TILE_BANK);
	game->vblank_copies_pending = 0u;
	game->vblank_copy_count = 0u;
	palette_list = tile_bank_1_palette_list_ADDRESS;
	load_palette_list(palette_list, &ignored, &dest);
	return dest;
}

/* Queues sounds 0x94 and 0x82 (the ending music) on its first frame, then the ending_music_cues sounds
   at their times; removed at the 0xFFFF end. */
void ending_music_play(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	const struct ending_music_cue *cue_record = NULL;

	if (current_object->ending.started == 0u)
	{
		current_object->ending.started = 1u;
		current_object->timer = 0;
		sound_id = 0x94u;
		queue_sound(sound_id, &ignored, &ignored_2);
		sound_id = 0x82u;
		queue_sound(sound_id, &ignored, &ignored_2);
		current_object->sprite_offset_x = 0;
		current_object->sprite_offset_y = 0;
		current_object->ending.list_index = 0u;
	}
	cue_record = record_at(ending_music_cues_data, current_object->ending.list_index * 4u);
	if ((uint16_t)cue_record->time == 0xFFFFu)
	{
		delete_current_object();
		return;
	}
	if (cue_record->time <= current_object->timer)
	{
		sound_id = (uint8_t)cue_record->sound_id;
		queue_sound(sound_id, &ignored, &ignored_2);
		current_object->ending.list_index++;
	}
	current_object->timer++;
}

/* The credits' character portrait at (0xE8, 0x4C): sprite and palette from ending_portrait_frames and
   ending_portrait_palettes by its timer, over a backdrop part (sprite 0x9880, kept in speed_y, palettes
   from ending_portrait_backdrop_palettes); at the end the part is freed and it is removed. */
void ending_portrait_show(void)
{
	struct object *object = NULL;
	uint16_t speed_y = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	const struct ending_timed_frame *timed_record = NULL;
	const struct ending_timed_palette *palette_record = NULL, *palette_step = NULL;

	if (current_object->ending.started == 0u)
	{
		current_object->ending.started = 1u;
		current_object->timer = 0;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->speed_y = address_of(object);
	}
	current_object->timer++;
	timed_record = ending_portrait_frames_data;
	palette_record = ending_portrait_palettes_data;
	while (timed_record->end_time < current_object->timer)
	{
		timed_record = timed_record + 1;
		palette_record = palette_record + 1;
		if ((uint16_t)timed_record->end_time == 0xFFFFu)
		{
			speed_y = (uint16_t)current_object->speed_y;
			free_object_2(speed_y);
			delete_current_object();
			return;
		}
	}
	current_object->sprite_frame = timed_record->sprite_frame;
	current_object->sprite_palette = palette_record->sprite_palette;
	current_object->screen_x = 0xE8;
	current_object->screen_y = 0x4C;
	current_object->sprite_layer = 0u;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_flags = 0u;
	queue_sprite_in_layer();
	palette_step = ending_portrait_backdrop_palettes_data;
	while (palette_step->end_time < current_object->timer)
	{
		palette_step = palette_step + 1;
		if ((uint16_t)palette_step->end_time == 0xFFFFu)
			return;
	}
	current_object = pointer_if_any(current_object->speed_y);
	current_object->sprite_frame = 0x9880u;
	current_object->sprite_palette = palette_step->sprite_palette;
	current_object->screen_x = 0xE8;
	current_object->screen_y = 0x4C;
	current_object->sprite_layer = 0u;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_flags = 0u;
	queue_sprite_in_layer();
}

/* The name plate under the portrait: the first frame sets clip rectangle 1 to 0xB1,0x21-0x120,0x78 and
   takes a second-pool part (kept in z: sprite 0x9800 above, at 0xE9,0x18); the plate by its timer from
   ending_name_plate_frames at (0xE8, 0xA3), NBG0 scrolling 1 a frame; at the end ending_window_open. */
void ending_name_plate_show(void)
{
	uint32_t ignored = 0, ignored_2 = 0;
	const struct ending_timed_frame *frame_record = NULL;
	struct object *object_2 = NULL;

	if (current_object->ending.started == 0u)
	{
		current_object->ending.started = 1u;
		current_object->timer = 0;
		video_window_set(1u, VIDEO_WINDOW_LEFT, 0xB1u);
		video_window_set(1u, VIDEO_WINDOW_RIGHT, 0x120u);
		video_window_set(1u, VIDEO_WINDOW_TOP, 0x21u);
		video_window_set(1u, VIDEO_WINDOW_BOTTOM, 0x78u);
		allocate_object_2(&ignored, &ignored_2, &object_2);
		current_object->z = address_of(object_2);
	}
	current_object->timer++;
	frame_record = ending_name_plate_frames_data;
	while (frame_record->end_time < current_object->timer)
	{
		frame_record = frame_record + 1;
		if ((uint16_t)frame_record->end_time == 0xFFFFu)
		{
			allocate_object_outside_loop(&ignored, &object_2);
			object_set_handler(object_2, FUNCTION_ending_window_open);
			object_2->ending.started = 0u;
			delete_current_object();
			return;
		}
	}
	game->nbg0_scroll_x_int++;
	current_object->sprite_frame = frame_record->sprite_frame;
	current_object->screen_x = 0xE8;
	current_object->screen_y = 0xA3;
	current_object->sprite_layer = 0u;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_flags = 0u;
	current_object->sprite_palette = 0x1020u;
	queue_sprite_in_layer();
	current_object = pointer_if_any(current_object->z);
	current_object->sprite_frame = 0x9800u;
	current_object->sprite_palette = 0x1030u;
	current_object->screen_x = 0xE9;
	current_object->screen_y = 0x18;
	current_object->sprite_layer = 0u;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_flags = 0u;
	queue_sprite_in_layer();
}

/* The first credit block: the team logo (header 0x9850 at screen y 0xF4) and its credits_team_logo_parts
   part, kept in speed_y, scroll up 1 pixel every 2 frames until the part is at screen y -0x14; then the
   part is freed and it is removed. */
void ending_credits_team_logo_scroll(void)
{
	uint16_t speed_y = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	const struct credit_part *field_cursor = NULL;
	struct object *object = NULL;

	if (current_object->ending.started == 0u)
	{
		current_object->ending.started = 1u;
		current_object->timer = 0;
		current_object->step = 0u;
		current_object->screen_y = 0xF4;
		current_object->sprite_frame = 0x9850u;
		current_object->sprite_palette = 0x1010u;
		init_credits_sprite();
		object_set_speed_x(current_object, credits_team_logo_parts_data);
		for (;;)
		{
			field_cursor = rom_pointer(object_cursor->speed_x);
			if (field_cursor->sprite_frame == 0xFFFFu)
				break;
			allocate_object_2(&ignored, &ignored_2, &object);
			object->sprite_frame = field_cursor->sprite_frame;
			object->screen_y = field_cursor->screen_y;
			object->sprite_palette = field_cursor->sprite_palette;
			current_object = object_from_link((uint16_t)(address_of(current_object) + field_cursor->slot));
			object_cursor->speed_x = address_of(&field_cursor->slot) + 2u;
			set_halves32(&current_object->credit_part_slot, address_of(object));
			current_object = object;
			init_credits_sprite();
		}
	}
	if (current_object->step != 0u)
	{
		speed_y = (uint16_t)object_cursor->speed_y;
		free_object_2(speed_y);
		delete_current_object();
		return;
	}
	object_cursor->timer++;
	scroll_credits_sprite();
	current_object = pointer_if_any(current_object->speed_y);
	scroll_credits_sprite();
	wrap_credits_scroll_timer();
	current_object = pointer_if_any(current_object->speed_y);
	if (current_object->screen_y <= -0x14)
	{
		object_cursor->step = 1u;
		return;
	}
}

/* The DIRECTOR. credit block: header 0x97C8 and its credits_director_parts (kept in speed_y and z);
   scroll_credits_block does the rest. */
void ending_credits_director_scroll(void)
{
	uint32_t ignored = 0, ignored_2 = 0;
	const struct credit_part *field_cursor = NULL;
	struct object *object = NULL;

	if (current_object->ending.started != 0u)
	{
		scroll_credits_block();
		return;
	}
	current_object->ending.started = 1u;
	current_object->timer = 0;
	current_object->step = 0u;
	current_object->screen_y = 0xF4;
	current_object->sprite_frame = 0x97C8u;
	current_object->sprite_palette = 0x1010u;
	init_credits_sprite();
	object_set_speed_x(current_object, credits_director_parts_data);
	for (;;)
	{
		field_cursor = rom_pointer(object_cursor->speed_x);
		if (field_cursor->sprite_frame == 0xFFFFu)
			break;
		allocate_object_2(&ignored, &ignored_2, &object);
		object->sprite_frame = field_cursor->sprite_frame;
		object->screen_y = field_cursor->screen_y;
		object->sprite_palette = field_cursor->sprite_palette;
		current_object = object_from_link((uint16_t)(address_of(current_object) + field_cursor->slot));
		object_cursor->speed_x = address_of(&field_cursor->slot) + 2u;
		set_halves32(&current_object->credit_part_slot, address_of(object));
		current_object = object;
		init_credits_sprite();
	}
	scroll_credits_block();
}

/* Scrolls a credit block: the header and its parts in speed_y and z move up 1 pixel every 2 frames until
   the part in z is at screen y -0x14 (scrolled_out); then the parts are freed and the block removed. The
   longer blocks use it only on their first frame. */
void scroll_credits_block(void)
{
	uint16_t speed_y = 0, z = 0;

	if (current_object->scroll_credits.scrolled_out != 0u)
	{
		speed_y = (uint16_t)object_cursor->speed_y;
		free_object_2(speed_y);
		z = (uint16_t)object_cursor->z;
		free_object_2(z);
		delete_current_object();
		return;
	}
	object_cursor->timer++;
	scroll_credits_sprite();
	current_object = pointer_if_any(current_object->speed_y);
	scroll_credits_sprite();
	current_object = pointer_if_any(current_object->z);
	scroll_credits_sprite();
	wrap_credits_scroll_timer();
	current_object = pointer_if_any(current_object->z);
	if (current_object->screen_y <= -0x14)
	{
		object_cursor->scroll_credits.scrolled_out = 1u;
		return;
	}
}

/* The PROGRAM. credit block: header 0x97C0 and four credits_program_parts kept in speed_y, z,
   ending.part_3 and animation, scrolling up 1 pixel every 2 frames until the last is at screen y -0x14;
   then the parts are freed and it is removed. */
void ending_credits_program_scroll(void)
{
	uint16_t animation = 0, speed_y = 0, z = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	const struct credit_part *field_cursor = NULL;
	struct object *object = NULL, *part = NULL;

	if (current_object->ending.started != 0u)
	{
		if (current_object->step == 0u)
		{
			object_cursor->timer++;
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->speed_y);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->z);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->ending.part_3);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->animation);
			scroll_credits_sprite();
			wrap_credits_scroll_timer();
			current_object = pointer_if_any(current_object->animation);
			if (current_object->screen_y <= -0x14)
			{
				object_cursor->step = 1u;
				return;
			}
			return;
		}
		speed_y = (uint16_t)object_cursor->speed_y;
		free_object_2(speed_y);
		z = (uint16_t)object_cursor->z;
		free_object_2(z);
		part = pointer_if_any(object_cursor->ending.part_3);
		free_object_2(link_of_object(part));
		animation = (uint16_t)object_cursor->animation;
		free_object_2(animation);
		delete_current_object();
		return;
	}
	current_object->ending.started = 1u;
	current_object->step = 0u;
	current_object->timer = 0;
	current_object->screen_y = 0xF4;
	current_object->sprite_frame = 0x97C0u;
	current_object->sprite_palette = 0x1010u;
	init_credits_sprite();
	object_set_speed_x(current_object, credits_program_parts_data);
	for (;;)
	{
		field_cursor = rom_pointer(object_cursor->speed_x);
		if (field_cursor->sprite_frame == 0xFFFFu)
			break;
		allocate_object_2(&ignored, &ignored_2, &object);
		object->sprite_frame = field_cursor->sprite_frame;
		object->screen_y = field_cursor->screen_y;
		object->sprite_palette = field_cursor->sprite_palette;
		current_object = object_from_link((uint16_t)(address_of(current_object) + field_cursor->slot));
		object_cursor->speed_x = address_of(&field_cursor->slot) + 2u;
		set_halves32(&current_object->credit_part_slot, address_of(object));
		current_object = object;
		init_credits_sprite();
	}
	scroll_credits_block();
}

/* The DESIGN. credit block: header 0x97E8 and five credits_design_parts kept in speed_y, z,
   ending.part_3, animation and x, scrolling up 1 pixel every 2 frames until the last is at screen y
   -0x14; then the parts are freed and it is removed. */
void ending_credits_design_scroll(void)
{
	uint16_t animation = 0, speed_y = 0, x = 0, z = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	const struct credit_part *field_cursor = NULL;
	struct object *object = NULL, *part = NULL;

	if (current_object->ending.started != 0u)
	{
		if (current_object->step == 0u)
		{
			object_cursor->timer++;
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->speed_y);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->z);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->ending.part_3);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->animation);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->x);
			scroll_credits_sprite();
			wrap_credits_scroll_timer();
			current_object = pointer_if_any(current_object->x);
			if (current_object->screen_y <= -0x14)
			{
				object_cursor->step = 1u;
				return;
			}
			return;
		}
		speed_y = (uint16_t)object_cursor->speed_y;
		free_object_2(speed_y);
		z = (uint16_t)object_cursor->z;
		free_object_2(z);
		part = pointer_if_any(object_cursor->ending.part_3);
		free_object_2(link_of_object(part));
		animation = (uint16_t)object_cursor->animation;
		free_object_2(animation);
		x = (uint16_t)object_cursor->x;
		free_object_2(x);
		delete_current_object();
		return;
	}
	current_object->ending.started = 1u;
	current_object->step = 0u;
	current_object->timer = 0;
	current_object->screen_y = 0xF4;
	current_object->sprite_frame = 0x97E8u;
	current_object->sprite_palette = 0x1010u;
	init_credits_sprite();
	object_set_speed_x(current_object, credits_design_parts_data);
	for (;;)
	{
		field_cursor = rom_pointer(object_cursor->speed_x);
		if (field_cursor->sprite_frame == 0xFFFFu)
			break;
		allocate_object_2(&ignored, &ignored_2, &object);
		object->sprite_frame = field_cursor->sprite_frame;
		object->screen_y = field_cursor->screen_y;
		object->sprite_palette = field_cursor->sprite_palette;
		current_object = object_from_link((uint16_t)(address_of(current_object) + field_cursor->slot));
		object_cursor->speed_x = address_of(&field_cursor->slot) + 2u;
		set_halves32(&current_object->credit_part_slot, address_of(object));
		current_object = object;
		init_credits_sprite();
	}
	scroll_credits_block();
}

/* The SOUND. credit block: header 0x97E0 and four credits_sound_parts kept in speed_y, z, ending.part_3
   and animation, scrolled like ending_credits_program_scroll. */
void ending_credits_sound_scroll(void)
{
	uint16_t animation = 0, speed_y = 0, z = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	const struct credit_part *field_cursor = NULL;
	struct object *object = NULL, *part = NULL;

	if (current_object->ending.started != 0u)
	{
		if (current_object->step == 0u)
		{
			object_cursor->timer++;
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->speed_y);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->z);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->ending.part_3);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->animation);
			scroll_credits_sprite();
			wrap_credits_scroll_timer();
			current_object = pointer_if_any(current_object->animation);
			if (current_object->screen_y <= -0x14)
			{
				object_cursor->step = 1u;
				return;
			}
			return;
		}
		speed_y = (uint16_t)object_cursor->speed_y;
		free_object_2(speed_y);
		z = (uint16_t)object_cursor->z;
		free_object_2(z);
		part = pointer_if_any(object_cursor->ending.part_3);
		free_object_2(link_of_object(part));
		animation = (uint16_t)object_cursor->animation;
		free_object_2(animation);
		delete_current_object();
		return;
	}
	current_object->ending.started = 1u;
	current_object->step = 0u;
	current_object->timer = 0;
	current_object->screen_y = 0xF4;
	current_object->sprite_frame = 0x97E0u;
	current_object->sprite_palette = 0x1010u;
	init_credits_sprite();
	object_set_speed_x(current_object, credits_sound_parts_data);
	for (;;)
	{
		field_cursor = rom_pointer(object_cursor->speed_x);
		if (field_cursor->sprite_frame == 0xFFFFu)
			break;
		allocate_object_2(&ignored, &ignored_2, &object);
		object->sprite_frame = field_cursor->sprite_frame;
		object->screen_y = field_cursor->screen_y;
		object->sprite_palette = field_cursor->sprite_palette;
		current_object = object_from_link((uint16_t)(address_of(current_object) + field_cursor->slot));
		object_cursor->speed_x = address_of(&field_cursor->slot) + 2u;
		set_halves32(&current_object->credit_part_slot, address_of(object));
		current_object = object;
		init_credits_sprite();
	}
	scroll_credits_block();
}

/* The VOICE ACTOR. credit block: header 0x97F0 and five credits_voice_actor_parts kept in speed_y, z,
   ending.part_3, animation and x, scrolled like the other blocks. */
void ending_credits_voice_actor_scroll(void)
{
	uint16_t animation = 0, speed_y = 0, x = 0, z = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	const struct credit_part *field_cursor = NULL;
	struct object *object = NULL, *part = NULL;

	if (current_object->ending.started != 0u)
	{
		if (current_object->step == 0u)
		{
			object_cursor->timer++;
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->speed_y);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->z);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->ending.part_3);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->animation);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->x);
			scroll_credits_sprite();
			wrap_credits_scroll_timer();
			current_object = pointer_if_any(current_object->x);
			if (current_object->screen_y <= -0x14)
			{
				object_cursor->step = 1u;
				return;
			}
			return;
		}
		speed_y = (uint16_t)object_cursor->speed_y;
		free_object_2(speed_y);
		z = (uint16_t)object_cursor->z;
		free_object_2(z);
		part = pointer_if_any(object_cursor->ending.part_3);
		free_object_2(link_of_object(part));
		animation = (uint16_t)object_cursor->animation;
		free_object_2(animation);
		x = (uint16_t)object_cursor->x;
		free_object_2(x);
		delete_current_object();
		return;
	}
	current_object->ending.started = 1u;
	current_object->step = 0u;
	current_object->timer = 0;
	current_object->screen_y = 0xF4;
	current_object->sprite_frame = 0x97F0u;
	current_object->sprite_palette = 0x1010u;
	init_credits_sprite();
	object_set_speed_x(current_object, credits_voice_actor_parts_data);
	for (;;)
	{
		field_cursor = rom_pointer(object_cursor->speed_x);
		if (field_cursor->sprite_frame == 0xFFFFu)
			break;
		allocate_object_2(&ignored, &ignored_2, &object);
		object->sprite_frame = field_cursor->sprite_frame;
		object->screen_y = field_cursor->screen_y;
		object->sprite_palette = field_cursor->sprite_palette;
		current_object = object_from_link((uint16_t)(address_of(current_object) + field_cursor->slot));
		object_cursor->speed_x = address_of(&field_cursor->slot) + 2u;
		set_halves32(&current_object->credit_part_slot, address_of(object));
		current_object = object;
		init_credits_sprite();
	}
	scroll_credits_block();
}

/* The SPECIAL THANKS. credit block, the last: header 0x97D0 and eight credits_special_thanks_parts kept
   in speed_y, z, ending.part_3, animation, x, y, floor_z and previous_floor_z, scrolled like the other
   blocks. */
void ending_credits_special_thanks_scroll(void)
{
	uint16_t animation = 0, floor_z = 0, previous_floor_z = 0, speed_y = 0, x = 0, y = 0, z = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	const struct credit_part *field_cursor = NULL;
	struct object *object = NULL, *part = NULL;

	if (current_object->ending.started != 0u)
	{
		if (current_object->step == 0u)
		{
			object_cursor->timer++;
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->speed_y);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->z);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->ending.part_3);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->animation);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->x);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->y);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->floor_z);
			scroll_credits_sprite();
			current_object = pointer_if_any(current_object->previous_floor_z);
			scroll_credits_sprite();
			wrap_credits_scroll_timer();
			current_object = pointer_if_any(current_object->previous_floor_z);
			if (current_object->screen_y <= -0x14)
			{
				object_cursor->step = 1u;
				return;
			}
			return;
		}
		speed_y = (uint16_t)object_cursor->speed_y;
		free_object_2(speed_y);
		z = (uint16_t)object_cursor->z;
		free_object_2(z);
		part = pointer_if_any(object_cursor->ending.part_3);
		free_object_2(link_of_object(part));
		animation = (uint16_t)object_cursor->animation;
		free_object_2(animation);
		x = (uint16_t)object_cursor->x;
		free_object_2(x);
		y = (uint16_t)object_cursor->y;
		free_object_2(y);
		floor_z = (uint16_t)object_cursor->floor_z;
		free_object_2(floor_z);
		previous_floor_z = (uint16_t)object_cursor->previous_floor_z;
		free_object_2(previous_floor_z);
		delete_current_object();
		return;
	}
	current_object->ending.started = 1u;
	current_object->step = 0u;
	current_object->timer = 0;
	current_object->screen_y = 0xF4;
	current_object->sprite_frame = 0x97D0u;
	current_object->sprite_palette = 0x1010u;
	init_credits_sprite();
	object_set_speed_x(current_object, credits_special_thanks_parts_data);
	for (;;)
	{
		field_cursor = rom_pointer(object_cursor->speed_x);
		if (field_cursor->sprite_frame == 0xFFFFu)
			break;
		allocate_object_2(&ignored, &ignored_2, &object);
		object->sprite_frame = field_cursor->sprite_frame;
		object->screen_y = field_cursor->screen_y;
		object->sprite_palette = field_cursor->sprite_palette;
		current_object = object_from_link((uint16_t)(address_of(current_object) + field_cursor->slot));
		object_cursor->speed_x = address_of(&field_cursor->slot) + 2u;
		set_halves32(&current_object->credit_part_slot, address_of(object));
		current_object = object;
		init_credits_sprite();
	}
	scroll_credits_block();
}

/* Draws a credit sprite in its layer, 1 pixel higher when the block's (object_cursor's) timer has
   reached 2; current_object goes back to object_cursor. */
void scroll_credits_sprite(void)
{
	if (object_cursor->timer >= 2)
		current_object->screen_y--;
	queue_sprite_in_layer();
	current_object = object_cursor;
}

/* Puts the block's (object_cursor's) timer back to 0 once it reaches 2: the credits move 1 pixel every 2
   frames. */
void wrap_credits_scroll_timer(void)
{
	if (object_cursor->timer >= 2)
		object_cursor->timer = 0;
}

/* Puts the current credit sprite at screen x 0x58, layer 0, no flags, scale 0x100; current_object goes
   back to object_cursor. */
void init_credits_sprite(void)
{
	current_object->screen_x = 0x58;
	current_object->sprite_layer = 0u;
	current_object->sprite_flags = 0u;
	current_object->sprite_scale = 0x100u;
	current_object = object_cursor;
}

/* One step of timed_spawns_3 for the credits: once the next record's time is reached it starts an object
   whose handler is the record's offset from ending_credits_fade_in, and moves on; at the 0xFFFF end the
   timer object is removed. */
void run_timed_spawns_3(void)
{
	uint32_t ignored = 0;
	struct object *object = NULL;
	const struct timed_spawn *spawn_record = NULL;

	spawn_record = record_at(timed_spawns_3_data, current_object->run_timed_spawns.list_index * 4u);
	current_object->z = spawn_record->handler_offset;
	if (current_object->z_fraction == 0xFFFFu)
	{
		delete_current_object();
		return;
	}
	if (spawn_record->time <= current_object->timer)
	{
		allocate_object_outside_loop(&ignored, &object);
		current_object->z += function_address(FUNCTION_ending_credits_fade_in);
		object->handler = current_object->z;
		object->flags_low_byte = 0u;
		current_object->run_timed_spawns.list_index++;
	}
}

/* Draws a runner of the first scene with the frame at frame_entry: it grows by 1 every 4 frames and
   takes the next of its 12 frames every 2; removed once ending_first_scene_done is 1. */
void animate_ending_runner(const uint8_t *frame_entry)
{
	if (game->ending_first_scene_done == 1u)
	{
		delete_current_object();
		return;
	}
	current_object->sprite_frame = ((const uint16_t *)frame_entry)[0];
	current_object->sprite_flags = 0x100u;
	queue_sprite_in_layer();
	current_object->timer++;
	if ((current_object->timer & 3u) == 2u)
		current_object->sprite_scale++;
	if ((current_object->timer & 1u) != 0u)
	{
		current_object->animate_ending.frame_index++;
		if (current_object->animate_ending.frame_index > 0xB)
			current_object->animate_ending.frame_index = 0;
	}
}

/* Opens the portrait window: clip rectangle 1 grows by 1 pixel a frame on each side up to 0,0-0x140,0xE0
   (step collects a bit per finished edge) while NBG0 scrolls 1 a frame; then it starts
   ending_credits_fade_out and is removed. */
void ending_window_open(void)
{
	uint32_t ignored = 0;
	struct object *object = NULL;

	if (current_object->ending.started == 0u)
	{
		current_object->ending.started = 1u;
		current_object->step = 0u;
	}
	game->nbg0_scroll_x_int++;
	video_window_set(1u, VIDEO_WINDOW_LEFT, video_window_edge(1u, VIDEO_WINDOW_LEFT) - 1u);
	video_window_set(1u, VIDEO_WINDOW_RIGHT, video_window_edge(1u, VIDEO_WINDOW_RIGHT) + 1u);
	video_window_set(1u, VIDEO_WINDOW_TOP, video_window_edge(1u, VIDEO_WINDOW_TOP) - 1u);
	video_window_set(1u, VIDEO_WINDOW_BOTTOM, video_window_edge(1u, VIDEO_WINDOW_BOTTOM) + 1u);
	if ((int16_t)video_window_edge(1u, VIDEO_WINDOW_LEFT) <= 0)
	{
		video_window_set(1u, VIDEO_WINDOW_LEFT, 0u);
		current_object->step |= 1u;
	}
	if ((int16_t)video_window_edge(1u, VIDEO_WINDOW_TOP) <= 0)
	{
		video_window_set(1u, VIDEO_WINDOW_TOP, 0u);
		current_object->step |= 2u;
	}
	if ((int16_t)video_window_edge(1u, VIDEO_WINDOW_RIGHT) >= 0x140)
	{
		video_window_set(1u, VIDEO_WINDOW_RIGHT, 0x140u);
		current_object->step |= 4u;
	}
	if ((int16_t)video_window_edge(1u, VIDEO_WINDOW_BOTTOM) >= 0xE0)
	{
		video_window_set(1u, VIDEO_WINDOW_BOTTOM, 0xE0u);
		current_object->step |= 8u;
	}
	if (current_object->step != 0xFu)
		return;
	allocate_object_outside_loop(&ignored, &object);
	object->ending.started = 0u;
	object_set_handler(object, FUNCTION_ending_credits_fade_out);
	delete_current_object();
}

/* Fades the credits to black (update_fade, fade_kind 0), the second colour offsets following
   color_offset_red/green/blue; when done it starts ending_eggman_scene_fade_in and is removed. */
void ending_credits_fade_out(void)
{
	uint32_t ignored = 0;
	struct object *object = NULL;

	if (current_object->ending.started == 0u)
	{
		game->fade_step = 0u;
		game->fade_kind = 0;
		current_object->ending.started = 1u;
	}
	update_fade(0u);
	game->color_offset_2_red = game->color_offset_red;
	game->color_offset_2_blue = game->color_offset_blue;
	game->color_offset_2_green = game->color_offset_green;
	if (game->fade_kind >= 0)
		return;
	allocate_object_outside_loop(&ignored, &object);
	object->ending.started = 0u;
	object_set_handler(object, FUNCTION_ending_eggman_scene_fade_in);
	delete_current_object();
}

/* Sets up Eggman's scene on its first frame (ending_stripes_script, the page shadows, all layers on) and
   fades it in from black (fade_kind 2), the second colour offsets following; when done it starts
   ending_eggman_fly_in and is removed. */
void ending_eggman_scene_fade_in(void)
{
	uint32_t dest = 0, ignored = 0, ignored_2 = 0, script = 0;
	struct object *object = NULL;

	if (current_object->ending.started != 0u)
	{
		update_fade(0u);
		game->color_offset_2_red = game->color_offset_red;
		game->color_offset_2_blue = game->color_offset_blue;
		game->color_offset_2_green = game->color_offset_green;
		if (game->fade_kind >= 0)
			return;
		allocate_object_outside_loop(&ignored_2, &object);
		object->ending_eggman_fly_in.started = 0u;
		object_set_handler(object, FUNCTION_ending_eggman_fly_in);
		delete_current_object();
		return;
	}
	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_3);
	script = ending_stripes_script_ADDRESS;
	run_vram_script(&ignored, &script, &dest);
	set_halves32(&game->nbg0_pages, 0x3030303u);
	set_halves32(&game->nbg1_pages, 0x2020202u);
	set_halves32(&game->nbg2_pages, 0x8080707u);
	set_halves32(&game->nbg3_pages, 0xF0F0F0Fu);
	video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
	current_object->ending.started = 1u;
	game->fade_step = 0u;
	game->fade_kind = 2;
	game->nbg0_scroll_x_int = 0u;
}

/* Eggman's machine flies in along ending_eggman_flight_path for 0x1E0 frames, a jet flame 0x20 behind it
   until x 0xA6 and eight smoke puffs handed along every 0xA frames (drawn while timer is above 0x32);
   sound 0x75 at 0x104. Then ending_eggman_turn with its sprite; it frees its parts, and its path pointer
   too as if a part. */
void ending_eggman_fly_in(void)
{
	uint8_t sound_id = 0;
	uint16_t path = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	struct object *exhaust_flame = NULL, *object_19 = NULL, *puff = NULL, *puff_2 = NULL, *puff_3 = NULL, *puff_4 = NULL, *puff_5 = NULL, *puff_6 = NULL, *puff_7 = NULL, *puff_8 = NULL, *object = NULL;
	const struct screen_point *y_entry = NULL;

	if (current_object->ending_eggman_fly_in.started == 0u)
	{
		current_object->ending_eggman_fly_in.started = 1u;
		current_object->step = 0u;
		current_object->screen_y = 0x70;
		current_object->screen_x = -0x20;
		object_set_ending_eggman_fly_in_path(current_object, ending_eggman_flight_path_data);
		current_object->timer = 0x1E0;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->ending_eggman_fly_in.exhaust_flame = address_of(object);
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->ending_eggman_fly_in.puff_1 = address_of(object);
		init_eggman_smoke_puff(object);
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->ending_eggman_fly_in.puff_2 = address_of(object);
		init_eggman_smoke_puff(object);
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->ending_eggman_fly_in.puff_3 = address_of(object);
		init_eggman_smoke_puff(object);
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->ending_eggman_fly_in.puff_4 = address_of(object);
		init_eggman_smoke_puff(object);
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->ending_eggman_fly_in.puff_5 = address_of(object);
		init_eggman_smoke_puff(object);
		object->sprite_frame = 0x9B80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->ending_eggman_fly_in.puff_6 = address_of(object);
		init_eggman_smoke_puff(object);
		object->sprite_frame = 0x9B78u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->ending_eggman_fly_in.puff_7 = address_of(object);
		init_eggman_smoke_puff(object);
		object->sprite_frame = 0x9B70u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->ending_eggman_fly_in.puff_8 = address_of(object);
		init_eggman_smoke_puff(object);
		object->sprite_frame = 0x9B68u;
	}
	current_object->timer--;
	if ((uint16_t)current_object->timer == 0x104u)
	{
		sound_id = 0x75u;
		queue_sound(sound_id, &ignored_3, &ignored_2);
	}
	if ((uint16_t)current_object->timer != 0u)
	{
		y_entry = object_ending_eggman_fly_in_path(current_object);
		current_object->screen_x = y_entry->x;
		current_object->screen_y = y_entry->y;
		current_object->sprite_layer = 0u;
		current_object->sprite_frame = 0x9AE0u;
		current_object->sprite_palette = 0x1250u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_flags = 0u;
		current_object->ending_eggman_fly_in.path = address_of(&y_entry->y) + 2u;
		queue_sprite_in_layer();
		if ((uint16_t)current_object->screen_x != 0xA6u)
		{
			current_object = pointer_if_any(current_object->ending_eggman_fly_in.exhaust_flame);
			current_object->sprite_frame = 0x9AB0u;
			if ((object_cursor->timer & 2u) != 0u)
				current_object->sprite_frame = 0x9AB8u;
			current_object->screen_x = object_cursor->screen_x;
			current_object->screen_y = object_cursor->screen_y;
			current_object->sprite_layer = 0u;
			current_object->sprite_scale = 0x100u;
			current_object->screen_x -= 0x20u;
			current_object->sprite_flags = 0u;
			current_object->sprite_palette = 0x10E0u;
			queue_sprite_in_layer();
		}
		else
			current_object->ending_eggman_fly_in.path += 4u;
		current_object = object_cursor;
		if ((uint16_t)((int16_t)current_object->timer % 0xA) == 0u)
		{
			object_19 = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_7);
			object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_8);
			object->screen_x = object_19->screen_x;
			object->screen_y = object_19->screen_y;
			object_19 = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_6);
			object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_7);
			object->screen_x = object_19->screen_x;
			object->screen_y = object_19->screen_y;
			object_19 = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_5);
			object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_6);
			object->screen_x = object_19->screen_x;
			object->screen_y = object_19->screen_y;
			object_19 = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_4);
			object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_5);
			object->screen_x = object_19->screen_x;
			object->screen_y = object_19->screen_y;
			object_19 = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_3);
			object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_4);
			object->screen_x = object_19->screen_x;
			object->screen_y = object_19->screen_y;
			object_19 = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_2);
			object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_3);
			object->screen_x = object_19->screen_x;
			object->screen_y = object_19->screen_y;
			object_19 = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_1);
			object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_2);
			object->screen_x = object_19->screen_x;
			object->screen_y = object_19->screen_y;
			object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_1);
			object->screen_x = object_cursor->screen_x;
			object->screen_y = object_cursor->screen_y;
			object->screen_x -= 0x34u;
		}
		if (object_cursor->timer > 0x32)
		{
			current_object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_1);
			queue_sprite_in_layer();
			current_object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_2);
			queue_sprite_in_layer();
			current_object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_3);
			queue_sprite_in_layer();
			current_object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_4);
			queue_sprite_in_layer();
			current_object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_5);
			queue_sprite_in_layer();
			current_object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_6);
			queue_sprite_in_layer();
			current_object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_7);
			queue_sprite_in_layer();
			current_object = pointer_if_any(object_cursor->ending_eggman_fly_in.puff_8);
			queue_sprite_in_layer();
		}
		return;
	}
	allocate_object_outside_loop(&ignored, &object);
	object->ending.started = 0u;
	object_set_handler(object, FUNCTION_ending_eggman_turn);
	object->sprite_frame = current_object->sprite_frame;
	object->screen_x = current_object->screen_x;
	object->screen_y = current_object->screen_y;
	object->sprite_layer = current_object->sprite_layer;
	object->sprite_flags = current_object->sprite_flags;
	object->sprite_palette = current_object->sprite_palette;
	object->sprite_scale = current_object->sprite_scale;
	exhaust_flame = pointer_if_any(current_object->ending_eggman_fly_in.exhaust_flame);
	free_object_2(link_of_object(exhaust_flame));
	path = (uint16_t)current_object->ending_eggman_fly_in.path;
	free_object_2(path);
	puff = pointer_if_any(current_object->ending_eggman_fly_in.puff_1);
	free_object_2(link_of_object(puff));
	puff_2 = pointer_if_any(current_object->ending_eggman_fly_in.puff_2);
	free_object_2(link_of_object(puff_2));
	puff_3 = pointer_if_any(current_object->ending_eggman_fly_in.puff_3);
	free_object_2(link_of_object(puff_3));
	puff_4 = pointer_if_any(current_object->ending_eggman_fly_in.puff_4);
	free_object_2(link_of_object(puff_4));
	puff_5 = pointer_if_any(current_object->ending_eggman_fly_in.puff_5);
	free_object_2(link_of_object(puff_5));
	puff_6 = pointer_if_any(current_object->ending_eggman_fly_in.puff_6);
	free_object_2(link_of_object(puff_6));
	puff_7 = pointer_if_any(current_object->ending_eggman_fly_in.puff_7);
	free_object_2(link_of_object(puff_7));
	puff_8 = pointer_if_any(current_object->ending_eggman_fly_in.puff_8);
	free_object_2(link_of_object(puff_8));
	delete_current_object();
}

/* Sets up one of Eggman's smoke puffs, piece: sprite 0x9B88, palette 0x1280, layer 0, at screen (-0x10,
   0), scale 0x100. */
void init_eggman_smoke_puff(struct object *piece)
{
	piece->sprite_frame = 0x9B88u;
	piece->sprite_layer = 0u;
	piece->screen_x = -0x10;
	piece->screen_y = 0;
	piece->sprite_scale = 0x100u;
	piece->sprite_flags = 0u;
	piece->sprite_palette = 0x1280u;
}

/* Eggman turns to the viewer: the sprite from ending_eggman_turn_frames by its timer (the other sprite
   fields come from the fly-in); at the 0xFFFF end it starts ending_eggman_scene_fade_out and is removed. */
void ending_eggman_turn(void)
{
	uint32_t ignored = 0;
	const struct ending_timed_frame *frame_record = NULL;
	struct object *object = NULL;

	if (current_object->ending.started == 0u)
	{
		current_object->ending.started = 1u;
		current_object->timer = 0;
		current_object->step = 0u;
	}
	current_object->timer++;
	frame_record = record_at(ending_eggman_turn_frames_data, current_object->step * 4u);
	if ((uint16_t)frame_record->end_time == 0xFFFFu)
	{
		allocate_object_outside_loop(&ignored, &object);
		object->ending.started = 0u;
		object_set_handler(object, FUNCTION_ending_eggman_scene_fade_out);
		delete_current_object();
		return;
	}
	if (frame_record->end_time < current_object->timer)
		current_object->step++;
	current_object->sprite_frame = frame_record->sprite_frame;
	queue_sprite_in_layer();
}

/* Fades Eggman's scene to black (fade_kind 0), the second colour offsets following; when done it starts
   ending_close_up_fade_in and ending_eggman_fly_away and is removed. */
void ending_eggman_scene_fade_out(void)
{
	uint32_t ignored = 0;
	struct object *object = NULL;

	if (current_object->ending.started == 0u)
	{
		game->fade_step = 0u;
		game->fade_kind = 0;
		current_object->ending.started = 1u;
	}
	update_fade(0u);
	game->color_offset_2_red = game->color_offset_red;
	game->color_offset_2_blue = game->color_offset_blue;
	game->color_offset_2_green = game->color_offset_green;
	if (game->fade_kind >= 0)
		return;
	allocate_object_outside_loop(&ignored, &object);
	object->ending.started = 0u;
	object_set_handler(object, FUNCTION_ending_close_up_fade_in);
	allocate_object_outside_loop(&ignored, &object);
	object->ending.started = 0u;
	object_set_handler(object, FUNCTION_ending_eggman_fly_away);
	delete_current_object();
}

/* Fades the close-up in from black (update_fade, fade_kind 2), the second colour offsets following;
   removed when the fade is done. */
void ending_close_up_fade_in(void)
{
	if (current_object->ending.started == 0u)
	{
		current_object->ending.started = 1u;
		game->fade_step = 0u;
		game->fade_kind = 2;
	}
	update_fade(0u);
	game->color_offset_2_red = game->color_offset_red;
	game->color_offset_2_blue = game->color_offset_blue;
	game->color_offset_2_green = game->color_offset_green;
	if (game->fade_kind >= 0)
		return;
	delete_current_object();
}

/* Eggman's machine in close-up flying off (scale 0x200 down by 3, by 2 below 0x100), palette cycling;
   below scale 0x20: sound 9, a twinkle growing to 0x110 and shrinking, the parts freed, then a circle
   opening around (0xA0, 0x70) in the per-line window tables (radius + 3 every other frame) past 0xE0;
   then the three runners across. */
void ending_eggman_fly_away(void)
{
	uint8_t sound_id = 0;
	uint16_t halfwords = 0, line_dy = 0, scale_step = 0, speed_y = 0, z = 0;
	uint32_t cycle = 0, half_width_squared = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, lines_left = 0, palette_count = 0, source = 0;
	video_colour_place dest = {0};
	video_line_place left_entry = {0}, right_entry = {0};
	struct object *object = NULL;

	if (current_object->ending.started == 0u)
	{
		current_object->ending.started = 1u;
		current_object->step = 0u;
		video_planes_set_hidden(VIDEO_PLANE_BITMAP);
		video_planes_hide(VIDEO_PLANE_2);
		game->mixer_nbg1_blend = 0x580u;
		game->mixer_blend = 0u;
		current_object->screen_x = 0xA0;
		current_object->screen_y = 0x70;
		current_object->sprite_layer = 1u;
		current_object->sprite_scale = 0x200u;
		current_object->sprite_flags = 0u;
		current_object->sprite_frame = 0x9AD8u;
		current_object->sprite_palette = 0x1230u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->speed_y = address_of(object);
		object->screen_x = 0xA0;
		object->screen_y = 0x70;
		object->sprite_layer = 0u;
		object->sprite_scale = 0x200u;
		object->sprite_flags = 0u;
		object->sprite_flags += 8u;
		object->sprite_frame = 0x9AD0u;
		object->sprite_palette = 0x1240u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->z = address_of(object);
		object->screen_x = 0xA0;
		object->screen_y = 0x70;
		object->sprite_layer = 0u;
		object->sprite_scale = 0u;
		object->sprite_flags = 0u;
		object->sprite_frame = 0x9B50u;
		object->sprite_palette = 0x1270u;
		sound_id = 0x72u;
		queue_sound(sound_id, &ignored_3, &ignored_2);
	}
	dest = video_colour_of(0x45Eu, 0u);
	palette_count = 1u;
	source = ending_eggman_cycle_palettes_ADDRESS;
	halfwords = 0x10u;
	cycle = palette_cycle_0_ADDRESS;
	game->palette_cycle_0 = 6u;
	game->palette_cycle_0_frames = 9u;
	cycle_palette(pointer_if_any(cycle), halfwords, &ignored_3, &ignored_2, &palette_count, &source, &dest);
	if ((int16_t)current_object->sprite_scale >= 0x20)
	{
		current_object = object_cursor;
		scale_step = 3u;
		if ((int16_t)current_object->sprite_scale < 0x100)
			scale_step = 2u;
		current_object->sprite_scale -= scale_step;
		queue_sprite_in_layer();
		current_object = pointer_if_any(current_object->speed_y);
		current_object->sprite_scale -= scale_step;
		queue_sprite_in_layer();
		return;
	}
	current_object = pointer_if_any(current_object->z);
	switch (object_cursor->step)
	{
	case 0:
	case 7:
		sound_id = 9u;
		queue_sound(sound_id, &ignored_3, &ignored_2);
		set_halves32(&game->nbg2_pages, 0x2020202u);
		object_cursor->step = 1u;
		return;
	case 1:
		current_object->sprite_scale += 5u;
		queue_sprite_in_layer();
		if ((int16_t)current_object->sprite_scale >= 0x110)
			object_cursor->step = 2u;
		return;
	case 2:
		current_object->sprite_scale -= 5u;
		if ((int16_t)current_object->sprite_scale >= 0)
		{
			queue_sprite_in_layer();
			return;
		}
		object_cursor->step = 3u;
		return;
	case 3:
		speed_y = (uint16_t)object_cursor->speed_y;
		free_object_2(speed_y);
		z = (uint16_t)object_cursor->z;
		free_object_2(z);
		object_cursor->step = 4u;
		return;
	case 4:
		video_line_effects(0x5015u);
		video_plane_windows(0x400u);
		video_plane_pages(2u, 0x2020202u);
		game->mixer_nbg2_blend = 0x580u;
		game->mixer_blend = 0u;
		video_planes_set_hidden(VIDEO_PLANE_1 | VIDEO_PLANE_BITMAP | VIDEO_OUTSIDE_PLANE_2 | VIDEO_WINDOWS_PLANE_2);
		game->nbg2_scroll_x_fraction = 0u;
		game->nbg2_scroll_y_fraction = 0u;
		object_cursor->step = 5u;
		game->circle_wipe_radius_low = 0u;
		current_object->cycle_count = 0u;
		fill_value = (fill_value & ~0xFFFFu) | 1u;
		video_pages_fill(0x28u, 0x1u, fill_value);
		fill_value = fill_value & ~0xFFFFu;
		video_pages_fill(0x29u, 0x1u, fill_value);
		return;
	case 5:
		current_object->cycle_count++;
		if ((current_object->cycle_count & 1u) != 0u)
		{
			left_entry = video_line_at(0x28u, 0x70u);
			right_entry = video_line_at(0x29u, 0x70u);
			game->circle_wipe_line = 0x70u;
		}
		else
		{
			game->circle_wipe_radius += 3u;
			left_entry = video_line_at(0x28u, 0x0u);
			right_entry = video_line_at(0x29u, 0x0u);
			game->circle_wipe_line = 0u;
		}
		lines_left = 0x70u;
		do
		{
			half_width_squared = (uint16_t)game->circle_wipe_radius;
			line_dy = (uint16_t)(game->circle_wipe_line - 0x70u);
			half_width_squared = (uint16_t)(half_width_squared * half_width_squared - (uint32_t)line_dy * line_dy);
			if ((int16_t)half_width_squared >= 0)
			{
				half_width_squared = square_root(half_width_squared);
				game->circle_wipe_left = 0xA0u;
				game->circle_wipe_right = 0xA0u;
				game->circle_wipe_right += half_width_squared;
				game->circle_wipe_left -= half_width_squared;
			}
			else if ((current_object->cycle_count & 1u) != 0u)
			{
				if ((int16_t)(video_lines_between(video_line_at(0x28u, 0x0u), left_entry)) <= (int16_t)(game->circle_wipe_radius + 0x70u))
				{
					game->circle_wipe_left = 0u;
					game->circle_wipe_right = 0x13Fu;
				}
				else
				{
					game->circle_wipe_left = 1u;
					game->circle_wipe_right = 0u;
				}
			}
			else if ((int16_t)(0x70u - game->circle_wipe_radius) <= (int16_t)(video_lines_between(video_line_at(0x28u, 0x0u), left_entry)))
			{
				game->circle_wipe_left = 0u;
				game->circle_wipe_right = 0x13Fu;
			}
			else
			{
				game->circle_wipe_left = 1u;
				game->circle_wipe_right = 0u;
			}
			if ((int16_t)game->circle_wipe_left <= 0)
				game->circle_wipe_left = 0u;
			if ((int16_t)game->circle_wipe_right >= 0x13F)
				game->circle_wipe_right = 0x13Fu;
			video_line_value(left_entry, game->circle_wipe_left);
			video_line_value(right_entry, game->circle_wipe_right);
			game->circle_wipe_line++;
			lines_left--;
			video_line_next(&left_entry);
			video_line_next(&right_entry);
		} while (lines_left != 0u);
		if (game->circle_wipe_radius > 0xE0)
			object_cursor->step = 6u;
		return;
	case 6:
		allocate_object_outside_loop(&ignored, &object);
		object_set_handler(object, FUNCTION_ending_sonic_run_across);
		object->ending.started = 0u;
		allocate_object_outside_loop(&ignored, &object);
		object_set_handler(object, FUNCTION_ending_ray_run_across);
		object->ending.started = 0u;
		allocate_object_outside_loop(&ignored, &object);
		object_set_handler(object, FUNCTION_ending_mighty_run_across);
		object->ending.started = 0u;
		delete_current_object();
		return;
	}
}

/* Unused: does nothing (a stray return the original has after ending_eggman_fly_away). */
void ending_eggman_fly_away_spare_return(void)
{
}

/* Sonic crossing the screen first: body 0xA810 and legs 0xA820 (layers 1 and 0, ending_sonic_body_frames
   and ending_sonic_leg_frames kept in x and y), 5 pixels a frame; after 0x78 frames, counted in
   hit_list_next, it sets ending_finished. */
void ending_sonic_run_across(void)
{
	struct object *object = NULL;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started != 0u)
	{
		object_cursor->hit_list_next++;
		if ((int16_t)object_cursor->hit_list_next >= 0x78)
			game->ending_finished = 1u;
		animate_ending_runner_across();
		object_cursor->screen_x += 5u;
		current_object->screen_x += 5u;
		return;
	}
	current_object->sprite_layer = 1u;
	current_object->sprite_palette = 0x1220u;
	current_object->sprite_frame = 0xA810u;
	current_object->sprite_scale = 0x100u;
	init_ending_runner_across();
	allocate_object_2(&ignored, &ignored_2, &object);
	current_object->speed_y = address_of(object);
	current_object = object;
	current_object->sprite_frame = 0xA820u;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_palette = 0x1220u;
	current_object->sprite_layer = 0u;
	init_ending_runner_across();
	current_object->screen_y += 0x1Au;
	current_object->screen_x -= 4u;
	object_set_x(object_cursor, ending_sonic_body_frames_data);
	object_set_y(object_cursor, ending_sonic_leg_frames_data);
	object_cursor->hit_list_next = 0u;
}

/* Ray crossing the screen behind Sonic: body 0xA7E0 and legs 0xA7F0 (scale 0xF0, layers 3 and 2,
   ending_ray_body_frames and ending_ray_leg_frames kept in x and y), 4 pixels a frame. */
void ending_ray_run_across(void)
{
	struct object *object = NULL;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started != 0u)
	{
		animate_ending_runner_across();
		object_cursor->screen_x += 4u;
		current_object->screen_x += 4u;
		return;
	}
	current_object->sprite_layer = 3u;
	current_object->sprite_palette = 0x1210u;
	current_object->sprite_frame = 0xA7E0u;
	current_object->sprite_scale = 0xF0u;
	init_ending_runner_across();
	allocate_object_2(&ignored, &ignored_2, &object);
	current_object->speed_y = address_of(object);
	current_object = object;
	current_object->sprite_frame = 0xA7F0u;
	current_object->sprite_scale = 0xF0u;
	current_object->sprite_palette = 0x1210u;
	current_object->sprite_layer = 2u;
	init_ending_runner_across();
	current_object->screen_y += 0x1Au;
	current_object->screen_x -= 4u;
	object_set_x(object_cursor, ending_ray_body_frames_data);
	object_set_y(object_cursor, ending_ray_leg_frames_data);
}

/* Mighty crossing the screen last: body 0xA7B0 and legs 0xA7C0 (scale 0xE0, layers 4 and 3,
   ending_mighty_body_frames and ending_mighty_leg_frames kept in x and y), 3 pixels a frame. */
void ending_mighty_run_across(void)
{
	struct object *object = NULL;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ending.started != 0u)
	{
		animate_ending_runner_across();
		object_cursor->screen_x += 3u;
		current_object->screen_x += 3u;
		return;
	}
	current_object->sprite_layer = 4u;
	current_object->sprite_palette = 0x1200u;
	current_object->sprite_frame = 0xA7B0u;
	current_object->sprite_scale = 0xE0u;
	init_ending_runner_across();
	allocate_object_2(&ignored, &ignored_2, &object);
	current_object->speed_y = address_of(object);
	current_object = object;
	current_object->sprite_frame = 0xA7C0u;
	current_object->sprite_scale = 0xE0u;
	current_object->sprite_palette = 0x1200u;
	current_object->sprite_layer = 3u;
	init_ending_runner_across();
	current_object->screen_y += 0x1Au;
	current_object->screen_x -= 4u;
	object_set_x(object_cursor, ending_mighty_body_frames_data);
	object_set_y(object_cursor, ending_mighty_leg_frames_data);
}

/* Starts a runner across: the object's started set, timer and cycle_count 0; the current sprite (body or
   legs) at (0, 0x68), palette | 0x2000, sprite flags 0x140. */
void init_ending_runner_across(void)
{
	object_cursor->ending.started = 1u;
	object_cursor->timer = 0;
	object_cursor->ending.cycle_count = 0;
	current_object->screen_y = 0x68;
	current_object->screen_x = 0;
	current_object->sprite_palette |= 0x2000u;
	current_object->sprite_flags = 0u;
	current_object->sprite_flags |= 0x140u;
}

/* Draws a runner crossing the screen: the body frame from body_frames by timer >> 2 (timer 0-7) and the
   legs part from leg_frames by cycle_count (0-3); at screen x 0x300 both go back to 0. */
void animate_ending_runner_across(void)
{
	const uint16_t *second_frame_record = NULL;

	object_cursor->timer++;
	object_cursor->cycle_count++;
	object_cursor->timer &= 7u;
	object_cursor->cycle_count &= 3u;
	second_frame_record = rom_pointer(object_cursor->animate_ending.leg_frames + object_cursor->cycle_count * 2u);
	current_object->sprite_frame = object_animate_ending_body_frames(object_cursor)[(uint16_t)object_cursor->timer >> 2];
	queue_sprite_in_layer();
	current_object = pointer_if_any(object_cursor->animate_ending.legs);
	current_object->sprite_frame = second_frame_record[0];
	queue_sprite_in_layer();
	if (object_cursor->screen_x >= 0x300)
	{
		current_object->screen_x = 0;
		object_cursor->screen_x = 0;
	}
}
