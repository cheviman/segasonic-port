/**
 *    Name:        scenes/ending.c
 *    Description: stage 0x11, the ending: the runners, the tower and the explosions, the flash to white, the credits (portraits, name plates, scrolling blocks), Eggman flying away and the three running across
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* ending_scene_step */
enum scene_phase
{
	SCENE_SET_UP,
	SCENE_SPAWN,
	SCENE_RUNNING
};

/* the steps of ending_eggman_fly_away once the machine is small */
enum leaving_phase
{
	TWINKLE_START,
	TWINKLE_GROW,
	TWINKLE_SHRINK,
	TWINKLE_FREE,
	CIRCLE_SET_UP,
	CIRCLE_OPEN,
	CIRCLE_DONE,
	TWINKLE_START_2
};

#define PUFFS            8      /* of the smoke behind Eggman's machine */
#define HALF_SCREEN      112    /* lines */

/* One object of the first scene: a new one at handler; with none free, the handler and the set-up go to
   last, the one before. Returns the one set up. */
static struct object *spawn_ending_first_scene_object(struct object *last, handler_function handler)
{
	struct object *object = object_or_held(allocate_object_outside_loop(), last);

	object->handler = handler;
	init_ending_scene_object(object);
	return object;
}

/* Starts an object of the ending at handler, its started flag clear, and hands it back; with none free,
   object (the last one made) gets them. */
static struct object *start_ending_object(struct object *object, handler_function handler)
{
	object = object_or_held(allocate_object_outside_loop(), object);
	object->handler = handler;
	object->flags_low_byte = 0;
	return object;
}

/* One step of the fade running, with the second colour offsets following the first. */
static void update_ending_fade(void)
{
	update_fade();
	game->color_offset_2_red = game->color_offset_red;
	game->color_offset_2_blue = game->color_offset_blue;
	game->color_offset_2_green = game->color_offset_green;
}

/* The ending's screen: display off for 16 frames, layers and palettes, every sound stopped, colour offsets 32,
   pages and scrolls, the portrait's window closed and the six pictures (layer scripts). */
static void set_up_ending_screen(void)
{
	int i;

	video_display_off();
	game->display_off_frames = 16;
	set_stage_layer_mixing();
	clear_sprite_buckets();
	clear_bitmap_layer(0, 0);
	init_video_settings();
	load_stage_palette_set();
	queue_sound(SOUND_STOP_ALL);
	game->color_offset_red = 32;
	game->color_offset_blue = 32;
	game->color_offset_green = 32;
	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP);
	game->ground_layer_pages[0] = 0x100;
	game->ground_layer_pages[1] = 0x302;
	game->middle_layer_pages[0] = 0x100F;
	game->middle_layer_pages[1] = 0x1211;
	game->front_layer_pages[0] = 0xB0A;
	game->front_layer_pages[1] = 0xD0C;
	game->far_layer_pages[0] = 0x605;
	game->far_layer_pages[1] = 0x807;
	game->ground_layer_scroll_x_int = 0;
	game->ground_layer_scroll_y_int = 0;
	game->middle_layer_scroll_x_int = 0;
	game->middle_layer_scroll_y_int = 0;
	game->front_layer_scroll_x = 0;
	game->front_layer_scroll_y = 0;
	game->far_layer_scroll_x = 0;
	game->far_layer_scroll_y = 0;
	game->ending_scene_step = SCENE_SPAWN;
	game->ending_first_scene_done = 0;
	game->mixer_text_blend &= 0xBFFF;
	game->mixer_ground_layer_blend &= 0xBFFF;
	game->mixer_middle_layer_blend &= 0xBFFF;
	game->mixer_front_layer_blend &= 0xBFFF;
	game->mixer_far_layer_blend &= 0xBFFF;
	game->mixer_bitmap_blend &= 0xBFFF;
	game->mixer_sprite_control &= 0x7FFF;
	video_mode_clear(VIDEO_MODE_PLANE_2_OFF);
	video_mode_clear(VIDEO_MODE_PLANE_3_OFF);
	video_mode_clear(VIDEO_MODE_ZOOM_Y_APART);
	video_plane_zoom_x(0, 0x200);
	video_plane_zoom_y(0, 0x200);
	video_plane_zoom_x(1, 0x200);
	video_plane_zoom_y(1, 0x200);
	game->ground_layer_center_x = 0;
	game->ground_layer_center_y = 0;
	game->middle_layer_center_x = 0;
	game->middle_layer_center_y = 0;
	video_window_set(1, VIDEO_WINDOW_LEFT, 0);
	video_window_set(1, VIDEO_WINDOW_RIGHT, 0);
	video_window_set(1, VIDEO_WINDOW_TOP, 0);
	video_window_set(1, VIDEO_WINDOW_BOTTOM, 0);
	{
		const void *const scripts[6] = { blue_sky_script_data, aerial_city_script_data, sonic_head_pattern_script_data,
			ending_eggman_machine_script_data, ending_logo_script_data, ending_bars_script_data };

		for (i = 0; i < 6; i++)
			run_layer_script(scripts[i]);
	}
	game->ground_layer_pages[0] = 0x707;
	game->ground_layer_pages[1] = 0x808;
	game->middle_layer_pages[0] = 0x101;
	game->middle_layer_pages[1] = 0x101;
	game->front_layer_pages[0] = 0x505;
	game->front_layer_pages[1] = 0x505;
}

/* Builds the ending by ending_scene_step: the screen, then the tower, the horizon, the three runners and
   the road. */
void build_ending_scene(void)
{
	struct object *last = NULL;

	switch (game->ending_scene_step)
	{
	case SCENE_SET_UP:
		set_up_ending_screen();
		break;
	case SCENE_SPAWN:
		if (game->free_object_count == 0)
			break;
		last = spawn_ending_first_scene_object(last, ending_tower_animate);
		last = spawn_ending_first_scene_object(last, ending_horizon_show);
		last = spawn_ending_first_scene_object(last, ending_sonic_run_forward);
		last = spawn_ending_first_scene_object(last, ending_ray_run_forward);
		last = spawn_ending_first_scene_object(last, ending_mighty_run_forward);
		spawn_ending_first_scene_object(last, ending_road_scroll);
		break;
	}
}

/* Clears the started flag, step and timer of object, a new scene object, and the scene is running. */
void init_ending_scene_object(struct object *object)
{
	object->flags_low_byte = 0;
	object->step = 0;
	object->timer = 0;
	game->ending_scene_step = SCENE_RUNNING;
}

/* The tower behind the runners: the first frame runs cloudy_horizon_script and turns the far layer on; sprite and
   palette from ending_tower_frames by its timer (standing, then collapsing), layer 7, and every frame
   run_tower_spawns starts the debris, blasts, explosion and flash on time. Removed at the end of the
   list. */
void ending_tower_animate(void)
{
	const struct ending_tower_frame *frame = ending_tower_frames_data;

	if (current_object->flags_low_byte == 0)
	{
		run_layer_script(cloudy_horizon_script_data);
		video_planes_show(VIDEO_PLANE_3);
		game->far_layer_pages[0] = 0;
		game->far_layer_pages[1] = 0;
		current_object->ending.list_index = 0;
		current_object->timer = 0;
		current_object->flags_low_byte = 1;
	}
	current_object->sprite_layer = 7;
	current_object->screen_x = 160;
	current_object->screen_y = 107;
	current_object->sprite_scale = 0x100;
	current_object->sprite_flags = 0;
	while (frame->end_time != -1 && current_object->timer >= frame->end_time)
		frame++;
	if (frame->end_time != -1)
	{
		current_object->sprite_frame = frame->sprite_frame;
		current_object->sprite_palette = frame->sprite_palette;
		queue_sprite_in_layer();
	}
	if (frame->sprite_palette == 0xFFFF)
	{
		delete_current_object();
		return;
	}
	current_object->timer++;
	run_tower_spawns();
}

/* A burning chunk of the tower: a rumble on its first frame, then it follows path with these sprite flags. */
static void fly_ending_debris(const struct debris_path_step *path, uint16_t flags)
{
	if (current_object->flags_low_byte == 0)
	{
		queue_sound(SOUND_RUMBLE);
		current_object->flags_low_byte = 1;
		current_object->timer = 0;
	}
	current_object->sprite_flags = flags;
	animate_ending_debris(path);
}

/* A burning chunk flying off the tower top (from the tower's timed list): a rumble on its first frame,
   then animate_ending_debris along ending_debris_1_path with sprite flags 9. */
void ending_debris_1_fly(void)
{
	fly_ending_debris(ending_debris_1_path_data, 9);
}

/* The second chunk: a rumble, then animate_ending_debris along ending_debris_2_path, hanging from its
   place. */
void ending_debris_2_fly(void)
{
	fly_ending_debris(ending_debris_2_path_data, SPRITE_ANCHOR_HANGING);
}

/* The third chunk: a rumble, then animate_ending_debris along ending_debris_3_path with sprite flags 9. */
void ending_debris_3_fly(void)
{
	fly_ending_debris(ending_debris_3_path_data, 9);
}

/* A blast at the tower's base, at x, y: its sound on the first frame. */
static void show_tower_blast(int16_t x, int16_t y)
{
	if (current_object->flags_low_byte == 0)
	{
		queue_sound(SOUND_BLAST);
		start_ending_blast();
	}
	current_object->screen_x = x;
	current_object->screen_y = y;
	animate_tower_blast();
}

/* A blast at the tower's base (from the tower's timed list): its sound and start_ending_blast on its
   first frame, at 144,160, animate_tower_blast. */
void ending_tower_blast_1(void)
{
	show_tower_blast(144, 160);
}

/* The second tower blast, at 161,152: as ending_tower_blast_1. */
void ending_tower_blast_2(void)
{
	show_tower_blast(161, 152);
}

/* The third tower blast, at 174,160: as ending_tower_blast_1. */
void ending_tower_blast_3(void)
{
	show_tower_blast(174, 160);
}

/* A blast along the horizon, at x, y: its sound on the first frame. */
static void show_horizon_blast(int16_t x, int16_t y)
{
	if (current_object->flags_low_byte == 0)
	{
		queue_sound(SOUND_FIRE);
		start_ending_blast();
	}
	current_object->screen_x = x;
	current_object->screen_y = y;
	animate_horizon_blast();
}

/* A blast along the horizon (from the tower's timed list): its sound and start_ending_blast on its first
   frame, at 53,170, animate_horizon_blast. */
void ending_horizon_blast_1(void)
{
	show_horizon_blast(53, 170);
}

/* The second horizon blast, at 82,168: as ending_horizon_blast_1. */
void ending_horizon_blast_2(void)
{
	show_horizon_blast(82, 168);
}

/* The third horizon blast, at 115,165: as ending_horizon_blast_1. */
void ending_horizon_blast_3(void)
{
	show_horizon_blast(115, 165);
}

/* The fourth horizon blast, at 147,160: as ending_horizon_blast_1. */
void ending_horizon_blast_4(void)
{
	show_horizon_blast(147, 160);
}

/* The fifth horizon blast, at 173,158: as ending_horizon_blast_1. */
void ending_horizon_blast_5(void)
{
	show_horizon_blast(173, 158);
}

/* The sixth horizon blast, at 198,162: as ending_horizon_blast_1. */
void ending_horizon_blast_6(void)
{
	show_horizon_blast(198, 162);
}

/* The seventh horizon blast, at 207,175: as ending_horizon_blast_1. */
void ending_horizon_blast_7(void)
{
	show_horizon_blast(207, 175);
}

/* The eighth horizon blast, at 228,172: as ending_horizon_blast_1. */
void ending_horizon_blast_8(void)
{
	show_horizon_blast(228, 172);
}

/* The ninth horizon blast: as ending_horizon_blast_1, but only its first frame is at 248,176; later
   frames are at 228,172, the eighth blast's spot. */
void ending_horizon_blast_9(void)
{
	if (current_object->flags_low_byte != 0)
		show_horizon_blast(228, 172);
	else
		show_horizon_blast(248, 176);
}

/* Starts a blast: started 1, frame_index 0, timer 0. */
void start_ending_blast(void)
{
	current_object->flags_low_byte = 1;
	current_object->ending.frame_index = 0;
	current_object->timer = 0;
}

/* The big explosion at the tower (from its timed list): at 161,98 in layer 9 with a second piece and its sound; frames from ending_big_explosion_frames and the part's from
   ending_big_explosion_frames_2, the next every 6 frames; at the list's end the part is freed and it is
   removed. */
void ending_big_explosion(void)
{
	struct object *part = NULL;
	const struct ending_explosion_frame *frames = ending_big_explosion_frames_data, *part_frames = ending_big_explosion_frames_2_data;
	const struct ending_explosion_frame *frame = NULL, *part_frame = NULL;

	if (current_object->flags_low_byte == 0)
	{
		current_object->ending.frame_index = 0;
		current_object->timer = 0;
		current_object->flags_low_byte = 1;
		current_object->step = 0;
		current_object->screen_x = 161;
		current_object->screen_y = 98;
		current_object->sprite_layer = 9;
		current_object->sprite_scale = 0x100;
		current_object->sprite_palette = 0x1100;
		part = allocate_piece();
		current_object->ending.parts[0] = part;
		part->screen_x = 161;
		part->screen_y = 98;
		part->sprite_layer = 9;
		part->sprite_scale = 0x100;
		part->sprite_palette = 0x1100;
		queue_sound(SOUND_EXPLOSION);
	}
	current_object = object_cursor;
	frame = &frames[current_object->ending.frame_index];
	part_frame = &part_frames[current_object->ending.frame_index];
	if (frame->sprite_frame == 0xFFFF)
	{
		free_piece(object_cursor->ending.parts[0]);
		delete_current_object();
		return;
	}
	current_object->sprite_frame = frame->sprite_frame;
	current_object->sprite_flags = frame->sprite_flags;
	queue_sprite_in_layer();
	if (part_frame->sprite_frame != 0xFFFF)
	{
		current_object = current_object->ending.parts[0];
		current_object->sprite_frame = part_frame->sprite_frame;
		current_object->sprite_flags = part_frame->sprite_flags;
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
   offsets up from 0 by 1 every 3 frames; at 31 it sets ending_first_scene_done, starts
   ending_credits_fade_in and is removed. */
void ending_flash_to_white(void)
{
	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		game->mixer_offset_select = 0x80FF;
		game->color_offset_2_red = 0;
		game->color_offset_2_blue = 0;
		game->color_offset_2_green = 0;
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
	if (game->color_offset_2_red != 31)
		return;
	game->ending_first_scene_done = 1;
	start_ending_object(NULL, ending_credits_fade_in);
	delete_current_object();
}

/* Draws the next ending_horizon_blast_frames frame (draw_ending_blast_frame); removed at the list's end. */
void animate_horizon_blast(void)
{
	const uint16_t *frames = ending_horizon_blast_frames_data;
	const uint16_t *frame = &frames[current_object->ending.frame_index];

	if (*frame == 0xFFFF)
	{
		delete_current_object();
		return;
	}
	draw_ending_blast_frame(frame);
}

/* Draws the next ending_tower_blast_frames frame (draw_ending_blast_frame); removed at the list's end. */
void animate_tower_blast(void)
{
	const uint16_t *frames = ending_tower_blast_frames_data;
	const uint16_t *frame = &frames[current_object->ending.frame_index];

	if (*frame == 0xFFFF)
	{
		delete_current_object();
		return;
	}
	draw_ending_blast_frame(frame);
}

/* Draws the blast frame (layer 6, palette 0x10B0, scale 0x100) and steps frame_index
   every 6 frames. */
void draw_ending_blast_frame(const uint16_t *frame)
{
	current_object->sprite_frame = *frame;
	current_object->sprite_layer = 6;
	current_object->sprite_flags = 0;
	current_object->sprite_scale = 0x100;
	current_object->sprite_palette = 0x10B0;
	queue_sprite_in_layer();
	current_object->timer++;
	if (current_object->timer >= 6)
	{
		current_object->ending.frame_index++;
		current_object->timer = 0;
	}
}

/* Moves a piece of debris along path: the first record whose end_time is above the object's timer gives
   its screen x, y and sprite (palette 0x10C0, layer 6); removed at the list's end. Only the timer's
   low byte counts up, so it wraps at 256. */
void animate_ending_debris(const struct debris_path_step *path)
{
	current_object->timer_low++;
	for (;;)
	{
		if (path->end_time == -1)
		{
			delete_current_object();
			return;
		}
		if (current_object->timer < path->end_time)
			break;
		path++;
	}
	current_object->sprite_palette = 0x10C0;
	current_object->sprite_layer = 6;
	current_object->screen_x = path->screen_x;
	current_object->screen_y = path->screen_y;
	current_object->sprite_frame = path->sprite_frame;
	current_object->sprite_scale = 0x100;
	queue_sprite_in_layer();
}

/* One step of timed_spawns_2 for the tower: once the next record's time is reached (the object's timer)
   it starts an object whose handler is the record's offset from ending_debris_1_fly, and moves on
   (list_index); the list's end does nothing. */
void run_tower_spawns(void)
{
	struct object *object = NULL;
	const struct timed_spawn *spawns = timed_spawns_2_data;
	const struct timed_spawn *spawn = &spawns[current_object->ending.list_index];

	current_object->z = spawn->handler_offset;
	if (spawn->handler_offset != 0xFFFF && spawn->time <= current_object->timer)
	{
		object = allocate_object_outside_loop();
		object->handler = timed_spawns_2_handlers[current_object->ending.list_index];
		object->flags_low_byte = 0;
		current_object->ending.list_index++;
	}
}

/* The dark hills under the tower (sprite 0x9AC0, palette 0x10F0, layer 5) at 158,190; after 600
   frames it starts ending_dust_cloud_rise once; removed once ending_first_scene_done is 1. */
void ending_horizon_show(void)
{
	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		current_object->timer = 0;
	}
	if (game->ending_first_scene_done == 1)
	{
		delete_current_object();
		return;
	}
	current_object->sprite_layer = 5;
	current_object->screen_x = 158;
	current_object->screen_y = 190;
	current_object->sprite_scale = 0x100;
	current_object->sprite_frame = 0x9AC0;
	current_object->sprite_flags = 0;
	current_object->sprite_palette = 0x10F0;
	queue_sprite_in_layer();
	current_object->timer++;
	if (current_object->flags_low_byte == 1 && current_object->timer >= 600)
	{
		start_ending_object(NULL, ending_dust_cloud_rise);
		current_object->flags_low_byte = 2;
	}
}

/* The dust cloud along the horizon after the collapse: at x 158 (palette 0x10D0, layer 6), every 7
   frames the next (screen y, sprite) of ending_dust_cloud_frames; removed
   once ending_first_scene_done is 1. */
void ending_dust_cloud_rise(void)
{
	const struct dust_cloud_frame *frame = NULL;

	if (current_object->flags_low_byte == 0)
	{
		current_object->ending.frame = ending_dust_cloud_frames_data;
		current_object->flags_low_byte = 1;
		current_object->timer = 0;
	}
	if (game->ending_first_scene_done == 1)
	{
		delete_current_object();
		return;
	}
	current_object->timer++;
	current_object->sprite_layer = 6;
	current_object->screen_x = 158;
	current_object->sprite_scale = 0x100;
	current_object->sprite_flags = 0;
	current_object->sprite_palette = 0x10D0;
	frame = current_object->ending.frame;
	if (frame->screen_y != -1 && current_object->timer >= 7)
	{
		current_object->screen_y = frame->screen_y;
		current_object->sprite_frame = frame->sprite_frame;
		current_object->ending.frame = frame + 1;
		current_object->timer = 0;
	}
	queue_sprite_in_layer();
}

/* the first frame of a runner of the first scene: small, at y 192 */
static void start_runner_forward(void)
{
	current_object->flags_low_byte = 1;
	current_object->ending.frame_index = 0;
	current_object->sprite_scale = 0x40;
	current_object->screen_y = 192;
	current_object->timer = 0;
	current_object->ending_cycle_count = 0;
}

/* whether this is the frame, one in 32, on which a runner of the first scene moves */
static bool runner_forward_moves(void)
{
	current_object->ending_cycle_count++;
	if (current_object->ending_cycle_count != 32)
		return false;
	current_object->ending_cycle_count = 0;
	return true;
}

/* Sonic, the centre runner of the first scene: at x 160, palette 0x130, 1 pixel up every 32 frames, with
   ending_sonic_run_frames. */
void ending_sonic_run_forward(void)
{
	const uint16_t *frames = ending_sonic_run_frames_data;
	const uint16_t *frame = NULL;

	if (current_object->flags_low_byte == 0)
		start_runner_forward();
	frame = &frames[current_object->ending.frame_index];
	current_object->sprite_palette = 0x130;
	current_object->sprite_layer = 0;
	current_object->screen_x = 160;
	if (runner_forward_moves())
		current_object->screen_y--;
	animate_ending_runner(frame);
}

/* Ray, the left runner of the first scene: from x 144, palette 0x140, 2 pixels left and 1 up every 32
   frames, with ending_ray_run_frames. */
void ending_ray_run_forward(void)
{
	const uint16_t *frames = ending_ray_run_frames_data;
	const uint16_t *frame = NULL;

	if (current_object->flags_low_byte == 0)
	{
		start_runner_forward();
		current_object->screen_x = 144;
	}
	frame = &frames[current_object->ending.frame_index];
	current_object->sprite_palette = 0x140;
	current_object->sprite_layer = 1;
	if (runner_forward_moves())
	{
		current_object->screen_x -= 2;
		current_object->screen_y--;
	}
	animate_ending_runner(frame);
}

/* Mighty, the right runner of the first scene: from x 176, palette 0x150, 2 pixels right and 1 up every 32
   frames, with ending_mighty_run_frames. */
void ending_mighty_run_forward(void)
{
	const uint16_t *frames = ending_mighty_run_frames_data;
	const uint16_t *frame = NULL;

	if (current_object->flags_low_byte == 0)
	{
		start_runner_forward();
		current_object->screen_x = 176;
	}
	frame = &frames[current_object->ending.frame_index];
	current_object->sprite_palette = 0x150;
	current_object->sprite_layer = 1;
	if (runner_forward_moves())
	{
		current_object->screen_x += 2;
		current_object->screen_y--;
	}
	animate_ending_runner(frame);
}

/* The road under the runners (palette 0x12B0, layer 2) at 159,212: the next of the 5
   ending_road_frames every frame; removed once ending_first_scene_done is 1. */
void ending_road_scroll(void)
{
	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		current_object->ending.frame_index = 0;
		current_object->sprite_scale = 0x100;
		current_object->screen_y = 212;
		current_object->screen_x = 159;
		current_object->sprite_layer = 2;
		current_object->sprite_flags = 0;
		current_object->sprite_palette = 0x12B0;
		current_object->timer = 0;
		current_object->ending_cycle_count = 0;
	}
	current_object->ending_cycle_count++;
	if (game->ending_first_scene_done == 1)
	{
		delete_current_object();
		return;
	}
	if (current_object->ending_cycle_count > 4)
		current_object->ending_cycle_count = 0;
	current_object->sprite_frame = ending_road_frames[current_object->ending_cycle_count];
	queue_sprite_in_layer();
}

/* Back from white for the credits: the first frame loads the credits palettes, sets the second colour
   offsets to 31, starts ending_credits_spawner_run and sets up the layers, the backdrop colour
   (0x5FD2) and the scrolls; after 120 frames it starts ending_music_play once and lowers the offsets by
   1 every 3 frames, removed at 0. */
void ending_credits_fade_in(void)
{
	if (current_object->flags_low_byte == 0)
	{
		load_credits_palettes();
		game->color_offset_2_red = 31;
		game->color_offset_2_blue = 31;
		game->color_offset_2_green = 31;
		start_ending_object(NULL, ending_credits_spawner_run);
		video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_WINDOWS_PLANE_1 | VIDEO_WINDOWS_PLANE_2 | VIDEO_WINDOWS_PLANE_3 | VIDEO_WINDOWS_BITMAP);
		video_planes_hide(VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP | VIDEO_OUTSIDE_PLANE_1 | VIDEO_WINDOWS_PLANE_1);
		video_backdrop_table_set(VIDEO_BACKDROP_BANK(1));
		video_backdrop_colour(0x5FD2);
		game->front_layer_scroll_x = 0;
		game->front_layer_scroll_y = 0;
		game->middle_layer_scroll_x_int = 0;
		game->middle_layer_scroll_y_int = 0;
		game->mixer_blend &= 0x1F00;
		current_object->ending_cycle_count = 0;
		current_object->timer = 0;
		current_object->flags_low_byte = 1;
		current_object->step = 0;
	}
	current_object->timer++;
	if (current_object->timer < 120)
		return;
	current_object->timer = 121;
	if (current_object->step == 0)
	{
		start_ending_object(NULL, ending_music_play);
		current_object->step = 1;
	}
	if (game->color_offset_2_red == 0)
	{
		delete_current_object();
		return;
	}
	current_object->ending_cycle_count++;
	if (current_object->ending_cycle_count >= 3)
	{
		game->color_offset_2_red--;
		game->color_offset_2_blue--;
		game->color_offset_2_green--;
		current_object->ending_cycle_count = 0;
	}
}

/* The credits' timer object: counts its timer and runs run_credits_spawns, which starts the portrait,
   the name plate and the seven credit blocks. */
void ending_credits_spawner_run(void)
{
	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		current_object->timer = 0;
		current_object->ending.list_index = 0;
	}
	current_object->timer++;
	run_credits_spawns();
}

/* Switches to the second bank of tiles, drops the pending vblank copies and loads
   tile_bank_1_palette_list. */
void load_credits_palettes(void)
{
	video_mode_clear(VIDEO_MODE_TILE_BANK);
	video_mode_set(VIDEO_MODE_TILE_BANK);
	game->vblank_copies_pending = 0;
	game->vblank_copy_count = 0;
	load_palette_list(tile_bank_1_palette_list_data);
}

/* Stops every sound and starts the ending music on its first frame, then the ending_music_cues sounds
   at their times; removed at the list's end. */
void ending_music_play(void)
{
	const struct ending_music_cue *cues = ending_music_cues_data;
	const struct ending_music_cue *cue = NULL;

	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		current_object->timer = 0;
		queue_sound(SOUND_STOP_ALL);
		queue_sound(SOUND_MUSIC_ENDING);
		current_object->sprite_offset_x = 0;
		current_object->sprite_offset_y = 0;
		current_object->ending.list_index = 0;
	}
	cue = &cues[current_object->ending.list_index];
	if (cue->time == -1)
	{
		delete_current_object();
		return;
	}
	if (cue->time <= current_object->timer)
	{
		queue_sound(cue->sound_id);
		current_object->ending.list_index++;
	}
	current_object->timer++;
}

/* The credits' character portrait at 232,76: sprite and palette from ending_portrait_frames and
   ending_portrait_palettes by its timer, over a backdrop (sprite 0x9880, palettes from
   ending_portrait_backdrop_palettes) kept in a second object; at the end both are removed. */
void ending_portrait_show(void)
{
	const struct ending_timed_frame *frame = ending_portrait_frames_data;
	const struct ending_timed_palette *palette = ending_portrait_palettes_data;
	const struct ending_timed_palette *backdrop_palette = ending_portrait_backdrop_palettes_data;

	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		current_object->timer = 0;
		current_object->ending.parts[0] = allocate_piece();
	}
	current_object->timer++;
	while (frame->end_time < current_object->timer)
	{
		frame++;
		palette++;
		if (frame->end_time == -1)
		{
			free_piece(current_object->ending.parts[0]);
			delete_current_object();
			return;
		}
	}
	current_object->sprite_frame = frame->sprite_frame;
	current_object->sprite_palette = palette->sprite_palette;
	current_object->screen_x = 232;
	current_object->screen_y = 76;
	current_object->sprite_layer = 0;
	current_object->sprite_scale = 0x100;
	current_object->sprite_flags = 0;
	queue_sprite_in_layer();
	while (backdrop_palette->end_time < current_object->timer)
	{
		backdrop_palette++;
		if (backdrop_palette->end_time == -1)
			return;
	}
	current_object = current_object->ending.parts[0];
	current_object->sprite_frame = 0x9880;
	current_object->sprite_palette = backdrop_palette->sprite_palette;
	current_object->screen_x = 232;
	current_object->screen_y = 76;
	current_object->sprite_layer = 0;
	current_object->sprite_scale = 0x100;
	current_object->sprite_flags = 0;
	queue_sprite_in_layer();
}

/* The name plate under the portrait: the first frame makes the portrait's window at 177,33-288,120 and
   takes a second object for the top (sprite 0x9800 at 233,24); the plate by its timer from
   ending_name_plate_frames at 232,163, the ground layer scrolling 1 a frame; at the end ending_window_open. */
void ending_name_plate_show(void)
{
	const struct ending_timed_frame *frame = ending_name_plate_frames_data;

	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		current_object->timer = 0;
		video_window_set(1, VIDEO_WINDOW_LEFT, 177);
		video_window_set(1, VIDEO_WINDOW_RIGHT, 288);
		video_window_set(1, VIDEO_WINDOW_TOP, 33);
		video_window_set(1, VIDEO_WINDOW_BOTTOM, 120);
		current_object->ending.parts[1] = allocate_piece();
	}
	current_object->timer++;
	while (frame->end_time < current_object->timer)
	{
		frame++;
		if (frame->end_time == -1)
		{
			start_ending_object(NULL, ending_window_open);
			delete_current_object();
			return;
		}
	}
	game->ground_layer_scroll_x_int++;
	current_object->sprite_frame = frame->sprite_frame;
	current_object->screen_x = 232;
	current_object->screen_y = 163;
	current_object->sprite_layer = 0;
	current_object->sprite_scale = 0x100;
	current_object->sprite_flags = 0;
	current_object->sprite_palette = 0x1020;
	queue_sprite_in_layer();
	current_object = current_object->ending.parts[1];
	current_object->sprite_frame = 0x9800;
	current_object->sprite_palette = 0x1030;
	current_object->screen_x = 233;
	current_object->screen_y = 24;
	current_object->sprite_layer = 0;
	current_object->sprite_scale = 0x100;
	current_object->sprite_flags = 0;
	queue_sprite_in_layer();
}

/* Keeps a credit part's object in the header's slot its data names by number; the lists use these eight. */
static void keep_credit_part(uint16_t link_field, struct object *part)
{
	switch (link_field)
	{
	case 0x38: object_cursor->ending.parts[0] = part; break;
	case 0x40: object_cursor->ending.parts[1] = part; break;
	case 0x44: object_cursor->ending.parts[2] = part; break;
	case 0x48: object_cursor->ending.parts[3] = part; break;
	case 0x4C: object_cursor->ending.parts[4] = part; break;
	case 0x50: object_cursor->ending.parts[5] = part; break;
	case 0x54: object_cursor->ending.parts[6] = part; break;
	case 0x58: object_cursor->ending.parts[7] = part; break;
	}
}

/* The first frame of a credit page: the current object is its header, and every record of parts takes a
   piece, kept in the page. */
static void build_credits_page(uint16_t header_frame, const void *parts)
{
	const struct credit_part *record = NULL;
	struct object *part = NULL;

	current_object->flags_low_byte = 1;
	current_object->timer = 0;
	current_object->step = 0;
	current_object->screen_y = 244;
	current_object->sprite_frame = header_frame;
	current_object->sprite_palette = 0x1010;
	init_credits_sprite();
	current_object->ending.next_part = parts;
	for (record = object_cursor->ending.next_part; record->sprite_frame != 0xFFFF; record = object_cursor->ending.next_part)
	{
		part = object_or_held(allocate_piece(), part);
		part->sprite_frame = record->sprite_frame;
		part->screen_y = record->screen_y;
		part->sprite_palette = record->sprite_palette;
		keep_credit_part(record->slot, part);
		object_cursor->ending.next_part = record + 1;
		current_object = part;
		init_credits_sprite();
	}
}

/* A frame of a credit page: the header and its count parts move up 1 pixel every 2 frames; once the last
   is at screen y -20 the step is set, and on the next frame the parts are freed and the page removed. */
static void run_credits_page(int count)
{
	int i;

	if (current_object->step != 0)
	{
		for (i = 0; i < count; i++)
			free_piece(object_cursor->ending.parts[i]);
		delete_current_object();
		return;
	}
	object_cursor->timer++;
	scroll_credits_sprite();
	for (i = 0; i < count; i++)
	{
		current_object = object_cursor->ending.parts[i];
		scroll_credits_sprite();
	}
	wrap_credits_scroll_timer();
	current_object = object_cursor->ending.parts[count - 1];
	if (current_object->screen_y <= -20)
		object_cursor->step = 1;
}

/* A page with more than two parts: built and scrolled as a short one on its first frame, then by all its
   count parts. */
static void scroll_long_credits_page(uint16_t header_frame, const void *parts, int count)
{
	if (current_object->flags_low_byte == 0)
	{
		build_credits_page(header_frame, parts);
		scroll_credits_block();
		return;
	}
	run_credits_page(count);
}

/* The first credit block: the team logo (header 0x9850) and its credits_team_logo_parts part. */
void ending_credits_team_logo_scroll(void)
{
	if (current_object->flags_low_byte == 0)
		build_credits_page(0x9850, credits_team_logo_parts_data);
	run_credits_page(1);
}

/* The DIRECTOR. credit block: header 0x97C8 and the two credits_director_parts. */
void ending_credits_director_scroll(void)
{
	if (current_object->flags_low_byte == 0)
		build_credits_page(0x97C8, credits_director_parts_data);
	scroll_credits_block();
}

/* A frame of a credit block with two parts. The longer blocks use it only on their first frame. */
void scroll_credits_block(void)
{
	run_credits_page(2);
}

/* The PROGRAM. credit block: header 0x97C0 and four credits_program_parts. */
void ending_credits_program_scroll(void)
{
	scroll_long_credits_page(0x97C0, credits_program_parts_data, 4);
}

/* The DESIGN. credit block: header 0x97E8 and five credits_design_parts. */
void ending_credits_design_scroll(void)
{
	scroll_long_credits_page(0x97E8, credits_design_parts_data, 5);
}

/* The SOUND. credit block: header 0x97E0 and four credits_sound_parts. */
void ending_credits_sound_scroll(void)
{
	scroll_long_credits_page(0x97E0, credits_sound_parts_data, 4);
}

/* The VOICE ACTOR. credit block: header 0x97F0 and five credits_voice_actor_parts. */
void ending_credits_voice_actor_scroll(void)
{
	scroll_long_credits_page(0x97F0, credits_voice_actor_parts_data, 5);
}

/* The SPECIAL THANKS. credit block, the last: header 0x97D0 and eight credits_special_thanks_parts. */
void ending_credits_special_thanks_scroll(void)
{
	scroll_long_credits_page(0x97D0, credits_special_thanks_parts_data, 8);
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

/* Puts the current credit sprite at screen x 88, layer 0, no flags, scale 0x100; current_object goes
   back to object_cursor. */
void init_credits_sprite(void)
{
	current_object->screen_x = 88;
	current_object->sprite_layer = 0;
	current_object->sprite_flags = 0;
	current_object->sprite_scale = 0x100;
	current_object = object_cursor;
}

/* One step of timed_spawns_3 for the credits: once the next record's time is reached it starts an object
   whose handler is the record's offset from ending_credits_fade_in, and moves on; at the 0xFFFF end the
   timer object is removed. */
void run_credits_spawns(void)
{
	struct object *object = NULL;
	const struct timed_spawn *spawns = timed_spawns_3_data;
	const struct timed_spawn *spawn = &spawns[current_object->ending.list_index];

	current_object->z = spawn->handler_offset;
	if (spawn->handler_offset == 0xFFFF)
	{
		delete_current_object();
		return;
	}
	if (spawn->time <= current_object->timer)
	{
		object = allocate_object_outside_loop();
		object->handler = timed_spawns_3_handlers[current_object->ending.list_index];
		object->flags_low_byte = 0;
		current_object->ending.list_index++;
	}
}

/* Draws a runner of the first scene with this frame: it grows by 1 every 4 frames and
   takes the next of its 12 frames every 2; removed once ending_first_scene_done is 1. */
void animate_ending_runner(const uint16_t *frame)
{
	if (game->ending_first_scene_done == 1)
	{
		delete_current_object();
		return;
	}
	current_object->sprite_frame = *frame;
	current_object->sprite_flags = 0x100;
	queue_sprite_in_layer();
	current_object->timer++;
	if ((current_object->timer & 3) == 2)
		current_object->sprite_scale++;
	if ((current_object->timer & 1) != 0)
	{
		current_object->ending.animate_ending_frame_index++;
		if (current_object->ending.animate_ending_frame_index > 11)
			current_object->ending.animate_ending_frame_index = 0;
	}
}

/* Opens the portrait window: it grows by 1 pixel a frame on each side up to the whole screen
   (step collects a bit per finished edge) while the ground layer scrolls 1 a frame; then it starts
   ending_credits_fade_out and is removed. */
void ending_window_open(void)
{
	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		current_object->step = 0;
	}
	game->ground_layer_scroll_x_int++;
	video_window_set(1, VIDEO_WINDOW_LEFT, video_window_edge(1, VIDEO_WINDOW_LEFT) - 1);
	video_window_set(1, VIDEO_WINDOW_RIGHT, video_window_edge(1, VIDEO_WINDOW_RIGHT) + 1);
	video_window_set(1, VIDEO_WINDOW_TOP, video_window_edge(1, VIDEO_WINDOW_TOP) - 1);
	video_window_set(1, VIDEO_WINDOW_BOTTOM, video_window_edge(1, VIDEO_WINDOW_BOTTOM) + 1);
	if ((int16_t)video_window_edge(1, VIDEO_WINDOW_LEFT) <= 0)
	{
		video_window_set(1, VIDEO_WINDOW_LEFT, 0);
		current_object->step |= 1;
	}
	if ((int16_t)video_window_edge(1, VIDEO_WINDOW_TOP) <= 0)
	{
		video_window_set(1, VIDEO_WINDOW_TOP, 0);
		current_object->step |= 2;
	}
	if ((int16_t)video_window_edge(1, VIDEO_WINDOW_RIGHT) >= 320)
	{
		video_window_set(1, VIDEO_WINDOW_RIGHT, 320);
		current_object->step |= 4;
	}
	if ((int16_t)video_window_edge(1, VIDEO_WINDOW_BOTTOM) >= 224)
	{
		video_window_set(1, VIDEO_WINDOW_BOTTOM, 224);
		current_object->step |= 8;
	}
	if (current_object->step != 0xF)
		return;
	start_ending_object(NULL, ending_credits_fade_out);
	delete_current_object();
}

/* Fades the credits to black (update_fade, FADE_TO_BLACK), the second colour offsets following
   color_offset_red/green/blue; when done it starts ending_eggman_scene_fade_in and is removed. */
void ending_credits_fade_out(void)
{
	if (current_object->flags_low_byte == 0)
	{
		game->fade_step = FADE_STEP_SET_UP;
		game->fade_kind = FADE_TO_BLACK;
		current_object->flags_low_byte = 1;
	}
	update_ending_fade();
	if (game->fade_kind >= 0)
		return;
	start_ending_object(NULL, ending_eggman_scene_fade_in);
	delete_current_object();
}

/* Sets up Eggman's scene on its first frame (ending_stripes_script, the page shadows, all layers on) and
   fades it in from black (FADE_FROM_BLACK), the second colour offsets following; when done it starts
   ending_eggman_fly_in and is removed. */
void ending_eggman_scene_fade_in(void)
{
	struct object *object = NULL;

	if (current_object->flags_low_byte != 0)
	{
		update_ending_fade();
		if (game->fade_kind >= 0)
			return;
		object = allocate_object_outside_loop();
		object->ending_eggman_fly_in.started = 0;
		object->handler = ending_eggman_fly_in;
		delete_current_object();
		return;
	}
	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_3);
	run_layer_script(ending_stripes_script_data);
	game->ground_layer_pages[0] = 0x303;
	game->ground_layer_pages[1] = 0x303;
	game->middle_layer_pages[0] = 0x202;
	game->middle_layer_pages[1] = 0x202;
	game->front_layer_pages[0] = 0x707;
	game->front_layer_pages[1] = 0x808;
	game->far_layer_pages[0] = 0xF0F;
	game->far_layer_pages[1] = 0xF0F;
	video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
	current_object->flags_low_byte = 1;
	game->fade_step = FADE_STEP_SET_UP;
	game->fade_kind = FADE_FROM_BLACK;
	game->ground_layer_scroll_x_int = 0;
}

/* The first frame of the fly-in: the path, the jet flame and the puffs, the last four with frames of their
   own. */
static void start_eggman_fly_in(void)
{
	struct object *object = NULL;
	int i;

	current_object->ending_eggman_fly_in.started = 1;
	current_object->step = 0;
	current_object->screen_y = 112;
	current_object->screen_x = -32;
	current_object->ending_eggman_fly_in.path = ending_eggman_flight_path_data;
	current_object->timer = 480;
	object = allocate_piece();
	current_object->ending_eggman_fly_in.exhaust_flame = object;
	for (i = 0; i < PUFFS; i++)
	{
		object = object_or_held(allocate_piece(), object);
		current_object->ending_eggman_fly_in.puffs[i] = object;
		init_eggman_smoke_puff(object);
		if (i >= 4)
			object->sprite_frame = 0x9B80 - 8 * (i - 4);
	}
}

/* The jet flame 32 behind the machine, its two frames in turn. */
static void draw_eggman_exhaust_flame(void)
{
	current_object = current_object->ending_eggman_fly_in.exhaust_flame;
	current_object->sprite_frame = 0x9AB0;
	if ((object_cursor->timer & 2) != 0)
		current_object->sprite_frame = 0x9AB8;
	current_object->screen_x = object_cursor->screen_x - 32;
	current_object->screen_y = object_cursor->screen_y;
	current_object->sprite_layer = 0;
	current_object->sprite_scale = 0x100;
	current_object->sprite_flags = 0;
	current_object->sprite_palette = 0x10E0;
	queue_sprite_in_layer();
}

/* Every 10 frames each puff takes the place of the one before it, the first the machine's tail; they show
   while timer is above 50. */
static void trail_eggman_puffs(void)
{
	struct object *puffs[PUFFS];
	int i;

	for (i = 0; i < PUFFS; i++)
		puffs[i] = object_cursor->ending_eggman_fly_in.puffs[i];
	if (current_object->timer % 10 == 0)
	{
		for (i = PUFFS - 1; i > 0; i--)
		{
			puffs[i]->screen_x = puffs[i - 1]->screen_x;
			puffs[i]->screen_y = puffs[i - 1]->screen_y;
		}
		puffs[0]->screen_x = object_cursor->screen_x - 52;
		puffs[0]->screen_y = object_cursor->screen_y;
	}
	if (object_cursor->timer > 50)
	{
		for (i = 0; i < PUFFS; i++)
		{
			current_object = puffs[i];
			queue_sprite_in_layer();
		}
	}
}

/* The machine where it is becomes ending_eggman_turn's, and the flame and the puffs are freed. */
static void end_eggman_fly_in(void)
{
	struct object *object = start_ending_object(NULL, ending_eggman_turn);
	int i;

	object->sprite_frame = current_object->sprite_frame;
	object->screen_x = current_object->screen_x;
	object->screen_y = current_object->screen_y;
	object->sprite_layer = current_object->sprite_layer;
	object->sprite_flags = current_object->sprite_flags;
	object->sprite_palette = current_object->sprite_palette;
	object->sprite_scale = current_object->sprite_scale;
	free_piece(current_object->ending_eggman_fly_in.exhaust_flame);
	/* a bug of the original, kept: the path is freed as if it were a part */
	free_piece(&game->freed_path);
	for (i = 0; i < PUFFS; i++)
		free_piece(current_object->ending_eggman_fly_in.puffs[i]);
	delete_current_object();
}

/* Eggman's machine flies in along ending_eggman_flight_path for 480 frames with its jet flame, until x
   166, and its smoke; Eggman's line at 260. Then ending_eggman_turn. */
void ending_eggman_fly_in(void)
{
	const struct screen_point *point = NULL;

	if (current_object->ending_eggman_fly_in.started == 0)
		start_eggman_fly_in();
	current_object->timer--;
	if (current_object->timer == 260)
		queue_sound(SOUND_EGGMAN_LINE_75);
	if (current_object->timer == 0)
	{
		end_eggman_fly_in();
		return;
	}
	point = current_object->ending_eggman_fly_in.path;
	current_object->screen_x = point->x;
	current_object->screen_y = point->y;
	current_object->sprite_layer = 0;
	current_object->sprite_frame = 0x9AE0;
	current_object->sprite_palette = 0x1250;
	current_object->sprite_scale = 0x100;
	current_object->sprite_flags = 0;
	current_object->ending_eggman_fly_in.path = point + 1;
	queue_sprite_in_layer();
	if (current_object->screen_x != 166)
		draw_eggman_exhaust_flame();
	else
		current_object->ending_eggman_fly_in.path = current_object->ending_eggman_fly_in.path + 1;
	current_object = object_cursor;
	trail_eggman_puffs();
}

/* Sets up one of Eggman's smoke puffs, piece: sprite 0x9B88, palette 0x1280, layer 0, at screen -16,0,
   scale 0x100. */
void init_eggman_smoke_puff(struct object *piece)
{
	piece->sprite_frame = 0x9B88;
	piece->sprite_layer = 0;
	piece->screen_x = -16;
	piece->screen_y = 0;
	piece->sprite_scale = 0x100;
	piece->sprite_flags = 0;
	piece->sprite_palette = 0x1280;
}

/* Eggman turns to the viewer: the sprite from ending_eggman_turn_frames by its timer (the other sprite
   fields come from the fly-in); at the list's end it starts ending_eggman_scene_fade_out and is removed. */
void ending_eggman_turn(void)
{
	const struct ending_timed_frame *frames = ending_eggman_turn_frames_data;
	const struct ending_timed_frame *frame = NULL;

	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		current_object->timer = 0;
		current_object->step = 0;
	}
	current_object->timer++;
	frame = &frames[current_object->step];
	if (frame->end_time == -1)
	{
		start_ending_object(NULL, ending_eggman_scene_fade_out);
		delete_current_object();
		return;
	}
	if (frame->end_time < current_object->timer)
		current_object->step++;
	current_object->sprite_frame = frame->sprite_frame;
	queue_sprite_in_layer();
}

/* Fades Eggman's scene to black (FADE_TO_BLACK), the second colour offsets following; when done it starts
   ending_close_up_fade_in and ending_eggman_fly_away and is removed. */
void ending_eggman_scene_fade_out(void)
{
	struct object *object = NULL;

	if (current_object->flags_low_byte == 0)
	{
		game->fade_step = FADE_STEP_SET_UP;
		game->fade_kind = FADE_TO_BLACK;
		current_object->flags_low_byte = 1;
	}
	update_ending_fade();
	if (game->fade_kind >= 0)
		return;
	object = start_ending_object(object, ending_close_up_fade_in);
	object = start_ending_object(object, ending_eggman_fly_away);
	delete_current_object();
}

/* Fades the close-up in from black (update_fade, FADE_FROM_BLACK), the second colour offsets following;
   removed when the fade is done. */
void ending_close_up_fade_in(void)
{
	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		game->fade_step = FADE_STEP_SET_UP;
		game->fade_kind = FADE_FROM_BLACK;
	}
	update_ending_fade();
	if (game->fade_kind >= 0)
		return;
	delete_current_object();
}

/* The first frame of the close-up: the machine (palette 0x1230), its glow and the twinkle, the last two
   kept in objects of their own. */
static void start_eggman_fly_away(void)
{
	struct object *object = NULL;

	current_object->flags_low_byte = 1;
	current_object->step = 0;
	video_planes_set_hidden(VIDEO_PLANE_BITMAP);
	video_planes_hide(VIDEO_PLANE_2);
	game->mixer_middle_layer_blend = 0x580;
	game->mixer_blend = 0;
	current_object->screen_x = 160;
	current_object->screen_y = 112;
	current_object->sprite_layer = 1;
	current_object->sprite_scale = 0x200;
	current_object->sprite_flags = 0;
	current_object->sprite_frame = 0x9AD8;
	current_object->sprite_palette = 0x1230;
	object = allocate_piece();
	current_object->ending.parts[0] = object;
	object->screen_x = 160;
	object->screen_y = 112;
	object->sprite_layer = 0;
	object->sprite_scale = 0x200;
	object->sprite_flags = 8;
	object->sprite_frame = 0x9AD0;
	object->sprite_palette = 0x1240;
	object = object_or_held(allocate_piece(), object);
	current_object->ending.parts[1] = object;
	object->screen_x = 160;
	object->screen_y = 112;
	object->sprite_layer = 0;
	object->sprite_scale = 0;
	object->sprite_flags = 0;
	object->sprite_frame = 0x9B50;
	object->sprite_palette = 0x1270;
	queue_sound(SOUND_EGGMAN_LINE_72);
}

/* The machine and its glow grow smaller, going away. */
static void shrink_eggman(void)
{
	uint16_t scale_step = 0;

	current_object = object_cursor;
	scale_step = current_object->sprite_scale < 0x100 ? 2 : 3;
	current_object->sprite_scale -= scale_step;
	queue_sprite_in_layer();
	current_object = current_object->ending.parts[0];
	current_object->sprite_scale -= scale_step;
	queue_sprite_in_layer();
}

/* The front layer covers the screen and a window table per line cuts the circle out of it. */
static void set_up_circle_wipe(void)
{
	video_line_effects(VIDEO_LINES_TABLE(20) | VIDEO_LINES_SCROLL(2) | VIDEO_LINES_SELECT(2) | VIDEO_LINES_WINDOW(2));
	video_plane_windows(VIDEO_PLANE_WINDOW(2, 2));
	video_plane_pages(2, VIDEO_PLANE_PAGES(2, 2, 2, 2));
	game->mixer_front_layer_blend = 0x580;
	game->mixer_blend = 0;
	video_planes_set_hidden(VIDEO_PLANE_1 | VIDEO_PLANE_BITMAP | VIDEO_OUTSIDE_PLANE_2 | VIDEO_WINDOWS_PLANE_2);
	game->front_layer_scroll_x_fraction = 0;
	game->front_layer_scroll_y_fraction = 0;
	game->circle_wipe_radius = 0;
	current_object->cycle_count = 0;
	video_pages_fill(0x28, 0x1, 1);
	video_pages_fill(0x29, 0x1, 0);
}

/* One frame of the circle opening around 160,112: the window edges of half the lines, the other half on the
   next frame; the radius grows by 3 every other frame. */
static void open_circle_wipe(void)
{
	video_line_place left_entry = {0}, right_entry = {0};
	uint16_t half_width = 0, squared = 0;
	int16_t line_dy = 0;
	int line;

	current_object->cycle_count++;
	if ((current_object->cycle_count & 1) != 0)
	{
		left_entry = video_line_at(0x28, HALF_SCREEN);
		right_entry = video_line_at(0x29, HALF_SCREEN);
		game->circle_wipe_line = HALF_SCREEN;
	}
	else
	{
		game->circle_wipe_radius += 3;
		left_entry = video_line_at(0x28, 0);
		right_entry = video_line_at(0x29, 0);
		game->circle_wipe_line = 0;
	}
	for (line = 0; line < HALF_SCREEN; line++)
	{
		line_dy = game->circle_wipe_line - HALF_SCREEN;
		/* a bug of the original, kept: the square is 16 bits wide, so past 32767 it counts as outside */
		squared = (uint32_t)(uint16_t)game->circle_wipe_radius * (uint16_t)game->circle_wipe_radius - line_dy * line_dy;
		if ((int16_t)squared >= 0)
		{
			half_width = square_root(squared);
			game->circle_wipe_left = 160 - half_width;
			game->circle_wipe_right = 160 + half_width;
		}
		else if ((current_object->cycle_count & 1) != 0
		         ? (int16_t)video_lines_between(video_line_at(0x28, 0), left_entry) <= (int16_t)(game->circle_wipe_radius + HALF_SCREEN)
		         : (int16_t)(HALF_SCREEN - game->circle_wipe_radius) <= (int16_t)video_lines_between(video_line_at(0x28, 0), left_entry))
		{
			/* a line the circle has passed: open across */
			game->circle_wipe_left = 0;
			game->circle_wipe_right = 319;
		}
		else
		{
			game->circle_wipe_left = 1;
			game->circle_wipe_right = 0;
		}
		if ((int16_t)game->circle_wipe_left <= 0)
			game->circle_wipe_left = 0;
		if ((int16_t)game->circle_wipe_right >= 319)
			game->circle_wipe_right = 319;
		video_line_value(left_entry, game->circle_wipe_left);
		video_line_value(right_entry, game->circle_wipe_right);
		game->circle_wipe_line++;
		video_line_next(&left_entry);
		video_line_next(&right_entry);
	}
}

/* What comes after ending_eggman_cycle_palettes in the original's program, taken as colours: the list of the stages'
   palettes. */
static const struct palette_row past_eggman_cycle_palettes[6] =
{
	{ { 0x8D6C, 0x0010, 0x0310, 0x0000, 0x8D6C, 0x0010, 0x0310, 0x0000, 0x8D6C, 0x0010, 0x0310, 0x0000, 0x8D6C, 0x0010, 0x0310, 0x0000 } },
	{ { 0x938C, 0x0010, 0x0250, 0x0000, 0x982C, 0x0010, 0x0270, 0x0000, 0x982C, 0x0010, 0x0270, 0x0000, 0x982C, 0x0010, 0x0270, 0x0000 } },
	{ { 0x982C, 0x0010, 0x0270, 0x0000, 0x9D0C, 0x0010, 0x01E0, 0x0000, 0xA0CC, 0x0010, 0x0280, 0x0000, 0xACEC, 0x0010, 0x0230, 0x0000 } },
	{ { 0xACEC, 0x0010, 0x0230, 0x0000, 0xACEC, 0x0010, 0x0230, 0x0000, 0xACEC, 0x0010, 0x0230, 0x0000, 0xACEC, 0x0010, 0x0230, 0x0000 } },
	{ { 0xA5CC, 0x0010, 0x0390, 0x0000, 0xB14C, 0x0010, 0x02C0, 0x0000, 0xA5CC, 0x0010, 0x0390, 0x0000, 0xA5CC, 0x0010, 0x0A88, 0x100F } },
	{ { 0x106F, 0x10AF, 0x30FF, 0x7FFF, 0x000B, 0x0008, 0x0005, 0x37FF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0x0000, 0xFFFF, 0x0000, 0x000F } },
};

/* The palette of Eggman's machine: the next of 9, every 6 frames. The original's bug: the title's longer cycle can have
   left its frame past the palettes, and what comes after them is on screen for the first 6 frames. */
static void cycle_eggman_palette(void)
{
	struct palette_cycle *cycle = &game->palette_cycle_records[0];
	const video_colour_place dest = video_colour_of(0x45E, 0);

	cycle->delay = 6;
	cycle->frame_count = 9;
	if (cycle->timer <= 0 && cycle->frame > 9)
	{
		queue_vblank_copy(&past_eggman_cycle_palettes[cycle->frame - 10], dest);
		cycle->frame = 0;
		cycle->timer = cycle->delay - 1;
		return;
	}
	cycle_palette(cycle, ending_eggman_cycle_palettes_data, dest, 1);
}

/* Eggman's machine in close-up flying off, the palette cycling; once small: a sound, a twinkle growing
   and shrinking, then a circle opening to the three runners across. */
void ending_eggman_fly_away(void)
{
	struct object *object = NULL;

	if (current_object->flags_low_byte == 0)
		start_eggman_fly_away();
	cycle_eggman_palette();
	if (current_object->sprite_scale >= 0x20)
	{
		shrink_eggman();
		return;
	}
	current_object = current_object->ending.parts[1];
	switch (object_cursor->step)
	{
	case TWINKLE_START:
	case TWINKLE_START_2:
		queue_sound(SOUND_FIRE);
		game->front_layer_pages[0] = 0x202;
		game->front_layer_pages[1] = 0x202;
		object_cursor->step = TWINKLE_GROW;
		return;
	case TWINKLE_GROW:
		current_object->sprite_scale += 5;
		queue_sprite_in_layer();
		if (current_object->sprite_scale >= 0x110)
			object_cursor->step = TWINKLE_SHRINK;
		return;
	case TWINKLE_SHRINK:
		current_object->sprite_scale -= 5;
		if (current_object->sprite_scale >= 0)
		{
			queue_sprite_in_layer();
			return;
		}
		object_cursor->step = TWINKLE_FREE;
		return;
	case TWINKLE_FREE:
		free_piece(object_cursor->ending.parts[0]);
		free_piece(object_cursor->ending.parts[1]);
		object_cursor->step = CIRCLE_SET_UP;
		return;
	case CIRCLE_SET_UP:
		object_cursor->step = CIRCLE_OPEN;
		set_up_circle_wipe();
		return;
	case CIRCLE_OPEN:
		open_circle_wipe();
		if (game->circle_wipe_radius > 224)
			object_cursor->step = CIRCLE_DONE;
		return;
	case CIRCLE_DONE:
		object = start_ending_object(object, ending_sonic_run_across);
		object = start_ending_object(object, ending_ray_run_across);
		start_ending_object(object, ending_mighty_run_across);
		delete_current_object();
		return;
	}
}

/* The first frame of a runner crossing: the current object is the body, and a second object 4 to the left
   and 26 below, one layer down, is the legs. */
static void start_ending_runner_across(uint16_t body_frame, uint16_t leg_frame, uint16_t palette, int16_t scale, uint16_t body_layer)
{
	struct object *legs = NULL;

	current_object->sprite_layer = body_layer;
	current_object->sprite_palette = palette;
	current_object->sprite_frame = body_frame;
	current_object->sprite_scale = scale;
	init_ending_runner_across();
	legs = allocate_piece();
	current_object->ending.parts[0] = legs;
	current_object = legs;
	current_object->sprite_frame = leg_frame;
	current_object->sprite_scale = scale;
	current_object->sprite_palette = palette;
	current_object->sprite_layer = body_layer - 1;
	init_ending_runner_across();
	current_object->screen_y += 26;
	current_object->screen_x -= 4;
}

/* A frame of a runner crossing: both sprites move on by speed. */
static void move_runner_across(int speed)
{
	animate_ending_runner_across();
	object_cursor->screen_x += speed;
	current_object->screen_x += speed;
}

/* Sonic crossing the screen first: body 0xA810 and legs 0xA820 (layers 1 and 0, ending_sonic_body_frames
   and ending_sonic_leg_frames), 5 pixels a frame; after 120 frames, counted in run_frames, it sets
   ending_finished. */
void ending_sonic_run_across(void)
{
	if (current_object->flags_low_byte != 0)
	{
		object_cursor->ending.run_frames++;
		if ((int16_t)object_cursor->ending.run_frames >= 120)
			game->ending_finished = 1;
		move_runner_across(5);
		return;
	}
	start_ending_runner_across(0xA810, 0xA820, 0x1220, 0x100, 1);
	object_cursor->ending.body_frames = ending_sonic_body_frames_data;
	object_cursor->ending.leg_frames = ending_sonic_leg_frames_data;
	object_cursor->ending.run_frames = 0;
}

/* Ray crossing the screen behind Sonic: body 0xA7E0 and legs 0xA7F0 (scale 0xF0, layers 3 and 2,
   ending_ray_body_frames and ending_ray_leg_frames), 4 pixels a frame. */
void ending_ray_run_across(void)
{
	if (current_object->flags_low_byte != 0)
	{
		move_runner_across(4);
		return;
	}
	start_ending_runner_across(0xA7E0, 0xA7F0, 0x1210, 0xF0, 3);
	object_cursor->ending.body_frames = ending_ray_body_frames_data;
	object_cursor->ending.leg_frames = ending_ray_leg_frames_data;
}

/* Mighty crossing the screen last: body 0xA7B0 and legs 0xA7C0 (scale 0xE0, layers 4 and 3,
   ending_mighty_body_frames and ending_mighty_leg_frames), 3 pixels a frame. */
void ending_mighty_run_across(void)
{
	if (current_object->flags_low_byte != 0)
	{
		move_runner_across(3);
		return;
	}
	start_ending_runner_across(0xA7B0, 0xA7C0, 0x1200, 0xE0, 4);
	object_cursor->ending.body_frames = ending_mighty_body_frames_data;
	object_cursor->ending.leg_frames = ending_mighty_leg_frames_data;
}

/* Starts a runner across: the object's started set, timer and cycle_count 0; the current sprite (body or
   legs) at 0,104, palette | 0x2000, mirrored. */
void init_ending_runner_across(void)
{
	object_cursor->flags_low_byte = 1;
	object_cursor->timer = 0;
	object_cursor->ending_cycle_count = 0;
	current_object->screen_y = 104;
	current_object->screen_x = 0;
	current_object->sprite_palette |= 0x2000;
	current_object->sprite_flags = SPRITE_FLIP_X | 0x100u;
}

/* Draws a runner crossing the screen: the body frame from body_frames by timer >> 2 (timer 0-7) and the
   legs part from leg_frames by cycle_count (0-3); at screen x 768 both go back to 0. */
void animate_ending_runner_across(void)
{
	const uint16_t *leg_frame = NULL;

	object_cursor->timer++;
	object_cursor->cycle_count++;
	object_cursor->timer &= 7;
	object_cursor->cycle_count &= 3;
	leg_frame = (const uint16_t *)object_cursor->ending.leg_frames + object_cursor->cycle_count;
	current_object->sprite_frame = object_cursor->ending.body_frames[object_cursor->timer >> 2];
	queue_sprite_in_layer();
	current_object = object_cursor->ending.parts[0];
	current_object->sprite_frame = *leg_frame;
	queue_sprite_in_layer();
	if (object_cursor->screen_x >= 768)
	{
		current_object->screen_x = 0;
		object_cursor->screen_x = 0;
	}
}
