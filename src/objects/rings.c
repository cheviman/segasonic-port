/**
 *    Name:        objects/rings.c
 *    Description: rings: the stage rows, spinning, carried and scattered rings, sparkles; the unused gauge ring and template spawner
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

enum gauge_ring_step
{
	GAUGE_RING_RISING = 0,
	GAUGE_RING_FALLING = 1,
	GAUGE_RING_RISING_TOO = 2
};

/* A ring and its shadow go. */
static void delete_ring_and_shadow(void)
{
	free_piece(current_object->child);
	delete_current_object();
}

/* A ring taken: its sound and sparkle, and it goes with its shadow. */
static void take_ring(void)
{
	play_sound(SOUND_RING);
	spawn_ring_sparkle();
	delete_ring_and_shadow();
}

/* Whether the player touching a ring cannot take it: hurt or tumbling, with hurt_contact_delay running. */
bool toucher_cannot_take_ring(const struct object *toucher)
{
	const struct player *player = NULL;

	if ((int8_t)toucher->kind > CHARACTER_MIGHTY)
		return false;
	player = &game->players[toucher->player];
	return (player->state == PLAYER_HURT || player->state == PLAYER_TUMBLING) && player->hurt_contact_delay != 0;
}

/* The ring and its shadow go back to their full size and start to shrink away (scattered_ring_vanish). */
void start_ring_vanish(void)
{
	struct object *shadow = current_object->child;

	current_object->sprite_flags = SPRITE_ANCHOR_FEET;
	current_object->sprite_scale = 0x100;
	shadow->sprite_flags = VIDEO_SPRITE_DRAWN;
	shadow->sprite_scale = 0x100;
	current_object->handler = scattered_ring_vanish;
	scattered_ring_vanish();
}

/* The parts of a ring that its stage_object_templates record gives. */
static void init_ring_from_template(struct object *ring, const struct stage_object_template *model)
{
	ring->sprite_flags = model->sprite_flags;
	ring->sprite_frame = model->sprite_frame;
	ring->sprite_palette = model->sprite_palette;
	ring->hitbox_size_x = model->hitbox_size_x;
	ring->hitbox_size_y = 0u;
	ring->animation_speed = model->animation_speed;
	ring->animation_timer = model->animation_timer;
	ring->animation_frame = model->animation_frame;
	ring->kind = model->kind;
	ring->animation = data_link(model->animation);
	ring->handler = function_of(model->handler);
	ring->sprite_offset_x = model->sprite_offset_x;
	ring->sprite_offset_y = model->sprite_offset_y;
	ring->hitbox_height = model->hitbox_height;
}

/* A ring's shadow: its sprite, in a piece. */
static void init_ring_shadow(struct object *shadow)
{
	shadow->sprite_flags = VIDEO_SPRITE_UNZOOMED;
	shadow->sprite_palette = 0x9FFEu;
	shadow->sprite_frame = 0x5D90u;
}

/* The next ring of the row, at ring_row_x/_y (which move on a step), hover_height above its floor, and its
   shadow. */
static void spawn_row_ring(void)
{
	const struct stage_object_template *model = record_at(stage_object_templates_data, game->ring_row_template);
	struct object *ring = allocate_object_outside_loop(), *shadow = NULL;

	init_ring_from_template(ring, model);
	ring->row_ring.hover_height = model->hover_height;
	ring->row_ring.spawn_scroll_position = game->scroll_position;
	ring->health = (int8_t)game->scroll_position;    /* what the next object here finds: an icicle never sets its own */
	ring->row_ring.glint_timer = game->ring_row_next_80;
	game->ring_row_next_80 += 32;
	ring->flags = 0u;
	ring->x_int = game->ring_row_x;
	ring->x_fraction = 0u;
	ring->y_int = game->ring_row_y;
	ring->y_fraction = 0u;
	game->ring_row_x += game->ring_row_dx;
	game->ring_row_y += game->ring_row_dy;
	current_object = ring;
	find_floor();
	current_object->z = current_object->floor_z;
	current_object->z_int -= current_object->row_ring.hover_height;
	project_object();
	object_cursor = current_object;
	shadow = allocate_piece();
	init_ring_shadow(shadow);
	shadow->shadow_blink = 0u;
	object_cursor->child = shadow;
	shadow->parent = current_object;
}

/* Spawns the stage's ring rows (stage_template_spawns, started on the stage's first call): once the scroll
   reaches a record, its count of rings, a step apart, each with a shadow. A record passed by 256 is skipped;
   it waits while fewer objects or pieces than rings are free. */
void spawn_ring_rows(void)
{
	const struct ring_row *row = NULL;
	const uint32_t init_flags = game->stage_init_flags;

	game->stage_init_flags = init_flags | INIT_RING_ROWS;
	if ((init_flags & INIT_RING_ROWS) == 0u)
		game->ring_spawn_cursor = record_at(stage_template_spawns_data, stage_template_spawns[game->stage]);
	row = game->ring_spawn_cursor;
	if (row->position <= game->scroll_position)
	{
		if ((int16_t)(game->scroll_position - row->position) >= 256)
			game->ring_spawn_cursor = row + 1;
		else if (row->ring_count <= game->free_object_count && row->ring_count <= game->free_piece_count)
		{
			game->ring_row_template = row->template_offset;
			game->ring_row_rings_left = row->ring_count;
			game->ring_row_x = row->x;
			game->ring_row_y = row->y;
			game->ring_row_dx = row->dx;
			game->ring_row_dy = row->dy;
			game->ring_row_next_80 = 0u;
			do
				spawn_row_ring();
			while (game->ring_row_rings_left-- > 1);
			game->ring_spawn_cursor = row + 1;
		}
	}
}

/* Handler of the spinning ring: removed with its shadow while the map is shown or the "you failed" screen
   runs; touched, it is taken unless its toucher cannot take it; else ring_spin_keep_spinning. */
void ring_spin(void)
{
	if (game->map_screen_active != 0u || game->current_game_mode == GAME_MODE_YOU_FAILED)
	{
		delete_ring_and_shadow();
		return;
	}
	if ((current_object->flags & FLAG_TOUCHED) == 0u || toucher_cannot_take_ring(current_object->touched_by))
	{
		ring_spin_keep_spinning();
		return;
	}
	take_ring();
}

/* The bit that hides a ring's reflection: of reflection_owner's flags, or the current player's step_accumulator */
static bool reflection_is_hidden(void)
{
	return ((reflection_owner != NULL ? reflection_owner->flags : current_player->step_accumulator) & 0x10u) != 0u;
}

/* The spinning ring's frame while not taken: animates, with a glint at step 21; removed with its shadow once
   it leaves the screen, else touchable and drawn with its shadow. On slippery floors the shadow piece shows
   the ring again, mirrored as far below the floor as it is above, unless reflection_is_hidden. */
void ring_spin_keep_spinning(void)
{
	animate();
	if (current_object->animation_speed == current_object->animation_timer && current_object->animation_frame == 21u)
	{
		current_object->row_ring.unused_glint_timer = 120u;
		spawn_ring_glint();
	}
	update_screen_position();
	if (check_left_screen())
	{
		delete_ring_and_shadow();
		return;
	}
	add_to_touchable_list();
	queue_sprite_at_floor();
	if (current_object->floor_type != FLOOR_SLIPPERY || reflection_is_hidden())
	{
		draw_child_shadow();
		return;
	}
	if (current_object->floor_block >= 0 && current_object->child != NULL)
	{
		current_object = object_cursor->child;
		current_object->sprite_frame = object_cursor->sprite_frame;
		current_object->sprite_palette = (object_cursor->sprite_palette & 0x1FFFu) | 0x2000u;
		current_object->sprite_flags = VIDEO_SPRITE_UNZOOMED | SPRITE_ANCHOR_FEET;
		current_object->screen_x = object_cursor->projected_x - game->view_x + object_cursor->sprite_offset_x;
		current_object->screen_y = ((int32_t)(object_cursor->projected_y + ((uint32_t)object_cursor->floor_z - object_cursor->z + object_cursor->floor_z + 0x180000u)) >> 16) - game->view_y - object_cursor->sprite_offset_y;
		queue_sprite_at_depth((uint16_t)(current_object->screen_y - 24));
	}
}

/* Handler of a ring that does not spin: touched, its sound and it goes with its shadow; it goes off the
   screen too; else touchable and drawn with its shadow. */
void still_ring_wait(void)
{
	if ((current_object->flags & FLAG_TOUCHED) != 0u)
	{
		play_sound(SOUND_RING);
		delete_ring_and_shadow();
		return;
	}
	update_screen_position();
	if (is_off_screen())
	{
		delete_ring_and_shadow();
		return;
	}
	add_to_touchable_list();
	queue_sprite_at_floor();
	draw_child_shadow();
}

/* Handler of a carried ring until it stands on a platform, then carried_ring_spin; meanwhile a rider, not
   drawn, its shadow in the platform palette. */
void carried_ring_wait(void)
{
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
		current_object->handler = carried_ring_spin;
	add_to_rider_list();
	current_object->child->sprite_palette = 0x87A0u;
}

/* Handler of a ring that rides a platform: removed with its shadow while the map is shown; touched, it is
   taken unless its toucher cannot take it; else carried_ring_keep_spinning. */
void carried_ring_spin(void)
{
	if (game->map_screen_active != 0u)
	{
		delete_ring_and_shadow();
		return;
	}
	if ((current_object->flags & FLAG_TOUCHED) == 0u || toucher_cannot_take_ring(current_object->touched_by))
	{
		carried_ring_keep_spinning();
		return;
	}
	take_ring();
}

/* The frame of a ring riding a platform while not taken: it floats hover_height above the platform, on its
   floor block, with a glint at step 21; touchable and drawn with its shadow, removed with it once it leaves
   the screen. */
void carried_ring_keep_spinning(void)
{
	const struct object *platform = NULL;

	current_object->flags &= ~FLAG_WAS_ON_PLATFORM;
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
		current_object->flags |= FLAG_WAS_ON_PLATFORM;
	platform = current_object->platform;
	current_object->floor_z = platform->z;
	current_object->z = current_object->floor_z;
	current_object->z_int -= current_object->row_ring.hover_height;
	current_object->floor_block = platform->floor_block;
	animate();
	if (current_object->animation_speed == current_object->animation_timer && current_object->animation_frame == 21u)
	{
		current_object->row_ring.carried_glint_timer = 120u;
		current_object->row_ring.glint_timer_high = 0u;
		spawn_ring_glint();
	}
	update_screen_position();
	if (check_left_screen())
	{
		delete_ring_and_shadow();
		return;
	}
	add_to_touchable_list();
	queue_sprite_at_floor();
	draw_child_shadow();
}

/* Unused: does nothing. */
void carried_ring_spin_spare_return(void)
{

}

/* A thrown ring's sprite, box, animation and timers, at the current object, taking no touches yet. */
static void init_thrown_ring(struct object *ring)
{
	ring->sprite_flags = VIDEO_SPRITE_UNZOOMED | SPRITE_ANCHOR_FEET;
	ring->sprite_frame = 0x5E70u;
	ring->sprite_palette = 0x8430u;
	ring->hitbox_size_x = 16u;
	ring->hitbox_size_y = 0u;
	ring->hitbox_height = 32u;
	ring->kind = CONTACT_RING;
	ring->x = current_object->x;
	ring->y = current_object->y;
	ring->z = current_object->z;
	ring->animation_speed = 2;
	ring->animation_timer = 2;
	ring->animation_frame = 0u;
	ring->animation = ring_animation_data;
	ring->flags = FLAG_NO_CONTACT | FLAG_TOUCHED;
	ring->scattered_ring.lifetime = 300;
	ring->scattered_ring.pickup_delay = 30;
	ring->health = 30;
	ring->sprite_offset_x = 0;
	ring->sprite_offset_y = 0;
	ring->handler = scattered_ring_wait;
}

/* A thrown ring's jump, speed and direction (see scatter_rings); count is the rings left with it. */
static void throw_ring(struct object *ring, int16_t count)
{
	uint16_t direction = 0;

	ring->speed_z = 0;
	if (game->scatter_fixed >> 8 == 0u)
		ring->speed_z = -(int32_t)((next_random() & 0x1FFFFu) + 0x80000u);
	ring->speed = 0;
	if ((uint8_t)game->scatter_fixed == 0u)
		ring->speed = (next_random() & 0x7FFFFFu) + 0x800000u;
	if ((count & 1) == 0)
		ring->direction = 1024 - game->scatter_fixed;    /* the mirror of the one before */
	else
	{
		direction = (next_random() & 0xFFu) + 384u;
		ring->direction = direction;
		game->scatter_fixed = direction;
	}
}

/* Throws count rings (at most 10) from the current object, each with a shadow, until there is no room;
   returns the last one, NULL when none was made. A ring at an odd count takes a random direction, kept in
   scatter_fixed, and the next its mirror. Speed and jump are random only while scatter_fixed's bytes are 0,
   so the kept direction leaves later rings without them. */
static struct object *scatter_rings(int16_t count)
{
	struct object *ring = NULL, *shadow = NULL, *last_ring = NULL;

	if (count > 10)
		count = 10;
	do
	{
		if (game->free_piece_count <= 0)
			break;
		ring = allocate_object();
		if (ring == NULL)
			break;
		init_thrown_ring(ring);
		throw_ring(ring, count);
		current_object = ring;
		set_speed_from_direction();
		if ((object_cursor->flags & FLAG_WAS_ON_PLATFORM) != 0u)
		{
			current_object->flags |= FLAG_ON_PLATFORM;
			current_object->platform = object_cursor->platform;
		}
		last_ring = ring;
		shadow = allocate_piece();    /* a piece was free: there is one */
		init_ring_shadow(shadow);
		ring->child = shadow;
		shadow->parent = ring;
		count--;
	} while (count != 0);
	current_object = object_cursor;
	return last_ring;
}

/* One ring with no speed and no jump, which falls from where the current object is (scatter_fixed). */
void scatter_rings_fixed(void)
{
	game->scatter_fixed = 0xFFFFu;
	scatter_rings(1);
}

/* scatter_rings with scatter_fixed cleared first, so the rings get a random speed and jump (until the
   kept direction turns them off for the rings after the first odd count). */
struct object *scatter_rings_random(int16_t count)
{
	game->scatter_fixed = 0u;
	return scatter_rings(count);
}

/* Counts pickup_delay down: false once it has run out. The object keeps the count as its health, which the next
   one there may never set (icicle_update). */
bool ring_pickup_delay_runs(void)
{
	current_object->health = (int8_t)(current_object->scattered_ring.pickup_delay - 1);
	return current_object->scattered_ring.pickup_delay-- > 1;
}

/* Handler of a ring just thrown: moves while pickup_delay counts down, players ignoring its touches; then
   goes on to scattered_ring_live. */
void scattered_ring_wait(void)
{
	if (ring_pickup_delay_runs())
	{
		move_scattered_ring();
		return;
	}
	current_object->flags &= ~FLAG_NO_CONTACT;
	current_object->handler = scattered_ring_live;
	scattered_ring_live();
}

/* Handler of a scattered ring that can be taken: after lifetime frames it shrinks away; touched, it is taken
   unless its toucher cannot take it; else it moves on. */
void scattered_ring_live(void)
{
	if (current_object->scattered_ring.lifetime-- <= 1)
	{
		start_ring_vanish();
		return;
	}
	if ((current_object->flags & FLAG_TOUCHED) == 0u || toucher_cannot_take_ring(current_object->touched_by))
	{
		move_scattered_ring();
		return;
	}
	take_ring();
}

/* Moves a scattered ring by its speed, stepping back and turning round when the floor ahead is more than 8
   above it; it falls and bounces with three quarters of its speed_z, and glints. On screen it is touchable,
   a rider and drawn with its shadow; off it, it shrinks away. */
void move_scattered_ring(void)
{
	int32_t rebound_speed = 0;

	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	find_floor();
	if ((int16_t)(current_object->z_int - current_object->floor_z_int) > 8)
	{
		current_object->x -= current_object->speed_x;
		current_object->y -= current_object->speed_y;
		current_object->speed_x = -current_object->speed_x;
		current_object->speed_y = -current_object->speed_y;
		current_object->floor_block = current_object->previous_floor_block;
		current_object->floor_z = current_object->previous_floor_z;
	}
	current_object->speed_z += 0x6000;
	current_object->z += current_object->speed_z;
	if (current_object->floor_z_int <= current_object->z_int)
	{
		current_object->z = current_object->floor_z;
		rebound_speed = -current_object->speed_z;
		current_object->speed_z = rebound_speed - (rebound_speed >> 2);
	}
	project_object();
	animate();
	if (current_object->animation_speed == current_object->animation_timer && current_object->animation_frame == 21u)
		spawn_ring_glint();
	if (is_off_screen_margin(32u, 88u))
	{
		start_ring_vanish();
		return;
	}
	current_object->flags &= ~FLAG_WAS_ON_PLATFORM;
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
		current_object->flags |= FLAG_WAS_ON_PLATFORM;
	add_to_touchable_list();
	add_to_rider_list();
	queue_sprite_at_floor();
	draw_child_shadow();
}

/* Handler of a scattered ring going away: drifts on while it and its shadow shrink; removed with its shadow
   once it has shrunk away. */
void scattered_ring_vanish(void)
{
	struct object *shadow = NULL;
	int16_t old_scale = 0;

	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	shadow = current_object->child;
	shadow->sprite_scale -= 16;
	old_scale = current_object->sprite_scale;
	current_object->sprite_scale = old_scale - 16;
	if (old_scale > 16)
	{
		project_object();
		queue_sprite_at_floor();
		draw_child_shadow();
		return;
	}
	delete_ring_and_shadow();
}

/* The sparkle of a taken ring, 16 up from the current object; nothing when no object is free. */
void spawn_ring_sparkle(void)
{
	struct object *sparkle = allocate_object();

	if (sparkle == NULL)
		return;
	sparkle->animation = ring_sparkle_animation_data;
	sparkle->sprite_offset_x = 0;
	sparkle->sprite_offset_y = -16;
	init_sparkle_object(sparkle);
}

/* A glint on the current ring, 16 right of it and 8 up; nothing when no object is free. */
void spawn_ring_glint(void)
{
	struct object *glint = allocate_object();

	if (glint == NULL)
		return;
	glint->animation = ring_glint_animation_data;
	glint->sprite_offset_x = 16;
	glint->sprite_offset_y = -8;
	init_sparkle_object(glint);
}

/* Sets up a new sparkle or glint at the current object: unzoomed, its animation to start from the first step
   at 2 frames a step, sparkle_start next. */
void init_sparkle_object(struct object *sparkle)
{
	sparkle->sprite_flags = VIDEO_SPRITE_UNZOOMED;
	sparkle->sprite_palette = 0x1B0u;
	sparkle->flags = 0u;
	sparkle->handler = sparkle_start;
	sparkle->x = current_object->x;
	sparkle->y = current_object->y;
	sparkle->floor_z = current_object->floor_z;
	sparkle->z = current_object->z;
	sparkle->animation_frame = 0xFFu;
	sparkle->animation_timer = 0;
	sparkle->animation_speed = 2;
}

/* First frame of a sparkle or glint: projects it to the screen, then becomes sparkle_animate. */
void sparkle_start(void)
{
	project_object();
	current_object->handler = sparkle_animate;
	sparkle_animate();
}

/* Handler of a sparkle or glint: animates it and draws it just in front of its floor point; removed at the
   end of its animation. */
void sparkle_animate(void)
{
	if (animate().at_last_step != 0u)
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	queue_sprite_at_depth((uint16_t)(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + 16));
}

/* Unused: spawns a ring that flies from the current object (its parent) to that player's health gauge, to
   get there across in 60 frames (gauge_ring_update). */
void spawn_gauge_ring(void)
{
	struct object *ring = allocate_object();

	if (ring == NULL)
		return;
	ring->sprite_flags = VIDEO_SPRITE_DRAWN;
	ring->sprite_palette = 0x8430u;
	ring->sprite_frame = 0x5E70u;
	ring->sprite_offset_x = 0;
	ring->sprite_offset_y = 0;
	ring->handler = gauge_ring_update;
	ring->flags = 0u;
	ring->sprite_scale = 0x100;
	ring->animation = ring_animation_data;
	ring->animation_speed = 4;
	ring->animation_timer = 0;
	ring->animation_frame = 0u;
	ring->parent = current_object;
	ring->screen_x = current_object->screen_x;
	ring->screen_y = current_object->screen_y - 32;
	ring->x_int = current_object->screen_x;
	ring->x_fraction = 0u;
	ring->y_int = ring->screen_y;
	ring->y_fraction = 0u;
	ring->gauge_ring.base_y = ring->screen_y;
	ring->direction = 0u;
	ring->gauge_ring.step = GAUGE_RING_RISING;
	ring->kind = current_object->kind;
	ring->speed_x = (int16_t)(hud_gauge_positions_3p[current_object->player].x + 16 - ring->screen_x) * 0x10000 / 60;
	ring->gauge_ring.turn_speed = 136u;
	ring->gauge_ring.hop_timer = 30;
	play_sound(SOUND_COIN);
}

/* Unused: the gauge ring's handler: rises, then falls into its gauge. */
void gauge_ring_update(void)
{
	switch (current_object->gauge_ring.step)
	{
	case GAUGE_RING_RISING:
	case GAUGE_RING_RISING_TOO:
		gauge_ring_rise();
		break;
	case GAUGE_RING_FALLING:
		gauge_ring_fall_into_gauge();
		break;
	}
	animate();
	queue_sprite();
}

/* Unused: the gauge ring's first step: moves across while it rises along a sine arc; after hop_timer frames
   it falls, from the gauge's height, by the distance down to it. */
void gauge_ring_rise(void)
{
	uint16_t gauge_y = 0, y = 0;

	current_object->x += current_object->speed_x;
	current_object->screen_x = current_object->x_int;
	current_object->direction = (current_object->direction + current_object->gauge_ring.turn_speed) & 0x3FFF;
	y = ((int16_t)-sine_table[current_object->direction >> 4] >> 8) + current_object->gauge_ring.base_y;
	current_object->y_int = y;
	current_object->screen_y = y;
	if (current_object->gauge_ring.hop_timer-- <= 1)
	{
		current_object->gauge_ring.step++;
		gauge_y = hud_gauge_positions_3p[current_object->kind].y;
		current_object->gauge_ring.base_y = gauge_y;
		current_object->gauge_ring.drop_height = -(int32_t)(uint16_t)((gauge_y - current_object->screen_y) * 4);
		current_object->gauge_ring.turn_speed = 136u;
	}
}

/* Unused: the gauge ring's second step: moves across and drops along a sine arc onto its gauge while it
   shrinks; once gone, the parent's health goes up by 1. */
void gauge_ring_fall_into_gauge(void)
{
	current_object->x += current_object->speed_x;
	current_object->screen_x = current_object->x_int;
	current_object->direction = (current_object->direction + current_object->gauge_ring.turn_speed) & 0x3FFF;
	current_object->y = (uint32_t)sine_table[current_object->direction >> 4] * current_object->gauge_ring.drop_height + ((uint32_t)current_object->gauge_ring.base_y << 16);
	current_object->screen_y = current_object->y_int;
	current_object->sprite_scale -= 8;
	if (current_object->sprite_scale > 0)
		return;
	current_object->parent->health++;
	delete_current_object();
}

/* Puts a template ring at template_spawn_x/_y/_z: projected, on its floor, with its shadow. */
static void place_template_ring(struct object *ring)
{
	struct object *shadow = NULL;

	ring->row_ring.spawn_scroll_position = game->scroll_position;
	ring->health = (int8_t)game->scroll_position;    /* what the next object here finds: an icicle never sets its own */
	ring->flags = 0u;
	ring->x_int = game->template_spawn_x;
	ring->x_fraction = 0u;
	ring->y_int = game->template_spawn_y;
	ring->y_fraction = 0u;
	ring->z_int = game->template_spawn_z;
	ring->z_fraction = 0u;
	current_object = ring;
	project_object();
	find_floor();
	reflection_owner = current_object;
	shadow = allocate_piece();    /* a piece was free: there is one */
	init_ring_shadow(shadow);
	ring->child = shadow;
	shadow->parent = ring;
}

/* Unused: with a piece free, spawns the first of stage_object_templates (the spinning ring) at x, y, z with a
   shadow (place_template_ring); current_object is kept. */
void spawn_first_stage_template(uint16_t x, uint16_t y, uint16_t z)
{
	struct object *ring = NULL, *saved_current_object = current_object;

	game->template_spawn_x = x;
	game->template_spawn_y = y;
	game->template_spawn_z = z;
	if (game->free_piece_count > 0)
	{
		ring = allocate_object();
		if (ring != NULL)
		{
			init_ring_from_template(ring, stage_object_templates_data);
			place_template_ring(ring);
		}
	}
	current_object = saved_current_object;
}

/* Unused: spawn_first_stage_template for the template_index-th of stage_object_templates. */
void spawn_stage_template(uint16_t template_index, uint16_t x, uint16_t y, uint16_t z)
{
	struct object *ring = NULL, *saved_current_object = current_object;

	game->template_spawn_x = x;
	game->template_spawn_y = y;
	game->template_spawn_z = z;
	game->template_spawn_index = template_index;
	if (game->free_piece_count > 0)
	{
		ring = allocate_object();
		if (ring != NULL)
		{
			init_ring_from_template(ring, record_at(stage_object_templates_data, game->template_spawn_index * sizeof(struct stage_object_template)));
			place_template_ring(ring);
		}
	}
	current_object = saved_current_object;
}
