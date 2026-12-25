/**
 *    Name:        objects/stage_10.c
 *    Description: stage 10's objects, the river: the mines and the bubble column, the lid trap, the turtle, the eel and its den, the rafts, the geysers, the waterfall and the river water, the propeller machine that chases the players, the barred gate, the rope bridge
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* flags, as the objects of this file use them */
#define FLAG_SCRIPT_STARTED 0x80000000u    /* a chaser: its path has had its first frame */
#define FRONT_STARTED       0x200000u      /* the geyser front: the same */
#define FRONT_ROW_SPAWNED   0x1u           /* the geyser front: a row this frame */
#define GEYSER_LISTED       0x80000000u    /* a geyser of the front's list, not of its rows */

/* objects/stages_0b_0f.c, shared with this file: the chasers' pieces and the clip entry */
void release_chaser(void);
int16_t chaser_speed_behind(uint32_t camera_speed);
int16_t chaser_catch_up_speed(void);
void load_chaser_step(int16_t screen_threshold, int16_t catch_up_factor, int16_t base_speed, uint16_t wait);

/* Unused: makes one bubble column, as bubble_column_init sets one up; its run of bubble frames comes from
   what stale_depth holds. */
void spawn_bubble_column(void)
{
	game->spawn_count = 1u;
	struct object *column = spawn_object_with_pieces(NULL);
	if (column != NULL)
	{
		column->sprite_palette = 0x1060u;
		column->spawn_arg_1 = stale_depth;
		column->handler = bubble_column_animate;
		play_sound(SOUND_UNDERWATER_EXPLOSION);
	}
}

/* Sets up a bubble column, which no stage places: its palette, a sound, and it rises. */
void bubble_column_init(void)
{
	current_object->sprite_palette = 0x1060u;
	current_object->handler = bubble_column_animate;
	play_sound(SOUND_UNDERWATER_EXPLOSION);
}

/* A bubble column: every 3 frames the next of 20 frames of mine_bubble_frames from entry spawn_arg_1 *
   19 on, looping; queued at its screen_y and never removed. */
void bubble_column_animate(void)
{
	unproject_object();
	if (current_object->bubble_column.frame_timer-- == 0u)
	{
		current_object->bubble_column.frame_timer = 2u;
		current_object->sprite_frame = mine_bubble_frames[(uint16_t)((uint8_t)current_object->bubble_column.frame_index + current_object->spawn_arg_1 * 19u)];
		current_object->bubble_column.frame_index++;
		if (current_object->bubble_column.frame_index > 19)
			current_object->bubble_column.frame_index = 0;
	}
	queue_sprite();
}

/* Sets up a mine, at half size when spawn_arg_2 is set, with its pieces: a shadow and three bubbles, each
   from its own frame, the last mirrored. */
void mine_init(void)
{
	if (current_object->spawn_arg_2 != 0u)
		current_object->sprite_scale = 0x80;
	current_object->sprite_frame = 0x8610u;
	current_object->hitbox_size_x = 8u;
	current_object->hitbox_height = 30u;
	current_object->kind = CONTACT_HURT_IN_PLACE;
	current_object->handler = mine_float;
	current_object = current_object->child;
	current_object->sprite_scale = object_cursor->sprite_scale;
	current_object->sprite_frame = 0x5D90u;
	current_object->sprite_palette = 0x7A0u | 0x4000u;
	current_object = current_object->child;
	current_object->sprite_palette = 0x1060u | 0x4000u;
	current_object = current_object->child;
	current_object->piece_frame = 1;
	current_object->sprite_palette = 0x1060u | 0x4000u;
	current_object = current_object->child;
	current_object->piece_frame = 2;
	current_object->sprite_palette = 0x1060u | 0x4000u;
	current_object->sprite_flags |= SPRITE_FLIP_X;
}

/* A mine bobbing above the water until the nearest player comes close; then it falls. It moves as a
   falling one does. */
void mine_float(void)
{
	face_nearest_player(0u);
	if (game->nearest_player_distance < 128)
		current_object->handler = mine_fall;
	current_object->mine.timer = (current_object->mine.timer + 16u) & 0x3FFu;
	current_object->speed_z = sine_table[current_object->mine.timer];
	mine_fall();
}

/* A mine falling, or bobbing: removed off screen. Above the water (spawn_arg_1) it flashes, is drawn over
   its floor and can be touched, its shadow every other frame; reaching the water it splashes and sinks. */
void mine_fall(void)
{
	move_object_projected();
	if (delete_if_off_screen())
		return;
	fall_to_floor();
	if (current_object->z_int < (int16_t)current_object->spawn_arg_1)
	{
		flash_mine_palette(false);
		queue_sprite_at_floor();
		add_to_touchable_list();
		current_object = current_object->child;
		current_object->piece_step_timer = (current_object->piece_step_timer + 1u) & 1u;
		if (current_object->piece_step_timer == 0u)
			queue_sprite_in_bucket(place_sprite_at_cursor_floor());
		return;
	}
	spawn_mine_splash();
	current_object->mine.timer = 0u;
	current_object->speed_z = 0;
	current_object->z_int += 4u;
	current_object->handler = mine_sink;
	play_sound(SOUND_SLIP);
	animate_sinking_mine();
}

/* A mine sinking to the bottom; there it loses its shadow and explodes. */
void mine_sink(void)
{
	move_object_projected();
	current_object->speed_z -= 0x5800;
	if (fall_to_floor() != 0u)
	{
		animate_sinking_mine();
		return;
	}
	play_sound(SOUND_LANDING);
	current_object->mine.timer = 0u;
	current_object->mine.frame_index = 0;
	current_object->sprite_palette = 0x1070u;
	current_object->handler = mine_explode;
	current_object = current_object->child;
	current_object->piece_value = 1u;
	current_object = object_cursor;
	mine_explode();
}

/* A mine exploding on the bottom: each frame of the explosion for its duration, then it is removed with its
   pieces (the last step reads one past both tables, never shown). */
void mine_explode(void)
{
	unproject_object();
	if (current_object->mine.timer-- != 0u)
	{
		draw_mine_with_bubbles();
		return;
	}
	uint8_t frame_index = current_object->mine.frame_index; /* the table's entry this frame */
	current_object->sprite_frame = underwater_explosion_frames[frame_index];
	current_object->mine.timer = underwater_explosion_durations[frame_index];
	current_object->mine.frame_index++;
	current_object->mine.frame_index %= 23;
	if (current_object->mine.frame_index == 0)
	{
		play_sound(SOUND_UNDERWATER_EXPLOSION);
		delete_object_and_children();
		return;
	}
	draw_mine_with_bubbles();
}

/* Draws a sinking mine: flash_mine_palette for a sinking mine, a new frame every frame (mine_frames by
   mine_sink_steps[sink_step], sink_step looping over 8), then draw_mine_with_bubbles. */
void animate_sinking_mine(void)
{
	flash_mine_palette(true);
	current_object->sprite_frame = mine_frames[mine_sink_steps[current_object->mine.sink_step]];
	current_object->mine.sink_step++;
	current_object->mine.sink_step %= 8u;
	draw_mine_with_bubbles();
}

/* A mine's bubble part: a new frame of 'frames' every other frame, its 20 looping. */
static void animate_mine_bubble(const uint16_t *frames)
{
	current_object->piece_step_timer = (current_object->piece_step_timer + 1u) & 1u;
	if (current_object->piece_step_timer != 0u)
	{
		current_object->sprite_frame = frames[(uint8_t)current_object->piece_frame];
		current_object->piece_frame++;
		if (current_object->piece_frame > 19)
			current_object->piece_frame = 0;
	}
}

/* Draws a mine under water: itself, its shadow every other frame unless switched off (piece_value), and
   its three bubbles, one just in front and two just behind the depth of the shadow. On the frames without a
   shadow that depth is what was drawn before (kept bug: stale_depth). */
void draw_mine_with_bubbles(void)
{
	uint16_t bubble_depth = stale_depth;

	add_to_touchable_list();
	queue_sprite_at_floor();
	current_object = current_object->child;
	if (current_object->piece_value == 0u)
	{
		current_object->piece_step_timer = (current_object->piece_step_timer + 1u) & 1u;
		if (current_object->piece_step_timer == 0u)
		{
			const uint8_t bucket = place_sprite_at_cursor_floor();

			bubble_depth = current_object->screen_y;
			queue_sprite_in_bucket(bucket);
		}
	}
	current_object = current_object->child;
	place_sprite_near_cursor(0, -10);
	animate_mine_bubble(mine_bubble_frames);
	bubble_depth++;
	queue_sprite_at_depth(bubble_depth);
	current_object = current_object->child;
	place_sprite_near_cursor(5, -20);
	animate_mine_bubble(mine_bubble_frames_middle);
	bubble_depth -= 2u;
	queue_sprite_at_depth(bubble_depth);
	current_object = current_object->child;
	place_sprite_near_cursor(10, -20);
	animate_mine_bubble(mine_bubble_frames);
	queue_sprite_at_depth(bubble_depth);
	stale_depth = bubble_depth;
}

/* Flashes a mine: a new palette every 5 frames; a sinking one is darkened under the water. */
void flash_mine_palette(bool sinking)
{
	if (current_object->mine.flash_timer-- != 0u)
		return;
	current_object->mine.flash_timer = 4u;
	current_object->sprite_palette = mine_flash_palettes[mine_flash_steps[current_object->mine.flash_step]];
	if (sinking)
	{
		current_object->sprite_palette ^= 0x8000u;
		current_object->sprite_palette |= 0x4000u;
	}
	current_object->mine.flash_step++;
	current_object->mine.flash_step %= 12u;
}

/* A mine hits the water: its palette changes and a splash is made there, a water column and its spray. */
void spawn_mine_splash(void)
{
	current_object->sprite_palette = 0x1070u;
	game->spawn_count = 2u;
	struct object *splash = spawn_object_with_pieces(NULL);
	if (splash != NULL)
	{
		copy_position_to(splash);
		splash->projected_y_int++;
		splash->sprite_palette = 0x90A0u;
		splash->handler = mine_splash_animate;
		splash = splash->child;
		splash->sprite_frame = 0x8570u;
		splash->sprite_palette = 0x1080u | 0x4000u;
	}
}

/* A mine's splash: the water column takes the next of mine_splash_frames every 3 frames, at its floor
   depth, and is removed with the spray after 26; the spray, 7 below it, steps through
   mine_splash_spray_frames every 3 frames until 20, queued at stale_depth + 2, which is what earlier
   code left there. */
void mine_splash_animate(void)
{
	unproject_object();
	if (current_object->mine_splash.frame_index > 25)
	{
		delete_object_and_children();
		return;
	}
	if (current_object->mine_splash.frame_timer-- == 0u)
	{
		current_object->mine_splash.frame_timer = 2u;
		current_object->sprite_frame = mine_splash_frames[(uint8_t)current_object->mine_splash.frame_index];
		current_object->mine_splash.frame_index++;
	}
	queue_sprite_at_floor();
	current_object = object_cursor->child;
	if (current_object->piece_frame >= 20)
		return;
	if (current_object->piece_step_timer-- == 0u)
	{
		current_object->piece_step_timer = 2u;
		current_object->sprite_frame = mine_splash_spray_frames[(uint8_t)current_object->piece_frame];
		current_object->piece_frame++;
	}
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y + 7u;
	queue_sprite_at_depth(stale_depth + 2u);
}

/* Sets up a lid trap: a pad a player gets stuck on, and its open lid. */
void lid_trap_init(void)
{
	current_object->sprite_frame = 0x8840u;
	current_object->sprite_palette = 0x10F0u | 0x4000u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 38u;
	current_object->hitbox_size_y = 38u;
	current_object->hitbox_offset_x = 26;
	current_object->hitbox_offset_y = -68;
	current_object->hitbox_height = 0u;
	current_object->kind = CONTACT_LID_TRAP;
	current_object->handler = lid_trap_update;
	current_object = current_object->child;
	current_object->sprite_frame = 0x8850u;
	current_object->sprite_palette = 0x1100u | 0x4000u;
}

/* A piece's animation step, kept in its value and frame together. */
static uint16_t piece_step(void)
{
	return (uint8_t)current_object->piece_frame | (current_object->piece_value << 8);
}

/* A lid trap, removed off screen. Once touched the pad is solid, the lid changes colour, a sound plays and
   the lid snaps shut over it. */
void lid_trap_update(void)
{
	unproject_object();
	if (delete_if_off_screen())
		return;
	if ((current_object->flags & FLAG_TOUCHED) != 0u)
	{
		current_object->kind = CONTACT_SOLID;
		current_object->sprite_frame = 0x8848u;
		current_object->lid_trap.sprung = 1u;
		current_object = current_object->child;
		current_object->sprite_palette = 0x1110u;
		play_sound(SOUND_SAND_BREAKS);
		current_object = object_cursor;
	}
	queue_sprite_at_depth(current_object->screen_y - 88u);
	add_to_touchable_list();
	current_object = current_object->child;
	if (object_cursor->lid_trap.sprung != 0u && (int16_t)piece_step() < 4)
	{
		if (current_object->piece_step_timer-- == 0u)
		{
			current_object->piece_step_timer = 3u;
			current_object->sprite_frame = lid_trap_lid_frames[lid_trap_close_steps[(uint8_t)current_object->piece_frame]];
			current_object->piece_frame++;
		}
	}
	place_sprite_near_cursor(0, -16);
	queue_sprite_at_depth(object_cursor->screen_y - 32u);
}

/* Sets up a sea turtle: its shell, solid, its head and its shadow. */
void turtle_init(void)
{
	current_object->sprite_frame = 0x7F28u;
	current_object->sprite_palette = 0x1040u | 0x4000u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 38u;
	current_object->hitbox_size_y = 38u;
	current_object->hitbox_offset_x = 26;
	current_object->hitbox_offset_y = -68;
	current_object->hitbox_height = 0u;
	current_object->kind = CONTACT_SOLID_STURDY;
	current_object->handler = turtle_wait;
	current_object = current_object->child;
	current_object->sprite_frame = 0x7F70u;
	current_object->sprite_palette = 0x1050u | 0x4000u;
	current_object = current_object->child;
	current_object->sprite_frame = 0x5D88u;
	current_object->sprite_palette = 0x7A0u | 0x4000u;
}

/* The turtle's shadow, on the floor under it. */
static void draw_turtle_shadow(void)
{
	current_object = current_object->child;
	place_sprite_near_cursor(0u, object_cursor->floor_z_int - object_cursor->z_int);
	queue_sprite_in_bucket(255u);
}

/* A turtle waiting under the water until something touches it; then it surfaces. Its head and shadow are
   drawn only at a stroke step it never has here. */
void turtle_wait(void)
{
	if ((current_object->flags & FLAG_TOUCHED) != 0u)
	{
		current_object->turtle.stroke_timer = 0u;
		current_object->turtle.stroke_step = 1u;
		current_object->handler = turtle_surface;
		turtle_surface();
		return;
	}
	unproject_object();
	queue_sprite_at_depth(current_object->screen_y - 32u);
	add_to_touchable_list();
	current_object = current_object->child;
	if (object_cursor->turtle.stroke_step != 4u)
		return;
	if (current_object->piece_step_timer-- != 0u)
	{
		place_sprite_near_cursor(11, -19);
		queue_sprite_at_depth(object_cursor->screen_y - 31u);
	}
	else
	{
		current_object->piece_step_timer = 4u;
		current_object->sprite_frame = turtle_head_frames[turtle_head_steps[piece_step()]];
		current_object->piece_frame++;
		current_object->piece_frame &= 0xFu;
		if (current_object->piece_frame != 0)
		{
			place_sprite_near_cursor(11, -19);
			queue_sprite_at_depth(object_cursor->screen_y - 31u);
		}
		else
			current_object->piece_step_timer = 480u;
	}
	draw_turtle_shadow();
}

/* A touched turtle rising until it floats just above its floor; then it drops rings. */
void turtle_surface(void)
{
	current_object->speed_z = -(int32_t)((current_object->speed_z + 0x8000u) & 0x3FFFFu);
	if ((int16_t)(current_object->floor_z_int - 32) < current_object->z_int)
	{
		turtle_swim();
		return;
	}
	current_object->speed_z = 0;
	current_object->handler = turtle_drop_rings;
	turtle_drop_rings();
}

/* The surfaced turtle swims and drops a ring every 48 frames, five times; then it only swims. */
void turtle_drop_rings(void)
{
	if (current_object->turtle_ring_timer-- != 0u)
	{
		turtle_swim();
		return;
	}
	current_object->turtle_ring_timer = 48u;
	current_object->turtle_rings_dropped++;
	if ((int16_t)current_object->turtle_rings_dropped > 4)
		current_object->handler = turtle_swim;
	game->released_ring_flip = 2u;
	game->released_rings_random = 0u;
	game->released_ring_angle = 0x154u;
	game->rings_to_release = 1u;
	drop_rings();
	turtle_swim();
}

/* A swimming turtle: a stroke every 3 frames and a glide of 60 after the last, slowing down between
   strokes; removed off screen. Its head moves beside it; over a floor its shadow shrinks with its
   height. */
void turtle_swim(void)
{
	if (current_object->turtle.stroke_timer-- == 0u)
	{
		current_object->turtle.stroke_timer = 2u;
		current_object->sprite_frame = turtle_swim_frames[current_object->turtle.stroke_step];
		current_object->speed = turtle_swim_speeds[current_object->turtle.stroke_step];
		current_object->turtle.stroke_step++;
		current_object->turtle.stroke_step &= 0xFu;
		if (current_object->turtle.stroke_step == 0u)
			current_object->turtle.stroke_timer = 60u;
	}
	current_object->speed -= 3u;
	direction_to_speed(current_object->speed + 224u, 0x14Cu, &current_object->speed_x, &current_object->speed_y);
	move_object_projected();
	if (delete_if_off_screen())
		return;
	current_object = current_object->child;
	if (current_object->piece_step_timer-- == 0u)
	{
		current_object->piece_step_timer = 1u;
		current_object->sprite_frame = turtle_head_frames[turtle_head_steps[piece_step()]];
		current_object->piece_frame++;
		current_object->piece_frame &= 0xFu;
		if (current_object->piece_frame == 0)
			current_object->piece_step_timer = 120u;
	}
	place_sprite_near_cursor(11, -19);
	const uint16_t height_above_floor = object_cursor->floor_z_int - object_cursor->z_int;

	stale_depth = height_above_floor;
	queue_sprite_at_depth(height_above_floor + current_object->screen_y + 20);
	if (object_cursor->floor_z_int < 2048)
	{
		current_object = current_object->child;
		place_sprite_near_cursor(0u, height_above_floor);
		current_object->sprite_frame = object_cursor->sprite_frame;
		current_object->sprite_scale = 0x100 - height_above_floor;
		queue_sprite_in_bucket(255u);
	}
	current_object = object_cursor;
	queue_sprite_at_floor();
	add_to_touchable_list();
}

/* The current object's child, 'steps' times over. */
static void skip_to_child(int steps)
{
	for (; steps > 0; steps--)
		current_object = current_object->child;
}

/* The rest of an eel piece: its two inner parts, the second starting at a frame of its own, and its shadow,
   which is returned. */
static struct object *init_eel_segment_parts(struct object *part, uint16_t wave_amplitude)
{
	part = part->child;
	part->sprite_flags = 0u;
	part->sprite_palette = 0x1200u | 0x4000u;
	part = part->child;
	part->sprite_flags = 0u;
	part->sprite_palette = 0x12E0u | 0x4000u;
	part->piece_frame = (uint8_t)wave_amplitude % 31u;
	part = part->child;
	part->sprite_flags = 0u;
	part->sprite_frame = 0xA898u;
	part->sprite_palette = 0x7A0u | 0x4000u;
	return part;
}

/* Sets up an eel at its den: the ball it stretches from, facing either way, then its pieces, each waving a
   step behind and wider than the one before; the last is the head. What is left in stale_depth and
   current_player is the last wave angle and the last shadow. */
void eel_init(void)
{
	struct object *last = NULL;
	struct object *made = NULL;
	uint16_t wave_angle = 48u;
	struct object *head = NULL;

	current_object->handler = eel_anchor_update;
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = 0xA898u;
	current_object->sprite_palette = 0x1210u | 0x4000u;
	current_object->hitbox_size_x = 8u;
	current_object->hitbox_height = 10u;
	current_object->kind = CONTACT_HURT_IN_PLACE;
	current_object->eel_anchor.stretch_step = 16;
	current_object->speed = 1152;
	current_object->direction = 0x34Au;
	if (current_object->eel_init_facing != 0u)
		current_object->direction = 0x14Au;
	skip_to_child(1);
	current_object->sprite_flags = 0u;
	current_object->sprite_palette = 0x1200u | 0x4000u;
	skip_to_child(1);
	current_object->sprite_flags = 0u;
	current_object->sprite_palette = 0x12E0u | 0x4000u;
	skip_to_child(1);
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = 0xA898u;
	current_object->sprite_palette = 0x7A0u | 0x4000u;
	uint32_t segments_left = object_cursor->eel_init_piece_count;
	uint16_t segment_amplitude = object_cursor->wave_step;
	struct object *tail = current_object;
	game->spawn_count = 4u;
	struct object *piece = spawn_object_with_pieces(&last);
	for (;;)
	{
		tail->child = piece;
		copy_position_to(piece);
		piece->sprite_flags = 0u;
		piece->sprite_frame = 0xA898u;
		piece->sprite_palette = 0x1210u | 0x4000u;
		piece->eel.explode_delay = wave_angle;
		piece->hitbox_size_x = 16u;
		piece->hitbox_height = 16u;
		piece->kind = CONTACT_HURT_IN_PLACE;
		piece->spawn_arg_1 = segment_amplitude;
		piece->spawn_arg_2 = object_cursor->spawn_arg_1;
		piece->eel.height_offset = 0x4000u * segment_amplitude;
		piece->handler = eel_segment_move;
		head = piece;
		tail = init_eel_segment_parts(piece, segment_amplitude);
		wave_angle += 48u;
		segment_amplitude += current_object->wave_step;
		segments_left--;
		if (segments_left == 0u)
			break;
		game->spawn_count = 4u;
		made = spawn_object_with_pieces(&last);
		piece = object_or_held(made, tail);
	}
	stale_depth = wave_angle;
	head->sprite_frame = 0xAA38u;
	head->sprite_palette = 0x1210u | 0x4000u;
	head->handler = eel_head_move;
	head = head->child;
	head->sprite_flags = 0u;
	head->sprite_frame = 0xAA38u;
	head->sprite_palette = 0x7A0u | 0x4000u;
}

/* An eel's anchor at its den: once the den has set its bit of stage_trigger_bits it waits
   for the pieces to explode (eel_anchor_wait_explode). Otherwise removed off screen, drawn at its floor
   and touchable, and the eel stretches out and back (eel_anchor_stretch), resting pause_timer frames at
   each end. */
void eel_anchor_update(void)
{
	if ((game->stage_trigger_bits & (1u << (current_object->eel_anchor_den_number & 31u))) != 0u)
	{
		current_object->handler = eel_anchor_wait_explode;
		eel_anchor_wait_explode();
		return;
	}
	unproject_object();
	if (delete_if_off_screen())
		return;
	queue_sprite_at_floor();
	add_to_touchable_list();
	if (current_object->eel_anchor.pausing != 0u)
	{
		if (current_object->eel_anchor.pause_timer-- != 0u)
		{
			eel_anchor_draw_shadow();
			return;
		}
		current_object->eel_anchor.pausing = 0u;
	}
	eel_anchor_stretch();
}

/* An eel whose den has collapsed is removed once all its pieces have exploded. (Its test for the chaser
   only sets again the den's bit that brought it here.) */
void eel_anchor_wait_explode(void)
{
	if (current_object->eel_anchor_piece_count <= 0)
		delete_object_and_children();
	if (current_object->eel_anchor_facing == 0u)
	{
		stale_depth = DEPTH_IN_FRONT;
		if (distance_xy_to_object(object_or_first(game->chaser_object)).y <= 16)
			game->stage_trigger_bits |= 1u << (current_object->eel_anchor_den_number & 31u);
	}
}

/* Stretches the eel out and back, resting 60 frames at each end; every piece down the chain follows at a
   multiple of the anchor's speed. */
void eel_anchor_stretch(void)
{
	const int8_t stretch_step = current_object->eel_anchor.stretch_step;

	current_object->speed += stretch_step;
	if (stretch_step >= 0)
	{
		if (current_object->speed > 4369)
		{
			current_object->eel_anchor.pause_timer = 60u;
			current_object->eel_anchor.pausing = 1u;
			current_object->eel_anchor.stretch_step = -24;
		}
	}
	else if (current_object->speed < 1152)
	{
		current_object->eel_anchor.pause_timer = 60u;
		current_object->eel_anchor.pausing = 1u;
		current_object->eel_anchor.stretch_step = 40;
	}
	int32_t anchor_speed = current_object->speed;
	int32_t piece_speed = anchor_speed;
	current_object = object_cursor;
	skip_to_child(3);
	for (;;)
	{
		skip_to_child(1);
		current_object->direction = object_cursor->direction;
		current_object->speed = piece_speed;
		current_object->eel.stretch_step = object_cursor->eel_anchor.stretch_step;
		skip_to_child(3);
		if (current_object->child == NULL)
			break;
		piece_speed += anchor_speed;
	}
	eel_anchor_draw_shadow();
}

/* Draws the eel anchor's shadow on its floor. */
void eel_anchor_draw_shadow(void)
{
	current_object = object_cursor;
	skip_to_child(3);
	queue_sprite_in_bucket(place_sprite_at_cursor_floor());
}

/* Unused: an empty function. */
void eel_anchor_wait_explode_spare_return(void)
{
}

/* The shadow 'steps' children down from an eel piece, on its floor. */
static void draw_eel_shadow(int steps)
{
	skip_to_child(steps);
	queue_sprite_in_bucket(place_sprite_at_cursor_floor());
}

/* An eel's head, moved along from where place_eel_piece put it by offset_x, offset_y and drawn at its
   floor with its shadow. */
static void draw_eel_head(int16_t offset_x, int16_t offset_y)
{
	current_object->projected_x += offset_x;
	current_object->projected_y_int += offset_y;
	move_object_projected();
	queue_sprite_at_floor();
	draw_eel_shadow(1);
}

/* The next frame of 'frames' for an eel's head; after the last of 'frame_count', it rests 60 frames. */
static void next_eel_head_frame(const uint16_t *frames, int8_t frame_count)
{
	current_object->sprite_frame = frames[(uint8_t)current_object->eel.frame_index];
	current_object->eel.frame_index++;
	if (current_object->eel.frame_index >= frame_count)
	{
		current_object->eel.frame_index = 0;
		current_object->eel.head_frame_timer = 60u;
	}
}

/* The frames after which an eel piece explodes: (speed / the anchor's speed) * 11. */
static uint16_t eel_explosion_delay(void)
{
	current_object = current_object->parent;
	uint16_t delay = divide_s32(object_cursor->speed, current_object->speed) * 11u;
	current_object = object_cursor;
	return delay;
}

/* An eel's head, placed along the eel (place_eel_piece) and drawn at its floor with its shadow, but not
   touchable: every 4 frames its next frame (eel_head_frames, or with facing set the extend or retract
   frames as stretch_step goes out or in), resting 60 frames after each run. Once its den's bit is set
   it explodes after (speed / the anchor's speed) * 11 frames. */
void eel_head_move(void)
{
	if ((game->stage_trigger_bits & (1u << (current_object->eel_head_den_number & 31u))) != 0u)
	{
		const uint16_t delay = eel_explosion_delay();

		current_object->eel.explode_delay = delay;
		current_object->handler = eel_head_explode_delay;
		eel_head_explode_delay();
		return;
	}
	place_eel_piece();
	if (current_object->eel_head_facing == 0u)
	{
		if (current_object->eel.head_frame_timer-- == 0u)
		{
			current_object->eel.head_frame_timer = 3u;
			next_eel_head_frame(eel_head_frames, 3);
		}
		draw_eel_head(-12, 3);
		return;
	}
	if (current_object->eel.head_frame_timer-- == 0u)
	{
		current_object->eel.head_frame_timer = 3u;
		if (current_object->eel.stretch_step < 0)
			next_eel_head_frame(eel_head_retract_frames, 4);
		else
		{
			current_object->eel.frame_index %= 3;
			next_eel_head_frame(eel_head_extend_frames, 3);
		}
	}
	draw_eel_head(11, 0);
}

/* A body piece of an eel: placed along the eel (place_eel_piece), drawn at its floor and touchable, its
   shadow (its fourth part) at its floor; parts 2 and 3 are not drawn. Once its den's bit is set it
   explodes after (speed / the anchor's speed) * 11 frames (eel_segment_explode_delay). */
void eel_segment_move(void)
{
	if ((game->stage_trigger_bits & (1u << (current_object->eel_segment_den_number & 31u))) == 0u)
	{
		place_eel_piece();
		move_object_projected();
		stale_depth = queue_sprite_at_floor();
		add_to_touchable_list();
		draw_eel_shadow(3);
		return;
	}
	const uint16_t delay = eel_explosion_delay();

	current_object->eel.explode_delay = delay;
	current_object->handler = eel_segment_explode_delay;
	eel_segment_explode_delay();
}

/* Unused: an ending for eel_segment_move that also draws a piece's parts 2 and 3: every 3 frames each
   takes its next frame (eel_inner_part_frames by eel_part_steps, eel_part_frames), both at the piece's
   screen position and floor depth + 1; then the shadow at its floor. The live code skips parts 2 and 3,
   so they are never drawn. */
void draw_eel_piece_parts(void)
{
	skip_to_child(1);
	if (current_object->piece_step_timer-- == 0u)
	{
		current_object->piece_step_timer = 2u;
		current_object->sprite_frame = eel_inner_part_frames[eel_part_steps[(uint8_t)current_object->piece_frame]];
		current_object->piece_frame++;
		current_object->piece_frame %= 24;
	}
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	const uint16_t eel_depth = object_cursor->projected_y_int + object_cursor->floor_z_int - game->view_y + 1;
	queue_sprite_at_depth(eel_depth);
	skip_to_child(1);
	if (current_object->piece_step_timer-- == 0u)
	{
		current_object->piece_step_timer = 2u;
		current_object->sprite_frame = eel_part_frames[(uint8_t)current_object->piece_frame];
		current_object->piece_frame++;
		current_object->piece_frame %= 31;
	}
	copy_screen_position_from_cursor();
	queue_sprite_at_depth(eel_depth);
	draw_eel_shadow(1);
}

/* Puts an eel piece on its anchor (projected position, z and floor_z, z raised by height_offset) with
   speed_x/speed_y from direction and speed, so the next move carries it out along the eel; wave_angle
   steps by 8 a frame and sine_table[wave_angle] x wave_amplitude is added to z and, twice, to speed_y. */
void place_eel_piece(void)
{
	current_object = object_cursor->parent;
	object_cursor->projected_x = current_object->projected_x;
	object_cursor->projected_y = current_object->projected_y;
	object_cursor->z = current_object->z;
	object_cursor->floor_z = current_object->floor_z;
	object_cursor->z -= object_cursor->eel.height_offset;
	current_object = object_cursor;
	uint32_t direction = current_object->direction;
	uint32_t speed = current_object->speed;
	current_object->speed_x = (int32_t)(sine_table[direction] * speed) >> 6;
	current_object->speed_y = -((int32_t)(cosine_table[direction] * speed) >> 6);
	current_object->eel.wave_angle += 8u;
	current_object->eel.wave_angle &= 0x3FFu;
	uint32_t wave_offset = sine_table[current_object->eel.wave_angle] * current_object->wave_amplitude;
	current_object->z += wave_offset;
	current_object->speed_y += wave_offset * 2u;
}

/* An eel piece waiting its turn to explode: still drawn at its floor, with the shadow 'steps' children
   down; with no frame left it starts exploding. */
static void wait_eel_explosion(uint16_t explode_delay, int shadow_steps)
{
	if (explode_delay == 0u)
	{
		eel_piece_start_explosion();
		return;
	}
	unproject_object();
	queue_sprite_at_floor();
	draw_eel_shadow(shadow_steps);
}

/* An eel's head waiting its turn to explode: counts explode_delay down, still drawn at its floor with
   its shadow; then eel_piece_start_explosion. */
void eel_head_explode_delay(void)
{
	wait_eel_explosion(current_object->eel.explode_delay--, 1);
}

/* A body piece of an eel waiting its turn to explode: counts explode_delay down, still drawn at its
   floor with its shadow; then eel_piece_start_explosion. */
void eel_segment_explode_delay(void)
{
	wait_eel_explosion(current_object->eel.explode_delay--, 3);
}

/* Starts an eel piece's explosion. */
void eel_piece_start_explosion(void)
{
	current_object->projected_y_int += 24;
	current_object->eel.piece_frame_timer = 0u;
	current_object->eel.frame_index = 2;
	current_object->sprite_palette = 0x1070u | 0x4000u;
	current_object->sprite_flags = 4u;
	current_object->handler = eel_piece_explode;
	play_sound(SOUND_UNDERWATER_EXPLOSION);
	eel_piece_explode();
}

/* An exploding eel piece; at the end of it the anchor has one piece less and this one is no longer
   drawn. */
void eel_piece_explode(void)
{
	if (current_object->eel.piece_frame_timer-- == 0u)
	{
		current_object->eel.piece_frame_timer = 2u;
		current_object->sprite_frame = underwater_explosion_frames[(uint8_t)current_object->eel.frame_index];
		current_object->eel.frame_index++;
		if (current_object->eel.frame_index > 21)
		{
			current_object = current_object->parent;
			current_object->spawn_arg_2_low--;
			current_object = object_cursor;
			current_object->handler = eel_piece_gone;
			play_sound(SOUND_UNDERWATER_EXPLOSION);
		}
	}
	unproject_object();
	queue_sprite_at_depth(current_object->screen_y - 16u);
	eel_piece_gone();
}

/* An exploded eel piece: an empty function, so it is no longer drawn; its anchor removes it with the
   rest of the eel (eel_anchor_wait_explode). */
void eel_piece_gone(void)
{

}

/* Unused: spawns one object (spawn_object_with_pieces) and sets it up as an eel den (eel_den_init, which
   puts current_object back on object_cursor). */
void spawn_eel_den(void)
{
	game->spawn_count = 1u;
	struct object *den = spawn_object_with_pieces(NULL);
	if (den == NULL)
	{
		current_object = object_cursor;
		return;
	}
	current_object = den;
	eel_den_init();
}

/* Sets up an eel den, a solid stone arch. current_object ends on object_cursor, which spawn_eel_den
   needs. */
void eel_den_init(void)
{
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 71u;
	current_object->hitbox_size_y = 66u;
	current_object->hitbox_offset_x = -3;
	current_object->hitbox_offset_y = -67;
	current_object->hitbox_height = 40u;
	current_object->kind = CONTACT_SOLID_STURDY;
	current_object->sprite_frame = 0xAC70u;
	current_object->sprite_palette = 0x1300u | 0x4000u;
	current_object->health = 1;
	current_object->handler = eel_den_wait;
	current_object = object_cursor;
}

/* An eel den waiting: it collapses when chaser_object comes within 53 in y, when it is hit with no
   health left, or when its bit (spawn_arg_1) of stage_trigger_bits is already set: it sets that bit,
   which makes its eel explode, drops 3 rings from 24 up and crumbles (eel_den_collapse). Else drawn
   (eel_den_draw). */
void eel_den_wait(void)
{
	if ((game->stage_trigger_bits & (1u << (current_object->spawn_arg_1 & 31u))) == 0u)
	{
		stale_depth = DEPTH_IN_FRONT;
		if ((int16_t)distance_xy_to_object(object_or_first(game->chaser_object)).y > 53 && ((current_object->flags & FLAG_TOUCHED) == 0u || current_object->health > 0))
		{
			eel_den_draw();
			return;
		}
	}
	game->stage_trigger_bits |= 1u << (current_object->spawn_arg_1 & 31u);
	current_object->handler = eel_den_collapse;
	current_object->projected_y_int -= 24;
	game->released_ring_angle = 0x144u;
	game->rings_to_release = 3u;
	game->released_ring_flip = 2u;
	game->released_rings_random = 1u;
	drop_rings();
	current_object->projected_y_int += 24;
	eel_den_collapse();
}

/* A collapsing eel den: the next frame of eel_den_collapse_frames every 3 frames, then (after frame
   44) only eel_den_draw; drawn every frame. */
void eel_den_collapse(void)
{
	if (current_object->eel_den.frame_timer-- == 0u)
	{
		current_object->eel_den.frame_timer = 2u;
		current_object->sprite_frame = eel_den_collapse_frames[(uint8_t)current_object->eel_den.frame_index];
		current_object->eel_den.frame_index++;
		if (current_object->eel_den.frame_index > 44)
			current_object->handler = eel_den_draw;
	}
	eel_den_draw();
}

/* Draws an eel den, removed off screen; it can be touched. */
void eel_den_draw(void)
{
	unproject_object();
	if (!delete_if_off_screen())
	{
		queue_sprite_at_depth(current_object->screen_y - 24u);
		add_to_touchable_list();
	}
}

/* Sets up a raft spawner from river_raft_spawners[sprite_frame] (the spawn record's index): x, y, floor
   height, end_position, then its raft list (entry, list_start); last_raft_y = its y, last_raft_speed 0;
   handler river_raft_spawner_update. */
void river_raft_spawner_init(void)
{
	const struct object_start_place *record = record_at(river_raft_spawners_data, river_raft_spawners[current_object->sprite_frame]);

	current_object->x_int = record->x;
	current_object->x_fraction = 0u;
	current_object->y_int = record->y;
	current_object->y_fraction = 0u;
	current_object->floor_z_int = record->floor_z;
	current_object->floor_z_fraction = 0u;
	current_object->river_raft_spawner.end_position = record->end_position;
	current_object->river_raft_spawner.entry = (const void *)(record + 1);
	current_object->river_raft_spawner.list_start = current_object->river_raft_spawner.entry;
	current_object->river_raft_spawner.last_raft_y = current_object->y;
	current_object->river_raft_spawner.last_raft_speed = 0u;
	current_object->z = current_object->floor_z;
	current_object->handler = river_raft_spawner_update;
}

/* On screen, the raft spawner moves upstream with the camera. */
static void river_raft_spawner_follow_camera(void)
{
	project_object();
	if (current_object->screen_x >= -16)
	{
		compute_camera_ground_speed();
		current_object->y -= game->camera_ground_speed >> 7;
	}
}

/* Launches the spawner's next raft (entry), with its foam, and remembers where it is and how fast. */
static void launch_river_raft(void)
{
	struct object *raft = allocate_object();
	raft->sprite_flags = 0x100Au;
	raft->sprite_frame = 0x8DF0u;
	raft->sprite_palette = 0xB1A0u;
	raft->hitbox_size_x = 48u;
	raft->hitbox_size_y = 136u;
	raft->direction = 0u;
	raft->river_raft_update.state = 0u;
	raft->sprite_offset_x = -8;
	raft->sprite_offset_y = -16;
	raft->flags = 0u;
	raft->handler = river_raft_update;
	const struct river_raft_entry *raft_entry = current_object->river_raft_spawner.entry;
	raft->y = current_object->y;
	raft->y -= raft_entry->distance * 0x10000;
	raft->speed_int = raft_entry->speed;
	raft->speed_fraction = 0;
	raft->floor_block = raft_entry->floor_block;
	current_object->river_raft_spawner.entry = raft_entry + 1;
	const struct floor_block *block = floor_block_at_offset(raft->floor_block);
	raft->floor_z_int = block->height;
	raft->floor_z_fraction = 0u;
	raft->z = raft->floor_z;
	raft->x = block->x_min;
	raft->x -= 0x10000u;
	current_object->river_raft_spawner.last_raft_y = raft->y;
	current_object->river_raft_spawner.last_raft_speed = raft->speed;
	struct object *foam = object_or_held(allocate_object(), raft);
	foam->sprite_flags = raft->sprite_flags;
	foam->sprite_offset_x = raft->sprite_offset_x;
	foam->sprite_offset_y = raft->sprite_offset_y;
	foam->flags = 0u;
	foam->river_raft_foam.unused_state = 0u;
	foam->sprite_palette = 0xB190u;
	foam->handler = river_raft_foam_update;
	foam->animation = river_raft_foam_animation_data;
	foam->animation_frame = 0xFFu;
	foam->animation_timer = 0;
	foam->animation_speed = 4;
	foam->parent = raft;
	raft->child = foam;
}

/* A raft spawner, removed at end_position; far enough on it unlocks the goal. When its last raft has
   drifted down to it and the waterfall is downstream, it launches its list of rafts, over again if the list
   says so. It moves upstream with the camera. */
void river_raft_spawner_update(void)
{
	if (current_object->river_raft_spawner.end_position <= game->scroll_position)
	{
		delete_current_object();
		return;
	}
	if (game->scroll_position >= 39936u)
		game->goal_unlocked = 0xFFu;
	current_object->river_raft_spawner.last_raft_y += current_object->river_raft_spawner.last_raft_speed >> 8;
	if ((current_object->river_raft_spawner.last_raft_y >> 16) >= current_object->y_int && object_or_first(game->group_leaders[0u])->y_int >= current_object->y_int)
	{
		while (current_object->river_raft_spawner.entry->distance >= 0 && game->free_object_count >= 2)
			launch_river_raft();
		if (current_object->river_raft_spawner.entry->distance == -32768)
			current_object->river_raft_spawner.entry = current_object->river_raft_spawner.list_start;
	}
	river_raft_spawner_follow_camera();
}

/* Removes a raft that has left the screen, and its foam. */
static void delete_river_raft(void)
{
	current_object = current_object->child;
	current_object->flags |= FLAG_OUT_OF_PLAY;
	delete_current_object();
}

/* river_raft_update.state */
enum raft_state
{
	RAFT_START,
	RAFT_DRIFTING,
	RAFT_AT_THE_EDGE,    /* the waterfall at its far end */
	RAFT_FALLING,
	RAFT_START_AGAIN,
};

/* The raft rides 2 higher than its floor while something stands on it. */
static void float_river_raft(void)
{
	current_object->y += current_object->speed_y;
	current_object->z_int = current_object->floor_z_int;
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
		current_object->z_int += 2;
}

/* A raft drifting with its foam, until the waterfall is at its far end. */
static void drift_river_raft(void)
{
	float_river_raft();
	project_object();
	add_to_platform_list();
	if (object_or_first(game->group_leaders[0u])->y_int <= (int16_t)(current_object->y_int + current_object->hitbox_size_y))
		current_object->river_raft_update.state++;

	int16_t draw_depth = current_object->screen_y - current_object->sprite_offset_y - 16u;

	if (draw_depth <= -16)
		draw_depth = -15;
	current_object->draw_depth = draw_depth;
	current_object = current_object->child;
	queue_sprite_at_depth(object_cursor->draw_depth);
	current_object = object_cursor;
	queue_sprite_at_depth(current_object->draw_depth);
}

/* A raft at the edge: with the waterfall at its middle it loses its foam and tips over. */
static void ride_river_raft_to_the_edge(void)
{
	float_river_raft();
	add_to_platform_list();
	if (object_or_first(game->group_leaders[0u])->y_int <= (int16_t)(current_object->y_int + (current_object->hitbox_size_y >> 1)))
	{
		current_object->river_raft_update.state++;
		current_object->animation = river_raft_fall_animation_data;
		current_object->animation_frame = 0xFFu;
		current_object->animation_speed = 4;
		current_object->animation_timer = 0;
		current_object->sprite_frame = current_object->animation->frames[0];
		current_object->sprite_flags = 0x1000u;
		current_object->sprite_offset_x = 0;
		current_object->sprite_offset_y = 0;
		current_object->x_int += 22u;
		current_object->y_int += 68u;
		current_object->speed_z = 0;
		current_object->child->flags |= FLAG_OUT_OF_PLAY;
	}
	project_object();
	current_object->draw_depth = current_object->screen_y - current_object->sprite_offset_y - 16u;
	current_object = current_object->child;
	if ((current_object->flags & FLAG_OUT_OF_PLAY) == 0u)
		queue_sprite_at_depth(object_cursor->draw_depth);
	current_object = object_cursor;
	queue_sprite_at_depth(current_object->draw_depth);
}

/* A raft going over the waterfall, until it is below the screen. */
static void drop_river_raft(void)
{
	if (current_object->screen_y >= 232 || check_left_screen())
	{
		delete_current_object();
		return;
	}
	current_object->y += current_object->speed_y;
	current_object->speed_z += 0x2000u;
	current_object->z += current_object->speed_z;
	if (current_object->animation_speed >= 0 && animate().at_last_step)
		current_object->animation_speed = -1;
	current_object->sprite_palette = river_raft_fall_palettes[current_object->animation_frame];
	project_object();
	queue_sprite_at_depth(current_object->screen_y - current_object->sprite_offset_y - 16u);
}

/* A raft drifting down the river, a platform with its foam, sitting lower while something stands on it;
   removed off screen. When the waterfall reaches its far end and then its middle, it loses the foam and
   tips over the edge. */
void river_raft_update(void)
{
	switch (current_object->river_raft_update.state)
	{
	case RAFT_START:
	case RAFT_START_AGAIN:
		current_object->river_raft_update.state++;
		current_object->speed_y = (uint32_t)current_object->speed >> 8;
		current_object->speed_x = 0;
		project_object();
		return;
	case RAFT_DRIFTING:
		if (check_left_screen())
		{
			delete_river_raft();
			return;
		}
		drift_river_raft();
		return;
	case RAFT_AT_THE_EDGE:
		if (check_left_screen())
		{
			delete_river_raft();
			return;
		}
		ride_river_raft_to_the_edge();
		return;
	case RAFT_FALLING:
		drop_river_raft();
		return;
	}
}

/* A raft's foam: stays on its raft and animates; the raft draws it, and takes it out of play when it leaves
   the screen or tips over. */
void river_raft_foam_update(void)
{
	if ((current_object->flags & FLAG_OUT_OF_PLAY) != 0u)
	{
		delete_current_object();
		return;
	}
	const struct object *raft = current_object->parent;
	current_object->screen_x = raft->screen_x;
	current_object->screen_y = raft->screen_y;
	animate();
}

/* Unused: sets up a sprite that stands on its floor with a recoloured copy of itself and two clip
   entries. */
void clipped_copy_sprite_start(void)
{
	current_object->sprite_flags = 4u;
	current_object->sprite_scale = 0x100;
	current_object->sprite_frame = 0x7058u;
	current_object->sprite_palette = 0x5050u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
	if (game->free_object_count <= 0 || game->free_piece_count < 2)
		return;
	struct object *copy = take_free_object();
	copy_object(copy, current_object);
	copy->sprite_palette |= 0x8000u;
	copy->sprite_palette &= 0x9FFFu;
	current_object->clipped_copy_sprite.copy_object = copy;
	add_clip_entry(add_clip_entry(current_object));
	current_object->handler = clipped_copy_sprite_update;
}

/* Unused: draws that sprite, cut a little above its floor, and its copy, until it leaves the screen. */
void clipped_copy_sprite_update(void)
{
	if (!check_left_screen())
	{
		update_screen_position();
		current_object->draw_depth = ((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y;

		const uint16_t depth = current_object->draw_depth;
		current_object = current_object->child->child;
		queue_sprite_at_depth(depth);
		current_object = object_cursor;
		queue_sprite_at_depth(current_object->draw_depth);
		const uint32_t screen_y = point_to_screen(current_object->floor_z - 0x600000, current_object->projected_y);
		current_object = current_object->child;
		current_object->sprite_flags &= ~0xFFFu;
		current_object->sprite_flags |= screen_y & 0xFFFu;
		queue_sprite_at_depth(object_cursor->draw_depth);
		current_object = object_cursor->clipped_copy_sprite.copy_object;
		current_object->screen_x = object_cursor->screen_x;
		current_object->screen_y = object_cursor->screen_y;
		queue_sprite_at_depth(object_cursor->draw_depth);
		return;
	}
	current_object = object_cursor->clipped_copy_sprite.copy_object;
	push_free_object();
	current_object = object_cursor->child;
	free_piece(current_object->child);
	free_piece(current_object);
	delete_current_object();
}

/* Sets up the invisible front of geysers of the spawn's index, with its list of single geysers, its path
   and its pattern of rows; with an object free, its box that hurts. */
void geyser_front_init(void)
{
	const struct geyser_front_record *record = record_at(geyser_fronts_data, geyser_fronts[current_object->sprite_frame]);

	current_object->z_int = record->start_z;
	current_object->z_fraction = 0u;
	current_object->geyser_front.top_height = record->top_height;
	current_object->geyser_front.next_listed_geyser = record_at(geyser_lists_data, record->geyser_list);
	current_object->geyser_front.path = (const void *)(record + 1);
	find_floor();
	current_object->geyser_row_z = current_object->z_int + 48;
	project_object();
	current_object->geyser_front.fixed_projected_x = current_object->projected_x * 0x10000;
	current_object->geyser_front.projected_x_fraction = 0u;
	current_object->geyser_front.row_pattern = record_at(geyser_row_patterns_data, geyser_row_patterns[current_object->sprite_frame]);
	current_object->chaser.holding_back = 0u;
	current_object->chaser.wait_timer = 0;
	game->geyser_front_start = 0u;
	current_object->geyser_front.sound_timer = 0;
	struct object *hazard_box = take_free_object();
	if (hazard_box != NULL)
	{
		hazard_box->hitbox_height = 64u;
		hazard_box->hitbox_size_x = 48u;
		hazard_box->hitbox_size_y = 192u;
		hazard_box->flags = FLAG_BOX;
		hazard_box->hitbox_offset_x = 0;
		hazard_box->hitbox_offset_y = 0;
		hazard_box->direction = 0x300u;
		hazard_box->kind = CONTACT_GEYSER_FRONT;
		current_object->child = hazard_box;
		current_object->handler = geyser_front_wait;
	}
}

/* The geyser front before it rises: it makes its listed geysers as the scroll reaches them, and starts once
   geyser_front_start is set or the scroll is far enough. */
void geyser_front_wait(void)
{
	spawn_listed_geyser();
	if (game->geyser_front_start == 0u)
	{
		const uint16_t start_position = current_object->sprite_frame != 0u ? 33792u : 25856u;

		if (game->scroll_position < start_position)
			return;
	}
	current_object->handler = geyser_front_rise;
}

/* The rising geyser front, a chaser: it follows its path while play goes on, and holds back while a player
   is in trouble, is dropping in, or none is in play. */
void geyser_front_rise(void)
{
	const uint32_t flags = current_object->flags;

	current_object->flags = flags | FRONT_STARTED;
	if ((flags & FRONT_STARTED) == 0u)
	{
		geyser_front_read_script();
		return;
	}
	if (current_object->chaser.holding_back == 0u)
	{
		if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
		{
			geyser_front_read_script();
			return;
		}
		current_object->chaser.holding_back = 0xFFu;
		current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
		current_object->chaser.base_speed = 0;
		current_object->chaser.hold_start_position = game->scroll_position;
		current_object->chaser.hold_timer = 255u;
		current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
		current_object->chaser.screen_threshold = 304;
	}
	geyser_front_rise_step();
}

/* The geyser front's path: with no wait left, once scroll_position reaches the entry's position or the
   front has risen to its z limit, it loads the entry's screen_threshold, catch_up_factor, base_speed and
   wait_timer, or at the path's end frees its hazard box and is removed; then geyser_front_rise_step. */
void geyser_front_read_script(void)
{
	if (current_object->chaser.wait_timer == 0)
	{
		const struct chase_step_with_limit *step = current_object->geyser_front.path;

		if (game->scroll_position >= step->position || step->limit >= current_object->z_int)
		{
			if (step->catch_up_factor < 0)
			{
				current_object = current_object->child;
				push_free_object();
				delete_current_object();
				return;
			}
			load_chaser_step(step->screen_threshold, step->catch_up_factor, step->base_speed, step->wait);
			current_object->geyser_front.path = step + 1;
		}
	}
	geyser_front_rise_step();
}

/* base_speed within screen_threshold; further behind, the front stops waiting and holding back, and
   catches up. */
static int16_t geyser_front_chase_speed(void)
{
	update_screen_position();
	if (current_object->screen_y <= current_object->chaser.screen_threshold)
		return current_object->chaser.base_speed;
	current_object->chaser.wait_timer = 0;
	if (current_object->chaser.holding_back != 0u)
		release_chaser();
	return chaser_catch_up_speed();
}

/* A step of the geyser front: it keeps its speed while close and catches up with the camera when left
   behind; then it climbs the floor's slope with its box below it, makes a row of geysers every 48 of rise,
   and at its top the line of geysers. */
void geyser_front_rise_step(void)
{
	int16_t speed = 0;

	if (current_object->chaser.holding_back == 0u)
		speed = geyser_front_chase_speed();
	else if ((int16_t)(game->scroll_position - current_object->chaser.hold_start_position) >= 768)
	{
		release_chaser();
		speed = chaser_catch_up_speed();
	}
	else
	{
		if (game->no_player_in_play != 0u)
			current_object->chaser.hold_timer = 255u;
		if (current_object->chaser.hold_timer-- == 0u)
		{
			release_chaser();
			speed = chaser_catch_up_speed();
		}
		else
			speed = geyser_front_chase_speed();
	}
	game->chaser_speed = speed;
	if (current_object->chaser.wait_timer-- <= 1)
	{
		const struct floor_attribute_record *attribute = record_at(floor_types_data, current_object->floor_attribute);
		const uint32_t slope_step = ((uint32_t)attribute->x_per_rise * game->chaser_speed) >> 4;
		current_object->chaser.wait_timer = 0;
		current_object->z -= (uint32_t)game->chaser_speed << 12;
		if (attribute->axis != 0u)
			current_object->geyser_front.fixed_projected_x -= slope_step;
		else
			current_object->geyser_front.fixed_projected_x += slope_step;
		current_object->projected_x = current_object->geyser_front.fixed_projected_x >> 16;
		current_object->projected_y -= slope_step >> 1;
		uint32_t point_x = current_object->geyser_front.fixed_projected_x;
		uint32_t point_y = current_object->projected_y * 2u;

		unproject_point(&point_x, &point_y);
		current_object->x = point_x;
		current_object->y = point_y;
	}
	current_object = current_object->child;
	current_object->x = object_cursor->x;
	current_object->x_int -= 16u;
	current_object->y = object_cursor->y;
	current_object->z = object_cursor->z;
	current_object->z_int += current_object->hitbox_height;
	current_object->z_int += 96u;
	add_to_touchable_list();
	current_object = object_cursor;
	spawn_listed_geyser();
	current_object->flags &= ~FRONT_ROW_SPAWNED;
	if (current_object->z_int <= current_object->geyser_front.top_height)
	{
		current_object->geyser_front.top_height = 0;
		spawn_geyser_line();
		geyser_front_spawn_geyser_row();
		return;
	}
	if ((int16_t)(current_object->geyser_row_z - current_object->z_int) < 48)
	{
		geyser_front_rise_sound();
		return;
	}
	geyser_front_spawn_geyser_row();
}

/* A row of five geysers across the front, each with its own delay; the geysers of earlier rows then go one
   depth back. The front's height is left in stale_depth. */
void geyser_front_spawn_geyser_row(void)
{
	current_object->flags |= FRONT_ROW_SPAWNED;
	current_object->geyser_row_z = current_object->z_int;
	game->geysers_left = 5;
	if (game->free_object_count < game->geysers_left)
		return;
	game->geyser_y = current_object->y;
	game->geyser_y_int += 16;
	const uint8_t *row_pattern = current_object->geyser_front.row_pattern;
	game->geyser_delay_cursor = record_at(geyser_row_delays_data, row_pattern[0] * 10u);
	current_object->geyser_front.row_pattern = row_pattern + 1;
	for (; game->geysers_left > 0; game->geysers_left--)
	{
		const uint32_t y = game->geyser_y;
		const uint16_t wait = *game->geyser_delay_cursor;

		game->geyser_y_int += 46;
		game->geyser_delay_cursor = game->geyser_delay_cursor + 1;
		spawn_geyser(current_object->x, y, current_object->z, wait);
	}
	geyser_front_rise_sound();
	stale_depth = current_object->z;
}

/* The geyser front's rumble, while it is on screen. */
void geyser_front_rise_sound(void)
{
	if (current_object->screen_y <= 304 && current_object->geyser_front.sound_timer-- <= 1)
	{
		current_object->geyser_front.sound_timer = 50;
		play_sound(SOUND_WIND);
	}
}

/* Makes the front's next listed geyser once the scroll reaches it; it waits for its own place in the
   scroll. Its height is left in stale_depth. */
void spawn_listed_geyser(void)
{
	const struct listed_geyser *record = current_object->geyser_front.next_listed_geyser;

	if (record->position > game->scroll_position)
		return;
	stale_depth = 0;
	current_object->geyser_front.next_listed_geyser = record + 1;
	struct object *geyser = spawn_geyser((uint32_t)record->x << 16, (uint32_t)record->y << 16, (uint32_t)record->z << 16, record->erupt_position);
	if (geyser != NULL)
	{
		geyser->flags |= GEYSER_LISTED;
		geyser->animation_speed = 32;
	}
}

/* Makes a geyser that hurts, waiting 'wait' under the front; NULL with no free object. */
struct object *spawn_geyser(uint32_t x, uint32_t y, uint32_t z, uint16_t wait)
{
	struct object *geyser = allocate_object();

	if (geyser != NULL)
	{
		geyser->x = x;
		geyser->y = y;
		geyser->z = z;
		geyser->geyser.erupt_delay = wait;
		geyser->sprite_flags = 0x1000u;
		geyser->sprite_frame = 0x5DA0u;
		geyser->sprite_palette = 0x8280u;
		geyser->hitbox_size_x = 32u;
		geyser->hitbox_size_y = 48u;
		geyser->hitbox_height = 32u;
		geyser->kind = CONTACT_GEYSER;
		geyser->geyser.draw_depth = 239u;
		geyser->handler = geyser_wait;
		geyser->direction = 0x300u;
		geyser->sprite_offset_x = 0;
		geyser->sprite_offset_y = -16;
		geyser->flags = FLAG_BOX;
		geyser->hitbox_offset_x = -5;
		geyser->hitbox_offset_y = -24;
		geyser->parent = current_object;
		geyser->animation_speed = 8;
		geyser->animation_timer = 0;
		geyser->animation_frame = 0xFFu;
		geyser->animation = geyser_animation_data;
	}
	return geyser;
}

/* A geyser waiting to erupt: a listed one is drawn and waits for the scroll; one of a row counts down
   unseen, a depth back with every new row. Neither does while the front holds back. */
void geyser_wait(void)
{
	project_object();
	current_object->anchor_x = current_object->projected_x;
	current_object->anchor_y = current_object->projected_y_int;
	if ((current_object->flags & GEYSER_LISTED) != 0u)
	{
		if (current_object->parent->chaser.holding_back == 0u && current_object->geyser.erupt_delay <= game->scroll_position)
			current_object->handler = geyser_erupt;
		queue_sprite();
		return;
	}
	if ((current_object->parent->flags & FRONT_ROW_SPAWNED) != 0u)
		current_object->geyser.draw_depth--;
	if (current_object->parent->chaser.holding_back == 0u && (int16_t)current_object->geyser.erupt_delay-- <= 1)
		current_object->handler = geyser_erupt;
}

/* An erupting geyser: the ground cracks, then the jet of water, which can be touched; removed below the
   screen. */
void geyser_erupt(void)
{
	if ((int8_t)current_object->animation_frame >= 3)
		current_object->animation_speed = 2;
	if (animate_around_anchor())
		current_object->animation = geyser_jet_animation_data;
	if (current_object->animation_frame == 3u && current_object->animation_timer == current_object->animation_speed)
		play_sound(SOUND_BLAST);
	update_screen_position();
	if (current_object->screen_y > 384)
	{
		delete_current_object();
		return;
	}
	if (current_object->animation == geyser_jet_animation_data || (int8_t)current_object->animation_frame > 3)
		add_to_touchable_list();
	if ((current_object->parent->flags & FRONT_ROW_SPAWNED) != 0u)
		current_object->geyser.draw_depth--;
	if ((current_object->flags & GEYSER_LISTED) != 0u || (current_object->animation != geyser_jet_animation_data && (int8_t)current_object->animation_frame < 4))
	{
		queue_sprite();
		return;
	}
	queue_sprite_at_depth(current_object->geyser.draw_depth);
}

/* Spawns the waterfall as a group leader from its record, a sprite of many parts. With no piece free for
   the parts it is left unset. False with no object free. */
bool spawn_waterfall(const struct leader_spawn *record)
{
	struct object *waterfall = allocate_object_outside_loop();
	if (waterfall == NULL)
		return false;
	if (game->free_piece_count == 0)
		return true;
	game->group_leaders[record->leader & 3u] = waterfall;
	waterfall->x_int = record->x;
	waterfall->x_fraction = 0u;
	waterfall->y_int = record->y;
	waterfall->y_fraction = 0u;
	waterfall->z_int = record->z;
	waterfall->z_fraction = 0u;
	waterfall->floor_z = waterfall->z;
	waterfall->direction = record->direction;
	waterfall->waterfall.path = record_at(group_leader_data_data, record->path);
	waterfall->handler = waterfall_move;
	waterfall->sprite_flags = 0xD00Au;
	waterfall->flags = 0u;
	waterfall->sprite_offset_x = 0;
	waterfall->sprite_offset_y = 0;
	waterfall->chaser.holding_back = 0u;
	waterfall->waterfall.sound_timer = 0u;
	waterfall->chaser.wait_timer = 1;
	waterfall->animation = waterfall_animation_data;
	waterfall->animation_frame = 0u;
	waterfall->animation_speed = 3;
	waterfall->animation_timer = 0;
	struct object *parts = allocate_piece();
	waterfall->part_list = hold_part_list(parts, waterfall_parts_data, 26u);
	return true;
}

/* The waterfall, a chaser moving up the river: it follows its path while play goes on, and holds back while
   a player is in trouble, is dropping in, or none is in play. */
void waterfall_move(void)
{
	const uint32_t flags = current_object->flags;

	current_object->flags = flags | FLAG_SCRIPT_STARTED;
	if ((flags & FLAG_SCRIPT_STARTED) == 0u)
	{
		waterfall_read_script();
		return;
	}
	if (current_object->chaser.holding_back == 0u)
	{
		if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
		{
			waterfall_read_script();
			return;
		}
		current_object->chaser.holding_back = 0xFFu;
		current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
		current_object->chaser.base_speed = 0;
		current_object->chaser.hold_start_position = game->scroll_position;
		current_object->chaser.hold_timer = 255u;
		current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
		current_object->chaser.screen_threshold = 352;
	}
	waterfall_move_step();
}

/* The waterfall's path: once wait_timer has run out and scroll_position reaches the entry's position it
   loads the entry's screen_threshold, catch_up_factor, base_speed and wait_timer, or at the path's end
   frees its part list and is removed; then waterfall_move_step. */
void waterfall_read_script(void)
{
	if (current_object->chaser.wait_timer-- <= 1)
	{
		const struct chase_step_at_scroll *step = current_object->waterfall.path;

		current_object->chaser.wait_timer = 0;
		if (game->scroll_position >= step->position)
		{
			if (step->catch_up_factor < 0)
			{
				free_piece(part_list_holder(current_object->part_list));
				delete_current_object();
				return;
			}
			load_chaser_step(step->screen_threshold, step->catch_up_factor, step->base_speed, step->wait);
			current_object->waterfall.path = step + 1;
		}
	}
	waterfall_move_step();
}

/* The waterfall keeps its speed while on screen; left behind, it stops waiting and catches up. */
static int16_t waterfall_chase_speed(void)
{
	if (current_object->screen_x <= current_object->chaser.screen_threshold && current_object->screen_y <= 224)
		return current_object->chaser.base_speed;
	current_object->chaser.wait_timer = 0;
	if (current_object->chaser.holding_back != 0u)
		release_chaser();
	return chaser_catch_up_speed();
}

/* A step of the waterfall: it moves up the river, starts the geyser front from far enough, roars every
   second unless the map is shown, and is drawn. */
void waterfall_move_step(void)
{
	int16_t speed = 0;

	find_floor();
	project_object();
	if (current_object->chaser.holding_back == 0u)
		speed = waterfall_chase_speed();
	else if ((int16_t)(game->scroll_position - current_object->chaser.hold_start_position) >= 768)
	{
		release_chaser();
		speed = chaser_catch_up_speed();
	}
	else
	{
		if (game->no_player_in_play != 0u)
			current_object->chaser.hold_timer = 255u;
		if (current_object->chaser.hold_timer-- == 0u)
		{
			release_chaser();
			speed = chaser_catch_up_speed();
		}
		else
			speed = waterfall_chase_speed();
	}
	game->chaser_speed = speed;
	if (current_object->chaser.wait_timer <= 0)
		current_object->y -= (uint32_t)game->chaser_speed << 12;
	if (current_object->y_int <= 5248)
		game->geyser_front_start = 0xFFu;
	if (game->map_screen_active == 0u && (int16_t)current_object->waterfall.sound_timer-- <= 1)
	{
		current_object->waterfall.sound_timer = 60u;
		play_sound(SOUND_FLOW);
	}
	animate_all_parts();
	queue_sprite_at_depth(current_object->screen_y - 96u);
}

/* the river's state */
enum water_state
{
	WATER_PLACE,
	WATER_AHEAD_OF_THE_FALL,
	WATER_REACHED,    /* takes its clip entries */
	WATER_CUT,        /* cut at the waterfall's line */
	WATER_PLACE_AGAIN,
};

/* A row of river water drawn whole, in step with the waterfall; removed below the screen. */
static void draw_river_water_row(void)
{
	if (current_object->screen_y > 232)
	{
		delete_current_object();
		return;
	}
	current_object->sprite_frame = current_object->animation->frames[current_object->parent->animation_frame];
	update_screen_position();
	if ((uint16_t)(current_object->screen_x + 16) >= 417u || current_object->screen_y <= -176)
		return;
	queue_sprite_at_depth(current_object->screen_y + current_object->group_member.depth_offset);
}

/* The row moves on once the waterfall reaches it. */
static void check_waterfall_reached_row(void)
{
	if (current_object->parent->y_int <= current_object->y_int)
		current_object->member_state++;
}

/* A row of the river's water. Once the waterfall reaches it, two clip entries cut it at the waterfall's
   line; with the waterfall well past, it goes. */
void river_water_update(void)
{
	const struct object *waterfall = NULL;

	switch (current_object->member_state)
	{
	case WATER_PLACE:
	case WATER_PLACE_AGAIN:
		project_object();
		current_object->member_state++;
		check_waterfall_reached_row();
		draw_river_water_row();
		return;
	case WATER_AHEAD_OF_THE_FALL:
		check_waterfall_reached_row();
		draw_river_water_row();
		return;
	case WATER_REACHED:
		if (game->free_piece_count < 2)
		{
			draw_river_water_row();
			return;
		}
		current_object->member_state++;
		add_clip_entry(add_clip_entry(current_object));
		/* fall through */
	case WATER_CUT:
		current_object->sprite_frame = current_object->animation->frames[current_object->parent->animation_frame];
		update_screen_position();
		waterfall = current_object->parent;
		if ((int16_t)(current_object->y_int - 92) < waterfall->y_int)
		{
			uint32_t clip_x = current_object->x;
			uint32_t point_y = waterfall->y;

			project_point(current_object->floor_z, &clip_x, &point_y);
			current_object->child->sprite_scale = clip_x;
			if ((uint16_t)(current_object->screen_x + 16) < 417u)
			{
				/* the second clip entry, the row, then the first clip entry */
				current_object->draw_depth = current_object->screen_y + current_object->group_member.depth_offset;
				current_object = current_object->child->child;
				queue_sprite_at_depth(object_cursor->draw_depth);
				current_object = object_cursor;
				queue_sprite_at_depth(object_cursor->draw_depth);
				current_object = current_object->child;
				queue_sprite_at_depth(object_cursor->draw_depth);
			}
			return;
		}
		free_piece(current_object->child);
		current_object = current_object->child;
		free_piece(current_object->child);
		delete_current_object();
		return;
	}
}

/* Sets up a stone block at the place of the spawn's index. */
void stone_block_init(void)
{
	const struct stone_block_position *record = &stone_block_positions[current_object->sprite_frame];

	current_object->x_int = record->x;
	current_object->x_fraction = 0u;
	current_object->y_int = record->y;
	current_object->y_fraction = 0u;
	current_object->z_int = record->z;
	current_object->z_fraction = 0u;
	current_object->stone_block.depth_offset = record->depth_offset;
	current_object->sprite_flags = 0x1000u;
	current_object->sprite_frame = 0x8A00u;
	current_object->sprite_palette = 0x9120u;
	current_object->flags = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	project_object();
	current_object->handler = stone_block_draw;
}

/* A stone block, drawn until it leaves the screen. */
void stone_block_draw(void)
{
	if (check_left_screen())
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	queue_sprite_at_depth(current_object->screen_y + current_object->stone_block.depth_offset);
}

/* When the geyser front reaches its top: makes the invisible geyser line at
   geyser_line_starts[sprite_frame] (x, y, z, and its path in geyser_line_scripts); handler
   geyser_line_move. */
void spawn_geyser_line(void)
{
	struct object *line = allocate_object();

	if (line == NULL)
		return;
	const struct geyser_line_start *start = &geyser_line_starts[current_object->sprite_frame];
	line->x_int = start->x;
	line->x_fraction = 0u;
	line->y_int = start->y;
	line->y_fraction = 0u;
	line->z_int = start->z;
	line->z_fraction = 0u;
	line->floor_z = line->z;
	line->geyser_line.path = record_at(geyser_line_scripts_data, start->script);
	line->chaser.holding_back = 0u;
	line->chaser.wait_timer = 0;
	line->flags = 0u;
	line->handler = geyser_line_move;
	line->geyser_line.travel = 0;
}

/* Moves the geyser line up, a burst every 768 of travel. The distance keeps the upper half of leftover
   (kept bug). */
static void advance_geyser_line(uint32_t leftover)
{
	const uint32_t distance = (leftover & ~0xFFFFu) | (uint16_t)current_object->geyser_line.speed;

	current_object->geyser_line.travel += distance;
	current_object->y -= distance << 12;
	if (current_object->geyser_line.travel >= 768)
	{
		spawn_geyser_burst();
		current_object->geyser_line.travel = 0;
	}
}

/* The invisible geyser line: it follows its script, bursting as it goes and once more at the end. After a
   player mishap it stands still for a while. */
void geyser_line_move(void)
{
	if (current_object->chaser.holding_back == 0u)
	{
		if (game->no_player_in_play != 0u || game->player_mishap != 0u || game->player_dropping_in != 0u)
		{
			current_object->chaser.holding_back = 0xFFu;
			current_object->chaser.hold_start_position = game->scroll_position;
			current_object->chaser.hold_timer = 255u;
		}
		else if (current_object->chaser.wait_timer-- <= 1)
		{
			const struct geyser_line_step *step = current_object->geyser_line.path;

			current_object->chaser.wait_timer = 0;
			if (game->scroll_position >= step->position || current_object->y_int <= step->y_limit)
			{
				if (step->wait < 0)
				{
					spawn_geyser_burst();
					delete_current_object();
					return;
				}
				current_object->geyser_line.speed = step->speed;
				current_object->chaser.wait_timer = step->wait;
				current_object->geyser_line.path = step + 1;
			}
		}
	}
	project_object();
	uint32_t screen_y = (int32_t)((uint32_t)current_object->projected_y + current_object->z) >> 16;
	if (current_object->chaser.holding_back != 0u)
	{
		if ((int16_t)(game->scroll_position - current_object->chaser.hold_start_position) < 768)
		{
			if (game->no_player_in_play != 0u)
				current_object->chaser.hold_timer = 255u;
			if (current_object->chaser.hold_timer-- != 0u)
				return;
		}
		current_object->chaser.holding_back = 0u;
	}
	advance_geyser_line(screen_y);
}

/* Makes a geyser burst, which hurts, at the line's place. */
void spawn_geyser_burst(void)
{
	struct object *burst = allocate_object();

	if (burst == NULL)
		return;
	burst->sprite_flags = 0x1004u;
	burst->sprite_palette = 0x9130u;
	burst->handler = geyser_burst_start;
	burst->hitbox_size_x = 48u;
	burst->hitbox_size_y = 48u;
	burst->hitbox_offset_x = 0;
	burst->hitbox_offset_y = 0;
	burst->sprite_offset_x = 20;
	burst->sprite_offset_y = 8;
	burst->hitbox_height = 160u;
	burst->flags = FLAG_BOX;
	burst->kind = CONTACT_GEYSER_FRONT;
	burst->direction = 0x100u;
	burst->animation = geyser_burst_animation_data;
	burst->animation_frame = 0xFFu;
	burst->animation_speed = 6;
	burst->animation_timer = 0;
	burst->x = current_object->x;
	burst->y = current_object->y;
	burst->z = current_object->z;
}

/* Places a geyser burst on screen (project_object) and hands it to geyser_burst_erupt from the next
   frame. */
void geyser_burst_start(void)
{
	project_object();
	current_object->handler = geyser_burst_erupt;
}

/* A geyser burst: the ground cracks and bursts, then it sprays, and only then can it be touched; removed
   off screen. */
void geyser_burst_erupt(void)
{
	if (is_off_screen())
	{
		delete_current_object();
		return;
	}
	bool at_last_step = animate().at_last_step;
	if (current_object->animation != geyser_burst_spray_animation_data)
	{
		if (current_object->animation_frame == 4u)
			current_object->animation_speed = 2;
		else if (at_last_step)
			current_object->animation = geyser_burst_spray_animation_data;
	}
	if (current_object->animation != geyser_burst_spray_animation_data && current_object->animation_frame == 4u && current_object->animation_speed == current_object->animation_timer)
		play_sound(SOUND_BLAST);
	update_screen_position();
	if (current_object->animation == geyser_burst_spray_animation_data)
		add_to_touchable_list();
	queue_sprite_at_depth(current_object->screen_y - 16u);
}

/* Sets up the propeller machine as the chaser, a sprite of many parts with a zone behind it; with no object
   free for its parts it tries again next frame. */
void propeller_machine_init(void)
{
	current_object->propeller_machine.path = propeller_machine_path_data;
	current_object->sprite_flags = 0xD004u;
	current_object->kind = CONTACT_ROLLER;
	current_object->flags = FLAG_SENDS_ITS_WAY | FLAG_BOX;
	current_object->hitbox_size_x = 242u;
	current_object->hitbox_size_y = 128u;
	current_object->direction = 0x200u;
	current_object->hitbox_height = 240u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = -8;
	current_object->hitbox_offset_x = -8;
	current_object->hitbox_offset_y = -112;
	game->chaser_object = current_object;
	current_object->propeller_machine.sound_timer = 0u;
	current_object->animation = propeller_machine_animation_data;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 5;
	current_object->animation_timer = 0;
	current_object->chaser.holding_back = 0u;
	current_object->chaser.wait_timer = 0;
	current_object->handler = propeller_machine_init;
	struct object *parts = take_free_object();
	if (parts != NULL)
	{
		current_object->part_list = hold_part_list(parts, propeller_machine_parts_data, 90u);
		spawn_chaser_back_zone(0u);
		current_object->handler = propeller_machine_chase;
	}
}

/* The propeller machine, a chaser moving down the river: it follows its path while play goes on, and holds
   back while a player is in trouble, is dropping in, or none is in play. */
void propeller_machine_chase(void)
{
	const uint32_t flags = current_object->flags;

	current_object->flags = flags | FLAG_SCRIPT_STARTED;
	if ((flags & FLAG_SCRIPT_STARTED) == 0u)
	{
		propeller_machine_read_script();
		return;
	}
	if (current_object->chaser.holding_back == 0u)
	{
		if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
		{
			propeller_machine_read_script();
			return;
		}
		current_object->chaser.holding_back = 0xFFu;
		current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
		current_object->chaser.base_speed = 0;
		current_object->chaser.hold_start_position = game->scroll_position;
		current_object->chaser.hold_timer = 255u;
		current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
		current_object->chaser.screen_threshold = -80;
	}
	propeller_machine_chase_step();
}

/* The propeller machine's path: the next entry once its wait is over and the scroll or the machine has
   reached it; at the path's end it is removed with its parts. */
void propeller_machine_read_script(void)
{
	if (current_object->chaser.wait_timer-- <= 1)
	{
		const struct chase_step_with_limit *step = current_object->propeller_machine.path;

		current_object->chaser.wait_timer = 0;
		if (step->position <= game->scroll_position || current_object->y_int >= step->limit)
		{
			if (step->catch_up_factor < 0)
			{
				current_object = part_list_holder(current_object->part_list);
				push_free_object();
				delete_current_object();
				return;
			}
			load_chaser_step(step->screen_threshold, step->catch_up_factor, step->base_speed, step->wait);
			current_object->propeller_machine.path = step + 1;
		}
	}
	propeller_machine_chase_step();
}

/* The next step of the machine's animation: the frame of part 4 and of parts 6 and 9, in its part list. */
static void turn_propellers(void)
{
	const struct frame_animation *animation = current_object->animation;
	uint16_t next_frame = current_object->animation_frame + 1u;

	if (animation->last_frame < (int16_t)next_frame)
		next_frame = 0u;
	current_object->animation_frame = next_frame;
	const struct propeller_machine_animation_step *frame_entry = (const struct propeller_machine_animation_step *)(const void *)animation->frames + next_frame;
	struct sprite_part *parts = ((struct sprite_part_list *)(uintptr_t)current_object->part_list)->parts;
	parts[4].frame = frame_entry->part_4_frame;
	parts[6].frame = frame_entry->parts_6_9_frame;
	parts[9].frame = frame_entry->parts_6_9_frame;
}

/* A step of the propeller machine: it moves at its speed, catching up when left behind, and turns its
   propellers. Far down the river its box is lower and then the geyser front starts. */
void propeller_machine_chase_step(void)
{
	if (current_object->chaser.holding_back != 0u)
	{
		if ((int16_t)(game->scroll_position - current_object->chaser.hold_start_position) >= 768)
			release_chaser();
		else
		{
			if (game->no_player_in_play != 0u)
				current_object->chaser.hold_timer = 255u;
			if (current_object->chaser.hold_timer-- == 0u)
				release_chaser();
		}
	}
	if (current_object->chaser.wait_timer <= 0)
	{
		int16_t move_speed = 0;

		if (current_object->chaser.screen_threshold <= current_object->screen_x)
			move_speed = current_object->chaser.base_speed;
		else
		{
			compute_camera_slope_speed(0);
			move_speed = chaser_speed_behind(game->camera_slope_speed_int);
		}
		game->chaser_speed = move_speed;
		current_object->y += (uint32_t)game->chaser_speed << 12;
	}
	if (current_object->animation_timer-- <= 1)
	{
		current_object->animation_timer = current_object->animation_speed;
		turn_propellers();
	}
	if (current_object->y_int >= 7088)
		game->geyser_front_start = 0xFFu;
	if (current_object->y_int >= 6912)
		current_object->hitbox_height = 104u;
	if (current_object->screen_y < 304)
	{
		if (current_object->screen_x < -128)
			current_object->propeller_machine.sound_timer = 0u;
		else if ((int16_t)current_object->propeller_machine.sound_timer-- <= 1)
		{
			current_object->propeller_machine.sound_timer = 60u;
			play_sound(SOUND_RUMBLE);
		}
	}
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
	add_to_zone_list();
	queue_sprite_at_depth(current_object->screen_y - 64u);
	/* who stands on it goes by this for its depth */
	current_object->draw_depth = (uint16_t)current_object->chaser.base_speed;
}

/* Sets up the barred gate. */
void barred_gate_init(void)
{
	current_object->sprite_flags = 0x1008u;
	current_object->sprite_frame = 0x9F00u;
	current_object->sprite_palette = 0x92F0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = -73;
	current_object->flags = 0u;
	current_object->animation = barred_gate_animation_data;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 2;
	current_object->animation_timer = 0;
	current_object->z = 0x1580000;
	project_object();
	current_object->anchor_x = current_object->projected_x;
	current_object->anchor_y = current_object->projected_y_int;
	current_object->handler = barred_gate_update;
}

/* The barred gate: it closes once barred_gate_closing is set, with a sound; removed off screen. */
void barred_gate_update(void)
{
	if (check_left_screen_margin(80u))
	{
		delete_current_object();
		return;
	}
	if ((int8_t)current_object->animation_frame >= 0 && game->barred_gate_closing != 0u && animate().at_last_step)
	{
		current_object->animation_frame = 0xFFu;
		play_sound(SOUND_STAB);
	}
	update_screen_position();
	queue_sprite_at_depth(current_object->screen_y - 64u);
}

/* Sets up the scene anchor at the place of the spawn's index, as scene_object. */
void scene_anchor_init(void)
{
	const struct object_start_place *record = &scene_anchor_positions[current_object->sprite_frame];

	current_object->x_int = record->x;
	current_object->x_fraction = 0u;
	current_object->y_int = record->y;
	current_object->y_fraction = 0u;
	current_object->floor_z_int = record->floor_z;
	current_object->floor_z_fraction = 0u;
	current_object->scene_anchor.end_position = record->end_position;
	current_object->handler = scene_anchor_update;
	game->scene_object = current_object;
}

/* The scene anchor, removed at end_position: it stays at one height on screen, and the players caught on
   the rope bridge drift toward it. */
void scene_anchor_update(void)
{
	if (current_object->scene_anchor.end_position <= game->scroll_position)
	{
		delete_current_object();
		return;
	}
	uint32_t point_x = current_object->x;
	uint32_t point_y = current_object->y;
	project_point(current_object->floor_z, &point_x, &point_y);
	current_object->z_int = current_object->floor_z_int + 160 - point_y;
	current_object->z_fraction = 0u;
}

/* Sets up the railing spawner. */
void railing_spawner_init(void)
{
	current_object->railing_spawner.last_spawn_position = 0u;
	current_object->z = 0x5200000;
	current_object->handler = railing_spawner_update;
}

/* The railing spawner: every 2048 of scroll it lays ten more railing segments, each after the last ones. */
void railing_spawner_update(void)
{
	struct object *segment = NULL;

	if (game->scroll_position >= 20480u)
	{
		delete_current_object();
		return;
	}
	if ((int16_t)(game->scroll_position - current_object->railing_spawner.last_spawn_position) < 2048 || game->free_object_count < 10)
		return;
	current_object->railing_spawner.last_spawn_position = game->scroll_position;
	game->railing_segments_left = 10;
	current_object->y_int += game->railing_segments_left * 184;
	game->railing_segment_y = current_object->y;
	for (; game->railing_segments_left > 0; game->railing_segments_left--)
	{
		segment = object_or_held(allocate_object(), segment);
		segment->sprite_flags = 0xD002u;
		segment->part_list = railing_parts_data;
		segment->flags = 0u;
		segment->sprite_offset_x = 0;
		segment->sprite_offset_y = 4;
		segment->handler = railing_segment_start;
		game->railing_segment_y_int -= 184;
		segment->x = current_object->x;
		segment->y = game->railing_segment_y;
		segment->z = current_object->z;
	}
}

/* Places a railing segment on screen (project_object) and hands it to railing_segment_draw from the next
   frame. */
void railing_segment_start(void)
{
	project_object();
	current_object->handler = railing_segment_draw;
}

/* A railing segment, drawn while on screen; removed off screen or far enough on. */
void railing_segment_draw(void)
{
	if (game->scroll_position >= 26368u || check_left_screen_margin(136u))
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	if ((uint16_t)(current_object->screen_x + 136u) >= 456u)
		return;
	queue_sprite_at_depth(current_object->screen_y + 64u);
}

/* a rope bridge plank's state */
enum plank_state
{
	PLANK_PLACE,
	PLANK_STANDING,
	PLANK_FALLING,
	PLANK_PLACE_AGAIN,
};

/* The plank's kind that says its bridge is the wide one */
#define WIDE_PLANK_KIND 48u

/* Gives a plank its two ropes, placed for its bridge's width. */
static void spawn_plank_ropes(void)
{
	const struct rope_bridge_rope_offset *rope_offset = current_object->kind == WIDE_PLANK_KIND ? wide_rope_bridge_rope_offsets_data : rope_plank_rope_0_dx_data;
	struct object *above = current_object, *rope = NULL;
	uint32_t i = 0;

	for (i = 0; i < 2u; i++, rope_offset++)
	{
		rope = object_or_held(allocate_piece(), rope);
		rope->sprite_flags = 0x1004u;
		rope->sprite_palette = 0x8290u;
		rope->sprite_frame = 0x9D18u;
		rope->projected_x = rope_offset->dx;
		rope->projected_y_fraction = rope_offset->dy;
		above->child = rope;
		rope->parent = above;
		above = rope;
	}
}

/* A standing plank eases to its sag, and starts falling once the leader has passed it along its bridge's
   heading (direction 0 and 4, 1, 2, 3: the four ways a bridge runs) or the bridge collapses. */
static void stand_rope_bridge_plank(void)
{
	bool passed = false;

	current_object->bridge_plank_sag_height = current_object->floor_z;

	const uint16_t *sags = current_object->bridge != 0u ? game->bridge_1_sags : game->bridge_0_sags;
	uint32_t sag = sags[current_object->member_number];

	if (sag < 0x100u)
		sag = 0u;
	current_object->bridge_plank_sag_height += sag << 8; /* the sag is 8.8, z 16.16 */
	current_object->bridge_plank_height += (int32_t)((uint32_t)current_object->bridge_plank_sag_height - current_object->bridge_plank_height) >> 2;
	current_object->z_int = current_object->bridge_plank_height_int;
	update_screen_position();
	if (game->rope_bridge_collapsing != 0u)
	{
		rope_bridge_plank_start_falling();
		return;
	}

	struct object *leader = current_object->parent;

	switch (current_object->direction)
	{
	case 0:
	case 4:
		passed = current_object->y_int <= leader->y_int;
		break;
	case 1:
		passed = leader->y_int <= current_object->y_int;
		break;
	case 2:
		passed = current_object->x_int <= leader->x_int;
		break;
	case 3:
		passed = leader->x_int <= current_object->x_int;
		break;
	default:
		return;
	}
	if (passed)
		rope_bridge_plank_start_falling();
	else
		rope_bridge_plank_check_rider_and_draw();
}

/* Whether the part list the object holds is one built in an object piece and not one of the program's data */
static bool part_list_is_built(const struct object *object)
{
	const uint8_t *list = object->part_list;

	return list >= (const uint8_t *)game && list < (const uint8_t *)(game + 1);
}

/* A falling plank tumbles down; below the screen it frees its ropes and goes. */
static void fall_rope_bridge_plank(void)
{
	current_object->speed_z += 0x6000;
	current_object->z += current_object->speed_z;
	if (current_object->animation_timer >= 0)
	{
		if ((current_object->sprite_flags & ~0xFFFu) != 0xD000u)
		{
			if (animate().at_last_step)
				current_object->animation_timer = -1;
		}
		else if (part_list_is_built(current_object))
		{
			if (animate_all_parts())
				current_object->animation_timer = -1;
		}
	}
	update_screen_position();
	if (current_object->screen_y <= 448)
	{
		draw_rope_bridge_ropes();
		queue_sprite_at_floor();
		return;
	}
	if (current_object->child != NULL)
	{
		free_piece(current_object->child);
		current_object = current_object->child;
		free_piece(current_object->child);
	}
	delete_current_object();
}

/* A rope bridge plank, every fourth with ropes. It eases down to its sag; once the group leader has passed
   it, or the bridge collapses, it falls and is gone below the screen. */
void rope_bridge_plank_update(void)
{
	switch (current_object->member_state)
	{
	case PLANK_PLACE:
	case PLANK_PLACE_AGAIN:
		project_object();
		current_object->child = NULL;
		if ((current_object->member_number & 3u) == 0u && game->free_piece_count >= 2)
			spawn_plank_ropes();
		current_object->member_state++;
		/* fall through */
	case PLANK_STANDING:
		stand_rope_bridge_plank();
		return;
	case PLANK_FALLING:
		fall_rope_bridge_plank();
		return;
	}
}

/* A plank starts falling; the fall of a bridge's last plank ends its sag. */
void rope_bridge_plank_start_falling(void)
{
	current_object->member_state++;
	const struct object *last_plank = game->bridge_0_last_plank;
	uint16_t *plank_count = &game->bridge_0_plank_count;
	if (current_object->bridge != 0u)
	{
		last_plank = game->bridge_1_last_plank;
		plank_count = &game->bridge_1_plank_count;
	}
	if (last_plank == current_object)
		*plank_count = 0u;
	current_object->speed_z = 0;
	current_object->animation_speed = 2;
	current_object->animation_timer = 0;
	current_object->animation_frame = 0u;
	if ((uint16_t)current_object->screen_x < 512u)
		play_sound(SOUND_BREAK_OFF);
	rope_bridge_plank_check_rider_and_draw();
}

/* A standing plank on screen: platform list, its ropes, and queued at its floor's screen y + depth_offset
   (kept in draw_depth). */
static void draw_rope_bridge_plank(void)
{
	if ((uint16_t)(current_object->screen_x + 80u) >= 432u)
		return;
	add_to_platform_list();
	draw_rope_bridge_ropes();
	uint16_t depth = ((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->group_member.depth_offset;
	current_object->draw_depth = depth;
	queue_sprite_at_depth(depth);
}

/* Notes in the plank's slot which half of it a heavy rider stands on: 0x80 the far one, else 0xFF. */
static void mark_plank_half_under_rider(const struct object *rider)
{
	uint8_t slot_mark = 0;

	switch (current_object->direction)
	{
	case 0:
	case 1:
	case 4:
		slot_mark = 0xFFu;
		if ((int16_t)((current_object->hitbox_size_x >> 1) + current_object->x_int) <= rider->x_int)
			slot_mark = 0x80u;
		break;
	case 2:
	case 3:
		slot_mark = 0xFFu;
		if ((int16_t)((current_object->hitbox_size_y >> 1) + current_object->y_int) <= rider->y_int)
			slot_mark = 0x80u;
		break;
	}
	game->bridge_slots[current_object->group_member.group_slot] = slot_mark;
}

/* Makes a marked plank a plain one of the noted half, with its ropes on the plain plank's places. */
static void become_half_plank(uint8_t slot_mark)
{
	switch (current_object->direction)
	{
	case 0:
	case 1:
	case 4:
		current_object->x_int += current_object->hitbox_size_x >> 1;
		current_object->floor_block += 0x16u;
		if (slot_mark != 0xFFu)
		{
			current_object->group_member.depth_offset *= 2;
			current_object->floor_block += 0x16u;
		}
		break;
	case 2:
	case 3:
		current_object->floor_block += 0x16u;
		if (slot_mark == 0xFFu)
		{
			current_object->y_int += current_object->hitbox_size_y >> 1;
			current_object->floor_block += 0x16u;
			current_object->group_member.depth_offset -= 40;
		}
		break;
	}
	set_sprite_of_table(current_object, bridge_plank_records_data);
	current_object->animation = data_link((current_object->member_number & 1u) != 0u ? rope_plank_animation_odd : rope_plank_animation);

	const struct hitbox_size_pair *hitbox = rope_plank_hitbox_size_data;

	current_object->hitbox_size_x = hitbox->size_x;
	current_object->hitbox_size_y = hitbox->size_y;
	current_object->group_member.takes_slot = 1;
	if (current_object->child != NULL)
	{
		struct object *rope = current_object->child;

		rope->projected_x = rope_plank_rope_0_dx;
		rope->projected_y_fraction = rope_bridge_rope_1_dy;
		rope = rope->child;
		rope->projected_x = rope_bridge_rope_2_dx;
		rope->projected_y_fraction = rope_bridge_rope_2_dy;
	}
}

/* Draws a plank. One with takes_slot negative (this stage has none) first notes which half of it a heavy
   rider stands on, and a noted plank becomes a plain one of that half. */
void rope_bridge_plank_check_rider_and_draw(void)
{
	if (current_object->group_member.takes_slot >= 0)
	{
		draw_rope_bridge_plank();
		return;
	}
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
	{
		const struct object *rider = current_object->platform;

		if (rider->kind == CONTACT_HAZARD_2)
			mark_plank_half_under_rider(rider);
	}

	const uint8_t slot_mark = game->bridge_slots[current_object->group_member.group_slot];

	if ((int8_t)slot_mark >= 0)
	{
		draw_rope_bridge_plank();
		return;
	}
	become_half_plank(slot_mark);
	project_object();
	draw_rope_bridge_plank();
}

/* A rope at its offsets from its plank, slack while the plank falls. */
static void draw_plank_rope(void)
{
	if (object_cursor->member_state == PLANK_FALLING)
		current_object->sprite_frame = 0x9D20u;
	current_object->screen_x = object_cursor->screen_x + current_object->projected_x;
	current_object->screen_y = object_cursor->screen_y + current_object->projected_y_fraction;
	queue_sprite();
}

/* Draws a plank's two ropes, if it has them; on a plank that takes a slot, the slot's mark hides one. */
void draw_rope_bridge_ropes(void)
{
	int rope = 0;

	if (current_object->child == NULL)
		return;
	for (rope = 0; rope < 2; rope++)
	{
		current_object = current_object->child;
		if (object_cursor->group_member.takes_slot == 0 || game->bridge_slots[object_cursor->group_member.group_slot] != (rope == 0 ? 0xFFu : 0x80u))
			draw_plank_rope();
	}
	current_object = object_cursor;
}

/* The rope bridge's frame: past a point the scroll stops and, with a player in play, the bridge collapses
   after 120 frames, the scroll running on. Far enough, play goes on as usual.
   speed: what the scroll starts from. */
void rope_bridge_frame(uint32_t speed)
{
	if (game->rope_bridge_collapsing != 0u)
	{
		game->scroll_mode = SCROLL_AT_SPEED;
		game->scroll_speed = 30;
	}
	else if (game->scroll_position >= 3488u)
	{
		if (game->no_player_in_play == 0u)
		{
			game->scene_timer++;
			if (game->scene_timer >= 120)
				game->rope_bridge_collapsing = 0xFFu;
		}
		game->scroll_mode = SCROLL_STOPPED;
	}
	run_stage_frame(speed);
	if (game->scroll_position >= 6656u)
	{
		game->game_mode = GAME_MODE_PLAY;
		game->scroll_speed = 5;
	}
}

/* The speed event 12's frame starts with. The players in play take its low byte; a scroll mode that sets no speed
   of its own moves the camera at the rest. */
#define EVENT_12_FRAME_SPEED 0xF024u

/* The frame of stage 9's drift and wipe: with no player left the game is over at once; with
   stage_09_drift_fast the camera stops following the players and runs at its own speed. */
void stage_09_drift_frame(void)
{
	uint32_t speed = EVENT_12_FRAME_SPEED;

	game->next_stage_slot_request = 0u;
	update_player_summary(&speed);
	if ((game->player_statuses[0] | game->player_statuses[1] | game->player_statuses[2] | game->player_status_spare) == 0u)
	{
		game->saved_game_mode = game->game_mode;
		game->game_mode = GAME_MODE_GAME_OVER;
		game->game_mode_timer = 0;
		run_game_mode();
		return;
	}
	if (game->scroll_mode == SCROLL_FOLLOW_PLAYERS && game->stage_09_drift_fast != 0u)
	{
		game->scroll_mode = SCROLL_AT_SPEED;
		game->scroll_speed = 32u;
	}
	run_stage_frame(speed);
}
