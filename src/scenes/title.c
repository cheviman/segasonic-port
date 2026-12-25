/**
 *    Name:        scenes/title.c
 *    Description: the title screen: the SEGA logo, the emblem, the land, the craft, Sonic's loop, the clouds and the sky
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* sega_logo_step: what the SEGA logo is doing; the title is built once it is done. */
enum logo_phase
{
	SEGA_LOGO_SET_UP,
	SEGA_LOGO_FADE_IN,
	SEGA_LOGO_ZOOM,
	SEGA_LOGO_ANIMATE,
	SEGA_LOGO_HOLD,
	SEGA_LOGO_FADE_OUT,
	SEGA_LOGO_WAIT,
	SEGA_LOGO_DONE
};

/* the pieces title_emblem_animate keeps */
enum emblem_piece
{
	EMBLEM_TOP_LEFT,
	EMBLEM_TOP_RIGHT,
	EMBLEM_BOTTOM_LEFT,
	EMBLEM_BOTTOM_RIGHT,
	EMBLEM_SONIC,
	EMBLEM_MIGHTY,
	EMBLEM_RAY,
	EMBLEM_PIECES
};

/* Makes the title: its variables, tile_bank_1_palette_list, title_sky_script and
   title_waving_background_script, front and far layers' scroll and pages, and the objects title_land_slide,
   title_emblem_animate, timed_spawner_run and title_sky_wave. */
static void build_title_scene(void)
{
	const uint8_t *script = NULL;
	struct object *object = NULL;

	video_display_off();
	game->display_off_frames = 3;
	game->color_offset_red = 0;
	game->color_offset_blue = 0;
	game->color_offset_green = 0;
	game->title_sonic_step = 0;
	game->title_step_timer = 0;
	game->title_timer = 0;
	game->title_done = 0;
	game->title_ray_mighty_started = 0;
	game->title_ray_mighty_frame = 0;
	game->title_ray_mighty_delay = 3;
	game->title_ray_mighty_wait = 40;
	game->unused_title_word = 88;
	clear_sprite_buckets();
	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP);
	game->mixer_blend = 0;
	video_mode_clear(VIDEO_MODE_TILE_BANK);
	video_mode_set(VIDEO_MODE_TILE_BANK);
	game->vblank_copies_pending = 0;
	game->vblank_copy_count = 0;
	load_palette_list(tile_bank_1_palette_list_data);
	script = title_sky_script_data;
	run_layer_script(script);
	script = title_waving_background_script_data;
	run_layer_script(script);
	game->front_layer_scroll_x = 0;
	game->front_layer_scroll_y = -24;
	game->far_layer_scroll_x = 0;
	game->far_layer_scroll_y = -32;
	game->front_layer_pages[0] = 0;
	game->front_layer_pages[1] = 0;
	game->far_layer_pages[0] = 0x505;
	game->far_layer_pages[1] = 0x505;
	first_object = game->first_object;
	last_object = game->last_object;
	object = allocate_object_or_start_list();
	object->handler = title_land_slide;
	object->flags_low_byte = 0;
	object = object_or_held(allocate_object(), object);
	object->handler = title_emblem_animate;
	object->flags_low_byte = 0;
	object = object_or_held(allocate_object(), object);
	object->handler = timed_spawner_run;
	object->flags_low_byte = 0;
	object = object_or_held(allocate_object(), object);
	object->handler = title_sky_wave;
	object->flags_low_byte = 0;
	game->title_scene_built = 1;
	video_backdrop_table(0);
	video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP | VIDEO_OUTSIDE_PLANE_2 | VIDEO_OUTSIDE_PLANE_3 | VIDEO_OUTSIDE_BITMAP | VIDEO_WINDOWS_PLANE_0 | VIDEO_WINDOWS_PLANE_1 | VIDEO_WINDOWS_PLANE_2 | VIDEO_WINDOWS_PLANE_3 | VIDEO_WINDOWS_BITMAP);
	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_BITMAP);
}

/* Every frame of the title: the SEGA logo, and once it is done the title is built. */
void run_title_screen(void)
{
	run_sega_logo();
	if (game->sega_logo_step == SEGA_LOGO_DONE && game->title_scene_built == 0)
		build_title_scene();
}

/* Queues one 8-bit quarter of the emblem. */
static void queue_emblem_quarter(struct object *quarter, uint16_t layer, int16_t x, int16_t y, uint16_t frame)
{
	current_object = quarter;
	current_object->sprite_layer = layer;
	current_object->screen_x = x;
	current_object->screen_y = y;
	current_object->sprite_frame = frame;
	current_object->sprite_palette = 0;
	current_object->sprite_flags = SPRITE_8_BITS;
	current_object->sprite_scale = 0x100;
	queue_sprite_in_layer();
}

/* Queues Ray or Mighty popping up. */
static void queue_popping_up(struct object *character, uint16_t frame, uint16_t palette, int16_t x)
{
	current_object = character;
	current_object->sprite_frame = frame;
	current_object->sprite_palette = palette;
	current_object->sprite_layer = 2;
	current_object->screen_y = 129;
	current_object->screen_x = x;
	current_object->sprite_flags = SPRITE_ANCHOR_FEET | 0x100u;
	current_object->sprite_scale = 0x100;
	queue_sprite_in_layer();
}

/* Sonic in the middle of the emblem. */
static void queue_emblem_sonic(uint16_t frame, int16_t y)
{
	current_object->screen_y = y;
	current_object->sprite_palette = 0x100;
	current_object->sprite_frame = frame * 8 + 0x5300;
	current_object->sprite_layer = 0;
	current_object->screen_x = 161;
	current_object->sprite_flags = 0x100;
	current_object->sprite_scale = 0x100;
	queue_sprite_in_layer();
}

/* Ray and Mighty, once title_ray_mighty_started and title_ray_mighty_wait frames later. */
static void run_ray_and_mighty(void)
{
	if (game->title_ray_mighty_started == 0)
		return;
	if (game->title_ray_mighty_wait != 0)
	{
		game->title_ray_mighty_wait--;
		return;
	}
	game->title_ray_mighty_delay--;
	if (game->title_ray_mighty_delay == 0)
	{
		game->title_ray_mighty_delay = 2;
		game->title_ray_mighty_frame++;
		if (title_mighty_frames[game->title_ray_mighty_frame] == 0xFFFF)
			game->title_ray_mighty_frame--;
	}
	queue_popping_up(object_cursor->title_pieces.pieces[EMBLEM_MIGHTY], title_mighty_frames[game->title_ray_mighty_frame], 0x840, 218);
	queue_popping_up(object_cursor->title_pieces.pieces[EMBLEM_RAY], title_ray_frames[game->title_ray_mighty_frame], 0x830, 102);
}

/* Moves Sonic on a step when title_step_timer has counted up to 0, and sets how long the next one lasts. */
static void step_emblem_sonic(void)
{
	if (game->title_step_timer < 0)
		return;
	game->title_sonic_step++;
	if (game->title_sonic_step <= 4)
		game->title_step_timer = -2;
	else if (game->title_sonic_step >= 20)
		game->title_step_timer = -3;
	else if (game->title_sonic_step >= 19)
	{
		game->title_step_timer = -60;
		game->title_ray_mighty_started = 1;
	}
	else
		game->title_step_timer = -4;
}

/* The title's emblem in four 8 bpp quarters (0x52E0-0x52F8), Sonic rising (0x5300 + 8 * n,
   title_sonic_rise_heights) then looping (title_sonic_loop_frames), and from step 19 Ray and Mighty
   popping up (title_ray_frames, title_mighty_frames). At title_timer 600 it sets title_done, frees its
   pieces and goes. */
void title_emblem_animate(void)
{
	uint16_t sonic_frame = 0;
	int16_t sonic_y = 0;
	const uint8_t *loop_frames = NULL;
	struct object *piece = NULL;
	int i;

	if (current_object->flags_low_byte == 0)
	{
		for (i = 0; i < EMBLEM_PIECES; i++)
		{
			piece = object_or_held(allocate_piece(), piece);
			current_object->title_pieces.pieces[i] = piece;
		}
		current_object->flags_low_byte = 1;
	}
	queue_emblem_quarter(object_cursor->title_pieces.pieces[EMBLEM_TOP_LEFT], 5, 90, 114, 0x52E0);
	queue_emblem_quarter(object_cursor->title_pieces.pieces[EMBLEM_TOP_RIGHT], 5, 230, 114, 0x52E8);
	queue_emblem_quarter(object_cursor->title_pieces.pieces[EMBLEM_BOTTOM_LEFT], 0, 99, 152, 0x52F0);
	queue_emblem_quarter(object_cursor->title_pieces.pieces[EMBLEM_BOTTOM_RIGHT], 0, 219, 152, 0x52F8);
	current_object = object_cursor->title_pieces.pieces[EMBLEM_SONIC];
	if (game->title_sonic_step < 20)
	{
		sonic_y = 112 - title_sonic_rise_heights[game->title_sonic_step];
		sonic_frame = game->title_sonic_step;
	}
	else
	{
		loop_frames = title_sonic_loop_frames_data;
		while (loop_frames[game->title_sonic_step - 20] == 0xFF)
			game->title_sonic_step = 20;
		sonic_y = 70;
		sonic_frame = (uint8_t)(loop_frames[game->title_sonic_step - 20] - 1);
	}
	game->title_timer++;
	if (game->title_timer < 600)
	{
		queue_emblem_sonic(sonic_frame, sonic_y);
		game->title_step_timer++;
		run_ray_and_mighty();
		step_emblem_sonic();
		return;
	}
	game->title_done = 1;
	for (i = 0; i < EMBLEM_PIECES; i++)
		free_piece(object_cursor->title_pieces.pieces[i]);
	delete_current_object();
}

/* The strip of land with green hills (sprite 0xB6D0, palette 0xD70, layer 7) at y 122, sliding left
   from x 400 half a pixel a frame (speed_y holds x in 16.16) until title_done, then removed. */
void title_land_slide(void)
{
	if (current_object->flags_low_byte == 0)
	{
		current_object->sprite_frame = 0xB6D0;
		current_object->sprite_palette = 0xD70;
		current_object->sprite_scale = 0x100;
		current_object->sprite_flags = 0;
		current_object->sprite_layer = 7;
		current_object->screen_y = 122;
		current_object->screen_x = 160;
		current_object->speed_y = 400 << 16;
		current_object->flags_low_byte = 1;
		current_object->step = 0;
	}
	if (game->title_done != 0)
	{
		delete_current_object();
		return;
	}
	current_object->speed_y -= 0x8000;
	current_object->screen_x = current_object->speed_y >> 16;
	queue_sprite_in_layer();
}

/* Spawns the title's timed objects: counts frames in timer and, for each timed_spawns entry whose frame
   has passed, starts an object with the entry's handler. Removed at the list's
   end (time -1) or once title_done. */
void timed_spawner_run(void)
{
	handler_function handler = NULL;
	struct object *object = NULL;
	const struct timed_spawn *spawns = timed_spawns_data;
	const struct timed_spawn *spawn = NULL;

	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		current_object->timed_spawner.list_index = 0;
		current_object->timer = 0;
	}
	for (;;)
	{
		spawn = &spawns[current_object->timed_spawner.list_index];
		if (spawn->time == -1 || game->title_done != 0)
		{
			delete_current_object();
			return;
		}
		if (current_object->timer <= spawn->time)
			break;
		handler = timed_spawns_handlers[current_object->timed_spawner.list_index];
		current_object->timed_spawner.list_index++;
		object = object_or_held(allocate_object(), object);
		object->handler = handler;
		object->flags_low_byte = 0;
	}
	current_object->timer++;
}

/* A small craft (sprite 0xBB58, palette 0xEB0, layer 7) flying left from x 340 at y 112, one pixel a
   frame; every 11 frames it leaves a title_smoke_puff_animate puff 4 pixels behind it. Removed once
   title_done. */
void title_flying_craft_move(void)
{
	struct object *puff = NULL;

	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		current_object->sprite_frame = 0xBB58;
		current_object->screen_x = 340;
		current_object->screen_y = 112;
		current_object->sprite_layer = 7;
		current_object->sprite_scale = 0x100;
		current_object->sprite_flags = 0;
		current_object->sprite_palette = 0xEB0;
		current_object->timer = 0;
	}
	if (game->title_done != 0)
	{
		delete_current_object();
		return;
	}
	current_object->screen_x--;
	queue_sprite_in_layer();
	current_object->timer++;
	if (current_object->timer > 10)
	{
		current_object->timer = 0;
		puff = allocate_object();
		puff->handler = title_smoke_puff_animate;
		puff->screen_x = current_object->screen_x + 4;
		puff->flags_low_byte = 0;
	}
}

/* A puff of the craft's smoke (palette 0xEB0, layer 7, y 112): steps through title_smoke_puff_frames
   every 3 frames and is removed at its end (0xFFFF) or once title_done. */
void title_smoke_puff_animate(void)
{
	const uint16_t *puff_frames = title_smoke_puff_frames_data;
	uint16_t frame = 0;

	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		current_object->sprite_frame = 0xBB60;
		current_object->screen_y = 112;
		current_object->sprite_layer = 7;
		current_object->sprite_scale = 0x100;
		current_object->sprite_flags = 0;
		current_object->sprite_palette = 0xEB0;
		current_object->timer = 0;
		current_object->title.frame_index = 0;
	}
	if (game->title_done != 0)
	{
		delete_current_object();
		return;
	}
	current_object->timer++;
	if (current_object->timer >= 3)
	{
		current_object->timer = 0;
		frame = puff_frames[current_object->title.frame_index];
		current_object->title.frame_index++;
		current_object->sprite_frame = frame;
		if (frame == 0xFFFF)
		{
			delete_current_object();
			return;
		}
	}
	queue_sprite_in_layer();
}

/* Unused: sets up puff as a smoke puff like title_smoke_puff_animate's, but at y 122: layer 7, zoom
   0x100, sprite_flags 0, palette 0xEB0. */
void init_title_puff_sprite(struct object *puff)
{
	puff->screen_y = 122;
	puff->sprite_layer = 7;
	puff->sprite_scale = 0x100;
	puff->sprite_flags = 0;
	puff->sprite_palette = 0xEB0;
}

/* one cloud of a group: where it starts, its zoom and its picture */
struct title_cloud
{
	int16_t x, y;
	int16_t zoom;
	uint16_t sprite_frame;
};

/* A group is the object itself and up to TITLE_CLOUD_PIECES pieces it keeps. */
#define TITLE_CLOUD_PIECES 11

/* Places a cloud of the title. */
static void set_title_cloud(struct object *cloud, const struct title_cloud *look)
{
	cloud->screen_x = look->x;
	cloud->screen_y = look->y;
	cloud->sprite_scale = look->zoom;
	cloud->sprite_frame = look->sprite_frame;
	cloud->sprite_flags = 0;
	cloud->sprite_layer = 8;
	cloud->sprite_palette = 0xD80;
}

/* The group's first frame: looks[0] on the object itself, the others on the pieces made for it. */
static void make_title_clouds(const struct title_cloud *looks, int count)
{
	struct object *piece = NULL;
	int i;

	current_object->flags_low_byte = 1;
	set_title_cloud(current_object, &looks[0]);
	for (i = 0; i < count; i++)
	{
		piece = object_or_held(allocate_piece(), piece);
		current_object->title_pieces.pieces[i] = piece;
		set_title_cloud(piece, &looks[i + 1]);
	}
	current_object->timer = 0;
}

/* Every frame of a group of clouds, every fourth frame each takes a step of drift,
   and all are queued. Once title_done the pieces are freed and the object goes. */
static void run_title_clouds(const uint8_t *order, int count, void (*drift)(void))
{
	struct object *clouds[TITLE_CLOUD_PIECES];
	int i;

	for (i = 0; i < count; i++)
		clouds[i] = object_cursor->title_pieces.pieces[order != NULL ? order[i] : i];
	if (game->title_done != 0)
	{
		for (i = 0; i < count; i++)
			free_piece(clouds[i]);
		delete_current_object();
		return;
	}
	object_cursor->timer++;
	if (object_cursor->timer > 3)
	{
		object_cursor->timer = 0;
		current_object = object_cursor;
		drift();
		for (i = 0; i < count; i++)
		{
			current_object = clouds[i];
			drift();
		}
	}
	current_object = object_cursor;
	queue_sprite_in_layer();
	for (i = 0; i < count; i++)
	{
		current_object = clouds[i];
		queue_sprite_in_layer();
	}
}

/* Twelve white clouds (sprites 0xB6D8, 0xB6E0, 0xB6F0 at several zooms, palette 0xD80, layer 8), moved
   by drift_title_cloud. */
void title_clouds_1_drift(void)
{
	static const struct title_cloud looks[12] =
	{
		{ 49, 37, 0xE0, 0xB6D8 }, { 179, 42, 0xE0, 0xB6F0 }, { 179, 42, 0xE0, 0xB6F0 }, { 275, 32, 0xE0, 0xB6F0 },
		{ 58, 90, 0xB0, 0xB6F0 }, { 97, 70, 0x60, 0xB6E0 }, { 208, 77, 0x80, 0xB6E0 }, { 142, 99, 0x40, 0xB6E0 },
		{ 64, 127, 0x60, 0xB6E0 }, { 125, 122, 0x40, 0xB6D8 }, { 277, 116, 0x40, 0xB6D8 }, { 269, 62, 0x90, 0xB6F0 }
	};
	/* the last piece made is drawn and freed first, then the one before it */
	static const uint8_t order[11] = { 10, 9, 0, 1, 2, 3, 4, 5, 6, 7, 8 };

	if (current_object->flags_low_byte == 0)
		make_title_clouds(looks, 11);
	run_title_clouds(order, 11, drift_title_cloud);
}

/* Seven more clouds (sprites 0xB6D8-0xB700, palette 0xD80, layer 8), moved by drift_title_cloud_jumping. */
void title_clouds_2_drift(void)
{
	static const struct title_cloud looks[7] =
	{
		{ 107, 65, 0x60, 0xB6E0 }, { 182, 64, 0x60, 0xB6E0 }, { 252, 54, 0xD0, 0xB700 }, { 91, 86, 0x60, 0xB6F8 },
		{ 230, 81, 0x40, 0xB6E0 }, { 105, 113, 0x40, 0xB6E0 }, { 193, 113, 0x40, 0xB6D8 }
	};

	if (current_object->flags_low_byte == 0)
		make_title_clouds(looks, 6);
	run_title_clouds(NULL, 6, drift_title_cloud_jumping);
}

/* Seven clouds coming in from the right (x 326-487, palette 0xD80, layer 8), moved by
   drift_title_cloud. */
void title_clouds_3_drift(void)
{
	static const struct title_cloud looks[7] =
	{
		{ 342, 95, 0x40, 0xB6E0 }, { 417, 94, 0x40, 0xB6E0 }, { 487, 84, 0xA0, 0xB6F8 }, { 326, 116, 0x60, 0xB6D8 },
		{ 465, 111, 0x40, 0xB6E0 }, { 340, 143, 0x40, 0xB6E0 }, { 428, 143, 0x40, 0xB6D8 }
	};

	if (current_object->flags_low_byte == 0)
		make_title_clouds(looks, 6);
	run_title_clouds(NULL, 6, drift_title_cloud);
}

/* Unused: sets up cloud as a title cloud: zoom 0x80, layer 8, sprite_flags 0, palette 0xD80 (the clouds'
   own set-up is the same with other zooms). */
void init_title_cloud_block(struct object *cloud)
{
	cloud->sprite_scale = 0x80;
	cloud->sprite_layer = 8;
	cloud->sprite_flags = 0;
	cloud->sprite_palette = 0xD80;
}

/* Moves the current cloud up 1 and left 3 and grows it by 2 (sprite_scale), up to 0x140. */
void drift_title_cloud(void)
{
	current_object->screen_y--;
	current_object->screen_x -= 3;
	current_object->sprite_scale += 2;
	if (current_object->sprite_scale > 0x140)
		current_object->sprite_scale = 0x140;
}

/* drift_title_cloud, but a sprite_scale past 0x120 jumps to 0x140. */
void drift_title_cloud_jumping(void)
{
	current_object->screen_y--;
	current_object->screen_x -= 3;
	current_object->sprite_scale += 2;
	if (current_object->sprite_scale > 0x120)
		current_object->sprite_scale = 0x140;
}

/* The waving sky: first clears the row scroll table and its sums and turns the front layer's row scroll on
   (video_line_effects); then each frame its 128 rows add a sine_table value to their offsets and scroll
   by them, the far layer moves a quarter pixel and the colours cycle (title_sky_cycle_palettes). Removed once
   title_done. */
void title_sky_wave(void)
{
	uint32_t offset = 0;
	int row;
	video_line_place row_offset = {0}, row_scroll = {0};

	if (current_object->flags_low_byte == 0)
	{
		video_pages_fill(0x2, 0x2, 0);
		video_pages_fill(0x8, 0x2, 0);
		video_line_effects(VIDEO_LINES_TABLE(1u) | VIDEO_LINES_SCROLL(2u));
		current_object->flags_low_byte = 1;
		current_object->speed_y = 0;
	}
	if (game->title_done != 0)
	{
		delete_current_object();
		return;
	}
	row_scroll = video_line_at(0x2, 0x80);
	row_offset = video_line_at(0x8, 0x80);
	for (row = 0; row < 128; row++)
	{
		/* each row adds every second sine, taken as unsigned */
		offset = (video_line_long_at(row_offset) + ((uint32_t)(uint16_t)sine_table[row * 2] << 3)) & 0x1FFFFFF;
		video_line_long_put(row_offset, offset);
		video_line_value(row_scroll, offset >> 16);
		video_line_next(&row_scroll);
		video_line_next_long(&row_offset);
	}
	current_object->speed_y += 0x4000;
	current_object->speed_y &= 0x3FFFFFF;
	game->far_layer_scroll_x = current_object->speed_y >> 16;
	game->palette_cycle_records[0].delay = 3;
	game->palette_cycle_records[0].frame_count = 16;
	cycle_palette(&game->palette_cycle_records[0], title_sky_cycle_palettes_data, video_colour_of(0x47B, 0), 5);
}

/* One step of the logo's zoom in: the sprite at sega_logo_scale, which grows; at full size the next step. */
static void zoom_sega_logo_in(void)
{
	set_sega_logo_sprite();
	current_object->sprite_scale = game->sega_logo_scale;
	current_object->sprite_frame = 0x53D0;
	queue_sprite_in_layer();
	game->sega_logo_scale += 24;
	if (game->sega_logo_scale >= 0xFF)
	{
		game->sega_logo_step++;
		game->sega_logo_frame++;
	}
}

/* The logo's first frame: the 8 bpp bitmap filled with colour 0x8E, the colour offsets at 32. */
static void set_up_sega_logo(void)
{
	video_display_off();
	game->display_off_frames = 5;
	init_sprites();
	clear_sprite_buckets();
	clear_bitmap_layer(0xFF, 0);
	game->title_scene_built = 1;
	game->title_done = 0;
	set_bitmap_scroll(0, 1);
	game->mixer_text_blend &= 0xBFFF;
	game->mixer_bitmap_blend |= 0x4000;
	game->mixer_sprite_control |= 0x8000;
	game->color_offset_red = 32;
	game->color_offset_blue = 32;
	game->color_offset_green = 32;
	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
	video_backdrop_table_clear(VIDEO_BACKDROP_BANK(1u));
	game->sega_logo_frame = 0;
	game->sega_logo_timer = 0;
	game->sega_logo_scale = 0;
	video_plane_mixing(VIDEO_PLANE_BITMAP, VIDEO_MIXING(0x1u, 2u, 0u));
	video_mode_set(VIDEO_MODE_BITMAP_8BPP);
	video_pages_fill(0x0, 0x70, 0x8E8E);
	game->sega_logo_step++;
}

/* Fades in, a step of the colour offsets every 2 frames, to 63. */
static void fade_sega_logo_in(void)
{
	game->sega_logo_timer++;
	if (game->sega_logo_timer < 2)
		return;
	game->sega_logo_timer = 0;
	game->sega_logo_scale &= 0xFF00;
	game->color_offset_red++;
	game->color_offset_blue++;
	game->color_offset_green++;
	if (game->color_offset_red >= 63)
	{
		game->sega_logo_timer = 0;
		game->sega_logo_step++;
		zoom_sega_logo_in();
	}
}

/* The logo's animation, a frame every other frame, to the last one. */
static void animate_sega_logo(void)
{
	set_sega_logo_sprite();
	queue_sprite_in_layer();
	game->sega_logo_timer++;
	if ((game->sega_logo_timer & 2) == 0)
		return;
	game->sega_logo_timer = 0;
	game->sega_logo_frame++;
	if (game->sega_logo_frame > 30)
	{
		game->sega_logo_step++;
		game->sega_logo_frame--;
		game->sega_logo_timer = 0;
		game->sega_logo_scale = 0;
		game->color_offset_red = 63;
		game->color_offset_blue = 63;
		game->color_offset_green = 63;
	}
}

/* The SEGA logo, by sega_logo_step: the set-up, a fade in, a zoom in (sega_logo_scale + 24 a frame), its
   animation, 105 frames, a fade out, 60 frames. Its sprite is a piece taken and freed every frame. */
void run_sega_logo(void)
{
	if (game->sega_logo_step == SEGA_LOGO_DONE)
		return;
	if (game->sega_logo_step == SEGA_LOGO_SET_UP)
		set_up_sega_logo();
	current_object = allocate_piece();
	game->screen_sprite_block = current_object;
	switch (game->sega_logo_step)
	{
	case SEGA_LOGO_SET_UP:
		game->sega_logo_timer = 0;
		game->sega_logo_step++;
		zoom_sega_logo_in();
		break;
	case SEGA_LOGO_FADE_IN:
		fade_sega_logo_in();
		break;
	case SEGA_LOGO_ZOOM:
		zoom_sega_logo_in();
		break;
	case SEGA_LOGO_ANIMATE:
		animate_sega_logo();
		break;
	case SEGA_LOGO_HOLD:
		set_sega_logo_sprite();
		queue_sprite_in_layer();
		game->sega_logo_timer++;
		if (game->sega_logo_timer >= 105)
			game->sega_logo_step++;
		break;
	case SEGA_LOGO_FADE_OUT:
		set_sega_logo_sprite();
		queue_sprite_in_layer();
		game->color_offset_red--;
		game->color_offset_blue--;
		game->color_offset_green--;
		if (game->color_offset_red < 33)
		{
			game->sega_logo_step++;
			game->sega_logo_timer = 0;
		}
		break;
	case SEGA_LOGO_WAIT:
		game->sega_logo_timer++;
		if (game->sega_logo_timer >= 60)
		{
			game->sega_logo_step++;
			video_mode_set(VIDEO_MODE_BITMAP_8BPP);
			video_pages_fill(0x0, 0x70, 0);
			game->mixer_sprite_control &= 0x7FFF;
			game->mixer_bitmap_blend &= 0xBFFF;
			game->title_scene_built = 0;
		}
		break;
	}
	free_piece(game->screen_sprite_block);
}

/* The SEGA logo's sprite on the current object: at 160,112, palette 0x420, layer 0, zoom 0x100,
   sprite_flags 0, frame 0x53D0 + 8 * sega_logo_frame. */
void set_sega_logo_sprite(void)
{
	current_object->screen_x = 160;
	current_object->screen_y = 112;
	current_object->sprite_palette = 0x420;
	current_object->sprite_layer = 0;
	current_object->sprite_scale = 0x100;
	current_object->sprite_flags = 0;
	current_object->sprite_frame = game->sega_logo_frame * 8 + 0x53D0;
}
