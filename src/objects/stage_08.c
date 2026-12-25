/**
 *    Name:        objects/stage_08.c
 *    Description: stage 8's objects, the lava: the treadmill that raises a gate, the flame jets, the rock wall, the collapsing log bridge, the burning boulders and embers, the carriers and the seesaw, the metal platform and the fire wall, the fire trenches, the lava flow under the hanging bridge, the rock slabs and the lava columns
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* the treadmill's flags bit: its gate is up */
#define GATE_UP 1u

/* the flags bit of the bridge fire and the lava flow once they have had their first frame */
#define FIRST_FRAME_DONE 0x80000000u

/* the group_slots bit that fires a row of lava rocks, the other bits its delay */
#define SLOT_FIRED 0x8000u

/* the screen line of the current object's projected y at the height z (both 16.16) */
static int32_t screen_line_at(int32_t z)
{
	return ((int32_t)((uint32_t)current_object->projected_y + z) >> 16) - game->view_y;
}

/* a sprite of many parts, listed in a piece of its own */
static bool has_part_list(void)
{
	return (current_object->sprite_flags & 0xD000u) == 0xD000u;
}

/* an object's part list, to write its parts */
static struct sprite_part_list *part_list_of(const struct object *object)
{
	return (struct sprite_part_list *)(uintptr_t)object->part_list;
}

/* gives back the piece that lists the current object's parts */
static void free_part_list(void)
{
	free_piece(part_list_holder(current_object->part_list));
}

/* nobody in play, a mishap or a player dropping in: what chases them holds back */
static bool chase_held_back(void)
{
	return game->no_player_in_play != 0u || game->player_mishap != 0u || game->player_dropping_in != 0u;
}

/* how far the camera has scrolled since start */
static int16_t scrolled_since(uint16_t start)
{
	return game->scroll_position - start;
}

/* a chaser's speed off the camera's: camera_speed * catch_up_factor >> 8, the product in 16 bits */
static int16_t catch_up_speed(uint16_t camera_speed, uint16_t catch_up_factor)
{
	return (uint16_t)((uint32_t)camera_speed * catch_up_factor) >> 8;
}

/* floor_slope_factors' entry of the current object's slope, 0 on the flat */
static uint32_t current_floor_slope_factor(void)
{
	if (current_object->floor_slope == 0u)
		return 0u;
	return floor_slope_factors[current_object->floor_slope * 2u];
}

/* the burning boulder's rumble timer: rumble_timer and the low part of start_delay */
static void burning_boulder_set_rumble(uint16_t value)
{
	current_object->burning_boulder.rumble_timer = value;
	current_object->burning_boulder.start_delay = (current_object->burning_boulder.start_delay & 0xFF00u) | (value >> 8u);
}

/* the end of a burning boulder's hold: its threshold and speed again, slow for 120 frames */
static void burning_boulder_release(void)
{
	current_object->chaser.holding_back = 0u;
	current_object->chaser.screen_threshold = current_object->chaser.saved_threshold;
	current_object->chaser.base_speed = current_object->chaser.saved_base_speed;
	current_object->burning_boulder.slow_timer = 120;
	current_object->burning_boulder.rumble_timer = 0u;
}

/* the burning boulder's base_speed, 16 while slow_timer runs */
static int16_t burning_boulder_base_speed(void)
{
	if (current_object->burning_boulder.slow_timer != 0)
		return 0x10;
	return current_object->chaser.base_speed;
}

/* a rolling boulder's animation, at the rate of its speed; still at speed 0 */
static void burning_boulder_roll_animation(uint16_t speed)
{
	uint32_t level = speed >> 4;

	if (speed == 0u)
		return;
	if (level > 5u)
		level = 5u;
	current_object->animation_speed = burning_boulder_roll_rates[level];
	animate();
}

/* an ember source's move of the frame, the way its floor block goes */
static void ember_emitter_step(void)
{
	uint32_t move_step = 0;

	compute_camera_slope_speed(current_floor_slope_factor());
	move_step = game->camera_slope_speed >> 7;
	switch (current_object->ember_emitter.travel_direction)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_FULL_TURN:
		current_object->y -= move_step;
		break;
	case QUARTER_X_UP:
		current_object->x += move_step;
		break;
	case QUARTER_Y_UP:
		current_object->y += move_step;
		break;
	case QUARTER_X_DOWN:
		current_object->x -= move_step;
		break;
	}
}

/* a breaking rock wall until its last frame (13): the next frame every third one, the rings dropped at the
   fifth */
static void rock_wall_crumble(void)
{
	if (current_object->rock_wall.break_frame >= 13)
		return;
	current_object->rock_wall.frame_count++;
	if (current_object->rock_wall.frame_count > 2)
	{
		current_object->rock_wall.break_frame++;
		current_object->sprite_frame = rock_wall_break_frames[current_object->rock_wall.break_frame];
		current_object->rock_wall.frame_count = 0;
		if (current_object->rock_wall.break_frame == 5 && current_object->spawn_arg_1 != 0u)
		{
			game->rings_to_release = current_object->spawn_arg_1;
			game->released_ring_angle = current_object->spawn_arg_2;
			game->released_ring_flip = 0u;
			game->released_rings_random = 0u;
			drop_rings();
		}
	}
	add_to_touchable_list();
}

/* the camera's ground speed * the bridge fire's catch_up_factor >> 8, at least its base_speed */
static int16_t bridge_fire_chase_speed(void)
{
	int16_t speed = 0;

	compute_camera_ground_speed();
	speed = catch_up_speed(game->camera_ground_speed_int, current_object->chaser.catch_up_factor);
	if (speed <= current_object->chaser.base_speed)
		return current_object->chaser.base_speed;
	return speed;
}

/* the screen line of the bridge fire's top */
static int16_t bridge_fire_top_line(void)
{
	return current_object->screen_y - current_object->hitbox_height;
}

/* the height of the bridge fire's top */
static int16_t bridge_fire_top_z(void)
{
	return current_object->z_int - current_object->hitbox_height;
}

/* the bridge fire's climb speed of the frame; ends its hold after 768 of scroll, after hold_timer or once
   its top is below screen_threshold */
static int16_t bridge_fire_climb_speed(void)
{
	if (current_object->chaser.holding_back == 0u)
	{
		if (bridge_fire_top_line() <= current_object->chaser.screen_threshold)
			return current_object->chaser.base_speed;
		return bridge_fire_chase_speed();
	}
	if (scrolled_since(current_object->chaser.hold_start_position) < 768)
	{
		if (game->no_player_in_play != 0u)
			current_object->chaser.hold_timer = 0xFFu;
		if (current_object->chaser.hold_timer-- != 0u && bridge_fire_top_line() <= current_object->chaser.screen_threshold)
			return current_object->chaser.base_speed;
	}
	current_object->chaser.holding_back = 0u;
	current_object->chaser.screen_threshold = current_object->chaser.saved_threshold;
	current_object->chaser.base_speed = current_object->chaser.saved_base_speed;
	return bridge_fire_chase_speed();
}

/* the bridge fire's x and y from its projected point, its top (stage_trigger_bits, once) and its touch
   box */
static void bridge_fire_touch(void)
{
	uint32_t point_x = current_object->machine_fire.fixed_projected_x, point_y = current_object->projected_y * 2;

	unproject_point(&point_x, &point_y);
	current_object->x = point_x;
	current_object->y = point_y;
	if (current_object->player == 0u && bridge_fire_top_z() <= 1332)
	{
		game->stage_trigger_bits = 0xFFFFFFFFu;
		current_object->player = 0xFFu;
	}
	add_to_touchable_list();
}

/* the camera's ground speed * the lava flow's catch_up_factor >> 8, at least its base_speed */
static int16_t lava_flow_chase_speed(void)
{
	int16_t speed = 0;

	compute_camera_ground_speed();
	speed = catch_up_speed(game->camera_ground_speed_int, current_object->chaser.catch_up_factor);
	if (speed <= current_object->chaser.base_speed)
		return current_object->chaser.base_speed;
	return speed;
}

/* the lava flow's speed of the frame; ends its hold after 768 of scroll, after hold_timer or once it is
   left of screen_threshold */
static int16_t lava_flow_speed(void)
{
	if (current_object->chaser.holding_back == 0u)
	{
		if (current_object->chaser.screen_threshold <= current_object->screen_x)
			return current_object->chaser.base_speed;
		return lava_flow_chase_speed();
	}
	if (scrolled_since(current_object->chaser.hold_start_position) < 768)
	{
		if (game->no_player_in_play != 0u)
			current_object->chaser.hold_timer = 0xFFu;
		if (current_object->chaser.hold_timer-- != 0u && current_object->chaser.screen_threshold <= current_object->screen_x)
			return current_object->chaser.base_speed;
	}
	current_object->chaser.holding_back = 0u;
	current_object->chaser.screen_threshold = current_object->chaser.saved_threshold;
	current_object->chaser.base_speed = current_object->chaser.saved_base_speed;
	return lava_flow_chase_speed();
}

/* a lava rock starts to rise once its group_slots entry has fired, which also gives its delay */
static void lava_rock_take_slot(void)
{
	uint16_t entry = 0;

	if (current_object->rock_takes_slot == 0u)
		return;
	entry = game->group_slots[current_object->group_member.group_slot];
	if ((entry & SLOT_FIRED) != 0u)
	{
		current_object->lava_rock.erupt_delay = entry & 0x7FFFu;
		current_object->lava_rock.rise_limit = 0u;
		current_object->member_state++;
		current_object->speed_z = -0x10000;
	}
}

/* a lava rock starts to rise when the leader is close, else by its slot */
static void lava_rock_watch(bool leader_close)
{
	if (!leader_close)
	{
		lava_rock_take_slot();
		return;
	}
	current_object->lava_rock.rise_limit = 16u;
	current_object->member_state++;
	current_object->speed_z = -0x10000;
}

/* a waiting lava rock's frame when on screen: its glow, the platform and the sprite */
static void lava_rock_draw(void)
{
	if (current_object->screen_x < -168 || current_object->screen_x >= 320)
		return;
	if (has_part_list())
		cycle_part_palettes();
	else
		cycle_sprite_palette();
	add_to_platform_list();
	current_object->draw_depth = current_object->screen_y + current_object->group_member.depth_offset - current_object->sprite_offset_y;
	queue_sprite_at_depth(current_object->draw_depth);
}

/* the lava column under an erupting rock, two under a multi-part one */
static void lava_rock_spawn_columns(void)
{
	spawn_lava_column();
	if (has_part_list())
	{
		current_object->x_int += 113;
		spawn_lava_column();
		current_object->x_int -= 113;
	}
}

/* a half of the treadmill's gate at (dx, dy) from it, and the chain piece over it, which is returned */
static struct object *treadmill_set_gate_half(struct object *half, int16_t dx, int16_t dy, handler_function handler)
{
	struct object *chain = NULL;

	copy_position_to(half);
	half->projected_x += dx;
	half->projected_y_int += dy;
	half->sprite_frame = 0x7340u;
	half->sprite_palette = 0x5190u;
	half->flags |= FLAG_BOX;
	half->hitbox_size_x = 30u;
	half->hitbox_size_y = 113u;
	half->hitbox_offset_x = 17;
	half->hitbox_offset_y = -92;
	half->hitbox_height = 80u;
	half->kind = CONTACT_SOLID_STURDY;
	half->handler = handler;
	chain = half->child;
	chain->sprite_frame = 0x6460u;
	chain->sprite_palette = 0x5170u;
	return chain;
}

/* Sets up the treadmill: the belt, the roller (treadmill_roller_update), the gate's first half
   (treadmill_gate_update) and its other half (treadmill_gate_half_update), each with a piece. */
void treadmill_init(void)
{
	struct object *last = NULL;
	struct object *roller = NULL, *roller_part = NULL, *gate = NULL, *gate_top = NULL, *gate_half = NULL;

	current_object->sprite_frame = 0x72B0u;
	current_object->sprite_palette = 0x5150u;
	current_object->sprite_flags = SPRITE_ANCHOR_HANGING;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 16u;
	current_object->hitbox_size_y = 233u;
	current_object->hitbox_offset_x = -21;
	current_object->hitbox_offset_y = 76;
	current_object->hitbox_height = 32u;
	current_object->kind = CONTACT_TREADMILL;
	current_object->handler = treadmill_update;
	game->spawn_count = 2u;
	roller = spawn_object_with_pieces(&last);
	object_cursor->child = roller;
	copy_position_to(roller);
	roller->projected_x += 39;
	roller->projected_y_int += 24;
	roller->sprite_frame = 0x72F0u;
	roller->sprite_palette = 0x5160u;
	roller->sprite_flags = 0u;
	roller->flags |= FLAG_BOX;
	roller->hitbox_size_x = 98u;
	roller->hitbox_size_y = 40u;
	roller->hitbox_offset_x = -58;
	roller->hitbox_offset_y = -14;
	roller->hitbox_height = 20u;
	roller->kind = CONTACT_SOLID_STURDY;
	roller->handler = treadmill_roller_update;
	roller_part = roller->child;
	roller_part->sprite_frame = 0x7310u;
	roller_part->sprite_palette = 0x5170u;
	game->spawn_count = 2u;
	/* none free: the roller's part is written as the gate */
	gate = object_or_held(spawn_object_with_pieces(&last), roller_part);
	roller_part->child = gate;
	gate_top = treadmill_set_gate_half(gate, 115, 49, treadmill_gate_update);
	game->spawn_count = 2u;
	gate_half = object_or_held(spawn_object_with_pieces(&last), gate_top);
	gate_top->child = gate_half;
	gate_half->parent = gate;
	treadmill_set_gate_half(gate_half, 195, 89, treadmill_gate_half_update);
}

/* The treadmill: the summed speed of the players running on it, in whole pixels less spawn_arg_1, picks
   speed_z from treadmill_lift_forces (the gate's lift) and turns the belt (belt_phase,
   treadmill_belt_sprites). Drawn under everything; in the zone list until the gate is up. */
void treadmill_update(void)
{
	uint32_t total_speed = 0;
	int player = 0;

	unproject_object();
	if (delete_if_off_screen())
		return;
	current_object->speed_z = 0;
	for (player = 2; player >= 0; player--)
	{
		if (game->players[player].state == PLAYER_IN_ZONE)
			total_speed += game->players[player].object->speed;
	}
	if (total_speed != 0u)
	{
		int32_t speed_level = ((total_speed >> 24) & 0xFu) - current_object->spawn_arg_1;

		if (speed_level < 0)
			speed_level = 0;
		current_object->speed_z = treadmill_lift_forces[speed_level];
		current_object->treadmill_update.belt_phase += speed_level * 9;
		current_object->treadmill_update.belt_phase &= 0x7Fu;
		current_object->sprite_frame = treadmill_belt_sprites[current_object->treadmill_update.belt_phase >> 4];
	}
	queue_sprite_in_bucket(0xFFu);
	if ((current_object->flags & GATE_UP) == 0u)
		add_to_zone_list();
	current_object->flags &= ~FLAG_IN_ZONE;
}

/* The treadmill's roller: its frame and its piece's (16 right, 8 up) from treadmill_roller_sprites and
   treadmill_roller_part_sprites by the treadmill's belt_phase >> 5; touchable, kept at full health. */
void treadmill_roller_update(void)
{
	uint32_t roller_step = 0;

	unproject_object();
	roller_step = current_object->parent->treadmill_update.belt_phase >> 5;
	current_object->sprite_frame = treadmill_roller_sprites[roller_step];
	queue_sprite();
	current_object = current_object->child;
	current_object->sprite_frame = treadmill_roller_part_sprites[roller_step];
	current_object->screen_x = object_cursor->screen_x + 16;
	current_object->screen_y = object_cursor->screen_y - 8;
	queue_sprite_at_depth(object_cursor->screen_y + 2);
	current_object = object_cursor;
	current_object->health = 127;
	add_to_touchable_list();
}

/* a gate half and, on top of everything, its chain piece 99 above; touchable, kept at full health */
static void treadmill_gate_draw(void)
{
	queue_sprite_at_depth(screen_line_at(current_object->previous_floor_z) - 37);
	current_object = object_cursor->child;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y - 99;
	queue_sprite_in_bucket(0u);
	current_object = object_cursor;
	current_object->health = 127;
	add_to_touchable_list();
}

/* The gate's first half: falls (fall_to_floor) with the treadmill's speed_z taken off (its lift) and
   stops 40 above its floor, where it sets the treadmill's GATE_UP (sound 30 once); while moving, sounds
   30 and 12. */
void treadmill_gate_update(void)
{
	int16_t height = 0;
	struct object *treadmill = NULL;

	move_object_projected();
	fall_to_floor();
	current_object->speed_z -= current_object->parent->speed_z;
	height = current_object->floor_z_int - current_object->z_int;
	if (height != 0x28)
	{
		if (current_object->speed < current_object->speed_z)
		{
			current_object->speed = current_object->speed_z + 0x3C000;
			if (current_object->treadmill_gate_update.sound_1e_timer-- == 0u)
			{
				play_sound(SOUND_CLANK);
				current_object->treadmill_gate_update.sound_1e_timer = 20u;
			}
		}
		else if (current_object->speed_z != 0)
		{
			current_object->speed = current_object->speed_z - 0x3C000;
			if (current_object->treadmill_gate_update.sound_c_timer-- == 0u)
			{
				play_sound(SOUND_GATE_MOVE);
				current_object->treadmill_gate_update.sound_c_timer = 60u;
			}
		}
	}
	treadmill = current_object->parent;
	treadmill->flags &= ~GATE_UP;
	if (height >= 0x28)
	{
		treadmill->flags |= GATE_UP;
		if (current_object->speed_z != 0 && current_object->treadmill_gate_update.reached_top == 0u)
		{
			play_sound(SOUND_CLANK);
			current_object->treadmill_gate_update.reached_top = 1u;
		}
		current_object->speed_z = 0;
	}
	treadmill_gate_draw();
}

/* The gate's other half: takes the first half's z and is drawn like it. */
void treadmill_gate_half_update(void)
{
	object_cursor->z = object_cursor->parent->z;
	current_object = object_cursor;
	unproject_object();
	treadmill_gate_draw();
}

/* Sets up a flame jet: the nozzle (flame_jet_nozzle_sprites[spawn_arg_1], direction spawn_arg_2) with a
   shadow piece, and a flame (flame_jet_pilot) with 9 pieces, each smaller than the one before. The
   flame's start offset tests the shadow's spawn_arg_1. */
void flame_jet_init(void)
{
	uint8_t piece_frame = 0;
	uint16_t piece_scale = 0x180u;
	struct object *flame = NULL, *piece = NULL;

	current_object->sprite_frame = flame_jet_nozzle_sprites[current_object->spawn_arg_1];
	current_object->sprite_palette = 0x9180u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 76u;
	current_object->hitbox_size_y = 6u;
	current_object->hitbox_offset_x = -26;
	current_object->hitbox_offset_y = -2;
	current_object->hitbox_height = 32u;
	current_object->kind = CONTACT_FLAME;
	current_object->direction = current_object->spawn_arg_2;
	current_object->handler = flame_jet_nozzle_update;
	current_object = current_object->child;
	current_object->sprite_frame = 0x6990u;
	current_object->sprite_palette = 0xDFFEu;
	current_object->sprite_flags = SPRITE_ANCHOR_HANGING;
	if (object_cursor->spawn_arg_1 != 0u)
		current_object->sprite_flags = SPRITE_FLIPS | 5u;
	game->spawn_count = 10u;
	flame = spawn_object_with_pieces(NULL);
	current_object = object_cursor->child;
	current_object->child = flame;
	copy_position_to(flame);
	if (current_object->spawn_arg_1 != 0u)
	{
		flame->projected_x -= 38;
		flame->projected_y_int -= 55;
	}
	flame->sprite_scale = 0x100;
	flame->spawn_arg_2 = 0x180u;
	flame->sprite_flags = 0u;
	flame->sprite_frame = 0x6910u;
	flame->sprite_palette = 0x47B0u;
	flame->flags |= FLAG_BOX;
	flame->hitbox_size_x = 60u;
	flame->hitbox_size_y = 6u;
	flame->hitbox_offset_x = 16;
	flame->hitbox_offset_y = -34;
	flame->hitbox_height = 32u;
	flame->kind = CONTACT_FLAME;
	flame->spawn_arg_1 = object_cursor->spawn_arg_1;
	flame->flame_jet.growth_rate = 0x200;
	flame->move_object_projected.growth_rate_high = 0u;
	current_object->direction = object_cursor->spawn_arg_2;
	flame->flame_jet.angle = 0x158u;
	flame->handler = flame_jet_pilot;
	if (flame->spawn_arg_1 != 0u)
	{
		flame->flame_jet.angle = 0x350u;
		flame->sprite_flags = 7u;
	}
	for (piece = flame->child; piece != NULL; piece = piece->child)
	{
		piece->sprite_frame = 0x6910u;
		piece->sprite_palette = 0x47B0u;
		piece->sprite_flags = flame->sprite_flags;
		piece_frame = (piece_frame + 1u) & 3u;
		piece->piece_frame = piece_frame;
		piece_scale -= 0x18u;
		piece->sprite_scale = piece_scale;
	}
}

/* Draws a flame jet's nozzle, removed off screen, and its shadow piece under everything. With spawn_arg_1
   0 the nozzle is the touchable part, its hitbox_size_y 1.5 times the flame front's screen distance; with
   spawn_arg_1 set it is drawn on top and the flame carries the touch box. */
void flame_jet_nozzle_update(void)
{
	unproject_object();
	if (delete_if_off_screen())
		return;
	if (current_object->spawn_arg_1 != 0u)
		queue_sprite_in_bucket(0u);
	else
	{
		uint16_t front_distance = 0;

		queue_sprite();
		current_object->health = 127;
		current_object = object_cursor->child;
		current_object = current_object->child;
		front_distance = (uint16_t)((current_object->projected_x - object_cursor->projected_x) * 3) >> 1;
		current_object = object_cursor;
		current_object->hitbox_size_y = front_distance;
		add_to_touchable_list();
	}
	current_object = current_object->child;
	if (object_cursor->spawn_arg_1 != 0u)
		place_sprite_near_cursor(3u, 25u);
	else
		place_sprite_near_cursor(1u, 1u);
	queue_sprite_in_bucket(0xFFu);
}

/* The pilot flame: until stage_trigger_bits is set, speed grows and shrinks to 0 again (growth_rate up,
   then down) through flame_jet_burn. Then sprite_scale = spawn_arg_2, a faster growth_rate and
   flame_jet_ignite. */
void flame_jet_pilot(void)
{
	if (game->stage_trigger_bits != 0u)
	{
		current_object->sprite_scale = current_object->spawn_arg_2;
		current_object->flame_jet.growth_rate = 0x380;
		current_object->handler = flame_jet_ignite;
		flame_jet_ignite();
		return;
	}
	if (current_object->flame_jet.growth_rate < 0)
	{
		if (current_object->speed <= 0)
		{
			current_object->flame_jet.growth_rate = 0x80;
			current_object->speed = 0;
		}
	}
	else if (current_object->speed > 0x666)
		current_object->flame_jet.growth_rate = -0x80;
	flame_jet_burn();
}

/* The jet fires: flame_jet_burn while speed grows to its full length, then growth_rate 0 and
   flame_jet_burn as the handler. */
void flame_jet_ignite(void)
{
	if (current_object->speed > 0xF000)
	{
		current_object->flame_jet.growth_rate = 0;
		current_object->handler = flame_jet_burn;
	}
	flame_jet_burn();
}

/* the flame's pieces, from the front back to the nozzle: a tenth of that line from each to the next */
static void flame_jet_draw_pieces(void)
{
	int16_t distance_x = 0, distance_y = 0;
	uint16_t step_x = 0, step_y = 0, piece_number = 0;
	const struct object *nozzle = object_cursor->parent;

	distance_x = nozzle->projected_x;
	distance_y = nozzle->projected_y_int;
	current_object = object_cursor;
	if (current_object->spawn_arg_1 == 0u)
	{
		distance_x -= 6;
		distance_y += 5;
	}
	else
		distance_y += 24;
	distance_x -= object_cursor->projected_x;
	distance_y -= object_cursor->projected_y_int;
	step_x = distance_x / 10;
	step_y = distance_y / 10;
	current_object = object_cursor->child;
	piece_number = 1u;
	do
	{
		current_object->sprite_frame = object_cursor->sprite_frame;
		place_sprite_near_cursor(step_x * piece_number, step_y * piece_number);
		current_object->direction++;
		current_object->direction &= 3u;
		current_object->sprite_frame = flame_jet_flame_sprites[current_object->piece_frame];
		current_object->piece_frame++;
		if (current_object->piece_frame > 4)
			current_object->piece_frame = 0;
		queue_sprite_at_depth(current_object->screen_y + 40);
		piece_number++;
		current_object = current_object->child;
	} while (current_object != NULL);
}

/* The flame of a flame jet: its front sits at the nozzle + speed along angle (speed grows by
   growth_rate), flickering through flame_jet_flame_sprites; with spawn_arg_1 set it is the touchable
   part (hitbox_size_y = its screen distance from the nozzle). Once stage_trigger_bits is set its 9
   pieces fill the line back to the nozzle. */
void flame_jet_burn(void)
{
	int16_t line = 0;
	const struct object *nozzle = NULL;

	current_object->speed += current_object->flame_jet.growth_rate;
	direction_to_speed(current_object->speed, current_object->flame_jet.angle, &current_object->speed_x, &current_object->speed_y);
	nozzle = object_cursor->parent;
	object_cursor->projected_x = nozzle->projected_x;
	object_cursor->projected_y = nozzle->projected_y;
	current_object = object_cursor;
	if (current_object->spawn_arg_1 == 0u)
	{
		current_object->projected_x += 12;
		current_object->projected_y_int += 6;
	}
	else
	{
		current_object->projected_x -= 22;
		current_object->projected_y_int += 13;
	}
	move_object_projected();
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_object->flame_jet.frame_phase++;
	current_object->flame_jet.frame_phase &= 3u;
	current_object->sprite_frame = flame_jet_flame_sprites[current_object->flame_jet.frame_index];
	current_object->flame_jet.frame_index++;
	if (current_object->flame_jet.frame_index > 4)
		current_object->flame_jet.frame_index = 0;
	line = current_object->screen_y;
	current_object->screen_y -= 40;
	queue_sprite_at_depth(line);
	if (current_object->spawn_arg_1 != 0u)
	{
		const uint16_t front_distance = object_cursor->parent->projected_x - object_cursor->projected_x;

		current_object = object_cursor;
		current_object->health = 127;
		current_object->hitbox_size_y = front_distance;
		add_to_touchable_list();
	}
	if (game->stage_trigger_bits != 0u)
		flame_jet_draw_pieces();
}

/* Sets up a rock wall (solid and sturdy) and its two sparkle parts; then rock_wall_update. */
void rock_wall_init(void)
{
	current_object->sprite_frame = 0x7C18u;
	current_object->sprite_palette = 0x87C0u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 24u;
	current_object->hitbox_size_y = 77u;
	current_object->hitbox_offset_x = 9;
	current_object->hitbox_offset_y = -57;
	current_object->hitbox_height = 180u;
	current_object->kind = CONTACT_SOLID_STURDY;
	current_object->rock_wall.frame_count = 2;
	current_object->handler = rock_wall_update;
	current_object = current_object->child;
	current_object->sprite_palette = 0x8A10u;
	current_object = current_object->child;
	current_object->sprite_palette = 0x8A10u;
}

/* A rock wall: touched by an attacking player it crumbles open, a rock_wall_break_frames frame every 3
   frames, dropping spawn_arg_1 rings at angle spawn_arg_2 at the fifth. While whole its two parts sparkle
   and glint, pausing twinkle_delay (30) frames after each glint; a part's direction counts the frames to
   its next picture. */
void rock_wall_update(void)
{
	unproject_object();
	if (delete_if_off_screen())
		return;
	if (current_object->rock_wall.breaking != 0u)
		rock_wall_crumble();
	else if ((current_object->flags & FLAG_TOUCHED) == 0u || (current_object->touched_by->flags & FLAG_ATTACKING) == 0u)
		add_to_touchable_list();
	else
	{
		current_object->rock_wall.breaking = 1u;
		rock_wall_crumble();
	}
	queue_sprite_in_bucket(0xFFu);
	if (current_object->rock_wall.break_frame >= 1)
		return;
	if (current_object->rock_wall.twinkle_delay-- != 0u)
		return;
	current_object->rock_wall.twinkle_delay = 0u;
	current_object = current_object->child;
	if (current_object->direction-- == 0u)
	{
		current_object->direction = 2u;
		current_object->sprite_frame = rock_wall_sparkle_frames[current_object->piece_frame];
		current_object->piece_frame++;
		if (current_object->piece_frame > 25)
			current_object->piece_frame = 0;
	}
	place_sprite_near_cursor(8u, -21);
	queue_sprite_at_depth(object_cursor->screen_y - 1);
	current_object = current_object->child;
	if (current_object->direction-- == 0u)
	{
		current_object->direction = 4u;
		current_object->sprite_frame = rock_wall_glint_frames[rock_wall_glint_steps[current_object->piece_frame]];
		current_object->piece_frame++;
		if (current_object->piece_frame > 19)
		{
			current_object->piece_frame = 0;
			object_cursor->rock_wall.twinkle_delay = 30u;
		}
	}
	place_sprite_near_cursor(5u, -47);
	queue_sprite_at_depth(object_cursor->screen_y - 1);
}

/* collapsing_bridge_plank.state; nothing sets the last one */
enum
{
	PLANK_SETUP,
	PLANK_IN_BRIDGE,
	PLANK_HANGING,
	PLANK_SETUP_UNUSED,
};

/* the flags bit of the first plank once the bridge has stopped swinging */
#define PLANK_STILL 1u

/* a plank's first frame: at rest, its roll animation offset by its place in the bridge */
static void bridge_plank_setup(void)
{
	uint8_t start_frame = 0;

	current_object->member_state++;
	current_object->collapsing_bridge_plank.angle = 0x3000000u;
	current_object->sprite_offset_x = -4;
	current_object->sprite_offset_y = -4;
	current_object->collapsing_bridge_plank.angle_speed = 0;
	current_object->collapsing_bridge_plank.swing_count = 0u;
	current_object->member_number--;
	current_object->collapsing_bridge_plank.roll_timer = 0u;
	current_object->collapsing_bridge_plank.roll_frames = current_object->member_number * 2u;
	current_object->animation = collapsing_bridge_plank_animation_data;
	start_frame = current_object->member_number & 7u;
	current_object->animation_frame = start_frame;
	current_object->animation_speed = 3;
	current_object->animation_timer = start_frame & 3u;
	if (current_object->member_number == 0u)
	{
		game->bridge_swing_angle = 0;
		game->bridge_swing_speed = 0;
	}
	project_object();
}

/* a plank of the standing bridge: a platform that eases down with its sag (its height kept in speed_x),
   until the players ride the collapse */
static void bridge_plank_stand(void)
{
	const uint16_t *sags = game->bridge_0_sags;
	uint32_t sag = 0;

	current_object->bridge_plank_sag_height = current_object->floor_z;
	if (current_object->bridge != 0u)
		sags = game->bridge_1_sags;
	sag = sags[current_object->member_number];
	if (sag < 0x100u)
		sag = 0u;
	current_object->bridge_plank_sag_height += sag << 8;
	current_object->bridge_plank_height += (current_object->bridge_plank_sag_height - current_object->bridge_plank_height) >> 2;
	current_object->z_int = current_object->bridge_plank_height_int;
	update_screen_position();
	if (game->stage_08_riding != 0u)
	{
		current_object->member_state++;
		if (current_object->member_number == 0u)
			play_sound(SOUND_FIRE);
	}
	if (current_object->screen_x < -80 || current_object->screen_x >= 352)
		return;
	add_to_platform_list();
	current_object->draw_depth = screen_line_at(current_object->floor_z) + current_object->group_member.depth_offset;
	queue_sprite_at_depth(current_object->draw_depth);
}

/* a hanging plank: one 64 on from the previous one at its angle + bridge_swing_angle, not below 0x200 */
static void bridge_plank_follow_previous(void)
{
	const struct object *previous = current_object->group_member.previous_member;
	uint32_t angle = 0;

	current_object->collapsing_bridge_plank.angle = previous->collapsing_bridge_plank.angle;
	current_object->collapsing_bridge_plank.angle += game->bridge_swing_angle;
	current_object->collapsing_bridge_plank.angle &= 0x3FFFFFFu;
	if (current_object->collapsing_bridge_plank.angle_whole < 0x200)
		current_object->collapsing_bridge_plank.angle = 0x2000000u;
	angle = current_object->collapsing_bridge_plank.angle_whole;
	current_object->x = previous->x;
	current_object->x += sine_table[angle] * 64;
	current_object->z = previous->z;
	current_object->z -= cosine_table[angle] * 64;
	current_object->flags_low &= ~PLANK_STILL;
	current_object->flags_low |= previous->flags_low & PLANK_STILL;
	current_object->collapsing_bridge_plank.swing_count = previous->collapsing_bridge_plank.swing_count;
}

/* plank 0 falls from angle 0x300 to 0x200, then swings with decay (a sound a swing); after 6 the bridge
   stops (PLANK_STILL), clears stage_08_ride_phase and shows its sign */
static void bridge_head_swing(void)
{
	if (current_object->collapsing_bridge_plank.swing_count != 0u)
	{
		game->bridge_swing_speed -= 0x200;
		game->bridge_swing_angle += game->bridge_swing_speed;
		if (game->bridge_swing_speed_int < 0 && game->bridge_swing_angle <= 0)
		{
			current_object->collapsing_bridge_plank.swing_count++;
			if (current_object->collapsing_bridge_plank.swing_count >= 6)
			{
				current_object->flags |= PLANK_STILL;
				game->stage_08_ride_phase = 0u;
				spawn_sign(2976u, 3748u, 22u, 1632u);
			}
			game->bridge_swing_speed = -game->bridge_swing_speed;
			game->bridge_swing_speed = (game->bridge_swing_speed * 0x5E) >> 8;
			play_sound(SOUND_LANDING);
		}
		return;
	}
	current_object->collapsing_bridge_plank.angle_speed -= 0x3000;
	current_object->collapsing_bridge_plank.angle += current_object->collapsing_bridge_plank.angle_speed;
	game->bridge_head_angle = current_object->collapsing_bridge_plank.angle_whole;
	if (current_object->collapsing_bridge_plank.angle_whole <= 0x200)
	{
		current_object->collapsing_bridge_plank.angle = 0x2000000u;
		current_object->collapsing_bridge_plank.angle_speed = 0;
		current_object->collapsing_bridge_plank.swing_count++;
		game->bridge_swing_speed = -0x10000;
	}
	game->bridge_swing_angle += 0x2000;
}

/* a plank of the collapsing bridge: swings from the one before it, rolling for roll_frames frames from the
   third swing; removed at scroll 36864 */
static void bridge_plank_collapse(void)
{
	if (game->scroll_position >= 36864u)
	{
		delete_current_object();
		return;
	}
	if (current_object->member_number != 0u)
		bridge_plank_follow_previous();
	else if ((current_object->flags & PLANK_STILL) == 0u)
		bridge_head_swing();
	if (current_object->collapsing_bridge_plank.swing_count < 3u)
		animate();
	else if (current_object->collapsing_bridge_plank.roll_timer < current_object->collapsing_bridge_plank.roll_frames)
	{
		current_object->collapsing_bridge_plank.roll_timer++;
		animate();
	}
	else
		current_object->sprite_frame = current_object->animation->frames[0];
	project_object();
	if (current_object->screen_y > 224)
		return;
	if (current_object->collapsing_bridge_plank.swing_count == 0u)
		queue_sprite();
	else
		queue_sprite_at_depth(0u);
}

/* A plank of the hanging bridge: a platform until stage_08_riding (plank 0: sound 9), then it hangs from
   the previous plank and the bridge collapses. */
void collapsing_bridge_plank_update(void)
{
	switch (current_object->member_state)
	{
	case PLANK_SETUP:
	case PLANK_SETUP_UNUSED:
		bridge_plank_setup();
		break;
	case PLANK_IN_BRIDGE:
		bridge_plank_stand();
		break;
	case PLANK_HANGING:
		bridge_plank_collapse();
		break;
	}
}

/* burning_boulder.state; nothing sets the last one */
enum
{
	BOULDER_DROP_IN,
	BOULDER_LEAD,
	BOULDER_FOLLOW,
	BOULDER_FALL_AWAY,
	BOULDER_WAIT_RELEASE,
	BOULDER_ONTO_SEESAW,
	BOULDER_DROP_IN_UNUSED,
};

/* flags bits: the boulder has landed on the seesaw and shaken the camera; its flame is to go */
#define BOULDER_SHOOK 1u
#define BOULDER_FLAME_OUT 0x400u

/* Sets up a burning boulder from burning_boulder_records[sprite_frame]: x, start_delay and path
   (BOULDER_NO_PATH: the follower, wider, spawn_chaser_back_zone 2; else lead_burning_boulder); y 992 -
   96 * sprite_frame, 112 above its floor; four flames chained through child, then
   burning_boulder_update. */
void burning_boulder_start(void)
{
	const struct burning_boulder_record *boulder_record = NULL;
	struct object *last_piece = NULL, *flame = NULL;

	boulder_record = &burning_boulder_records_data[current_object->sprite_frame];
	current_object->x_int = boulder_record->x;
	current_object->x_fraction = 0u;
	current_object->burning_boulder.start_delay = boulder_record->start_delay;
	if (boulder_record->path == BOULDER_NO_PATH)
		current_object->burning_boulder.path = NULL;
	else
		current_object->burning_boulder.path = data_link(boulder_record->path);
	current_object->y = 0x3E00000;
	current_object->y_int -= current_object->sprite_frame * 0x60;
	current_object->sprite_flags = 0x1000u | SPRITE_ANCHOR_FEET;
	current_object->sprite_frame = 0xAA58u;
	current_object->sprite_palette = 0x51B0u;
	current_object->kind = CONTACT_FLAME;
	current_object->flags = FLAG_BOX;
	current_object->hitbox_size_x = 144u;
	current_object->hitbox_size_y = 144u;
	current_object->burning_boulder.state = BOULDER_DROP_IN;
	current_object->burning_boulder.depth_offset = 32u;
	/* the original leaves it out and starts with half of the address of who made the last object with pieces there: 8,
	   or 1 for the ice launcher. The follower's stays at 0, which it never reads */
	current_object->burning_boulder.slow_timer = current_object->burning_boulder.path == NULL ? 0 : current_object->launched_ice ? 1 : 8;
	current_object->speed_x = 0;
	current_object->direction = 0x200u;
	current_object->hitbox_height = 160u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->hitbox_offset_x = -32;
	current_object->hitbox_offset_y = -112;
	current_object->speed_z = 0;
	current_object->burning_boulder.rumble_timer = 60u;
	game->burning_boulder_released = 0u;
	game->burning_boulder_release_timer = 0;
	start_animation(burning_boulder_roll_animation_data, 2, 0u);
	if (current_object->burning_boulder.path == NULL)
	{
		current_object->hitbox_size_x = 288u;
		spawn_chaser_back_zone(2u);
	}
	if (current_object->burning_boulder.path != NULL)
		game->lead_burning_boulder = current_object;
	find_floor();
	current_object->z = current_object->floor_z;
	current_object->z_int -= 112;
	project_object();
	current_object->chaser.holding_back = 0u;
	current_object->chaser.wait_timer = 0;
	/* the original leaves these out too, and a boulder held back before the first step of its path goes on by
	   them: a stage's bubble was there last, its depth and its variant, and the object's draw_depth */
	current_object->chaser.screen_threshold = 0x100;
	current_object->chaser.catch_up_factor = 3u;
	current_object->chaser.base_speed = (int16_t)current_object->draw_depth;
	/* and this one, the depth its flames go by until it is first drawn: a bridge's plank or a fireball was there last */
	current_object->burning_boulder.draw_depth = current_object->group_member.previous_member != NULL || current_object->fireball.target_y != 0 ? 0x4000u : 0u;
	if (game->free_object_count < 4)
		return;
	game->boulder_flame_number = 0u;
	last_piece = current_object;
	for (game->boulder_flames_left = 4; game->boulder_flames_left > 0; game->boulder_flames_left--)
	{
		flame = object_or_held(allocate_object(), flame);
		flame->sprite_flags = 0x1000u | SPRITE_ANCHOR_HANGING;
		flame->sprite_palette = 0x51C0u;
		flame->flags = 0u;
		flame->sprite_offset_x = 0;
		flame->sprite_offset_y = 0;
		flame->burning_boulder_flame.number = game->boulder_flame_number++;
		flame->handler = burning_boulder_flame_start;
		flame->burning_boulder_flame.boulder = current_object;
		last_piece->child = flame;
		last_piece = flame;
	}
	current_object->handler = burning_boulder_update;
}

/* queued depth_offset above its screen line, the depth kept for its flames */
static void burning_boulder_queue(void)
{
	current_object->burning_boulder.draw_depth = current_object->screen_y - current_object->burning_boulder.depth_offset;
	queue_sprite_at_depth(current_object->burning_boulder.draw_depth);
}

/* dropping in: waits start_delay frames, then falls to its floor (camera shake, sound 7) */
static void burning_boulder_drop_in(void)
{
	uint16_t depth = 0;

	if (current_object->burning_boulder.start_delay-- > 1)
		return;
	current_object->burning_boulder.start_delay = 0;
	current_object->speed_z += 0x6000;
	current_object->z += current_object->speed_z;
	find_floor();
	if (current_object->z_int >= current_object->floor_z_int)
	{
		current_object->z = current_object->floor_z;
		current_object->burning_boulder.state++;
		if (current_object->burning_boulder.path == NULL)
			current_object->burning_boulder.state = BOULDER_FOLLOW;
		game->camera_shake_active = 1u;
		play_sound(SOUND_EXPLOSION);
	}
	project_object();
	add_to_zone_list();
	depth = current_object->screen_y - current_object->burning_boulder.depth_offset;
	if (current_object->burning_boulder.path == NULL)
		depth -= 32;
	queue_sprite_at_depth(depth);
}

/* the leader's speeds: a hold while the players are in trouble, else after wait_timer the next step of its
   path once the camera is past its position or the boulder past its limit */
static void burning_boulder_read_path(void)
{
	const struct chase_step_with_limit *path_cursor = NULL;

	if (chase_held_back())
	{
		current_object->chaser.holding_back = 0xFFu;
		current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
		current_object->chaser.base_speed = 0;
		current_object->chaser.hold_start_position = game->scroll_position;
		current_object->chaser.hold_timer = 0xFFu;
		current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
		current_object->chaser.screen_threshold = -32;
		return;
	}
	if (current_object->chaser.wait_timer-- > 1)
		return;
	current_object->chaser.wait_timer = 0;
	path_cursor = current_object->burning_boulder.path;
	if (game->scroll_position >= path_cursor->position || path_cursor->limit <= current_object->y_int)
	{
		current_object->chaser.screen_threshold = path_cursor->screen_threshold;
		current_object->chaser.catch_up_factor = path_cursor->catch_up_factor;
		current_object->chaser.base_speed = path_cursor->base_speed;
		current_object->chaser.wait_timer = path_cursor->wait;
		current_object->burning_boulder.path = path_cursor + 1;
	}
}

/* holding back: rumbles without a pause until 768 of scroll or hold_timer frames */
static void burning_boulder_hold(void)
{
	current_object->burning_boulder.rumble_timer = 60u;
	if (scrolled_since(current_object->chaser.hold_start_position) >= 768)
	{
		burning_boulder_release();
		return;
	}
	if (game->no_player_in_play != 0u)
		current_object->chaser.hold_timer = 0xFFu;
	if (current_object->chaser.hold_timer-- == 0u)
		burning_boulder_release();
}

/* rolls along y at speed, in 1/16 pixels a frame */
static void burning_boulder_move(int16_t speed)
{
	current_object->speed_y = speed * 0x1000;
	current_object->y += current_object->speed_y;
}

/* the leader's roll of the frame: base_speed, or the camera's speed when above screen_threshold */
static void burning_boulder_advance(void)
{
	int16_t roll_speed = 0;

	if (current_object->chaser.screen_threshold <= current_object->screen_y)
		roll_speed = burning_boulder_base_speed();
	else
	{
		compute_camera_slope_speed(current_floor_slope_factor());
		roll_speed = catch_up_speed(game->camera_slope_speed_int, current_object->chaser.catch_up_factor);
		if (roll_speed <= current_object->chaser.base_speed)
			roll_speed = burning_boulder_base_speed();
	}
	current_object->speed_fraction = roll_speed;
	burning_boulder_move(roll_speed);
}

/* the rumble's sound, on a timer whose low part is rumble_timer and whose high part is the low part of
   start_delay */
static void burning_boulder_rumble(void)
{
	const int16_t rumble = current_object->burning_boulder.rumble_timer | (current_object->burning_boulder.start_delay << 8u);
	const uint16_t rumble_after = rumble - 1;

	burning_boulder_set_rumble(rumble_after);
	if (rumble <= 1 && rumble_after != 0u)
	{
		burning_boulder_set_rumble((uint8_t)current_object->animation_speed * 10);
		play_sound(SOUND_CRUMBLE);
	}
}

/* the leading boulder, a chaser down the path; past scroll 13056 it falls away where the floor ends */
static void burning_boulder_lead(void)
{
	if (current_object->chaser.holding_back == 0u)
		burning_boulder_read_path();
	if (current_object->chaser.holding_back != 0u)
		burning_boulder_hold();
	if (--current_object->burning_boulder.slow_timer < 0)
		current_object->burning_boulder.slow_timer = 0;
	if (current_object->chaser.wait_timer <= 0)
		burning_boulder_advance();
	burning_boulder_roll_animation(current_object->speed_fraction);
	find_floor();
	burning_boulder_rumble();
	if (game->scroll_position < 13056u || current_object->floor_block_high >= 0)
		current_object->z = current_object->floor_z;
	else
		current_object->burning_boulder.state = BOULDER_FALL_AWAY;
	project_object();
	add_to_zone_list();
	burning_boulder_queue();
}

/* the second boulder: rolls at the leader's speed (its own last one once the leader has fallen away) */
static void burning_boulder_follow(void)
{
	const struct object *lead = game->lead_burning_boulder;

	burning_boulder_move(lead->burning_boulder.state >= BOULDER_FALL_AWAY ? current_object->speed_fraction : lead->speed_fraction);
	current_object->speed_fraction = lead->speed_fraction;
	burning_boulder_roll_animation(lead->speed_fraction);
	find_floor();
	if (current_object->floor_block_high >= 0)
		current_object->z = current_object->floor_z;
	if (game->lead_burning_boulder->burning_boulder.state == BOULDER_FALL_AWAY)
		current_object->burning_boulder.state = BOULDER_FALL_AWAY;
	project_object();
	add_to_zone_list();
	burning_boulder_queue();
}

/* falls down the screen; once gone its flames are removed, and the follower with them (the leader waits
   for its second drop) */
static void burning_boulder_fall_away(void)
{
	int i = 0;
	struct object *flame = NULL;

	if (game->scroll_position < 18432u)
		current_object->z += 0x60000;
	current_object->x += 0x167D2;
	current_object->y += 0x1638E;
	current_object->animation_speed = 2;
	animate();
	project_object();
	if (game->scroll_position < 19536u && current_object->screen_y > -16)
	{
		queue_sprite_at_depth(0u);
		return;
	}
	current_object->burning_boulder.state++;
	current_object->burning_boulder.start_delay = 30;
	flame = current_object;
	for (i = 0; i < 4; i++)
	{
		flame = flame->child;
		flame->flags |= BOULDER_FLAME_OUT;
	}
	current_object = object_cursor;
	if (current_object->burning_boulder.path != NULL)
		queue_sprite_at_depth(0u);
	else
		delete_current_object();
}

/* waits for burning_boulder_released (or 600 frames), then start_delay, and reappears above the seesaw */
static void burning_boulder_wait_release(void)
{
	game->burning_boulder_release_timer++;
	if (game->burning_boulder_release_timer >= 600)
		game->burning_boulder_released = 0xFFu;
	if (game->burning_boulder_released != 0u && current_object->burning_boulder.start_delay-- <= 1)
	{
		current_object->burning_boulder.state++;
		current_object->flags &= ~BOULDER_SHOOK;
		current_object->x = 0x1800000;
		current_object->y = 0xEF00000;
		current_object->z = 0x9700000;
		current_object->speed_z = 0xC0000;
		project_object();
		current_object->sprite_palette = 0x1240u;
	}
}

/* falls onto the seesaw (shake and sound at z 2600), launching it from z 2528, and on off the screen */
static void burning_boulder_onto_seesaw(void)
{
	if (current_object->screen_y >= 336)
	{
		delete_current_object();
		return;
	}
	if ((current_object->flags & BOULDER_SHOOK) == 0u)
	{
		if (current_object->z_int >= 2600)
		{
			current_object->flags |= BOULDER_SHOOK;
			game->camera_shake_active = 1u;
			play_sound(SOUND_BLAST);
		}
		current_object->speed_z += 0x6000;
		current_object->z += current_object->speed_z;
	}
	if (current_object->z_int >= 2528)
		game->seesaw_launched = 0xFFu;
	project_object();
	queue_sprite();
}

/* A burning boulder: it drops in, the leader rolls along y as a chaser with the follower behind, both fall
   away at the end of the floor, and the leader drops again onto the seesaw. */
void burning_boulder_update(void)
{
	switch (current_object->burning_boulder.state)
	{
	case BOULDER_DROP_IN:
	case BOULDER_DROP_IN_UNUSED:
		burning_boulder_drop_in();
		break;
	case BOULDER_LEAD:
		burning_boulder_lead();
		break;
	case BOULDER_FOLLOW:
		burning_boulder_follow();
		break;
	case BOULDER_FALL_AWAY:
		burning_boulder_fall_away();
		break;
	case BOULDER_WAIT_RELEASE:
		burning_boulder_wait_release();
		break;
	case BOULDER_ONTO_SEESAW:
		burning_boulder_onto_seesaw();
		break;
	}
}

/* Sets up a boulder's flame from burning_boulder_flame_layout[kind] (kind is the flame's number, 0-3):
   offset_x and offset_y from the boulder and its animation (an offset into
   burning_boulder_flame_animations); then burning_boulder_flame_flicker. */
void burning_boulder_flame_start(void)
{
	const struct burning_boulder_flame_offset *layout_record = NULL;

	layout_record = &burning_boulder_flame_layout_data[current_object->burning_boulder_flame.number];
	current_object->burning_boulder_flame.offset_x = layout_record->dx;
	current_object->burning_boulder_flame.offset_y = layout_record->dy;
	start_animation(record_at(burning_boulder_flame_animations_data, layout_record->animation), 1, 0xFFu);
	current_object->burning_boulder_flame.pause_timer = 0;
	current_object->handler = burning_boulder_flame_flicker;
}

/* A flame on a burning boulder: while the boulder rolls (its speed_fraction above 0) it plays its
   animation at the boulder's screen position + offset_x/offset_y, sorted just above it (its draw_depth +
   1); at the end of the animation it waits a random 0-63 frames. Removed once it has BOULDER_FLAME_OUT. */
void burning_boulder_flame_flicker(void)
{
	const struct object *boulder = NULL;

	if ((current_object->flags & BOULDER_FLAME_OUT) != 0u)
	{
		delete_current_object();
		return;
	}
	if (current_object->burning_boulder_flame.pause_timer-- > 1)
		return;
	current_object->burning_boulder_flame.pause_timer = 0;
	boulder = current_object->burning_boulder_flame.boulder;
	if (boulder->speed_fraction <= 0)
		return;
	current_object->screen_x = boulder->screen_x + current_object->burning_boulder_flame.offset_x;
	current_object->screen_y = boulder->screen_y + current_object->burning_boulder_flame.offset_y;
	if (animate().wrapped)
	{
		current_object->burning_boulder_flame.pause_timer = next_random() & 0x3Fu;
		return;
	}
	queue_sprite_at_depth(current_object->burning_boulder_flame.boulder->burning_boulder.draw_depth + 1);
}

/* falling_ember.state; nothing sets the last one */
enum
{
	EMBER_RAISE,
	EMBER_FALL,
	EMBER_BURST,
	EMBER_RAISE_UNUSED,
};

/* Sets up an ember source: end_position from ember_emitter_end_positions[sprite_frame], z on its floor;
   then ember_emitter_move. */
void ember_emitter_start(void)
{
	current_object->ember_emitter.spawn_timer = 0;
	current_object->floor_slope = 0u;
	current_object->floor_type = 0u;
	current_object->flags = 0u;
	current_object->ember_emitter.end_position = ember_emitter_end_positions[current_object->sprite_frame];
	find_floor();
	current_object->z = current_object->floor_z;
	current_object->handler = ember_emitter_move;
}

/* An invisible ember source, removed at end_position. It moves at camera_slope_speed / 128 the way its
   floor block goes (-y and -x while screen_x >= 64, the others while <= 64), on its floor unless
   sprite_frame is 3; every random 0-63 frames a falling ember up to 127 from it. */
void ember_emitter_move(void)
{
	uint32_t random_bits = 0;
	uint8_t travel_direction = 0;
	struct object *ember = NULL;

	if (current_object->ember_emitter.end_position <= game->scroll_position)
	{
		delete_current_object();
		return;
	}
	travel_direction = floor_block_at_offset(current_object->floor_block)->travel_direction;
	current_object->ember_emitter.travel_direction = travel_direction;
	switch (travel_direction)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_X_DOWN:
		if (current_object->screen_x >= 64)
			ember_emitter_step();
		break;
	case QUARTER_X_UP:
	case QUARTER_Y_UP:
	case QUARTER_FULL_TURN:
		if (current_object->screen_x <= 64)
			ember_emitter_step();
		break;
	}
	if (current_object->sprite_frame != 3u)
	{
		find_floor();
		current_object->z = current_object->floor_z;
	}
	project_object();
	if (current_object->ember_emitter.spawn_timer-- > 1)
		return;
	if (game->free_object_count != 0)
	{
		const struct falling_ember_speed *speeds = falling_ember_speeds_data;

		ember = allocate_object();
		ember->sprite_flags = 0x1000u;
		ember->sprite_palette = 0x51D0u;
		ember->flags = 0u;
		ember->sprite_offset_x = 0;
		ember->sprite_offset_y = 0;
		ember->falling_ember.state = EMBER_RAISE;
		ember->falling_ember.travel_direction = current_object->ember_emitter.travel_direction;
		ember->handler = falling_ember_update;
		ember->x = current_object->x;
		ember->y = current_object->y;
		ember->z = current_object->z;
		random_bits = next_random();
		ember->x_int += random_bits & 0x7Fu;
		ember->y_int += (random_bits >> 16) & 0x7Fu;
		ember->speed_z = speeds[random_bits & 3u].speed_z * 0x100;
		ember->speed_y = speeds[random_bits & 3u].speed_y * 0x100;
		ember->animation = falling_ember_animation_data;
		ember->animation_frame = 0xFFu;
		ember->animation_speed = 2;
		ember->animation_timer = 0;
	}
	current_object->ember_emitter.spawn_timer = next_random() & 0x3Fu;
}

/* A falling ember: raised 112 at a time to above the screen, it falls (speed_y, speed_z,
   falling_ember_animation) to its floor (1328 where none), then bursts (falling_ember_burst_animation, or
   the slope one on a sloped or typed floor) and is removed. Removed when it leaves the screen. */
void falling_ember_update(void)
{
	const void *burst_animation = NULL;

	switch (current_object->falling_ember.state)
	{
	case EMBER_RAISE:
	case EMBER_RAISE_UNUSED:
		current_object->falling_ember.state++;
		do
		{
			current_object->z_int -= 112;
			project_object();
		} while (current_object->screen_y > 0);
		return;
	case EMBER_FALL:
		break;
	case EMBER_BURST:
		if (!check_left_screen() && !animate().wrapped)
		{
			update_screen_position();
			queue_sprite();
			return;
		}
		delete_current_object();
		return;
	}
	if (check_left_screen())
	{
		delete_current_object();
		return;
	}
	current_object->y += current_object->speed_y;
	current_object->z += current_object->speed_z;
	animate();
	find_floor();
	if (current_object->floor_block_high < 0)
		current_object->floor_z = 0x5300000;
	project_object();
	if (current_object->z_int < current_object->floor_z_int)
	{
		queue_sprite();
		return;
	}
	current_object->falling_ember.state++;
	burst_animation = falling_ember_burst_animation_data;
	if (current_object->floor_block_high >= 0 && (current_object->floor_slope | current_object->floor_type) != 0u)
		burst_animation = falling_ember_slope_burst_animation_data;
	start_animation(burst_animation, 2, 0xFFu);
	current_object->z = current_object->floor_z;
	queue_sprite();
}

/* Sets up a carrier from scene_carrier_records[sprite_frame]: position, 32-bit speed_x/speed_y/speed_z
   and end_position. Number 0 becomes scene_object, 1-3 player_carriers[sprite_frame - 1]; then
   scene_carrier_move. */
void scene_carrier_start(void)
{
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
	if (current_object->sprite_frame != 0u)
		game->player_carriers[current_object->sprite_frame - 1u] = current_object;
	else
		game->scene_object = current_object;
	current_object->handler = scene_carrier_move;
}

/* An invisible carrier: adds its speeds to its position every frame (sprite_frame 1-3 only once
   seesaw_launched is set); removed at end_position. */
void scene_carrier_move(void)
{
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
	project_object();
}

/* Sets up the seesaw: a sprite of many parts (seesaw_parts) with seesaw_animation; then seesaw_tilt
   (with no piece free it tries again next frame). */
void seesaw_start(void)
{
	struct object *parts = NULL;

	current_object->sprite_flags = 0xD006u;
	current_object->flags = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	parts = allocate_piece();
	if (parts != NULL)
	{
		current_object->part_list = hold_part_list(parts, seesaw_parts_data, 26u);
		current_object->x = 0x700000;
		current_object->y = 0xF680000;
		current_object->z = 0x9E00000;
		project_object();
		start_animation(seesaw_animation_data, 2, 0u);
		current_object->handler = seesaw_tilt;
	}
}

/* Draws the seesaw; once seesaw_launched is set it plays seesaw_animation once into its part list (its
   second part's frame). Frees its part list and is removed at scroll 19712. */
void seesaw_tilt(void)
{
	uint8_t next_step = 0;
	const struct frame_animation *animation = NULL;

	if (game->scroll_position >= 19712u)
	{
		free_part_list();
		delete_current_object();
		return;
	}
	if (current_object->animation_speed >= 0 && game->seesaw_launched != 0u && current_object->animation_timer-- <= 1)
	{
		current_object->animation_timer = current_object->animation_speed;
		next_step = current_object->animation_frame + 1;
		animation = current_object->animation;
		if (next_step == animation->last_frame)
			current_object->animation_speed = -1;
		current_object->animation_frame = next_step;
		part_list_of(current_object)->parts[1].frame = animation->frames[next_step];
	}
	update_screen_position();
	queue_sprite_at_depth(0u);
}

/* metal_platform.state; nothing sets the last one */
enum
{
	PLATFORM_WAIT,
	PLATFORM_LIFT_OFF,
	PLATFORM_FLY,
	PLATFORM_RAILING_WAIT,
	PLATFORM_WAIT_UNUSED,
};

/* Sets up the metal platform's frame at z 1328, then metal_platform_base_draw. */
void metal_platform_base_start(void)
{
	current_object->sprite_flags = 0x1002u;
	current_object->sprite_frame = 0xAFB8u;
	current_object->sprite_palette = 0x1230u;
	current_object->flags = 0u;
	current_object->sprite_offset_x = -6;
	current_object->sprite_offset_y = 27;
	current_object->z = 0x5300000;
	project_object();
	current_object->handler = metal_platform_base_draw;
	metal_platform_base_draw();
}

/* Draws the metal platform's frame until it leaves the screen, then removes it; it stays when the deck
   flies off. */
void metal_platform_base_draw(void)
{
	if (check_left_screen_margins(64u, 16u))
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	queue_sprite_at_depth(current_object->screen_y - current_object->sprite_offset_y - 40);
}

/* Sets up the metal platform's deck at z 1328 with timer 300, and a second object, the far railing
   (PLATFORM_RAILING_WAIT); both run metal_platform_update (without a free object it tries again next
   frame). */
void metal_platform_start(void)
{
	struct object *railing = NULL;

	current_object->sprite_flags = 0x1002u;
	current_object->sprite_frame = 0xAFC0u;
	current_object->sprite_palette = 0x1230u;
	current_object->flags = 0u;
	current_object->sprite_offset_x = -6;
	current_object->sprite_offset_y = 27;
	current_object->metal_platform.state = PLATFORM_WAIT;
	current_object->metal_platform.timer = 300;
	current_object->z = 0x5300000;
	project_object();
	if (game->free_object_count != 0)
	{
		railing = allocate_object();
		railing->sprite_flags = 0x1001u;
		railing->sprite_frame = 0xAFC8u;
		railing->sprite_palette = 0x1230u;
		railing->flags = 0u;
		railing->sprite_offset_x = 0;
		railing->sprite_offset_y = 0;
		railing->x = 0x1310000;
		railing->y = 0xF240000;
		railing->z = 0x5300000;
		railing->handler = metal_platform_update;
		railing->metal_platform.state = PLATFORM_RAILING_WAIT;
		railing->parent = current_object;
		current_object->handler = metal_platform_update;
	}
}

/* The deck waits timer (300) frames, then sets metal_platform_lifted, starts the fire wall
   (fire_wall_start) and flies up (speed_z 0x100000, 0x6000 more a frame after 10 frames); the railing
   waits for the deck, then flies up with it. From screen y 40 up it shows metal_platform.frame; removed
   at screen y -88. */
void metal_platform_update(void)
{
	const struct object *deck = NULL;

	switch (current_object->metal_platform.state)
	{
	case PLATFORM_WAIT:
	case PLATFORM_WAIT_UNUSED:
		if (current_object->metal_platform.timer-- <= 1)
			current_object->metal_platform.state++;
		update_screen_position();
		queue_sprite_at_depth(current_object->screen_y - current_object->sprite_offset_y - 40);
		return;
	case PLATFORM_LIFT_OFF:
		current_object->metal_platform.state++;
		game->metal_platform_lifted = 0xFFu;
		if (game->free_object_count != 0)
			allocate_object()->handler = fire_wall_start;
		current_object->speed_z = 0x100000;
		current_object->sprite_frame = 0xAFD0u;
		current_object->metal_platform.frame = 0xAFD0u;
		current_object->metal_platform.timer = 10;
		current_object->floor_z = current_object->z;
		current_object->sprite_offset_y = 12;
		break;
	case PLATFORM_FLY:
		break;
	case PLATFORM_RAILING_WAIT:
		deck = current_object->parent;
		if (deck->metal_platform.state >= PLATFORM_LIFT_OFF)
		{
			current_object->sprite_flags = 0x1002u;
			current_object->x = deck->x;
			current_object->y = deck->y;
			current_object->z = deck->z;
			current_object->x_int += 45;
			current_object->metal_platform.timer = 10;
			current_object->sprite_offset_x = -36;
			current_object->sprite_offset_y = 28;
			current_object->speed_z = 0x80000;
			current_object->floor_z = current_object->z;
			current_object->sprite_frame = 0xAFD8u;
			current_object->metal_platform.frame = 0xAFE8u;
			current_object->metal_platform.state = PLATFORM_FLY;
		}
		project_object();
		queue_sprite();
		return;
	}
	if (current_object->metal_platform.timer-- <= 1)
	{
		current_object->metal_platform.timer = 0;
		current_object->speed_z += 0x6000;
		current_object->z -= current_object->speed_z;
	}
	if (current_object->screen_y <= -88)
	{
		delete_current_object();
		return;
	}
	if (current_object->screen_y <= 40)
		current_object->sprite_frame = current_object->metal_platform.frame;
	project_object();
	queue_sprite_at_depth(screen_line_at(current_object->floor_z));
}

/* Sets up the fire wall beside the metal platform: a sprite of many parts (fire_wall_parts) with
   fire_wall_animation, speed_z -0x100000, and its sound; then fire_wall_rise (with no piece free it tries
   again next frame). */
void fire_wall_start(void)
{
	struct object *parts = NULL;

	current_object->sprite_flags = 0xD006u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = FLAG_BOX;
	current_object->hitbox_size_x = 91u;
	current_object->hitbox_size_y = 240u;
	current_object->hitbox_height = 256u;
	current_object->hitbox_offset_x = -42;
	current_object->hitbox_offset_y = -1;
	current_object->kind = CONTACT_FLAME;
	current_object->direction = 0x100u;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_object->x = 0x1000000;
	current_object->y = 0xE470000;
	current_object->z = 0x6100000;
	start_animation(fire_wall_animation_data, 2, 0u);
	current_object->speed_z = -0x100000;
	project_object();
	current_object->child = NULL;
	parts = allocate_piece();
	if (parts != NULL)
	{
		current_object->part_list = hold_part_list(parts, fire_wall_parts_data, 18u);
		play_sound(SOUND_EXPLOSION);
		current_object->handler = fire_wall_rise;
	}
}

/* The fire wall rises until z 1360 (thrown up at speed_z -0x100000, slowed by 0x6000 a frame), animating
   its parts, touchable. Removed with its part list at scroll 26624. */
void fire_wall_rise(void)
{
	if (game->scroll_position >= 26624u)
	{
		free_part_list();
		delete_current_object();
		return;
	}
	if (current_object->z_int > 1360)
	{
		current_object->speed_z += 0x6000;
		current_object->z += current_object->speed_z;
	}
	update_screen_position();
	animate_all_parts();
	add_to_touchable_list();
	queue_sprite_at_depth(current_object->screen_y + 112);
}

/* Sets up a fire trench at z 1328 with flame_timer 0, so the first flames come at once; then
   fire_trench_update. */
void fire_trench_start(void)
{
	current_object->sprite_flags = 0x1000u | SPRITE_ANCHOR_HANGING;
	current_object->sprite_frame = 0xB200u;
	current_object->sprite_palette = 0x51F0u;
	current_object->flags = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = -22;
	current_object->fire_trench.flame_timer = 0;
	current_object->handler = fire_trench_update;
	current_object->z = 0x5300000;
	project_object();
}

/* Draws the fire trench and every 300 frames spawn_fire_trench_flames; removed once it has left the
   screen. */
void fire_trench_update(void)
{
	if (check_left_screen_margin(112u))
	{
		delete_current_object();
		return;
	}
	if (current_object->fire_trench.flame_timer-- <= 1)
	{
		current_object->fire_trench.flame_timer = 300;
		spawn_fire_trench_flames();
	}
	update_screen_position();
	queue_sprite_at_depth(current_object->screen_y - current_object->sprite_offset_y - 32);
}

/* Spawns three flame columns along the fire trench, 80 apart in y (fire_trench_flame_animation,
   fire_trench_flame_burn), with a sound when the trench's screen_x is 320 or less. Nothing without 3 free
   objects. */
void spawn_fire_trench_flames(void)
{
	struct object *flame = NULL;

	if (game->free_object_count < 3)
		return;
	game->trench_flame_y = 3655u;
	for (game->trench_flames_left = 3; game->trench_flames_left > 0; game->trench_flames_left--)
	{
		flame = object_or_held(allocate_object(), flame);
		flame->sprite_flags = 0x1006u;
		flame->sprite_palette = 0x5200u;
		flame->flags = FLAG_BOX;
		flame->sprite_offset_x = -8;
		flame->sprite_offset_y = 62;
		flame->hitbox_offset_x = 0;
		flame->hitbox_offset_y = 0;
		flame->kind = CONTACT_FLAME;
		flame->direction = 0x100u;
		flame->hitbox_size_x = 64u;
		flame->hitbox_size_y = 128u;
		flame->handler = fire_trench_flame_burn;
		flame->x = current_object->x;
		flame->y_int = game->trench_flame_y;
		flame->y_fraction = 0u;
		flame->z = 0x5300000;
		game->trench_flame_y += 80u;
		flame->animation = fire_trench_flame_animation_data;
		flame->animation_frame = 0xFFu;
		flame->animation_timer = 0;
		flame->animation_speed = 2;
	}
	if (current_object->screen_x <= 320)
		play_sound(SOUND_EXPLOSION);
}

/* A flame column of a fire trench: plays its animation once, its hitbox_height following
   fire_trench_flame_heights[animation_frame], touchable; removed at the last step. */
void fire_trench_flame_burn(void)
{
	if (animate().at_last_step)
	{
		delete_current_object();
		return;
	}
	current_object->hitbox_height = fire_trench_flame_heights[current_object->animation_frame];
	project_object();
	add_to_touchable_list();
	queue_sprite_at_depth(current_object->screen_y - current_object->sprite_offset_y);
}

/* Sets up a player's ride object (made by spawn_player_ride), a small box: it becomes scene_object; then
   ridden_object_fall. */
void ridden_object_start(void)
{
	current_object->flags = FLAG_BOX;
	current_object->hitbox_size_x = 16u;
	current_object->hitbox_size_y = 16u;
	current_object->handler = ridden_object_fall;
	game->scene_object = current_object;
	ridden_object_fall();
}

/* A player's ride object: in the rider list until it stands on a platform, then ridden_object_follow. */
void ridden_object_fall(void)
{
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
		current_object->handler = ridden_object_follow;
	add_to_rider_list();
}

/* Keeps the ride object at its platform's (a bridge plank's) x and z every frame; removed at scroll
   36096. */
void ridden_object_follow(void)
{
	const struct object *platform = NULL;

	if (game->scroll_position >= 36096u)
	{
		delete_current_object();
		return;
	}
	platform = current_object->platform;
	current_object->x = platform->x;
	current_object->z = platform->z;
}

/* the bridge fire's state, which the rising flames read */
enum
{
	BRIDGE_FIRE_CLIMBING = 2,
	BRIDGE_FIRE_OUT = 7,
};

/* Sets up the invisible fire under the hanging bridge (a fire blast), rising_fire_object, path
   bridge_fire_script. With 3 free objects it makes three rising flames (rising_flame_update) 32, 64 and
   96 along y at its top and becomes bridge_fire_rise; else it tries again next frame. */
void bridge_fire_start(void)
{
	struct object *flame = NULL;

	current_object->flags = FLAG_BOX;
	current_object->hitbox_size_x = 64u;
	current_object->hitbox_size_y = 128u;
	current_object->hitbox_height = 112u;
	current_object->hitbox_offset_x = -32;
	current_object->hitbox_offset_y = -16;
	current_object->kind = CONTACT_FIRE_BLAST;
	current_object->machine_fire.state = BRIDGE_FIRE_CLIMBING;
	current_object->machine_fire.off_screen = 0u;
	current_object->machine_fire.sound_timer = 0u;
	current_object->z = 0x8680000;
	current_object->floor_z = current_object->z;
	current_object->player = 0u;
	game->rising_fire_object = current_object;
	current_object->machine_fire.bridge_path = bridge_fire_script_data;
	current_object->chaser.holding_back = 0u;
	current_object->chaser.wait_timer = 0;
	find_floor();
	project_object();
	current_object->machine_fire.projected_x_whole = current_object->projected_x;
	current_object->machine_fire.projected_x_fraction = 0u;
	game->bridge_flames_left = 3;
	if (game->free_object_count < game->bridge_flames_left)
		return;
	game->bridge_flame_offset_y = 0u;
	for (; game->bridge_flames_left > 0; game->bridge_flames_left--)
	{
		flame = object_or_held(allocate_object(), flame);
		flame->fireball.state = 0u;
		flame->handler = rising_flame_update;
		flame->x = current_object->x;
		flame->y = current_object->y;
		game->bridge_flame_offset_y += 0x200000u;
		flame->y += game->bridge_flame_offset_y;
		flame->z = current_object->z;
		flame->z_int -= current_object->hitbox_height;
	}
	current_object->handler = bridge_fire_rise;
}

/* The bridge fire's handler: bridge_fire_read_script, unless holding back. When the players are in trouble
   it holds back (base_speed 0, screen_threshold 224, the old ones saved, hold_timer 0xFF):
   bridge_fire_climb_step only, which ends the hold after 768 of scroll or hold_timer. */
void bridge_fire_rise(void)
{
	const bool first_frame = (current_object->flags & FIRST_FRAME_DONE) == 0u;

	current_object->flags |= FIRST_FRAME_DONE;
	if (first_frame)
	{
		bridge_fire_read_script();
		return;
	}
	if (current_object->chaser.holding_back == 0u)
	{
		if (!chase_held_back())
		{
			bridge_fire_read_script();
			return;
		}
		current_object->chaser.holding_back = 0xFFu;
		current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
		current_object->chaser.base_speed = 0;
		current_object->chaser.hold_start_position = game->scroll_position;
		current_object->chaser.hold_timer = 0xFFu;
		current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
		current_object->chaser.screen_threshold = 224;
	}
	bridge_fire_climb_step();
}

/* Steps through bridge_fire_script: a record sets screen_threshold, catch_up_factor, base_speed and
   wait_timer once the fire's top reaches its height or scroll_position its position less hitbox_height
   (0: height only); a negative factor removes the fire, a negative threshold puts it out. Then
   bridge_fire_climb_step. */
void bridge_fire_read_script(void)
{
	const struct bridge_fire_script_entry *path_cursor = current_object->machine_fire.bridge_path;

	if (path_cursor->height < bridge_fire_top_z() && (path_cursor->position == 0u || game->scroll_position < (uint16_t)(path_cursor->position - current_object->hitbox_height)))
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
		current_object->machine_fire.state = BRIDGE_FIRE_OUT;
	current_object->chaser.screen_threshold = path_cursor->screen_threshold;
	current_object->chaser.catch_up_factor = path_cursor->catch_up_factor;
	current_object->chaser.base_speed = path_cursor->base_speed;
	current_object->chaser.wait_timer = path_cursor->wait;
	current_object->machine_fire.bridge_path = path_cursor + 1;
	bridge_fire_climb_step();
}

/* The bridge fire's chase: speed_fraction is base_speed while its top (screen_y - hitbox_height) is at
   or above screen_threshold, else camera_ground_speed * catch_up_factor / 256, at least base_speed; z
   climbs by it after wait_timer. A sound every 60 frames on screen; its top reaching z 1332 sets
   stage_trigger_bits, once (player marks it done). */
void bridge_fire_climb_step(void)
{
	const struct floor_attribute_record *floor = NULL;
	int32_t projected_dx = 0;

	current_object->speed_fraction = bridge_fire_climb_speed();
	if (current_object->chaser.wait_timer-- <= 1)
	{
		current_object->chaser.wait_timer = 0;
		current_object->z -= current_object->speed_fraction * 0x1000;
	}
	floor = record_at(floor_types_data, current_object->floor_attribute);
	projected_dx = (floor->x_per_rise * (uint16_t)current_object->speed_fraction) >> 4;
	current_object->machine_fire.fixed_projected_x += projected_dx;
	current_object->projected_x = current_object->machine_fire.fixed_projected_x >> 16;
	current_object->projected_y -= projected_dx >> 1;
	update_screen_position();
	if (current_object->screen_y > 352)
	{
		current_object->machine_fire.off_screen = 0xFFu;
		bridge_fire_touch();
		return;
	}
	if (current_object->machine_fire.off_screen != 0u)
	{
		current_object->machine_fire.off_screen = 0u;
		current_object->machine_fire.sound_timer = 0u;
	}
	if (game->current_game_mode != GAME_MODE_GAME_OVER && current_object->machine_fire.sound_timer-- <= 1)
	{
		current_object->machine_fire.sound_timer = 60u;
		play_sound(SOUND_FIRE);
	}
	bridge_fire_touch();
}

/* Sets up the lava flow: a sprite of many parts (lava_flow_parts), lava_flow_animation, path
   lava_flow_script, wait_timer 120; clears metal_platform_lifted and waits in lava_flow_wait (with no
   piece free it tries again next frame). */
void lava_flow_start(void)
{
	struct object *parts = allocate_piece();

	if (parts == NULL)
		return;
	current_object->part_list = hold_part_list(parts, lava_flow_parts_data, 18u);
	current_object->sprite_flags = 0xD008u;
	current_object->flags = FLAG_BOX;
	current_object->parent = current_object;
	current_object->child = NULL;
	current_object->lava_flow.path = lava_flow_script_data;
	current_object->chaser.holding_back = 0u;
	current_object->chaser.wait_timer = 120;
	current_object->spawn_arg_2 = 2u;
	current_object->lava_flow.unused_word = 0u;
	current_object->lava_flow.sound_timer = 0xFFu;
	current_object->handler = lava_flow_wait;
	game->metal_platform_lifted = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->hitbox_offset_x = -106;
	current_object->hitbox_offset_y = 0;
	current_object->hitbox_size_x = 96u;
	current_object->hitbox_size_y = 231u;
	current_object->hitbox_height = 80u;
	current_object->kind = CONTACT_FLAME;
	current_object->direction = 0x100u;
	start_animation(lava_flow_animation_data, 6, 0u);
	current_object->z = 0x5300000;
}

/* Waits for metal_platform_lifted, then wait_timer (120) frames; then spawn_lava_steam and
   lava_flow_advance as the handler. */
void lava_flow_wait(void)
{
	if (game->metal_platform_lifted != 0u && current_object->chaser.wait_timer-- <= 1)
	{
		current_object->handler = lava_flow_advance;
		spawn_lava_steam();
	}
}

/* The lava flow's handler: lava_flow_read_script, unless holding back. When the players are in trouble it
   holds back (base_speed 0, screen_threshold -80, the old ones saved, hold_timer 0xFF):
   lava_flow_move_step only, which ends the hold after 768 of scroll or hold_timer. */
void lava_flow_advance(void)
{
	const bool first_frame = (current_object->flags & FIRST_FRAME_DONE) == 0u;

	current_object->flags |= FIRST_FRAME_DONE;
	if (first_frame)
	{
		lava_flow_read_script();
		return;
	}
	if (current_object->chaser.holding_back == 0u)
	{
		if (!chase_held_back())
		{
			lava_flow_read_script();
			return;
		}
		current_object->chaser.holding_back = 0xFFu;
		current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
		current_object->chaser.base_speed = 0;
		current_object->chaser.hold_start_position = game->scroll_position;
		current_object->chaser.hold_timer = 0xFFu;
		current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
		current_object->chaser.screen_threshold = -80;
	}
	lava_flow_move_step();
}

/* Steps through lava_flow_script: the next record (scroll position, x, screen_threshold,
   catch_up_factor, base_speed, wait_timer) is taken once scroll_position reaches its position or x_int
   its x (0: position only); a negative factor removes the flow and its part list. Then
   lava_flow_move_step. */
void lava_flow_read_script(void)
{
	const struct chase_step_with_limit *path_cursor = current_object->lava_flow.path;

	if (game->scroll_position < path_cursor->position && (path_cursor->limit == 0 || current_object->x_int < path_cursor->limit))
	{
		lava_flow_move_step();
		return;
	}
	if (path_cursor->catch_up_factor < 0)
	{
		free_part_list();
		delete_current_object();
		return;
	}
	current_object->chaser.screen_threshold = path_cursor->screen_threshold;
	current_object->chaser.catch_up_factor = path_cursor->catch_up_factor;
	current_object->chaser.base_speed = path_cursor->base_speed;
	current_object->chaser.wait_timer = path_cursor->wait;
	current_object->lava_flow.path = path_cursor + 1;
	lava_flow_move_step();
}

/* The lava flow's chase along +x: chaser_speed is base_speed while screen_x is at or past
   screen_threshold, else camera_ground_speed * catch_up_factor >> 8, at least base_speed; x moves by it
   after wait_timer; spawn_lava_flame, extend_lava_flow. sound_timer is also its off-screen mark. */
void lava_flow_move_step(void)
{
	project_object();
	game->chaser_speed = lava_flow_speed();
	if (current_object->chaser.wait_timer-- <= 1)
	{
		current_object->chaser.wait_timer = 0;
		current_object->speed_x = game->chaser_speed * 0x1000;
		current_object->x += current_object->speed_x;
		current_object->speed_y = 0;
	}
	animate_all_parts();
	if (current_object->screen_x < -64)
		current_object->lava_flow.sound_timer = 0xFFu;
	else
	{
		/* bug of the original: sound_timer is cleared before it is counted, so the sound starts every frame */
		current_object->lava_flow.sound_timer = 0u;
		if (game->current_game_mode != GAME_MODE_GAME_OVER)
		{
			current_object->lava_flow.sound_timer = 64u;
			play_sound(SOUND_FLOW);
		}
	}
	spawn_lava_flame();
	extend_lava_flow();
	add_to_touchable_list();
	queue_sprite_at_depth(current_object->screen_y + 80);
}

/* Adds a trailing sheet of lava behind the object (lava_flow_segment_follow, linked as its child, with
   its own copy of lava_flow_parts) from scroll_position 24960, while it has no child yet, its screen_x is
   -80 or more and there are a free object and a free piece. */
void extend_lava_flow(void)
{
	struct object *segment = NULL, *parts = NULL;

	if (game->free_object_count != 0 && game->free_piece_count != 0 && current_object->child == NULL && current_object->screen_x >= -80 && game->scroll_position >= 24960u)
	{
		segment = allocate_object();
		segment->sprite_flags = 0xD008u;
		segment->flags = 0u;
		segment->sprite_offset_x = 0;
		segment->sprite_offset_y = 0;
		segment->child = NULL;
		segment->spawn_arg_2 = 0u;
		segment->parent = current_object;
		current_object->child = segment;
		segment->handler = lava_flow_segment_follow;
		segment->z = current_object->z;
		parts = allocate_piece();
		segment->part_list = hold_part_list(parts, lava_flow_parts_data, 18u);
	}
}

/* A sheet of lava trailing the one before it (its parent): 64 left and 32 down on screen, map x 80
   less, the parent's frame in both its parts; also spawn_lava_flame and extend_lava_flow. Removed with
   its part list at scroll 32256, or past screen x -160 (clearing the parent's child). */
void lava_flow_segment_follow(void)
{
	const struct object *ahead = NULL;
	const struct sprite_part_list *parent_parts = NULL;
	struct sprite_part_list *own_parts = NULL;

	if (game->scroll_position >= 32256u)
	{
		free_part_list();
		delete_current_object();
		return;
	}
	ahead = current_object->parent;
	current_object->projected_x = ahead->projected_x - 64;
	current_object->projected_y = ahead->projected_y;
	current_object->projected_y_int += 32;
	update_screen_position();
	if (current_object->screen_x <= -160)
	{
		current_object->parent->child = NULL;
		free_part_list();
		delete_current_object();
		return;
	}
	ahead = current_object->parent;
	current_object->x = ahead->x;
	current_object->x_int -= 80;
	current_object->y = ahead->y;
	parent_parts = part_list_of(current_object->parent);
	own_parts = part_list_of(current_object);
	own_parts->parts[0].frame = parent_parts->parts[0].frame;
	own_parts->parts[1].frame = parent_parts->parts[0].frame;
	spawn_lava_flame();
	extend_lava_flow();
	queue_sprite_at_depth(current_object->parent->screen_y + 72);
}

/* Every random 0-31 frames (counted in spawn_arg_2) a flame on the lava: lava_flame_animation or
   lava_flame_animation_2 at random, at a random anchor from the object, lava_flame_burn. */
void spawn_lava_flame(void)
{
	struct object *flame = NULL, *saved_current_object = NULL;
	uint32_t random_value = 0;

	if ((int16_t)current_object->spawn_arg_2-- > 1)
		return;
	random_value = next_random();
	game->lava_flame_random = random_value;
	current_object->spawn_arg_2 = random_value & 0x1Fu;
	if (game->free_object_count == 0)
		return;
	flame = allocate_object();
	flame->sprite_flags = 0x1000u | SPRITE_ANCHOR_FEET;
	flame->sprite_palette = 0x50C0u;
	flame->flags = 0u;
	flame->sprite_offset_x = 0;
	flame->sprite_offset_y = 0;
	flame->handler = lava_flame_burn;
	flame->z = current_object->z;
	flame->parent = current_object;
	flame->animation = lava_flame_animation_data;
	if ((random_value & 1u) != 0u)
		flame->animation = lava_flame_animation_2_data;
	flame->animation_frame = 0u;
	flame->animation_speed = 4;
	flame->animation_timer = 0;
	flame->anchor_y = ((random_value & 0xFFu) * 0xC0C1u + 0x100000u) >> 16;
	flame->anchor_x = -(((random_value >> 16) & 0xFFu) + 0x30u);
	saved_current_object = current_object;
	current_object = flame;
	project_object();
	current_object = saved_current_object;
}

/* A flame on the lava: follows its parent at anchor_x/anchor_y, plays its animation once and is removed. */
void lava_flame_burn(void)
{
	const struct object *flow = current_object->parent;

	current_object->x = flow->x;
	current_object->x_int += current_object->anchor_x;
	current_object->y = flow->y;
	current_object->y_int += current_object->anchor_y;
	project_object();
	if (animate().wrapped)
	{
		delete_current_object();
		return;
	}
	queue_sprite_at_depth(current_object->screen_y + 80);
}

/* Spawns lava_steam_puff_count steam puffs (lava_steam_puff_update) at lava_steam_puff_offsets around
   the lava flow, while objects are free. */
void spawn_lava_steam(void)
{
	int i = 0;
	const struct lava_steam_puff_offset *offsets = lava_steam_puff_offsets_data;
	struct object *puff = NULL;

	for (i = 0; i < lava_steam_puff_count; i++)
	{
		if (game->free_object_count == 0)
			break;
		puff = allocate_object();
		puff->sprite_flags = 0x1005u;
		puff->sprite_palette = 0x50D0u;
		puff->flags = 0u;
		puff->sprite_offset_x = 0;
		puff->sprite_offset_y = 0;
		puff->handler = lava_steam_puff_update;
		puff->spawn_arg_2 = 2u;
		puff->animation = lava_steam_animation_data;
		puff->animation_frame = 0xFFu;
		puff->animation_timer = 0;
		puff->animation_speed = 4;
		puff->anchor_x = offsets[i].dx;
		puff->anchor_y = offsets[i].dy;
		puff->parent = current_object;
	}
}

/* A steam puff on the lava flow: plays lava_steam_animation at its parent's position +
   anchor_x/anchor_y, waits a random 0-63 frames and plays it again. Removed at scroll 32256. */
void lava_steam_puff_update(void)
{
	const struct object *flow = NULL;

	if (game->scroll_position >= 32256u)
	{
		delete_current_object();
		return;
	}
	if ((int8_t)current_object->animation_frame >= 0)
		update_screen_position();
	else
	{
		if ((int16_t)current_object->spawn_arg_2-- > 1)
			return;
		current_object->animation_frame = 0u;
		flow = current_object->parent;
		current_object->x = flow->x;
		current_object->x_int += current_object->anchor_x;
		current_object->y = flow->y;
		current_object->y_int += current_object->anchor_y;
		current_object->z = flow->z;
		project_object();
	}
	if (animate().wrapped)
	{
		current_object->spawn_arg_2 = next_random() & 0x3Fu;
		current_object->animation_frame = 0xFFu;
	}
	queue_sprite_at_depth(current_object->screen_y + 80);
}

/* lava_rock.state; nothing sets the last one */
enum
{
	ROCK_SETUP,
	ROCK_WAIT,
	ROCK_BOB,
	ROCK_FLY,
	ROCK_SETUP_UNUSED,
};

/* a rock's first frame: its glow, its parts when it has them; false when it was removed for lack of a
   piece */
static bool lava_rock_setup(void)
{
	current_object->member_state++;
	current_object->cycle_sprite_palette.palette_list = lava_rock_glow_palettes_data;
	current_object->cycle_sprite_palette.palette_index = 0u;
	current_object->cycle_sprite_palette.palette_timer = 0u;
	current_object->cycle_sprite_palette.palette_delay = (next_random() & 0xFu) + 4u;
	if (has_part_list())
	{
		struct object *parts = allocate_piece();

		if (parts == NULL)
		{
			delete_current_object();
			return false;
		}
		current_object->part_list = hold_part_list(parts, lava_rock_parts_data, 32u);
	}
	project_object();
	current_object->previous_floor_z = current_object->floor_z;
	return true;
}

/* waits for the leader to come within 90 of it, or for its slot */
static void lava_rock_wait(void)
{
	const struct object *leader = NULL;

	update_screen_position();
	leader = current_object->parent;
	if (leader->chaser.wait_timer != 0)
		lava_rock_take_slot();
	else
	{
		switch (current_object->direction)
		{
		case HEADING_PLUS_Y:
		case HEADING_PLUS_Y_TOO:
			lava_rock_watch(current_object->y_int <= (int16_t)(leader->y_int + 90));
			break;
		case HEADING_MINUS_Y:
			lava_rock_watch((int16_t)(leader->y_int - 90) <= current_object->y_int);
			break;
		case HEADING_PLUS_X:
			lava_rock_watch(current_object->x_int <= (int16_t)(leader->x_int + 90));
			break;
		case HEADING_MINUS_X:
			lava_rock_watch((int16_t)(leader->x_int - 90) <= current_object->x_int);
			break;
		}
	}
	lava_rock_draw();
}

/* bobs under its floor, its floor sinking down to rise_limit, until the leader is past it in y or its slot's
   erupt_delay runs out */
static void lava_rock_bob(void)
{
	int32_t height = 0;
	const struct object *leader = NULL;

	current_object->z += current_object->speed_z;
	height = current_object->floor_z - current_object->z;
	if (height < 0 || height >= 0x20000)
	{
		current_object->speed_z = -current_object->speed_z;
		if (height >= 0 && (int16_t)(current_object->previous_floor_z_int - current_object->floor_z_int) <= current_object->lava_rock.rise_limit)
			current_object->floor_z_int--;
	}
	update_screen_position();
	leader = current_object->parent;
	if (current_object->y_int <= leader->y_int)
	{
		lava_rock_erupt();
		return;
	}
	if (current_object->y_int <= (int16_t)(leader->y_int + 48))
		current_object->lava_rock.rise_limit = 32u;
	if (current_object->rock_takes_slot != 0u && (game->group_slots[current_object->group_member.group_slot] & SLOT_FIRED) != 0u && current_object->lava_rock.erupt_delay-- <= 1)
	{
		current_object->rock_takes_slot = 1u;
		lava_rock_erupt();
		return;
	}
	lava_rock_draw_at_previous_floor();
}

/* the erupting rock flies up breaking, a platform for its first frames; removed above the screen */
static void lava_rock_fly(void)
{
	current_object->speed_z -= 0x6000;
	current_object->z += current_object->speed_z;
	update_screen_position();
	if (current_object->screen_y <= -40)
	{
		if (has_part_list())
			free_part_list();
		delete_current_object();
		return;
	}
	if ((int8_t)current_object->animation_frame >= 0)
	{
		const bool broken = has_part_list() ? animate_all_parts() : animate().at_last_step;

		if (broken)
			current_object->animation_frame = 0xFFu;
	}
	if ((int8_t)current_object->animation_frame <= 2)
		add_to_platform_list();
	queue_sprite_at_depth(screen_line_at(current_object->floor_z) + current_object->group_member.depth_offset);
}

/* A rock slab over the lava (a platform, its glow cycling): waits for the group leader or its group_slots
   entry, bobs, then erupts (lava_rock_erupt) and flies up. Removed while map_screen_active is set. */
void lava_rock_update(void)
{
	if (game->map_screen_active != 0u)
	{
		if (has_part_list())
			free_part_list();
		delete_current_object();
		return;
	}
	switch (current_object->member_state)
	{
	case ROCK_SETUP:
	case ROCK_SETUP_UNUSED:
		if (lava_rock_setup())
			lava_rock_wait();
		break;
	case ROCK_WAIT:
		lava_rock_wait();
		break;
	case ROCK_BOB:
		lava_rock_bob();
		break;
	case ROCK_FLY:
		lava_rock_fly();
		break;
	}
}

/* A lava rock erupts: ROCK_FLY, its break animation from the start, and spawn_lava_column under it (a
   second one further along x for a rock of many parts), with a sound when screen_x is -144 or more. With
   takes_slot 1 only member 0 does that, and member 2 without the sound. */
void lava_rock_erupt(void)
{
	current_object->member_state++;
	current_object->speed_z = 0;
	current_object->animation_speed = 4;
	current_object->animation_timer = 0;
	current_object->animation_frame = 0u;
	if (current_object->rock_takes_slot == 1u && current_object->member_number != 0u)
	{
		if (current_object->member_number == 2u)
			lava_rock_spawn_columns();
	}
	else
	{
		if (current_object->screen_x >= -144)
			play_sound(SOUND_EXPLOSION);
		lava_rock_spawn_columns();
	}
	lava_rock_draw_at_previous_floor();
}

/* Draws a lava rock when on screen (screen_x -160 to 480): a platform, draw_depth the screen y of
   previous_floor_z + depth_offset. */
void lava_rock_draw_at_previous_floor(void)
{
	if (current_object->screen_x < -160 || current_object->screen_x > 480)
		return;
	add_to_platform_list();
	current_object->draw_depth = screen_line_at(current_object->previous_floor_z) + current_object->group_member.depth_offset;
	queue_sprite_at_depth(current_object->draw_depth);
}

/* Spawns a lava column 224 below the rock (lava_column_parts, lava_column_animation, side 1 on the right
   half of the path, lava_column_start). For a rock with takes_slot 1 it is tossed instead
   (lava_column_toss_start, speed_z -0xE0000, another box). */
void spawn_lava_column(void)
{
	struct object *column = NULL, *parts = NULL;

	if (game->free_piece_count == 0 || game->free_object_count == 0)
		return;
	column = allocate_object();
	column->sprite_flags = 0xD006u;
	column->flags = FLAG_BOX;
	column->sprite_offset_x = 0;
	column->sprite_offset_y = 0;
	column->handler = lava_column_start;
	column->direction = 0x200u;
	column->speed_x = 0;
	column->speed_y = 0;
	column->speed_z = 0;
	column->bubble.standing = 0;
	column->parent = current_object->parent;
	column->x = current_object->x;
	column->y = current_object->y;
	column->z = current_object->z;
	column->z += 0xE00000;
	column->kind = CONTACT_FLAME;
	column->hitbox_size_x = 116u;
	column->hitbox_size_y = 48u;
	column->hitbox_height = 224u;
	column->hitbox_offset_x = 0;
	column->hitbox_offset_y = 0;
	column->animation = lava_column_animation_data;
	column->animation_speed = 2;
	column->animation_timer = 0;
	column->animation_frame = 0u;
	column->bubble.side = column->x_int >= 3223 ? 1u : 0u;
	if (current_object->column_takes_slot == 1u)
	{
		column->handler = lava_column_toss_start;
		column->speed_z = -0xE0000;
		column->bubble.depth_offset = current_object->group_member.depth_offset;
		column->floor_z = current_object->previous_floor_z;
		column->hitbox_size_x = 112u;
		column->hitbox_size_y = 96u;
	}
	parts = allocate_piece();
	column->part_list = hold_part_list(parts, lava_column_parts_data, 18u);
}

/* Projects the new lava column, then lava_column_rise. */
void lava_column_start(void)
{
	project_object();
	current_object->handler = lava_column_rise;
	lava_column_rise();
}

/* A lava column erupting under a rock: rises (speed_z - 0x6000 a frame) to z 1392, then stands as
   lava_columns[side]. Removed off the left of the screen, while map_screen_active is set or when another
   column has taken its side; animates its parts, touchable. */
void lava_column_rise(void)
{
	int16_t line = 0;

	if (current_object->screen_x <= -136 || game->map_screen_active != 0u || (current_object->bubble.standing < 0 && game->lava_columns[current_object->bubble.side] != current_object))
	{
		free_part_list();
		delete_current_object();
		return;
	}
	if (current_object->bubble.standing >= 0)
	{
		current_object->speed_z -= 0x6000;
		current_object->z += current_object->speed_z;
	}
	update_screen_position();
	if (current_object->z_int <= 1392)
	{
		current_object->bubble.standing = -1;
		game->lava_columns[current_object->bubble.side] = current_object;
	}
	animate_all_parts();
	add_to_touchable_list();
	if (current_object->bubble.standing < 0)
	{
		queue_sprite_at_depth(-15);
		return;
	}
	line = current_object->screen_y - 296;
	if (line <= -15)
		line = -14;
	queue_sprite_at_depth(line);
}

/* Projects the tossed lava column, then lava_column_toss. */
void lava_column_toss_start(void)
{
	project_object();
	current_object->handler = lava_column_toss;
	lava_column_toss();
}

/* A lava column thrown up from a slot-triggered rock (speed_z -0xE0000, 0x6000 a frame back down),
   animating its parts, touchable, sorted by its floor; removed off the left of the screen. Back at z 1632
   it frees its part list and lands (lava_column_land). */
void lava_column_toss(void)
{
	if (current_object->screen_x <= -136)
	{
		free_part_list();
		delete_current_object();
		return;
	}
	current_object->speed_z += 0x6000;
	current_object->z += current_object->speed_z;
	if (current_object->z_int < 1632)
	{
		update_screen_position();
		animate_all_parts();
		add_to_touchable_list();
		queue_sprite_at_depth(screen_line_at(current_object->floor_z) + current_object->bubble.depth_offset);
		return;
	}
	current_object->handler = lava_column_land;
	free_part_list();
	lava_column_land();
}

/* Turns the tossed lava column into a lava bubble 64 along x from it (lava_column_become_bubble). */
void lava_column_land(void)
{
	current_object->bubble.lava_column_base_x = 64;
	lava_column_become_bubble();
}

/* Unused: lava_column_land with base_x 0, the bubble at the column's own x. */
void lava_column_land_in_place(void)
{
	current_object->bubble.lava_column_base_x = 0;
	lava_column_become_bubble();
}

/* Turns the landed lava column into a lava bubble at z 1344: base_x += x_int, base_y = y_int,
   bubble_animation, handler bubble_near_parent_update. */
void lava_column_become_bubble(void)
{
	current_object->bubble.lava_column_base_x += current_object->x_int;
	current_object->bubble.lava_column_base_y = current_object->y_int;
	/* the variant a bubble pops by, the column's palette_timer in its place: 6 pops where it is */
	current_object->bubble.variant = current_object->cycle_sprite_palette.palette_timer;
	current_object->z = 0x5400000;
	current_object->sprite_flags = 0x1000u | SPRITE_ANCHOR_FEET;
	current_object->sprite_palette = 0xD000u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->handler = bubble_near_parent_update;
	current_object->animation_frame = 0u;
	current_object->animation = bubble_animation_data;
	current_object->animation_timer = 0;
	current_object->animation_speed = 4;
	project_object();
}

/* Spawns the object that fires the lava rocks' group slots: next_trigger = group_slot_triggers + the
   record's path, handler group_slot_trigger_update; clears group_slots. Returns it, NULL when no object
   was free. */
struct object *spawn_group_slot_trigger(const struct leader_spawn *record)
{
	struct object *trigger = NULL;

	trigger = allocate_object_outside_loop();
	if (trigger == NULL)
		return NULL;
	trigger->group_slot_trigger.next_trigger = record_at(group_slot_triggers_data, record->path);
	trigger->handler = group_slot_trigger_update;
	trigger->flags = 0u;
	memset(game->group_slots, 0, sizeof(game->group_slots));
	return trigger;
}

/* Steps through group_slot_triggers (scroll position, slot, value): once scroll_position reaches the
   entry and group_slots[slot] is taken (not 0) it becomes the value | SLOT_FIRED, which makes that row of
   lava rocks erupt after the delay, and the next entry follows. The end slot sets goal_unlocked; any
   negative slot removes the object. */
void group_slot_trigger_update(void)
{
	const struct group_slot_trigger_record *cursor = current_object->group_slot_trigger.next_trigger;

	if (game->scroll_position < cursor->position)
		return;
	if (cursor->slot >= 0)
	{
		if (game->group_slots[cursor->slot] != 0u)
		{
			game->group_slots[cursor->slot] = cursor->delay | SLOT_FIRED;
			current_object->group_slot_trigger.next_trigger = cursor + 1;
		}
		return;
	}
	if (cursor->slot == -0x8000)
		game->goal_unlocked = 0xFFu;
	delete_current_object();
}
