/**
 *    Name:        objects/stage_08.c
 *    Description: stage 8's objects, the lava: the treadmill that raises a gate, the flame jets, the rock wall, the collapsing log bridge, the burning boulders and embers, the carriers and the seesaw, the metal platform and the fire wall, the fire trenches, the lava flow under the hanging bridge, the rock slabs and the lava columns
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets up the treadmill: the belt (sprite 0x72B0, kind 0x16, box 0x10 x 0xE9; a first 0x61 x 0xE9 box is
   overwritten at once), the roller (+0x27,+0x18, treadmill_roller_update), the gate's first half
   (+0x73,+0x31, treadmill_gate_update) and its other half (+0xC3,+0x59, treadmill_gate_half_update),
   each with a piece. */
void treadmill_init(void)
{
	uint32_t block = 0, free_count = 0, ignored = 0, ignored_2 = 0;
	struct object *gate = NULL, *object = NULL, *object_7 = NULL;

	current_object->sprite_frame = 0x72B0u;
	current_object->sprite_palette = 0x1150u;
	current_object->sprite_palette |= 0x4000u;
	current_object->sprite_flags = 0xAu;
	current_object->flags |= 2u;
	current_object->hitbox_size_x = 0x61u;
	current_object->hitbox_size_y = 0xE9u;
	current_object->hitbox_offset_x = -0x3D;
	current_object->hitbox_offset_y = 0x4C;
	current_object->hitbox_size_x = 0x10u;
	current_object->hitbox_size_y = 0xE9u;
	current_object->hitbox_offset_x = -0x15;
	current_object->hitbox_offset_y = 0x4C;
	current_object->hitbox_height = 0x20u;
	current_object->kind = 0x16u;
	object_set_handler(current_object, FUNCTION_treadmill_update);
	game->spawn_count = 2u;
	{
		uint32_t result_object = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_treadmill_init, &ignored, &ignored_2, &free_count, &result_object, &block);
		object = pointer_if_any(result_object);
	}
	object_set_child(object_cursor, object);
	copy_position_to(object);
	object->projected_x += 0x27u;
	object->projected_y_int += 0x18u;
	object->sprite_frame = 0x72F0u;
	object->sprite_palette = 0x1160u;
	object->sprite_palette |= 0x4000u;
	object->sprite_flags = 0u;
	object->flags |= 2u;
	object->hitbox_size_x = 0x62u;
	object->hitbox_size_y = 0x28u;
	object->hitbox_offset_x = -0x3A;
	object->hitbox_offset_y = -0xE;
	object->hitbox_height = 0x14u;
	object->kind = 0xCu;
	object_set_handler(object, FUNCTION_treadmill_roller_update);
	object = object_child(object);
	object->sprite_frame = 0x7310u;
	object->sprite_palette = 0x1170u;
	object->sprite_palette |= 0x4000u;
	object_7 = object;
	game->spawn_count = 2u;
	{
		uint32_t result_object_3 = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_treadmill_init_2, &ignored, &ignored_2, &free_count, &result_object_3, &block);
		object = pointer_if_any(result_object_3);
	}
	object_set_child(object_7, object);
	copy_position_to(object);
	object->projected_x += 0x73u;
	object->projected_y_int += 0x31u;
	object->sprite_frame = 0x7340u;
	object->sprite_palette = 0x1190u;
	object->sprite_palette |= 0x4000u;
	object->flags |= 2u;
	object->hitbox_size_x = 0x1Eu;
	object->hitbox_size_y = 0x71u;
	object->hitbox_offset_x = 0x11;
	object->hitbox_offset_y = -0x5C;
	object->hitbox_height = 0x50u;
	object->kind = 0xCu;
	object_set_handler(object, FUNCTION_treadmill_gate_update);
	gate = object;
	object = object_child(object);
	object->sprite_frame = 0x6460u;
	object->sprite_palette = 0x1170u;
	object->sprite_palette |= 0x4000u;
	r14 = address_of(object);
	game->spawn_count = 2u;
	{
		uint32_t result_object_5 = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_treadmill_init_3, &ignored, &ignored_2, &free_count, &result_object_5, &block);
		object = pointer_if_any(result_object_5);
	}
	object_set_child(OBJECT(r14), object);
	object_set_parent(object, gate);
	copy_position_to(object);
	object->projected_x += 0xC3u;
	object->projected_y_int += 0x59u;
	object->sprite_frame = 0x7340u;
	object->sprite_palette = 0x1190u;
	object->sprite_palette |= 0x4000u;
	object->flags |= 2u;
	object->hitbox_size_x = 0x1Eu;
	object->hitbox_size_y = 0x71u;
	object->hitbox_offset_x = 0x11;
	object->hitbox_offset_y = -0x5C;
	object->hitbox_height = 0x50u;
	object->kind = 0xCu;
	object_set_handler(object, FUNCTION_treadmill_gate_half_update);
	object = object_child(object);
	object->sprite_frame = 0x6460u;
	object->sprite_palette = 0x1170u;
	object->sprite_palette |= 0x4000u;
}

/* The treadmill: the summed speed of the players in state 0x22 (treadmill_player_blocks), in whole
   pixels less spawn_arg_1, picks speed_z from treadmill_lift_forces (the gate's lift) and turns the belt
   (belt_phase, treadmill_belt_sprites). Drawn under everything (bucket 0xFF); in the zone list until the
   gate is up (flags bit 0). */
void treadmill_update(void)
{
	uint8_t bucket = 0;
	uint32_t belt_phase = 0, deleted = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, player_index = 0, speed_level = 0, total_speed = 0;
	struct player *player_block = NULL;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted == 1u)
		return;
	current_object->speed_z = 0;
	player_index = 2u;
	total_speed = 0u;
	do
	{
		player_block = pointer_if_any(GAME_VARIABLES + treadmill_player_blocks[player_index]);
		if (player_block->state == 0x22u)
			total_speed += player_linked_object(player_block)->speed;
		player_index--;
	} while ((int32_t)player_index >= 0);
	speed_level = total_speed;
	if (speed_level == 0u)
	{
		bucket = 0xFFu;
		queue_sprite_in_bucket(bucket);
		if ((current_object->flags & 1u) == 0u)
			add_to_zone_list(bucket);
		current_object->flags &= ~0x8000000u;
		return;
	}
	speed_level = ((speed_level >> 24) & 0xFu) - current_object->spawn_arg_1;
	if ((int32_t)speed_level < 0)
		speed_level = 0u;
	current_object->speed_z = treadmill_lift_forces[speed_level];
	current_object->treadmill_update.belt_phase += speed_level * 9u;
	current_object->treadmill_update.belt_phase &= 0x7Fu;
	belt_phase = current_object->treadmill_update.belt_phase;
	current_object->sprite_frame = treadmill_belt_sprites[belt_phase >> 4];
	bucket = 0xFFu;
	queue_sprite_in_bucket(bucket);
	if ((current_object->flags & 1u) == 0u)
		add_to_zone_list(bucket);
	current_object->flags &= ~0x8000000u;
}

/* The treadmill's roller: its frame and its piece's (0x10 right, 8 up) from treadmill_roller_sprites and
   treadmill_roller_part_sprites by the treadmill's belt_phase >> 5; touchable, kept at full health. */
void treadmill_roller_update(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	r14 = object_parent(current_object)->treadmill_update.belt_phase >> 5;
	current_object->sprite_frame = treadmill_roller_sprites[r14];
	queue_sprite(0u);
	current_object = object_child(current_object);
	current_object->sprite_frame = treadmill_roller_part_sprites[r14];
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	current_object->screen_x += 0x10u;
	current_object->screen_y -= 8u;
	depth = (uint16_t)(object_cursor->screen_y + 2u);
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_cursor;
	current_object->health = 0x7F;
	add_to_touchable_list(ignored);
}

/* The gate's first half: falls (fall_to_floor) with the treadmill's speed_z taken off (its lift) and
   stops 0x28 above its floor, where it sets the treadmill's flags bit 0 (sound 0x1E once); while moving,
   sounds 0x1E and 0xC. Its chain-top piece 0x63 above is drawn on top; touchable, kept at full health. */
void treadmill_gate_update(void)
{
	uint8_t sound_id = 0;
	uint16_t draw_bucket = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	struct object *object = NULL, *ignored_object = NULL;
	uint8_t sound_1e_timer = 0, sound_c_timer = 0;

	move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
	fall_to_floor(&ignored, &ignored_5, &ignored_2);
	current_object->speed_z += 0u - object_parent(current_object)->speed_z;
	if ((uint16_t)(current_object->floor_z_int - current_object->z_int) != 0x28u)
	{
		if (current_object->speed < current_object->speed_z || (uint32_t)current_object->speed_z == 0u)
		{
			if (current_object->speed < current_object->speed_z)
			{
				current_object->speed = current_object->speed_z;
				current_object->speed += 0x3C000u;
				sound_1e_timer = current_object->treadmill_gate_update.sound_1e_timer;
				current_object->treadmill_gate_update.sound_1e_timer = sound_1e_timer - 1u;
				if (sound_1e_timer == 0u)
				{
					sound_id = 0x1Eu;
					play_sound(sound_id, &ignored_5, &ignored_2);
					current_object->treadmill_gate_update.sound_1e_timer = 0x14u;
				}
			}
		}
		else
		{
			current_object->speed = current_object->speed_z;
			current_object->speed -= 0x3C000u;
			sound_c_timer = current_object->treadmill_gate_update.sound_c_timer;
			current_object->treadmill_gate_update.sound_c_timer = sound_c_timer - 1u;
			if (sound_c_timer == 0u)
			{
				sound_id = 0xCu;
				play_sound(sound_id, &ignored_5, &ignored_2);
				current_object->treadmill_gate_update.sound_c_timer = 0x3Cu;
			}
		}
	}
	object = object_parent(current_object);
	object->flags &= ~1u;
	if ((int16_t)(current_object->floor_z_int - current_object->z_int) >= 0x28)
	{
		object->flags |= 1u;
		if ((uint32_t)current_object->speed_z != 0u && current_object->treadmill_gate_update.reached_top == 0u)
		{
			sound_id = 0x1Eu;
			play_sound(sound_id, &ignored_5, &ignored_2);
			current_object->treadmill_gate_update.reached_top = 1u;
		}
		current_object->speed_z = 0;
	}
	depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->previous_floor_z) >> 16) - game->view_y - 0x25u);
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_child(object_cursor);
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	current_object->screen_y -= 0x63u;
	draw_bucket = 0u;
	queue_sprite_in_bucket(draw_bucket);
	current_object = object_cursor;
	current_object->health = 0x7F;
	add_to_touchable_list(draw_bucket);
}

/* The gate's other half: takes the first half's z, with its chain-top piece 0x63 above drawn on top
   (bucket 0); touchable, kept at full health. */
void treadmill_gate_half_update(void)
{
	struct object *ignored_object = NULL;
	uint16_t draw_bucket = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	current_object = object_parent(object_cursor);
	object_cursor->z = current_object->z;
	current_object = object_cursor;
	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->previous_floor_z) >> 16) - game->view_y - 0x25u);
	queue_sprite_at_depth(&ignored_object, &depth);
	current_object = object_child(object_cursor);
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	current_object->screen_y -= 0x63u;
	draw_bucket = 0u;
	queue_sprite_in_bucket(draw_bucket);
	current_object = object_cursor;
	current_object->health = 0x7F;
	add_to_touchable_list(draw_bucket);
}

/* Sets up a flame jet: the nozzle (flame_jet_nozzle_sprites[spawn_arg_1], box 0x4C x 6, kind 0x14,
   direction spawn_arg_2) with a shadow piece, and a flame (0x6910, kind 0x14, angle 0x158, 0x350 with
   spawn_arg_1, flame_jet_pilot) with 9 pieces scaled 0x168 down by 0x18. The flame's start offset tests
   the shadow's spawn_arg_1. */
void flame_jet_init(void)
{
	uint8_t piece_frame = 0;
	uint16_t piece_scale = 0;
	uint32_t block = 0, free_count = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL;

	current_object->sprite_frame = flame_jet_nozzle_sprites[current_object->spawn_arg_1];
	current_object->sprite_palette = 0x9180u;
	current_object->flags |= 2u;
	current_object->hitbox_size_x = 0x4Cu;
	current_object->hitbox_size_y = 6u;
	current_object->hitbox_offset_x = -0x1A;
	current_object->hitbox_offset_y = -2;
	current_object->hitbox_height = 0x20u;
	current_object->kind = 0x14u;
	current_object->direction = current_object->spawn_arg_2;
	object_set_handler(current_object, FUNCTION_flame_jet_nozzle_update);
	current_object = object_child(current_object);
	current_object->sprite_frame = 0x6990u;
	current_object->sprite_palette = 0x9FFEu;
	current_object->sprite_palette |= 0x4000u;
	current_object->sprite_flags = 0xAu;
	if (object_cursor->spawn_arg_1 != 0u)
	{
		current_object->sprite_flags = 5u;
		current_object->sprite_flags |= 0x40u;
		current_object->sprite_flags |= 0x80u;
	}
	game->spawn_count = 0xAu;
	{
		uint32_t result_object = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_flame_jet_init, &ignored, &ignored_2, &free_count, &result_object, &block);
		object = pointer_if_any(result_object);
	}
	current_object = object_child(object_cursor);
	object_set_child(current_object, object);
	copy_position_to(object);
	if (current_object->spawn_arg_1 != 0u)
	{
		object->projected_x -= 0x26u;
		object->projected_y_int -= 0x37u;
	}
	object->sprite_scale = 0x100u;
	object->spawn_arg_2 = 0x180u;
	object->sprite_flags = 0u;
	object->sprite_frame = 0x6910u;
	object->sprite_palette = 0x7B0u;
	object->sprite_palette |= 0x4000u;
	object->flags |= 2u;
	object->hitbox_size_x = 0x3Cu;
	object->hitbox_size_y = 6u;
	object->hitbox_offset_x = 0x10;
	object->hitbox_offset_y = -0x22;
	object->hitbox_height = 0x20u;
	object->kind = 0x14u;
	object->spawn_arg_1 = object_cursor->spawn_arg_1;
	object->flame_jet.growth_rate = 0x200;
	object->flame_jet.growth_rate_high = 0u;
	current_object->direction = object_cursor->spawn_arg_2;
	object->flame_jet.angle = 0x158u;
	object_set_handler(object, FUNCTION_flame_jet_pilot);
	if (object->spawn_arg_1 != 0u)
	{
		object->flame_jet.angle = 0x350u;
		object->sprite_flags = 7u;
	}
	r14 = address_of(object);
	piece_scale = 0x180u;
	piece_frame = 0u;
	for (;;)
	{
		object = object_child(object);
		if (link_of_object(object) == 0xFFFFu)
			break;
		object->sprite_frame = 0x6910u;
		object->sprite_palette = 0x7B0u;
		object->sprite_palette |= 0x4000u;
		object->sprite_flags = OBJECT(r14)->sprite_flags;
		piece_frame = (uint8_t)((uint8_t)(piece_frame + 1u) & 3u);
		object->piece_frame = piece_frame;
		piece_scale -= 0x18u;
		object->sprite_scale = piece_scale;
	}
}

/* Draws a flame jet's nozzle, removed off screen, and its shadow piece under everything (bucket 0xFF).
   With spawn_arg_1 0 the nozzle is the touchable part, its hitbox_size_y 1.5 times the flame front's
   screen distance; with spawn_arg_1 set it is drawn on top (bucket 0) and the flame carries the touch
   box. */
void flame_jet_nozzle_update(void)
{
	uint8_t bucket = 0;
	uint16_t offset_x = 0, offset_y = 0;
	uint32_t deleted = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	unproject_object(&ignored, &ignored_2, &ignored_3, &ignored_4);
	delete_if_off_screen(&deleted, &ignored_2, &ignored_3);
	if ((uint8_t)deleted == 1u)
		return;
	if (current_object->spawn_arg_1 != 0u)
	{
		bucket = 0u;
		queue_sprite_in_bucket(bucket);
	}
	else
	{
		queue_sprite(0u);
		current_object->health = 0x7F;
		current_object = object_child(object_cursor);
		current_object = object_child(current_object);
		r14 = (uint16_t)((current_object->projected_x - object_cursor->projected_x) * 3u) >> 1;
		current_object = object_cursor;
		current_object->hitbox_size_y = r14;
		add_to_touchable_list(deleted);
	}
	current_object = object_child(current_object);
	if (object_cursor->spawn_arg_1 != 0u)
	{
		offset_x = 3u;
		offset_y = 0x19u;
	}
	else
	{
		offset_x = 1u;
		offset_y = 1u;
	}
	place_sprite_near_cursor(offset_x, offset_y);
	bucket = 0xFFu;
	queue_sprite_in_bucket(bucket);
}

/* The pilot flame: until stage_trigger_bits is set, speed grows to about 0x666 and shrinks to 0 again
   (growth_rate 0x80 and -0x80) through flame_jet_burn. Then sprite_scale = spawn_arg_2 (0x180),
   growth_rate 0x380 and flame_jet_ignite. */
void flame_jet_pilot(void)
{
	if (game->stage_trigger_bits != 0u)
	{
		current_object->sprite_scale = current_object->spawn_arg_2;
		current_object->flame_jet.growth_rate = 0x380;
		object_set_handler(current_object, FUNCTION_flame_jet_ignite);
		flame_jet_ignite();
		return;
	}
	if (current_object->flame_jet.growth_rate < 0)
	{
		if (current_object->speed > 0)
		{
			flame_jet_burn();
			return;
		}
		current_object->flame_jet.growth_rate = 0x80;
		current_object->speed = 0;
		flame_jet_burn();
		return;
	}
	if (current_object->speed <= 0x666)
	{
		flame_jet_burn();
		return;
	}
	current_object->flame_jet.growth_rate = -0x80;
	if (current_object->speed > 0)
	{
		flame_jet_burn();
		return;
	}
	current_object->flame_jet.growth_rate = 0x80;
	current_object->speed = 0;
	flame_jet_burn();
}

/* The jet fires: flame_jet_burn while speed grows (growth_rate 0x380) up to 0xF000, then growth_rate 0
   and flame_jet_burn as the handler. */
void flame_jet_ignite(void)
{
	if (current_object->speed <= 0xF000)
	{
		flame_jet_burn();
		return;
	}
	current_object->flame_jet.growth_rate = 0;
	object_set_handler(current_object, FUNCTION_flame_jet_burn);
	flame_jet_burn();
}

/* The flame of a flame jet: its front sits at the nozzle + speed along angle (speed grows by
   growth_rate), flickering through flame_jet_flame_sprites; with spawn_arg_1 set it is the touchable
   part (hitbox_size_y = its screen distance from the nozzle). Once stage_trigger_bits is set its 9
   pieces fill the line back to the nozzle. */
void flame_jet_burn(void)
{
	struct object *ignored_object = NULL;
	uint16_t flame_step_x = 0, flame_step_y = 0, offset_x = 0, offset_y = 0, piece_number = 0;
	uint32_t depth = 0, flame_angle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, speed = 0, speed_x = 0, speed_y = 0;
	uint16_t projected_x = 0, nozzle_x = 0, projected_y_int = 0, nozzle_y = 0;

	current_object->speed += current_object->flame_jet.growth_rate;
	flame_angle = current_object->flame_jet.angle;
	speed = current_object->speed;
	direction_to_speed(speed, &flame_angle, &speed_x, &speed_y);
	current_object->speed_x = speed_x;
	current_object->speed_y = speed_y;
	current_object = object_parent(object_cursor);
	object_cursor->projected_x = current_object->projected_x;
	object_cursor->projected_y = current_object->projected_y;
	current_object = object_cursor;
	if (current_object->spawn_arg_1 == 0u)
	{
		current_object->projected_x += 0xCu;
		current_object->projected_y_int += 6u;
	}
	else
	{
		current_object->projected_x -= 0x16u;
		current_object->projected_y_int += 0xDu;
	}
	move_object_projected(&ignored, &ignored_2, &ignored_3, &ignored_4);
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_object->flame_jet.frame_phase++;
	current_object->flame_jet.frame_phase &= 3u;
	current_object->sprite_frame = flame_jet_flame_sprites[(uint8_t)current_object->flame_jet.frame_index];
	current_object->flame_jet.frame_index++;
	if (current_object->flame_jet.frame_index > 4)
		current_object->flame_jet.frame_index = 0;
	depth = (uint16_t)current_object->screen_y;
	current_object->screen_y -= 0x28u;
	queue_sprite_at_depth(&ignored_object, &depth);
	if (current_object->spawn_arg_1 != 0u)
	{
		current_object = object_parent(object_cursor);
		r14 = (uint16_t)(current_object->projected_x - object_cursor->projected_x);
		current_object = object_cursor;
		current_object->health = 0x7F;
		current_object->hitbox_size_y = r14;
		add_to_touchable_list(ignored);
	}
	if (game->stage_trigger_bits == 0u)
		return;
	current_object = object_parent(object_cursor);
	flame_step_x = (uint16_t)current_object->projected_x;
	flame_step_y = (uint16_t)current_object->projected_y_int;
	current_object = object_cursor;
	if (current_object->spawn_arg_1 == 0u)
	{
		flame_step_x -= 6u;
		flame_step_y += 5u;
	}
	else
		flame_step_y += 0x18u;
	projected_x = object_cursor->projected_x;
	nozzle_x = flame_step_x;
	r14 = (uint16_t)(nozzle_x - projected_x);
	if (nozzle_x != projected_x)
		r14 = (uint16_t)((int16_t)r14 / 0xA);
	projected_y_int = object_cursor->projected_y_int;
	nozzle_y = flame_step_y;
	flame_step_y = (uint16_t)(nozzle_y - projected_y_int);
	if (nozzle_y != projected_y_int)
		flame_step_y = (uint16_t)((int16_t)flame_step_y / 0xA);
	current_object = object_child(object_cursor);
	piece_number = 1u;
	do
	{
		current_object->sprite_frame = object_cursor->sprite_frame;
		offset_x = (uint16_t)(r14 * piece_number);
		offset_y = (uint16_t)((uint32_t)flame_step_y * piece_number);
		place_sprite_near_cursor(offset_x, offset_y);
		current_object->direction++;
		current_object->direction &= 3u;
		current_object->sprite_frame = flame_jet_flame_sprites[(uint8_t)current_object->piece_frame];
		current_object->piece_frame++;
		if (current_object->piece_frame > 4)
			current_object->piece_frame = 0;
		depth = (uint16_t)(current_object->screen_y + 0x28u);
		queue_sprite_at_depth(&ignored_object, &depth);
		piece_number++;
		current_object = object_child(current_object);
	} while (link_of_object(current_object) != 0xFFFFu);
}

/* Sets up a rock wall (sprite 0x7C18, palette 0x87C0): box 0x18 x 0x4D, height 0xB4, kind 0xC, its two
   sparkle parts in palette 0x8A10; then rock_wall_update. */
void rock_wall_init(void)
{
	current_object->sprite_frame = 0x7C18u;
	current_object->sprite_palette = 0x87C0u;
	current_object->flags |= 2u;
	current_object->hitbox_size_x = 0x18u;
	current_object->hitbox_size_y = 0x4Du;
	current_object->hitbox_offset_x = 9;
	current_object->hitbox_offset_y = -0x39;
	current_object->hitbox_height = 0xB4u;
	current_object->kind = 0xCu;
	current_object->rock_wall.frame_count = 2;
	object_set_handler(current_object, FUNCTION_rock_wall_update);
	current_object = object_child(current_object);
	current_object->sprite_palette = 0x8A10u;
	current_object = object_child(current_object);
	current_object->sprite_palette = 0x8A10u;
}

/* A rock wall: touched by an attacking player (the toucher's flag 0x40) it crumbles open, a
   rock_wall_break_frames frame every 3 frames, dropping spawn_arg_1 rings at angle spawn_arg_2 at the
   fifth. While whole its two parts sparkle and glint, pausing twinkle_delay (0x1E) frames after each
   glint. */
void rock_wall_update(void)
{
	struct object *ignored_object = NULL;
	uint8_t bucket = 0;
	uint16_t offset_x = 0, offset_y = 0;
	uint32_t slope_height = 0, cursor = 0, deleted = 0, depth = 0, ignored = 0, ignored_2 = 0, random_value = 0, ring = 0;
	uint16_t twinkle_delay = 0, direction = 0, direction_2 = 0;

	unproject_object(&ignored, &ignored_2, &slope_height, &cursor);
	delete_if_off_screen(&deleted, &ignored_2, &slope_height);
	if ((uint8_t)deleted == 1u)
		return;
	if (current_object->rock_wall.breaking != 0u)
	{
		if (current_object->rock_wall.break_frame < 0xD)
		{
			current_object->rock_wall.frame_count++;
			if (current_object->rock_wall.frame_count > 2)
			{
				current_object->rock_wall.break_frame++;
				current_object->sprite_frame = rock_wall_break_frames[(uint8_t)current_object->rock_wall.break_frame];
				current_object->rock_wall.frame_count = 0;
				if ((uint8_t)current_object->rock_wall.break_frame == 5u && current_object->spawn_arg_1 != 0u)
				{
					game->rings_to_release = current_object->spawn_arg_1;
					game->released_ring_angle = current_object->spawn_arg_2;
					game->released_ring_flip = 0u;
					game->released_rings_random = 0u;
					drop_rings(slope_height, &cursor, &r14, &random_value, &ring);
				}
			}
			add_to_touchable_list(deleted);
		}
	}
	else if ((current_object->flags & 4u) == 0u || (object_touched_by(current_object)->flags & 0x40u) == 0u)
		add_to_touchable_list(deleted);
	else
	{
		current_object->rock_wall.breaking = 1u;
		if (current_object->rock_wall.break_frame < 0xD)
		{
			current_object->rock_wall.frame_count++;
			if (current_object->rock_wall.frame_count > 2)
			{
				current_object->rock_wall.break_frame++;
				current_object->sprite_frame = rock_wall_break_frames[(uint8_t)current_object->rock_wall.break_frame];
				current_object->rock_wall.frame_count = 0;
				if ((uint8_t)current_object->rock_wall.break_frame == 5u && current_object->spawn_arg_1 != 0u)
				{
					game->rings_to_release = current_object->spawn_arg_1;
					game->released_ring_angle = current_object->spawn_arg_2;
					game->released_ring_flip = 0u;
					game->released_rings_random = 0u;
					drop_rings(slope_height, &cursor, &r14, &random_value, &ring);
				}
			}
			add_to_touchable_list(deleted);
		}
	}
	bucket = 0xFFu;
	queue_sprite_in_bucket(bucket);
	if (current_object->rock_wall.break_frame < 1)
	{
		twinkle_delay = current_object->rock_wall.twinkle_delay;
		current_object->rock_wall.twinkle_delay = twinkle_delay - 1u;
		if (twinkle_delay != 0u)
			return;
		current_object->rock_wall.twinkle_delay = 0u;
		current_object = object_child(current_object);
		direction = current_object->direction;
		current_object->direction = direction - 1u;
		if (direction == 0u)
		{
			current_object->direction = 2u;
			current_object->sprite_frame = rock_wall_sparkle_frames[(uint8_t)current_object->piece_frame];
			current_object->piece_frame++;
			if (current_object->piece_frame > 0x19)
				current_object->piece_frame = 0;
		}
		offset_x = 8u;
		offset_y = 0xFFEBu;
		place_sprite_near_cursor(offset_x, offset_y);
		depth = (uint16_t)(object_cursor->screen_y - 1u);
		queue_sprite_at_depth(&ignored_object, &depth);
		current_object = object_child(current_object);
		direction_2 = current_object->direction;
		current_object->direction = direction_2 - 1u;
		if (direction_2 == 0u)
		{
			current_object->direction = 4u;
			current_object->sprite_frame = rock_wall_glint_frames[rock_wall_glint_steps[(uint8_t)current_object->piece_frame]];
			current_object->piece_frame++;
			if (current_object->piece_frame > 0x13)
			{
				current_object->piece_frame = 0;
				object_cursor->rock_wall.twinkle_delay = 0x1Eu;
			}
		}
		offset_x = 5u;
		offset_y = 0xFFD1u;
		place_sprite_near_cursor(offset_x, offset_y);
		depth = (uint16_t)(object_cursor->screen_y - 1u);
		queue_sprite_at_depth(&ignored_object, &depth);
	}
}

/* State 1: a sagging plank, a platform, until event_1c_riding (plank 0: sound 9); 2: it hangs from the
   previous plank at its angle + bridge_swing_angle (not below 0x200). Plank 0 falls from 0x300 to 0x200
   and swings with decay (sound 0x20 a swing); after 6 it stops, clears event_1c_ride_phase and shows
   sign 0x16. Removed at scroll 0x9000. */
void collapsing_bridge_plank_update(void)
{
	uint8_t sound_id = 0, start_frame = 0;
	uint16_t kind = 0, x = 0, y = 0, z = 0;
	uint32_t r0 = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, plank_index = 0, sag = 0, sag_table = 0, sign = 0, swing_dx = 0, swing_dz = 0;
	struct object *object = NULL, *ignored_object = NULL;

	switch (current_object->collapsing_bridge_plank.state)
	{
	case 0:
	case 3:
		current_object->collapsing_bridge_plank.state++;
		current_object->collapsing_bridge_plank.angle = 0x3000000u;
		current_object->sprite_offset_x = -4;
		current_object->sprite_offset_y = -4;
		current_object->collapsing_bridge_plank.angle_speed = 0;
		current_object->collapsing_bridge_plank.swing_count = 0u;
		current_object->collapsing_bridge_plank.plank_index--;
		current_object->collapsing_bridge_plank.roll_timer = 0u;
		current_object->collapsing_bridge_plank.roll_frames = current_object->collapsing_bridge_plank.plank_index * 2u;
		object_set_animation(current_object, collapsing_bridge_plank_animation_data);
		start_frame = current_object->collapsing_bridge_plank.plank_index & 7u;
		current_object->animation_frame = start_frame;
		current_object->animation_speed = 3u;
		current_object->animation_timer = start_frame & 3u;
		if (current_object->collapsing_bridge_plank.plank_index == 0u)
		{
			game->bridge_swing_angle = 0;
			game->bridge_swing_speed = 0;
		}
		project_object(&ignored, &ignored_2);
		return;
	case 1:
		current_object->previous_floor_z = current_object->floor_z;
		plank_index = current_object->collapsing_bridge_plank.plank_index;
		sag_table = bridge_0_sag_ADDRESS;
		if (current_object->collapsing_bridge_plank.bridge != 0u)
			sag_table = bridge_1_sag_ADDRESS;
		sag = mem_read16(sag_table + plank_index * 2u);
		if ((sag & ~0xFFu) == 0u)
			sag = 0u;
		current_object->previous_floor_z += sag << 8;
		current_object->speed_x += (int32_t)((uint32_t)current_object->previous_floor_z - current_object->speed_x) >> 2;
		current_object->z_int = current_object->speed_x_int;
		update_screen_position(&ignored, &ignored_2);
		if (game->event_1c_riding != 0u)
		{
			current_object->collapsing_bridge_plank.state++;
			if (current_object->collapsing_bridge_plank.plank_index == 0u)
			{
				sound_id = 9u;
				play_sound(sound_id, &ignored_2, &ignored_3);
			}
		}
		if ((uint16_t)(current_object->screen_x + 0x50u) >= 0x1B0u)
			return;
		add_to_platform_list();
		depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->collapsing_bridge_plank.depth_offset);
		current_object->draw_depth = depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 2:
		if (game->scroll_position >= 0x9000u)
		{
			delete_current_object();
			return;
		}
		if (current_object->collapsing_bridge_plank.plank_index != 0u)
		{
			object = object_collapsing_bridge_plank_previous_plank(current_object);
			current_object->collapsing_bridge_plank.angle = object->collapsing_bridge_plank.angle;
			current_object->collapsing_bridge_plank.angle += game->bridge_swing_angle;
			current_object->collapsing_bridge_plank.angle &= 0x3FFFFFFu;
			if ((int16_t)(uint16_t)(current_object->collapsing_bridge_plank.angle >> 16u) < 0x200)
				current_object->collapsing_bridge_plank.angle = 0x2000000u;
			r0 = (uint16_t)(current_object->collapsing_bridge_plank.angle >> 16u);
			swing_dx = sine_table[r0] * 0x40u;
			current_object->x = object->x;
			current_object->x += swing_dx;
			swing_dz = cosine_table[r0] * 0x40u;
			current_object->z = object->z;
			current_object->z -= swing_dz;
			current_object->flags_low &= ~1u;
			current_object->flags_low |= object->flags_low & 1u;
			current_object->collapsing_bridge_plank.swing_count = object->collapsing_bridge_plank.swing_count;
		}
		else if ((current_object->flags & 1u) == 0u)
		{
			if (current_object->collapsing_bridge_plank.swing_count != 0u)
			{
				game->bridge_swing_speed -= 0x200u;
				game->bridge_swing_angle += game->bridge_swing_speed;
				if (game->bridge_swing_speed_int < 0 && game->bridge_swing_angle <= 0)
				{
					current_object->collapsing_bridge_plank.swing_count++;
					if ((int8_t)current_object->collapsing_bridge_plank.swing_count >= 6)
					{
						current_object->flags |= 1u;
						game->event_1c_ride_phase = 0u;
						x = 0xBA0u;
						y = 0xEA4u;
						kind = 0x16u;
						z = 0x660u;
						spawn_sign(x, y, kind, z, &ignored_2, &sign);
					}
					game->bridge_swing_speed = 0u - game->bridge_swing_speed;
					game->bridge_swing_speed = (int32_t)(game->bridge_swing_speed * 0x5Eu) >> 8;
					sound_id = 0x20u;
					play_sound(sound_id, &ignored_2, &ignored_3);
				}
			}
			else
			{
				current_object->collapsing_bridge_plank.angle_speed -= 0x3000u;
				current_object->collapsing_bridge_plank.angle += current_object->collapsing_bridge_plank.angle_speed;
				game->bridge_head_angle = (uint16_t)(current_object->collapsing_bridge_plank.angle >> 16u);
				if ((int16_t)(uint16_t)(current_object->collapsing_bridge_plank.angle >> 16u) <= 0x200)
				{
					current_object->collapsing_bridge_plank.angle = 0x2000000u;
					current_object->collapsing_bridge_plank.angle_speed = 0;
					current_object->collapsing_bridge_plank.swing_count++;
					game->bridge_swing_speed = -0x10000;
				}
				game->bridge_swing_angle += 0x2000u;
			}
		}
		if ((int8_t)current_object->collapsing_bridge_plank.swing_count < 3)
			animate(&ignored_2, &ignored_4, &ignored_5);
		else
		{
			if ((int16_t)current_object->collapsing_bridge_plank.roll_timer < (int16_t)current_object->collapsing_bridge_plank.roll_frames)
			{
				current_object->collapsing_bridge_plank.roll_timer++;
				animate(&ignored_2, &ignored_4, &ignored_5);
				project_object(&ignored, &ignored_2);
				if (current_object->screen_y > 0xE0)
					return;
				if ((int8_t)current_object->collapsing_bridge_plank.swing_count < 1)
				{
					queue_sprite(ignored_2);
					return;
				}
				depth = 0u;
				queue_sprite_at_depth(&ignored_object, &depth);
				return;
			}
			current_object->sprite_frame = mem_read16(current_object->animation + 2u);
		}
		project_object(&ignored, &ignored_2);
		if (current_object->screen_y > 0xE0)
			return;
		if ((int8_t)current_object->collapsing_bridge_plank.swing_count < 1)
		{
			queue_sprite(ignored_2);
			return;
		}
		depth = 0u;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
}

/* Sets up a burning boulder from burning_boulder_records[sprite_frame]: x, start_delay and path
   (0xFFFFFFFF: the follower, 0x120 wide, spawn_chaser_back_zone 2; else lead_burning_boulder); y 0x3E0 -
   0x60 * sprite_frame, box 0x90 x 0x90, kind 0x14, 0x70 above its floor; four flames chained through
   child, then burning_boulder_update. */
void burning_boulder_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, zone_index = 0;
	const struct burning_boulder_record *boulder_record = NULL;
	struct object *object_2 = NULL, *zone = NULL;
	uint8_t flames_left_before = 0;

	boulder_record = record_at(burning_boulder_records_data, current_object->sprite_frame * 2u * 4u);
	current_object->x_int = boulder_record->x;
	current_object->x_fraction = 0u;
	current_object->burning_boulder.start_delay = boulder_record->start_delay;
	current_object->burning_boulder.path = boulder_record->path;
	current_object->y = 0x3E00000;
	current_object->y_int -= current_object->sprite_frame * 0x60u;
	current_object->sprite_flags = 0x1004u;
	current_object->sprite_frame = 0xAA58u;
	current_object->sprite_palette = 0x51B0u;
	current_object->kind = 0x14u;
	current_object->flags = 2u;
	current_object->hitbox_size_x = 0x90u;
	current_object->hitbox_size_y = 0x90u;
	current_object->burning_boulder.state = 0u;
	current_object->burning_boulder.depth_offset = 0x20u;
	current_object->speed_x = 0;
	current_object->direction = 0x200u;
	current_object->hitbox_height = 0xA0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->hitbox_offset_x = -0x20;
	current_object->hitbox_offset_y = -0x70;
	current_object->speed_z = 0;
	current_object->burning_boulder.rumble_timer = 0x3Cu;
	game->burning_boulder_released = 0u;
	game->burning_boulder_release_timer = 0;
	object_set_animation(current_object, burning_boulder_roll_animation_data);
	current_object->animation_frame = 0u;
	current_object->animation_speed = 2u;
	current_object->animation_timer = 0;
	if ((uint16_t)current_object->burning_boulder.path == 0xFFFFu)
	{
		current_object->hitbox_size_x = 0x120u;
		zone_index = 2u;
		zone = spawn_chaser_back_zone(zone_index, NULL);
	}
	if ((uint16_t)current_object->burning_boulder.path != 0xFFFFu)
		game_set_lead_burning_boulder(current_object);
	{
		uint32_t result_object = address_of(zone);
		find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &result_object);
		zone = pointer_if_any(result_object);
	}
	current_object->z = current_object->floor_z;
	current_object->z_int -= 0x70u;
	project_object(&ignored, &ignored_2);
	current_object->burning_boulder.holding_back = 0u;
	current_object->burning_boulder.wait_timer = 0;
	if (game->free_object_stack < 4)
		return;
	game->boulder_flames_left = 4;
	game->boulder_flame_number = 0u;
	object_2 = current_object;
	do
	{
		allocate_object(&ignored, &zone);
		zone->sprite_flags = 0x100Au;
		zone->sprite_palette = 0x51C0u;
		zone->flags = 0u;
		zone->sprite_offset_x = 0;
		zone->sprite_offset_y = 0;
		zone->kind = game->boulder_flame_number;
		game->boulder_flame_number++;
		object_set_handler(zone, FUNCTION_burning_boulder_flame_start);
		object_set_burning_boulder_flame_boulder(zone, current_object);
		object_set_child(object_2, zone);
		object_2 = zone;
		flames_left_before = game->boulder_flames_left;
		game->boulder_flames_left = flames_left_before - 1u;
	} while ((int8_t)flames_left_before > 1);
	object_set_handler(current_object, FUNCTION_burning_boulder_update);
}

/* State 0 waits start_delay and falls to its floor (shake, sound 7); 1 the leader rolls along y as a
   chaser (path records, sound 0xD) until it has no floor past scroll 0x3300; 2 the follower rolls at the
   leader's speed; 3 falls away, flames and follower removed; 4 waits for burning_boulder_released; 5
   drops onto the seesaw, seesaw_launched from z 0x9E0. */
void burning_boulder_update(void)
{
	uint32_t zero = 0;
	uint8_t sound_id = 0;
	uint16_t animation_speed = 0, roll_speed = 0;
	uint32_t depth = 0, drop_step = 0, flames_left = 0, floor_slope = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, slope_factor = 0, speed_level = 0, step_y = 0;
	const struct chase_step_with_limit *path_cursor = NULL;
	struct object *object = NULL, *ignored_object = NULL;
	uint8_t hold_timer = 0;
	uint16_t start_delay = 0, wait_timer = 0, record_scroll = 0, record_y = 0, next_slow_timer = 0, rumble_before = 0, rumble_after = 0, start_delay_2 = 0;
	uint32_t rumble_timer_halfword = 0;

	switch (current_object->burning_boulder.state)
	{
	case 0:
	case 6:
		start_delay = current_object->burning_boulder.start_delay;
		current_object->burning_boulder.start_delay = start_delay - 1u;
		if ((int16_t)start_delay > 1)
			return;
		current_object->burning_boulder.start_delay = 0;
		current_object->speed_z += 0x6000u;
		current_object->z += current_object->speed_z;
		find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		if (current_object->z_int < current_object->floor_z_int)
		{
			project_object(&ignored, &ignored_2);
			add_to_zone_list(ignored);
			depth = (uint16_t)(current_object->screen_y - current_object->burning_boulder.depth_offset);
			if ((uint16_t)(current_object->burning_boulder.path >> 16u) == 0xFFFFu)
				depth = (uint16_t)(depth - 0x20u);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		current_object->z = current_object->floor_z;
		current_object->burning_boulder.state++;
		if ((uint16_t)(current_object->burning_boulder.path >> 16u) == 0xFFFFu)
			current_object->burning_boulder.state = 2u;
		game->camera_shake_active = 1u;
		sound_id = 7u;
		play_sound(sound_id, &ignored_2, &ignored_3);
		project_object(&ignored, &ignored_2);
		add_to_zone_list(ignored);
		depth = (uint16_t)(current_object->screen_y - current_object->burning_boulder.depth_offset);
		if ((uint16_t)(current_object->burning_boulder.path >> 16u) == 0xFFFFu)
			depth = (uint16_t)(depth - 0x20u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 1:
		if (current_object->burning_boulder.holding_back == 0u)
		{
			if (game->no_player_in_play != 0u || game->player_mishap != 0u || game->player_dropping_in != 0u)
			{
				current_object->burning_boulder.holding_back = 0xFFu;
				current_object->burning_boulder.saved_base_speed = current_object->burning_boulder.base_speed;
				current_object->burning_boulder.base_speed = 0;
				current_object->burning_boulder.hold_start_position = game->scroll_position;
				current_object->burning_boulder.hold_timer = 0xFFu;
				current_object->burning_boulder.saved_threshold = current_object->burning_boulder.screen_threshold;
				current_object->burning_boulder.screen_threshold = -0x20;
			}
			else
			{
				wait_timer = current_object->burning_boulder.wait_timer;
				current_object->burning_boulder.wait_timer = wait_timer - 1u;
				if ((int16_t)wait_timer <= 1)
				{
					current_object->burning_boulder.wait_timer = 0;
					path_cursor = object_burning_boulder_path(current_object);
					record_scroll = path_cursor->position;
					if (game->scroll_position < record_scroll)
					{
						record_y = path_cursor->limit;
						if ((int16_t)record_y <= current_object->y_int)
						{
							current_object->burning_boulder.screen_threshold = path_cursor->screen_threshold;
							current_object->burning_boulder.catch_up_factor = path_cursor->catch_up_factor;
							current_object->burning_boulder.base_speed = path_cursor->base_speed;
							current_object->burning_boulder.wait_timer = path_cursor->wait;
							current_object->burning_boulder.path = address_of(&path_cursor->wait) + 2u;
						}
					}
					else
					{
						current_object->burning_boulder.screen_threshold = path_cursor->screen_threshold;
						current_object->burning_boulder.catch_up_factor = path_cursor->catch_up_factor;
						current_object->burning_boulder.base_speed = path_cursor->base_speed;
						current_object->burning_boulder.wait_timer = path_cursor->wait;
						current_object->burning_boulder.path = address_of(&path_cursor->wait) + 2u;
					}
				}
			}
		}
		if (current_object->burning_boulder.holding_back != 0u)
		{
			current_object->burning_boulder.rumble_timer = 0x3Cu;
			if ((int16_t)(game->scroll_position - current_object->burning_boulder.hold_start_position) >= 0x300)
			{
				current_object->burning_boulder.holding_back = 0u;
				current_object->burning_boulder.screen_threshold = current_object->burning_boulder.saved_threshold;
				current_object->burning_boulder.base_speed = current_object->burning_boulder.saved_base_speed;
				current_object->burning_boulder.slow_timer = 0x78;
				current_object->burning_boulder.rumble_timer = 0u;
			}
			else
			{
				if (game->no_player_in_play != 0u)
					current_object->burning_boulder.hold_timer = 0xFFu;
				hold_timer = current_object->burning_boulder.hold_timer;
				current_object->burning_boulder.hold_timer = hold_timer - 1u;
				if (hold_timer == 0u)
				{
					current_object->burning_boulder.holding_back = 0u;
					current_object->burning_boulder.screen_threshold = current_object->burning_boulder.saved_threshold;
					current_object->burning_boulder.base_speed = current_object->burning_boulder.saved_base_speed;
					current_object->burning_boulder.slow_timer = 0x78;
					current_object->burning_boulder.rumble_timer = 0u;
				}
			}
		}
		next_slow_timer = current_object->burning_boulder.slow_timer - 1u;
		current_object->burning_boulder.slow_timer = next_slow_timer;
		if ((int16_t)next_slow_timer < 0)
			current_object->burning_boulder.slow_timer = 0;
		if (current_object->burning_boulder.wait_timer <= 0)
		{
			if (current_object->burning_boulder.screen_threshold <= current_object->screen_y)
			{
				roll_speed = (uint16_t)current_object->burning_boulder.base_speed;
				if ((uint16_t)current_object->burning_boulder.slow_timer != 0u)
					roll_speed = 0x10u;
			}
			else
			{
				slope_factor = 0u;
				if (current_object->floor_slope != 0u)
				{
					floor_slope = current_object->floor_slope;
					slope_factor = floor_slope_factors[(uint16_t)(floor_slope * 2u)];
				}
				compute_camera_slope_speed(0u, slope_factor);
				roll_speed = (uint16_t)((uint32_t)game->camera_slope_speed_int * current_object->burning_boulder.catch_up_factor) >> 8;
				if ((int16_t)roll_speed <= current_object->burning_boulder.base_speed)
				{
					roll_speed = (uint16_t)current_object->burning_boulder.base_speed;
					if ((uint16_t)current_object->burning_boulder.slow_timer != 0u)
						roll_speed = 0x10u;
				}
			}
			current_object->speed_fraction = roll_speed;
			step_y = (uint32_t)(int16_t)current_object->speed_fraction << 12;
			current_object->y += step_y;
			current_object->speed_y = step_y;
		}
		speed_level = current_object->speed_fraction;
		if (speed_level != 0u)
		{
			speed_level = speed_level >> 4;
			if ((int16_t)speed_level > 5)
				speed_level = 5u;
			current_object->animation_speed = burning_boulder_roll_rates[speed_level];
			animate(&ignored_2, &ignored_6, &ignored_7);
		}
		find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		rumble_before = (current_object->burning_boulder.rumble_timer | ((uint32_t)((uint16_t)current_object->burning_boulder.start_delay & 0xFFu) << 8u));
		rumble_after = rumble_before - 1u;
		zero = rumble_after == 0u;
		current_object->burning_boulder.rumble_timer = (uint8_t)rumble_after;
		current_object->burning_boulder.start_delay = (current_object->burning_boulder.start_delay & 0xFF00u) | ((rumble_after >> 8u) & 0xFFu);
		if ((int16_t)rumble_before <= 1)
		{
			animation_speed = current_object->animation_speed;
			if (zero == 0u)
			{
				rumble_timer_halfword = animation_speed * 0xAu;
				current_object->burning_boulder.rumble_timer = (uint8_t)rumble_timer_halfword;
				current_object->burning_boulder.start_delay = (current_object->burning_boulder.start_delay & 0xFF00u) | ((rumble_timer_halfword >> 8u) & 0xFFu);
				sound_id = 0xDu;
				play_sound(sound_id, &ignored_2, &ignored_3);
			}
		}
		if (game->scroll_position < 0x3300u || current_object->burning_boulder.floor_block_high >= 0)
			current_object->z = current_object->floor_z;
		else
			current_object->burning_boulder.state = 3u;
		project_object(&ignored, &ignored_2);
		add_to_zone_list(ignored);
		depth = (uint16_t)(current_object->screen_y - current_object->burning_boulder.depth_offset);
		current_object->burning_boulder.draw_depth = depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 2:
		object = game_lead_burning_boulder();
		step_y = (int16_t)object->speed_fraction;
		if ((int8_t)object->burning_boulder.state >= 3)
			step_y = (int16_t)current_object->speed_fraction;
		step_y = step_y << 12;
		current_object->y += step_y;
		current_object->speed_y = step_y;
		speed_level = object->speed_fraction;
		current_object->speed_fraction = speed_level;
		if (speed_level != 0u)
		{
			speed_level = speed_level >> 4;
			if ((int16_t)speed_level > 5)
				speed_level = 5u;
			current_object->animation_speed = burning_boulder_roll_rates[speed_level];
			animate(&ignored_2, &ignored_6, &ignored_7);
		}
		find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		if (current_object->burning_boulder.floor_block_high >= 0)
			current_object->z = current_object->floor_z;
		if (game_lead_burning_boulder()->burning_boulder.state == 3u)
			current_object->burning_boulder.state = 3u;
		project_object(&ignored, &ignored_2);
		add_to_zone_list(ignored);
		depth = (uint16_t)(current_object->screen_y - current_object->burning_boulder.depth_offset);
		current_object->burning_boulder.draw_depth = depth;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 3:
		drop_step = 0x60000u;
		if (game->scroll_position >= 0x4800u)
			drop_step = 0u;
		current_object->z += drop_step;
		current_object->x += 0x167D2u;
		current_object->y += 0x1638Eu;
		current_object->animation_speed = 2u;
		animate(&ignored_2, &ignored_6, &ignored_7);
		project_object(&ignored, &ignored_2);
		if (game->scroll_position < 0x4C50u && current_object->screen_y > -0x10)
		{
			depth = 0u;
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		current_object->burning_boulder.state++;
		current_object->burning_boulder.start_delay = 0x1E;
		flames_left = 4u;
		do
		{
			current_object = object_child(current_object);
			current_object->flags |= 0x400u;
			flames_left--;
		} while (flames_left != 0u);
		current_object = object_cursor;
		if ((uint16_t)current_object->burning_boulder.path != 0xFFFFu)
		{
			depth = 0u;
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		delete_current_object();
		return;
	case 4:
		game->burning_boulder_release_timer++;
		if (game->burning_boulder_release_timer >= 0x258)
			game->burning_boulder_released = 0xFFu;
		if (game->burning_boulder_released != 0u)
		{
			start_delay_2 = current_object->burning_boulder.start_delay;
			current_object->burning_boulder.start_delay = start_delay_2 - 1u;
			if ((int16_t)start_delay_2 <= 1)
			{
				current_object->burning_boulder.state++;
				current_object->flags &= ~1u;
				current_object->x = 0x1800000;
				current_object->y = 0xEF00000;
				current_object->z = 0x9700000;
				current_object->speed_z = 0xC0000;
				project_object(&ignored, &ignored_2);
				current_object->sprite_palette = 0x1240u;
			}
		}
		return;
	case 5:
		if (current_object->screen_y >= 0x150)
		{
			delete_current_object();
			return;
		}
		if ((current_object->flags & 1u) != 0u)
		{
			if (current_object->z_int >= 0x9E0)
				game->seesaw_launched = 0xFFu;
			project_object(&ignored, &ignored_2);
			queue_sprite(ignored_2);
			return;
		}
		if (current_object->z_int >= 0xA28)
		{
			current_object->flags |= 1u;
			game->camera_shake_active = 1u;
			sound_id = 0xAu;
			play_sound(sound_id, &ignored_2, &ignored_3);
		}
		current_object->speed_z += 0x6000u;
		current_object->z += current_object->speed_z;
		if (current_object->z_int >= 0x9E0)
			game->seesaw_launched = 0xFFu;
		project_object(&ignored, &ignored_2);
		queue_sprite(ignored_2);
		return;
	}
}

/* Sets up a boulder's flame from burning_boulder_flame_layout[kind] (kind is the flame's number, 0-3):
   offset_x and offset_y from the boulder and its animation (an offset into
   burning_boulder_flame_animations); then burning_boulder_flame_flicker. */
void burning_boulder_flame_start(void)
{
	const struct burning_boulder_flame_offset *layout_record = NULL;

	layout_record = record_at(burning_boulder_flame_layout_data, current_object->kind * 6u);
	current_object->burning_boulder_flame.offset_x = layout_record->dx;
	current_object->burning_boulder_flame.offset_y = layout_record->dy;
	current_object->animation = layout_record->animation + burning_boulder_flame_animations_ADDRESS;
	current_object->animation_frame = 0xFFu;
	current_object->animation_speed = 1u;
	current_object->animation_timer = 0;
	current_object->burning_boulder_flame.pause_timer = 0;
	object_set_handler(current_object, FUNCTION_burning_boulder_flame_flicker);
}

/* A flame on a burning boulder: while the boulder rolls (its speed_fraction above 0) it plays its
   animation at the boulder's screen position + offset_x/offset_y, sorted just above it (its draw_depth +
   1); at the end of the animation it waits a random 0-0x3F frames. Removed once it has flag 0x400. */
void burning_boulder_flame_flicker(void)
{
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, random_bits = 0, wrapped = 0;
	struct object *object = NULL, *ignored_object = NULL;
	uint16_t pause_timer = 0;

	if ((current_object->flags & 0x400u) != 0u)
	{
		delete_current_object();
		return;
	}
	pause_timer = current_object->burning_boulder_flame.pause_timer;
	current_object->burning_boulder_flame.pause_timer = pause_timer - 1u;
	if ((int16_t)pause_timer > 1)
		return;
	current_object->burning_boulder_flame.pause_timer = 0;
	if ((int16_t)object_burning_boulder_flame_boulder(current_object)->speed_fraction <= 0)
		return;
	object = object_burning_boulder_flame_boulder(current_object);
	current_object->screen_x = object->screen_x;
	current_object->screen_y = object->screen_y;
	current_object->screen_x += current_object->burning_boulder_flame.offset_x;
	current_object->screen_y += current_object->burning_boulder_flame.offset_y;
	animate(&ignored, &wrapped, &ignored_2);
	if (wrapped == 0u)
	{
		depth = (uint16_t)(object_burning_boulder_flame_boulder(current_object)->burning_boulder.draw_depth + 1u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	next_random(&random_bits, &ignored_3, &ignored_4);
	current_object->burning_boulder_flame.pause_timer = random_bits & 0x3Fu;
}

/* Sets up an ember source: end_position from ember_emitter_end_positions[sprite_frame], z on its floor;
   then ember_emitter_move. */
void ember_emitter_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	current_object->ember_emitter.spawn_timer = 0;
	current_object->floor_slope = 0u;
	current_object->floor_type = 0u;
	current_object->flags = 0u;
	current_object->ember_emitter.end_position = ember_emitter_end_positions[current_object->sprite_frame];
	find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	current_object->z = current_object->floor_z;
	object_set_handler(current_object, FUNCTION_ember_emitter_move);
}

/* An invisible ember source, removed at end_position. It moves at camera_slope_speed >> 7 along byte
   0x15 of its floor block (0 and 4 -y, 1 +x, 2 +y, 3 -x; 0 and 3 while screen_x >= 0x40, the others
   while <= 0x40), on its floor unless sprite_frame is 3; every random 0-0x3F frames a falling ember
   0-0x7F from it. */
void ember_emitter_move(void)
{
	uint8_t random_low = 0;
	uint32_t cursor = 0, floor_slope = 0, free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, move_step = 0, random_bits = 0, slope_factor = 0, travel_direction = 0;
	const struct falling_ember_speed *speed_entry = NULL;
	struct object *object = NULL;
	uint16_t spawn_timer = 0;

	if (current_object->ember_emitter.end_position <= game->scroll_position)
	{
		delete_current_object();
		return;
	}
	travel_direction = mem_read8(game->floor_blocks + 2u + current_object->floor_block + 0x15u);
	current_object->ember_emitter.travel_direction = travel_direction;
	switch (travel_direction)
	{
	case 0:
	case 3:
		if (current_object->screen_x >= 0x40)
		{
			slope_factor = 0u;
			if (current_object->floor_slope != 0u)
			{
				floor_slope = current_object->floor_slope;
				slope_factor = floor_slope_factors[(uint16_t)(floor_slope * 2u)];
			}
			random_bits = compute_camera_slope_speed(0u, slope_factor);
			move_step = game->camera_slope_speed >> 7;
			switch (current_object->ember_emitter.travel_direction)
			{
			case 0:
			case 4:
				current_object->y -= move_step;
				break;
			case 1:
				current_object->x += move_step;
				break;
			case 2:
				current_object->y += move_step;
				break;
			case 3:
				current_object->x -= move_step;
				break;
			}
		}
		break;
	case 1:
	case 2:
	case 4:
		if (current_object->screen_x <= 0x40)
		{
			slope_factor = 0u;
			if (current_object->floor_slope != 0u)
			{
				floor_slope = current_object->floor_slope;
				slope_factor = floor_slope_factors[(uint16_t)(floor_slope * 2u)];
			}
			random_bits = compute_camera_slope_speed(0u, slope_factor);
			move_step = game->camera_slope_speed >> 7;
			switch (current_object->ember_emitter.travel_direction)
			{
			case 0:
			case 4:
				current_object->y -= move_step;
				break;
			case 1:
				current_object->x += move_step;
				break;
			case 2:
				current_object->y += move_step;
				break;
			case 3:
				current_object->x -= move_step;
				break;
			}
		}
		break;
	}
	if (current_object->sprite_frame != 3u)
	{
		find_floor(&ignored, &ignored_2, &ignored_3, &random_bits, &cursor);
		current_object->z = current_object->floor_z;
	}
	project_object(&ignored, &ignored_2);
	spawn_timer = current_object->ember_emitter.spawn_timer;
	current_object->ember_emitter.spawn_timer = spawn_timer - 1u;
	if ((int16_t)spawn_timer > 1)
		return;
	allocate_object(&free_count, &object);
	if (free_count != 0u)
	{
		object->sprite_flags = 0x1000u;
		object->sprite_palette = 0x51D0u;
		object->flags = 0u;
		object->sprite_offset_x = 0;
		object->sprite_offset_y = 0;
		object->falling_ember.state = 0u;
		object->falling_ember.travel_direction = current_object->ember_emitter.travel_direction;
		object_set_handler(object, FUNCTION_falling_ember_update);
		object->x = current_object->x;
		object->y = current_object->y;
		object->z = current_object->z;
		next_random(&random_bits, &ignored_4, &ignored_5);
		random_low = (uint8_t)random_bits;
		random_bits = random_bits & ~0xFF80u;
		object->x_int += random_bits;
		random_bits = random_bits >> 16;
		random_bits = random_bits & 0x7Fu;
		object->y_int += random_bits;
		speed_entry = rom_pointer(falling_ember_speeds_ADDRESS + (random_low & 3u) * 4u);
		object->speed_z = (uint32_t)speed_entry->speed_z << 8;
		object->speed_y = (uint32_t)speed_entry->speed_y << 8;
		object_set_animation(object, falling_ember_animation_data);
		object->animation_frame = 0xFFu;
		object->animation_speed = 2u;
		object->animation_timer = 0;
	}
	next_random(&random_bits, &ignored_4, &ignored_5);
	current_object->ember_emitter.spawn_timer = random_bits & 0x3Fu;
}

/* A falling ember: state 0 raises it 0x70 at a time to above the screen; 1 falls (speed_y, speed_z,
   falling_ember_animation) to its floor (0x530 where none), then bursts (falling_ember_burst_animation,
   or the slope one on a sloped or typed floor); 2 plays the burst, then is removed. Removed when it
   leaves the screen. */
void falling_ember_update(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, off_screen = 0, wrapped = 0;
	const void *burst_animation = NULL;

	switch (current_object->falling_ember.state)
	{
	case 0:
	case 3:
		current_object->falling_ember.state++;
		do
		{
			current_object->z_int -= 0x70u;
			project_object(&ignored, &ignored_2);
		} while (current_object->screen_y > 0);
		return;
	case 1:
		break;
	case 2:
		off_screen = check_left_screen();
		if ((uint8_t)off_screen == 0u)
		{
			animate(&ignored_2, &wrapped, &ignored_4);
			if (wrapped == 0u)
			{
				update_screen_position(&ignored, &ignored_2);
				queue_sprite(ignored_2);
				return;
			}
		}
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
	current_object->z += current_object->speed_z;
	animate(&ignored_2, &ignored_3, &ignored_4);
	find_floor(&ignored, &ignored_2, &ignored_5, &ignored_6, &ignored_7);
	if (current_object->falling_ember.floor_block_high < 0)
		current_object->floor_z = 0x5300000;
	project_object(&ignored, &ignored_2);
	if (current_object->z_int < current_object->floor_z_int)
	{
		queue_sprite(ignored_2);
		return;
	}
	current_object->falling_ember.state++;
	burst_animation = falling_ember_burst_animation_data;
	if (current_object->falling_ember.floor_block_high >= 0 && (current_object->floor_slope | current_object->floor_type) != 0u)
		burst_animation = falling_ember_slope_burst_animation_data;
	object_set_animation(current_object, burst_animation);
	current_object->animation_frame = 0xFFu;
	current_object->animation_speed = 2u;
	current_object->animation_timer = 0;
	current_object->z = current_object->floor_z;
	queue_sprite(ignored_2);
}

/* Sets up a carrier from scene_carrier_records[sprite_frame]: position, 32-bit speed_x/speed_y/speed_z
   and end_position. Number 0 becomes scene_object, 1-3 player_carriers[sprite_frame - 1]; then
   scene_carrier_move. */
void scene_carrier_start(void)
{
	uint32_t sprite_frame = 0;
	const struct scene_carrier_record *carrier_record = NULL;

	carrier_record = record_at(scene_carrier_records_data, scene_carrier_records[current_object->sprite_frame]);
	current_object->x_int = carrier_record->x;
	current_object->x_fraction = 0u;
	current_object->y_int = carrier_record->y;
	current_object->y_fraction = 0u;
	current_object->z_int = carrier_record->z;
	current_object->z_fraction = 0u;
	current_object->speed_x = carrier_record->speed_x;
	current_object->speed_y = carrier_record->speed_y;
	current_object->speed_z = carrier_record->speed_z;
	current_object->scene_carrier.end_position = carrier_record->end_position;
	sprite_frame = current_object->sprite_frame;
	if ((uint8_t)sprite_frame != 0u)
		game->player_carriers[(sprite_frame & ~0xFFu) | (uint8_t)(sprite_frame - 1u)] = address_of(current_object);
	else
		game_set_scene_object(current_object);
	object_set_handler(current_object, FUNCTION_scene_carrier_move);
}

/* An invisible carrier: adds its speeds to its position every frame (sprite_frame 1-3 only once
   seesaw_launched is set); removed at end_position. */
void scene_carrier_move(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->scene_carrier.end_position <= game->scroll_position)
	{
		delete_current_object();
		return;
	}
	if (current_object->sprite_frame == 0u || game->seesaw_launched != 0u)
	{
		current_object->z += current_object->speed_z;
		current_object->y += current_object->speed_y;
		current_object->x += current_object->speed_x;
	}
	project_object(&ignored, &ignored_2);
}

/* Sets up the seesaw: a multi-part sprite (seesaw_parts in a second-pool block) at (0x70, 0xF68, 0x9E0)
   with seesaw_animation; then seesaw_tilt (without a free block it tries again next frame). */
void seesaw_start(void)
{
	uint32_t free_count = 0, ignored = 0, ignored_4 = 0, ignored_5 = 0, object = 0;

	current_object->sprite_flags = 0xD006u;
	current_object->flags = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	{
		struct object unwritten;
		struct object *made_object = &unwritten;
		allocate_object_2(&free_count, &ignored, &made_object);
		if (made_object != &unwritten)
			object = address_of(made_object);
	}
	if (free_count != 0u)
	{
		move_halfwords_backward(object, seesaw_parts_ADDRESS, 0xDu);
		set_halves32(&current_object->part_list, object);
		current_object->x = 0x700000;
		current_object->y = 0xF680000;
		current_object->z = 0x9E00000;
		project_object(&ignored_4, &ignored_5);
		object_set_animation(current_object, seesaw_animation_data);
		current_object->animation_frame = 0u;
		current_object->animation_speed = 2u;
		current_object->animation_timer = 0;
		object_set_handler(current_object, FUNCTION_seesaw_tilt);
	}
}

/* Draws the seesaw; once seesaw_launched is set it plays seesaw_animation once into its part list (the
   word at +0xA). Frees its part list and is removed at scroll 0x4D00. */
void seesaw_tilt(void)
{
	struct object *ignored_object = NULL;
	uint16_t part_list = 0;
	uint32_t depth = 0, ignored = 0, ignored_3 = 0, next_step = 0, step_list = 0;
	uint8_t animation_timer = 0;
	uint16_t last_step = 0;

	if (game->scroll_position >= 0x4D00u)
	{
		part_list = (uint16_t)program_halves32(&current_object->part_list);
		free_object_2(part_list);
		delete_current_object();
		return;
	}
	if ((int8_t)current_object->animation_speed >= 0 && game->seesaw_launched != 0u)
	{
		animation_timer = current_object->animation_timer;
		current_object->animation_timer = animation_timer - 1u;
		if ((int8_t)animation_timer <= 1)
		{
			current_object->animation_timer = current_object->animation_speed;
			next_step = current_object->animation_frame;
			next_step = (uint8_t)(next_step + 1u);
			step_list = current_object->animation;
			last_step = FRAME_ANIMATION(step_list)->last_frame;
			step_list += 2u;
			if (next_step == last_step)
				current_object->animation_speed = 0xFFu;
			current_object->animation_frame = next_step;
			mem_write16(program_halves32(&current_object->part_list) + 0xAu, SPRITE_FRAME_NUMBERS(step_list)[(int32_t)next_step]);
		}
	}
	update_screen_position(&ignored, &ignored_3);
	depth = 0u;
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Sets up the metal platform's frame (sprite 0xAFB8, palette 0x1230) at z 0x530, then
   metal_platform_base_draw. */
void metal_platform_base_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	current_object->sprite_flags = 0x1002u;
	current_object->sprite_frame = 0xAFB8u;
	current_object->sprite_palette = 0x1230u;
	current_object->flags = 0u;
	current_object->sprite_offset_x = -6;
	current_object->sprite_offset_y = 0x1B;
	current_object->z = 0x5300000;
	project_object(&ignored, &ignored_2);
	object_set_handler(current_object, FUNCTION_metal_platform_base_draw);
	metal_platform_base_draw();
}

/* Draws the metal platform's frame until it leaves the screen (check_left_screen_margins 0x40/0x10),
   then removes it; it stays when the deck flies off. */
void metal_platform_base_draw(void)
{
	struct object *ignored_object = NULL;
	uint16_t margin = 0, unseen_margin = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, off_screen = 0;

	unseen_margin = 0x10u;
	margin = 0x40u;
	off_screen = check_left_screen_margins(margin, unseen_margin);
	if (off_screen == 0u)
	{
		update_screen_position(&ignored, &ignored_2);
		depth = (uint16_t)(current_object->screen_y - current_object->sprite_offset_y - 0x28u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	delete_current_object();
}

/* Sets up the metal platform's deck (sprite 0xAFC0) at z 0x530 with timer 0x12C, and a second object,
   the far railing (sprite 0xAFC8 at 0x131, 0xF24, state 3); both run metal_platform_update (without a
   free object it tries again next frame). */
void metal_platform_start(void)
{
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL;

	current_object->sprite_flags = 0x1002u;
	current_object->sprite_frame = 0xAFC0u;
	current_object->sprite_palette = 0x1230u;
	current_object->flags = 0u;
	current_object->sprite_offset_x = -6;
	current_object->sprite_offset_y = 0x1B;
	current_object->metal_platform.state = 0u;
	current_object->metal_platform.timer = 0x12C;
	current_object->z = 0x5300000;
	project_object(&ignored, &ignored_2);
	allocate_object(&free_count, &object);
	if (free_count != 0u)
	{
		object->sprite_flags = 0x1001u;
		object->sprite_frame = 0xAFC8u;
		object->sprite_palette = 0x1230u;
		object->flags = 0u;
		object->sprite_offset_x = 0;
		object->sprite_offset_y = 0;
		object->x = 0x1310000;
		object->y = 0xF240000;
		object->z = 0x5300000;
		object_set_handler(object, FUNCTION_metal_platform_update);
		object->metal_platform.state = 3u;
		object_set_parent(object, current_object);
		object_set_handler(current_object, FUNCTION_metal_platform_update);
	}
}

/* State 0 waits timer (0x12C) frames; 1 sets metal_platform_lifted, starts the fire wall
   (fire_wall_start) and the deck flies up (speed_z 0x100000, 0x6000 more a frame after 0xA frames); 3
   the railing waits for the deck, then flies up with it (state 2). From screen y 0x28 up it shows
   metal_platform.frame; removed at screen y -0x58. */
void metal_platform_update(void)
{
	uint32_t depth = 0, free_count = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL, *object_2 = NULL, *ignored_object = NULL;
	uint16_t timer = 0, timer_2 = 0;

	switch (current_object->metal_platform.state)
	{
	case 0:
	case 4:
		timer = current_object->metal_platform.timer;
		current_object->metal_platform.timer = timer - 1u;
		if ((int16_t)timer <= 1)
			current_object->metal_platform.state++;
		update_screen_position(&ignored, &ignored_2);
		depth = (uint16_t)(current_object->screen_y - current_object->sprite_offset_y - 0x28u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	case 1:
		current_object->metal_platform.state++;
		game->metal_platform_lifted = 0xFFu;
		allocate_object(&free_count, &object_2);
		if (free_count != 0u)
			object_set_handler(object_2, FUNCTION_fire_wall_start);
		current_object->speed_z = 0x100000;
		current_object->sprite_frame = 0xAFD0u;
		current_object->metal_platform.frame = 0xAFD0u;
		current_object->metal_platform.timer = 0xA;
		current_object->floor_z = current_object->z;
		current_object->sprite_offset_y = 0xC;
		break;
	case 2:
		break;
	case 3:
		object = object_parent(current_object);
		if ((int8_t)object->metal_platform.state >= 1)
		{
			current_object->sprite_flags = 0x1002u;
			current_object->x = object->x;
			current_object->y = object->y;
			current_object->z = object->z;
			current_object->x_int += 0x2Du;
			current_object->metal_platform.timer = 0xA;
			current_object->sprite_offset_x = -0x24;
			current_object->sprite_offset_y = 0x1C;
			current_object->speed_z = 0x80000;
			current_object->floor_z = current_object->z;
			current_object->sprite_frame = 0xAFD8u;
			current_object->metal_platform.frame = 0xAFE8u;
			current_object->metal_platform.state = 2u;
		}
		project_object(&ignored, &ignored_2);
		queue_sprite(ignored_2);
		return;
	}
	timer_2 = current_object->metal_platform.timer;
	current_object->metal_platform.timer = timer_2 - 1u;
	if ((int16_t)timer_2 <= 1)
	{
		current_object->metal_platform.timer = 0;
		current_object->speed_z += 0x6000u;
		current_object->z -= current_object->speed_z;
	}
	if (current_object->screen_y <= -0x58)
	{
		delete_current_object();
		return;
	}
	if (current_object->screen_y <= 0x28)
		current_object->sprite_frame = current_object->metal_platform.frame;
	project_object(&ignored, &ignored_2);
	depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Sets up the fire wall beside the metal platform: a multi-part sprite (fire_wall_parts in a second-pool
   block) at (0x100, 0xE47, 0x610), box 0x5B x 0xF0, height 0x100, kind 0x14, fire_wall_animation,
   speed_z -0x100000; sound 7, then fire_wall_rise (without a free block it tries again next frame). */
void fire_wall_start(void)
{
	uint8_t sound_id = 0;
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0;

	current_object->sprite_flags = 0xD006u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 2u;
	current_object->hitbox_size_x = 0x5Bu;
	current_object->hitbox_size_y = 0xF0u;
	current_object->hitbox_height = 0x100u;
	current_object->hitbox_offset_x = -0x2A;
	current_object->hitbox_offset_y = -1;
	current_object->kind = 0x14u;
	current_object->direction = 0x100u;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_object->x = 0x1000000;
	current_object->y = 0xE470000;
	current_object->z = 0x6100000;
	object_set_animation(current_object, fire_wall_animation_data);
	current_object->animation_speed = 2u;
	current_object->animation_timer = 0;
	current_object->animation_frame = 0u;
	current_object->speed_z = -0x100000;
	project_object(&ignored, &ignored_2);
	current_object->child = OBJECT_NONE;
	{
		struct object unwritten;
		struct object *made_object = &unwritten;
		allocate_object_2(&free_count, &ignored_3, &made_object);
		if (made_object != &unwritten)
			object = address_of(made_object);
	}
	if (free_count != 0u)
	{
		move_halfwords_backward(object, fire_wall_parts_ADDRESS, 9u);
		set_halves32(&current_object->part_list, object);
		sound_id = 7u;
		play_sound(sound_id, &ignored_2, &ignored_3);
		object_set_handler(current_object, FUNCTION_fire_wall_rise);
	}
}

/* The fire wall rises until z 0x550 (thrown up at speed_z -0x100000, slowed by 0x6000 a frame),
   animating its parts, touchable. Removed with its part list at scroll 0x6800. */
void fire_wall_rise(void)
{
	struct object *ignored_object = NULL;
	uint16_t part_list = 0;
	uint32_t depth = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if (game->scroll_position >= 0x6800u)
	{
		part_list = (uint16_t)program_halves32(&current_object->part_list);
		free_object_2(part_list);
		delete_current_object();
		return;
	}
	if (current_object->z_int > 0x550)
	{
		current_object->speed_z += 0x6000u;
		current_object->z += current_object->speed_z;
	}
	update_screen_position(&ignored, &ignored_3);
	animate_all_parts(&ignored_4, &ignored_5);
	add_to_touchable_list(ignored);
	depth = (uint16_t)(current_object->screen_y + 0x70u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Sets up a fire trench (sprite 0xB200, palette 0x51F0) at z 0x530 with flame_timer 0, so the first
   flames come at once; then fire_trench_update. */
void fire_trench_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	current_object->sprite_flags = 0x100Au;
	current_object->sprite_frame = 0xB200u;
	current_object->sprite_palette = 0x51F0u;
	current_object->flags = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = -0x16;
	current_object->fire_trench_start.flame_timer = 0;
	object_set_handler(current_object, FUNCTION_fire_trench_update);
	current_object->z = 0x5300000;
	project_object(&ignored, &ignored_2);
}

/* Draws the fire trench and every 0x12C frames spawn_fire_trench_flames; removed once it has left the
   screen (check_left_screen_margin 0x70). */
void fire_trench_update(void)
{
	struct object *ignored_object = NULL;
	uint16_t margin = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, off_screen = 0;
	uint16_t flame_timer = 0;

	margin = 0x70u;
	off_screen = check_left_screen_margin(margin);
	if (off_screen != 0u)
	{
		delete_current_object();
		return;
	}
	flame_timer = current_object->fire_trench_update.flame_timer;
	current_object->fire_trench_update.flame_timer = flame_timer - 1u;
	if ((int16_t)flame_timer <= 1)
	{
		current_object->fire_trench_update.flame_timer = 0x12C;
		spawn_fire_trench_flames();
	}
	update_screen_position(&ignored, &ignored_2);
	depth = (uint16_t)(current_object->screen_y - current_object->sprite_offset_y - 0x20u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Spawns three flame columns along the fire trench (y 0xE47, 0xE97, 0xEE7, z 0x530): box 0x40 x 0x80,
   kind 0x14, fire_trench_flame_animation, fire_trench_flame_burn; sound 7 when the trench's screen_x is
   0x140 or less. Nothing without 3 free objects. */
void spawn_fire_trench_flames(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	struct object *object = NULL;
	uint16_t flames_left_before = 0;

	if (game->free_object_stack < 3)
		return;
	game->trench_flame_y = 0xE47u;
	game->trench_flames_left = 3;
	do
	{
		allocate_object(&ignored, &object);
		object->sprite_flags = 0x1006u;
		object->sprite_palette = 0x5200u;
		object->flags = 2u;
		object->sprite_offset_x = -8;
		object->sprite_offset_y = 0x3E;
		object->hitbox_offset_x = 0;
		object->hitbox_offset_y = 0;
		object->kind = 0x14u;
		object->direction = 0x100u;
		object->hitbox_size_x = 0x40u;
		object->hitbox_size_y = 0x80u;
		object_set_handler(object, FUNCTION_fire_trench_flame_burn);
		object->x = current_object->x;
		object->y_int = game->trench_flame_y;
		object->y_fraction = 0u;
		object->z = 0x5300000;
		game->trench_flame_y += 0x50u;
		object_set_animation(object, fire_trench_flame_animation_data);
		object->animation_frame = 0xFFu;
		object->animation_timer = 0;
		object->animation_speed = 2u;
		flames_left_before = game->trench_flames_left;
		game->trench_flames_left = flames_left_before - 1u;
	} while ((int16_t)flames_left_before > 1);
	if (current_object->screen_x <= 0x140)
	{
		sound_id = 7u;
		play_sound(sound_id, &ignored_2, &ignored_3);
	}
}

/* A flame column of a fire trench: plays its animation once, its hitbox_height following
   fire_trench_flame_heights[animation_frame], touchable; removed at the last step. */
void fire_trench_flame_burn(void)
{
	struct object *ignored_object = NULL;
	uint32_t at_last_step = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	animate(&ignored, &ignored_2, &at_last_step);
	if ((uint8_t)at_last_step == 0u)
	{
		current_object->hitbox_height = fire_trench_flame_heights[current_object->animation_frame];
		project_object(&ignored_3, &ignored);
		add_to_touchable_list(ignored_3);
		depth = (uint16_t)(current_object->screen_y - current_object->sprite_offset_y);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	delete_current_object();
}

/* Sets up a player's ride object (made by spawn_player_ride): box 0x10 x 0x10, it becomes scene_object;
   then ridden_object_fall. */
void ridden_object_start(void)
{
	current_object->flags = 2u;
	current_object->hitbox_size_x = 0x10u;
	current_object->hitbox_size_y = 0x10u;
	object_set_handler(current_object, FUNCTION_ridden_object_fall);
	game_set_scene_object(current_object);
	ridden_object_fall();
}

/* A player's ride object: in the rider list until it stands on a platform (flags 8), then
   ridden_object_follow. */
void ridden_object_fall(void)
{
	if ((current_object->flags & 8u) != 0u)
		object_set_handler(current_object, FUNCTION_ridden_object_follow);
	add_to_rider_list();
}

/* Keeps the ride object at its platform's (a bridge plank's) x and z every frame; removed at scroll
   0x8D00. */
void ridden_object_follow(void)
{
	struct object *object = NULL;

	if (game->scroll_position < 0x8D00u)
	{
		object = object_platform(current_object);
		current_object->x = object->x;
		current_object->z = object->z;
		return;
	}
	delete_current_object();
}

/* Sets up the invisible fire under the hanging bridge: box 0x40 x 0x80, height 0x70, kind 0x13, z 0x868,
   rising_fire_object, path bridge_fire_script. With 3 free objects it makes three rising flames
   (rising_flame_update) 0x20, 0x40 and 0x60 along y at its top and becomes bridge_fire_rise; else it
   tries again next frame. */
void bridge_fire_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	struct object *object = NULL;
	uint16_t flames_left_before = 0;

	current_object->flags = 2u;
	current_object->hitbox_size_x = 0x40u;
	current_object->hitbox_size_y = 0x80u;
	current_object->hitbox_height = 0x70u;
	current_object->hitbox_offset_x = -0x20;
	current_object->hitbox_offset_y = -0x10;
	current_object->kind = 0x13u;
	current_object->bridge_fire.state = 2u;
	current_object->bridge_fire.off_screen = 0u;
	current_object->bridge_fire.sound_timer = 0u;
	current_object->z = 0x8680000;
	current_object->floor_z = current_object->z;
	current_object->player = 0u;
	game_set_rising_fire_object(current_object);
	object_set_bridge_fire_path(current_object, bridge_fire_script_data);
	current_object->bridge_fire.holding_back = 0u;
	current_object->bridge_fire.wait_timer = 0;
	{
		uint32_t result_object = address_of(object);
		find_floor(&ignored, &ignored_2, &ignored_3, &ignored_4, &result_object);
		object = pointer_if_any(result_object);
	}
	project_object(&ignored, &ignored_2);
	current_object->bridge_fire.fixed_projected_x = (current_object->bridge_fire.fixed_projected_x & 0xFFFFu) | ((current_object->projected_x & 0xFFFFu) << 16u);
	current_object->bridge_fire.projected_x_fraction = 0u;
	game->bridge_flames_left = 3;
	if (game->free_object_stack < game->bridge_flames_left)
		return;
	game->bridge_flame_offset_y = 0u;
	do
	{
		allocate_object(&ignored, &object);
		object->rising_flame.state = 0u;
		object_set_handler(object, FUNCTION_rising_flame_update);
		object->x = current_object->x;
		object->y = current_object->y;
		game->bridge_flame_offset_y += 0x200000u;
		object->y += game->bridge_flame_offset_y;
		object->z = current_object->z;
		object->z_int -= current_object->hitbox_height;
		flames_left_before = game->bridge_flames_left;
		game->bridge_flames_left = flames_left_before - 1u;
	} while ((int16_t)flames_left_before > 1);
	object_set_handler(current_object, FUNCTION_bridge_fire_rise);
}

/* The bridge fire's handler: bridge_fire_read_script, unless holding back. When no_player_in_play,
   player_mishap or player_dropping_in is set it holds back (base_speed 0, screen_threshold 0xE0, the old
   ones saved, hold_timer 0xFF): bridge_fire_climb_step only, which ends the hold after 0x300 of scroll
   or hold_timer. */
void bridge_fire_rise(void)
{
	uint32_t flags = 0;

	flags = current_object->flags;
	current_object->flags = flags | 0x80000000u;
	if ((flags & 0x80000000u) == 0u)
	{
		bridge_fire_read_script();
		return;
	}
	if (current_object->bridge_fire.holding_back != 0u)
	{
		bridge_fire_climb_step();
		return;
	}
	if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
	{
		bridge_fire_read_script();
		return;
	}
	current_object->bridge_fire.holding_back = 0xFFu;
	current_object->bridge_fire.saved_base_speed = current_object->bridge_fire.base_speed;
	current_object->bridge_fire.base_speed = 0;
	current_object->bridge_fire.hold_start_position = game->scroll_position;
	current_object->bridge_fire.hold_timer = 0xFFu;
	current_object->bridge_fire.saved_threshold = current_object->bridge_fire.screen_threshold;
	current_object->bridge_fire.screen_threshold = 0xE0;
	bridge_fire_climb_step();
}

/* Steps through bridge_fire_script: a record sets screen_threshold, catch_up_factor, base_speed and
   wait_timer once the fire's top reaches its height or scroll_position its position less hitbox_height
   (0: height only); a negative factor removes the fire, a negative threshold sets state 7. Then
   bridge_fire_climb_step. */
void bridge_fire_read_script(void)
{
	const struct bridge_fire_script_entry *path_cursor = NULL;
	uint16_t record_height = 0;

	path_cursor = object_bridge_fire_path(current_object);
	record_height = path_cursor->height;
	if ((int16_t)record_height < (int16_t)(current_object->z_int - current_object->hitbox_height) && (path_cursor->position == 0u || game->scroll_position < (uint16_t)(path_cursor->position - current_object->hitbox_height)))
	{
		bridge_fire_climb_step();
		return;
	}
	if (path_cursor->catch_up_factor < 0)
	{
		delete_current_object();
		return;
	}
	if (path_cursor->screen_threshold < 0)
		current_object->bridge_fire.state = 7u;
	current_object->bridge_fire.screen_threshold = path_cursor->screen_threshold;
	current_object->bridge_fire.catch_up_factor = path_cursor->catch_up_factor;
	current_object->bridge_fire.base_speed = path_cursor->base_speed;
	current_object->bridge_fire.wait_timer = path_cursor->wait;
	current_object->bridge_fire.path = address_of(&path_cursor->wait) + 2u;
	bridge_fire_climb_step();
}

/* The bridge fire's chase: speed_fraction is base_speed while its top (screen_y - hitbox_height) is at
   or above screen_threshold, else camera_ground_speed * catch_up_factor >> 8, at least base_speed; z
   climbs by it after wait_timer. Sound 9 every 0x3C frames on screen; its top reaching z 0x534 sets
   stage_trigger_bits, once (player marks it done). */
void bridge_fire_climb_step(void)
{
	uint16_t climb_speed = 0;
	uint32_t ignored_2 = 0, ignored_3 = 0, point_x = 0, point_y = 0, projected_dx = 0, sound_id = 0;
	uint8_t hold_timer = 0, sound_timer = 0;
	uint16_t wait_timer = 0;

	if (current_object->bridge_fire.holding_back == 0u)
	{
		if ((int16_t)(current_object->screen_y - current_object->hitbox_height) <= current_object->bridge_fire.screen_threshold)
			climb_speed = (uint16_t)current_object->bridge_fire.base_speed;
		else
		{
			if (current_object->bridge_fire.holding_back != 0u)
			{
				current_object->bridge_fire.holding_back = 0u;
				current_object->bridge_fire.screen_threshold = current_object->bridge_fire.saved_threshold;
				current_object->bridge_fire.base_speed = current_object->bridge_fire.saved_base_speed;
			}
			compute_camera_ground_speed(0u);
			climb_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->bridge_fire.catch_up_factor) >> 8;
			if ((int16_t)climb_speed <= current_object->bridge_fire.base_speed)
				climb_speed = (uint16_t)current_object->bridge_fire.base_speed;
		}
	}
	else if ((int16_t)(game->scroll_position - current_object->bridge_fire.hold_start_position) >= 0x300)
	{
		current_object->bridge_fire.holding_back = 0u;
		current_object->bridge_fire.screen_threshold = current_object->bridge_fire.saved_threshold;
		current_object->bridge_fire.base_speed = current_object->bridge_fire.saved_base_speed;
		compute_camera_ground_speed(0u);
		climb_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->bridge_fire.catch_up_factor) >> 8;
		if ((int16_t)climb_speed <= current_object->bridge_fire.base_speed)
			climb_speed = (uint16_t)current_object->bridge_fire.base_speed;
	}
	else
	{
		if (game->no_player_in_play != 0u)
			current_object->bridge_fire.hold_timer = 0xFFu;
		hold_timer = current_object->bridge_fire.hold_timer;
		current_object->bridge_fire.hold_timer = hold_timer - 1u;
		if (hold_timer == 0u)
		{
			current_object->bridge_fire.holding_back = 0u;
			current_object->bridge_fire.screen_threshold = current_object->bridge_fire.saved_threshold;
			current_object->bridge_fire.base_speed = current_object->bridge_fire.saved_base_speed;
			compute_camera_ground_speed(0u);
			climb_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->bridge_fire.catch_up_factor) >> 8;
			if ((int16_t)climb_speed <= current_object->bridge_fire.base_speed)
				climb_speed = (uint16_t)current_object->bridge_fire.base_speed;
		}
		else if ((int16_t)(current_object->screen_y - current_object->hitbox_height) <= current_object->bridge_fire.screen_threshold)
			climb_speed = (uint16_t)current_object->bridge_fire.base_speed;
		else
		{
			if (current_object->bridge_fire.holding_back != 0u)
			{
				current_object->bridge_fire.holding_back = 0u;
				current_object->bridge_fire.screen_threshold = current_object->bridge_fire.saved_threshold;
				current_object->bridge_fire.base_speed = current_object->bridge_fire.saved_base_speed;
			}
			compute_camera_ground_speed(0u);
			climb_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->bridge_fire.catch_up_factor) >> 8;
			if ((int16_t)climb_speed <= current_object->bridge_fire.base_speed)
				climb_speed = (uint16_t)current_object->bridge_fire.base_speed;
		}
	}
	current_object->speed_fraction = climb_speed;
	wait_timer = current_object->bridge_fire.wait_timer;
	current_object->bridge_fire.wait_timer = wait_timer - 1u;
	if ((int16_t)wait_timer <= 1)
	{
		current_object->bridge_fire.wait_timer = 0;
		current_object->z -= (uint32_t)(int16_t)current_object->speed_fraction << 12;
	}
	projected_dx = (int32_t)((uint32_t)FLOOR_ATTRIBUTE_RECORD(floor_types_ADDRESS + current_object->floor_attribute)->x_per_rise * current_object->speed_fraction) >> 4;
	current_object->bridge_fire.fixed_projected_x += projected_dx;
	current_object->projected_x = (uint16_t)(current_object->bridge_fire.fixed_projected_x >> 16u);
	current_object->projected_y -= (int32_t)projected_dx >> 1;
	update_screen_position(&sound_id, &ignored_2);
	if (current_object->screen_y > 0x160)
	{
		current_object->bridge_fire.off_screen = 0xFFu;
		point_x = current_object->bridge_fire.fixed_projected_x;
		point_y = current_object->projected_y * 2u;
		unproject_point(&point_x, &point_y);
		current_object->x = point_x;
		current_object->y = point_y;
		if (current_object->player == 0u && (int16_t)(current_object->z_int - current_object->hitbox_height) <= 0x534)
		{
			game->stage_trigger_bits = 0xFFFFFFFFu;
			current_object->player = 0xFFu;
		}
		add_to_touchable_list(sound_id);
		return;
	}
	if (current_object->bridge_fire.off_screen != 0u)
	{
		current_object->bridge_fire.off_screen = 0u;
		current_object->bridge_fire.sound_timer = 0u;
	}
	if (game->current_game_mode == 7u)
	{
		point_x = current_object->bridge_fire.fixed_projected_x;
		point_y = current_object->projected_y * 2u;
		unproject_point(&point_x, &point_y);
		current_object->x = point_x;
		current_object->y = point_y;
		if (current_object->player == 0u && (int16_t)(current_object->z_int - current_object->hitbox_height) <= 0x534)
		{
			game->stage_trigger_bits = 0xFFFFFFFFu;
			current_object->player = 0xFFu;
		}
		add_to_touchable_list(sound_id);
		return;
	}
	sound_timer = current_object->bridge_fire.sound_timer;
	current_object->bridge_fire.sound_timer = sound_timer - 1u;
	if ((int8_t)sound_timer > 1)
	{
		point_x = current_object->bridge_fire.fixed_projected_x;
		point_y = current_object->projected_y * 2u;
		unproject_point(&point_x, &point_y);
		current_object->x = point_x;
		current_object->y = point_y;
		if (current_object->player == 0u && (int16_t)(current_object->z_int - current_object->hitbox_height) <= 0x534)
		{
			game->stage_trigger_bits = 0xFFFFFFFFu;
			current_object->player = 0xFFu;
		}
		add_to_touchable_list(sound_id);
		return;
	}
	current_object->bridge_fire.sound_timer = 0x3Cu;
	sound_id = 9u;
	play_sound((uint8_t)sound_id, &ignored_2, &ignored_3);
	point_x = current_object->bridge_fire.fixed_projected_x;
	point_y = current_object->projected_y * 2u;
	unproject_point(&point_x, &point_y);
	current_object->x = point_x;
	current_object->y = point_y;
	if (current_object->player == 0u && (int16_t)(current_object->z_int - current_object->hitbox_height) <= 0x534)
	{
		game->stage_trigger_bits = 0xFFFFFFFFu;
		current_object->player = 0xFFu;
	}
	add_to_touchable_list(sound_id);
}

/* Sets up the lava flow (lava_flow_parts in a second-pool block): box 0x60 x 0xE7, height 0x50, kind
   0x14, z 0x530, lava_flow_animation, path lava_flow_script, wait_timer 0x78; clears
   metal_platform_lifted and waits in lava_flow_wait (without a free block it tries again next frame). */
void lava_flow_start(void)
{
	uint32_t free_count = 0, ignored = 0, object = 0;

	{
		struct object unwritten;
		struct object *made_object = &unwritten;
		allocate_object_2(&free_count, &ignored, &made_object);
		if (made_object != &unwritten)
			object = address_of(made_object);
	}
	if (free_count != 0u)
	{
		move_halfwords_backward(object, lava_flow_parts_ADDRESS, 9u);
		set_halves32(&current_object->part_list, object);
		current_object->sprite_flags = 0xD008u;
		current_object->flags = 2u;
		object_set_parent(current_object, current_object);
		current_object->child = OBJECT_NONE;
		object_set_lava_flow_path(current_object, lava_flow_script_data);
		current_object->lava_flow.holding_back = 0u;
		current_object->lava_flow.wait_timer = 0x78;
		current_object->spawn_arg_2 = 2u;
		current_object->lava_flow.unused_word = 0u;
		current_object->lava_flow.sound_timer = 0xFFu;
		object_set_handler(current_object, FUNCTION_lava_flow_wait);
		game->metal_platform_lifted = 0u;
		current_object->sprite_offset_x = 0;
		current_object->sprite_offset_y = 0;
		current_object->hitbox_offset_x = -0x6A;
		current_object->hitbox_offset_y = 0;
		current_object->hitbox_size_x = 0x60u;
		current_object->hitbox_size_y = 0xE7u;
		current_object->hitbox_height = 0x50u;
		current_object->kind = 0x14u;
		current_object->direction = 0x100u;
		object_set_animation(current_object, lava_flow_animation_data);
		current_object->animation_frame = 0u;
		current_object->animation_speed = 6u;
		current_object->animation_timer = 0;
		current_object->z = 0x5300000;
	}
}

/* Waits for metal_platform_lifted, then wait_timer (0x78) frames; then spawn_lava_steam and
   lava_flow_advance as the handler. */
void lava_flow_wait(void)
{
	uint16_t wait_timer = 0;

	if (game->metal_platform_lifted != 0u)
	{
		wait_timer = current_object->lava_flow.wait_timer;
		current_object->lava_flow.wait_timer = wait_timer - 1u;
		if ((int16_t)wait_timer <= 1)
		{
			object_set_handler(current_object, FUNCTION_lava_flow_advance);
			spawn_lava_steam();
		}
	}
}

/* The lava flow's handler: lava_flow_read_script, unless holding back. When no_player_in_play,
   player_mishap or player_dropping_in is set it holds back (base_speed 0, screen_threshold -0x50, the
   old ones saved, hold_timer 0xFF): lava_flow_move_step only, which ends the hold after 0x300 of scroll
   or hold_timer. */
void lava_flow_advance(void)
{
	uint32_t flags = 0;

	flags = current_object->flags;
	current_object->flags = flags | 0x80000000u;
	if ((flags & 0x80000000u) == 0u)
	{
		lava_flow_read_script();
		return;
	}
	if (current_object->lava_flow.holding_back != 0u)
	{
		lava_flow_move_step();
		return;
	}
	if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
	{
		lava_flow_read_script();
		return;
	}
	current_object->lava_flow.holding_back = 0xFFu;
	current_object->lava_flow.saved_base_speed = current_object->lava_flow.base_speed;
	current_object->lava_flow.base_speed = 0;
	current_object->lava_flow.hold_start_position = game->scroll_position;
	current_object->lava_flow.hold_timer = 0xFFu;
	current_object->lava_flow.saved_threshold = current_object->lava_flow.screen_threshold;
	current_object->lava_flow.screen_threshold = -0x50;
	lava_flow_move_step();
}

/* Steps through lava_flow_script: the next record (scroll position, x, screen_threshold,
   catch_up_factor, base_speed, wait_timer) is taken once scroll_position reaches its position or x_int
   its x (0: position only); a negative factor removes the flow and its part list. Then
   lava_flow_move_step. */
void lava_flow_read_script(void)
{
	uint16_t part_list = 0;
	const struct chase_step_with_limit *path_cursor = NULL;
	uint16_t record_scroll = 0;

	path_cursor = object_lava_flow_path(current_object);
	record_scroll = path_cursor->position;
	if (game->scroll_position < record_scroll && ((uint16_t)path_cursor->limit == 0u || current_object->x_int < path_cursor->limit))
	{
		lava_flow_move_step();
		return;
	}
	if (path_cursor->catch_up_factor < 0)
	{
		part_list = (uint16_t)program_halves32(&current_object->part_list);
		free_object_2(part_list);
		delete_current_object();
		return;
	}
	current_object->lava_flow.screen_threshold = path_cursor->screen_threshold;
	current_object->lava_flow.catch_up_factor = path_cursor->catch_up_factor;
	current_object->lava_flow.base_speed = path_cursor->base_speed;
	current_object->lava_flow.wait_timer = path_cursor->wait;
	current_object->lava_flow.path = address_of(&path_cursor->wait) + 2u;
	lava_flow_move_step();
}

/* The lava flow's chase along +x: chaser_speed is base_speed while screen_x is at or past
   screen_threshold, else camera_ground_speed * catch_up_factor >> 8, at least base_speed; x moves by it
   after wait_timer; spawn_lava_flame, extend_lava_flow. sound_timer is also its off-screen mark, cleared
   every frame on screen: sound 0x10 plays every frame. */
void lava_flow_move_step(void)
{
	struct object *ignored_object = NULL;
	uint16_t flow_speed = 0;
	uint32_t part = 0, depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, octant = 0, x_step_or_sound = 0;
	uint8_t hold_timer = 0, sound_timer = 0;
	uint16_t wait_timer = 0;

	project_object(&x_step_or_sound, &ignored);
	if (current_object->lava_flow.holding_back == 0u)
	{
		if (current_object->lava_flow.screen_threshold <= current_object->screen_x)
			flow_speed = (uint16_t)current_object->lava_flow.base_speed;
		else
		{
			if (current_object->lava_flow.holding_back != 0u)
			{
				current_object->lava_flow.holding_back = 0u;
				current_object->lava_flow.screen_threshold = current_object->lava_flow.saved_threshold;
				current_object->lava_flow.base_speed = current_object->lava_flow.saved_base_speed;
			}
			octant = compute_camera_ground_speed(0u);
			flow_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->lava_flow.catch_up_factor) >> 8;
			if ((int16_t)flow_speed <= current_object->lava_flow.base_speed)
				flow_speed = (uint16_t)current_object->lava_flow.base_speed;
		}
	}
	else if ((int16_t)(game->scroll_position - current_object->lava_flow.hold_start_position) >= 0x300)
	{
		current_object->lava_flow.holding_back = 0u;
		current_object->lava_flow.screen_threshold = current_object->lava_flow.saved_threshold;
		current_object->lava_flow.base_speed = current_object->lava_flow.saved_base_speed;
		octant = compute_camera_ground_speed(0u);
		flow_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->lava_flow.catch_up_factor) >> 8;
		if ((int16_t)flow_speed <= current_object->lava_flow.base_speed)
			flow_speed = (uint16_t)current_object->lava_flow.base_speed;
	}
	else
	{
		if (game->no_player_in_play != 0u)
			current_object->lava_flow.hold_timer = 0xFFu;
		hold_timer = current_object->lava_flow.hold_timer;
		current_object->lava_flow.hold_timer = hold_timer - 1u;
		if (hold_timer == 0u)
		{
			current_object->lava_flow.holding_back = 0u;
			current_object->lava_flow.screen_threshold = current_object->lava_flow.saved_threshold;
			current_object->lava_flow.base_speed = current_object->lava_flow.saved_base_speed;
			octant = compute_camera_ground_speed(0u);
			flow_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->lava_flow.catch_up_factor) >> 8;
			if ((int16_t)flow_speed <= current_object->lava_flow.base_speed)
				flow_speed = (uint16_t)current_object->lava_flow.base_speed;
		}
		else if (current_object->lava_flow.screen_threshold <= current_object->screen_x)
			flow_speed = (uint16_t)current_object->lava_flow.base_speed;
		else
		{
			if (current_object->lava_flow.holding_back != 0u)
			{
				current_object->lava_flow.holding_back = 0u;
				current_object->lava_flow.screen_threshold = current_object->lava_flow.saved_threshold;
				current_object->lava_flow.base_speed = current_object->lava_flow.saved_base_speed;
			}
			octant = compute_camera_ground_speed(0u);
			flow_speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->lava_flow.catch_up_factor) >> 8;
			if ((int16_t)flow_speed <= current_object->lava_flow.base_speed)
				flow_speed = (uint16_t)current_object->lava_flow.base_speed;
		}
	}
	game->chaser_speed = flow_speed;
	wait_timer = current_object->lava_flow.wait_timer;
	current_object->lava_flow.wait_timer = wait_timer - 1u;
	if ((int16_t)wait_timer <= 1)
	{
		current_object->lava_flow.wait_timer = 0;
		x_step_or_sound = (uint32_t)game->chaser_speed << 12;
		current_object->x += x_step_or_sound;
		current_object->speed_x = x_step_or_sound;
		current_object->speed_y = 0;
	}
	animate_all_parts(&ignored_2, &part);
	if (current_object->screen_x < -0x40)
	{
		current_object->lava_flow.sound_timer = 0xFFu;
		part = address_of(spawn_lava_flame(octant, pointer_if_any(part)));
		extend_lava_flow(part);
		add_to_touchable_list(x_step_or_sound);
		depth = (uint16_t)(current_object->screen_y + 0x50u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	if (current_object->lava_flow.sound_timer != 0u)
	{
		current_object->lava_flow.sound_timer = 0u;
		current_object->lava_flow.sound_timer = 0u;
	}
	if (game->current_game_mode == 7u)
	{
		part = address_of(spawn_lava_flame(octant, pointer_if_any(part)));
		extend_lava_flow(part);
		add_to_touchable_list(x_step_or_sound);
		depth = (uint16_t)(current_object->screen_y + 0x50u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	sound_timer = current_object->lava_flow.sound_timer;
	current_object->lava_flow.sound_timer = sound_timer - 1u;
	if (sound_timer != 0u)
	{
		part = address_of(spawn_lava_flame(octant, pointer_if_any(part)));
		extend_lava_flow(part);
		add_to_touchable_list(x_step_or_sound);
		depth = (uint16_t)(current_object->screen_y + 0x50u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	current_object->lava_flow.sound_timer = 0x40u;
	x_step_or_sound = 0x10u;
	play_sound((uint8_t)x_step_or_sound, &ignored, &ignored_3);
	part = address_of(spawn_lava_flame(octant, pointer_if_any(part)));
	extend_lava_flow(part);
	add_to_touchable_list(x_step_or_sound);
	depth = (uint16_t)(current_object->screen_y + 0x50u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Adds a trailing sheet of lava behind the object (lava_flow_segment_follow, linked as its child, with
   its own copy of lava_flow_parts in a second-pool block) from scroll_position 0x6180, while it has no
   child yet, its screen_x is -0x50 or more and both pools have a free block. block is only scratch. */
void extend_lava_flow(uint32_t block)
{
	uint32_t ignored = 0, ignored_2 = 0, object_2 = 0;
	struct object *object = NULL, *object_3 = NULL;

	if ((uint16_t)game->free_object_stack != 0u && (uint16_t)game->free_object_stack_2[0] != 0u && (int16_t)current_object->child < 0 && current_object->screen_x >= -0x50 && game->scroll_position >= 0x6180u)
	{
		allocate_object(&ignored, &object);
		object->sprite_flags = 0xD008u;
		object->flags = 0u;
		object->sprite_offset_x = 0;
		object->sprite_offset_y = 0;
		object->child = OBJECT_NONE;
		object->spawn_arg_2 = 0u;
		object_set_parent(object, current_object);
		object_set_child(current_object, object);
		object_set_handler(object, FUNCTION_lava_flow_segment_follow);
		object->z = current_object->z;
		object_3 = object;
		object_2 = address_of(object);
		{
			struct object unwritten;
			struct object *made_object = &unwritten;
			allocate_object_2(&ignored, &ignored_2, &made_object);
			if (made_object != &unwritten)
				object_2 = address_of(made_object);
		}
		move_halfwords_backward(object_2, lava_flow_parts_ADDRESS, 9u);
		set_halves32(&object_3->part_list, object_2);
	}
}

/* A sheet of lava trailing the one before it (its parent): 0x40 left and 0x20 down on screen, map x 0x50
   less, the parent's frame in both its parts; also spawn_lava_flame and extend_lava_flow. Removed with
   its part list at scroll 0x7E00, or past screen x -0xA0 (clearing the parent's child). */
void lava_flow_segment_follow(void)
{
	uint16_t part_list = 0;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL, *flame = NULL, *ignored_object = NULL;
	struct sprite_part_list *part_list_2 = NULL, *part_list_3 = NULL;

	if (game->scroll_position >= 0x7E00u)
	{
		part_list = (uint16_t)program_halves32(&current_object->part_list);
		free_object_2(part_list);
		delete_current_object();
		return;
	}
	object = object_parent(current_object);
	current_object->projected_x = object->projected_x;
	current_object->projected_x -= 0x40u;
	current_object->projected_y = object->projected_y;
	current_object->projected_y_int += 0x20u;
	update_screen_position(&ignored, &ignored_2);
	if (current_object->screen_x <= -0xA0)
	{
		object_parent(current_object)->child = 0xFFFFu;
		part_list = (uint16_t)program_halves32(&current_object->part_list);
		free_object_2(part_list);
		delete_current_object();
		return;
	}
	object = object_parent(current_object);
	current_object->x = object->x;
	current_object->x_int -= 0x50u;
	current_object->y = object->y;
	part_list_2 = pointer_if_any(object_parent(current_object)->part_list);
	part_list_3 = pointer_if_any(program_halves32(&current_object->part_list));
	part_list_3->part_0_frame = part_list_2->part_0_frame;
	part_list_3->part_1_frame = part_list_2->part_0_frame;
	flame = spawn_lava_flame(0u, NULL);
	extend_lava_flow(address_of(flame));
	depth = (uint16_t)(object_parent(current_object)->screen_y + 0x48u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Every random 0-0x1F frames (counted in spawn_arg) a flame on the lava: lava_flame_animation or
   lava_flame_animation_2 at random, at a random anchor from the object (x -0x30 to -0x12F, y 0x10 to
   0xD0), lava_flame_burn. Hands back the flame (flame as it came when none is made); random_value is
   only scratch. */
struct object *spawn_lava_flame(uint32_t random_value, struct object *flame)
{
	struct object *saved_current_object = NULL;
	uint32_t flame_random = 0, free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t spawn_arg = 0;

	spawn_arg = current_object->spawn_arg_2;
	current_object->spawn_arg_2 = spawn_arg - 1u;
	if ((int16_t)spawn_arg <= 1)
	{
		next_random(&random_value, &ignored, &ignored_2);
		game->lava_flame_random = random_value;
		current_object->spawn_arg_2 = random_value & 0x1Fu;
		allocate_object(&free_count, &flame);
		if (free_count == 0u)
			return flame;
		flame->sprite_flags = 0x1004u;
		flame->sprite_palette = 0x50C0u;
		flame->flags = 0u;
		flame->sprite_offset_x = 0;
		flame->sprite_offset_y = 0;
		object_set_handler(flame, FUNCTION_lava_flame_burn);
		flame->z = current_object->z;
		object_set_parent(flame, current_object);
		object_set_animation(flame, lava_flame_animation_data);
		flame_random = game->lava_flame_random;
		if ((flame_random & 1u) != 0u)
			object_set_animation(flame, lava_flame_animation_2_data);
		flame->animation_frame = 0u;
		flame->animation_speed = 4u;
		flame->animation_timer = 0;
		flame->anchor_y = (((uint16_t)flame_random & 0xFFu) * 0xC0C1u + 0x100000u) >> 16;
		flame->anchor_x = 0u - (((flame_random >> 16) & 0xFFu) + 0x30u);
		saved_current_object = current_object;
		current_object = flame;
		project_object(&ignored_3, &ignored_4);
		current_object = saved_current_object;
	}
	return flame;
}

/* A flame on the lava: follows its parent at anchor_x/anchor_y, plays its animation once and is removed. */
void lava_flame_burn(void)
{
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, wrapped = 0;
	struct object *object = NULL, *ignored_object = NULL;

	object = object_parent(current_object);
	current_object->x = object->x;
	current_object->x_int += current_object->anchor_x;
	current_object->y = object->y;
	current_object->y_int += current_object->anchor_y;
	project_object(&ignored, &ignored_2);
	animate(&ignored_2, &wrapped, &ignored_3);
	if (wrapped == 0u)
	{
		depth = (uint16_t)(current_object->screen_y + 0x50u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	delete_current_object();
}

/* Spawns lava_steam_puff_count steam puffs (lava_steam_puff_update) at lava_steam_puff_offsets around
   the lava flow, while objects are free. */
void spawn_lava_steam(void)
{
	uint32_t free_count = 0, puffs_left = 0;
	const struct lava_steam_puff_offset *offset_cursor = NULL;
	struct object *object = NULL;

	puffs_left = lava_steam_puff_count;
	offset_cursor = lava_steam_puff_offsets_data;
	do
	{
		allocate_object(&free_count, &object);
		if (free_count == 0u)
			break;
		object->sprite_flags = 0x1005u;
		object->sprite_palette = 0x50D0u;
		object->flags = 0u;
		object->sprite_offset_x = 0;
		object->sprite_offset_y = 0;
		object_set_handler(object, FUNCTION_lava_steam_puff_update);
		object->spawn_arg_2 = 2u;
		object_set_animation(object, lava_steam_animation_data);
		object->animation_frame = 0xFFu;
		object->animation_timer = 0;
		object->animation_speed = 4u;
		object->anchor_x = offset_cursor->dx;
		object->anchor_y = offset_cursor->dy;
		object_set_parent(object, current_object);
		offset_cursor++;
		puffs_left--;
	} while (puffs_left != 0u);
}

/* A steam puff on the lava flow: plays lava_steam_animation at its parent's position +
   anchor_x/anchor_y, waits a random 0-0x3F frames and plays it again. Removed at scroll 0x7E00. */
void lava_steam_puff_update(void)
{
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, random_bits = 0, wrapped = 0;
	struct object *object = NULL, *ignored_object = NULL;
	uint16_t spawn_arg = 0;

	if (game->scroll_position >= 0x7E00u)
	{
		delete_current_object();
		return;
	}
	if ((int8_t)current_object->animation_frame >= 0)
	{
		update_screen_position(&ignored, &ignored_2);
		animate(&ignored_2, &wrapped, &ignored_3);
		if (wrapped != 0u)
		{
			next_random(&random_bits, &ignored_4, &ignored_5);
			current_object->spawn_arg_2 = random_bits & 0x3Fu;
			current_object->animation_frame = 0xFFu;
		}
		depth = (uint16_t)(current_object->screen_y + 0x50u);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	spawn_arg = current_object->spawn_arg_2;
	current_object->spawn_arg_2 = spawn_arg - 1u;
	if ((int16_t)spawn_arg > 1)
		return;
	current_object->animation_frame = 0u;
	object = object_parent(current_object);
	current_object->x = object->x;
	current_object->x_int += current_object->anchor_x;
	current_object->y = object->y;
	current_object->y_int += current_object->anchor_y;
	current_object->z = object->z;
	project_object(&ignored, &ignored_2);
	animate(&ignored_2, &wrapped, &ignored_3);
	if (wrapped != 0u)
	{
		next_random(&random_bits, &ignored_4, &ignored_5);
		current_object->spawn_arg_2 = random_bits & 0x3Fu;
		current_object->animation_frame = 0xFFu;
	}
	depth = (uint16_t)(current_object->screen_y + 0x50u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* A rock slab over the lava (a platform, its glow cycling): 1 waits for the group leader within 0x5A
   along direction, or its group_slots entry; 2 bobs, rises to rise_limit and erupts (lava_rock_erupt)
   once the leader is past it in y or erupt_delay runs out; 3 flies up breaking, removed above the
   screen. Removed while map_screen_active is set. */
void lava_rock_update(void)
{
	struct object *ignored_object = NULL;
	uint16_t part_list = 0;
	uint32_t random_value = 0, at_last_step = 0, block = 0, block_or_slot_entry = 0, depth = 0, free_count = 0, height = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0, slot_entry = 0, sprite_depth = 0;
	uint16_t erupt_delay = 0;

	if (game->map_screen_active != 0u)
	{
		if ((current_object->sprite_flags & 0xD000u) == 0xD000u)
		{
			part_list = (uint16_t)program_halves32(&current_object->part_list);
			free_object_2(part_list);
		}
		delete_current_object();
		return;
	}
	switch (current_object->lava_rock.state)
	{
	case 0:
	case 4:
		current_object->lava_rock.state++;
		object_set_lava_rock_palette_list(current_object, lava_rock_glow_palettes_data);
		current_object->lava_rock.palette_index = 0u;
		current_object->lava_rock.palette_timer = 0u;
		next_random(&random_value, &ignored, &ignored_2);
		current_object->lava_rock.palette_delay = (random_value & 0xFu) + 4u;
		if ((current_object->sprite_flags & 0xD000u) == 0xD000u)
		{
			{
				struct object unwritten;
				struct object *made_parts = &unwritten;
				allocate_object_2(&free_count, &ignored_3, &made_parts);
				if (made_parts != &unwritten)
					block = address_of(made_parts);
			}
			if ((uint8_t)free_count == 0u)
			{
				delete_current_object();
				return;
			}
			move_halfwords_backward(block, lava_rock_parts_ADDRESS, 0x10u);
			set_halves32(&current_object->part_list, block);
		}
		project_object(&ignored_6, &ignored_7);
		current_object->previous_floor_z = current_object->floor_z;
	case 1:
		update_screen_position(&ignored_6, &ignored_7);
		current_player = object_as_player(current_object);
		current_player = object_as_player(object_parent(current_object));
		if ((uint16_t)player_as_object(current_player)->group_leader_move.wait_timer != 0u)
		{
			if (current_object->lava_rock.takes_slot != 0u)
			{
				slot_entry = group_slots_ADDRESS + current_object->lava_rock.group_slot * 2u;
				if ((int16_t)mem_read16(slot_entry) < 0)
				{
					current_object->lava_rock.erupt_delay = mem_read16(slot_entry) & 0x7FFFu;
					current_object->lava_rock.rise_limit = 0u;
					current_object->lava_rock.state++;
					current_object->speed_z = -0x10000;
				}
			}
		}
		else
		{
			switch (current_object->direction)
			{
			case 0:
			case 4:
				if (current_object->y_int <= (int16_t)(player_as_object(current_player)->y_int + 0x5Au))
				{
					current_object->lava_rock.rise_limit = 0x10u;
					current_object->lava_rock.state++;
					current_object->speed_z = -0x10000;
					if ((uint16_t)(current_object->screen_x + 0xA8u) >= 0x1E8u)
						return;
					if ((current_object->sprite_flags & 0xD000u) != 0xD000u)
						animate_sign();
					else
						cycle_part_palettes();
					add_to_platform_list();
					sprite_depth = (uint16_t)(current_object->screen_y + current_object->lava_rock.depth_offset - current_object->sprite_offset_y);
					current_object->draw_depth = sprite_depth;
					queue_sprite_at_depth(&ignored_object, &sprite_depth);
					return;
				}
				if (current_object->lava_rock.takes_slot != 0u)
				{
					slot_entry = group_slots_ADDRESS + current_object->lava_rock.group_slot * 2u;
					if ((int16_t)mem_read16(slot_entry) < 0)
					{
						current_object->lava_rock.erupt_delay = mem_read16(slot_entry) & 0x7FFFu;
						current_object->lava_rock.rise_limit = 0u;
						current_object->lava_rock.state++;
						current_object->speed_z = -0x10000;
					}
				}
				if ((uint16_t)(current_object->screen_x + 0xA8u) >= 0x1E8u)
					return;
				if ((current_object->sprite_flags & 0xD000u) != 0xD000u)
					animate_sign();
				else
					cycle_part_palettes();
				add_to_platform_list();
				sprite_depth = (uint16_t)(current_object->screen_y + current_object->lava_rock.depth_offset - current_object->sprite_offset_y);
				current_object->draw_depth = sprite_depth;
				queue_sprite_at_depth(&ignored_object, &sprite_depth);
				return;
			case 1:
				if ((int16_t)(player_as_object(current_player)->y_int - 0x5Au) <= current_object->y_int)
				{
					current_object->lava_rock.rise_limit = 0x10u;
					current_object->lava_rock.state++;
					current_object->speed_z = -0x10000;
					if ((uint16_t)(current_object->screen_x + 0xA8u) >= 0x1E8u)
						return;
					if ((current_object->sprite_flags & 0xD000u) != 0xD000u)
						animate_sign();
					else
						cycle_part_palettes();
					add_to_platform_list();
					sprite_depth = (uint16_t)(current_object->screen_y + current_object->lava_rock.depth_offset - current_object->sprite_offset_y);
					current_object->draw_depth = sprite_depth;
					queue_sprite_at_depth(&ignored_object, &sprite_depth);
					return;
				}
				if (current_object->lava_rock.takes_slot != 0u)
				{
					slot_entry = group_slots_ADDRESS + current_object->lava_rock.group_slot * 2u;
					if ((int16_t)mem_read16(slot_entry) < 0)
					{
						current_object->lava_rock.erupt_delay = mem_read16(slot_entry) & 0x7FFFu;
						current_object->lava_rock.rise_limit = 0u;
						current_object->lava_rock.state++;
						current_object->speed_z = -0x10000;
					}
				}
				if ((uint16_t)(current_object->screen_x + 0xA8u) >= 0x1E8u)
					return;
				if ((current_object->sprite_flags & 0xD000u) != 0xD000u)
					animate_sign();
				else
					cycle_part_palettes();
				add_to_platform_list();
				sprite_depth = (uint16_t)(current_object->screen_y + current_object->lava_rock.depth_offset - current_object->sprite_offset_y);
				current_object->draw_depth = sprite_depth;
				queue_sprite_at_depth(&ignored_object, &sprite_depth);
				return;
			case 2:
				if (current_object->x_int <= (int16_t)(player_as_object(current_player)->x_int + 0x5Au))
				{
					current_object->lava_rock.rise_limit = 0x10u;
					current_object->lava_rock.state++;
					current_object->speed_z = -0x10000;
					if ((uint16_t)(current_object->screen_x + 0xA8u) >= 0x1E8u)
						return;
					if ((current_object->sprite_flags & 0xD000u) != 0xD000u)
						animate_sign();
					else
						cycle_part_palettes();
					add_to_platform_list();
					sprite_depth = (uint16_t)(current_object->screen_y + current_object->lava_rock.depth_offset - current_object->sprite_offset_y);
					current_object->draw_depth = sprite_depth;
					queue_sprite_at_depth(&ignored_object, &sprite_depth);
					return;
				}
				if (current_object->lava_rock.takes_slot != 0u)
				{
					slot_entry = group_slots_ADDRESS + current_object->lava_rock.group_slot * 2u;
					if ((int16_t)mem_read16(slot_entry) < 0)
					{
						current_object->lava_rock.erupt_delay = mem_read16(slot_entry) & 0x7FFFu;
						current_object->lava_rock.rise_limit = 0u;
						current_object->lava_rock.state++;
						current_object->speed_z = -0x10000;
					}
				}
				if ((uint16_t)(current_object->screen_x + 0xA8u) >= 0x1E8u)
					return;
				if ((current_object->sprite_flags & 0xD000u) != 0xD000u)
					animate_sign();
				else
					cycle_part_palettes();
				add_to_platform_list();
				sprite_depth = (uint16_t)(current_object->screen_y + current_object->lava_rock.depth_offset - current_object->sprite_offset_y);
				current_object->draw_depth = sprite_depth;
				queue_sprite_at_depth(&ignored_object, &sprite_depth);
				return;
			case 3:
				if ((int16_t)(player_as_object(current_player)->x_int - 0x5Au) <= current_object->x_int)
				{
					current_object->lava_rock.rise_limit = 0x10u;
					current_object->lava_rock.state++;
					current_object->speed_z = -0x10000;
					if ((uint16_t)(current_object->screen_x + 0xA8u) >= 0x1E8u)
						return;
					if ((current_object->sprite_flags & 0xD000u) != 0xD000u)
						animate_sign();
					else
						cycle_part_palettes();
					add_to_platform_list();
					sprite_depth = (uint16_t)(current_object->screen_y + current_object->lava_rock.depth_offset - current_object->sprite_offset_y);
					current_object->draw_depth = sprite_depth;
					queue_sprite_at_depth(&ignored_object, &sprite_depth);
					return;
				}
				if (current_object->lava_rock.takes_slot != 0u)
				{
					slot_entry = group_slots_ADDRESS + current_object->lava_rock.group_slot * 2u;
					if ((int16_t)mem_read16(slot_entry) < 0)
					{
						current_object->lava_rock.erupt_delay = mem_read16(slot_entry) & 0x7FFFu;
						current_object->lava_rock.rise_limit = 0u;
						current_object->lava_rock.state++;
						current_object->speed_z = -0x10000;
					}
				}
				if ((uint16_t)(current_object->screen_x + 0xA8u) >= 0x1E8u)
					return;
				if ((current_object->sprite_flags & 0xD000u) != 0xD000u)
					animate_sign();
				else
					cycle_part_palettes();
				add_to_platform_list();
				sprite_depth = (uint16_t)(current_object->screen_y + current_object->lava_rock.depth_offset - current_object->sprite_offset_y);
				current_object->draw_depth = sprite_depth;
				queue_sprite_at_depth(&ignored_object, &sprite_depth);
				return;
			}
		}
		if ((uint16_t)(current_object->screen_x + 0xA8u) >= 0x1E8u)
			return;
		if ((current_object->sprite_flags & 0xD000u) != 0xD000u)
			animate_sign();
		else
			cycle_part_palettes();
		add_to_platform_list();
		sprite_depth = (uint16_t)(current_object->screen_y + current_object->lava_rock.depth_offset - current_object->sprite_offset_y);
		current_object->draw_depth = sprite_depth;
		queue_sprite_at_depth(&ignored_object, &sprite_depth);
		return;
	case 2:
		current_object->z += current_object->speed_z;
		height = (uint32_t)current_object->floor_z - current_object->z;
		if (height >= 0x20000u)
		{
			current_object->speed_z = 0u - current_object->speed_z;
			if ((int32_t)height >= 0 && (int16_t)(current_object->previous_floor_z_int - current_object->floor_z_int) <= (int16_t)current_object->lava_rock.rise_limit)
				current_object->floor_z_int--;
		}
		update_screen_position(&ignored_6, &ignored_7);
		current_player = object_as_player(current_object);
		current_player = object_as_player(object_parent(current_object));
		if (current_object->y_int <= player_as_object(current_player)->y_int)
		{
			lava_rock_erupt(0u);
			return;
		}
		if (current_object->y_int <= (int16_t)(player_as_object(current_player)->y_int + 0x30u))
			current_object->lava_rock.rise_limit = 0x20u;
		if (current_object->lava_rock.takes_slot != 0u)
		{
			block_or_slot_entry = group_slots_ADDRESS + current_object->lava_rock.group_slot * 2u;
			if ((int16_t)mem_read16(block_or_slot_entry) < 0)
			{
				erupt_delay = current_object->lava_rock.erupt_delay;
				current_object->lava_rock.erupt_delay = erupt_delay - 1u;
				if ((int16_t)erupt_delay <= 1)
				{
					current_object->lava_rock.takes_slot = 1u;
					lava_rock_erupt(block_or_slot_entry);
					return;
				}
			}
		}
		lava_rock_draw_at_previous_floor();
		return;
	case 3:
		current_object->speed_z -= 0x6000u;
		current_object->z += current_object->speed_z;
		update_screen_position(&ignored_6, &ignored_7);
		if (current_object->screen_y <= -0x28)
		{
			if ((current_object->sprite_flags & 0xD000u) == 0xD000u)
			{
				part_list = (uint16_t)program_halves32(&current_object->part_list);
				free_object_2(part_list);
			}
			delete_current_object();
			return;
		}
		if ((int8_t)current_object->animation_frame < 0)
		{
			if ((int8_t)current_object->animation_frame <= 2)
				add_to_platform_list();
			depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->lava_rock.depth_offset);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		if ((current_object->sprite_flags & 0xD000u) != 0xD000u)
		{
			animate(&ignored_7, &ignored_9, &at_last_step);
			if ((uint8_t)at_last_step == 0u)
			{
				if ((int8_t)current_object->animation_frame <= 2)
					add_to_platform_list();
				depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->lava_rock.depth_offset);
				queue_sprite_at_depth(&ignored_object, &depth);
				return;
			}
			current_object->animation_frame = 0xFFu;
			if ((int8_t)current_object->animation_frame <= 2)
				add_to_platform_list();
			depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->lava_rock.depth_offset);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		animate_all_parts(&at_last_step, &ignored_8);
		if (at_last_step != 0u)
		{
			current_object->animation_frame = 0xFFu;
			if ((int8_t)current_object->animation_frame <= 2)
				add_to_platform_list();
			depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->lava_rock.depth_offset);
			queue_sprite_at_depth(&ignored_object, &depth);
			return;
		}
		if ((int8_t)current_object->animation_frame <= 2)
			add_to_platform_list();
		depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->lava_rock.depth_offset);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
}

/* A lava rock erupts: state 3, its break animation from the start, and spawn_lava_column under it (a
   second 0x71 along x for a multi-part rock), with sound 7 when screen_x is -0x90 or more. With
   takes_slot 1 only member 0 does that, and member 2 without the sound. block is only scratch. */
void lava_rock_erupt(uint32_t block)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	current_object->lava_rock.state++;
	current_object->speed_z = 0;
	current_object->animation_speed = 4u;
	current_object->animation_timer = 0;
	current_object->animation_frame = 0u;
	if (current_object->lava_rock.takes_slot == 1u && current_object->lava_rock.member != 0u)
	{
		if (current_object->lava_rock.member == 2u)
		{
			block = address_of(spawn_lava_column(pointer_if_any(block)));
			if ((current_object->sprite_flags & 0xD000u) == 0xD000u)
			{
				current_object->x_int += 0x71u;
				spawn_lava_column(pointer_if_any(block));
				current_object->x_int -= 0x71u;
				lava_rock_draw_at_previous_floor();
				return;
			}
		}
		lava_rock_draw_at_previous_floor();
		return;
	}
	if (current_object->screen_x < -0x90)
	{
		block = address_of(spawn_lava_column(pointer_if_any(block)));
		if ((current_object->sprite_flags & 0xD000u) != 0xD000u)
		{
			lava_rock_draw_at_previous_floor();
			return;
		}
		current_object->x_int += 0x71u;
		spawn_lava_column(pointer_if_any(block));
		current_object->x_int -= 0x71u;
		lava_rock_draw_at_previous_floor();
		return;
	}
	sound_id = 7u;
	play_sound(sound_id, &ignored, &ignored_2);
	block = address_of(spawn_lava_column(pointer_if_any(block)));
	if ((current_object->sprite_flags & 0xD000u) != 0xD000u)
	{
		lava_rock_draw_at_previous_floor();
		return;
	}
	current_object->x_int += 0x71u;
	spawn_lava_column(pointer_if_any(block));
	current_object->x_int -= 0x71u;
	lava_rock_draw_at_previous_floor();
}

/* Draws a lava rock when on screen (screen_x -0xA0 to 0x1E0): a platform, draw_depth the screen y of
   previous_floor_z + depth_offset. */
void lava_rock_draw_at_previous_floor(void)
{
	struct object *ignored_object = NULL;
	uint32_t sprite_depth = 0;

	if ((uint16_t)(current_object->screen_x + 0xA0u) >= 0x281u)
		return;
	add_to_platform_list();
	sprite_depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->previous_floor_z) >> 16) - game->view_y + current_object->lava_rock.depth_offset);
	current_object->draw_depth = sprite_depth;
	queue_sprite_at_depth(&ignored_object, &sprite_depth);
}

/* Spawns a lava column 0xE0 below the rock: lava_column_parts, box 0x74 x 0x30, height 0xE0, kind 0x14,
   lava_column_animation, side 1 from x 0xC97, lava_column_start. For a rock with takes_slot 1 it is
   tossed instead (lava_column_toss_start, speed_z -0xE0000, box 0x70 x 0x60). Hands back the part list
   block; block is only scratch. */
struct object *spawn_lava_column(struct object *block)
{
	uint16_t side = 0;
	uint32_t free_count = 0, ignored = 0, ignored_2 = 0;
	struct object *object = NULL;

	if ((uint16_t)game->free_object_stack_2[0] != 0u)
	{
		allocate_object(&free_count, &block);
		if (free_count == 0u)
			return block;
		block->sprite_flags = 0xD006u;
		block->flags = 2u;
		block->sprite_offset_x = 0;
		block->sprite_offset_y = 0;
		object_set_handler(block, FUNCTION_lava_column_start);
		block->direction = 0x200u;
		block->speed_x = 0;
		block->speed_y = 0;
		block->speed_z = 0;
		block->lava_column.standing = 0;
		block->parent = current_object->parent;
		block->x = current_object->x;
		block->y = current_object->y;
		block->z = current_object->z;
		block->z += 0xE00000u;
		block->kind = 0x14u;
		block->hitbox_size_x = 0x74u;
		block->hitbox_size_y = 0x30u;
		block->hitbox_height = 0xE0u;
		block->hitbox_offset_x = 0;
		block->hitbox_offset_y = 0;
		object_set_animation(block, lava_column_animation_data);
		block->animation_speed = 2u;
		block->animation_timer = 0;
		block->animation_frame = 0u;
		side = 0u;
		if (block->x_int >= 0xC97)
			side = 1u;
		block->lava_column.side = side;
		if (current_object->spawn_lava_column.takes_slot == 1u)
		{
			object_set_handler(block, FUNCTION_lava_column_toss_start);
			block->speed_z = -0xE0000;
			block->lava_column.depth_offset = current_object->spawn_lava_column.depth_offset;
			block->floor_z = current_object->previous_floor_z;
			block->hitbox_size_x = 0x70u;
			block->hitbox_size_y = 0x60u;
		}
		object = block;
		allocate_object_2(&ignored, &ignored_2, &block);
		move_halfwords_backward(address_of(block), lava_column_parts_ADDRESS, 9u);
		set_halves32(&object->part_list, address_of(block));
	}
	return block;
}

/* Projects the new lava column, then lava_column_rise. */
void lava_column_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	project_object(&ignored, &ignored_2);
	object_set_handler(current_object, FUNCTION_lava_column_rise);
	lava_column_rise();
}

/* A lava column erupting under a rock: rises (speed_z - 0x6000 a frame) to z 0x570, then stands as
   lava_columns[side]. Removed off the left of the screen, while map_screen_active is set or when another
   column has taken its side; animates its parts, touchable. */
void lava_column_rise(void)
{
	struct object *ignored_object = NULL;
	uint16_t part_list = 0;
	uint32_t depth = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_depth = 0;

	if (current_object->screen_x <= -0x88)
	{
		part_list = (uint16_t)program_halves32(&current_object->part_list);
		free_object_2(part_list);
		delete_current_object();
		return;
	}
	if (game->map_screen_active != 0u || (current_object->lava_column.standing < 0 && game->lava_columns[current_object->lava_column.side] != link_of_object(current_object)))
	{
		part_list = (uint16_t)program_halves32(&current_object->part_list);
		free_object_2(part_list);
		delete_current_object();
		return;
	}
	if (current_object->lava_column.standing >= 0)
	{
		current_object->speed_z -= 0x6000u;
		current_object->z += current_object->speed_z;
	}
	update_screen_position(&ignored, &ignored_3);
	if (current_object->z_int <= 0x570)
	{
		current_object->lava_column.standing = -1;
		game->lava_columns[current_object->lava_column.side] = address_of(current_object);
	}
	animate_all_parts(&ignored_4, &ignored_5);
	add_to_touchable_list(ignored);
	if (current_object->lava_column.standing < 0)
	{
		depth = 0xFFF1u;
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	sprite_depth = (uint16_t)(current_object->screen_y - 0x128u);
	if ((int16_t)sprite_depth <= -0xF)
		sprite_depth = 0xFFF2u;
	queue_sprite_at_depth(&ignored_object, &sprite_depth);
}

/* Projects the tossed lava column, then lava_column_toss. */
void lava_column_toss_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	project_object(&ignored, &ignored_2);
	object_set_handler(current_object, FUNCTION_lava_column_toss);
	lava_column_toss();
}

/* A lava column thrown up from a slot-triggered rock (speed_z -0xE0000, 0x6000 a frame back down),
   animating its parts, touchable, sorted by its floor; removed off the left of the screen. Back at z
   0x660 it frees its part list and lands (lava_column_land). */
void lava_column_toss(void)
{
	struct object *ignored_object = NULL;
	uint16_t part_list = 0;
	uint32_t depth = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if (current_object->screen_x <= -0x88)
	{
		part_list = (uint16_t)program_halves32(&current_object->part_list);
		free_object_2(part_list);
		delete_current_object();
		return;
	}
	current_object->speed_z += 0x6000u;
	current_object->z += current_object->speed_z;
	if (current_object->z_int < 0x660)
	{
		update_screen_position(&ignored, &ignored_3);
		animate_all_parts(&ignored_4, &ignored_5);
		add_to_touchable_list(ignored);
		depth = (uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->lava_column.depth_offset);
		queue_sprite_at_depth(&ignored_object, &depth);
		return;
	}
	object_set_handler(current_object, FUNCTION_lava_column_land);
	part_list = (uint16_t)program_halves32(&current_object->part_list);
	free_object_2(part_list);
	lava_column_land();
}

/* Turns the tossed lava column into a lava bubble 0x40 along x from it (base_x 0x40,
   lava_column_become_bubble). */
void lava_column_land(void)
{
	current_object->lava_column.base_x = 0x40;
	lava_column_become_bubble();
}

/* Unused: lava_column_land with base_x 0, the bubble at the column's own x. */
void lava_column_land_in_place(void)
{
	current_object->lava_column.base_x = 0;
	lava_column_become_bubble();
}

/* Turns the landed lava column into a lava bubble: base_x += x_int, base_y = y_int, z 0x540, palette
   0xD000, bubble_animation, handler bubble_near_parent_update. */
void lava_column_become_bubble(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	current_object->lava_column.base_x += current_object->x_int;
	current_object->lava_column.base_y = current_object->y_int;
	current_object->z = 0x5400000;
	current_object->sprite_flags = 0x1004u;
	current_object->sprite_palette = 0xD000u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	object_set_handler(current_object, FUNCTION_bubble_near_parent_update);
	current_object->animation_frame = 0u;
	object_set_animation(current_object, bubble_animation_data);
	current_object->animation_timer = 0;
	current_object->animation_speed = 4u;
	project_object(&ignored, &ignored_2);
}

/* Spawns the object that fires the lava rocks' group slots: next_trigger = group_slot_triggers + the
   record's path, handler group_slot_trigger_update; clears group_slots. Hands back spawned 0xFFFFFFFF (0
   when no object was free), count 0 and the object in trigger. */
void spawn_group_slot_trigger(const struct leader_spawn *record, uint32_t *p_spawned, uint32_t *p_count, uint32_t *p_trigger)
{
	uint32_t count = *p_count;
	uint32_t fill_word = 0, slot_cursor = 0;

	{
		struct object unwritten;
		struct object *made_trigger = &unwritten;
		allocate_object_outside_loop(p_spawned, &made_trigger);
		if (made_trigger != &unwritten)
			*p_trigger = address_of(made_trigger);
	}
	if (*p_spawned == 0u)
	{
		return;
	}
	OBJECT(*p_trigger)->group_slot_trigger.next_trigger = record->path + group_slot_triggers_ADDRESS;
	object_set_handler(OBJECT(*p_trigger), FUNCTION_group_slot_trigger_update);
	OBJECT(*p_trigger)->flags = 0u;
	slot_cursor = group_slots_ADDRESS;
	count = 0x20u;
	fill_word = 0u;
	do
	{
		mem_write32(slot_cursor, fill_word);
		slot_cursor += 4u;
		count--;
	} while (count != 0u);
	*p_spawned = 0xFFFFFFFFu;
	*p_count = count;
}

/* Steps through group_slot_triggers (scroll position, slot, value): once scroll_position reaches the
   entry and group_slots[slot] is taken (not 0) it becomes the value | 0x8000, which makes that row of
   lava rocks erupt after the delay, and the next entry follows. Slot 0x8000 sets goal_unlocked; any
   negative slot removes the object. */
void group_slot_trigger_update(void)
{
	uint32_t slot = 0;
	const struct group_slot_trigger_record *cursor = NULL;
	uint16_t trigger_scroll = 0;

	cursor = object_group_slot_trigger_next_trigger(current_object);
	trigger_scroll = cursor->position;
	if (game->scroll_position < trigger_scroll)
		return;
	if (cursor->slot >= 0)
	{
		slot = (uint16_t)cursor->slot;
		if (game->group_slots[slot] != 0u)
		{
			game->group_slots[slot] = cursor->delay;
			game->group_slots[slot] |= 0x8000u;
			current_object->group_slot_trigger.next_trigger_low = address_of(&cursor->delay) + 2u;
		}
		return;
	}
	if ((uint16_t)cursor->slot == 0x8000u)
		game->goal_unlocked = 0xFFu;
	delete_current_object();
}
