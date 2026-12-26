/**
 *    Name:        scenes/map.c
 *    Description: the map screen between stages (game mode 4): the wipe, the island map, the trail, the markers, Eggman
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

#define MARKERS 7    /* numbered markers */
#define NUMBER_BADGES MARKERS    /* the first of as many number badges, after them in map_marker_layouts */

/* run_map_screen's map_screen_step */
#define MAP_ICON_MIRRORED 0x2u    /* in the map screen's timer: two frames of every four */

enum map_screen_phase
{
	SCREEN_WIPE_IN,
	SCREEN_FADE,
	SCREEN_START_INTRO,
	SCREEN_RUNNING,    /* to 5, while the map's objects run */
	SCREEN_WIPE_IN_AGAIN = 6
};

/* map_intro_update's steps */
enum map_intro_phase
{
	INTRO_START,
	INTRO_UNUSED,
	INTRO_AIM,
	INTRO_FLY,
	INTRO_LOAD,
	INTRO_SHOW,
	INTRO_FADE_IN,
	INTRO_END,
	INTRO_START_2
};

/* map_screen_update's steps */
enum map_icon_phase
{
	ICON_START,
	ICON_WAIT,
	ICON_MARKERS,
	ICON_TRAIL,
	ICON_FLIP,
	ICON_WIPE_OUT,
	ICON_WIPE_WAIT,
	ICON_AIM,
	ICON_FLY,
	ICON_WIPE_NEXT,
	ICON_HOLD,
	ICON_WIPE_END,
	ICON_START_2
};

/* map_eggman_update's steps */
enum map_eggman_phase
{
	EGGMAN_APPEAR,
	EGGMAN_BEFORE,
	EGGMAN_GESTURES,
	EGGMAN_POSE,
	EGGMAN_APPEAR_2
};

/* the speed, in 16.16, that takes from to 'to' in 60 frames */
static int32_t flight_step(int to, int16_t from)
{
	return (int32_t)((uint32_t)(to - (uint16_t)from) << 16) / 60;
}

/* the mixer's blend bit on all the layers */
static void blend_map_layers(void)
{
	game->mixer_text_blend |= 0x4000u;
	game->mixer_ground_layer_blend |= 0x4000u;
	game->mixer_middle_layer_blend |= 0x4000u;
	game->mixer_front_layer_blend |= 0x4000u;
	game->mixer_far_layer_blend |= 0x4000u;
	game->mixer_bitmap_blend |= 0x4000u;
}

/* Game mode 4, the map screen, by map_screen_step: the window wipe in around the stage
   (map_wipe_in_windows), the fade, then map_intro_update is spawned and the step waits while the map's
   objects run. Its caller (game_mode_map) starts the next stage at step 5. */
void run_map_screen(void)
{
	const struct wipe_window *windows = map_wipe_in_windows;
	struct object *intro = NULL;

	switch (game->map_screen_step)
	{
	case SCREEN_WIPE_IN:
	case SCREEN_WIPE_IN_AGAIN:
		break;
	case SCREEN_FADE:
		update_fade();
		if (game->fade_kind < 0)
			game->map_screen_step++;
		return;
	case SCREEN_START_INTRO:
		intro = allocate_object_outside_loop();
		if (intro != NULL)
		{
			intro->handler = map_intro_update;
			intro->map_screen.timer = 0;
			intro->animation_frame = INTRO_START;
			intro->map_screen.base_x = game->window_wipe_left;
			intro->map_screen.base_y = game->window_wipe_top;
			intro->map_screen.step_x = 0;
			intro->map_screen.step_y = 0;
			intro->map_screen.offset_x = 0;
			intro->map_screen.offset_y = 0;
			game->map_screen_step++;
		}
		return;
	case SCREEN_RUNNING:
	case SCREEN_RUNNING + 1:
	case SCREEN_RUNNING + 2:
		return;
	}
	blend_map_layers();
	game->mixer_sprite_control |= 0x8000u;
	game->fade_kind = FADE_TO_BLACK;
	game->fade_speed = 1;
	game->window_wipe_closing = 0;
	start_window_wipe(&windows[game->stage]);
	game->map_screen_step++;
}

/* Unused: a step of run_map_screen that its jump table does not list: update_screen_wipe until the four
   edges are done (all four in place), then map_screen_step + 1. */
void run_map_screen_wait_for_wipe(void)
{
	if (update_screen_wipe())
		game->map_screen_step++;
}

/* Loads the island map (map_monitor_script) and Eggman's head (map_eggman_head_script) and starts the
   fade. */
static void load_island_map(void)
{

	video_display_off();
	game->display_off_frames = 2;
	game->ground_layer_scroll_x_int = 0;
	game->ground_layer_scroll_y_int = 0;
	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP);
	video_backdrop_colour(0);
	video_mode_clear(VIDEO_MODE_TILE_BANK);
	game->vblank_copies_pending = 0;
	game->vblank_copy_count = 0;
	load_palette_list(tile_bank_0_palette_list);
	run_layer_script(map_monitor_script);
	game->front_layer_scroll_x = 0;
	game->front_layer_scroll_y = 0;
	run_layer_script(map_eggman_head_script);
	game->ground_layer_pages[0] = 0x101;
	game->ground_layer_pages[1] = 0x101;
	game->front_layer_pages[0] = 0;
	game->front_layer_pages[1] = 0;
	game->fade_kind = FADE_FROM_BLACK;
	game->fade_speed = 1;
	game->fade_step = FADE_STEP_SET_UP;
	current_object->animation_frame++;
	game->mixer_ground_layer_blend |= 0x4000u;
	game->mixer_far_layer_blend |= 0x4000u;
	update_fade();
}

/* The fade in over the markers; once done, map_screen_update takes over with the icon where the flight
   left it. */
static void fade_in_markers(void)
{
	struct object *screen = NULL;

	update_fade();
	if (game->color_offset_red != 63)
	{
		draw_map_markers_and_trail();
		return;
	}
	screen = allocate_object_outside_loop();
	if (screen == NULL)
		return;
	game->mixer_ground_layer_blend &= 0xBFFF;
	game->mixer_middle_layer_blend &= 0xBFFF;
	screen->handler = map_screen_update;
	screen->map_screen.base_x = (current_object->map_screen.offset_x >> 16) + current_object->map_screen.base_x;
	screen->map_screen.base_y = (current_object->map_screen.offset_y >> 16) + current_object->map_screen.base_y;
	screen->sprite_frame = game->map_stage_icon;
	screen->sprite_palette = 0x6B0u;
	screen->sprite_scale = 0x100;
	screen->sprite_layer = 1;
	screen->screen_x = 32;
	screen->screen_y = 16;
	screen->sprite_flags = SPRITE_ANCHOR_HANGING | 0x100u;
	screen->animation_frame = ICON_START;
	screen->map_screen.timer = 0;
	/* the original leaves these out, and a stage without a trail starts none here: its dot stays off the screen. The
	   blink of the stage's badge and the icon's flip start at what the last object there had as the high part of
	   its floor's height */
	screen->map_screen.trail_done = stage_map_trails[game->stage] == NULL ? -1 : 0;
	screen->map_screen.offset_y = 0x7D600000;
	screen->map_screen.marker_blink_count = (uint8_t)(screen->floor_z_int >> 8);
	screen->map_screen.blink_phase = (int8_t)(screen->previous_floor_z_int >> 8);
	current_object->animation_frame++;
	draw_map_stage_markers();
	draw_map_trail_dot();
}

/* The map screen's first object, by animation_frame. INTRO_START goes straight to INTRO_LOAD, so the
   flight of the stage's icon (stage_map_icons) to the corner never runs. */
void map_intro_update(void)
{
	switch (current_object->animation_frame)
	{
	case INTRO_START:
	case INTRO_START_2:
		current_object->animation_frame += INTRO_LOAD - INTRO_START;
		current_object->map_screen.timer++;
		if (current_object->map_screen.timer >= 30)
			game->map_screen_active = 0xFF;
		return;
	case INTRO_UNUSED:
		current_object->animation_frame++;
		return;
	case INTRO_AIM:
		current_object->map_screen.step_x = flight_step(32, current_object->map_screen.base_x);
		current_object->map_screen.step_y = flight_step(16, current_object->map_screen.base_y);
		current_object->map_screen.timer = 60;
		video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP);
		video_backdrop_colour(0);
		current_object->animation_frame++;
		game->map_stage_icon = stage_map_icons[game->stage];
		return;
	case INTRO_FLY:
		move_map_stage_icon();
		return;
	case INTRO_LOAD:
		load_island_map();
		return;
	case INTRO_SHOW:
		video_planes_hide(VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
		video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_2);
		current_object->animation_frame++;
		return;
	case INTRO_FADE_IN:
		fade_in_markers();
		return;
	case INTRO_END:
		delete_current_object();
		return;
	}
}

/* the stage's icon, every other call sprite 0x6538 in its place */
static void set_blinking_stage_icon(void)
{
	current_object->sprite_frame = game->map_stage_icon;
	current_object->map_screen.blink_phase++;
	current_object->map_screen.blink_phase &= 1;
	if (current_object->map_screen.blink_phase == 0)
		current_object->sprite_frame = 0x6538u;
}

/* queues the current object's frame as the stage's icon at x, y */
static void queue_stage_icon(uint16_t palette, int16_t x, int16_t y)
{
	current_object->sprite_palette = palette;
	current_object->sprite_scale = 0x100;
	current_object->sprite_layer = 1u;
	current_object->screen_x = x;
	current_object->screen_y = y;
	current_object->sprite_flags = SPRITE_ANCHOR_HANGING | 0x100u;
	queue_sprite_in_layer();
}

/* The stage icon's flight: offset + step each frame, timer - 1 (the caller's animation_frame + 1 at 0),
   drawn at base + offset blinking with sprite 0x6538 every other frame (palette 0x6B0, layer 1). At
   48,16 it stays put and only blinks. */
void move_map_stage_icon(void)
{
	uint16_t icon_x = (current_object->map_screen.offset_x >> 16) + current_object->map_screen.base_x;
	uint16_t icon_y = (current_object->map_screen.offset_y >> 16) + current_object->map_screen.base_y;

	if (icon_x != 48 || icon_y != 16)
	{
		current_object->map_screen.timer--;
		if (current_object->map_screen.timer == 0)
			current_object->animation_frame++;
		current_object->map_screen.offset_x += current_object->map_screen.step_x;
		current_object->map_screen.offset_y += current_object->map_screen.step_y;
		icon_x = (current_object->map_screen.offset_x >> 16) + current_object->map_screen.base_x;
		icon_y = (current_object->map_screen.offset_y >> 16) + current_object->map_screen.base_y;
	}
	set_blinking_stage_icon();
	queue_stage_icon(0x6B0u, icon_x, icon_y);
}

/* draw_map_stage_markers, then start_map_trail and draw_map_trail_dot: the markers with the trail's
   first dot, the trail starting over at every call (map_intro_update's fade-in). */
void draw_map_markers_and_trail(void)
{
	draw_map_stage_markers();
	start_map_trail();
	draw_map_trail_dot();
}

/* map_screen_update's icon while the trail is shown: sprite 0x65C8, palette 0x6C0 at 32,16, layer 0,
   flipping: blink_phase cycles 0-2; mirrored while its flags say so, else upside down
   on two of the three phases. */
static void draw_flipping_icon(void)
{
	current_object->sprite_frame = 0x65C8u;
	current_object->sprite_palette = 0x6C0u;
	current_object->screen_x = 32;
	current_object->screen_y = 16;
	current_object->sprite_layer = 0u;
	current_object->sprite_flags = SPRITE_ANCHOR_HANGING | 0x100u;
	current_object->map_screen.blink_phase++;
	if (current_object->map_screen.blink_phase >= 3)
		current_object->map_screen.blink_phase = 0;
	if (((uint16_t)current_object->map_screen.timer & MAP_ICON_MIRRORED) != 0)
		current_object->sprite_flags |= SPRITE_FLIP_X;
	else if ((current_object->map_screen.blink_phase & 2) != 0)
		current_object->sprite_flags |= SPRITE_FLIP_Y;
	queue_sprite_in_layer();
}

/* Unused: the flipping icon alone at full size, timer counting down. */
void map_screen_draw_flipping_icon(void)
{
	current_object->sprite_scale = 0x100;
	current_object->map_screen.timer--;
	draw_flipping_icon();
}

/* The stage's icon back in the corner, and the wipe out of the map. */
static void wipe_out_of_map(void)
{
	const struct wipe_window *windows = map_wipe_out_windows;

	game->map_stage_icon = next_stage_map_icons[game->stage];
	game->window_wipe_closing = 0;
	start_window_wipe(&windows[game->stage]);
	current_object->map_screen.base_x = 32;
	current_object->map_screen.base_y = 16;
	set_blinking_stage_icon();
	queue_stage_icon(0x1130u, current_object->map_screen.base_x, current_object->map_screen.base_y);
	current_object->animation_frame++;
	current_object->map_screen.timer = 60;
}

/* 60 frames, then until the wipe is done. */
static void wait_for_map_wipe(void)
{
	if (current_object->map_screen.timer != 0)
		current_object->map_screen.timer--;
	else if (update_screen_wipe())
	{
		current_object->animation_frame++;
		game->map_screen_step++;
		current_object->map_screen.timer--;
	}
	set_blinking_stage_icon();
	queue_stage_icon(0x6B0u, current_object->map_screen.base_x, current_object->map_screen.base_y);
}

/* The next stage's icon sets off for its marker (map_stage_positions). */
static void aim_at_next_marker(void)
{
	const struct map_icon_position *positions = map_stage_positions;
	static const struct map_icon_position NO_MARKER = { 0xF300u, 0xFF02u };    /* past the table: far off the screen, which it crosses as the places wrap round */
	const uint8_t marker = stage_map_markers[game->stage];
	const struct map_icon_position *target = marker != 0xFFu ? &positions[marker] : &NO_MARKER;

	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP);
	set_blinking_stage_icon();
	queue_stage_icon(0x6B0u, current_object->map_screen.base_x, current_object->map_screen.base_y);
	current_object->map_screen.target_x = target->x;
	current_object->map_screen.target_y = target->y;
	current_object->map_screen.step_x = flight_step(target->x, current_object->map_screen.base_x);
	current_object->map_screen.step_y = flight_step(target->y, current_object->map_screen.base_y);
	current_object->map_screen.timer = 60;
	current_object->animation_frame++;
}

/* The last wipe, to the next stage. */
static void wipe_to_next_stage(void)
{
	const struct wipe_window *windows = map_wipe_next_windows;

	game->window_wipe_closing = 1;
	start_window_wipe(&windows[game->stage]);
	video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_BITMAP);
	current_object->sprite_frame = game->map_stage_icon;
	current_object->map_screen.blink_phase++;
	current_object->map_screen.blink_phase &= 1;
	/* the marker's count, not blink_phase as elsewhere */
	if ((uint8_t)current_object->map_screen.marker_blink_count == 0)
		current_object->sprite_frame = 0x6538u;
	queue_stage_icon(0x6B0u, current_object->map_screen.target_x, current_object->map_screen.target_y);
	current_object->animation_frame++;
	game->map_screen_step = 5;
}

/* map_eggman_update starts beside the icon; with no object free it is tried again next frame. */
static void spawn_map_eggman(void)
{
	struct object *eggman = allocate_object_outside_loop();

	if (eggman == NULL)
		return;
	eggman->handler = map_eggman_update;
	eggman->animation_frame = EGGMAN_APPEAR;
	eggman->map_eggman.sound_step = 0;
	current_object->animation_frame++;
	current_object->map_screen.timer = 1;
}

/* The markers and the trail so far, until the wait is over: the next leg of the trail starts. */
static void wait_with_markers(void)
{
	draw_map_markers_and_trail();
	object_cursor->map_screen.timer--;
	if (object_cursor->map_screen.timer <= 0)
	{
		object_cursor->map_screen.timer = 300;
		object_cursor->map_screen.blink_frames = 340;
		object_cursor->animation_frame++;
		start_map_trail();
	}
}

/* The trail grows while the stage's name blinks; 40 more frames of flipping icon follow. */
static void follow_map_trail(void)
{
	draw_map_stage_markers();
	draw_map_trail_dot();
	if (current_object->map_screen.blink_frames != 0 && current_object->map_screen.trail_done < 0)
	{
		blink_current_map_marker();
		current_object->map_screen.blink_frames--;
		if (current_object->map_screen.blink_frames <= 0)
		{
			current_object->map_screen.timer = 40;
			current_object->animation_frame++;
		}
	}
}

/* The icon flips in place, then the trail starts again. */
static void flip_map_icon(void)
{
	current_object->map_screen.timer--;
	if (current_object->map_screen.timer == 0)
	{
		current_object->map_screen.timer = 300;
		current_object->map_screen.blink_frames = 340;
		current_object->animation_frame++;
		start_map_trail();
	}
	draw_flipping_icon();
}

/* The map's icon, by animation_frame: spawns map_eggman_update; the markers; the trail to the next
   stage while the stage name blinks; the icon flipping 40 frames; a wipe (map_screen_step + 1); the next
   stage's icon flying to its marker; the last wipe, map_screen_step = 5, then ICON_HOLD for good
   (ICON_WIPE_END is never reached). */
void map_screen_update(void)
{
	switch (current_object->animation_frame)
	{
	case ICON_START:
	case ICON_START_2:
		spawn_map_eggman();
		return;
	case ICON_WAIT:
		current_object->map_screen.timer--;
		if ((uint8_t)current_object->map_screen.timer == 0)
		{
			current_object->map_screen.timer = 100;
			current_object->animation_frame++;
		}
		current_object->map_screen.blink_phase++;
		current_object->map_screen.blink_phase &= 1;
		draw_map_markers_and_trail();
		return;
	case ICON_MARKERS:
		wait_with_markers();
		return;
	case ICON_TRAIL:
		follow_map_trail();
		return;
	case ICON_FLIP:
		flip_map_icon();
		return;
	case ICON_WIPE_OUT:
		wipe_out_of_map();
		return;
	case ICON_WIPE_WAIT:
		wait_for_map_wipe();
		return;
	case ICON_AIM:
		aim_at_next_marker();
		return;
	case ICON_FLY:
		move_map_stage_icon();
		return;
	case ICON_WIPE_NEXT:
		wipe_to_next_stage();
		return;
	case ICON_HOLD:
		return;
	case ICON_WIPE_END:
		if (update_screen_wipe())
			delete_current_object();
		return;
	}
}

/* Eggman's wait before the gestures: at its end his hands appear (map_eggman_hands_update). */
static void start_map_eggman_gestures(void)
{
	struct object *hands = allocate_object_outside_loop();

	if (hands == NULL)
		return;
	hands->handler = map_eggman_hands_update;
	hands->map_eggman_hands.timer = 240;
	hands->map_eggman_hands.frame_step = 0;
	current_object->animation_frame++;
	video_planes_hide(VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
	current_object->map_eggman.timer = 390;
	current_object->map_eggman.pose = 0;
	current_object->map_eggman.gesture_list = map_eggman_gesture_frames;
	current_object->map_eggman.unused_step = 0;
}

/* The gestures of map_eggman_gesture_frames, one every 4 frames (pose is the place in the list), a hit
   sound for gesture 7; past the list's end (negative) the last pose stays. */
static void gesture_map_eggman(void)
{
	int16_t gesture = 0;

	for (;;)
	{
		if ((uint8_t)current_object->map_eggman.gesture_list[current_object->map_eggman.pose] == 7)
			queue_sound(SOUND_HIT);
		gesture = current_object->map_eggman.gesture_list[current_object->map_eggman.pose];
		if (gesture >= 0)
			break;
		current_object->map_eggman.pose--;
	}
	current_object->sprite_frame = (gesture - 1) * 8 + 0x5760;
	draw_map_eggman();
	if ((current_object->map_eggman.timer & 3) == 3)
	{
		current_object->map_eggman.pose++;
		current_object->map_eggman.unused_step++;
		if (current_object->map_eggman.unused_step == 7)
			current_object->map_eggman.unused_step = 0;
	}
}

/* The last pose, held (stage_map_sounds_2), then a loop (stage_map_sounds_3); gone at map_screen_step
   4. In stage 9 the count that would stop the voices only reaches 1. */
static void pose_map_eggman(void)
{
	if (game->map_screen_step == 4)
	{
		delete_current_object();
		return;
	}
	current_object->map_eggman.timer--;
	current_object->sprite_frame = 0x57C8 + current_object->map_eggman.pose * 8;
	if (current_object->map_eggman.timer == 0)
	{
		current_object->map_eggman.pose++;
		current_object->map_eggman.timer = 3;
		if ((int8_t)current_object->map_eggman.pose < 4)
		{
			draw_map_eggman();
			return;
		}
	}
	if (current_object->map_eggman.hold_frames != 0)
	{
		if (current_object->map_eggman.sound_step == 0)
		{
			current_object->map_eggman.sound_step = 1;
			queue_sound(stage_map_sounds_2[game->stage]);
		}
		current_object->map_eggman.pose = 3;
		current_object->map_eggman.hold_frames--;
		draw_map_eggman();
		return;
	}
	if (current_object->map_eggman.sound_step == 1)
	{
		current_object->map_eggman.sound_step = 2;
		queue_sound(stage_map_sounds_3[game->stage]);
		if (game->stage == 9)
		{
			game->map_stage_09_sound_count++;
			if ((int8_t)game->map_stage_09_sound_count >= 90)
			{
				game->map_stage_09_sound_count = 90;
				queue_sound(SOUND_STOP_VOICES);
			}
		}
	}
	if (current_object->map_eggman.pose > 5)
	{
		current_object->map_eggman.pose = 4;
		current_object->map_eggman.timer = 5;
	}
	draw_map_eggman();
}

/* Eggman on the map (from behind): stage_map_sounds_1; after 60 frames his hands and 390 frames of
   gestures; then the last pose. */
void map_eggman_update(void)
{
	switch (current_object->animation_frame)
	{
	case EGGMAN_APPEAR:
	case EGGMAN_APPEAR_2:
		current_object->sprite_frame = 0x5760u;
		draw_map_eggman();
		current_object->map_eggman.timer = 60;
		current_object->animation_frame++;
		game->map_stage_09_sound_count = 0;
		queue_sound(stage_map_sounds_1[game->stage]);
		return;
	case EGGMAN_BEFORE:
		if (--current_object->map_eggman.timer == 0)
			start_map_eggman_gestures();
		current_object->sprite_frame = 0x5760u;
		draw_map_eggman();
		return;
	case EGGMAN_GESTURES:
		current_object->map_eggman.timer--;
		if (current_object->map_eggman.timer == 0)
		{
			current_object->animation_frame++;
			current_object->map_eggman.pose = 0;
			current_object->map_eggman.timer = 3;
			current_object->map_eggman.hold_frames = 80;
		}
		gesture_map_eggman();
		return;
	case EGGMAN_POSE:
		pose_map_eggman();
		return;
	}
}

/* Eggman's hands on the map: for timer (240) frames, sprite 0x5798 + 8 * frame_step (0-5, a step every
   4 frames), palette 0x690, layer 0, at 183,155; then the object stays without drawing. */
void map_eggman_hands_update(void)
{
	if (current_object->map_eggman_hands.timer == 0)
		return;
	current_object->map_eggman_hands.timer--;
	current_object->sprite_frame = current_object->map_eggman_hands.frame_step * 8 + 0x5798;
	current_object->sprite_palette = 0x690u;
	current_object->sprite_scale = 0x100;
	current_object->sprite_layer = 0;
	current_object->screen_x = 183;
	current_object->screen_y = 155;
	current_object->sprite_flags = 7;
	queue_sprite_in_layer();
	if ((current_object->map_eggman_hands.timer & 3) == 3)
	{
		current_object->kind++;
		current_object->map_eggman_hands.frame_step++;
		if (current_object->map_eggman_hands.frame_step == 6)
			current_object->map_eggman_hands.frame_step = 0;
	}
}

/* Unused: sprite 0x5760 (the pose before the gestures), then draw_map_eggman. */
void map_eggman_draw_plain(void)
{
	current_object->sprite_frame = 0x5760u;
	draw_map_eggman();
}

/* Queues the map's Eggman with the sprite_frame it was given: palette 0x680, full size, layer 1, at
   183,223. */
void draw_map_eggman(void)
{
	current_object->sprite_palette = 0x680u;
	current_object->sprite_scale = 0x100;
	current_object->sprite_layer = 1u;
	current_object->screen_x = 183;
	current_object->screen_y = 223;
	current_object->sprite_flags = 0x107u;
	queue_sprite_in_layer();
}

/* Starts the trail of stage_map_trails[stage] on the current object: the frames per segment, then
   next_map_trail_segment from its first point. A stage without a trail only sets trail_done. */
void start_map_trail(void)
{
	const struct map_trail *trail = stage_map_trails[game->stage];

	current_object->map_screen.trail_done = trail == NULL ? -1 : 0;
	if (trail == NULL)
	{
		/* its dot stays off the screen */
		current_object->map_screen.base_x = -0xB80;
		current_object->map_screen.base_y = -0x1000;
		current_object->map_screen.offset_x = 0;
		current_object->map_screen.offset_y = 0;
		return;
	}
	current_object->map_screen.segment_frames = trail->segment_frames;
	current_object->map_screen.segment_timer = trail->segment_frames;
	next_map_trail_segment(trail->points);
}

/* a segment's step a frame, in 16.16, from one coordinate to the other */
static uint32_t trail_step(int16_t from, int16_t to, uint32_t frames)
{
	return divide_s32((uint32_t)((uint16_t)from - (uint16_t)to) << 16, frames);
}

/* Starts the trail's next segment, from the point at trail_point to the one after it (next_trail_point):
   base = start, target = end, steps = (base - target) / segment_frames, offsets 0. A negative end x is
   the trail's end: trail_done = -1. */
void next_map_trail_segment(const struct screen_point *trail_point)
{
	const struct screen_point *end = trail_point + 1;
	uint32_t segment_frames = 0;

	current_object->map_screen.next_trail_point = end;
	if (end->x < 0)
	{
		current_object->map_screen.trail_done = -1;
		return;
	}
	current_object->map_screen.base_x = trail_point->x;
	current_object->map_screen.base_y = trail_point->y;
	current_object->map_screen.target_x = end->x;
	current_object->map_screen.target_y = end->y;
	segment_frames = current_object->map_screen.segment_frames;
	current_object->map_screen.step_x = trail_step(current_object->map_screen.base_x, current_object->map_screen.target_x, segment_frames);
	current_object->map_screen.step_y = trail_step(current_object->map_screen.base_y, current_object->map_screen.target_y, segment_frames);
	current_object->map_screen.offset_x = 0;
	current_object->map_screen.offset_y = 0;
}

/* Draws the trail's dot for object_cursor at base + offset, moving it one step along the segment while
   trail_done is clear (sprite 0x64E0, palette 0x660, layer 1, through a piece taken and freed
   again); when segment_timer runs out, the next segment (next_map_trail_segment). */
void draw_map_trail_dot(void)
{
	struct object *dot = allocate_piece();

	current_object = dot;
	game->screen_sprite_block = dot;
	if (object_cursor->map_screen.trail_done >= 0)
	{
		object_cursor->map_screen.offset_x = (uint32_t)object_cursor->map_screen.offset_x - object_cursor->map_screen.step_x;
		object_cursor->map_screen.offset_y = (uint32_t)object_cursor->map_screen.offset_y - object_cursor->map_screen.step_y;
	}
	current_object->screen_x = (object_cursor->map_screen.offset_x >> 16) + object_cursor->map_screen.base_x;
	current_object->screen_y = (object_cursor->map_screen.offset_y >> 16) + object_cursor->map_screen.base_y;
	current_object->sprite_layer = 1;
	current_object->sprite_scale = 0x100;
	current_object->sprite_flags = 0;
	current_object->sprite_frame = 0x64E0u;
	current_object->sprite_palette = 0x660u;
	queue_sprite_in_layer();
	current_object = object_cursor;
	free_piece(game->screen_sprite_block);
	if (object_cursor->map_screen.trail_done >= 0)
	{
		object_cursor->map_screen.segment_timer--;
		if ((uint8_t)object_cursor->map_screen.segment_timer == 0)
		{
			object_cursor->map_screen.segment_timer = object_cursor->map_screen.segment_frames;
			next_map_trail_segment(object_cursor->map_screen.next_trail_point);
		}
	}
}

/* Draws the map's 7 markers and their number badges (map_marker_layouts) from the markers' sprite
   blocks: those before stage_map_markers[stage] - 1 in cleared_palette, that one too once
   object_cursor's trail is done, when the stage's badge blinks every 8
   frames. Nothing for a stage with no marker. A marker blinked off takes no block: the next one is
   written over it. */
void draw_map_stage_markers(void)
{
	const struct map_marker_layout *layout = map_marker_layouts;
	int8_t current_from_end = 0, current_marker = 0;
	int pass, markers_left, drawn = 0;

	current_object = &game->map_marker_blocks[drawn];
	current_marker = stage_map_markers[game->stage];
	if (current_marker < 0)
		return;
	for (pass = 0; pass < 2; pass++)
	{
		current_from_end = MARKERS - current_marker;
		for (markers_left = MARKERS; markers_left != 0; markers_left--, layout++)
		{
			bool shown = true;

			current_object->sprite_flags = SPRITE_ANCHOR_HANGING;
			current_object->sprite_scale = 0x100;
			current_object->sprite_layer = layout->sprite_layer;
			current_object->screen_x = layout->screen_x;
			current_object->screen_y = layout->screen_y;
			current_object->sprite_frame = layout->sprite_frame;
			current_object->sprite_palette = layout->sprite_palette;
			if (current_from_end < markers_left && (current_from_end + 1 != markers_left || object_cursor->map_screen.trail_done < 0))
				current_object->sprite_palette = layout->cleared_palette;
			if (object_cursor->map_screen.trail_done < 0
			    && current_object->sprite_frame == map_marker_layouts[NUMBER_BADGES + current_marker].sprite_frame)
			{
				object_cursor->map_screen.marker_blink_count++;
				shown = (object_cursor->map_screen.marker_blink_count & 8) != 0;
			}
			if (shown)
			{
				queue_sprite_in_layer();
				current_object = &game->map_marker_blocks[++drawn];
			}
		}
	}
	current_object = object_cursor;
}

/* While step_timer (the map screen's timer) counts down, draws the stage's name over its marker (its
   blink sprite for stage_map_markers[stage]: layer, x, y, sprite, palette) on the frames its bit 3 is
   set, so it blinks every 8 frames. */
void blink_current_map_marker(void)
{
	const struct map_marker_blink *names = map_marker_blink_sprites;
	const struct map_marker_blink *name = NULL;
	int8_t current_marker = 0;

	if (current_object->map_screen.step_timer == 0)
		return;
	current_object->map_screen.step_timer--;
	if ((current_object->map_screen.step_timer & 8) == 0)
		return;
	current_marker = stage_map_markers[game->stage];
	if (current_marker < 0)
		return;
	name = &names[current_marker];
	current_object->sprite_scale = 0x100;
	current_object->sprite_flags = SPRITE_ANCHOR_HANGING;
	current_object->sprite_layer = name->sprite_layer;
	current_object->screen_x = name->screen_x;
	current_object->screen_y = name->screen_y;
	current_object->sprite_frame = name->sprite_frame;
	current_object->sprite_palette = name->sprite_palette;
	queue_sprite_in_layer();
}

/* A bug of the original, kept: where it means a default of 0 it takes two numbers out of its own code. */
#define WINDOW_WIPE_DEFAULT_LEFT 0x211B
#define WINDOW_WIPE_DEFAULT_TOP  0x221B

/* Starts a window wipe: the bitmap layer as a black frame whose window moves from the screen's edges to
   the record's (left, top, right = left + 256, bottom = top + 128, kept on the screen) over its frames,
   or out from it with window_wipe_closing (update_screen_wipe). */
void start_window_wipe(const struct wipe_window *record)
{
	int16_t left = 0, right = 0, top = 0, bottom = 0;
	uint32_t frames = 0, bottom_speed = 0;

	video_pages_fill(0x38, 0x38, 0x1111);
	video_mode_clear(VIDEO_MODE_BITMAP_8BPP);
	video_planes_hide(VIDEO_PLANE_BITMAP);
	video_planes_hide(VIDEO_WINDOWS_BITMAP);
	video_planes_hide(VIDEO_OUTSIDE_BITMAP);
	video_scroll_bitmap_x(0);
	video_scroll_bitmap_y(224);
	video_plane_no_priority(VIDEO_PLANE_BITMAP);
	video_plane_mixing(VIDEO_PLANE_BITMAP, VIDEO_MIXING(0xFu, 2u, 0u));
	left = record->left;
	top = record->top;
	frames = record->frames;
	bottom = top + 128;
	right = left + 256;
	if (right >= 320)
		right = 320;
	if (bottom >= 224)
		bottom = 224;
	if (left <= 0)
		left = WINDOW_WIPE_DEFAULT_LEFT;
	if (top <= 0)
		top = WINDOW_WIPE_DEFAULT_TOP;
	game->window_wipe_left = left;
	game->window_wipe_top = top;
	game->window_wipe_right = right;
	game->window_wipe_bottom = bottom;
	game->window_wipe_frames = frames;
	bottom_speed = divide_s32((uint32_t)(224 - bottom) << 16, frames);
	game->window_wipe_left_speed = divide_s32((uint32_t)left << 16, frames);
	game->window_wipe_right_speed = divide_s32((uint32_t)(320 - right) << 16, frames);
	game->window_wipe_top_speed = divide_s32((uint32_t)top << 16, frames);
	game->window_wipe_bottom_speed = bottom_speed;
	game->window_wipe_left_edge = 0;
	game->window_wipe_right_edge = 320 << 16;
	game->window_wipe_top_edge = 0;
	game->window_wipe_bottom_edge = 224 << 16;
	if (game->window_wipe_closing != 0)
	{
		/* from the record's window out to the screen's edges */
		game->window_wipe_left_edge = (uint32_t)game->window_wipe_left << 16;
		game->window_wipe_right_edge = (uint32_t)game->window_wipe_right << 16;
		game->window_wipe_top_edge = (uint32_t)game->window_wipe_top << 16;
		game->window_wipe_bottom_edge = (uint32_t)game->window_wipe_bottom << 16;
		game->window_wipe_left_speed = -game->window_wipe_left_speed;
		game->window_wipe_right_speed = -game->window_wipe_right_speed;
		game->window_wipe_top_speed = -game->window_wipe_top_speed;
		game->window_wipe_bottom_speed = -game->window_wipe_bottom_speed;
	}
	update_screen_wipe();
	video_planes_show(VIDEO_PLANE_BITMAP);
}

/* Stops the edges of a closing wipe at the screen's edges. A bit of the result per edge that is there. */
static uint8_t stop_wipe_at_screen(int16_t *left, int16_t *right, int16_t *top, int16_t *bottom)
{
	uint8_t edges_done = 0;

	if (*left <= 0)
	{
		edges_done |= 1;
		*left = 0;
		game->window_wipe_left_edge = 0;
	}
	if (*right >= 319)
	{
		edges_done |= 2;
		*right = 319;
		game->window_wipe_right_edge = 319 << 16;
	}
	if (*top <= 0)
	{
		edges_done |= 8;
		*top = 0;
		game->window_wipe_top_edge = 0;
	}
	if (*bottom >= 224)
	{
		edges_done |= 4;
		*bottom = 223;
		game->window_wipe_bottom_edge = 223 << 16;
	}
	return edges_done;
}

/* Stops the edges of an opening wipe at the record's window; the bits of top and bottom are the other way
   round from stop_wipe_at_screen's. */
static uint8_t stop_wipe_at_window(int16_t *left, int16_t *right, int16_t *top, int16_t *bottom)
{
	uint8_t edges_done = 0;

	if ((int16_t)game->window_wipe_left <= *left)
	{
		edges_done |= 1;
		*left = game->window_wipe_left;
		game->window_wipe_left_edge = (uint32_t)game->window_wipe_left << 16;
	}
	if (*right <= (int16_t)game->window_wipe_right)
	{
		edges_done |= 2;
		*right = game->window_wipe_right;
		game->window_wipe_right_edge = (uint32_t)game->window_wipe_right << 16;
	}
	if ((int16_t)game->window_wipe_top <= *top)
	{
		edges_done |= 4;
		*top = game->window_wipe_top;
		game->window_wipe_top_edge = (uint32_t)game->window_wipe_top << 16;
	}
	if (*bottom <= (int16_t)game->window_wipe_bottom)
	{
		edges_done |= 8;
		*bottom = game->window_wipe_bottom;
		game->window_wipe_bottom_edge = (uint32_t)game->window_wipe_bottom << 16;
	}
	return edges_done;
}

/* Moves the wipe's four window edges by their speeds and stops each at its end (the record's window, or
   the screen's edges with window_wipe_closing), writing them to the bitmap layer's clip window. Returns
   true once all four have arrived. */
bool update_screen_wipe(void)
{
	uint8_t edges_done = 0;    /* a bit per edge that has arrived */
	int16_t left = 0, right = 0, top = 0, bottom = 0;

	video_planes_show(VIDEO_PLANE_TEXT | VIDEO_PLANE_BITMAP | VIDEO_OUTSIDE_PLANE_0 | VIDEO_OUTSIDE_PLANE_1);
	game->window_wipe_left_edge += game->window_wipe_left_speed;
	game->window_wipe_right_edge -= game->window_wipe_right_speed;
	game->window_wipe_top_edge += game->window_wipe_top_speed;
	game->window_wipe_bottom_edge -= game->window_wipe_bottom_speed;
	left = game->window_wipe_left_edge >> 16;
	right = game->window_wipe_right_edge >> 16;
	top = game->window_wipe_top_edge >> 16;
	bottom = game->window_wipe_bottom_edge >> 16;
	if ((game->window_wipe_closing & 1) != 0)
		edges_done = stop_wipe_at_screen(&left, &right, &top, &bottom);
	else
		edges_done = stop_wipe_at_window(&left, &right, &top, &bottom);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_LEFT, left);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_TOP, top);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_RIGHT, right);
	video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_BOTTOM, bottom);
	return edges_done == 0xF;
}
