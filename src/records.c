/**
 *    Name:        records.c
 *    Description: the records of the game's data: what each member is, and where the data files have it
 *    Version:     0.1.0
 *    Created:     26-12-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 *
 *    The loader (runtime/src/tables.c) makes the structures of ram.h by these; the game's C only sees the structures.
 *    A record that has plain numbers alone, and one after another as the structure has them, needs no kind.
 */
#include <stddef.h>
#include "game.h"
#include "records.h"

#define VALUE(type, from, member) { offsetof(struct type, member), from, sizeof(((struct type *)0)->member), MEMBER_VALUE, NULL, NULL, sizeof(((struct type *)0)->member), 0u }
/* an array of them */
#define VALUES(type, from, member) \
	{ offsetof(struct type, member), from, sizeof(((struct type *)0)->member), MEMBER_VALUE, NULL, NULL, sizeof(((struct type *)0)->member[0]), 0u }
#define FUNCTION(type, from, member) { offsetof(struct type, member), from, 4u, MEMBER_FUNCTION, NULL, NULL, 0u, 0u }
#define LINK(type, from, member, kind) { offsetof(struct type, member), from, 4u, MEMBER_LINK, kind, NULL, 0u, 0u }
#define PLACE(type, from, member, table, kind) { offsetof(struct type, member), from, 2u, MEMBER_PLACE, kind, table, 0u, 0u }
#define NUMBER(type, from, member, unit) \
	{ offsetof(struct type, member), from, sizeof(((struct type *)0)->member), MEMBER_NUMBER, NULL, NULL, unit, 0u }
/* the file has them counting from 'first' */
#define NUMBER_FROM(type, from, member, first, unit) \
	{ offsetof(struct type, member), from, sizeof(((struct type *)0)->member), MEMBER_NUMBER, NULL, NULL, unit, first }
#define OWN_PLACE(type, from, member, kind) { offsetof(struct type, member), from, 2u, MEMBER_PLACE, kind, NULL, 0u, 0u }
/* how many numbers of 16 bits the link at 'from' leads to, up to where the one 'next' bytes on does */
#define LENGTH(type, from, member, next) { offsetof(struct type, member), from, 4u, MEMBER_LENGTH, NULL, NULL, 2u, next }
#define PART(type, from, member, kind) { offsetof(struct type, member), from, 0u, MEMBER_PART, kind, NULL, 0u, 0u }
#define AFTER(type, member, kind) { offsetof(struct type, member), 0u, 0u, MEMBER_AFTER, kind, NULL, 0u, 0u }
/* the same, as many as this record's first number says */
#define COUNTED(type, member, kind) { offsetof(struct type, member), 0u, 0u, MEMBER_AFTER, kind, NULL, 1u, 0u }
/* numbers of one size one after another, as the structure has them */
#define SAME(type, from, first, bytes) \
	{ offsetof(struct type, first), from, bytes, MEMBER_VALUE, NULL, NULL, sizeof(((struct type *)0)->first), 0u }
/* records in the structure itself, as many as this one's first number says, or up to the one it says */
#define ROWS(type, from, member, kind) \
	{ offsetof(struct type, member), from, sizeof(((struct type *)0)->member), MEMBER_ROWS, kind, NULL, 0u, 0u }
#define ROWS_UP_TO(type, from, member, kind) \
	{ offsetof(struct type, member), from, sizeof(((struct type *)0)->member), MEMBER_ROWS, kind, NULL, 0u, 1u }

/* The kind of the records of a structure: 'bytes' in the file each, their members as name##_members says */
#define LAYOUT_OF(name, type, bytes, end) \
	const record_layout name##_layout = \
		{ bytes, sizeof(struct type), name##_members, sizeof name##_members / sizeof name##_members[0], end, NULL, 0u }
#define LAYOUT(name, bytes) LAYOUT_OF(name, name, bytes, LIST_TO_NEXT_TABLE)
#define LIST_LAYOUT(name, bytes) LAYOUT_OF(name, name, bytes, LIST_TO_FFFF)

/* ---- the records of halves and bytes ---- */
static const record_member sprite_part_members[] =
{
	SAME(sprite_part, 0u, frame, 4u),
	SAME(sprite_part, 4u, dx, 2u),
	VALUE(sprite_part, 6u, palette),
};
static LAYOUT(sprite_part, 8u);

static const record_member sprite_part_list_members[] =
{
	VALUE(sprite_part_list, 0u, count),
	ROWS(sprite_part_list, 2, parts, &sprite_part_layout),
};
LAYOUT(sprite_part_list, 2u);

static const record_member string_record_members[] =
{
	SAME(string_record, 0u, x, 8u),
	AFTER(string_record, string, &bytes_layout),
};
LAYOUT(string_record, 8u);

static const record_member hitbox_size_and_offset_members[] =
{
	SAME(hitbox_size_and_offset, 0u, size_x, 4u),
	SAME(hitbox_size_and_offset, 4u, offset_x, 2u),
};
LAYOUT(hitbox_size_and_offset, 6u);

static const record_member door_roller_spawn_members[] =
{
	SAME(door_roller_spawn, 0u, x, 4u),
	VALUE(door_roller_spawn, 4u, first_frame),
};
LAYOUT(door_roller_spawn, 6u);

static const record_member group_leader_hold_record_members[] =
{
	SAME(group_leader_hold_record, 0u, leader, 2u),
	SAME(group_leader_hold_record, 2u, coordinate, 6u),
};
LAYOUT(group_leader_hold_record, 8u);

static const record_member biting_head_bite_step_members[] =
{
	VALUE(biting_head_bite_step, 0u, jaw_frame),
	VALUE(biting_head_bite_step, 2u, hold),
};
LAYOUT(biting_head_bite_step, 4u);

static const record_member default_ranking_record_members[] =
{
	SAME(default_ranking_record, 0u, rings, 4u),
	SAME(default_ranking_record, 4u, first_letter, 4u),
};
LAYOUT(default_ranking_record, 8u);

static const record_member stage_goal_members[] =
{
	SAME(stage_goal, 0u, position, 6u),
	VALUE(stage_goal, 6u, exit_path),
	SAME(stage_goal, 8u, line_min, 4u),
};
LAYOUT(stage_goal, 12u);

static const record_member stage_event_members[] =
{
	VALUE(stage_event, 0u, position),
	VALUE(stage_event, 2u, next_game_mode),
};
LIST_LAYOUT(stage_event, 4u);

static const record_member restart_point_members[] =
{
	VALUE(restart_point, 0u, until),
	SAME(restart_point, 2u, kind, 2u),
	SAME(restart_point, 4u, x, 4u),
};
static LAYOUT(restart_point, 8u);

/* ---- what the stages spawn ---- */

static const record_member object_type_record_members[] =
{
	VALUE(object_type_record, 0u, part_count),
	FUNCTION(object_type_record, 4u, handler),
};
LAYOUT(object_type_record, 8u);

/* an animation whose steps move the object: a frame_animation with room for its steps (moving_steps) */
struct moving_animation
{
	int16_t last_frame;
	struct animation_step steps[24];
};

static const record_member animation_step_members[] =
{
	SAME(animation_step, 0u, frame, 2u),
	SAME(animation_step, 2u, dx, 2u),
};
static LAYOUT_OF(animation_step, animation_step, 4u, LIST_TO_NEXT_TABLE);

static const record_member moving_animation_members[] =
{
	VALUE(moving_animation, 0u, last_frame),
	ROWS_UP_TO(moving_animation, 2, steps, &animation_step_layout),
};
LAYOUT(moving_animation, 2u);

static const record_member handler_spawn_record_members[] =
{
	VALUE(handler_spawn_record, 0u, position),
	VALUE(handler_spawn_record, 2u, x),
	VALUE(handler_spawn_record, 4u, y),
	VALUE(handler_spawn_record, 6u, handler_arg),
	FUNCTION(handler_spawn_record, 8u, handler),
};
LIST_LAYOUT(handler_spawn_record, 12u);

static const record_member stage_object_template_members[] =
{
	VALUE(stage_object_template, 0u, sprite_flags),
	VALUE(stage_object_template, 2u, sprite_frame),
	VALUE(stage_object_template, 4u, sprite_palette),
	VALUE(stage_object_template, 6u, hitbox_size_x),
	VALUE(stage_object_template, 8u, hover_height),
	VALUE(stage_object_template, 10u, animation_speed),
	VALUE(stage_object_template, 11u, animation_timer),
	VALUE(stage_object_template, 12u, animation_frame),
	VALUE(stage_object_template, 13u, kind),
	LINK(stage_object_template, 14u, animation, &halves_layout),
	FUNCTION(stage_object_template, 18u, handler),
	VALUE(stage_object_template, 22u, sprite_offset_x),
	VALUE(stage_object_template, 23u, sprite_offset_y),
	VALUE(stage_object_template, 24u, hitbox_height),
};
LAYOUT(stage_object_template, 26u);

static const record_member ring_row_members[] =
{
	VALUE(ring_row, 0u, position),
	NUMBER(ring_row, 2u, ring_template, 26u),
	VALUE(ring_row, 4u, ring_count),
	VALUE(ring_row, 6u, x),
	VALUE(ring_row, 8u, y),
	VALUE(ring_row, 10u, dx),
	VALUE(ring_row, 11u, dy),
};
LIST_LAYOUT(ring_row, 12u);

#define SPRITE(type) \
	VALUE(type, 0u, sprite.flags), \
	VALUE(type, 2u, sprite.frame), \
	VALUE(type, 4u, sprite.palette), \
	LINK(type, 2u, sprite.part_list, &sprite_part_list_layout)

#define STAGE_OBJECT(animation_kind) \
	SPRITE(stage_object_record), \
	FUNCTION(stage_object_record, 6u, handler), \
	LINK(stage_object_record, 10u, animation, animation_kind), \
	VALUE(stage_object_record, 14u, hitbox_size_x), \
	VALUE(stage_object_record, 16u, hitbox_size_y), \
	VALUE(stage_object_record, 18u, sprite_offset_x), \
	VALUE(stage_object_record, 19u, sprite_offset_y), \
	VALUE(stage_object_record, 20u, depth_offset)

static const record_member still_object_members[] = { STAGE_OBJECT(&halves_layout) };
static LAYOUT_OF(still_object, stage_object_record, 22u, LIST_TO_NEXT_TABLE);

/* a crumbling floor's animation shakes it */
static const record_member shaking_object_members[] = { STAGE_OBJECT(&moving_animation_layout) };
static LAYOUT_OF(shaking_object, stage_object_record, 22u, LIST_TO_NEXT_TABLE);

/* which of the two a stage object is, by its handler */
static const record_layout *stage_object_variant(const uint8_t *record)
{
	return records_function_at(record + 6) == crumbling_floor_update ? &shaking_object_layout : &still_object_layout;
}
const record_layout stage_object_record_layout = { 22u, sizeof(struct stage_object_record), NULL, 0u, LIST_TO_NEXT_TABLE, stage_object_variant, 0u };

static const record_member bridge_plank_record_members[] =
{
	SPRITE(bridge_plank_record),
	FUNCTION(bridge_plank_record, 6u, handler),
	LINK(bridge_plank_record, 10u, animation, &halves_layout),
	LINK(bridge_plank_record, 14u, odd_member_animation, &halves_layout),
	VALUE(bridge_plank_record, 18u, hitbox_size_x),
	VALUE(bridge_plank_record, 20u, hitbox_size_y),
	VALUE(bridge_plank_record, 22u, depth_offset),
};
LAYOUT(bridge_plank_record, 24u);

/* a floor block's, by which the file says one */
#define FLOOR_BLOCK_BYTES 22u

#define SPAWN_HEAD \
	VALUE(group_spawn_record, 0u, position), \
	VALUE(group_spawn_record, 2u, kind)
#define SPAWN_ROW \
	SPAWN_HEAD, \
	VALUE(group_spawn_record, 3u, row.leader), \
	VALUE(group_spawn_record, 4u, row.takes_slot), \
	NUMBER(group_spawn_record, 6u, row.floor_block, FLOOR_BLOCK_BYTES), \
	VALUE(group_spawn_record, 10u, row.member_count), \
	VALUE(group_spawn_record, 12u, row.step_x), \
	VALUE(group_spawn_record, 14u, row.step_y), \
	VALUE(group_spawn_record, 16u, row.direction), \
	VALUE(group_spawn_record, 18u, row.member_x), \
	VALUE(group_spawn_record, 20u, row.member_y)
#define SPAWN_LEADER \
	SPAWN_HEAD, \
	VALUE(group_spawn_record, 3u, leader.leader), \
	VALUE(group_spawn_record, 4u, leader.x), \
	VALUE(group_spawn_record, 6u, leader.y), \
	VALUE(group_spawn_record, 8u, leader.z), \
	VALUE(group_spawn_record, 10u, leader.direction)

static const record_member group_row_members[] =
{
	SPAWN_ROW,
	PLACE(group_spawn_record, 22u, row.member, "stage_object_records", &stage_object_record_layout),
};
static LAYOUT_OF(group_row, group_spawn_record, 24u, LIST_TO_NEXT_TABLE);

static const record_member bridge_row_members[] =
{
	SPAWN_ROW,
	NUMBER(group_spawn_record, 22u, row.plank, 24u),
};
static LAYOUT_OF(bridge_row, group_spawn_record, 24u, LIST_TO_NEXT_TABLE);

static const record_member path_leader_members[] =
{
	SPAWN_LEADER,
	PLACE(group_spawn_record, 12u, leader.path, "group_leader_data", &halves_layout),
};
static LAYOUT_OF(path_leader, group_spawn_record, 14u, LIST_TO_NEXT_TABLE);

static const record_member trigger_leader_members[] =
{
	SPAWN_LEADER,
	PLACE(group_spawn_record, 12u, leader.triggers, "group_slot_triggers", &halves_layout),
};
static LAYOUT_OF(trigger_leader, group_spawn_record, 14u, LIST_TO_NEXT_TABLE);

static const record_member ice_leader_members[] =
{
	SPAWN_HEAD,
	VALUE(group_spawn_record, 3u, ice_leader.leader),
	VALUE(group_spawn_record, 4u, ice_leader.end_position),
	VALUE(group_spawn_record, 6u, ice_leader.reference_x),
	VALUE(group_spawn_record, 8u, ice_leader.x),
	VALUE(group_spawn_record, 10u, ice_leader.y),
	VALUE(group_spawn_record, 12u, ice_leader.z),
};
static LAYOUT_OF(ice_leader, group_spawn_record, 14u, LIST_TO_NEXT_TABLE);

/* (the kind is a record's third byte) */
static const record_layout *group_spawn_variant(const uint8_t *record)
{
	switch (record[2])
	{
	case GROUP_SPAWN_ROW:
	case GROUP_SPAWN_ROW_STEPPED:
	case GROUP_SPAWN_ROW_SILENT:
		return &group_row_layout;
	case GROUP_SPAWN_SLOT_TRIGGER:
		return &trigger_leader_layout;
	case GROUP_SPAWN_ICE_LEADER:
		return &ice_leader_layout;
	default:
		return &path_leader_layout;
	}
}
const record_layout group_spawn_record_layout = { 24u, sizeof(struct group_spawn_record), NULL, 0u, LIST_TO_FFFF, group_spawn_variant, 0u };

/* What a bridge's spawn record has, by its kind. */
static const record_layout *bridge_spawn_variant(const uint8_t *record)
{
	switch (record[2])
	{
	case BRIDGE_SPAWN_FREE_BRIDGE:
	case BRIDGE_SPAWN_BRIDGE_0:
	case BRIDGE_SPAWN_BRIDGE_1:
		return &bridge_row_layout;
	default:
		return &path_leader_layout;
	}
}
const record_layout bridge_spawn_record_layout = { 24u, sizeof(struct group_spawn_record), NULL, 0u, LIST_TO_FFFF, bridge_spawn_variant, 0u };

/* ---- signs, scenery and walls ---- */

static const record_member back_zone_record_members[] =
{
	VALUE(back_zone_record, 0u, limit),
	FUNCTION(back_zone_record, 2u, handler),
};
LAYOUT(back_zone_record, 6u);

static const record_member sign_kind_members[] =
{
	VALUE(sign_kind, 0u, z),
	VALUE(sign_kind, 2u, sprite_frame),
	VALUE(sign_kind, 4u, duration),
	PLACE(sign_kind, 6u, palette_list, "sign_palette_lists", &halves_layout),
	FUNCTION(sign_kind, 8u, handler),
};
LAYOUT(sign_kind, 12u);

static const record_member screen_sign_kind_members[] =
{
	VALUE(screen_sign_kind, 0u, sprite_frame),
	VALUE(screen_sign_kind, 2u, duration),
	PLACE(screen_sign_kind, 4u, palette_list, "sign_palette_lists", &halves_layout),
};
LAYOUT(screen_sign_kind, 6u);

static const record_member scenery_kind_record_members[] =
{
	SPRITE(scenery_kind_record),
	VALUE(scenery_kind_record, 6u, depth_offset),
	FUNCTION(scenery_kind_record, 8u, handler),
};
LAYOUT(scenery_kind_record, 12u);

static const record_member wall_kind_members[] =
{
	VALUE(wall_kind, 0u, hitbox_offset_x),
	VALUE(wall_kind, 1u, hitbox_offset_y),
	VALUE(wall_kind, 2u, sprite_offset_x),
	VALUE(wall_kind, 3u, sprite_offset_y),
	VALUE(wall_kind, 4u, direction),
	VALUE(wall_kind, 6u, size_x),
	VALUE(wall_kind, 8u, size_y),
	VALUE(wall_kind, 10u, palette),
	VALUE(wall_kind, 12u, part_step_x),
	VALUE(wall_kind, 13u, part_step_y),
	VALUE(wall_kind, 14u, part_sprite),
	VALUE(wall_kind, 16u, second_offset_x),
	VALUE(wall_kind, 17u, second_offset_y),
	VALUE(wall_kind, 18u, second_sprite),
};
LAYOUT(wall_kind, 20u);

static const record_member wall_spawn_members[] =
{
	VALUE(wall_spawn, 0u, position),
	VALUE(wall_spawn, 2u, end_position),
	VALUE(wall_spawn, 4u, x),
	VALUE(wall_spawn, 6u, y),
	VALUE(wall_spawn, 8u, z),
	NUMBER(wall_spawn, 10u, kind, 20u),
	VALUE(wall_spawn, 12u, part_count),
	VALUE(wall_spawn, 13u, depth_from_next),
};
LIST_LAYOUT(wall_spawn, 14u);

/* ---- the objects of the stages ---- */

static const record_member metal_wall_parts_members[] =
{
	LINK(metal_wall_parts, 0u, sprites[0], &halves_layout),
	LINK(metal_wall_parts, 4u, sprites[1], &halves_layout),
	LINK(metal_wall_parts, 8u, sprites[2], &halves_layout),
	LINK(metal_wall_parts, 12u, offsets[0], &bytes_layout),
	LINK(metal_wall_parts, 16u, offsets[1], &bytes_layout),
	LINK(metal_wall_parts, 20u, offsets[2], &bytes_layout),
};
LAYOUT(metal_wall_parts, 24u);

static const record_member speech_command_members[] =
{
	SAME(eggman_speech_step, 0u, delay, 4u),
};
static LAYOUT_OF(speech_command, eggman_speech_step, 4u, LIST_TO_NEXT_TABLE);

static const record_member speech_sound_members[] =
{
	SAME(eggman_speech_step, 0u, delay, 6u),
};
static LAYOUT_OF(speech_sound, eggman_speech_step, 6u, LIST_TO_NEXT_TABLE);

static const record_member speech_message_members[] =
{
	SAME(eggman_speech_step, 0u, delay, 12u),
};
static LAYOUT_OF(speech_message, eggman_speech_step, 12u, LIST_TO_NEXT_TABLE);

/* (its command says how many arguments a step has) */
static const record_layout *eggman_speech_variant(const uint8_t *record)
{
	const uint16_t command = records_number_at(record + 2, 2u);

	return command == SPEECH_SOUND ? &speech_sound_layout : command == SPEECH_MESSAGE ? &speech_message_layout : &speech_command_layout;
}
const record_layout eggman_speech_step_layout = { 12u, sizeof(struct eggman_speech_step), NULL, 0u, LIST_TO_NEXT_TABLE, eggman_speech_variant, 0u };

static const record_member stage_03_floor_block_shape_members[] =
{
	SAME(stage_03_floor_block_shape, 0u, sprite_offset_x, 2u),
	VALUE(stage_03_floor_block_shape, 2u, depth_offset),
	AFTER(stage_03_floor_block_shape, animation, &halves_layout),
};
LAYOUT(stage_03_floor_block_shape, 4u);

static const record_member stage_03_floor_block_kind_members[] =
{
	PLACE(stage_03_floor_block_kind, 0u, shape, "stage_03_floor_block_kinds", &stage_03_floor_block_shape_layout),
	VALUE(stage_03_floor_block_kind, 2u, fall_flag),
};
LAYOUT(stage_03_floor_block_kind, 4u);

static const record_member rock_debris_piece_members[] =
{
	SAME(rock_debris_piece, 0u, sprite_flags, 10u),
	PLACE(rock_debris_piece, 10u, animation, "rock_debris_animations", &halves_layout),
};
LAYOUT(rock_debris_piece, 12u);

static const record_member ram_target_piece_members[] =
{
	SAME(rock_debris_piece, 0u, sprite_flags, 10u),
	PLACE(rock_debris_piece, 10u, animation, "ram_target_debris_animations", &halves_layout),
};
LAYOUT_OF(ram_target_piece, rock_debris_piece, 12u, LIST_TO_NEXT_TABLE);

static const record_member spiked_roller_layout_members[] =
{
	SAME(spiked_roller_layout, 0u, step_x, 2u),
	SAME(spiked_roller_layout, 2u, part.sprite_flags, 8u),
	VALUE(spiked_roller_layout, 10u, part.flags),
	SAME(spiked_roller_layout, 14u, part.hitbox_offset_x, 2u),
};
LAYOUT(spiked_roller_layout, 16u);

static const record_member spiked_roller_kind_members[] =
{
	VALUE(spiked_roller_kind, 0u, part_count),
	PLACE(spiked_roller_kind, 1u, layout, "spiked_roller_layouts", &spiked_roller_layout_layout),
	VALUE(spiked_roller_kind, 3u, first_state),
	VALUE(spiked_roller_kind, 5u, back_zone),
	AFTER(spiked_roller_kind, path, &halves_layout),
};
LAYOUT(spiked_roller_kind, 7u);

static const record_member ram_target_damage_step_members[] =
{
	VALUE(ram_target_damage_step, 0u, hits),
	PLACE(ram_target_damage_step, 2u, animation, "ram_target_damage_script", &halves_layout),
};
LAYOUT(ram_target_damage_step, 4u);

static const record_member machine_fireball_spawn_members[] =
{
	SAME(machine_fireball_spawn, 0u, x, 10u),
	FUNCTION(machine_fireball_spawn, 10u, next_handler),
};
LAYOUT(machine_fireball_spawn, 14u);

static const record_member machine_fireball_list_members[] =
{
	VALUE(machine_fireball_list, 0u, count),
	AFTER(machine_fireball_list, spawns, &machine_fireball_spawn_layout),
};
LAYOUT(machine_fireball_list, 2u);

static const record_member object_pair_template_members[] =
{
	FUNCTION(object_pair_template, 0u, handler),
	LINK(object_pair_template, 4u, animation, &moving_animation_layout),
	SAME(object_pair_template, 8u, sprite_offset_x, 3u),
	SAME(object_pair_template, 12u, base_hitbox_size_x, 4u),
	SAME(object_pair_template, 16u, base_hitbox_offset_x, 2u),
	FUNCTION(object_pair_template, 18u, base_handler),
	LINK(object_pair_template, 22u, base_animation, &moving_animation_layout),
};
LAYOUT(object_pair_template, 26u);

static const record_member door_fragment_members[] =
{
	PLACE(door_fragment, 8u, animation, "rock_debris_animations", &halves_layout),
};
LAYOUT(door_fragment, 10u);

static const record_member fireball_type_members[] =
{
	SAME(fireball_type, 0u, sprite_flags, 10u),
	SAME(fireball_type, 10u, sprite_offset_x, 4u),
	PLACE(fireball_type, 14u, animation, "blank_fireball_animation", &halves_layout),
};
LAYOUT(fireball_type, 16u);

static const record_member fireball_shot_members[] =
{
	SAME(fireball_shot, 0u, position, 10u),
	PLACE(fireball_shot, 10u, type, "fireball_types", &fireball_type_layout),
};
LAYOUT(fireball_shot, 12u);

static const record_member fireball_emitter_list_members[] =
{
	SAME(fireball_emitter_list, 0u, x, 6u),
	AFTER(fireball_emitter_list, shots, &fireball_shot_layout),
};
LAYOUT(fireball_emitter_list, 6u);

static const record_member biting_head_path_start_members[] =
{
	SAME(biting_head_path_start, 0u, x, 4u),
	AFTER(biting_head_path_start, path, &halves_layout),
};
LAYOUT(biting_head_path_start, 4u);

static const record_member fire_front_path_start_members[] =
{
	SAME(fire_front_path_start, 0u, x, 8u),
	AFTER(fire_front_path_start, path, &halves_layout),
};
LAYOUT(fire_front_path_start, 8u);

static const record_member rising_saw_path_start_members[] =
{
	SAME(rising_saw_path_start, 0u, x, 6u),
	AFTER(rising_saw_path_start, path, &halves_layout),
};
LAYOUT(rising_saw_path_start, 6u);

static const record_member brick_look_members[] =
{
	VALUE(brick_look, 0u, palette),
	AFTER(brick_look, animation, &halves_layout),
};
LAYOUT(brick_look, 2u);

static const record_member brick_wall_brick_members[] =
{
	SAME(brick_wall_brick, 0u, sprite_flags, 10u),
	PLACE(brick_wall_brick, 10u, look, "brick_animations", &brick_look_layout),
};
LAYOUT(brick_wall_brick, 12u);

static const record_member grate_debris_piece_members[] =
{
	SAME(grate_debris_piece, 0u, dx, 8u),
	PLACE(grate_debris_piece, 8u, animation, "grate_step_debris_animations", &halves_layout),
};
LAYOUT(grate_debris_piece, 10u);

static const record_member grate_step_debris_list_members[] =
{
	VALUE(grate_step_debris_list, 0u, count),
	AFTER(grate_step_debris_list, pieces, &grate_debris_piece_layout),
};
LAYOUT(grate_step_debris_list, 2u);

static const record_member burning_boulder_record_members[] =
{
	SAME(burning_boulder_record, 0u, x, 4u),
	LINK(burning_boulder_record, 4u, path, &halves_layout),
};
LAYOUT(burning_boulder_record, 8u);

static const record_member burning_boulder_flame_offset_members[] =
{
	SAME(burning_boulder_flame_offset, 0u, dx, 4u),
	PLACE(burning_boulder_flame_offset, 4u, animation, "burning_boulder_flame_animations", &halves_layout),
};
LAYOUT(burning_boulder_flame_offset, 6u);

static const record_member scene_carrier_record_members[] =
{
	SAME(scene_carrier_record, 0u, x, 6u),
	SAME(scene_carrier_record, 6u, speed_x, 12u),
	VALUE(scene_carrier_record, 18u, end_position),
};
LAYOUT(scene_carrier_record, 20u);

static const record_member icicle_dropper_record_members[] =
{
	SAME(icicle_dropper_record, 0u, x, 10u),
	PLACE(icicle_dropper_record, 10u, path, "icicle_dropper_scripts", &halves_layout),
};
LAYOUT(icicle_dropper_record, 12u);

static const record_member sink_swirl_effect_members[] =
{
	VALUE(sink_swirl_effect, 0u, depth_offset),
	LINK(sink_swirl_effect, 2u, streak_animation, &halves_layout),
	LINK(sink_swirl_effect, 6u, puff_animation, &halves_layout),
};
LAYOUT(sink_swirl_effect, 10u);

static const record_member tornado_start_record_members[] =
{
	SAME(tornado_start_record, 0u, x, 4u),
	PLACE(tornado_start_record, 4u, hazards, "tornado_hazard_lists", &halves_layout),
	PLACE(tornado_start_record, 6u, whirlwinds, "tornado_whirlwind_lists", &halves_layout),
	AFTER(tornado_start_record, path, &halves_layout),
};
LAYOUT(tornado_start_record, 8u);

static const record_member river_raft_entry_members[] =
{
	SAME(river_raft_entry, 0u, distance, 4u),
	NUMBER(river_raft_entry, 4u, floor_block, FLOOR_BLOCK_BYTES),
};
static LAYOUT(river_raft_entry, 8u);

static const record_member river_raft_spawner_record_members[] =
{
	SAME(river_raft_spawner_record, 0u, x, 8u),
	AFTER(river_raft_spawner_record, rafts, &river_raft_entry_layout),
};
LAYOUT(river_raft_spawner_record, 8u);

static const record_member geyser_front_record_members[] =
{
	SAME(geyser_front_record, 0u, start_z, 4u),
	PLACE(geyser_front_record, 4u, geysers, "geyser_lists", &halves_layout),
	AFTER(geyser_front_record, path, &halves_layout),
};
LAYOUT(geyser_front_record, 6u);

static const record_member geyser_line_start_members[] =
{
	SAME(geyser_line_start, 0u, x, 6u),
	PLACE(geyser_line_start, 6u, path, "geyser_line_scripts", &halves_layout),
};
LAYOUT(geyser_line_start, 8u);

static const record_member falling_rock_members[] =
{
	SAME(falling_rock, 0u, x, 10u),
	LINK(falling_rock, 10u, animation, &halves_layout),
};
LAYOUT(falling_rock, 14u);

static const record_member stage_06_lightning_strike_members[] =
{
	SAME(stage_06_lightning_strike, 0u, strike_time, 6u),
	LINK(stage_06_lightning_strike, 6u, animation, &halves_layout),
};
LAYOUT(stage_06_lightning_strike, 10u);

/* ---- the players ---- */

static const record_member attack_jump_animation_members[] =
{
	SAME(attack_jump_animation, 0u, first.flags, 4u),
	AFTER(attack_jump_animation, rest, &halves_layout),
};
LAYOUT(attack_jump_animation, 4u);

static const record_member edge_hang_animations_members[] =
{
	PART(edge_hang_animations, 0, hang, &halves_layout),
	PART(edge_hang_animations, 22, climb_back, &halves_layout),
	PART(edge_hang_animations, 34, slip_effect, &halves_layout),
	SAME(edge_hang_animations, 54u, hold_frame, 6u),
	PART(edge_hang_animations, 58, slip_pieces, &halves_layout),
};
LAYOUT(edge_hang_animations, 58u);

static const record_member teeter_record_members[] =
{
	VALUE(teeter_record, 0u, first_frame),
	PART(teeter_record, 2, teeter, &halves_layout),
	PART(teeter_record, 30, fall, &moving_animation_layout),
};
LAYOUT(teeter_record, 2u);

static const record_member teeter_sides_members[] =
{
	PLACE(teeter_sides, 0u, sides[0], "teetering_animations", &teeter_record_layout),
	PLACE(teeter_sides, 2u, sides[1], "teetering_animations", &teeter_record_layout),
};
LAYOUT(teeter_sides, 4u);

static const record_member player_bounce_record_members[] =
{
	SAME(player_bounce_record, 0u, direction, 4u),
	OWN_PLACE(player_bounce_record, 4u, animation, &halves_layout),
};
LAYOUT(player_bounce_record, 6u);

static const record_member knocked_out_entry_members[] =
{
	VALUE(knocked_out_entry, 0u, sprite_flags),
	OWN_PLACE(knocked_out_entry, 2u, animation, &halves_layout),
};
LAYOUT(knocked_out_entry, 4u);

static const record_member stage_restart_list_members[] =
{
	SAME(stage_restart_list, -6, start.spacing_shift, 6u),
	PART(stage_restart_list, 0, points, &restart_point_layout),
};
LAYOUT(stage_restart_list, 8u);

/* ---- animations of lists of parts ---- */

static const record_member part_list_step_members[] =
{
	OWN_PLACE(part_list_step, 0u, list, &sprite_part_list_layout),
};
static LAYOUT_OF(part_list_step, part_list_step, 2u, LIST_TO_NEXT_TABLE);

static const record_member part_list_animation_members[] =
{
	VALUE(part_list_animation, 0u, last_frame),
	AFTER(part_list_animation, steps, &part_list_step_layout),
};
LAYOUT(part_list_animation, 2u);

/* ---- the floors ---- */

static const record_member floor_block_members[] =
{
	SAME(floor_block, 0u, x_min, 16u),
	VALUE(floor_block, 16u, height),
	SAME(floor_block, 18u, type_index, 4u),
};
LAYOUT(floor_block, 22u);

static const record_member floor_block_list_members[] =
{
	VALUE(floor_block_list, 0u, count),
	AFTER(floor_block_list, blocks, &floor_block_layout),    /* (those of some objects are after the counted ones) */
};
LAYOUT(floor_block_list, 2u);

static const record_member floor_outline_list_members[] =
{
	VALUE(floor_outline_list, 0u, count),
	AFTER(floor_outline_list, outlines, &halves_layout),
};
LAYOUT(floor_outline_list, 2u);

static const record_member floor_slope_members[] =
{
	VALUE(floor_slope, 0u, flags),
	VALUE(floor_slope, 2u, factor),
	PLACE(floor_slope, 6u, directions, "slope_speed_direction_pairs", &halves_layout),
};
LAYOUT(floor_slope, 8u);

/* a type's attribute: by the type a number of its own, or how far into this table its floor's record is */
#define FLOOR_TYPE_LAYOUT(name, first, unit) \
	static const record_member name##_members[] = \
	{ \
		VALUE(floor_block_type, 0u, floor_type), \
		NUMBER_FROM(floor_block_type, 2u, floor_attribute, first, unit), \
	}; \
	static LAYOUT_OF(name, floor_block_type, 4u, LIST_TO_NEXT_TABLE)

FLOOR_TYPE_LAYOUT(plain_floor_type, 0u, 1u);
FLOOR_TYPE_LAYOUT(climb_wall_type, 160u, 16u);
FLOOR_TYPE_LAYOUT(pushing_floor_type, 280u, 4u);
FLOOR_TYPE_LAYOUT(slippery_floor_type, 284u, 6u);
FLOOR_TYPE_LAYOUT(liquid_floor_type, 320u, 4u);

/* What a floor type's attribute is, by the type. */
static const record_layout *floor_type_variant(const uint8_t *record)
{
	const uint16_t type = records_number_at(record, 2u);

	switch (type)
	{
	case FLOOR_CLIMB_WALL:
		return &climb_wall_type_layout;
	case FLOOR_PUSHING:
		return &pushing_floor_type_layout;
	case FLOOR_SLIPPERY:
	case FLOOR_MIRROR:
		return &slippery_floor_type_layout;
	case FLOOR_LIQUID:
		return &liquid_floor_type_layout;
	default:
		return &plain_floor_type_layout;
	}
}

const record_layout floor_block_type_layout = { 4u, sizeof(struct floor_block_type), NULL, 0u, LIST_TO_NEXT_TABLE, floor_type_variant, 0u };

static const record_member climb_wall_members[] =
{
	VALUE(climb_wall, 0u, axis),
	SAME(climb_wall, 4u, x_per_rise, 12u),
};
LAYOUT(climb_wall, 16u);

static const record_member stage_link_point_members[] =
{
	NUMBER(stage_link_point, 0u, from_block, FLOOR_BLOCK_BYTES),
	NUMBER(stage_link_point, 2u, to_block, FLOOR_BLOCK_BYTES),
};
LAYOUT(stage_link_point, 4u);

static const record_member ice_floor_members[] =
{
	NUMBER(ice_floor, 0u, floor_block, FLOOR_BLOCK_BYTES),
};
LAYOUT(ice_floor, 4u);

/* ---- the monitor test ---- */

static const record_member crt_test_color_bar_row_members[] =
{
	SAME(crt_test_color_bar_row, 0u, x, 4u),
	VALUE(crt_test_color_bar_row, 4u, first_color),
};
LAYOUT(crt_test_color_bar_row, 5u);

/* ---- the palettes ---- */

static const record_member palette_list_plain_members[] =
{
	LINK(palette_list_entry, 0u, source, &halves_layout),
	LENGTH(palette_list_entry, 0u, count, 8u),
	SAME(palette_list_entry, 4u, palette_offset, 4u),
};
static LAYOUT_OF(palette_list_plain, palette_list_entry, 8u, LIST_TO_NEXT_TABLE);

static const record_member palette_list_repeat_members[] =
{
	LINK(palette_list_entry, 0u, source, &halves_layout),
	LENGTH(palette_list_entry, 0u, count, 8u),
	SAME(palette_list_entry, 4u, palette_offset, 4u),
	LINK(palette_list_entry, 8u, palettes, &halves_layout),
};
static LAYOUT_OF(palette_list_repeat, palette_list_entry, 12u, LIST_TO_NEXT_TABLE);

/* What a palette list's entry has, by how it is copied. */
static const record_layout *palette_list_variant(const uint8_t *record)
{
	const uint16_t copy_mode = records_number_at(record + 6, 2u);

	return copy_mode == PALETTE_REPEAT ? &palette_list_repeat_layout : &palette_list_plain_layout;
}

static const record_layout palette_list_entry_layout = { 8u, sizeof(struct palette_list_entry), NULL, 0u, LIST_TO_NEXT_TABLE, palette_list_variant, 0u };

static const record_member palette_load_list_members[] =
{
	VALUE(palette_load_list, 0u, count),
	COUNTED(palette_load_list, entries, &palette_list_entry_layout),
};
LAYOUT(palette_load_list, 2u);

static const record_member stage_palette_members[] =
{
	LINK(stage_palette, 0u, colours, &halves_layout),
	VALUE(stage_palette, 4u, colour_count),
};
LAYOUT(stage_palette, 8u);

/* ---- the tile sets ---- */

static const record_member layer_script_list_entry_members[] =
{
	LINK(layer_script_list_entry, 0u, script, &bytes_layout),
};
static LAYOUT_OF(layer_script_list_entry, layer_script_list_entry, 4u, LIST_TO_NO_LINK);

static const record_member linked_tile_set_members[] =
{
	LINK(stage_tile_set, 0u, scripts, &layer_script_list_entry_layout),
};
static LAYOUT_OF(linked_tile_set, stage_tile_set, 4u, LIST_TO_NEXT_TABLE);

static const record_member placed_tile_set_members[] =
{
	PLACE(stage_tile_set, 0u, scripts, "blank_tile_set_lists", &layer_script_list_entry_layout),
};
static LAYOUT_OF(placed_tile_set, stage_tile_set, 2u, LIST_TO_NEXT_TABLE);

/* some stages' have links, and the others' how far each is into the blank ones; a stage's map asks for one with a byte */
static const record_layout *stage_tile_set_variant(const uint8_t *record)
{
	return records_link_at(record) ? &linked_tile_set_layout : &placed_tile_set_layout;
}

const record_layout stage_tile_set_layout = { 4u, sizeof(struct stage_tile_set), NULL, 0u, LIST_TO_NEXT_TABLE, stage_tile_set_variant, 0x100u };

static const record_member scroll_skip_values_members[] =
{
	OWN_PLACE(scroll_skip_values, 0u, values, &halves_layout),
};
LAYOUT(scroll_skip_values, 2u);

/* ---- the stages ---- */

static const record_member stage_name_banner_members[] =
{
	SAME(stage_name_banner, 0u, screen_x, 4u),
	AFTER(stage_name_banner, animation, &halves_layout),
};
LAYOUT(stage_name_banner, 4u);

static const record_member layer_blend_record_members[] =
{
	SAME(layer_blend_record, 0u, blend_mask, 2u),
	/* (the file numbers the layers' settings from the text plane's, by twos) */
	NUMBER_FROM(layer_blend_record, 2u, layer, 0x71C0u, 2u),
	VALUE(layer_blend_record, 4u, blend_factor),
};
static LAYOUT_OF(layer_blend_record, layer_blend_record, 6u, LIST_TO_NEXT_TABLE);

static const record_member layer_blend_list_members[] =
{
	VALUE(layer_blend_list, 0u, count),
	AFTER(layer_blend_list, records, &layer_blend_record_layout),
};
LAYOUT(layer_blend_list, 1u);

static const record_member object_start_members[] =
{
	FUNCTION(object_start, 0u, handler),
};
static LAYOUT_OF(object_start, object_start, 4u, LIST_TO_NEXT_TABLE);

static const record_member object_start_list_members[] =
{
	VALUE(object_start_list, 0u, count),
	AFTER(object_start_list, starts, &object_start_layout),
};
LAYOUT(object_start_list, 2u);

static const record_member map_trail_members[] =
{
	VALUE(map_trail, 0u, segment_frames),
	AFTER(map_trail, points, &halves_layout),
};
LAYOUT(map_trail, 2u);

/* ---- the demos ---- */
static const record_member attract_demo_members[] =
{
	SAME(attract_demo, 0u, stage_number, 4u),
	PART(attract_demo, 16, inputs, &bytes_layout),
};
LAYOUT(attract_demo, 16u);
