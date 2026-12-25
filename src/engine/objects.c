/**
 *    Name:        engine/objects.c
 *    Description: the object system: the object list, the free objects and pieces, allocating, linking and deleting objects, spawning them from the stage lists (by type, by handler, in groups led by a leader), and what the stage objects share
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* the object type table in the program's data: each type's part count and handler */

/* object->flags that the shared names do not have */
#define FLAG_DROPS_FLOORS   0x400000u      /* a crumbling floor under it falls at once */
#define LEADER_STARTED      0x1u           /* a group leader's: its script has started */

/* links from this one on name pieces, the ones below it objects */

/* init_object_fields: how much is cleared */
enum object_clearing
{
	CLEAR_OBJECT = 0,
	CLEAR_PIECE = 1,
	CLEAR_SPEEDS = 2
};

/* the size of a spawn record of one object: a group's row takes a whole group_spawn_record */
#define SHORT_RECORD_BYTES 14u

/* a group_spawn_record's kind in object_group_spawns */
enum group_spawn_kind
{
	GROUP_SPAWN_ROW = 0,
	GROUP_SPAWN_LEADER = 1,
	GROUP_SPAWN_ROW_STEPPED = 2,
	GROUP_SPAWN_SLOT_TRIGGER = 3,
	GROUP_SPAWN_ICE_LEADER = 4,
	GROUP_SPAWN_SAND_LEADER = 5,
	GROUP_SPAWN_ROW_SILENT = 6,
	GROUP_SPAWN_WATERFALL = 7,
	GROUP_SPAWN_LEADER_TOO = 8
};

/* and in bridge_spawns, where any other kind is a group leader */
enum bridge_spawn_kind
{
	BRIDGE_SPAWN_FREE_BRIDGE = 0,
	BRIDGE_SPAWN_BRIDGE_0 = 2,
	BRIDGE_SPAWN_BRIDGE_1 = 3
};

enum crumbling_floor_state
{
	CRUMBLING_FLOOR_ARRIVING = 0,
	CRUMBLING_FLOOR_STANDING = 1,
	CRUMBLING_FLOOR_FALLING = 2,
	CRUMBLING_FLOOR_ARRIVING_AGAIN = 3
};

/* Unused: while next_stage_slot_request is set, moves the current object's x, y, z_int,
   previous_floor_z_int and previous_floor_block from this stage's link point to the next one's (-
   stage_link_from_x, _y and _height, + stage_link_to_x, _y and _height), the object side of
   continue_to_next_stage_slot. */
void move_object_to_next_stage_slot(void)
{
	if (game->next_stage_slot_request != 0u)
	{
		current_object->x = (uint32_t)current_object->x - game->stage_link_from_x + game->stage_link_to_x;
		current_object->y = (uint32_t)current_object->y - game->stage_link_from_y + game->stage_link_to_y;
		current_object->previous_floor_z_int = current_object->previous_floor_z_int - game->stage_link_from_height + game->stage_link_to_height;
		current_object->z_int = current_object->z_int - game->stage_link_from_height + game->stage_link_to_height;
		current_object->previous_floor_block = (uint16_t)(current_object->previous_floor_block - game->stage_link_from_block + game->stage_link_to_block);
	}
}

/* Two steps through the random number table: random_position moves on by the number it points at, within
   the table, and the number at the new place is taken. The result is both, the first in the low half. */
uint32_t next_random(void)
{
	uint32_t position = game->random_position, i = 0;
	uint16_t halves[2];

	for (i = 0; i < 2u; i++)
	{
		position = (position + platform_random(position)) & 0x7FFFFu;
		halves[i] = platform_random(position);
	}
	game->random_position = position;
	return halves[0] | (uint32_t)halves[1] << 16;
}

/* Unused: create_child_shadow at the frame's own size, in the floor shadow palette, without touching
   current_player. */
void create_child_shadow_full_size(void)
{
	struct object *shadow = NULL;

	current_object->child = NULL;
	shadow = allocate_piece();
	if (shadow != NULL)
	{
		shadow->sprite_flags = VIDEO_SPRITE_UNZOOMED;
		shadow->sprite_palette = 0x9FFEu;
		shadow->sprite_frame = 0x5D90u;
		shadow->shadow_blink = 0u;
		current_object->child = shadow;
		shadow->parent = current_object;
	}
}

/* Unused: create_child_shadow in the floor shadow palette. */
void create_child_shadow_floor_palette(uint16_t scale)
{
	struct object *shadow = NULL;

	current_object->child = NULL;
	reflection_owner = current_object;
	shadow = allocate_piece();
	if (shadow != NULL)
	{
		shadow->sprite_flags = VIDEO_SPRITE_DRAWN;
		shadow->sprite_palette = 0x9FFEu;
		shadow->sprite_frame = 0x5D90u;
		shadow->sprite_scale = scale;
		shadow->shadow_blink = 0u;
		current_object->child = shadow;
		shadow->parent = current_object;
	}
}

/* Gives the current object a shadow: a piece with the shadow sprite, at scale, whose parent is the object,
   kept as its child (none when no piece is free). */
void create_child_shadow(uint16_t scale)
{
	struct object *shadow = NULL;

	current_object->child = NULL;
	reflection_owner = current_object;
	shadow = allocate_piece();
	if (shadow != NULL)
	{
		shadow->sprite_flags = VIDEO_SPRITE_DRAWN;
		shadow->sprite_palette = 0x87A0u;
		shadow->sprite_frame = 0x5D90u;
		shadow->sprite_scale = scale;
		shadow->shadow_blink = 0u;
		current_object->child = shadow;
		shadow->parent = current_object;
	}
}

/* Places the current object's shadow (its child piece) on its floor, under it, and queues it. For an object
   that was on a platform the shadow takes the platform palette and is drawn every other frame; on the
   skipped frames current_object is left on the shadow. */
void draw_child_shadow(void)
{
	if (current_object->floor_block < 0 || current_object->child == NULL)
		return;
	current_object = object_cursor->child;
	current_object->screen_x = object_cursor->projected_x - game->view_x + object_cursor->sprite_offset_x;
	current_object->screen_y = ((int32_t)((uint32_t)object_cursor->projected_y + object_cursor->floor_z) >> 16) - game->view_y + object_cursor->sprite_offset_y;
	current_object->sprite_palette = 0x9FFEu;
	if ((object_cursor->flags & FLAG_WAS_ON_PLATFORM) != 0u)
	{
		current_object->sprite_palette = 0x87A0u;
		current_object->shadow_blink = ~current_object->shadow_blink;
		if (current_object->shadow_blink != 0u)
			return;
	}
	queue_sprite_at_depth((uint16_t)(current_object->screen_y - 16));
	current_object = object_cursor;
}

/* Unused: 0 when the current object's floor block is one of those near the screen, else all ones (also when
   there are none). */
uint32_t is_floor_block_off_screen(void)
{
	uint16_t floor_block = current_object->floor_block;
	uint32_t i = 0;

	for (i = 0; i < game->nearby_floor_block_count; i++)
	{
		if (game->nearby_floor_blocks[i] == floor_block)
			return 0u;
	}
	return 0xFFFFFFFFu;
}

/* True when the current object is more than 32 outside the screen of 320 x 224. */
bool is_off_screen(void)
{
	return current_object->screen_x < -32 || current_object->screen_x >= 352 || current_object->screen_y < -32 || current_object->screen_y >= 256;
}

/* is_off_screen with margin_x and margin_y in place of 32. */
bool is_off_screen_margin(uint16_t margin_x, uint16_t margin_y)
{
	return 320u + margin_x * 2u <= (uint16_t)(current_object->screen_x + margin_x) || 224u + margin_y * 2u <= (uint16_t)(current_object->screen_y + margin_y);
}

/* True once the current object, having been on screen, is more than 32 outside it; while it is on the
   screen it is marked as seen (no margin until then). */
bool check_left_screen(void)
{
	return check_left_screen_margins(32u, 0u);
}

/* check_left_screen with margin instead of 32 once the object has been on screen (0 before). */
bool check_left_screen_margin(uint16_t margin)
{
	return check_left_screen_margins(margin, 0u);
}

/* check_left_screen with margin once the object has been on screen and unseen_margin before. */
bool check_left_screen_margins(uint16_t margin, uint16_t unseen_margin)
{
	if ((current_object->flags & FLAG_SEEN_ON_SCREEN) == 0u)
		margin = unseen_margin;
	if (320u + margin * 2u <= (uint16_t)(current_object->screen_x + margin) || 224u + margin * 2u <= (uint16_t)(current_object->screen_y + margin))
		return (current_object->flags & FLAG_SEEN_ON_SCREEN) != 0u;
	current_object->flags |= FLAG_SEEN_ON_SCREEN;
	return false;
}

/* allocate_object for code outside run_objects (the spawners the game modes run): it first reloads
   first_object and last_object from first/last_object_address. */
struct object *allocate_object_outside_loop(void)
{
	first_object = game->first_object;
	last_object = game->last_object;
	return allocate_object();
}

/* delete_object for code outside run_objects: reloads first_object and last_object first, and stores
   first_object and last_object back into first/last_object_address after. */
void delete_object_outside_loop(struct object *object)
{
	first_object = game->first_object;
	last_object = game->last_object;
	unlink_and_free_object(object);
	game->first_object = first_object;
	game->last_object = last_object;
}

/* Spawns the stage's stage_spawns_by_handler records as the scroll reaches them, one a frame (the list
   starts on the stage's first call): an object at the record's x and y, with the record's parameter in
   sprite_frame for its handler to read. A record 256 or more behind the scroll is skipped; it waits while no
   object is free. */
void spawn_objects_by_handler(void)
{
	const struct handler_spawn_record *record = NULL;
	struct object *object = NULL;
	uint32_t init_flags = game->stage_init_flags;

	game->stage_init_flags = init_flags | INIT_HANDLER_SPAWNS;
	if ((init_flags & INIT_HANDLER_SPAWNS) == 0u)
		game->handler_spawn_cursor = record_at(stage_spawns_by_handler_data, stage_spawns_by_handler[game->stage]);
	record = game->handler_spawn_cursor;
	if (record->position > game->scroll_position)
		return;
	if ((uint16_t)(game->scroll_position - record->position) >= 256u)
	{
		game->handler_spawn_cursor = record + 1;
		return;
	}
	object = allocate_object_outside_loop();
	if (object == NULL)
		return;
	object->x_int = record->x;
	object->x_fraction = 0u;
	object->y_int = record->y;
	object->y_fraction = 0u;
	object->sprite_frame = record->handler_arg;
	object->handler = function_of(record->handler);
	game->handler_spawn_cursor = record + 1;
}

/* The electric fence starts a game off; its posts and the flame machine change electric_fence_state. */
void reset_electric_fence(void)
{
	game->electric_fence_state = 0u;
}

/* Starts the stage's stage_spawns_by_type list: type_spawn_cursor at its start, type_spawn_stage =
   stage; also clears string_count, stage_trigger_bits and unused_type_spawn_byte. */
void start_spawns_by_type(void)
{
	game->type_spawn_stage = game->stage;
	game->type_spawn_cursor = data_link(stage_spawns_by_type[game->stage]);
	game->unused_type_spawn_byte = 0u;
	game->string_count = 0;
	game->stage_trigger_bits = 0u;
}

/* Spawns the next stage_spawns_by_type record once the scroll passes it: the type's record in the object
   type table gives the part count and the handler (spawn_object_with_pieces); the record gives the place and
   the two arguments. A record there is no room for is dropped. Then count_active_players. */
void spawn_objects_by_type(void)
{
	const struct type_spawn_record *record = NULL;
	const struct object_type_record *type = NULL;
	struct object *made = NULL;

	if (game->type_spawn_stage != game->stage)
	{
		start_spawns_by_type();
		return;
	}
	record = game->type_spawn_cursor;
	if (record->position != 0xFFFFu && record->position < game->scroll_position)
	{
		type = record_at(object_types_data, record->object_type * 8u);
		game->spawn_count = type->part_count;
		made = spawn_object_with_pieces(NULL);
		game->type_spawn_cursor = record + 1;
		if (made != NULL)
		{
			current_object = made;
			current_object->projected_x = record->projected_x;
			current_object->projected_y = (uint32_t)record->projected_y << 16;
			current_object->z = (uint32_t)record->z << 16;
			current_object->flags = 0u;
			current_object->handler = function_of(type->handler);
			current_object->spawn_arg_1 = record->spawn_arg_1;
			current_object->spawn_arg_2 = record->spawn_arg_2;
			unproject_object();
		}
	}
	count_active_players();
}

/* active_player_count = how many of the three players are in play. */
void count_active_players(void)
{
	int i = 0;

	game->active_player_count = 0u;
	for (i = 0; i < 3; i++)
		if ((game->players[i].object->flags & FLAG_OUT_OF_PLAY) == 0u)
			game->active_player_count++;
}

/* Spawns an object (parent = object_cursor) with spawn_count - 1 pieces chained from it
   (add_object_pieces), and returns it. NULL, with nothing spawned, when spawn_count <= 0 or there is no room.
   last (or *last NULL: none) is for a caller that spawns several: the end of the chain spawned before, where
   each spawn leaves its own. With no object free the original goes on for such a caller and sets that one up
   again as the new object. */
struct object *spawn_object_with_pieces(struct object **last)
{
	struct object *again = last != NULL ? *last : NULL;
	struct object *head = NULL, *end = NULL;
	uint16_t piece_count = 0;

	if ((int16_t)game->spawn_count <= 0)
	{
		current_object = object_cursor;
		return NULL;
	}
	first_object = game->first_object;
	last_object = game->last_object;
	piece_count = game->spawn_count - 1;
	if ((game->free_object_count == 0 && again == NULL) || (piece_count != 0u && piece_count > game->free_piece_count))
	{
		current_object = object_cursor;
		return NULL;
	}
	head = object_or_held(allocate_object(), again);
	init_object(head);
	head->parent = object_cursor;
	head->child = NULL;
	end = head;
	if (piece_count == 0u)
		current_object = object_cursor;
	else
		add_object_pieces(head, piece_count, &end);
	if (last != NULL && (piece_count != 0u || *last != NULL))
		*last = end;
	return head;
}

/* add_object_pieces with spawn_count pieces chained after object_cursor: the last of them, or NULL. */
struct object *add_pieces_to_current_object(void)
{
	struct object *last = NULL;

	if (!add_object_pieces(object_cursor, game->spawn_count, &last))
		return NULL;
	return last;
}

/* Takes piece_count pieces and chains them as children after head, each with head as its parent. *last =
   the last one. False, with nothing taken, when fewer are free. */
bool add_object_pieces(struct object *head, uint16_t piece_count, struct object **last)
{
	const bool fits = piece_count <= game->free_piece_count;
	struct object *piece = head, *previous = NULL;

	game->spawn_first = head;
	game->spawn_last = head;
	if (fits)
	{
		game->spawn_count = piece_count;
		do
		{
			piece = object_or_held(allocate_piece(), piece);
			init_piece(piece);
			previous = game->spawn_last;
			game->spawn_last = piece;
			previous->child = piece;
			if (game->spawn_first != NULL)
				piece->parent = game->spawn_first;
			else
				piece->parent = NULL;
			piece->child = NULL;
			game->spawn_count--;
		} while (game->spawn_count != 0u);
		*last = piece;
	}
	current_object = object_cursor;
	return fits;
}

/* Spawns spawn_count objects chained as children (parent = object_cursor). False when
   spawn_count <= 0 or fewer objects are free. *first is spawn_first either way: callers that do not test the
   result go on with what the last spawn left there. */
bool spawn_objects(struct object **first)
{
	struct object *object = NULL;
	bool spawned = false;

	if ((int16_t)game->spawn_count > 0)
	{
		first_object = game->first_object;
		last_object = game->last_object;
		if (game->spawn_count <= game->free_object_count)
		{
			object = allocate_object();
			game->spawn_first = object;
			game->spawn_last = object;
			object->parent = object_cursor;
			object->child = NULL;
			init_object(object);
			for (;;)
			{
				game->spawn_last = object;
				if (--game->spawn_count == 0u)
					break;
				object = allocate_object();
				init_object(object);
				game->spawn_last->child = object;
				object->parent = object_cursor;
				object->child = NULL;
			}
			spawned = true;
		}
	}
	*first = game->spawn_first;
	current_object = object_cursor;
	return spawned;
}

/* Unused: breaks up the chain of children from object. */
void unlink_child_chain(struct object *object)
{
	struct object *child = NULL;

	while (object->child != NULL)
	{
		child = object->child;
		object->child = NULL;
		object = child;
	}
}

/* Clears a whole object for use. */
void init_object(struct object *object)
{
	init_object_fields(object, CLEAR_OBJECT);
}

/* Clears a piece for use: only the members a piece has. */
void init_piece(struct object *object)
{
	init_object_fields(object, CLEAR_PIECE);
}

/* Clears an object or a piece for use: not drawn yet, its frame anchored at its feet at full size, no box,
   the handler that deletes it. An object also gets its flags and the rest of its members cleared
   (clear_object_fields); its links in the lists are kept. */
void init_object_fields(struct object *object, uint8_t mode)
{
	object->draw_next = NULL;
	object->sprite_flags = SPRITE_ANCHOR_FEET;
	object->sprite_frame = 0u;
	object->sprite_palette = 0u;
	object->sprite_scale = 0x100;
	object->sprite_layer = 0u;
	object->screen_y = 0;
	object->screen_x = 0;
	object->hitbox_size_x = 0u;
	object->hitbox_size_y = 0u;
	object->zone_partner = NULL;
	object->anchor_y = 0;
	object->sprite_height = 0;
	object->sprite_width = 0;
	object->handler = call_delete_object_and_children;
	object->direction = 0u;
	object->arc_angle = 0;
	object->piece_step_timer = 0u;
	object->projected_x = 0;
	object->projected_y = 0;
	memset(&object->move_object_projected, 0, sizeof *object - offsetof(struct object, move_object_projected));
	if (mode != CLEAR_OBJECT)
		return;
	object->flags = 0u;
	clear_object_fields(object, mode);
}

/* Unused: only the current object's speeds are cleared. */
void clear_object_speeds(void)
{
	clear_object_fields(current_object, CLEAR_SPEEDS);
}

/* Clears the speeds and, unless only those are asked for, the place, animation, box and the members each
   kind of object uses its own way. */
void clear_object_fields(struct object *object, uint8_t mode)
{
	object->speed_x = 0;
	object->speed_y = 0;
	object->speed_z = 0;
	if (mode != CLEAR_SPEEDS)
	{
		object->z = 0;
		object->animation_speed = 0;
		object->animation_timer = 0;
		object->animation_frame = 0u;
		object->kind = 0u;
		object->animation = NULL;
		object->x = 0;
		object->y = 0;
		object->floor_z = 0;
		object->previous_floor_z = 0;
		object->floor_block = 0;
		object->previous_floor_block = 0;
		object->sprite_offset_x = 0;
		object->sprite_offset_y = 0;
		object->hitbox_height = 0u;
		object->hit_list_next = NULL;
		object->touched_by = NULL;
		object->touch_distance = 0;
		object->speed = 0;
		object->platform_list_next = NULL;
		object->platform = NULL;
		object->floor_slope = 0u;
		object->floor_type = 0u;
		object->wall = NULL;
		object->floor_attribute = 0u;
		object->hitbox_offset_x = 0;
		object->hitbox_offset_y = 0;
		object->health = 0;
		object->draw_depth = 0u;
		object->spawn_arg_1 = 0u;
		object->spawn_arg_2 = 0u;
		object->bridge_plank_height = 0;
		object->slip_piece_wait = 0;
		object->bridge_plank_sag_height = 0;
		object->geyser_row_z = 0;
		object->cycle_count = 0;
		object->tally_gets_bonus = 0;
		object->member_state = 0;
		object->member_number = 0;
		object->fireball_lane_timer_0 = 0;
		object->fireball_lane_timer_1 = 0;
		object->fireball_lane_timer_2 = 0;
		object->player = 0;
		/* what each kind of object has of its own */
		object->launched_ice = false;
		memset(&object->group_member, 0, sizeof *object - offsetof(struct object, group_member));
	}
}

/* speed_x adds up in projected_x_carry, whose whole pixels go to projected_x; projected_y + speed_y,
   z + speed_z. The part of a pixel is kept in draw_depth: an object that starts to move takes the depth left
   there for it. */
static void add_projected_speed(void)
{
	current_object->move_object_projected.projected_x_carry = (int32_t)((uint32_t)current_object->move_object_projected.projected_x_carry_int << 16 | current_object->draw_depth);
	current_object->move_object_projected.projected_x_carry += current_object->speed_x;
	current_object->projected_x += current_object->move_object_projected.projected_x_carry >> 16;
	current_object->projected_y += current_object->speed_y;
	current_object->z += current_object->speed_z;
	current_object->move_object_projected.projected_x_carry &= 0xFFFF;
	current_object->draw_depth = (uint16_t)current_object->move_object_projected.projected_x_carry;
}

/* Moves the current object in projected space (add_projected_speed), then unproject_object. */
void move_object_projected(void)
{
	add_projected_speed();
	unproject_object();
}

/* Works the current object's x and y out from projected_x and projected_y, the inverse of project_object;
   then finds its floor and its screen position. */
void unproject_object(void)
{
	uint32_t scaled_x = 0, scaled_y = 0;

	scaled_x = (uint32_t)current_object->projected_x << 8;
	scaled_y = (uint32_t)(current_object->projected_y >> 16) << 9;
	current_object->x = (scaled_x - scaled_y) * 0xB5u;
	current_object->y = (scaled_y + scaled_x) * 0xB5u;
	find_floor();
	update_screen_position_no_offset();
}

/* The current object's screen position from its projected one, without the sprite offsets
   update_screen_position adds. */
void update_screen_position_no_offset(void)
{
	current_object->screen_x = current_object->projected_x - game->view_x;
	current_object->screen_y = ((int32_t)((uint32_t)current_object->projected_y + current_object->z) >> 16) - game->view_y;
}

/* move_object_projected without unproject_object: x, y and the floor stay as they were and only
   screen_x/screen_y follow (without the sprite offsets). */
void move_object_projected_no_floor(void)
{
	add_projected_speed();
	update_screen_position_no_offset();
}

/* 1 while the current object is within delete_if_off_screen's bounds, else 0. */
uint8_t is_on_screen(void)
{
	return current_object->screen_x >= -192 && current_object->screen_x <= 512 && current_object->screen_y >= -192 && current_object->screen_y <= 0x1A0;
}

/* Deletes the current object and its children when it is far off the screen (192 past the left or the top,
   512 across or 416 down); true when it did. */
bool delete_if_off_screen(void)
{
	if (is_on_screen())
		return false;
	return delete_object_and_children();
}

/* Whether an object of a chain is a piece, which goes back to another list. */
static bool is_piece(const struct object *object)
{
	return object >= &game->object_pieces[0] && object < &game->object_pieces[255];
}

/* The default handler: frees the current object's chain of children, objects and pieces, then the object,
   and is true. With more pieces free than there are it halts (impossible_state_trap) and is still true,
   though the current object is not deleted. */
bool delete_object_and_children(void)
{
	struct object *child = NULL;

	if (object_cursor->child != NULL)
	{
		game->deleted_child = object_cursor->child;
		for (;;)
		{
			if (!is_piece(game->deleted_child))
				delete_object(game->deleted_child);
			else
			{
				free_piece(game->deleted_child);
				if (game->free_piece_count > 256)
				{
					impossible_state_trap();
					return true;
				}
			}
			child = game->deleted_child;
			if (child->child == NULL)
				break;
			game->deleted_child = child->child;
		}
	}
	delete_current_object();
	return true;
}

/* Copies object_cursor's x, y, projected_x, projected_y, z and floor_z into object. */
void copy_position_to(struct object *object)
{
	object->x = object_cursor->x;
	object->y = object_cursor->y;
	object->projected_x = object_cursor->projected_x;
	object->projected_y = object_cursor->projected_y;
	object->z = object_cursor->z;
	object->floor_z = object_cursor->floor_z;
}

/* The current object's screen_x and screen_y = object_cursor's + offset_x and offset_y. */
void place_sprite_near_cursor(uint16_t offset_x, uint16_t offset_y)
{
	current_object->screen_x = object_cursor->screen_x + offset_x;
	current_object->screen_y = object_cursor->screen_y + offset_y;
}

/* Copies the current object's projected_x, projected_y, z and floor_z into object_cursor (x and y are
   left alone). */
void copy_position_to_cursor(void)
{
	object_cursor->projected_x = current_object->projected_x;
	object_cursor->projected_y = current_object->projected_y;
	object_cursor->z = current_object->z;
	object_cursor->floor_z = current_object->floor_z;
}

/* The current object takes object_cursor's x, y, projected_x, projected_y, z and floor_z. */
void copy_position_from_cursor(void)
{
	current_object->x = object_cursor->x;
	current_object->y = object_cursor->y;
	current_object->projected_x = object_cursor->projected_x;
	current_object->projected_y = object_cursor->projected_y;
	current_object->z = object_cursor->z;
	current_object->floor_z = object_cursor->floor_z;
}

/* The current object's screen_x and screen_y = object_cursor's. Its only caller, draw_eel_piece_parts,
   is unused. */
void copy_screen_position_from_cursor(void)
{
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
}

/* Distance and angle to each player in play, into the per-player and nearest_player variables. The object's
   direction is then the last angle worked out plus direction_to_player_offsets[nearest_player], or
   direction_if_nobody plus that offset with no player in play.
   The original's bug: the offset (28-32) is not that player's angle, so it does not face the nearest one. */
void face_nearest_player(uint16_t direction_if_nobody)
{
	uint16_t *const direction_to_player[3] = { &game->direction_to_player_1, &game->direction_to_player_2, &game->direction_to_player_3 };
	int16_t *const distance_to_player[3] = { &game->distance_to_player_1, &game->distance_to_player_2, &game->distance_to_player_3 };
	const struct object *player_object = NULL;
	uint16_t direction = direction_if_nobody;
	int16_t dx = 0, dy = 0, distance = 0;
	int i = 0, nearest = 0;

	game->nearest_player_distance = 32767;
	for (i = 2; i >= 0; i--)
	{
		player_object = game->players[i].object;
		if ((player_object->flags & FLAG_OUT_OF_PLAY) != 0u)
		{
			*distance_to_player[i] = 32767;
			*direction_to_player[i] = 32767u;
			continue;
		}
		dx = player_object->projected_x - current_object->projected_x;
		dy = player_object->projected_y_int - current_object->projected_y_int;
		distance = square_root((uint32_t)(dx * dx) + (uint32_t)(dy * dy));
		if (distance <= game->nearest_player_distance)
		{
			game->nearest_player = i;
			game->nearest_player_distance = distance;
			game->nearest_player_dx = dx;
			game->nearest_player_dy = dy;
		}
		*distance_to_player[i] = distance;
		direction = angle_of_vector(dy, dx);
		*direction_to_player[i] = direction;
	}
	nearest = game->nearest_player;
	player_object = game->players[nearest].object;
	game->nearest_player_z = player_object->z_int;
	game->nearest_player_floor_z = player_object->floor_z_int;
	direction += direction_to_player_offsets[nearest];
	current_object->direction = direction;
	game->direction_to_nearest_player = direction;
}

/* nearest_player_distance = the smallest |player x - x| (whole x) over the three players, in the game or
   not. */
void find_nearest_player_x(void)
{
	int16_t distance_x = 0;
	int i = 0;

	game->nearest_player_distance = 32767;
	for (i = 2; i >= 0; i--)
	{
		distance_x = game->players[i].object->x_int - current_object->x_int;
		if (distance_x < 0)
			distance_x = -distance_x;
		if (distance_x <= game->nearest_player_distance)
			game->nearest_player_distance = distance_x;
	}
}

/* The current object's direction = the angle to target (projected coordinates), then distance_to_object. */
void face_object(struct object *target)
{
	direction_to_object(target);
	distance_to_object(target);
}

/* nearest_player_distance = the distance from the current object to target (square_root of dx * dx + dy
   * dy, projected coordinates). */
void distance_to_object(struct object *target)
{
	int16_t dx = target->projected_x - current_object->projected_x;
	int16_t dy = target->projected_y_int - current_object->projected_y_int;

	game->nearest_player_distance = square_root((uint32_t)(dx * dx) + (uint32_t)(dy * dy));
}

/* The current object's direction = the angle (angle_of_vector) to target in projected coordinates. */
void direction_to_object(struct object *target)
{
	int16_t dx = target->projected_x - current_object->projected_x;
	int16_t dy = target->projected_y_int - current_object->projected_y_int;

	current_object->direction = angle_of_vector(dy, dx);
}

/* |dx| and |dy| (whole x and y) from the current object to target, also kept in distance_to_player_1 and
   distance_to_player_2. */
struct xy_distance distance_xy_to_object(struct object *target)
{
	int16_t distance_x = target->x_int - current_object->x_int;
	int16_t distance_y = 0;

	if (distance_x < 0)
		distance_x = -distance_x;
	game->distance_to_player_1 = distance_x;
	distance_y = target->y_int - current_object->y_int;
	if (distance_y < 0)
		distance_y = -distance_y;
	game->distance_to_player_2 = distance_y;
	return (struct xy_distance){ distance_x, distance_y };
}

/* Gravity for the current object: while z is not floor_z speed_z grows, and when the next step would reach
   the floor it lands on it and stops; z itself is moved elsewhere. Returns the height left above the floor,
   0 on it. */
int32_t fall_to_floor(void)
{
	if (current_object->z == current_object->floor_z)
		current_object->speed_z = 0;
	else
	{
		current_object->speed_z += 0x6000u;
		if ((int32_t)((uint32_t)current_object->z + current_object->speed_z) < current_object->floor_z)
			return current_object->floor_z - current_object->z;
		current_object->z = current_object->floor_z;
		current_object->speed_z = 0;
	}
	return 0;
}

/* The current object's screen position = object_cursor's, moved down to its floor: the place for its shadow.
   Returns 255, the depth drawn first (under everything). */
uint8_t place_sprite_at_cursor_floor(void)
{
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y + object_cursor->floor_z_int - object_cursor->z_int;
	return 255u;
}

/* speed_x and speed_y of speed along direction (1024 to the turn). */
void direction_to_speed(uint32_t speed, uint16_t direction, int32_t *speed_x, int32_t *speed_y)
{
	direction &= 0x3FFu;
	*speed_x = (int32_t)(sine_table[direction] * speed) >> 6;
	*speed_y = -((int32_t)(cosine_table[direction] * speed) >> 6);
}

/* Hands back the current object's screen_y moved down by object_cursor's floor_z - z (whole pixels):
   where object_cursor's floor is on the screen. */
uint16_t cursor_floor_screen_y(void)
{
	return object_cursor->floor_z_int - object_cursor->z_int + current_object->screen_y;
}

/* Unused: sets up a smaller explosion and then runs explode_object, which puts the big one over it. */
void explode_object_medium(void)
{
	current_object->explosion.frame_index = 15;
	current_object->explosion.last_frame = 31;
	current_object->sprite_palette = 0x82A0u;
	current_object->handler = explosion_animate;
	explode_object();
}

/* Turns the current object into the big explosion (explosion_animate), with its sound. */
void explode_object(void)
{
	current_object->explosion.frame_index = 31;
	current_object->explosion.last_frame = 43;
	current_object->sprite_palette = 0x86D0u;
	current_object->handler = explosion_animate;
	current_object->explosion.frame_toggle = 0u;
	play_sound(SOUND_EXPLOSION);
}

/* An explosion: the next of explosion_frames every other frame until last_frame, then removed. */
void explosion_animate(void)
{
	unproject_object();
	current_object->explosion.frame_toggle = (current_object->explosion.frame_toggle + 1u) & 1u;
	if (current_object->explosion.frame_toggle == 0u)
	{
		current_object->explosion.frame_index++;
		if (current_object->explosion.last_frame < current_object->explosion.frame_index)
		{
			delete_object_and_children();
			return;
		}
	}
	current_object->sprite_frame = explosion_frames[(uint8_t)current_object->explosion.frame_index];
	queue_sprite();
}

/* Releases rings_to_release rings from object_cursor, one at a time: at its position, heading
   released_ring_angle (spread at random with released_rings_random), each 16 frames after the last
   (released_ring_wait); released_ring_flip marks their palettes. It never checks that a ring was made: with
   none, the last one is set up again. */
void drop_rings(void)
{
	struct object *ring = NULL, *shadow = NULL;
	uint16_t release_delay = 0;
	uint16_t spread = 0;

	if ((int16_t)game->rings_to_release <= 0)
		return;
	do
	{
		if (game->released_rings_random != 0u)
			spread = next_random() & 0x7Fu;    /* drawn before the ring draws its own */
		ring = object_or_held(scatter_rings_random(1), ring);
		if (ring == NULL)
			return;    /* no object free for the first one */
		copy_position_to(ring);
		ring->parent = object_cursor;
		ring->animation_speed = 0;
		ring->animation_timer = 0;
		ring->speed_z_int++;
		ring->scattered_ring.bounce_speed = ring->speed_z;
		ring->direction = game->released_ring_angle;
		ring->speed = 96;
		ring->scattered_ring.release_delay = release_delay;
		ring->handler = released_ring_wait;
		release_delay += 16;
		if (game->released_rings_random != 0u)
		{
			ring->speed += spread;
			ring->direction += (spread & 0x3F) * 2 - 64;
		}
		shadow = ring->child;
		shadow->child = NULL;
		if (game->released_ring_flip == 1u)
		{
			ring->sprite_palette = (ring->sprite_palette | 1u) ^ 0x8000u;
			shadow->sprite_palette = (shadow->sprite_palette | 0x2000u) ^ 0x8000u;
		}
		if (game->released_ring_flip == 2u)
		{
			ring->sprite_palette = (ring->sprite_palette | 0x4000u) ^ 0x8000u;
			shadow->sprite_palette = (shadow->sprite_palette | 0x4000u) ^ 0x8000u;
		}
		game->rings_to_release--;
	} while ((int16_t)game->rings_to_release > 0);
	stale_depth = release_delay;
}

/* A released ring waiting release_delay frames, undrawn; then its sound, and on as released_ring_start. */
void released_ring_wait(void)
{
	if (current_object->scattered_ring.release_delay-- != 0u)
		return;
	play_sound(SOUND_RING);
	current_object->scattered_ring.release_delay = 0u;
	current_object->handler = released_ring_start;
	released_ring_start();
}

/* A released ring that cannot be collected yet: moves for pickup_delay frames, then goes on as
   released_ring_bounce. */
void released_ring_start(void)
{
	current_object->move_object_projected.projected_x_carry_int = 0;
	if (ring_pickup_delay_runs())
	{
		released_ring_move();
		return;
	}
	current_object->flags &= ~FLAG_NO_CONTACT;
	current_object->handler = released_ring_bounce;
	released_ring_bounce();
}

/* A released ring that can be collected, for lifetime frames: in a wall its direction turns three quarters
   and it stops for the frame; touched, it is taken unless its toucher cannot take it. At the end it shrinks
   away. */
void released_ring_bounce(void)
{
	if (current_object->scattered_ring.lifetime-- <= 1)
	{
		start_ring_vanish();
		return;
	}
	if ((current_object->flags & FLAG_IN_WALL) != 0u)
	{
		current_object->direction = (current_object->direction + 768) & 0x3FF;
		current_object->speed_x = 0;
		current_object->speed_y = 0;
	}
	if ((current_object->flags & FLAG_TOUCHED) == 0u || toucher_cannot_take_ring(current_object->touched_by))
	{
		released_ring_move();
		return;
	}
	play_sound(SOUND_RING);
	delete_object_and_children();
}

/* Moves a released ring: on landing it bounces up again with three quarters of bounce_speed plus one, and in
   the air its animation runs faster; it glints at frame 4 and is drawn on its floor with its shadow,
   touchable and a rider. */
void released_ring_move(void)
{
	int32_t bounce_speed = 0;

	move_object_projected();
	if (fall_to_floor() != 0)
		current_object->animation_frame += 3;
	else
	{
		bounce_speed = current_object->scattered_ring.bounce_speed;
		bounce_speed = bounce_speed - (bounce_speed >> 2) + 0x10000;
		current_object->scattered_ring.bounce_speed = bounce_speed;
		current_object->speed_z = bounce_speed;
	}
	direction_to_speed(current_object->speed, current_object->direction, &current_object->speed_x, &current_object->speed_y);
	animate();
	if (current_object->animation_frame == 4u)
		spawn_ring_glint();
	queue_sprite_at_floor();
	add_to_touchable_list();
	add_to_rider_list();
	draw_child_shadow();
}

/* Throws count debris pieces from the current object: each at its place, thrown up at a random speed, with
   random extra size, direction and speed on top of the object's own, and one of two sets of debris_frames. */
void spawn_debris(uint16_t count)
{
	uint32_t roll = 0;
	struct object *piece = NULL, *previous = NULL;

	game->spawn_count = count;
	if (!spawn_objects(&piece))
		return;
	do
	{
		piece->x = current_object->x;
		piece->y = current_object->y;
		piece->projected_x = current_object->projected_x;
		piece->projected_y = current_object->projected_y;
		piece->z = current_object->z;
		piece->z_int--;
		piece->floor_z = current_object->floor_z;
		piece->sprite_palette = 0x8300u;
		piece->debris.last_frame = 9;
		piece->debris.frame_timer = 3;
		piece->debris.lifetime = 15;
		roll = next_random();
		piece->sprite_scale += roll & 0xFFu;
		piece->speed_z = -0x40000 - (int32_t)(roll & 0x3FFFFu);
		piece->direction = current_object->direction + (roll & 0xFFu);
		piece->speed = current_object->speed + (roll & 0x3Fu);
		if ((roll & 1u) != 0u)
		{
			piece->debris.frame_index = 10;
			piece->debris.last_frame = 19;
		}
		piece->handler = debris_fly;
		previous = piece;
		piece = piece->child;
		previous->child = NULL;
	} while (piece != NULL);
	stale_depth = -1;
}

/* A debris piece: removed off screen. In the air it gathers speed along its direction and steps through
   debris_frames every 4 frames (back 9 past last_frame); on the floor it stops, blinks for lifetime frames
   and goes. */
void debris_fly(void)
{
	int32_t gain_x = 0, gain_y = 0;

	move_object_projected();
	if (delete_if_off_screen())
		return;
	if (fall_to_floor() != 0)
	{
		direction_to_speed(current_object->speed, current_object->direction, &gain_x, &gain_y);
		current_object->speed_x += gain_x;
		current_object->speed_y += gain_y;
		current_object->debris.frame_timer = (current_object->debris.frame_timer + 1) & 3;
		if (current_object->debris.frame_timer == 0)
		{
			current_object->debris.frame_index++;
			if (current_object->debris.last_frame < current_object->debris.frame_index)
				current_object->debris.frame_index -= 9;
			current_object->sprite_frame = debris_frames[(uint8_t)current_object->debris.frame_index];
		}
		queue_sprite_at_floor();
		return;
	}
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	if (current_object->debris.lifetime-- == 0)
	{
		delete_current_object();
		return;
	}
	if ((current_object->debris.lifetime & 1) == 0)
		queue_sprite_at_floor();
}

/* Spawns the stage's object_group_spawns records as the scroll reaches them: a row of members (stepped in
   depth, or silent), a group leader, a group slot trigger, an ice platform leader, a sand block leader or a
   waterfall. */
void spawn_object_groups(void)
{
	const struct group_spawn_record *record = NULL;
	const void *body = NULL;
	struct object *made = NULL;
	uint32_t init_flags = game->stage_init_flags;

	game->stage_init_flags = init_flags | INIT_GROUPS;
	if ((init_flags & INIT_GROUPS) == 0u)
		game->group_spawn_cursor = record_at(object_group_spawns_data, object_group_spawns[game->stage]);
	for (;;)
	{
		record = game->group_spawn_cursor;
		if (game->scroll_position < record->position)
			return;
		game->group_silent = 0u;
		body = &record->leader;    /* what follows the type, as the spawners of one object read it */
		switch (record->kind)
		{
		case GROUP_SPAWN_ROW_SILENT:
			game->group_silent = 0xFFu;    /* crumbling floor blocks then fall without sound */
			/* fall through */
		case GROUP_SPAWN_ROW:
			game->group_depth_step = 0;
			build_group_row(record);
			return;
		case GROUP_SPAWN_ROW_STEPPED:
			game->group_depth_step = -8;
			build_group_row(record);
			return;
		case GROUP_SPAWN_LEADER:
		case GROUP_SPAWN_LEADER_TOO:
			made = spawn_group_leader(body);
			break;
		case GROUP_SPAWN_SLOT_TRIGGER:
			made = spawn_group_slot_trigger(body);
			break;
		case GROUP_SPAWN_ICE_LEADER:
			made = spawn_ice_platform_leader(body);
			break;
		case GROUP_SPAWN_SAND_LEADER:
			made = spawn_sand_block_leader(body);
			break;
		case GROUP_SPAWN_WATERFALL:
			if (!spawn_waterfall(body))
				return;
			game->group_spawn_cursor = record_at(record, SHORT_RECORD_BYTES);
			continue;
		default:
			return;
		}
		if (made == NULL)
			return;
		game->group_spawn_cursor = record_at(record, SHORT_RECORD_BYTES);
	}
}

/* A row member from its stage_object_records record, at group_member_x/y (which move on a step), with the
   group's leader, floor block and direction, and its number. */
static void init_group_member(struct object *member, const struct stage_object_record *member_record)
{
	member->x_int = game->group_member_x;
	member->x_fraction = 0u;
	game->group_member_x += game->group_step_x;
	member->y_int = game->group_member_y;
	member->y_fraction = 0u;
	game->group_member_y += game->group_step_y;
	set_sprite_of_table(member, &member_record->sprite_flags);
	member->handler = function_of(member_record->handler);
	member->animation = data_link(member_record->animation);
	member->hitbox_size_x = member_record->hitbox_size_x;
	member->hitbox_size_y = member_record->hitbox_size_y;
	member->sprite_offset_x = member_record->sprite_offset_x;
	member->sprite_offset_y = member_record->sprite_offset_y;
	member->group_member.depth_offset = member_record->depth_offset;
	member->floor_block = game->group_floor_block;
	member->direction = game->group_direction;
	member->parent = game->group_leader;
	member->group_member.normal_palette = member->sprite_palette;
	member->group_member.silent_row = game->group_silent;
	member->member_number = game->group_member_number;
	game->group_member_number++;
	member->group_member.group_slot = game->group_slot_index;
	member->spawn_arg_1_low = game->group_takes_slot;
	member->animation_frame = 0u;
	member->animation_timer = 0;
	member->animation_speed = 6;
}

/* Sets the member on its floor block, up its slope if it has one, and steps its depth_offset by
   group_depth_step. */
static void set_group_member_floor(struct object *member)
{
	const struct floor_block *block = floor_block_at_offset(member->floor_block);
	const struct floor_slope *slope = NULL;
	uint32_t along = 0;

	member->floor_slope = block->slope;
	member->flags = 0u;
	member->member_state = 0u;
	if (game->group_depth_step != 0)
		member->group_member.depth_offset += game->group_member_count * game->group_depth_step;
	member->floor_z_int = block->height;
	member->floor_z_fraction = 0u;
	if (block->slope != 0u)
	{
		slope = &floor_slopes[block->slope];
		if ((slope->flags & 2u) == 0u)
			along = (uint32_t)member->y - block->y_min;
		else
			along = (uint32_t)member->x - block->x_min;
		member->floor_z += (uint32_t)((int32_t)along >> 16) * slope->factor;
	}
	member->z = member->floor_z;
}

/* Builds a group's row when the scroll is within 256 past the record (else skips it) and enough objects are
   free: members sharing the leader, floor block and direction, each numbered and set on the floor; a group
   slot when the record asks. */
void build_group_row(const struct group_spawn_record *record)
{
	const struct stage_object_record *member_record = NULL;
	struct object *member = NULL;
	uint16_t slot = 0;

	if ((uint16_t)(game->scroll_position - record->position) >= 256u)
	{
		game->group_spawn_cursor = record + 1;
		return;
	}
	game->group_leader = game->group_leaders[record->leader];
	game->group_takes_slot = record->takes_slot;
	game->group_floor_block = record->floor_block;
	game->group_member_count = record->member_count;
	if (game->group_member_count > game->free_object_count)
		return;
	game->group_step_x = record->step_x;
	game->group_step_y = record->step_y;
	game->group_direction = record->direction;
	game->group_member_x = record->member_x;
	game->group_member_y = record->member_y;
	member_record = record_at(stage_object_records_data, record->member_template);
	game->group_record = member_record;
	game->group_member_number = 0u;
	if (game->group_takes_slot != 0u)
	{
		/* the first free group slot, or the last one */
		for (slot = 0u; slot < 63u && game->group_slots[slot] != 0u; slot++)
			;
		game->group_slots[slot] = 1u;
		game->group_slot_index = slot;
	}
	do
	{
		member = allocate_object_outside_loop();
		if (member == NULL)
			return;
		init_group_member(member, member_record);
		set_group_member_floor(member);
	} while (game->group_member_count-- > 1);
	game->group_spawn_cursor = record + 1;
}

/* A crumbling floor block that has not started to fall: it cracks as its leader comes near and falls once
   the leader passes it. While the screen is grey it is only drawn, greyed. */
static void crumbling_floor_stand(void)
{
	struct object *leader = NULL;
	bool passed = false, near = false;

	update_screen_position();
	if (game->grey_screen_active != 0u)
	{
		current_object->sprite_palette = 0x83A0u;
		crumbling_floor_draw();
		return;
	}
	if (game->grey_screen_ended != 0u)
		current_object->sprite_palette = current_object->group_member.normal_palette;
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u && (object_or_first(current_object->platform)->flags & FLAG_DROPS_FLOORS) != 0u)
		current_object->flags |= FLAG_DROPS_FLOORS;
	if ((current_object->flags & FLAG_DROPS_FLOORS) != 0u)
	{
		crumbling_floor_play_crack_steps();
		return;
	}
	leader = current_object->parent;
	reflection_owner = leader;
	switch (current_object->direction)
	{
	case HEADING_PLUS_Y:
	case HEADING_PLUS_Y_TOO:
		passed = current_object->y_int <= leader->y_int;
		near = current_object->y_int <= (int16_t)(leader->y_int + 96);
		break;
	case HEADING_MINUS_Y:
		passed = leader->y_int <= current_object->y_int;
		near = (int16_t)(leader->y_int - 96) <= current_object->y_int;
		break;
	case HEADING_PLUS_X:
		passed = current_object->x_int <= leader->x_int;
		near = current_object->x_int <= (int16_t)(leader->x_int + 96);
		break;
	case HEADING_MINUS_X:
		passed = leader->x_int <= current_object->x_int;
		near = (int16_t)(leader->x_int - 96) <= current_object->x_int;
		break;
	default:
		return;
	}
	if (passed)
		crumbling_floor_start_falling();
	else if (near)
		crumbling_floor_crack();
	else
		crumbling_floor_draw();
}

/* A falling block: gravity, the rest of its cracking steps, removed below the screen; still a platform for
   its first steps. */
static void crumbling_floor_fall(void)
{
	current_object->speed_z += 0x2000;
	current_object->z += current_object->speed_z;
	project_object();
	if (current_object->animation_timer < 0)
		apply_step_screen_offset();
	else if (animate_with_screen_offset())
		current_object->animation_timer = -1;
	if (current_object->screen_y > 448)
	{
		delete_current_object();
		return;
	}
	if ((int8_t)current_object->animation_frame <= 2)
		add_to_platform_list();
	queue_sprite_at_depth((uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->group_member.depth_offset));
}

/* A crumbling floor block of a group (stage 4 rock ledges, stage 9 ice blocks), a platform. */
void crumbling_floor_update(void)
{
	switch (current_object->member_state)
	{
	case CRUMBLING_FLOOR_ARRIVING:
	case CRUMBLING_FLOOR_ARRIVING_AGAIN:
		project_object();
		current_object->member_state++;
		/* fall through */
	case CRUMBLING_FLOOR_STANDING:
		crumbling_floor_stand();
		return;
	case CRUMBLING_FLOOR_FALLING:
		crumbling_floor_fall();
		return;
	}
}

/* The leader is near: the cracking steps. Once they have stopped (animation_timer negative) the block holds
   the last step's screen offset and is drawn. */
void crumbling_floor_crack(void)
{
	if (current_object->animation_timer < 0)
	{
		apply_step_screen_offset();
		crumbling_floor_draw();
		return;
	}
	crumbling_floor_play_crack_steps();
}

/* Advances the cracking steps. At step 4 they stop (animation_timer -1) and the block is drawn, or falls at
   once on a floor that drops. */
void crumbling_floor_play_crack_steps(void)
{
	animate_with_screen_offset();
	if ((int8_t)current_object->animation_frame < 4)
	{
		crumbling_floor_draw();
		return;
	}
	current_object->animation_timer = -1;
	if ((current_object->flags & FLAG_DROPS_FLOORS) != 0u)
	{
		crumbling_floor_start_falling();
		return;
	}
	crumbling_floor_draw();
}

/* The block starts to fall, from step 4 of its cracking, with its sound unless its row is silent or it is
   already past the edge of the screen it was led from. */
void crumbling_floor_start_falling(void)
{
	current_object->member_state++;
	current_object->speed_z = 0;
	restart_animation(6, 4u);
	if (current_object->group_member.silent_row == 0u)
	{
		switch (current_object->direction)
		{
		case HEADING_PLUS_Y:
		case HEADING_PLUS_Y_TOO:
			if (current_object->screen_x >= 0)
				play_sound(SOUND_CRUMBLE);
			break;
		case HEADING_MINUS_Y:
			if (current_object->screen_x <= 384)
				play_sound(SOUND_CRUMBLE);
			break;
		case HEADING_PLUS_X:
			if (current_object->screen_x >= -8)
				play_sound(SOUND_CRUMBLE);
			break;
		case HEADING_MINUS_X:
			if (current_object->screen_x <= 416)
				play_sound(SOUND_CRUMBLE);
			break;
		default:
			return;    /* with another direction it is not drawn either */
		}
	}
	crumbling_floor_draw();
}

/* Puts the block in the platform list and, near the screen, queues it at its depth, which the players
   standing on it read in draw_depth. */
void crumbling_floor_draw(void)
{
	add_to_platform_list();
	if (current_object->screen_x < -160 || current_object->screen_x > 480)
		return;
	current_object->draw_depth = current_object->screen_y + current_object->group_member.depth_offset - current_object->sprite_offset_y;
	queue_sprite_at_depth(current_object->draw_depth);
}

/* Spawns group leader n (the record's low two bits), kept in group_leaders[n], sprite_frame = n: its place,
   direction and path from the record, moving (group_leader_move) or held (group_leader_wait). Returns the
   leader, NULL when no object is free. */
struct object *spawn_group_leader(const struct leader_spawn *record)
{
	struct object *leader = allocate_object_outside_loop();
	uint8_t number = 0;

	if (leader == NULL)
		return NULL;
	number = record->leader & 3u;
	leader->sprite_frame = number;
	game->group_leaders[number] = leader;
	leader->x_int = record->x;
	leader->x_fraction = 0u;
	leader->y_int = record->y;
	leader->y_fraction = 0u;
	leader->z_int = record->z;
	leader->z_fraction = 0u;
	leader->floor_z = leader->z;
	leader->direction = record->direction;
	leader->group_leader_move.path = record_at(group_leader_data_data, record->path);
	leader->handler = group_leader_move;
	leader->flags = 0u;
	leader->sprite_offset_x = 0;
	leader->sprite_offset_y = 0;
	leader->chaser.holding_back = 0u;
	leader->chaser.wait_timer = 1;
	if (game->group_leaders_1_3_held != 0u || game->group_leader_0_held != 0u)
		leader->handler = group_leader_wait;
	return leader;
}

/* Holds a new group leader: leader 0 (sprite_frame 0) until group_leader_0_held is clear, the others
   until group_leaders_1_3_held is; then handler group_leader_move. */
void group_leader_wait(void)
{
	uint8_t held = current_object->sprite_frame == 0u ? game->group_leader_0_held : game->group_leaders_1_3_held;

	if (held == 0u)
		current_object->handler = group_leader_move;
}

/* An invisible marker leading a group along its row by the entries of its path; the members
   fall as it passes. It holds back in stage 8 while the stage is being cleared or its results shown, and
   while no player is in play, one has had a mishap or one is dropping in. */
void group_leader_move(void)
{
	if ((current_object->flags & LEADER_STARTED) == 0u)
	{
		current_object->flags |= LEADER_STARTED;
		group_leader_read_script();
		return;
	}
	if (current_object->chaser.holding_back != 0u)
	{
		group_leader_move_step();
		return;
	}
	if ((game->stage != 8u || (game->current_game_mode != GAME_MODE_STAGE_CLEAR && game->current_game_mode != GAME_MODE_RESULTS)) && game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
	{
		group_leader_read_script();
		return;
	}
	current_object->chaser.holding_back = 0xFFu;
	current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
	current_object->chaser.base_speed = 0;
	current_object->chaser.hold_start_position = game->scroll_position;
	current_object->chaser.hold_timer = 255u;
	current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
	current_object->chaser.screen_threshold = (current_object->direction_low & 1u) != 0u ? 432 : -112;
	group_leader_move_step();
}

/* The leader's wait_timer counts down; then, once the scroll reaches the next entry of its path, the entry
   gives screen_threshold, catch_up_factor, base_speed and the next wait (a negative catch-up factor ends the
   path and removes the leader). Then the leader moves (group_leader_move_step). */
void group_leader_read_script(void)
{
	const struct chase_step_at_scroll *step = NULL;

	if (current_object->chaser.wait_timer-- > 1)
	{
		group_leader_move_step();
		return;
	}
	current_object->chaser.wait_timer = 0;
	step = current_object->group_leader_move.path;
	if (game->scroll_position < step->position)
	{
		group_leader_move_step();
		return;
	}
	if (step->catch_up_factor < 0)
	{
		delete_current_object();
		return;
	}
	current_object->chaser.screen_threshold = step->screen_threshold;
	current_object->chaser.catch_up_factor = step->catch_up_factor;
	current_object->chaser.base_speed = step->base_speed;
	current_object->chaser.wait_timer = step->wait;
	current_object->group_leader_move.path = step + 1;
	group_leader_move_step();
}

/* The camera's ground speed by catch_up_factor, at least base_speed. */
static uint16_t group_leader_catch_up_speed(void)
{
	uint16_t speed = 0;

	compute_camera_ground_speed();
	speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->chaser.catch_up_factor) >> 8;
	if (speed <= current_object->chaser.base_speed)
		speed = current_object->chaser.base_speed;
	return speed;
}

/* Ends a hold-back: the threshold and speed the leader had. */
static void group_leader_end_hold(void)
{
	current_object->chaser.holding_back = 0u;
	current_object->chaser.screen_threshold = current_object->chaser.saved_threshold;
	current_object->chaser.base_speed = current_object->chaser.saved_base_speed;
}

/* The speed by the side of screen_threshold the leader is on: base_speed, or past it the catch-up, which
   also ends a hold-back. 0 with another direction. */
static uint16_t group_leader_speed_by_screen(void)
{
	switch (current_object->direction)
	{
	case HEADING_PLUS_Y:
	case HEADING_PLUS_X:
	case HEADING_PLUS_Y_TOO:
		if (current_object->chaser.screen_threshold <= current_object->screen_x)
			return current_object->chaser.base_speed;
		break;
	case HEADING_MINUS_Y:
	case HEADING_MINUS_X:
		if (current_object->screen_x <= current_object->chaser.screen_threshold)
			return current_object->chaser.base_speed;
		break;
	default:
		return 0u;
	}
	current_object->chaser.wait_timer = 0;
	if (current_object->chaser.holding_back != 0u)
		group_leader_end_hold();
	return group_leader_catch_up_speed();
}

/* Sets chaser_speed: base_speed while the leader is past screen_threshold on the screen, else the camera's
   speed * catch_up_factor / 256, at least base_speed (which also ends a hold-back, as do 768 of scroll or
   hold_timer running out). The leader moves by it along its direction unless waiting or the screen is
   grey. */
void group_leader_move_step(void)
{
	uint16_t speed = 0;

	project_object();
	if (current_object->chaser.holding_back == 0u)
		speed = group_leader_speed_by_screen();
	else if ((int16_t)(game->scroll_position - current_object->chaser.hold_start_position) >= 768)
	{
		group_leader_end_hold();
		speed = group_leader_catch_up_speed();
	}
	else
	{
		if (game->no_player_in_play != 0u)
			current_object->chaser.hold_timer = 255u;
		if (current_object->chaser.hold_timer-- == 0u)
		{
			group_leader_end_hold();
			speed = group_leader_catch_up_speed();
		}
		else
			speed = group_leader_speed_by_screen();
	}
	game->chaser_speed = speed;
	if (current_object->chaser.wait_timer > 0 || game->grey_screen_active != 0u)
		return;
	switch (current_object->direction)
	{
	case HEADING_PLUS_Y:
	case HEADING_PLUS_Y_TOO:
		current_object->y += (uint32_t)game->chaser_speed << 12;
		break;
	case HEADING_MINUS_Y:
		current_object->y -= (uint32_t)game->chaser_speed << 12;
		break;
	case HEADING_PLUS_X:
		current_object->x += (uint32_t)game->chaser_speed << 12;
		break;
	case HEADING_MINUS_X:
		current_object->x -= (uint32_t)game->chaser_speed << 12;
		break;
	}
}

/* Spawns the stage's bridge_spawns records as the scroll reaches them; the first call also clears the
   bridges' plank counts and the group slots. A record builds a bridge's planks, on a free bridge or a given
   one, or spawns a group leader. */
void spawn_bridge_groups(void)
{
	const struct group_spawn_record *record = NULL;
	struct object *leader = NULL;
	uint32_t init_flags = game->stage_init_flags;

	game->stage_init_flags = init_flags | INIT_BRIDGE_GROUPS;
	if ((init_flags & INIT_BRIDGE_GROUPS) == 0u)
	{
		game->unused_group_spawn_word_2 = 0u;
		game->unused_group_spawn_word = 0u;
		game->unused_group_spawn_word_3 = 1u;
		game->bridge_spawn_cursor = record_at(bridge_spawns_data, bridge_spawns[game->stage]);
		game->bridge_0_plank_count = 0u;
		game->bridge_1_plank_count = 0u;
		memset(game->bridge_slots, 0, sizeof game->bridge_slots);
		memset(game->group_slots, 0, sizeof game->group_slots / 2u);    /* (only the first half) */
	}
	for (;;)
	{
		record = game->bridge_spawn_cursor;
		if (game->scroll_position < record->position)
			return;
		switch (record->kind)
		{
		case BRIDGE_SPAWN_FREE_BRIDGE:
			spawn_group_on_free_bridge(record);
			return;
		case BRIDGE_SPAWN_BRIDGE_0:
			game->group_bridge_number = 0u;
			build_bridge(record, &game->bridge_0_plank_count);
			return;
		case BRIDGE_SPAWN_BRIDGE_1:
			game->group_bridge_number = 1u;
			build_bridge(record, &game->bridge_1_plank_count);
			return;
		}
		leader = spawn_group_leader((const void *)&record->leader);
		if (leader == NULL)
			return;
		game->bridge_spawn_cursor = record_at(record, SHORT_RECORD_BYTES);
	}
}

/* The planks go to bridge 0 if it has none, else to bridge 1 if that has none, else the record waits.
   The original's bug: its wait for free objects reads the wrong member of the record, so it never waits. */
void spawn_group_on_free_bridge(const struct group_spawn_record *record)
{
	uint16_t *plank_count = NULL;

	if (game->free_object_count < (int16_t)(record->floor_block >> 16))
		return;
	if (game->bridge_0_plank_count == 0u)
	{
		game->group_bridge_number = 0u;
		plank_count = &game->bridge_0_plank_count;
	}
	else if (game->bridge_1_plank_count == 0u)
	{
		game->group_bridge_number = 1u;
		plank_count = &game->bridge_1_plank_count;
	}
	else
		return;
	(*plank_count)++;
	game->group_member_number = 0u;
	build_bridge(record, plank_count);
}

/* A bridge plank from its record (bridge_plank_record), at
   group_member_x/y (which move on a step), on the group's floor block and linked to the plank before
   (previous_member). */
static void init_bridge_plank(struct object *plank)
{
	const struct bridge_plank_record *plank_record = record_at(bridge_plank_records_data, game->bridge_plank_record);
	const struct floor_block *block = NULL;
	const struct floor_block_type *block_type = NULL;

	plank->x_int = game->group_member_x;
	plank->x_fraction = 0u;
	game->group_member_x += game->group_step_x;
	plank->y_int = game->group_member_y;
	plank->y_fraction = 0u;
	game->group_member_y += game->group_step_y;
	plank->kind = game->bridge_plank_record;
	set_sprite_of_table(plank, &plank_record->sprite_flags);
	plank->handler = function_of(plank_record->handler);
	plank->animation = data_link(plank_record->animation);
	if ((game->group_member_number & 1u) != 0u)
		plank->animation = data_link(plank_record->odd_member_animation);
	plank->hitbox_size_x = plank_record->hitbox_size_x;
	plank->hitbox_size_y = plank_record->hitbox_size_y;
	plank->group_member.depth_offset = plank_record->depth_offset;
	plank->sprite_offset_x = 46;
	plank->sprite_offset_y = 17;
	plank->member_state = 0u;
	game->group_member_number++;
	plank->member_number = game->group_member_number;
	plank->floor_block = game->group_floor_block;
	plank->bridge = game->group_bridge_number;
	plank->direction = game->group_direction;
	plank->parent = game->group_leader;
	plank->group_member.previous_member = game->group_previous_member;
	game->group_previous_member = plank;
	block = floor_block_at_offset(plank->floor_block);
	plank->z_int = block->height;
	plank->z_fraction = 0u;
	plank->floor_z = plank->z;
	plank->bridge_plank_height = plank->z;
	plank->floor_slope = block->slope;
	block_type = &floor_types[block->type_index];
	plank->floor_type = block_type->floor_type;
	plank->floor_attribute = block_type->floor_attribute;
	plank->flags = 0u;
	plank->group_member.last_mark = 0u;
	plank->group_member.group_slot = game->group_slot_index;
	plank->group_member.takes_slot = game->group_takes_slot;
}

/* Builds bridge group_bridge_number's planks when the scroll is within 256 past the record (else skips it): a
   row on the floor block; plank_count + the member count, and the last plank is marked and kept in
   bridge_0/1_last_plank. The original's bug: free objects are never checked, and with none left it goes on
   writing over the last plank made. */
void build_bridge(const struct group_spawn_record *record, uint16_t *plank_count)
{
	struct object *plank = NULL;
	uint32_t slot = 0;

	if (game->free_object_count == 0)
		return;
	if ((uint16_t)(game->scroll_position - record->position) < 256u)
	{
		game->group_leader = game->group_leaders[record->leader];
		game->group_takes_slot = record->takes_slot;
		game->group_floor_block = record->floor_block;
		game->group_member_count = record->member_count;
		game->group_previous_member = NULL;
		*plank_count += game->group_member_count;
		game->group_step_x = record->step_x;
		game->group_step_y = record->step_y;
		game->group_direction = record->direction;
		game->group_member_x = record->member_x;
		game->group_member_y = record->member_y;
		game->bridge_plank_record = record->member_template;
		if (game->group_takes_slot != 0u)
		{
			/* the first free bridge slot, or the last one */
			for (slot = 0u; slot < 63u && game->bridge_slots[slot] != 0u; slot++)
				;
			game->bridge_slots[slot] = 1u;
			game->group_slot_index = slot;
		}
		do
		{
			plank = object_or_held(allocate_object_outside_loop(), plank);
			init_bridge_plank(plank);
		} while (game->group_member_count-- > 1);
		plank->group_member.last_mark = 0xFFu;
		if (game->group_bridge_number != 0u)
			game->bridge_1_last_plank = plank;
		else
			game->bridge_0_last_plank = plank;
	}
	game->bridge_spawn_cursor = record + 1;
}

/* Empties the object list and the free lists of objects and pieces. Called when the game mode changes. */
void reset_objects(void)
{
	reset_object_list();
	reset_piece_list();
	run_objects();
}

/* Runs every object once, from the one after last_object round to last_object: object_cursor and
   current_object are each in turn and its handler is called; a handler that deletes its object moves
   object_cursor back. */
void CONSOLE_ORIGINAL(run_objects)(void)
{
	if (game->object_count == 0u)
		return;
	first_object = game->first_object;
	last_object = game->last_object;
	object_cursor = last_object;
	do
	{
		object_cursor = object_cursor->next;
		current_object = object_cursor;
		current_object->handler();
	} while (object_cursor != last_object);
	game->first_object = first_object;
	game->last_object = last_object;
}

/* Empties the object list, and all 128 objects are free. */
void reset_object_list(void)
{
	int i = 0;

	game->first_object = &game->objects[0];
	game->last_object = &game->objects[0];
	game->free_object_count = 128;
	for (i = 0; i < 128; i++)
		game->free_objects[i] = &game->objects[i];
	game->object_count = 0u;
}

/* What each kind of object has of its own starts at 0 in an object or a piece just taken. The members all of them have
   stay as the last one there left them. */
static void clear_kind_members(struct object *object)
{
	memset(&object->move_object_projected, 0, sizeof *object - offsetof(struct object, move_object_projected));
}

/* Takes an object off the free list without linking it into the object list; NULL when none is free. */
struct object *take_free_object(void)
{
	struct object *object = NULL;

	if (game->free_object_count == 0)
		return NULL;
	object = game->free_objects[game->free_object_count - 1];
	game->free_object_count--;
	clear_kind_members(object);
	return object;
}

/* allocate_object, or with no object in use takes one and starts the list with it, linked to itself. */
struct object *allocate_object_or_start_list(void)
{
	struct object *object = NULL;

	if (game->object_count != 0u)
		return allocate_object();
	object = game->free_objects[game->free_object_count - 1];
	game->free_object_count--;
	clear_kind_members(object);
	game->first_object = object;
	first_object = object;
	last_object = object;
	link_object(object);
	return object;
}

/* Takes a free object and links it at the end of the object list; NULL when none is free. */
struct object *allocate_object(void)
{
	struct object *object = take_free_object();

	if (object != NULL)
		link_object(object);
	return object;
}

/* Links object at the end of the circular list and makes it last_object. */
void link_object(struct object *object)
{
	object->previous = last_object;
	last_object->next = object;
	first_object->previous = object;
	object->next = first_object;
	game->last_object = object;
	last_object = object;
	game->object_count++;
}

/* Unused: allocate_object, but linked right after the current object instead of at the end. */
void allocate_object_after_current(void)
{
	struct object *new_object = take_free_object(), *next_object = NULL;

	if (new_object == NULL)
		return;
	next_object = current_object->next;
	current_object->next = new_object;
	next_object->previous = new_object;
	new_object->previous = current_object;
	new_object->next = next_object;
	game->object_count++;
	if (last_object == current_object)
		last_object = new_object;
}

/* Deletes the object at object_cursor: unlinks and frees it, and moves object_cursor back to the one before,
   so run_objects goes on with the right next one. */
void delete_current_object(void)
{
	struct object *previous_object = NULL, *next_object = NULL;

	game->object_count--;
	previous_object = object_cursor->previous;
	next_object = object_cursor->next;
	previous_object->next = next_object;
	next_object->previous = previous_object;
	if (object_cursor == first_object)
		first_object = next_object;
	if (object_cursor == last_object)
		last_object = previous_object;
	current_object = object_cursor;
	object_cursor = previous_object;
	push_free_object();
}

/* Puts current_object back on the free list. */
void push_free_object(void)
{
	game->free_object_count++;
	game->free_objects[game->free_object_count - 1] = object_or_first(current_object);
}

/* Unused: delete_object of the object after the current one (its next). */
void delete_next_object(void)
{
	delete_object(current_object->next);
}

/* Unlinks object from the object list and puts it on the free list. Returns the one before it; object_cursor
   is left alone. */
void unlink_and_free_object(struct object *object)
{
	struct object *previous_object = object->previous;
	struct object *next_object = NULL;

	game->object_count--;
	next_object = object->next;
	next_object->previous = previous_object;
	previous_object->next = next_object;
	if (object == first_object)
		first_object = next_object;
	if (object == last_object)
		last_object = previous_object;
	game->free_object_count++;
	game->free_objects[game->free_object_count - 1] = object_or_first(object);
}

/* unlink_and_free_object, for the calls that do not want the object before it. */
void delete_object(struct object *object)
{
	unlink_and_free_object(object);
}

/* All 255 pieces are free. */
void reset_piece_list(void)
{
	int i = 0;

	game->free_piece_count = 255;
	for (i = 0; i < 255; i++)
		game->free_pieces[i] = &game->object_pieces[i];
}

/* Takes a free piece (pieces are never in the object list); NULL when none is free. */
struct object *allocate_piece(void)
{
	struct object *object = NULL;

	if (game->free_piece_count == 0)
		return NULL;
	object = game->free_pieces[game->free_piece_count - 1];
	game->free_piece_count--;
	clear_kind_members(object);
	return object;
}

/* Puts a piece back on the free list. */
void free_piece(struct object *piece)
{
	game->free_piece_count++;
	game->free_pieces[game->free_piece_count - 1] = object_or_first(piece);
}
