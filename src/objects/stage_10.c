/**
 *    Name:        objects/stage_10.c
 *    Description: stage 10's objects, the river: the mines and the bubble column, the lid trap, the turtle, the eel and its den, the rafts, the geysers, the waterfall and the river water, the propeller machine that chases the players, the barred gate, the rope bridge
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Unused: spawns one bubble column (spawn_object_with_pieces) with palette 0x1060, spawn_arg_1 = r14
   (its run of mine_bubble_frames) and handler bubble_column_animate, and plays sound 0x24, as
   bubble_column_init sets one up. */
void spawn_bubble_column(uint32_t spawned, uint32_t free_count, uint32_t column, uint32_t block)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	struct object *object = NULL;

	game->spawn_count = 1u;
	{
		uint32_t result_object = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_spawn_bubble_column, &spawned, &ignored, &free_count, &result_object, &block);
		object = pointer_if_any(result_object);
	}
	if ((uint8_t)spawned != 0u)
	{
		object->sprite_palette = 0x1060u;
		object->spawn_arg_1 = r14;
		object_set_handler(object, FUNCTION_bubble_column_animate);
		sound_id = 0x24u;
		play_sound(sound_id, &ignored, &ignored_2);
	}
}

/* Sets up a bubble column, an object type no stage list spawns: palette 0x1060, sound 0x24; handler
   bubble_column_animate. */
void bubble_column_init(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	current_object->sprite_palette = 0x1060u;
	object_set_handler(current_object, FUNCTION_bubble_column_animate);
	sound_id = 0x24u;
	play_sound(sound_id, &ignored, &ignored_2);
}

/* A bubble column: every 3 frames the next of 0x14 frames of mine_bubble_frames from entry spawn_arg_1 *
   0x13 on, looping; queued at its screen_y and never removed. */
void bubble_column_animate(void)
{
	uint32_t frame_index = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t frame_timer = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	frame_timer = current_object->bubble_column.frame_timer;
	current_object->bubble_column.frame_timer = frame_timer - 1u;
	if (frame_timer == 0u)
	{
		current_object->bubble_column.frame_timer = 2u;
		frame_index = (uint8_t)current_object->bubble_column.frame_index;
		current_object->sprite_frame = mine_bubble_frames[(uint16_t)(frame_index + current_object->spawn_arg_1 * 0x13u)];
		current_object->bubble_column.frame_index++;
		if (current_object->bubble_column.frame_index > 0x13)
			current_object->bubble_column.frame_index = 0;
	}
	queue_sprite(0u);
}

/* Sets up a mine: sprite 0x8610, half size when spawn_arg_2 is set, a round hitbox of radius 8 and
   height 0x1E, kind 0x24; its pieces: a shadow at the mine's sprite_scale (the + 0x24 just before is
   overwritten) and three bubble parts from frames 0, 1 and 2, the last x-flipped; handler mine_float. */
void mine_init(void)
{
	if (current_object->spawn_arg_2 != 0u)
		current_object->sprite_scale = 0x80u;
	current_object->sprite_frame = 0x8610u;
	current_object->hitbox_size_x = 8u;
	current_object->hitbox_height = 0x1Eu;
	current_object->kind = 0x24u;
	object_set_handler(current_object, FUNCTION_mine_float);
	current_object = object_child(current_object);
	current_object->sprite_scale += 0x24u;
	current_object->sprite_scale = object_cursor->sprite_scale;
	current_object->sprite_frame = 0x5D90u;
	current_object->sprite_palette = 0x7A0u;
	current_object->sprite_palette |= 0x4000u;
	current_object = object_child(current_object);
	current_object->sprite_palette = 0x1060u;
	current_object->sprite_palette |= 0x4000u;
	current_object = object_child(current_object);
	current_object->piece_frame = 1;
	current_object->sprite_palette = 0x1060u;
	current_object->sprite_palette |= 0x4000u;
	current_object = object_child(current_object);
	current_object->piece_frame = 2;
	current_object->sprite_palette = 0x1060u;
	current_object->sprite_palette |= 0x4000u;
	current_object->sprite_flags |= 0x40u;
}

/* A mine bobbing above the water: speed_z = sine_table[timer], timer + 0x10 a frame; once the nearest
   player is within 0x80 its handler becomes mine_fall. Runs mine_fall every frame. */
void mine_float(void)
{

	face_nearest_player(0u, 0u);
	if (game->nearest_player_distance < 0x80)
		object_set_handler(current_object, FUNCTION_mine_fall);
	current_object->speed_z = 0;
	current_object->mine.timer += 0x10u;
	current_object->mine.timer &= 0x3FFu;
	current_object->speed_z += sine_table[current_object->mine.timer];
	mine_fall();
}

/* A mine falling (and, run by mine_float, bobbing): moves, removed off screen, falls toward its floor.
   Above the water height spawn_arg_1 it flashes, is drawn at its floor depth and touchable, its shadow
   every other frame; at that height it splashes (spawn_mine_splash), plays sound 0x16, drops 4 and sinks
   (mine_sink). */
void mine_fall(void)
{
	uint8_t bucket = 0, sinking = 0, sound_id = 0;
	uint32_t slope_height = 0, cursor = 0, block_offset = 0, deleted = 0, height = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint16_t odd_frame = 0;

	move_object_projected(&ignored, &block_offset, &slope_height, &cursor);
	delete_if_off_screen(&deleted, &block_offset, &slope_height);
	if ((uint8_t)deleted == 1u)
		return;
	fall_to_floor(&height, &ignored_2, &block_offset);
	if (current_object->z_int < (int16_t)current_object->spawn_arg_1)
	{
		sinking = 0u;
		flash_mine_palette(sinking);
		queue_sprite_at_floor();
		add_to_touchable_list(height);
		current_object = object_child(current_object);
		current_object->direction++;
		odd_frame = current_object->direction & 1u;
		current_object->direction = odd_frame;
		if (odd_frame == 0u)
		{
			bucket = place_sprite_at_cursor_floor();
			queue_sprite_in_bucket(bucket);
		}
		return;
	}
	spawn_mine_splash(height, block_offset, slope_height, cursor);
	current_object->mine.timer = 0u;
	current_object->speed_z = 0;
	current_object->z_int += 4u;
	object_set_handler(current_object, FUNCTION_mine_sink);
	sound_id = 0x16u;
	play_sound(sound_id, &ignored_2, &ignored_3);
	animate_sinking_mine();
}

/* A mine sinking through the water: speed_z - 0x5800 a frame against fall_to_floor's 0x6000, drawn by
   animate_sinking_mine; on the bottom it plays sound 0x20, takes palette 0x1070, switches its shadow off
   (piece_value 1) and explodes (mine_explode). */
void mine_sink(void)
{
	uint8_t sound_id = 0;
	uint32_t height = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
	current_object->speed_z -= 0x5800u;
	fall_to_floor(&height, &ignored_5, &ignored_2);
	if (height != 0u)
	{
		animate_sinking_mine();
		return;
	}
	sound_id = 0x20u;
	play_sound(sound_id, &ignored_5, &ignored_2);
	current_object->mine.timer = 0u;
	current_object->mine.frame_index = 0;
	current_object->sprite_palette = 0x1070u;
	object_set_handler(current_object, FUNCTION_mine_explode);
	current_object = object_child(current_object);
	current_object->piece_value = 1u;
	current_object = object_cursor;
	mine_explode();
}

/* A mine exploding on the bottom: steps through underwater_explosion_frames, each held by its
   underwater_explosion_durations count, drawn with draw_mine_with_bubbles; after the table's 0x16 frames
   it plays sound 0x24 and is removed with its pieces (that last step reads one past both tables, never
   shown). */
void mine_explode(void)
{
	uint8_t sound = 0;
	uint32_t frame_index = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t next_frame = 0;
	uint16_t timer = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	timer = current_object->mine.timer;
	current_object->mine.timer = timer - 1u;
	if (timer != 0u)
	{
		r14 = draw_mine_with_bubbles(r14);
		return;
	}
	frame_index = (uint8_t)current_object->mine.frame_index;
	current_object->sprite_frame = underwater_explosion_frames[frame_index];
	current_object->mine.timer = underwater_explosion_durations[frame_index];
	current_object->mine.frame_index++;
	next_frame = (uint8_t)current_object->mine.frame_index % 0x17u;
	current_object->mine.frame_index = next_frame;
	if (next_frame == 0u)
	{
		sound = 0x24u;
		play_sound(sound, &ignored_5, &ignored_2);
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		return;
	}
	if (current_object->mine.frame_index <= 0xF)
	{
		r14 = draw_mine_with_bubbles(r14);
		return;
	}
	r14 = draw_mine_with_bubbles(r14);
}

/* Draws a sinking mine: flash_mine_palette for a sinking mine, a new frame every frame (mine_frames by
   mine_sink_steps[sink_step], sink_step looping over 8), then draw_mine_with_bubbles. */
void animate_sinking_mine(void)
{
	uint8_t sinking = 0;

	sinking = 1u;
	flash_mine_palette(sinking);
	current_object->sprite_frame = mine_frames[mine_sink_steps[current_object->animate_sinking_mine.sink_step]];
	current_object->animate_sinking_mine.sink_step++;
	current_object->animate_sinking_mine.sink_step = current_object->animate_sinking_mine.sink_step % 8u;
	r14 = draw_mine_with_bubbles(r14);
}

/* Draws a mine under water: at its floor depth and touchable; its shadow, unless switched off
   (piece_value), every other frame at its floor; the three bubble parts at (0, -0xA), (5, -0x14) and
   (0xA, -0x14) from it, a new frame every other frame, queued at r14 + 1 and r14 - 1: the shadow's
   screen_y on its frames, else whatever earlier code left in r14. */
uint32_t draw_mine_with_bubbles(uint32_t bubble_depth)
{
	struct object *ignored_object = NULL;
	uint8_t bucket = 0;
	uint16_t offset_x = 0, offset_y = 0;
	uint32_t depth = 0;
	uint16_t shadow_odd_frame = 0, bubble_1_odd_frame = 0, bubble_2_odd_frame = 0, bubble_3_odd_frame = 0;

	add_to_touchable_list(0u);
	queue_sprite_at_floor();
	current_object = object_child(current_object);
	if (current_object->piece_value == 0u)
	{
		current_object->direction++;
		shadow_odd_frame = current_object->direction & 1u;
		current_object->direction = shadow_odd_frame;
		if (shadow_odd_frame == 0u)
		{
			bucket = place_sprite_at_cursor_floor();
			bubble_depth = (bubble_depth & ~0xFFFFu) | (uint16_t)current_object->screen_y;
			queue_sprite_in_bucket(bucket);
		}
	}
	current_object = object_child(current_object);
	offset_x = 0u;
	offset_y = 0xFFF6u;
	place_sprite_near_cursor(offset_x, offset_y);
	current_object->direction++;
	bubble_1_odd_frame = current_object->direction & 1u;
	current_object->direction = bubble_1_odd_frame;
	if (bubble_1_odd_frame != 0u)
	{
		current_object->sprite_frame = mine_bubble_frames[(uint8_t)current_object->piece_frame];
		current_object->piece_frame++;
		if (current_object->piece_frame > 0x13)
			current_object->piece_frame = 0;
	}
	bubble_depth = (bubble_depth & ~0xFFFFu) | (uint16_t)(bubble_depth + 1u);
	depth = (uint16_t)bubble_depth;
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_child(current_object);
	offset_x = 5u;
	offset_y = 0xFFECu;
	place_sprite_near_cursor(offset_x, offset_y);
	current_object->direction++;
	bubble_2_odd_frame = current_object->direction & 1u;
	current_object->direction = bubble_2_odd_frame;
	if (bubble_2_odd_frame != 0u)
	{
		current_object->sprite_frame = mine_bubble_frames_2[(uint8_t)current_object->piece_frame];
		current_object->piece_frame++;
		if (current_object->piece_frame > 0x13)
			current_object->piece_frame = 0;
	}
	bubble_depth = (bubble_depth & ~0xFFFFu) | (uint16_t)(bubble_depth - 2u);
	depth = (uint16_t)bubble_depth;
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_child(current_object);
	offset_x = 0xAu;
	offset_y = 0xFFECu;
	place_sprite_near_cursor(offset_x, offset_y);
	current_object->direction++;
	bubble_3_odd_frame = current_object->direction & 1u;
	current_object->direction = bubble_3_odd_frame;
	if (bubble_3_odd_frame != 0u)
	{
		current_object->sprite_frame = mine_bubble_frames[(uint8_t)current_object->piece_frame];
		current_object->piece_frame++;
		if (current_object->piece_frame > 0x13)
			current_object->piece_frame = 0;
	}
	depth = (uint16_t)bubble_depth;
	queue_sprite_at_depth(&ignored_object, &depth);
	return bubble_depth;
}

/* Flashes a mine: every 5 frames sprite_palette = mine_flash_palettes[mine_flash_steps[flash_step]],
   flash_step looping over 0xC; with sinking set, bit 15 of the palette is flipped and bit 14 set. */
void flash_mine_palette(uint8_t sinking)
{
	uint16_t flash_timer = 0;

	flash_timer = current_object->flash_mine_palette.flash_timer;
	current_object->flash_mine_palette.flash_timer = flash_timer - 1u;
	if (flash_timer != 0u)
		return;
	current_object->flash_mine_palette.flash_timer = 4u;
	current_object->sprite_palette = mine_flash_palettes[mine_flash_steps[current_object->flash_mine_palette.flash_step]];
	if (sinking != 0u)
	{
		current_object->sprite_palette ^= 0x8000u;
		current_object->sprite_palette |= 0x4000u;
	}
	current_object->flash_mine_palette.flash_step++;
	current_object->flash_mine_palette.flash_step = current_object->flash_mine_palette.flash_step % 0xCu;
}

/* As a mine hits the water: its palette becomes 0x1070, and a two-part splash is spawned at its position
   (projected_y + 1): the water column (palette 0x90A0, handler mine_splash_animate) and the spray,
   sprite 0x8570, palette 0x1080 | 0x4000. */
void spawn_mine_splash(uint32_t spawned, uint32_t free_count, uint32_t splash, uint32_t block)
{
	uint32_t ignored = 0;
	struct object *object = NULL;

	current_object->sprite_palette = 0x1070u;
	game->spawn_count = 2u;
	{
		uint32_t result_object = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_spawn_mine_splash, &spawned, &ignored, &free_count, &result_object, &block);
		object = pointer_if_any(result_object);
	}
	if ((uint8_t)spawned != 0u)
	{
		copy_position_to(object);
		object->projected_y_int++;
		object->sprite_palette = 0x90A0u;
		object_set_handler(object, FUNCTION_mine_splash_animate);
		object = object_child(object);
		object->sprite_frame = 0x8570u;
		object->sprite_palette = 0x1080u;
		object->sprite_palette |= 0x4000u;
	}
}

/* A mine's splash: the water column takes the next of mine_splash_frames every 3 frames, at its floor
   depth, and is removed with the spray after 0x1A; the spray, 7 below it, steps through
   mine_splash_spray_frames every 3 frames until 0x14, queued at r14 + 2, r14 being whatever earlier code
   left in it. */
void mine_splash_animate(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t frame_timer = 0, direction = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	if (current_object->mine_splash.frame_index > 0x19)
	{
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		return;
	}
	frame_timer = current_object->mine_splash.frame_timer;
	current_object->mine_splash.frame_timer = frame_timer - 1u;
	if (frame_timer == 0u)
	{
		current_object->mine_splash.frame_timer = 2u;
		current_object->sprite_frame = mine_splash_frames[(uint8_t)current_object->mine_splash.frame_index];
		current_object->mine_splash.frame_index++;
	}
	queue_sprite_at_floor();
	current_object = object_child(object_cursor);
	if (current_object->piece_frame >= 0x14)
		return;
	direction = current_object->direction;
	current_object->direction = direction - 1u;
	if (direction == 0u)
	{
		current_object->direction = 2u;
		current_object->sprite_frame = mine_splash_spray_frames[(uint8_t)current_object->piece_frame];
		current_object->piece_frame++;
	}
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	current_object->screen_y += 7u;
	depth = (uint16_t)(r14 + 2u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Sets up a lid trap: a pad (sprite 0x8840) with a 0x26 x 0x26 box hitbox, kind 0x23 (a player touching
   it gets stuck: state 0x2C), and its open lid as its child (sprite 0x8850); handler lid_trap_update. */
void lid_trap_init(void)
{
	current_object->sprite_frame = 0x8840u;
	current_object->sprite_palette = 0x10F0u;
	current_object->sprite_palette |= 0x4000u;
	current_object->flags |= 2u;
	current_object->hitbox_size_x = 0x26u;
	current_object->hitbox_size_y = 0x26u;
	current_object->hitbox_offset_x = 0x1A;
	current_object->hitbox_offset_y = -0x44;
	current_object->hitbox_height = 0u;
	current_object->kind = 0x23u;
	object_set_handler(current_object, FUNCTION_lid_trap_update);
	current_object = object_child(current_object);
	current_object->sprite_frame = 0x8850u;
	current_object->sprite_palette = 0x1100u;
	current_object->sprite_palette |= 0x4000u;
}

/* A lid trap, removed off screen. Once touched (flags bit 2) the pad turns kind 5 with sprite 0x8848,
   the lid takes palette 0x1110, sound 0x11 plays and sprung is set; then the lid snaps shut, a frame of
   lid_trap_close_steps every 4 frames. The pad is touchable and queued at screen_y - 0x58, the lid 0x10
   above it. */
void lid_trap_update(void)
{
	struct object *ignored_object = NULL;
	uint8_t sound_id = 0;
	uint16_t offset_x = 0, offset_y = 0;
	uint32_t deleted = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t direction = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted != 0u)
		return;
	if ((current_object->flags & 4u) != 0u)
	{
		current_object->kind = 5u;
		current_object->sprite_frame = 0x8848u;
		current_object->lid_trap.sprung = 1u;
		current_object = object_child(current_object);
		current_object->sprite_palette = 0x1110u;
		sound_id = 0x11u;
		play_sound(sound_id, &ignored_5, &ignored_2);
		current_object = object_cursor;
	}
	depth = (uint16_t)(current_object->screen_y - 0x58u);
	queue_sprite_at_depth(&ignored_object, &depth);
	add_to_touchable_list(ignored);
	current_object = object_child(current_object);
	if (object_cursor->lid_trap.sprung != 0u && (int16_t)((uint8_t)current_object->piece_frame | ((uint32_t)current_object->piece_value << 8u)) < 4)
	{
		direction = current_object->direction;
		current_object->direction = direction - 1u;
		if (direction == 0u)
		{
			current_object->direction = 3u;
			current_object->sprite_frame = lid_trap_lid_frames[lid_trap_close_steps[(uint8_t)current_object->piece_frame]];
			current_object->piece_frame++;
		}
	}
	offset_x = 0u;
	offset_y = 0xFFF0u;
	place_sprite_near_cursor(offset_x, offset_y);
	depth = (uint16_t)(object_cursor->screen_y - 0x20u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Sets up a sea turtle: its shell (sprite 0x7F28) with a 0x26 x 0x26 box hitbox and kind 0xC, and as its
   pieces its head (sprite 0x7F70) and its shadow (sprite 0x5D88); handler turtle_wait. */
void turtle_init(void)
{
	current_object->sprite_frame = 0x7F28u;
	current_object->sprite_palette = 0x1040u;
	current_object->sprite_palette |= 0x4000u;
	current_object->flags |= 2u;
	current_object->hitbox_size_x = 0x26u;
	current_object->hitbox_size_y = 0x26u;
	current_object->hitbox_offset_x = 0x1A;
	current_object->hitbox_offset_y = -0x44;
	current_object->hitbox_height = 0u;
	current_object->kind = 0xCu;
	object_set_handler(current_object, FUNCTION_turtle_wait);
	current_object = object_child(current_object);
	current_object->sprite_frame = 0x7F70u;
	current_object->sprite_palette = 0x1050u;
	current_object->sprite_palette |= 0x4000u;
	current_object = object_child(current_object);
	current_object->sprite_frame = 0x5D88u;
	current_object->sprite_palette = 0x7A0u;
	current_object->sprite_palette |= 0x4000u;
}

/* A turtle waiting under the water: drawn at screen_y - 0x20 and touchable until touched (flags bit 2),
   then stroke_step 1 and turtle_surface. The head and shadow code after the draw runs only while
   stroke_step is 4, which it never is here. */
void turtle_wait(void)
{
	struct object *ignored_object = NULL;
	uint8_t bucket = 0;
	uint16_t offset_x = 0, offset_y = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t head_step = 0;
	uint16_t direction = 0;

	if ((current_object->flags & 4u) != 0u)
	{
		current_object->turtle.stroke_timer = 0u;
		current_object->turtle.stroke_step = 1u;
		object_set_handler(current_object, FUNCTION_turtle_surface);
		turtle_surface();
		return;
	}
	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	depth = (uint16_t)(current_object->screen_y - 0x20u);
	queue_sprite_at_depth(&ignored_object, &depth);
	add_to_touchable_list(ignored);
	current_object = object_child(current_object);
	if (object_cursor->turtle.stroke_step != 4u)
		return;
	direction = current_object->direction;
	current_object->direction = direction - 1u;
	if (direction != 0u)
	{
		offset_x = 0xBu;
		offset_y = 0xFFEDu;
		place_sprite_near_cursor(offset_x, offset_y);
		depth = (uint16_t)(object_cursor->screen_y - 0x1Fu);
		queue_sprite_at_depth(&ignored_object, &depth);
	}
	else
	{
		current_object->direction = 4u;
		current_object->sprite_frame = turtle_head_frames[turtle_head_steps[((uint8_t)current_object->piece_frame | ((uint32_t)current_object->piece_value << 8u))]];
		current_object->piece_frame++;
		head_step = current_object->piece_frame & 0xFu;
		current_object->piece_frame = head_step;
		if (head_step != 0u)
		{
			offset_x = 0xBu;
			offset_y = 0xFFEDu;
			place_sprite_near_cursor(offset_x, offset_y);
			depth = (uint16_t)(object_cursor->screen_y - 0x1Fu);
			queue_sprite_at_depth(&ignored_object, &depth);
			current_object = object_child(current_object);
			offset_x = 0u;
			offset_y = (uint16_t)(object_cursor->floor_z_int - object_cursor->z_int);
			place_sprite_near_cursor(offset_x, offset_y);
			bucket = 0xFFu;
			queue_sprite_in_bucket(bucket);
			return;
		}
		current_object->direction = 0x1E0u;
	}
	current_object = object_child(current_object);
	offset_x = 0u;
	offset_y = (uint16_t)(object_cursor->floor_z_int - object_cursor->z_int);
	place_sprite_near_cursor(offset_x, offset_y);
	bucket = 0xFFu;
	queue_sprite_in_bucket(bucket);
}

/* A touched turtle rising: speed_z alternates between -0x8000 and 0 while it swims (turtle_swim); once
   0x20 above its floor it stops rising and drops rings (turtle_drop_rings). */
void turtle_surface(void)
{
	current_object->speed_z = 0u - ((current_object->speed_z + 0x8000u) & 0x3FFFFu);
	if ((int16_t)(current_object->floor_z_int - 0x20u) < current_object->z_int)
	{
		turtle_swim();
		return;
	}
	current_object->speed_z = 0;
	object_set_handler(current_object, FUNCTION_turtle_drop_rings);
	turtle_drop_rings();
}

/* The surfaced turtle drops rings while it swims: one (drop_rings, angle 0x154, flip 2) whenever its
   countdown spawn_arg runs out, then 0x30 again; spawn_arg_2 counts them, and past 4 it only swims
   (turtle_swim). */
void turtle_drop_rings(void)
{
	uint32_t allocated = 0, random_value = 0, ring = 0;
	uint16_t spawn_arg = 0;

	spawn_arg = current_object->spawn_arg_1;
	current_object->spawn_arg_1 = spawn_arg - 1u;
	if (spawn_arg != 0u)
	{
		turtle_swim();
		return;
	}
	current_object->spawn_arg_1 = 0x30u;
	current_object->spawn_arg_2++;
	if ((int16_t)current_object->spawn_arg_2 > 4)
		object_set_handler(current_object, FUNCTION_turtle_swim);
	game->released_ring_flip = 2u;
	game->released_rings_random = 0u;
	game->released_ring_angle = 0x154u;
	game->rings_to_release = 1u;
	drop_rings(0u, &allocated, &r14, &random_value, &ring);
	turtle_swim();
}

/* A swimming turtle: every 3 frames a stroke step (turtle_swim_frames, turtle_swim_speeds), with a
   0x3C-frame glide after the last; it moves along direction 0x14C at speed + 0xE0, speed losing 3 a
   frame, and is removed off screen. Its head animates beside it; over a floor its shadow is its own
   frame, shrunk by its height. Drawn at its floor, touchable. */
void turtle_swim(void)
{
	uint16_t offset_x = 0, offset_y = 0, shadow_offset_y = 0;
	uint32_t bucket = 0, deleted = 0, direction = 0, height_above_floor = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, speed = 0, speed_x = 0, speed_y = 0, stroke_step = 0;
	uint8_t wrapped_stroke_step = 0, wrapped_head_step = 0;
	uint16_t stroke_timer = 0, direction_2 = 0;

	stroke_timer = current_object->turtle.stroke_timer;
	current_object->turtle.stroke_timer = stroke_timer - 1u;
	if (stroke_timer == 0u)
	{
		current_object->turtle.stroke_timer = 2u;
		stroke_step = current_object->turtle.stroke_step;
		current_object->sprite_frame = turtle_swim_frames[stroke_step];
		current_object->speed = turtle_swim_speeds[stroke_step];
		current_object->turtle.stroke_step++;
		wrapped_stroke_step = current_object->turtle.stroke_step & 0xFu;
		current_object->turtle.stroke_step = wrapped_stroke_step;
		if (wrapped_stroke_step == 0u)
			current_object->turtle.stroke_timer = 0x3Cu;
	}
	current_object->speed -= 3u;
	direction = 0x14Cu;
	speed = current_object->speed + 0xE0u;
	direction_to_speed(speed, &direction, &speed_x, &speed_y);
	current_object->speed_x = speed_x;
	current_object->speed_y = speed_y;
	move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted != 0u)
		return;
	current_object = object_child(current_object);
	direction_2 = current_object->direction;
	current_object->direction = direction_2 - 1u;
	if (direction_2 == 0u)
	{
		current_object->direction = 1u;
		current_object->sprite_frame = turtle_head_frames[turtle_head_steps[((uint8_t)current_object->piece_frame | ((uint32_t)current_object->piece_value << 8u))]];
		current_object->piece_frame++;
		wrapped_head_step = current_object->piece_frame & 0xFu;
		current_object->piece_frame = wrapped_head_step;
		if (wrapped_head_step == 0u)
			current_object->direction = 0x78u;
	}
	offset_x = 0xBu;
	offset_y = 0xFFEDu;
	place_sprite_near_cursor(offset_x, offset_y);
	height_above_floor = (uint16_t)(object_cursor->floor_z_int - object_cursor->z_int);
	r14 = height_above_floor;
	height_above_floor = (uint16_t)(height_above_floor + current_object->screen_y + 0x13u + 1u);
	{
		struct object unwritten;
		struct object *made_bucket = &unwritten;
		queue_sprite_at_depth(&made_bucket, &height_above_floor);
		if (made_bucket != &unwritten)
			bucket = address_of(made_bucket);
	}
	if (object_cursor->floor_z_int < 0x800)
	{
		current_object = object_child(current_object);
		offset_x = 0u;
		shadow_offset_y = (uint16_t)r14;
		place_sprite_near_cursor(offset_x, shadow_offset_y);
		current_object->sprite_frame = object_cursor->sprite_frame;
		current_object->sprite_scale = 0x100u;
		current_object->sprite_scale -= shadow_offset_y;
		bucket = 0xFFu;
		queue_sprite_in_bucket(bucket);
	}
	current_object = object_cursor;
	queue_sprite_at_floor();
	add_to_touchable_list(bucket);
}

/* Sets up an eel at its den: the anchor ball (kind 0x24, speed 0x480 its stretch, stretch_step 0x10,
   direction 0x34A, 0x14A with facing) with two parts and a shadow, then piece_count four-part pieces
   after it, wave amplitudes growing by wave_step, wave angles 0x30 apart (kept in explode_delay): the
   head last (eel_head_move), the rest eel_segment_move. */
void eel_init(void)
{
	uint16_t explode_delay_step = 0;
	uint32_t block = 0, free_count = 0, ignored = 0, ignored_2 = 0, segment_amplitude = 0, segments_left = 0;
	struct object *object = NULL, *object_5 = NULL;

	object_set_handler(current_object, FUNCTION_eel_anchor_update);
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = 0xA898u;
	current_object->sprite_palette = 0x1210u;
	current_object->sprite_palette |= 0x4000u;
	current_object->hitbox_size_x = 8u;
	current_object->hitbox_height = 0xAu;
	current_object->kind = 0x24u;
	current_object->eel_init.stretch_step = 0x10;
	current_object->speed = 0x480;
	current_object->direction = 0x34Au;
	if (current_object->eel_init.facing != 0u)
		current_object->direction = 0x14Au;
	current_object = object_child(current_object);
	current_object->sprite_flags = 0u;
	current_object->sprite_palette = 0x1200u;
	current_object->sprite_palette |= 0x4000u;
	current_object = object_child(current_object);
	current_object->sprite_flags = 0u;
	current_object->sprite_palette = 0x12E0u;
	current_object->sprite_palette |= 0x4000u;
	current_object = object_child(current_object);
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = 0xA898u;
	current_object->sprite_palette = 0x7A0u;
	current_object->sprite_palette |= 0x4000u;
	r14 = 0x30u;
	explode_delay_step = 0x30u;
	segments_left = object_cursor->eel_init.piece_count;
	segment_amplitude = object_cursor->eel_init.wave_step;
	current_player = object_as_player(current_object);
	game->spawn_count = 4u;
	{
		uint32_t result_object = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_eel_init, &ignored, &ignored_2, &free_count, &result_object, &block);
		object = pointer_if_any(result_object);
	}
	for (;;)
	{
		object_set_child(player_as_object(current_player), object);
		copy_position_to(object);
		object->sprite_flags = 0u;
		object->sprite_frame = 0xA898u;
		object->sprite_palette = 0x1210u;
		object->sprite_palette |= 0x4000u;
		object->eel_segment.explode_delay = r14;
		object->hitbox_size_x = 0x10u;
		object->hitbox_height = 0x10u;
		object->kind = 0x24u;
		object->spawn_arg_1 = segment_amplitude;
		object->spawn_arg_2 = object_cursor->spawn_arg_1;
		object->eel_segment.height_offset = 0x4000u * segment_amplitude;
		object_set_handler(object, FUNCTION_eel_segment_move);
		object_5 = object;
		object = object_child(object);
		object->sprite_flags = 0u;
		object->sprite_palette = 0x1200u;
		object->sprite_palette |= 0x4000u;
		object = object_child(object);
		object->sprite_flags = 0u;
		object->sprite_palette = 0x12E0u;
		object->sprite_palette |= 0x4000u;
		object->piece_frame = (uint8_t)segment_amplitude % 0x1Fu;
		object = object_child(object);
		object->sprite_flags = 0u;
		object->sprite_frame = 0xA898u;
		object->sprite_palette = 0x7A0u;
		object->sprite_palette |= 0x4000u;
		current_player = object_as_player(object);
		r14 = (uint16_t)(r14 + explode_delay_step);
		segment_amplitude = (uint16_t)(segment_amplitude + current_object->eel_init.wave_step);
		segments_left--;
		if (segments_left == 0u)
			break;
		game->spawn_count = 4u;
		{
			uint32_t result_object = address_of(object);
			spawn_object_with_pieces(FUNCTION_SPAWNED_BY_eel_init_2, &ignored, &ignored_2, &free_count, &result_object, &block);
			object = pointer_if_any(result_object);
		}
	}
	object_5->sprite_frame = 0xAA38u;
	object_5->sprite_palette = 0x1210u;
	object_5->sprite_palette |= 0x4000u;
	object_set_handler(object_5, FUNCTION_eel_head_move);
	object_5 = object_child(object_5);
	object_5->sprite_flags = 0u;
	object_5->sprite_frame = 0xAA38u;
	object_5->sprite_palette = 0x7A0u;
	object_5->sprite_palette |= 0x4000u;
}

/* An eel's anchor at its den: once the den has set its bit (den_number) of stage_trigger_bits it waits
   for the pieces to explode (eel_anchor_wait_explode). Otherwise removed off screen, drawn at its floor
   and touchable, and the eel stretches out and back (eel_anchor_stretch), resting pause_timer frames at
   each end. */
void eel_anchor_update(void)
{
	uint32_t deleted = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t pause_timer = 0;

	if ((game->stage_trigger_bits & shl32(1u, (int)(current_object->eel_anchor.den_number))) != 0u)
	{
		object_set_handler(current_object, FUNCTION_eel_anchor_wait_explode);
		eel_anchor_wait_explode();
		return;
	}
	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted != 0u)
		return;
	queue_sprite_at_floor();
	add_to_touchable_list(deleted);
	if (current_object->eel_anchor.pausing == 0u)
	{
		eel_anchor_stretch();
		return;
	}
	pause_timer = current_object->eel_anchor.pause_timer;
	current_object->eel_anchor.pause_timer = pause_timer - 1u;
	if (pause_timer != 0u)
	{
		eel_anchor_draw_shadow();
		return;
	}
	current_object->eel_anchor.pausing = 0u;
	eel_anchor_stretch();
}

/* An eel whose den has collapsed: removed with all its pieces once piece_count, the pieces still to
   finish exploding, reaches 0. Its chaser test (facing 0 only: chaser_object within 0x10 in y) sets the
   den's bit of stage_trigger_bits, which is already set when this runs. */
void eel_anchor_wait_explode(void)
{
	uint32_t distance_y = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if (current_object->eel_anchor.piece_count <= 0)
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
	if (current_object->eel_anchor.facing == 0u)
	{
		r14 = LINKED(WORK_RAM, game->chaser_object);
		distance_xy_to_object(pointer_if_any(r14), &ignored, &distance_y);
		if ((int32_t)distance_y <= 0x10)
			game->stage_trigger_bits |= shl32(1u, (int)(current_object->eel_anchor.den_number));
	}
}

/* Stretches the eel: the anchor's speed changes by stretch_step every frame, turning back in (-0x18)
   past 0x1111 and out again (+0x28) under 0x480, with a 0x3C-frame pause at each end. Piece n down the
   chain gets the anchor's direction, n times its speed and stretch_step (as var_81); then the anchor's
   shadow is drawn. */
void eel_anchor_stretch(void)
{
	uint32_t segment_speed = 0, speed_step = 0, stretch_step = 0;

	stretch_step = current_object->eel_anchor.stretch_step;
	current_object->speed += stretch_step;
	if ((int32_t)stretch_step >= 0)
	{
		if (current_object->speed > 0x1111)
		{
			current_object->eel_anchor.pause_timer = 0x3Cu;
			current_object->eel_anchor.pausing = 1u;
			current_object->eel_anchor.stretch_step = -0x18;
		}
	}
	else if (current_object->speed < 0x480)
	{
		current_object->eel_anchor.pause_timer = 0x3Cu;
		current_object->eel_anchor.pausing = 1u;
		current_object->eel_anchor.stretch_step = 0x28;
	}
	segment_speed = current_object->speed;
	speed_step = segment_speed;
	current_object = object_child(object_cursor);
	current_object = object_child(current_object);
	current_object = object_child(current_object);
	for (;;)
	{
		current_object = object_child(current_object);
		current_object->direction = object_cursor->direction;
		current_object->speed = segment_speed;
		current_object->eel_piece.stretch_step = object_cursor->eel_anchor.stretch_step;
		current_object = object_child(current_object);
		current_object = object_child(current_object);
		current_object = object_child(current_object);
		if (current_object->child == OBJECT_NONE)
			break;
		segment_speed += speed_step;
	}
	eel_anchor_draw_shadow();
}

/* Draws the eel anchor's shadow, its third part, at the anchor's floor in bucket 0xFF. */
void eel_anchor_draw_shadow(void)
{
	uint8_t bucket = 0;

	current_object = object_cursor;
	current_object = object_child(current_object);
	current_object = object_child(current_object);
	current_object = object_child(current_object);
	bucket = place_sprite_at_cursor_floor();
	queue_sprite_in_bucket(bucket);
}

/* Unused: an empty function, a lone return the original leaves after eel_anchor_wait_explode. */
void eel_anchor_wait_explode_spare_return(void)
{
}

/* An eel's head, placed along the eel (place_eel_piece) and drawn at its floor with its shadow, but not
   touchable: every 4 frames its next frame (eel_head_frames, or with facing set the extend or retract
   frames as stretch_step goes out or in), resting 0x3C frames after each run. Once its den's bit is set
   it explodes after (speed / the anchor's speed) * 0xB frames. */
void eel_head_move(void)
{
	uint8_t bucket = 0;
	uint16_t explosion_delay = 0, head_offset_x = 0, head_offset_y = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t frame_timer = 0, frame_timer_2 = 0;

	if ((game->stage_trigger_bits & shl32(1u, (int)(current_object->eel_head.den_number))) == 0u)
	{
		place_eel_piece();
		if (current_object->eel_head.facing == 0u)
		{
			head_offset_x = 0xFFF4u;
			head_offset_y = 3u;
			frame_timer = current_object->eel_head.frame_timer;
			current_object->eel_head.frame_timer = frame_timer - 1u;
			if (frame_timer == 0u)
			{
				current_object->eel_head.frame_timer = 3u;
				current_object->sprite_frame = eel_head_frames[(uint8_t)current_object->eel_head.frame_index];
				current_object->eel_head.frame_index++;
				if (current_object->eel_head.frame_index > 2)
				{
					current_object->eel_head.frame_index = 0;
					current_object->eel_head.frame_timer = 0x3Cu;
				}
			}
			current_object->projected_x += head_offset_x;
			current_object->projected_y_int += head_offset_y;
			move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
			queue_sprite_at_floor();
			current_object = object_child(current_object);
			bucket = place_sprite_at_cursor_floor();
			queue_sprite_in_bucket(bucket);
			return;
		}
		head_offset_x = 0xBu;
		head_offset_y = 0u;
		frame_timer_2 = current_object->eel_head.frame_timer;
		current_object->eel_head.frame_timer = frame_timer_2 - 1u;
		if (frame_timer_2 != 0u)
		{
			current_object->projected_x += head_offset_x;
			current_object->projected_y_int += head_offset_y;
			move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
			queue_sprite_at_floor();
			current_object = object_child(current_object);
			bucket = place_sprite_at_cursor_floor();
			queue_sprite_in_bucket(bucket);
			return;
		}
		current_object->eel_head.frame_timer = 3u;
		if (current_object->eel_head.stretch_step < 0)
		{
			current_object->sprite_frame = eel_head_retract_frames[(uint8_t)current_object->eel_head.frame_index];
			current_object->eel_head.frame_index++;
			if (current_object->eel_head.frame_index <= 3)
			{
				current_object->projected_x += head_offset_x;
				current_object->projected_y_int += head_offset_y;
				move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
				queue_sprite_at_floor();
				current_object = object_child(current_object);
				bucket = place_sprite_at_cursor_floor();
				queue_sprite_in_bucket(bucket);
				return;
			}
			current_object->eel_head.frame_index = 0;
			current_object->eel_head.frame_timer = 0x3Cu;
			current_object->projected_x += head_offset_x;
			current_object->projected_y_int += head_offset_y;
			move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
			queue_sprite_at_floor();
			current_object = object_child(current_object);
			bucket = place_sprite_at_cursor_floor();
			queue_sprite_in_bucket(bucket);
			return;
		}
		current_object->eel_head.frame_index = (uint8_t)current_object->eel_head.frame_index % 3u;
		current_object->sprite_frame = eel_head_extend_frames[(uint8_t)current_object->eel_head.frame_index];
		current_object->eel_head.frame_index++;
		if (current_object->eel_head.frame_index <= 2)
		{
			current_object->projected_x += head_offset_x;
			current_object->projected_y_int += head_offset_y;
			move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
			queue_sprite_at_floor();
			current_object = object_child(current_object);
			bucket = place_sprite_at_cursor_floor();
			queue_sprite_in_bucket(bucket);
			return;
		}
		current_object->eel_head.frame_index = 0;
		current_object->eel_head.frame_timer = 0x3Cu;
		current_object->projected_x += head_offset_x;
		current_object->projected_y_int += head_offset_y;
		move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
		queue_sprite_at_floor();
		current_object = object_child(current_object);
		bucket = place_sprite_at_cursor_floor();
		queue_sprite_in_bucket(bucket);
		return;
	}
	current_object = object_parent(current_object);
	explosion_delay = (uint16_t)(divide_s32((uint32_t)object_cursor->speed, (uint32_t)current_object->speed) * 0xBu);
	current_object = object_cursor;
	current_object->eel_head.explode_delay = explosion_delay;
	object_set_handler(current_object, FUNCTION_eel_head_explode_delay);
	eel_head_explode_delay();
}

/* A body piece of an eel: placed along the eel (place_eel_piece), drawn at its floor and touchable, its
   shadow (its fourth part) at its floor; parts 2 and 3 are not drawn. Once its den's bit is set it
   explodes after (speed / the anchor's speed) * 0xB frames (eel_segment_explode_delay). */
void eel_segment_move(void)
{
	uint8_t bucket = 0;
	uint16_t depth = 0, explosion_delay = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if ((game->stage_trigger_bits & shl32(1u, (int)(current_object->eel_segment.den_number))) == 0u)
	{
		place_eel_piece();
		move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
		depth = queue_sprite_at_floor();
		r14 = depth;
		add_to_touchable_list(ignored);
		current_object = object_child(current_object);
		current_object = object_child(current_object);
		current_object = object_child(current_object);
		bucket = place_sprite_at_cursor_floor();
		queue_sprite_in_bucket(bucket);
		return;
	}
	current_object = object_parent(current_object);
	explosion_delay = (uint16_t)(divide_s32((uint32_t)object_cursor->speed, (uint32_t)current_object->speed) * 0xBu);
	current_object = object_cursor;
	current_object->eel_segment.explode_delay = explosion_delay;
	object_set_handler(current_object, FUNCTION_eel_segment_explode_delay);
	eel_segment_explode_delay();
}

/* Unused: an ending for eel_segment_move that also draws a piece's parts 2 and 3: every 3 frames each
   takes its next frame (eel_part_frames_2 by eel_part_steps, eel_part_frames), both at the piece's
   screen position and floor depth + 1; then the shadow at its floor. The live code skips parts 2 and 3,
   so they are never drawn. */
void draw_eel_piece_parts(void)
{
	struct object *ignored_object = NULL;
	uint8_t bucket = 0;
	uint32_t depth = 0, floor_depth = 0;
	uint16_t part_2_timer = 0, part_3_timer = 0;

	current_object = object_child(current_object);
	part_2_timer = current_object->direction;
	current_object->direction = part_2_timer - 1u;
	if (part_2_timer == 0u)
	{
		current_object->direction = 2u;
		current_object->sprite_frame = eel_part_frames_2[eel_part_steps[(uint8_t)current_object->piece_frame]];
		current_object->piece_frame++;
		current_object->piece_frame = (uint8_t)current_object->piece_frame % 0x18u;
	}
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	floor_depth = (uint16_t)(((uint16_t)object_cursor->projected_y_int | ((uint32_t)object_cursor->flags_low << 16u)) + ((uint16_t)object_cursor->floor_z_int | ((uint32_t)object_cursor->previous_floor_z_fraction << 16u)) - game->view_y + 1u);
	r14 = floor_depth;
	queue_sprite_at_depth(&ignored_object, &floor_depth);
	current_object = object_child(current_object);
	part_3_timer = current_object->direction;
	current_object->direction = part_3_timer - 1u;
	if (part_3_timer == 0u)
	{
		current_object->direction = 2u;
		current_object->sprite_frame = eel_part_frames[(uint8_t)current_object->piece_frame];
		current_object->piece_frame++;
		current_object->piece_frame = (uint8_t)current_object->piece_frame % 0x1Fu;
	}
	copy_screen_position_from_cursor();
	depth = (uint16_t)r14;
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_child(current_object);
	bucket = place_sprite_at_cursor_floor();
	queue_sprite_in_bucket(bucket);
}

/* Puts an eel piece on its anchor (projected position, z and floor_z, z raised by height_offset) with
   speed_x/speed_y from direction and speed, so the next move carries it out along the eel; wave_angle
   steps by 8 a frame and sine_table[wave_angle] x wave_amplitude is added to z and, twice, to speed_y. */
void place_eel_piece(void)
{
	uint32_t direction = 0, speed = 0, wave_offset = 0;

	current_object = object_parent(object_cursor);
	object_cursor->projected_x = current_object->projected_x;
	object_cursor->projected_y = current_object->projected_y;
	object_cursor->z = current_object->z;
	object_cursor->floor_z = current_object->floor_z;
	object_cursor->z -= object_cursor->place_eel_piece.height_offset;
	current_object = object_cursor;
	direction = current_object->direction;
	speed = current_object->speed;
	current_object->speed_x = (int32_t)(sine_table[direction] * speed) >> 6;
	current_object->speed_y = 0u - ((int32_t)(cosine_table[direction] * speed) >> 6);
	current_object->place_eel_piece.wave_angle += 8u;
	current_object->place_eel_piece.wave_angle &= 0x3FFu;
	wave_offset = (uint32_t)sine_table[current_object->place_eel_piece.wave_angle] * current_object->place_eel_piece.wave_amplitude;
	current_object->z += wave_offset;
	current_object->speed_y += wave_offset * 2u;
}

/* An eel's head waiting its turn to explode: counts explode_delay down, still drawn at its floor with
   its shadow; then eel_piece_start_explosion. */
void eel_head_explode_delay(void)
{
	uint8_t bucket = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t explode_delay = 0;

	explode_delay = current_object->eel_head.explode_delay;
	current_object->eel_head.explode_delay = explode_delay - 1u;
	if (explode_delay == 0u)
	{
		eel_piece_start_explosion();
		return;
	}
	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	queue_sprite_at_floor();
	current_object = object_child(current_object);
	bucket = place_sprite_at_cursor_floor();
	queue_sprite_in_bucket(bucket);
}

/* A body piece of an eel waiting its turn to explode: counts explode_delay down, still drawn at its
   floor with its shadow; then eel_piece_start_explosion. */
void eel_segment_explode_delay(void)
{
	uint8_t bucket = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t explode_delay = 0;

	explode_delay = current_object->eel_segment.explode_delay;
	current_object->eel_segment.explode_delay = explode_delay - 1u;
	if (explode_delay == 0u)
	{
		eel_piece_start_explosion();
		return;
	}
	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	queue_sprite_at_floor();
	current_object = object_child(current_object);
	current_object = object_child(current_object);
	current_object = object_child(current_object);
	bucket = place_sprite_at_cursor_floor();
	queue_sprite_in_bucket(bucket);
}

/* Starts an eel piece's explosion: 0x18 lower (projected_y), palette 0x1070, sprite_flags 4, from frame
   2 of underwater_explosion_frames; sound 0x24, handler eel_piece_explode. */
void eel_piece_start_explosion(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	current_object->projected_y_int += 0x18u;
	current_object->eel_piece.frame_timer = 0u;
	current_object->eel_piece.frame_index = 2;
	current_object->sprite_palette = 0x1070u;
	current_object->sprite_palette |= 0x4000u;
	current_object->sprite_flags = 4u;
	object_set_handler(current_object, FUNCTION_eel_piece_explode);
	sound_id = 0x24u;
	play_sound(sound_id, &ignored, &ignored_2);
	eel_piece_explode();
}

/* An exploding eel piece: the next frame of underwater_explosion_frames every 3 frames, from frame 2;
   after frame 0x15 it takes one off its anchor's piece count (spawn_arg_2_low), plays sound 0x24 and
   stays as eel_piece_gone. Queued at screen_y - 0x10. */
void eel_piece_explode(void)
{
	struct object *ignored_object = NULL;
	uint8_t sound_id = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t frame_timer = 0;

	frame_timer = current_object->eel_piece.frame_timer;
	current_object->eel_piece.frame_timer = frame_timer - 1u;
	if (frame_timer == 0u)
	{
		current_object->eel_piece.frame_timer = 2u;
		current_object->sprite_frame = underwater_explosion_frames[(uint8_t)current_object->eel_piece.frame_index];
		current_object->eel_piece.frame_index++;
		if (current_object->eel_piece.frame_index > 0x15)
		{
			current_object = object_parent(current_object);
			current_object->spawn_arg_2_low--;
			current_object = object_cursor;
			object_set_handler(current_object, FUNCTION_eel_piece_gone);
			sound_id = 0x24u;
			play_sound(sound_id, &ignored, &ignored_2);
		}
	}
	unproject_object(&ignored_3, &ignored_2, &ignored_4, &ignored_5);
	depth = (uint16_t)(current_object->screen_y - 0x10u);
	queue_sprite_at_depth(&ignored_object, &depth);
	eel_piece_gone();
}

/* An exploded eel piece: an empty function, so it is no longer drawn; its anchor removes it with the
   rest of the eel (eel_anchor_wait_explode). */
void eel_piece_gone(void)
{
}

/* Unused: spawns one object (spawn_object_with_pieces) and sets it up as an eel den (eel_den_init, which
   puts current_object back on object_cursor). */
void spawn_eel_den(uint32_t spawned, uint32_t free_count, uint32_t den, uint32_t block)
{
	uint32_t ignored = 0;

	game->spawn_count = 1u;
	spawn_object_with_pieces(FUNCTION_SPAWNED_BY_spawn_eel_den, &spawned, &ignored, &free_count, &den, &block);
	if ((uint8_t)spawned == 0u)
	{
		current_object = object_cursor;
		return;
	}
	current_object = pointer_if_any(den);
	eel_den_init();
}

/* Sets up an eel den: a stone arch (sprite 0xAC70) with a 0x47 x 0x42 box hitbox 0x28 high, kind 0xC and
   health 1; handler eel_den_wait. It ends with current_object back on object_cursor, which matters only
   when spawn_eel_den runs it. */
void eel_den_init(void)
{
	current_object->flags |= 2u;
	current_object->hitbox_size_x = 0x47u;
	current_object->hitbox_size_y = 0x42u;
	current_object->hitbox_offset_x = -3;
	current_object->hitbox_offset_y = -0x43;
	current_object->hitbox_height = 0x28u;
	current_object->kind = 0xCu;
	current_object->sprite_frame = 0xAC70u;
	current_object->sprite_palette = 0x1300u;
	current_object->sprite_palette |= 0x4000u;
	current_object->health = 1;
	object_set_handler(current_object, FUNCTION_eel_den_wait);
	current_object = object_cursor;
}

/* An eel den waiting: it collapses when chaser_object comes within 0x35 in y, when it is hit with no
   health left, or when its bit (spawn_arg_1) of stage_trigger_bits is already set: it sets that bit,
   which makes its eel explode, drops 3 rings from 0x18 up and crumbles (eel_den_collapse). Else drawn
   (eel_den_draw). */
void eel_den_wait(void)
{
	uint32_t allocated = 0, distance_y = 0, ignored = 0, random_value = 0, ring = 0;

	if ((game->stage_trigger_bits & shl32(1u, (int)(current_object->spawn_arg_1))) == 0u)
	{
		r14 = LINKED(WORK_RAM, game->chaser_object);
		distance_xy_to_object(pointer_if_any(r14), &ignored, &distance_y);
		if ((int16_t)distance_y > 0x35 && ((current_object->flags & 4u) == 0u || current_object->health > 0))
		{
			eel_den_draw();
			return;
		}
	}
	game->stage_trigger_bits |= shl32(1u, (int)(current_object->spawn_arg_1));
	object_set_handler(current_object, FUNCTION_eel_den_collapse);
	current_object->projected_y_int -= 0x18u;
	game->released_ring_angle = 0x144u;
	game->rings_to_release = 3u;
	game->released_ring_flip = 2u;
	game->released_rings_random = 1u;
	drop_rings(0u, &allocated, &r14, &random_value, &ring);
	current_object->projected_y_int += 0x18u;
	eel_den_collapse();
}

/* A collapsing eel den: the next frame of eel_den_collapse_frames every 3 frames, then (after frame
   0x2C) only eel_den_draw; drawn every frame. */
void eel_den_collapse(void)
{
	uint16_t frame_timer = 0;

	frame_timer = current_object->eel_den.frame_timer;
	current_object->eel_den.frame_timer = frame_timer - 1u;
	if (frame_timer == 0u)
	{
		current_object->eel_den.frame_timer = 2u;
		current_object->sprite_frame = eel_den_collapse_frames[(uint8_t)current_object->eel_den.frame_index];
		current_object->eel_den.frame_index++;
		if (current_object->eel_den.frame_index > 0x2C)
		{
			object_set_handler(current_object, FUNCTION_eel_den_draw);
			eel_den_draw();
			return;
		}
	}
	eel_den_draw();
}

/* Draws an eel den: placed from its map position (unproject_object), removed off screen, else queued at
   screen_y - 0x18 and touchable. */
void eel_den_draw(void)
{
	struct object *ignored_object = NULL;
	uint32_t deleted = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted != 1u)
	{
		depth = (uint16_t)(current_object->screen_y - 0x18u);
		queue_sprite_at_depth(&ignored_object, &depth);
		add_to_touchable_list(ignored);
	}
}

/* Sets up a raft spawner from river_raft_spawners[sprite_frame] (the spawn record's index): x, y, floor
   height, end_position, then its raft list (entry, list_start); last_raft_y = its y, last_raft_speed 0;
   handler river_raft_spawner_update. */
void river_raft_spawner_init(void)
{
	const struct object_start_place *record = NULL;

	record = record_at(river_raft_spawners_data, river_raft_spawners[current_object->sprite_frame]);
	current_object->x_int = record->x;
	current_object->x_fraction = 0u;
	current_object->y_int = record->y;
	current_object->y_fraction = 0u;
	current_object->floor_z_int = record->floor_z;
	current_object->floor_z_fraction = 0u;
	current_object->river_raft_spawner.end_position = record->end_position;
	record++;
	current_object->river_raft_spawner.entry = address_of(record);
	current_object->river_raft_spawner.list_start = address_of(record);
	current_object->river_raft_spawner.last_raft_y = current_object->y;
	current_object->river_raft_spawner.last_raft_speed = 0u;
	current_object->z = current_object->floor_z;
	object_set_handler(current_object, FUNCTION_river_raft_spawner_update);
}

/* A raft spawner, removed at end_position (from scroll_position 0x9C00 it sets goal_unlocked). When the
   last raft it launched (last_raft_y) has drifted down to it and the waterfall (group_leaders[0]) is
   downstream it launches its list (per raft: distance behind, speed, floor block; with foam) up to
   0x8000, which loops, or 0xFFFF. It moves upstream with the camera. */
void river_raft_spawner_update(void)
{
	uint32_t ignored = 0, ignored_2 = 0;
	const struct floor_block *floor_block_record = NULL;
	struct object *object = NULL, *object_3 = NULL;
	const struct river_raft_entry *raft_entry = NULL;

	if (current_object->river_raft_spawner.end_position <= game->scroll_position)
	{
		delete_current_object();
		return;
	}
	if (game->scroll_position >= 0x9C00u)
		game->goal_unlocked = 0xFFu;
	current_object->river_raft_spawner.last_raft_y += current_object->river_raft_spawner.last_raft_speed >> 8;
	if ((int16_t)(uint16_t)(current_object->river_raft_spawner.last_raft_y >> 16u) < current_object->y_int || object_from_link(game->group_leaders[0])->y_int < current_object->y_int)
	{
		project_object(&ignored, &ignored_2);
		if (current_object->screen_x >= -0x10)
		{
			compute_camera_ground_speed(0u);
			current_object->y -= game->camera_ground_speed >> 7;
		}
		return;
	}
	while (object_river_raft_spawner_entry(current_object)->distance >= 0)
	{
		if (game->free_object_stack < 2)
		{
			project_object(&ignored, &ignored_2);
			if (current_object->screen_x >= -0x10)
			{
				compute_camera_ground_speed(0u);
				current_object->y -= game->camera_ground_speed >> 7;
			}
			return;
		}
		allocate_object(&ignored, &object);
		object->sprite_flags = 0x100Au;
		object->sprite_frame = 0x8DF0u;
		object->sprite_palette = 0xB1A0u;
		object->hitbox_size_x = 0x30u;
		object->hitbox_size_y = 0x88u;
		object->direction = 0u;
		object->river_raft_update.state = 0u;
		object->sprite_offset_x = -8;
		object->sprite_offset_y = -0x10;
		object->flags = 0u;
		object_set_handler(object, FUNCTION_river_raft_update);
		raft_entry = object_river_raft_spawner_entry(current_object);
		object->y = current_object->y;
		object->y -= (uint32_t)(uint16_t)raft_entry->distance << 16;
		object->speed_int = raft_entry->speed;
		object->speed_fraction = 0u;
		object->floor_block = raft_entry->floor_block;
		current_object->river_raft_spawner.entry = address_of(&raft_entry->floor_block) + 4u;
		floor_block_record = rom_pointer(game->floor_blocks + 2u + object->floor_block);
		object->floor_z_int = floor_block_record->height;
		object->floor_z_fraction = 0u;
		object->z = object->floor_z;
		object->x = floor_block_record->x_min;
		object->x -= 0x10000u;
		current_object->river_raft_spawner.last_raft_y = object->y;
		current_object->river_raft_spawner.last_raft_speed = object->speed;
		object_3 = object;
		allocate_object(&ignored, &object);
		object->sprite_flags = object_3->sprite_flags;
		object->sprite_offset_x = object_3->sprite_offset_x;
		object->sprite_offset_y = object_3->sprite_offset_y;
		object->flags = 0u;
		object->river_raft_foam.unused_state = 0u;
		object->sprite_palette = 0xB190u;
		object_set_handler(object, FUNCTION_river_raft_foam_update);
		object_set_animation(object, river_raft_foam_animation_data);
		object->animation_frame = 0xFFu;
		object->animation_timer = 0;
		object->animation_speed = 4u;
		object_set_parent(object, object_3);
		object_set_child(object_3, object);
	}
	if ((uint16_t)object_river_raft_spawner_entry(current_object)->distance != 0x8000u)
	{
		project_object(&ignored, &ignored_2);
		if (current_object->screen_x >= -0x10)
		{
			compute_camera_ground_speed(0u);
			current_object->y -= game->camera_ground_speed >> 7;
		}
		return;
	}
	current_object->river_raft_spawner.entry = current_object->river_raft_spawner.list_start;
	project_object(&ignored, &ignored_2);
	if (current_object->screen_x >= -0x10)
	{
		compute_camera_ground_speed(0u);
		current_object->y -= game->camera_ground_speed >> 7;
	}
}

/* A raft drifting down the river (+y by speed_y) on its floor, 2 lower while carrying something (flags
   bit 3), a platform with its foam; removed off screen. When the waterfall (group_leaders[0]) reaches
   its far end, then its middle, it drops the foam and tips over the edge (river_raft_fall_animation,
   river_raft_fall_palettes), falling till screen y 0xE8. */
void river_raft_update(void)
{
	uint16_t draw_depth = 0;
	uint32_t at_last_step = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, off_screen = 0;
	struct object *object = NULL, *ignored_object = NULL;

	switch (current_object->river_raft_update.state)
	{
	case 0:
	case 4:
		current_object->river_raft_update.state++;
		current_object->speed_y = (uint32_t)current_object->speed >> 8;
		current_object->speed_x = 0;
		project_object(&ignored, &ignored_2);
		return;
	case 1:
		off_screen = check_left_screen();
		if (off_screen != 0u)
		{
			current_object = object_child(current_object);
			current_object->flags |= 0x400u;
			delete_current_object();
			return;
		}
		current_object->y += current_object->speed_y;
		current_object->z_int = current_object->floor_z_int;
		if ((current_object->flags & 8u) != 0u)
			current_object->z_int += 2u;
		project_object(&ignored, &ignored_2);
		add_to_platform_list();
		if (object_from_link(game->group_leaders[0])->y_int <= (int16_t)(current_object->y_int + current_object->hitbox_size_y))
			current_object->river_raft_update.state++;
		draw_depth = (uint16_t)(current_object->screen_y - current_object->sprite_offset_y - 0x10u);
		if ((int16_t)draw_depth <= -0x10)
			draw_depth = 0xFFF1u;
		current_object->draw_depth = draw_depth;
		current_object = object_child(current_object);
		depth = object_cursor->draw_depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		current_object = object_cursor;
		depth = current_object->draw_depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 2:
		off_screen = check_left_screen();
		if (off_screen != 0u)
		{
			current_object = object_child(current_object);
			current_object->flags |= 0x400u;
			delete_current_object();
			return;
		}
		current_object->y += current_object->speed_y;
		current_object->z_int = current_object->floor_z_int;
		if ((current_object->flags & 8u) != 0u)
			current_object->z_int += 2u;
		add_to_platform_list();
		if (object_from_link(game->group_leaders[0])->y_int <= (int16_t)(current_object->y_int + (current_object->hitbox_size_y >> 1)))
		{
			current_object->river_raft_update.state++;
			object_set_animation(current_object, river_raft_fall_animation_data);
			current_object->animation_frame = 0xFFu;
			current_object->animation_speed = 4u;
			current_object->animation_timer = 0;
			current_object->sprite_frame = object_animation(current_object)->frames[0];
			current_object->sprite_flags = 0x1000u;
			current_object->sprite_offset_x = 0;
			current_object->sprite_offset_y = 0;
			current_object->x_int += 0x16u;
			current_object->y_int += 0x44u;
			current_object->speed_z = 0;
			object = object_child(current_object);
			object->flags |= 0x400u;
		}
		project_object(&ignored, &ignored_2);
		current_object->draw_depth = current_object->screen_y - current_object->sprite_offset_y - 0x10u;
		current_object = object_child(current_object);
		if ((current_object->flags & 0x400u) == 0u)
		{
			depth = object_cursor->draw_depth;
			queue_sprite_at_depth(&ignored_object, &depth);
		}
		current_object = object_cursor;
		depth = current_object->draw_depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 3:
		if (current_object->screen_y >= 0xE8)
		{
			delete_current_object();
			return;
		}
		off_screen = check_left_screen();
		if (off_screen != 0u)
		{
			delete_current_object();
			return;
		}
		current_object->y += current_object->speed_y;
		current_object->speed_z += 0x2000u;
		current_object->z += current_object->speed_z;
		if ((int8_t)current_object->animation_speed >= 0)
		{
			animate(&ignored_2, &ignored_3, &at_last_step);
			if ((uint8_t)at_last_step != 0u)
				current_object->animation_speed = 0xFFu;
		}
		current_object->sprite_palette = river_raft_fall_palettes[current_object->animation_frame];
		project_object(&ignored, &ignored_2);
		depth = (uint16_t)(current_object->screen_y - current_object->sprite_offset_y - 0x10u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
}

/* A raft's foam: sits at its raft's (parent's) screen position and animates (river_raft_foam_animation);
   the raft queues it. Removed once flags bit 10 is set, which the raft does when it leaves the screen or
   tips over. */
void river_raft_foam_update(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	struct object *object = NULL;

	if ((current_object->flags & 0x400u) == 0u)
	{
		object = object_parent(current_object);
		current_object->screen_x = object->screen_x;
		current_object->screen_y = object->screen_y;
		animate(&ignored, &ignored_2, &ignored_3);
		return;
	}
	delete_current_object();
}

/* Unused: sets up sprite 0x7058 (palette 0x5050) standing on its floor; given a free object and two
   second-pool blocks it keeps a copy of its whole block in palette bank 0x8000 (copy_object) and chains
   two clip entries (sprite_flags 0x5000) as its child and grandchild, as icicle_buried_part_draw does;
   handler clipped_copy_sprite_update. */
void clipped_copy_sprite_start(uint32_t copy)
{
	uint32_t clips_left = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	struct object *copy_2 = NULL, *object = NULL, *object_2 = NULL, *object_3 = NULL;

	current_object->sprite_flags = 4u;
	current_object->sprite_scale = 0x100u;
	current_object->sprite_frame = 0x7058u;
	current_object->sprite_palette = 0x5050u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &copy);
	current_object->z = current_object->floor_z;
	project_object(&ignored, &ignored_2);
	if (game->free_object_stack <= 0 || game->free_object_stack_2[0] < 2)
		return;
	take_free_object(&ignored, &copy_2);
	*copy_2 = *current_object;
	copy_2->sprite_palette |= 0x8000u;
	copy_2->sprite_palette &= 0x9FFFu;
	object_set_clipped_copy_sprite_copy_object(current_object, copy_2);
	clips_left = 2u;
	object = current_object;
	do
	{
		object_2 = object;
		allocate_object_2(&ignored, &ignored_3, &object);
		object_3 = object;
		object_3->sprite_flags = 0x5000u;
		object_3->sprite_frame = 0xE0u;
		object_3->sprite_palette = 0u;
		object_3->sprite_scale = 0x140u;
		object_3->sprite_layer = 0u;
		object_3->screen_y = 0;
		object_3->screen_x = 0;
		object_3->hitbox_size_x = 0u;
		object_set_parent(object, object_2);
		object_set_child(object_2, object);
		clips_left--;
	} while (clips_left != 0u);
	object_set_handler(current_object, FUNCTION_clipped_copy_sprite_update);
}

/* Unused: until it leaves the screen (then the copy and the two clip blocks are freed and it goes):
   draw_depth = its floor's screen y; it queues the second clip entry, itself, the first clip entry with
   the screen y of the point 0x60 above its floor (point_to_screen) in its low 12 sprite_flags bits, and
   the copy at its position, all at draw_depth. */
void clipped_copy_sprite_update(void)
{
	struct object *ignored_object = NULL;
	uint16_t child = 0, object = 0, projected_x = 0;
	uint32_t depth = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, off_screen = 0, projected_y = 0, screen_y = 0, z = 0;

	off_screen = check_left_screen();
	if (off_screen == 0u)
	{
		update_screen_position(&ignored, &ignored_3);
		current_object->draw_depth = ((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y;
		depth = current_object->draw_depth;
		current_object = object_child(current_object);
		current_object = object_child(current_object);
		queue_sprite_at_depth(&ignored_object, &depth);
		current_object = object_cursor;
		depth = current_object->draw_depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		projected_x = (uint16_t)current_object->projected_x;
		projected_y = current_object->projected_y;
		z = current_object->floor_z - 0x600000u;
		point_to_screen(projected_x, z, &projected_y, &ignored_4, &screen_y);
		current_object = object_child(current_object);
		current_object->sprite_flags &= ~0xFFFu;
		current_object->sprite_flags |= screen_y & 0xFFFu;
		depth = object_cursor->draw_depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		current_object = object_clipped_copy_sprite_copy_object(object_cursor);
		current_object->screen_x = object_cursor->screen_x;
		current_object->screen_y = object_cursor->screen_y;
		depth = object_cursor->draw_depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	current_object = object_clipped_copy_sprite_copy_object(object_cursor);
	push_free_object();
	current_object = object_child(object_cursor);
	child = current_object->child;
	free_object_2(child);
	object = link_of_object(current_object);
	free_object_2(object);
	delete_current_object();
}

/* Sets up stage 0x10's invisible geyser front from geyser_fronts[sprite_frame] (the spawn's index): z,
   top_height, its run of geyser_lists, path and row_pattern, previous_floor_z_int 0x30 below (a row on
   the first step); clears geyser_front_start. Once an object is free it takes it as its hazard box (0x30
   x 0xC0, kind 0x29) and waits (geyser_front_wait). */
void geyser_front_init(void)
{
	uint32_t cursor = 0, free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	const struct geyser_front_record *path = NULL;
	struct object *hitbox_object = NULL;

	path = record_at(geyser_fronts_data, geyser_fronts[current_object->sprite_frame]);
	current_object->z_int = path->start_z;
	current_object->z_fraction = 0u;
	current_object->geyser_front.top_height = path->top_height;
	set_halves32(&current_object->geyser_front.next_listed_geyser, path->geyser_list + geyser_lists_ADDRESS);
	current_object->geyser_front.path = address_of(&path->geyser_list) + 2u;
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &cursor);
	current_object->previous_floor_z_int = current_object->z_int;
	current_object->previous_floor_z_int += 0x30u;
	project_object(&ignored, &ignored_2);
	current_object->geyser_front.fixed_projected_x = (current_object->geyser_front.fixed_projected_x & 0xFFFFu) | ((current_object->projected_x & 0xFFFFu) << 16u);
	current_object->geyser_front.projected_x_fraction = 0u;
	current_object->geyser_front.row_pattern = geyser_row_patterns[current_object->sprite_frame] + geyser_row_patterns_ADDRESS;
	current_object->geyser_front.holding_back = 0u;
	current_object->geyser_front.wait_timer = 0;
	game->geyser_front_start = 0u;
	current_object->geyser_front.sound_timer = 0;
	take_free_object(&free_count, &hitbox_object);
	if (free_count != 0u)
	{
		hitbox_object->hitbox_height = 0x40u;
		hitbox_object->hitbox_size_x = 0x30u;
		hitbox_object->hitbox_size_y = 0xC0u;
		hitbox_object->flags = 2u;
		hitbox_object->hitbox_offset_x = 0;
		hitbox_object->hitbox_offset_y = 0;
		hitbox_object->direction = 0x300u;
		hitbox_object->kind = 0x29u;
		object_set_child(current_object, hitbox_object);
		object_set_handler(current_object, FUNCTION_geyser_front_wait);
	}
}

/* The geyser front before it rises: spawns its listed geysers as scroll_position reaches them
   (spawn_listed_geyser) and starts rising (geyser_front_rise) once geyser_front_start is set or
   scroll_position reaches 0x6500 (0x8400 for the second front). */
void geyser_front_wait(void)
{
	uint16_t start_position = 0;
	uint32_t ignored = 0;

	spawn_listed_geyser(&ignored, &r14);
	if (game->geyser_front_start != 0u)
	{
		object_set_handler(current_object, FUNCTION_geyser_front_rise);
		return;
	}
	start_position = 0x6500u;
	if (current_object->sprite_frame != 0u)
		start_position = 0x8400u;
	if (game->scroll_position < start_position)
		return;
	object_set_handler(current_object, FUNCTION_geyser_front_rise);
}

/* The rising geyser front, the chasers' routine: its path (geyser_front_read_script) on the first frame
   and while play goes on; when a player mishap, a drop-in or no player in play begins it holds back
   (base_speed 0, screen_threshold 0x130, both saved, hold_timer 0xFF), then only steps
   (geyser_front_rise_step). */
void geyser_front_rise(void)
{
	uint32_t flags = 0;

	flags = current_object->flags;
	current_object->flags = flags | 0x200000u;
	if ((flags & 0x200000u) == 0u)
	{
		geyser_front_read_script();
		return;
	}
	if (current_object->geyser_front.holding_back != 0u)
	{
		geyser_front_rise_step();
		return;
	}
	if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
	{
		geyser_front_read_script();
		return;
	}
	current_object->geyser_front.holding_back = 0xFFu;
	current_object->geyser_front.saved_base_speed = current_object->geyser_front.base_speed;
	current_object->geyser_front.base_speed = 0;
	current_object->geyser_front.hold_start_position = game->scroll_position;
	current_object->geyser_front.hold_timer = 0xFFu;
	current_object->geyser_front.saved_threshold = current_object->geyser_front.screen_threshold;
	current_object->geyser_front.screen_threshold = 0x130;
	geyser_front_rise_step();
}

/* The geyser front's path: with no wait left, once scroll_position reaches the entry's position or the
   front has risen to its z limit, it loads the entry's screen_threshold, catch_up_factor, base_speed and
   wait_timer, or at the path's end frees its hazard box and is removed; then geyser_front_rise_step. */
void geyser_front_read_script(void)
{
	const struct chase_step_with_limit *cursor = NULL;

	if ((uint16_t)current_object->geyser_front.wait_timer != 0u)
	{
		geyser_front_rise_step();
		return;
	}
	cursor = object_geyser_front_path(current_object);
	if (game->scroll_position < cursor->position && cursor->limit < current_object->z_int)
	{
		geyser_front_rise_step();
		return;
	}
	if (cursor->catch_up_factor < 0)
	{
		current_object = object_child(current_object);
		push_free_object();
		delete_current_object();
		return;
	}
	current_object->geyser_front.screen_threshold = cursor->screen_threshold;
	current_object->geyser_front.catch_up_factor = cursor->catch_up_factor;
	current_object->geyser_front.base_speed = cursor->base_speed;
	current_object->geyser_front.wait_timer = cursor->wait;
	current_object->geyser_front.path = address_of(&cursor->wait) + 2u;
	geyser_front_rise_step();
}

/* A step of the geyser front: chaser_speed by the chasers' rule (base_speed within screen_threshold,
   else camera speed x catch_up_factor, at least base_speed; holding back ends after 0x300 scroll units
   or hold_timer); past the wait it climbs that far up the floor's slope, its hazard box 0xA0 below;
   listed geysers, a row every 0x30 of rise, the line at top_height. */
void geyser_front_rise_step(void)
{
	uint16_t step = 0;
	uint32_t geyser = 0, ignored = 0, point_x = 0, point_y = 0, slope_step = 0, step_2 = 0;
	const struct floor_attribute_record *attribute_record = NULL;
	uint8_t hold_timer = 0;
	uint16_t wait_timer = 0;

	if (current_object->geyser_front.holding_back == 0u)
	{
		update_screen_position(&slope_step, &ignored);
		if (current_object->screen_y <= current_object->geyser_front.screen_threshold)
			step = (uint16_t)current_object->geyser_front.base_speed;
		else
		{
			current_object->geyser_front.wait_timer = 0;
			if (current_object->geyser_front.holding_back != 0u)
			{
				current_object->geyser_front.holding_back = 0u;
				current_object->geyser_front.screen_threshold = current_object->geyser_front.saved_threshold;
				current_object->geyser_front.base_speed = current_object->geyser_front.saved_base_speed;
			}
			compute_camera_ground_speed(0u);
			step = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->geyser_front.catch_up_factor) >> 8;
			if ((int16_t)step <= current_object->geyser_front.base_speed)
				step = (uint16_t)current_object->geyser_front.base_speed;
		}
	}
	else if ((int16_t)(game->scroll_position - current_object->geyser_front.hold_start_position) >= 0x300)
	{
		current_object->geyser_front.holding_back = 0u;
		current_object->geyser_front.screen_threshold = current_object->geyser_front.saved_threshold;
		current_object->geyser_front.base_speed = current_object->geyser_front.saved_base_speed;
		compute_camera_ground_speed(0u);
		step = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->geyser_front.catch_up_factor) >> 8;
		if ((int16_t)step <= current_object->geyser_front.base_speed)
			step = (uint16_t)current_object->geyser_front.base_speed;
	}
	else
	{
		if (game->no_player_in_play != 0u)
			current_object->geyser_front.hold_timer = 0xFFu;
		hold_timer = current_object->geyser_front.hold_timer;
		current_object->geyser_front.hold_timer = hold_timer - 1u;
		if (hold_timer == 0u)
		{
			current_object->geyser_front.holding_back = 0u;
			current_object->geyser_front.screen_threshold = current_object->geyser_front.saved_threshold;
			current_object->geyser_front.base_speed = current_object->geyser_front.saved_base_speed;
			compute_camera_ground_speed(0u);
			step = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->geyser_front.catch_up_factor) >> 8;
			if ((int16_t)step <= current_object->geyser_front.base_speed)
				step = (uint16_t)current_object->geyser_front.base_speed;
		}
		else
		{
			update_screen_position(&slope_step, &ignored);
			if (current_object->screen_y <= current_object->geyser_front.screen_threshold)
				step = (uint16_t)current_object->geyser_front.base_speed;
			else
			{
				current_object->geyser_front.wait_timer = 0;
				if (current_object->geyser_front.holding_back != 0u)
				{
					current_object->geyser_front.holding_back = 0u;
					current_object->geyser_front.screen_threshold = current_object->geyser_front.saved_threshold;
					current_object->geyser_front.base_speed = current_object->geyser_front.saved_base_speed;
				}
				compute_camera_ground_speed(0u);
				step = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->geyser_front.catch_up_factor) >> 8;
				if ((int16_t)step <= current_object->geyser_front.base_speed)
					step = (uint16_t)current_object->geyser_front.base_speed;
			}
		}
	}
	game->chaser_speed = step;
	wait_timer = current_object->geyser_front.wait_timer;
	current_object->geyser_front.wait_timer = wait_timer - 1u;
	if ((int16_t)wait_timer <= 1)
	{
		current_object->geyser_front.wait_timer = 0;
		current_object->z -= (uint32_t)game->chaser_speed << 12;
		attribute_record = record_at(floor_types_data, current_object->floor_attribute);
		slope_step = ((uint32_t)attribute_record->x_per_rise * game->chaser_speed) >> 4;
		step_2 = slope_step;
		if (attribute_record->axis != 0u)
			step_2 = 0u - step_2;
		current_object->geyser_front.fixed_projected_x += step_2;
		current_object->projected_x = (uint16_t)(current_object->geyser_front.fixed_projected_x >> 16u);
		current_object->projected_y -= slope_step >> 1;
		point_x = current_object->geyser_front.fixed_projected_x;
		point_y = current_object->projected_y * 2u;
		unproject_point(&point_x, &point_y);
		current_object->x = point_x;
		current_object->y = point_y;
	}
	current_object = object_child(current_object);
	current_object->x = object_cursor->x;
	current_object->x_int -= 0x10u;
	current_object->y = object_cursor->y;
	current_object->z = object_cursor->z;
	current_object->z_int += current_object->hitbox_height;
	current_object->z_int += 0x60u;
	add_to_touchable_list(slope_step);
	current_object = object_cursor;
	spawn_listed_geyser(&geyser, &r14);
	current_object->flags &= ~1u;
	if (current_object->z_int <= current_object->geyser_front.top_height)
	{
		current_object->geyser_front.top_height = 0;
		spawn_geyser_line(geyser);
		r14 = geyser_front_spawn_geyser_row(r14);
		return;
	}
	if ((int16_t)(current_object->previous_floor_z_int - current_object->z_int) < 0x30)
	{
		geyser_front_rise_sound();
		return;
	}
	r14 = geyser_front_spawn_geyser_row(r14);
}

/* A row of geysers from the front: sets flags bit 0 (the geysers of earlier rows then go one depth back)
   and previous_floor_z_int = z_int; with 5 free objects, five geysers at its x and z, 0x2E apart in y
   from 0x10 past it, each waiting its delay from the geyser_row_delays set its next row_pattern byte
   picks. Then geyser_front_rise_sound. */
uint32_t geyser_front_spawn_geyser_row(uint32_t row_z)
{
	uint16_t wait = 0;
	uint32_t ignored = 0, row_delays = 0, x = 0, y = 0, z = 0;
	const uint8_t *row_pattern = NULL;
	uint16_t geysers_remaining = 0;

	current_object->flags |= 1u;
	current_object->previous_floor_z_int = current_object->z_int;
	game->geysers_left = 5;
	if (game->free_object_stack < game->geysers_left)
		return row_z;
	game->geyser_y = current_object->y;
	game->geyser_y_int += 0x10u;
	row_pattern = object_geyser_front_row_pattern(current_object);
	row_delays = row_pattern[0];
	current_object->geyser_front.row_pattern = address_of(row_pattern + 1);
	row_delays = row_delays * 0xAu + geyser_row_delays_ADDRESS;
	game->geyser_delay_cursor = row_delays;
	do
	{
		x = current_object->x;
		y = game->geyser_y;
		game->geyser_y_int += 0x2Eu;
		z = current_object->z;
		wait = mem_read16(game->geyser_delay_cursor);
		game->geyser_delay_cursor += 2u;
		spawn_geyser(x, y, z, wait, &ignored, &row_delays);
		geysers_remaining = game->geysers_left;
		game->geysers_left = geysers_remaining - 1u;
	} while ((int16_t)geysers_remaining > 1);
	geyser_front_rise_sound();
	return z;
}

/* The geyser front's rumble: while its screen_y is at most 0x130, sound 0x12 every 0x32 frames
   (sound_timer). */
void geyser_front_rise_sound(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t sound_timer = 0;

	if (current_object->screen_y <= 0x130)
	{
		sound_timer = current_object->geyser_front.sound_timer;
		current_object->geyser_front.sound_timer = sound_timer - 1u;
		if ((int16_t)sound_timer <= 1)
		{
			current_object->geyser_front.sound_timer = 0x32;
			sound_id = 0x12u;
			play_sound(sound_id, &ignored, &ignored_2);
		}
	}
}

/* Spawns the front's next geyser of geyser_lists once scroll_position reaches its position: at its x, y
   and z, waiting for scroll_position to reach its start position (flags bit 31, animation_speed 0x20).
   Hands back geyser, the new object (unchanged when none was made). */
void spawn_listed_geyser(uint32_t *p_geyser, uint32_t *p_geyser_z)
{
	uint16_t erupt_position = 0;
	uint32_t spawned = 0, x = 0, y = 0;
	const struct listed_geyser *record = NULL;

	if (object_spawn_listed_geyser_next_listed_geyser(current_object)->position <= game->scroll_position)
	{
		record = object_spawn_listed_geyser_next_listed_geyser(current_object);
		x = (uint32_t)record->x << 16;
		y = (uint32_t)record->y << 16;
		*p_geyser_z = (uint32_t)record->z << 16;
		erupt_position = record->erupt_position;
		set_halves32(&current_object->spawn_listed_geyser.next_listed_geyser, address_of(&record->erupt_position) + 2u);
		spawn_geyser(x, y, *p_geyser_z, erupt_position, &spawned, p_geyser);
		if (spawned != 0u)
		{
			OBJECT(*p_geyser)->flags |= 0x80000000u;
			OBJECT(*p_geyser)->animation_speed = 0x20u;
		}
	}
}

/* Makes a geyser at x, y and height r14: sprite 0x5DA0, a 0x20 x 0x30 box hitbox of kind 0x27 (it
   hurts), geyser_animation, draw_depth 0xEF, the front as its parent, erupt_delay = wait; handler
   geyser_wait. Hands back spawned (0xFFFFFFFF when made, 0 with no free object) and geyser. */
void spawn_geyser(uint32_t x, uint32_t y, uint32_t z, uint16_t wait, uint32_t *p_spawned, uint32_t *p_geyser)
{
	uint32_t geyser = *p_geyser;

	{
		struct object unwritten;
		struct object *made_geyser = &unwritten;
		allocate_object(p_spawned, &made_geyser);
		if (made_geyser != &unwritten)
			geyser = address_of(made_geyser);
	}
	if (*p_spawned != 0u)
	{
		OBJECT(geyser)->x = x;
		OBJECT(geyser)->y = y;
		OBJECT(geyser)->z = z;
		OBJECT(geyser)->geyser_wait.erupt_delay = wait;
		OBJECT(geyser)->sprite_flags = 0x1000u;
		OBJECT(geyser)->sprite_frame = 0x5DA0u;
		OBJECT(geyser)->sprite_palette = 0x8280u;
		OBJECT(geyser)->hitbox_size_x = 0x20u;
		OBJECT(geyser)->hitbox_size_y = 0x30u;
		OBJECT(geyser)->hitbox_height = 0x20u;
		OBJECT(geyser)->kind = 0x27u;
		OBJECT(geyser)->geyser_wait.draw_depth = 0xEFu;
		object_set_handler(OBJECT(geyser), FUNCTION_geyser_wait);
		OBJECT(geyser)->direction = 0x300u;
		OBJECT(geyser)->sprite_offset_x = 0;
		OBJECT(geyser)->sprite_offset_y = -0x10;
		OBJECT(geyser)->flags = 2u;
		OBJECT(geyser)->hitbox_offset_x = -5;
		OBJECT(geyser)->hitbox_offset_y = -0x18;
		object_set_parent(OBJECT(geyser), current_object);
		OBJECT(geyser)->animation_speed = 8u;
		OBJECT(geyser)->animation_timer = 0;
		OBJECT(geyser)->animation_frame = 0xFFu;
		object_set_animation(OBJECT(geyser), geyser_animation_data);
		*p_spawned = 0xFFFFFFFFu;
	}
	*p_geyser = geyser;
}

/* A geyser waiting to erupt (geyser_erupt): a listed one (flags bit 31) until scroll_position reaches
   erupt_delay, drawn meanwhile; a row one, not drawn, counts erupt_delay down, going a depth back
   whenever its front spawns a row. Neither counts while the front holds back; both keep
   anchor_x/anchor_y on their projected position. */
void geyser_wait(void)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t erupt_delay = 0;

	if ((current_object->flags & 0x80000000u) != 0u)
	{
		project_object(&ignored, &ignored_2);
		current_object->anchor_x = current_object->projected_x;
		current_object->anchor_y = current_object->projected_y_int;
		if (object_parent(current_object)->geyser_front.holding_back == 0u && current_object->geyser_wait.erupt_delay <= game->scroll_position)
			object_set_handler(current_object, FUNCTION_geyser_erupt);
		queue_sprite(ignored_2);
		return;
	}
	project_object(&ignored, &ignored_2);
	current_object->anchor_x = current_object->projected_x;
	current_object->anchor_y = current_object->projected_y_int;
	if ((object_parent(current_object)->flags & 1u) != 0u)
		current_object->geyser_wait.draw_depth--;
	if (object_parent(current_object)->geyser_front.holding_back == 0u)
	{
		erupt_delay = current_object->geyser_wait.erupt_delay;
		current_object->geyser_wait.erupt_delay = erupt_delay - 1u;
		if ((int16_t)erupt_delay <= 1)
			object_set_handler(current_object, FUNCTION_geyser_erupt);
	}
}

/* An erupting geyser: the ground cracks (geyser_animation, faster from frame 3, sound 0xA at frame 3),
   then the water jet (geyser_jet_animation, looping); touchable from frame 4, removed below screen y
   0x180. Row geysers draw their jet at draw_depth (one back for each new row of their front), the others
   at screen_y. */
void geyser_erupt(void)
{
	struct object *ignored_object = NULL;
	uint8_t sound_id = 0;
	uint32_t at_last_step = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if ((int8_t)current_object->animation_frame >= 3)
		current_object->animation_speed = 2u;
	at_last_step = animate_around_anchor();
	if (at_last_step != 0u)
		object_set_animation(current_object, geyser_jet_animation_data);
	if (current_object->animation_frame == 3u && (uint8_t)current_object->animation_timer == current_object->animation_speed)
	{
		sound_id = 0xAu;
		play_sound(sound_id, &ignored, &ignored_2);
	}
	update_screen_position(&ignored_3, &ignored);
	if (current_object->screen_y > 0x180)
	{
		delete_current_object();
		return;
	}
	if (current_object->animation == geyser_jet_animation_ADDRESS || (int8_t)current_object->animation_frame > 3)
		add_to_touchable_list(ignored_3);
	if ((object_parent(current_object)->flags & 1u) != 0u)
		current_object->geyser_erupt.draw_depth--;
	if ((current_object->flags & 0x80000000u) != 0u || (current_object->animation != geyser_jet_animation_ADDRESS && (int8_t)current_object->animation_frame < 4))
	{
		queue_sprite(ignored);
		return;
	}
	depth = current_object->geyser_erupt.draw_depth;
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Spawns the waterfall as a group leader (group_leaders[the record's leader & 3]) from the record: x, y,
   z, direction and its group_leader_data path; a multi-part sprite whose part list is a second-pool copy
   of waterfall_parts, waterfall_animation at 3 frames a step; handler waterfall_move. With no
   second-pool block free the object it allocated is left unset. */
void spawn_waterfall(const struct leader_spawn *record, uint32_t *p_spawned, uint32_t *p_free_stack, uint32_t *p_block)
{
	uint32_t block = *p_block;
	uint32_t ignored = 0;
	struct object *object = NULL;

	{
		struct object unwritten;
		struct object *made_block = &unwritten;
		allocate_object_outside_loop(p_spawned, &made_block);
		if (made_block != &unwritten)
			block = address_of(made_block);
	}
	if (*p_spawned != 0u && (uint16_t)game->free_object_stack_2[0] != 0u)
	{
		game->group_leaders[record->leader & 3u] = block;
		OBJECT(block)->x_int = record->x;
		OBJECT(block)->x_fraction = 0u;
		OBJECT(block)->y_int = record->y;
		OBJECT(block)->y_fraction = 0u;
		OBJECT(block)->z_int = record->z;
		OBJECT(block)->z_fraction = 0u;
		OBJECT(block)->floor_z = OBJECT(block)->z;
		OBJECT(block)->direction = record->direction;
		OBJECT(block)->waterfall.path = record->path + group_leader_data_ADDRESS;
		object_set_handler(OBJECT(block), FUNCTION_waterfall_move);
		OBJECT(block)->sprite_flags = 0xD00Au;
		OBJECT(block)->flags = 0u;
		OBJECT(block)->sprite_offset_x = 0;
		OBJECT(block)->sprite_offset_y = 0;
		OBJECT(block)->waterfall.holding_back = 0u;
		OBJECT(block)->waterfall.sound_timer = 0u;
		OBJECT(block)->waterfall.wait_timer = 1;
		object_set_animation(OBJECT(block), waterfall_animation_data);
		OBJECT(block)->animation_frame = 0u;
		OBJECT(block)->animation_speed = 3u;
		OBJECT(block)->animation_timer = 0;
		object = pointer_if_any(block);
		{
			struct object unwritten;
			struct object *made_block = &unwritten;
			allocate_object_2(&ignored, p_free_stack, &made_block);
			if (made_block != &unwritten)
				block = address_of(made_block);
		}
		move_halfwords_backward(block, waterfall_parts_ADDRESS, 0xDu);
		set_halves32(&object->part_list, block);
		*p_spawned = 0xFFFFFFFFu;
	}
	*p_block = block;
}

/* The waterfall, a group leader moving up the river (-y), the chasers' routine: its path
   (waterfall_read_script) on the first frame and while play goes on; when a player mishap, a drop-in or
   no player in play begins it holds back (base_speed 0, screen_threshold 0x160, both saved, hold_timer
   0xFF), then only steps (waterfall_move_step). */
void waterfall_move(void)
{
	uint32_t flags = 0;

	flags = current_object->flags;
	current_object->flags = flags | 0x80000000u;
	if ((flags & 0x80000000u) == 0u)
	{
		waterfall_read_script();
		return;
	}
	if (current_object->waterfall.holding_back != 0u)
	{
		waterfall_move_step();
		return;
	}
	if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
	{
		waterfall_read_script();
		return;
	}
	current_object->waterfall.holding_back = 0xFFu;
	current_object->waterfall.saved_base_speed = current_object->waterfall.base_speed;
	current_object->waterfall.base_speed = 0;
	current_object->waterfall.hold_start_position = game->scroll_position;
	current_object->waterfall.hold_timer = 0xFFu;
	current_object->waterfall.saved_threshold = current_object->waterfall.screen_threshold;
	current_object->waterfall.screen_threshold = 0x160;
	waterfall_move_step();
}

/* The waterfall's path: once wait_timer has run out and scroll_position reaches the entry's position it
   loads the entry's screen_threshold, catch_up_factor, base_speed and wait_timer, or at the path's end
   frees its part list and is removed; then waterfall_move_step. */
void waterfall_read_script(void)
{
	uint16_t part_list = 0;
	const struct chase_step_at_scroll *cursor = NULL;
	uint16_t wait_timer = 0, trigger_scroll = 0;

	wait_timer = current_object->waterfall.wait_timer;
	current_object->waterfall.wait_timer = wait_timer - 1u;
	if ((int16_t)wait_timer > 1)
	{
		waterfall_move_step();
		return;
	}
	current_object->waterfall.wait_timer = 0;
	cursor = object_waterfall_path(current_object);
	trigger_scroll = cursor->position;
	if (game->scroll_position < trigger_scroll)
	{
		waterfall_move_step();
		return;
	}
	if (cursor->catch_up_factor < 0)
	{
		part_list = (uint16_t)program_halves32(&current_object->part_list);
		free_object_2(part_list);
		delete_current_object();
		return;
	}
	current_object->waterfall.screen_threshold = cursor->screen_threshold;
	current_object->waterfall.catch_up_factor = cursor->catch_up_factor;
	current_object->waterfall.base_speed = cursor->base_speed;
	current_object->waterfall.wait_timer = cursor->wait;
	current_object->waterfall.path = address_of(&cursor->wait) + 2u;
	waterfall_move_step();
}

/* A step of the waterfall: chaser_speed by the chasers' rule (base_speed while screen_x is within
   screen_threshold and screen_y within 0xE0, else camera speed x catch_up_factor, at least base_speed),
   and past the wait it moves -y by it; from y 0x1480 geyser_front_start. Sound 0x10 every 0x3C frames
   unless map_screen_active; animated, drawn. */
void waterfall_move_step(void)
{
	struct object *ignored_object = NULL;
	uint8_t sound_id = 0;
	uint16_t speed = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_6 = 0, slope_height = 0;
	uint8_t hold_timer = 0;
	uint16_t sound_timer = 0;

	find_floor(&ignored, &ignored_2, &ignored_3, &slope_height, &ignored_4);
	project_object(&ignored, &ignored_2);
	if (current_object->waterfall.holding_back == 0u)
	{
		if (current_object->screen_x <= current_object->waterfall.screen_threshold && current_object->screen_y <= 0xE0)
		{
			speed = (uint16_t)current_object->waterfall.base_speed;
			game->chaser_speed = speed;
			if (current_object->waterfall.wait_timer <= 0)
				current_object->y -= (uint32_t)game->chaser_speed << 12;
			if (current_object->y_int <= 0x1480)
				game->geyser_front_start = 0xFFu;
			if (game->map_screen_active == 0u)
			{
				sound_timer = current_object->waterfall.sound_timer;
				current_object->waterfall.sound_timer = sound_timer - 1u;
				if ((int16_t)sound_timer <= 1)
				{
					current_object->waterfall.sound_timer = 0x3Cu;
					sound_id = 0x10u;
					play_sound(sound_id, &ignored_2, &ignored_3);
				}
			}
			animate_all_parts(&ignored_6, &ignored_4);
			depth = (uint16_t)(current_object->screen_y - 0x60u);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		current_object->waterfall.wait_timer = 0;
		if (current_object->waterfall.holding_back != 0u)
		{
			current_object->waterfall.holding_back = 0u;
			current_object->waterfall.screen_threshold = current_object->waterfall.saved_threshold;
			current_object->waterfall.base_speed = current_object->waterfall.saved_base_speed;
		}
		compute_camera_ground_speed(slope_height);
		speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->waterfall.catch_up_factor) >> 8;
		if ((int16_t)speed <= current_object->waterfall.base_speed)
			speed = (uint16_t)current_object->waterfall.base_speed;
	}
	else if ((int16_t)(game->scroll_position - current_object->waterfall.hold_start_position) >= 0x300)
	{
		current_object->waterfall.holding_back = 0u;
		current_object->waterfall.screen_threshold = current_object->waterfall.saved_threshold;
		current_object->waterfall.base_speed = current_object->waterfall.saved_base_speed;
		compute_camera_ground_speed(slope_height);
		speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->waterfall.catch_up_factor) >> 8;
		if ((int16_t)speed <= current_object->waterfall.base_speed)
			speed = (uint16_t)current_object->waterfall.base_speed;
	}
	else
	{
		if (game->no_player_in_play != 0u)
			current_object->waterfall.hold_timer = 0xFFu;
		hold_timer = current_object->waterfall.hold_timer;
		current_object->waterfall.hold_timer = hold_timer - 1u;
		if (hold_timer == 0u)
		{
			current_object->waterfall.holding_back = 0u;
			current_object->waterfall.screen_threshold = current_object->waterfall.saved_threshold;
			current_object->waterfall.base_speed = current_object->waterfall.saved_base_speed;
			compute_camera_ground_speed(slope_height);
			speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->waterfall.catch_up_factor) >> 8;
			if ((int16_t)speed <= current_object->waterfall.base_speed)
				speed = (uint16_t)current_object->waterfall.base_speed;
		}
		else
		{
			if (current_object->screen_x <= current_object->waterfall.screen_threshold && current_object->screen_y <= 0xE0)
			{
				speed = (uint16_t)current_object->waterfall.base_speed;
				game->chaser_speed = speed;
				if (current_object->waterfall.wait_timer <= 0)
					current_object->y -= (uint32_t)game->chaser_speed << 12;
				if (current_object->y_int <= 0x1480)
					game->geyser_front_start = 0xFFu;
				if (game->map_screen_active == 0u)
				{
					sound_timer = current_object->waterfall.sound_timer;
					current_object->waterfall.sound_timer = sound_timer - 1u;
					if ((int16_t)sound_timer <= 1)
					{
						current_object->waterfall.sound_timer = 0x3Cu;
						sound_id = 0x10u;
						play_sound(sound_id, &ignored_2, &ignored_3);
					}
				}
				animate_all_parts(&ignored_6, &ignored_4);
				depth = (uint16_t)(current_object->screen_y - 0x60u);
				queue_sprite_at_depth(&ignored_object, &depth);
				return;
			}
			current_object->waterfall.wait_timer = 0;
			if (current_object->waterfall.holding_back != 0u)
			{
				current_object->waterfall.holding_back = 0u;
				current_object->waterfall.screen_threshold = current_object->waterfall.saved_threshold;
				current_object->waterfall.base_speed = current_object->waterfall.saved_base_speed;
			}
			compute_camera_ground_speed(slope_height);
			speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->waterfall.catch_up_factor) >> 8;
			if ((int16_t)speed <= current_object->waterfall.base_speed)
				speed = (uint16_t)current_object->waterfall.base_speed;
		}
	}
	game->chaser_speed = speed;
	if (current_object->waterfall.wait_timer <= 0)
		current_object->y -= (uint32_t)game->chaser_speed << 12;
	if (current_object->y_int <= 0x1480)
		game->geyser_front_start = 0xFFu;
	if (game->map_screen_active == 0u)
	{
		sound_timer = current_object->waterfall.sound_timer;
		current_object->waterfall.sound_timer = sound_timer - 1u;
		if ((int16_t)sound_timer <= 1)
		{
			current_object->waterfall.sound_timer = 0x3Cu;
			sound_id = 0x10u;
			play_sound(sound_id, &ignored_2, &ignored_3);
		}
	}
	animate_all_parts(&ignored_6, &ignored_4);
	depth = (uint16_t)(current_object->screen_y - 0x60u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* A row of the river's water, its parent the waterfall: its frame follows the waterfall's
   animation_frame, drawn at screen_y + depth_offset, removed below screen y 0xE8. Once the waterfall
   reaches its y it takes two clip entries (given two second-pool blocks) cutting it at the waterfall's
   line; with the waterfall 0x5C past, it frees them and goes. */
void river_water_update(void)
{
	uint16_t child = 0;
	uint32_t clip_x = 0, clips_left = 0, depth = 0, floor_z = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, point_y = 0;
	struct object *object = NULL, *object_3 = NULL, *object_4 = NULL, *ignored_object = NULL;

	switch (current_object->river_water.state)
	{
	case 0:
	case 4:
		project_object(&ignored, &ignored_2);
		current_object->river_water.state++;
		current_player = object_as_player(current_object);
		current_player = object_as_player(object_parent(current_object));
		if (player_as_object(current_player)->y_int <= current_object->y_int)
			current_object->river_water.state++;
		if (current_object->screen_y > 0xE8)
		{
			delete_current_object();
			return;
		}
		current_object->sprite_frame = object_animation(current_object)->frames[object_parent(current_object)->animation_frame];
		update_screen_position(&ignored, &ignored_2);
		if ((uint16_t)(current_object->screen_x + 0x10u) >= 0x1A1u || current_object->screen_y <= -0xB0)
			return;
		depth = (uint16_t)(current_object->screen_y + current_object->river_water.depth_offset);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 1:
		current_player = object_as_player(current_object);
		current_player = object_as_player(object_parent(current_object));
		if (player_as_object(current_player)->y_int <= current_object->y_int)
			current_object->river_water.state++;
		if (current_object->screen_y > 0xE8)
		{
			delete_current_object();
			return;
		}
		current_object->sprite_frame = object_animation(current_object)->frames[object_parent(current_object)->animation_frame];
		update_screen_position(&ignored, &ignored_2);
		if ((uint16_t)(current_object->screen_x + 0x10u) >= 0x1A1u || current_object->screen_y <= -0xB0)
			return;
		depth = (uint16_t)(current_object->screen_y + current_object->river_water.depth_offset);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 2:
		if (game->free_object_stack_2[0] < 2)
		{
			if (current_object->screen_y > 0xE8)
			{
				delete_current_object();
				return;
			}
			current_object->sprite_frame = object_animation(current_object)->frames[object_parent(current_object)->animation_frame];
			update_screen_position(&ignored, &ignored_2);
			if ((uint16_t)(current_object->screen_x + 0x10u) >= 0x1A1u || current_object->screen_y <= -0xB0)
				return;
			depth = (uint16_t)(current_object->screen_y + current_object->river_water.depth_offset);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		current_object->river_water.state++;
		clips_left = 2u;
		object_3 = current_object;
		do
		{
			object_4 = object_3;
			allocate_object_2(&ignored, &ignored_3, &object_3);
			object = object_3;
			object->sprite_flags = 0x5000u;
			object->sprite_frame = 0xE0u;
			object->sprite_palette = 0u;
			object->sprite_scale = 0x140u;
			object->sprite_layer = 0u;
			object->screen_y = 0;
			object->screen_x = 0;
			object->hitbox_size_x = 0u;
			object_set_parent(object_3, object_4);
			object_set_child(object_4, object_3);
			clips_left--;
		} while (clips_left != 0u);
	case 3:
		current_object->sprite_frame = object_animation(current_object)->frames[object_parent(current_object)->animation_frame];
		update_screen_position(&ignored, &ignored_2);
		object = object_parent(current_object);
		if ((int16_t)(current_object->y_int - 0x5Cu) < object->y_int)
		{
			clip_x = current_object->x;
			point_y = object->y;
			floor_z = current_object->floor_z;
			project_point(floor_z, &ignored_2, &clip_x, &point_y);
			object_child(current_object)->sprite_scale = clip_x;
			if ((uint16_t)(current_object->screen_x + 0x10u) < 0x1A1u)
			{
				current_object->draw_depth = current_object->screen_y + current_object->river_water.depth_offset;
				current_object = object_child(current_object);
				current_object = object_child(current_object);
				depth = object_cursor->draw_depth;
				queue_sprite_at_depth(&ignored_object, &depth);
				current_object = object_cursor;
				depth = object_cursor->draw_depth;
				queue_sprite_at_depth(&ignored_object, &depth);
				current_object = object_child(current_object);
				depth = object_cursor->draw_depth;
				queue_sprite_at_depth(&ignored_object, &depth);
			}
			return;
		}
		child = current_object->child;
		free_object_2(child);
		current_object = object_child(current_object);
		child = current_object->child;
		free_object_2(child);
		delete_current_object();
		return;
	}
}

/* Sets up a stone block from stone_block_positions[sprite_frame] (the spawn record's index): x, y, z and
   depth_offset; sprite 0x8A00, palette 0x9120; handler stone_block_draw. */
void stone_block_init(void)
{
	uint32_t ignored = 0, ignored_2 = 0;
	const struct stone_block_position *record = NULL;

	record = &stone_block_positions[current_object->sprite_frame];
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
	project_object(&ignored, &ignored_2);
	object_set_handler(current_object, FUNCTION_stone_block_draw);
}

/* A stone block: queued at screen_y + depth_offset until it has left the screen (check_left_screen),
   then removed. */
void stone_block_draw(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, off_screen = 0;

	off_screen = check_left_screen();
	if (off_screen == 0u)
	{
		update_screen_position(&ignored, &ignored_2);
		depth = (uint16_t)(current_object->screen_y + current_object->stone_block.depth_offset);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	delete_current_object();
}

/* When the geyser front reaches its top: makes the invisible geyser line at
   geyser_line_starts[sprite_frame] (x, y, z, and its path in geyser_line_scripts); handler
   geyser_line_move. */
void spawn_geyser_line(uint32_t line)
{
	uint32_t free_count = 0;
	const struct geyser_line_start *record = NULL;
	struct object *object = NULL;

	allocate_object(&free_count, &object);
	if (free_count != 0u)
	{
		record = &geyser_line_starts[current_object->sprite_frame];
		object->x_int = record->x;
		object->x_fraction = 0u;
		object->y_int = record->y;
		object->y_fraction = 0u;
		object->z_int = record->z;
		object->z_fraction = 0u;
		object->floor_z = object->z;
		object->geyser_line.path = record->script + geyser_line_scripts_ADDRESS;
		object->geyser_line.holding_back = 0u;
		object->geyser_line.wait_timer = 0;
		object->flags = 0u;
		object_set_handler(object, FUNCTION_geyser_line_move);
		object->geyser_line.travel = 0;
	}
}

/* The invisible geyser line: once its wait is over it takes the next geyser_line_scripts entry (speed,
   wait_timer) when scroll_position reaches its position or y its y limit; it moves -y by speed, a geyser
   burst every 0x300 of travel, one more at the script's end, then goes. After a player mishap it stands
   still for up to 0xFF frames or 0x300 scroll units. */
void geyser_line_move(void)
{
	uint32_t hold_distance = 0, ignored = 0;
	const struct geyser_line_step *cursor = NULL;
	uint8_t hold_timer = 0;
	uint16_t wait_timer = 0, trigger_scroll = 0, trigger_y = 0;

	if (current_object->geyser_line.holding_back == 0u)
	{
		if (game->no_player_in_play != 0u || game->player_mishap != 0u || game->player_dropping_in != 0u)
		{
			current_object->geyser_line.holding_back = 0xFFu;
			current_object->geyser_line.hold_start_position = game->scroll_position;
			current_object->geyser_line.hold_timer = 0xFFu;
		}
		else
		{
			wait_timer = current_object->geyser_line.wait_timer;
			current_object->geyser_line.wait_timer = wait_timer - 1u;
			if ((int16_t)wait_timer <= 1)
			{
				current_object->geyser_line.wait_timer = 0;
				cursor = object_geyser_line_path(current_object);
				trigger_scroll = cursor->position;
				if (game->scroll_position < trigger_scroll)
				{
					trigger_y = cursor->y_limit;
					if (current_object->y_int <= (int16_t)trigger_y)
					{
						if (cursor->wait < 0)
						{
							spawn_geyser_burst();
							delete_current_object();
							return;
						}
						current_object->geyser_line.speed = cursor->speed;
						current_object->geyser_line.wait_timer = cursor->wait;
						current_object->geyser_line.path = address_of(&cursor->wait) + 2u;
					}
				}
				else
				{
					if (cursor->wait < 0)
					{
						spawn_geyser_burst();
						delete_current_object();
						return;
					}
					current_object->geyser_line.speed = cursor->speed;
					current_object->geyser_line.wait_timer = cursor->wait;
					current_object->geyser_line.path = address_of(&cursor->wait) + 2u;
				}
			}
		}
	}
	project_object(&hold_distance, &ignored);
	if (current_object->geyser_line.holding_back == 0u)
	{
		if (current_object->geyser_line.holding_back == 0u)
		{
			hold_distance = (hold_distance & ~0xFFFFu) | (uint16_t)current_object->geyser_line.speed;
			current_object->geyser_line.travel += hold_distance;
			current_object->y -= hold_distance << 12;
			if (current_object->geyser_line.travel >= 0x300)
			{
				spawn_geyser_burst();
				current_object->geyser_line.travel = 0;
			}
		}
		return;
	}
	hold_distance = (hold_distance & ~0xFFFFu) | game->scroll_position;
	hold_distance = (hold_distance & ~0xFFFFu) | (uint16_t)(hold_distance - current_object->geyser_line.hold_start_position);
	if ((int16_t)hold_distance >= 0x300)
	{
		current_object->geyser_line.holding_back = 0u;
		if (current_object->geyser_line.holding_back == 0u)
		{
			hold_distance = (hold_distance & ~0xFFFFu) | (uint16_t)current_object->geyser_line.speed;
			current_object->geyser_line.travel += hold_distance;
			current_object->y -= hold_distance << 12;
			if (current_object->geyser_line.travel >= 0x300)
			{
				spawn_geyser_burst();
				current_object->geyser_line.travel = 0;
			}
		}
		return;
	}
	if (game->no_player_in_play != 0u)
		current_object->geyser_line.hold_timer = 0xFFu;
	hold_timer = current_object->geyser_line.hold_timer;
	current_object->geyser_line.hold_timer = hold_timer - 1u;
	if (hold_timer != 0u)
	{
		if (current_object->geyser_line.holding_back == 0u)
		{
			hold_distance = (hold_distance & ~0xFFFFu) | (uint16_t)current_object->geyser_line.speed;
			current_object->geyser_line.travel += hold_distance;
			current_object->y -= hold_distance << 12;
			if (current_object->geyser_line.travel >= 0x300)
			{
				spawn_geyser_burst();
				current_object->geyser_line.travel = 0;
			}
		}
		return;
	}
	current_object->geyser_line.holding_back = 0u;
	if (current_object->geyser_line.holding_back == 0u)
	{
		hold_distance = (hold_distance & ~0xFFFFu) | (uint16_t)current_object->geyser_line.speed;
		current_object->geyser_line.travel += hold_distance;
		current_object->y -= hold_distance << 12;
		if (current_object->geyser_line.travel >= 0x300)
		{
			spawn_geyser_burst();
			current_object->geyser_line.travel = 0;
		}
	}
}

/* Makes a geyser burst at the geyser line's position: palette 0x9130, a 0x30 x 0x30 box hitbox 0xA0 high
   of kind 0x29 (it hurts), geyser_burst_animation at 6 frames a step; handler geyser_burst_start. */
void spawn_geyser_burst(void)
{
	uint32_t free_count = 0;
	struct object *object = NULL;

	allocate_object(&free_count, &object);
	if (free_count != 0u)
	{
		object->sprite_flags = 0x1004u;
		object->sprite_palette = 0x9130u;
		object_set_handler(object, FUNCTION_geyser_burst_start);
		object->hitbox_size_x = 0x30u;
		object->hitbox_size_y = 0x30u;
		object->hitbox_offset_x = 0;
		object->hitbox_offset_y = 0;
		object->sprite_offset_x = 0x14;
		object->sprite_offset_y = 8;
		object->hitbox_height = 0xA0u;
		object->flags = 2u;
		object->kind = 0x29u;
		object->direction = 0x100u;
		object_set_animation(object, geyser_burst_animation_data);
		object->animation_frame = 0xFFu;
		object->animation_speed = 6u;
		object->animation_timer = 0;
		object->x = current_object->x;
		object->y = current_object->y;
		object->z = current_object->z;
	}
}

/* Places a geyser burst on screen (project_object) and hands it to geyser_burst_erupt from the next
   frame. */
void geyser_burst_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	project_object(&ignored, &ignored_2);
	object_set_handler(current_object, FUNCTION_geyser_burst_erupt);
}

/* A geyser burst: the ground cracks and bursts (geyser_burst_animation, faster from frame 4, sound 0xA
   as frame 4 starts), then it sprays (geyser_burst_spray_animation, looping), touchable only while
   spraying; queued at screen_y - 0x10, removed once off screen. */
void geyser_burst_erupt(void)
{
	struct object *ignored_object = NULL;
	uint8_t sound_id = 0;
	uint32_t at_last_step = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, off_screen = 0;

	off_screen = is_off_screen();
	if (off_screen != 0u)
	{
		delete_current_object();
		return;
	}
	animate(&ignored, &ignored_2, &at_last_step);
	if (current_object->animation != geyser_burst_spray_animation_ADDRESS)
	{
		if (current_object->animation_frame != 4u)
		{
			if ((uint8_t)at_last_step != 0u)
				object_set_animation(current_object, geyser_burst_spray_animation_data);
		}
		else
			current_object->animation_speed = 2u;
	}
	if (current_object->animation != geyser_burst_spray_animation_ADDRESS && current_object->animation_frame == 4u && current_object->animation_speed == (uint8_t)current_object->animation_timer)
	{
		sound_id = 0xAu;
		play_sound(sound_id, &ignored, &ignored_3);
	}
	update_screen_position(&ignored_4, &ignored);
	if (current_object->animation == geyser_burst_spray_animation_ADDRESS)
		add_to_touchable_list(ignored_4);
	depth = (uint16_t)(current_object->screen_y - 0x10u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Sets up stage 0x10's propeller machine as chaser_object: multi-part, a 0xF2 x 0x80 box 0xF0 high of
   kind 0x18, propeller_machine_animation and propeller_machine_path. With a take_free_object block it
   copies propeller_machine_parts there as its part list, spawns its back zone (spawn_chaser_back_zone 0)
   and chases (propeller_machine_chase); else it retries next frame. */
void propeller_machine_init(void)
{
	uint32_t free_count = 0, parts = 0, zone_index = 0;

	object_set_propeller_machine_path(current_object, propeller_machine_path_data);
	current_object->sprite_flags = 0xD004u;
	current_object->kind = 0x18u;
	current_object->flags = 0x40000002u;
	current_object->hitbox_size_x = 0xF2u;
	current_object->hitbox_size_y = 0x80u;
	current_object->direction = 0x200u;
	current_object->hitbox_height = 0xF0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = -8;
	current_object->hitbox_offset_x = -8;
	current_object->hitbox_offset_y = -0x70;
	game_set_chaser_object(current_object);
	current_object->propeller_machine.sound_timer = 0u;
	object_set_animation(current_object, propeller_machine_animation_data);
	current_object->animation_frame = 0u;
	current_object->animation_speed = 5u;
	current_object->animation_timer = 0;
	current_object->propeller_machine.holding_back = 0u;
	current_object->propeller_machine.wait_timer = 0;
	object_set_handler(current_object, FUNCTION_propeller_machine_init);
	{
		struct object unwritten;
		struct object *made_object = &unwritten;
		take_free_object(&free_count, &made_object);
		if (made_object != &unwritten)
			parts = address_of(made_object);
	}
	if (free_count != 0u)
	{
		move_halfwords(parts, propeller_machine_parts_ADDRESS, 0x2Du);
		set_halves32(&current_object->part_list, parts);
		zone_index = 0u;
		spawn_chaser_back_zone(zone_index, pointer_if_any(parts));
		object_set_handler(current_object, FUNCTION_propeller_machine_chase);
	}
}

/* The propeller machine chasing the players (+y), the chasers' routine: its path
   (propeller_machine_read_script) on the first frame and while play goes on; when a player mishap, a
   drop-in or no player in play begins it holds back (base_speed 0, screen_threshold -0x50, both saved,
   hold_timer 0xFF), then only steps (propeller_machine_chase_step). */
void propeller_machine_chase(void)
{
	uint32_t flags = 0;

	flags = current_object->flags;
	current_object->flags = flags | 0x80000000u;
	if ((flags & 0x80000000u) == 0u)
	{
		propeller_machine_read_script();
		return;
	}
	if (current_object->propeller_machine.holding_back != 0u)
	{
		propeller_machine_chase_step();
		return;
	}
	if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
	{
		propeller_machine_read_script();
		return;
	}
	current_object->propeller_machine.holding_back = 0xFFu;
	current_object->propeller_machine.saved_base_speed = current_object->propeller_machine.base_speed;
	current_object->propeller_machine.base_speed = 0;
	current_object->propeller_machine.hold_start_position = game->scroll_position;
	current_object->propeller_machine.hold_timer = 0xFFu;
	current_object->propeller_machine.saved_threshold = current_object->propeller_machine.screen_threshold;
	current_object->propeller_machine.screen_threshold = -0x50;
	propeller_machine_chase_step();
}

/* The propeller machine's path: once wait_timer has run out, when scroll_position reaches the entry's
   position or y its y limit it loads the entry's screen_threshold, catch_up_factor, base_speed and
   wait_timer, or at the path's end frees its part list block (sprite_frame is part_list's low half) and
   is removed; then propeller_machine_chase_step. */
void propeller_machine_read_script(void)
{
	const struct chase_step_with_limit *cursor = NULL;
	uint16_t wait_timer = 0, trigger_scroll = 0, trigger_y = 0;

	wait_timer = current_object->propeller_machine.wait_timer;
	current_object->propeller_machine.wait_timer = wait_timer - 1u;
	if ((int16_t)wait_timer > 1)
	{
		propeller_machine_chase_step();
		return;
	}
	current_object->propeller_machine.wait_timer = 0;
	cursor = object_propeller_machine_path(current_object);
	trigger_scroll = cursor->position;
	if (trigger_scroll <= game->scroll_position)
	{
		if (cursor->catch_up_factor < 0)
		{
			current_object = object_sprite_frame(current_object);
			push_free_object();
			delete_current_object();
			return;
		}
		current_object->propeller_machine.screen_threshold = cursor->screen_threshold;
		current_object->propeller_machine.catch_up_factor = cursor->catch_up_factor;
		current_object->propeller_machine.base_speed = cursor->base_speed;
		current_object->propeller_machine.wait_timer = cursor->wait;
		current_object->propeller_machine.path = address_of(&cursor->wait) + 2u;
		propeller_machine_chase_step();
		return;
	}
	trigger_y = cursor->limit;
	if (current_object->y_int < (int16_t)trigger_y)
	{
		propeller_machine_chase_step();
		return;
	}
	if (cursor->catch_up_factor < 0)
	{
		current_object = object_sprite_frame(current_object);
		push_free_object();
		delete_current_object();
		return;
	}
	current_object->propeller_machine.screen_threshold = cursor->screen_threshold;
	current_object->propeller_machine.catch_up_factor = cursor->catch_up_factor;
	current_object->propeller_machine.base_speed = cursor->base_speed;
	current_object->propeller_machine.wait_timer = cursor->wait;
	current_object->propeller_machine.path = address_of(&cursor->wait) + 2u;
	propeller_machine_chase_step();
}

/* A step of the propeller machine: past the wait it moves +y by chaser_speed (base_speed from
   screen_threshold on, else camera_slope_speed x catch_up_factor, at least base_speed); the propellers
   turn (propeller_machine_animation in three parts). From y 0x1B00 its box is 0x68 high, from 0x1BB0
   geyser_front_start; sound 0xB every 0x3C frames on screen; zone list. */
void propeller_machine_chase_step(void)
{
	struct object *ignored_object = NULL;
	uint8_t sound_id = 0;
	uint16_t move_speed = 0, part_frame = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, next_frame = 0, slope_factor = 0;
	const struct frame_animation *animation = NULL;
	const struct propeller_machine_animation_step *frame_entry = NULL;
	uint8_t hold_timer = 0, animation_timer = 0;
	uint16_t sound_timer = 0;

	if (current_object->propeller_machine.holding_back != 0u)
	{
		if ((int16_t)(game->scroll_position - current_object->propeller_machine.hold_start_position) >= 0x300)
		{
			current_object->propeller_machine.holding_back = 0u;
			current_object->propeller_machine.screen_threshold = current_object->propeller_machine.saved_threshold;
			current_object->propeller_machine.base_speed = current_object->propeller_machine.saved_base_speed;
		}
		else
		{
			if (game->no_player_in_play != 0u)
				current_object->propeller_machine.hold_timer = 0xFFu;
			hold_timer = current_object->propeller_machine.hold_timer;
			current_object->propeller_machine.hold_timer = hold_timer - 1u;
			if (hold_timer == 0u)
			{
				current_object->propeller_machine.holding_back = 0u;
				current_object->propeller_machine.screen_threshold = current_object->propeller_machine.saved_threshold;
				current_object->propeller_machine.base_speed = current_object->propeller_machine.saved_base_speed;
			}
		}
	}
	if (current_object->propeller_machine.wait_timer <= 0)
	{
		if (current_object->propeller_machine.screen_threshold <= current_object->screen_x)
			move_speed = (uint16_t)current_object->propeller_machine.base_speed;
		else
		{
			slope_factor = 0u;
			compute_camera_slope_speed(0u, slope_factor);
			move_speed = (uint16_t)((uint32_t)game->camera_slope_speed_int * current_object->propeller_machine.catch_up_factor) >> 8;
			if ((int16_t)move_speed <= current_object->propeller_machine.base_speed)
				move_speed = (uint16_t)current_object->propeller_machine.base_speed;
		}
		game->chaser_speed = move_speed;
		current_object->y += (uint32_t)game->chaser_speed << 12;
	}
	animation_timer = current_object->animation_timer;
	current_object->animation_timer = animation_timer - 1u;
	if ((int8_t)animation_timer <= 1)
	{
		current_object->animation_timer = current_object->animation_speed;
		animation = object_animation(current_object);
		next_frame = current_object->animation_frame;
		next_frame = (uint16_t)(next_frame + 1u);
		if ((int16_t)animation->last_frame < (int16_t)next_frame)
			next_frame = 0u;
		current_object->animation_frame = next_frame;
		frame_entry = rom_pointer(address_of(animation) + 2u + next_frame * 4u);
		part_frame = frame_entry->parts_6_9_frame;
		mem_write16(program_halves32(&current_object->part_list) + 0x22u, frame_entry->part_4_frame);
		mem_write16(program_halves32(&current_object->part_list) + 0x32u, part_frame);
		mem_write16(program_halves32(&current_object->part_list) + 0x4Au, part_frame);
	}
	if (current_object->y_int >= 0x1BB0)
		game->geyser_front_start = 0xFFu;
	if (current_object->y_int >= 0x1B00)
		current_object->hitbox_height = 0x68u;
	if (current_object->screen_y < 0x130)
	{
		if (current_object->screen_x < -0x80)
			current_object->propeller_machine.sound_timer = 0u;
		else
		{
			sound_timer = current_object->propeller_machine.sound_timer;
			current_object->propeller_machine.sound_timer = sound_timer - 1u;
			if ((int16_t)sound_timer <= 1)
			{
				current_object->propeller_machine.sound_timer = 0x3Cu;
				sound_id = 0xBu;
				play_sound(sound_id, &ignored_2, &ignored_3);
			}
		}
	}
	find_floor(&ignored_4, &ignored_2, &ignored_3, &ignored, &ignored_5);
	current_object->z = current_object->floor_z;
	project_object(&ignored_4, &ignored_2);
	add_to_zone_list(ignored_4);
	depth = (uint16_t)(current_object->screen_y - 0x40u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Sets up stage 0x10's barred gate: sprite 0x9F00 (palette 0x92F0) at height 0x158, with
   barred_gate_animation ready at 2 frames a step; handler barred_gate_update. */
void barred_gate_init(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	current_object->sprite_flags = 0x1008u;
	current_object->sprite_frame = 0x9F00u;
	current_object->sprite_palette = 0x92F0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = -0x49;
	current_object->flags = 0u;
	object_set_animation(current_object, barred_gate_animation_data);
	current_object->animation_frame = 0u;
	current_object->animation_speed = 2u;
	current_object->animation_timer = 0;
	current_object->z = 0x1580000;
	project_object(&ignored, &ignored_2);
	current_object->anchor_x = current_object->projected_x;
	current_object->anchor_y = current_object->projected_y_int;
	object_set_handler(current_object, FUNCTION_barred_gate_update);
}

/* The barred gate: removed once off screen (margin 0x50); once barred_gate_closing is set it plays
   barred_gate_animation once, then sound 0x29 (animation_frame 0xFF stops it). Queued at screen_y -
   0x40. */
void barred_gate_update(void)
{
	struct object *ignored_object = NULL;
	uint8_t sound_id = 0;
	uint16_t margin = 0;
	uint32_t at_last_step = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, off_screen = 0;

	margin = 0x50u;
	off_screen = check_left_screen_margin(margin);
	if (off_screen != 0u)
	{
		delete_current_object();
		return;
	}
	if ((int8_t)current_object->animation_frame >= 0 && game->barred_gate_closing != 0u)
	{
		animate(&ignored, &ignored_2, &at_last_step);
		if ((uint8_t)at_last_step != 0u)
		{
			current_object->animation_frame = 0xFFu;
			sound_id = 0x29u;
			play_sound(sound_id, &ignored, &ignored_3);
		}
	}
	update_screen_position(&ignored_4, &ignored);
	depth = (uint16_t)(current_object->screen_y - 0x40u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Sets up stage 0x10's scene anchor from scene_anchor_positions[sprite_frame]: x, y, floor height and
   end_position; scene_object = it; handler scene_anchor_update. */
void scene_anchor_init(void)
{
	const struct object_start_place *record = NULL;

	record = &scene_anchor_positions[current_object->sprite_frame];
	current_object->x_int = record->x;
	current_object->x_fraction = 0u;
	current_object->y_int = record->y;
	current_object->y_fraction = 0u;
	current_object->floor_z_int = record->floor_z;
	current_object->floor_z_fraction = 0u;
	current_object->scene_anchor.end_position = record->end_position;
	object_set_handler(current_object, FUNCTION_scene_anchor_update);
	game_set_scene_object(current_object);
}

/* Stage 0x10's scene anchor (scene_object), removed at end_position: every frame it sets its z so that
   at its x/y it sits at screen y 0xA0; the players caught in game mode 0x19 (state 0x30) ease their x
   and z toward it. */
void scene_anchor_update(void)
{
	uint32_t floor_z = 0, ignored = 0, point_x = 0, point_y = 0;

	if (current_object->scene_anchor.end_position <= game->scroll_position)
	{
		delete_current_object();
		return;
	}
	point_x = current_object->x;
	point_y = current_object->y;
	floor_z = current_object->floor_z;
	project_point(floor_z, &ignored, &point_x, &point_y);
	current_object->z_int = 0x70u + game->view_y - (point_y + game->view_y - current_object->floor_z_int) + 0x30u;
	current_object->z_fraction = 0u;
}

/* Sets up stage 0x10's railing spawner at height 0x520, last_spawn_position 0; handler
   railing_spawner_update. */
void railing_spawner_init(void)
{
	current_object->railing_spawner.last_spawn_position = 0u;
	current_object->z = 0x5200000;
	object_set_handler(current_object, FUNCTION_railing_spawner_update);
}

/* Stage 0x10's railing spawner, removed at scroll_position 0x5000: every 0x800 scroll units, with 0xA
   free objects, it lays 10 railing segments (multi-part railing_parts, handler railing_segment_start) at
   its x and z, 0xB8 apart in y, carrying on from where the last ten ended. The z of 0x528 each first
   gets is overwritten with the spawner's. */
void railing_spawner_update(void)
{
	uint32_t ignored = 0;
	struct object *object = NULL;
	uint16_t segments_left = 0;

	if (game->scroll_position >= 0x5000u)
	{
		delete_current_object();
		return;
	}
	if ((int16_t)(game->scroll_position - current_object->railing_spawner.last_spawn_position) < 0x800 || game->free_object_stack < 0xA)
		return;
	current_object->railing_spawner.last_spawn_position = game->scroll_position;
	game->railing_segments_left = 0xA;
	current_object->y_int += game->railing_segments_left * 0xB8u;
	game->railing_segment_y = current_object->y;
	do
	{
		allocate_object(&ignored, &object);
		object->sprite_flags = 0xD002u;
		object_set_part_list(object, railing_parts_data);
		object->flags = 0u;
		object->sprite_offset_x = 0;
		object->sprite_offset_y = 4;
		object_set_handler(object, FUNCTION_railing_segment_start);
		object->z = 0x5280000;
		game->railing_segment_y_int -= 0xB8u;
		object->x = current_object->x;
		object->y = game->railing_segment_y;
		object->z = current_object->z;
		segments_left = game->railing_segments_left;
		game->railing_segments_left = segments_left - 1u;
	} while ((int16_t)segments_left > 1);
}

/* Places a railing segment on screen (project_object) and hands it to railing_segment_draw from the next
   frame. */
void railing_segment_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	project_object(&ignored, &ignored_2);
	object_set_handler(current_object, FUNCTION_railing_segment_draw);
}

/* A railing segment: removed at scroll_position 0x6700 or once it has left the screen (margin 0x88);
   queued at screen_y + 0x40 while on screen. */
void railing_segment_draw(void)
{
	struct object *ignored_object = NULL;
	uint16_t margin = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, off_screen = 0;

	if (game->scroll_position >= 0x6700u)
	{
		delete_current_object();
		return;
	}
	margin = 0x88u;
	off_screen = check_left_screen_margin(margin);
	if (off_screen != 0u)
	{
		delete_current_object();
		return;
	}
	update_screen_position(&ignored, &ignored_2);
	if ((uint16_t)(current_object->screen_x + 0x88u) >= 0x1C8u)
		return;
	depth = (uint16_t)(current_object->screen_y + 0x40u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* A rope bridge plank (its parent the group leader), every 4th with two rope parts. It sags: z eases a
   quarter of the way a frame (in speed_x) to its floor plus bridge_0_sag/bridge_1_sag[plank_index] (in
   previous_floor_z). Once the leader passes it along direction, or rope_bridge_collapsing, it falls
   tumbling; past screen y 0x1C0 it frees its ropes and goes. */
void rope_bridge_plank_update(void)
{
	uint16_t child = 0;
	uint32_t at_last_step = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, plank_index = 0, ropes_left = 0, sag = 0, sag_table = 0;
	struct object *object = NULL, *object_2 = NULL;
	const struct rope_bridge_rope_offset *rope_offsets = NULL;

	switch (current_object->rope_bridge_plank.state)
	{
	case 0:
	case 3:
		project_object(&ignored, &ignored_2);
		current_object->child = OBJECT_NONE;
		if ((current_object->rope_bridge_plank.plank_index & 3u) == 0u && game->free_object_stack_2[0] >= 2)
		{
			ropes_left = 2u;
			object = current_object;
			rope_offsets = rope_bridge_rope_offsets_data;
			if (current_object->kind == 0x30u)
				rope_offsets = wide_rope_bridge_rope_offsets_data;
			do
			{
				allocate_object_2(&ignored, &ignored_3, &object_2);
				object_2->sprite_flags = 0x1004u;
				object_2->sprite_palette = 0x8290u;
				object_2->sprite_frame = 0x9D18u;
				object_2->projected_x = rope_offsets->dx;
				object_2->projected_y_fraction = rope_offsets->dy;
				object_set_child(object, object_2);
				object_set_parent(object_2, object);
				object = object_2;
				rope_offsets++;
				ropes_left--;
			} while (ropes_left != 0u);
		}
		current_object->rope_bridge_plank.state++;
	case 1:
		current_object->previous_floor_z = current_object->floor_z;
		plank_index = current_object->rope_bridge_plank.plank_index;
		sag_table = bridge_0_sag_ADDRESS;
		if (current_object->rope_bridge_plank.bridge != 0u)
			sag_table = bridge_1_sag_ADDRESS;
		sag = mem_read16(sag_table + plank_index * 2u);
		if ((sag & ~0xFFu) == 0u)
			sag = 0u;
		current_object->previous_floor_z += sag << 8;
		current_object->speed_x += (int32_t)((uint32_t)current_object->previous_floor_z - current_object->speed_x) >> 2;
		current_object->z_int = current_object->speed_x_int;
		update_screen_position(&ignored, &ignored_2);
		if (game->rope_bridge_collapsing != 0u)
		{
			rope_bridge_plank_start_falling();
			return;
		}
		current_player = object_as_player(current_object);
		current_player = object_as_player(object_parent(current_object));
		switch (current_object->direction)
		{
		case 0:
		case 4:
			if (current_object->y_int <= player_as_object(current_player)->y_int)
			{
				rope_bridge_plank_start_falling();
				return;
			}
			rope_bridge_plank_check_rider_and_draw();
			return;
		case 1:
			if (player_as_object(current_player)->y_int <= current_object->y_int)
			{
				rope_bridge_plank_start_falling();
				return;
			}
			rope_bridge_plank_check_rider_and_draw();
			return;
		case 2:
			if (current_object->x_int <= player_as_object(current_player)->x_int)
			{
				rope_bridge_plank_start_falling();
				return;
			}
			rope_bridge_plank_check_rider_and_draw();
			return;
		case 3:
			if (player_as_object(current_player)->x_int <= current_object->x_int)
			{
				rope_bridge_plank_start_falling();
				return;
			}
			rope_bridge_plank_check_rider_and_draw();
			return;
		}
		break;
	case 2:
		current_object->speed_z += 0x6000u;
		current_object->z += current_object->speed_z;
		if (current_object->animation_timer >= 0)
		{
			if ((current_object->sprite_flags & ~0xFFFu) != 0xD000u)
			{
				animate(&ignored_2, &ignored_5, &at_last_step);
				if ((int8_t)at_last_step < 0)
					current_object->animation_timer = -1;
			}
			else if ((int32_t)program_halves32(&current_object->part_list) >= 0x205000)
			{
				animate_all_parts(&at_last_step, &ignored_4);
				if ((int8_t)at_last_step < 0)
					current_object->animation_timer = -1;
			}
		}
		update_screen_position(&ignored, &ignored_2);
		if (current_object->screen_y <= 0x1C0)
		{
			draw_rope_bridge_ropes();
			queue_sprite_at_floor();
			return;
		}
		if ((int16_t)current_object->child >= 0)
		{
			child = current_object->child;
			free_object_2(child);
			current_object = object_child(current_object);
			child = current_object->child;
			free_object_2(child);
		}
		delete_current_object();
		return;
	}
}

/* Starts a plank's fall: the next state, the tumbling animation from its start (2 frames a step),
   speed_z 0; the bridge's last plank clears its plank count (bridge_0_plank_count or
   bridge_1_plank_count: no more sag); sound 0x28 when on screen; then
   rope_bridge_plank_check_rider_and_draw. */
void rope_bridge_plank_start_falling(void)
{
	uint8_t sound_id = 0;
	uint16_t last_plank = 0;
	uint32_t ignored = 0, ignored_2 = 0, plank_count_address = 0;

	current_object->rope_bridge_plank.state++;
	last_plank = game->bridge_0_last_plank;
	plank_count_address = bridge_0_plank_count_ADDRESS;
	if (current_object->rope_bridge_plank.bridge != 0u)
	{
		last_plank = game->bridge_1_last_plank;
		plank_count_address = bridge_1_plank_count_ADDRESS;
	}
	if (last_plank == link_of_object(current_object))
		mem_write16(plank_count_address, 0u);
	current_object->speed_z = 0;
	current_object->animation_speed = 2u;
	current_object->animation_timer = 0;
	current_object->animation_frame = 0u;
	if ((uint16_t)current_object->screen_x >= 0x200u)
	{
		rope_bridge_plank_check_rider_and_draw();
		return;
	}
	sound_id = 0x28u;
	play_sound(sound_id, &ignored, &ignored_2);
	rope_bridge_plank_check_rider_and_draw();
}

/* Draws a plank on screen: platform list, its ropes, and queued at its floor's screen y + depth_offset
   (kept in draw_depth). A plank whose takes_slot is negative (none of stage 0x10's) first watches for a
   kind 0xF rider: the half it stands on marks the plank's group_slots byte, and a marked plank becomes
   record 0's normal plank on that half. */
void rope_bridge_plank_check_rider_and_draw(void)
{
	uint8_t slot_mark = 0;
	uint32_t ignored = 0, ignored_2 = 0, odd_plank_animation = 0, slot_address = 0, sprite_depth = 0;
	const struct hitbox_size_pair *hitbox_record = NULL;
	struct object *object = NULL, *object_3 = NULL, *ignored_object = NULL;

	if (current_object->rope_bridge_plank.takes_slot >= 0)
	{
		if ((uint16_t)(current_object->screen_x + 0x50u) >= 0x1B0u)
			return;
		add_to_platform_list();
		draw_rope_bridge_ropes();
		sprite_depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->rope_bridge_plank.depth_offset);
		current_object->draw_depth = sprite_depth;
		queue_sprite_at_depth(&ignored_object, &sprite_depth);
		return;
	}
	if ((current_object->flags & 8u) != 0u)
	{
		object_3 = object_platform(current_object);
		if (object_3->kind == 0xFu)
		{
			switch (current_object->direction)
			{
			case 0:
			case 1:
			case 4:
				slot_mark = 0xFFu;
				if ((int16_t)((current_object->hitbox_size_x >> 1) + current_object->x_int) <= object_3->x_int)
					slot_mark = 0x80u;
				break;
			case 2:
			case 3:
				slot_mark = 0xFFu;
				if ((int16_t)((current_object->hitbox_size_y >> 1) + current_object->y_int) <= object_3->y_int)
					slot_mark = 0x80u;
				break;
			}
			RAM8(group_slots_ADDRESS + current_object->rope_bridge_plank.group_slot) = slot_mark;
		}
	}
	slot_address = group_slots_ADDRESS + current_object->rope_bridge_plank.group_slot;
	if ((int8_t)mem_read8(slot_address) >= 0)
	{
		if ((uint16_t)(current_object->screen_x + 0x50u) >= 0x1B0u)
			return;
		add_to_platform_list();
		draw_rope_bridge_ropes();
		sprite_depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->rope_bridge_plank.depth_offset);
		current_object->draw_depth = sprite_depth;
		queue_sprite_at_depth(&ignored_object, &sprite_depth);
		return;
	}
	switch (current_object->direction)
	{
	case 0:
	case 1:
	case 4:
		current_object->x_int += current_object->hitbox_size_x >> 1;
		current_object->floor_block += 0x16u;
		if (mem_read8(slot_address) != 0xFFu)
		{
			current_object->rope_bridge_plank.depth_offset = (uint32_t)current_object->rope_bridge_plank.depth_offset << 1;
			current_object->floor_block += 0x16u;
		}
		break;
	case 2:
	case 3:
		current_object->floor_block += 0x16u;
		if (mem_read8(slot_address) == 0xFFu)
		{
			current_object->y_int += current_object->hitbox_size_y >> 1;
			current_object->floor_block += 0x16u;
			current_object->rope_bridge_plank.depth_offset -= 0x28u;
		}
		break;
	}
	current_object->sprite_flags = stage_object_records_2;
	current_object->sprite_frame = rope_plank_frame;
	current_object->sprite_palette = rope_plank_palette;
	current_object->animation = rope_plank_animation;
	odd_plank_animation = rope_plank_animation_2;
	hitbox_record = rope_plank_hitbox_size_data;
	if ((current_object->rope_bridge_plank.plank_index & 1u) != 0u)
		current_object->animation = odd_plank_animation;
	current_object->hitbox_size_x = hitbox_record->size_x;
	current_object->hitbox_size_y = hitbox_record->size_y;
	current_object->rope_bridge_plank.takes_slot = 1;
	if ((int16_t)current_object->child >= 0)
	{
		object = object_child(current_object);
		object->projected_x = rope_bridge_rope_offsets;
		object->projected_y_fraction = rope_bridge_rope_1_dy;
		object = object_child(object);
		object->projected_x = rope_bridge_rope_2_dx;
		object->projected_y_fraction = rope_bridge_rope_2_dy;
	}
	project_object(&ignored, &ignored_2);
	if ((uint16_t)(current_object->screen_x + 0x50u) >= 0x1B0u)
		return;
	add_to_platform_list();
	draw_rope_bridge_ropes();
	sprite_depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->rope_bridge_plank.depth_offset);
	current_object->draw_depth = sprite_depth;
	queue_sprite_at_depth(&ignored_object, &sprite_depth);
}

/* Draws a plank's two rope parts, if it has them, at its screen position plus their offsets (kept in
   projected_x and projected_y_fraction), slack (sprite 0x9D20) while it falls; on a plank that takes a
   group slot, the slot's mark hides one: 0xFF the first rope, 0x80 the second. */
void draw_rope_bridge_ropes(void)
{
	uint32_t ignored = 0, ropes_left = 0, slot_address = 0;

	if ((int16_t)current_object->child < 0)
		return;
	ropes_left = 2u;
	do
	{
		current_object = object_child(current_object);
		if ((uint8_t)object_cursor->draw_rope_bridge_ropes.takes_slot == 0u)
		{
			if (object_cursor->draw_rope_bridge_ropes.state == 2u)
				current_object->sprite_frame = 0x9D20u;
			current_object->screen_x = object_cursor->screen_x + current_object->projected_x;
			current_object->screen_y = object_cursor->screen_y + current_object->projected_y_fraction;
			queue_sprite(ignored);
		}
		else
		{
			slot_address = group_slots_ADDRESS + object_cursor->draw_rope_bridge_ropes.group_slot;
			if ((uint16_t)ropes_left == 1u)
			{
				if (mem_read8(slot_address) != 0x80u)
				{
					if (object_cursor->draw_rope_bridge_ropes.state == 2u)
						current_object->sprite_frame = 0x9D20u;
					current_object->screen_x = object_cursor->screen_x + current_object->projected_x;
					current_object->screen_y = object_cursor->screen_y + current_object->projected_y_fraction;
					queue_sprite(ignored);
				}
			}
			else if (mem_read8(slot_address) != 0xFFu)
			{
				if (object_cursor->draw_rope_bridge_ropes.state == 2u)
					current_object->sprite_frame = 0x9D20u;
				current_object->screen_x = object_cursor->screen_x + current_object->projected_x;
				current_object->screen_y = object_cursor->screen_y + current_object->projected_y_fraction;
				queue_sprite(ignored);
			}
		}
		ropes_left--;
	} while (ropes_left != 0u);
	current_object = object_cursor;
}

/* Game mode 0x19's stage frame: while rope_bridge_collapsing is set the scroll runs at speed 0x1E
   (scroll_mode_low 0); before, from scroll_position 0xDA0 the scroll stops and, with a player in play,
   scene_timer counts to 0x78 and sets rope_bridge_collapsing. Then the stage frame; from scroll_position
   0x1A00 game_mode 3 at scroll speed 5. */
void event_19_check_rope_bridge(uint32_t position, uint32_t in_play_count, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (game->rope_bridge_collapsing != 0u)
	{
		game->scroll_mode_low = 0u;
		game->scroll_speed_low = 0x1E;
	}
	else if (game->scroll_position >= 0xDA0u)
	{
		if (game->no_player_in_play == 0u)
		{
			game->scene_timer++;
			if (game->scene_timer >= 0x78)
				game->rope_bridge_collapsing = 0xFFu;
		}
		game->scroll_mode_low = 1u;
	}
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &in_play_count, p_speed_value, &ignored, &made_count, &made_cycle, &ignored_2, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored_3, &position, &in_play_count, p_speed_value, &ignored, p_count, p_cycle, &ignored_2, &object);
	find_nearby_floor_blocks(&ignored_3, &in_play_count, p_speed_value, &ignored, p_count, &ignored_2, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_objects_by_type(&ignored_object, &position, &in_play_count, p_speed_value, &ignored, p_count, &object);
	spawn_ring_rows(&ignored_3, &position, &ignored_4, &object);
	spawn_walls(&ignored_3, &position, &ignored, p_count, p_cycle, &object);
	spawn_object_groups_2(&ignored_3, p_count, &object);
	spawn_object_groups(&ignored_3, &position, &ignored_4, p_count, &object);
	spawn_objects_by_handler(&ignored_3, &ignored_2, &object);
	check_zones((uint16_t)ignored_3);
	check_hits(&ignored_3, &position, &ignored_4, p_speed_value, &ignored, p_count, &ignored_5);
	check_walls((uint16_t)ignored_3);
	check_platforms(&ignored_3, &ignored_6, &ignored_4, p_speed_value, &ignored, p_count, p_cycle, p_list_cursor, &ignored_5);
	if (game->scroll_position >= 0x1A00u)
	{
		game->game_mode = 3u;
		game->scroll_speed_low = 5;
	}
}

/* The stage frame of game modes 0x12 and 0x13: next_stage_slot_request 0 and update_player_summary; with
   no player left (player_status all 0) game_mode 7 runs at once, game_mode saved; with
   event_12_fast_scroll set scroll mode 7 becomes mode 0 at speed 0x20; then the scroll, tiles, floors,
   spawners and contacts. */
void event_12_stage_frame(uint16_t pressed, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor)
{
	struct object *ignored_object = NULL;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	game->next_stage_slot_request = 0u;
	update_player_summary(&in_play_count, p_count, p_list_cursor, &object);
	if ((game->player_status[0] | game->player_2_status | game->player_3_status | game->player_status_spare) == 0u)
	{
		game->saved_game_mode = game->game_mode;
		game->game_mode = 7u;
		game->game_mode_timer = 0;
		run_game_mode(pressed, position, in_play_count, next_scroll_position, object, p_speed_value, p_count, p_cycle, p_list_cursor);
		return;
	}
	if (game->scroll_mode == 7u && game->event_12_fast_scroll != 0u)
	{
		game->scroll_mode = 0u;
		game->scroll_speed = 0x20u;
	}
	{
		struct object unwritten;
		struct object *made_count = &unwritten;
		struct object *made_cycle = &unwritten;
		update_scroll(&position, &in_play_count, p_speed_value, &ignored, &made_count, &made_cycle, &ignored_2, &object, &r14);
		if (made_count != &unwritten)
			*p_count = address_of(made_count);
		if (made_cycle != &unwritten)
			*p_cycle = address_of(made_cycle);
	}
	update_stage_tile_layers(&ignored_3, &position, &in_play_count, p_speed_value, &ignored, p_count, p_cycle, &ignored_2, &object);
	find_nearby_floor_blocks(&ignored_3, &in_play_count, p_speed_value, &ignored, p_count, &ignored_2, &object);
	*p_speed_value = update_restart_point(*p_speed_value);
	spawn_objects_by_type(&ignored_object, &position, &in_play_count, p_speed_value, &ignored, p_count, &object);
	spawn_ring_rows(&ignored_3, &position, &ignored_4, &object);
	spawn_walls(&ignored_3, &position, &ignored, p_count, p_cycle, &object);
	spawn_object_groups_2(&ignored_3, p_count, &object);
	spawn_object_groups(&ignored_3, &position, &ignored_4, p_count, &object);
	spawn_objects_by_handler(&ignored_3, &ignored_2, &object);
	check_zones((uint16_t)ignored_3);
	check_hits(&ignored_3, &position, &ignored_4, p_speed_value, &ignored, p_count, &ignored_5);
	check_walls((uint16_t)ignored_3);
	check_platforms(&ignored_3, &ignored_6, &ignored_4, p_speed_value, &ignored, p_count, p_cycle, p_list_cursor, &ignored_5);
}
