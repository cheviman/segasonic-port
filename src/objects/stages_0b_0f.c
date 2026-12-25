/**
 *    Name:        objects/stages_0b_0f.c
 *    Description: the objects of stages B to F: the chasers (the brick wall that bursts, the biting head, the fire front) and the flames that spread ahead of it, the spike gate, the falling grates, the rising saws and the steps they cut, the puffs, the checkered pad, the static triangle, the railing
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* flags of a chaser of this file: its path has had its first frame */
#define FLAG_SCRIPT_STARTED 0x80000000u

/* the chasers' pieces and the clip entry, which stage_10.c shares */
void release_chaser(void);
int16_t chaser_speed_behind(uint32_t camera_speed);
int16_t chaser_catch_up_speed(void);
void load_chaser_step(int16_t screen_threshold, int16_t catch_up_factor, int16_t base_speed, uint16_t wait);

/* A chaser stops holding back: its speed and screen threshold again. */
void release_chaser(void)
{
	current_object->chaser.holding_back = 0u;
	current_object->chaser.screen_threshold = current_object->chaser.saved_threshold;
	current_object->chaser.base_speed = current_object->chaser.saved_base_speed;
}

/* The speed of a chaser left behind: the camera's x catch_up_factor, at least base_speed. */
int16_t chaser_speed_behind(uint32_t camera_speed)
{
	int16_t speed = (uint16_t)(camera_speed * current_object->chaser.catch_up_factor) >> 8;

	if (speed <= current_object->chaser.base_speed)
		speed = current_object->chaser.base_speed;
	return speed;
}

/* chaser_speed_behind of the camera's speed on the ground. */
int16_t chaser_catch_up_speed(void)
{
	compute_camera_ground_speed();
	return chaser_speed_behind(game->camera_ground_speed_int);
}

/* A step of a chaser's path, read: from now on these. */
void load_chaser_step(int16_t screen_threshold, int16_t catch_up_factor, int16_t base_speed, uint16_t wait)
{
	current_object->chaser.screen_threshold = screen_threshold;
	current_object->chaser.catch_up_factor = catch_up_factor;
	current_object->chaser.base_speed = base_speed;
	current_object->chaser.wait_timer = wait;
}

/* Sets up the white puff. */
void white_puff_init(void)
{
	current_object->sprite_palette = 0x2000u;
	current_object->handler = white_puff_animate;
}

/* Animates the white puff: the ten white_puff_frames, four frames each, holding the last one 90 frames
   before starting over; placed from its projected position, deleted far off screen. */
void white_puff_animate(void)
{
	unproject_object();
	if (delete_if_off_screen())
		return;
	if (current_object->white_puff.frame_timer-- == 0u)
	{
		current_object->sprite_frame = white_puff_frames[current_object->white_puff.frame_index];
		current_object->white_puff.frame_timer = 3u;
		current_object->white_puff.frame_index++;
		current_object->white_puff.frame_index %= 10u;
		if (current_object->white_puff.frame_index == 0u)
			current_object->white_puff.frame_timer = 90u;
	}
	queue_sprite();
}

/* Sets up the checkered pad. */
void checker_pad_init(void)
{
	current_object->sprite_palette = 0x9040u;
	current_object->handler = checker_pad_animate;
}

/* Animates the checkered pad: the five checker_pad_frames in turn, nine frames each, at its projected
   position; deleted far off screen. */
void checker_pad_animate(void)
{
	update_screen_position_no_offset();
	if (delete_if_off_screen())
		return;
	if (current_object->checker_pad.frame_timer-- == 0u)
	{
		current_object->sprite_frame = checker_pad_frames[current_object->checker_pad.frame_index_word];
		current_object->checker_pad.frame_timer = 8u;
		current_object->checker_pad.frame_index++;
		if (current_object->checker_pad.frame_index > 4)
			current_object->checker_pad.frame_index = 0;
	}
	queue_sprite();
}

/* Sets up the static triangle and its child. */
void static_triangle_init(void)
{
	current_object->sprite_palette = 0x9050u;
	current_object->handler = static_triangle_animate;
	current_object = current_object->child;
	current_object->sprite_frame = 0x7828u;
	current_object->sprite_palette = 0x9060u;
}

/* Animates the static triangle, three frames each, its child beside it every other frame (counted in its
   direction); removed far off screen. */
void static_triangle_animate(void)
{
	update_screen_position_no_offset();
	if (delete_if_off_screen())
		return;
	if (current_object->static_triangle.frame_timer-- == 0u)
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
	queue_sprite();
	current_object = current_object->child;
	if (current_object->piece_step_timer-- == 0u)
	{
		current_object->piece_step_timer = 1u;
		place_sprite_near_cursor(104, 0);
		queue_sprite();
	}
}

/* Sets up the railing: a solid box, and a second unseen one at the same place as its child
   (railing_side_update). */
void railing_init(void)
{
	struct object *side = NULL; /* the second box */

	current_object->sprite_frame = 0x7838u;
	current_object->sprite_palette = 0x9080u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 15u;
	current_object->hitbox_size_y = 87u;
	current_object->hitbox_offset_x = 3;
	current_object->hitbox_offset_y = -103;
	current_object->hitbox_height = 256u;
	current_object->kind = CONTACT_SOLID_STURDY;
	current_object->handler = railing_draw;
	game->spawn_count = 1u;
	spawn_objects(&side);
	object_cursor->child = side;
	copy_position_to(side);
	side->flags |= FLAG_BOX;
	side->hitbox_size_x = 86u;
	side->hitbox_size_y = 17u;
	side->hitbox_offset_x = 18;
	side->hitbox_offset_y = -17;
	side->hitbox_height = 256u;
	side->kind = CONTACT_SOLID_STURDY;
	side->handler = railing_side_update;
}

/* The railing's handler: placed from its projected position (unproject_object) and, unless deleted far
   off screen with its second box, drawn and put in the touchable list. */
void railing_draw(void)
{
	unproject_object();
	if (delete_if_off_screen())
		return;
	queue_sprite();
	add_to_touchable_list();
}

/* The railing's second box: placed from its projected position and put in the touchable list each frame;
   it is deleted with the railing, its parent. */
void railing_side_update(void)
{
	unproject_object();
	add_to_touchable_list();
}

/* Sets up the spike gate, all of it solid: this object is the left pillar, then the right pillar and the
   beam, with the beam's three sections and its shadow; the beam waits (spike_gate_beam_wait). */
void spike_gate_init(void)
{
	struct object *last = NULL;

	current_object->sprite_frame = 0xA200u;
	current_object->sprite_palette = 0x91F0u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 45u;
	current_object->hitbox_size_y = 33u;
	current_object->hitbox_offset_x = -14;
	current_object->hitbox_offset_y = -26;
	current_object->hitbox_height = 256u;
	current_object->kind = CONTACT_SOLID_STURDY;
	current_object->handler = spike_gate_pillar_update;
	game->spawn_count = 1u;
	struct object *pillar = spawn_object_with_pieces(&last);

	copy_position_to(pillar);
	pillar->projected_x += 148;
	pillar->projected_y_int += 74;
	pillar->sprite_frame = 0xA208u;
	pillar->sprite_palette = 0x91F0u;
	pillar->flags |= FLAG_BOX;
	pillar->hitbox_size_x = 44u;
	pillar->hitbox_size_y = 41u;
	pillar->hitbox_offset_x = -9;
	pillar->hitbox_offset_y = -32;
	pillar->hitbox_height = 256u;
	pillar->kind = CONTACT_SOLID_STURDY;
	pillar->spawn_arg_2 = object_cursor->spawn_arg_2;
	pillar->handler = spike_gate_pillar_update;
	game->spawn_count = 4u;

	struct object *made = spawn_object_with_pieces(&last);
	struct object *beam = object_or_held(made, pillar);

	copy_position_to(beam);
	beam->direction = 0x300u;
	beam->projected_x += 26;
	beam->projected_y_int += 20;
	beam->sprite_frame = 0xA1E8u;
	beam->sprite_palette = 0x91E0u;
	beam->flags |= FLAG_BOX;
	beam->hitbox_size_x = 45u;
	beam->hitbox_size_y = 218u;
	beam->hitbox_offset_x = 3;
	beam->hitbox_offset_y = -56;
	beam->hitbox_height = 40u;
	beam->kind = CONTACT_SOLID_STURDY;
	beam->spawn_arg_2 = object_cursor->spawn_arg_2;
	beam->handler = spike_gate_beam_wait;

	struct object *section = beam->child;

	section->sprite_frame = 0xA1F0u;
	section->sprite_palette = 0x91E0u;
	section = section->child;
	section->sprite_frame = 0xA1F8u;
	section->sprite_palette = 0x91E0u;

	struct object *shadow = section->child;

	shadow->sprite_scale = 0x180;
	shadow->sprite_frame = 0xA788u;
	shadow->sprite_palette = 0x87A0u;
}

/* Breaks up the spike gate piece once the biting head is close to it, or the scroll has passed
   spawn_arg_2: five pieces of debris, and the piece deleted with its children. True when it broke. */
static bool break_spike_gate_if_reached(void)
{
	struct object *head = game->biting_head;

	if (distance_xy_to_object(head).x > 32 && (int16_t)current_object->spawn_arg_2 >= (int16_t)game->scroll_position)
		return false;
	current_object->projected_x -= 144;
	current_object->projected_y_int -= 64;
	spawn_debris(5u);
	delete_object_and_children();
	return true;
}

/* A spike gate pillar: drawn and solid until it breaks up. */
void spike_gate_pillar_update(void)
{
	unproject_object();
	if (break_spike_gate_if_reached())
		return;
	queue_sprite_at_depth(current_object->screen_y - 8);
	add_to_touchable_list();
}

/* The beam rises; some way up it hurts, and higher still it holds (spike_gate_beam_hold). */
void spike_gate_beam_rise(void)
{
	current_object->z_int -= 3;

	const int16_t height_above_floor = current_object->floor_z_int - current_object->z_int;

	if (height_above_floor > 32)
		current_object->kind = CONTACT_HURT_IN_PLACE;
	if (height_above_floor <= 80)
	{
		spike_gate_beam_update();
		return;
	}
	current_object->spike_gate_beam.pause_timer = 8u;
	current_object->handler = spike_gate_beam_hold;
	spike_gate_beam_hold();
}

/* Keeps the beam at the top until pause_timer runs out (8 frames from spike_gate_beam_rise), then
   spike_gate_beam_drop. */
void spike_gate_beam_hold(void)
{
	if (current_object->spike_gate_beam.pause_timer-- != 0u)
	{
		spike_gate_beam_update();
		return;
	}
	current_object->handler = spike_gate_beam_drop;
	spike_gate_beam_drop();
}

/* The spike gate's beam drops, bouncing twice as it lands, solid again; then it waits
   (spike_gate_beam_wait). */
void spike_gate_beam_drop(void)
{
	current_object->speed_z += 0x2000;
	if (fall_to_floor() < 1)
	{
		current_object->kind = CONTACT_SOLID_STURDY;
		current_object->z_int -= 6;
		current_object->spike_gate_beam.bounce_count++;
		if (current_object->spike_gate_beam.bounce_count > 2)
		{
			current_object->spike_gate_beam.bounce_count = 0;
			current_object->z_int += 3;
			current_object->spike_gate_beam.pause_timer = 10u;
			play_sound(SOUND_EXPLOSION);
			current_object->handler = spike_gate_beam_wait;
			spike_gate_beam_wait();
			return;
		}
	}
	spike_gate_beam_update();
}

/* Keeps the beam on the ground until pause_timer runs out (10 frames after a drop), then
   spike_gate_beam_rise; spike_gate_init starts it here. */
void spike_gate_beam_wait(void)
{
	if (current_object->spike_gate_beam.pause_timer-- == 0u)
		current_object->handler = spike_gate_beam_rise;
	spike_gate_beam_update();
}

/* Moves the beam, which breaks up as the pillars do; else draws its three sections over the floor and its
   shadow, and can be touched. */
void spike_gate_beam_update(void)
{
	move_object_projected();
	if (break_spike_gate_if_reached())
		return;
	queue_sprite_at_depth(cursor_floor_screen_y() - 16);
	add_to_touchable_list();
	current_object = current_object->child;
	place_sprite_near_cursor(48, 25);
	queue_sprite_at_depth(cursor_floor_screen_y() - 20);
	current_object = current_object->child;
	place_sprite_near_cursor(96, 45);
	queue_sprite_at_depth(cursor_floor_screen_y() - 16);
	current_object = current_object->child;

	const uint8_t bucket = place_sprite_at_cursor_floor();

	current_object->screen_x += 48;
	current_object->screen_y += 72;
	queue_sprite_in_bucket(bucket);
}

/* Starts a flame of the spreading fire on its floor. The fire front starts four, and each fireball a flame
   throws becomes one. */
void spreading_flame_start(void)
{
	current_object->sprite_flags = 0x1044u;
	current_object->sprite_palette = 0x10C0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->animation = flame_animation_data;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 2;
	current_object->animation_timer = 0;
	current_object->handler = spreading_flame_burn;
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
}

/* Draws a flame of the spreading fire. */
static void draw_spreading_flame(void)
{
	update_screen_position();
	animate();
	queue_sprite_at_depth(current_object->screen_y + 48u);
}

/* A flame of the spreading fire. Once the chaser is level with it, it throws a fireball further up the
   stage, which lands as a new flame; then, or with no chaser, it burns until off screen. */
void spreading_flame_burn(void)
{
	if (game->chaser_object == NULL)
		current_object->flags |= FLAG_OUT_OF_PLAY;
	if ((current_object->flags & FLAG_OUT_OF_PLAY) != 0u)
	{
		if (is_off_screen())
			delete_current_object();
		else
			draw_spreading_flame();
		return;
	}
	const struct object *chaser = object_or_first(game->chaser_object);

	if (current_object->y_int < chaser->y_int)
	{
		draw_spreading_flame();
		return;
	}

	uint16_t chaser_gap = current_object->y_int - chaser->y_int;

	if (game->stage == 12u && game->chaser_speed > 8)
		chaser_gap += 64;
	game->flame_chaser_gap = chaser_gap;
	if (game->free_object_count == 0)
	{
		draw_spreading_flame();
		return;
	}
	current_object = allocate_object();
	current_object->x = object_cursor->x;
	current_object->y = object_cursor->y;
	current_object->fireball.target_x = current_object->x_int;
	current_object->fireball.target_y = current_object->y_int;
	int16_t throw_distance = next_random() & 0x3Fu;

	if (throw_distance < game->flame_chaser_gap)
		throw_distance = game->flame_chaser_gap;
	current_object->fireball.target_y -= throw_distance;
	current_object->z = object_cursor->z;
	current_object->fireball.state = 0u;
	current_object->fireball.next_handler = spreading_flame_start;
	start_fireball_flipped();
	current_object = object_cursor;
	current_object->flags |= FLAG_OUT_OF_PLAY;
	draw_spreading_flame();
}

/* Sets up the brick wall, standing until the chaser stops (brick_wall_wait). */
void brick_wall_init(void)
{
	current_object->sprite_flags = 0x1002u;
	current_object->sprite_frame = 0x7D90u;
	current_object->sprite_palette = 0x10D0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 8;
	current_object->flags = 0u;
	current_object->floor_z = 0x1D80000;
	current_object->z = current_object->floor_z;
	current_object->handler = brick_wall_wait;
	project_object();
}

/* Draws the brick wall until chaser_stopped is set, then bursts it: brick_wall_bricks bricks from
   brick_wall_brick_records (screen offsets, speeds, animations) fly off as rock_debris_fly,
   brick_wall_dust dust puffs start from brick_wall_dust_records (brick_dust_animate), and the wall is
   deleted. */
void brick_wall_wait(void)
{
	if (game->chaser_stopped == 0u)
	{
		update_screen_position();
		queue_sprite_at_depth(current_object->screen_y - 16);
		return;
	}

	const uint16_t screen_x = current_object->screen_x;
	const uint16_t screen_y = current_object->screen_y;
	const struct brick_wall_brick *brick = brick_wall_brick_records_data;
	const struct brick_dust_puff *puff = brick_wall_dust_records_data;
	struct object *piece = NULL;
	uint32_t pieces_left = 0;

	for (pieces_left = brick_wall_bricks; pieces_left != 0u; pieces_left--, brick++)
	{
		if (game->free_object_count == 0)
		{
			delete_current_object();
			return;
		}
		piece = object_or_held(allocate_object(), piece);
		piece->sprite_flags = brick->sprite_flags;
		piece->screen_x = screen_x + brick->offset_x;
		piece->screen_y = screen_y + brick->offset_y;
		piece->rock_debris.speed_x_16 = brick->speed_x;
		piece->rock_debris.speed_y_16 = brick->speed_y;

		const struct brick_look *look = record_at(brick_animations_data, brick->look);

		piece->sprite_palette = look->palette;
		piece->animation = (const void *)(look + 1);
		piece->rock_debris.x_16 = piece->screen_x * 16;
		piece->rock_debris.y_16 = piece->screen_y * 16;
		piece->animation_frame = 0u;
		piece->animation_speed = 4;
		piece->animation_timer = 0;
		piece->flags = 0u;
		piece->sprite_scale = 0x100;
		piece->handler = rock_debris_fly;
	}
	for (pieces_left = brick_wall_dust; pieces_left != 0u; pieces_left--, puff++)
	{
		if (game->free_object_count == 0)
			break;
		piece = allocate_object();
		piece->sprite_flags = puff->sprite_flags;
		piece->screen_x = screen_x + puff->offset_x;
		piece->screen_y = screen_y + puff->offset_y;
		piece->brick_dust.wait_timer = puff->delay;
		piece->animation = brick_dust_animation_data;
		piece->sprite_palette = 0x10E0u;
		piece->animation_frame = 0u;
		piece->animation_speed = 4;
		piece->animation_timer = 0;
		piece->flags = 0u;
		piece->sprite_scale = 0x100;
		piece->handler = brick_dust_animate;
	}
	delete_current_object();
}

/* A dust puff of the bursting brick wall: hidden while its wait_timer runs, then plays
   brick_dust_animation once and is deleted. */
void brick_dust_animate(void)
{
	if (current_object->brick_dust.wait_timer-- > 1)
		return;
	current_object->brick_dust.wait_timer = 0;
	if (!animate().at_last_step)
	{
		queue_sprite();
		return;
	}
	delete_current_object();
}

/* Sets up the biting head of the spawn's index, a chaser that hurts, with its parts and two clip entries
   and a second box as its child; then it waits (biting_head_wait). */
void biting_head_init(void)
{
	const struct biting_head_path_start *start = record_at(biting_head_paths_data, biting_head_paths[current_object->sprite_frame]);

	current_object->x_int = start->x;
	current_object->x_fraction = 0u;
	current_object->y_int = start->y;
	current_object->y_fraction = 0u;
	current_object->biting_head_view.path = (const void *)(start + 1);
	current_object->sprite_flags = 0xD004u;
	current_object->flags = FLAG_SENDS_ITS_WAY;
	current_object->chaser.holding_back = 0u;
	current_object->kind = CONTACT_HEAVY;
	current_object->direction = 0x300u;
	current_object->chaser.wait_timer = 1;
	current_object->hitbox_height = 240u;
	current_object->hitbox_size_x = 128u;
	current_object->hitbox_size_y = 64u;
	current_object->hitbox_offset_x = 32;
	current_object->hitbox_offset_y = -32;
	current_object->biting_head_view.bounce_index = -1;
	current_object->floor_z = 0x1D80000;
	current_object->z = 0x1D80000;
	current_object->spawn_arg_2_low = 0u;
	game->biting_head = current_object;
	game->biting_head_done = 0u;
	current_object->animation_frame = 0u;
	current_object->animation_timer = 0;
	current_object->biting_head_view.bite_step = 0u;
	current_object->biting_head_view.bite_timer = 0;
	current_object->biting_head_view.bob_counter = current_object->animation == skid_dust_animation_data ? 1u : 0u;    /* by what was there last */
	struct object *part_block = take_free_object();

	if (part_block == NULL)
		return;
	current_object->part_list = hold_part_list(part_block, biting_head_parts_data, 50u);
	set_clip_entry(&game->biting_head_clips[0]);
	set_clip_entry(&game->biting_head_clips[1]);

	struct object *second_box = take_free_object();

	if (second_box == NULL)
		return;
	second_box->hitbox_size_x = 512u;
	second_box->hitbox_size_y = 304u;
	second_box->direction = 0x300u;
	second_box->hitbox_height = 240u;
	second_box->hitbox_offset_x = 0;
	second_box->hitbox_offset_y = -128;
	second_box->flags = FLAG_SENDS_ITS_WAY;
	second_box->kind = CONTACT_HEAVY;
	current_object->child = second_box;
	current_object->handler = biting_head_wait;
}

/* The biting head waits until chaser_stopped is set, or sets it itself far enough into the stage; then it
   chases. */
void biting_head_wait(void)
{
	if (game->chaser_stopped == 0u)
	{
		if (game->scroll_position < 4608u)
			return;
		game->chaser_stopped = 255u;
	}
	current_object->handler = biting_head_chase;
}

/* The biting head's chase: it follows its path while play goes on, and from its second frame holds back
   while a player is in trouble, is dropping in, or none is in play. */
void biting_head_chase(void)
{
	const uint32_t flags = current_object->flags;

	current_object->flags = flags | FLAG_SCRIPT_STARTED;
	if ((flags & FLAG_SCRIPT_STARTED) == 0u)
	{
		biting_head_read_script();
		return;
	}
	if (current_object->chaser.holding_back != 0u)
	{
		biting_head_chase_step();
		return;
	}
	if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
	{
		biting_head_read_script();
		return;
	}
	current_object->chaser.holding_back = 0xFFu;
	current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
	current_object->chaser.base_speed = 0;
	current_object->chaser.hold_start_position = game->scroll_position;
	current_object->chaser.hold_timer = 255u;
	current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
	if (current_object->direction < 0x100 || current_object->direction > 0x200)
		current_object->chaser.screen_threshold = 352;
	else
		current_object->chaser.screen_threshold = -32;
	biting_head_chase_step();
}

/* Once its wait is over, loads the next path record when the scroll or the head, along its direction, has
   reached it; then a step of the chase. */
void biting_head_read_script(void)
{
	if (current_object->chaser.wait_timer-- > 1)
	{
		biting_head_chase_step();
		return;
	}
	current_object->chaser.wait_timer = 0;

	const struct biting_head_path_entry *entry = current_object->biting_head_view.path;

	if (entry->position > game->scroll_position)
	{
		bool reached = false;

		switch (current_object->direction >> 8)
		{
		case 0:
		case 4:
			reached = current_object->y_int <= entry->limit;
			break;
		case 1:
			reached = current_object->x_int >= entry->limit;
			break;
		case 2:
			reached = current_object->y_int >= entry->limit;
			break;
		case 3:
			reached = current_object->x_int <= entry->limit;
			break;
		default:
			return;
		}
		if (!reached)
		{
			biting_head_chase_step();
			return;
		}
	}
	biting_head_load_record(entry);
}

/* Loads the biting head's next path record. A negative factor ends the chase: its parts and second box
   are freed and the head deleted. */
void biting_head_load_record(const struct biting_head_path_entry *entry)
{
	if (entry->catch_up_factor < 0)
	{
		current_object = part_list_holder(current_object->part_list);
		push_free_object();
		current_object = object_cursor->child;
		push_free_object();
		delete_current_object();
		return;
	}
	load_chaser_step(entry->screen_threshold, entry->catch_up_factor, entry->base_speed, entry->wait);
	current_object->direction = entry->direction;
	current_object->biting_head_view.path = entry + 1;
	biting_head_chase_step();
}

/* Puts the second box beside the head and both in the zone list. A hold-back ends after a stretch of
   scroll or when hold_timer runs out (counting only in play), and the head catches up. */
void biting_head_chase_step(void)
{
	project_object();

	struct object *second_box = current_object->child;

	second_box->x = current_object->x;
	second_box->x_int += 64;
	second_box->y = current_object->y;
	second_box->z = current_object->z;
	current_object = current_object->child;
	add_to_zone_list();
	current_object = object_cursor;
	add_to_zone_list();
	if (current_object->chaser.holding_back == 0u)
	{
		biting_head_choose_speed();
		return;
	}
	if ((int16_t)(game->scroll_position - current_object->chaser.hold_start_position) < 768)
	{
		if (game->game_mode != 3u)
			current_object->chaser.hold_timer = 255u;
		if (current_object->chaser.hold_timer-- != 0u)
		{
			biting_head_choose_speed();
			return;
		}
	}
	release_chaser();
	biting_head_catch_up_speed();
}

/* Moves the biting head at base_speed while it is within screen_threshold (screen_x at most it in
   directions 0 and 3, at least it in 1, 2 and 4); beyond it, or above the screen (screen_y below 0), it
   drops its wait and any hold-back and catches up (biting_head_catch_up_speed). */
void biting_head_choose_speed(void)
{
	if (current_object->screen_y >= 0)
	{
		switch (current_object->direction >> 8)
		{
		case 0:
		case 3:
			if (current_object->screen_x <= current_object->chaser.screen_threshold)
			{
				biting_head_move_at_speed(current_object->chaser.base_speed);
				return;
			}
			break;
		case 1:
		case 2:
		case 4:
			if (current_object->chaser.screen_threshold <= current_object->screen_x)
			{
				biting_head_move_at_speed(current_object->chaser.base_speed);
				return;
			}
			break;
		default:
			return;
		}
	}
	current_object->chaser.wait_timer = 0;
	if (current_object->chaser.holding_back != 0u)
		release_chaser();
	biting_head_catch_up_speed();
}

/* Moves the biting head at the camera's speed on its slope times catch_up_factor, at least base_speed. */
void biting_head_catch_up_speed(void)
{
	uint32_t slope_factor = 0;

	if ((current_object->floor_slope | current_object->floor_type) != 0u)
		slope_factor = floor_slope_factors[current_object->floor_slope * 2u];
	compute_camera_slope_speed(slope_factor);

	biting_head_move_at_speed(chaser_speed_behind(game->camera_slope_speed_int));
}

/* The biting head's parts and clip entries, held in a free object. */
static struct sprite_part_list *biting_head_part_block(void)
{
	return (struct sprite_part_list *)(uintptr_t)current_object->part_list;
}

/* While the head moves: parts 0 and 4 take the next of biting_head_move_frames every other frame, and it bobs
   up 1 every fourth. */
static void cycle_biting_head_frames(void)
{
	if (current_object->animation_timer-- <= 1)
	{
		const uint16_t *move_frames = biting_head_move_frames_data;
		struct sprite_part_list *block = biting_head_part_block();
		uint8_t next_frame = current_object->animation_frame + 1u;

		current_object->animation_timer = 2;
		if ((int8_t)biting_head_frames < (int8_t)next_frame)
			next_frame = 0u;
		current_object->animation_frame = next_frame;
		block->parts[0].frame = move_frames[next_frame];
		block->parts[4].frame = move_frames[next_frame];
	}
	current_object->biting_head_view.bob_counter = (current_object->biting_head_view.bob_counter + 1u) & 3u;
	if (current_object->biting_head_view.bob_counter == 0u)
		current_object->screen_y--;
}

/* The jaw, part 3: the next bite step once its hold runs out; step 5 starts the shake. */
static void bite_with_biting_head(void)
{
	if (current_object->biting_head_view.bite_timer-- > 1)
		return;

	const struct biting_head_bite_step *bite_steps = biting_head_bite_step_records_data;
	uint8_t next_step = current_object->biting_head_view.bite_step + 1u;

	if ((int8_t)biting_head_bite_steps < (int8_t)next_step)
		next_step = 0u;
	current_object->biting_head_view.bite_step = next_step;
	biting_head_part_block()->parts[3].frame = bite_steps[next_step].jaw_frame;
	current_object->biting_head_view.bite_timer = bite_steps[next_step].hold;
	if (current_object->biting_head_view.bite_step == 5u)
		current_object->biting_head_view.bounce_index = 0;
}

/* The head shakes: screen_y moves by biting_head_bounce's entries up to their end mark. */
static void shake_biting_head(void)
{
	if (current_object->biting_head_view.bounce_index < 0)
		return;
	current_object->biting_head_view.bounce_index++;

	const int8_t bounce_dy = biting_head_bounce[(uint8_t)current_object->biting_head_view.bounce_index];

	if (bounce_dy != 127)
		current_object->screen_y += bounce_dy;
	else
		current_object->biting_head_view.bounce_index = -1;
}

/* Queues the head a little above its screen_y; early in the stage its two clip entries with it, the first
   cut at a fixed point of the map. */
static void draw_biting_head(void)
{
	if (game->scroll_position >= 5376u)
	{
		queue_sprite_at_depth(current_object->screen_y - 80);
		return;
	}

	uint32_t point_x = 0x8210000u, point_y = 0x5EC0000u;

	project_point(0x1D80000u, &point_x, &point_y);
	game->biting_head_clips[0].sprite_scale = point_x;
	game->biting_head_depth = current_object->screen_y - 80;
	current_object = &game->biting_head_clips[1];
	queue_sprite_at_depth(game->biting_head_depth);
	current_object = object_cursor;
	queue_sprite_at_depth(game->biting_head_depth);
	current_object = &game->biting_head_clips[0];
	queue_sprite_at_depth(game->biting_head_depth);
}

/* A step of the head at move_speed: after its wait it moves along its direction, cycling its frames while
   it moves, biting and shaking. Far down the stage its box is lower, then it is done. */
void biting_head_move_at_speed(uint16_t move_speed)
{
	game->chaser_speed = move_speed;
	if (current_object->chaser.wait_timer <= 0)
	{
		switch (current_object->direction >> 8)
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
	if (current_object->chaser.holding_back == 0u && game->chaser_speed != 0)
		cycle_biting_head_frames();
	bite_with_biting_head();
	shake_biting_head();
	if (current_object->x_int <= -853)
	{
		current_object->child->hitbox_height = 80u;
		current_object->hitbox_height = 80u;
	}
	if (current_object->x_int <= -1073)
		game->biting_head_done = 255u;
	draw_biting_head();
}

/* Sets up the fire front, an unseen chaser of the spawn's index that tumbles the players, as chaser_object;
   with objects free, four flames across it. */
void fire_front_init(void)
{
	const struct fire_front_path_start *start = record_at(fire_front_paths_data, fire_front_paths[current_object->sprite_frame]);

	current_object->x_int = start->x;
	current_object->x_fraction = 0u;
	current_object->y_int = start->y;
	current_object->y_fraction = 0u;
	current_object->floor_z_int = start->floor_z;
	current_object->floor_z_fraction = 0u;
	current_object->z = current_object->floor_z;
	current_object->direction = start->direction;
	current_object->fire_front.path = (const void *)(start + 1);
	current_object->flags = FLAG_SENDS_ITS_WAY;
	current_object->chaser.holding_back = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->kind = CONTACT_FLAME;
	current_object->chaser.wait_timer = 1;
	current_object->hitbox_height = 240u;
	current_object->handler = fire_front_chase;
	current_object->hitbox_size_x = 306u;
	current_object->hitbox_size_y = 512u;
	current_object->hitbox_offset_x = -64;
	current_object->hitbox_offset_y = 0;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	game->chaser_object = current_object;
	if (game->free_object_count < 3)
		return;
	struct object *flame = NULL;
	uint16_t flame_offset_x = 40u;
	uint32_t i = 0;

	for (i = 0; i < 4; i++, flame_offset_x += 56u)
	{
		flame = object_or_held(allocate_object(), flame);
		flame->handler = spreading_flame_start;
		flame->x = current_object->x;
		flame->y = current_object->y;
		flame->x_int += flame_offset_x;
	}
}

/* The fire front's chase, as the biting head's. While it holds back it stands still, and its
   screen_threshold depends on its direction in its own way. */
void fire_front_chase(void)
{
	const uint32_t flags = current_object->flags;

	current_object->flags = flags | FLAG_SCRIPT_STARTED;
	if ((flags & FLAG_SCRIPT_STARTED) == 0u)
	{
		fire_front_read_script();
		return;
	}
	if (current_object->chaser.holding_back != 0u)
	{
		fire_front_chase_step();
		return;
	}
	if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
	{
		fire_front_read_script();
		return;
	}
	current_object->chaser.holding_back = 0xFFu;
	current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
	current_object->chaser.base_speed = 0;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_object->chaser.hold_start_position = game->scroll_position;
	current_object->chaser.hold_timer = 255u;
	current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
	uint16_t hold_threshold = current_object->direction ^ (current_object->direction >> 1);

	if (hold_threshold == 0u)
		hold_threshold = 352u;
	current_object->chaser.screen_threshold = hold_threshold;
	fire_front_chase_step();
}

/* As biting_head_read_script, for the fire front; an entry without a coordinate waits for the scroll
   only. */
void fire_front_read_script(void)
{
	if (current_object->chaser.wait_timer-- > 1)
	{
		fire_front_chase_step();
		return;
	}
	current_object->chaser.wait_timer = 0;

	const struct chase_step_with_limit *step = current_object->fire_front.path;

	if (step->position > game->scroll_position)
	{
		bool reached = false;

		if (step->limit == 0)
		{
			fire_front_chase_step();
			return;
		}
		switch (current_object->direction >> 8)
		{
		case 0:
		case 4:
			reached = step->limit >= (int16_t)(current_object->y_int + current_object->hitbox_offset_y);
			break;
		case 1:
			reached = current_object->x_int >= step->limit;
			break;
		case 2:
			reached = current_object->y_int >= step->limit;
			break;
		case 3:
			reached = current_object->x_int <= step->limit;
			break;
		default:
			return;
		}
		if (!reached)
		{
			fire_front_chase_step();
			return;
		}
	}
	fire_front_load_record(step);
}

/* Loads the fire front's next path record, 'step': screen_threshold, catch_up_factor, base_speed and
   wait_timer (a wait stops its speeds), path moving past it. A negative factor ends the chase:
   chaser_object = 0 and the front is deleted. */
void fire_front_load_record(const struct chase_step_with_limit *step)
{
	if (step->catch_up_factor < 0)
	{
		game->chaser_object = NULL;
		delete_current_object();
		return;
	}
	load_chaser_step(step->screen_threshold, step->catch_up_factor, step->base_speed, step->wait);
	if (current_object->chaser.wait_timer != 0)
	{
		current_object->speed_x = 0;
		current_object->speed_y = 0;
	}
	current_object->fire_front.path = step + 1;
	fire_front_chase_step();
}

/* The fire front's speed: base_speed while it is within screen_threshold (as biting_head_choose_speed);
   beyond it, it drops its wait and any hold-back and catches up. 0 in any other direction. */
static int16_t fire_front_choose_speed(void)
{
	switch (current_object->direction >> 8)
	{
	case 0:
	case 3:
		if (current_object->screen_x <= current_object->chaser.screen_threshold)
			return current_object->chaser.base_speed;
		break;
	case 1:
	case 2:
	case 4:
		if (current_object->chaser.screen_threshold <= current_object->screen_x)
			return current_object->chaser.base_speed;
		break;
	default:
		return 0;
	}
	current_object->chaser.wait_timer = 0;
	if (current_object->chaser.holding_back != 0u)
		release_chaser();
	return chaser_catch_up_speed();
}

/* Once the last record read has catch_up_factor 0, the box narrows and chaser_stopped is set. */
static void fire_front_stop_after_last_step(void)
{
	if (current_object->fire_front.path[-1].catch_up_factor == 0)
	{
		current_object->hitbox_size_x = 242u;
		current_object->hitbox_offset_x = 0;
		game->chaser_stopped = 255u;
	}
}

/* Puts the fire front in the zone list and picks its speed as the biting head does; after its wait it
   moves along its direction. A record with factor 0 narrows its box and sets chaser_stopped. */
void fire_front_chase_step(void)
{
	int16_t speed = 0;

	project_object();
	add_to_zone_list();
	if (current_object->chaser.holding_back == 0u)
		speed = fire_front_choose_speed();
	else if ((int16_t)(game->scroll_position - current_object->chaser.hold_start_position) >= 768)
	{
		release_chaser();
		speed = chaser_catch_up_speed();
	}
	else
	{
		if (game->game_mode != 3u)
			current_object->chaser.hold_timer = 255u;
		if (current_object->chaser.hold_timer-- == 0u)
		{
			release_chaser();
			speed = chaser_catch_up_speed();
		}
		else
			speed = fire_front_choose_speed();
	}
	game->chaser_speed = speed;
	if (current_object->chaser.wait_timer <= 0)
	{
		const uint32_t distance = (uint32_t)game->chaser_speed << 12;

		switch (current_object->direction >> 8)
		{
		case 0:
			current_object->y -= distance;
			current_object->speed_y = -(int32_t)distance;
			current_object->speed_x = 0;
			break;
		case 1:
			current_object->x += distance;
			current_object->speed_x = distance;
			current_object->speed_y = 0;
			break;
		case 2:
		case 4:
			current_object->y += distance;
			current_object->speed_y = distance;
			current_object->speed_x = 0;
			break;
		case 3:
			current_object->x -= distance;
			current_object->speed_x = -(int32_t)distance;
			current_object->speed_y = 0;
			break;
		default:
			return;
		}
	}
	fire_front_stop_after_last_step();
}

/* Starts the grate's fall. */
static void start_falling_grate(void)
{
	current_object->member_state++;
	current_object->speed_z = 0;
	current_object->animation_speed = 6;
	current_object->animation_timer = 0;
	current_object->animation_frame = 0xFFu;
	current_object->animation = falling_grate_animation_data;
	play_sound(SOUND_CRUMBLE);
}

/* Moves the grate up or down 1, every animation_speed frames, before it falls. */
static void rattle_falling_grate(void)
{
	if (current_object->animation_timer-- <= 1)
	{
		current_object->animation_timer = current_object->animation_speed;
		current_object->floor_z_int += current_object->falling_grate.rattle_step;
		current_object->z_int += current_object->falling_grate.rattle_step;
		current_object->falling_grate.rattle_step = -current_object->falling_grate.rattle_step;
	}
}

/* Draws the grate at screen_y + depth_offset while it is near the screen in x. */
static void draw_falling_grate(void)
{
	if ((uint16_t)(current_object->screen_x + 160) >= 641u)
		return;

	const uint16_t depth = current_object->screen_y + current_object->group_member.depth_offset - current_object->sprite_offset_y;

	current_object->draw_depth = depth;
	queue_sprite_at_depth(depth);
}

/* falling_grate.state */
enum grate_state
{
	GRATE_PLACE,
	GRATE_WAITING,    /* for the leader */
	GRATE_FALLING,
	GRATE_PLACE_AGAIN,
};

/* A grate in a row led by its parent: a platform that rattles
   when the leader is near and falls when the leader reaches it along its direction, until off the
   bottom. */
void falling_grate_update(void)
{
	switch (current_object->member_state)
	{
	case GRATE_PLACE:
	case GRATE_PLACE_AGAIN:
		current_object->member_state++;
		current_object->falling_grate.rattle_step = 1;
		project_object();
		/* fall through */
	case GRATE_WAITING:
	{
		update_screen_position();

		struct object *leader = current_object->parent;
		bool reached = false, close_by = false;

		switch (current_object->direction)
		{
		case 0:
		case 4:
			reached = current_object->y_int <= leader->y_int;
			close_by = current_object->y_int <= (int16_t)(leader->y_int + 96);
			break;
		case 1:
			reached = leader->y_int <= current_object->y_int;
			close_by = (int16_t)(leader->y_int - 96) <= current_object->y_int;
			break;
		case 2:
			reached = current_object->x_int <= leader->x_int;
			close_by = current_object->x_int <= (int16_t)(leader->x_int + 96);
			break;
		case 3:
			reached = leader->x_int <= current_object->x_int;
			close_by = (int16_t)(leader->x_int - 96) <= current_object->x_int;
			break;
		}
		if (reached)
			start_falling_grate();
		else if (close_by)
			rattle_falling_grate();
		add_to_platform_list();
		draw_falling_grate();
		return;
	}
	case GRATE_FALLING:
		current_object->speed_z += 0x2000;
		current_object->z += current_object->speed_z;
		project_object();
		if (current_object->animation_timer >= 0 && animate().at_last_step)
			current_object->animation_timer = -1;
		if (current_object->screen_y > 448)
		{
			delete_current_object();
			return;
		}
		if ((int8_t)current_object->animation_frame <= 2)
			add_to_platform_list();
		queue_sprite_at_depth(((int32_t)((uint32_t)current_object->projected_y + current_object->floor_z) >> 16) - game->view_y + current_object->group_member.depth_offset);
		return;
	}
}

/* Waits until the scroll has come far enough or the biting head is done; then sets up the rising saw of
   the spawn's index, which knocks players off, with its blade and sparks when objects are free. */
void rising_saw_init(void)
{
	current_object->handler = rising_saw_init;
	if (game->scroll_position < 14208u && game->biting_head_done == 0u)
		return;

	const struct rising_saw_path_start *start = record_at(rising_saw_paths_data, rising_saw_paths[current_object->sprite_frame]);

	current_object->x_int = start->x;
	current_object->x_fraction = 0u;
	current_object->y_int = start->y;
	current_object->y_fraction = 0u;
	current_object->z_int = start->z;
	current_object->z_fraction = 0u;
	current_object->rising_saw.path = (const void *)(start + 1);
	game->rising_saws[current_object->sprite_frame] = current_object;
	find_floor();
	current_object->previous_floor_z_int = current_object->z_int;
	project_object();
	current_object->rising_saw.projected_x_whole = current_object->projected_x;
	current_object->rising_saw.projected_x_fraction = 0u;
	current_object->flags = FLAG_BOX;
	current_object->hitbox_offset_x = -16;
	current_object->hitbox_offset_y = -32;
	current_object->hitbox_size_x = 80u;
	current_object->hitbox_size_y = 64u;
	current_object->hitbox_height = 32u;
	current_object->kind = CONTACT_RISING_SAW;
	current_object->direction = 0x200u;
	current_object->chaser.holding_back = 0u;
	current_object->chaser.wait_timer = 0;
	/* the original leaves it out until the first step of the path: the sparks show if it is not 0 */
	current_object->chaser.base_speed = (int16_t)current_object->draw_depth;
	if (game->free_object_count < 4)
		return;
	struct object *blade = allocate_object();

	blade->sprite_flags = 0x1002u;
	blade->sprite_frame = 0x7F98u;
	blade->sprite_palette = 0x1190u;
	game->saw_blade_offset_x = 8u;
	blade->sprite_offset_x = game->saw_blade_offset_x;
	game->saw_blade_offset_x += 16u;
	blade->sprite_offset_y = 0;
	blade->flags = 0u;
	blade->saw_blade.next_shaft_z = current_object->z_int + 29;
	blade->saw_blade.state = 0u;
	blade->saw_blade.sound_timer = 0;
	blade->handler = saw_blade_update;
	blade->animation = saw_blade_animation_data;
	blade->animation_frame = 0u;
	blade->animation_speed = 1;
	blade->animation_timer = 0;
	blade->parent = current_object;

	struct object *sparks = object_or_held(allocate_object(), blade);

	sparks->sprite_flags = 0x100Au;
	sparks->sprite_frame = 0x8378u;
	sparks->sprite_palette = 0x1200u;
	sparks->sprite_offset_x = -4;
	sparks->sprite_offset_y = -48;
	sparks->flags = 0u;
	sparks->handler = saw_sparks_update;
	sparks->animation = saw_sparks_animation_data;
	sparks->animation_frame = 0u;
	sparks->animation_speed = 2;
	sparks->animation_timer = 0;
	sparks->parent = blade;
	blade->child = sparks;
	game->saw_blades_left = 0; /* one blade */
	current_object->handler = rising_saw_rise;
}

/* Loads the rising saw's next path record once the scroll or the saw's height has reached it; false when a
   negative factor has deleted the saw. */
static bool rising_saw_read_path(void)
{
	const struct chase_step_with_limit *step = current_object->rising_saw.path;

	if (step->position > game->scroll_position && current_object->z_int > step->limit)
		return true;
	if (step->catch_up_factor < 0)
	{
		delete_current_object();
		return false;
	}
	load_chaser_step(step->screen_threshold, step->catch_up_factor, step->base_speed, step->wait);
	current_object->rising_saw.path = step + 1;
	return true;
}

/* The saw climbs its floor's slope by its speed. */
static void climb_rising_saw(void)
{
	current_object->z -= (uint32_t)current_object->speed_fraction << 12;

	const struct floor_attribute_record *attribute = record_at(floor_types_data, current_object->floor_attribute);
	const uint32_t slope_step = ((uint32_t)attribute->x_per_rise * current_object->speed_fraction) >> 4;

	if (attribute->axis != 0u)
		current_object->rising_saw.fixed_projected_x -= slope_step;
	else
		current_object->rising_saw.fixed_projected_x += slope_step;
	current_object->projected_x = current_object->rising_saw.projected_x_whole;
	current_object->projected_y -= slope_step >> 1;

	uint32_t point_x = current_object->rising_saw.fixed_projected_x;
	uint32_t point_y = current_object->projected_y * 2u;

	unproject_point(&point_x, &point_y);
	current_object->x = point_x;
	current_object->y = point_y;
}

/* The rising saw: it follows its path and holds back as the chasers do; after its wait it rises along its
   floor's slope, at its own speed or with the camera when left behind. */
void rising_saw_rise(void)
{
	int16_t speed = 0;
	const uint32_t flags = current_object->flags;

	current_object->flags = flags | FLAG_SCRIPT_STARTED;
	if ((flags & FLAG_SCRIPT_STARTED) != 0u && current_object->chaser.holding_back == 0u &&
	    (game->no_player_in_play != 0u || game->player_mishap != 0u || game->player_dropping_in != 0u))
	{
		current_object->chaser.holding_back = 0xFFu;
		current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
		current_object->chaser.base_speed = 0;
		current_object->chaser.hold_start_position = game->scroll_position;
		current_object->chaser.hold_timer = 255u;
		current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
		current_object->chaser.screen_threshold = 304;
	}
	else if (((flags & FLAG_SCRIPT_STARTED) == 0u || current_object->chaser.holding_back == 0u) &&
	         current_object->chaser.wait_timer == 0)
	{
		if (!rising_saw_read_path())
			return;
	}
	if (current_object->chaser.holding_back != 0u)
	{
		if ((int16_t)(game->scroll_position - current_object->chaser.hold_start_position) >= 768)
			release_chaser();
		else
		{
			if (game->no_player_in_play != 0u)
				current_object->chaser.hold_timer = 255u;
			if (current_object->chaser.hold_timer-- == 0u)
				release_chaser();
		}
	}
	update_screen_position();
	if (current_object->screen_y <= current_object->chaser.screen_threshold)
		speed = current_object->chaser.base_speed;
	else
	{
		current_object->chaser.wait_timer = 0;
		speed = chaser_catch_up_speed();
	}
	current_object->speed_fraction = speed;
	if (current_object->chaser.wait_timer-- > 1)
	{
		add_to_touchable_list();
		return;
	}
	current_object->chaser.wait_timer = 0;
	climb_rising_saw();
	add_to_touchable_list();
}

/* A clip entry of the whole screen, as an object the sprite queues take: its frame, palette and scale are its bottom, left
   and right. */
void set_clip_entry(struct object *clip)
{
	clip->sprite_flags = 0x5000u;
	clip->sprite_frame = 224u;
	clip->sprite_palette = 0u;
	clip->sprite_scale = 320;
	clip->sprite_layer = 0u;
	clip->screen_y = 0;
	clip->screen_x = 0;
	clip->hitbox_size_x = 0u;
}

/* Sets up a clip entry under 'above'. */
struct object *add_clip_entry(struct object *above)
{
	struct object *clip = object_or_held(allocate_piece(), above);

	set_clip_entry(clip);
	clip->parent = above;
	above->child = clip;
	return clip;
}

/* A piece of shaft left where the blade is (given a free object): it steps its animation as the blade rises
   on (saw_shaft_update). */
static void leave_saw_shaft_piece(void)
{
	if (game->free_object_count == 0)
		return;

	struct object *shaft = allocate_object();

	shaft->sprite_flags = 0x1004u;
	shaft->sprite_frame = 0x7FC0u;
	shaft->sprite_palette = 0x11A0u;
	shaft->sprite_offset_x = 8;
	shaft->sprite_offset_y = -28;
	shaft->flags = 0u;
	shaft->saw_shaft_update.state = 0u;
	shaft->animation = saw_shaft_animation_data;
	shaft->animation_frame = 1u;
	shaft->projected_x = current_object->projected_x;
	shaft->projected_y = current_object->projected_y;
	shaft->z = current_object->z;
	shaft->saw_shaft_update.next_step_z = shaft->z_int;
	shaft->handler = saw_shaft_update;
	shaft->parent = current_object;
}

/* saw_blade.state */
enum blade_state
{
	BLADE_PLACE,
	BLADE_SLIDING,       /* to the saw */
	BLADE_FREE_CLIPS,
	BLADE_CUTTING,       /* following the saw */
	BLADE_PLACE_AGAIN,
};

/* The blade slides in to the saw, cut at the saw's line. */
static void slide_saw_blade(void)
{
	current_object->y += 0x20000;

	const struct object *saw = current_object->parent;

	if (saw->y_int <= current_object->y_int)
	{
		current_object->saw_blade.state++;
		current_object->y = saw->y;
	}
	animate();
	project_object();
	current_object->draw_depth = current_object->screen_y;
	/* the second clip entry, the blade, then the first clip entry with the saw's line in its palette */
	current_object = current_object->child->child;
	queue_sprite_at_depth(object_cursor->draw_depth);
	current_object = object_cursor;
	queue_sprite_at_depth(current_object->draw_depth);

	uint32_t clip_x = current_object->x;
	uint32_t point_y = current_object->parent->y;

	project_point(current_object->z, &clip_x, &point_y);
	clip_x += current_object->sprite_offset_x;
	current_object = current_object->child;
	current_object->sprite_palette = clip_x;
	queue_sprite_at_depth(object_cursor->draw_depth);
}

/* The blade on the saw as it rises, a piece of shaft left behind it, heard every second. */
static void follow_rising_saw(void)
{
	const struct object *saw = current_object->parent;

	current_object->x = saw->x;
	current_object->y = saw->y;
	current_object->z = saw->z;
	project_object();
	if ((int16_t)(current_object->saw_blade.next_shaft_z - current_object->z_int) >= 29)
	{
		current_object->saw_blade.next_shaft_z -= 29;
		leave_saw_shaft_piece();
	}
	animate();
	if (current_object->saw_blade.sound_timer-- <= 1)
	{
		current_object->saw_blade.sound_timer = 60;
		play_sound(SOUND_SAW);
	}
	if (current_object->screen_y >= 320)
		return;
	current_object->draw_depth = current_object->screen_y;
	queue_sprite();
}

/* The saw's blade: it slides in to the saw, cut at the saw's line, then follows it, leaving a piece of
   shaft behind as it rises, with the sound of the saw every second. */
void saw_blade_update(void)
{
	switch (current_object->saw_blade.state)
	{
	case BLADE_PLACE:
	case BLADE_PLACE_AGAIN:
	{
		current_object->saw_blade.state++;

		const struct object *saw = current_object->parent;

		current_object->x = saw->x;
		current_object->y = saw->y;
		current_object->y_int -= 48;
		current_object->z = saw->z;
		add_clip_entry(add_clip_entry(current_object));
		play_sound(SOUND_BLAST);
		return;
	}
	case BLADE_SLIDING:
		slide_saw_blade();
		return;
	case BLADE_FREE_CLIPS:
		current_object->saw_blade.state++;
		current_object = current_object->child;
		free_piece(current_object->child);
		free_piece(current_object);
		current_object = object_cursor;
		/* fall through */
	case BLADE_CUTTING:
		follow_rising_saw();
		return;
	}
}

/* The blade's sparks, on the blade while the saw moves. */
void saw_sparks_update(void)
{
	struct object *blade = current_object->parent;

	current_object->screen_x = blade->screen_x;
	current_object->screen_y = blade->screen_y;
	current_object->screen_x += current_object->sprite_offset_x;
	current_object->screen_y += current_object->sprite_offset_y;
	animate();
	if (current_object->screen_y < 360 && blade->parent->chaser.base_speed != 0)
		queue_sprite_at_depth(blade->draw_depth + 1);
}

/* saw_shaft_update.state: it steps its animation with the blade, then stays */
enum shaft_state
{
	SHAFT_STEPPING,
	SHAFT_STILL,
	SHAFT_STEPPING_AGAIN,
};

/* A piece of shaft left under the blade: it steps its animation as the blade rises, then stays until off
   screen. */
void saw_shaft_update(void)
{
	switch (current_object->saw_shaft_update.state)
	{
	case SHAFT_STEPPING:
	case SHAFT_STEPPING_AGAIN:
		if ((int16_t)(current_object->saw_shaft_update.next_step_z - current_object->parent->z_int) >= 5)
		{
			current_object->saw_shaft_update.next_step_z -= 5;
			if (animate_step().wrapped)
				current_object->saw_shaft_update.state++;
		}
		update_screen_position();
		queue_sprite_at_depth(-23);
		return;
	case SHAFT_STILL:
		if (is_off_screen())
		{
			delete_current_object();
			return;
		}
		update_screen_position();
		queue_sprite_at_depth(-9);
		return;
	}
}

/* Sets up the builder of the grating steps, with no saws yet. */
void grate_steps_init(void)
{
	current_object->x = -0x3BD0000;
	current_object->y = 0x4F40000;
	current_object->z = 0x80000;
	project_object();
	current_object->row_projected_x = (int32_t)((uint32_t)current_object->projected_x << 16);
	current_object->grate_steps.row_projected_y = current_object->projected_y;
	find_floor();
	current_object->grate_steps.rows_left = 15;
	game->rising_saws[0u] = NULL;
	game->rising_saws[1u] = NULL;
	game->rising_saws[2u] = NULL;
	current_object->handler = build_grate_steps;
}

/* Builds the grating steps, a row of three a frame while objects are free, each row lower down the floor's
   slope; each step keeps its column in kind and the height it is cut at. Deletes itself after 15 rows. */
void build_grate_steps(void)
{
	struct object *step = NULL;

	if (game->free_object_count < 6)
		return;
	current_object->projected_y = current_object->grate_steps.row_projected_y;
	current_object->projected_x = current_object->row_projected_x >> 16;
	for (game->grate_step_number = 0; game->grate_step_number < 3; game->grate_step_number++)
	{
		step = object_or_held(allocate_object(), step);
		step->sprite_flags = 0x1009u;
		step->sprite_frame = 0x7FF0u;
		step->sprite_palette = 0x11B0u;
		step->sprite_offset_x = 0;
		step->sprite_offset_y = 0;
		step->flags = 0u;
		step->screen_y = 0;
		step->kind = game->grate_step_number;
		step->handler = grate_step_update;
		step->animation = grate_step_cut_animation_data;
		step->animation_frame = 0u;
		step->projected_x = current_object->projected_x;
		step->projected_y = current_object->projected_y;
		step->z = current_object->z;
		step->grate_step.cut_z = step->z_int + 30;
		step->grate_step.copied_animation_speed = step->animation_speed;
		step->grate_step.copied_animation_timer = step->animation_timer;
		current_object->projected_x += 53;
		current_object->projected_y -= 0x1A8000;
	}
	game->grate_rows_to_build = 0; /* one row a frame */
	const struct floor_attribute_record *attribute = record_at(floor_types_data, current_object->floor_attribute);
	const uint32_t slope_shift = attribute->x_per_rise * 30u;

	current_object->row_projected_x += slope_shift;
	current_object->grate_steps.row_projected_y += slope_shift >> 1;
	current_object->z_int += 30;
	if (current_object->grate_steps.rows_left-- > 1)
		return;
	delete_current_object();
}

/* A grating step: once the saw of its column reaches it, it is cut, with debris and a sound, its cut going
   up with the saw. Removed below the screen. */
void grate_step_update(void)
{
	if (current_object->screen_y >= 280)
	{
		delete_current_object();
		return;
	}
	if ((int8_t)current_object->animation_frame >= 0)
	{
		if (game->rising_saws[current_object->kind] != NULL)
		{
			const int16_t cut_z = current_object->grate_step.cut_z;
			const int16_t saw_top_z = game->rising_saws[current_object->kind]->z_int - 32;

			if (cut_z >= saw_top_z)
			{
				if ((int16_t)(saw_top_z - cut_z) >= -32)
				{
					spawn_grate_step_debris();
					play_sound(SOUND_BREAK_OFF);
				}
				current_object->grate_step.cut_z -= 7;
				if (animate_step().at_last_step)
					current_object->animation_frame = 0xFFu;
			}
		}
	}
	update_screen_position();
	if (current_object->screen_y < -56)
		return;
	queue_sprite_at_depth(-8);
}

/* Spawns a grate step's debris when enough objects are free, each piece with its offsets, its speeds plus
   a random part, and its animation. */
void spawn_grate_step_debris(void)
{
	const struct grate_step_debris_list *list = grate_step_debris_data;
	struct object *debris = NULL;

	if (game->free_object_count < (int16_t)grate_step_debris)
		return;
	game->grate_debris_left = list->count;
	game->grate_debris_record = (const void *)(list + 1);
	do
	{
		debris = object_or_held(allocate_object(), debris);
		debris->sprite_flags = 0x1000u;
		debris->sprite_palette = 0x11C0u;
		debris->flags = 0u;
		debris->sprite_offset_x = 0;
		debris->sprite_offset_y = 0;
		debris->handler = grate_step_debris_fly;
		debris->grate_step_debris_view.projected_x_whole = current_object->projected_x;
		debris->grate_step_debris_view.projected_x_fraction = 0u;
		debris->projected_y = current_object->projected_y;
		debris->z_int = current_object->grate_step.cut_z;
		debris->z_fraction = 0u;
		const struct grate_debris_piece *record = game->grate_debris_record;

		debris->grate_step_debris_view.projected_x_whole += record->dx;
		debris->projected_y_int += record->dy;
		debris->speed_x = record->speed_x * 256;
		debris->speed_z = record->speed_z * 256;

		const uint32_t scatter = next_random();

		debris->speed_x += (int16_t)scatter;
		debris->speed_z += (int32_t)scatter >> 16;
		debris->animation = record_at(grate_step_debris_animations_data, record->animation);
		debris->animation_frame = 0xFFu;
		debris->animation_speed = 3;
		debris->animation_timer = 0;
		game->grate_debris_record = record + 1;
	} while (game->grate_debris_left-- > 1);
}

/* A piece of grate step debris: it falls, animated, and is removed off screen. */
void grate_step_debris_fly(void)
{
	current_object->speed_z += 0x6000u;
	current_object->z += current_object->speed_z;
	current_object->grate_step_debris_view.fixed_projected_x += current_object->speed_x;
	current_object->projected_x = current_object->grate_step_debris_view.projected_x_whole;
	update_screen_position();
	if (is_off_screen())
	{
		delete_current_object();
		return;
	}
	animate();
	queue_sprite_at_depth(224u);
}

/* Waits as rising_saw_init does, then builds the base of the saw's shaft, three pieces down the floor's
   slope; then deletes itself. */
void build_saw_shaft_base(void)
{
	struct object *piece = NULL;

	current_object->handler = build_saw_shaft_base;
	if (game->scroll_position < 14208u && game->biting_head_done == 0u)
		return;
	if (game->free_object_count == 0)
		return;
	current_object->flags = 0u;
	find_floor();
	current_object->z = current_object->floor_z;
	current_object->z_int -= 58;
	project_object();
	current_object->build_saw_shaft_base.projected_x_whole = current_object->projected_x;
	current_object->build_saw_shaft_base.projected_x_fraction = 0u;
	for (game->saw_shaft_part = 0; game->saw_shaft_part < 3; game->saw_shaft_part++)
	{
		piece = object_or_held(allocate_object(), piece);
		piece->sprite_flags = 0x1004u;
		piece->sprite_palette = 0x11A0u;
		piece->sprite_offset_x = 0;
		piece->sprite_offset_y = 0;
		piece->flags = 0u;
		piece->saw_shaft_base_draw.state = 1u;
		piece->handler = saw_shaft_base_draw;
		uint16_t piece_frame = 0x7FB8u;

		if (game->saw_shaft_part == 0)
			piece_frame = 0x7FE8u;
		else if (game->saw_shaft_part == 2)
		{
			piece->sprite_flags |= SPRITE_FLIP_Y;
			piece_frame = 0x7FE8u;
		}
		piece->sprite_frame = piece_frame;
		piece->projected_x = current_object->build_saw_shaft_base.projected_x_whole;
		piece->projected_y = current_object->projected_y;
		piece->z = current_object->z;
		current_object->z_int += 29;

		const struct floor_attribute_record *attribute = record_at(floor_types_data, current_object->floor_attribute);
		const uint32_t slope_shift = attribute->x_per_rise * 29u;

		current_object->build_saw_shaft_base.fixed_projected_x += slope_shift;
		current_object->projected_y += slope_shift >> 1;
	}
	delete_current_object();
}

/* Draws a piece of the shaft base until it has left the screen. */
void saw_shaft_base_draw(void)
{
	update_screen_position();
	if (check_left_screen())
	{
		delete_current_object();
		return;
	}
	queue_sprite_at_depth(-9);
}
