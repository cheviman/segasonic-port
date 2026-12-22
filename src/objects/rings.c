/**
 *    Name:        objects/rings.c
 *    Description: rings: the stage rows, spinning, carried and scattered rings, sparkles; the unused gauge ring and template spawner
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Spawns the stage's ring rows (stage_template_spawns, cursor set on the stage's first call): once
   scroll_position reaches a record, count objects of its stage_object_templates record from x, y, dx, dy
   apart, each var_82 above its floor with a pool 2 shadow. A record passed by 0x100 is skipped; waits
   while a pool has fewer than count blocks. */
void spawn_ring_rows(uint32_t *p_stage_list_offset, uint32_t *p_free_stack, uint32_t *p_slope_height, uint32_t *p_object)
{
	uint32_t object = *p_object;
	uint16_t scroll_past_row = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	const struct ring_row *row_cursor = NULL;
	const struct stage_object_template *template_cursor = NULL;
	uint16_t rings_left = 0;
	uint32_t old_init_flags = 0;

	old_init_flags = game->stage_init_flags;
	game->stage_init_flags = old_init_flags | 4u;
	if ((old_init_flags & 4u) == 0u)
	{
		*p_stage_list_offset = stage_template_spawns[game->stage];
		game_set_ring_spawn_cursor(game, record_at(stage_template_spawns_data, *p_stage_list_offset));
	}
	row_cursor = game_ring_spawn_cursor(game);
	if (row_cursor->position <= game->scroll_position)
	{
		scroll_past_row = (uint16_t)(game->scroll_position - row_cursor->position);
		if ((int16_t)scroll_past_row >= 0x100)
			game->ring_spawn_cursor += 0xCu;
		else if (row_cursor->ring_count <= game->free_object_stack && row_cursor->ring_count <= game->free_object_stack_2[0])
		{
			game->ring_row_template = row_cursor->template_offset;
			game->ring_row_rings_left = row_cursor->ring_count;
			game->ring_row_x = row_cursor->x;
			game->ring_row_y = row_cursor->y;
			game->ring_row_dx = row_cursor->dx;
			game->ring_row_dy = row_cursor->dy;
			game->ring_row_next_80 = 0u;
			do
			{
				{
					struct object unwritten;
					struct object *made_object = &unwritten;
					allocate_object_outside_loop(&ignored, &made_object);
					if (made_object != &unwritten)
						object = address_of(made_object);
				}
				template_cursor = record_at(stage_object_templates_data, game->ring_row_template);
				OBJECT(object)->sprite_flags = template_cursor->sprite_flags;
				OBJECT(object)->sprite_frame = template_cursor->sprite_frame;
				OBJECT(object)->sprite_palette = template_cursor->sprite_palette;
				OBJECT(object)->hitbox_size_x = template_cursor->hitbox_size_x;
				OBJECT(object)->hitbox_size_y = 0u;
				OBJECT(object)->row_ring.hover_height = template_cursor->hover_height;
				OBJECT(object)->animation_speed = template_cursor->animation_speed;
				OBJECT(object)->animation_timer = template_cursor->animation_timer;
				OBJECT(object)->animation_frame = template_cursor->animation_frame;
				OBJECT(object)->kind = template_cursor->kind;
				OBJECT(object)->animation = template_cursor->animation;
				OBJECT(object)->handler = template_cursor->handler;
				OBJECT(object)->sprite_offset_x = template_cursor->sprite_offset_x;
				OBJECT(object)->sprite_offset_y = template_cursor->sprite_offset_y;
				OBJECT(object)->hitbox_height = template_cursor->hitbox_height;
				OBJECT(object)->row_ring.spawn_scroll_position = game->scroll_position;
				OBJECT(object)->row_ring.glint_timer = game->ring_row_next_80;
				game->ring_row_next_80 += 0x20u;
				OBJECT(object)->flags = 0u;
				OBJECT(object)->x_int = game->ring_row_x;
				OBJECT(object)->x_fraction = 0u;
				OBJECT(object)->y_int = game->ring_row_y;
				OBJECT(object)->y_fraction = 0u;
				game->ring_row_x += game->ring_row_dx;
				game->ring_row_y += game->ring_row_dy;
				current_object = pointer_if_any(object);
				find_floor(&ignored, &ignored_2, &ignored_3, p_slope_height, &object);
				current_object->z = current_object->floor_z;
				current_object->z_int -= current_object->row_ring.hover_height;
				project_object(&ignored, p_stage_list_offset);
				object_cursor = current_object;
				{
					struct object unwritten;
					struct object *made_object = &unwritten;
					allocate_object_2(&ignored, p_free_stack, &made_object);
					if (made_object != &unwritten)
						object = address_of(made_object);
				}
				OBJECT(object)->sprite_flags = 0x1000u;
				OBJECT(object)->sprite_palette = 0x9FFEu;
				OBJECT(object)->sprite_frame = 0x5D90u;
				OBJECT(object)->shadow_blink = 0u;
				object_cursor->child = object;
				object_set_parent(OBJECT(object), current_object);
				rings_left = game->ring_row_rings_left;
				game->ring_row_rings_left = rings_left - 1u;
			} while ((int16_t)rings_left > 1);
			game->ring_spawn_cursor += 0xCu;
		}
	}
	*p_object = object;
}

/* Handler of the spinning ring: removed with its shadow while map_screen_active is set or in game mode
   0x20; touched (flags bit 2), it is taken (sound 0x13, spawn_ring_sparkle, removed with its shadow)
   unless the toucher is a player in state 0xD or 0x20 whose hurt_contact_delay is running. Otherwise
   ring_spin_keep_spinning. */
void ring_spin(void)
{
	uint8_t sound_id = 0;
	uint16_t child = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	struct object *object = NULL;
	struct player *player = NULL;

	if (game->map_screen_active != 0u || game->current_game_mode == 0x20u)
	{
		child = current_object->child;
		free_object_2(child);
		delete_current_object();
		return;
	}
	if ((current_object->flags & 4u) == 0u)
	{
		ring_spin_keep_spinning(address_of(player));
		return;
	}
	object = object_touched_by(current_object);
	if ((int8_t)object->kind <= 2)
	{
		player = pointer_if_any(PLAYER_BLOCK(1) + ((uint32_t)object->player << 9));
		if ((player->state == 0xDu || player->state == 0x20u) && (uint8_t)player->hurt_contact_delay != 0u)
		{
			ring_spin_keep_spinning(address_of(player));
			return;
		}
	}
	sound_id = 0x13u;
	play_sound(sound_id, &ignored, &ignored_2);
	spawn_ring_sparkle(address_of(player));
	child = current_object->child;
	free_object_2(child);
	delete_current_object();
}

/* The spinning ring's frame while not taken: animates (a glint at step 0x15, unused_glint_timer 0x78),
   removed with its shadow once off the screen it was on, else touchable, drawn with its shadow. On floor
   type 7 the shadow block shows the ring again as far below the floor as it is above, unless bit 4 is
   set in step_accumulator of whatever block current_player holds. */
void ring_spin_keep_spinning(uint32_t sparkle)
{
	struct object *ignored_object = NULL;
	uint16_t child = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, off_screen = 0;

	animate(&ignored, &ignored_2, &ignored_3);
	if (current_object->animation_speed == (uint8_t)current_object->animation_timer && current_object->animation_frame == 0x15u)
	{
		current_object->ring_spin.unused_glint_timer = 0x78u;
		spawn_ring_glint(sparkle);
	}
	update_screen_position(&ignored_4, &ignored);
	off_screen = check_left_screen();
	if (off_screen != 0u)
	{
		child = current_object->child;
		free_object_2(child);
		delete_current_object();
		return;
	}
	add_to_touchable_list(ignored_4);
	queue_sprite_at_floor();
	if (current_object->floor_type != 7u || (current_player->step_accumulator & 0x10u) != 0u)
	{
		draw_child_shadow();
		return;
	}
	if (current_object->floor_block >= 0 && (int16_t)current_object->child >= 0)
	{
		current_object = object_child(object_cursor);
		current_object->sprite_frame = object_cursor->sprite_frame;
		current_object->sprite_palette = object_cursor->sprite_palette;
		current_object->sprite_palette &= 0x1FFFu;
		current_object->sprite_palette |= 0x2000u;
		current_object->sprite_flags = 0x1004u;
		current_object->screen_x = object_cursor->projected_x - game->view_x + object_cursor->sprite_offset_x;
		current_object->screen_y = ((int32_t)(object_cursor->projected_y + ((uint32_t)object_cursor->floor_z - object_cursor->z + object_cursor->floor_z + 0x180000u)) >> 16) - game->view_y - object_cursor->sprite_offset_y;
		depth = (uint16_t)(current_object->screen_y - 0x18u);
		queue_sprite_at_depth(&ignored_object, &depth);
	}
}

/* Handler of a ring that does not spin (stage_object_templates 2): touched, sound 0x13 and removed with
   its shadow; removed too once off the screen; else on the touchable list and drawn with its shadow. */
void still_ring_wait(void)
{
	uint8_t sound_id = 0;
	uint16_t child = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, off_screen = 0;

	if ((current_object->flags & 4u) != 0u)
	{
		sound_id = 0x13u;
		play_sound(sound_id, &ignored, &ignored_2);
		child = current_object->child;
		free_object_2(child);
		delete_current_object();
		return;
	}
	update_screen_position(&ignored_3, &ignored);
	off_screen = is_off_screen();
	if (off_screen == 0u)
	{
		add_to_touchable_list(ignored_3);
		queue_sprite_at_floor();
		draw_child_shadow();
		return;
	}
	child = current_object->child;
	free_object_2(child);
	delete_current_object();
}

/* Handler of the carried rings (stage_object_templates 1 and 3) until they stand on a platform (flags
   bit 3), then carried_ring_spin; meanwhile on the rider list and not drawn, its shadow's palette set to
   0x87A0. */
void carried_ring_wait(void)
{
	if ((current_object->flags & 8u) != 0u)
		object_set_handler(current_object, FUNCTION_carried_ring_spin);
	add_to_rider_list();
	object_child(current_object)->sprite_palette = 0x87A0u;
}

/* Handler of a ring that rides a platform: removed with its shadow while map_screen_active is set;
   touched (flags bit 2), it is taken (sound 0x13, spawn_ring_sparkle, removed with its shadow) unless
   the toucher is a player in state 0xD or 0x20 whose hurt_contact_delay is running. Otherwise
   carried_ring_keep_spinning. */
void carried_ring_spin(void)
{
	uint8_t sound_id = 0;
	uint16_t child = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	struct object *object = NULL;
	struct player *player = NULL;

	if (game->map_screen_active != 0u)
	{
		child = current_object->child;
		free_object_2(child);
		delete_current_object();
		return;
	}
	if ((current_object->flags & 4u) == 0u)
	{
		carried_ring_keep_spinning(address_of(player));
		return;
	}
	object = object_touched_by(current_object);
	if ((int8_t)object->kind <= 2)
	{
		player = pointer_if_any(PLAYER_BLOCK(1) + ((uint32_t)object->player << 9));
		if ((player->state == 0xDu || player->state == 0x20u) && (uint8_t)player->hurt_contact_delay != 0u)
		{
			carried_ring_keep_spinning(address_of(player));
			return;
		}
	}
	sound_id = 0x13u;
	play_sound(sound_id, &ignored, &ignored_2);
	spawn_ring_sparkle(address_of(player));
	child = current_object->child;
	free_object_2(child);
	delete_current_object();
}

/* The frame of a ring riding a platform while it is not taken: flags bit 4 copies bit 3; the ring floats
   hover_height above its platform's z on the platform's floor_block, animates (a glint at step 0x15,
   glint_timer 0x78), is touchable and drawn with its shadow; once off the screen it was on, removed with
   its shadow. */
void carried_ring_keep_spinning(uint32_t sparkle)
{
	uint16_t child = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, off_screen = 0, platform_z = 0;
	struct object *object = NULL;

	current_object->flags &= ~0x10u;
	if ((current_object->flags & 8u) != 0u)
		current_object->flags |= 0x10u;
	object = object_platform(current_object);
	platform_z = object->z;
	current_object->floor_z = platform_z;
	current_object->z = platform_z;
	current_object->z_int -= current_object->carried_ring.hover_height;
	current_object->floor_block = object->floor_block;
	animate(&ignored, &ignored_2, &ignored_3);
	if (current_object->animation_speed == (uint8_t)current_object->animation_timer && current_object->animation_frame == 0x15u)
	{
		current_object->carried_ring.glint_timer = 0x78u;
		current_object->carried_ring.glint_timer_high = 0u;
		spawn_ring_glint(sparkle);
	}
	update_screen_position(&ignored_4, &ignored);
	off_screen = check_left_screen();
	if (off_screen == 0u)
	{
		add_to_touchable_list(ignored_4);
		queue_sprite_at_floor();
		draw_child_shadow();
		return;
	}
	child = current_object->child;
	free_object_2(child);
	delete_current_object();
}

/* Unused: an empty return left after carried_ring_keep_spinning's code; it does nothing. */
void carried_ring_spin_spare_return(void)
{
}

/* scatter_rings with scatter_fixed 0xFFFF: the rings get no speed and no jump and fall from the current
   object where they are (an odd count still draws a direction). */
void scatter_rings_fixed(uint32_t count, uint32_t *p_random_value, uint32_t *p_allocated)
{
	uint32_t ignored = 0;

	game->scatter_fixed = 0xFFFFu;
	scatter_rings(count, p_random_value, p_allocated, &ignored);
}

/* scatter_rings with scatter_fixed cleared first, so the rings get a random speed and jump (until
   scatter_rings' kept direction turns them off for the rings after the first odd count). */
void scatter_rings_random(uint32_t random_value, uint32_t count, uint32_t *p_allocated, uint32_t *p_ring)
{
	game->scatter_fixed = 0u;
	scatter_rings(count, &random_value, p_allocated, p_ring);
}

/* Throws count rings (at most 10) from the current object, kind 3 with a pool 2 shadow, handler
   scattered_ring_wait, until a pool runs out. A ring at an odd count takes a random direction, kept in
   scatter_fixed, the next its mirror; speed and jump are random only while scatter_fixed's bytes are 0,
   so the kept direction leaves later rings without them. */
void scatter_rings(uint32_t count, uint32_t *p_random_value, uint32_t *p_allocated, uint32_t *p_ring)
{
	uint32_t random_value = *p_random_value;
	uint32_t allocated = *p_allocated;
	uint32_t ring = *p_ring;
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((int16_t)count > 0xA)
		count = 0xAu;
	do
	{
		if (game->free_object_stack_2[0] <= 0)
			break;
		{
			struct object unwritten;
			struct object *made_allocated = &unwritten;
			allocate_object(&free_count, &made_allocated);
			if (made_allocated != &unwritten)
				allocated = address_of(made_allocated);
		}
		if (free_count == 0u)
			break;
		OBJECT(allocated)->sprite_flags = 0x1004u;
		OBJECT(allocated)->sprite_frame = 0x5E70u;
		OBJECT(allocated)->sprite_palette = 0x8430u;
		OBJECT(allocated)->hitbox_size_x = 0x10u;
		OBJECT(allocated)->hitbox_size_y = 0u;
		OBJECT(allocated)->hitbox_height = 0x20u;
		OBJECT(allocated)->kind = 3u;
		OBJECT(allocated)->x = current_object->x;
		OBJECT(allocated)->y = current_object->y;
		OBJECT(allocated)->z = current_object->z;
		OBJECT(allocated)->animation_speed = 2u;
		OBJECT(allocated)->animation_timer = 2;
		OBJECT(allocated)->animation_frame = 0u;
		object_set_animation(OBJECT(allocated), ring_animation_data);
		OBJECT(allocated)->flags = 0x204u;
		OBJECT(allocated)->scattered_ring.lifetime = 0x12C;
		OBJECT(allocated)->scattered_ring.pickup_delay = 0x1E;
		OBJECT(allocated)->sprite_offset_x = 0;
		OBJECT(allocated)->sprite_offset_y = 0;
		object_set_handler(OBJECT(allocated), FUNCTION_scattered_ring_wait);
		OBJECT(allocated)->speed_z = 0;
		if (game->scatter_fixed_jump == 0u)
		{
			next_random(&random_value, &ignored, &ignored_2);
			random_value = (random_value & 0x1FFFFu) + 0x80000u;
			OBJECT(allocated)->speed_z = 0u - random_value;
		}
		OBJECT(allocated)->speed = 0;
		if ((uint8_t)game->scatter_fixed == 0u)
		{
			next_random(&random_value, &ignored, &ignored_2);
			random_value = (random_value & 0x7FFFFFu) + 0x800000u;
			OBJECT(allocated)->speed = random_value;
		}
		if ((count & 1u) == 0u)
			OBJECT(allocated)->direction = 0u - (game->scatter_fixed - 0x200u) + 0x200u;
		else
		{
			next_random(&random_value, &ignored, &ignored_2);
			random_value = random_value & ~0xFF00u;
			random_value = (random_value & ~0xFFFFu) | (uint16_t)(random_value + 0x180u);
			OBJECT(allocated)->direction = random_value;
			game->scatter_fixed = random_value;
		}
		current_object = pointer_if_any(allocated);
		set_speed_from_direction();
		if ((object_cursor->flags & 0x10u) != 0u)
		{
			current_object->flags |= 8u;
			current_object->platform = object_cursor->platform;
		}
		ring = allocated;
		{
			struct object unwritten;
			struct object *made_allocated = &unwritten;
			allocate_object_2(&ignored_4, &ignored_5, &made_allocated);
			if (made_allocated != &unwritten)
				allocated = address_of(made_allocated);
		}
		OBJECT(allocated)->sprite_flags = 0x1000u;
		OBJECT(allocated)->sprite_palette = 0x9FFEu;
		OBJECT(allocated)->sprite_frame = 0x5D90u;
		OBJECT(ring)->child = allocated;
		OBJECT(allocated)->parent = ring;
		count--;
	} while (count != 0u);
	current_object = object_cursor;
	*p_random_value = random_value;
	*p_allocated = allocated;
	*p_ring = ring;
}

/* Handler of a ring just thrown: moves it (move_scattered_ring) while pickup_delay counts down with
   flags bit 9 set (players ignore its touches); then clears the bit and goes on to scattered_ring_live. */
void scattered_ring_wait(void)
{
	uint16_t pickup_delay = 0;

	pickup_delay = current_object->scattered_ring.pickup_delay;
	current_object->scattered_ring.pickup_delay = pickup_delay - 1u;
	if ((int16_t)pickup_delay > 1)
	{
		move_scattered_ring(0u);
		return;
	}
	current_object->flags &= ~0x200u;
	object_set_handler(current_object, FUNCTION_scattered_ring_live);
	scattered_ring_live();
}

/* Handler of a scattered ring that can be taken: after lifetime frames it shrinks away
   (scattered_ring_vanish); touched (flags bit 2), it is taken (sound 0x13, spawn_ring_sparkle, removed
   with its shadow) unless the toucher is a player in state 0xD or 0x20 whose hurt_contact_delay is
   running; otherwise move_scattered_ring. */
void scattered_ring_live(void)
{
	uint8_t sound_id = 0;
	uint16_t child = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	struct object *object = NULL;
	struct player *player = NULL;
	uint16_t lifetime = 0;

	lifetime = current_object->scattered_ring.lifetime;
	current_object->scattered_ring.lifetime = lifetime - 1u;
	if ((int16_t)lifetime <= 1)
	{
		current_object->sprite_flags = 4u;
		current_object->sprite_scale = 0x100u;
		object = object_child(current_object);
		object->sprite_flags = 0u;
		object->sprite_scale = 0x100u;
		object_set_handler(current_object, FUNCTION_scattered_ring_vanish);
		scattered_ring_vanish();
		return;
	}
	if ((current_object->flags & 4u) == 0u)
	{
		move_scattered_ring(address_of(player));
		return;
	}
	object = object_touched_by(current_object);
	if ((int8_t)object->kind <= 2)
	{
		player = pointer_if_any(PLAYER_BLOCK(1) + ((uint32_t)object->player << 9));
		if ((player->state == 0xDu || player->state == 0x20u) && (uint8_t)player->hurt_contact_delay != 0u)
		{
			move_scattered_ring(address_of(player));
			return;
		}
	}
	sound_id = 0x13u;
	play_sound(sound_id, &ignored, &ignored_2);
	spawn_ring_sparkle(address_of(player));
	child = current_object->child;
	free_object_2(child);
	delete_current_object();
}

/* Moves a scattered ring by speed_x/speed_y, stepping back and turning round when the floor ahead is
   more than 8 above it; gravity 0x6000, bouncing with 3/4 of speed_z; animates with a glint. On screen
   it joins the touchable and rider lists and is drawn with its shadow; off it (margins 0x20, 0x58)
   scattered_ring_vanish. */
void move_scattered_ring(uint32_t cursor)
{
	uint16_t margin_x = 0, margin_y = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, off_screen = 0, rebound_speed = 0;
	struct object *object = NULL;

	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &cursor);
	if ((int16_t)(current_object->z_int - current_object->floor_z_int) > 8)
	{
		current_object->x -= current_object->speed_x;
		current_object->y -= current_object->speed_y;
		current_object->speed_x = 0u - current_object->speed_x;
		current_object->speed_y = 0u - current_object->speed_y;
		current_object->floor_block = current_object->previous_floor_block;
		current_object->floor_z = current_object->previous_floor_z;
	}
	current_object->speed_z += 0x6000u;
	current_object->z += current_object->speed_z;
	if (current_object->floor_z_int <= current_object->z_int)
	{
		current_object->z = current_object->floor_z;
		rebound_speed = 0u - current_object->speed_z;
		current_object->speed_z = rebound_speed - ((int32_t)rebound_speed >> 2);
	}
	project_object(&ignored, &ignored_2);
	animate(&ignored_2, &ignored_5, &ignored_6);
	if (current_object->animation_speed == (uint8_t)current_object->animation_timer && current_object->animation_frame == 0x15u)
		spawn_ring_glint(cursor);
	margin_x = 0x20u;
	margin_y = 0x58u;
	off_screen = is_off_screen_margin(margin_x, margin_y);
	if (off_screen == 0u)
	{
		current_object->flags &= ~0x10u;
		if ((current_object->flags & 8u) != 0u)
			current_object->flags |= 0x10u;
		add_to_touchable_list(ignored);
		add_to_rider_list();
		queue_sprite_at_floor();
		draw_child_shadow();
		return;
	}
	current_object->sprite_flags = 4u;
	current_object->sprite_scale = 0x100u;
	object = object_child(current_object);
	object->sprite_flags = 0u;
	object->sprite_scale = 0x100u;
	object_set_handler(current_object, FUNCTION_scattered_ring_vanish);
	scattered_ring_vanish();
}

/* Handler of a scattered ring going away: drifts on by speed_x/speed_y while it and its shadow shrink by
   0x10 of sprite_scale a frame; removed with its shadow once it has shrunk away. */
void scattered_ring_vanish(void)
{
	uint16_t child = 0;
	uint32_t ignored = 0, ignored_3 = 0;
	struct object *object = NULL;
	uint16_t sprite_scale = 0;

	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	object = object_child(current_object);
	object->sprite_scale -= 0x10u;
	sprite_scale = current_object->sprite_scale;
	current_object->sprite_scale = sprite_scale - 0x10u;
	if ((int16_t)sprite_scale > 0x10)
	{
		project_object(&ignored, &ignored_3);
		queue_sprite_at_floor();
		draw_child_shadow();
		return;
	}
	child = current_object->child;
	free_object_2(child);
	delete_current_object();
}

/* Spawns the sparkle of a taken ring at the current object: ring_sparkle_animation, drawn 0x10 up
   (init_sparkle_object); nothing when no block is free. */
void spawn_ring_sparkle(uint32_t sparkle)
{
	uint32_t free_count = 0;
	struct object *object = NULL;

	allocate_object(&free_count, &object);
	if (free_count == 0u)
		return;
	object_set_animation(object, ring_sparkle_animation_data);
	object->sprite_offset_x = 0;
	object->sprite_offset_y = -0x10;
	init_sparkle_object(object);
}

/* Spawns a glint on the current ring: ring_glint_animation, drawn 0x10 right of it and 8 up
   (init_sparkle_object); nothing when no block is free. */
void spawn_ring_glint(uint32_t sparkle)
{
	uint32_t free_count = 0;
	struct object *object = NULL;

	allocate_object(&free_count, &object);
	if (free_count == 0u)
		return;
	object_set_animation(object, ring_glint_animation_data);
	object->sprite_offset_x = 0x10;
	object->sprite_offset_y = -8;
	init_sparkle_object(object);
}

/* Sets up the new sparkle or glint sparkle at the current object's x, y, z and floor_z: sprite_flags
   0x1000, palette 0x1B0, flags 0, handler sparkle_start, its animation to start from the first step at 2
   frames a step. */
void init_sparkle_object(struct object *sparkle)
{
	sparkle->sprite_flags = 0x1000u;
	sparkle->sprite_palette = 0x1B0u;
	sparkle->flags = 0u;
	object_set_handler(sparkle, FUNCTION_sparkle_start);
	sparkle->x = current_object->x;
	sparkle->y = current_object->y;
	sparkle->floor_z = current_object->floor_z;
	sparkle->z = current_object->z;
	sparkle->animation_frame = 0xFFu;
	sparkle->animation_timer = 0;
	sparkle->animation_speed = 2u;
}

/* First frame of a sparkle or glint: projects it to the screen, then becomes sparkle_animate. */
void sparkle_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	project_object(&ignored, &ignored_2);
	object_set_handler(current_object, FUNCTION_sparkle_animate);
	sparkle_animate();
}

/* Handler of a sparkle or glint: animates it and draws it in front of its floor point (depth: the
   floor's screen y + 0x10); removed at the end of its animation. */
void sparkle_animate(void)
{
	struct object *ignored_object = NULL;
	uint32_t at_last_step = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	animate(&ignored, &ignored_2, &at_last_step);
	if ((int8_t)at_last_step >= 0)
	{
		update_screen_position(&ignored_3, &ignored);
		depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + 0x10u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	delete_current_object();
}

/* Unused: spawns a ring that flies from the current object (its parent, 0x20 above it on the screen,
   kind copied) to its player's health gauge: ring_animation, sound 0x7F, speed_x to reach the gauge's x
   + 0x10 (hud_gauge_positions_3p) in 0x3C frames, handler gauge_ring_update. */
void spawn_gauge_ring(uint32_t ring)
{
	uint8_t sound_id = 0;
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL;

	allocate_object(&free_count, &object);
	if (free_count != 0u)
	{
		object->sprite_flags = 0u;
		object->sprite_palette = 0x8430u;
		object->sprite_frame = 0x5E70u;
		object->sprite_offset_x = 0;
		object->sprite_offset_y = 0;
		object_set_handler(object, FUNCTION_gauge_ring_update);
		object->flags = 0u;
		object->sprite_scale = 0x100u;
		object_set_animation(object, ring_animation_data);
		object->animation_speed = 4u;
		object->animation_timer = 0;
		object->animation_frame = 0u;
		object_set_parent(object, current_object);
		object->screen_x = current_object->screen_x;
		object->screen_y = current_object->screen_y - 0x20u;
		object->x_int = current_object->screen_x;
		object->x_fraction = 0u;
		object->y_int = object->screen_y;
		object->y_fraction = 0u;
		object->gauge_ring.base_y = object->screen_y;
		object->direction = 0u;
		object->gauge_ring.step = 0u;
		object->kind = current_object->kind;
		object->speed_x = (int32_t)((uint32_t)(uint16_t)(hud_gauge_positions_3p[current_object->player].x + 0x10u - object->screen_x) << 16) / 0x3C;
		object->gauge_ring.turn_speed = 0x88u;
		object->gauge_ring.hop_timer = 0x1E;
		sound_id = 0x7Fu;
		play_sound(sound_id, &ignored, &ignored_2);
	}
}

/* Unused: the gauge ring's handler: step 0 gauge_ring_rise, step 1 gauge_ring_fall_into_gauge (nothing
   sets step 2), then animates it and queues its sprite. */
void gauge_ring_update(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	switch (current_object->gauge_ring.step)
	{
	case 0:
		gauge_ring_rise();
		break;
	case 1:
		gauge_ring_fall_into_gauge();
		break;
	case 2:
		gauge_ring_rise();
		break;
	}
	animate(&ignored, &ignored_2, &ignored_3);
	queue_sprite(ignored);
}

/* Unused: the gauge ring's step 0: moves on by speed_x while it rises along a sine arc up to 0x40 above
   base_y (direction + turn_speed a frame); after hop_timer frames step 1, with base_y at its gauge's y
   (hud_gauge_positions_3p[kind].y) and drop_height from the distance down to it. */
void gauge_ring_rise(void)
{
	uint16_t gauge_y = 0, y = 0;
	uint32_t direction = 0;
	uint8_t hop_timer = 0;

	current_object->x += current_object->speed_x;
	current_object->screen_x = current_object->x_int;
	current_object->direction += current_object->gauge_ring.turn_speed;
	current_object->direction &= 0x3FFFu;
	direction = current_object->direction;
	y = (uint16_t)(((int16_t)(0u - sine_table[direction >> 4]) >> 8) + current_object->gauge_ring.base_y);
	current_object->y_int = y;
	current_object->screen_y = y;
	hop_timer = current_object->gauge_ring.hop_timer;
	current_object->gauge_ring.hop_timer = hop_timer - 1u;
	if ((int8_t)hop_timer <= 1)
	{
		current_object->gauge_ring.step++;
		gauge_y = (uint16_t)hud_gauge_positions_3p[current_object->kind].y;
		current_object->gauge_ring.base_y = gauge_y;
		current_object->gauge_ring.drop_height = 0u - (uint16_t)((uint32_t)(gauge_y - current_object->screen_y) << 2);
		current_object->gauge_ring.turn_speed = 0x88u;
	}
}

/* Unused: the gauge ring's step 1: moves on by speed_x and drops along a sine arc from base_y by
   drop_height onto its gauge while it shrinks (sprite_scale - 8 a frame); when it has shrunk away the
   parent's health goes up by 1 and the ring is removed. */
void gauge_ring_fall_into_gauge(void)
{
	uint32_t direction = 0;
	struct object *object = NULL;

	current_object->x += current_object->speed_x;
	current_object->screen_x = current_object->x_int;
	current_object->direction += current_object->gauge_ring.turn_speed;
	current_object->direction &= 0x3FFFu;
	direction = current_object->direction;
	current_object->y = (uint32_t)sine_table[direction >> 4] * current_object->gauge_ring.drop_height + ((uint32_t)current_object->gauge_ring.base_y << 16);
	current_object->screen_y = current_object->y_int;
	current_object->sprite_scale -= 8u;
	if ((int16_t)current_object->sprite_scale > 0)
		return;
	object = object_parent(current_object);
	object->health++;
	delete_current_object();
}

/* Unused: when pool 2 has a block, spawns stage_object_templates' first record (the spinning ring) at x,
   y, z (kept in template_spawn_x/_y/_z) with scroll_position in its health halfword, projected,
   find_floor, and a pool 2 shadow child; current_object is kept, current_player is left on the new
   object. */
void spawn_stage_template_0(uint16_t x, uint16_t y, uint16_t z, uint32_t object)
{
	uint32_t cursor = 0, free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	struct object *object_2 = NULL, *saved_current_object = NULL;

	saved_current_object = current_object;
	game->template_spawn_x = x;
	game->template_spawn_y = y;
	game->template_spawn_z = z;
	if (game->free_object_stack_2[0] > 0)
	{
		allocate_object(&free_count, &object_2);
		if (free_count != 0u)
		{
			object_2->sprite_flags = stage_object_templates;
			object_2->sprite_frame = stage_template_0_sprite_frame;
			object_2->sprite_palette = stage_template_0_sprite_palette;
			object_2->hitbox_size_x = stage_template_0_hitbox_size;
			object_2->hitbox_size_y = 0u;
			object_2->animation_speed = stage_template_0_animation_speed;
			object_2->animation_timer = stage_template_0_animation_timer;
			object_2->animation_frame = stage_template_0_animation_frame;
			object_2->kind = stage_template_0_kind;
			object_2->animation = stage_template_0_animation;
			object_2->handler = stage_template_0_handler;
			object_2->sprite_offset_x = stage_template_0_offset_x;
			object_2->sprite_offset_y = stage_template_0_offset_y;
			object_2->hitbox_height = stage_template_0_hitbox_height;
			object_2->ring_spin.spawn_scroll_position = game->scroll_position;
			object_2->flags = 0u;
			object_2->x_int = game->template_spawn_x;
			object_2->x_fraction = 0u;
			object_2->y_int = game->template_spawn_y;
			object_2->y_fraction = 0u;
			object_2->z_int = game->template_spawn_z;
			object_2->z_fraction = 0u;
			current_object = object_2;
			project_object(&ignored, &ignored_2);
			cursor = address_of(object_2);
			find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &cursor);
			current_player = object_as_player(current_object);
			allocate_object_2(&ignored, &ignored_3, &object_2);
			object_2->sprite_flags = 0x1000u;
			object_2->sprite_palette = 0x9FFEu;
			object_2->sprite_frame = 0x5D90u;
			object_set_child(player_as_object(current_player), object_2);
			object_set_parent(object_2, player_as_object(current_player));
		}
	}
	current_object = saved_current_object;
}

/* Unused: spawn_stage_template_0 with record template_index of stage_object_templates (kept in
   template_spawn_index) in place of the first. */
void spawn_stage_template(uint16_t template_index, uint16_t x, uint16_t y, uint16_t z, uint32_t object)
{
	uint32_t cursor = 0, free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	struct object *object_2 = NULL, *saved_current_object = NULL;
	const struct stage_object_template *template_cursor = NULL;

	saved_current_object = current_object;
	game->template_spawn_x = x;
	game->template_spawn_y = y;
	game->template_spawn_z = z;
	game->template_spawn_index = template_index;
	if (game->free_object_stack_2[0] > 0)
	{
		allocate_object(&free_count, &object_2);
		if (free_count != 0u)
		{
			template_cursor = record_at(stage_object_templates_data, game->template_spawn_index * 0x1Au);
			object_2->sprite_flags = template_cursor->sprite_flags;
			object_2->sprite_frame = template_cursor->sprite_frame;
			object_2->sprite_palette = template_cursor->sprite_palette;
			object_2->hitbox_size_x = template_cursor->hitbox_size_x;
			object_2->hitbox_size_y = 0u;
			object_2->animation_speed = template_cursor->animation_speed;
			object_2->animation_timer = template_cursor->animation_timer;
			object_2->animation_frame = template_cursor->animation_frame;
			object_2->kind = template_cursor->kind;
			object_2->animation = template_cursor->animation;
			object_2->handler = template_cursor->handler;
			object_2->sprite_offset_x = template_cursor->sprite_offset_x;
			object_2->sprite_offset_y = template_cursor->sprite_offset_y;
			object_2->hitbox_height = template_cursor->hitbox_height;
			object_2->ring_spin.spawn_scroll_position = game->scroll_position;
			object_2->flags = 0u;
			object_2->x_int = game->template_spawn_x;
			object_2->x_fraction = 0u;
			object_2->y_int = game->template_spawn_y;
			object_2->y_fraction = 0u;
			object_2->z_int = game->template_spawn_z;
			object_2->z_fraction = 0u;
			current_object = object_2;
			project_object(&ignored, &ignored_2);
			cursor = address_of(object_2);
			find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &cursor);
			current_player = object_as_player(current_object);
			allocate_object_2(&ignored, &ignored_3, &object_2);
			object_2->sprite_flags = 0x1000u;
			object_2->sprite_palette = 0x9FFEu;
			object_2->sprite_frame = 0x5D90u;
			object_set_child(player_as_object(current_player), object_2);
			object_set_parent(object_2, player_as_object(current_player));
		}
	}
	current_object = saved_current_object;
}
