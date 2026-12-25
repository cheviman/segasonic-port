/**
 *    Name:        stage/events.c
 *    Description: the scripted game modes run_game_mode jumps into and what they spawn: platforms, rocks, lightning, message boxes, the escape alarm and countdown
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

#define ROCK_AT_REST 0x400u    /* object->flags of a falling rock: it lies still */
#define GEYSER_STARTED 0x4u    /* object->flags of the geyser's top */

/* Stage 11's escape alarm: on its first frame blends the four tilemap layers and the bitmap layer (and sets the same bit
   in escape_alarm_stray_flags, which nothing reads), colour offsets red 0, blue and green 64; then
   every 2 frames blue and green swing between 40 and 63, a sound at each end. Removed when
   escape_seconds is 0. */
void escape_alarm_flash(void)
{
	if (game->escape_seconds == 0u)
	{
		delete_current_object();
		return;
	}
	if (current_object->escape_alarm_flash.started == 0u)
	{
		game->mixer_ground_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_middle_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_front_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_far_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_bitmap_blend |= MIXER_LAYER_BLENDED;
		game->escape_alarm_stray_flags |= MIXER_LAYER_BLENDED;
		game->color_offset_red = 0u;
		game->color_offset_blue = 64u;
		game->color_offset_green = 64u;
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
		if (game->color_offset_blue == 63u)
		{
			current_object->escape_alarm_flash.counting_up = 0u;
			play_sound(SOUND_ALARM);
		}
	}
	else
	{
		game->color_offset_blue--;
		game->color_offset_green--;
		if (game->color_offset_blue == 40u)
		{
			current_object->escape_alarm_flash.counting_up = 1u;
			play_sound(SOUND_ALARM);
		}
	}
}

/* The messages mode, step 0 (nothing sets that mode): the scroll at speed 3. */
void messages_mode_start(void)
{
	game->scene_timer = 0;
	game->scroll_mode = SCROLL_AT_SPEED;
	game->scroll_speed = 3;
	game->scene_step++;
}

/* The messages mode, step 1: from frame 60 the scroll stops; at 120 the messages start. */
void messages_mode_stop_scroll(void)
{
	game->scene_timer++;
	if (game->scene_timer >= 60)
		game->scroll_mode = SCROLL_STOPPED;
	if (game->scene_timer >= 120)
	{
		game->scene_timer = 0;
		game->messages_mode_next = messages_mode_list_data;
		game->scene_step++;
	}
}

/* The messages mode, step 2: the next of messages_mode_list whose time has come opens a message box; at frame
   600 the scroll goes on at speed 5 and the stage plays again. */
void messages_mode_show(void)
{
	const struct messages_mode_entry *message = NULL;

	game->scene_timer++;
	message = game->messages_mode_next;
	if (message->show_time <= game->scene_timer)
	{
		game->messages_mode_next = message + 1;
		spawn_message_box(message->screen_x, message->screen_y, message->kind, message->frames);
	}
	if (game->scene_timer >= 600)
	{
		game->scroll_mode = SCROLL_AT_SPEED;
		game->scroll_speed = 5;
		game->game_mode = GAME_MODE_PLAY;
	}
}

/* Unused: falling_rock_count rocks from falling_rocks, each at its place with its speeds and animation,
   falling_rock_bounce its handler; stops when no object is free. */
void spawn_falling_rocks(void)
{
	const struct falling_rock *rocks = falling_rocks_data;
	struct object *rock = NULL;
	uint32_t i = 0;

	for (i = 0; i < falling_rock_count; i++)
	{
		rock = allocate_object_outside_loop();
		if (rock == NULL)
			break;
		rock->x_int = rocks[i].x;
		rock->x_fraction = 0u;
		rock->y_int = rocks[i].y;
		rock->y_fraction = 0u;
		rock->z_int = rocks[i].z;
		rock->z_fraction = 0u;
		rock->sprite_flags = 0x1000u;
		rock->sprite_palette = 0x8240u;
		rock->sprite_offset_x = 0;
		rock->sprite_offset_y = 0;
		rock->flags = 0u;
		rock->handler = falling_rock_bounce;
		rock->speed_x = (uint32_t)rocks[i].speed_x << 12;
		rock->speed_y = (uint32_t)rocks[i].speed_y << 12;
		rock->speed_z = 0;
		rock->animation_frame = 0u;
		rock->animation_speed = 4;
		rock->animation_timer = 0;
		rock->animation = data_link(rocks[i].animation);
	}
}

/* Draws the rock, or removes it once check_left_screen sees it leave. */
static void draw_rock_until_it_leaves(void)
{
	project_object();
	if (!check_left_screen())
		queue_sprite();
	else
		delete_current_object();
}

/* Unused: a rock from spawn_falling_rocks: moves by speed_x/speed_y and falls (gravity 0x6000,
   find_floor), bouncing off its floor at half the speed while that is over 0x20000, then lies still;
   animated while it moves and drawn until it leaves the screen. */
void falling_rock_bounce(void)
{
	int32_t bounce_speed = 0;

	if ((current_object->flags & ROCK_AT_REST) != 0u)
	{
		draw_rock_until_it_leaves();
		return;
	}
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	current_object->speed_z += 0x6000;
	current_object->z += current_object->speed_z;
	find_floor();
	if (current_object->z_int >= current_object->floor_z_int)
	{
		current_object->z = current_object->floor_z;
		bounce_speed = current_object->speed_z >> 1;
		if (bounce_speed > 0x20000)
			current_object->speed_z = -bounce_speed;
		else
			current_object->flags |= ROCK_AT_REST;
	}
	animate();
	draw_rock_until_it_leaves();
}

/* Stage 4's quakes, step 0: 60 frames, the rollers behind the door, the scroll at speed 2. */
void stage_04_quakes_start(void)
{
	game->scene_timer = 60;
	spawn_door_rollers();
	game->scene_step++;
	game->scroll_mode = SCROLL_AT_SPEED;
	game->scroll_speed = 2u;
}

/* Stage 4's quakes, step 1: a quake heard from the first frame; the scroll stops with 30 frames
   left; then the second quake, 60 frames. */
void stage_04_first_quake(void)
{
	if (game->scene_timer <= 30)
		game->scroll_mode = SCROLL_STOPPED;
	if (game->scene_timer == 60)
	{
		game->camera_shake_active = 1u;
		play_sound(SOUND_EARTHQUAKE);
	}
	if (game->scene_timer-- <= 1)
	{
		game->scene_step++;
		game->scene_timer = 60;
	}
}

/* Stage 4's quakes, step 2: a second quake, the walls spawning; then 10 frames and a sound. */
void stage_04_second_quake(void)
{
	if (game->scene_timer == 60)
	{
		game->camera_shake_active = 1u;
		play_sound(SOUND_EARTHQUAKE);
	}
	spawn_walls();
	if (game->scene_timer-- <= 1)
	{
		game->scene_step++;
		game->scene_timer = 10;
		play_sound(SOUND_BLAST);
	}
}

/* Stage 4's quakes, step 3: when the timer runs out the stage plays again, the scroll following the
   players. */
void stage_04_quakes_finish(void)
{
	if (game->scene_timer-- <= 1)
	{
		game->game_mode = GAME_MODE_PLAY;
		game->scroll_mode = SCROLL_FOLLOW_PLAYERS;
	}
}

/* Step 5: the geyser, and the stone platform bursting into stage_00_rock_count pieces. */
static void burst_stage_00_platform(void)
{
	struct object *geyser = NULL, *piece = NULL;
	const struct object *platform = NULL;
	const struct rock_debris_piece *pieces = stage_00_rock_pieces_data;
	uint16_t screen_x = 0, screen_y = 0;
	uint32_t i = 0;

	geyser = allocate_object_outside_loop();
	if (geyser != NULL)
	{
		geyser->flags = 0u;
		geyser->handler = stage_00_geyser_rise;
		game->stage_00_geyser = geyser;
	}
	platform = object_or_first(game->stage_00_platform);
	screen_x = platform->screen_x;
	screen_y = platform->screen_y;
	for (i = 0; i < stage_00_rock_count; i++)
	{
		piece = allocate_object_outside_loop();
		if (piece == NULL)
			break;
		piece->sprite_flags = pieces[i].sprite_flags;
		piece->screen_x = screen_x + pieces[i].offset_x;
		piece->screen_y = screen_y + pieces[i].offset_y;
		piece->rock_debris.speed_x_16 = pieces[i].speed_x;
		piece->rock_debris.speed_y_16 = pieces[i].speed_y;
		piece->animation = record_at(rock_debris_animations_data, pieces[i].animation_offset);
		piece->sprite_palette = 0x8240u;
		piece->rock_debris.x_16 = (uint32_t)piece->screen_x << 4;
		piece->rock_debris.y_16 = (uint32_t)piece->screen_y << 4;
		piece->animation_frame = 0u;
		piece->animation_speed = 4;
		piece->animation_timer = 0;
		piece->flags = 0u;
		piece->sprite_scale = 0x100;
		piece->handler = rock_debris_fly;
	}
}

/* update_stage_05_event's scene_step */
enum stage_05_end
{
	STAGE_05_END_START,
	STAGE_05_END_CLEAR,
	STAGE_05_END_SWITCH,
	STAGE_05_END_BOOTH,
	STAGE_05_END_QUAKE,
	STAGE_05_END_BURST,
	STAGE_05_END_EXIT,
	STAGE_05_END_LEAVE,
	STAGE_05_END_START_2,
};

/* The stage played with goal_unlocked set until check_stage_clear ends it, which starts the switch. */
static void play_stage_05_until_clear(void)
{
	uint32_t speed = 0;

	update_player_summary(&speed);
	scroll_stage(speed);
	check_hits();
	check_walls();
	check_platforms();
	game->goal_unlocked = 0xFFu;
	check_stage_clear();
	if (game->game_mode == GAME_MODE_STAGE_CLEAR)
	{
		game->game_mode = GAME_MODE_STAGE_05_SWITCH;
		game->scene_step++;
		game->scene_timer = 0;
		game->goal_scroll_position = 0xFFFFu;
	}
}

/* The switch to stage 0 and its stone platform, 180 frames. */
static void switch_stage_05_to_stage_00(void)
{
	struct object *platform = NULL;

	if (game->stage_05_switch_step >= 0)
	{
		run_stage_05_switch();
		if (game->stage_05_switch_step == 2)
		{
			platform = allocate_object_outside_loop();
			if (platform != NULL)
				platform->handler = stage_00_platform_start;
		}
		if (game->stage_05_switch_step < 0)
			load_stage_map_pointers();
	}
	find_nearby_floor_blocks();
	check_hits();
	check_walls();
	check_platforms();
	game->scene_timer++;
	if (game->scene_timer >= 180)
	{
		game->scene_step++;
		game->scene_timer = 0;
		game->stage_init_flags &= ~INIT_WALLS;
	}
}

/* 60 frames of quake, the scroll standing where it is. */
static void quake_stage_05(void)
{

	game->camera_shake_active = 1u;
	game->camera_shake_length = 512u;
	game->camera_shake_wave = 512u;
	update_camera_with_shake();
	scroll_stage(0u);
	check_hits();
	check_walls();
	check_platforms();
	if (game->scene_timer == 1 || game->scene_timer == 59)
		play_sound(SOUND_EARTHQUAKE);
	game->scene_timer++;
	if (game->scene_timer >= 60)
		game->scene_step++;
}

/* Stage 5's end, by scene_step: the stage until it is cleared; the switch to stage 0; Eggman's booth and
   a message box; a quake; the stone platform bursting into the geyser and rocks; stage 0's exit, then the
   next stage. */
void update_stage_05_event(void)
{

	switch (game->scene_step)
	{
	case STAGE_05_END_START:
	case STAGE_05_END_START_2:
		game->scene_timer = 0;
		game->unused_stage_05_event_value = 0u;
		game->scene_step++;
		/* fall through */
	case STAGE_05_END_CLEAR:
		play_stage_05_until_clear();
		break;
	case STAGE_05_END_SWITCH:
		switch_stage_05_to_stage_00();
		break;
	case STAGE_05_END_BOOTH:
		if (game->scene_timer == 0)
			spawn_eggman_booth();
		if (game->scene_timer == 10)
			stage_05_booth_message(80u, 16u, 180);
		else
			stage_05_booth_frame();
		return;
	case STAGE_05_END_QUAKE:
		quake_stage_05();
		break;
	case STAGE_05_END_BURST:
		burst_stage_00_platform();
		game->scene_timer = 0;
		play_sound(SOUND_CRASH);
		game->scene_step++;
		break;
	case STAGE_05_END_EXIT:
		game->scene_timer++;
		if (game->scene_timer >= 30)
			update_stage_00_exit_scene();
		if (game->scene_timer == 5 || game->scene_timer == 48)
			play_sound(SOUND_CRASH);
		if (game->scene_timer >= 390)
		{
			game->scene_step++;
			game->scene_timer = 0;
		}
		break;
	case STAGE_05_END_LEAVE:
		update_stage_00_exit_scene();
		game->scene_timer++;
		if (game->scene_timer >= 300)
			game->game_mode = GAME_MODE_START_STAGE;
		break;
	}
}

/* Unused: like the booth step's message, with message box kind 17 (sprite 0x65E8) at y 64 for 120
   frames. */
void stage_05_booth_message_kind_17(void)
{
	stage_05_booth_message(64u, 17u, 120);
}

/* Unused: the same with message box kind 18 (sprite 0x65F0) at y 64 for 30 frames. */
void stage_05_booth_message_kind_18(void)
{
	stage_05_booth_message(64u, 18u, 30);
}

/* update_stage_05_event's booth step when its message appears: the message box, its sound and the
   frame. */
void stage_05_booth_message(uint16_t screen_y, uint16_t kind, uint16_t frames)
{
	spawn_message_box(160u, screen_y, kind, frames);
	play_sound(SOUND_EGGMAN_LINE_70);
	stage_05_booth_frame();
}

/* A frame of update_stage_05_event's booth step: spawn_walls and the contact checks; at frame 160 the
   next step. */
void stage_05_booth_frame(void)
{

	spawn_walls();
	check_hits();
	check_walls();
	check_platforms();
	game->scene_timer++;
	if (game->scene_timer >= 160)
	{
		game->scene_step++;
		game->scene_timer = 0;
	}
}

/* Waits while stage_05_switch_step is 2, then sets up the stone platform at x 389, y 5445 and goes on as
   stage_00_platform_stand. */
void stage_00_platform_start(void)
{
	if (game->stage_05_switch_step == 2)
		return;
	current_object->sprite_flags = 0x1000u;
	current_object->sprite_frame = 0x6FF8u;
	current_object->sprite_palette = 0x9040u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->x_int = 389;
	current_object->x_fraction = 0u;
	current_object->y_int = 5445;
	current_object->y_fraction = 0u;
	current_object->z = 0;
	project_object();
	current_object->handler = stage_00_platform_stand;
	game->stage_00_platform = current_object;
	stage_00_platform_stand();
}

/* The stone platform under the players: until stage 5's switch reaches the burst it is queued 60
   buckets behind its depth (at most bucket 255); at the burst step it takes palette 0x9030 and
   stage_00_platform_break_animation, moves and goes on as stage_00_platform_break. */
void stage_00_platform_stand(void)
{
	uint16_t bucket = 0;

	if ((int8_t)(game->game_mode - GAME_MODE_STAGE_05_SWITCH) < 0 || (int8_t)game->scene_step < STAGE_05_END_BURST)
	{
		update_screen_position();
		bucket = depth_to_bucket(current_object->screen_y) + 60;
		if ((int16_t)bucket > 255)
			bucket = 255u;
		queue_sprite_in_bucket(bucket);
		return;
	}
	if (game->scene_step != STAGE_05_END_BURST)
	{
		stage_00_platform_break();
		return;
	}
	current_object->sprite_palette = 0x9030u;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 2;
	current_object->animation_timer = 0;
	current_object->animation = stage_00_platform_break_animation_data;
	current_object->projected_x += 4;
	current_object->projected_y_int -= 19;
	current_object->handler = stage_00_platform_break;
	stage_00_platform_break();
}

/* The platform breaking up: animates and is queued 60 buckets in front of its depth; removed once
   screen_y reaches 304. */
void stage_00_platform_break(void)
{
	animate();
	update_screen_position();
	if (current_object->screen_y < 304)
		queue_sprite_in_bucket((uint16_t)(depth_to_bucket(current_object->screen_y) - 60));
	else
		delete_current_object();
}

/* The top of the water spout bursting from stage_00_platform: starts at its position, 8 above, with
   stage_00_geyser_animation, and rises by speed_z from the stage_00_geyser_speeds steps (cursor kept in
   floor_z); every 28 pixels of rise, 8 times, it adds a column segment (stage_00_geyser_column_start).
   Removed below screen y 304. */
void stage_00_geyser_rise(void)
{
	const struct geyser_rise_step *step = NULL;
	const struct object *platform = NULL;
	struct object *segment = NULL;
	int16_t frames_left = 0, rise = 0, rise_left = 0;
	const bool started = (current_object->flags & GEYSER_STARTED) != 0u;

	current_object->flags |= GEYSER_STARTED;
	if (!started)
	{
		current_object->sprite_flags = 0x1000u;
		current_object->sprite_frame = 0x6F38u;
		current_object->sprite_palette = 0x1010u;
		current_object->sprite_offset_x = 0;
		current_object->sprite_offset_y = 0;
		platform = object_or_first(game->stage_00_platform);
		current_object->projected_x = platform->projected_x;
		current_object->projected_y = platform->projected_y;
		current_object->z = platform->z;
		current_object->z_int -= 8;
		current_object->animation_frame = 0u;
		current_object->animation_speed = 2;
		current_object->animation_timer = 2;
		current_object->animation = stage_00_geyser_animation_data;
		current_object->stage_00_geyser.rise_to_segment = 43;
		current_object->stage_00_geyser.segments_left = 8u;
		current_object->stage_00_geyser.speed_step = stage_00_geyser_speeds_data;
		current_object->stage_00_geyser.step_frames = 0u;
		current_object->speed_z = 0;
	}
	frames_left = current_object->stage_00_geyser.step_frames;
	current_object->stage_00_geyser.step_frames = frames_left - 1;
	if (frames_left <= 1)
	{
		step = current_object->stage_00_geyser.speed_step;
		current_object->stage_00_geyser.step_frames = step->frames;
		current_object->speed_z = step->rise_speed << 12;
		current_object->stage_00_geyser.speed_step = step + 1;
	}
	current_object->z -= current_object->speed_z;
	if (current_object->stage_00_geyser.segments_left != 0u)
	{
		rise = current_object->speed_z_int;
		rise_left = current_object->stage_00_geyser.rise_to_segment;
		current_object->stage_00_geyser.rise_to_segment = rise_left - rise;
		if (rise_left <= rise)
		{
			current_object->stage_00_geyser.segments_left--;
			current_object->stage_00_geyser.rise_to_segment = 28;
			segment = allocate_object();
			if (segment != NULL)
			{
				segment->handler = stage_00_geyser_column_start;
				segment->parent = current_object;
			}
		}
	}
	update_screen_position();
	if (current_object->screen_y < 304)
	{
		animate();
		queue_sprite();
		return;
	}
	delete_current_object();
}

/* A new column segment: at stage_00_platform's projected position,
   8 below it, then stage_00_geyser_column_rise. */
void stage_00_geyser_column_start(void)
{
	const struct object *platform = NULL;

	current_object->sprite_flags = 0x1000u;
	current_object->sprite_palette = 0x1010u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	platform = object_or_first(game->stage_00_platform);
	current_object->projected_x = platform->projected_x;
	current_object->projected_y = platform->projected_y;
	current_object->z = platform->z;
	current_object->z_int += 8;
	current_object->handler = stage_00_geyser_column_rise;
	stage_00_geyser_column_rise();
}

/* A segment of the water column under the geyser's top (parent): rises with it (z - its speed_z), takes
   stage_00_geyser_column_sprites[its animation_frame] and is drawn, until it is below screen y 304,
   when it is removed. */
void stage_00_geyser_column_rise(void)
{
	const struct object *top = current_object->parent;

	current_object->z -= top->speed_z;
	current_object->sprite_frame = stage_00_geyser_column_sprites[top->animation_frame];
	update_screen_position();
	if (current_object->screen_y < 304)
		queue_sprite();
	else
		delete_current_object();
}

/* A stone fragment in screen space: its place in sixteenths of a pixel (rock_debris) moves by its speed, and
   it is removed 32 off the screen. Pieces whose sprite_flags have no bits above 0xFFF grow (zoom 0x30 more a
   frame, removed at 0x600). Animated, bucket 1. */
void rock_debris_fly(void)
{
	current_object->rock_debris.x_16 += current_object->rock_debris.speed_x_16;
	current_object->screen_x = current_object->rock_debris.x_16 >> 4;
	current_object->rock_debris.y_16 += current_object->rock_debris.speed_y_16;
	current_object->screen_y = current_object->rock_debris.y_16 >> 4;
	current_object->projected_y_fraction = (uint16_t)current_object->rock_debris.y_16;    /* what the next object here finds: a catapult's base never clears it */
	if (current_object->screen_x < -32 || current_object->screen_x >= 352 || current_object->screen_y < -32 || current_object->screen_y >= 256)
	{
		delete_current_object();
		return;
	}
	if ((current_object->sprite_flags & ~0xFFFu) == 0u)
	{
		current_object->sprite_scale += 0x30;
		if (current_object->sprite_scale >= 0x600)
		{
			delete_current_object();
			return;
		}
	}
	animate();
	queue_sprite_in_bucket(1u);
}

/* Stage 8's ride, step 1: the scroll follows the players at base speed 5 (stops with no player in play);
   at scroll_position 32415 the next step. */
void stage_08_ride_follow(void)
{
	game->follow_base_speed = 5u;
	game->scroll_mode = SCROLL_FOLLOW_PLAYERS;
	if (game->no_player_in_play != 0u)
		game->scroll_mode = SCROLL_STOPPED;
	if (game->scroll_position >= 32415u)
	{
		game->scene_step++;
		game->scene_timer = 30;
		game->stage_08_ride_phase = 0xFFu;
	}
}

/* Stage 8's ride, step 2: the scroll stopped; when scene_timer runs out, the ride. */
void stage_08_ride_stop(void)
{
	game->follow_base_speed = 0u;
	game->scroll_mode = SCROLL_STOPPED;
	if (game->scene_timer-- <= 1)
	{
		game->scene_step++;
		game->stage_08_riding = 0xFFu;
	}
}

/* Stage 8's ride, step 3: the scroll at speed 15. */
void stage_08_ride_scroll(void)
{
	game->scroll_mode = SCROLL_AT_SPEED;
	game->scroll_speed = 15;
}

/* The ending (stage 17): the ending's scene, the floor blocks, the restart point, every
   spawner and the contact checks; with every player gone, game over (saved_game_mode keeps the mode). */
void update_ending(void)
{

	if (game->scene_step == 0u)
		game->scene_step = 0xFFu;
	game->next_stage_slot_request = 0u;
	game->joining_closed = 0xFFu;
	build_ending_scene();
	find_nearby_floor_blocks();
	update_restart_point();
	spawn_objects_by_type();
	spawn_ring_rows();
	spawn_walls();
	spawn_bridge_groups();
	spawn_object_groups();
	spawn_objects_by_handler();
	check_zones();
	check_hits();
	check_walls();
	check_platforms();
	if ((game->player_statuses[0] | game->player_statuses[1] | game->player_statuses[2] | game->player_status_spare) == 0u)
	{
		game->saved_game_mode = game->game_mode;
		game->game_mode = GAME_MODE_GAME_OVER;
		game->game_mode_timer = 0;
	}
}

/* Stage 6's lightning: the first call starts stage_06_lightning_cursor at stage_06_lightning_strikes;
   when scene_timer reaches the next strike's time, a bolt at its place with its animation and its sound.
   Waits while no object is free. */
void spawn_stage_06_lightning(void)
{
	const struct stage_06_lightning_strike *strike = NULL;
	struct object *bolt = NULL;

	if ((game->stage_init_flags & INIT_LIGHTNING) == 0u)
		game->stage_06_lightning_cursor = stage_06_lightning_strikes_data;
	game->stage_init_flags |= INIT_LIGHTNING;
	strike = game->stage_06_lightning_cursor;
	if (strike->strike_time > game->scene_timer)
		return;
	bolt = allocate_object_outside_loop();
	if (bolt == NULL)
		return;
	bolt->sprite_flags = 0x1008u;
	bolt->sprite_palette = 0x9110u;
	bolt->flags = 0u;
	bolt->handler = stage_06_lightning_animate;
	bolt->screen_x = strike->screen_x;
	bolt->screen_y = strike->screen_y;
	bolt->animation = data_link(strike->animation);
	bolt->animation_frame = 0u;
	bolt->animation_timer = 0;
	bolt->animation_speed = 4;
	game->stage_06_lightning_cursor = strike + 1;
	play_sound(SOUND_RUMBLE);
}

/* A lightning bolt: animates and is drawn during the stage 6 opening; removed at the end of its
   animation or once the game mode changes. */
void stage_06_lightning_animate(void)
{
	if (game->current_game_mode == GAME_MODE_STAGE_06_OPENING && !animate().at_last_step)
	{
		queue_sprite();
		return;
	}
	delete_current_object();
}

/* Opens a message box in an object, when one is free. */
void spawn_message_box(uint16_t screen_x, uint16_t screen_y, uint16_t kind, uint16_t frames)
{
	struct object *box = allocate_object_outside_loop();

	if (box != NULL)
		place_message_box(screen_x, screen_y, kind, frames, box);
}

/* Unused: spawn_message_box with allocate_object instead of allocate_object_outside_loop. */
void spawn_message_box_from_loop(uint16_t screen_x, uint16_t screen_y, uint16_t kind, uint16_t frames)
{
	struct object *box = allocate_object();

	if (box != NULL)
		place_message_box(screen_x, screen_y, kind, frames, box);
}

/* Sets up box as a message box: at screen_x, screen_y, the frames it stays, and from
   message_box_kinds[kind] its sprite, palette, full width and height;
   width 0, handler message_box_show, and sprite_scale from its sprite frame's record. */
void CONSOLE_ORIGINAL(place_message_box)(uint16_t screen_x, uint16_t screen_y, uint16_t kind, uint16_t frames, struct object *box)
{
	const struct message_box_kind *kinds = message_box_kinds_data;
	const struct message_box_kind *record = &kinds[kind];

	box->screen_x = screen_x;
	box->screen_y = screen_y;
	box->message_box.frames_left = frames;
	box->sprite_frame = record->sprite_frame;
	box->sprite_palette = record->palette;
	box->message_box.full_width = record->width;
	box->sprite_height = record->height;
	box->sprite_flags = 0x9000u;
	box->flags = 0u;
	box->sprite_width = 0;
	box->handler = message_box_show;
	box->sprite_scale = sprite_frame_record_by_tile(box->sprite_frame)->address;
}

/* A message box: while its frames last, sprite_width grows 24 a frame up to the full width; then it
   shrinks 24 a frame and is removed. Drawn in bucket 0, on top. */
void message_box_show(void)
{
	int16_t frames_left = 0, width = 0;

	frames_left = current_object->message_box.frames_left;
	current_object->message_box.frames_left = frames_left - 1;
	if (frames_left > 1)
	{
		current_object->sprite_width += 24;
		if (current_object->message_box.full_width < current_object->sprite_width)
			current_object->sprite_width = current_object->message_box.full_width;
		queue_sprite_in_bucket(0u);
		return;
	}
	current_object->message_box.frames_left = 0u;
	width = current_object->sprite_width;
	current_object->sprite_width = width - 24;
	if (width > 24)
	{
		queue_sprite_in_bucket(0u);
		return;
	}
	delete_current_object();
}

/* One digit sprite of the countdown, a piece. With none free it sets up digit again and hands that back. */
static struct object *make_countdown_digit(struct object *digit)
{
	struct object *made = allocate_piece();

	if (made != NULL)
		digit = made;
	digit->sprite_flags = 0u;
	digit->sprite_palette = 0xF60u;
	digit->projected_x = 160;
	digit->screen_y = 128;
	digit->sprite_scale = 1;
	return digit;
}

/* Sets up the escape's countdown: two digit sprites (centre x in projected_x) into escape_tens_digit and
   escape_units_digit; 20 seconds, not yet running. */
void start_escape_countdown(void)
{
	struct object *digit = NULL;

	if (game->free_piece_count == 0)
		return;
	digit = make_countdown_digit(digit);
	game->escape_tens_digit = digit;
	digit = make_countdown_digit(digit);
	game->escape_units_digit = digit;
	game->escape_countdown_frames = 0;
	game->escape_seconds = 20;
	game->escape_started = 0u;
	game->escape_countdown_running = 0u;
}

/* While escape_started: a second every 60 frames (held at 59 until escape_countdown_running is set). The
   seconds are drawn on top as two digits (escape_countdown_digits) whose zoom grows with the frames
   (frames * 9); the tens only when not 0, the units centred then. */
void update_escape_countdown(void)
{
	uint16_t tens = 0;

	if (game->escape_started == 0u)
		return;
	if (game->escape_countdown_running != 0u || game->escape_countdown_frames < 59)
	{
		game->escape_countdown_frames++;
		if (game->escape_countdown_frames >= 60)
		{
			game->escape_countdown_frames = 0;
			game->escape_seconds--;
		}
	}
	game->escape_seconds_bcd = to_bcd(game->escape_seconds);
	game->escape_digit_scale = (uint8_t)game->escape_countdown_frames * 9;
	current_object = game->escape_tens_digit;
	current_object->sprite_scale = game->escape_digit_scale;
	current_object->screen_x = current_object->projected_x - ((current_object->sprite_scale * 12) >> 8);
	tens = game->escape_seconds_bcd >> 4;
	if (tens != 0u)
	{
		current_object->sprite_frame = escape_countdown_digits[tens];
		queue_sprite_on_top();
	}
	current_object = game->escape_units_digit;
	current_object->sprite_scale = game->escape_digit_scale;
	if ((game->escape_seconds_bcd & 0xF0u) == 0u)
		current_object->screen_x = current_object->projected_x;
	else
		current_object->screen_x = ((current_object->sprite_scale * 12) >> 8) + current_object->projected_x;
	current_object->sprite_frame = escape_countdown_digits[game->escape_seconds_bcd & 0xFu];
	queue_sprite_on_top();
}

/* Spawns the escape alarm, when an object is free. */
void start_escape_alarm_flash(void)
{
	struct object *alarm = allocate_object_outside_loop();

	if (alarm != NULL)
	{
		alarm->escape_alarm_flash.started = 0u;
		alarm->handler = escape_alarm_flash;
	}
}
