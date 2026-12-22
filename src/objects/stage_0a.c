/**
 *    Name:        objects/stage_0a.c
 *    Description: stage A's objects, the sand: the cactus, the centipede, the wall pieces, the shaking blocks, the sand rock, the sand arch, the stepped wall, the tornado and the whirlwinds it throws, quicksand, sinkholes, the collapsing sand blocks
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Object type 19: a cactus (sprite 0x77D8, palette 0x9070), flipped (sprite_flags 0x40) when spawn_arg_1
   is set, with a small shadow part (sprite 0x5D80, scale 0x60); then cactus_update. */
void cactus_init(void)
{
	current_object->sprite_frame = 0x77D8u;
	current_object->sprite_palette = 0x9070u;
	object_set_handler(current_object, FUNCTION_cactus_update);
	if (current_object->spawn_arg_1 != 0u)
		current_object->sprite_flags |= 0x40u;
	current_object = object_child(current_object);
	current_object->sprite_frame = 0x5D80u;
	current_object->sprite_palette = 0x87A0u;
	current_object->sprite_scale = 0x60u;
}

/* Rests on its floor until the tornado (tornado_object) comes within 0x60; then, as sprite 0x77E0, it
   spirals up (angle - 0x10, spiral_speed + 0x18 and speed_z 0xC00 more upward each frame) until removed
   off screen. Drawn with its shadow. The z_int - 3 after fall_to_floor is never reached: its distance
   test has already failed. */
void cactus_update(void)
{
	uint8_t bucket = 0;
	uint32_t deleted = 0, direction = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, speed_x = 0, speed_y = 0, spin_speed = 0;

	move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted == 1u)
		return;
	if (current_object->cactus.lifted != 0u)
	{
		current_object->cactus.angle -= 0x10u;
		current_object->cactus.angle &= 0x3FFu;
		current_object->cactus.spiral_speed += 0x18u;
		direction = current_object->cactus.angle;
		spin_speed = current_object->cactus.spiral_speed;
		direction_to_speed(spin_speed, &direction, &speed_x, &speed_y);
		current_object->speed_x = speed_x;
		current_object->speed_y = speed_y;
		current_object->speed_z -= 0xC00u;
		queue_sprite_at_floor();
		current_object = object_child(current_object);
		bucket = place_sprite_at_cursor_floor();
		queue_sprite_in_bucket(bucket);
		return;
	}
	r14 = game->tornado_object;
	distance_to_object(r14 != 0u ? pointer_if_any(r14) : &(struct object){ .projected_x = -29984, .projected_y_int = -1887 });
	if (game->nearest_player_distance <= 0x60)
	{
		current_object->cactus.lifted = 1u;
		current_object->sprite_frame = 0x77E0u;
		current_object->speed_z = -0xC001;
		current_object->cactus.angle -= 0x10u;
		current_object->cactus.angle &= 0x3FFu;
		current_object->cactus.spiral_speed += 0x18u;
		direction = current_object->cactus.angle;
		spin_speed = current_object->cactus.spiral_speed;
		direction_to_speed(spin_speed, &direction, &speed_x, &speed_y);
		current_object->speed_x = speed_x;
		current_object->speed_y = speed_y;
		current_object->speed_z -= 0xC00u;
		queue_sprite_at_floor();
		current_object = object_child(current_object);
		bucket = place_sprite_at_cursor_floor();
		queue_sprite_in_bucket(bucket);
		return;
	}
	fall_to_floor(&ignored, &ignored_5, &ignored_2);
	if (game->nearest_player_distance > 0x60 || (uint16_t)current_object->floor_z_int != (uint16_t)current_object->z_int)
	{
		queue_sprite_at_floor();
		current_object = object_child(current_object);
		bucket = place_sprite_at_cursor_floor();
		queue_sprite_in_bucket(bucket);
		return;
	}
	current_object->z_int -= 3u;
	queue_sprite_at_floor();
	current_object = object_child(current_object);
	bucket = place_sprite_at_cursor_floor();
	queue_sprite_in_bucket(bucket);
}

/* Called by tornado_throw_whirlwinds: a 1-block whirlwind at the tornado's position (palette 0x90F0, box
   8, height 0x28, kind 0x1F), its spin_step the shared whirlwind_spin_step + 0xB (mod 0x40); handler
   whirlwind_aim. The self_copied_byte line copies a byte onto itself. */
uint32_t spawn_whirlwind(uint32_t spawned, uint32_t free_count, uint32_t whirlwind, uint32_t object)
{
	uint32_t ignored = 0;

	game->spawn_count = 1u;
	spawn_object_with_pieces(FUNCTION_SPAWNED_BY_spawn_whirlwind, &spawned, &ignored, &free_count, &whirlwind, &object);
	if ((uint8_t)spawned != 0u)
	{
		current_object = pointer_if_any(whirlwind);
		copy_position_to(pointer_if_any(whirlwind));
		game->whirlwind_spin_step += 0xBu;
		game->whirlwind_spin_step &= 0x3Fu;
		current_object->sprite_palette = 0x90F0u;
		current_object->whirlwind.spin_step = game->whirlwind_spin_step;
		current_object->whirlwind.self_copied_byte = current_object->whirlwind.self_copied_byte;
		current_object->hitbox_size_x = 8u;
		current_object->hitbox_height = 0x28u;
		current_object->kind = 0x1Fu;
		object_set_handler(current_object, FUNCTION_whirlwind_aim);
	}
	return object;
}

/* face_nearest_player, then heads for the farthest player (each distance_to_player raised by 1 first) at
   speed 3 x nearest_player_distance, for 0xF0 frames of whirlwind_move, starting now. When player 3 is
   the farthest it takes direction_to_player_2. */
void whirlwind_aim(void)
{
	uint16_t farthest_distance = 0;

	face_nearest_player(0u, 0u);
	game->distance_to_player_1++;
	game->distance_to_player_2++;
	game->distance_to_player_3++;
	farthest_distance = (uint16_t)game->distance_to_player_1;
	current_object->direction = game->direction_to_player_1;
	if ((int16_t)farthest_distance < game->distance_to_player_2)
	{
		farthest_distance = (uint16_t)(game->distance_to_player_2 + 1u);
		current_object->direction = game->direction_to_player_2;
	}
	if ((int16_t)farthest_distance < game->distance_to_player_3)
		current_object->direction = game->direction_to_player_2;
	current_object->speed = (uint16_t)game->nearest_player_distance * 3u;
	current_object->whirlwind.timer = 0xF0;
	object_set_handler(current_object, FUNCTION_whirlwind_move);
	whirlwind_move();
}

/* For whirlwind.timer frames, or until touched: moves along its direction at its speed plus a circle of
   speed 0x100 (spin_angle + spin_step a frame), cycling the four whirlwind_sprites, touchable; removed
   off screen. Then whirlwind_vanish. */
void whirlwind_move(void)
{
	uint32_t aim_speed = 0, deleted = 0, direction = 0, frame_index = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, speed = 0, speed_x = 0, speed_y = 0, spin_angle = 0;

	if (current_object->whirlwind.timer <= 0)
	{
		current_object->speed_x = 0;
		current_object->speed_y = 0;
		current_object->whirlwind.frame_index = 0;
		object_set_handler(current_object, FUNCTION_whirlwind_vanish);
		whirlwind_vanish();
		return;
	}
	current_object->whirlwind.timer--;
	if ((current_object->flags & 4u) != 0u)
	{
		current_object->speed_x = 0;
		current_object->speed_y = 0;
		current_object->whirlwind.frame_index = 0;
		object_set_handler(current_object, FUNCTION_whirlwind_vanish);
		whirlwind_vanish();
		return;
	}
	move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted != 1u)
	{
		spin_angle = (current_object->whirlwind.spin_angle + current_object->whirlwind.spin_step) & 0x3FFu;
		current_object->whirlwind.spin_angle = spin_angle;
		speed = 0x100u;
		direction_to_speed(speed, &spin_angle, &speed_x, &speed_y);
		current_object->speed_x = speed_x;
		current_object->speed_y = speed_y;
		direction = current_object->direction;
		aim_speed = current_object->speed;
		direction_to_speed(aim_speed, &direction, &speed_x, &speed_y);
		current_object->speed_x += speed_x;
		current_object->speed_y += speed_y;
		frame_index = (uint8_t)current_object->whirlwind.frame_index;
		frame_index = (uint8_t)(frame_index + 1u);
		frame_index = frame_index & 3u;
		current_object->whirlwind.frame_index = frame_index;
		current_object->sprite_frame = whirlwind_sprites[frame_index];
		queue_sprite(aim_speed);
		add_to_touchable_list(frame_index);
	}
}

/* Every other frame shows the next of the eight whirlwind_vanish_sprites, then deletes itself; still
   drawn and touchable meanwhile. */
void whirlwind_vanish(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t odd_frame = 0;

	move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
	current_object->whirlwind.timer++;
	odd_frame = current_object->whirlwind.timer & 1u;
	current_object->whirlwind.timer = odd_frame;
	if (odd_frame == 0u)
	{
		current_object->sprite_frame = whirlwind_vanish_sprites[(uint8_t)current_object->whirlwind.frame_index];
		current_object->whirlwind.frame_index++;
		if (current_object->whirlwind.frame_index > 7)
		{
			delete_object_and_children(&ignored, &ignored_2, &ignored_3);
			return;
		}
	}
	queue_sprite(0u);
	add_to_touchable_list(ignored);
}

/* Object type 20: the centipede's head (sprite 0x7940, kind 0x24, height 0x32, centipede_chase) and ten
   2-part pieces at its position that wait 5, 0xA ... 0x32 frames (path_index) before they follow: nine
   segments (0x7980, centipede_segment_wait) and the tail (0x7A08, centipede_tail_wait, segment_ahead the
   last segment). All have shadows. */
void centipede_init(void)
{
	uint16_t follow_delay = 0;
	uint32_t block = 0, free_count = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL, *previous_segment = NULL;

	current_object->hitbox_size_x = 0x10u;
	current_object->hitbox_height = 0x32u;
	current_object->kind = 0x24u;
	current_object->sprite_frame = 0x7940u;
	current_object->sprite_palette = 0x9270u;
	current_object = object_child(current_object);
	current_object->sprite_frame = 0x5D80u;
	current_object->sprite_palette = 0x87A0u;
	r14 = 0xAu;
	follow_delay = 0u;
	do
	{
		previous_segment = current_object;
		game->spawn_count = 2u;
		{
			uint32_t result_object = address_of(object);
			spawn_object_with_pieces(FUNCTION_SPAWNED_BY_centipede_init, &ignored, &ignored_2, &free_count, &result_object, &block);
			object = pointer_if_any(result_object);
		}
		copy_position_to(object);
		object->sprite_frame = 0x7980u;
		object->sprite_palette = 0x9270u;
		object_set_handler(object, FUNCTION_centipede_segment_wait);
		follow_delay += 5u;
		object->centipede_segment.path_index = follow_delay;
		current_object = object;
		object = object_child(object);
		object->sprite_frame = 0x5D80u;
		object->sprite_palette = 0x87A0u;
		object->sprite_scale = 0xA0u;
		r14--;
	} while (r14 != 0u);
	current_object->centipede_tail.segment_ahead = address_of(previous_segment);
	current_object->sprite_scale = 0x100u;
	current_object->sprite_frame = 0x7A08u;
	current_object->sprite_palette = 0x9270u;
	object_set_handler(current_object, FUNCTION_centipede_tail_wait);
	current_object = object_cursor;
	object_set_handler(current_object, FUNCTION_centipede_chase);
	game->centipede_command = 0u;
	add_to_rider_list();
}

/* The centipede's head: until scroll_position passes spawn_arg_1, centipede_command 0 and centipede_move
   (touchable and aiming with face_nearest_player only while not falling). With no active players it
   holds its last path point and centipede_command 1 holds the body. Then centipede_leave. Its anchor_y
   stores are never read. */
void centipede_chase(void)
{
	uint32_t cursor = 0, block_offset = 0, path_cursor_2 = 0, screen_y = 0, slope_height = 0;
	struct centipede_path_point *path_cursor = NULL;
	uint32_t path_write_index = 0;

	move_object_projected(&screen_y, &block_offset, &slope_height, &cursor);
	if (game->scroll_position <= current_object->spawn_arg_1)
	{
		if ((int8_t)game->active_player_count > 0)
		{
			game->nearest_player_distance = 0;
			game->centipede_command = 0u;
			if (current_object->speed_z <= 0)
			{
				screen_y = add_to_touchable_list(screen_y);
				face_nearest_player(screen_y, slope_height);
				if (game->nearest_player_floor_z >= 0x800)
				{
					current_object->anchor_y = 0;
					r14 = centipede_move(cursor);
					return;
				}
			}
			r14 = centipede_move(cursor);
			return;
		}
		path_write_index = (uint8_t)current_object->centipede.path_write_index;
		path_cursor = pointer_if_any(path_write_index - 1u);
		if (path_write_index == 0u)
			path_cursor = pointer_to(0x32u);
		path_cursor = pointer_to(address_of(path_cursor) * 4u + centipede_path_ADDRESS);
		current_object->projected_x = path_cursor->projected_x;
		current_object->projected_y_int = path_cursor->projected_y;
		path_cursor_2 = (uint8_t)current_object->centipede.path_write_index * 4u + centipede_path_ADDRESS;
		CENTIPEDE_PATH_POINT(path_cursor_2)->projected_x = current_object->projected_x;
		path_cursor_2 += 2u;
		CENTIPEDE_PATH_POINT(path_cursor_2 - 0x2u)->projected_y = current_object->projected_y_int;
		current_object->speed_x = 0;
		current_object->speed_y = 0;
		current_object->anchor_y = 0x280;
		game->centipede_command = 1u;
		path_cursor_2 += 2u;
		centipede_hop(&path_cursor_2, &block_offset);
		if (current_object->centipede.hop_timer == 0x5Au)
			spawn_centipede_sand_puff(path_cursor_2, block_offset, slope_height, cursor);
		draw_centipede_piece();
		return;
	}
	object_set_handler(current_object, FUNCTION_centipede_leave);
	game->nearest_player_distance = 0;
	game->centipede_command = 0u;
	if (current_object->speed_z <= 0)
	{
		screen_y = add_to_touchable_list(screen_y);
		face_nearest_player(screen_y, slope_height);
		if (game->nearest_player_floor_z >= 0x800)
		{
			current_object->anchor_y = 0;
			r14 = centipede_move(cursor);
			return;
		}
	}
	r14 = centipede_move(cursor);
}

/* The head once scroll_position has passed spawn_arg_1: heads along spawn_arg_2 with centipede_move at
   the speed of a player 0x1F away (nearest_player_distance forced); centipede_command 0, and 9 once it
   is removed off screen, which removes the body. */
void centipede_leave(void)
{
	uint32_t cursor = 0, deleted = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	move_object_projected(&ignored, &ignored_2, &ignored_3, &cursor);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted == 1u)
	{
		game->centipede_command = 9u;
		return;
	}
	game->centipede_command = 0u;
	current_object->direction = current_object->spawn_arg_2;
	game->nearest_player_distance = 0x1F;
	game->nearest_player_dx = 0;
	r14 = centipede_move(cursor);
}

/* The head's step: sprite centipede_head_frames[(direction / 0x92 + 1) & 7]; speed
   ((nearest_player_distance x 2) & 0x3FF) + 0x100, twice that along direction plus once along
   wobble_angle (- 0x10 a frame), so it weaves. Unless centipede_command is 1 it writes its projected x/y
   to centipede_path. Then hop, sand puff, draw. */
uint32_t centipede_move(uint32_t block)
{
	uint16_t saved_direction = 0;
	uint32_t angle_or_path_cursor = 0, chase = 0, chase_speed = 0, direction = 0, head_frame = 0, speed = 0, speed_x = 0, speed_y = 0, wobble_speed_x = 0, wobble_speed_y = 0;

	head_frame = current_object->direction;
	saved_direction = (uint16_t)head_frame;
	head_frame = (uint16_t)((int16_t)head_frame / 0x92);
	head_frame = (uint16_t)(head_frame + 1u);
	current_object->sprite_frame = centipede_head_frames[head_frame & 7u];
	direction = saved_direction;
	chase_speed = (uint16_t)game->nearest_player_distance * 2u;
	chase_speed = chase_speed & ~0xFC00u;
	chase_speed = (chase_speed & ~0xFFFFu) | (uint16_t)(chase_speed + 0x100u);
	chase = chase_speed;
	chase_speed = chase_speed * 2u;
	direction_to_speed(chase_speed, &direction, &speed_x, &speed_y);
	current_object->speed_x = speed_x;
	current_object->speed_y = speed_y;
	current_object->centipede.wobble_angle -= 0x10u;
	current_object->centipede.wobble_angle &= 0x3FFu;
	angle_or_path_cursor = current_object->centipede.wobble_angle;
	speed = chase;
	direction_to_speed(speed, &angle_or_path_cursor, &wobble_speed_x, &wobble_speed_y);
	current_object->speed_x += wobble_speed_x;
	current_object->speed_y += wobble_speed_y;
	if (game->centipede_command != 1u)
	{
		angle_or_path_cursor = (uint8_t)current_object->centipede.path_write_index * 4u + centipede_path_ADDRESS;
		CENTIPEDE_PATH_POINT(angle_or_path_cursor)->projected_x = current_object->projected_x;
		angle_or_path_cursor += 2u;
		CENTIPEDE_PATH_POINT(angle_or_path_cursor - 0x2u)->projected_y = current_object->projected_y_int;
		current_object->centipede.path_write_index++;
		angle_or_path_cursor += 2u;
		if (current_object->centipede.path_write_index > 0x32)
			current_object->centipede.path_write_index = 0;
	}
	centipede_hop(&angle_or_path_cursor, &wobble_speed_x);
	if (current_object->centipede.hop_timer == 0x5Au)
		spawn_centipede_sand_puff(angle_or_path_cursor, wobble_speed_x, wobble_speed_y, block);
	draw_centipede_piece();
	return chase;
}

/* A body segment's start: counts its delay in path_index down while hopping in place, then
   centipede_segment_follow. */
void centipede_segment_wait(void)
{
	uint32_t height = 0, z = 0;

	current_object->centipede_segment.path_index--;
	if (current_object->centipede_segment.path_index <= 0)
	{
		object_set_handler(current_object, FUNCTION_centipede_segment_follow);
		centipede_segment_follow();
		return;
	}
	centipede_hop(&height, &z);
	if (current_object->centipede_segment.hop_timer == 0x5Au)
		spawn_centipede_sand_puff(height, z, 0u, 0u);
	draw_centipede_piece();
}

/* A body segment: removed with its shadow when centipede_command is 9; otherwise takes the next
   centipede_path point (centipede_follow_path) unless centipede_command is 1, then hops (a sand puff on
   landing) and is drawn like the head. */
void centipede_segment_follow(void)
{
	uint32_t cursor = 0, block_offset = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, path_cursor = 0, slope_height = 0;

	move_object_projected(&path_cursor, &block_offset, &slope_height, &cursor);
	if (game->centipede_command == 9u)
	{
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		return;
	}
	if (game->centipede_command != 1u)
		path_cursor = centipede_follow_path();
	centipede_hop(&path_cursor, &block_offset);
	if (current_object->centipede_segment.hop_timer == 0x5Au)
		spawn_centipede_sand_puff(path_cursor, block_offset, slope_height, cursor);
	draw_centipede_piece();
}

/* The tail's start: counts its delay in path_index (0x32 frames) down while hopping in place, then
   centipede_tail_follow. */
void centipede_tail_wait(void)
{
	uint32_t height = 0, z = 0;

	current_object->centipede_tail.path_index--;
	if (current_object->centipede_tail.path_index <= 0)
	{
		object_set_handler(current_object, FUNCTION_centipede_tail_follow);
		centipede_tail_follow();
		return;
	}
	centipede_hop(&height, &z);
	if (current_object->centipede_tail.hop_timer == 0x5Au)
		spawn_centipede_sand_puff(height, z, 0u, 0u);
	draw_centipede_piece();
}

/* The tail: centipede_segment_follow, and while following it turns toward segment_ahead
   (direction_to_object) for its sprite, centipede_tail_frames[(direction / 0x92 + 5) & 7]. */
void centipede_tail_follow(void)
{
	uint32_t cursor = 0, block_offset = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, octant = 0, path_cursor = 0, tail_frame = 0;

	move_object_projected(&path_cursor, &block_offset, &octant, &cursor);
	if (game->centipede_command == 9u)
	{
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		return;
	}
	if (game->centipede_command != 1u)
	{
		r14 = current_object->centipede_tail.segment_ahead;
		octant = direction_to_object(pointer_if_any(r14));
		tail_frame = current_object->direction;
		tail_frame = (uint16_t)((int16_t)tail_frame / 0x92);
		tail_frame = (uint16_t)(tail_frame + 1u);
		tail_frame = (uint16_t)(tail_frame + 4u);
		current_object->sprite_frame = centipede_tail_frames[tail_frame & 7u];
		path_cursor = centipede_follow_path();
	}
	centipede_hop(&path_cursor, &block_offset);
	if (current_object->centipede_tail.hop_timer == 0x5Au)
		spawn_centipede_sand_puff(path_cursor, block_offset, octant, cursor);
	draw_centipede_piece();
}

/* Puts the piece at centipede_path[path_index] (projected_x and the whole of projected_y), then
   path_index steps on, back to 0 after 0x32. Hands back the address after that entry. */
uint8_t centipede_follow_path(void)
{
	struct centipede_path_point *path_cursor = NULL;

	path_cursor = pointer_if_any((uint16_t)current_object->centipede_follow_path.path_index * 4u + centipede_path_ADDRESS);
	current_object->projected_x = path_cursor->projected_x;
	current_object->projected_y_int = path_cursor->projected_y;
	current_object->centipede_follow_path.path_index++;
	path_cursor++;
	if (current_object->centipede_follow_path.path_index > 0x32)
		current_object->centipede_follow_path.path_index = 0;
	return address_of(path_cursor);
}

/* The hop of a centipede piece: while hop_timer runs it counts down with speed_z 0x600 more upward each
   frame; at 0 the piece falls (fall_to_floor with 0x4000 of its gravity taken back) and, once z (all 32
   bits) is 8 or more, hop_timer restarts at 0x5A with speed_z 0. Hands back fall_to_floor's height and
   z. */
void centipede_hop(uint32_t *p_height, uint32_t *p_z)
{
	uint32_t ignored = 0;

	if (current_object->centipede.hop_timer == 0u)
	{
		fall_to_floor(p_height, &ignored, p_z);
		current_object->speed_z -= 0x4000u;
		if (current_object->z >= 8)
		{
			current_object->speed_z = 0;
			current_object->centipede.hop_timer = 0x5Au;
		}
	}
	else
	{
		current_object->centipede.hop_timer--;
		current_object->speed_z -= 0x600u;
	}
}

/* Draws a centipede piece sorted by the floor point under it (queue_sprite_at_floor), puts it in the
   rider list, and draws its shadow part at its floor at depth screen_y - 0xA. */
void draw_centipede_piece(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0;

	queue_sprite_at_floor();
	add_to_rider_list();
	current_object = object_child(current_object);
	place_sprite_at_cursor_floor();
	depth = (uint16_t)(current_object->screen_y - 0xAu);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* On the frame a centipede piece lands: a 1-block sand puff at its position, 6 lower (projected_y + 6):
   sprite 0x75A8, palette 0x1020, scale 0x180, lifetime 0x2D frames, handler sand_puff_start. */
void spawn_centipede_sand_puff(uint32_t spawned, uint32_t free_count, uint32_t puff, uint32_t block)
{
	uint32_t ignored = 0;
	struct object *object = NULL;

	game->spawn_count = 1u;
	{
		uint32_t result_object = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_spawn_centipede_sand_puff, &spawned, &ignored, &free_count, &result_object, &block);
		object = pointer_if_any(result_object);
	}
	if ((uint8_t)spawned == 0u)
		return;
	copy_position_to(object);
	object->projected_y_int += 6u;
	object->sand_puff.lifetime = 0x2Du;
	object->sprite_frame = 0x75A8u;
	object->sprite_palette = 0x1020u;
	object->sprite_scale = 0x180u;
	object_set_handler(object, FUNCTION_sand_puff_start);
}

/* unproject_object and the rider list, then sand_puff_animate from the next frame. */
void sand_puff_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	add_to_rider_list();
	object_set_handler(current_object, FUNCTION_sand_puff_animate);
}

/* Removed over a pit (floor_z_int 0x800 or more) or after its lifetime frames; meanwhile cycles the
   three sand_puff_frames every frame, drawn and in the rider list. */
void sand_puff_animate(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, next_frame = 0;
	uint16_t lifetime = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	if (current_object->floor_z_int >= 0x800)
	{
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		return;
	}
	lifetime = current_object->sand_puff.lifetime;
	current_object->sand_puff.lifetime = lifetime - 1u;
	if (lifetime == 0u)
	{
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		return;
	}
	next_frame = (uint16_t)current_object->sand_puff.frame_index;
	next_frame = (uint16_t)(next_frame + 1u);
	if ((int16_t)next_frame > 2)
		next_frame = 0u;
	current_object->sand_puff.frame_index = next_frame;
	current_object->sprite_frame = sand_puff_frames[next_frame];
	queue_sprite(0u);
	add_to_rider_list();
}

/* Object type 22: a piece of green stone wall, sprite wall_piece_frames[spawn_arg], palette 0x9080; a
   box from wall_piece_boxes[spawn_arg] and height 0x28 it never uses (wall_piece_draw joins no list);
   then wall_piece_draw. */
void wall_piece_init(void)
{
	uint32_t spawn_arg = 0;
	const struct hitbox_size_and_offset *box_record = NULL;

	spawn_arg = current_object->spawn_arg_1;
	current_object->sprite_frame = wall_piece_frames[spawn_arg];
	current_object->sprite_palette = 0x9080u;
	object_set_handler(current_object, FUNCTION_wall_piece_draw);
	current_object->flags |= 2u;
	current_object->hitbox_height = 0x28u;
	box_record = &wall_piece_boxes[(int32_t)spawn_arg];
	current_object->hitbox_size_x = box_record->size_x;
	current_object->hitbox_size_y = box_record->size_y;
	current_object->hitbox_offset_x = box_record->offset_x;
	current_object->hitbox_offset_y = box_record->offset_y;
}

/* Unprojects and is removed off screen; drawn at depth screen_y + 0x14 (at most 0xEE) while its screen_y
   is 0xE0 or less, lower down at its screen_y. */
void wall_piece_draw(void)
{
	struct object *ignored_object = NULL;
	uint32_t deleted = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted == 1u)
		return;
	depth = (uint16_t)current_object->screen_y;
	if (current_object->screen_y <= 0xE0)
	{
		depth = (uint16_t)(depth + 0x14u);
		if ((int16_t)depth > 0xEE)
			depth = 0xEEu;
	}
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Object type 23: palette 0x9050, a box from shaking_block_boxes[spawn_arg_1] it never uses, and one
   more part: sprite 0x7AA0 with spawn_arg_1 set, else its shadow strip 0x7570 (palette 0x1060); then
   shaking_block_animate (tried again next frame without a free part). */
void shaking_block_init(void)
{
	uint32_t ignored = 0, ignored_2 = 0, spawned = 0;
	const struct hitbox_size_and_offset *box_record = NULL;
	struct object *object = NULL;

	current_object->sprite_palette = 0x9050u;
	current_object->flags |= 2u;
	current_object->hitbox_height = 0x28u;
	box_record = &shaking_block_boxes[current_object->spawn_arg_1];
	current_object->hitbox_size_x = box_record->size_x;
	current_object->hitbox_size_y = box_record->size_y;
	current_object->hitbox_offset_x = box_record->offset_x;
	current_object->hitbox_offset_y = box_record->offset_y;
	game->spawn_count = 1u;
	{
		uint32_t result_object = address_of(object);
		add_pieces_to_current_object(&spawned, &ignored, &ignored_2, &result_object);
		object = pointer_if_any(result_object);
	}
	if (spawned == 0u)
		return;
	if (current_object->spawn_arg_1 != 0u)
	{
		object->sprite_frame = 0x7AA0u;
		object->sprite_palette = 0x9050u;
	}
	else
	{
		object->sprite_frame = 0x7570u;
		object->sprite_palette = 0x1060u;
	}
	object_set_handler(current_object, FUNCTION_shaking_block_animate);
}

/* Every 3 frames the next of its three shaking_block_frames (by spawn_arg_1); removed off screen. With
   spawn_arg_1 0 it is drawn under everything (bucket 0xFF) with its shadow part 0x10 left and 7 down
   from its floor point; with 1 on top of everything (bucket 0), its part at -0x28, +0x20. */
void shaking_block_animate(void)
{
	uint8_t bucket = 0;
	uint16_t offset_x = 0, offset_y = 0;
	uint32_t deleted = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t frame_timer = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted == 1u)
		return;
	frame_timer = current_object->shaking_block.frame_timer;
	current_object->shaking_block.frame_timer = frame_timer - 1u;
	if (frame_timer == 0u)
	{
		current_object->shaking_block.frame_timer = 2u;
		current_object->sprite_frame = shaking_block_frames[(uint8_t)current_object->shaking_block.frame_index + current_object->spawn_arg_1 * 3u];
		current_object->shaking_block.frame_index++;
		if (current_object->shaking_block.frame_index > 2)
			current_object->shaking_block.frame_index = 0;
	}
	if (current_object->spawn_arg_1 == 0u)
	{
		bucket = 0xFFu;
		queue_sprite_in_bucket(bucket);
		current_object = object_child(current_object);
		bucket = place_sprite_at_cursor_floor();
		current_object->screen_x -= 0x10u;
		current_object->screen_y += 7u;
		queue_sprite_in_bucket(bucket);
	}
	else
	{
		bucket = 0u;
		queue_sprite_in_bucket(bucket);
		current_object = object_child(current_object);
		offset_x = 0xFFD8u;
		offset_y = 0x20u;
		place_sprite_near_cursor(offset_x, offset_y);
		bucket = 0u;
		queue_sprite_in_bucket(bucket);
	}
}

/* Object type 24: a sandstone boulder (sprite 0x7BA8, palette 0x9010), box 0x22 x 0x21, height 0x20,
   kind 5, its part in the same palette; then sand_rock_update. */
void sand_rock_init(void)
{
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = 0x7BA8u;
	current_object->sprite_palette = 0x9010u;
	current_object->flags |= 2u;
	current_object->hitbox_size_x = 0x22u;
	current_object->hitbox_size_y = 0x21u;
	current_object->hitbox_offset_x = -0x21;
	current_object->hitbox_offset_y = 3;
	current_object->hitbox_height = 0x20u;
	current_object->kind = 5u;
	object_set_handler(current_object, FUNCTION_sand_rock_update);
	current_object = object_child(current_object);
	current_object->sprite_flags = 0u;
	current_object->sprite_palette = 0x9010u;
}

/* Falls to its floor; removed off screen. The first touch (flag 4) starts it crumbling
   (sand_rock_crumble), dropping its ring_count rings at angle spawn_arg_2 first when it has any; until
   then sand_rock_draw. */
void sand_rock_update(void)
{
	uint32_t slope_height = 0, cursor = 0, deleted = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, random_value = 0, ring = 0;

	unproject_object(&ignored, &ignored_2, &slope_height, &cursor);
	fall_to_floor(&ignored, &ignored_3, &ignored_2);
	delete_if_off_screen(&deleted, &ignored_2, &slope_height);
	if ((uint8_t)deleted == 1u)
		return;
	if (current_object->sand_rock.crumbling != 0u)
	{
		sand_rock_crumble();
		return;
	}
	if ((current_object->flags & 4u) == 0u)
	{
		sand_rock_draw();
		return;
	}
	current_object->sand_rock.crumbling = 1u;
	if (current_object->sand_rock.ring_count == 0u)
	{
		sand_rock_crumble();
		return;
	}
	game->released_ring_flip = 0u;
	game->rings_to_release = current_object->sand_rock.ring_count;
	game->released_ring_angle = current_object->spawn_arg_2;
	drop_rings(slope_height, &cursor, &r14, &random_value, &ring);
	sand_rock_draw();
}

/* Every second frame shows the next of the 0xE sand_rock_crumble_frames on the rock and the one after it
   on its part, still drawn; past the last the rock and its part are deleted. */
void sand_rock_crumble(void)
{
	uint32_t crumble_frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	current_object->sand_rock.frame_count++;
	if (current_object->sand_rock.frame_count <= 1)
	{
		sand_rock_draw();
		return;
	}
	if (current_object->sand_rock.crumble_frame <= 0xD)
	{
		crumble_frame = (uint8_t)current_object->sand_rock.crumble_frame;
		current_object->sprite_frame = sand_rock_crumble_frames[crumble_frame];
		current_object->sand_rock.frame_count = 0;
		current_object->sand_rock.crumble_frame++;
		crumble_frame++;
		if ((int8_t)crumble_frame > 0xD)
		{
			sand_rock_draw();
			return;
		}
		object_child(current_object)->sprite_frame = sand_rock_crumble_frames[crumble_frame];
		sand_rock_draw();
		return;
	}
	current_object->sand_rock.frame_count = 0;
	current_object->sand_rock.crumble_frame = 0;
	current_object->sand_rock.crumbling = 0u;
	current_object->sprite_frame = sand_rock_crumble_frames[(uint8_t)current_object->sand_rock.crumble_frame];
	delete_object_and_children(&ignored, &ignored_2, &ignored_3);
}

/* Drawn at depth screen_y + 0x14; touchable while crumble_frame is 0. */
void sand_rock_draw(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0, ignored = 0;

	depth = (uint16_t)(current_object->screen_y + 0x14u);
	queue_sprite_at_depth(&ignored_object, &depth);
	if ((uint8_t)current_object->sand_rock.crumble_frame == 0u)
		add_to_touchable_list(ignored);
}

/* Unused: puts the rock's part at the rock's screen position and draws it at depth screen_y + 0x1F. */
void sand_rock_draw_piece(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0;

	current_object = object_child(object_cursor);
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	depth = (uint16_t)(current_object->screen_y + 0x1Fu);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Object type 41: a row of sand balls, direction row_direction x 0x40; ball_count 2-part balls at its
   position (sprite 0xA1C0, palette 0x9200, box 0x10, height 0x10, kind 0x24, with shadows), their
   row_position 6, 0xC, 0x12 ... and bob_phase spread by spawn_arg_2 / (ball_count + 1); then
   sand_arch_update. */
void sand_arch_init(void)
{
	uint16_t ball_phase = 0, phase_spacing = 0;
	uint32_t balls_left = 0, block = 0, free_count = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL, *object_2 = NULL;

	current_object->direction = current_object->sand_arch.row_direction * 0x40u;
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = 0xA1C0u;
	current_object->sprite_palette = 0x9200u;
	object_set_handler(current_object, FUNCTION_sand_arch_update);
	current_object = object_child(current_object);
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = 0xA1C0u;
	current_object->sprite_palette = 0x87A0u;
	object = current_object;
	balls_left = (uint8_t)object_cursor->sand_arch.ball_count;
	current_player = pointer_to(LINKED(address_of(current_player), 6u));
	ball_phase = 0u;
	phase_spacing = divide_s16(object_cursor->spawn_arg_2, (uint16_t)(balls_left + 1u));
	do
	{
		game->spawn_count = 2u;
		{
			uint32_t result_object = address_of(object_2);
			spawn_object_with_pieces(FUNCTION_SPAWNED_BY_sand_arch_init, &ignored, &ignored_2, &free_count, &result_object, &block);
			object_2 = pointer_if_any(result_object);
		}
		object_set_child(object, object_2);
		copy_position_to(object_2);
		object_2->sprite_flags = 0u;
		object_2->sprite_frame = 0xA1C0u;
		object_2->sprite_palette = 0x9200u;
		object_2->direction = object_cursor->direction;
		object_2->hitbox_size_x = 0x10u;
		object_2->hitbox_height = 0x10u;
		object_2->kind = 0x24u;
		object_set_handler(object_2, FUNCTION_sand_arch_ball_init);
		ball_phase = (ball_phase - phase_spacing) & 0x3FFu;
		object_2->sand_arch.bob_phase = ball_phase;
		object_2->sand_arch.row_position = address_of(current_player);
		current_player = pointer_to(LINKED(address_of(current_player), (uint16_t)(address_of(current_player) + 6u)));
		object_2 = object_child(object_2);
		object_2->sprite_flags = 0u;
		object_2->sprite_frame = 0xA1C0u;
		object_2->sprite_palette = 0x87A0u;
		object = object_2;
		balls_left--;
	} while (balls_left != 0u);
}

/* The row's leader: its own sprite is never drawn, only its shadow part at its floor under everything;
   removed with its balls once balls_gone reaches ball_count. The is_on_screen toggle it keeps in
   row_position is never read. */
void sand_arch_update(void)
{
	uint8_t bucket = 0, on_screen = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	on_screen = is_on_screen();
	current_object->sand_arch.row_position += on_screen;
	current_object->sand_arch.row_position &= 1u;
	if (current_object->sand_arch.balls_gone < current_object->sand_arch.ball_count)
	{
		current_object = object_child(current_object);
		bucket = place_sprite_at_cursor_floor();
		queue_sprite_in_bucket(bucket);
		current_object = object_cursor;
		return;
	}
	delete_object_and_children(&ignored, &ignored_2, &ignored_3);
}

/* Moves the ball once by 0x200 x row_position along its direction (each ball 0xC pixels further than the
   one before), then sand_arch_ball_delay. */
void sand_arch_ball_init(void)
{
	uint32_t ball_direction = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, speed = 0, speed_x = 0, speed_y = 0;

	ball_direction = current_object->direction;
	speed = 0x200u * current_object->sand_arch.row_position;
	direction_to_speed(speed, &ball_direction, &speed_x, &speed_y);
	current_object->speed_x = speed_x;
	current_object->speed_y = speed_y;
	move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	object_set_handler(current_object, FUNCTION_sand_arch_ball_delay);
	sand_arch_ball_delay();
}

/* In the rider list, not drawn: adds 2 to bob_phase until it passes 0x3FF (so the balls start one after
   another), then sand_arch_ball_move with the phase wrapped. */
void sand_arch_ball_delay(void)
{
	add_to_rider_list();
	current_object->sand_arch.bob_phase += 2u;
	if (current_object->sand_arch.bob_phase <= 0x3FF)
	{
		sand_arch_ball_gone();
		return;
	}
	current_object->sand_arch.bob_phase &= 0x3FFu;
	object_set_handler(current_object, FUNCTION_sand_arch_ball_move);
}

/* Moves, touchable, a rider. Over a floor it bobs (sand_arch_ball_bob): hidden from 0x10 below the
   surface, its sprite drawn only more than 8 above it, its part showing sand spray at the surface while
   within 0x10 of it, else its shadow. Over a pit it falls, and at z_int 0x800 counts in the leader's
   balls_gone and stops. */
void sand_arch_ball_move(void)
{
	struct object *ignored_object = NULL;
	uint16_t below_floor = 0, offset_x = 0, offset_y = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t direction = 0;

	move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
	add_to_touchable_list(ignored);
	add_to_rider_list();
	if (current_object->floor_z_int < 0x800)
	{
		sand_arch_ball_bob();
		below_floor = (uint16_t)(current_object->z_int - current_object->floor_z_int);
		if ((int16_t)below_floor >= 0x10)
		{
			sand_arch_ball_gone();
			return;
		}
		if ((int16_t)below_floor < -8)
			queue_sprite_at_floor();
	}
	else
	{
		if (current_object->z_int >= 0x800)
		{
			current_object = object_parent(current_object);
			current_object->sand_arch.balls_gone++;
			current_object = object_cursor;
			object_set_handler(current_object, FUNCTION_sand_arch_ball_gone);
		}
		fall_to_floor(&ignored, &ignored_5, &ignored_2);
		queue_sprite_at_floor();
	}
	if ((int16_t)(current_object->floor_z_int - current_object->z_int) <= 0x10)
	{
		current_object = object_child(current_object);
		direction = current_object->direction;
		current_object->direction = direction - 1u;
		if (direction == 0u)
		{
			current_object->direction = 2u;
			current_object->sprite_frame = sand_arch_spray_frames[(uint8_t)current_object->piece_frame];
			current_object->sprite_palette = 0x9020u;
			current_object->piece_frame++;
			current_object->piece_frame = (uint8_t)current_object->piece_frame % 4u;
		}
		offset_x = 0u;
		offset_y = 8u;
		place_sprite_near_cursor(offset_x, offset_y);
		current_object->screen_y -= object_cursor->z_int - object_cursor->floor_z_int;
		queue_sprite(ignored_5);
		sand_arch_ball_gone();
		return;
	}
	current_object = object_child(current_object);
	current_object->sprite_frame = 0xA1C0u;
	current_object->sprite_palette = 0x87A0u;
	offset_x = 0u;
	offset_y = (uint16_t)(object_cursor->floor_z_int - object_cursor->z_int);
	place_sprite_near_cursor(offset_x, offset_y);
	depth = (uint16_t)(current_object->screen_y - 0x10u);
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object->piece_frame = 0;
	sand_arch_ball_gone();
}

/* Does nothing: the handler of a ball that has fallen out of the stage, until its leader removes the
   row; the other ball code also ends in it. */
void sand_arch_ball_gone(void)
{
}

/* bob_phase + 0xC (& 0x3FF) and speed_z = -sine_table[bob_phase] x 0xC: the ball bobs up and down. */
void sand_arch_ball_bob(void)
{
	current_object->sand_arch.bob_phase += 0xCu;
	current_object->sand_arch.bob_phase &= 0x3FFu;
	current_object->speed_z = 0u - sine_table[(uint16_t)current_object->sand_arch.bob_phase] * 0xCu;
}

/* Object type 44: a long green wall of five stepped panels (sprite 0xB670, palette 0x8D60 | 0x2000,
   sprite_flags 6), box 0x1D x 0xDC, height 0x80, kind 0xC; then stepped_wall_draw. */
void stepped_wall_init(void)
{
	current_object->sprite_flags = 6u;
	current_object->sprite_frame = 0xB670u;
	current_object->sprite_palette = 0x8D60u;
	current_object->sprite_palette |= 0x2000u;
	current_object->flags |= 2u;
	current_object->hitbox_size_x = 0x1Du;
	current_object->hitbox_size_y = 0xDCu;
	current_object->hitbox_offset_x = 0x73;
	current_object->hitbox_offset_y = -0x7E;
	current_object->hitbox_height = 0x80u;
	current_object->kind = 0xCu;
	object_set_handler(current_object, FUNCTION_stepped_wall_draw);
}

/* Unprojects; unless removed off screen, drawn under everything (bucket 0xFF) and touchable. */
void stepped_wall_draw(void)
{
	uint16_t bucket = 0;
	uint32_t deleted = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted == 0u)
	{
		bucket = 0xFFu;
		queue_sprite_in_bucket(bucket);
		add_to_touchable_list(bucket);
		return;
	}
}

/* Stage list object: waits while sand_block_leader_active is set (kind 1 only before scroll 0x9C00),
   then takes x, y, hazard and whirlwind lists and script from tornado_records[sprite_frame], becomes
   chaser_object and tornado_object, holds group leader 0, adds its back zone (kind 0, also freezing the
   players) or rear zone and five columns. */
void tornado_start(void)
{
	uint16_t angle_offset = 0, radius = 0;
	uint32_t column_slot = 0, columns_left = 0, free_count = 0, ignored = 0, ignored_2 = 0, object = 0, zone_index = 0;
	struct object *object_2 = NULL;
	const struct tornado_start_record *tornado_record = NULL;

	if (game->sand_block_leader_active != 0u && (current_object->sprite_frame != 1u || game->scroll_position < 0x9C00u))
		return;
	tornado_record = record_at(tornado_records_data, tornado_records[current_object->sprite_frame]);
	current_object->x_int = tornado_record->x;
	current_object->x_fraction = 0u;
	current_object->y_int = tornado_record->y;
	current_object->y_fraction = 0u;
	current_object->animation = tornado_record->hazard_list_offset + tornado_hazard_lists_ADDRESS;
	game->tornado_kind = current_object->sprite_frame;
	object = tornado_record->whirlwind_list_offset + tornado_whirlwind_lists_ADDRESS;
	set_halves32(&current_object->part_list, object);
	current_object->tornado.path = address_of(&tornado_record->whirlwind_list_offset) + 2u;
	current_object->flags = 2u;
	current_object->tornado.holding_back = 0u;
	current_object->kind = 0x1Eu;
	current_object->tornado.wait_timer = 0;
	current_object->tornado.rotation_angle = 0u;
	current_object->hitbox_height = 0x70u;
	current_object->tornado.off_screen = 0xFFu;
	object_set_handler(current_object, FUNCTION_tornado_move);
	game_set_chaser_object(current_object);
	game->tornado_object = address_of(current_object);
	game->group_leader_0_held = 0xFFu;
	if (game->tornado_kind == 0u)
		game->players_frozen = 0xFFu;
	if (game->tornado_kind == 0u)
	{
		zone_index = 1u;
		object = address_of(spawn_chaser_back_zone(zone_index, pointer_if_any(object)));
	}
	else
		object = address_of(spawn_tornado_rear_zone(pointer_if_any(object)));
	if (game->free_object_stack < 5)
		return;
	columns_left = 5u;
	column_slot = address_of(current_object) + 0x96u;
	angle_offset = 0u;
	radius = 0x4000u;
	do
	{
		{
			struct object unwritten;
			struct object *made_object = &unwritten;
			allocate_object(&ignored, &made_object);
			if (made_object != &unwritten)
				object = address_of(made_object);
		}
		OBJECT(object)->sprite_flags = 0x1004u;
		OBJECT(object)->sprite_palette = 0x1100u;
		object_set_handler(OBJECT(object), FUNCTION_tornado_column_circle);
		OBJECT(object)->flags = 0u;
		OBJECT(object)->sprite_offset_x = 0;
		OBJECT(object)->sprite_offset_y = 0;
		OBJECT(object)->hitbox_size_y = 0x200u;
		OBJECT(object)->speed_z_fraction = radius;
		radius += 0x2000u;
		OBJECT(object)->speed_z_int = angle_offset;
		angle_offset += 0xCCu;
		object_set_animation(OBJECT(object), tornado_column_animation_data);
		OBJECT(object)->animation_frame = 0u;
		OBJECT(object)->animation_speed = 1u;
		OBJECT(object)->animation_timer = 0;
		mem_write16(column_slot, object);
		object_set_parent(OBJECT(object), current_object);
		object_2 = pointer_if_any(object);
		object_2->child = OBJECT_NONE;
		column_slot += 2u;
		if ((uint8_t)game->tornado_kind != 0u)
		{
			{
				struct object unwritten;
				struct object *made_object = &unwritten;
				allocate_object_2(&free_count, &ignored_2, &made_object);
				if (made_object != &unwritten)
					object = address_of(made_object);
			}
			if (free_count != 0u)
			{
				OBJECT(object)->sprite_flags = 0x1004u;
				OBJECT(object)->sprite_palette = 0x1100u;
				object_2->child = object;
			}
		}
		columns_left--;
	} while (columns_left != 0u);
}

/* The tornado, a chaser: from its second frame it holds back whenever no player is in play, one has a
   mishap or drops in. After its wait (not counted in game mode 0x11) it loads the next script record
   once scroll_position or its x/y along its direction reaches the record's; then tornado_move_step.
   Removed with its columns on map_screen_active. */
void tornado_move(void)
{
	uint16_t threshold = 0;
	uint32_t direction = 0;
	const struct tornado_path_step *path_cursor = NULL;
	uint16_t record_scroll = 0;
	uint32_t flags = 0;

	if (game->map_screen_active != 0u)
	{
		tornado_remove_with_columns();
		return;
	}
	flags = current_object->flags;
	current_object->flags = flags | 0x80000000u;
	if ((flags & 0x80000000u) != 0u)
	{
		if (current_object->tornado.holding_back != 0u)
		{
			tornado_move_step();
			return;
		}
		if (game->no_player_in_play != 0u || game->player_mishap != 0u || game->player_dropping_in != 0u)
		{
			current_object->tornado.holding_back = 0xFFu;
			current_object->tornado.saved_base_speed = current_object->tornado.base_speed;
			current_object->tornado.base_speed = 0;
			current_object->tornado.hold_start_position = game->scroll_position;
			current_object->tornado.hold_timer = 0xFFu;
			current_object->tornado.saved_threshold = current_object->tornado.screen_threshold;
			threshold = 0xFFB0u;
			if (current_object->direction < 0x100 || current_object->direction > 0x200)
				threshold = 0x190u;
			current_object->tornado.screen_threshold = threshold;
			tornado_move_step();
			return;
		}
	}
	if (game->current_game_mode != 0x11u)
		current_object->tornado.wait_timer--;
	if (current_object->tornado.wait_timer > 0)
	{
		tornado_move_step();
		return;
	}
	current_object->tornado.wait_timer = 0;
	path_cursor = object_tornado_path(current_object);
	record_scroll = path_cursor->position;
	if (record_scroll <= game->scroll_position)
	{
		tornado_load_record(address_of(&path_cursor->screen_threshold));
		return;
	}
	threshold = (uint16_t)path_cursor->coordinate;
	direction = current_object->direction;
	switch (direction >> 8)
	{
	case 0:
	case 4:
		if ((int16_t)threshold < current_object->y_int)
		{
			tornado_move_step();
			return;
		}
		tornado_load_record(address_of(&path_cursor->screen_threshold));
		return;
	case 1:
		if (current_object->x_int < (int16_t)threshold)
		{
			tornado_move_step();
			return;
		}
		tornado_load_record(address_of(&path_cursor->screen_threshold));
		return;
	case 2:
		if (current_object->y_int < (int16_t)threshold)
		{
			tornado_move_step();
			return;
		}
		tornado_load_record(address_of(&path_cursor->screen_threshold));
		return;
	case 3:
		if ((int16_t)threshold < current_object->x_int)
		{
			tornado_move_step();
			return;
		}
		tornado_load_record(address_of(&path_cursor->screen_threshold));
		return;
	}
}

/* Loads the script record at path_cursor: screen_threshold, catch_up_factor, base_speed, wait_timer,
   direction (box 0xF0 across, 0x80 along); direction 3 with no wait unfreezes the players, the record
   ending at tornado_kind_0_end_record frees group leader 0. A negative second word ends it: removed with
   its columns, goal_unlocked if the third is too. */
void tornado_load_record(uint32_t path_cursor)
{
	uint16_t box_across = 0, box_along = 0;
	uint32_t direction = 0;

	if (TORNADO_PATH_STEP(path_cursor - 0x4u)->catch_up_factor < 0)
	{
		if (TORNADO_PATH_STEP(path_cursor - 0x4u)->base_speed >= 0)
		{
			tornado_remove_with_columns();
			return;
		}
		game->goal_unlocked = 0xFFu;
		tornado_remove_with_columns();
		return;
	}
	current_object->tornado.screen_threshold = TORNADO_PATH_STEP(path_cursor - 0x4u)->screen_threshold;
	path_cursor += 2u;
	current_object->tornado.catch_up_factor = TORNADO_PATH_STEP(path_cursor - 0x6u)->catch_up_factor;
	path_cursor += 2u;
	current_object->tornado.base_speed = TORNADO_PATH_STEP(path_cursor - 0x8u)->base_speed;
	path_cursor += 2u;
	current_object->tornado.wait_timer = TORNADO_PATH_STEP(path_cursor - 0xAu)->wait;
	path_cursor += 2u;
	current_object->direction = TORNADO_PATH_STEP(path_cursor - 0xCu)->direction;
	current_object->tornado.path = path_cursor + 2u;
	box_across = 0xF0u;
	box_along = 0x80u;
	direction = current_object->direction;
	switch (direction >> 8)
	{
	case 0:
	case 4:
		current_object->hitbox_size_x = box_across;
		current_object->hitbox_size_y = box_along;
		current_object->hitbox_offset_x = 0u - (box_across >> 1);
		current_object->hitbox_offset_y = 0u - (box_along >> 1);
		if (current_object->tornado.path != tornado_kind_0_end_record_ADDRESS)
		{
			tornado_move_step();
			return;
		}
		game->group_leader_0_held = 0u;
		tornado_move_step();
		return;
	case 1:
		current_object->hitbox_size_x = box_along;
		current_object->hitbox_size_y = box_across;
		current_object->hitbox_offset_x = 0u - (box_along >> 1);
		current_object->hitbox_offset_y = 0u - (box_across >> 1);
		if (current_object->tornado.path != tornado_kind_0_end_record_ADDRESS)
		{
			tornado_move_step();
			return;
		}
		game->group_leader_0_held = 0u;
		tornado_move_step();
		return;
	case 2:
		current_object->hitbox_size_x = box_across;
		current_object->hitbox_size_y = box_along;
		current_object->hitbox_offset_x = 0u - (box_across >> 1);
		current_object->hitbox_offset_y = 0u - (box_along >> 1);
		if (current_object->tornado.path != tornado_kind_0_end_record_ADDRESS)
		{
			tornado_move_step();
			return;
		}
		game->group_leader_0_held = 0u;
		tornado_move_step();
		return;
	case 3:
		break;
	}
	current_object->hitbox_size_x = box_along;
	current_object->hitbox_size_y = box_across;
	current_object->hitbox_offset_x = 0u - (box_along >> 1);
	current_object->hitbox_offset_y = 0u - (box_across >> 1);
	if ((uint16_t)current_object->tornado.wait_timer != 0u)
	{
		if (current_object->tornado.path != tornado_kind_0_end_record_ADDRESS)
		{
			tornado_move_step();
			return;
		}
		game->group_leader_0_held = 0u;
		tornado_move_step();
		return;
	}
	game->players_frozen = 0u;
	if (current_object->tornado.path != tornado_kind_0_end_record_ADDRESS)
	{
		tornado_move_step();
		return;
	}
	game->group_leader_0_held = 0u;
	tornado_move_step();
}

/* Sets flag 0x400 on its five columns (the slots from 0x96, which then delete themselves) and removes
   the tornado. */
void tornado_remove_with_columns(void)
{
	uint32_t columns_left = 0, slot_cursor = 0;
	struct object *object = NULL;

	object = current_object;
	slot_cursor = address_of(current_object) + 0x96u;
	columns_left = 5u;
	do
	{
		object = object_from_link(mem_read16(slot_cursor));
		object->flags |= 0x400u;
		columns_left--;
		slot_cursor += 2u;
	} while (columns_left != 0u);
	delete_current_object();
}

/* The tornado's step: 8 below its floor, rotation_angle - 4, zone list, tornado_throw_whirlwinds, a
   hazard from the edge of its floor block at each point of its hazard list it passes. A hold ends after
   0x300 of scroll, or 0x100 frames past the last mishap, drop-in or empty play; then
   tornado_choose_speed or tornado_catch_up_speed. */
void tornado_move_step(void)
{
	uint16_t hazard_coordinate = 0;
	uint32_t cursor = 0, block_offset = 0, direction = 0, ignored = 0, ignored_2 = 0, old_head = 0, slope_height = 0, x = 0, y = 0, z = 0;
	const struct tornado_hazard *hazard_record = NULL;
	uint8_t hold_timer = 0;
	uint16_t hazard_scroll = 0;

	find_floor(&ignored, &ignored_2, &block_offset, &slope_height, &cursor);
	current_object->z = current_object->floor_z;
	current_object->z_int += 8u;
	current_object->tornado.rotation_angle -= 4u;
	current_object->tornado.rotation_angle &= 0x3FFu;
	project_object(&old_head, &ignored_2);
	old_head = add_to_zone_list(old_head);
	cursor = tornado_throw_whirlwinds((uint8_t)old_head, block_offset, slope_height, cursor);
	hazard_record = rom_pointer(current_object->animation);
	hazard_scroll = hazard_record->position;
	if (hazard_scroll <= game->scroll_position)
	{
		hazard_coordinate = (uint16_t)hazard_record->coordinate;
		direction = current_object->direction;
		switch (direction >> 8)
		{
		case 0:
		case 4:
			if (current_object->y_int <= (int16_t)hazard_coordinate)
			{
				y = current_object->y;
				x = mem_read32(game->floor_blocks + 2u + current_object->floor_block) - 0x80000u;
				z = current_object->z;
				spawn_tornado_hazard(x, y, z, cursor);
				current_object->animation += 4u;
			}
			break;
		case 1:
			if ((int16_t)hazard_coordinate <= current_object->x_int)
			{
				x = current_object->x - 0x800000u;
				y = mem_read32(game->floor_blocks + 2u + current_object->floor_block + 8u) - 0x80000u;
				z = current_object->z;
				spawn_tornado_hazard(x, y, z, cursor);
				current_object->animation += 4u;
				if (current_object->tornado.holding_back == 0u)
				{
					tornado_choose_speed();
					return;
				}
				if ((int16_t)(game->scroll_position - current_object->tornado.hold_start_position) >= 0x300)
				{
					current_object->tornado.holding_back = 0u;
					current_object->tornado.screen_threshold = current_object->tornado.saved_threshold;
					current_object->tornado.base_speed = current_object->tornado.saved_base_speed;
					tornado_catch_up_speed();
					return;
				}
				if (game->player_mishap != 0u || game->player_dropping_in != 0u || game->no_player_in_play != 0u)
					current_object->tornado.hold_timer = 0xFFu;
				hold_timer = current_object->tornado.hold_timer;
				current_object->tornado.hold_timer = hold_timer - 1u;
				if (hold_timer == 0u)
				{
					current_object->tornado.holding_back = 0u;
					current_object->tornado.screen_threshold = current_object->tornado.saved_threshold;
					current_object->tornado.base_speed = current_object->tornado.saved_base_speed;
					tornado_catch_up_speed();
					return;
				}
				tornado_choose_speed();
				return;
			}
			break;
		case 2:
			if ((int16_t)hazard_coordinate <= current_object->y_int)
			{
				y = current_object->y - 0x800000u;
				x = mem_read32(game->floor_blocks + 2u + current_object->floor_block) - 0x80000u;
				z = current_object->z;
				spawn_tornado_hazard(x, y, z, cursor);
				current_object->animation += 4u;
				if (current_object->tornado.holding_back == 0u)
				{
					tornado_choose_speed();
					return;
				}
				if ((int16_t)(game->scroll_position - current_object->tornado.hold_start_position) >= 0x300)
				{
					current_object->tornado.holding_back = 0u;
					current_object->tornado.screen_threshold = current_object->tornado.saved_threshold;
					current_object->tornado.base_speed = current_object->tornado.saved_base_speed;
					tornado_catch_up_speed();
					return;
				}
				if (game->player_mishap != 0u || game->player_dropping_in != 0u || game->no_player_in_play != 0u)
					current_object->tornado.hold_timer = 0xFFu;
				hold_timer = current_object->tornado.hold_timer;
				current_object->tornado.hold_timer = hold_timer - 1u;
				if (hold_timer == 0u)
				{
					current_object->tornado.holding_back = 0u;
					current_object->tornado.screen_threshold = current_object->tornado.saved_threshold;
					current_object->tornado.base_speed = current_object->tornado.saved_base_speed;
					tornado_catch_up_speed();
					return;
				}
				tornado_choose_speed();
				return;
			}
			break;
		case 3:
			if (current_object->x_int <= (int16_t)hazard_coordinate)
			{
				x = current_object->x;
				y = mem_read32(game->floor_blocks + 2u + current_object->floor_block + 8u) - 0x80000u;
				z = current_object->z;
				spawn_tornado_hazard(x, y, z, cursor);
				current_object->animation += 4u;
				if (current_object->tornado.holding_back == 0u)
				{
					tornado_choose_speed();
					return;
				}
				if ((int16_t)(game->scroll_position - current_object->tornado.hold_start_position) >= 0x300)
				{
					current_object->tornado.holding_back = 0u;
					current_object->tornado.screen_threshold = current_object->tornado.saved_threshold;
					current_object->tornado.base_speed = current_object->tornado.saved_base_speed;
					tornado_catch_up_speed();
					return;
				}
				if (game->player_mishap != 0u || game->player_dropping_in != 0u || game->no_player_in_play != 0u)
					current_object->tornado.hold_timer = 0xFFu;
				hold_timer = current_object->tornado.hold_timer;
				current_object->tornado.hold_timer = hold_timer - 1u;
				if (hold_timer == 0u)
				{
					current_object->tornado.holding_back = 0u;
					current_object->tornado.screen_threshold = current_object->tornado.saved_threshold;
					current_object->tornado.base_speed = current_object->tornado.saved_base_speed;
					tornado_catch_up_speed();
					return;
				}
				tornado_choose_speed();
				return;
			}
			break;
		}
	}
	if (current_object->tornado.holding_back == 0u)
	{
		tornado_choose_speed();
		return;
	}
	if ((int16_t)(game->scroll_position - current_object->tornado.hold_start_position) >= 0x300)
	{
		current_object->tornado.holding_back = 0u;
		current_object->tornado.screen_threshold = current_object->tornado.saved_threshold;
		current_object->tornado.base_speed = current_object->tornado.saved_base_speed;
		tornado_catch_up_speed();
		return;
	}
	if (game->player_mishap != 0u || game->player_dropping_in != 0u || game->no_player_in_play != 0u)
		current_object->tornado.hold_timer = 0xFFu;
	hold_timer = current_object->tornado.hold_timer;
	current_object->tornado.hold_timer = hold_timer - 1u;
	if (hold_timer == 0u)
	{
		current_object->tornado.holding_back = 0u;
		current_object->tornado.screen_threshold = current_object->tornado.saved_threshold;
		current_object->tornado.base_speed = current_object->tornado.saved_base_speed;
		tornado_catch_up_speed();
		return;
	}
	tornado_choose_speed();
}

/* base_speed while screen_x is at or below screen_threshold (directions 0 and 3) or at or above it (1, 2
   and 4); otherwise, or while screen_y is negative, it ends any hold (threshold and base speed back) and
   catches up with tornado_catch_up_speed. */
void tornado_choose_speed(void)
{
	uint16_t move_speed = 0;
	uint32_t direction = 0;

	if (current_object->screen_y < 0)
	{
		if (current_object->tornado.holding_back == 0u)
		{
			tornado_catch_up_speed();
			return;
		}
		current_object->tornado.holding_back = 0u;
		current_object->tornado.screen_threshold = current_object->tornado.saved_threshold;
		current_object->tornado.base_speed = current_object->tornado.saved_base_speed;
		tornado_catch_up_speed();
		return;
	}
	direction = current_object->direction;
	switch (direction >> 8)
	{
	case 0:
	case 3:
		if (current_object->screen_x <= current_object->tornado.screen_threshold)
		{
			move_speed = (uint16_t)current_object->tornado.base_speed;
			tornado_move_at_speed(move_speed);
			return;
		}
		if (current_object->tornado.holding_back == 0u)
		{
			tornado_catch_up_speed();
			return;
		}
		current_object->tornado.holding_back = 0u;
		current_object->tornado.screen_threshold = current_object->tornado.saved_threshold;
		current_object->tornado.base_speed = current_object->tornado.saved_base_speed;
		tornado_catch_up_speed();
		return;
	case 1:
	case 2:
	case 4:
		if (current_object->tornado.screen_threshold <= current_object->screen_x)
		{
			move_speed = (uint16_t)current_object->tornado.base_speed;
			tornado_move_at_speed(move_speed);
			return;
		}
		if (current_object->tornado.holding_back == 0u)
		{
			tornado_catch_up_speed();
			return;
		}
		current_object->tornado.holding_back = 0u;
		current_object->tornado.screen_threshold = current_object->tornado.saved_threshold;
		current_object->tornado.base_speed = current_object->tornado.saved_base_speed;
		tornado_catch_up_speed();
		return;
	}
}

/* The tornado's catching-up speed: camera_slope_speed (with floor_slope_factors' factor where the floor
   slopes or has a type) x catch_up_factor >> 8, at least base_speed; then tornado_move_at_speed. */
void tornado_catch_up_speed(void)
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
	move_speed = (uint16_t)((uint32_t)game->camera_slope_speed_int * current_object->tornado.catch_up_factor) >> 8;
	if (current_object->tornado.base_speed < (int16_t)move_speed)
	{
		tornado_move_at_speed(move_speed);
		return;
	}
	move_speed = (uint16_t)current_object->tornado.base_speed;
	tornado_move_at_speed(move_speed);
}

/* chaser_speed = move_speed (x4 once every player has finished); after the wait it moves chaser_speed <<
   12 along its direction (0 y-, 1 x+, 2 and 4 y+, 3 x-). Past screen x 0x180 or -0x40 (by direction) it
   is off screen; on screen, outside game mode 7, sound 0x12 every 0x29 frames, at once when it comes
   back. */
void tornado_move_at_speed(uint16_t move_speed)
{
	uint8_t sound_id = 0;
	uint32_t direction = 0, ignored = 0, ignored_2 = 0;
	uint8_t sound_timer = 0;

	if ((game->players_finished[0] | ((uint32_t)game->players_finished[1] << 8u) | ((uint32_t)game->players_finished[2] << 16u) | ((uint32_t)game->goal_unlocked << 24u)) == 0xFFFFFFu)
		move_speed = (uint16_t)((uint32_t)move_speed << 2);
	game->chaser_speed = move_speed;
	if (current_object->tornado.wait_timer <= 0)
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
	direction = current_object->direction;
	switch (direction >> 8)
	{
	case 0:
	case 3:
		if (current_object->screen_x > 0x180)
		{
			current_object->tornado.off_screen = 0xFFu;
			return;
		}
		break;
	case 1:
	case 2:
	case 4:
		if (current_object->screen_x < -0x40)
		{
			current_object->tornado.off_screen = 0xFFu;
			return;
		}
		break;
	}
	if (current_object->tornado.off_screen != 0u)
	{
		current_object->tornado.off_screen = 0u;
		current_object->tornado.sound_timer = 0u;
	}
	if (game->current_game_mode == 7u)
		return;
	sound_timer = current_object->tornado.sound_timer;
	current_object->tornado.sound_timer = sound_timer - 1u;
	if (sound_timer != 0u)
		return;
	sound_id = 0x12u;
	play_sound(sound_id, &ignored, &ignored_2);
	current_object->tornado.sound_timer = 0x28u;
}

/* One of the tornado's five twisters: removed once it has flag 0x400; circles the tornado at its
   rotation angle (the tornado's spawn_arg_2) plus its own offset (speed_z_int), the radius
   (speed_z_fraction) swinging between 0x1000 and 0x6800 at a random rate (hitbox_size_y); animated on
   the floor, its top part 0xE0 higher when it has one. */
void tornado_column_circle(void)
{
	uint16_t radius_limit = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0, orbit_dx = 0, orbit_dy = 0, radius_rate = 0;
	struct object *object = NULL, *object_2 = NULL, *ignored_object = NULL;

	if ((current_object->flags & 0x400u) != 0u)
	{
		delete_current_object();
		return;
	}
	current_object->speed_z_fraction += current_object->hitbox_size_y;
	if ((int16_t)current_object->speed_z_fraction < 0x1000)
	{
		next_random(&radius_rate, &ignored, &ignored_2);
		radius_rate = (radius_rate + 0x100u) & 0x3FFu;
		radius_limit = 0x1000u;
		current_object->hitbox_size_y = radius_rate;
		current_object->speed_z_fraction = radius_limit;
	}
	else if ((int16_t)current_object->speed_z_fraction > 0x6800)
	{
		next_random(&radius_rate, &ignored, &ignored_2);
		radius_rate = (uint16_t)(0u - ((radius_rate + 0x100u) & 0x3FFu));
		radius_limit = 0x6800u;
		current_object->hitbox_size_y = radius_rate;
		current_object->speed_z_fraction = radius_limit;
	}
	object_2 = object_parent(current_object);
	current_object->x = object_2->x;
	current_object->y = object_2->y;
	orbit_dx = (object_2->spawn_arg_2 + current_object->speed_z_int) & 0x3FFu;
	orbit_dy = current_object->speed_z_fraction;
	polar_to_xy(&ignored_3, &orbit_dx, &orbit_dy);
	current_object->x += orbit_dx;
	current_object->y += orbit_dy;
	animate(&ignored_3, &ignored_4, &ignored_5);
	find_floor(&ignored_6, &ignored_3, &ignored_7, &ignored_8, &ignored_9);
	current_object->z = current_object->floor_z;
	project_object(&ignored_6, &ignored_3);
	queue_sprite(ignored_3);
	if ((int16_t)current_object->child < 0)
		return;
	object = object_child(current_object);
	object->screen_x = current_object->screen_x;
	object->screen_y = current_object->screen_y;
	object->screen_y -= 0xE0u;
	object->sprite_frame = tornado_column_top_frames[current_object->animation_frame];
	depth = (uint16_t)current_object->screen_y;
	current_object = object;
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* An invisible box the tornado leaves at x, y, z: kind 0xC, height 0x50, 0xF0 by 0x80 turned with the
   tornado's direction, handler tornado_hazard_update; nothing when no object is free. */
void spawn_tornado_hazard(uint32_t x, uint32_t y, uint32_t z, uint32_t hazard)
{
	uint32_t direction = 0, free_count = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL, *saved_current_object = NULL;

	allocate_object(&free_count, &object);
	if (free_count == 0u)
		return;
	object->x = x;
	object->y = y;
	object->z = z;
	object->sprite_flags = 0x1004u;
	object_set_handler(object, FUNCTION_tornado_hazard_update);
	object->flags = 2u;
	object->hitbox_offset_x = 0;
	object->hitbox_offset_y = 0;
	object->direction = current_object->direction;
	object->kind = 0xCu;
	object->hitbox_height = 0x50u;
	direction = object->direction;
	switch (direction >> 8)
	{
	case 0:
	case 2:
	case 4:
		object->hitbox_size_x = 0xF0u;
		object->hitbox_size_y = 0x80u;
		break;
	case 1:
	case 3:
		object->hitbox_size_x = 0x80u;
		object->hitbox_size_y = 0xF0u;
		break;
	}
	saved_current_object = current_object;
	current_object = object;
	project_object(&ignored, &ignored_2);
	current_object = saved_current_object;
}

/* Touchable (and never drawn) while within 0xF0 of the screen, else removed. */
void tornado_hazard_update(void)
{
	uint16_t margin_x = 0, margin_y = 0;
	uint32_t ignored = 0, ignored_2 = 0, off_screen = 0;

	margin_x = 0xF0u;
	margin_y = 0xF0u;
	off_screen = is_off_screen_margin(margin_x, margin_y);
	if (off_screen == 0u)
	{
		add_to_touchable_list(0u);
		update_screen_position(&ignored, &ignored_2);
		return;
	}
	delete_current_object();
}

/* Once scroll_position reaches the next position in its whirlwind list (part_list), spawn_whirlwind, and
   the list steps on. */
uint32_t tornado_throw_whirlwinds(uint8_t spawned, uint32_t free_count, uint32_t whirlwind, uint32_t object)
{
	struct object *saved_current_object = NULL;


	if (mem_read16(program_halves32(&current_object->part_list)) <= game->scroll_position)
	{
		saved_current_object = current_object;
		object = spawn_whirlwind(spawned, free_count, whirlwind, object);
		current_object = saved_current_object;
		set_halves32(&current_object->part_list, program_halves32(&current_object->part_list) + (2u));
	}
	return object;
}

/* The rear zone of tornado kind 1: a new object of kind 9 (flags 0x40000002, height 0x160) with handler
   tornado_rear_zone_follow; hands back zone (unchanged when none is free). */
struct object *spawn_tornado_rear_zone(struct object *zone)
{
	uint32_t free_count = 0;

	allocate_object(&free_count, &zone);
	if (free_count != 0u)
	{
		zone->sprite_flags = 0x1004u;
		zone->kind = 9u;
		zone->flags = 0x40000002u;
		zone->hitbox_height = 0x160u;
		zone->hitbox_offset_x = 0;
		zone->hitbox_offset_y = 0;
		object_set_handler(zone, FUNCTION_tornado_rear_zone_follow);
	}
	return zone;
}

/* Removed once scroll_position reaches 0xE500; until then takes chaser_object's box, position and
   direction, 0x60 lower (z_int + 0x60), makes the box 0x200 long starting 0x40 behind the tornado's
   position (against its direction) and joins the zone list. */
void tornado_rear_zone_follow(void)
{
	uint32_t direction = 0;
	struct object *object = NULL;

	if (game->scroll_position >= 0xE500u)
	{
		delete_current_object();
		return;
	}
	object = game_chaser_object();
	current_object->hitbox_size_x = object->hitbox_size_x;
	current_object->hitbox_size_y = object->hitbox_size_y;
	current_object->x = object->x;
	current_object->y = object->y;
	current_object->hitbox_offset_x = object->hitbox_offset_x;
	current_object->hitbox_offset_y = object->hitbox_offset_y;
	current_object->z = object->z;
	current_object->z_int += 0x60u;
	current_object->direction = object->direction;
	direction = object->direction;
	switch (direction >> 8)
	{
	case 0:
	case 4:
		current_object->hitbox_size_y = 0x200u;
		current_object->y_int += 0x40u;
		current_object->hitbox_offset_y = 0;
		break;
	case 1:
		current_object->hitbox_size_x = 0x200u;
		current_object->x_int -= 0x240u;
		current_object->hitbox_offset_x = 0;
		break;
	case 2:
		current_object->hitbox_size_y = 0x200u;
		current_object->y_int -= 0x240u;
		current_object->hitbox_offset_y = 0;
		break;
	case 3:
		current_object->hitbox_size_x = 0x200u;
		current_object->x_int += 0x40u;
		current_object->hitbox_offset_x = 0;
		break;
	}
	add_to_zone_list(direction);
}

/* Stage list object of stage 0xA: quicksand of kind 0x1C (it sinks the player), touch size 0x60, height
   0x50, 0x30 below its floor, sprite 0x74E0 cycling quicksand_palettes, quicksand_animation; with two
   pool 2 blocks free, a multi-part copy of quicksand_parts over it. A non-zero sprite_frame sets flag 1:
   never drawn. */
void quicksand_start(void)
{
	uint32_t cursor = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, object_2 = 0;
	struct object *object = NULL, *object_3 = NULL;

	current_object->flags = 0u;
	if (current_object->sprite_frame != 0u)
		current_object->flags |= 1u;
	current_object->sprite_flags = 0x1000u;
	current_object->sprite_frame = 0x74E0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = -0x34;
	current_object->hitbox_size_x = 0x60u;
	current_object->hitbox_height = 0x50u;
	current_object->hitbox_size_y = 0u;
	object_set_handler(current_object, FUNCTION_quicksand_swirl);
	current_object->kind = 0x1Cu;
	current_object->quicksand.palette_index = 0u;
	current_object->quicksand.palette_delay = 4u;
	current_object->quicksand.palette_timer = 0u;
	object_set_quicksand_palette_list(current_object, quicksand_palettes_data);
	current_object->animation_frame = 0u;
	current_object->animation_speed = 4u;
	current_object->animation_timer = 0;
	object_set_animation(current_object, quicksand_animation_data);
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &cursor);
	current_object->z = current_object->floor_z;
	current_object->z_int += 0x30u;
	project_object(&ignored, &ignored_2);
	current_object->child = OBJECT_NONE;
	if (game->free_object_stack_2[0] >= 2)
	{
		allocate_object_2(&ignored, &ignored_3, &object);
		object->sprite_flags = 0xD000u;
		object_set_child(current_object, object);
		object_3 = object;
		object_2 = address_of(object);
		{
			struct object unwritten;
			struct object *made_object = &unwritten;
			allocate_object_2(&ignored, &ignored_3, &made_object);
			if (made_object != &unwritten)
				object_2 = address_of(made_object);
		}
		move_halfwords(object_2, quicksand_parts_ADDRESS, 0x11u);
		set_halves32(&object_3->part_list, object_2);
	}
}

/* Touchable while within 0x70 of the screen (then removed with its two part blocks); unless flag 1 is
   set it cycles its palette (animate_sign) and every animation_speed frames puts the next
   quicksand_animation frame in every part of its multi-part sprite, both drawn at depth screen_y - 0x58. */
void quicksand_swirl(void)
{
	uint16_t margin = 0, object = 0, sprite_frame = 0, step_frame = 0;
	uint32_t depth = 0, ignored = 0, ignored_3 = 0, next_step = 0, off_screen = 0, part_cursor = 0, parts_left = 0, step_list = 0;
	struct object *object_2 = NULL, *ignored_object = NULL;
	uint8_t animation_timer = 0;
	uint16_t last_step = 0;

	margin = 0x70u;
	off_screen = check_left_screen_margin(margin);
	if (off_screen == 0u)
	{
		add_to_touchable_list(0u);
		update_screen_position(&ignored, &ignored_3);
		if ((current_object->flags & 1u) != 0u)
			return;
		animate_sign();
		if ((int16_t)current_object->child < 0)
		{
			current_object = object_cursor;
			depth = (uint16_t)(current_object->screen_y - 0x58u);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		animation_timer = current_object->animation_timer;
		current_object->animation_timer = animation_timer - 1u;
		if ((int8_t)animation_timer > 1)
		{
			object_2 = object_child(current_object);
			object_2->screen_x = current_object->screen_x;
			object_2->screen_y = current_object->screen_y;
			current_object = object_child(current_object);
			depth = (uint16_t)(current_object->screen_y - 0x58u);
			queue_sprite_at_depth(&ignored_object, &depth);
			current_object = object_cursor;
			depth = (uint16_t)(current_object->screen_y - 0x58u);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		current_object->animation_timer = current_object->animation_speed;
		step_list = current_object->animation;
		next_step = current_object->animation_frame;
		next_step = (uint8_t)(next_step + 1u);
		last_step = FRAME_ANIMATION(step_list)->last_frame;
		step_list += 2u;
		if ((int16_t)last_step < (int16_t)next_step)
			next_step = 0u;
		current_object->animation_frame = next_step;
		step_frame = SPRITE_FRAME_NUMBERS(step_list)[(int32_t)next_step];
		part_cursor = object_child(current_object)->part_list;
		parts_left = SPRITE_PART_LIST(part_cursor)->count;
		part_cursor += 2u;
		do
		{
			SPRITE_PART(part_cursor)->frame = step_frame;
			part_cursor += 8u;
			parts_left--;
		} while (parts_left != 0u);
		object_2 = object_child(current_object);
		object_2->screen_x = current_object->screen_x;
		object_2->screen_y = current_object->screen_y;
		current_object = object_child(current_object);
		depth = (uint16_t)(current_object->screen_y - 0x58u);
		queue_sprite_at_depth(&ignored_object, &depth);
		current_object = object_cursor;
		depth = (uint16_t)(current_object->screen_y - 0x58u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	object_2 = object_child(current_object);
	sprite_frame = object_2->sprite_frame;
	free_object_2(sprite_frame);
	object = link_of_object(object_2);
	free_object_2(object);
	delete_current_object();
}

/* Stage list object of stage 0xA: a sinkhole that opens once scroll_position reaches open_position, its
   delay past now; zoom_step and delay from sinkhole_growth_records[sprite_frame & 0x7FFF], bit 15 flips
   it; scale 1, kind 0x1B, sinkhole_animation, on its floor; then sinkhole_open. */
void sinkhole_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	const struct sinkhole_growth *growth_record = NULL;
	uint32_t sprite_frame = 0;

	current_object->sprite_flags = 8u;
	sprite_frame = current_object->sprite_frame;
	growth_record = rom_pointer(sprite_frame & ~0x8000u);
	if ((sprite_frame & 0x8000u) != 0u)
		current_object->sprite_flags |= 0x40u;
	growth_record = record_at(sinkhole_growth_records_data, address_of(growth_record) * 4u);
	current_object->sinkhole.zoom_step = growth_record->zoom_step;
	current_object->sinkhole.open_position = growth_record->open_delay;
	current_object->sinkhole.open_position += game->scroll_position;
	current_object->sprite_palette = 0x1020u;
	current_object->sprite_scale = 1u;
	current_object->flags = 0u;
	current_object->sinkhole.unscaled_offset_x = -8;
	if ((current_object->sprite_flags & 0x40u) != 0u)
		current_object->sinkhole.unscaled_offset_x = 0u - current_object->sinkhole.unscaled_offset_x;
	current_object->sinkhole.unscaled_offset_y = -0x30;
	current_object->hitbox_size_x = 1u;
	current_object->sinkhole.unscaled_hitbox_size_x = 0x4Cu;
	current_object->hitbox_height = 0x40u;
	current_object->hitbox_size_y = 0u;
	object_set_handler(current_object, FUNCTION_sinkhole_open);
	current_object->kind = 0x1Bu;
	current_object->direction = 0x200u;
	if ((current_object->sprite_flags & 0x40u) != 0u)
		current_object->direction = 0x300u;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 4u;
	current_object->animation_timer = 0;
	object_set_animation(current_object, sinkhole_animation_data);
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	current_object->z = current_object->floor_z;
	project_object(&ignored, &ignored_2);
}

/* Removed off screen (margin 0x68). From open_position on: sound 0xF on its first step, then
   sprite_scale + zoom_step a frame up to 0x180 with its sprite offsets and hitbox_size_x scaled to
   match, animated; touchable and drawn (draw_depth = screen_y) from then on. */
void sinkhole_open(void)
{
	uint16_t margin_or_scale = 0, scale = 0, sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, off_screen = 0;

	margin_or_scale = 0x68u;
	off_screen = check_left_screen_margin(margin_or_scale);
	if (off_screen != 0u)
	{
		delete_current_object();
		return;
	}
	if (game->scroll_position < current_object->sinkhole.open_position)
		return;
	if ((int16_t)current_object->sprite_scale >= 0x180)
	{
		add_to_touchable_list(sound_id);
		update_screen_position(&ignored_5, &ignored);
		current_object->draw_depth = current_object->screen_y;
		queue_sprite(ignored);
		return;
	}
	if (current_object->sprite_scale == 1u)
	{
		sound_id = 0xFu;
		play_sound((uint8_t)sound_id, &ignored, &ignored_2);
	}
	current_object->sprite_scale += current_object->sinkhole.zoom_step;
	scale = current_object->sprite_scale;
	current_object->sprite_offset_x = (int32_t)((uint32_t)current_object->sinkhole.unscaled_offset_x * scale) >> 8;
	current_object->sprite_offset_y = (int32_t)((uint32_t)current_object->sinkhole.unscaled_offset_y * scale) >> 8;
	animate(&ignored, &ignored_3, &ignored_4);
	current_object->hitbox_size_x = (int32_t)((uint32_t)current_object->sinkhole.unscaled_hitbox_size_x * current_object->sprite_scale) >> 8;
	add_to_touchable_list(sound_id);
	update_screen_position(&ignored_5, &ignored);
	current_object->draw_depth = current_object->screen_y;
	queue_sprite(ignored);
}

/* Stage list object of stage 0xA: a triangle of sand (sprite 0x7530, palette 0x9020), flipped when bit
   15 of sprite_frame is set, on its floor; then sand_patch_draw. */
void sand_patch_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	current_object->sprite_flags = 0x1000u;
	if ((current_object->sprite_frame & 0x8000u) != 0u)
		current_object->sprite_flags |= 0x40u;
	current_object->sprite_frame = 0x7530u;
	current_object->sprite_palette = 0x9020u;
	object_set_handler(current_object, FUNCTION_sand_patch_draw);
	current_object->flags = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	current_object->z = current_object->floor_z;
	project_object(&ignored, &ignored_2);
}

/* Drawn at depth screen_y - 0x38 until it leaves the screen (check_left_screen_margins: 0x38 once seen,
   0x10 before), then removed. */
void sand_patch_draw(void)
{
	struct object *ignored_object = NULL;
	uint16_t margin = 0, unseen_margin = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, off_screen = 0;

	margin = 0x38u;
	unseen_margin = 0x10u;
	off_screen = check_left_screen_margins(margin, unseen_margin);
	if (off_screen == 0u)
	{
		update_screen_position(&ignored, &ignored_2);
		depth = (uint16_t)(current_object->screen_y - 0x38u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	delete_current_object();
}

/* Stage list object of stage 0xA: stays as the hole's edge zone (kind 0x1D, size 0x70, height 0x40,
   rimmed_sinkhole_edge_zone_update) and spawns the hole: like sinkhole_start (sinkhole_growth_records,
   kind 0x1B, sprite 0x7518) with a pool 2 rim part (sprite 0x7538), handler rimmed_sinkhole_open. */
void rimmed_sinkhole_start(void)
{
	uint32_t cursor = 0, free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	struct object *object = NULL;
	const struct sinkhole_growth *growth_record = NULL;
	uint32_t sprite_frame = 0;

	current_object->sprite_flags = 0x1000u;
	current_object->hitbox_size_x = 0x70u;
	current_object->hitbox_height = 0x40u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->hitbox_size_y = 0u;
	current_object->flags_low = 0u;
	current_object->kind = 0x1Du;
	allocate_object(&free_count, &object);
	if (free_count == 0u)
		return;
	object_set_handler(object_cursor, FUNCTION_rimmed_sinkhole_edge_zone_update);
	current_object = object;
	object_set_parent(object_cursor, current_object);
	object_set_rimmed_sinkhole_edge_zone(current_object, object_cursor);
	current_object->x = object_cursor->x;
	current_object->y = object_cursor->y;
	current_object->sprite_flags = 0u;
	sprite_frame = object_cursor->sprite_frame;
	growth_record = rom_pointer(sprite_frame & ~0x8000u);
	if ((sprite_frame & 0x8000u) != 0u)
		current_object->sprite_flags |= 0x40u;
	growth_record = record_at(sinkhole_growth_records_data, address_of(growth_record) * 4u);
	current_object->rimmed_sinkhole.zoom_step = growth_record->zoom_step;
	current_object->rimmed_sinkhole.open_position = growth_record->open_delay;
	current_object->rimmed_sinkhole.open_position += game->scroll_position;
	current_object->sprite_frame = 0x7518u;
	current_object->sprite_palette = 0x9020u;
	current_object->sprite_scale = 1u;
	current_object->flags = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	object_set_handler(current_object, FUNCTION_rimmed_sinkhole_open);
	current_object->hitbox_size_x = 1u;
	current_object->rimmed_sinkhole.unscaled_hitbox_size_x = 0x4Cu;
	current_object->hitbox_height = 0x40u;
	current_object->hitbox_size_y = 0u;
	current_object->kind = 0x1Bu;
	current_object->direction = 0u;
	if ((current_object->sprite_flags & 0x40u) != 0u)
		current_object->direction = 0x100u;
	object_set_animation(current_object, rimmed_sinkhole_animation_data);
	current_object->animation_frame = 0u;
	current_object->animation_speed = 4u;
	current_object->animation_timer = 0;
	cursor = address_of(object);
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &cursor);
	current_object->z = current_object->floor_z;
	object_cursor->z = current_object->floor_z;
	project_object(&ignored, &ignored_2);
	allocate_object_2(&free_count, &ignored_3, &object);
	if (free_count == 0u)
		return;
	object->sprite_flags = 0u;
	if ((current_object->sprite_flags & 0x40u) != 0u)
		object->sprite_flags |= 0x40u;
	object->sprite_frame = 0x7538u;
	object->sprite_palette = 0xF020u;
	object->sprite_scale = 1u;
	object_set_child(current_object, object);
}

/* Like sinkhole_open, growing to scale 0x100 with its rim; touchable, drawn at draw_depth = screen_y -
   0x30 (no less than -0xF) with the rim 8 behind it. Off screen (margins 0x58, 0x20) it frees the rim,
   sets flag 0x400 on its edge zone (which then goes) and is removed. */
void rimmed_sinkhole_open(void)
{
	struct object *ignored_object = NULL;
	uint16_t child = 0, margin = 0, sound_id = 0, unseen_margin = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, off_screen = 0;

	margin = 0x58u;
	unseen_margin = 0x20u;
	off_screen = check_left_screen_margins(margin, unseen_margin);
	if (off_screen != 0u)
	{
		child = current_object->child;
		free_object_2(child);
		current_object = object_rimmed_sinkhole_edge_zone(current_object);
		current_object->flags |= 0x400u;
		delete_current_object();
		return;
	}
	if (game->scroll_position < current_object->rimmed_sinkhole.open_position)
		return;
	if ((int16_t)current_object->sprite_scale >= 0x100)
	{
		add_to_touchable_list(sound_id);
		update_screen_position(&ignored_5, &ignored_2);
		depth = (uint16_t)(current_object->screen_y - 0x30u);
		if ((int16_t)depth <= -0xF)
			depth = 0xFFF1u;
		current_object->draw_depth = depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		current_object = object_child(current_object);
		current_object->screen_x = object_cursor->screen_x;
		current_object->screen_y = object_cursor->screen_y;
		depth = (uint16_t)(object_cursor->draw_depth - 8u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	if (current_object->sprite_scale == 1u)
	{
		sound_id = 0xFu;
		play_sound((uint8_t)sound_id, &ignored_2, &ignored);
	}
	current_object->sprite_scale += current_object->rimmed_sinkhole.zoom_step;
	object_child(current_object)->sprite_scale = current_object->sprite_scale;
	animate(&ignored_2, &ignored_3, &ignored_4);
	current_object->hitbox_size_x = (int32_t)((uint32_t)current_object->rimmed_sinkhole.unscaled_hitbox_size_x * current_object->sprite_scale) >> 8;
	add_to_touchable_list(sound_id);
	update_screen_position(&ignored_5, &ignored_2);
	depth = (uint16_t)(current_object->screen_y - 0x30u);
	if ((int16_t)depth <= -0xF)
		depth = 0xFFF1u;
	current_object->draw_depth = depth;
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_child(current_object);
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	depth = (uint16_t)(object_cursor->draw_depth - 8u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* The hole's edge zone: copies the hole's sprite_scale and draw_depth and stays touchable (kind 0x1D)
   until flag 0x400 is set, then removed. */
void rimmed_sinkhole_edge_zone_update(void)
{
	struct object *object = NULL;

	if ((current_object->flags & 0x400u) == 0u)
	{
		object = object_parent(current_object);
		current_object->sprite_scale = object->sprite_scale;
		current_object->draw_depth = object->draw_depth;
		add_to_touchable_list(0u);
		return;
	}
	delete_current_object();
}

/* spawn_object_groups' leader of the stage 0xA sand blocks: a new group_leaders entry from the
   leader_spawn record at record (x, y, z, direction, group_leader_data script), handler
   sand_block_leader_move (sand_block_leader_wait while group_leader_0_held is set); sets
   sand_block_leader_active. spawned is 0xFFFFFFFF, or 0 with no object free. */
void spawn_sand_block_leader(const struct leader_spawn *record, uint32_t *p_spawned, uint32_t *p_leader)
{
	uint32_t leader = *p_leader;

	{
		struct object unwritten;
		struct object *made_leader = &unwritten;
		allocate_object_outside_loop(p_spawned, &made_leader);
		if (made_leader != &unwritten)
			leader = address_of(made_leader);
	}
	if (*p_spawned != 0u)
	{
		game->group_leaders[record->leader & 3u] = leader;
		OBJECT(leader)->x_int = record->x;
		OBJECT(leader)->x_fraction = 0u;
		OBJECT(leader)->y_int = record->y;
		OBJECT(leader)->y_fraction = 0u;
		OBJECT(leader)->z_int = record->z;
		OBJECT(leader)->z_fraction = 0u;
		OBJECT(leader)->floor_z = OBJECT(leader)->z;
		OBJECT(leader)->direction = record->direction;
		OBJECT(leader)->sand_block_leader.path = record->path + group_leader_data_ADDRESS;
		object_set_handler(OBJECT(leader), FUNCTION_sand_block_leader_move);
		OBJECT(leader)->flags = 0u;
		OBJECT(leader)->sprite_offset_x = 0;
		OBJECT(leader)->sprite_offset_y = 0;
		OBJECT(leader)->sand_block_leader.holding_back = 0u;
		OBJECT(leader)->sand_block_leader.wait_timer = 1;
		game->sand_block_leader_active = 0xFFu;
		if (game->group_leader_0_held != 0u)
			object_set_handler(OBJECT(leader), FUNCTION_sand_block_leader_wait);
		*p_spawned = 0xFFFFFFFFu;
	}
	*p_leader = leader;
}

/* Waits until scroll_position reaches 0x5100 or group_leader_0_held is cleared, then
   sand_block_leader_move from the next frame. */
void sand_block_leader_wait(void)
{
	if (game->scroll_position >= 0x5100u || game->group_leader_0_held == 0u)
		object_set_handler(current_object, FUNCTION_sand_block_leader_move);
}

/* The sand blocks' leader, an invisible chaser on its group_leader_data script: on its first frame and
   while all is well sand_block_leader_read_script; when no player is in play, one has a mishap or drops
   in, it starts holding back (base speed 0, screen_threshold -0x20, or 0x160 in the odd directions) with
   sand_block_leader_move_step. */
void sand_block_leader_move(void)
{
	uint16_t hold_threshold = 0;
	uint32_t flags = 0;

	flags = current_object->flags;
	current_object->flags = flags | 0x80000000u;
	if ((flags & 0x80000000u) == 0u)
	{
		sand_block_leader_read_script();
		return;
	}
	if (current_object->sand_block_leader.holding_back != 0u)
	{
		sand_block_leader_move_step();
		return;
	}
	if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
	{
		sand_block_leader_read_script();
		return;
	}
	current_object->sand_block_leader.holding_back = 0xFFu;
	current_object->sand_block_leader.saved_base_speed = current_object->sand_block_leader.base_speed;
	current_object->sand_block_leader.base_speed = 0;
	current_object->sand_block_leader.hold_start_position = game->scroll_position;
	current_object->sand_block_leader.hold_timer = 0xFFu;
	current_object->sand_block_leader.saved_threshold = current_object->sand_block_leader.screen_threshold;
	hold_threshold = 0xFFE0u;
	if ((current_object->direction_low & 1u) != 0u)
		hold_threshold = 0x160u;
	current_object->sand_block_leader.screen_threshold = hold_threshold;
	sand_block_leader_move_step();
}

/* While wait_timer runs it only moves; then, once scroll_position reaches the next record's position, it
   loads screen_threshold, catch_up_factor, base_speed and wait_timer from it (a negative factor word
   ends the script: removed). Then sand_block_leader_move_step. */
void sand_block_leader_read_script(void)
{
	const struct chase_step_at_scroll *path_cursor = NULL;
	uint16_t wait_timer = 0, record_scroll = 0;

	wait_timer = current_object->sand_block_leader.wait_timer;
	current_object->sand_block_leader.wait_timer = wait_timer - 1u;
	if ((int16_t)wait_timer > 1)
	{
		sand_block_leader_move_step();
		return;
	}
	current_object->sand_block_leader.wait_timer = 0;
	path_cursor = object_sand_block_leader_path(current_object);
	record_scroll = path_cursor->position;
	if (game->scroll_position < record_scroll)
	{
		sand_block_leader_move_step();
		return;
	}
	if (path_cursor->catch_up_factor < 0)
	{
		delete_current_object();
		return;
	}
	current_object->sand_block_leader.screen_threshold = path_cursor->screen_threshold;
	current_object->sand_block_leader.catch_up_factor = path_cursor->catch_up_factor;
	current_object->sand_block_leader.base_speed = path_cursor->base_speed;
	current_object->sand_block_leader.wait_timer = path_cursor->wait;
	current_object->sand_block_leader.path = address_of(&path_cursor->wait) + 2u;
	sand_block_leader_move_step();
}

/* The leader's step: chaser_speed is base_speed on its side of screen_threshold, else the camera's
   ground speed x catch_up_factor >> 8 (at least base_speed); a hold ends after 0x300 of scroll or 0x100
   frames with players in play. After the wait it moves along its direction, centred on its floor block;
   y_int 0xA2B or less clears sand_block_leader_active. */
void sand_block_leader_move_step(void)
{
	uint16_t move_speed = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, slope_height = 0;
	const struct floor_block *block_record = NULL;
	uint8_t hold_timer = 0;

	find_floor(&ignored, &ignored_2, &ignored_3, &slope_height, &ignored_4);
	project_object(&ignored, &ignored_2);
	add_to_rider_list();
	if (current_object->sand_block_leader.holding_back == 0u)
	{
		switch (current_object->direction)
		{
		case 0:
		case 2:
		case 4:
			if (current_object->sand_block_leader.screen_threshold <= current_object->screen_x)
				move_speed = (uint16_t)current_object->sand_block_leader.base_speed;
			else
			{
				current_object->sand_block_leader.wait_timer = 0;
				if (current_object->sand_block_leader.holding_back != 0u)
				{
					current_object->sand_block_leader.holding_back = 0u;
					current_object->sand_block_leader.screen_threshold = current_object->sand_block_leader.saved_threshold;
					current_object->sand_block_leader.base_speed = current_object->sand_block_leader.saved_base_speed;
				}
				compute_camera_ground_speed(slope_height);
				move_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->sand_block_leader.catch_up_factor) >> 8;
				if ((int16_t)move_speed <= current_object->sand_block_leader.base_speed)
					move_speed = (uint16_t)current_object->sand_block_leader.base_speed;
			}
			break;
		case 1:
		case 3:
			if (current_object->sand_block_leader.screen_threshold < current_object->screen_x || current_object->screen_y > 0xE0)
			{
				current_object->sand_block_leader.wait_timer = 0;
				if (current_object->sand_block_leader.holding_back != 0u)
				{
					current_object->sand_block_leader.holding_back = 0u;
					current_object->sand_block_leader.screen_threshold = current_object->sand_block_leader.saved_threshold;
					current_object->sand_block_leader.base_speed = current_object->sand_block_leader.saved_base_speed;
				}
				compute_camera_ground_speed(slope_height);
				move_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->sand_block_leader.catch_up_factor) >> 8;
				if ((int16_t)move_speed <= current_object->sand_block_leader.base_speed)
					move_speed = (uint16_t)current_object->sand_block_leader.base_speed;
			}
			else
				move_speed = (uint16_t)current_object->sand_block_leader.base_speed;
			break;
		}
	}
	else if ((int16_t)(game->scroll_position - current_object->sand_block_leader.hold_start_position) >= 0x300)
	{
		current_object->sand_block_leader.holding_back = 0u;
		current_object->sand_block_leader.screen_threshold = current_object->sand_block_leader.saved_threshold;
		current_object->sand_block_leader.base_speed = current_object->sand_block_leader.saved_base_speed;
		compute_camera_ground_speed(slope_height);
		move_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->sand_block_leader.catch_up_factor) >> 8;
		if ((int16_t)move_speed <= current_object->sand_block_leader.base_speed)
			move_speed = (uint16_t)current_object->sand_block_leader.base_speed;
	}
	else
	{
		if (game->no_player_in_play != 0u)
			current_object->sand_block_leader.hold_timer = 0xFFu;
		hold_timer = current_object->sand_block_leader.hold_timer;
		current_object->sand_block_leader.hold_timer = hold_timer - 1u;
		if (hold_timer == 0u)
		{
			current_object->sand_block_leader.holding_back = 0u;
			current_object->sand_block_leader.screen_threshold = current_object->sand_block_leader.saved_threshold;
			current_object->sand_block_leader.base_speed = current_object->sand_block_leader.saved_base_speed;
			compute_camera_ground_speed(slope_height);
			move_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->sand_block_leader.catch_up_factor) >> 8;
			if ((int16_t)move_speed <= current_object->sand_block_leader.base_speed)
				move_speed = (uint16_t)current_object->sand_block_leader.base_speed;
		}
		else
		{
			switch (current_object->direction)
			{
			case 0:
			case 2:
			case 4:
				if (current_object->sand_block_leader.screen_threshold <= current_object->screen_x)
					move_speed = (uint16_t)current_object->sand_block_leader.base_speed;
				else
				{
					current_object->sand_block_leader.wait_timer = 0;
					if (current_object->sand_block_leader.holding_back != 0u)
					{
						current_object->sand_block_leader.holding_back = 0u;
						current_object->sand_block_leader.screen_threshold = current_object->sand_block_leader.saved_threshold;
						current_object->sand_block_leader.base_speed = current_object->sand_block_leader.saved_base_speed;
					}
					compute_camera_ground_speed(slope_height);
					move_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->sand_block_leader.catch_up_factor) >> 8;
					if ((int16_t)move_speed <= current_object->sand_block_leader.base_speed)
						move_speed = (uint16_t)current_object->sand_block_leader.base_speed;
				}
				break;
			case 1:
			case 3:
				if (current_object->sand_block_leader.screen_threshold < current_object->screen_x || current_object->screen_y > 0xE0)
				{
					current_object->sand_block_leader.wait_timer = 0;
					if (current_object->sand_block_leader.holding_back != 0u)
					{
						current_object->sand_block_leader.holding_back = 0u;
						current_object->sand_block_leader.screen_threshold = current_object->sand_block_leader.saved_threshold;
						current_object->sand_block_leader.base_speed = current_object->sand_block_leader.saved_base_speed;
					}
					compute_camera_ground_speed(slope_height);
					move_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->sand_block_leader.catch_up_factor) >> 8;
					if ((int16_t)move_speed <= current_object->sand_block_leader.base_speed)
						move_speed = (uint16_t)current_object->sand_block_leader.base_speed;
				}
				else
					move_speed = (uint16_t)current_object->sand_block_leader.base_speed;
				break;
			}
		}
	}
	game->chaser_speed = move_speed;
	if (current_object->sand_block_leader.wait_timer > 0)
	{
		if (current_object->y_int <= 0xA2B)
			game->sand_block_leader_active = 0u;
		return;
	}
	block_record = rom_pointer(game->floor_blocks + 2u + current_object->floor_block);
	switch (current_object->direction)
	{
	case 0:
	case 4:
		current_object->y += (uint32_t)game->chaser_speed << 12;
		current_object->x = (uint32_t)((int32_t)((uint32_t)block_record->x_max - block_record->x_min) >> 1) + block_record->x_min;
		if (current_object->y_int <= 0xA2B)
			game->sand_block_leader_active = 0u;
		return;
	case 1:
		current_object->y -= (uint32_t)game->chaser_speed << 12;
		current_object->x = (uint32_t)((int32_t)((uint32_t)block_record->x_max - block_record->x_min) >> 1) + block_record->x_min;
		if (current_object->y_int <= 0xA2B)
			game->sand_block_leader_active = 0u;
		return;
	case 2:
		current_object->x += (uint32_t)game->chaser_speed << 12;
		current_object->y = (uint32_t)((int32_t)((uint32_t)block_record->y_max - block_record->y_min) >> 1) + block_record->y_min;
		if (current_object->y_int <= 0xA2B)
			game->sand_block_leader_active = 0u;
		return;
	case 3:
		current_object->x -= (uint32_t)game->chaser_speed << 12;
		current_object->y = (uint32_t)((int32_t)((uint32_t)block_record->y_max - block_record->y_min) >> 1) + block_record->y_min;
		if (current_object->y_int <= 0xA2B)
			game->sand_block_leader_active = 0u;
		return;
	}
}

/* A sand block, a platform eaten by its leader: once the leader's y is inside it (y + hitbox_size_y -
   0x10), objects allowing, out come its cut face (sand_face_update) with sand streams, two clip entries
   and sound 0x11; then hitbox_size_y shrinks to the leader's y - y, the clip line at the leader, and at
   0 the face falls (flag 0x400) and the block goes. */
void sand_block_update(void)
{
	uint8_t sound_id = 0;
	uint16_t child = 0, part_scale = 0, span_y = 0;
	uint32_t blocks_left = 0, depth = 0, floor_z = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, part_cursor = 0, point_x = 0, point_y = 0, stream_parts_left = 0;
	struct object *object = NULL, *object_4 = NULL, *object_8 = NULL, *ignored_object = NULL;
	const struct sand_block_part_list *part_list = NULL;

	switch (current_object->sand_block.state)
	{
	case 0:
	case 4:
		project_object(&ignored, &ignored_2);
		current_object->sand_block.state++;
		current_player = object_as_player(current_object);
		current_player = object_as_player(object_parent(current_object));
		switch (current_object->direction)
		{
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
			break;
		}
		if (player_as_object(current_player)->y_int <= (int16_t)(current_object->y_int + current_object->hitbox_size_y - 0x10u))
			current_object->sand_block.state++;
		add_to_platform_list();
		update_screen_position(&ignored, &ignored_2);
		if ((uint16_t)(current_object->screen_x + 0x140u) >= 0x281u)
			return;
		depth = (uint16_t)(current_object->screen_y + current_object->sand_block.depth_offset - current_object->sprite_offset_y);
		current_object->draw_depth = depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 1:
		current_player = object_as_player(current_object);
		current_player = object_as_player(object_parent(current_object));
		switch (current_object->direction)
		{
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
			break;
		}
		if (player_as_object(current_player)->y_int <= (int16_t)(current_object->y_int + current_object->hitbox_size_y - 0x10u))
			current_object->sand_block.state++;
		add_to_platform_list();
		update_screen_position(&ignored, &ignored_2);
		if ((uint16_t)(current_object->screen_x + 0x140u) >= 0x281u)
			return;
		depth = (uint16_t)(current_object->screen_y + current_object->sand_block.depth_offset - current_object->sprite_offset_y);
		current_object->draw_depth = depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 2:
		if (game->free_object_stack < 2 || game->free_object_stack_2[0] < 3)
		{
			add_to_platform_list();
			update_screen_position(&ignored, &ignored_2);
			if ((uint16_t)(current_object->screen_x + 0x140u) >= 0x281u)
				return;
			depth = (uint16_t)(current_object->screen_y + current_object->sand_block.depth_offset - current_object->sprite_offset_y);
			current_object->draw_depth = depth;
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		current_object->sand_block.state++;
		allocate_object(&ignored, &object_4);
		object_4->sprite_flags = 0xD002u;
		object_set_handler(object_4, FUNCTION_sand_face_update);
		object_4->flags = 0u;
		object_4->speed_z = 0;
		object_4->sand_face.depth_offset = 0x70;
		object_4->animation_frame = 0u;
		object_4->animation_speed = 2u;
		object_4->animation_timer = 0;
		object_set_animation(object_4, sand_face_animation_data);
		object_4->x = current_object->x;
		object_4->y = current_object->y;
		object_4->sprite_offset_x = -6;
		object_4->sprite_offset_y = 0x10;
		object_4->z = current_object->z;
		object_set_parent(object_4, current_object);
		object_set_sand_block_face_object(current_object, object_4);
		object_8 = object_4;
		allocate_object_2(&ignored, &ignored_3, &object_4);
		move_halfwords_backward(address_of(object_4), sand_face_parts_ADDRESS, 9u);
		part_list = rom_pointer(program_halves32(&current_object->part_list));
		object_4->sprite_scale = part_list->first_palette;
		object_4->hitbox_size_x = part_list->first_palette;
		set_halves32(&object_8->part_list, address_of(object_4));
		allocate_object(&ignored, &object_4);
		object_4->sprite_flags = 0xD002u;
		object_set_handler(object_4, FUNCTION_sand_streams_update);
		object_4->flags = 0u;
		move_halfwords_backward(address_of(object_4) + 0x40u, sand_stream_parts_ADDRESS, 0x19u);
		set_halves32(&object_4->part_list, address_of(object_4) + 0x40u);
		part_scale = (uint16_t)mem_read32(program_halves32(&object_8->part_list) + 8u);
		part_cursor = program_halves32(&object_4->part_list);
		stream_parts_left = SPRITE_PART_LIST(part_cursor)->count;
		part_cursor += 2u;
		do
		{
			SPRITE_PART(part_cursor)->palette = part_scale;
			part_cursor += 8u;
			stream_parts_left--;
		} while (stream_parts_left != 0u);
		object_set_parent(object_4, object_8);
		object_set_child(object_8, object_4);
		blocks_left = 2u;
		object_4 = current_object;
		do
		{
			object_8 = object_4;
			allocate_object_2(&ignored, &ignored_3, &object_4);
			object = object_4;
			object->sprite_flags = 0x5000u;
			object->sprite_frame = 0xE0u;
			object->sprite_palette = 0u;
			object->sprite_scale = 0x140u;
			object->sprite_layer = 0u;
			object->screen_y = 0;
			object->screen_x = 0;
			object->hitbox_size_x = 0u;
			object_set_parent(object_4, object_8);
			object_set_child(object_8, object_4);
			blocks_left--;
		} while (blocks_left != 0u);
		if (current_object->screen_x <= 0x148 && current_object->screen_y <= 0x130)
		{
			sound_id = 0x11u;
			play_sound(sound_id, &ignored_2, &ignored_3);
		}
	case 3:
		update_screen_position(&ignored, &ignored_2);
		object = object_parent(current_object);
		span_y = (uint16_t)(object->y_int - current_object->y_int);
		current_object->hitbox_size_y = span_y;
		if ((int16_t)span_y > 0)
		{
			point_x = current_object->x + ((uint32_t)current_object->hitbox_size_x << 16);
			point_y = object->y;
			floor_z = current_object->floor_z;
			project_point(floor_z, &ignored_2, &point_x, &point_y);
			object_child(current_object)->sprite_scale = point_x;
			add_to_platform_list();
			if ((uint16_t)(current_object->screen_x + 0x140u) < 0x281u)
			{
				current_object->draw_depth = current_object->screen_y + current_object->sand_block.depth_offset - current_object->sprite_offset_y;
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
		object = object_sand_block_face_object(current_object);
		object->flags |= 0x400u;
		child = current_object->child;
		free_object_2(child);
		current_object = object_child(current_object);
		child = current_object->child;
		free_object_2(child);
		delete_current_object();
		return;
	}
}

/* The moving cut face of a sand block (a 2-part sprite): follows the leader's y and z, animated, at
   depth screen_y - 0x70. With flag 0x400 it falls (speed_z + 0x6000 a frame, sand_face_fall_animation)
   until screen y 0x150, then frees its part list, sets flag 0x400 on its streams and is removed. */
void sand_face_update(void)
{
	uint16_t part_list = 0;
	uint32_t depth = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	struct object *object = NULL, *ignored_object = NULL;

	if ((current_object->flags & 0x400u) == 0u)
	{
		object = object_parent(current_object);
		object = object_parent(object);
		current_object->y = object->y;
		current_object->z = object->z;
		animate_all_parts(&ignored, &ignored_3);
		project_object(&ignored_4, &ignored_5);
		depth = (uint16_t)(current_object->screen_y - current_object->sand_face.depth_offset);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	if (current_object->screen_y >= 0x150)
	{
		part_list = (uint16_t)program_halves32(&current_object->part_list);
		free_object_2(part_list);
		object = object_child(current_object);
		object->flags |= 0x400u;
		delete_current_object();
		return;
	}
	current_object->sand_face.depth_offset = 0x38;
	object_set_animation(current_object, sand_face_fall_animation_data);
	current_object->speed_z += 0x6000u;
	current_object->z += current_object->speed_z;
	animate_all_parts(&ignored, &ignored_3);
	project_object(&ignored_4, &ignored_5);
	depth = (uint16_t)(current_object->screen_y - current_object->sand_face.depth_offset);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Falling sand under a sand block's face: removed with flag 0x400; else at the face's screen position
   (less its sprite offsets), every part of its multi-part sprite showing sand_stream_frames[the face's
   animation_frame], at the face's depth. */
void sand_streams_update(void)
{
	uint16_t stream_frame = 0;
	uint32_t depth = 0, part_cursor = 0, parts_left = 0;
	struct object *object = NULL, *ignored_object = NULL;

	if ((current_object->flags & 0x400u) != 0u)
	{
		delete_current_object();
		return;
	}
	object = object_parent(current_object);
	current_object->screen_x = object->screen_x;
	current_object->screen_x -= object->sprite_offset_x;
	current_object->screen_y = object->screen_y;
	current_object->screen_y -= object->sprite_offset_y;
	stream_frame = sand_stream_frames[object->animation_frame];
	part_cursor = program_halves32(&current_object->part_list);
	parts_left = SPRITE_PART_LIST(part_cursor)->count;
	part_cursor += 2u;
	do
	{
		SPRITE_PART(part_cursor)->frame = stream_frame;
		part_cursor += 8u;
		parts_left--;
	} while (parts_left != 0u);
	depth = (uint16_t)(object->screen_y - object->sand_face.depth_offset);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* When a player starts sinking in quicksand, within 8 of its centre (check_player_contacts), with 4
   objects free: two swirls at the player, 8 lower, from sink_swirl_effects: a streak (palette 0x1210,
   its depth offset, handler sink_swirl_start) with a sand puff part (palette 0x1230) each. */
struct object *spawn_sink_swirl(struct object *allocated)
{
	uint32_t ignored = 0, swirls_left = 0;
	struct object *object = NULL;
	const struct sink_swirl_effect *effect_record = NULL;

	if (game->free_object_stack < 4)
		return allocated;
	effect_record = sink_swirl_effects;
	swirls_left = 2u;
	do
	{
		allocate_object(&ignored, &allocated);
		allocated->sprite_flags = 0x1004u;
		allocated->sprite_palette = 0x1210u;
		allocated->flags_low = 0u;
		allocated->sprite_offset_x = 0;
		allocated->sprite_offset_y = 0;
		allocated->sink_swirl.depth_offset = effect_record->depth_offset;
		object_set_handler(allocated, FUNCTION_sink_swirl_start);
		allocated->animation = effect_record->streak_animation;
		allocated->animation_frame = 0xFFu;
		allocated->animation_speed = 0xAu;
		allocated->animation_timer = 0;
		allocated->x = current_object->x;
		allocated->y = current_object->y;
		allocated->z = current_object->z;
		allocated->z_int += 8u;
		object = allocated;
		take_free_object(&ignored, &allocated);
		allocated->sprite_flags = 0x1004u;
		allocated->sprite_palette = 0x1230u;
		allocated->flags_low = 0u;
		allocated->animation = effect_record->puff_animation;
		allocated->animation_frame = 0xFFu;
		allocated->animation_speed = 4u;
		allocated->animation_timer = 0;
		object_set_child(object, allocated);
		swirls_left--;
		effect_record++;
	} while (swirls_left != 0u);
	return allocated;
}

/* project_object, then sink_swirl_animate from this frame on. */
void sink_swirl_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	project_object(&ignored, &ignored_2);
	object_set_handler(current_object, FUNCTION_sink_swirl_animate);
	sink_swirl_animate();
}

/* Animates the swirl's streak and, at the same screen position, its sand puff part, both at depth
   screen_y + depth_offset; once the streak's animation reaches its last step it frees the puff and is
   removed. */
void sink_swirl_animate(void)
{
	struct object *ignored_object = NULL;
	uint32_t at_last_step = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	animate(&ignored, &ignored_2, &at_last_step);
	if ((uint8_t)at_last_step != 0u)
	{
		current_object = object_child(current_object);
		push_free_object();
		delete_current_object();
		return;
	}
	update_screen_position(&ignored_3, &ignored);
	current_object = object_child(current_object);
	animate(&ignored, &ignored_2, &ignored_4);
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	depth = (uint16_t)(current_object->screen_y + object_cursor->sink_swirl.depth_offset);
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_cursor;
	depth = (uint16_t)(current_object->screen_y + current_object->sink_swirl.depth_offset);
	queue_sprite_at_depth(&ignored_object, &depth);
}
