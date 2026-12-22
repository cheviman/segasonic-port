/**
 *    Name:        objects/stage_04.c
 *    Description: stage 4's objects: the vines, the catapults, arrow boards, pebbles, the propped board, boulders, the door wall at the start and the rollers behind it, the fireball emitter and the bouncing fireballs, the electric fence and the flame machine at the end
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up a vine: segment_count - 1 pieces (sprite 0x6E68), then the bar, a two-part object (sprite
   0x6E70, kind 0xA, vine_bar_update, its part the shadow 0x5D90) chained after them, current_player
   serving as the chain's last link; speed = phase_step << 16, base_x = x, depth_offset = segment_count *
   8, floor_z = z; then vine_swing. */
void vine_init(void)
{
	uint32_t first = 0, block = 0, free_count = 0, ignored = 0, ignored_2 = 0, spawned = 0;
	struct object *object = NULL, *object_2 = NULL, *object_4 = NULL;
	uint16_t speed_x_fraction = 0;

	current_object->flags = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->speed_z = 0x3FF;
	current_object->vine_init.base_x = current_object->x;
	current_object->speed = (uint32_t)current_object->vine_init.phase_step << 16;
	current_object->speed_x_int = current_object->vine_init.segment_count;
	current_object->speed_x_fraction = current_object->speed_x_int;
	current_object->vine_init.depth_offset = current_object->speed_x_int * 8u;
	game->spawn_count = current_object->speed_x_int;
	game->spawn_count--;
	add_pieces_to_current_object(&spawned, &free_count, &first, &block);
	if (spawned == 0u)
		return;
	object_4 = pointer_if_any(block);
	game->spawn_count = 2u;
	{
		uint32_t result_object = address_of(object_2);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_vine_init, &spawned, &ignored, &free_count, &result_object, &block);
		object_2 = pointer_if_any(result_object);
	}
	if ((uint8_t)spawned == 0u)
		return;
	object_set_child(object_4, object_2);
	object_set_parent(object_2, object_4);
	object_set_vine_bar_vine(object_2, object_cursor);
	object_2->hitbox_size_x = 0x14u;
	object_2->hitbox_height = 8u;
	object_2->kind = 0xAu;
	object_2->vine_bar.anchor_z = object_cursor->z_int;
	object_set_handler(object_2, FUNCTION_vine_bar_update);
	object_2 = object_child(object_2);
	object_2->sprite_scale = 0x100u;
	object_2->sprite_frame = 0x5D90u;
	object_2->sprite_palette = 0x7A0u;
	object_2->sprite_flags = 8u;
	object_set_handler(current_object, FUNCTION_vine_swing);
	current_object->speed_x_fraction = current_object->speed_x_int;
	current_player = object_as_player(current_object);
	object = object_from_link(current_object->child);
	do
	{
		object->projected_y = object_cursor->projected_y;
		object->sprite_flags = 0u;
		object->sprite_palette = 0x8350u;
		object->sprite_frame = 0x6E68u;
		object_set_child(player_as_object(current_player), object);
		object_set_parent(object, player_as_object(current_player));
		current_player = object_as_player(object);
		object = object_child(object);
		speed_x_fraction = current_object->speed_x_fraction;
		current_object->speed_x_fraction = speed_x_fraction - 1u;
	} while ((int16_t)speed_x_fraction > 1);
	player_as_object(current_player)->sprite_frame = 0x6E70u;
	player_as_object(current_player)->sprite_palette = 0x10E0u;
	current_object->floor_z = current_object->z;
	project_object(&ignored_2, &ignored);
}

/* Swings the vine: its phase (speed_z) grows by speed, the curl speed_y = sine_table[phase] *
   curl_scale; each segment steps 0x18 * the sine and cosine of an angle growing by the curl in x and z,
   leaving the vine's x and z at the tip. holding is 0 only at phase 0x9F-0x110 without
   vines_hold_players. Deleted at screen_x +-0x200 (vines_hold_players = 0xFF). */
void vine_swing(void)
{
	struct object *ignored_object = NULL;
	uint8_t bucket = 0;
	uint16_t screen_x = 0;
	uint32_t r8 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, in_front = 0, point_x = 0, point_y = 0, segment_depth = 0, z = 0;
	uint16_t speed_x_fraction = 0;

	current_object->vine_swing.holding = 1u;
	if (game->vines_hold_players == 0u && current_object->speed_z_int >= 0x9F && current_object->speed_z_int <= 0x110)
		current_object->vine_swing.holding = 0u;
	screen_x = (uint16_t)current_object->screen_x;
	if ((int16_t)screen_x >= 0x200 || (int16_t)screen_x <= -0x200)
	{
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		game->vines_hold_players = 0xFFu;
		return;
	}
	current_object->speed_z += current_object->speed;
	current_object->speed_z_int &= 0x3FFu;
	current_object->speed_y = (uint32_t)sine_table[(uint16_t)current_object->speed_z_int] * current_object->vine_swing.curl_scale;
	current_object->z = current_object->floor_z;
	update_screen_position(&ignored, &ignored_4);
	in_front = 0u;
	if ((int16_t)(uint16_t)(object_cursor->vine_swing.segment_angle >> 16u) >= 0x100 && (int16_t)(uint16_t)(object_cursor->vine_swing.segment_angle >> 16u) < 0x300)
		in_front = 1u;
	current_object->vine_swing.segment_angle = 0u;
	current_object->x = current_object->vine_swing.base_x;
	current_object->speed_x_fraction = current_object->speed_x_int;
	object_cursor->vine_swing.segment_angle += object_cursor->speed_y;
	do
	{
		current_object = object_child(current_object);
		object_cursor->vine_swing.segment_angle += object_cursor->speed_y;
		object_cursor->vine_swing.segment_angle &= 0x3FFFFFFu;
		r8 = (uint16_t)(object_cursor->vine_swing.segment_angle >> 16u);
		object_cursor->x += sine_table[r8] * 0x18u;
		point_x = object_cursor->x;
		object_cursor->z += cosine_table[r8] * 0x18u;
		z = object_cursor->z;
		point_y = object_cursor->y;
		project_point(z, &ignored_4, &point_x, &point_y);
		current_object->screen_x = point_x;
		current_object->screen_y = point_y;
		if (in_front == 0u)
		{
			segment_depth = (uint16_t)(object_cursor->screen_y - (object_cursor->x_int - (uint16_t)(object_cursor->vine_swing.base_x >> 16u)) + object_cursor->vine_swing.depth_offset);
			queue_sprite_at_depth(&ignored_object, &segment_depth);
		}
		else
		{
			bucket = 0u;
			queue_sprite_in_bucket(bucket);
		}
		speed_x_fraction = object_cursor->speed_x_fraction;
		object_cursor->speed_x_fraction = speed_x_fraction - 1u;
	} while ((int16_t)speed_x_fraction > 1);
}

/* The bar at the vine's tip: the vine's x, y, z and holding, moved to match where vine_swing drew it;
   touchable and in the rider list (players jumping into it are held until holding is 0), its height
   reaching its floor (up to 0x50). Its shadow while on a platform; "CATCH!!" (spawn_sign kind 7) while
   holding is 1 over a floor. */
void vine_bar_update(void)
{
	uint16_t height = 0, kind = 0, screen_dy = 0, screen_x = 0, x_int = 0, y_int = 0, z = 0;
	uint32_t cursor = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	struct object *vine = NULL;

	current_object->vine_bar.holding = object_vine_bar_vine(current_object)->vine_swing.holding;
	if ((current_object->flags & 8u) != 0u && current_object->floor_z_int < 0x800)
	{
		current_object = object_child(object_cursor);
		current_object->screen_x = object_cursor->screen_x;
		current_object->screen_y = object_cursor->screen_y;
		current_object->screen_y += object_cursor->floor_z_int - object_cursor->z_int;
		queue_sprite(0u);
		current_object = object_cursor;
	}
	vine = object_vine_bar_vine(current_object);
	current_object->x = vine->x;
	current_object->y = vine->y;
	current_object->z = vine->z;
	screen_x = (uint16_t)current_object->screen_x;
	screen_dy = (uint16_t)current_object->screen_y;
	project_object(&ignored_2, &ignored);
	screen_dy -= current_object->screen_y;
	current_object->projected_x += screen_x - current_object->screen_x;
	current_object->projected_y_int += screen_dy;
	unproject_object(&ignored_2, &ignored_3, &ignored_4, &cursor);
	height = (object_cursor->floor_z_int - object_cursor->z_int) & 0x7Fu;
	if ((int16_t)height > 0x50)
	{
		object_cursor->hitbox_centre_y = 0;
		object_cursor->hitbox_height = 8u;
	}
	else
	{
		object_cursor->hitbox_centre_y = (uint8_t)height;
		object_cursor->hitbox_height = height;
	}
	current_object->health = 0x7F;
	add_to_touchable_list(height);
	add_to_rider_list();
	current_object = object_cursor;
	if (current_object->floor_z_int < 0x800 && object_vine_bar_vine(current_object)->vine_swing.holding == 1u)
	{
		x_int = (uint16_t)current_object->x_int;
		y_int = (uint16_t)current_object->y_int;
		kind = 7u;
		z = (uint16_t)(current_object->z_int + 0x14u);
		spawn_sign(x_int, y_int, kind, z, &ignored, &cursor);
	}
}

/* The invisible scroll stop at the vines: sets vines_hold_players, so held players cannot let go of the
   bars, and starts vine_scroll_stop_wait. */
void vine_scroll_stop_init(void)
{
	game->vines_hold_players = 1u;
	object_set_handler(current_object, FUNCTION_vine_scroll_stop_wait);
	vine_scroll_stop_wait();
}

/* Stops the scroll (scroll_mode and saved_scroll_mode 1) once scroll_position reaches spawn_arg_1 and
   goes on to vine_scroll_stop_hold. Before that position it already runs vine_scroll_stop_hold every
   frame, which can restart the scroll and skip the stop. */
void vine_scroll_stop_wait(void)
{
	if ((int16_t)game->scroll_position < (int16_t)current_object->spawn_arg_1)
	{
		vine_scroll_stop_hold();
		return;
	}
	game->scroll_mode = 1u;
	game->saved_scroll_mode = 1u;
	object_set_handler(current_object, FUNCTION_vine_scroll_stop_hold);
	vine_scroll_stop_hold();
}

/* Restarts the scroll (scroll_mode and saved_scroll_mode 0, scroll_speed 8) and goes on to
   vine_scroll_stop_end once every player's object (vine_scroll_stop_player_blocks) is out (flags 0x400),
   held on a bar (flags 0x10000) or at x_int -0x120 or more; until then it runs vine_scroll_stop_end's
   check. */
void vine_scroll_stop_hold(void)
{
	uint32_t all_clear = 0, player_index = 0;
	struct object *player_object_2 = NULL;
	struct player *player_object = NULL;

	player_index = 3u;
	all_clear = 1u;
	do
	{
		player_index--;
		if (player_index == 0xFFFFFFFFu)
		{
			if (all_clear == 0u)
			{
				vine_scroll_stop_end();
				return;
			}
			game->scroll_mode = 0u;
			game->saved_scroll_mode = 0u;
			game->scroll_speed = 8u;
			object_set_handler(current_object, FUNCTION_vine_scroll_stop_end);
			vine_scroll_stop_end();
			return;
		}
		player_object = pointer_if_any(GAME_VARIABLES + vine_scroll_stop_player_blocks[player_index]);
		player_object_2 = player_linked_object(player_object);
	} while ((player_object_2->flags & 0x400u) != 0u || (player_object_2->flags & 0x10000u) != 0u || player_object_2->x_int >= -0x120);
	all_clear = 0u;
	if (all_clear == 0u)
	{
		vine_scroll_stop_end();
		return;
	}
	game->scroll_mode = 0u;
	game->saved_scroll_mode = 0u;
	game->scroll_speed = 8u;
	object_set_handler(current_object, FUNCTION_vine_scroll_stop_end);
	vine_scroll_stop_end();
}

/* Once scroll_position passes spawn_arg_2: scroll_mode and saved_scroll_mode 7 (follow the players),
   vines_hold_players = 0, and the stop object deletes itself. */
void vine_scroll_stop_end(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if ((int16_t)current_object->spawn_arg_2 < (int16_t)game->scroll_position)
	{
		game->scroll_mode = 7u;
		game->saved_scroll_mode = 7u;
		game->vines_hold_players = 0u;
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
	}
}

/* Builds the machine at the end of stage 4 as one chain from the box (sprite 0x6258, kind 0xC, health
   0x28, time_left 0xE10, flame_machine_update): its floor piece, the capsule's two pieces and shadow,
   the back wall with two rods, two arms (arm_index 0 and 1, side 1 and -1) and two cannons (spawn_arg_1
   0 and 1). flame_machine_flags = 2. */
void flame_machine_init(void)
{
	uint32_t block = 0, free_count = 0, ignored = 0, ignored_2 = 0;
	struct object *back_wall = NULL, *object = NULL, *object_4 = NULL;

	game->flame_machine_flags = 0u;
	current_object->sprite_frame = 0x6258u;
	current_object->sprite_palette = 0x91F0u;
	current_object->sprite_flags = 0u;
	current_object->flags |= 2u;
	current_object->hitbox_size_x = 0x116u;
	current_object->hitbox_size_y = 0x70u;
	current_object->hitbox_offset_x = -0x7F;
	current_object->hitbox_offset_y = 4;
	current_object->hitbox_height = 0x100u;
	current_object->kind = 0xCu;
	current_object->health = 0x28;
	current_object->flame_machine_init.time_left = 0xE10u;
	object_set_handler(current_object, FUNCTION_flame_machine_update);
	current_object = object_child(current_object);
	current_object->sprite_frame = 0x6260u;
	current_object->sprite_flags = 8u;
	current_object = object_child(current_object);
	current_object->sprite_frame = 0x6B20u;
	current_object->sprite_palette = 0x9240u;
	current_object = object_child(current_object);
	current_object->sprite_frame = 0x6B18u;
	current_object->sprite_palette = 0x9230u;
	current_object = object_child(current_object);
	current_object->sprite_frame = 0x6970u;
	current_object->sprite_palette = 0x9FFEu;
	object = current_object;
	game->spawn_count = 3u;
	{
		uint32_t result_object_4 = address_of(object_4);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_flame_machine_init, &ignored, &ignored_2, &free_count, &result_object_4, &block);
		object_4 = pointer_if_any(result_object_4);
	}
	object_set_child(object, object_4);
	copy_position_to(object_4);
	object_4->sprite_frame = 0x6268u;
	object_4->sprite_palette = 0x9200u;
	object_4->sprite_flags = 0u;
	object_set_handler(object_4, FUNCTION_flame_machine_back_wall_update);
	back_wall = object_4;
	object_4 = object_child(object_4);
	object_4->sprite_palette = 0x91E0u;
	object_4->sprite_flags = 5u;
	object_4 = object_child(object_4);
	object_4->sprite_palette = 0x91E0u;
	object_4->sprite_flags = 5u;
	object = object_4;
	game->spawn_count = 2u;
	{
		uint32_t result_object_7 = address_of(object_4);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_flame_machine_init_2, &ignored, &ignored_2, &free_count, &result_object_7, &block);
		object_4 = pointer_if_any(result_object_7);
	}
	copy_position_to(object_4);
	object_set_child(object, object_4);
	object_set_parent(object_4, back_wall);
	object_4->spawn_arg_1 = 0xFFF5u;
	object_4->spawn_arg_2 = 0x36u;
	object_4->sprite_palette = 0x9220u;
	object_4->flame_machine_arm.side = 1;
	object_4->flame_machine_arm.arm_index = 0u;
	object_set_handler(object_4, FUNCTION_flame_machine_arm_update);
	object_4 = object_child(object_4);
	object_4->sprite_palette = 0x9220u;
	object = object_4;
	game->spawn_count = 2u;
	{
		uint32_t result_object_9 = address_of(object_4);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_flame_machine_init_3, &ignored, &ignored_2, &free_count, &result_object_9, &block);
		object_4 = pointer_if_any(result_object_9);
	}
	copy_position_to(object_4);
	object_set_child(object, object_4);
	object_set_parent(object_4, back_wall);
	object_4->spawn_arg_1 = 0x40u;
	object_4->spawn_arg_2 = 0x11u;
	object_4->sprite_palette = 0x9220u;
	object_4->flame_machine_arm.side = -1;
	object_4->flame_machine_arm.arm_index = 1u;
	object_set_handler(object_4, FUNCTION_flame_machine_arm_update);
	object_4 = object_child(object_4);
	object_4->sprite_palette = 0x9220u;
	r14 = address_of(object_4);
	game->spawn_count = 2u;
	spawn_objects(FUNCTION_SPAWNED_BY_flame_machine_init_4, &ignored, &object_4, &block);
	object_set_child(OBJECT(r14), object_4);
	copy_position_to(object_4);
	object_4->projected_x += 0x29u;
	object_4->projected_y_int -= 0x7Eu;
	object_4->sprite_frame = 0x61C8u;
	object_4->sprite_palette = 0x91D0u;
	object_4->sprite_flags = 8u;
	object_4->spawn_arg_1 = 0u;
	object_4->flags |= 2u;
	object_4->hitbox_size_x = 0x11Eu;
	object_4->hitbox_size_y = 0x30u;
	object_4->hitbox_offset_x = -0x33;
	object_4->hitbox_offset_y = 0x68;
	object_4->hitbox_height = 0x50u;
	object_4->kind = 0xCu;
	object_set_handler(object_4, FUNCTION_flame_machine_cannon_update);
	object_4 = object_child(object_4);
	copy_position_to(object_4);
	object_4->projected_x -= 0x63u;
	object_4->projected_y_int += 0x15u;
	object_4->sprite_frame = 0x61D0u;
	object_4->sprite_palette = 0x91D0u;
	object_4->spawn_arg_1 = 1u;
	object_4->sprite_flags = 0u;
	object_4->flags |= 2u;
	object_4->hitbox_size_x = 0x11Eu;
	object_4->hitbox_size_y = 0x30u;
	object_4->hitbox_offset_x = -0x33;
	object_4->hitbox_offset_y = 0x68;
	object_4->hitbox_height = 0x50u;
	object_4->kind = 0xCu;
	object_set_handler(object_4, FUNCTION_flame_machine_cannon_update);
	game->flame_machine_flags |= 2u;
}

/* The box: time_left counts down while active_player_count is non-zero, and when it runs out the machine
   breaks (flame_machine_destroyed); otherwise flame_machine_draw. */
void flame_machine_update(void)
{
	uint16_t time_left = 0;

	if (game->active_player_count != 0u)
	{
		time_left = object_cursor->flame_machine_update.time_left;
		object_cursor->flame_machine_update.time_left = time_left - 1u;
		if (time_left == 0u)
		{
			flame_machine_destroyed(0u, 0u, 0u);
			return;
		}
	}
	flame_machine_draw();
}

/* Draws the box, touchable. A hit (health no longer previous_health) starts the flash:
   flame_machine_flags 0x1000, flame_machine_flash_step 4, sound 0x21, then per step a
   flame_machine_hit_palettes palette and sound 0x1E. Then its floor piece, the capsule (animated every
   other frame), its second piece and the shadow; at health 0, flame_machine_destroyed. */
void flame_machine_draw(void)
{
	struct object *ignored_object = NULL;
	uint8_t bucket = 0, sound_id = 0;
	uint32_t cursor = 0, block_offset = 0, depth = 0, ignored = 0, ignored_2 = 0, slope_height = 0;
	uint8_t flash_steps_left = 0, odd_frame = 0;
	uint16_t flash_count = 0;

	unproject_object(&ignored, &block_offset, &slope_height, &cursor);
	queue_sprite(0u);
	add_to_touchable_list(ignored);
	if ((uint8_t)current_object->flame_machine_update.previous_health != (uint8_t)current_object->health)
	{
		current_object->flame_machine_update.previous_health = current_object->health;
		game->flame_machine_flags |= 0x1000u;
		game->flame_machine_flash_step = 4;
		sound_id = 0x21u;
		play_sound(sound_id, &ignored_2, &block_offset);
	}
	if ((game->flame_machine_flags & 0x1000u) != 0u)
	{
		flash_count = current_object->flame_machine_update.flash_frame_count + 1u;
		current_object->flame_machine_update.flash_frame_count = flash_count;
		if (flash_count != 0u)
		{
			flash_steps_left = game->flame_machine_flash_step;
			game->flame_machine_flash_step = flash_steps_left - 1u;
			if (flash_steps_left == 0u)
				game->flame_machine_flags &= ~0x1000u;
			else
			{
				current_object->sprite_palette = flame_machine_hit_palettes[(uint8_t)game->flame_machine_flash_step];
				sound_id = 0x1Eu;
				play_sound(sound_id, &ignored_2, &block_offset);
			}
		}
	}
	current_object = object_child(current_object);
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	current_object->screen_x -= 2u;
	current_object->screen_y -= 0x40u;
	current_object->sprite_palette = object_cursor->sprite_palette;
	queue_sprite(ignored_2);
	current_object = object_child(current_object);
	current_object->direction_high++;
	odd_frame = current_object->direction_high & 1u;
	current_object->direction_high = odd_frame;
	if (odd_frame != 0u)
	{
		current_object->direction_low++;
		if ((int8_t)current_object->direction_low > 6)
			current_object->direction_low = 0u;
		current_object->sprite_frame = flame_machine_capsule_sprites[current_object->direction_low];
	}
	current_object->screen_x = object_cursor->screen_x;
	depth = (uint16_t)object_cursor->screen_y;
	current_object->screen_y = depth;
	current_object->screen_x += 0x2Du;
	current_object->screen_y += 0x1Fu;
	depth += 2u;
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_child(current_object);
	current_object->screen_x = object_cursor->screen_x;
	depth = (uint16_t)object_cursor->screen_y;
	current_object->screen_y = depth;
	current_object->screen_x += 0x2Du;
	current_object->screen_y += 0x2Bu;
	depth++;
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_child(current_object);
	bucket = place_sprite_at_cursor_floor();
	queue_sprite_in_bucket(bucket);
	if (object_cursor->health <= 0)
	{
		flame_machine_destroyed(block_offset, slope_height, cursor);
		return;
	}
}

/* The machine breaks: goal_unlocked = 0xFF, flame_machine_flags 0x100000 (destroyed), health 0. Every
   8th of its destroyed_frames an explosion (flame_machine_explosion_start) at a random spot over the
   box; at 0x130, flame_machine_remove and the wreck (flame_machine_wreck_draw) at projected 0x1B2F,
   0x14F. */
void flame_machine_destroyed(uint32_t free_count, uint32_t first, uint32_t block)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, spawned = 0;
	struct object *object = NULL, *object_4 = NULL;
	uint16_t explosion_phase = 0;

	game->goal_unlocked = 0xFFu;
	game->flame_machine_flags |= 0x100000u;
	current_object = object_cursor;
	current_object->health = 0;
	current_object->flame_machine_update.destroyed_frames++;
	if (current_object->flame_machine_update.destroyed_frames != 0x130u)
	{
		explosion_phase = current_object->flame_machine_update.destroyed_frames & 7u;
		spawned = explosion_phase;
		if (explosion_phase == 0u)
		{
			game->spawn_count = 1u;
			spawn_object_with_pieces(FUNCTION_SPAWNED_BY_flame_machine_destroyed, &spawned, &ignored, &free_count, &first, &block);
			if ((uint8_t)spawned == 0u)
				return;
			object_4 = pointer_if_any(first);
			copy_position_to(pointer_if_any(first));
			next_random(&first, &ignored_2, &ignored_3);
			first = first & ~0xFC00u;
			object_4->sprite_scale += first;
			first = first & ~0xFF80u;
			object_4->projected_y_int += 0x13u;
			object_4->projected_y_int += first;
			next_random(&first, &ignored_2, &ignored_3);
			object_4->projected_x += first & 0x7Fu;
			object_4->projected_x -= 0x53u;
			object_set_handler(object_4, FUNCTION_flame_machine_explosion_start);
			return;
		}
		return;
	}
	object_set_handler(current_object, FUNCTION_flame_machine_remove);
	game->spawn_count = 3u;
	{
		uint32_t result_object = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_flame_machine_destroyed_2, &ignored_4, &ignored, &free_count, &result_object, &block);
		object = pointer_if_any(result_object);
	}
	object->projected_x = 0x1B2F;
	object->projected_y_int = 0x14F;
	object->z = 0;
	object->sprite_frame = 0x8360u;
	object->sprite_palette = 0x87D0u;
	object_set_handler(object, FUNCTION_flame_machine_wreck_draw);
	object = object_child(object);
	object->sprite_frame = 0x8370u;
	object->sprite_palette = 0x87E0u;
	object = object_child(object);
	object->sprite_frame = 0x8368u;
	object->sprite_palette = 0x87E0u;
	current_object = object_cursor;
}

/* Unused: an empty function, a lone return the original left between flame_machine_destroyed and
   flame_machine_remove. */
void flame_machine_update_spare_return(void)
{
}

/* The broken machine's last frame: electric_fence_state = 0xFF, so the electric fence's posts delete
   themselves, and the machine is deleted with all its parts. */
void flame_machine_remove(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	game->electric_fence_state = 0xFFu;
	delete_object_and_children(&ignored, &ignored_2, &ignored_3);
}

/* One of the breaking machine's explosions: speed 0x20, direction 0x80, 8 debris chunks (spawn_debris),
   then explode_object. */
void flame_machine_explosion_start(void)
{
	uint16_t count = 0;

	current_object->speed = 0x20;
	current_object->direction = 0x80u;
	count = 8u;
	r14 = address_of(spawn_debris(0u, count, 0u, pointer_if_any(r14)));
	explode_object();
}

/* The back wall: unless the machine is destroyed or an arm is active (0x10, 0x20), it steps
   flame_machine_back_wall_frames every 3 frames, placed by flame_machine_back_wall_offsets from the box,
   rods by flame_machine_rod_sprites. Frame 5 starts both arms; the cycle's end sets 4, 8 (fire), 0x400,
   0x800 (take discs), clears 0x200, pauses 0x1E frames. */
void flame_machine_back_wall_update(void)
{
	uint16_t rod_sprite = 0;
	uint32_t depth = 0, frame_index = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, wall_frame = 0;
	const struct flame_machine_offset *offset_record = NULL;
	struct object *object = NULL, *ignored_object = NULL;
	uint16_t next_phase = 0;

	if ((game->flame_machine_flags & 0x100000u) == 0u)
	{
		move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
		if ((game->flame_machine_flags & 0x10u) == 0u && (game->flame_machine_flags & 0x20u) == 0u)
		{
			if (current_object->flame_machine_back_wall.pause_timer > 0)
				current_object->flame_machine_back_wall.pause_timer--;
			else
			{
				current_object->flame_machine_back_wall.frame_phase++;
				next_phase = current_object->flame_machine_back_wall.frame_phase & 3u;
				current_object->flame_machine_back_wall.frame_phase = next_phase;
				if (next_phase == 0u)
				{
					current_object->flame_machine_back_wall.frame_phase = 1u;
					current_object->flame_machine_back_wall.frame_index++;
					frame_index = (uint8_t)current_object->flame_machine_back_wall.frame_index;
					if ((int8_t)frame_index > 9)
					{
						frame_index = 0u;
						current_object->flame_machine_back_wall.frame_index = 0;
						current_object->flame_machine_back_wall.pause_timer = 0x1E;
						game->flame_machine_flags |= 4u;
						game->flame_machine_flags |= 8u;
						game->flame_machine_flags |= 0x400u;
						game->flame_machine_flags |= 0x800u;
						game->flame_machine_flags &= ~0x200u;
					}
					wall_frame = flame_machine_back_wall_frames[frame_index];
					current_object->flame_machine_back_wall.frame = wall_frame;
					rod_sprite = flame_machine_rod_sprites[wall_frame];
					current_object = object_child(current_object);
					current_object->sprite_frame = rod_sprite;
					current_object = object_child(current_object);
					current_object->sprite_frame = rod_sprite;
					offset_record = &flame_machine_back_wall_offsets[(int32_t)wall_frame];
					current_object = object_parent(object_cursor);
					object_cursor->projected_x = current_object->projected_x;
					object_cursor->projected_y = current_object->projected_y;
					object_cursor->projected_x += offset_record->dx;
					object_cursor->projected_y_int += offset_record->dy;
					if (wall_frame == 5u)
					{
						game->flame_machine_flags |= 0x10u;
						game->flame_machine_flags |= 0x20u;
					}
				}
			}
		}
	}
	current_object = object_cursor;
	queue_sprite(wall_frame);
	if ((game->flame_machine_flags & 0x100000u) != 0u)
	{
		current_object = object_child(object_cursor);
		depth = (uint16_t)(object_cursor->screen_y + 1u);
		queue_sprite_at_depth(&ignored_object, &depth);
		current_object = object_child(current_object);
		depth = (uint16_t)(object_cursor->screen_y + 1u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	if (current_object->flame_machine_back_wall.frame == 5u)
		return;
	current_object = object_child(object_cursor);
	object = object_parent(object_cursor);
	current_object->screen_x = object->screen_x;
	current_object->screen_y = object->screen_y;
	current_object->screen_x += 0xEu;
	current_object->screen_y += 0x17u;
	current_object = object_child(current_object);
	current_object->screen_x = object->screen_x;
	current_object->screen_y = object->screen_y;
	current_object->screen_x += 0x36u;
	current_object->screen_y += 3u;
	current_object = object_child(object_cursor);
	depth = (uint16_t)(object_cursor->screen_y + 1u);
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_child(current_object);
	depth = (uint16_t)(object_cursor->screen_y + 1u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Arm arm_index, not run once the machine is destroyed: bit 0x400 << arm_index gives it a disc; with bit
   0x10 << arm_index (active) it steps flame_machine_arm_frames every other frame; frame 0xC sets bit
   0x40 << arm_index and it sways (sway_step) until sway_count passes 0x26, then 0x200 (discs dropped)
   and flame_machine_arm_rest; frame 0xD ends. */
void flame_machine_arm_update(void)
{
	uint32_t cursor = 0, block_offset = 0, frame_number = 0, ignored = 0, slope_height = 0;
	uint8_t odd_sway_frame = 0;
	uint16_t odd_frame = 0;

	if ((game->flame_machine_flags & 0x100000u) != 0u)
		return;
	unproject_object(&ignored, &block_offset, &slope_height, &cursor);
	if ((game->flame_machine_flags & shl32(1u, (int)(current_object->flame_machine_arm.arm_index + 0xAu))) != 0u)
		flame_machine_arm_take_disc(block_offset, slope_height, cursor);
	if ((game->flame_machine_flags & shl32(1u, (int)(current_object->flame_machine_arm.arm_index + 4u))) == 0u)
	{
		r14 = flame_machine_arm_draw(r14);
		return;
	}
	if ((game->flame_machine_flags & shl32(1u, (int)(current_object->flame_machine_arm.arm_index + 6u))) == 0u)
	{
		current_object->flame_machine_arm.frame_toggle++;
		odd_frame = current_object->flame_machine_arm.frame_toggle & 1u;
		current_object->flame_machine_arm.frame_toggle = odd_frame;
		if (odd_frame != 0u)
		{
			r14 = flame_machine_arm_draw(r14);
			return;
		}
		current_object->flame_machine_arm.frame_index++;
		frame_number = flame_machine_arm_frames[current_object->flame_machine_arm.frame_index];
		if (frame_number != 0xCu)
		{
			if (frame_number != 0xDu)
			{
				current_object->sprite_frame = flame_machine_arm_sprites[frame_number];
				current_object = object_child(current_object);
				current_object->sprite_frame = flame_machine_arm_part_sprites[frame_number];
				current_object = object_cursor;
				r14 = flame_machine_arm_draw(r14);
				return;
			}
			current_object->flame_machine_arm.frame_index = 0u;
			game->flame_machine_flags &= ~shl32(1u, (int)(current_object->flame_machine_arm.arm_index + 4u));
			r14 = flame_machine_arm_draw(r14);
			return;
		}
		game->flame_machine_flags |= shl32(1u, (int)(current_object->flame_machine_arm.arm_index + 6u));
		current_object->sprite_frame = flame_machine_arm_sprites[frame_number];
		current_object = object_child(current_object);
		current_object->sprite_frame = flame_machine_arm_part_sprites[frame_number];
		current_object = object_cursor;
		r14 = flame_machine_arm_draw(r14);
		return;
	}
	current_object->flame_machine_arm.sway_toggle++;
	odd_sway_frame = current_object->flame_machine_arm.sway_toggle & 1u;
	current_object->flame_machine_arm.sway_toggle = odd_sway_frame;
	if (odd_sway_frame != 0u)
	{
		r14 = flame_machine_arm_draw(r14);
		return;
	}
	current_object->flame_machine_arm.rest_timer = (current_object->flame_machine_arm.rest_timer & 0xFFu) | (((uint8_t)(current_object->flame_machine_arm.rest_timer >> 8u) + 1u & 0xFFu) << 8u);
	if ((int8_t)(uint8_t)(current_object->flame_machine_arm.rest_timer >> 8u) > 0x26)
	{
		game->flame_machine_flags |= 0x200u;
		current_object->flame_machine_arm.rest_timer = 0x1E;
		object_set_handler(current_object, FUNCTION_flame_machine_arm_rest);
		flame_machine_arm_rest();
		return;
	}
	current_object->flame_machine_arm.sway_step++;
	current_object->flame_machine_arm.sway_step = current_object->flame_machine_arm.sway_step % 0x29u;
	current_object->flame_machine_arm.rest_timer = (current_object->flame_machine_arm.rest_timer & 0xFFu) | (((uint8_t)(current_object->flame_machine_arm.rest_timer >> 8u) + 1u & 0xFFu) << 8u);
	r14 = flame_machine_arm_draw(r14);
}

/* Holds the arm for rest_timer (0x1E) frames, then clears its sway bit in flame_machine_flags (0x40 <<
   arm_index) and goes back to flame_machine_arm_update. */
void flame_machine_arm_rest(void)
{
	current_object->flame_machine_arm.rest_timer--;
	if (current_object->flame_machine_arm.rest_timer > 0)
	{
		r14 = flame_machine_arm_draw(r14);
		return;
	}
	game->flame_machine_flags &= ~shl32(1u, (int)(current_object->flame_machine_arm.arm_index + 6u));
	current_object->flame_machine_arm.frame_toggle = 1u;
	object_set_handler(current_object, FUNCTION_flame_machine_arm_update);
	r14 = flame_machine_arm_draw(r14);
}

/* Places the arm at the back wall's projected position plus (spawn_arg_1, spawn_arg_2) and its sway
   offset (flame_machine_arm_sway_offsets[sway_step]) times side; queues it at the depth of the second
   arm's screen_y - 1, and its part at its screen position in bucket arm_index * 4. */
uint32_t flame_machine_arm_draw(uint32_t rod_depth)
{
	uint8_t bucket = 0;
	uint16_t side = 0, sway_dy = 0;
	uint32_t depth = 0;
	const struct flame_machine_arm_sway *sway_offset = NULL;
	struct object *object = NULL, *ignored_object = NULL;

	current_object = object_parent(object_cursor);
	object_cursor->projected_x = current_object->projected_x;
	object_cursor->projected_y = current_object->projected_y;
	object_cursor->projected_x += object_cursor->spawn_arg_1;
	object_cursor->projected_y_int += object_cursor->spawn_arg_2;
	current_object = object_cursor;
	sway_offset = &flame_machine_arm_sway_offsets[current_object->flame_machine_arm.sway_step];
	side = (uint16_t)current_object->flame_machine_arm.side;
	sway_dy = (uint16_t)((uint32_t)sway_offset->dy * side);
	current_object->projected_x += (uint32_t)sway_offset->dx * side;
	current_object->projected_y_int += sway_dy;
	object = object_parent(current_object);
	object = object_child(object);
	object = object_child(object);
	object = object_child(object);
	object = object_child(object);
	depth = (uint16_t)(object_child(object)->screen_y - 1u);
	rod_depth = (rod_depth & ~0xFFFFu) | depth;
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_child(current_object);
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	bucket = (uint8_t)((uint32_t)object_cursor->flame_machine_arm.arm_index << 2);
	queue_sprite_in_bucket(bucket);
	return rod_depth;
}

/* A cannon (spawn_arg 0 or 1): drawn, touchable (health 0x7F), flashing with the box
   (flame_machine_cannon_hit_palettes[flame_machine_flash_step]). When its fire bit (4 << spawn_arg) is
   set it spawns a flame (sprite 0x6910, kind 0x17) at flame_machine_flame_offsets[spawn_arg] with
   flame_machine_flame_burn and clears the bit. */
void flame_machine_cannon_update(void)
{
	uint32_t cursor = 0, block_offset = 0, fire_bit_or_spawned = 0, ignored = 0, ignored_2 = 0, slope_height = 0, spawn_arg = 0;
	const struct flame_machine_offset *offset_record = NULL;
	struct object *object = NULL;

	unproject_object(&ignored, &block_offset, &slope_height, &cursor);
	queue_sprite(0u);
	current_object->health = 0x7F;
	add_to_touchable_list(ignored);
	if (game->flame_machine_flash_step >= 0)
		current_object->sprite_palette = flame_machine_cannon_hit_palettes[(uint8_t)game->flame_machine_flash_step];
	fire_bit_or_spawned = current_object->spawn_arg_1 + 2u;
	if ((game->flame_machine_flags & shl32(1u, (int)(fire_bit_or_spawned))) == 0u)
		return;
	game->spawn_count = 2u;
	{
		uint32_t result_object = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_flame_machine_cannon_update, &fire_bit_or_spawned, &ignored_2, &block_offset, &result_object, &cursor);
		object = pointer_if_any(result_object);
	}
	if ((uint8_t)fire_bit_or_spawned != 0u)
	{
		copy_position_to(object);
		spawn_arg = current_object->spawn_arg_1;
		offset_record = &flame_machine_flame_offsets[(int32_t)spawn_arg];
		object->direction = flame_machine_flame_directions[spawn_arg];
		object->projected_x += offset_record->dx;
		object->projected_y_int += offset_record->dy;
		object->sprite_frame = 0x6910u;
		object->sprite_palette = 0x7B0u;
		object->flags |= 2u;
		object->hitbox_size_x = 0x30u;
		object->hitbox_size_y = 0xF8u;
		object->hitbox_offset_x = -8;
		object->hitbox_offset_y = -5;
		object->hitbox_height = 0x28u;
		object->kind = 0x17u;
		object->sprite_flags = 0xAu;
		object_set_handler(object, FUNCTION_flame_machine_flame_burn);
		object = object_child(object);
		object->sprite_palette = 0x9FFEu;
		object->sprite_flags = 0xAu;
		game->flame_machine_flags &= ~shl32(1u, (int)(spawn_arg + 2u));
	}
}

/* A cannon's flame: every other frame the next of flame_machine_flame_frames (kept in spawn_arg_2;
   sprites from flame_machine_flame_sprites), touchable on those frames from frame 2, deleted at frame
   0xB. Placed 0x20 above its z, its shadow on the floor at frames 2-4; explodes when the machine is
   destroyed. */
void flame_machine_flame_burn(void)
{
	struct object *ignored_object = NULL;
	uint8_t bucket = 0;
	uint32_t depth = 0, flame_frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t odd_frame = 0;

	object_cursor->z_int -= 0x20u;
	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	current_object->flame_machine_flame.frame_toggle++;
	odd_frame = current_object->flame_machine_flame.frame_toggle & 1u;
	current_object->flame_machine_flame.frame_toggle = odd_frame;
	if (odd_frame != 0u)
	{
		current_object->flame_machine_flame.frame_index++;
		flame_frame = flame_machine_flame_frames[current_object->flame_machine_flame.frame_index];
		current_object->spawn_arg_2 = flame_frame;
		current_object->sprite_frame = flame_machine_flame_sprites[flame_frame];
		if (flame_frame == 0xBu)
		{
			delete_object_and_children(&ignored, &ignored_2, &ignored_3);
			return;
		}
		if ((int16_t)current_object->spawn_arg_2 >= 2)
		{
			current_object->health = 0x7F;
			add_to_touchable_list(ignored);
		}
	}
	depth = (uint16_t)(current_object->screen_y + 0x60u);
	queue_sprite_at_depth(&ignored_object, &depth);
	if ((int16_t)current_object->spawn_arg_2 >= 2 && (int16_t)current_object->spawn_arg_2 <= 4)
	{
		current_object = object_child(current_object);
		current_object->sprite_frame = flame_machine_flame_shadow_sprites[object_cursor->spawn_arg_2 - 2u];
		bucket = place_sprite_at_cursor_floor();
		queue_sprite_in_bucket(bucket);
	}
	object_cursor->z_int += 0x20u;
	if ((game->flame_machine_flags & 0x100000u) == 0u)
		return;
	current_object = object_cursor;
	explode_object();
}

/* Hands the arm a spiked disc: a two-part object at the arm (sprite 0x6278, sprite_scale 0xC0, kind
   0x24, which hurts players; spawn_arg_1 = arm_index) with spiked_disc_hold, its part the shadow
   (0x6988); clears the arm's take-disc bit (0x400 << arm_index). */
void flame_machine_arm_take_disc(uint32_t free_count, uint32_t disc, uint32_t block)
{
	uint32_t disc_flag_bit = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL;

	game->spawn_count = 2u;
	{
		uint32_t result_object = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_flame_machine_arm_take_disc, &ignored, &ignored_2, &free_count, &result_object, &block);
		object = pointer_if_any(result_object);
	}
	copy_position_to(object);
	object->direction = 0x200u;
	object->sprite_scale = 0xC0u;
	object->sprite_frame = 0x6278u;
	object->sprite_palette = 0x1210u;
	object->sprite_flags = 0u;
	object->flags |= 2u;
	object->hitbox_size_x = 0x18u;
	object->hitbox_size_y = 0x3Cu;
	object->hitbox_offset_x = -0x31;
	object->hitbox_offset_y = 3;
	object->hitbox_height = 0x28u;
	object->kind = 0x24u;
	object_set_handler(object, FUNCTION_spiked_disc_hold);
	disc_flag_bit = current_object->flame_machine_arm.arm_index + 0xAu;
	object->spawn_arg_1 = current_object->flame_machine_arm.arm_index;
	game->flame_machine_flags &= ~shl32(1u, (int)(disc_flag_bit));
	object = object_child(object);
	object->sprite_frame = 0x6988u;
	object->sprite_palette = 0x9FFEu;
}

/* Holds the disc on its arm (its parent): the arm's position (copy_position_to_cursor) plus
   spiked_disc_hold_offsets[the arm's frame_index] in projected x and z, arm_frame keeping that frame.
   Once flame_machine_flags has 0x200 (discs dropped) it goes on to spiked_disc_drop. */
void spiked_disc_hold(void)
{
	uint32_t arm_frame_index = 0;
	const struct spiked_disc_hold_offset *offset_record = NULL;

	if ((game->flame_machine_flags & 0x200u) != 0u)
		object_set_handler(current_object, FUNCTION_spiked_disc_drop);
	current_object = object_parent(object_cursor);
	copy_position_to_cursor();
	arm_frame_index = current_object->flame_machine_arm.frame_index;
	object_cursor->spiked_disc.arm_frame = arm_frame_index;
	offset_record = &spiked_disc_hold_offsets[(int32_t)arm_frame_index];
	object_cursor->projected_x += offset_record->dx;
	object_cursor->z_int += offset_record->dz;
	current_object = object_cursor;
	spiked_disc_draw_held();
}

/* Lets the dropped disc fall to its floor (fall_to_floor), then goes on to spiked_disc_roll; drawn by
   spiked_disc_draw_held. */
void spiked_disc_drop(void)
{
	uint32_t height = 0, ignored = 0, ignored_2 = 0;

	fall_to_floor(&height, &ignored, &ignored_2);
	if (height != 0u)
	{
		spiked_disc_draw_held();
		return;
	}
	object_set_handler(current_object, FUNCTION_spiked_disc_roll);
	spiked_disc_draw_held();
}

/* Moves the disc (move_object_projected) and queues it in bucket (spawn_arg_1 + 1) * 2, then its shadow
   and spiked_disc_spin. The test for arm frame 8 reads arm_frame as a halfword with spin_toggle's low
   byte, 1 after the disc's first frame, so from then on the shadow is drawn whatever the frame. */
void spiked_disc_draw_held(void)
{
	uint8_t bucket = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
	bucket = (uint8_t)((current_object->spawn_arg_1 + 1u) * 2u);
	queue_sprite_in_bucket(bucket);
	if ((int16_t)(current_object->spiked_disc.arm_frame | ((uint32_t)(current_object->spiked_disc.spin_toggle & 0xFFu) << 8u)) >= 8)
	{
		spiked_disc_draw_shadow();
		return;
	}
	spiked_disc_spin();
}

/* Rolls toward the players: moves, falls to its floor and is deleted once off screen; else its speed is
   set along angle 0x154 at 0x300 (direction_to_speed) and it is queued at screen_y + 0x18, with its
   shadow, then spiked_disc_spin. */
void spiked_disc_roll(void)
{
	struct object *ignored_object = NULL;
	uint32_t deleted = 0, depth = 0, direction = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, speed = 0, speed_x = 0, speed_y = 0;

	move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
	fall_to_floor(&ignored, &ignored_5, &ignored_2);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted == 1u)
		return;
	direction = 0x154u;
	speed = 0x300u;
	direction_to_speed(speed, &direction, &speed_x, &speed_y);
	current_object->speed_x = speed_x;
	current_object->speed_y = speed_y;
	depth = (uint16_t)(current_object->screen_y + 0x18u);
	queue_sprite_at_depth(&ignored_object, &depth);
	spiked_disc_draw_shadow();
}

/* Draws the disc's shadow part at its floor (place_sprite_at_cursor_floor), 0x28 lower, then
   spiked_disc_spin. */
void spiked_disc_draw_shadow(void)
{
	uint8_t bucket = 0;

	current_object = object_child(current_object);
	bucket = place_sprite_at_cursor_floor();
	current_object->screen_y += 0x28u;
	queue_sprite_in_bucket(bucket);
	current_object = object_cursor;
	spiked_disc_spin();
}

/* Explodes the disc once the machine is destroyed. Else steps its spin through the four
   spiked_disc_sprites and makes it touchable (health 0x7F) and a rider; spin_toggle, set back to 1 each
   time, lets that happen every frame after the first instead of every other. */
void spiked_disc_spin(void)
{
	uint16_t odd_frame = 0;

	if ((game->flame_machine_flags & 0x100000u) != 0u)
	{
		explode_object();
		return;
	}
	current_object->spiked_disc.spin_toggle++;
	odd_frame = current_object->spiked_disc.spin_toggle & 1u;
	current_object->spiked_disc.spin_toggle = odd_frame;
	if (odd_frame == 0u)
	{
		current_object->spiked_disc.spin_toggle = 1u;
		current_object->spiked_disc.spin_frame++;
		current_object->spiked_disc.spin_frame &= 3u;
		current_object->sprite_frame = spiked_disc_sprites[current_object->spiked_disc.spin_frame];
		current_object->health = 0x7F;
		add_to_touchable_list(0u);
		add_to_rider_list();
	}
}

/* Stops the scroll (scroll_mode 1) once scroll_position reaches spawn_arg_1, then
   flame_machine_scroll_stop_hold. Object type 8, which no stage list spawns, so it never runs. */
void flame_machine_scroll_stop_wait(void)
{
	if ((int16_t)game->scroll_position < (int16_t)current_object->spawn_arg_1)
		return;
	game->scroll_mode = 1u;
	object_set_handler(current_object, FUNCTION_flame_machine_scroll_stop_hold);
	flame_machine_scroll_stop_hold();
}

/* Sets scroll_mode 7 (follow the players) every frame once flame_machine_flags has 0x100000 (the machine
   destroyed). Object type 8, which no stage list spawns. */
void flame_machine_scroll_stop_hold(void)
{
	if ((game->flame_machine_flags & 0x100000u) != 0u)
		game->scroll_mode = 7u;
}

/* The handler object_types gives type 9: an empty function. No stage list spawns the type. */
void object_type_9_idle(void)
{
}

/* The machine's wreck: the scorched ground (sprite 0x8360) in bucket 0xFE and two wrecked pieces at
   (0x6C, -0x66) and (-0x21, -0x27) from it in buckets 0xFD and 0xFC; deleted once map_screen_active is
   set. */
void flame_machine_wreck_draw(void)
{
	uint8_t bucket = 0;
	uint16_t offset_x = 0, offset_y = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (game->map_screen_active != 0u)
	{
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		return;
	}
	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	bucket = 0xFEu;
	queue_sprite_in_bucket(bucket);
	current_object = object_child(current_object);
	offset_x = 0x6Cu;
	offset_y = 0xFF9Au;
	place_sprite_near_cursor(offset_x, offset_y);
	bucket = 0xFDu;
	queue_sprite_in_bucket(bucket);
	current_object = object_child(current_object);
	offset_x = 0xFFDFu;
	offset_y = 0xFFD9u;
	place_sprite_near_cursor(offset_x, offset_y);
	bucket = 0xFCu;
	queue_sprite_in_bucket(bucket);
}

/* Builds the electric fence (electric_fence_state = 1): this post and extra_posts more, each a new
   two-part object fence_post_offsets[row_direction] from the one before (kept in current_player). A
   post: sprite 0x6CA8, kind 0xE, height 0x64, box by row_direction, fence_post_start; its part the arc
   (sprite 0x6C88, fence_arc_flags, arc_phase). */
void fence_post_init(void)
{
	uint16_t arc_phase = 0;
	uint32_t block = 0, free_count = 0, ignored = 0, row_direction = 0;
	const struct fence_offset *offset_record = NULL;
	const struct fence_post_box *box_record = NULL;
	const struct fence_post_box_offset *box_offset_record = NULL;
	struct object *object = NULL, *object_2 = NULL;
	uint32_t posts_left = 0;

	game->electric_fence_state = 1u;
	r14 = current_object->fence_post.extra_posts;
	row_direction = current_object->fence_post.row_direction;
	arc_phase = current_object->fence_post.arc_phase;
	for (;;)
	{
		current_object->sprite_frame = 0x6CA8u;
		current_object->sprite_palette = 0x9060u;
		current_object->flags |= 2u;
		current_object->hitbox_height = 0x64u;
		current_object->kind = 0xEu;
		box_record = &fence_post_boxes[(int32_t)row_direction];
		current_object->hitbox_size_x = box_record->size_x;
		current_object->hitbox_size_y = box_record->size_y;
		box_offset_record = &fence_post_box_offsets[(int32_t)row_direction];
		current_object->hitbox_offset_x = box_offset_record->x;
		current_object->hitbox_offset_y = box_offset_record->y;
		object_set_handler(current_object, FUNCTION_fence_post_start);
		object = object_child(current_object);
		object->direction = arc_phase;
		object->sprite_frame = 0x6C88u;
		object->sprite_palette = 0x9030u;
		object->sprite_flags = fence_arc_flags[row_direction];
		posts_left = r14;
		r14 = posts_left - 1u;
		if (posts_left == 0u)
			break;
		current_player = object_as_player(current_object);
		game->spawn_count = 2u;
		{
			uint32_t result_object = address_of(object);
			uint32_t result_object_2 = address_of(object_2);
			spawn_object_with_pieces(FUNCTION_SPAWNED_BY_fence_post_init, &result_object, &ignored, &free_count, &result_object_2, &block);
			object = pointer_if_any(result_object);
			object_2 = pointer_if_any(result_object_2);
		}
		if ((uint8_t)address_of(object) == 0u)
			break;
		object_2->screen_x = player_as_object(current_player)->screen_x;
		object_2->screen_y = player_as_object(current_player)->screen_y;
		object_2->projected_x = player_as_object(current_player)->projected_x;
		object_2->projected_y = player_as_object(current_player)->projected_y;
		object_2->z = player_as_object(current_player)->z;
		object_2->floor_z = player_as_object(current_player)->floor_z;
		object_2->spawn_arg_2 = player_as_object(current_player)->spawn_arg_2;
		offset_record = &fence_post_offsets[(int32_t)row_direction];
		object_2->projected_x += offset_record->dx;
		object_2->projected_y_int += offset_record->dy;
		current_object = object_2;
	}
}

/* Joins the rider list, places the post from its projected position (unproject_object) and goes on to
   fence_post_update. */
void fence_post_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	add_to_rider_list();
	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	object_set_handler(current_object, FUNCTION_fence_post_update);
}

/* While electric_fence_state is 1 it draws the post's arc toward the next post (fence_arc_offsets, the
   next of fence_arc_frames every other frame, the arc's handler_low the toggle) and the post; at 0xFF it
   deletes the post; any other value makes it a plain post (kind 5, box 0x1B x 0x19) left to
   fence_post_draw. */
void fence_post_update(void)
{
	struct object *ignored_object = NULL;
	uint16_t offset_x = 0, offset_y = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	const struct fence_offset *arc_offset_record = NULL;
	uint16_t odd_frame = 0;

	if (game->electric_fence_state == 1u)
	{
		current_object = object_child(current_object);
		arc_offset_record = &fence_arc_offsets[object_cursor->fence_post.row_direction];
		offset_x = arc_offset_record->dx;
		offset_y = arc_offset_record->dy;
		place_sprite_near_cursor(offset_x, offset_y);
		current_object->handler_low++;
		odd_frame = current_object->handler_low & 1u;
		current_object->handler_low = odd_frame;
		if (odd_frame == 0u)
		{
			current_object->direction++;
			current_object->direction &= 3u;
			current_object->sprite_frame = fence_arc_frames[current_object->direction];
		}
		depth = (uint16_t)(current_object->screen_y + 8u);
		queue_sprite_at_depth(&ignored_object, &depth);
		current_object = object_cursor;
		fence_post_draw();
		return;
	}
	if (game->electric_fence_state == 0xFFu)
	{
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		return;
	}
	current_object->kind = 5u;
	current_object->hitbox_size_x = 0x1Bu;
	current_object->hitbox_size_y = 0x19u;
	current_object->hitbox_offset_x = -9;
	current_object->hitbox_offset_y = -0x13;
	object_set_handler(current_object, FUNCTION_fence_post_draw);
	current_object = object_child(current_object);
	arc_offset_record = &fence_arc_offsets[object_cursor->fence_post.row_direction];
	offset_x = arc_offset_record->dx;
	offset_y = arc_offset_record->dy;
	place_sprite_near_cursor(offset_x, offset_y);
	current_object->handler_low++;
	odd_frame = current_object->handler_low & 1u;
	current_object->handler_low = odd_frame;
	if (odd_frame == 0u)
	{
		current_object->direction++;
		current_object->direction &= 3u;
		current_object->sprite_frame = fence_arc_frames[current_object->direction];
	}
	depth = (uint16_t)(current_object->screen_y + 8u);
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_cursor;
	fence_post_draw();
}

/* Places the post from its projected position, lets it fall to its floor and deletes it once off screen;
   else queues it, touchable (health 0x7F) and in the rider list. */
void fence_post_draw(void)
{
	uint32_t deleted = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	fall_to_floor(&ignored, &ignored_5, &ignored_2);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted != 1u)
	{
		queue_sprite(ignored_5);
		current_object->health = 0x7F;
		add_to_touchable_list(deleted);
		add_to_rider_list();
	}
}

/* A catapult of stage 4 that throws players along +x: keeps template offset 0 (spoon sprites
   0x6BE0-0x6C08, launch kind 6) in catapult.state and waits in the rider list for a platform
   (catapult_wait_for_platform). */
void catapult_x_start(void)
{
	current_object->catapult.state = 0u;
	current_object->flags = 0u;
	object_set_handler(current_object, FUNCTION_catapult_wait_for_platform);
	add_to_rider_list();
}

/* A catapult of stage 4 that throws players along +y: keeps template offset 0x1A (sprites 0x6C10-0x6C58
   with a separate base, launch kind 7) in catapult.state and waits in the rider list for a platform
   (catapult_wait_for_platform). */
void catapult_y_start(void)
{
	current_object->catapult.state = 0x1Au;
	current_object->flags = 0u;
	object_set_handler(current_object, FUNCTION_catapult_wait_for_platform);
	add_to_rider_list();
}

/* Stays in the rider list until it stands on a platform (flags 8), then sets rides_platform to 0xFF and
   sets itself up from the template offset kept in catapult.state (catapult_wait_for_platform_setup). */
void catapult_wait_for_platform(void)
{
	uint32_t state = 0;

	if ((current_object->flags & 8u) != 0u)
	{
		state = current_object->catapult.state;
		current_object->catapult.rides_platform = 0xFFu;
		catapult_wait_for_platform_setup(state, 0u);
		return;
	}
	add_to_rider_list();
}

/* Unused: sets up catapult_y_start's catapult at once, on the floor: rides_platform 0, flags 0,
   catapult_wait_for_platform_setup with template offset 0x1A and object. */
void catapult_y_start_on_floor(uint32_t object)
{
	uint32_t template_offset = 0;

	template_offset = 0x1Au;
	current_object->catapult.rides_platform = 0u;
	current_object->flags = 0u;
	catapult_wait_for_platform_setup(template_offset, object);
}

/* Unused: sets up catapult_x_start's catapult at once, on the floor: rides_platform 0, flags 0,
   catapult_wait_for_platform_setup with template offset 0 and object. */
void catapult_x_start_on_floor(uint32_t object)
{
	uint32_t template_offset = 0;

	current_object->catapult.rides_platform = 0u;
	current_object->flags = 0u;
	template_offset = 0u;
	catapult_wait_for_platform_setup(template_offset, object);
}

/* Sets the catapult up from object_pair_templates + template_offset (catapult_pair_template): handler,
   animation, launch_kind, anchored on its floor; with a catapult_launch_delays[sprite_frame] delay,
   state 4 as kind 5 until launch_position, else state 0 as launch_kind. Adds its base part (deleting
   itself when none is free) and, with a delay, a dummy part. */
void catapult_wait_for_platform_setup(uint32_t template_offset, uint32_t object)
{
	uint16_t launch_delay = 0;
	uint32_t frame = 0, free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, steps = 0;
	struct object *object_2 = NULL;
	const struct object_pair_template *template_cursor = NULL, *template_cursor_2 = NULL;

	template_cursor = record_at(object_pair_templates_data, template_offset);
	game->catapult_pair_template = address_of(template_cursor);
	current_object->handler = template_cursor->handler;
	current_object->animation = template_cursor->animation;
	current_object->sprite_offset_x = template_cursor->sprite_offset_x;
	current_object->sprite_offset_y = template_cursor->sprite_offset_y;
	current_object->catapult.launch_kind = template_cursor->launch_kind;
	current_object->sprite_flags = 0x1000u;
	current_object->hitbox_height = 0x20u;
	current_object->hitbox_size_x = 0x10u;
	current_object->hitbox_size_y = 0u;
	current_object->sprite_palette = 0x9000u;
	current_object->animation_frame = 0u;
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &object);
	current_object->z = current_object->floor_z;
	project_object(&ignored, &ignored_2);
	current_object->anchor_x = current_object->projected_x;
	current_object->anchor_y = current_object->projected_y_int;
	current_object->catapult.launch_position = game->scroll_position;
	launch_delay = catapult_launch_delays[current_object->sprite_frame];
	current_object->catapult.launch_position += launch_delay;
	current_object->kind = 5u;
	current_object->catapult.state = 4u;
	if (launch_delay == 0u)
	{
		current_object->kind = current_object->catapult.launch_kind;
		current_object->catapult.state = 0u;
	}
	frame = 0u;
	steps = current_object->animation + 2u;
	set_step_around_anchor(frame, rom_pointer(steps));
	if (game->free_object_stack < 1)
	{
		delete_current_object();
		return;
	}
	allocate_object(&ignored, &object_2);
	object_2->sprite_flags = 0x1000u;
	object_2->sprite_frame = current_object->sprite_frame;
	object_2->sprite_palette = 0x9000u;
	object_2->anchor_x = current_object->anchor_x;
	object_2->anchor_y = current_object->anchor_y;
	object_2->x = current_object->x;
	object_2->y = current_object->y;
	object_2->z = current_object->z;
	object_2->hitbox_height = current_object->hitbox_height;
	template_cursor_2 = rom_pointer(game->catapult_pair_template);
	object_2->hitbox_size_x = template_cursor_2->base_hitbox_size_x;
	object_2->hitbox_size_y = template_cursor_2->base_hitbox_size_y;
	object_2->hitbox_offset_x = template_cursor_2->base_hitbox_offset_x;
	object_2->hitbox_offset_y = template_cursor_2->base_hitbox_offset_y;
	object_2->handler = template_cursor_2->base_handler;
	object_2->animation = template_cursor_2->base_animation;
	object_2->flags = 2u;
	object_2->kind = 5u;
	object_2->sprite_offset_x = 0;
	object_2->sprite_offset_y = 0;
	object_set_parent(object_2, current_object);
	object_set_child(current_object, object_2);
	if (current_object->catapult.state != 0u)
	{
		allocate_object(&free_count, &object_2);
		if (free_count != 0u)
		{
			object_set_handler(object_2, FUNCTION_catapult_dummy_update);
			object_set_parent(object_2, current_object);
			object_2->x = current_object->x;
			object_2->y = current_object->y;
			object_2->flags = 0u;
			if (current_object->catapult.rides_platform != 0u)
			{
				object_2->flags |= 8u;
				object_2->platform = current_object->platform;
			}
		}
	}
}

/* Deletes the catapult and its base part once it has left the screen. Else runs catapult.state (0 and 5
   wait for a rider, 1 swing up, 2 hold, 3 swing down, 4 wait for the scroll) with current_player on the
   base part, takes its platform's z when rides_platform, is touchable and queued at screen_y - 0x14 (+
   0x14 in states 1-3). */
void catapult_update(void)
{
	struct object *object = NULL, *ignored_object = NULL;
	uint16_t depth_offset = 0;
	uint32_t depth = 0, ignored = 0, ignored_3 = 0, off_screen = 0, platform_z = 0;

	off_screen = check_left_screen();
	if ((uint8_t)off_screen != 0u)
	{
		object = object_child(current_object);
		delete_object(object, &ignored, &ignored_object);
		delete_current_object();
		return;
	}
	current_player = object_as_player(current_object);
	current_player = object_as_player(object_child(current_object));
	switch (current_object->catapult.state)
	{
	case 0:
		catapult_wait_for_rider();
		break;
	case 1:
		catapult_swing_up();
		break;
	case 2:
		catapult_hold_up();
		break;
	case 3:
		catapult_swing_down();
		break;
	case 4:
		catapult_wait_for_scroll();
		break;
	case 5:
		catapult_wait_for_rider();
		break;
	}
	if (current_object->catapult.rides_platform != 0u)
	{
		platform_z = object_platform(current_object)->z;
		current_object->floor_z = platform_z;
		current_object->z = platform_z;
	}
	update_screen_position(&ignored_3, &ignored);
	add_to_touchable_list(ignored_3);
	depth = (uint16_t)current_object->screen_y;
	depth_offset = 0xFFECu;
	if (current_object->catapult.state >= 1 && current_object->catapult.state <= 3)
		depth_offset = 0x14u;
	depth = (uint16_t)(depth + depth_offset);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Shows frame 1 (pressed) while touched (flags 4), else frame 0; touched with touch_distance at most
   0x211, it throws (catapult_launch). */
void catapult_wait_for_rider(void)
{
	uint32_t frame = 0, steps = 0;

	frame = 0u;
	if ((current_object->flags & 4u) != 0u)
		frame = 1u;
	current_object->animation_frame = frame;
	steps = current_object->animation + 2u;
	set_step_around_anchor(frame, rom_pointer(steps));
	if ((current_object->flags & 4u) == 0u || current_object->touch_distance > 0x211)
		return;
	catapult_launch();
}

/* Throws: state 1 from frame 1 at animation speed 3, forwards (flags 0x80 cleared), sound 0x1D. A player
   touching it in state 1 is launched (check_player_contacts). */
void catapult_launch(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	current_object->catapult.state = 1u;
	current_object->animation_timer = 0;
	current_object->animation_speed = 3u;
	current_object->animation_frame = 1u;
	current_object->flags &= ~0x80u;
	sound_id = 0x1Du;
	play_sound(sound_id, &ignored, &ignored_2);
}

/* Swings the spoon up around its anchor (animate_around_anchor); after the last step, state 2 with
   animation_speed 0x32 and animation_timer 3 for catapult_hold_up. */
void catapult_swing_up(void)
{
	uint32_t at_last_step = 0;

	at_last_step = animate_around_anchor();
	if ((int8_t)at_last_step < 0)
	{
		current_object->catapult.state++;
		current_object->animation_timer = 3;
		current_object->animation_speed = 0x32u;
	}
}

/* Holds the spoon up for animation_speed (0x32) frames, wobbling between frames 4 and 5 every 3 frames,
   the last 0x1E frames on frame 4; then state 3 from frame 4 at speed 4, animating backwards (flags
   0x80). The 4 it stores in those last frames goes to current_player, the base part (set by
   catapult_update), and catapult_base_update overwrites it. */
void catapult_hold_up(void)
{
	uint32_t frame = 0, steps = 0;
	uint8_t animation_speed = 0, animation_timer = 0;

	animation_speed = current_object->animation_speed;
	current_object->animation_speed = animation_speed - 1u;
	if ((int8_t)animation_speed <= 1)
	{
		current_object->catapult.state++;
		current_object->flags |= 0x80u;
		current_object->animation_timer = 0;
		current_object->animation_speed = 4u;
		current_object->animation_frame = 4u;
	}
	if ((int8_t)current_object->animation_speed <= 0x1E)
	{
		frame = 4u;
		player_as_object(current_player)->animation_frame = 4u;
		steps = current_object->animation + 2u;
		set_step_around_anchor(frame, rom_pointer(steps));
		return;
	}
	animation_timer = current_object->animation_timer;
	current_object->animation_timer = animation_timer - 1u;
	if ((int8_t)animation_timer > 1)
		return;
	current_object->animation_timer = 3;
	frame = 5u;
	if (current_object->animation_frame != 4u)
		frame = 4u;
	current_object->animation_frame = frame;
	steps = current_object->animation + 2u;
	set_step_around_anchor(frame, rom_pointer(steps));
}

/* Swings the spoon back down around its anchor; at frame 1 or below it shows frame 0 and goes back to
   state 0, its kind set back to launch_kind. */
void catapult_swing_down(void)
{
	uint32_t frame = 0, steps = 0;

	animate_around_anchor();
	if ((int8_t)current_object->animation_frame <= 1)
	{
		frame = 0u;
		steps = current_object->animation + 2u;
		set_step_around_anchor(frame, rom_pointer(steps));
		current_object->animation_frame = 0u;
		current_object->catapult.state = 0u;
		current_object->kind = current_object->catapult.launch_kind;
	}
}

/* State 4 of a catapult with a launch delay: throws by itself (catapult_launch) once scroll_position
   reaches launch_position. No stage list uses a kind with a delay. */
void catapult_wait_for_scroll(void)
{
	if (game->scroll_position < current_object->catapult.launch_position)
		return;
	catapult_launch();
}

/* The catapult's base part: takes its parent's z (and floor_z) and follows its frame (the parent's
   animation_frame - 1, stepped once by animate_around_anchor); queued when it has a sprite_frame. */
void catapult_base_update(void)
{
	uint32_t ignored = 0, ignored_3 = 0, parent_z = 0;
	struct object *object = NULL;

	object = object_parent(current_object);
	parent_z = object->z;
	current_object->floor_z = parent_z;
	current_object->z = parent_z;
	current_object->animation_frame = object->animation_frame;
	current_object->animation_frame--;
	current_object->animation_timer = 0;
	animate_around_anchor();
	update_screen_position(&ignored, &ignored_3);
	if (current_object->sprite_frame == 0u)
		return;
	queue_sprite(ignored_3);
}

/* The handler of the dummy part catapult_wait_for_platform_setup adds to a catapult with a launch delay:
   an empty function. */
void catapult_dummy_update(void)
{
}

/* Sets goal_unlocked to 0xFF and deletes itself (near the ends of stages B to F). */
void goal_unlocker_start(void)
{
	game->goal_unlocked = 0xFFu;
	delete_current_object();
}

/* An arrow board of stage 4 (sprite 0x6EB8, a wooden board with a red arrow, palette 0x9190), projected
   from its x and y; then arrow_board_wait_for_platform, this frame too. */
void arrow_board_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	current_object->sprite_flags = 0x1002u;
	current_object->sprite_frame = 0x6EB8u;
	current_object->sprite_palette = 0x9190u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	object_set_handler(current_object, FUNCTION_arrow_board_wait_for_platform);
	project_object(&ignored, &ignored_2);
	arrow_board_wait_for_platform();
}

/* Stays in the rider list until it stands on a platform (flags 8), then arrow_board_ride. */
void arrow_board_wait_for_platform(void)
{
	if ((current_object->flags & 8u) != 0u)
		object_set_handler(current_object, FUNCTION_arrow_board_ride);
	add_to_rider_list();
}

/* Rides its platform (z and floor_z = the platform's z), queued at screen_y - 0x20 until
   check_left_screen finds it has left the screen, then deleted. Grey (palette 0x8400) while
   grey_screen_active is set, palette 0x9190 again once grey_screen_ended is set. */
void arrow_board_ride(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, off_screen = 0, platform_z = 0;

	if (game->grey_screen_active != 0u)
	{
		current_object->sprite_palette = 0x8400u;
		platform_z = object_platform(current_object)->z;
		current_object->floor_z = platform_z;
		current_object->z = platform_z;
		off_screen = check_left_screen();
		if (off_screen == 0u)
		{
			update_screen_position(&ignored, &ignored_2);
			depth = (uint16_t)(current_object->screen_y - 0x20u);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		delete_current_object();
		return;
	}
	if (game->grey_screen_ended == 0u)
	{
		platform_z = object_platform(current_object)->z;
		current_object->floor_z = platform_z;
		current_object->z = platform_z;
		off_screen = check_left_screen();
		if (off_screen == 0u)
		{
			update_screen_position(&ignored, &ignored_2);
			depth = (uint16_t)(current_object->screen_y - 0x20u);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		delete_current_object();
		return;
	}
	current_object->sprite_palette = 0x9190u;
	platform_z = object_platform(current_object)->z;
	current_object->floor_z = platform_z;
	current_object->z = platform_z;
	off_screen = check_left_screen();
	if (off_screen == 0u)
	{
		update_screen_position(&ignored, &ignored_2);
		depth = (uint16_t)(current_object->screen_y - 0x20u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	delete_current_object();
}

/* A pebble of stage 4 (sprite 0x6C60, a small grey rock, palette 0x9020) set on its floor and projected;
   then pebble_update. */
void pebble_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	current_object->sprite_flags = 0x1004u;
	current_object->sprite_frame = 0x6C60u;
	current_object->sprite_palette = 0x9020u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	object_set_handler(current_object, FUNCTION_pebble_update);
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	current_object->z = current_object->floor_z;
	project_object(&ignored, &ignored_2);
}

/* Queued at screen_y - 0x10 until check_left_screen finds it has left the screen, then deleted. */
void pebble_update(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, off_screen = 0;

	off_screen = check_left_screen();
	if (off_screen == 0u)
	{
		update_screen_position(&ignored, &ignored_2);
		depth = (uint16_t)(current_object->screen_y - 0x10u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	delete_current_object();
}

/* The big board propped up in stage 4 (sprite 0x6EA8, kind 0x11, box 0x10 x 0x12B, height 0xE0, z
   0x230), propped_board_object = it; with two objects free it adds the two props (sprite 0x6EC0, kind
   0xC, board_prop_start) 0x20 lower in x and 0x70 either way in y. */
void propped_board_start(void)
{
	uint16_t prop_dy = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	struct object *object = NULL;
	uint16_t props_left_before = 0;

	current_object->sprite_flags = 0x1000u;
	current_object->sprite_frame = 0x6EA8u;
	current_object->sprite_palette = 0x9100u;
	current_object->hitbox_size_x = 0x10u;
	current_object->hitbox_size_y = 0x12Bu;
	current_object->hitbox_height = 0xE0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = -0x2C;
	current_object->flags = 2u;
	current_object->propped_board.shake_strength = 0;
	current_object->propped_board.shake_dx = 0;
	current_object->hitbox_offset_x = 0;
	current_object->hitbox_offset_y = -0x80;
	current_object->speed_z = 0;
	current_object->z = 0x2300000;
	current_object->kind = 0x11u;
	object_set_handler(current_object, FUNCTION_propped_board_update);
	game_set_propped_board_object(current_object);
	project_object(&ignored, &ignored_2);
	if (game->free_object_stack < 2)
		return;
	game->board_props_left = 2;
	do
	{
		allocate_object(&ignored, &object);
		object->sprite_flags = 0x1006u;
		object->sprite_frame = 0x6EC0u;
		object->sprite_palette = 0x91B0u;
		object->sprite_offset_x = 0;
		object->sprite_offset_y = 6;
		object->flags = 2u;
		object->hitbox_size_x = 0x30u;
		object->hitbox_size_y = 0x20u;
		object->hitbox_height = 0x50u;
		object->hitbox_offset_x = -2;
		object->hitbox_offset_y = -0xC;
		object->kind = 0xCu;
		object->x = current_object->x;
		object->x_int -= 0x20u;
		object->y = current_object->y;
		object->z = current_object->z;
		prop_dy = 0xFF90u;
		if ((uint16_t)game->board_props_left != 2u)
			prop_dy = (uint16_t)(0u - prop_dy);
		object->y_int += prop_dy;
		object_set_handler(object, FUNCTION_board_prop_start);
		props_left_before = game->board_props_left;
		game->board_props_left = props_left_before - 1u;
	} while ((int16_t)props_left_before > 1);
}

/* Health 0xA; deleted once it has been on screen and left it, or below screen y 0x180. When
   group_leader_1 (the bridge collapse) reaches its x it falls (speed_z + 0x2000 a frame). Touched, it
   shakes (shake_strength 0x3C, screen_x moved +-shake_strength >> 4) and the first time releases its
   rings; touchable, queued at draw_depth. */
void propped_board_update(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0, ignored = 0, shake_dx = 0;
	uint16_t shake_strength = 0;
	uint32_t flags = 0;

	current_object->health = 0xA;
	if ((uint16_t)(current_object->screen_x + 0x88u) >= 0x250u)
	{
		if ((current_object->flags & 0x800u) != 0u)
		{
			delete_current_object();
			return;
		}
	}
	else
		current_object->flags |= 0x800u;
	if (current_object->x_int <= game_group_leader_1()->x_int)
		current_object->speed_z += 0x2000u;
	current_object->z += current_object->speed_z;
	update_screen_position(&shake_dx, &ignored);
	if ((uint32_t)current_object->speed_z == 0u)
		current_object->propped_board.draw_depth = current_object->screen_y - 0x10u;
	if (current_object->screen_y >= 0x180)
	{
		delete_current_object();
		return;
	}
	if ((current_object->flags & 4u) != 0u)
	{
		current_object->propped_board.shake_strength_low = 0x3Cu;
		flags = current_object->flags;
		current_object->flags = flags | 1u;
		if ((flags & 1u) == 0u)
			release_board_rings();
	}
	if ((uint16_t)current_object->propped_board.shake_strength == 0u)
	{
		add_to_touchable_list(shake_dx);
		depth = current_object->propped_board.draw_depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	shake_dx = (uint16_t)current_object->propped_board.shake_strength >> 4;
	current_object->propped_board.shake_step++;
	if ((current_object->propped_board.shake_step & 1u) == 0u)
		shake_dx = (uint16_t)(0u - shake_dx);
	current_object->screen_x += shake_dx;
	current_object->propped_board.shake_dx = shake_dx;
	shake_strength = current_object->propped_board.shake_strength;
	current_object->propped_board.shake_strength = shake_strength - 2u;
	if ((int16_t)shake_strength <= 2)
		current_object->propped_board.shake_strength = 0;
	add_to_touchable_list(shake_dx);
	depth = current_object->propped_board.draw_depth;
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Projects the prop from its x and y and goes on to board_prop_update. */
void board_prop_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	project_object(&ignored, &ignored_2);
	object_set_handler(current_object, FUNCTION_board_prop_update);
}

/* A prop under the propped board: deleted once it has left the screen; falls with the board (its z moves
   by propped_board_object's speed_z), keeps draw_depth = screen_y - 0xB while the board is still, shakes
   with it (shake_dx), is touchable and queued at draw_depth. */
void board_prop_update(void)
{
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, off_screen = 0;
	struct object *object = NULL, *ignored_object = NULL;

	off_screen = check_left_screen();
	if (off_screen != 0u)
	{
		delete_current_object();
		return;
	}
	current_object->z += game_propped_board_object()->speed_z;
	update_screen_position(&ignored, &ignored_2);
	object = game_propped_board_object();
	if ((uint32_t)object->speed_z == 0u)
		current_object->board_prop.draw_depth = current_object->screen_y - 0xBu;
	current_object->screen_x += object->propped_board.shake_dx;
	add_to_touchable_list(ignored);
	depth = current_object->board_prop.draw_depth;
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Scatters the board's rings: scatter_rings_fixed 8 times, from x - 0x40, y - 0x40, z - 0x90 and 0x20
   further in y each time; the board's x, y and z are put back after. */
void release_board_rings(void)
{
	uint32_t allocated = 0, count = 0, random_value = 0;
	uint32_t saved_x = 0, saved_y = 0, saved_z = 0;
	uint16_t rings_left_before = 0;

	saved_x = current_object->x;
	saved_y = current_object->y;
	saved_z = current_object->z;
	current_object->y_int -= 0x40u;
	current_object->x_int -= 0x40u;
	current_object->z_int -= 0x90u;
	game->board_rings_left = 8;
	do
	{
		count = 1u;
		scatter_rings_fixed(count, &random_value, &allocated);
		current_object->y_int += 0x20u;
		rings_left_before = game->board_rings_left;
		game->board_rings_left = rings_left_before - 1u;
	} while ((int16_t)rings_left_before > 1);
	current_object->z = saved_z;
	current_object->y = saved_y;
	current_object->x = saved_x;
}

/* A boulder of stage 4 (boulder_animation, sprite_scale 0x200, kind 9, box 0x80 x 0xC0, height 0x60),
   direction 0x300, speed 0x30000, wait_timer 0x78; sets group_leader_0_held, so new group leaders wait,
   joins the rider list and goes on to boulder_wait. */
void boulder_start(void)
{
	current_object->sprite_flags = 4u;
	current_object->sprite_palette = 0x90F0u;
	current_object->sprite_scale = 0x200u;
	current_object->hitbox_size_x = 0x80u;
	current_object->hitbox_size_y = 0xC0u;
	current_object->hitbox_height = 0x60u;
	current_object->kind = 9u;
	current_object->sprite_offset_x = 0x20;
	current_object->sprite_offset_y = 0x10;
	current_object->flags = 2u;
	current_object->speed_z = 0;
	current_object->screen_y = 0;
	current_object->hitbox_offset_x = -0x20;
	current_object->hitbox_offset_y = -0x60;
	current_object->direction = 0x300u;
	object_set_animation(current_object, boulder_animation_data);
	current_object->animation_frame = 0u;
	current_object->animation_timer = 0;
	current_object->animation_speed = 4u;
	object_set_handler(current_object, FUNCTION_boulder_wait);
	current_object->boulder.wait_timer = 0x78;
	current_object->speed = 0x30000;
	game->group_leader_0_held = 0xFFu;
	add_to_rider_list();
}

/* Waits in the rider list until scroll_position reaches 0x3B00, or for wait_timer (0x78) frames once it
   is past 0x3800, then boulder_roll. */
void boulder_wait(void)
{
	uint16_t wait_timer = 0;

	if (game->scroll_position >= 0x3B00u)
	{
		object_set_handler(current_object, FUNCTION_boulder_roll);
		boulder_roll();
		return;
	}
	if (game->scroll_position >= 0x3800u)
	{
		wait_timer = current_object->boulder.wait_timer;
		current_object->boulder.wait_timer = wait_timer - 1u;
		if ((int16_t)wait_timer <= 1)
		{
			object_set_handler(current_object, FUNCTION_boulder_roll);
			boulder_roll();
			return;
		}
	}
	add_to_rider_list();
}

/* Rolls just ahead of the bridge collapse: x = group_leaders[0]'s x - 0x30, speed_x = -chaser_speed <<
   12, health 0x7F, group_leader_0_held cleared; the first time x_int is 0x180 or less, camera shake and
   sound 0xF. Falls where there is no floor block (floor height 0x7FF becomes 0x230); touchable, a rider,
   deleted below screen y 0x180. */
void boulder_roll(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	current_object->health = 0x7F;
	if ((current_object->flags & 1u) == 0u && current_object->x_int <= 0x180)
	{
		current_object->flags |= 1u;
		game->camera_shake_active = 1u;
		sound_id = 0xFu;
		play_sound(sound_id, &ignored, &ignored_2);
	}
	game->group_leader_0_held = 0u;
	current_object->x = object_from_link(game->group_leaders[0])->x;
	current_object->x_int -= 0x30u;
	current_object->speed_x = 0u - ((uint32_t)(uint16_t)game->chaser_speed << 12);
	current_object->speed_y = 0;
	find_floor(&ignored_3, &ignored, &ignored_2, &ignored_4, &ignored_5);
	if ((int16_t)(uint16_t)current_object->floor_block < 0)
	{
		current_object->speed_z += 0x6000u;
		current_object->z += current_object->speed_z;
		animate(&ignored, &ignored_6, &ignored_7);
		project_object(&ignored_3, &ignored);
		if (current_object->screen_y < 0x180)
		{
			add_to_touchable_list(ignored_3);
			add_to_rider_list();
			queue_sprite_at_previous_floor();
			return;
		}
		delete_current_object();
		return;
	}
	current_object->z = current_object->floor_z;
	if ((uint16_t)current_object->z_int != 0x7FFu)
	{
		animate(&ignored, &ignored_6, &ignored_7);
		project_object(&ignored_3, &ignored);
		if (current_object->screen_y < 0x180)
		{
			add_to_touchable_list(ignored_3);
			add_to_rider_list();
			queue_sprite_at_previous_floor();
			return;
		}
		delete_current_object();
		return;
	}
	current_object->z_int = 0x230;
	animate(&ignored, &ignored_6, &ignored_7);
	project_object(&ignored_3, &ignored);
	if (current_object->screen_y < 0x180)
	{
		add_to_touchable_list(ignored_3);
		add_to_rider_list();
		queue_sprite_at_previous_floor();
		return;
	}
	delete_current_object();
}

/* The brick wall with a stone doorway at the start of stage 4 (sprite 0x6EB0, palette 0x9110) at x
   -0xE2E, y 0xF31 on its floor, with 0x10 pieces to burst into (door_fragments); then
   door_wall_wait_to_burst. */
void door_wall_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	current_object->sprite_flags = 0x1000u;
	current_object->sprite_palette = 0x9110u;
	current_object->sprite_frame = 0x6EB0u;
	object_set_door_wall_fragment(current_object, door_fragments_data);
	current_object->door_wall.pieces_left = 0x10;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->x = -0xE2E0000;
	current_object->y = 0xF310000;
	object_set_handler(current_object, FUNCTION_door_wall_wait_to_burst);
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	current_object->z = current_object->floor_z;
	project_object(&ignored, &ignored_2);
}

/* Drawn until scene_step reaches 3; then it bursts into pieces_left (0x10) fragments (rock_debris_fly,
   palette 0x8240) at random spots up to 0x3F pixels from its screen position, with random speeds and the
   animation of each door_fragments record, and deletes itself. */
void door_wall_wait_to_burst(void)
{
	uint32_t carry = 0;
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, random_bits = 0, random_offsets = 0;
	const struct door_fragment *fragment_animation = NULL;
	struct object *object = NULL;
	uint8_t pieces_left = 0;

	if ((int8_t)game->scene_step < 3)
	{
		update_screen_position(&ignored_3, &ignored_4);
		queue_sprite(ignored_4);
		return;
	}
	for (;;)
	{
		pieces_left = current_object->door_wall.pieces_left;
		current_object->door_wall.pieces_left = pieces_left - 1u;
		if ((int8_t)pieces_left < 1)
			break;
		allocate_object(&free_count, &object);
		if (free_count == 0u)
			break;
		object->screen_x = current_object->screen_x;
		object->screen_y = current_object->screen_y;
		next_random(&random_bits, &ignored, &ignored_2);
		random_offsets = random_bits & ~0xFFC0u;
		object->screen_x += random_offsets;
		object->screen_y += (random_offsets >> 16) & 0x3Fu;
		random_bits = random_bits & ~0xFF00u;
		random_bits = (random_bits & ~0xFFFFu) | (uint16_t)(random_bits + 4u);
		object->speed_x_fraction = random_bits;
		carry = (random_bits >> 16) & 1u;
		random_bits = random_bits >> 17;
		if (carry)
		{
			random_bits = random_bits & 0xFFu;
			random_bits = (uint16_t)(0u - random_bits);
			random_bits = (uint16_t)(random_bits - 0x10u);
		}
		else
		{
			random_bits = random_bits & 0xFFu;
			random_bits = (uint16_t)(random_bits + 4u);
		}
		object->speed_y_fraction = random_bits;
		fragment_animation = object_door_wall_fragment(current_object);
		object_set_animation(object, record_at(rock_debris_animations_data, fragment_animation->animation));
		current_object->door_wall.fragment = address_of(&fragment_animation->animation) + 2u;
		object->sprite_flags = 0u;
		object->sprite_palette = 0x8240u;
		object->projected_x = (uint32_t)object->screen_x << 4;
		object->projected_y_fraction = (uint32_t)object->screen_y << 4;
		object->animation_frame = 0u;
		object->animation_speed = 4u;
		object->animation_timer = 0;
		object->flags = 0u;
		object->sprite_scale = 0x100u;
		object_set_handler(object, FUNCTION_rock_debris_fly);
	}
	delete_current_object();
}

/* Called by event_0c_start: places four spiked rollers behind the door from door_roller_layout (x, y,
   first frame; spiked_roller_animation, palette 0x82F0, kind 4, speed_z -0x80000, roll_out_timer 8) on
   their floors, with door_roller_update; current_object is left on the last one. */
void spawn_door_rollers(uint32_t *p_block_offset, uint32_t *p_slope_height, uint32_t *p_object)
{
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0;
	const struct door_roller_spawn *layout_record = NULL;
	uint16_t rollers_left_before = 0;

	game->door_rollers_left = 4;
	do
	{
		{
			struct object unwritten;
			struct object *made_object = &unwritten;
			allocate_object_outside_loop(&free_count, &made_object);
			if (made_object != &unwritten)
				*p_object = address_of(made_object);
		}
		if (free_count == 0u)
			break;
		current_object = pointer_if_any(*p_object);
		layout_record = &door_roller_layout[(uint16_t)game->door_rollers_left];
		current_object->x_int = layout_record->x;
		current_object->x_fraction = 0u;
		current_object->y_int = layout_record->y;
		current_object->y_fraction = 0u;
		current_object->animation_frame = layout_record->first_frame;
		current_object->sprite_flags = 0x1004u;
		current_object->sprite_palette = 0x82F0u;
		current_object->hitbox_size_x = 0x10u;
		current_object->hitbox_size_y = 0x10u;
		current_object->hitbox_height = 0x28u;
		current_object->kind = 4u;
		object_set_handler(current_object, FUNCTION_door_roller_update);
		current_object->sprite_offset_x = 0;
		current_object->sprite_offset_y = 5;
		current_object->flags = 2u;
		current_object->speed_z = -0x80000;
		current_object->door_roller.state = 0u;
		current_object->door_roller.roll_out_timer = 8;
		current_object->door_roller.off_screen = 0u;
		current_object->animation_speed = 4u;
		current_object->animation_timer = 0;
		object_set_animation(current_object, spiked_roller_animation_data);
		current_object->sprite_frame = spiked_roller_frames[current_object->animation_frame];
		find_floor(&ignored, &ignored_2, p_block_offset, p_slope_height, p_object);
		current_object->z = current_object->floor_z;
		rollers_left_before = game->door_rollers_left;
		game->door_rollers_left = rollers_left_before - 1u;
	} while ((int16_t)rollers_left_before > 1);
}

/* A roller behind the door: runs its state (door_roller.state, var_80: 0 and 4 door_roller_wait, 1
   door_roller_drop, 2 door_roller_roll_out, 3 door_roller_ride); deleted once off_screen (var_83) is
   set; animated, projected and, from state 1 on, queued (queue_sprite_at_base). */
void door_roller_update(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	switch (current_object->door_roller.state)
	{
	case 0:
		door_roller_wait();
		break;
	case 1:
		door_roller_drop();
		break;
	case 2:
		door_roller_roll_out();
		break;
	case 3:
		door_roller_ride();
		break;
	case 4:
		door_roller_wait();
		break;
	}
	if (current_object->door_roller.off_screen != 0u)
	{
		delete_current_object();
		return;
	}
	animate(&ignored, &ignored_2, &ignored_3);
	project_object(&ignored_4, &ignored);
	if (current_object->door_roller.state == 0u)
		return;
	queue_sprite_at_base(ignored);
}

/* Health 0x7F; waits for scene_step 3 (the door bursts), then state 1. */
void door_roller_wait(void)
{
	current_object->health = 0x7F;
	if ((int8_t)game->scene_step >= 3)
		current_object->door_roller.state++;
}

/* Health 0x7F; flies out of the doorway (speed_z starts at -0x80000) and falls 0x6000 a frame, moving 5
   a frame along y, animated, in the rider list. On its floor: state 2 and a camera shake, or deleted
   when there is no floor there (z_int 0x800 or more). */
void door_roller_drop(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	current_object->health = 0x7F;
	current_object->speed_z += 0x6000u;
	current_object->z += current_object->speed_z;
	current_object->y_int += 5u;
	animate(&ignored, &ignored_2, &ignored_3);
	find_floor(&ignored_4, &ignored, &ignored_5, &ignored_6, &ignored_7);
	if (current_object->z_int < current_object->floor_z_int)
	{
		add_to_rider_list();
		return;
	}
	current_object->door_roller.state++;
	current_object->z = current_object->floor_z;
	if (current_object->z_int >= 0x800)
	{
		delete_current_object();
		return;
	}
	game->camera_shake_active = 1u;
	add_to_rider_list();
}

/* Rolls 1 along y a frame for roll_out_timer (8) frames, then sets flags 0x400000, which drops the
   crumbling floor under it at once, and goes to state 3. */
void door_roller_roll_out(void)
{
	uint16_t roll_out_timer = 0;

	current_object->y_int++;
	roll_out_timer = current_object->door_roller_roll_out.roll_out_timer;
	current_object->door_roller_roll_out.roll_out_timer = roll_out_timer - 1u;
	if ((int16_t)roll_out_timer <= 1)
	{
		current_object->flags |= 0x400000u;
		current_object->door_roller_roll_out.state++;
	}
}

/* Rides its platform, the bridge planks (z and floor_z = the platform's z), in the rider list until it
   is at screen y 0x130 or below; then sets off_screen, so door_roller_update deletes it. */
void door_roller_ride(void)
{
	uint32_t z = 0;

	if (current_object->screen_y < 0x130)
	{
		z = object_platform(current_object)->z;
		current_object->floor_z = z;
		current_object->z = z;
		add_to_rider_list();
		return;
	}
	current_object->door_roller.off_screen = 0xFFu;
}

/* The fireball emitter near the end of stage 4: from the list fireball_emitter_lists gives for its
   sprite_frame it takes its x, y and floor height and keeps the rest, its shots, in shot; then
   fireball_emitter_update. It has no sprite. */
void fireball_emitter_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	const struct fireball_emitter_list *list_cursor = NULL;

	list_cursor = record_at(fireball_emitter_lists_data, fireball_emitter_lists[current_object->sprite_frame]);
	current_object->x_int = list_cursor->x;
	current_object->x_fraction = 0u;
	current_object->y_int = list_cursor->y;
	current_object->y_fraction = 0u;
	current_object->floor_z_int = list_cursor->floor_z;
	current_object->floor_z_fraction = 0u;
	current_object->fireball_emitter.shot = address_of(&list_cursor->floor_z) + 2u;
	current_object->flags = 0u;
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	object_set_handler(current_object, FUNCTION_fireball_emitter_update);
}

/* Moves with the camera's ground speed for its floor's slope (compute_camera_slope_speed) while screen_y
   is -0x40 or more, on its floor. When scroll_position reaches the next shot it spawns a fireball
   (bouncing_fireball_update, kind 0x17) at the shot's x and dy with its speeds, fireball_types looks and
   a shadow; deleted after the last shot. */
void fireball_emitter_update(void)
{
	uint16_t scale = 0;
	uint32_t cursor = 0, floor_slope = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, slope_direction = 0, slope_factor = 0, slope_speed = 0;
	const struct fireball_shot *list_record = NULL;
	const struct fireball_type *type_record = NULL;
	struct object *object = NULL;

	project_object(&ignored, &ignored_2);
	if (current_object->screen_y >= -0x40)
	{
		slope_factor = 0u;
		if ((current_object->floor_slope | current_object->floor_type) != 0u)
		{
			floor_slope = current_object->floor_slope;
			slope_factor = floor_slope_factors[(uint16_t)(floor_slope * 2u)];
		}
		compute_camera_slope_speed(0u, slope_factor);
		slope_direction = game->camera_slope_direction;
		slope_speed = game->camera_slope_speed >> 14;
		current_object->x += (int32_t)(sine_table[slope_direction] * slope_speed) >> 7;
		current_object->y -= (int32_t)(cosine_table[slope_direction] * slope_speed) >> 7;
	}
	find_floor(&ignored, &ignored_2, &ignored_4, &ignored_3, &cursor);
	current_object->z = current_object->floor_z;
	if (game->scroll_position < object_fireball_emitter_shot(current_object)->position)
	{
		add_to_rider_list();
		return;
	}
	if (game->free_object_stack <= 0 || game->free_object_stack_2[0] <= 0)
		return;
	allocate_object(&ignored, &object);
	object_set_handler(object, FUNCTION_bouncing_fireball_update);
	object->flags = 0u;
	object->hitbox_size_y = 0u;
	object->kind = 0x17u;
	object->z = current_object->floor_z;
	object->y = current_object->y;
	list_record = object_fireball_emitter_shot(current_object);
	object->x_int = list_record->x;
	object->x_fraction = 0u;
	object->y_int += list_record->dy;
	object->speed_y = (uint32_t)list_record->speed_y << 8;
	object->speed_x = 0;
	object->speed_z = (uint32_t)list_record->speed_z << 8;
	type_record = record_at(fireball_types_data, list_record->type);
	object->sprite_flags = type_record->sprite_flags;
	object->sprite_palette = type_record->sprite_palette;
	object->sprite_scale = type_record->sprite_scale;
	object->hitbox_height = type_record->hitbox_height;
	object->hitbox_size_x = type_record->hitbox_size_x;
	object->sprite_offset_x = type_record->sprite_offset_x;
	object->sprite_offset_y = type_record->sprite_offset_y;
	object->hitbox_centre_x = type_record->hitbox_centre_x;
	object->hitbox_centre_y = type_record->hitbox_centre_y;
	object->animation = type_record->animation + blank_fireball_animation_ADDRESS;
	object->animation_frame = 0u;
	object->animation_timer = 0;
	object->animation_speed = 4u;
	current_object = object;
	scale = 0x180u;
	if (current_object->hitbox_size_x == 0u)
		scale = 0x30u;
	create_child_shadow(scale, object);
	current_object = object_cursor;
	current_object->fireball_emitter.shot += 0xCu;
	if ((int16_t)object_fireball_emitter_shot(current_object)->type < 0)
	{
		delete_current_object();
		return;
	}
	add_to_rider_list();
}

/* A fireball: moves by speed_x and speed_y, falls 0x6000 a frame and bounces off its floor at half speed
   (sound 0x21 when it goes back up at 2 or more). Deleted with its shadow once it has left the screen;
   else animated, touchable if it has a hitbox_size_x, a rider, queued, its shadow at its floor, blinking
   while on a platform. */
void bouncing_fireball_update(void)
{
	struct object *ignored_object = NULL;
	uint8_t sound_id = 0;
	uint16_t child = 0, shadow_dx = 0, shadow_dy = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, off_screen = 0;
	uint8_t blink_phase = 0;

	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	current_object->speed_z += 0x6000u;
	current_object->z += current_object->speed_z;
	if (current_object->floor_z <= current_object->z)
	{
		current_object->speed_z = 0u - current_object->speed_z;
		current_object->speed_z = (int32_t)current_object->speed_z >> 1;
		current_object->z = current_object->floor_z;
		if (current_object->speed_z_int <= -2)
		{
			sound_id = 0x21u;
			play_sound(sound_id, &ignored_2, &ignored_3);
		}
	}
	project_object(&ignored, &ignored_2);
	off_screen = check_left_screen();
	if (off_screen != 0u)
	{
		child = current_object->child;
		if ((int16_t)child >= 0)
			free_object_2(child);
		delete_current_object();
		return;
	}
	animate(&ignored_2, &ignored_6, &ignored_7);
	if (current_object->hitbox_size_x != 0u)
		add_to_touchable_list(ignored);
	current_object->flags &= ~0x10u;
	if ((current_object->flags & 8u) != 0u)
		current_object->flags |= 0x10u;
	add_to_rider_list();
	queue_sprite(ignored_2);
	shadow_dx = 8u;
	shadow_dy = 0xFFFDu;
	if (current_object->hitbox_size_x == 0u)
	{
		shadow_dx = 0u;
		shadow_dy = 0xFFFDu;
	}
	if (current_object->floor_block < 0 || (int16_t)current_object->child < 0)
		return;
	current_object = object_child(object_cursor);
	current_object->screen_x = object_cursor->projected_x - game->view_x + shadow_dx;
	current_object->screen_y = ((int32_t)((uint32_t)object_cursor->projected_y + object_cursor->floor_z) >> 16) - game->view_y + shadow_dy;
	current_object->sprite_palette = 0x9FFEu;
	if ((object_cursor->flags & 0x10u) != 0u)
	{
		current_object->sprite_palette = 0x87A0u;
		blink_phase = ~current_object->shadow_blink;
		current_object->shadow_blink = blink_phase;
		if (blink_phase == 0u)
		{
			depth = (uint16_t)(current_object->screen_y - 0x10u);
			queue_sprite_at_depth(&ignored_object, &depth);
			current_object = object_cursor;
		}
		return;
	}
	depth = (uint16_t)(current_object->screen_y - 0x10u);
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_cursor;
}

/* Unused: an empty function, a lone return the original left after bouncing_fireball_update. */
void bouncing_fireball_update_spare_return(void)
{
}

/* Unused: knocks the object flying: speed_z -0x80000, the direction and speed of the object that touched
   it (touched_by), the direction turned 0x80 one way or the other by bit 0 of speed_int,
   set_speed_from_direction; then knocked_object_fly. */
void bouncing_fireball_knocked_away(void)
{
	uint16_t turn = 0;
	struct object *toucher = NULL;

	current_object->speed_z = -0x80000;
	toucher = object_touched_by(current_object);
	current_object->direction = toucher->direction;
	current_object->speed = toucher->speed;
	turn = 0x80u;
	if ((current_object->speed_int & 1u) != 0u)
		turn = (uint16_t)(0u - turn);
	current_object->direction += turn;
	current_object->direction &= 0x3FFu;
	set_speed_from_direction();
	object_set_handler(current_object, FUNCTION_knocked_object_fly);
	knocked_object_fly();
}

/* Unused: flies with gravity (speed_z + 0x6000 a frame) by speed_x, speed_y and speed_z with no floor
   test, animated and queued until is_off_screen; then frees its pool 2 child and deletes itself. Only
   bouncing_fireball_knocked_away sets it. */
void knocked_object_fly(void)
{
	uint16_t child = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_4 = 0, ignored_5 = 0, off_screen = 0;

	current_object->speed_z += 0x6000u;
	current_object->z += current_object->speed_z;
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	project_object(&ignored, &ignored_2);
	off_screen = is_off_screen();
	if (off_screen == 0u)
	{
		animate(&ignored_2, &ignored_4, &ignored_5);
		queue_sprite(ignored_2);
		return;
	}
	child = current_object->child;
	if ((int16_t)child >= 0)
		free_object_2(child);
	delete_current_object();
}
