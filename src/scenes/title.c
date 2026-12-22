/**
 *    Name:        scenes/title.c
 *    Description: the title screen: the SEGA logo, the emblem, the land, the craft, Sonic's loop, the clouds and the sky
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Every frame of the title: run_sega_logo; once sega_logo_step is 7 and title_scene_built is 0, builds
   the title: its variables, tile_bank_1_palette_list, title_sky_script and
   title_waving_background_script, NBG2/NBG3 scroll and pages, and the objects title_land_slide,
   title_emblem_animate, timed_spawner_run and title_sky_wave. */
void run_title_screen(video_text_place text_position, uint32_t *p_color, uint32_t *p_row_pairs_left, uint32_t *p_blocks_per_row, uint32_t *p_text)
{
	uint32_t dest = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, palette_list = 0, script = 0;
	struct object *object = NULL;

	run_sega_logo(text_position, p_color, p_row_pairs_left, p_blocks_per_row, p_text);
	if (game->sega_logo_step == 7u && game->title_scene_built == 0u)
	{
		video_display_off();
		game->display_off_frames = 3u;
		game->color_offset_red = 0u;
		game->color_offset_blue = 0u;
		game->color_offset_green = 0u;
		game->title_sonic_step = 0;
		game->title_step_timer = 0;
		game->title_timer = 0;
		game->title_done = 0u;
		game->title_ray_mighty_started = 0u;
		game->title_ray_mighty_frame = 0u;
		game->title_ray_mighty_delay = 3u;
		game->title_ray_mighty_wait = 0x28u;
		game->unused_title_word = 0x58u;
		clear_sprite_buckets();
		video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP);
		game->mixer_blend = 0u;
		video_mode_clear(VIDEO_MODE_TILE_BANK);
		video_mode_set(VIDEO_MODE_TILE_BANK);
		game->vblank_copies_pending = 0u;
		game->vblank_copy_count = 0u;
		palette_list = tile_bank_1_palette_list_ADDRESS;
		load_palette_list(palette_list, &ignored, &dest);
		script = title_sky_script_ADDRESS;
		run_vram_script(&ignored_3, &script, &dest);
		*p_text = title_waving_background_script_ADDRESS;
		run_vram_script(&ignored_3, p_text, &dest);
		game->nbg2_scroll_x = 0u;
		game->nbg2_scroll_y = 0xFFE8u;
		game->nbg3_scroll_x = 0u;
		game->nbg3_scroll_y = 0xFFE0u;
		set_halves32(&game->nbg2_pages, 0u);
		set_halves32(&game->nbg3_pages, 0x5050505u);
		free_objects = free_object_stack_ADDRESS;
		first_object = pointer_if_any(game->first_object_address);
		last_object = pointer_if_any(game->last_object_address);
		object = allocate_object_or_start_list(NULL);
		object_set_handler(object, FUNCTION_title_land_slide);
		object->title.started = 0u;
		allocate_object(&ignored_4, &object);
		object_set_handler(object, FUNCTION_title_emblem_animate);
		object->title.started = 0u;
		allocate_object(&ignored_4, &object);
		object_set_handler(object, FUNCTION_timed_spawner_run);
		object->timed_spawner.started = 0u;
		allocate_object(&ignored_4, &object);
		object_set_handler(object, FUNCTION_title_sky_wave);
		object->title.started = 0u;
		game->title_scene_built = 1u;
		video_backdrop_table(0u);
		video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP | VIDEO_OUTSIDE_PLANE_2 | VIDEO_OUTSIDE_PLANE_3 | VIDEO_OUTSIDE_BITMAP | VIDEO_WINDOWS_PLANE_0 | VIDEO_WINDOWS_PLANE_1 | VIDEO_WINDOWS_PLANE_2 | VIDEO_WINDOWS_PLANE_3 | VIDEO_WINDOWS_BITMAP);
		video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_BITMAP);
	}
}

/* The title's emblem in four 8 bpp quarters (0x52E0-0x52F8), Sonic rising (0x5300 + 8 * n,
   title_sonic_rise_heights) then looping (title_sonic_loop_frames), and from step 0x13 Ray and Mighty
   popping up (title_ray_frames, title_mighty_frames). At title_timer 0x258 it sets title_done, frees its
   7 pool 2 blocks and goes. */
void title_emblem_animate(void)
{
	uint16_t animation = 0, floor_z = 0, sonic_frame = 0, sonic_y = 0, speed_y = 0, x = 0, y = 0, z = 0;
	uint32_t ignored = 0, ignored_2 = 0, sonic_step = 0;
	struct object *emblem_bottom_left = NULL, *object = NULL;
	const uint8_t *loop_entry = NULL;

	if (current_object->title.started == 0u)
	{
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->speed_y = address_of(object);
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->z = address_of(object);
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->title.emblem_bottom_left = address_of(object);
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->animation = address_of(object);
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->x = address_of(object);
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->y = address_of(object);
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->floor_z = address_of(object);
		current_object->title.started = 1u;
	}
	current_object = pointer_if_any(object_cursor->speed_y);
	current_object->sprite_layer = 5u;
	current_object->screen_x = 0x5A;
	current_object->sprite_frame = 0x52E0u;
	current_object->screen_y = 0x72;
	draw_title_emblem_part();
	current_object = pointer_if_any(object_cursor->z);
	current_object->sprite_layer = 5u;
	current_object->screen_x = 0xE6;
	current_object->sprite_frame = 0x52E8u;
	current_object->screen_y = 0x72;
	draw_title_emblem_part();
	current_object = pointer_if_any(object_cursor->title.emblem_bottom_left);
	current_object->sprite_layer = 0u;
	current_object->screen_x = 0x63;
	current_object->screen_y = 0x98;
	current_object->sprite_frame = 0x52F0u;
	draw_title_emblem_part();
	current_object = pointer_if_any(object_cursor->animation);
	current_object->sprite_layer = 0u;
	current_object->screen_x = 0xDB;
	current_object->screen_y = 0x98;
	current_object->sprite_frame = 0x52F8u;
	current_object->sprite_flags = 0u;
	current_object->sprite_scale = 0x100u;
	draw_title_emblem_part();
	current_object = pointer_if_any(object_cursor->x);
	if (game->title_sonic_step < 0x14)
	{
		sonic_y = (uint16_t)(0x70u - title_sonic_rise_heights[(uint8_t)game->title_sonic_step]);
		sonic_frame = (uint8_t)game->title_sonic_step;
	}
	else
	{
		for (;;)
		{
			sonic_step = (uint8_t)game->title_sonic_step;
			loop_entry = rom_pointer(title_sonic_loop_frames_ADDRESS + (uint8_t)(sonic_step - 0x14u));
			if (loop_entry[0] != 0xFFu)
				break;
			game->title_sonic_step = 0x14;
		}
		sonic_y = 0x46u;
		sonic_frame = (uint8_t)(loop_entry[0] - 1u);
	}
	game->title_timer++;
	if (game->title_timer < 0x258)
	{
		current_object->screen_y = sonic_y;
		current_object->sprite_palette = 0x100u;
		current_object->sprite_frame = sonic_frame * 8u + 0x5300u;
		current_object->sprite_layer = 0u;
		current_object->screen_x = 0xA1;
		current_object->sprite_flags = 0u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_flags |= 0x100u;
		queue_sprite_in_layer();
		game->title_step_timer++;
		if (game->title_ray_mighty_started != 0u)
		{
			if (game->title_ray_mighty_wait == 0u)
			{
				game->title_ray_mighty_delay--;
				if (game->title_ray_mighty_delay == 0u)
				{
					game->title_ray_mighty_delay = 2u;
					game->title_ray_mighty_frame++;
					if (title_mighty_frames[game->title_ray_mighty_frame] == 0xFFFFu)
						game->title_ray_mighty_frame--;
				}
				current_object = pointer_if_any(object_cursor->y);
				current_object->sprite_frame = title_mighty_frames[game->title_ray_mighty_frame];
				current_object->sprite_palette = 0x840u;
				current_object->sprite_layer = 2u;
				current_object->screen_y = 0x81;
				current_object->screen_x = 0xDA;
				current_object->sprite_flags = 0u;
				current_object->sprite_flags &= ~0xFu;
				current_object->sprite_flags |= 4u;
				current_object->sprite_scale = 0x100u;
				current_object->sprite_flags |= 0x100u;
				queue_sprite_in_layer();
				current_object = pointer_if_any(object_cursor->floor_z);
				current_object->sprite_frame = title_ray_frames[game->title_ray_mighty_frame];
				current_object->sprite_palette = 0x830u;
				current_object->sprite_layer = 2u;
				current_object->screen_y = 0x81;
				current_object->screen_x = 0x66;
				current_object->sprite_flags = 0u;
				current_object->sprite_flags &= ~0xFu;
				current_object->sprite_flags |= 4u;
				current_object->sprite_scale = 0x100u;
				current_object->sprite_flags |= 0x100u;
				queue_sprite_in_layer();
			}
			else
				game->title_ray_mighty_wait--;
		}
		if (game->title_step_timer < 0)
			return;
		game->title_sonic_step++;
		if (game->title_sonic_step <= 4)
		{
			game->title_step_timer = -2;
			return;
		}
		if (game->title_sonic_step >= 0x13)
		{
			if (game->title_sonic_step >= 0x14)
			{
				game->title_step_timer = -3;
				return;
			}
			game->title_step_timer = -0x3C;
			game->title_ray_mighty_started = 1u;
			return;
		}
		game->title_step_timer = -4;
		return;
	}
	game->title_done = 1u;
	speed_y = (uint16_t)object_cursor->speed_y;
	free_object_2(speed_y);
	z = (uint16_t)object_cursor->z;
	free_object_2(z);
	emblem_bottom_left = pointer_if_any(object_cursor->title.emblem_bottom_left);
	free_object_2(link_of_object(emblem_bottom_left));
	animation = (uint16_t)object_cursor->animation;
	free_object_2(animation);
	x = (uint16_t)object_cursor->x;
	free_object_2(x);
	y = (uint16_t)object_cursor->y;
	free_object_2(y);
	floor_z = (uint16_t)object_cursor->floor_z;
	free_object_2(floor_z);
	delete_current_object();
}

/* Unused: a lone return inside title_emblem_animate that nothing reaches: the code before it always
   branches past it. */
void title_emblem_animate_spare_return(void)
{
}

/* Queues the current object as a part of the title's emblem: palette 0, sprite_flags 0x200 (8 bits per
   pixel), zoom 0x100 (queue_sprite_in_layer). */
void draw_title_emblem_part(void)
{
	current_object->sprite_palette = 0u;
	current_object->sprite_flags = 0u;
	current_object->sprite_flags |= 0x200u;
	current_object->sprite_scale = 0x100u;
	queue_sprite_in_layer();
}

/* The strip of land with green hills (sprite 0xB6D0, palette 0xD70, layer 7) at y 0x7A, sliding left
   from x 0x190 half a pixel a frame (speed_y holds x in 16.16) until title_done, then removed. */
void title_land_slide(void)
{
	if (current_object->title.started == 0u)
	{
		current_object->sprite_frame = 0xB6D0u;
		current_object->sprite_palette = 0xD70u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_flags = 0u;
		current_object->sprite_layer = 7u;
		current_object->screen_y = 0x7A;
		current_object->screen_x = 0xA0;
		current_object->speed_y = 0x1900000;
		current_object->title.started = 1u;
		current_object->step = 0u;
	}
	if (game->title_done == 0u)
	{
		current_object->speed_y -= 0x8000u;
		current_object->screen_x = (uint32_t)current_object->speed_y >> 16;
		queue_sprite_in_layer();
		return;
	}
	delete_current_object();
}

/* Spawns the title's timed objects: counts frames in timer and, for each timed_spawns entry whose frame
   has passed, allocates an object whose handler is the entry's offset from timed_spawner_run
   (flags_low_byte 0). Removed at the list's 0xFFFF end or once title_done. */
void timed_spawner_run(void)
{
	uint32_t ignored = 0, spawned_handler = 0;
	struct object *object = NULL;
	const struct timed_spawn *spawn_record = NULL;
	uint16_t spawn_frame = 0;

	if (current_object->timed_spawner.started == 0u)
	{
		current_object->timed_spawner.started = 1u;
		current_object->timed_spawner.list_index = 0u;
		current_object->timer = 0;
	}
	for (;;)
	{
		spawn_record = record_at(timed_spawns_data, current_object->timed_spawner.list_index * 4u);
		if ((uint16_t)spawn_record->time == 0xFFFFu || game->title_done != 0u)
		{
			delete_current_object();
			return;
		}
		spawn_frame = spawn_record->time;
		if (current_object->timer <= (int16_t)spawn_frame)
			break;
		current_object->timed_spawner.list_index++;
		spawned_handler = function_address(FUNCTION_timed_spawner_run) + spawn_record->handler_offset;
		allocate_object(&ignored, &object);
		object->handler = spawned_handler;
		object->flags_low_byte = 0u;
	}
	current_object->timer++;
}

/* A small craft (sprite 0xBB58, palette 0xEB0, layer 7) flying left from x 0x154 at y 0x70, one pixel a
   frame; every 0xB frames it leaves a title_smoke_puff_animate puff at its x + 4. Removed once
   title_done. */
void title_flying_craft_move(void)
{
	uint32_t ignored = 0;
	struct object *object = NULL;

	if (current_object->title.started == 0u)
	{
		current_object->title.started = 1u;
		current_object->sprite_frame = 0xBB58u;
		current_object->screen_x = 0x154;
		current_object->screen_y = 0x70;
		current_object->sprite_layer = 7u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_flags = 0u;
		current_object->sprite_palette = 0xEB0u;
		current_object->timer = 0;
	}
	if (game->title_done != 0u)
	{
		delete_current_object();
		return;
	}
	current_object->screen_x--;
	queue_sprite_in_layer();
	current_object->timer++;
	if (current_object->timer > 0xA)
	{
		current_object->timer = 0;
		allocate_object(&ignored, &object);
		object_set_handler(object, FUNCTION_title_smoke_puff_animate);
		object->screen_x = current_object->screen_x;
		object->screen_x += 4u;
		object->title.started = 0u;
	}
}

/* A puff of the craft's smoke (palette 0xEB0, layer 7, y 0x70): steps through title_smoke_puff_frames
   every 3 frames and is removed at its 0xFFFF end or once title_done. */
void title_smoke_puff_animate(void)
{
	const uint16_t *puff_frame = NULL;

	if (current_object->title.started == 0u)
	{
		current_object->title.started = 1u;
		current_object->sprite_frame = 0xBB60u;
		current_object->screen_y = 0x70;
		current_object->sprite_layer = 7u;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_flags = 0u;
		current_object->sprite_palette = 0xEB0u;
		current_object->timer = 0;
		current_object->title.frame_index = 0u;
	}
	if (game->title_done != 0u)
	{
		delete_current_object();
		return;
	}
	current_object->title.timer_low++;
	if (current_object->timer >= 3)
	{
		current_object->timer = 0;
		puff_frame = rom_pointer(current_object->title.frame_index);
		current_object->title.frame_index++;
		puff_frame = record_at(title_smoke_puff_frames_data, address_of(puff_frame) * 2u);
		current_object->sprite_frame = puff_frame[0];
		if (puff_frame[0] == 0xFFFFu)
		{
			delete_current_object();
			return;
		}
	}
	queue_sprite_in_layer();
}

/* Unused: sets up puff as a smoke puff like title_smoke_puff_animate's, but at y 0x7A: layer 7, zoom
   0x100, sprite_flags 0, palette 0xEB0. */
void init_title_puff_sprite(struct object *puff)
{
	puff->screen_y = 0x7A;
	puff->sprite_layer = 7u;
	puff->sprite_scale = 0x100u;
	puff->sprite_flags = 0u;
	puff->sprite_palette = 0xEB0u;
}

/* Twelve white clouds (sprites 0xB6D8, 0xB6E0, 0xB6F0 at several zooms, palette 0xD80, layer 8): itself
   and 11 pool 2 blocks kept in its fields, moved by drift_title_cloud every 4 frames and drawn every
   frame. Once title_done it frees the blocks and goes. */
void title_clouds_1_drift(void)
{
	uint16_t animation = 0, floor_block = 0, floor_z = 0, previous_floor_z = 0, speed_x = 0, speed_y = 0, speed_z = 0, x = 0, y = 0, z = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	struct object *cloud = NULL, *object = NULL;

	if (current_object->title_clouds.started == 0u)
	{
		current_object->title_clouds.started = 1u;
		current_object->screen_x = 0x31;
		current_object->screen_y = 0x25;
		current_object->sprite_scale = 0xE0u;
		current_object->sprite_frame = 0xB6D8u;
		current_object->sprite_flags = 0u;
		current_object->sprite_layer = 8u;
		current_object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->speed_z = address_of(object);
		object->screen_x = 0xB3;
		object->screen_y = 0x2A;
		object->sprite_scale = 0xE0u;
		object->sprite_frame = 0xB6F0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->z = address_of(object);
		object->screen_x = 0xB3;
		object->screen_y = 0x2A;
		object->sprite_scale = 0xE0u;
		object->sprite_frame = 0xB6F0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->title_clouds.cloud_4 = address_of(object);
		object->screen_x = 0x113;
		object->screen_y = 0x20;
		object->sprite_scale = 0xE0u;
		object->sprite_frame = 0xB6F0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->animation = address_of(object);
		object->screen_x = 0x3A;
		object->screen_y = 0x5A;
		object->sprite_scale = 0xB0u;
		object->sprite_frame = 0xB6F0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->x = address_of(object);
		object->screen_x = 0x61;
		object->screen_y = 0x46;
		object->sprite_scale = 0x60u;
		object->sprite_frame = 0xB6E0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->y = address_of(object);
		object->screen_x = 0xD0;
		object->screen_y = 0x4D;
		object->sprite_scale = 0x80u;
		object->sprite_frame = 0xB6E0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->floor_z = address_of(object);
		object->screen_x = 0x8E;
		object->screen_y = 0x63;
		object->sprite_scale = 0x40u;
		object->sprite_frame = 0xB6E0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->previous_floor_z = address_of(object);
		object->screen_x = 0x40;
		object->screen_y = 0x7F;
		object->sprite_scale = 0x60u;
		object->sprite_frame = 0xB6E0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->floor_block = address_of(object);
		object->screen_x = 0x7D;
		object->screen_y = 0x7A;
		object->sprite_scale = 0x40u;
		object->sprite_frame = 0xB6D8u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->speed_x = address_of(object);
		object->screen_x = 0x115;
		object->screen_y = 0x74;
		object->sprite_scale = 0x40u;
		object->sprite_frame = 0xB6D8u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->speed_y = address_of(object);
		object->screen_x = 0x10D;
		object->screen_y = 0x3E;
		object->sprite_scale = 0x90u;
		object->sprite_frame = 0xB6F0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		current_object->timer = 0;
	}
	if (game->title_done == 0u)
	{
		object_cursor->timer++;
		if (object_cursor->timer > 3)
		{
			object_cursor->timer = 0;
			current_object = object_cursor;
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->speed_y);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->speed_x);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->speed_z);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->z);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->title_clouds.cloud_4);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->animation);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->x);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->y);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->floor_z);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->previous_floor_z);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->floor_block);
			drift_title_cloud();
		}
		current_object = object_cursor;
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->speed_y);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->speed_x);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->speed_z);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->z);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->title_clouds.cloud_4);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->animation);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->x);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->y);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->floor_z);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->previous_floor_z);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->floor_block);
		queue_sprite_in_layer();
		return;
	}
	speed_y = (uint16_t)object_cursor->speed_y;
	free_object_2(speed_y);
	speed_x = (uint16_t)object_cursor->speed_x;
	free_object_2(speed_x);
	speed_z = (uint16_t)object_cursor->speed_z;
	free_object_2(speed_z);
	z = (uint16_t)object_cursor->z;
	free_object_2(z);
	cloud = pointer_if_any(object_cursor->title_clouds.cloud_4);
	free_object_2(link_of_object(cloud));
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
	floor_block = (uint16_t)object_cursor->floor_block;
	free_object_2(floor_block);
	delete_current_object();
}

/* Seven more clouds (sprites 0xB6D8-0xB700, palette 0xD80, layer 8): itself and 6 pool 2 blocks kept in
   its fields, moved by drift_title_cloud_2 every 4 frames and drawn every frame. Once title_done it
   frees the blocks and goes. */
void title_clouds_2_drift(void)
{
	uint16_t animation = 0, speed_z = 0, x = 0, y = 0, z = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	struct object *cloud = NULL, *object = NULL;

	if (current_object->title_clouds.started == 0u)
	{
		current_object->title_clouds.started = 1u;
		current_object->screen_x = 0x6B;
		current_object->screen_y = 0x41;
		current_object->sprite_scale = 0x60u;
		current_object->sprite_frame = 0xB6E0u;
		current_object->sprite_flags = 0u;
		current_object->sprite_layer = 8u;
		current_object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->speed_z = address_of(object);
		object->screen_x = 0xB6;
		object->screen_y = 0x40;
		object->sprite_scale = 0x60u;
		object->sprite_frame = 0xB6E0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->z = address_of(object);
		object->screen_x = 0xFC;
		object->screen_y = 0x36;
		object->sprite_scale = 0xD0u;
		object->sprite_frame = 0xB700u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->title_clouds.cloud_4 = address_of(object);
		object->screen_x = 0x5B;
		object->screen_y = 0x56;
		object->sprite_scale = 0x60u;
		object->sprite_frame = 0xB6F8u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->animation = address_of(object);
		object->screen_x = 0xE6;
		object->screen_y = 0x51;
		object->sprite_scale = 0x40u;
		object->sprite_frame = 0xB6E0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->x = address_of(object);
		object->screen_x = 0x69;
		object->screen_y = 0x71;
		object->sprite_scale = 0x40u;
		object->sprite_frame = 0xB6E0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->y = address_of(object);
		object->screen_x = 0xC1;
		object->screen_y = 0x71;
		object->sprite_scale = 0x40u;
		object->sprite_frame = 0xB6D8u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		current_object->timer = 0;
	}
	if (game->title_done == 0u)
	{
		object_cursor->timer++;
		if (object_cursor->timer > 3)
		{
			object_cursor->timer = 0;
			current_object = object_cursor;
			drift_title_cloud_2();
			current_object = pointer_if_any(object_cursor->speed_z);
			drift_title_cloud_2();
			current_object = pointer_if_any(object_cursor->z);
			drift_title_cloud_2();
			current_object = pointer_if_any(object_cursor->title_clouds.cloud_4);
			drift_title_cloud_2();
			current_object = pointer_if_any(object_cursor->animation);
			drift_title_cloud_2();
			current_object = pointer_if_any(object_cursor->x);
			drift_title_cloud_2();
			current_object = pointer_if_any(object_cursor->y);
			drift_title_cloud_2();
		}
		current_object = object_cursor;
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->speed_z);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->z);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->title_clouds.cloud_4);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->animation);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->x);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->y);
		queue_sprite_in_layer();
		return;
	}
	speed_z = (uint16_t)object_cursor->speed_z;
	free_object_2(speed_z);
	z = (uint16_t)object_cursor->z;
	free_object_2(z);
	cloud = pointer_if_any(object_cursor->title_clouds.cloud_4);
	free_object_2(link_of_object(cloud));
	animation = (uint16_t)object_cursor->animation;
	free_object_2(animation);
	x = (uint16_t)object_cursor->x;
	free_object_2(x);
	y = (uint16_t)object_cursor->y;
	free_object_2(y);
	delete_current_object();
}

/* Seven clouds coming in from the right (x 0x146-0x1E7, palette 0xD80, layer 8): itself and 6 pool 2
   blocks, moved by drift_title_cloud every 4 frames and drawn every frame. Once title_done it frees the
   blocks and goes. */
void title_clouds_3_drift(void)
{
	uint16_t animation = 0, speed_z = 0, x = 0, y = 0, z = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	struct object *cloud = NULL, *object = NULL;

	if (current_object->title_clouds.started == 0u)
	{
		current_object->title_clouds.started = 1u;
		current_object->screen_x = 0x156;
		current_object->screen_y = 0x5F;
		current_object->sprite_scale = 0x40u;
		current_object->sprite_frame = 0xB6E0u;
		current_object->sprite_flags = 0u;
		current_object->sprite_layer = 8u;
		current_object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->speed_z = address_of(object);
		object->screen_x = 0x1A1;
		object->screen_y = 0x5E;
		object->sprite_scale = 0x40u;
		object->sprite_frame = 0xB6E0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->z = address_of(object);
		object->screen_x = 0x1E7;
		object->screen_y = 0x54;
		object->sprite_scale = 0xA0u;
		object->sprite_frame = 0xB6F8u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->title_clouds.cloud_4 = address_of(object);
		object->screen_x = 0x146;
		object->screen_y = 0x74;
		object->sprite_scale = 0x60u;
		object->sprite_frame = 0xB6D8u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->animation = address_of(object);
		object->screen_x = 0x1D1;
		object->screen_y = 0x6F;
		object->sprite_scale = 0x40u;
		object->sprite_frame = 0xB6E0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->x = address_of(object);
		object->screen_x = 0x154;
		object->screen_y = 0x8F;
		object->sprite_scale = 0x40u;
		object->sprite_frame = 0xB6E0u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		allocate_object_2(&ignored, &ignored_2, &object);
		current_object->y = address_of(object);
		object->screen_x = 0x1AC;
		object->screen_y = 0x8F;
		object->sprite_scale = 0x40u;
		object->sprite_frame = 0xB6D8u;
		object->sprite_flags = 0u;
		object->sprite_layer = 8u;
		object->sprite_palette = 0xD80u;
		current_object->timer = 0;
	}
	if (game->title_done == 0u)
	{
		object_cursor->timer++;
		if (object_cursor->timer > 3)
		{
			object_cursor->timer = 0;
			current_object = object_cursor;
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->speed_z);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->z);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->title_clouds.cloud_4);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->animation);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->x);
			drift_title_cloud();
			current_object = pointer_if_any(object_cursor->y);
			drift_title_cloud();
		}
		current_object = object_cursor;
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->speed_z);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->z);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->title_clouds.cloud_4);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->animation);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->x);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->y);
		queue_sprite_in_layer();
		return;
	}
	speed_z = (uint16_t)object_cursor->speed_z;
	free_object_2(speed_z);
	z = (uint16_t)object_cursor->z;
	free_object_2(z);
	cloud = pointer_if_any(object_cursor->title_clouds.cloud_4);
	free_object_2(link_of_object(cloud));
	animation = (uint16_t)object_cursor->animation;
	free_object_2(animation);
	x = (uint16_t)object_cursor->x;
	free_object_2(x);
	y = (uint16_t)object_cursor->y;
	free_object_2(y);
	delete_current_object();
}

/* Unused: sets up cloud as a title cloud: zoom 0x80, layer 8, sprite_flags 0, palette 0xD80 (the clouds'
   own set-up is the same with other zooms). */
void init_title_cloud_block(struct object *cloud)
{
	cloud->sprite_scale = 0x80u;
	cloud->sprite_layer = 8u;
	cloud->sprite_flags = 0u;
	cloud->sprite_palette = 0xD80u;
}

/* Moves the current cloud up 1 and left 3 and grows it by 2 (sprite_scale), up to 0x140. */
void drift_title_cloud(void)
{
	current_object->screen_y--;
	current_object->screen_x -= 3u;
	current_object->sprite_scale += 2u;
	if ((int16_t)current_object->sprite_scale > 0x140)
		current_object->sprite_scale = 0x140u;
}

/* drift_title_cloud, but a sprite_scale past 0x120 jumps to 0x140. */
void drift_title_cloud_2(void)
{
	current_object->screen_y--;
	current_object->screen_x -= 3u;
	current_object->sprite_scale += 2u;
	if ((int16_t)current_object->sprite_scale > 0x120)
		current_object->sprite_scale = 0x140u;
}

/* The waving sky: first clears the row scroll table and its sums in video RAM and turns NBG2's row
   scroll on (video_rowscroll_control 0x401); then each frame its 0x80 rows add a sine_table value to
   their offsets and scroll by them, NBG3 moves 1/4 pixel and the colours cycle
   (title_sky_cycle_palettes). Removed once title_done. */
void title_sky_wave(void)
{
	uint16_t halfwords = 0;
	uint32_t cycle = 0, ignored = 0, ignored_4 = 0, palette_count = 0, source = 0, wave_rows_left = 0;
	video_colour_place dest = {0};
	video_line_place row_offset = {0}, row_scroll = {0};
	const uint16_t *sine_cursor = NULL;

	if (current_object->title.started == 0u)
	{
		fill_value = 0u;
		video_pages_fill(0x2u, 0x2u, fill_value);
		video_pages_fill(0x8u, 0x2u, fill_value);
		video_line_effects(0x401u);
		current_object->title.started = 1u;
		current_object->speed_y = 0;
	}
	if (game->title_done != 0u)
	{
		delete_current_object();
		return;
	}
	sine_cursor = sine_table_data;
	row_scroll = video_line_at(0x2u, 0x80u);
	row_offset = video_line_at(0x8u, 0x80u);
	wave_rows_left = 0x80u;
	do
	{
		video_line_long_put(row_offset, video_line_long_at(row_offset) + ((uint32_t)sine_cursor[0] << 3));
		video_line_long_put(row_offset, video_line_long_at(row_offset) & 0x1FFFFFFu);
		video_line_value(row_scroll, video_line_long_at(row_offset) >> 16);
		video_line_next(&row_scroll);
		sine_cursor = rom_pointer(PAGE_ADD(address_of(sine_cursor + 1), 2u));
		wave_rows_left--;
		video_line_next_long(&row_offset);
	} while (wave_rows_left != 0u);
	current_object->speed_y += 0x4000u;
	current_object->speed_y &= 0x3FFFFFFu;
	game->nbg3_scroll_x = (uint32_t)current_object->speed_y >> 16;
	dest = video_colour_of(0x47Bu, 0u);
	palette_count = 5u;
	source = title_sky_cycle_palettes_ADDRESS;
	halfwords = 0x10u;
	cycle = palette_cycle_0_ADDRESS;
	game->palette_cycle_0 = 3u;
	game->palette_cycle_0_frames = 0x10u;
	cycle_palette(pointer_if_any(cycle), halfwords, &ignored, &ignored_4, &palette_count, &source, &dest);
}

/* The SEGA logo, by sega_logo_step: 0 set-up (8 bpp bitmap filled with 0x8E, colour offsets 0x20), 1
   fade in (+ 1 every 2 frames to 0x3F), 2 zoom in (sega_logo_scale + 0x18 a frame), 3 animation
   (sega_logo_frame to 0x1E), 4 0x69 frames, 5 fade out, 6 0x3C frames, 7 done. The sprite is a pool 2
   block taken and freed every frame. */
void run_sega_logo(video_text_place logo_block, uint32_t *p_color, uint32_t *p_row_pairs_left, uint32_t *p_blocks_per_row, uint32_t *p_lower_row_cursor)
{
	struct object *object = NULL;
	uint8_t is_8bpp = 0;
	uint16_t object_2 = 0, scroll_x = 0, scroll_y = 0;
	uint32_t end_mark = 0, ignored = 0, ignored_2 = 0, ignored_5 = 0, ignored_6 = 0;

	if (game->sega_logo_step != 7u)
	{
		if (game->sega_logo_step == 0u)
		{
			video_display_off();
			game->display_off_frames = 5u;
			init_sprites(&end_mark, p_lower_row_cursor);
			logo_block = video_text_place_of(address_of(clear_sprite_buckets()));
			clear_bitmap_layer((uint8_t)end_mark, &ignored, p_color, &ignored_2, p_row_pairs_left, p_blocks_per_row, p_lower_row_cursor);
			game->title_scene_built = 1u;
			game->title_done = 0u;
			scroll_x = 0u;
			scroll_y = 0u;
			is_8bpp = 1u;
			set_bitmap_scroll(scroll_x, scroll_y, is_8bpp);
			game->mixer_text_blend &= 0xBFFFu;
			game->mixer_bitmap_blend |= 0x4000u;
			set_halves32(&game->mixer_sprite_control, program_halves32(&game->mixer_sprite_control) | (0x8000u));
			game->color_offset_red = 0x20u;
			game->color_offset_blue = 0x20u;
			game->color_offset_green = 0x20u;
			video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
			video_backdrop_table_clear(0x200u);
			game->sega_logo_frame = 0;
			game->sega_logo_timer = 0;
			game->sega_logo_scale = 0;
			video_plane_mixing(VIDEO_PLANE_BITMAP, 0x21u);
			video_mode_set(VIDEO_MODE_BITMAP_8BPP);
			fill_value = (fill_value & ~0xFFFFu) | 0x8E8Eu;
			video_pages_fill(0x0u, 0x70u, fill_value);
			game->sega_logo_step++;
		}
		allocate_object_2(&ignored_5, &ignored_6, &object);
		current_object = object;
		game_set_screen_sprite_block(current_object);
		switch (game->sega_logo_step)
		{
		case 0:
			game->sega_logo_timer = 0;
			game->sega_logo_step++;
			set_sega_logo_sprite();
			current_object->sprite_scale = game->sega_logo_scale;
			current_object->sprite_frame = 0x53D0u;
			queue_sprite_in_layer();
			game->sega_logo_scale += 0x18u;
			if (game->sega_logo_scale >= 0xFF)
			{
				game->sega_logo_step++;
				game->sega_logo_frame++;
			}
			break;
		case 1:
		case 7:
			game->sega_logo_timer++;
			if (game->sega_logo_timer >= 2)
			{
				game->sega_logo_timer_word = 0u;
				game->color_offset_red++;
				game->color_offset_blue++;
				game->color_offset_green++;
				if ((int16_t)game->color_offset_red >= 0x3F)
				{
					game->sega_logo_timer = 0;
					game->sega_logo_step++;
					set_sega_logo_sprite();
					current_object->sprite_scale = game->sega_logo_scale;
					current_object->sprite_frame = 0x53D0u;
					queue_sprite_in_layer();
					game->sega_logo_scale += 0x18u;
					if (game->sega_logo_scale >= 0xFF)
					{
						game->sega_logo_step++;
						game->sega_logo_frame++;
					}
				}
			}
			break;
		case 2:
			set_sega_logo_sprite();
			current_object->sprite_scale = game->sega_logo_scale;
			current_object->sprite_frame = 0x53D0u;
			queue_sprite_in_layer();
			game->sega_logo_scale += 0x18u;
			if (game->sega_logo_scale >= 0xFF)
			{
				game->sega_logo_step++;
				game->sega_logo_frame++;
			}
			break;
		case 3:
			set_sega_logo_sprite();
			queue_sprite_in_layer();
			game->sega_logo_timer++;
			if ((game->sega_logo_timer & 2u) != 0u)
			{
				game->sega_logo_timer = 0;
				game->sega_logo_frame++;
				if (game->sega_logo_frame > 0x1E)
				{
					game->sega_logo_step++;
					game->sega_logo_frame--;
					game->sega_logo_timer = 0;
					game->sega_logo_scale = 0;
					game->color_offset_red = 0x3Fu;
					game->color_offset_blue = 0x3Fu;
					game->color_offset_green = 0x3Fu;
				}
			}
			break;
		case 4:
			set_sega_logo_sprite();
			queue_sprite_in_layer();
			game->sega_logo_timer++;
			if (game->sega_logo_timer >= 0x69)
				game->sega_logo_step++;
			break;
		case 5:
			set_sega_logo_sprite();
			queue_sprite_in_layer();
			game->color_offset_red--;
			game->color_offset_blue--;
			game->color_offset_green--;
			if ((int16_t)game->color_offset_red < 0x21)
			{
				game->sega_logo_step++;
				game->sega_logo_timer = 0;
			}
			break;
		case 6:
			game->sega_logo_timer++;
			if (game->sega_logo_timer >= 0x3C)
			{
				game->sega_logo_step++;
				video_mode_set(VIDEO_MODE_BITMAP_8BPP);
				fill_value = fill_value & ~0xFFFFu;
				video_pages_fill(0x0u, 0x70u, fill_value);
				set_halves32(&game->mixer_sprite_control, program_halves32(&game->mixer_sprite_control) & (~0x8000u));
				game->mixer_bitmap_blend &= 0xBFFFu;
				game->title_scene_built = 0u;
			}
			break;
		}
		object_2 = game->screen_sprite_block;
		free_object_2(object_2);
	}
}

/* The SEGA logo's sprite on the current object: at 0xA0,0x70, palette 0x420, layer 0, zoom 0x100,
   sprite_flags 0, frame 0x53D0 + 8 * sega_logo_frame. */
void set_sega_logo_sprite(void)
{
	current_object->screen_x = 0xA0;
	current_object->screen_y = 0x70;
	current_object->sprite_palette = 0x420u;
	current_object->sprite_layer = 0u;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = ((uint32_t)(uint8_t)game->sega_logo_frame << 3) + 0x53D0u;
}
