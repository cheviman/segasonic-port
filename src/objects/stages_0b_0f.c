/**
 *    Name:        objects/stages_0b_0f.c
 *    Description: the objects of stages B to F: the chasers (the brick wall that bursts, the biting head, the fire front) and the flames that spread ahead of it, the spike gate, the falling grates, the rising saws and the steps they cut, the puffs, the checkered pad, the static triangle, the railing
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the white puff's palette (0x90A0, overwritten at once by 0x2000) and white_puff_animate as its
   handler. */
void white_puff_init(void)
{
	current_object->sprite_palette = 0x90A0u;
	current_object->sprite_palette = 0x2000u;
	object_set_handler(current_object, FUNCTION_white_puff_animate);
}

/* Animates the white puff: the ten white_puff_frames, four frames each, holding the last one 0x5A frames
   before starting over; placed from its projected position, deleted far off screen. */
void white_puff_animate(void)
{
	uint32_t deleted = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t wrapped_frame_index = 0;
	uint16_t frame_timer = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint16_t)deleted != 0u)
		return;
	frame_timer = current_object->white_puff.frame_timer;
	current_object->white_puff.frame_timer = frame_timer - 1u;
	if (frame_timer == 0u)
	{
		current_object->sprite_frame = white_puff_frames[current_object->white_puff.frame_index];
		current_object->white_puff.frame_timer = 3u;
		current_object->white_puff.frame_index++;
		wrapped_frame_index = current_object->white_puff.frame_index % 0xAu;
		current_object->white_puff.frame_index = wrapped_frame_index;
		if (wrapped_frame_index == 0u)
			current_object->white_puff.frame_timer = 0x5Au;
	}
	queue_sprite(0u);
}

/* Sets the checkered pad's palette (0x9040) and checker_pad_animate as its handler. */
void checker_pad_init(void)
{
	current_object->sprite_palette = 0x9040u;
	object_set_handler(current_object, FUNCTION_checker_pad_animate);
}

/* Animates the checkered pad: the five checker_pad_frames in turn, nine frames each, at its projected
   position; deleted far off screen. */
void checker_pad_animate(void)
{
	uint32_t deleted = 0, ignored = 0, ignored_3 = 0;
	uint16_t frame_timer = 0;

	update_screen_position_no_offset();
	delete_if_off_screen(&deleted, &ignored, &ignored_3);
	if ((uint8_t)deleted != 0u)
		return;
	frame_timer = current_object->checker_pad.frame_timer;
	current_object->checker_pad.frame_timer = frame_timer - 1u;
	if (frame_timer == 0u)
	{
		current_object->sprite_frame = checker_pad_frames[current_object->checker_pad.frame_index_word];
		current_object->checker_pad.frame_timer = 8u;
		current_object->checker_pad.frame_index++;
		if (current_object->checker_pad.frame_index > 4)
			current_object->checker_pad.frame_index = 0;
	}
	queue_sprite(0u);
}

/* Sets the static triangle's palette (0x9050) and handler (static_triangle_animate), and its child's
   frame 0x7828 and palette 0x9060. */
void static_triangle_init(void)
{
	current_object->sprite_palette = 0x9050u;
	object_set_handler(current_object, FUNCTION_static_triangle_animate);
	current_object = object_child(current_object);
	current_object->sprite_frame = 0x7828u;
	current_object->sprite_palette = 0x9060u;
}

/* Animates the static triangle: static_triangle_frames in turn, three frames each; its child is drawn
   every other frame (its direction field counts them) 0x68 to the right. Deleted far off screen. */
void static_triangle_animate(void)
{
	uint16_t offset_x = 0, offset_y = 0;
	uint32_t deleted = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t frame_timer = 0, direction = 0;

	update_screen_position_no_offset();
	delete_if_off_screen(&deleted, &ignored, &ignored_3);
	if ((uint8_t)deleted != 0u)
		return;
	frame_timer = current_object->static_triangle.frame_timer;
	current_object->static_triangle.frame_timer = frame_timer - 1u;
	if (frame_timer == 0u)
	{
		current_object->sprite_frame = static_triangle_frames[(uint8_t)current_object->static_triangle.frame_index];
		current_object->static_triangle.frame_timer = 2u;
		current_object->static_triangle.frame_index++;
		if (current_object->static_triangle.frame_index > 2)
		{
			current_object->static_triangle.frame_index = 0;
			current_object->static_triangle.frame_index_high = 0u;
		}
	}
	queue_sprite(0u);
	current_object = object_child(current_object);
	direction = current_object->direction;
	current_object->direction = direction - 1u;
	if (direction == 0u)
	{
		current_object->direction = 1u;
		offset_x = 0x68u;
		offset_y = 0u;
		place_sprite_near_cursor(offset_x, offset_y);
		queue_sprite(ignored_4);
	}
}

/* Sets up the railing (frame 0x7838): a solid box (kind 0xC) 0xF x 0x57, 0x100 high, and a second
   invisible box 0x56 x 0x11 at the same place, linked as its child (railing_side_update). */
void railing_init(void)
{
	uint32_t block = 0, ignored = 0;
	struct object *object = NULL;

	current_object->sprite_frame = 0x7838u;
	current_object->sprite_palette = 0x9080u;
	current_object->flags |= 2u;
	current_object->hitbox_size_x = 0xFu;
	current_object->hitbox_size_y = 0x57u;
	current_object->hitbox_offset_x = 3;
	current_object->hitbox_offset_y = -0x67;
	current_object->hitbox_height = 0x100u;
	current_object->kind = 0xCu;
	object_set_handler(current_object, FUNCTION_railing_draw);
	game->spawn_count = 1u;
	spawn_objects(FUNCTION_SPAWNED_BY_railing_init, &ignored, &object, &block);
	object_set_child(object_cursor, object);
	copy_position_to(object);
	object->flags |= 2u;
	object->hitbox_size_x = 0x56u;
	object->hitbox_size_y = 0x11u;
	object->hitbox_offset_x = 0x12;
	object->hitbox_offset_y = -0x11;
	object->hitbox_height = 0x100u;
	object->kind = 0xCu;
	object_set_handler(object, FUNCTION_railing_side_update);
}

/* The railing's handler: placed from its projected position (unproject_object) and, unless deleted far
   off screen with its second box, drawn and put in the touchable list. */
void railing_draw(void)
{
	uint32_t deleted = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted == 0u)
	{
		queue_sprite(0u);
		add_to_touchable_list(deleted);
		return;
	}
}

/* The railing's second box: placed from its projected position and put in the touchable list each frame;
   it is deleted with the railing, its parent. */
void railing_side_update(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	add_to_touchable_list(ignored);
}

/* Sets up the spike gate: this object is the left pillar (frame 0xA200, a solid box 0x2D x 0x21, kind
   0xC), plus a right pillar at projected +0x94, +0x4A (0xA208) and the beam at +0x1A, +0x14: three
   sections and a shadow (0xA788 at scale 0x180), a 0x2D x 0xDA box 0x28 high, kind 0xC, starting in
   spike_gate_beam_wait. */
void spike_gate_init(void)
{
	uint32_t block = 0, free_count = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL;

	current_object->sprite_frame = 0xA200u;
	current_object->sprite_palette = 0x91F0u;
	current_object->flags |= 2u;
	current_object->hitbox_size_x = 0x2Du;
	current_object->hitbox_size_y = 0x21u;
	current_object->hitbox_offset_x = -0xE;
	current_object->hitbox_offset_y = -0x1A;
	current_object->hitbox_height = 0x100u;
	current_object->kind = 0xCu;
	object_set_handler(current_object, FUNCTION_spike_gate_pillar_update);
	game->spawn_count = 1u;
	{
		uint32_t result_object = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_spike_gate_init, &ignored, &ignored_2, &free_count, &result_object, &block);
		object = pointer_if_any(result_object);
	}
	copy_position_to(object);
	object->projected_x += 0x94u;
	object->projected_y_int += 0x4Au;
	object->sprite_frame = 0xA208u;
	object->sprite_palette = 0x91F0u;
	object->flags |= 2u;
	object->hitbox_size_x = 0x2Cu;
	object->hitbox_size_y = 0x29u;
	object->hitbox_offset_x = -9;
	object->hitbox_offset_y = -0x20;
	object->hitbox_height = 0x100u;
	object->kind = 0xCu;
	object->spawn_arg_2 = object_cursor->spawn_arg_2;
	object_set_handler(object, FUNCTION_spike_gate_pillar_update);
	game->spawn_count = 4u;
	{
		uint32_t result_object_2 = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_spike_gate_init_2, &ignored, &ignored_2, &free_count, &result_object_2, &block);
		object = pointer_if_any(result_object_2);
	}
	copy_position_to(object);
	object->direction = 0x300u;
	object->projected_x += 0x1Au;
	object->projected_y_int += 0x14u;
	object->sprite_frame = 0xA1E8u;
	object->sprite_palette = 0x91E0u;
	object->flags |= 2u;
	object->hitbox_size_x = 0x2Du;
	object->hitbox_size_y = 0xDAu;
	object->hitbox_offset_x = 3;
	object->hitbox_offset_y = -0x38;
	object->hitbox_height = 0x28u;
	object->kind = 0xCu;
	object->spawn_arg_2 = object_cursor->spawn_arg_2;
	object_set_handler(object, FUNCTION_spike_gate_beam_wait);
	object = object_child(object);
	object->sprite_frame = 0xA1F0u;
	object->sprite_palette = 0x91E0u;
	object = object_child(object);
	object->sprite_frame = 0xA1F8u;
	object->sprite_palette = 0x91E0u;
	object = object_child(object);
	object->sprite_scale = 0x180u;
	object->sprite_frame = 0xA788u;
	object->sprite_palette = 0x87A0u;
}

/* A spike gate pillar: when the biting head comes within 0x20 in x or scroll_position passes
   spawn_arg_2, it breaks into five pieces of debris (spawn_debris, from 0x90, 0x40 back in projected x
   and y) and is deleted with its children; else drawn (depth screen_y - 8) and touchable. */
void spike_gate_pillar_update(void)
{
	struct object *ignored_object = NULL;
	uint16_t count = 0;
	uint32_t cursor = 0, depth = 0, head_distance_x = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &cursor);
	r14 = LINKED(WORK_RAM, game->biting_head);
	distance_xy_to_object(pointer_if_any(r14), &head_distance_x, &ignored_4);
	if ((int32_t)head_distance_x <= 0x20 || (int16_t)current_object->spawn_arg_2 < (int16_t)game->scroll_position)
	{
		count = 5u;
		current_object->projected_x -= 0x90u;
		current_object->projected_y_int -= 0x40u;
		r14 = address_of(spawn_debris(head_distance_x, count, cursor, pointer_if_any(r14)));
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		return;
	}
	depth = (uint16_t)(current_object->screen_y - 8u);
	queue_sprite_at_depth(&ignored_object, &depth);
	add_to_touchable_list(ignored);
}

/* The beam rises 3 a frame; more than 0x20 above its floor it becomes kind 0x24 (hurts), and past 0x50
   it holds there (spike_gate_beam_hold). */
void spike_gate_beam_rise(void)
{
	uint16_t height_above_floor = 0;

	current_object->z_int -= 3u;
	height_above_floor = (uint16_t)(current_object->floor_z_int - current_object->z_int);
	if ((int16_t)height_above_floor > 0x20)
		current_object->kind = 0x24u;
	if ((int16_t)height_above_floor <= 0x50)
	{
		spike_gate_beam_update();
		return;
	}
	current_object->spike_gate_beam.pause_timer = 8u;
	object_set_handler(current_object, FUNCTION_spike_gate_beam_hold);
	spike_gate_beam_hold();
}

/* Keeps the beam at the top until pause_timer runs out (8 frames from spike_gate_beam_rise), then
   spike_gate_beam_drop. */
void spike_gate_beam_hold(void)
{
	uint16_t pause_timer = 0;

	pause_timer = current_object->spike_gate_beam.pause_timer;
	current_object->spike_gate_beam.pause_timer = pause_timer - 1u;
	if (pause_timer != 0u)
	{
		spike_gate_beam_update();
		return;
	}
	object_set_handler(current_object, FUNCTION_spike_gate_beam_drop);
	spike_gate_beam_drop();
}

/* The spike gate's beam drops: gravity plus 0x2000 a frame (fall_to_floor). Each landing makes it kind
   0xC (solid) and lifts it 6 (a bounce); the third leaves it 3 above its floor, plays sound 7 and waits
   0xA frames there (spike_gate_beam_wait). */
void spike_gate_beam_drop(void)
{
	uint8_t sound_id = 0;
	uint32_t height = 0, ignored = 0, ignored_2 = 0;

	current_object->speed_z += 0x2000u;
	fall_to_floor(&height, &ignored, &ignored_2);
	if ((int32_t)height < 1)
	{
		current_object->kind = 0xCu;
		current_object->z_int -= 6u;
		current_object->spike_gate_beam.bounce_count++;
		if (current_object->spike_gate_beam.bounce_count <= 2)
		{
			spike_gate_beam_update();
			return;
		}
		current_object->spike_gate_beam.bounce_count = 0;
		current_object->z_int += 3u;
		current_object->spike_gate_beam.pause_timer = 0xAu;
		sound_id = 7u;
		play_sound(sound_id, &ignored, &ignored_2);
		object_set_handler(current_object, FUNCTION_spike_gate_beam_wait);
		spike_gate_beam_wait();
		return;
	}
	spike_gate_beam_update();
}

/* Keeps the beam on the ground until pause_timer runs out (0xA frames after a drop), then
   spike_gate_beam_rise; spike_gate_init starts it here. */
void spike_gate_beam_wait(void)
{
	uint16_t pause_timer = 0;

	pause_timer = current_object->spike_gate_beam.pause_timer;
	current_object->spike_gate_beam.pause_timer = pause_timer - 1u;
	if (pause_timer != 0u)
	{
		spike_gate_beam_update();
		return;
	}
	object_set_handler(current_object, FUNCTION_spike_gate_beam_rise);
	spike_gate_beam_update();
}

/* Moves the beam (move_object_projected) and breaks it up as the pillars break; else draws its three
   sections at screen offsets (0, 0), (0x30, 0x19) and (0x60, 0x2D), at depths from its height above the
   floor (cursor_floor_screen_y), and its shadow on the floor, and puts it in the touchable list. */
void spike_gate_beam_update(void)
{
	struct object *ignored_object = NULL;
	uint8_t bucket = 0;
	uint16_t count = 0, offset_x = 0, offset_y = 0;
	uint32_t cursor = 0, depth = 0, head_distance_x = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	move_object_projected(&ignored, &ignored_2, &ignored_3, &cursor);
	r14 = LINKED(WORK_RAM, game->biting_head);
	distance_xy_to_object(pointer_if_any(r14), &head_distance_x, &depth);
	if ((int32_t)head_distance_x <= 0x20 || (int16_t)current_object->spawn_arg_2 < (int16_t)game->scroll_position)
	{
		count = 5u;
		current_object->projected_x -= 0x90u;
		current_object->projected_y_int -= 0x40u;
		r14 = address_of(spawn_debris(head_distance_x, count, cursor, pointer_if_any(r14)));
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		return;
	}
	depth = cursor_floor_screen_y(depth);
	depth = (uint16_t)(depth - 0x10u);
	queue_sprite_at_depth(&ignored_object, &depth);
	add_to_touchable_list(ignored);
	current_object = object_child(current_object);
	offset_x = 0x30u;
	offset_y = 0x19u;
	place_sprite_near_cursor(offset_x, offset_y);
	depth = cursor_floor_screen_y(depth);
	depth = (uint16_t)(depth - 0x14u);
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_child(current_object);
	offset_x = 0x60u;
	offset_y = 0x2Du;
	place_sprite_near_cursor(offset_x, offset_y);
	depth = cursor_floor_screen_y(depth);
	depth = (uint16_t)(depth - 0x10u);
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_child(current_object);
	bucket = place_sprite_at_cursor_floor();
	current_object->screen_x += 0x30u;
	current_object->screen_y += 0x48u;
	queue_sprite_in_bucket(bucket);
}

/* Starts a flame of the spreading fire on its floor: flame_animation, palette 0x10C0, projected; then
   spreading_flame_burn. fire_front_init starts four, and each fireball a flame throws becomes one. */
void spreading_flame_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	current_object->sprite_flags = 0x1044u;
	current_object->sprite_palette = 0x10C0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	object_set_animation(current_object, flame_animation_data);
	current_object->animation_frame = 0u;
	current_object->animation_speed = 2u;
	current_object->animation_timer = 0;
	object_set_handler(current_object, FUNCTION_spreading_flame_burn);
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	current_object->z = current_object->floor_z;
	project_object(&ignored, &ignored_2);
}

/* A flame of the spreading fire. Once chaser_object is level with it in y, it throws a fireball
   (start_fireball_flipped) max(random 0-0x3F, its gap to the chaser) on in -y, 0x40 more in stage 0xC at
   chaser_speed over 8, landing as a new flame (spreading_flame_start); then, or with no chaser, it burns
   until off screen. */
void spreading_flame_burn(void)
{
	uint16_t chaser_gap = 0;
	uint32_t random_value = 0, depth = 0, free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, off_screen = 0;
	struct object *object = NULL, *fireball = NULL, *ignored_object = NULL;

	if (game->chaser_object == 0u)
		current_object->flags |= 0x400u;
	if ((current_object->flags & 0x400u) != 0u)
	{
		off_screen = is_off_screen();
		if (off_screen == 0u)
		{
			update_screen_position(&ignored, &ignored_2);
			animate(&ignored_2, &ignored_3, &ignored_4);
			depth = (uint16_t)(current_object->screen_y + 0x30u);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		delete_current_object();
		return;
	}
	if ((current_object->flags & 0x400u) == 0u)
	{
		object = game_chaser_object();
		if (current_object->y_int < object->y_int)
		{
			update_screen_position(&ignored, &ignored_2);
			animate(&ignored_2, &ignored_3, &ignored_4);
			depth = (uint16_t)(current_object->screen_y + 0x30u);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		chaser_gap = (uint16_t)(current_object->y_int - object->y_int);
		if (game->stage == 0xCu && game->chaser_speed > 8)
			chaser_gap += 0x40u;
		game->flame_chaser_gap = chaser_gap;
		allocate_object(&free_count, &fireball);
		if (free_count == 0u)
		{
			update_screen_position(&ignored, &ignored_2);
			animate(&ignored_2, &ignored_3, &ignored_4);
			depth = (uint16_t)(current_object->screen_y + 0x30u);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		current_object = fireball;
		current_object->x = object_cursor->x;
		current_object->y = object_cursor->y;
		current_object->init_fireball_flight.target_x = current_object->x_int;
		current_object->init_fireball_flight.target_y = current_object->y_int;
		next_random(&random_value, &ignored_5, &ignored_6);
		random_value = random_value & 0x3Fu;
		if ((int16_t)random_value < game->flame_chaser_gap)
			random_value = (uint16_t)game->flame_chaser_gap;
		current_object->init_fireball_flight.target_y -= random_value;
		current_object->z = object_cursor->z;
		current_object->init_fireball_flight.state = 0u;
		object_set_next_handler(current_object, FUNCTION_spreading_flame_start);
		start_fireball_flipped();
		current_object = object_cursor;
		current_object->flags |= 0x400u;
	}
	update_screen_position(&ignored, &ignored_2);
	animate(&ignored_2, &ignored_3, &ignored_4);
	depth = (uint16_t)(current_object->screen_y + 0x30u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Sets up the brick wall: frame 0x7D90, palette 0x10D0, standing at z 0x1D8 (its floor_z too),
   projected; brick_wall_wait runs it. */
void brick_wall_init(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	current_object->sprite_flags = 0x1002u;
	current_object->sprite_frame = 0x7D90u;
	current_object->sprite_palette = 0x10D0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 8;
	current_object->flags = 0u;
	current_object->floor_z = 0x1D80000;
	current_object->z = current_object->floor_z;
	object_set_handler(current_object, FUNCTION_brick_wall_wait);
	project_object(&ignored, &ignored_2);
}

/* Draws the brick wall until chaser_stopped is set, then bursts it: brick_wall_bricks bricks from
   brick_wall_brick_records (screen offsets, speeds, animations) fly off as rock_debris_fly,
   brick_wall_dust dust puffs start from brick_wall_dust_records (brick_dust_animate), and the wall is
   deleted. */
void brick_wall_wait(void)
{
	uint16_t screen_x = 0;
	uint32_t depth = 0, free_count = 0, ignored = 0, ignored_2 = 0, pieces_left = 0;
	const struct brick_dust_puff *dust_record = NULL;
	const struct brick_look *brick_animation = NULL;
	const struct brick_wall_brick *piece_record = NULL;
	struct object *object = NULL, *ignored_object = NULL;

	if (game->chaser_stopped == 0u)
	{
		update_screen_position(&ignored, &ignored_2);
		depth = (uint16_t)(current_object->screen_y - 0x10u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	screen_x = (uint16_t)current_object->screen_x;
	r14 = (uint16_t)current_object->screen_y;
	pieces_left = brick_wall_bricks;
	piece_record = brick_wall_brick_records_data;
	do
	{
		allocate_object(&free_count, &object);
		if (free_count == 0u)
		{
			delete_current_object();
			return;
		}
		object->sprite_flags = piece_record->sprite_flags;
		object->screen_x = screen_x;
		object->screen_x += piece_record->offset_x;
		object->screen_y = r14;
		object->screen_y += piece_record->offset_y;
		object->speed_x_fraction = piece_record->speed_x;
		object->speed_y_fraction = piece_record->speed_y;
		brick_animation = record_at(brick_animations_data, piece_record->look);
		object->sprite_palette = brick_animation->palette;
		object->animation = address_of(brick_animation) + 2u;
		object->projected_x = (uint32_t)object->screen_x << 4;
		object->projected_y_fraction = (uint32_t)object->screen_y << 4;
		object->animation_frame = 0u;
		object->animation_speed = 4u;
		object->animation_timer = 0;
		object->flags = 0u;
		object->sprite_scale = 0x100u;
		object_set_handler(object, FUNCTION_rock_debris_fly);
		piece_record++;
		pieces_left--;
	} while (pieces_left != 0u);
	screen_x = (uint16_t)current_object->screen_x;
	r14 = (uint16_t)current_object->screen_y;
	pieces_left = brick_wall_dust;
	dust_record = brick_wall_dust_records_data;
	do
	{
		allocate_object(&free_count, &object);
		if (free_count == 0u)
			break;
		object->sprite_flags = dust_record->sprite_flags;
		object->screen_x = screen_x;
		object->screen_x += dust_record->offset_x;
		object->screen_y = r14;
		object->screen_y += dust_record->offset_y;
		object->brick_dust.wait_timer = dust_record->delay;
		object_set_animation(object, brick_dust_animation_data);
		object->sprite_palette = 0x10E0u;
		object->animation_frame = 0u;
		object->animation_speed = 4u;
		object->animation_timer = 0;
		object->flags = 0u;
		object->sprite_scale = 0x100u;
		object_set_handler(object, FUNCTION_brick_dust_animate);
		dust_record++;
		pieces_left--;
	} while (pieces_left != 0u);
	delete_current_object();
}

/* A dust puff of the bursting brick wall: hidden while its wait_timer runs, then plays
   brick_dust_animation once and is deleted. */
void brick_dust_animate(void)
{
	uint32_t at_last_step = 0, ignored = 0, ignored_2 = 0;
	uint16_t wait_timer = 0;

	wait_timer = current_object->brick_dust.wait_timer;
	current_object->brick_dust.wait_timer = wait_timer - 1u;
	if ((int16_t)wait_timer > 1)
		return;
	current_object->brick_dust.wait_timer = 0;
	animate(&ignored, &ignored_2, &at_last_step);
	if ((int8_t)at_last_step >= 0)
	{
		queue_sprite(ignored);
		return;
	}
	delete_current_object();
}

/* Sets up the biting head: x, y and path from biting_head_paths (by its sprite_frame), kind 9 (hurts)
   with a 0x80 x 0x40 box 0xF0 high, a part block from take_free_object (biting_head_parts and two clip
   entries) and a second 0x200 x 0x130 box as its child; biting_head = it, biting_head_done = 0; then
   biting_head_wait. */
void biting_head_init(void)
{
	uint32_t free_count = 0, object = 0;
	const struct biting_head_path_start *head_record = NULL;
	struct object *taken_object = NULL;

	head_record = record_at(biting_head_paths_data, biting_head_paths[current_object->sprite_frame]);
	current_object->x_int = head_record->x;
	current_object->x_fraction = 0u;
	current_object->y_int = head_record->y;
	current_object->y_fraction = 0u;
	current_object->biting_head_view.path = address_of(&head_record->y) + 2u;
	current_object->sprite_flags = 0xD004u;
	current_object->flags = 0x40000000u;
	current_object->biting_head_view.holding_back = 0u;
	current_object->kind = 9u;
	current_object->direction = 0x300u;
	current_object->biting_head_view.wait_timer = 1;
	current_object->hitbox_height = 0xF0u;
	current_object->hitbox_size_x = 0x80u;
	current_object->hitbox_size_y = 0x40u;
	current_object->hitbox_offset_x = 0x20;
	current_object->hitbox_offset_y = -0x20;
	current_object->biting_head_view.bounce_index = -1;
	current_object->floor_z = 0x1D80000;
	current_object->z = 0x1D80000;
	current_object->spawn_arg_2_low = 0u;
	game_set_biting_head(current_object);
	game->biting_head_done = 0u;
	current_object->animation_frame = 0u;
	current_object->animation_timer = 0;
	current_object->biting_head_view.bite_step = 0u;
	current_object->biting_head_view.bite_timer = 0;
	{
		struct object unwritten;
		struct object *made_object = &unwritten;
		take_free_object(&free_count, &made_object);
		if (made_object != &unwritten)
			object = address_of(made_object);
	}
	if (free_count != 0u)
	{
		move_halfwords_backward(object, biting_head_parts_ADDRESS, 0x19u);
		set_halves32(&current_object->part_list, object);
		move_halfwords_backward(object + 0x40u, biting_head_clip_entry_ADDRESS, 0xAu);
		move_halfwords_backward(object + 0x54u, biting_head_clip_entry_ADDRESS, 0xAu);
		take_free_object(&free_count, &taken_object);
		if (free_count != 0u)
		{
			taken_object->hitbox_size_x = 0x200u;
			taken_object->hitbox_size_y = 0x130u;
			taken_object->direction = 0x300u;
			taken_object->hitbox_height = 0xF0u;
			taken_object->hitbox_offset_x = 0;
			taken_object->hitbox_offset_y = -0x80;
			taken_object->flags = 0x40000000u;
			taken_object->kind = 9u;
			object_set_child(current_object, taken_object);
			object_set_handler(current_object, FUNCTION_biting_head_wait);
		}
	}
}

/* Keeps the biting head waiting until chaser_stopped is set, or sets it itself once scroll_position
   reaches 0x1200; then biting_head_chase. */
void biting_head_wait(void)
{
	if (game->chaser_stopped != 0u)
		object_set_handler(current_object, FUNCTION_biting_head_chase);
	else if (game->scroll_position >= 0x1200u)
	{
		game->chaser_stopped = 0xFFu;
		object_set_handler(current_object, FUNCTION_biting_head_chase);
		return;
	}
}

/* Each frame of the biting head's chase: biting_head_read_script, or biting_head_chase_step while it
   holds back. From its second frame, when no_player_in_play, player_mishap or player_dropping_in is set,
   it starts holding back: base_speed 0 and screen_threshold 0x160 (-0x20 in directions 1 and 2), the old
   ones saved. */
void biting_head_chase(void)
{
	uint16_t hold_threshold = 0;
	uint32_t flags = 0;

	flags = current_object->flags;
	current_object->flags = flags | 0x80000000u;
	if ((flags & 0x80000000u) == 0u)
	{
		biting_head_read_script();
		return;
	}
	if (current_object->biting_head_view.holding_back != 0u)
	{
		biting_head_chase_step();
		return;
	}
	if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
	{
		biting_head_read_script();
		return;
	}
	current_object->biting_head_view.holding_back = 0xFFu;
	current_object->biting_head_view.saved_base_speed = current_object->biting_head_view.base_speed;
	current_object->biting_head_view.base_speed = 0;
	current_object->biting_head_view.hold_start_position = game->scroll_position;
	current_object->biting_head_view.hold_timer = 0xFFu;
	current_object->biting_head_view.saved_threshold = current_object->biting_head_view.screen_threshold;
	hold_threshold = 0xFFE0u;
	if (current_object->direction < 0x100 || current_object->direction > 0x200)
		hold_threshold = 0x160u;
	current_object->biting_head_view.screen_threshold = hold_threshold;
	biting_head_chase_step();
}

/* Counts the biting head's wait_timer down; once it is out, loads the next path record
   (biting_head_load_record) when scroll_position reaches its scroll word or the head reaches its
   coordinate along its direction (y in 0, 2 and 4, x in 1 and 3); then biting_head_chase_step. */
void biting_head_read_script(void)
{
	uint16_t record_coordinate = 0;
	uint32_t direction = 0;
	const struct biting_head_path_entry *path_cursor = NULL;
	uint16_t wait_timer = 0, record_scroll = 0;

	wait_timer = current_object->biting_head_view.wait_timer;
	current_object->biting_head_view.wait_timer = wait_timer - 1u;
	if ((int16_t)wait_timer > 1)
	{
		biting_head_chase_step();
		return;
	}
	current_object->biting_head_view.wait_timer = 0;
	path_cursor = rom_pointer(current_object->biting_head_view.path);
	record_scroll = path_cursor->position;
	if (record_scroll <= game->scroll_position)
	{
		biting_head_load_record(address_of(&path_cursor->screen_threshold));
		return;
	}
	record_coordinate = (uint16_t)path_cursor->limit;
	direction = current_object->direction;
	switch (direction >> 8)
	{
	case 0:
	case 4:
		if ((int16_t)record_coordinate < current_object->y_int)
		{
			biting_head_chase_step();
			return;
		}
		biting_head_load_record(address_of(&path_cursor->screen_threshold));
		return;
	case 1:
		if (current_object->x_int < (int16_t)record_coordinate)
		{
			biting_head_chase_step();
			return;
		}
		biting_head_load_record(address_of(&path_cursor->screen_threshold));
		return;
	case 2:
		if (current_object->y_int < (int16_t)record_coordinate)
		{
			biting_head_chase_step();
			return;
		}
		biting_head_load_record(address_of(&path_cursor->screen_threshold));
		return;
	case 3:
		if ((int16_t)record_coordinate < current_object->x_int)
		{
			biting_head_chase_step();
			return;
		}
		biting_head_load_record(address_of(&path_cursor->screen_threshold));
		return;
	}
}

/* Loads the biting head's next path record from path_cursor: screen_threshold, catch_up_factor,
   base_speed, wait_timer and direction, path moving past it. A negative factor ends the chase: the part
   block (sprite_frame here is the low half of part_list) and the second box are freed and the head
   deleted. */
void biting_head_load_record(uint32_t path_cursor)
{
	if (BITING_HEAD_PATH_ENTRY(path_cursor - 0x4u)->catch_up_factor < 0)
	{
		current_object = object_sprite_frame(current_object);
		push_free_object();
		current_object = object_child(object_cursor);
		push_free_object();
		delete_current_object();
		return;
	}
	current_object->biting_head_view.screen_threshold = BITING_HEAD_PATH_ENTRY(path_cursor - 0x4u)->screen_threshold;
	path_cursor += 2u;
	current_object->biting_head_view.catch_up_factor = BITING_HEAD_PATH_ENTRY(path_cursor - 0x6u)->catch_up_factor;
	path_cursor += 2u;
	current_object->biting_head_view.base_speed = BITING_HEAD_PATH_ENTRY(path_cursor - 0x8u)->base_speed;
	path_cursor += 2u;
	current_object->biting_head_view.wait_timer = BITING_HEAD_PATH_ENTRY(path_cursor - 0xAu)->wait;
	path_cursor += 2u;
	current_object->direction = BITING_HEAD_PATH_ENTRY(path_cursor - 0xCu)->direction;
	current_object->biting_head_view.path = path_cursor + 2u;
	biting_head_chase_step();
}

/* Projects the biting head, puts its second box 0x40 further in x (same y and z) and both boxes in the
   zone list. A hold-back ends, restoring screen_threshold and base_speed, after 0x300 of scroll or when
   hold_timer runs out (it only counts in game_mode 3), going to biting_head_catch_up_speed; otherwise
   biting_head_choose_speed. */
void biting_head_chase_step(void)
{
	uint32_t ignored = 0, ignored_2 = 0;
	struct object *object = NULL;
	uint8_t hold_timer = 0;

	project_object(&ignored, &ignored_2);
	object = object_child(current_object);
	object->x = current_object->x;
	object->x_int += 0x40u;
	object->y = current_object->y;
	object->z = current_object->z;
	current_object = object_child(current_object);
	add_to_zone_list(ignored);
	current_object = object_cursor;
	add_to_zone_list(ignored);
	if (current_object->biting_head_view.holding_back == 0u)
	{
		biting_head_choose_speed();
		return;
	}
	if ((int16_t)(game->scroll_position - current_object->biting_head_view.hold_start_position) >= 0x300)
	{
		current_object->biting_head_view.holding_back = 0u;
		current_object->biting_head_view.screen_threshold = current_object->biting_head_view.saved_threshold;
		current_object->biting_head_view.base_speed = current_object->biting_head_view.saved_base_speed;
		biting_head_catch_up_speed();
		return;
	}
	if (game->game_mode != 3u)
		current_object->biting_head_view.hold_timer = 0xFFu;
	hold_timer = current_object->biting_head_view.hold_timer;
	current_object->biting_head_view.hold_timer = hold_timer - 1u;
	if (hold_timer == 0u)
	{
		current_object->biting_head_view.holding_back = 0u;
		current_object->biting_head_view.screen_threshold = current_object->biting_head_view.saved_threshold;
		current_object->biting_head_view.base_speed = current_object->biting_head_view.saved_base_speed;
		biting_head_catch_up_speed();
		return;
	}
	biting_head_choose_speed();
}

/* Moves the biting head at base_speed while it is within screen_threshold (screen_x at most it in
   directions 0 and 3, at least it in 1, 2 and 4); beyond it, or above the screen (screen_y below 0), it
   drops its wait and any hold-back and catches up (biting_head_catch_up_speed). */
void biting_head_choose_speed(void)
{
	uint16_t move_speed = 0;
	uint32_t direction = 0;

	if (current_object->screen_y < 0)
	{
		current_object->biting_head_view.wait_timer = 0;
		if (current_object->biting_head_view.holding_back == 0u)
		{
			biting_head_catch_up_speed();
			return;
		}
		current_object->biting_head_view.holding_back = 0u;
		current_object->biting_head_view.screen_threshold = current_object->biting_head_view.saved_threshold;
		current_object->biting_head_view.base_speed = current_object->biting_head_view.saved_base_speed;
		biting_head_catch_up_speed();
		return;
	}
	direction = current_object->direction;
	switch (direction >> 8)
	{
	case 0:
	case 3:
		if (current_object->screen_x <= current_object->biting_head_view.screen_threshold)
		{
			move_speed = (uint16_t)current_object->biting_head_view.base_speed;
			biting_head_move_at_speed(move_speed);
			return;
		}
		current_object->biting_head_view.wait_timer = 0;
		if (current_object->biting_head_view.holding_back == 0u)
		{
			biting_head_catch_up_speed();
			return;
		}
		current_object->biting_head_view.holding_back = 0u;
		current_object->biting_head_view.screen_threshold = current_object->biting_head_view.saved_threshold;
		current_object->biting_head_view.base_speed = current_object->biting_head_view.saved_base_speed;
		biting_head_catch_up_speed();
		return;
	case 1:
	case 2:
	case 4:
		if (current_object->biting_head_view.screen_threshold <= current_object->screen_x)
		{
			move_speed = (uint16_t)current_object->biting_head_view.base_speed;
			biting_head_move_at_speed(move_speed);
			return;
		}
		current_object->biting_head_view.wait_timer = 0;
		if (current_object->biting_head_view.holding_back == 0u)
		{
			biting_head_catch_up_speed();
			return;
		}
		current_object->biting_head_view.holding_back = 0u;
		current_object->biting_head_view.screen_threshold = current_object->biting_head_view.saved_threshold;
		current_object->biting_head_view.base_speed = current_object->biting_head_view.saved_base_speed;
		biting_head_catch_up_speed();
		return;
	}
}

/* Moves the biting head (biting_head_move_at_speed) at the camera's speed on its slope
   (compute_camera_slope_speed with its floor_slope_factors entry) times catch_up_factor / 0x100, or at
   base_speed when that is higher. */
void biting_head_catch_up_speed(void)
{
	uint16_t move_speed = 0;
	uint32_t floor_slope = 0, slope_factor = 0;

	slope_factor = 0u;
	if ((current_object->floor_slope | current_object->floor_type) != 0u)
	{
		floor_slope = current_object->floor_slope;
		slope_factor = floor_slope_factors[(uint16_t)(floor_slope * 2u)];
	}
	compute_camera_slope_speed(0u, slope_factor);
	move_speed = (uint16_t)((uint32_t)game->camera_slope_speed_int * current_object->biting_head_view.catch_up_factor) >> 8;
	if (current_object->biting_head_view.base_speed < (int16_t)move_speed)
	{
		biting_head_move_at_speed(move_speed);
		return;
	}
	move_speed = (uint16_t)current_object->biting_head_view.base_speed;
	biting_head_move_at_speed(move_speed);
}

/* Sets chaser_speed = move_speed; after the wait the head moves that much along its direction. Moving,
   parts 0 and 4 cycle biting_head_move_frames and it bobs; the jaw (part 3) bites, step 5 shaking it
   (biting_head_bounce). Boxes 0x50 high from x -0x355, biting_head_done from -0x431; drawn (with its
   clip entries before scroll 0x1500). */
void biting_head_move_at_speed(uint16_t move_speed)
{
	struct object *ignored_object = NULL;
	uint16_t bounce_dy = 0, move_frame = 0;
	uint32_t depth = 0, direction = 0, ignored = 0, next_bite_step = 0, next_frame = 0, point_x = 0, point_y = 0, z = 0;
	const struct biting_head_bite_step *bite_record = NULL;
	const uint16_t *move_frames = NULL;
	uint8_t animation_timer = 0, bob_phase = 0, bite_timer = 0;

	game->chaser_speed = move_speed;
	if (current_object->biting_head_view.wait_timer <= 0)
	{
		direction = current_object->direction;
		switch (direction >> 8)
		{
		case 0:
			current_object->y -= (uint32_t)game->chaser_speed << 12;
			break;
		case 1:
			current_object->x += (uint32_t)game->chaser_speed << 12;
			break;
		case 2:
		case 4:
			current_object->y += (uint32_t)game->chaser_speed << 12;
			break;
		case 3:
			current_object->x -= (uint32_t)game->chaser_speed << 12;
			break;
		}
	}
	if (current_object->biting_head_view.holding_back == 0u && (uint16_t)game->chaser_speed != 0u)
	{
		animation_timer = current_object->animation_timer;
		current_object->animation_timer = animation_timer - 1u;
		if ((int8_t)animation_timer <= 1)
		{
			current_object->animation_timer = 2;
			next_frame = current_object->animation_frame;
			next_frame = (uint8_t)(next_frame + 1u);
			move_frames = &biting_head_move_frames;
			if ((int8_t)biting_head_frames < (int8_t)next_frame)
				next_frame = 0u;
			current_object->animation_frame = next_frame;
			move_frame = move_frames[(int32_t)next_frame];
			mem_write16(program_halves32(&current_object->part_list) + 2u, move_frame);
			mem_write16(program_halves32(&current_object->part_list) + 0x22u, move_frame);
		}
		current_object->biting_head_view.bob_counter++;
		bob_phase = current_object->biting_head_view.bob_counter & 3u;
		current_object->biting_head_view.bob_counter = bob_phase;
		if (bob_phase == 0u)
			current_object->screen_y--;
	}
	bite_timer = current_object->biting_head_view.bite_timer;
	current_object->biting_head_view.bite_timer = bite_timer - 1u;
	if ((int8_t)bite_timer <= 1)
	{
		next_bite_step = current_object->biting_head_view.bite_step;
		next_bite_step = (uint8_t)(next_bite_step + 1u);
		bite_record = biting_head_bite_step_records_data;
		if ((int8_t)biting_head_bite_steps < (int8_t)next_bite_step)
			next_bite_step = 0u;
		current_object->biting_head_view.bite_step = next_bite_step;
		bite_record = rom_pointer(address_of(bite_record) + next_bite_step * 4u);
		mem_write16(program_halves32(&current_object->part_list) + 0x1Au, bite_record->jaw_frame);
		current_object->biting_head_view.bite_timer = bite_record->hold;
		if (current_object->biting_head_view.bite_step == 5u)
			current_object->biting_head_view.bounce_index = 0;
	}
	if (current_object->biting_head_view.bounce_index >= 0)
	{
		current_object->biting_head_view.bounce_index++;
		bounce_dy = (uint16_t)biting_head_bounce[(uint8_t)current_object->biting_head_view.bounce_index];
		if ((uint8_t)bounce_dy != 0x7Fu)
			current_object->screen_y += bounce_dy;
		else
		{
			current_object->biting_head_view.bounce_index = -1;
			if ((uint8_t)bounce_dy != 0x7Fu)
				current_object->screen_y += bounce_dy;
		}
	}
	if (current_object->x_int <= -0x355)
	{
		object_child(current_object)->hitbox_height = 0x50u;
		current_object->hitbox_height = 0x50u;
	}
	if (current_object->x_int <= -0x431)
		game->biting_head_done = 0xFFu;
	if (game->scroll_position >= 0x1500u)
	{
		depth = (uint16_t)(current_object->screen_y - 0x50u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	point_x = 0x8210000u;
	point_y = 0x5EC0000u;
	z = 0x1D80000u;
	project_point(z, &ignored, &point_x, &point_y);
	mem_write16(program_halves32(&current_object->part_list) + 0x48u, point_x);
	depth = (uint16_t)(current_object->screen_y - 0x50u);
	game->biting_head_depth = depth;
	current_object = pointer_if_any(program_halves32(&current_object->part_list));
	current_object = pointer_to(address_of(current_object) + 0x54u);
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_cursor;
	depth = game->biting_head_depth;
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = pointer_if_any(program_halves32(&current_object->part_list));
	depth = game->biting_head_depth;
	current_object = pointer_to(address_of(current_object) + 0x40u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Sets up the fire front, an invisible chaser: x, y, floor_z, direction and path from fire_front_paths
   (by its sprite_frame), a 0x132 x 0x200 box of kind 0x14 (tumbles the players), chaser_object = it;
   with 3 or more objects free, four flames (spreading_flame_start) 0x38 apart in x from 0x28; then
   fire_front_chase. */
void fire_front_init(void)
{
	uint16_t flame_offset_x = 0;
	uint32_t flames_left = 0, ignored = 0;
	const struct fire_front_path_start *path = NULL;
	struct object *object = NULL;

	path = record_at(fire_front_paths_data, fire_front_paths[current_object->sprite_frame]);
	current_object->x_int = path->x;
	current_object->x_fraction = 0u;
	current_object->y_int = path->y;
	current_object->y_fraction = 0u;
	current_object->floor_z_int = path->floor_z;
	current_object->floor_z_fraction = 0u;
	current_object->z = current_object->floor_z;
	current_object->direction = path->direction;
	current_object->fire_front.path = address_of(&path->direction) + 2u;
	current_object->flags = 0x40000000u;
	current_object->fire_front.holding_back = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->kind = 0x14u;
	current_object->fire_front.wait_timer = 1;
	current_object->hitbox_height = 0xF0u;
	object_set_handler(current_object, FUNCTION_fire_front_chase);
	current_object->hitbox_size_x = 0x132u;
	current_object->hitbox_size_y = 0x200u;
	current_object->hitbox_offset_x = -0x40;
	current_object->hitbox_offset_y = 0;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	game_set_chaser_object(current_object);
	if (game->free_object_stack < 3)
		return;
	flames_left = 4u;
	flame_offset_x = 0x28u;
	do
	{
		allocate_object(&ignored, &object);
		object_set_handler(object, FUNCTION_spreading_flame_start);
		object->x = current_object->x;
		object->y = current_object->y;
		object->x_int += flame_offset_x;
		flame_offset_x += 0x38u;
		flames_left--;
	} while (flames_left != 0u);
}

/* Each frame of the fire front's chase, as biting_head_chase: fire_front_read_script, or
   fire_front_chase_step while it holds back (base_speed and speeds 0). Its hold screen_threshold is
   direction ^ (direction >> 1), 0x160 only in direction 0, not the biting head's -0x20 or 0x160. */
void fire_front_chase(void)
{
	uint16_t direction = 0, threshold = 0;
	uint16_t hold_threshold = 0;
	uint32_t flags = 0;

	flags = current_object->flags;
	current_object->flags = flags | 0x80000000u;
	if ((flags & 0x80000000u) == 0u)
	{
		fire_front_read_script();
		return;
	}
	if (current_object->fire_front.holding_back != 0u)
	{
		fire_front_chase_step();
		return;
	}
	if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
	{
		fire_front_read_script();
		return;
	}
	current_object->fire_front.holding_back = 0xFFu;
	current_object->fire_front.saved_base_speed = current_object->fire_front.base_speed;
	current_object->fire_front.base_speed = 0;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_object->fire_front.hold_start_position = game->scroll_position;
	current_object->fire_front.hold_timer = 0xFFu;
	current_object->fire_front.saved_threshold = current_object->fire_front.screen_threshold;
	direction = current_object->direction;
	hold_threshold = direction ^ (direction >> 1);
	threshold = hold_threshold;
	if (hold_threshold == 0u)
		threshold = 0x160u;
	current_object->fire_front.screen_threshold = threshold;
	fire_front_chase_step();
}

/* As biting_head_read_script for the fire front: once wait_timer is out, the next record loads when
   scroll_position reaches its scroll word or the front reaches its coordinate (y + hitbox_offset_y in
   directions 0 and 4); a coordinate of 0 waits for the scroll only. */
void fire_front_read_script(void)
{
	uint16_t trigger_coordinate = 0;
	uint32_t direction = 0;
	const struct chase_step_with_limit *cursor = NULL;
	uint16_t wait_timer = 0, trigger_scroll = 0;

	wait_timer = current_object->fire_front.wait_timer;
	current_object->fire_front.wait_timer = wait_timer - 1u;
	if ((int16_t)wait_timer > 1)
	{
		fire_front_chase_step();
		return;
	}
	current_object->fire_front.wait_timer = 0;
	cursor = object_fire_front_path(current_object);
	trigger_scroll = cursor->position;
	if (trigger_scroll <= game->scroll_position)
	{
		fire_front_load_record(address_of(&cursor->screen_threshold));
		return;
	}
	trigger_coordinate = (uint16_t)cursor->limit;
	if (trigger_coordinate == 0u)
	{
		fire_front_chase_step();
		return;
	}
	direction = current_object->direction;
	switch (direction >> 8)
	{
	case 0:
	case 4:
		if ((int16_t)trigger_coordinate < (int16_t)(current_object->y_int + current_object->hitbox_offset_y))
		{
			fire_front_chase_step();
			return;
		}
		fire_front_load_record(address_of(&cursor->screen_threshold));
		return;
	case 1:
		if (current_object->x_int < (int16_t)trigger_coordinate)
		{
			fire_front_chase_step();
			return;
		}
		fire_front_load_record(address_of(&cursor->screen_threshold));
		return;
	case 2:
		if (current_object->y_int < (int16_t)trigger_coordinate)
		{
			fire_front_chase_step();
			return;
		}
		fire_front_load_record(address_of(&cursor->screen_threshold));
		return;
	case 3:
		if ((int16_t)trigger_coordinate < current_object->x_int)
		{
			fire_front_chase_step();
			return;
		}
		fire_front_load_record(address_of(&cursor->screen_threshold));
		return;
	}
}

/* Loads the fire front's next path record from path_cursor: screen_threshold, catch_up_factor,
   base_speed and wait_timer (a wait stops its speeds), path moving past it. A negative factor ends the
   chase: chaser_object = 0 and the front is deleted. */
void fire_front_load_record(uint32_t path_cursor)
{
	if (CHASE_STEP_WITH_LIMIT(path_cursor - 0x4u)->catch_up_factor < 0)
	{
		game->chaser_object = 0u;
		delete_current_object();
		return;
	}
	current_object->fire_front.screen_threshold = CHASE_STEP_WITH_LIMIT(path_cursor - 0x4u)->screen_threshold;
	path_cursor += 2u;
	current_object->fire_front.catch_up_factor = CHASE_STEP_WITH_LIMIT(path_cursor - 0x6u)->catch_up_factor;
	path_cursor += 2u;
	current_object->fire_front.base_speed = CHASE_STEP_WITH_LIMIT(path_cursor - 0x8u)->base_speed;
	path_cursor += 2u;
	current_object->fire_front.wait_timer = CHASE_STEP_WITH_LIMIT(path_cursor - 0xAu)->wait;
	path_cursor += 2u;
	if ((uint16_t)current_object->fire_front.wait_timer != 0u)
	{
		current_object->speed_x = 0;
		current_object->speed_y = 0;
	}
	current_object->fire_front.path = path_cursor;
	fire_front_chase_step();
}

/* Projects the fire front into the zone list and picks its speed as the biting head does (base_speed
   within screen_threshold, else the camera's ground speed x catch_up_factor / 0x100), ending hold-backs
   alike. After the wait it moves along its direction (speed_x/y set); a record with factor 0 narrows its
   box to 0xF2 and sets chaser_stopped. */
void fire_front_chase_step(void)
{
	uint16_t speed = 0;
	uint32_t ignored = 0, ignored_2 = 0, step = 0;
	uint8_t hold_timer = 0;

	project_object(&ignored, &ignored_2);
	add_to_zone_list(ignored);
	if (current_object->fire_front.holding_back == 0u)
	{
		switch (current_object->direction >> 8)
		{
		case 0:
		case 3:
			if (current_object->screen_x <= current_object->fire_front.screen_threshold)
				speed = (uint16_t)current_object->fire_front.base_speed;
			else
			{
				current_object->fire_front.wait_timer = 0;
				if (current_object->fire_front.holding_back != 0u)
				{
					current_object->fire_front.holding_back = 0u;
					current_object->fire_front.screen_threshold = current_object->fire_front.saved_threshold;
					current_object->fire_front.base_speed = current_object->fire_front.saved_base_speed;
				}
				compute_camera_ground_speed(0u);
				speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->fire_front.catch_up_factor) >> 8;
				if ((int16_t)speed <= current_object->fire_front.base_speed)
					speed = (uint16_t)current_object->fire_front.base_speed;
			}
			break;
		case 1:
		case 2:
		case 4:
			if (current_object->fire_front.screen_threshold <= current_object->screen_x)
				speed = (uint16_t)current_object->fire_front.base_speed;
			else
			{
				current_object->fire_front.wait_timer = 0;
				if (current_object->fire_front.holding_back != 0u)
				{
					current_object->fire_front.holding_back = 0u;
					current_object->fire_front.screen_threshold = current_object->fire_front.saved_threshold;
					current_object->fire_front.base_speed = current_object->fire_front.saved_base_speed;
				}
				compute_camera_ground_speed(0u);
				speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->fire_front.catch_up_factor) >> 8;
				if ((int16_t)speed <= current_object->fire_front.base_speed)
					speed = (uint16_t)current_object->fire_front.base_speed;
			}
			break;
		}
	}
	else if ((int16_t)(game->scroll_position - current_object->fire_front.hold_start_position) >= 0x300)
	{
		current_object->fire_front.holding_back = 0u;
		current_object->fire_front.screen_threshold = current_object->fire_front.saved_threshold;
		current_object->fire_front.base_speed = current_object->fire_front.saved_base_speed;
		compute_camera_ground_speed(0u);
		speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->fire_front.catch_up_factor) >> 8;
		if ((int16_t)speed <= current_object->fire_front.base_speed)
			speed = (uint16_t)current_object->fire_front.base_speed;
	}
	else
	{
		if (game->game_mode != 3u)
			current_object->fire_front.hold_timer = 0xFFu;
		hold_timer = current_object->fire_front.hold_timer;
		current_object->fire_front.hold_timer = hold_timer - 1u;
		if (hold_timer == 0u)
		{
			current_object->fire_front.holding_back = 0u;
			current_object->fire_front.screen_threshold = current_object->fire_front.saved_threshold;
			current_object->fire_front.base_speed = current_object->fire_front.saved_base_speed;
			compute_camera_ground_speed(0u);
			speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->fire_front.catch_up_factor) >> 8;
			if ((int16_t)speed <= current_object->fire_front.base_speed)
				speed = (uint16_t)current_object->fire_front.base_speed;
		}
		else
		{
			switch (current_object->direction >> 8)
			{
			case 0:
			case 3:
				if (current_object->screen_x <= current_object->fire_front.screen_threshold)
					speed = (uint16_t)current_object->fire_front.base_speed;
				else
				{
					current_object->fire_front.wait_timer = 0;
					if (current_object->fire_front.holding_back != 0u)
					{
						current_object->fire_front.holding_back = 0u;
						current_object->fire_front.screen_threshold = current_object->fire_front.saved_threshold;
						current_object->fire_front.base_speed = current_object->fire_front.saved_base_speed;
					}
					compute_camera_ground_speed(0u);
					speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->fire_front.catch_up_factor) >> 8;
					if ((int16_t)speed <= current_object->fire_front.base_speed)
						speed = (uint16_t)current_object->fire_front.base_speed;
				}
				break;
			case 1:
			case 2:
			case 4:
				if (current_object->fire_front.screen_threshold <= current_object->screen_x)
					speed = (uint16_t)current_object->fire_front.base_speed;
				else
				{
					current_object->fire_front.wait_timer = 0;
					if (current_object->fire_front.holding_back != 0u)
					{
						current_object->fire_front.holding_back = 0u;
						current_object->fire_front.screen_threshold = current_object->fire_front.saved_threshold;
						current_object->fire_front.base_speed = current_object->fire_front.saved_base_speed;
					}
					compute_camera_ground_speed(0u);
					speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->fire_front.catch_up_factor) >> 8;
					if ((int16_t)speed <= current_object->fire_front.base_speed)
						speed = (uint16_t)current_object->fire_front.base_speed;
				}
				break;
			}
		}
	}
	game->chaser_speed = speed;
	if (current_object->fire_front.wait_timer > 0)
	{
		if ((uint16_t)object_fire_front_path(current_object)[-1].catch_up_factor == 0u)
		{
			current_object->hitbox_size_x = 0xF2u;
			current_object->hitbox_offset_x = 0;
			game->chaser_stopped = 0xFFu;
		}
		return;
	}
	switch (current_object->direction >> 8)
	{
	case 0:
		step = (uint32_t)game->chaser_speed << 12;
		current_object->y -= step;
		current_object->speed_y = 0u - step;
		current_object->speed_x = 0;
		if ((uint16_t)object_fire_front_path(current_object)[-1].catch_up_factor == 0u)
		{
			current_object->hitbox_size_x = 0xF2u;
			current_object->hitbox_offset_x = 0;
			game->chaser_stopped = 0xFFu;
		}
		return;
	case 1:
		step = (uint32_t)game->chaser_speed << 12;
		current_object->x += step;
		current_object->speed_x = step;
		current_object->speed_y = 0;
		if ((uint16_t)object_fire_front_path(current_object)[-1].catch_up_factor == 0u)
		{
			current_object->hitbox_size_x = 0xF2u;
			current_object->hitbox_offset_x = 0;
			game->chaser_stopped = 0xFFu;
		}
		return;
	case 2:
	case 4:
		step = (uint32_t)game->chaser_speed << 12;
		current_object->y += step;
		current_object->speed_y = step;
		current_object->speed_x = 0;
		if ((uint16_t)object_fire_front_path(current_object)[-1].catch_up_factor == 0u)
		{
			current_object->hitbox_size_x = 0xF2u;
			current_object->hitbox_offset_x = 0;
			game->chaser_stopped = 0xFFu;
		}
		return;
	case 3:
		step = (uint32_t)game->chaser_speed << 12;
		current_object->x -= step;
		current_object->speed_x = 0u - step;
		current_object->speed_y = 0;
		if ((uint16_t)object_fire_front_path(current_object)[-1].catch_up_factor == 0u)
		{
			current_object->hitbox_size_x = 0xF2u;
			current_object->hitbox_offset_x = 0;
			game->chaser_stopped = 0xFFu;
		}
		return;
	}
}

/* A grate in a row led by its parent (current_player is borrowed for the leader): a platform, drawn at
   screen_y + depth_offset; within 0x60 of the leader it rattles (z up and down 1), and when the leader
   reaches it in y or x by its direction it plays sound 0xD and falls (falling_grate_animation), a
   platform at first, until off the bottom. */
void falling_grate_update(void)
{
	struct object *ignored_object = NULL;
	uint8_t sound_id = 0;
	uint32_t at_last_step = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t animation_timer = 0;

	switch (current_object->falling_grate.state)
	{
	case 0:
	case 3:
		current_object->falling_grate.state++;
		current_object->falling_grate.rattle_step = 1;
		project_object(&ignored, &ignored_2);
	case 1:
		update_screen_position(&ignored, &ignored_2);
		current_player = object_as_player(current_object);
		current_player = object_as_player(object_parent(current_object));
		switch (current_object->direction)
		{
		case 0:
		case 4:
			if (current_object->y_int <= player_as_object(current_player)->y_int)
			{
				current_object->falling_grate.state++;
				current_object->speed_z = 0;
				current_object->animation_speed = 6u;
				current_object->animation_timer = 0;
				current_object->animation_frame = 0xFFu;
				object_set_animation(current_object, falling_grate_animation_data);
				sound_id = 0xDu;
				play_sound(sound_id, &ignored_2, &ignored_3);
				add_to_platform_list();
				if ((uint16_t)(current_object->screen_x + 0xA0u) >= 0x281u)
					return;
				depth = (uint16_t)(current_object->screen_y + current_object->falling_grate.depth_offset - current_object->sprite_offset_y);
				current_object->draw_depth = depth;
				queue_sprite_at_depth(&ignored_object, &depth);
				return;
			}
			if (current_object->y_int <= (int16_t)(player_as_object(current_player)->y_int + 0x60u))
			{
				animation_timer = current_object->animation_timer;
				current_object->animation_timer = animation_timer - 1u;
				if ((int8_t)animation_timer <= 1)
				{
					current_object->animation_timer = current_object->animation_speed;
					current_object->floor_z_int += current_object->falling_grate.rattle_step;
					current_object->z_int += current_object->falling_grate.rattle_step;
					current_object->falling_grate.rattle_step = 0u - current_object->falling_grate.rattle_step;
				}
			}
			break;
		case 1:
			if (player_as_object(current_player)->y_int <= current_object->y_int)
			{
				current_object->falling_grate.state++;
				current_object->speed_z = 0;
				current_object->animation_speed = 6u;
				current_object->animation_timer = 0;
				current_object->animation_frame = 0xFFu;
				object_set_animation(current_object, falling_grate_animation_data);
				sound_id = 0xDu;
				play_sound(sound_id, &ignored_2, &ignored_3);
				add_to_platform_list();
				if ((uint16_t)(current_object->screen_x + 0xA0u) >= 0x281u)
					return;
				depth = (uint16_t)(current_object->screen_y + current_object->falling_grate.depth_offset - current_object->sprite_offset_y);
				current_object->draw_depth = depth;
				queue_sprite_at_depth(&ignored_object, &depth);
				return;
			}
			if ((int16_t)(player_as_object(current_player)->y_int - 0x60u) <= current_object->y_int)
			{
				animation_timer = current_object->animation_timer;
				current_object->animation_timer = animation_timer - 1u;
				if ((int8_t)animation_timer <= 1)
				{
					current_object->animation_timer = current_object->animation_speed;
					current_object->floor_z_int += current_object->falling_grate.rattle_step;
					current_object->z_int += current_object->falling_grate.rattle_step;
					current_object->falling_grate.rattle_step = 0u - current_object->falling_grate.rattle_step;
				}
				add_to_platform_list();
				if ((uint16_t)(current_object->screen_x + 0xA0u) >= 0x281u)
					return;
				depth = (uint16_t)(current_object->screen_y + current_object->falling_grate.depth_offset - current_object->sprite_offset_y);
				current_object->draw_depth = depth;
				queue_sprite_at_depth(&ignored_object, &depth);
				return;
			}
			break;
		case 2:
			if (current_object->x_int <= player_as_object(current_player)->x_int)
			{
				current_object->falling_grate.state++;
				current_object->speed_z = 0;
				current_object->animation_speed = 6u;
				current_object->animation_timer = 0;
				current_object->animation_frame = 0xFFu;
				object_set_animation(current_object, falling_grate_animation_data);
				sound_id = 0xDu;
				play_sound(sound_id, &ignored_2, &ignored_3);
				add_to_platform_list();
				if ((uint16_t)(current_object->screen_x + 0xA0u) >= 0x281u)
					return;
				depth = (uint16_t)(current_object->screen_y + current_object->falling_grate.depth_offset - current_object->sprite_offset_y);
				current_object->draw_depth = depth;
				queue_sprite_at_depth(&ignored_object, &depth);
				return;
			}
			if (current_object->x_int <= (int16_t)(player_as_object(current_player)->x_int + 0x60u))
			{
				animation_timer = current_object->animation_timer;
				current_object->animation_timer = animation_timer - 1u;
				if ((int8_t)animation_timer <= 1)
				{
					current_object->animation_timer = current_object->animation_speed;
					current_object->floor_z_int += current_object->falling_grate.rattle_step;
					current_object->z_int += current_object->falling_grate.rattle_step;
					current_object->falling_grate.rattle_step = 0u - current_object->falling_grate.rattle_step;
				}
				add_to_platform_list();
				if ((uint16_t)(current_object->screen_x + 0xA0u) >= 0x281u)
					return;
				depth = (uint16_t)(current_object->screen_y + current_object->falling_grate.depth_offset - current_object->sprite_offset_y);
				current_object->draw_depth = depth;
				queue_sprite_at_depth(&ignored_object, &depth);
				return;
			}
			break;
		case 3:
			if (player_as_object(current_player)->x_int <= current_object->x_int)
			{
				current_object->falling_grate.state++;
				current_object->speed_z = 0;
				current_object->animation_speed = 6u;
				current_object->animation_timer = 0;
				current_object->animation_frame = 0xFFu;
				object_set_animation(current_object, falling_grate_animation_data);
				sound_id = 0xDu;
				play_sound(sound_id, &ignored_2, &ignored_3);
				add_to_platform_list();
				if ((uint16_t)(current_object->screen_x + 0xA0u) >= 0x281u)
					return;
				depth = (uint16_t)(current_object->screen_y + current_object->falling_grate.depth_offset - current_object->sprite_offset_y);
				current_object->draw_depth = depth;
				queue_sprite_at_depth(&ignored_object, &depth);
				return;
			}
			if ((int16_t)(player_as_object(current_player)->x_int - 0x60u) <= current_object->x_int)
			{
				animation_timer = current_object->animation_timer;
				current_object->animation_timer = animation_timer - 1u;
				if ((int8_t)animation_timer <= 1)
				{
					current_object->animation_timer = current_object->animation_speed;
					current_object->floor_z_int += current_object->falling_grate.rattle_step;
					current_object->z_int += current_object->falling_grate.rattle_step;
					current_object->falling_grate.rattle_step = 0u - current_object->falling_grate.rattle_step;
				}
				add_to_platform_list();
				if ((uint16_t)(current_object->screen_x + 0xA0u) >= 0x281u)
					return;
				depth = (uint16_t)(current_object->screen_y + current_object->falling_grate.depth_offset - current_object->sprite_offset_y);
				current_object->draw_depth = depth;
				queue_sprite_at_depth(&ignored_object, &depth);
				return;
			}
			break;
		}
		add_to_platform_list();
		if ((uint16_t)(current_object->screen_x + 0xA0u) >= 0x281u)
			return;
		depth = (uint16_t)(current_object->screen_y + current_object->falling_grate.depth_offset - current_object->sprite_offset_y);
		current_object->draw_depth = depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 2:
		current_object->speed_z += 0x2000u;
		current_object->z += current_object->speed_z;
		project_object(&ignored, &ignored_2);
		if (current_object->animation_timer >= 0)
		{
			animate(&ignored_2, &ignored_4, &at_last_step);
			if ((int8_t)at_last_step < 0)
				current_object->animation_timer = -1;
		}
		if (current_object->screen_y > 0x1C0)
		{
			delete_current_object();
			return;
		}
		if ((int8_t)current_object->animation_frame <= 2)
			add_to_platform_list();
		depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->falling_grate.depth_offset);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
}

/* Waits (as its own handler) for scroll_position 0x3780 or biting_head_done; then the rising saw: x, y,
   z and path from rising_saw_paths (by its sprite_frame), rising_saws[sprite_frame] = it, a 0x50 x 0x40
   box 0x20 high of kind 0x26 (knocks players off); with 4 or more objects free its blade and sparks;
   then rising_saw_rise. */
void rising_saw_init(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	struct object *object = NULL, *object_2 = NULL;
	const struct rising_saw_path_start *path = NULL;
	uint8_t blades_left = 0;

	object_set_handler(current_object, FUNCTION_rising_saw_init);
	if (game->scroll_position < 0x3780u && game->biting_head_done == 0u)
		return;
	path = record_at(rising_saw_paths_data, rising_saw_paths[current_object->sprite_frame]);
	current_object->x_int = path->x;
	current_object->x_fraction = 0u;
	current_object->y_int = path->y;
	current_object->y_fraction = 0u;
	current_object->z_int = path->z;
	current_object->z_fraction = 0u;
	current_object->rising_saw.path = address_of(&path->z) + 2u;
	game->rising_saws[current_object->sprite_frame] = address_of(current_object);
	{
		uint32_t result_object = address_of(object_2);
		find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &result_object);
		object_2 = pointer_if_any(result_object);
	}
	current_object->previous_floor_z_int = current_object->z_int;
	project_object(&ignored, &ignored_2);
	current_object->rising_saw.fixed_projected_x = (current_object->rising_saw.fixed_projected_x & 0xFFFFu) | ((current_object->projected_x & 0xFFFFu) << 16u);
	current_object->rising_saw.projected_x_fraction = 0u;
	current_object->flags = 2u;
	current_object->hitbox_offset_x = -0x10;
	current_object->hitbox_offset_y = -0x20;
	current_object->hitbox_size_x = 0x50u;
	current_object->hitbox_size_y = 0x40u;
	current_object->hitbox_height = 0x20u;
	current_object->kind = 0x26u;
	current_object->direction = 0x200u;
	current_object->rising_saw.holding_back = 0u;
	current_object->rising_saw.wait_timer = 0;
	if (game->free_object_stack < 4)
		return;
	game->saw_blade_offset_x = 8u;
	game->saw_blades_left = 1;
	do
	{
		allocate_object(&ignored, &object_2);
		object_2->sprite_flags = 0x1002u;
		object_2->sprite_frame = 0x7F98u;
		object_2->sprite_palette = 0x1190u;
		object_2->sprite_offset_x = game->saw_blade_offset_x;
		game->saw_blade_offset_x += 0x10u;
		object_2->sprite_offset_y = 0;
		object_2->flags = 0u;
		object_2->saw_blade.next_shaft_z = current_object->z_int;
		object_2->saw_blade.next_shaft_z += 0x1Du;
		object_2->saw_blade.state = 0u;
		object_2->saw_blade.sound_timer = 0;
		object_set_handler(object_2, FUNCTION_saw_blade_update);
		object_set_animation(object_2, saw_blade_animation_data);
		object_2->animation_frame = 0u;
		object_2->animation_speed = 1u;
		object_2->animation_timer = 0;
		object_set_handler(object_2, FUNCTION_saw_blade_update);
		object_set_parent(object_2, current_object);
		object = object_2;
		allocate_object(&ignored, &object_2);
		object_2->sprite_flags = 0x100Au;
		object_2->sprite_frame = 0x8378u;
		object_2->sprite_palette = 0x1200u;
		object_2->sprite_offset_x = -4;
		object_2->sprite_offset_y = -0x30;
		object_2->flags = 0u;
		object_set_handler(object_2, FUNCTION_saw_sparks_update);
		object_set_animation(object_2, saw_sparks_animation_data);
		object_2->animation_frame = 0u;
		object_2->animation_speed = 2u;
		object_2->animation_timer = 0;
		object_set_handler(object_2, FUNCTION_saw_sparks_update);
		object_set_parent(object_2, object);
		object_set_child(object, object_2);
		blades_left = game->saw_blades_left;
		game->saw_blades_left = blades_left - 1u;
	} while ((int8_t)blades_left > 1);
	object_set_handler(current_object, FUNCTION_rising_saw_rise);
}

/* Each frame of the rising saw: reads its path records (on scroll_position or its z reaching the
   record's height; a negative factor deletes it) and holds back like the chasers (screen_threshold
   0x130). After the wait it rises at base_speed, or with the camera below screen_threshold, along its
   floor's slope; touchable. */
void rising_saw_rise(void)
{
	uint16_t speed = 0;
	uint32_t ignored = 0, point_x = 0, point_y = 0, projected_dx = 0, slope_step = 0;
	const struct chase_step_with_limit *cursor = NULL;
	const struct floor_attribute_record *attribute_record = NULL;
	uint8_t hold_timer = 0;
	uint16_t wait_timer = 0;
	uint32_t flags = 0;

	flags = current_object->flags;
	current_object->flags = flags | 0x80000000u;
	if ((flags & 0x80000000u) == 0u)
	{
		if ((uint16_t)current_object->rising_saw.wait_timer == 0u)
		{
			cursor = object_rising_saw_path(current_object);
			if (cursor->position <= game->scroll_position || current_object->z_int <= cursor->limit)
			{
				if (cursor->catch_up_factor < 0)
				{
					delete_current_object();
					return;
				}
				current_object->rising_saw.screen_threshold = cursor->screen_threshold;
				current_object->rising_saw.catch_up_factor = cursor->catch_up_factor;
				current_object->rising_saw.base_speed = cursor->base_speed;
				current_object->rising_saw.wait_timer = cursor->wait;
				current_object->rising_saw.path = address_of(&cursor->wait) + 2u;
			}
		}
	}
	else if (current_object->rising_saw.holding_back == 0u)
	{
		if (game->no_player_in_play != 0u || game->player_mishap != 0u || game->player_dropping_in != 0u)
		{
			current_object->rising_saw.holding_back = 0xFFu;
			current_object->rising_saw.saved_base_speed = current_object->rising_saw.base_speed;
			current_object->rising_saw.base_speed = 0;
			current_object->rising_saw.hold_start_position = game->scroll_position;
			current_object->rising_saw.hold_timer = 0xFFu;
			current_object->rising_saw.saved_threshold = current_object->rising_saw.screen_threshold;
			current_object->rising_saw.screen_threshold = 0x130;
		}
		else if ((uint16_t)current_object->rising_saw.wait_timer == 0u)
		{
			cursor = object_rising_saw_path(current_object);
			if (cursor->position <= game->scroll_position || current_object->z_int <= cursor->limit)
			{
				if (cursor->catch_up_factor < 0)
				{
					delete_current_object();
					return;
				}
				current_object->rising_saw.screen_threshold = cursor->screen_threshold;
				current_object->rising_saw.catch_up_factor = cursor->catch_up_factor;
				current_object->rising_saw.base_speed = cursor->base_speed;
				current_object->rising_saw.wait_timer = cursor->wait;
				current_object->rising_saw.path = address_of(&cursor->wait) + 2u;
			}
		}
	}
	if (current_object->rising_saw.holding_back != 0u)
	{
		if ((int16_t)(game->scroll_position - current_object->rising_saw.hold_start_position) >= 0x300)
		{
			current_object->rising_saw.holding_back = 0u;
			current_object->rising_saw.screen_threshold = current_object->rising_saw.saved_threshold;
			current_object->rising_saw.base_speed = current_object->rising_saw.saved_base_speed;
		}
		else
		{
			if (game->no_player_in_play != 0u)
				current_object->rising_saw.hold_timer = 0xFFu;
			hold_timer = current_object->rising_saw.hold_timer;
			current_object->rising_saw.hold_timer = hold_timer - 1u;
			if (hold_timer == 0u)
			{
				current_object->rising_saw.holding_back = 0u;
				current_object->rising_saw.screen_threshold = current_object->rising_saw.saved_threshold;
				current_object->rising_saw.base_speed = current_object->rising_saw.saved_base_speed;
			}
		}
	}
	update_screen_position(&slope_step, &ignored);
	if (current_object->screen_y <= current_object->rising_saw.screen_threshold)
		speed = (uint16_t)current_object->rising_saw.base_speed;
	else
	{
		current_object->rising_saw.wait_timer = 0;
		compute_camera_ground_speed(0u);
		speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->rising_saw.catch_up_factor) >> 8;
		if ((int16_t)speed <= current_object->rising_saw.base_speed)
			speed = (uint16_t)current_object->rising_saw.base_speed;
	}
	current_object->speed_fraction = speed;
	wait_timer = current_object->rising_saw.wait_timer;
	current_object->rising_saw.wait_timer = wait_timer - 1u;
	if ((int16_t)wait_timer > 1)
	{
		add_to_touchable_list(slope_step);
		return;
	}
	current_object->rising_saw.wait_timer = 0;
	current_object->z -= (uint32_t)(int16_t)current_object->speed_fraction << 12;
	attribute_record = record_at(floor_types_data, current_object->floor_attribute);
	slope_step = ((uint32_t)attribute_record->x_per_rise * (int16_t)current_object->speed_fraction) >> 4;
	projected_dx = slope_step;
	if (attribute_record->axis != 0u)
		projected_dx = 0u - projected_dx;
	current_object->rising_saw.fixed_projected_x += projected_dx;
	current_object->projected_x = (uint16_t)(current_object->rising_saw.fixed_projected_x >> 16u);
	current_object->projected_y -= slope_step >> 1;
	point_x = current_object->rising_saw.fixed_projected_x;
	point_y = current_object->projected_y * 2u;
	unproject_point(&point_x, &point_y);
	current_object->x = point_x;
	current_object->y = point_y;
	add_to_touchable_list(slope_step);
}

/* The saw's blade by saw_blade.state: 0 starts 0x30 back in y with two clip entries and sound 0xA; 1
   slides 2 a frame to the saw, clipped at the saw's line; 2 frees the clips; 3 follows the saw, leaving
   a shaft piece (saw_shaft_update) every 0x1D it rises, sound 8 every 0x3C frames, drawn while screen_y
   is under 0x140. */
void saw_blade_update(void)
{
	uint8_t sound_id = 0;
	uint16_t child = 0, object_7 = 0;
	uint32_t clip_x = 0, clips_left = 0, depth = 0, free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, point_y = 0, z = 0;
	struct object *object = NULL, *object_3 = NULL, *object_5 = NULL, *object_8 = NULL, *ignored_object = NULL;
	uint16_t sound_timer = 0;

	switch (current_object->saw_blade.state)
	{
	case 0:
	case 4:
		current_object->saw_blade.state++;
		object = object_parent(current_object);
		current_object->x = object->x;
		current_object->y = object->y;
		current_object->y_int -= 0x30u;
		current_object->z = object->z;
		clips_left = 2u;
		object_3 = current_object;
		do
		{
			object_5 = object_3;
			allocate_object_2(&ignored, &ignored_2, &object_3);
			object_8 = object_3;
			object_8->sprite_flags = 0x5000u;
			object_8->sprite_frame = 0xE0u;
			object_8->sprite_palette = 0u;
			object_8->sprite_scale = 0x140u;
			object_8->sprite_layer = 0u;
			object_8->screen_y = 0;
			object_8->screen_x = 0;
			object_8->hitbox_size_x = 0u;
			object_set_parent(object_3, object_5);
			object_set_child(object_5, object_3);
			clips_left--;
		} while (clips_left != 0u);
		sound_id = 0xAu;
		play_sound(sound_id, &ignored_3, &ignored_2);
		return;
	case 1:
		current_object->y += 0x20000u;
		object = object_parent(current_object);
		if (object->y_int <= current_object->y_int)
		{
			current_object->saw_blade.state++;
			current_object->y = object->y;
		}
		animate(&ignored_3, &ignored_4, &ignored_5);
		project_object(&ignored, &ignored_3);
		current_object->draw_depth = current_object->screen_y;
		depth = current_object->draw_depth;
		current_object = object_child(current_object);
		current_object = object_child(current_object);
		queue_sprite_at_depth(&ignored_object, &depth);
		current_object = object_cursor;
		depth = current_object->draw_depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		clip_x = current_object->x;
		point_y = object_parent(current_object)->y;
		z = current_object->z;
		project_point(z, &ignored_3, &clip_x, &point_y);
		clip_x = (uint16_t)(clip_x + current_object->sprite_offset_x);
		current_object = object_child(current_object);
		current_object->sprite_palette = clip_x;
		depth = object_cursor->draw_depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 2:
		current_object->saw_blade.state++;
		current_object = object_child(current_object);
		child = current_object->child;
		free_object_2(child);
		object_7 = link_of_object(current_object);
		free_object_2(object_7);
		current_object = object_cursor;
	case 3:
		object_5 = object_parent(current_object);
		current_object->x = object_5->x;
		current_object->y = object_5->y;
		current_object->z = object_5->z;
		project_object(&ignored, &ignored_3);
		if ((int16_t)(current_object->saw_blade.next_shaft_z - current_object->z_int) >= 0x1D)
		{
			current_object->saw_blade.next_shaft_z -= 0x1Du;
			allocate_object(&free_count, &object_3);
			if (free_count != 0u)
			{
				object_3->sprite_flags = 0x1004u;
				object_3->sprite_frame = 0x7FC0u;
				object_3->sprite_palette = 0x11A0u;
				object_3->sprite_offset_x = 8;
				object_3->sprite_offset_y = -0x1C;
				object_3->flags = 0u;
				object_3->saw_shaft_update.state = 0u;
				object_set_animation(object_3, saw_shaft_animation_data);
				object_3->animation_frame = 1u;
				object_3->projected_x = current_object->projected_x;
				object_3->projected_y = current_object->projected_y;
				object_3->z = current_object->z;
				object_3->saw_shaft_update.next_step_z = object_3->z_int;
				object_set_handler(object_3, FUNCTION_saw_shaft_update);
				object_set_parent(object_3, current_object);
			}
		}
		animate(&ignored_3, &ignored_4, &ignored_5);
		sound_timer = current_object->saw_blade.sound_timer;
		current_object->saw_blade.sound_timer = sound_timer - 1u;
		if ((int16_t)sound_timer <= 1)
		{
			current_object->saw_blade.sound_timer = 0x3C;
			sound_id = 8u;
			play_sound(sound_id, &ignored_3, &ignored_2);
		}
		if (current_object->screen_y >= 0x140)
			return;
		current_object->draw_depth = current_object->screen_y;
		queue_sprite(ignored_3);
		return;
	}
}

/* The blade's sparks: at the blade's screen position plus their sprite offsets, animated, drawn at the
   blade's draw_depth + 1 while screen_y is under 0x168 and the saw's base_speed is not 0. */
void saw_sparks_update(void)
{
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	struct object *object = NULL, *ignored_object = NULL;

	object = object_parent(current_object);
	current_object->screen_x = object->screen_x;
	current_object->screen_y = object->screen_y;
	current_object->screen_x += current_object->sprite_offset_x;
	current_object->screen_y += current_object->sprite_offset_y;
	animate(&ignored, &ignored_2, &ignored_3);
	if (current_object->screen_y < 0x168)
	{
		object = object_parent(current_object);
		if ((uint16_t)object_parent(object)->rising_saw.base_speed != 0u)
		{
			depth = (uint16_t)(object->draw_depth + 1u);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
	}
}

/* A piece of shaft left under the blade: steps saw_shaft_animation each time its parent (the blade)
   rises 5 more, until the animation wraps (drawn at depth 0xFFE9), then stays, drawn at depth 0xFFF7,
   until off screen. */
void saw_shaft_update(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, off_screen = 0, wrapped = 0;

	switch (current_object->saw_shaft_update.state)
	{
	case 0:
	case 2:
		if ((int16_t)(current_object->saw_shaft_update.next_step_z - object_parent(current_object)->z_int) >= 5)
		{
			current_object->saw_shaft_update.next_step_z -= 5u;
			wrapped = 0u;
			animate_step(&ignored, &wrapped, &ignored_2);
			if (wrapped != 0u)
				current_object->saw_shaft_update.state++;
		}
		update_screen_position(&ignored_3, &ignored);
		depth = 0xFFE9u;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 1:
		off_screen = is_off_screen();
		if (off_screen == 0u)
		{
			update_screen_position(&ignored_3, &ignored);
			depth = 0xFFF7u;
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		delete_current_object();
		return;
	}
}

/* Places the grate steps' builder at x -0x3BD, y 0x4F4, z 8 (row_projected_x/y from there), finds its
   floor, sets rows_left 0xF and clears rising_saws (rising_saws[0], rising_saw_1 and rising_saw_2);
   build_grate_steps runs it. */
void grate_steps_init(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	current_object->x = -0x3BD0000;
	current_object->y = 0x4F40000;
	current_object->z = 0x80000;
	project_object(&ignored, &ignored_2);
	current_object->grate_steps.row_projected_x = current_object->projected_x;
	current_object->spawn_arg_2 = 0u;
	current_object->grate_steps.row_projected_y = current_object->projected_y;
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	current_object->grate_steps.rows_left = 0xF;
	game->rising_saws[0] = 0xFFFFu;
	game->rising_saw_1 = 0xFFFFu;
	game->rising_saw_2 = 0xFFFFu;
	object_set_handler(current_object, FUNCTION_build_grate_steps);
}

/* Builds the grating steps, one row a frame once 6 objects are free: three steps (frame 0x7FF0,
   grate_step_update) 0x35 apart in projected x, each with its column 0-2 in kind and cut_z 0x1E below
   it; each row 0x1E lower down the floor's slope. Deletes itself after 15 rows. */
void build_grate_steps(void)
{
	uint32_t ignored = 0, slope_shift = 0;
	struct object *object = NULL;
	uint8_t rows_to_build = 0;
	uint16_t rows_left = 0;

	if (game->free_object_stack < 6)
		return;
	game->grate_rows_to_build = 1;
	do
	{
		current_object->projected_y = current_object->build_grate_steps.row_projected_y;
		current_object->projected_x = (uint16_t)(current_object->build_grate_steps.row_projected_x >> 16u);
		game->grate_step_number = 0;
		do
		{
			allocate_object(&ignored, &object);
			object->sprite_flags = 0x1009u;
			object->sprite_frame = 0x7FF0u;
			object->sprite_palette = 0x11B0u;
			object->sprite_offset_x = 0;
			object->sprite_offset_y = 0;
			object->flags = 0u;
			object->screen_y = 0;
			object->kind = game->grate_step_number;
			object_set_handler(object, FUNCTION_grate_step_update);
			object_set_animation(object, grate_step_cut_animation_data);
			object->animation_frame = 0u;
			object->projected_x = current_object->projected_x;
			object->projected_y = current_object->projected_y;
			object->z = current_object->z;
			object->grate_step_update.cut_z = object->z_int;
			object->grate_step_update.copied_animation_speed = object->animation_speed;
			object->grate_step_update.copied_animation_timer = object->animation_timer;
			object->grate_step_update.cut_z += 0x1Eu;
			current_object->projected_x += 0x35u;
			current_object->projected_y -= 0x1A8000u;
			game->grate_step_number++;
		} while (game->grate_step_number < 3);
		slope_shift = FLOOR_ATTRIBUTE_RECORD(floor_types_ADDRESS + current_object->floor_attribute)->x_per_rise * 0x1Eu;
		current_object->build_grate_steps.row_projected_x += slope_shift;
		current_object->build_grate_steps.row_projected_y += slope_shift >> 1;
		current_object->z_int += 0x1Eu;
		rows_to_build = game->grate_rows_to_build;
		game->grate_rows_to_build = rows_to_build - 1u;
	} while ((int8_t)rows_to_build > 1);
	rows_left = current_object->build_grate_steps.rows_left;
	current_object->build_grate_steps.rows_left = rows_left - 1u;
	if ((int16_t)rows_left > 1)
		return;
	delete_current_object();
}

/* A grating step: once the top of the saw of its column (rising_saws[kind], 0x20 above its z) reaches
   cut_z it is cut: cut_z climbs 7 a frame with grate_step_cut_animation, debris and sound 0x28 while
   within 0x20 of the saw's top. Drawn at depth 0xFFF8 unless above the screen; deleted below it. */
void grate_step_update(void)
{
	uint8_t sound_id = 0;
	uint16_t cut_gap = 0;
	uint32_t at_last_step = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	struct object *object = NULL, *ignored_object = NULL;
	uint16_t cut_z = 0, saw_top_z = 0;

	if (current_object->screen_y >= 0x118)
	{
		delete_current_object();
		return;
	}
	if ((int8_t)current_object->animation_frame >= 0)
	{
		object = object_from_link(game->rising_saws[current_object->kind]);
		if ((int16_t)address_of(object) >= 0)
		{
			cut_z = current_object->grate_step_update.cut_z;
			saw_top_z = object->z_int - 0x20u;
			cut_gap = (uint16_t)(saw_top_z - cut_z);
			if ((int16_t)cut_z < (int16_t)saw_top_z)
			{
				update_screen_position(&ignored_4, &ignored);
				if (current_object->screen_y < -0x38)
					return;
				depth = 0xFFF8u;
				queue_sprite_at_depth(&ignored_object, &depth);
				return;
			}
			if ((int16_t)cut_gap >= -0x20)
			{
				spawn_grate_step_debris();
				sound_id = 0x28u;
				play_sound(sound_id, &ignored, &ignored_2);
			}
			current_object->grate_step_update.cut_z -= 7u;
			at_last_step = 0u;
			animate_step(&ignored, &ignored_3, &at_last_step);
			if ((uint8_t)at_last_step != 0u)
				current_object->animation_frame = 0xFFu;
		}
	}
	update_screen_position(&ignored_4, &ignored);
	if (current_object->screen_y < -0x38)
		return;
	depth = 0xFFF8u;
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Spawns a grate step's debris when enough objects are free: the pieces of grate_step_debris (its first
   word the count), each at the step's projected position plus the record's offsets and at cut_z, with
   the record's speeds plus a random part and its animation (grate_step_debris_fly). */
void spawn_grate_step_debris(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, random_value = 0;
	const struct grate_debris_piece *record = NULL, *record_2 = NULL;
	const struct grate_step_debris_list *step_list = NULL;
	struct object *object = NULL;
	uint32_t saved_record = 0;
	uint16_t debris_left = 0;

	step_list = grate_step_debris_data;
	if (game->free_object_stack < (int16_t)grate_step_debris)
		return;
	game->grate_debris_left = step_list->count;
	game->grate_debris_record = address_of(step_list) + 2u;
	do
	{
		allocate_object(&ignored, &object);
		object->sprite_flags = 0x1000u;
		object->sprite_palette = 0x11C0u;
		object->flags = 0u;
		object->sprite_offset_x = 0;
		object->sprite_offset_y = 0;
		object_set_handler(object, FUNCTION_grate_step_debris_fly);
		object->grate_step_debris_view.fixed_projected_x = (object->grate_step_debris_view.fixed_projected_x & 0xFFFFu) | ((current_object->projected_x & 0xFFFFu) << 16u);
		object->grate_step_debris_view.projected_x_fraction = 0u;
		object->projected_y = current_object->projected_y;
		object->z_int = current_object->spawn_grate_step_debris.cut_z;
		object->z_fraction = 0u;
		record = rom_pointer(game->grate_debris_record);
		object->grate_step_debris_view.fixed_projected_x = (object->grate_step_debris_view.fixed_projected_x & 0xFFFFu) | (((uint16_t)(object->grate_step_debris_view.fixed_projected_x >> 16u) + record->dx & 0xFFFFu) << 16u);
		object->projected_y_int += record->dy;
		object->speed_x = (uint32_t)record->speed_x << 8;
		object->speed_z = (uint32_t)record->speed_z << 8;
		saved_record = address_of(&record->animation);
		next_random(&random_value, &ignored_2, &ignored_3);
		record_2 = rom_pointer(saved_record - 8u);
		object->speed_x += (int16_t)random_value;
		random_value = (int32_t)random_value >> 16;
		object->speed_z += random_value;
		object->animation = record_2->animation + grate_step_debris_animations_ADDRESS;
		object->animation_frame = 0xFFu;
		object->animation_speed = 3u;
		object->animation_timer = 0;
		game->grate_debris_record = address_of(&record_2->animation) + 2u;
		debris_left = game->grate_debris_left;
		game->grate_debris_left = debris_left - 1u;
	} while ((int16_t)debris_left > 1);
}

/* A piece of grate step debris: falls (gravity 0x6000), moves speed_x in projected x, animates at depth
   0xE0 and is deleted off screen. */
void grate_step_debris_fly(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, off_screen = 0;

	current_object->speed_z += 0x6000u;
	current_object->z += current_object->speed_z;
	current_object->grate_step_debris_view.fixed_projected_x += current_object->speed_x;
	current_object->projected_x = (uint16_t)(current_object->grate_step_debris_view.fixed_projected_x >> 16u);
	update_screen_position(&ignored, &ignored_2);
	off_screen = is_off_screen();
	if (off_screen == 0u)
	{
		animate(&ignored_2, &ignored_3, &ignored_4);
		depth = 0xE0u;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	delete_current_object();
}

/* Waits like rising_saw_init (scroll_position 0x3780 or biting_head_done), then builds the base of the
   saw's shaft: three pieces (0x7FE8, 0x7FB8, then 0x7FE8 with sprite_flags 0x80) from 0x3A above its
   floor, each 0x1D lower down the floor's slope (saw_shaft_base_draw); then deletes itself. */
void build_saw_shaft_base(void)
{
	uint16_t piece_frame = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, slope_shift = 0;
	struct object *object = NULL;

	object_set_handler(current_object, FUNCTION_build_saw_shaft_base);
	if (game->scroll_position < 0x3780u && game->biting_head_done == 0u)
		return;
	current_object->flags = 0u;
	{
		uint32_t result_object = address_of(object);
		find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &result_object);
		object = pointer_if_any(result_object);
	}
	current_object->z = current_object->floor_z;
	current_object->z_int -= 0x3Au;
	project_object(&ignored, &ignored_2);
	current_object->build_saw_shaft_base.fixed_projected_x = (current_object->build_saw_shaft_base.fixed_projected_x & 0xFFFFu) | ((current_object->projected_x & 0xFFFFu) << 16u);
	current_object->build_saw_shaft_base.projected_x_fraction = 0u;
	game->saw_shaft_part = 0;
	do
	{
		allocate_object(&ignored, &object);
		object->sprite_flags = 0x1004u;
		object->sprite_palette = 0x11A0u;
		object->sprite_offset_x = 0;
		object->sprite_offset_y = 0;
		object->flags = 0u;
		object->saw_shaft_base_draw.state = 1u;
		object_set_handler(object, FUNCTION_saw_shaft_base_draw);
		piece_frame = 0x7FB8u;
		if ((uint16_t)game->saw_shaft_part == 0u)
			piece_frame = 0x7FE8u;
		else if ((uint16_t)game->saw_shaft_part == 2u)
		{
			object->sprite_flags |= 0x80u;
			piece_frame = 0x7FE8u;
		}
		object->sprite_frame = piece_frame;
		object->projected_x = (uint16_t)(current_object->build_saw_shaft_base.fixed_projected_x >> 16u);
		object->projected_y = current_object->projected_y;
		object->z = current_object->z;
		current_object->z_int += 0x1Du;
		slope_shift = FLOOR_ATTRIBUTE_RECORD(floor_types_ADDRESS + current_object->floor_attribute)->x_per_rise * 0x1Du;
		current_object->build_saw_shaft_base.fixed_projected_x += slope_shift;
		current_object->projected_y += slope_shift >> 1;
		game->saw_shaft_part++;
	} while (game->saw_shaft_part < 3);
	delete_current_object();
}

/* Draws a piece of the shaft base at depth 0xFFF7 until it has left the screen (check_left_screen), then
   deletes it. */
void saw_shaft_base_draw(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, off_screen = 0;

	update_screen_position(&ignored, &ignored_2);
	off_screen = check_left_screen();
	if (off_screen == 0u)
	{
		depth = 0xFFF7u;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	delete_current_object();
}
