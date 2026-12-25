/**
 *    Name:        objects/stage_09.c
 *    Description: stage 9's objects, the ice: the handle rod between two posts, the spear traps, the ice cube launcher, the padded wall, the snow mound, the ice blocks and the moving ice platform, the crumbling ice floor, the icicles
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* a handle sits this far from the one before it */
#define HANDLE_SPACING 18u
/* handle_rod.end_position once the rod is being removed */
#define ROD_REMOVED 0xFFFFu

/* The first handle becomes the near post, a rod's length from the pivot; one more object is the far post. */
static void handle_rod_add_posts(void)
{
	uint32_t length = 0;
	int32_t offset_x = 0;
	struct object *far_post = NULL, *second = NULL;

	current_object = object_cursor->child;
	object_cursor->child = NULL;
	object_cursor->handle_rod.angle = 768u;
	second = current_object->child;
	current_object->child = NULL;
	current_object->sprite_frame = 0x74C8u;
	current_object->sprite_palette = 0x1060u;
	current_object->projected_x = second->projected_x;
	current_object->projected_y = second->projected_y;
	current_object->projected_x -= 17u;
	current_object->projected_y_int += 3u;
	current_object->z = object_cursor->z;
	current_object->handler = handle_rod_post_init;
	current_object->sprite_scale = 0x100;
	length = current_object->handle_rod_handle.index * HANDLE_SPACING;
	offset_x = sine_of_300 * 4u * length;
	current_object->projected_x += offset_x >> 16;
	current_object->projected_y -= offset_x >> 1;
	current_object->z += cosine_of_300 * 4u * length;
	game->spawn_count = 1u;
	spawn_objects(&far_post);
	copy_position_to(far_post);
	far_post->projected_x -= 18u;
	far_post->projected_y_int -= 6u;
	far_post->handle_rod_handle.fallen = 1u;
	far_post->handler = handle_rod_post_init;
}

/* The pivot of a handle rod and its handles, each higher than the one before: the first becomes the near
   post, the second is the grip a player holds. Then the two posts. */
void handle_rod_init(void)
{
	uint16_t angle_offset = 0, angle_step = 0;
	uint32_t index = 0;
	struct object *first = NULL, *grip_handle = NULL;

	current_object->sprite_scale = 0x100;
	current_object->sprite_frame = 0x73B8u;
	current_object->sprite_palette = 0x9170u;
	current_object->handle_rod.angle = 802u;
	current_object->handle_rod.swing_accel = 0x60;
	game->spawn_count = current_object->handle_count;
	current_object->z_int -= current_object->handle_count * HANDLE_SPACING;
	if (!spawn_objects(&first))
		return;
	current_object->child = first;
	current_object->parent = first;
	grip_handle = first->child;
	current_object->handler = handle_rod_wait;
	angle_step = divide_s16(1024u, current_object->handle_count);
	for (index = current_object->handle_count; index != 0u; index--)
	{
		current_object = current_object->child;
		copy_position_from_cursor();
		current_object->sprite_frame = object_cursor->sprite_frame;
		current_object->sprite_palette = object_cursor->sprite_palette;
		current_object->handler = handle_rod_handle_init;
		current_object->handle_rod_handle.start_angle = object_cursor->handle_rod.angle;
		current_object->handle_rod_handle.rod_angle_speed = object_cursor->handle_rod.angle_speed;
		current_object->sprite_scale = object_cursor->sprite_scale;
		current_object->handle_rod_handle.grip_and_index = index;
		angle_offset = angle_step * index;
		current_object->spawn_arg_1 = 1024u - angle_offset;
		current_object->spawn_arg_2 += angle_offset;
		current_object->z_int += index * HANDLE_SPACING;
	}
	grip_handle->handle_rod_handle.grip = 1u;
	grip_handle->handle_rod_handle.rod = object_cursor;
	grip_handle->spawn_arg_2 = object_cursor->x_int;
	grip_handle->hitbox_size_x = 16u;
	grip_handle->kind = CONTACT_ROD_HANDLE;
	handle_rod_add_posts();
	object_cursor->z_int -= 24u;
}

/* Gives the handle its shadow, then handle_rod_handle_update. */
void handle_rod_handle_init(void)
{
	struct object *shadow = NULL;

	game->spawn_count = 1u;
	shadow = add_pieces_to_current_object();
	if (shadow != NULL)
	{
		current_object->handler = handle_rod_handle_update;
		shadow->sprite_frame = 0x5D80u;
		shadow->sprite_palette = 0x87A0u;
		shadow->sprite_scale = 0x80;
	}
}

/* Draws the rod's pivot, keeps its screen y for the handles' depth and lets players ride
   it. */
static void handle_rod_draw(void)
{
	current_object->handle_rod.screen_y = current_object->screen_y;
	queue_sprite_at_depth(current_object->handle_rod.screen_y);
	add_to_rider_list();
}

/* The rod stays up until the near post (its parent) falls. Then it either drops the players who hold it or
   pulls them along and speeds the scroll, and starts to swing. */
void handle_rod_wait(void)
{
	unproject_object();
	if (current_object->parent->handle_rod_handle.fallen != 0u)
	{
		current_object->handler = handle_rod_start_swing;
		if (current_object->drops_players == 0u)
		{
			game->players_pulled = 1u;
			game->stage_09_drift_fast = 1u;
		}
		else
			game->handle_rod_drop_players = 1u;
	}
	handle_rod_draw();
}

/* The flags set for the players last one frame: clears them and swings. */
void handle_rod_start_swing(void)
{
	game->handle_rod_drop_players = 0u;
	game->players_pulled = 0u;
	current_object->handler = handle_rod_swing;
	handle_rod_swing();
}

/* The pendulum: speeds up to the bottom, then slows, losing speed on every swing (a rod that drops players
   bounces back instead). Once slow it hangs still; past end_position it goes. */
void handle_rod_swing(void)
{
	if (current_object->end_position < game->scroll_position)
	{
		current_object->end_position = ROD_REMOVED;
		current_object->handler = handle_rod_remove;
		return;
	}
	unproject_object();
	if (current_object->handle_rod.swing_side != 0u)
	{
		if (current_object->drops_players != 0u)
		{
			current_object->handle_rod.angle = 0u;
			current_object->handle_rod.angle_speed = -(current_object->handle_rod.angle_speed >> 1);
			current_object->handle_rod.swing_accel = -current_object->handle_rod.swing_accel;
			current_object->handle_rod.swing_side = 0u;
		}
		else if ((int16_t)current_object->handle_rod.angle >= 512)
		{
			if (current_object->handle_rod.angle_speed < -0x100)
				current_object->handle_rod.angle_speed += 0x100u;
			current_object->handle_rod.angle_speed++;
			current_object->handle_rod.swing_accel = -current_object->handle_rod.swing_accel;
			current_object->handle_rod.swing_side = 0u;
		}
	}
	else if (current_object->handle_rod.angle == 0u && current_object->handle_rod.angle_speed <= 0x100)
	{
		current_object->handle_rod.angle = 0u;
		current_object->handler = handle_rod_hang;
		handle_rod_draw();
		return;
	}
	else if ((int16_t)current_object->handle_rod.angle <= 512)
	{
		if (current_object->handle_rod.angle_speed > 0x100)
			current_object->handle_rod.angle_speed -= 0x100u;
		current_object->handle_rod.angle_speed--;
		current_object->handle_rod.swing_accel = -current_object->handle_rod.swing_accel;
		current_object->handle_rod.swing_side = 1u;
	}
	current_object->handle_rod.angle_speed += current_object->handle_rod.swing_accel;
	current_object->handle_rod.angle += current_object->handle_rod.angle_speed >> 8;
	current_object->handle_rod.angle &= 0x3FFu;
	handle_rod_draw();
}

/* The rod hangs straight down, falling when there is no floor under it, until end_position. */
void handle_rod_hang(void)
{
	if ((current_object->flags & FLAG_ON_PLATFORM) == 0u && current_object->floor_z_int >= 2048)
		fall_to_floor();
	move_object_projected();
	if (current_object->end_position < game->scroll_position)
	{
		current_object->end_position = ROD_REMOVED;
		current_object->handler = handle_rod_remove;
		return;
	}
	handle_rod_draw();
}

/* Removes the rod's pivot and its handles. */
void handle_rod_remove(void)
{
	delete_object_and_children();
}

/* A handle sits at its distance from the pivot along the rod's angle, and goes with the rod. The grip is
   touched and ridden. Its shadow is drawn unless the rod drops its players. */
void handle_rod_handle_update(void)
{
	uint32_t distance = 0, rod_angle = 0, offset_z = 0;
	int32_t offset_x = 0;
	struct object *rod = NULL;

	rod = current_object->parent;
	if (rod->end_position == ROD_REMOVED)
	{
		delete_object_and_children();
		return;
	}
	if (current_object->handle_rod_handle.grip == 0u)
		move_object_projected_no_floor();
	else
	{
		move_object_projected();
		add_to_touchable_list();
		add_to_rider_list();
	}
	if (current_object->handle_rod_handle.start_angle == 768u || rod->handle_rod.angle != 0u)
	{
		rod_angle = rod->handle_rod.angle;
		distance = current_object->handle_rod_handle.index * HANDLE_SPACING;
		offset_x = sine_table[rod_angle] * 4u * distance;
		offset_z = cosine_table[rod_angle] * 4u * distance;
		current_object->speed_x = offset_x;
		current_object->speed_y = -(offset_x >> 1);
		current_object->speed_z = offset_z;
	}
	else
	{
		current_object->speed_x = 0;
		current_object->speed_y = 0;
		current_object->speed_z = 0x10000u * (current_object->handle_rod_handle.index * HANDLE_SPACING);
	}
	current_object->projected_x = rod->projected_x;
	current_object->projected_y = rod->projected_y;
	current_object->z = rod->z;
	current_object->floor_z = rod->floor_z;
	if (current_object->screen_x <= 325 && current_object->screen_y >= 0)
	{
		queue_sprite_at_depth(current_object->handle_rod_handle.index * 4u + rod->handle_rod.screen_y);
		if (rod->drops_players == 0u)
		{
			current_object = current_object->child;
			place_sprite_at_cursor_floor();
			queue_sprite();
		}
	}
}

/* A post of the rod: the near one with its arm, or the far one when fallen is already set. */
void handle_rod_post_init(void)
{
	struct object *arm = NULL;

	unproject_object();
	add_to_rider_list();
	current_object->sprite_frame = 0x74C8u;
	if (current_object->handle_rod_handle.fallen != 0u)
		current_object->sprite_frame = 0x74D8u;
	current_object->sprite_palette = 0x9060u;
	current_object->handler = handle_rod_post_update;
	if (current_object->handle_rod_handle.fallen == 0u)
	{
		game->spawn_count = 1u;
		/* bug kept: with no piece free, object_cursor is written instead */
		arm = object_or_held(add_pieces_to_current_object(), object_cursor);
		arm->sprite_frame = 0x74D0u;
		arm->sprite_palette = object_cursor->sprite_palette;
	}
}

/* A post falls once it has no floor under it. The near post's arm is drawn over it. */
void handle_rod_post_update(void)
{
	unproject_object();
	if ((current_object->flags & FLAG_ON_PLATFORM) == 0u && current_object->floor_z_int >= 2048)
	{
		current_object->handle_rod_handle.fallen = 1u;
		current_object->handler = handle_rod_post_fall;
	}
	add_to_rider_list();
	if (current_object->handle_rod_handle.fallen == 0u)
	{
		queue_sprite();
		current_object = current_object->child;
		place_sprite_near_cursor(19, -42);
		queue_sprite_in_bucket(0u);
	}
	else
		queue_sprite_at_depth(current_object->parent->handle_rod.screen_y);
}

/* The post falls to its floor until it leaves the screen. */
void handle_rod_post_fall(void)
{
	move_object_projected();
	if (!delete_if_off_screen())
	{
		fall_to_floor();
		queue_sprite_at_floor();
	}
}

/* A spear trap facing plus x. */
void spear_trap_init_facing_plus_x(void)
{
	current_object->direction = 256u;
	spear_trap_init();
}

/* A spear trap facing minus x. */
void spear_trap_init_facing_minus_x(void)
{
	current_object->direction = 768u;
	spear_trap_init();
}

/* The spear trap: the spears and the clip entries that cut them off at the floor line. spawn_arg_2 is the
   first wait, spawn_arg_1 the wait between rises. */
void spear_trap_init(void)
{
	current_object->sprite_flags = 0x5000u;
	current_object->sprite_frame = 0x7FFu;
	current_object->sprite_palette = 0u;
	current_object->sprite_scale = 0x7FF;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 24u;
	current_object->hitbox_size_y = 24u;
	current_object->hitbox_offset_x = -4;
	current_object->hitbox_offset_y = -19;
	current_object->hitbox_height = 256u;
	current_object->spear_trap.phase_timer = current_object->spawn_arg_2;
	current_object->spear_trap.spear_z = current_object->z;
	current_object->handler = spear_trap_wait;
	current_object = current_object->child;
	current_object->sprite_frame = 0x73A0u;
	current_object->sprite_palette = 0x9050u;
	current_object->sprite_flags = 0u;
	current_object = current_object->child;
	current_object->sprite_flags = 0x5000u;
	current_object->sprite_palette = 0u;
	current_object->sprite_scale = 0x7FF;
	current_object = current_object->child;
	current_object->sprite_flags = 0x5000u;
	current_object->sprite_frame = 0x7FFu;
	current_object->sprite_palette = 0u;
	current_object->sprite_scale = 0x7FF;
	current_object = current_object->child;
	current_object->sprite_frame = 0x73A0u;
	current_object->sprite_palette = 0x3050u;
	current_object->sprite_flags = 0u;
	current_object = current_object->child;
	current_object->sprite_flags = 0x5000u;
	current_object->sprite_palette = 0u;
	current_object->sprite_scale = 0x7FF;
	current_object = current_object->child;
	current_object->sprite_frame = 0x7390u;
	current_object->sprite_palette = 0x3030u;
	current_object = current_object->child;
	current_object->sprite_frame = 0x7388u;
	current_object->sprite_palette = 0x3030u;
	current_object = current_object->child;
	current_object->sprite_frame = 0x7398u;
	current_object->sprite_palette = 0x9040u;
	current_object = current_object->child;
	current_object->sprite_frame = 0x73A8u;
	current_object->sprite_palette = 0x9040u;
}

/* The spears rest, out of reach, until phase_timer runs out; then they rise. */
void spear_trap_wait(void)
{
	current_object->health = 127;
	if (delete_if_off_screen())
		return;
	if (current_object->spear_trap.phase_timer-- != 0u)
	{
		spear_trap_draw();
		return;
	}
	current_object->spear_trap.phase_timer = 12;
	current_object->kind = CONTACT_CRAWLER;
	current_object->handler = spear_trap_rise;
	spear_trap_rise();
}

/* The spears shoot up, hurting what they touch; then they stay up, solid. */
void spear_trap_rise(void)
{
	current_object->speed_z -= 0x10F00;
	if (current_object->spear_trap.phase_timer-- != 0u)
	{
		spear_trap_draw_touchable();
		return;
	}
	play_sound(SOUND_SPEARS);
	current_object->speed_z = 0;
	current_object->spear_trap.phase_timer = 60;
	current_object->kind = CONTACT_SOLID_STURDY;
	current_object->handler = spear_trap_stay_up;
	spear_trap_stay_up();
}

/* The spears stay up for phase_timer frames, then fall back. */
void spear_trap_stay_up(void)
{
	if (current_object->spear_trap.phase_timer-- != 0u)
	{
		spear_trap_draw_touchable();
		return;
	}
	current_object->handler = spear_trap_retract;
	spear_trap_retract();
}

/* The spears fall back to the floor, then wait again. */
void spear_trap_retract(void)
{
	current_object->z = current_object->spear_trap.spear_z;
	if (fall_to_floor() == 0)
	{
		current_object->spear_trap.phase_timer = current_object->spawn_arg_1;
		current_object->handler = spear_trap_wait;
	}
	spear_trap_draw_touchable();
}

/* The spears drawn and touchable. */
void spear_trap_draw_touchable(void)
{
	add_to_touchable_list();
	spear_trap_draw();
}

/* Draws the spear trap's pieces by the floor's screen y, the clip entries cutting the spears at the floor
   line. The spears' height is kept in spear_z, apart from z. */
void spear_trap_draw(void)
{
	uint16_t floor_y = 0;

	current_object->z = current_object->spear_trap.spear_z;
	move_object_projected();
	floor_y = current_object->floor_z_int - current_object->z_int + current_object->screen_y;
	queue_sprite_at_depth(floor_y);
	current_object = current_object->child;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y + 57u;
	queue_sprite_at_depth(floor_y);
	current_object = current_object->child;
	current_object->sprite_frame = floor_y - 5u;
	queue_sprite_at_depth(floor_y);
	current_object = current_object->child;
	queue_sprite_in_bucket(255u);
	current_object = current_object->child;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y + 57u;
	queue_sprite_in_bucket(255u);
	current_object = current_object->child;
	current_object->sprite_frame = floor_y + 32u;
	queue_sprite_in_bucket(255u);
	current_object = current_object->child;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = floor_y + 32u;
	queue_sprite_in_bucket(254u);
	current_object = current_object->child;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = floor_y + 32u;
	queue_sprite_in_bucket(255u);
	current_object = current_object->child;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = floor_y;
	queue_sprite_at_depth(current_object->screen_y - 15u);
	current_object = current_object->child;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = floor_y;
	queue_sprite_at_depth(current_object->screen_y - 15u);
	current_object = object_cursor;
	current_object->spear_trap.spear_z = current_object->z;
	current_object->z = current_object->floor_z;
}

/* The ice cube launcher: solid, stepping through its frames. */
void ice_launcher_init(void)
{
	current_object->sprite_frame = 0x7420u;
	current_object->sprite_palette = 0x9110u;
	current_object->ice_launcher.last_step = 15;
	current_object->sprite_flags = 9u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_height = 40u;
	current_object->kind = CONTACT_SOLID;
	current_object->handler = ice_launcher_update;
}

/* The ice cube and its shadow. */
static void ice_launcher_launch(void)
{
	struct object *cube = NULL, *shadow = NULL;

	game->spawn_count = 2u;
	cube = spawn_object_with_pieces(NULL);
	if (cube == NULL)
		return;
	object_cursor->ice_launcher.step_timer += 3u;
	copy_position_to(cube);
	cube->projected_x -= 43u;
	cube->projected_y_int += 79u;
	cube->sprite_frame = 0x7418u;
	cube->sprite_palette = object_cursor->sprite_palette;
	cube->flags |= FLAG_BOX;
	cube->hitbox_size_x = 34u;
	cube->hitbox_size_y = 66u;
	cube->hitbox_offset_x = -11;
	cube->hitbox_offset_y = -60;
	cube->hitbox_height = 40u;
	cube->kind = CONTACT_MOVING_BOX;
	cube->launched_ice = true;
	cube->handler = ice_cube_slide;
	cube->speed = ice_cube_speeds[current_object->cube_speed_index];
	shadow = cube->child;
	shadow->sprite_frame = 0x7418u;
	shadow->sprite_palette = 0x31D0u;
}

/* Steps through the launcher's frames, each with its hitbox, and launches an ice cube on one of them. Goes
   once scroll_position reaches spawn_arg_2. */
void ice_launcher_update(void)
{
	uint32_t frame = 0;
	const struct hitbox_offset_pair *offset = NULL;
	const struct hitbox_size_pair *size = NULL;

	unproject_object();
	if (current_object->spawn_arg_2 <= game->scroll_position)
	{
		delete_object_and_children();
		return;
	}
	if (current_object->ice_launcher.step_timer-- == 0u)
	{
		current_object->ice_launcher.step++;
		if (current_object->ice_launcher.last_step < current_object->ice_launcher.step)
		{
			current_object->ice_launcher.step = 0;
			current_object->sprite_frame = 0x7420u;
			current_object->ice_launcher.step_timer = 0u;
		}
		else
		{
			frame = ice_launcher_frames[current_object->ice_launcher.step];
			current_object->sprite_frame = ice_launcher_sprites[frame];
			size = &ice_launcher_hitbox_sizes[frame];
			current_object->hitbox_size_x = size->size_x;
			current_object->hitbox_size_y = size->size_y;
			offset = ice_launcher_hitbox_offsets + frame;
			current_object->hitbox_offset_x = offset->x;
			current_object->hitbox_offset_y = offset->y;
			current_object->ice_launcher.step_timer = ice_launcher_frame_durations[current_object->step_duration_index];
			if (current_object->ice_launcher.step == 12)
				ice_launcher_launch();
		}
	}
	add_to_touchable_list();
	queue_sprite_at_depth(current_object->screen_y + 48u);
}

/* The launched ice cube slides over the floor, hitting what is in its way, until it leaves the screen. */
void ice_cube_slide(void)
{
	current_object->health = 127;
	move_object_projected();
	fall_to_floor();
	if (!delete_if_off_screen())
	{
		direction_to_speed(current_object->speed, 694u, &current_object->speed_x, &current_object->speed_y);
		queue_sprite_at_depth(current_object->screen_y - 16u);
		current_object = current_object->child;
		current_object->screen_x = object_cursor->screen_x;
		current_object->screen_y = object_cursor->screen_y + 30u;
		queue_sprite_in_bucket(255u);
		current_object = object_cursor;
		add_to_hitter_list();
	}
}

/* Objects of type 17: they do nothing. */
void inert_object_update(void)
{
}

/* The padded wall and the four pads along it, each on its own; all go at spawn_arg_1. */
void padded_wall_init(void)
{
	uint32_t i = 0;
	struct object *pad = NULL, *next = NULL;

	game->spawn_count = 4u;
	if (!spawn_objects(&pad))
		return;
	current_object->sprite_frame = 0x77D0u;
	current_object->sprite_palette = 0x91A0u;
	current_object->handler = padded_wall_update;
	current_object->sprite_flags = 0xAu;
	for (i = 0; i < 4; i++)
	{
		copy_position_to(pad);
		pad->direction = 768u;
		pad->projected_x += 7u + (i + 1u) * 38u;
		pad->projected_y_int += (i + 1u) * 19u - 10u;
		pad->sprite_frame = 0x77A8u;
		pad->sprite_palette = 0x9180u;
		pad->spawn_arg_1 = object_cursor->spawn_arg_1;
		pad->sprite_flags = 9u;
		pad->flags |= FLAG_BOX;
		pad->hitbox_size_x = 23u;
		pad->hitbox_size_y = 53u;
		pad->hitbox_offset_x = -110;
		pad->hitbox_offset_y = 21;
		pad->hitbox_height = 32u;
		pad->kind = CONTACT_PADDED_WALL;
		pad->handler = wall_pad_update;
		next = pad->child;
		pad->child = NULL;
		current_object = next;
		pad = next;
	}
}

/* The wall is drawn until scroll_position passes spawn_arg_1. */
void padded_wall_update(void)
{
	unproject_object();
	if (game->scroll_position <= current_object->spawn_arg_1)
	{
		queue_sprite();
		return;
	}
	delete_object_and_children();
}

/* A pad of the padded wall: once touched it gives, playing its frames once. */
void wall_pad_update(void)
{
	uint32_t step = 0;

	unproject_object();
	if (current_object->spawn_arg_1 < game->scroll_position)
	{
		delete_object_and_children();
		return;
	}
	if (current_object->wall_pad.frame_step != 0u || (current_object->flags & FLAG_TOUCHED) != 0u)
	{
		if (current_object->wall_pad.frame_timer-- == 0u)
		{
			current_object->wall_pad.frame_step++;
			current_object->wall_pad.frame_step %= 11;
			step = current_object->wall_pad.frame_step;
			current_object->sprite_frame = wall_pad_sprites[wall_pad_frames[step]];
			current_object->wall_pad.frame_timer = wall_pad_frame_durations[step];
		}
	}
	queue_sprite();
	add_to_touchable_list();
}

/* The snow mound: solid and ridden, with the two pieces of its burst and its reflection on the ice. */
void snow_mound_init(void)
{
	current_object->projected_y_int += 32u;
	add_to_rider_list();
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = 0x7B30u;
	current_object->sprite_palette = 0x91B0u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 34u;
	current_object->hitbox_size_y = 33u;
	current_object->hitbox_offset_x = -33;
	current_object->hitbox_offset_y = 3;
	current_object->hitbox_height = 32u;
	current_object->kind = CONTACT_SOLID;
	current_object->snow_mound.part_3_frame = 4u;
	current_object->handler = snow_mound_update;
	current_object = current_object->child;
	current_object->sprite_flags = 0u;
	current_object->sprite_palette = 0x91B0u;
	current_object = current_object->child;
	current_object->sprite_flags = SPRITE_FLIP_X;
	current_object->sprite_palette = 0x91B0u;
	current_object = current_object->child;
	current_object->sprite_flags = SPRITE_FLIP_Y;
	current_object->sprite_palette = 0x31C0u;
}

/* At the first touch the mound bursts, giving out its rings first. */
void snow_mound_update(void)
{
	move_object_projected();
	fall_to_floor();
	if (delete_if_off_screen())
		return;
	if (current_object->snow_mound.bursting == 0u)
	{
		if ((current_object->flags & FLAG_TOUCHED) == 0u)
		{
			snow_mound_draw();
			return;
		}
		current_object->snow_mound.bursting = 1u;
		if (current_object->snow_mound_ring_count != 0u)
		{
			game->released_ring_flip = 0u;
			game->rings_to_release = current_object->snow_mound_ring_count;
			game->released_ring_angle = current_object->spawn_arg_2;
			game->released_rings_random = current_object->random_scatter;
			drop_rings();
		}
	}
	snow_mound_burst();
}

/* The mound and its pieces step through the burst's frames at their own pace, then go. */
void snow_mound_burst(void)
{
	uint32_t frame = 0;
	struct object *part_2 = NULL, *part_3 = NULL;

	current_object->snow_mound.frame_count++;
	current_object->snow_mound.part_3_count++;
	if (current_object->snow_mound.frame_count <= 1)
	{
		snow_mound_draw();
		return;
	}
	if (current_object->snow_mound.burst_frame <= 14)
	{
		frame = current_object->snow_mound.burst_frame;
		current_object->sprite_frame = snow_mound_burst_frames[frame];
		current_object->snow_mound.frame_count = 0;
		current_object->snow_mound.burst_frame++;
		frame += 2u;
		if (frame <= 14u)
		{
			part_2 = current_object->child;
			part_2->sprite_frame = snow_mound_burst_frames[frame];
			if (current_object->snow_mound.part_3_count > 2)
			{
				part_3 = current_object->child->child;
				current_object->snow_mound.part_3_count = 0;
				current_object->snow_mound.part_3_frame++;
				part_3->sprite_frame = snow_mound_burst_frames[current_object->snow_mound.part_3_frame];
			}
		}
		snow_mound_draw();
		return;
	}
	current_object->snow_mound.frame_count = 0;
	current_object->snow_mound.part_3_count = 0;
	current_object->snow_mound.burst_frame = 0;
	current_object->snow_mound.bursting = 0u;
	current_object->snow_mound.part_3_frame = 4u;
	current_object->sprite_frame = snow_mound_burst_frames[0];
	delete_object_and_children();
}

/* The whole mound with its reflection below, or the pieces of the burst. */
void snow_mound_draw(void)
{
	struct object *part_2 = NULL;

	queue_sprite_at_depth(current_object->screen_y + 18u);
	if (current_object->snow_mound.burst_frame == 0)
	{
		add_to_touchable_list();
		add_to_rider_list();
		current_object = object_cursor->child->child->child;
		current_object->sprite_frame = object_cursor->sprite_frame;
		place_sprite_near_cursor(0u, 21u);
		queue_sprite_in_bucket(255u);
		return;
	}
	current_object = object_cursor->child;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	queue_sprite_at_depth(current_object->screen_y + 17u);
	current_object = object_cursor->child->child;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y - 22u;
	queue_sprite();
	part_2 = object_cursor->child;
	current_object = part_2->child->child;
	current_object->sprite_frame = part_2->sprite_frame;
	place_sprite_near_cursor(0u, 21u);
	queue_sprite_in_bucket(255u);
}

/* ice_block.state; an ..._AGAIN state, here and below, does what the start does */
enum { ICE_BLOCK_START, ICE_BLOCK_STILL, ICE_BLOCK_SLIDING, ICE_BLOCK_START_AGAIN };

/* Once enough objects are free, lays a row of ice blocks along y, then goes. */
void ice_block_row_start(void)
{
	struct object *block = NULL;

	current_object->ice_block_row.blocks_left = 14;
	current_object->handler = ice_block_row_start;
	if (game->free_object_count < current_object->ice_block_row.blocks_left)
		return;
	for (; current_object->ice_block_row.blocks_left > 0; current_object->ice_block_row.blocks_left--)
	{
		block = object_or_held(allocate_object(), block);
		block->sprite_flags = 0x1002u;
		block->sprite_frame = 0x7498u;
		block->sprite_palette = 0x9130u;
		block->handler = ice_block_update;
		block->flags = FLAG_BOX;
		block->hitbox_size_x = 32u;
		block->hitbox_size_y = 92u;
		block->hitbox_height = 80u;
		block->sprite_offset_x = 0;
		block->sprite_offset_y = 0;
		block->hitbox_offset_x = 0;
		block->hitbox_offset_y = 0;
		block->kind = CONTACT_SOLID_STURDY;
		block->speed_z = 0;
		block->ice_block.state = ICE_BLOCK_START;
		block->x = -0x2B20000;
		block->y = current_object->y;
		block->z = 0x780000;
		current_object->y_int -= 92u;
	}
	delete_current_object();
}

/* An ice block rests until touched, then slides towards minus x (at the speed of what pushed it, when that
   is no player) and falls off the end. */
void ice_block_update(void)
{
	uint32_t push_speed = 0;
	struct object *pusher = NULL;

	switch (current_object->ice_block.state)
	{
	case ICE_BLOCK_START:
	case ICE_BLOCK_START_AGAIN:
		current_object->ice_block.state++;
		project_object();
		return;
	case ICE_BLOCK_STILL:
		if (check_left_screen_margin(80u))
		{
			delete_current_object();
			return;
		}
		if ((current_object->flags & FLAG_TOUCHED) != 0u)
		{
			current_object->ice_block.state++;
			pusher = object_or_first(current_object->touched_by);
			push_speed = 0x10000u;
			/* kinds 0 to 2 are the players */
			if ((int8_t)pusher->kind > CHARACTER_MIGHTY)
				push_speed = (uint16_t)pusher->speed_fraction << 8;
			current_object->speed_x = push_speed;
		}
		add_to_touchable_list();
		update_screen_position();
		queue_sprite_at_depth(current_object->screen_y + 32u);
		return;
	case ICE_BLOCK_SLIDING:
		current_object->x -= current_object->speed_x;
		if (current_object->x_int <= -698)
		{
			current_object->speed_z += 0x6000;
			current_object->z += current_object->speed_z;
		}
		project_object();
		if (current_object->screen_y < 288)
		{
			queue_sprite_at_depth(current_object->screen_y + 32u);
			return;
		}
		delete_current_object();
		return;
	}
}

/* how far the ice platform's leader travels to each side */
#define ICE_PLATFORM_REACH 135

/* a state of the ice platform's piece */
enum { ICE_PIECE_START, ICE_PIECE_CARRIED, ICE_PIECE_FALLING, ICE_PIECE_START_AGAIN };

/* The unseen leader of the moving ice platform, from its stage record. NULL with no object free. */
struct object *spawn_ice_platform_leader(const struct ice_leader_spawn *record)
{
	struct object *leader = NULL;

	leader = allocate_object_outside_loop();
	if (leader == NULL)
		return NULL;
	game->group_leaders[record->leader & 3u] = leader;
	leader->ice_platform_leader.end_position = record->end_position;
	leader->ice_platform_leader.travel = record->x - record->reference_x;
	leader->x_int = record->x;
	leader->x_fraction = 0u;
	leader->y_int = record->y;
	leader->y_fraction = 0u;
	leader->z_int = record->z;
	leader->z_fraction = 0u;
	leader->floor_z = leader->z;
	leader->handler = ice_platform_leader_move;
	leader->speed_x = 0x10000;
	leader->speed_y = 0;
	leader->flags = 0u;
	leader->sprite_offset_x = 0;
	leader->sprite_offset_y = 0;
	game->moving_floor_object = leader;
	return leader;
}

/* Moves the ice platform to and fro, turning back at the end of its travel. */
void ice_platform_leader_move(void)
{
	project_object();
	if (current_object->ice_platform_leader.end_position <= game->scroll_position)
	{
		delete_current_object();
		return;
	}
	current_object->x += current_object->speed_x;
	current_object->ice_platform_leader.travel += current_object->speed_x_int;
	if (current_object->ice_platform_leader.travel < -ICE_PLATFORM_REACH || current_object->ice_platform_leader.travel > ICE_PLATFORM_REACH)
	{
		current_object->ice_platform_leader.travel = 0;
		current_object->speed_x = -current_object->speed_x;
		play_sound(SOUND_EARTHQUAKE);
	}
}

/* A piece of the ice platform follows its leader and is stood on until an icicle lands on it: then it
   falls. The last piece and the falling ones are drawn at another priority. */
void ice_platform_piece_update(void)
{
	struct object *leader = NULL;

	switch (current_object->member_state)
	{
	case ICE_PIECE_START:
	case ICE_PIECE_START_AGAIN:
		current_object->member_state++;
		current_object->speed_z = 0;
		project_object();
		if (current_object->member_number == 3u)
			current_object->part_list = ice_platform_falling_piece_parts_data;
		return;
	default: /* every other value too, so the one after ICE_PIECE_START_AGAIN is carried */
	case ICE_PIECE_CARRIED:
		if (check_left_screen_margin(96u))
		{
			delete_current_object();
			return;
		}
		if (current_object->icicle_landed != 0u)
		{
			current_object->member_state++;
			current_object->part_list = ice_platform_falling_piece_parts_data;
		}
		leader = current_object->parent;
		current_object->x = leader->x;
		current_object->y = leader->y;
		current_object->x_int -= current_object->member_number * 45u;
		add_to_platform_list();
		project_object();
		current_object->draw_depth = current_object->screen_y + current_object->group_member.depth_offset - current_object->sprite_offset_y;
		queue_sprite_at_depth(current_object->draw_depth);
		return;
	case ICE_PIECE_FALLING:
		if (!is_off_screen())
		{
			current_object->speed_z += 0x6000;
			current_object->z += current_object->speed_z;
			update_screen_position();
			queue_sprite_at_depth(current_object->draw_depth);
			return;
		}
		delete_current_object();
		return;
	}
}

/* ice_floor_block.state */
enum { ICE_FLOOR_START, ICE_FLOOR_STILL, ICE_FLOOR_SHAKING, ICE_FLOOR_FALLING, ICE_FLOOR_START_AGAIN };

/* Once enough objects are free, lays a floor of ice cubes, 5 rows of 7, on its floor block. */
void ice_floor_start(void)
{
	uint32_t column = 0, row = 0;
	const struct floor_block *floor = NULL;
	struct object *cube = NULL;

	if (game->free_object_count < 9)
		return;
	game->ice_row_start_x = current_object->x;
	game->ice_cube_floor_block = ice_floor_floors[current_object->sprite_frame];
	for (row = 0; row < 5; row++)
	{
		for (column = 0; column < 7; column++)
		{
			cube = object_or_held(allocate_object(), cube);
			cube->sprite_flags = 0x100Au;
			cube->sprite_frame = 0x7490u;
			cube->sprite_palette = 0x9120u;
			cube->handler = ice_floor_block_update;
			cube->flags = 0u;
			cube->hitbox_size_x = 48u;
			cube->hitbox_size_y = 48u;
			cube->hitbox_height = 48u;
			cube->sprite_offset_x = 2;
			cube->sprite_offset_y = -16;
			cube->hitbox_offset_x = 0;
			cube->hitbox_offset_y = 0;
			cube->speed_z = 0;
			cube->ice_floor_block.state = ICE_FLOOR_START;
			cube->floor_block = game->ice_cube_floor_block;
			if (column == 0u)
				cube->sprite_palette |= 0x2000u;
			cube->x = current_object->x;
			cube->y = current_object->y;
			current_object->x_int += 46u;
			floor = floor_block_at_offset(cube->floor_block);
			cube->floor_z_int = floor->height;
			cube->floor_z_fraction = 0u;
			cube->z = cube->floor_z;
		}
		current_object->y_int += 46u;
		current_object->x = game->ice_row_start_x;
	}
	delete_current_object();
}

/* The screen y of the floor under an object. */
static int32_t floor_screen_y(const struct object *object)
{
	return ((int32_t)((uint32_t)object->projected_y + object->floor_z) >> 16) - game->view_y;
}

/* A cube of the ice floor holds until a player stands on it, shakes (much longer for an invulnerable one)
   and then falls. */
void ice_floor_block_update(void)
{
	struct object *rider = NULL;

	switch (current_object->ice_floor_block.state)
	{
	case ICE_FLOOR_START:
	case ICE_FLOOR_START_AGAIN:
		current_object->ice_floor_block.state++;
		project_object();
		return;
	case ICE_FLOOR_STILL:
		if (check_left_screen())
		{
			delete_current_object();
			return;
		}
		if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
		{
			rider = current_object->platform;
			/* kinds 0 to 2 are the players */
			if ((int8_t)rider->kind <= CHARACTER_MIGHTY)
			{
				current_object->ice_floor_block.state++;
				current_object->ice_floor_block.shake_offset = 1;
				current_object->ice_floor_block.shake_timer = 0u;
				current_object->ice_floor_block.shake_duration = 30;
				play_sound(SOUND_ICE_SHAKE);
				if (game->players[rider->player].invulnerable_timer > 0)
					current_object->ice_floor_block.shake_duration = 300;
			}
		}
		add_to_platform_list();
		update_screen_position();
		current_object->draw_depth = current_object->screen_y;
		queue_sprite_at_depth(current_object->draw_depth);
		return;
	case ICE_FLOOR_SHAKING:
		if (current_object->ice_floor_block.shake_duration-- <= 1)
		{
			current_object->ice_floor_block.state++;
			current_object->sprite_palette |= 0x2000u;
			play_sound(SOUND_ICE_FALL);
		}
		if ((int8_t)current_object->ice_floor_block.shake_timer-- <= 1)
		{
			current_object->ice_floor_block.shake_timer = 2u;
			current_object->z_int += current_object->ice_floor_block.shake_offset;
			current_object->ice_floor_block.shake_offset = -current_object->ice_floor_block.shake_offset;
		}
		add_to_platform_list();
		update_screen_position();
		current_object->draw_depth = current_object->screen_y;
		queue_sprite_at_depth(current_object->draw_depth);
		return;
	case ICE_FLOOR_FALLING:
		if (is_off_screen())
		{
			delete_current_object();
			return;
		}
		current_object->speed_z += 0x6000;
		current_object->z += current_object->speed_z;
		update_screen_position();
		current_object->draw_depth = floor_screen_y(current_object) + current_object->sprite_offset_y;
		queue_sprite_at_depth(current_object->draw_depth);
		return;
	}
}

/* a dropper's direction (and its icicles') is direction >> 8 (enum quarter); a full turn moves as
   QUARTER_Y_UP */

/* icicle_update.state */
enum
{
	ICICLE_START,
	ICICLE_FALLING,
	ICICLE_STABBING,
	ICICLE_SINKING,
	ICICLE_AIM,
	ICICLE_DROPPING,
	ICICLE_WITH_PIECE,
	ICICLE_SINKING_LINED_UP,
	ICICLE_START_AGAIN,
};

/* marks a dropper, an icicle and its cracks keep in their own flags */
#define DROPPER_STARTED 0x80000000u
#define ROW_LINED_UP 0x1u
#define CRACKS_STARTED 0x1u

/* Waits until the dropper before it is done, then takes its place, direction and path from
   icicle_dropper_records. */
void icicle_dropper_start(void)
{
	const struct icicle_dropper_record *dropper_record = NULL;

	if (game->icicle_dropper_ready == 0u)
		return;
	game->icicle_dropper_ready = 0u;
	dropper_record = record_at(icicle_dropper_records_data, icicle_dropper_records[current_object->sprite_frame]);
	current_object->x_int = dropper_record->x;
	current_object->x_fraction = 0u;
	current_object->y_int = dropper_record->y;
	current_object->y_fraction = 0u;
	current_object->z_int = dropper_record->z;
	current_object->z_fraction = 0u;
	current_object->floor_z = current_object->z;
	current_object->direction = dropper_record->direction;
	current_object->icicle_dropper.record_flags = dropper_record->flags;
	current_object->icicle_dropper.path = record_at(icicle_dropper_scripts_data, dropper_record->script);
	current_object->handler = icicle_dropper_move;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->chaser.holding_back = 0u;
	current_object->icicle_dropper.platform_offset = 0;
	current_object->icicle_dropper.travel = 384;
	current_object->chaser.wait_timer = 1;
	current_object->flags = 0u;
	game->group_leaders[2u] = current_object;
}

/* The path is over: the next dropper may start. The last dropper goes on to the stage's goal. */
static void icicle_dropper_end_path(void)
{
	game->icicle_dropper_ready = 0xFFu;
	if (current_object->icicle_dropper.last_dropper != 0u)
	{
		current_object->icicle_dropper.finish_timer = 3u;
		current_object->handler = icicle_dropper_finish;
		icicle_dropper_finish();
		return;
	}
	delete_current_object();
}

/* The unseen chaser that drops rows of icicles: holds back after a player's mishap, and takes the next step
   of its path once the scroll or its own place reaches it. */
void icicle_dropper_move(void)
{
	bool reached = false;
	uint32_t flags = 0;
	const struct icicle_dropper_step *path = NULL;

	flags = current_object->flags;
	current_object->flags = flags | DROPPER_STARTED;
	if ((flags & DROPPER_STARTED) != 0u)
	{
		if (current_object->chaser.holding_back != 0u)
		{
			icicle_dropper_move_step();
			return;
		}
		if (game->no_player_in_play != 0u || game->player_mishap != 0u || game->player_dropping_in != 0u)
		{
			current_object->chaser.holding_back = 0xFFu;
			current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
			current_object->chaser.base_speed = 0;
			current_object->chaser.hold_start_position = game->scroll_position;
			current_object->chaser.hold_timer = 255;
			current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
			if (current_object->direction < 256 || current_object->direction > 512)
				current_object->chaser.screen_threshold = 352;
			else
				current_object->chaser.screen_threshold = -32;
			icicle_dropper_move_step();
			return;
		}
	}
	if (current_object->chaser.wait_timer-- > 1)
	{
		icicle_dropper_move_step();
		return;
	}
	current_object->chaser.wait_timer = 0;
	path = current_object->icicle_dropper.path;
	if (current_object->icicle_dropper.rides_platform != 0u)
	{
		if (current_object->icicle_dropper.platform_offset_int < path[-1].end_coordinate)
			icicle_dropper_check_scroll_position(path);
		else
			icicle_dropper_end_path();
		return;
	}
	switch (current_object->direction >> 8)
	{
	case QUARTER_Y_DOWN:
		reached = current_object->y_int <= path[-1].end_coordinate;
		break;
	case QUARTER_X_UP:
		reached = path[-1].end_coordinate <= current_object->x_int;
		break;
	case QUARTER_Y_UP:
	case QUARTER_FULL_TURN:
		reached = path[-1].end_coordinate <= current_object->y_int;
		break;
	case QUARTER_X_DOWN:
		reached = path[-1].end_coordinate >= current_object->x_int;
		break;
	default:
		return;
	}
	if (reached)
		icicle_dropper_load_record(path);
	else
		icicle_dropper_check_scroll_position(path);
}

/* Takes the next step of the path once scroll_position reaches it. */
void icicle_dropper_check_scroll_position(const struct icicle_dropper_step *step)
{
	if (game->scroll_position < step->position)
		icicle_dropper_move_step();
	else
		icicle_dropper_load_record(step);
}

/* Loads a step of the path; a negative catch_up_factor ends it. */
void icicle_dropper_load_record(const struct icicle_dropper_step *step)
{
	if (step->catch_up_factor < 0)
	{
		icicle_dropper_end_path();
		return;
	}
	current_object->chaser.screen_threshold = step->screen_threshold;
	current_object->chaser.catch_up_factor = step->catch_up_factor;
	current_object->chaser.base_speed = step->base_speed;
	current_object->chaser.wait_timer = step->wait;
	current_object->icicle_dropper.path = step + 1;
	icicle_dropper_move_step();
}

/* The last dropper once every player has finished, before the goal opens. */
static bool last_dropper_after_all_finished(void)
{
	return current_object->icicle_dropper.last_dropper != 0u && game->players_finished[0] == 0xFFu && game->players_finished[1] == 0xFFu && game->players_finished[2] == 0xFFu && game->goal_unlocked == 0u;
}

/* Back to the threshold and speed from before the hold. */
static void icicle_dropper_end_hold_back(void)
{
	current_object->chaser.holding_back = 0u;
	current_object->chaser.screen_threshold = current_object->chaser.saved_threshold;
	current_object->chaser.base_speed = current_object->chaser.saved_base_speed;
}

/* The dropper stays on its floor, or rides the ice platform, and moves unless it is holding back. */
void icicle_dropper_move_step(void)
{
	if (current_object->icicle_dropper.rides_platform == 0u)
	{
		find_floor();
		current_object->z = current_object->floor_z;
	}
	else
	{
		current_object->x = game->moving_floor_object->x;
		current_object->x -= current_object->icicle_dropper.platform_offset;
		current_object->x_int += 45u;
	}
	project_object();
	if (current_object->chaser.holding_back == 0u)
	{
		icicle_dropper_choose_speed();
		return;
	}
	if ((int16_t)(game->scroll_position - current_object->chaser.hold_start_position) >= 768 || last_dropper_after_all_finished())
	{
		icicle_dropper_end_hold_back();
		icicle_dropper_catch_up_speed();
		return;
	}
	if (game->no_player_in_play != 0u)
		current_object->chaser.hold_timer = 255;
	if (current_object->chaser.hold_timer-- == 0u)
	{
		icicle_dropper_end_hold_back();
		icicle_dropper_catch_up_speed();
		return;
	}
	icicle_dropper_choose_speed();
}

/* base_speed once the dropper is past screen_threshold; else it stops waiting and catches up. */
void icicle_dropper_choose_speed(void)
{
	bool past_threshold = false;

	switch (current_object->direction >> 8)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_X_DOWN:
		past_threshold = current_object->screen_x <= current_object->chaser.screen_threshold;
		break;
	case QUARTER_X_UP:
	case QUARTER_Y_UP:
	case QUARTER_FULL_TURN:
		past_threshold = current_object->chaser.screen_threshold <= current_object->screen_x;
		break;
	default:
		return;
	}
	if (past_threshold)
	{
		icicle_dropper_move_at_speed(current_object->chaser.base_speed);
		return;
	}
	current_object->chaser.wait_timer = 0;
	if (current_object->chaser.holding_back != 0u)
		icicle_dropper_end_hold_back();
	icicle_dropper_catch_up_speed();
}

/* The catching-up speed, from the camera's speed on this slope; at least base_speed. */
void icicle_dropper_catch_up_speed(void)
{
	int16_t move_speed = 0;
	uint32_t slope_factor = 0;

	if ((current_object->floor_slope | current_object->floor_type) != 0u)
		slope_factor = floor_slope_factors[current_object->floor_slope * 2u];
	compute_camera_slope_speed(slope_factor);
	/* the product is cut to 16 bits before the shift */
	move_speed = (uint16_t)((uint32_t)game->camera_slope_speed_int * current_object->chaser.catch_up_factor) >> 8;
	if (current_object->chaser.base_speed < move_speed)
		icicle_dropper_move_at_speed(move_speed);
	else
		icicle_dropper_move_at_speed(current_object->chaser.base_speed);
}

/* Moves the dropper at move_speed once its wait is over, and drops a row of icicles every so far unless the
   last row lined up. */
void icicle_dropper_move_at_speed(uint16_t move_speed)
{
	int16_t row_spacing = 0;
	uint32_t direction = 0, step = 0;

	game->chaser_speed = move_speed;
	if (current_object->chaser.wait_timer <= 0)
	{
		if (last_dropper_after_all_finished())
			game->chaser_speed = 0x400;
		direction = current_object->direction >> 8;
		if (direction <= QUARTER_FULL_TURN)
		{
			step = game->chaser_speed;
			current_object->icicle_dropper.travel += step;
			step <<= 12;
			current_object->icicle_dropper.platform_offset += step;
			if (current_object->icicle_dropper.rides_platform == 0u)
			{
				switch (direction)
				{
				case QUARTER_Y_DOWN:
					current_object->y -= step;
					break;
				case QUARTER_X_UP:
					current_object->x += step;
					break;
				case QUARTER_Y_UP:
				case QUARTER_FULL_TURN:
					current_object->y += step;
					break;
				case QUARTER_X_DOWN:
					current_object->x -= step;
					break;
				}
			}
		}
	}
	if ((current_object->flags & ROW_LINED_UP) != 0u)
		return;
	row_spacing = 1024;
	if (current_object->icicle_dropper.rides_platform != 0u)
		row_spacing = 768;
	if (row_spacing <= current_object->icicle_dropper.travel)
	{
		current_object->icicle_dropper.travel -= row_spacing;
		drop_icicle_row();
	}
}

/* The last dropper waits for its icicles to open the goal, then goes. */
void icicle_dropper_finish(void)
{
	if ((int8_t)game->goal_unlocked >= 3)
	{
		if ((int16_t)current_object->icicle_dropper.finish_timer-- <= 1)
		{
			game->goal_unlocked = 0xFFu;
			delete_current_object();
		}
	}
}

/* A new icicle of the row, above the dropper and icicle_row_offset across its way. */
static void icicle_place(struct object *icicle)
{
	icicle->sprite_flags = 0x1004u;
	icicle->sprite_frame = 0x74A0u;
	icicle->sprite_palette = 0x9140u;
	icicle->handler = icicle_update;
	icicle->hitbox_size_x = 40u;
	icicle->hitbox_centre_x = 0;
	icicle->hitbox_centre_y = -16;
	icicle->sprite_offset_x = 0;
	icicle->sprite_offset_y = 0;
	icicle->hitbox_height = 160u;
	icicle->flags = FLAG_SENDS_ITS_WAY;
	icicle->kind = CONTACT_ICICLE;
	icicle->speed_z = 1;
	icicle->direction = current_object->direction;
	icicle->speed = 0;
	icicle->icicle_update.dropper_flags = current_object->icicle_dropper.record_flags;
	icicle->icicle_update.state = ICICLE_START;
	if (icicle->icicle_update.rides_platform != 0u)
		icicle->icicle_update.state = ICICLE_AIM;
	icicle->x = current_object->x;
	icicle->y = current_object->y;
	icicle->z = current_object->z;
	icicle->z_int -= 224u;
	icicle->floor_z = current_object->z;
	switch (current_object->direction >> 8)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_Y_UP:
	case QUARTER_FULL_TURN:
	case 5: /* past a full turn counts as minus y */
		icicle->x_int += game->icicle_row_offset;
		break;
	case QUARTER_X_UP:
	case QUARTER_X_DOWN:
		icicle->y_int += game->icicle_row_offset;
		break;
	}
}

/* Near the end of a leg of the path an icicle lines up short of it, to make a wall there. */
static void icicle_line_up(struct object *icicle)
{
	bool lined_up = false;
	int16_t end_coordinate = current_object->icicle_dropper.path[-1].end_coordinate;

	switch (current_object->direction >> 8)
	{
	case QUARTER_Y_DOWN:
		if ((int16_t)(end_coordinate - current_object->y_int) >= -64)
		{
			icicle->y_int = end_coordinate + 32u;
			lined_up = true;
		}
		break;
	case QUARTER_X_UP:
		if ((int16_t)(end_coordinate - current_object->x_int) <= 64)
		{
			icicle->x_int = end_coordinate - 32u;
			lined_up = true;
		}
		break;
	case QUARTER_Y_UP:
	case QUARTER_FULL_TURN:
		if ((int16_t)(end_coordinate - current_object->y_int) <= 64)
		{
			icicle->y_int = end_coordinate - 32u;
			lined_up = true;
		}
		break;
	case QUARTER_X_DOWN:
		if ((int16_t)(end_coordinate - current_object->x_int) >= -64)
		{
			icicle->x_int = end_coordinate + 32u;
			lined_up = true;
		}
		break;
	}
	if (lined_up)
	{
		icicle->flags |= ROW_LINED_UP;
		current_object->flags |= ROW_LINED_UP;
		icicle->icicle_update.line_coordinate = end_coordinate;
	}
}

/* The shadow that follows an icicle on the floor. */
static void icicle_add_shadow(struct object *icicle)
{
	struct object *shadow = allocate_object();

	shadow->sprite_flags = 0u;
	shadow->sprite_palette = 0x1FFEu;
	shadow->sprite_frame = 0x5D90u;
	shadow->sprite_scale = 1;
	shadow->handler = icicle_shadow_follow;
	shadow->sprite_offset_x = 0;
	shadow->sprite_offset_y = 0;
	shadow->flags = 0u;
	shadow->speed_z = 0;
	shadow->icicle_shadow.blink_timer = 0;
	shadow->parent = icicle;
	shadow->x = icicle->x;
	shadow->y = icicle->y;
	shadow->z = current_object->z;
	shadow->floor_z = current_object->z;
	/* bug kept: the palette goes to the dropper, not to the shadow */
	if (current_object->icicle_dropper.rides_platform != 0u)
		current_object->sprite_palette = 0x87A0u;
}

/* Drops a row of three icicles, each with its shadow, after a short random wait. */
void drop_icicle_row(void)
{
	uint32_t i = 0;
	struct object *icicle = NULL;

	game->icicle_row_offset = 32u;
	for (i = 0; i < 3; i++)
	{
		if (game->free_object_count == 0)
			break;
		icicle = allocate_object();
		icicle_place(icicle);
		game->icicle_row_offset += 72u;
		if (icicle->icicle_update.rides_platform == 0u)
			icicle_line_up(icicle);
		icicle->icicle_update.timer = (next_random() & 0x1Fu) + 60;
		if (game->free_object_count == 0)
			break;
		icicle_add_shadow(icicle);
	}
}

/* The stabbed icicle, heard while on screen, touchable and drawn at its floor. */
static void icicle_draw_stabbed(void)
{
	if ((uint16_t)(current_object->screen_x + 8u) < 336u)
		play_sound(SOUND_STAB);
	update_screen_position();
	add_to_touchable_list();
	current_object->draw_depth = floor_screen_y(current_object);
	queue_sprite_at_depth(current_object->draw_depth);
}

/* The icicle stabs into its floor: a copy draws the part below (a lined-up one draws itself), clip entries
   cut it off, and cracks spread round it. */
static void icicle_stab(void)
{
	uint32_t i = 0;
	struct object *buried_part = NULL, *cracks = NULL, *last = NULL, *previous = NULL;

	if ((current_object->flags & ROW_LINED_UP) == 0u)
	{
		buried_part = allocate_object();
		buried_part->sprite_flags = current_object->sprite_flags;
		buried_part->sprite_frame = current_object->sprite_frame;
		buried_part->sprite_palette = current_object->sprite_palette;
		buried_part->sprite_palette &= 0x1FFFu;
		buried_part->sprite_palette |= 0x2000u;
		buried_part->handler = icicle_buried_part_draw;
		buried_part->x = current_object->x;
		buried_part->y = current_object->y;
		buried_part->floor_z = current_object->floor_z;
		buried_part->parent = current_object;
		current_object->child = buried_part;
		last = buried_part;
	}
	else
		last = current_object;
	for (i = 0; i < 2; i++)
	{
		previous = last;
		last = object_or_held(allocate_piece(), last);
		last->sprite_flags = 0x5000u;
		last->sprite_frame = 224u;
		last->sprite_palette = 0u;
		last->sprite_scale = 320;
		last->sprite_layer = 0u;
		last->screen_y = 0;
		last->screen_x = 0;
		last->hitbox_size_x = 0u;
		last->parent = previous;
		previous->child = last;
	}
	cracks = object_or_held(allocate_object(), last);
	cracks->sprite_flags = 0x1004u;
	cracks->sprite_palette = 0x9150u;
	cracks->handler = icicle_cracks_spread;
	cracks->x = current_object->x;
	cracks->y = current_object->y;
	cracks->floor_z = current_object->floor_z;
	cracks->z = cracks->floor_z;
	cracks->flags = 0u;
	cracks->sprite_offset_x = 0;
	cracks->sprite_offset_y = 0;
	cracks->parent = current_object;
	cracks->animation = icicle_crack_animation_data;
	cracks->animation_frame = 0xFFu;
	cracks->animation_speed = 0;
	cracks->animation_timer = 0;
	current_object->icicle_update.state++;
	if ((current_object->flags & ROW_LINED_UP) != 0u)
		current_object->icicle_update.state = ICICLE_SINKING_LINED_UP;
}

/* Removes a stabbed icicle with its clip entries. */
static void icicle_remove_with_clips(void)
{
	free_piece(current_object->child);
	free_piece(current_object->child->child);
	delete_current_object();
}

/* The stabbed icicle sinks further, then becomes a wall. */
static void icicle_sink(void)
{
	int16_t depth = 0;

	if (current_object->speed_z != 0)
	{
		current_object->z += current_object->speed_z;
		if ((int16_t)(current_object->z_int - current_object->floor_z_int) >= 112)
		{
			current_object->speed_z = 0;
			set_icicle_wall_box();
		}
	}
	if (game->map_screen_active != 0u || is_off_screen_margin(48u, 160u))
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	add_to_touchable_list();
	depth = floor_screen_y(current_object) - 16;
	if (depth < -16)
		depth = -16;
	if (depth > 238)
		depth = 238;
	current_object->draw_depth = depth;
	queue_sprite_at_depth(depth);
}

/* The icicle aimed at the ice platform falls; where it meets a piece it sticks in it and the piece falls. */
static void icicle_fall_on_platform(void)
{
	struct object *platform = NULL;

	if (current_object->z_int >= 800)
	{
		delete_current_object();
		return;
	}
	if (current_object->icicle_update.timer-- <= 1)
	{
		current_object->icicle_update.timer = 0;
		current_object->speed_z += 0x6000;
		current_object->z += current_object->speed_z;
		if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
		{
			platform = current_object->platform;
			if (platform->z_int <= current_object->z_int)
			{
				current_object->icicle_update.state++;
				current_object->speed_z = 0;
				current_object->sprite_palette |= 0x2000u;
				platform->icicle_landed = 0xFFu;
			}
		}
	}
	update_screen_position();
	add_to_rider_list();
	queue_sprite_at_floor();
}

/* The wall a lined-up icicle makes stands on its line. */
static void icicle_snap_to_line(void)
{
	switch (current_object->direction >> 8)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_FULL_TURN:
		current_object->y_int = current_object->icicle_update.line_coordinate;
		current_object->hitbox_offset_y = 0;
		break;
	case QUARTER_X_UP:
		current_object->x_int = current_object->icicle_update.line_coordinate;
		break;
	case QUARTER_Y_UP:
		current_object->y_int = current_object->icicle_update.line_coordinate;
		break;
	case QUARTER_X_DOWN:
		current_object->x_int = current_object->icicle_update.line_coordinate;
		current_object->hitbox_offset_x = 0;
		break;
	}
}

/* A lined-up icicle, drawing its own clip entries: sinks, counts towards the goal when it counts_goal and
   snaps to the line. */
static void icicle_sink_lined_up(void)
{
	uint16_t floor_y = 0;

	if (current_object->speed_z != 0)
	{
		current_object->z += current_object->speed_z;
		if ((int16_t)(current_object->z_int - current_object->floor_z_int) >= 112)
		{
			current_object->speed_z = 0;
			if (current_object->icicle_update.counts_goal != 0u)
				game->goal_unlocked++;
			set_icicle_wall_box();
			icicle_snap_to_line();
		}
	}
	if (game->map_screen_active != 0u || is_off_screen_margin(40u, 160u))
	{
		icicle_remove_with_clips();
		return;
	}
	update_screen_position();
	add_to_touchable_list();
	current_object->draw_depth = floor_screen_y(current_object);
	/* the clip entries round itself: the one that resets the clip, the icicle, the floor's */
	current_object = current_object->child->child;
	queue_sprite_at_depth(object_cursor->draw_depth);
	current_object = object_cursor;
	queue_sprite_at_depth(current_object->draw_depth);
	floor_y = point_to_screen(current_object->floor_z, current_object->projected_y);
	current_object = current_object->child;
	current_object->sprite_frame = floor_y;
	queue_sprite_at_depth(object_cursor->draw_depth);
}

/* The icicle aimed at the ice platform moves to where the platform will be when it gets down. */
static void icicle_aim_at_platform(void)
{
	int16_t overshoot = 0, travel = 0;
	uint32_t shift = 0;
	const struct object *leader = game->moving_floor_object;

	shift = leader->speed_x * (current_object->icicle_update.timer + 25);
	/* past an end of its travel the leader will have turned back */
	travel = ((int32_t)shift >> 16) + leader->ice_platform_leader.travel;
	if (travel > ICE_PLATFORM_REACH)
		overshoot = travel - ICE_PLATFORM_REACH;
	else if (travel < -ICE_PLATFORM_REACH)
		overshoot = travel + ICE_PLATFORM_REACH;
	current_object->x += shift - ((uint32_t)(overshoot * 2) << 16);
	project_object();
}

/* An icicle: waits and falls; stabs into its floor, sinks and becomes a wall. Over the ice platform it aims
   where the platform will be and brings a piece down. */
void icicle_update(void)
{
	switch (current_object->icicle_update.state)
	{
	case ICICLE_START:
	case ICICLE_START_AGAIN:
		current_object->icicle_update.state++;
		project_object();
		return;
	case ICICLE_FALLING:
		if (is_off_screen_margin(80u, 320u))
		{
			delete_current_object();
			return;
		}
		if (current_object->icicle_update.timer-- <= 1)
		{
			current_object->icicle_update.timer = 0;
			current_object->speed_z += 0x6000;
			current_object->z += current_object->speed_z;
			if (current_object->floor_z_int <= current_object->z_int)
				current_object->icicle_update.state++;
		}
		update_screen_position();
		queue_sprite();
		return;
	case ICICLE_STABBING:
		if (game->free_object_count >= 2 && game->free_piece_count >= 2)
			icicle_stab();
		icicle_draw_stabbed();
		return;
	case ICICLE_SINKING:
		icicle_sink();
		return;
	case ICICLE_AIM:
		current_object->icicle_update.state++;
		icicle_aim_at_platform();
		return;
	case ICICLE_DROPPING:
		icicle_fall_on_platform();
		return;
	case ICICLE_WITH_PIECE:
		if (is_off_screen())
		{
			delete_current_object();
			return;
		}
		current_object->speed_z += 0x6000;
		current_object->z += current_object->speed_z;
		update_screen_position();
		current_object->draw_depth = object_or_first(current_object->platform)->draw_depth + 1u;
		queue_sprite_at_depth(current_object->draw_depth);
		return;
	case ICICLE_SINKING_LINED_UP:
		icicle_sink_lined_up();
		return;
	}
}

/* Draws the part of a stabbed icicle below the floor, between a clip entry cut at the floor and one that
   ends the clip. */
void icicle_buried_part_draw(void)
{
	uint32_t point_x = 0, point_y = 0;
	struct object *icicle = NULL;

	icicle = current_object->parent;
	current_object->screen_x = icicle->screen_x;
	current_object->screen_y = icicle->screen_y;
	if (game->map_screen_active != 0u || is_off_screen_margin(40u, 160u))
	{
		icicle_remove_with_clips();
		return;
	}
	game->buried_part_depth = current_object->parent->draw_depth + 1u;
	current_object = current_object->child->child;
	queue_sprite_at_depth(game->buried_part_depth);
	current_object = object_cursor;
	queue_sprite_at_depth(game->buried_part_depth);
	point_x = current_object->x;
	point_y = current_object->y;
	project_point(current_object->floor_z, &point_x, &point_y);
	current_object = current_object->child;
	current_object->sprite_flags = (current_object->sprite_flags & ~0xFFFu) | (point_y & 0xFFFu);
	queue_sprite_at_depth(game->buried_part_depth);
}

/* The cracks round a stabbed icicle spread a step each time it sinks further. */
void icicle_cracks_spread(void)
{
	uint32_t flags = 0;
	struct object *icicle = NULL;

	flags = current_object->flags;
	current_object->flags = flags | CRACKS_STARTED;
	if ((flags & CRACKS_STARTED) == 0u)
	{
		current_object->icicle_cracks.next_depth = 0;
		project_object();
		current_object->anchor_x = current_object->projected_x;
		current_object->anchor_y = current_object->projected_y_int;
		return;
	}
	if (game->map_screen_active != 0u || is_off_screen())
	{
		delete_current_object();
		return;
	}
	icicle = current_object->parent;
	if (current_object->icicle_cracks.next_depth <= (int16_t)(icicle->z_int - icicle->floor_z_int))
	{
		animate_around_anchor();
		current_object->icicle_cracks.next_depth += 28u;
	}
	update_screen_position();
	queue_sprite_at_depth(current_object->parent->draw_depth + 2u);
}

/* An icicle's shadow grows as its fall gets near; over the ice platform it moves with it, blinks, and falls
   with a falling piece. */
void icicle_shadow_follow(void)
{
	struct object *icicle = NULL;

	project_object();
	if (is_off_screen())
	{
		delete_current_object();
		return;
	}
	icicle = current_object->parent;
	if (icicle->handler == icicle_update)
	{
		current_object->icicle_shadow.rides_platform = icicle->icicle_update.rides_platform;
		current_object->icicle_shadow.icicle_state = icicle->icicle_update.state;
		current_object->icicle_shadow.icicle_timer = icicle->icicle_update.timer;
	}
	if ((current_object->icicle_shadow.icicle_state == ICICLE_SINKING || current_object->icicle_shadow.icicle_state == ICICLE_SINKING_LINED_UP) && icicle->speed_z == 0)
	{
		delete_current_object();
		return;
	}
	if (current_object->icicle_shadow.rides_platform != 0u)
	{
		current_object->x += game->moving_floor_object->speed_x;
		if (current_object->icicle_shadow.icicle_state == ICICLE_WITH_PIECE)
		{
			current_object->speed_z += 0x6000;
			current_object->z += current_object->speed_z;
			current_object->sprite_palette |= 0x2000u;
		}
		current_object->flags &= ~FLAG_HIDDEN;
		if ((int8_t)current_object->icicle_shadow.blink_timer-- <= 1)
		{
			current_object->icicle_shadow.blink_timer = 2;
			current_object->flags |= FLAG_HIDDEN;
		}
	}
	if (current_object->icicle_shadow.icicle_timer <= 50 && current_object->sprite_scale < 0x21C)
		current_object->sprite_scale += 9u;
	if ((current_object->flags & FLAG_HIDDEN) != 0u)
		return;
	if (current_object->icicle_shadow.icicle_state == ICICLE_WITH_PIECE)
		queue_sprite_at_depth(icicle->draw_depth);
	else
		queue_sprite_at_depth(floor_screen_y(current_object) - 32u);
}

/* The sunk icicle becomes a wall: a box across its way. */
void set_icicle_wall_box(void)
{
	current_object->flags |= FLAG_BOX;
	switch (current_object->direction >> 8)
	{
	case QUARTER_Y_DOWN:
		current_object->hitbox_size_x = 112u;
		current_object->hitbox_size_y = 128u;
		current_object->hitbox_offset_x = -32;
		current_object->hitbox_offset_y = -64;
		break;
	case QUARTER_X_UP:
		current_object->hitbox_size_x = 128u;
		current_object->hitbox_size_y = 112u;
		current_object->hitbox_offset_x = -64;
		current_object->hitbox_offset_y = -64;
		break;
	case QUARTER_Y_UP:
	case QUARTER_FULL_TURN:
		current_object->hitbox_size_x = 112u;
		current_object->hitbox_size_y = 128u;
		current_object->hitbox_offset_x = -32;
		current_object->hitbox_offset_y = -127;
		break;
	case QUARTER_X_DOWN:
		current_object->hitbox_size_x = 128u;
		current_object->hitbox_size_y = 112u;
		current_object->hitbox_offset_x = 0;
		current_object->hitbox_offset_y = -32;
		break;
	}
}
