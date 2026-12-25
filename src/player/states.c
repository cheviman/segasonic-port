/**
 *    Name:        player/states.c
 *    Description: the player's states in play: standing, walking, running, falling and jumping (player_move, player_animate), teetering on a ledge and going over it, dropping, falling into a pit, climbing a wall, skidding, hopping, dying, launched, hurt, bouncing
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include <stddef.h>
#include "game.h"

enum
{
	NO_FLOOR_Z = 2047,    /* a floor this far down is no floor at all */
};

/* The cry when it falls, is dropped or gets a shock; teetering; over an edge and climbing back; hurt */
static const struct character_voice voice_cry = { SOUND_SONIC_SCREAM, SOUND_RAY_SCREAM, SOUND_MIGHTY_SCREAM };
static const struct character_voice voice_teeter = { SOUND_SONIC_TEETER, SOUND_RAY_TEETER, SOUND_MIGHTY_TEETER };
static const struct character_voice voice_over_edge = { SOUND_SONIC_OVER_EDGE, SOUND_RAY_OVER_EDGE, SOUND_MIGHTY_OVER_EDGE };
static const struct character_voice voice_hurt = { SOUND_SONIC_HURT, SOUND_RAY_HURT, SOUND_MIGHTY_HURT };

/* The animation for a facing in a table that starts with each facing's place in it. */
static const void *facing_animation(const uint16_t *animations, uint32_t facing)
{
	return record_at(animations, animations[facing]);
}

/* The animations and frames of a hang, found from the animation that shows it. */
static const struct edge_hang_animations *edge_hang_record(void)
{
	return (const void *)current_object->animation;
}

/* Is the object's animation one of a table's? */
static bool animation_in(const void *animations, size_t size)
{
	return (uintptr_t)current_object->animation - (uintptr_t)animations < size;
}

/* the sizes of the tables of 16 facings */
enum { STANDING_ANIMATIONS_SIZE = 576, WALKING_ANIMATIONS_SIZE = 1088, RUNNING_ANIMATIONS_SIZE = 704 };

/* Is the current object's animation one of a character standing? */
static bool animation_is_standing(void)
{
	return animation_in(sonic_standing_animations_data, STANDING_ANIMATIONS_SIZE)
	    || animation_in(mighty_standing_animations_data, STANDING_ANIMATIONS_SIZE)
	    || animation_in(ray_standing_animations_data, STANDING_ANIMATIONS_SIZE);
}

/* Is the current object's animation one of a character walking? */
static bool animation_is_walking(void)
{
	return animation_in(sonic_walking_animations_data, WALKING_ANIMATIONS_SIZE)
	    || animation_in(mighty_walking_animations_data, WALKING_ANIMATIONS_SIZE)
	    || animation_in(ray_walking_animations_data, WALKING_ANIMATIONS_SIZE);
}

/* Is the current object's animation one of a character running? */
static bool animation_is_running(void)
{
	return animation_in(sonic_running_animations_data, RUNNING_ANIMATIONS_SIZE)
	    || animation_in(mighty_running_animations_data, RUNNING_ANIMATIONS_SIZE)
	    || animation_in(ray_running_animations_data, RUNNING_ANIMATIONS_SIZE)
	    || animation_in(sonic_running_fast_animations_data, RUNNING_ANIMATIONS_SIZE)
	    || animation_in(mighty_running_fast_animations_data, RUNNING_ANIMATIONS_SIZE)
	    || animation_in(ray_running_fast_animations_data, RUNNING_ANIMATIONS_SIZE)
	    || animation_in(sonic_alternate_run_animations_data, RUNNING_ANIMATIONS_SIZE)
	    || animation_in(mighty_alternate_run_animations_data, RUNNING_ANIMATIONS_SIZE)
	    || animation_in(ray_alternate_run_animations_data, RUNNING_ANIMATIONS_SIZE);
}

/* The animations a character stands still from without starting over: standing, none, and those of being on what
   carries it (stage 8's floor, a flail, a climbed object) */
static bool animation_goes_on_standing(void)
{
	const void *const carried[] = {
		floor_8_idle_animation_sonic_data, floor_8_escape_animation_sonic_data, floor_8_idle_animation_ray_data,
		floor_8_escape_animation_ray_data, floor_8_idle_animation_mighty_data, floor_8_escape_animation_mighty_data,
		flail_animation_sonic_data, flail_animation_ray_data, flail_animation_mighty_data,
		object_climb_animation_sonic_data, object_climb_animation_ray_data, object_climb_animation_ray_2_data,
		object_climb_animation_mighty_data,
	};

	if (current_object->animation == NULL || animation_is_standing())
		return true;
	for (size_t i = 0; i < sizeof carried / sizeof carried[0]; i++)
		if ((const void *)current_object->animation == carried[i])
			return true;
	return false;
}

/* Clears a bit of the object's flags and says whether it was set. */
static bool take_object_flag(uint32_t bit)
{
	const bool was_set = (current_object->flags & bit) != 0u;

	current_object->flags &= ~bit;
	return was_set;
}

/* The character starts a new state, at its first phase. */
static void set_state(uint8_t state)
{
	current_player->state = state;
	current_player->substate = 0u;
}

/* One of the two clip entries of the player's block (0 and 1), queued like sprites around its own to cut
   it at the ground; the first one's sprite_frame, its bottom, is the ground. */
static struct object *ground_clip_sprite(uint32_t index)
{
	return &current_player->clips[index];
}

/* The screen y of the height 'z' under (or over) the current object. */
static int32_t screen_y_of_height(int32_t z)
{
	return ((int32_t)((uint32_t)current_object->projected_y + z) >> 16) - game->view_y;
}

/* Queues the player cut at the ground: the second clip entry, the player, the first, all at the screen y
   of the floor under it (draw_depth). Leaves the first entry as the current object. */
static void queue_clipped_player(int32_t floor_z)
{
	current_player->draw_depth = screen_y_of_height(floor_z);
	current_object = ground_clip_sprite(1u);
	queue_sprite_at_depth(current_player->draw_depth);
	current_object = object_cursor;
	queue_sprite_at_depth(current_player->draw_depth);
	current_object = ground_clip_sprite(0u);
	queue_sprite_at_depth(current_player->draw_depth);
}

/* The attack jump's animation for the facing: a first step (flips and frame), then the steps after it. */
static const struct flagged_step *attack_jump_first_step(void)
{
	const uint16_t *animations = character_table(sonic_attack_jump_animations_data, ray_attack_jump_animations_data, mighty_attack_jump_animations_data);

	return facing_animation(animations, current_player->facing);
}

/* Shows a step of an animation: its flips and its frame. */
static void show_flagged_step(const struct flagged_step *step)
{
	current_object->sprite_flags = (current_object->sprite_flags & ~SPRITE_FLIPS) | step->flags;
	current_object->sprite_frame = step->frame;
}

/* Draws the player unless hidden: at its base, or cut at the ground. */
static void queue_player_at_base(void)
{
	if ((current_object->flags & FLAG_HIDDEN) != 0u)
		return;
	if ((current_player->flags & PLAYER_FLAG_CUT_AT_FLOOR) == 0u)
		queue_sprite_at_base();
	else
		queue_clipped_player(current_object->floor_z);
}

/* Draws the sprite at the floor under it, or at the last one when there is none. */
static void queue_at_floor_or_last_floor(void)
{
	if (current_object->floor_block >= 0)
		queue_sprite_at_floor();
	else
		queue_sprite_at_previous_floor();
}

/* project_object with sprite_offset_y 18 for the while. */
static void project_with_low_anchor(void)
{
	game->saved_sprite_offset_y = current_object->sprite_offset_y;
	current_object->sprite_offset_y = 18;
	project_object();
	current_object->sprite_offset_y = game->saved_sprite_offset_y;
}

/* The palette the character has when nothing colours it. */
static void restore_normal_palette(void)
{
	current_object->sprite_palette = current_object->player_view.palette_list->normal_palette;
}

/* The object's speeds go to 0. */
static void stop_moving(void)
{
	current_object->speed = 0;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
}

/* The frames a move counts down. */
static void count_down_move_timers(void)
{
	if (current_player->hit_stop != 0u)
		current_player->hit_stop--;
	if (current_player->control_lock != 0u)
		current_player->control_lock--;
	if (current_player->free_turn_timer != 0u)
		current_player->free_turn_timer--;
}

/* Steering by the trackball, after the floor's push; in the air or falling, the air's steering. */
static void steer_player(void)
{
	if (current_object->floor_block < 0)
		player_steer_in_air();
	else
	{
		apply_floor_push();
		if (current_player->pushed_out == 0 && current_player->control_lock == 0u)
		{
			if (current_player->state == PLAYER_FALLING)
				player_steer_in_air();
			else
				player_steer();
		}
	}
}

/* The move by the speeds. A walking player moves only when its animation steps, by what has added up
   meanwhile, unless it is well over walking speed. */
static void move_player(void)
{
	if (!take_object_flag(FLAG_HALTED))
	{
		if (current_player->state != PLAYER_WALKING || (int16_t)(current_object->speed_int - current_player->animation_speed_int) >= 16)
		{
			if (current_player->hit_stop == 0u)
			{
				current_player->previous_x = current_object->x;
				current_player->previous_y = current_object->y;
				current_object->x += current_object->speed_x;
				current_object->y += current_object->speed_y;
				current_object->flags &= ~FLAG_WALK_DUE;
			}
		}
		else
		{
			current_player->walk_pending_x += current_object->speed_x;
			current_player->walk_pending_y += current_object->speed_y;
			if (take_object_flag(FLAG_WALK_DUE))
			{
				current_player->previous_x = current_object->x;
				current_player->previous_y = current_object->y;
				current_object->x += current_player->walk_pending_x;
				current_object->y += current_player->walk_pending_y;
				current_player->walk_pending_x = 0;
				current_player->walk_pending_y = 0;
			}
		}
	}
}

/* Some floor types put the player in a state of their own: true when this one did, and it has run. */
static bool take_floor_state(uint16_t health_limit)
{
	uint8_t floor_state = 0;

	if (current_object->floor_type == FLOOR_PLAIN)
		return false;
	floor_state = floor_type_player_states[current_object->floor_type].state;
	if (floor_state == 0u)
		return false;
	current_player->previous_state = current_player->state;
	current_player->state = floor_state;
	current_player->saved_substate = current_player->substate;
	current_player->substate = 0u;
	current_player->sequence_step = 0u;
	player_dispatch_state_again(health_limit);
	return true;
}

/* The states that move freely (standing, walking, falling, jumping, skidding, running, hopping): the
   timers, contacts and walls, steering by the trackball and the move itself (walking moves by the steps
   of its animation), the floor, then player_move_check_edge. A state set on the way, or by the floor
   type, goes to player_dispatch_state. */
void player_move(uint32_t health_limit)
{
	uint32_t from_movement = 0;

	count_down_move_timers();
	check_zone_contact();
	if (current_player->state == PLAYER_IN_ZONE)
	{
		player_dispatch_state_again(health_limit);
		return;
	}
	current_object->flags &= ~FLAG_NO_EDGE_PUSH;
	health_limit = check_player_contacts(health_limit);
	check_player_stalled();
	if (player_state_stops_move[current_player->state] != 0u)
	{
		player_dispatch_state_again(health_limit);
		return;
	}
	push_player_out_of_wall();
	if (current_player->state == PLAYER_BOUNCING)
	{
		player_dispatch_state_again(health_limit);
		return;
	}
	if (game->per_player_view_mode == 0u && current_player->state != PLAYER_JUMPING && current_player->state != PLAYER_HOPPING && current_object->floor_type != FLOOR_QUICKSAND && (current_object->flags & FLAG_IN_QUICKSAND) == 0u)
	{
		check_player_step();
		if (current_player->state == PLAYER_BOUNCING)
		{
			player_dispatch_state_again(health_limit);
			return;
		}
	}
	steer_player();
	/* bug kept: what the movement leaves here goes on as the health limit */
	from_movement = set_speed_from_player_speed();
	move_player();
	if (game->per_player_view_mode == 0u)
		find_floor_handing_back(NULL, &from_movement);
	health_limit = update_quicksand_object(from_movement);
	health_limit = update_sinking_floor(health_limit);
	if (take_floor_state(health_limit))
		return;
	player_move_check_edge(health_limit);
}

/* The rest of player_move: the floor's edges (which can change the state), moving floors, the projection,
   the screen's edges, the jump button, blink, the platform and the lists, then the animation. */
void player_move_check_edge(uint16_t health_limit)
{
	set_floor_sprite_priority();
	check_player_floor_edge();
	if (current_player->state >= PLAYER_TEETERING && current_player->state <= PLAYER_FALLING_INTO_PIT)
	{
		player_dispatch_state_again(health_limit);
		return;
	}
	apply_moving_floor();
	if (game->per_player_view_mode != 0u)
	{
		project_object_in_own_view();
		health_limit = current_object->sprite_offset_y;
	}
	else if (current_player->state != PLAYER_JUMPING || current_player->attack_power <= 1)
	{
		project_object();
		health_limit = current_object->sprite_offset_y;
	}
	else
	{
		/* a jump that attacks is projected with a lower anchor */
		game->saved_sprite_offset_y = current_object->sprite_offset_y;
		current_object->sprite_offset_y = 18;
		project_object();
		health_limit = current_object->sprite_offset_y;
		current_object->sprite_offset_y = game->saved_sprite_offset_y;
	}
	health_limit = keep_player_on_screen(health_limit);
	if (current_player->state == PLAYER_DYING)
	{
		player_dispatch_state_again(health_limit);
		return;
	}
	if (current_object->handler == player_respawn)
		return;
	check_player_jump();
	update_player_blink();
	remember_platform();
	add_player_to_lists();
	player_animate(health_limit);
}

/* The animation and drawing of the states player_move runs; the others (but PLAYER_STANDING_2, drawn
   like standing, and PLAYER_INACTIVE) go back to player_dispatch_state. */
void player_animate(uint16_t health_limit)
{
	switch (current_player->state)
	{
	case PLAYER_STANDING:
	case PLAYER_STANDING_2:
		player_animate_standing();
		return;
	case PLAYER_WALKING:
		player_animate_walking();
		return;
	case PLAYER_FALLING:
		player_animate_falling();
		return;
	case PLAYER_INACTIVE:
		return;
	case PLAYER_JUMPING:
		player_animate_jumping();
		return;
	case PLAYER_SKIDDING:
		player_animate_skidding(health_limit);
		return;
	case PLAYER_RUNNING:
		player_animate_running();
		return;
	case PLAYER_RUNNING_FAST:
		player_animate_running_fast();
		return;
	case PLAYER_HOPPING:
		player_animate_hopping();
		return;
	default:
		if (current_player->state < PLAYER_STANDING_2)
			player_dispatch_state_again(health_limit);
		return;
	}
}

/* Standing: the character's animation by facing, restarted after any other: the first step lasts longer
   for some characters, the later ones 3 frames but steps 2 and 6. */
void player_animate_standing(void)
{
	if (!animation_goes_on_standing())
	{
		restart_animation((current_object->kind << 3) + 44, 0xFFu);
		current_player->standing_started = 0xFFu;
	}
	set_animation_for_facing(character_table(sonic_standing_animations_data, ray_standing_animations_data, mighty_standing_animations_data));
	animate_flagged_steps();
	if (current_object->animation_timer == current_object->animation_speed && current_player->standing_started == 0u && current_object->animation_frame != 2u && current_object->animation_frame != 6u)
		current_object->animation_timer = 3;
	current_player->standing_started = 0u;
	queue_player_at_base();
}

/* Walking: the animation steps when the speeds added up in walk_cycle pass 512, and the step is the
   moment the player moves. */
void player_animate_walking(void)
{
	if (!animation_is_walking() && !animation_is_running())
	{
		current_object->animation_timer = 0;
		current_object->animation_frame = 0u;
		current_object->flags |= FLAG_STEP_DUE;
	}
	if (!animation_is_walking())
	{
		current_player->walk_pending_x = 0;
		current_player->walk_pending_y = 0;
		current_player->walk_cycle = 0;
	}
	set_animation_for_facing(character_table(sonic_walking_animations_data, ray_walking_animations_data, mighty_walking_animations_data));
	if (take_object_flag(FLAG_STEP_DUE))
		animate_flagged_step();
	current_player->walk_cycle += current_player->animation_speed_int;
	if (current_player->walk_cycle >= 512)
	{
		current_player->walk_cycle &= 0xFF;
		current_object->flags |= FLAG_STEP_DUE | FLAG_WALK_DUE;
	}
	queue_player_at_base();
}

/* Animates the player running fast. */
void player_animate_running_fast(void)
{
	player_animate_run_cycle(character_table(sonic_running_fast_animations_data, ray_running_fast_animations_data, mighty_running_fast_animations_data));
}

/* Animates the player running. */
void player_animate_running(void)
{
	player_animate_run_cycle(character_table(sonic_running_animations_data, ray_running_animations_data, mighty_running_animations_data));
}

/* A run animation of the character: the alternate one in quicksand, or on a platform's edge
   while facing along it (floor attributes 2 and 3 always, 1 and 4 for every other 64 frames); else the
   given one. */
void player_animate_run_cycle(const uint16_t *animations)
{
	uint16_t floor_attribute = 0;

	if ((current_object->flags & FLAG_IN_QUICKSAND) != 0u)
	{
		player_animate_run_cycle_alternate();
		return;
	}
	floor_attribute = current_object->floor_attribute;
	if (current_object->floor_type != FLOOR_PLATFORM || floor_attribute < 1 || floor_attribute > 4 || (uint8_t)(current_player->facing - platform_run_facings[floor_attribute]) >= 5u)
	{
		player_animate_run_from_table(animations);
		return;
	}
	if (floor_attribute == 1u || floor_attribute == 4u)
	{
		current_player->alternate_run_toggle += 2u;
		if (current_player->alternate_run_toggle >= 0x80u)
		{
			player_animate_run_from_table(animations);
			return;
		}
	}
	player_animate_run_cycle_alternate();
}

/* The other run cycle, of the alternate running animations. */
void player_animate_run_cycle_alternate(void)
{
	player_animate_run_from_table(character_table(sonic_alternate_run_animations_data, ray_alternate_run_animations_data, mighty_alternate_run_animations_data));
}

/* The run cycles' common part: the animation for the facing steps when walk_cycle passes its limit (later
   when running fast, much later on a slowing floor in some steps), then the player is drawn. */
void player_animate_run_from_table(const uint16_t *animations)
{
	int16_t cycle_limit = 1264;

	if (!animation_is_running())
	{
		current_object->animation_timer = 0;
		current_object->animation_frame = 2u;
	}
	set_animation_for_facing(animations);
	if (take_object_flag(FLAG_STEP_DUE))
		animate_flagged_step();
	current_player->walk_cycle += current_player->animation_speed_int;
	if (current_player->state != PLAYER_RUNNING_FAST)
	{
		cycle_limit = 1536;
		if (current_object->floor_type == FLOOR_SLOW && slow_floor_run_steps[current_object->animation_frame] != 0u)
			cycle_limit = 6144;
	}
	if (current_player->walk_cycle >= cycle_limit)
	{
		current_player->walk_cycle &= 0xFF;
		current_object->flags |= FLAG_STEP_DUE;
	}
	queue_player_at_base();
}

/* The seat's status after a mishap that costs a life's worth: on its last health (8 or less) or not. */
static void set_status_after_mishap(void)
{
	uint8_t status = STATUS_PLAYING;

	if (current_object->health <= 8)
	{
		status = STATUS_LAST_HEALTH;
		current_object->flags |= FLAG_OUT_OF_PLAY;
	}
	game->player_statuses[current_object->player] = status;
}

/* The character's edge hang animation for the side of the ledge: a far edge (sides 0, 1, 4) or a near one
   (2, 3), mirrored on sides 1 and 2. */
static void set_edge_hang_animation(void)
{
	const void *far_edge = character_table(sonic_far_edge_hang_animations_data, ray_far_edge_hang_animations_data, mighty_far_edge_hang_animations_data);
	const void *near_edge = character_table(sonic_near_edge_hang_animations_data, ray_near_edge_hang_animations_data, mighty_near_edge_hang_animations_data);

	switch (current_player->ledge_side)
	{
	case SIDE_Y_MIN:
	case SIDE_NONE:
		current_object->animation = far_edge;
		current_object->sprite_flags &= ~SPRITE_FLIP_X;
		break;
	case SIDE_X_MAX:
		current_object->animation = far_edge;
		current_object->sprite_flags |= SPRITE_FLIP_X;
		break;
	case SIDE_Y_MAX:
		current_object->animation = near_edge;
		current_object->sprite_flags |= SPRITE_FLIP_X;
		break;
	case SIDE_X_MIN:
		current_object->animation = near_edge;
		current_object->sprite_flags &= ~SPRITE_FLIP_X;
		break;
	}
}

/* Falling to a lower floor: a small hop on the first frame (downward after jumping to an edge), gravity,
   the running animation; on the floor it walks. With no floor below it drops into the pit. */
void player_animate_falling(void)
{
	if (current_player->substate == 0u)
	{
		current_player->substate++;
		current_object->speed_z = (current_player->flags & PLAYER_FLAG_OVER_EDGE) != 0u ? 0x10000 : -0x10000;
		current_player->flags &= ~PLAYER_FLAG_OVER_EDGE;
	}
	current_object->speed_z += 0x6000;
	current_object->z += current_object->speed_z;
	if (current_object->floor_z_int < current_object->z_int)
	{
		current_object->z = current_object->floor_z;
		set_state(PLAYER_WALKING);
	}
	set_animation_for_facing(character_table(sonic_running_animations_data, ray_running_animations_data, mighty_running_animations_data));
	animate_flagged_step();
	if (current_object->floor_z_int >= NO_FLOOR_Z && current_object->previous_floor_z_int <= current_object->floor_z_int)
	{
		set_state(PLAYER_DROPPING);
		current_player->ledge_side = get_ledge_side();
		set_status_after_mishap();
		current_player->mishap_flag = 0xFFu;
		restart_animation(1, 0xFFu);
		set_edge_hang_animation();
	}
	if ((current_object->flags & FLAG_HIDDEN) != 0u)
		return;
	if (current_object->floor_z_int < NO_FLOOR_Z)
		queue_sprite_at_floor();
	else
		queue_sprite_at_previous_floor();
}

/* A player's state with nothing to do. */
void player_state_inactive(void)
{
}

/* Jumping, the attack: on the first frame the jump's speed (half on a slowing floor) and, in stage 5
   before the cage is hit, a sign and "ATTACK!" above. It lands after 80 frames, or on the floor once
   state_timer is out. */
void player_animate_jumping(void)
{
	const struct flagged_step *first_step = NULL;
	uint16_t text_x = 0, text_y = 0;

	if (current_player->substate == 0u)
	{
		current_player->substate++;
		current_player->state_timer = 4;
		current_object->speed_z = -0x90000;
		if (current_object->floor_type == FLOOR_SLOW)
			current_object->speed_z = -0x48000;
		current_player->unused_jump_byte = 0u;
		current_player->attack_power = 0;
		current_player->jump_frames = 0;
		current_object->animation_speed = 4;
		current_object->animation_timer = 4;
		current_object->animation_frame = 0xFFu;
		current_object->flags |= FLAG_ATTACKING;
		if (game->stage == 5u && game->cage_bar_hit == 0u)
			spawn_listed_sign(current_object->x_int, current_object->y_int, 4u, current_object->z_int);
	}
	bounce_off_wall_in_air();
	current_player->jump_delay = 1;
	if (current_player->attack_power != 4)
	{
		current_player->attack_power = 4;
		play_sound(SOUND_JUMP);
	}
	current_object->flags |= FLAG_ATTACKING;
	if (current_object->animation_frame >= 0x80u)
		current_object->animation_frame = 0u;
	/* the first step is shown once, then the animation goes on with the ones after it */
	first_step = attack_jump_first_step();
	if (current_player->substate < 0x80u)
	{
		current_player->substate = 0xFFu;
		show_flagged_step(first_step);
		current_player->jump_first_frame = current_object->sprite_frame;
	}
	current_object->animation = (const void *)(first_step + 1);
	current_object->animation_speed = 1;
	animate_flagged_steps();
	if (current_player->jump_first_frame != current_object->sprite_frame)
	{
		current_object->speed_z += current_object->floor_type == FLOOR_SLOW ? 0x2400 : 0x9000;
		current_object->z += current_object->speed_z;
	}
	if (game->stage == 5u && game->cage_bar_hit == 0u)
	{
		text_x = current_object->screen_x - 24;
		text_y = screen_y_of_height(current_object->floor_z) - 48;
		queue_string_at(text_x, text_y, 0x8440u, 0x100u, attack_text_data);
	}
	current_player->jump_frames++;
	if (current_player->jump_frames > 80)
	{
		player_animate_jumping_land();
		return;
	}
	if (current_player->state_timer-- <= 1)
	{
		current_player->state_timer = 0;
		if (current_object->floor_z <= current_object->z)
		{
			player_animate_jumping_land();
			return;
		}
	}
	player_draw();
}

/* The jump's end: walking, on the floor, the normal palette; then drawn. */
void player_animate_jumping_land(void)
{
	set_state(PLAYER_WALKING);
	current_object->z = current_object->floor_z;
	current_player->jump_delay = 0;
	restore_normal_palette();
	current_object->flags &= ~(FLAG_ATTACKING | FLAG_HOLD_HEADING | FLAG_BOX_BUSY | FLAG_CANNOT_BE_HELD);
	player_draw();
}

/* Draws the player unless hidden: at its floor or the last one, or cut at the ground. */
void player_draw(void)
{
	if ((current_object->flags & FLAG_HIDDEN) != 0u)
		return;
	if ((current_player->flags & PLAYER_FLAG_CUT_AT_FLOOR) != 0u)
		queue_clipped_player(current_object->floor_z);
	else
		queue_at_floor_or_last_floor();
}

/* Teetering ends in a fall off the edge; not a mishap over deep water. */
static void fall_off_teeter(void)
{
	set_state(PLAYER_FALLING_OFF_EDGE);
	if (current_object->floor_type != FLOOR_DEEP)
		set_status_after_mishap();
	current_player->mishap_flag = 0xFFu;
}

/* A ledge gone past while still inside the block's bounds: it faces the edge it ran to, or the way the
   block goes, and says which teeter animation that takes. */
static uint32_t face_edge_inside_block(void)
{
	uint32_t edge_direction = 0, variant = 0;

	if (current_object->floor_type == FLOOR_CONVEYOR || floor_block_at_offset(current_object->previous_floor_block)->type_index == BLOCK_PLATFORM_EDGE || floor_block_at_offset(current_object->floor_block)->type_index == BLOCK_PLATFORM_DIAGONAL)
		edge_direction = ((current_object->direction + 0x280u) & 0x3FFu) >> 8;
	else
		edge_direction = floor_block_at_offset(current_object->previous_floor_block)->travel_direction;
	switch (edge_direction)
	{
	case QUARTER_Y_DOWN:
		variant = 1u;
		current_object->sprite_flags |= SPRITE_FLIP_X;
		current_player->ledge_direction = 2;
		break;
	case QUARTER_X_UP:
		variant = 1u;
		current_object->sprite_flags &= ~SPRITE_FLIP_X;
		current_player->ledge_direction = 3;
		break;
	case QUARTER_Y_UP:
		if (current_object->floor_attribute == 4u)
		{
			variant = 1u;
			current_object->sprite_flags |= SPRITE_FLIP_X;
			current_player->ledge_direction = 2;
		}
		else
		{
			variant = 0u;
			current_object->sprite_flags &= ~SPRITE_FLIP_X;
			current_player->ledge_direction = 0;
		}
		break;
	case QUARTER_X_DOWN:
	case QUARTER_FULL_TURN:
		variant = 0u;
		current_object->sprite_flags |= SPRITE_FLIP_X;
		current_player->ledge_direction = 1;
		break;
	}
	return variant;
}

/* Puts a player that starts to teeter at the side of the ledge it went past, with the teeter animation of
   that side: it has 60 frames to be pulled back (1 when still inside the block's bounds, none on some
   objects' ledges). */
static void start_teetering(void)
{
	const struct floor_block *block = NULL;
	const struct teeter_record *animation = NULL;
	uint32_t variant = 0;
	int16_t side = 0;
	bool no_time = false;

	current_object->animation_speed = 3;
	current_object->animation_timer = 3;
	current_object->animation_frame = 0xFFu;
	side = get_ledge_side();
	block = floor_block_at_offset(current_object->previous_floor_block);
	current_player->ledge_side = side;
	switch (side)
	{
	case SIDE_Y_MIN:
	case 5:
		variant = 0u;
		current_object->sprite_flags &= ~SPRITE_FLIP_X;
		current_object->x -= current_object->speed_x;
		current_object->y = block->y_min;
		break;
	case SIDE_X_MAX:
		variant = 0u;
		current_object->sprite_flags |= SPRITE_FLIP_X;
		current_object->x = block->x_max;
		current_object->y -= current_object->speed_y;
		break;
	case SIDE_Y_MAX:
		variant = 1u;
		current_object->sprite_flags |= SPRITE_FLIP_X;
		current_object->x -= current_object->speed_x;
		current_object->y = block->y_max;
		break;
	case SIDE_X_MIN:
		variant = 1u;
		current_object->sprite_flags &= ~SPRITE_FLIP_X;
		current_object->x = block->x_min;
		current_object->y -= current_object->speed_y;
		break;
	case SIDE_NONE:
		variant = face_edge_inside_block();
		break;
	}
	animation = record_at(teetering_animations_data, teetering_animations[current_object->kind].offsets[variant]);
	current_object->sprite_frame = animation->first_frame;
	current_object->animation = (const void *)(animation + 1);
	current_player->state_timer = 60;
	no_time = (current_object->flags & FLAG_TOUCHED) != 0u && current_object->touched_by->kind == CONTACT_MOVING_BOX;
	if (no_time)
		current_player->state_timer = 0;
	else if (current_player->ledge_side == SIDE_NONE)
		current_player->state_timer = 1;
	current_player->ledge_pullback = 0;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_player->control_lock = 0u;
	current_object->flags &= ~FLAG_HOLD_HEADING;
	if (!no_time && current_player->ledge_side != SIDE_NONE)
		play_character_voice(&voice_teeter);
}

/* Pulled back from the edge: standing on the floor it left, turned away from the drop. */
static void recover_from_teetering(void)
{
	uint16_t heading = 0;

	set_state(PLAYER_STANDING);
	stop_moving();
	current_player->animation_speed = 0;
	heading = ledge_recover_headings[current_player->ledge_side];
	current_player->heading = heading;
	current_player->target_heading = heading;
	current_player->facing_angle = heading;
	current_object->floor_block = current_object->previous_floor_block;
	current_object->floor_z = current_object->previous_floor_z;
}

/* Teetering at a pit's edge: pulled back with the trackball it stands again; else it falls off when its
   time is out, at the animation's step 7. */
void player_state_teetering(void)
{
	uint16_t health_limit = 0;

	if (current_player->substate == 0u)
	{
		current_player->substate++;
		start_teetering();
	}
	apply_moving_floor();
	health_limit = update_ledge_pullback();
	if (current_player->ledge_side == SIDE_NONE)
		current_player->ledge_pullback = 0;
	if (current_player->ledge_pullback >= 16)
		recover_from_teetering();
	else if (current_player->state_timer == 0)
		fall_off_teeter();
	else if (current_player->state_timer-- <= 1)
	{
		current_player->state_timer = -1;
		if (current_object->animation_speed == current_object->animation_timer && current_object->animation_frame == 7u)
			fall_off_teeter();
	}
	if (current_player->state != PLAYER_FALLING_OFF_EDGE)
	{
		check_zone_contact();
		check_player_contacts(health_limit);
	}
	update_player_blink();
	remember_platform();
	add_player_to_lists();
	animate();
	project_object();
	update_sinking_floor(0u);
	if ((current_object->flags & FLAG_HIDDEN) != 0u)
		return;
	if ((current_player->flags & PLAYER_FLAG_CUT_AT_FLOOR) == 0u)
		queue_sprite_at_base();
	else
		queue_clipped_player(current_object->previous_floor_z);
}

/* The falling player's draw depth at a platform: just behind the platform when the player went over one of
   its far sides, then 'behind' further back. */
static void draw_behind_platform(uint16_t behind)
{
	if (current_player->ledge_side != SIDE_NONE ? current_player->ledge_side < SIDE_Y_MAX : current_player->ledge_direction < 2)
		current_player->fall_draw_depth = object_or_first(current_object->platform)->draw_depth - 1;
	current_player->fall_draw_depth -= behind;
}

/* At a platform's edge the falling player is drawn behind it. */
static void lower_fall_depth_at_platform_edge(void)
{
	if (current_player->ledge_side != SIDE_NONE || current_object->floor_attribute != 5u)
		draw_behind_platform(16u);
}

/* The falling player's draw depth off a block with two depths: by the half of the block it is in. */
static void lower_fall_depth_by_half(const struct floor_block *block)
{
	if (current_object->x < block->x_min + (block->x_max - block->x_min) / 2)
		current_player->fall_draw_depth -= 16u;
	else
		current_player->fall_draw_depth -= 128u;
}

/* Falling past a floor: over a sinking block, above the group's leader on screen, the player sinks; far
   enough down in deep water it tumbles. */
static void check_fall_sinking(void)
{
	uint8_t block_type = 0;

	if (current_object->floor_block >= 0)
	{
		block_type = floor_block_at_offset(current_object->floor_block)->type_index;
		if ((block_type == BLOCK_SINKING || block_type == BLOCK_SINKING_TOO) && current_object->z_int >= 0 && current_object->y_int < object_or_first(game->group_leaders[0u])->y_int)
		{
			current_player->previous_state = current_player->state;
			set_state(PLAYER_SINKING);
		}
	}
	if (current_object->floor_type == FLOOR_DEEP && current_object->z_int >= 1328)
		set_state(PLAYER_TUMBLING);
}

/* Fallen off the screen: the player comes back at once in stage 5 and the first part of stage 8, else it loses
   8 of health. */
static void leave_screen_by_falling(void)
{
	if (game->stage == 5u || (game->stage == 8u && game->scroll_position < 16384u))
		current_object->handler = player_respawn;
	else
		lose_8_health();
}

/* The first frame of the fall off an edge: the depth it is drawn at below the edge, the fall's animation,
   shifted up and left, and a cry on the last health. */
static void start_falling_off_edge(void)
{
	const struct floor_block *block = NULL;
	uint8_t previous_type = 0;

	set_fall_sprite_priority();
	current_player->fall_draw_depth = screen_y_of_height(current_object->previous_floor_z);
	block = floor_block_at_offset(current_object->floor_block);
	if (block->type_index == BLOCK_TWO_DEPTHS)
		lower_fall_depth_by_half(block);
	else
	{
		previous_type = floor_block_at_offset(current_object->previous_floor_block)->type_index;
		if (previous_type == BLOCK_PLATFORM_END || previous_type == BLOCK_PLATFORM_EDGE)
			draw_behind_platform(4u);
		else if (current_object->floor_type == FLOOR_PLATFORM)
			lower_fall_depth_at_platform_edge();
		else if (current_player->ledge_side < SIDE_Y_MAX)
			current_player->fall_draw_depth -= game->stage != 10u ? 16u : 48u;
	}
	start_animation(edge_hang_record()->drop_animation, 3, 0xFFu);
	current_object->sprite_flags &= ~SPRITE_ANCHOR;
	current_object->sprite_flags |= SPRITE_ANCHOR_HANGING;
	current_object->sprite_palette |= 0x8000u;
	current_object->projected_y -= 32 * 0x10000;
	current_object->sprite_layer = current_object->projected_y_int;
	current_object->projected_x -= (const void *)current_object->animation == (const void *)sonic_near_edge_fall_animation_data ? 24 : 20;
	current_object->speed_z = 0;
	if (current_object->floor_type != FLOOR_DEEP && current_object->health <= 8)
		play_character_voice(&voice_cry);
}

/* Falling off the edge into the pit, until it has left the screen. */
void player_state_falling_off_edge(void)
{
	if (current_player->substate == 0u || current_player->substate == 2u)
	{
		start_falling_off_edge();
		current_player->substate++;
	}
	current_object->speed_z += 0x3000;
	current_object->z += current_object->speed_z;
	check_fall_sinking();
	if (current_object->screen_y >= 256)
		leave_screen_by_falling();
	if (current_object->animation_speed >= 0 && animate_and_move())
		current_object->animation_speed = -1;
	update_screen_position();
	if (current_player->ledge_side >= SIDE_Y_MAX || (current_object->flags & FLAG_ON_SINKHOLE_EDGE) == 0u)
		queue_sprite_at_depth(current_player->fall_draw_depth);
	else
		queue_sprite_at_depth((uint16_t)(object_or_first(current_object->touched_by)->draw_depth - 1));
}

/* Draws the player hanging over an edge unless hidden: at the previous floor on a near side, just in front
   of the object it hangs from, else at fall_draw_depth. */
static void queue_hanging_sprite(void)
{
	if ((current_object->flags & FLAG_HIDDEN) != 0u)
		return;
	if (current_player->ledge_side >= SIDE_Y_MAX)
		queue_sprite_at_previous_floor();
	else if ((current_player->flags & PLAYER_FLAG_NO_TEETER) != 0u || (current_object->flags & FLAG_ON_SINKHOLE_EDGE) != 0u)
		queue_sprite_at_depth((uint16_t)(object_or_first(current_object->touched_by)->draw_depth + 1));
	else
		queue_sprite_at_depth(current_player->fall_draw_depth);
}

/* Has the player of a moving edge passed the edge object along its direction? 1 yes, 0 not yet, -1 for no
   such direction. */
static int player_past_edge(void)
{
	const struct object *edge = current_player->edge_object;
	bool past = false;

	switch (edge->direction)
	{
	case 0:
	case 4:
		past = current_object->y_int <= edge->y_int;
		break;
	case 1:
		past = edge->y_int <= current_object->y_int;
		break;
	case 2:
		past = current_object->x_int <= edge->x_int;
		break;
	case 3:
		past = edge->x_int <= current_object->x_int;
		break;
	default:
		return -1;
	}
	return past ? 1 : 0;
}

/* Has the player climbing back from an edge got onto the floor? (From an object's ledge: once it no longer
   touches it.) */
static bool is_back_on_floor(void)
{
	if ((current_object->flags & FLAG_ON_SINKHOLE_EDGE) != 0u)
		return (current_object->flags & FLAG_TOUCHED) == 0u;
	return current_object->floor_block >= 0 && current_object->floor_type != FLOOR_CLIMB_WALL && current_object->previous_floor_block == current_object->floor_block;
}

/* Phases of the state over an edge. */
enum
{
	EDGE_SLIDE_START = 0,
	EDGE_SLIDE = 1,
	EDGE_HANG_START = 2,
	EDGE_HANG = 3,
	EDGE_CLIMB_BACK_START = 4,
	EDGE_CLIMB_BACK = 5,
	EDGE_SLIDE_START_AGAIN = 6,
};

/* Going over an edge: the depth the player is drawn at from here on, the speed it slides at, and what it
   can no longer do. */
static void start_over_edge(void)
{
	current_player->ledge_side = get_ledge_side();
	current_player->fall_draw_depth = screen_y_of_height(current_object->previous_floor_z);
	if (current_object->floor_type == FLOOR_PLATFORM)
	{
		if (current_player->ledge_side < SIDE_Y_MAX)
			current_player->fall_draw_depth = object_or_first(current_object->platform)->draw_depth - 1;
		current_player->fall_draw_depth -= 16u;
	}
	else if (current_player->ledge_side < SIDE_Y_MAX)
		current_player->fall_draw_depth -= game->stage != 10u ? 16u : 48u;
	set_speed_from_direction();
	current_object->flags &= ~FLAG_AT_OBJECT_EDGE;
	if (current_object->floor_type == FLOOR_PLATFORM)
		current_object->flags |= FLAG_AT_OBJECT_EDGE;
	current_player->heading = current_object->direction;
	current_player->ledge_pullback = 0;
	current_player->slip_distance = 0;
	current_player->control_lock = 0u;
	current_object->flags &= ~FLAG_ON_SINKHOLE_EDGE;
	current_player->flags &= ~PLAYER_FLAG_OVER_EDGE;
	current_object->flags &= ~FLAG_HOLD_HEADING;
}

/* Sliding on past the edge until the slide is long enough (shorter on some floors and on objects), the
   player has stopped, or it jumped to the edge. */
static void slide_over_edge(void)
{
	const struct flagged_animation_start *animation = NULL;
	uint16_t health_limit = 0;
	int32_t slip_limit = 0;

	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	project_object();
	health_limit = current_object->sprite_offset_y;
	if (current_object->speed == 0)
		current_player->substate++;
	else
	{
		current_player->slip_distance += current_object->speed;
		slip_limit = current_object->floor_type == FLOOR_SHORT_SLIDE || (current_object->flags & FLAG_ON_SINKHOLE_EDGE) != 0u ? 0x08000000 : 0x20000000;
		if ((current_player->flags & PLAYER_FLAG_OVER_EDGE) != 0u || slip_limit <= current_player->slip_distance)
			current_player->substate++;
	}
	update_player_blink();
	/* the original's bug: the health limit is the projected depth, or, when the animation has just moved
	   on, twice its step's number (collect_ring reads bit 8 of it) */
	if (current_player->previous_state != PLAYER_SKIDDING)
	{
		animation = (const void *)current_object->animation;
		if (((animation->first_flags | animation->second_flags) & ~SPRITE_FLIPS) == 0u)
		{
			if (animate_flagged_steps().stepped)
				health_limit = current_object->animation_frame * 2u;
		}
	}
	if ((current_object->flags & FLAG_ON_SINKHOLE_EDGE) == 0u)
	{
		check_zone_contact();
		check_player_contacts(health_limit);
	}
	add_player_to_lists();
	queue_hanging_sprite();
}

/* Hanging from the edge: on a moving edge the player drops once the edge has gone past it. */
static void hang_over_edge(void)
{
	int past_edge = 0;

	update_ledge_pullback();
	current_object->speed = 0;
	if ((current_object->flags & FLAG_AT_OBJECT_EDGE) == 0u)
	{
		player_over_edge_check_pull_up();
		return;
	}
	past_edge = player_past_edge();
	if (past_edge > 0)
		player_over_edge_drop();
	else if (past_edge == 0)
		player_over_edge_check_pull_up();
}

/* Climbing back up: standing once on the floor again; off the screen meanwhile, it comes back or dies. */
static void climb_back_over_edge(void)
{
	uint16_t health_limit = 0;
	int past_edge = 0;

	find_floor();
	if ((current_object->flags & FLAG_AT_OBJECT_EDGE) != 0u)
		past_edge = player_past_edge();
	if (past_edge > 0 || (past_edge == 0 && is_back_on_floor()))
	{
		set_state(PLAYER_STANDING);
		current_object->flags &= ~FLAG_ON_SINKHOLE_EDGE;
		current_player->heading = ledge_recover_headings[current_player->ledge_side];
		current_player->target_heading = ledge_recover_headings[current_player->ledge_side];
	}
	if (current_object->animation_speed >= 0 && animate().at_last_step)
		current_object->animation_speed = -1;
	update_player_blink();
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	project_object();
	health_limit = current_object->sprite_offset_y;
	check_zone_contact();
	check_player_contacts(health_limit);
	add_player_to_lists();
	if (is_off_screen_margin(80u, 80u))
	{
		if (current_object->health > 0)
			current_object->handler = player_respawn;
		else
		{
			current_object->health = 0;
			set_state(PLAYER_DYING);
		}
	}
	if ((current_object->flags & FLAG_HIDDEN) != 0u)
		return;
	queue_sprite_at_previous_floor();
}

/* Over an edge: slides, then hangs by the side it went over; pulled back with the trackball it climbs up
   again, else it drops. */
void player_state_over_edge(void)
{
	switch (current_player->substate)
	{
	case EDGE_SLIDE_START:
	case EDGE_SLIDE_START_AGAIN:
		current_player->substate++;
		start_over_edge();
		/* fall through */
	case EDGE_SLIDE:
		slide_over_edge();
		return;
	case EDGE_HANG_START:
		current_player->substate++;
		restart_animation(1, 0xFFu);
		set_edge_hang_animation();
		current_player->state_timer = 60;
		current_player->ledge_pullback = 0;
		stop_moving();
		/* fall through */
	case EDGE_HANG:
		hang_over_edge();
		return;
	case EDGE_CLIMB_BACK_START:
		start_animation(edge_hang_record()->climb_back_animation, 2, 0xFFu);
		current_object->speed = 0x4000000;
		current_object->direction = (current_player->heading + 0x200u) & 0x3FFu;
		set_speed_from_direction();
		play_character_voice(&voice_over_edge);
		current_player->substate++;
		/* fall through */
	case EDGE_CLIMB_BACK:
		climb_back_over_edge();
		return;
	}
}

/* Hanging: pulled back far enough it goes on to climb up. It drops when its time is out, but from an object
   only once that object has grown to full size. */
void player_over_edge_check_pull_up(void)
{
	if (current_player->ledge_pullback >= 20)
		current_player->substate++;
	if (current_player->state_timer-- <= 1)
	{
		if ((current_player->flags & PLAYER_FLAG_NO_TEETER) == 0u && (current_object->flags & FLAG_ON_SINKHOLE_EDGE) == 0u)
		{
			player_over_edge_drop();
			return;
		}
		current_player->state_timer = 0;
		if (object_or_first(current_object->touched_by)->sprite_scale >= 0x100)
		{
			player_over_edge_drop();
			return;
		}
	}
	player_over_edge_hang_finish();
}

/* The hang ends in a drop into the pit. */
void player_over_edge_drop(void)
{
	set_state(PLAYER_DROPPING);
	set_status_after_mishap();
	current_player->mishap_flag = 0xFFu;
	player_over_edge_hang_finish();
}

/* The end of a hanging frame (and of the drop's first): animated, contacts unless on an object's ledge,
   drawn. */
void player_over_edge_hang_finish(void)
{
	uint16_t health_limit = 0;

	animate();
	update_player_blink();
	project_object();
	health_limit = current_object->sprite_offset_y;
	if ((current_object->flags & FLAG_ON_SINKHOLE_EDGE) == 0u)
	{
		check_zone_contact();
		check_player_contacts(health_limit);
	}
	add_player_to_lists();
	queue_hanging_sprite();
}

/* Draws a dropping player: at the previous floor on a near side, behind what it hung from, at
   fall_draw_depth, or at the depth of the object whose ledge it was on, with priority bit 13 set once it
   falls below that object. */
static void queue_dropping_sprite(bool falling)
{
	const struct object *touched = NULL;

	if (current_player->ledge_side >= SIDE_Y_MAX)
		queue_sprite_at_previous_floor();
	else if ((current_player->flags & PLAYER_FLAG_NO_TEETER) != 0u)
		queue_sprite_at_depth((uint16_t)(object_or_first(current_object->touched_by)->draw_depth - 1));
	else if ((current_object->flags & FLAG_ON_SINKHOLE_EDGE) == 0u)
		queue_sprite_at_depth(current_player->fall_draw_depth);
	else
	{
		touched = object_or_first(current_object->touched_by);
		current_object->sprite_palette &= 0x9FFFu;
		if (falling && (int16_t)(touched->screen_y + 32) <= current_object->screen_y)
			current_object->sprite_palette |= 0x2000u;
		queue_sprite_at_depth(touched->draw_depth);
	}
}

/* Letting go of the edge: a slip effect (and Ray's or Mighty's slip pieces), the sound, a cry on the last
   health. False, with nothing done, when no object is free. */
static bool let_go_of_edge(void)
{
	const bool any_free = game->free_object_count != 0;
	struct object *effect = allocate_object();

	if (!any_free)
		return false;
	effect->sprite_flags = (current_object->sprite_flags & 0xCFF0u) | 0x1000u | SPRITE_ANCHOR_HANGING;
	effect->sprite_palette = current_object->sprite_palette;
	effect->animation_frame = 0u;
	effect->animation_speed = 3;
	effect->animation_timer = 0;
	effect->animation = (const void *)(edge_hang_record()->slip_effect_animation);
	effect->direction = current_player->ledge_side;
	effect->projected_x = current_object->projected_x - 16;
	effect->projected_y = current_object->projected_y - 40 * 0x10000;
	effect->z = current_object->z;
	effect->sprite_offset_x = current_object->sprite_offset_x;
	effect->sprite_offset_y = current_object->sprite_offset_y;
	effect->handler = slip_effect_update;
	current_object->sprite_frame = edge_hang_record()->let_go_frame;
	current_object->speed_y = 0;
	if (current_object->kind == CHARACTER_MIGHTY)
		spawn_slip_piece();
	if (current_object->kind == CHARACTER_RAY)
		spawn_slip_pieces();
	play_sound(SOUND_SLIP);
	if (current_object->health <= 8)
		play_character_voice(&voice_cry);
	return true;
}

/* Phases of the drop. */
enum
{
	DROP_START = 0,
	DROP_HOLD = 1,
	DROP_LET_GO = 2,
	DROP_FALL = 3,
	DROP_START_AGAIN = 4,
};

/* Dropping into the pit: holds the hang's last frame for 30 frames, lets go and falls down the screen. */
void player_state_dropping(void)
{
	switch (current_player->substate)
	{
	case DROP_START:
	case DROP_START_AGAIN:
		current_object->sprite_palette |= 0x8000u;
		set_fall_sprite_priority();
		current_object->sprite_frame = edge_hang_record()->hold_frame;
		current_player->state_timer = 30;
		current_player->substate++;
		/* fall through */
	case DROP_HOLD:
		if (current_player->state_timer-- <= 1)
			current_player->substate++;
		update_screen_position();
		queue_dropping_sprite(false);
		return;
	case DROP_LET_GO:
		if (!let_go_of_edge())
			return;
		current_player->substate++;
		/* fall through */
	case DROP_FALL:
		current_object->speed_y += 0x6000;
		current_object->projected_y += current_object->speed_y;
		if (current_object->screen_y >= 272)
			leave_screen_by_falling();
		update_screen_position();
		queue_dropping_sprite(true);
		return;
	}
}

/* Falling into a pit from the air, drawn below the edge, until it has left the screen. */
void player_state_falling_into_pit(void)
{
	const struct floor_block *block = NULL;

	if (current_player->substate == 0u || current_player->substate == 2u)
	{
		current_player->ledge_side = get_ledge_side();
		if (current_player->ledge_side == SIDE_NONE)
			current_player->ledge_direction = ((current_object->direction + 0x80u) & 0x3FFu) >> 8;
		set_fall_sprite_priority();
		current_player->fall_draw_depth = screen_y_of_height(current_object->previous_floor_z);
		block = floor_block_at_offset(current_object->floor_block);
		if (block->type_index != BLOCK_TWO_DEPTHS)
			lower_fall_depth_at_platform_edge();
		else
			lower_fall_depth_by_half(block);
		current_player->mishap_flag = 0xFFu;
		current_player->substate++;
	}
	current_object->speed_z += 0x6000;
	current_object->z += current_object->speed_z;
	check_fall_sinking();
	if (current_object->screen_y >= 304)
		lose_8_health();
	if (current_object->animation_frame < 0x80u)
		animate_flagged_steps();
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	project_with_low_anchor();
	queue_sprite_at_depth(current_player->fall_draw_depth);
}

/* Queues the current object's sprite unless it is hidden. */
static void queue_unless_hidden(void)
{
	if ((current_object->flags & FLAG_HIDDEN) == 0u)
		queue_sprite();
}

/* The character's climbing animation. */
static const void *climb_animation(void)
{
	return character_table(sonic_climb_animation_data, ray_climb_animation_data, mighty_climb_animation_data);
}

/* The character's animation over the top of a wall, up or down. */
static const void *climb_over_animation(void)
{
	return character_table(sonic_climb_over_animation_data, ray_climb_over_animation_data, mighty_climb_over_animation_data);
}

/* Phases of climbing a wall; any other starts it. */
enum
{
	CLIMB_GRAB = 1,
	CLIMB_OVER_THE_TOP = 2,
	CLIMB_MOVE = 3,
	CLIMB_PULL_UP = 4,
};

/* Climbing a wall, described by the floor attribute's record. A jump onto the top of it drops into the
   pit instead. */
void player_state_climbing(uint32_t health_limit)
{
	const struct floor_attribute_record *wall = NULL;

	check_zone_contact();
	health_limit = check_player_contacts(health_limit);
	check_player_stalled();
	if (current_player->state == PLAYER_BLOWN_AWAY || current_player->state == PLAYER_HURT || current_player->state == PLAYER_KNOCKED_OFF || current_player->state == PLAYER_TUMBLING)
	{
		player_dispatch_state_again(health_limit);
		return;
	}
	current_player->state = PLAYER_CLIMBING;
	wall = record_at(floor_types_data, current_object->floor_attribute);
	update_player_blink();
	if ((current_object->flags & FLAG_TOUCHED) != 0u && current_object->touched_by->kind == CONTACT_SOLID)
	{
		player_climbing_update_position(wall);
		return;
	}
	switch (current_player->substate)
	{
	case CLIMB_GRAB:
		player_climbing_grab_wall(wall);
		return;
	case CLIMB_OVER_THE_TOP:
		player_climbing_descend_over_edge(wall);
		return;
	case CLIMB_MOVE:
		player_climbing_move(wall);
		return;
	case CLIMB_PULL_UP:
		player_climbing_pull_up(wall);
		return;
	}
	current_player->climb_from_top = current_object->z_int <= wall->top_z ? 0xFFu : 0u;
	if (current_player->climb_from_top == 0u || current_player->previous_state != PLAYER_JUMPING)
	{
		player_climbing_start(wall);
		return;
	}
	set_state(PLAYER_FALLING_INTO_PIT);
	player_dispatch_state_again(health_limit);
}

/* Takes hold of the wall: not attacking any more, stopped. */
void player_climbing_start(const struct floor_attribute_record *wall)
{
	current_object->flags &= ~(FLAG_ATTACKING | FLAG_HOLD_HEADING);
	restore_normal_palette();
	current_object->speed = 0;
	current_player->control_lock = 0u;
	current_player->substate++;
	player_climbing_grab_wall(wall);
}

/* A coordinate kept within the wall's span: at the end of it, with no fraction, when it is past that end. */
static int32_t keep_on_wall(int32_t position, const struct floor_attribute_record *wall)
{
	const int16_t place = position >> 16;
	int16_t limit = wall->along_min;

	if (place >= limit)
	{
		limit += wall->along_length;
		if (limit >= place)
			return position;
	}
	return limit * 0x10000;
}

/* Snaps the player onto the wall: from below at its foot, from the top over its edge. */
void player_climbing_grab_wall(const struct floor_attribute_record *wall)
{
	if (wall->axis == 0u)
		current_object->y = keep_on_wall(current_object->y, wall);
	else
		current_object->x = keep_on_wall(current_object->x, wall);
	if (current_player->climb_from_top == 0u)
	{
		current_player->climb_remaining = wall->height;
		current_object->flags &= ~FLAG_BACKWARD;
		start_animation(climb_animation(), 3, 0xFFu);
		current_object->sprite_flags |= SPRITE_FLIP_X;
		if (wall->axis != 0u)
			current_object->sprite_flags &= ~SPRITE_FLIP_X;
		if (wall->axis == 0u)
			current_object->x = floor_block_at_offset(current_object->floor_block)->x_min;
		else
			current_object->y = floor_block_at_offset(current_object->floor_block)->y_max;
		current_object->z = current_object->floor_z;
		current_player->climb_base_z = current_object->floor_z;
		project_object();
		current_player->screen_x_int = current_object->projected_x;
		current_player->screen_x_fraction = 0u;
		player_climbing_begin_climb(wall);
		return;
	}
	current_object->x = floor_block_at_offset(current_object->floor_block)->x_max;
	project_object();
	current_object->projected_x -= 24;
	current_object->projected_y_int -= 28;
	current_object->z_int += 20;
	current_object->anchor_x = current_object->projected_x + 13;
	current_object->anchor_y = current_object->projected_y_int + 30;
	start_animation(climb_over_animation(), 3, 0u);
	current_object->sprite_flags |= SPRITE_FLIP_X;
	current_player->climb_remaining = 0;
	current_object->flags |= FLAG_BACKWARD;
	current_player->substate++;
	player_climbing_descend_over_edge(wall);
}

/* Getting over the top edge to climb down, then on to climbing where the animation ended. */
void player_climbing_descend_over_edge(const struct floor_attribute_record *wall)
{
	if (!animate_around_anchor())
	{
		update_screen_position();
		add_player_to_lists();
		queue_unless_hidden();
		return;
	}
	start_animation(climb_animation(), 3, 6u);
	current_player->screen_x_int = current_object->anchor_x;
	current_player->screen_x_fraction = 0u;
	current_object->projected_y_int = current_object->anchor_y;
	current_object->projected_y_fraction = 0;
	player_climbing_begin_climb(wall);
}

/* The player starts to climb a wall. */
void player_climbing_begin_climb(const struct floor_attribute_record *wall)
{
	current_player->step_accumulator = 0;
	current_player->substate = CLIMB_MOVE;
	player_climbing_move(wall);
}

/* On the wall: a step's animation runs its course; else the trackball's speed adds up, up and down or
   sideways, until it makes a step. */
void player_climbing_move(const struct floor_attribute_record *wall)
{
	uint32_t cos_speed = 0;
	int16_t side_threshold = 0;

	if (current_object->animation_speed >= 0)
	{
		player_climbing_check_vertical_step(wall);
		return;
	}
	cos_speed = set_climb_speed_from_trackball();
	if (current_player->pushed_out != 0)
	{
		current_object->direction = 0u;
		current_object->speed = 0x3000000;
		cos_speed = set_speed_from_direction();
	}
	current_player->fast_climb = 0u;
	if (floor_block_at_offset(current_object->floor_block)->type_index == BLOCK_CLIMB_SPLASH && current_object->z_int > 1246)
		current_player->fast_climb = 0xFFu;
	current_player->target_heading = current_object->direction;
	/* more up or down than sideways */
	if ((current_object->direction & 0x1FFu) - 0x80u >= 0x100u)
	{
		if ((current_player->step_accumulator_int < 0) != (current_object->speed_y_int < 0))
			current_player->step_accumulator = 0;
		current_player->step_accumulator += current_object->speed_y;
		player_climbing_check_vertical_step(wall);
		return;
	}
	if ((current_player->side_step_accumulator_int < 0) != (current_object->speed_x_int < 0))
		current_player->side_step_accumulator = 0;
	current_player->side_step_accumulator += current_object->speed_x;
	side_threshold = current_player->fast_climb != 0u ? 8 : 2;
	if (current_player->side_step_accumulator_int >= side_threshold)
	{
		current_object->flags &= ~FLAG_BACKWARD;
		player_climbing_side_step(cos_speed, wall);
	}
	else if (current_player->side_step_accumulator_int > -side_threshold)
		player_climbing_update_position(wall);
	else
	{
		current_object->flags |= FLAG_BACKWARD;
		player_climbing_side_step(cos_speed, wall);
	}
}

/* A step sideways, 2 pixels across and 1 down on screen, unless the new spot leaves the wall or the
   screen. */
void player_climbing_side_step(uint32_t cos_speed, const struct floor_attribute_record *wall)
{
	const void *sideways_animation = NULL;
	uint32_t point_x = 0, point_y = 0;
	int32_t side_step = 0, along = 0;
	int16_t wall_start = 0, wall_end = 0;
	int16_t screen_row = 0; /* a 16-bit row: it wraps */

	current_player->side_step_accumulator = 0;
	current_player->step_accumulator = 0;
	sideways_animation = character_table(sonic_climb_sideways_animation_data, ray_climb_sideways_animation_data, mighty_climb_sideways_animation_data);
	if (current_object->animation != sideways_animation)
	{
		current_object->animation = sideways_animation;
		current_object->animation_frame = 0u;
	}
	side_step = (current_object->flags & FLAG_BACKWARD) != 0u ? -0x20000 : 0x20000;
	point_x = current_player->screen_x + side_step;
	game->side_step_screen_x = point_x;
	point_y = current_object->projected_y + (wall->axis != 0u ? -(side_step >> 1) : side_step >> 1);
	game->step_projected_y = point_y;
	point_y *= 2u;
	unproject_point(&point_x, &point_y);
	along = (int32_t)(wall->axis != 0u ? point_x : point_y) >> 16;
	wall_start = wall->along_min;
	wall_end = wall_start + wall->along_length;
	screen_row = ((int32_t)((uint32_t)game->step_projected_y + current_object->z + cos_speed) >> 16) - game->view_y;
	if (along < wall_start || wall_end < along || screen_row < 16 || screen_row >= 208)
	{
		player_climbing_update_position(wall);
		return;
	}
	current_player->saved_screen_x = current_player->screen_x;
	current_player->saved_screen_y = current_object->projected_y;
	current_player->screen_x = game->side_step_screen_x;
	current_object->projected_x = current_player->screen_x_int;
	current_object->projected_y = game->step_projected_y;
	animate_step();
	player_climbing_update_position(wall);
}

/* A step down or up once the trackball has added 4 that way. */
void player_climbing_check_vertical_step(const struct floor_attribute_record *wall)
{
	if (current_player->step_accumulator_int >= 4)
	{
		current_object->flags |= FLAG_BACKWARD;
		player_climbing_start_vertical_step(wall);
	}
	else if (current_player->step_accumulator_int > -4)
		player_climbing_animate_vertical_step(wall);
	else
	{
		current_object->flags &= ~FLAG_BACKWARD;
		player_climbing_start_vertical_step(wall);
	}
}

/* A new step up or down, refused below the wall's foot or past the screen's edge. */
void player_climbing_start_vertical_step(const struct floor_attribute_record *wall)
{
	const void *climbing = NULL;
	int32_t new_z = 0;
	int16_t screen_y = 0;
	bool refused = true;

	current_player->step_accumulator = 0;
	current_player->side_step_accumulator = 0;
	climbing = climb_animation();
	if (current_object->animation != climbing)
	{
		current_object->animation = climbing;
		current_object->animation_frame = 0u;
	}
	current_object->animation_speed = 4;
	current_object->animation_timer = 0;
	new_z = current_object->z + ((current_object->flags & FLAG_BACKWARD) != 0u ? 0x180000 : -0x180000);
	if (current_player->climb_base_z >= new_z)
	{
		screen_y = screen_y_of_height(new_z);
		refused = (current_object->flags & FLAG_BACKWARD) != 0u ? screen_y >= 208 : screen_y <= 16;
	}
	if (refused)
	{
		current_object->animation_speed = -1;
		current_player->step_accumulator = 0;
	}
	player_climbing_animate_vertical_step(wall);
}

/* A step up or down as it goes: faster with a faster trackball (much slower with fast_climb), each frame
   of its animation moving the player 2 up or down along the wall's slant. */
void player_climbing_animate_vertical_step(const struct floor_attribute_record *wall)
{
	int16_t climb_speed = 0;
	int32_t z_step = 0, rise = 0;

	if (current_object->animation_speed < 0)
	{
		player_climbing_update_position(wall);
		return;
	}
	climb_speed = current_object->speed_y_int;
	if (climb_speed < 0)
		climb_speed = -climb_speed;
	if (climb_speed > 3)
		climb_speed = 3;
	current_object->animation_speed = current_player->fast_climb != 0u ? (4 - climb_speed) * 4 : 4 - climb_speed;
	animate();
	if (current_object->animation_speed != current_object->animation_timer)
	{
		player_climbing_update_position(wall);
		return;
	}
	if (current_object->animation_frame == 6u || current_object->animation_frame == 0u)
		current_object->animation_speed = -1;
	current_player->previous_z = current_object->z;
	z_step = (current_object->flags & FLAG_BACKWARD) != 0u ? 2 : -2;
	current_object->z_int += z_step;
	current_player->saved_climb_remaining = current_player->climb_remaining;
	current_player->climb_remaining += z_step;
	current_player->saved_screen_x = current_player->screen_x;
	rise = wall->x_per_rise * z_step;
	current_player->screen_x += wall->axis == 0u ? -rise : rise;
	current_object->projected_x = current_player->screen_x_int;
	current_player->saved_screen_y = current_object->projected_y;
	current_object->projected_y += rise >> 1;
	player_climbing_update_position(wall);
}

/* The end of a climbing frame: at the top, the pull-up; at the foot, standing again. Else the player is
   placed from its screen position (with the waterfall's priority and splash on such a block) and drawn. */
void player_climbing_update_position(const struct floor_attribute_record *wall)
{
	uint32_t world_x = 0, world_y = 0;

	if (current_player->climb_remaining <= 0)
	{
		start_animation(climb_over_animation(), 3, 0xFFu);
		current_object->anchor_x = current_object->projected_x;
		current_object->anchor_y = current_object->projected_y_int;
		current_player->substate++;
		player_climbing_pull_up(wall);
		return;
	}
	if (wall->height <= current_player->climb_remaining)
	{
		if (wall->axis == 0u)
			current_object->x_int -= 2;
		else
			current_object->y_int -= 2;
		set_state(PLAYER_STANDING);
		current_player->free_turn_timer = 3u;
		current_object->flags &= ~FLAG_BACKWARD;
	}
	update_screen_position();
	world_x = current_player->screen_x;
	world_y = current_object->projected_y * 2u;
	unproject_point(&world_x, &world_y);
	current_object->x = world_x;
	current_object->y = world_y;
	add_player_to_lists();
	if (floor_block_at_offset(current_object->floor_block)->type_index != BLOCK_CLIMB_SPLASH)
	{
		queue_unless_hidden();
		return;
	}
	/* the sprite's priority by height, and the splash zone */
	current_object->sprite_palette &= 0x1FFFu;
	current_object->sprite_palette |= 0x8000u;
	if (current_object->z_int >= 1207)
	{
		current_object->sprite_palette &= 0x1FFFu;
		current_object->sprite_palette |= 0x4000u;
	}
	current_player->splash_zone = 0u;
	if (current_object->z_int >= 1223 && current_object->z_int <= 1257)
	{
		current_player->splash_zone = 0xFFu;
		if (current_player->was_in_splash_zone == 0u)
			spawn_climb_zone_effect();
	}
	current_player->was_in_splash_zone = current_player->splash_zone;
	queue_unless_hidden();
}

/* Pulling up over the top: at the end of the animation the player stands on the top, past the edge. */
void player_climbing_pull_up(const struct floor_attribute_record *wall)
{
	game->pull_up_done = animate_around_anchor() ? 0xFFu : 0u;
	update_screen_position();
	if (game->pull_up_done == 0u)
	{
		add_player_to_lists();
		queue_unless_hidden();
		return;
	}
	current_object->z_int = wall->top_z;
	current_object->z_fraction = 0u;
	current_object->floor_z = current_object->z;
	current_object->flags &= ~FLAG_BACKWARD;
	set_state(PLAYER_STANDING);
	current_player->free_turn_timer = 3u;
	stop_moving();
	current_player->animation_speed = 0;
	if (wall->axis == 0u)
	{
		current_object->x = floor_block_at_offset(current_object->floor_block)->x_max;
		current_object->x_int += 10;
	}
	else
	{
		current_object->y = floor_block_at_offset(current_object->floor_block)->y_min;
		current_object->y_int -= 10;
	}
	current_player->target_heading = wall->axis != 0u ? 0x380u : 0x80u;
	turn_player();
	add_player_to_lists();
	queue_unless_hidden();
}

/* Not playing: out of the game. Unless joining is closed, a start with credits brings the player in and
   erases the seat's HUD message. */
void player_state_not_playing(void)
{
	video_text_place text_position = {0};
	const uint8_t *text = NULL;
	const uint16_t *positions = NULL;

	current_object->flags |= FLAG_OUT_OF_PLAY;
	current_player->in_game = 0;
	current_object->health = 0;
	current_player->enter_on_respawn = 0u;
	game->player_statuses[current_object->player] = STATUS_OUT;
	if (game->joining_closed != 0u || try_join() == 0u)
		return;
	current_object->handler = player_join;
	current_player->substate = 0u;
	current_player->is_joining = 0xFFu;
	current_player->in_game = 1;
	current_player->rings = 0u;
	current_player->stages_reached = 1u;
	text = hud_message_blank_text_data;
	positions = (game->cabinet_config & 1u) != 0u ? hud_text_positions_3p : hud_text_positions_2p;
	text_position = video_text_named(positions[current_object->player]);
	erase_text_lines(&text, &text_position);
}

/* A skid's slowing down a frame: an eighth of the speed, a thirty-second on a slippery floor. */
static int32_t skid_slowdown_of(int32_t speed)
{
	int32_t slowdown = speed >> 3;

	if (current_object->floor_type == FLOOR_SLIPPERY)
		slowdown >>= 2;
	return slowdown;
}

/* Phases of the skid. */
enum
{
	SKID_START = 0,
	SKID_SLOW_DOWN = 1,
	SKID_TURN = 2,
	SKID_START_AGAIN = 3,
};

/* Skidding, the trackball locked; the jump button turns it into a jump at once. It slows down with the
   skid's animation and then turns into walking. */
void player_animate_skidding(uint16_t health_limit)
{
	const uint16_t *animations = NULL;

	current_player->control_lock = 0xFFu;
	start_jump_if_pressed();
	if (current_player->state == PLAYER_JUMPING)
	{
		current_player->control_lock = 0u;
		current_player->free_turn_timer = 3u;
		current_player->animation_speed = 0;
		player_animate(health_limit);
		return;
	}
	switch (current_player->substate)
	{
	case SKID_START:
	case SKID_START_AGAIN:
		/* the skid's animation faces the other way */
		animations = character_table(sonic_skid_animations_data, ray_skid_animations_data, mighty_skid_animations_data);
		start_animation(facing_animation(animations, (current_player->facing + 8u) & 0xFu), 3, 0u);
		current_player->skid_dust_timer = 0;
		current_player->skid_speed_slowdown = skid_slowdown_of(current_object->speed);
		current_player->skid_slowdown = skid_slowdown_of(current_player->ground_speed);
		play_sound(SOUND_SKID);
		current_player->substate++;
		/* fall through */
	case SKID_SLOW_DOWN:
		player_animate_skidding_slow_down();
		return;
	case SKID_TURN:
		animate_flagged_steps();
		if (current_object->animation_frame == 0u)
		{
			current_player->control_lock = 0u;
			current_player->free_turn_timer = 3u;
			current_player->state = PLAYER_WALKING;
		}
		queue_player_at_base();
		return;
	}
}

/* The skid's slowing down: a dust puff every 4 frames, the animation up to its step 2, until the player
   stops. */
void player_animate_skidding_slow_down(void)
{
	int32_t old_speed = 0;

	if (current_player->skid_dust_timer-- <= 1)
	{
		current_player->skid_dust_timer = 4;
		if (current_object->floor_type != FLOOR_SLIPPERY && (current_player->flags & PLAYER_FLAG_CUT_AT_FLOOR) == 0u)
			spawn_skid_dust();
	}
	if (current_object->animation_speed >= 0)
	{
		animate_flagged_steps();
		if ((int8_t)current_object->animation_frame >= 2)
			current_object->animation_speed = -1;
	}
	current_player->ground_speed -= current_player->skid_slowdown;
	old_speed = current_object->speed;
	current_object->speed -= current_player->skid_speed_slowdown;
	if (old_speed <= current_player->skid_speed_slowdown)
	{
		current_object->speed = 0;
		current_player->ground_speed = 0;
		current_object->animation_speed = 3;
		current_player->substate++;
	}
	queue_player_at_base();
}

/* Game over: the ranking's initials, then out of the game. */
void player_state_game_over(void)
{
	if (current_player->state_timer <= 0)
	{
		current_player->state_timer++;
		start_ranking_entry();
		game->player_statuses[current_object->player] = STATUS_RANKING;
	}
	enter_ranking_initials();
	if (current_player->game_over_done != 0u)
	{
		current_player->state = PLAYER_OUT_OF_GAME;
		current_player->continue_frames = 0;
		current_player->continue_seconds = 0;
		current_player->state_timer = 0;
	}
}

/* The character's one-off animation for 65 frames, then standing. */
void player_state_short_animation(void)
{
	if (current_player->substate == 0u)
	{
		current_player->substate++;
		start_animation(character_table(sonic_short_animation_data, ray_short_animation_data, mighty_short_animation_data), 5, 0u);
		current_player->state_timer = 65;
		restore_normal_palette();
	}
	if (current_object->animation_frame < 0x80u && animate().at_last_step)
		current_object->animation_frame = 0xFFu;
	if (current_player->state_timer-- <= 1)
	{
		current_player->grey_screen_request = 0u;
		set_state(PLAYER_STANDING);
	}
	project_object();
	queue_sprite_at_base();
}

/* Unused: another state with nothing to do. */
void player_state_inactive_unused(void)
{
}

/* A hop (off a spring floor, or let go by a holder): up, the running animation, gravity, until it lands
   and walks. */
void player_animate_hopping(void)
{
	if (current_player->substate == 0u)
	{
		current_player->substate++;
		current_object->speed_z = -0x80000;
		if (current_object->floor_type == FLOOR_SPRING)
			current_object->speed_z_int = hop_speeds_by_speed[(uint16_t)current_object->speed_int >> 8];
		restore_normal_palette();
		current_object->flags &= ~FLAG_ATTACKING;
		restart_animation(1, 0xFFu);
	}
	bounce_off_wall_in_air();
	current_player->jump_delay = 2;
	set_animation_for_facing(character_table(sonic_running_animations_data, ray_running_animations_data, mighty_running_animations_data));
	animate_flagged_steps();
	current_object->speed_z += 0x6000;
	current_object->z += current_object->speed_z;
	if (current_object->floor_z <= current_object->z)
	{
		set_state(PLAYER_WALKING);
		current_object->z = current_object->floor_z;
		current_player->jump_delay = 0;
		current_object->flags &= ~(FLAG_HOLD_HEADING | FLAG_BOX_BUSY | FLAG_CANNOT_BE_HELD);
	}
	if ((current_object->flags & FLAG_HIDDEN) != 0u)
		return;
	queue_at_floor_or_last_floor();
}

/* The start of dying: the character's dying frame at its place on screen, kept away from the corners. */
static void start_dying(void)
{
	current_player->screen_x_int = current_object->screen_x;
	current_player->screen_x_fraction = 0u;
	if (current_player->screen_x_int < 32)
		current_player->screen_x_int = 32;
	if (current_player->screen_x_int > 256)
		current_player->screen_x_int = 256;
	current_object->projected_y_int = current_object->screen_y;
	if (current_object->projected_y_int > 224)
	{
		current_object->projected_y_int = 224;
		if (current_player->screen_x_int < 120)
			current_player->screen_x_int = 120;
		if (current_player->screen_x_int > 200)
			current_player->screen_x_int = 200;
	}
	current_object->projected_y_fraction = 0;
	current_object->direction = 0u;
	current_object->speed_y = -0x10000;
	current_player->state_timer = 64;
	current_object->speed_x = 0x60000;    /* the sway's width */
	current_object->sprite_flags &= ~SPRITE_FLIP_X;
	current_object->player_view.sway_turn = 7u;
	if (current_player->screen_x_int < 160)
	{
		current_object->sprite_flags |= SPRITE_FLIP_X;
		current_object->player_view.sway_turn = -current_object->player_view.sway_turn;
	}
	if (current_object->kind == CHARACTER_SONIC)
		current_object->sprite_frame = 0x1B50u;
	else
		current_object->sprite_frame = current_object->kind == CHARACTER_RAY ? 0x5270u : 0x36B8u;
	restore_normal_palette();
	current_object->sprite_palette &= 0x9FFFu;
	current_object->flags |= FLAG_OUT_OF_PLAY;
	game->player_statuses[current_object->player] = STATUS_LAST_HEALTH;
}

/* Dying: the character flies up off the screen, swaying, faster after 64 frames, blinking; then the
   continue countdown. */
void player_state_dying(void)
{
	uint16_t sway_width = 0;

	if (current_player->substate == 0u)
	{
		current_player->substate = 1u;
		start_dying();
	}
	if (current_player->state_timer-- <= 1)
	{
		current_player->state_timer = 0;
		current_object->speed_x += 0x8000;
	}
	sway_width = current_object->speed_x_int;
	current_object->direction += current_object->player_view.sway_turn;
	current_player->screen_x += sine_table[current_object->direction & 0x3FFu] * sway_width;
	current_object->screen_x = current_player->screen_x_int;
	if (current_player->state_timer <= 0)
		current_object->speed_y -= 0x3000;
	current_object->projected_y += current_object->speed_y;
	current_object->screen_y = current_object->projected_y_int;
	if (current_object->screen_y <= -40)
	{
		game->player_statuses[current_object->player] = STATUS_PLAYING;
		current_player->previous_z &= ~0xFF;
		current_player->in_game = 0;
		current_player->continue_seconds = 9;
		current_player->continue_frames = 0;
		current_player->state = PLAYER_CONTINUE;
	}
	current_player->invulnerable_timer = 60;
	toggle_hidden();
	if ((current_object->flags & FLAG_HIDDEN) != 0u)
		return;
	queue_sprite_at_depth(224u);
}

/* Phases of being launched. */
enum
{
	LAUNCH_FORWARD = 0,
	LAUNCH_BACK = 1,
	LAUNCH_FLY = 2,
	LAUNCH_FLY_TOO = 3,
	LAUNCH_LAND = 4,
	LAUNCH_BACK_AGAIN = 5,
};

/* Launched by a bumper or a floor: off in one direction, flying until it lands, then walking. */
void player_state_launched(void)
{
	switch (current_player->substate)
	{
	case LAUNCH_FORWARD:
		player_launch_along_x();
		break;
	case LAUNCH_BACK:
	case LAUNCH_BACK_AGAIN:
		player_launch_along_y();
		break;
	case LAUNCH_FLY:
	case LAUNCH_FLY_TOO:
		player_launched_fly();
		break;
	case LAUNCH_LAND:
		player_launched_land();
		break;
	}
	animate_flagged_steps();
	project_with_low_anchor();
	keep_player_on_screen(0u);
	add_player_to_lists();
	queue_at_floor_or_last_floor();
}

/* Launched towards direction 0x200. */
void player_launch_along_y(void)
{
	current_object->direction = 0x200u;
	player_launch();
}

/* Launched towards direction 0x100. */
void player_launch_along_x(void)
{
	current_object->direction = 0x100u;
	current_player->substate = LAUNCH_BACK;    /* player_launch goes on from here to the flight */
	player_launch();
}

/* Launches the player along its direction, in the attack jump's animation, and on to the flight. */
void player_launch(void)
{
	const struct flagged_step *first_step = NULL;

	face_movement_direction();
	current_object->speed_z = -0x100000;
	current_object->speed = 0x5000000;
	set_speed_from_direction();
	first_step = attack_jump_first_step();
	show_flagged_step(first_step);
	start_animation(first_step + 1, 3, 0u);
	use_normal_look();
	current_player->control_lock = 0u;
	current_object->flags |= FLAG_NO_EDGE_PUSH;
	current_player->substate++;
	player_launched_fly();
}

/* The launch's flight: turned back at the screen's right edge, gravity, until it lands on a floor block
   and keeps half its speed. */
void player_launched_fly(void)
{
	if (current_object->screen_x >= 288)
	{
		current_object->speed_x = -current_object->speed_x;
		current_object->speed_y = -current_object->speed_y;
		current_object->speed_z = -current_object->speed_z;
	}
	current_object->speed_z += 0xA000;
	current_object->z += current_object->speed_z;
	current_player->previous_x = current_object->x;
	current_object->x += current_object->speed_x;
	current_player->previous_y = current_object->y;
	current_object->y += current_object->speed_y;
	find_floor();
	/* bug kept: only the low half of floor_block is tested */
	if ((int16_t)current_object->floor_block >= 0 && current_object->floor_z_int <= current_object->z_int)
	{
		current_player->substate++;
		current_object->z = current_object->floor_z;
		current_object->speed_x >>= 1;
		current_object->speed_y >>= 1;
		current_object->speed_z = -(current_object->speed_z >> 1);
	}
}

/* The launch's end: walking, stopped. */
void player_launched_land(void)
{
	current_object->speed_z = 0;
	set_state(PLAYER_WALKING);
	current_object->flags &= ~FLAG_NO_EDGE_PUSH;
	stop_moving();
	current_player->animation_speed = 0;
}

/* The hurt player's palette flashes, unless hurt_flash_period is negative. */
static void flash_while_hurt(void)
{
	if ((int8_t)current_object->player_view.hurt_flash_period >= 0)
		flash_hurt_palette();
}

/* The player on the floor under it, projected, kept on screen and on the lists. */
static void put_player_down(void)
{
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
	keep_player_on_screen(0u);
	add_player_to_lists();
}

/* 4 health off a hurt player, not below 0. */
static void lose_health_for_hit(void)
{
	current_object->health = current_object->health > 4 ? current_object->health - 4 : 0;
}

/* Shows the step animation_frame of a hurt animation: the steps follow the animation's first word. */
static void show_hurt_step(void)
{
	show_flagged_step(record_at(current_object->animation, 2u + current_object->animation_frame * 4u));
}

/* A player with no health left dies instead of being hurt: true when it does. */
static bool dies_of_hit(uint16_t health_limit)
{
	if (current_object->health != 0)
		return false;
	set_state(PLAYER_DYING);
	player_dispatch_state_again(health_limit);
	return true;
}

/* Lying on the floor, state_timer frames, then up into a hop. */
static void lie_hurt(void)
{
	if (current_player->state_timer-- <= 1)
	{
		current_player->substate++;
		current_object->speed_z = -0x40000;
		if (current_object->floor_type == FLOOR_SLOW)
			current_object->speed_z >>= 1;
		current_object->animation_timer = 0;
		current_object->animation_speed = 3;
		current_object->speed_x = 0;
		current_object->speed_y = 0;
	}
	flash_while_hurt();
	find_floor();
	project_object();
	keep_player_on_screen(0u);
	add_player_to_lists();
	queue_sprite_at_base();
}

/* The hop from lying to standing; it can end in a pit (but not in stage 8's scripted part). */
static void hop_up_hurt(uint16_t health_limit)
{
	uint32_t from_floor = health_limit;

	current_object->speed_z += current_object->floor_type == FLOOR_SLOW ? 0x1800 : 0x6000;
	current_player->previous_z = current_object->z;
	current_object->z += current_object->speed_z;
	current_player->previous_x = current_object->x;
	current_player->previous_y = current_object->y;
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	if (current_object->floor_z_int <= current_object->z_int)
	{
		player_hurt_land_after_hop();
		return;
	}
	if (current_object->animation_speed >= 0)
	{
		animate_flagged_steps();
		if (current_object->animation_frame == 5u)
			current_object->animation_speed = -1;
	}
	flash_while_hurt();
	find_floor_handing_back(NULL, &from_floor);
	if (game->current_game_mode != GAME_MODE_STAGE_08_SCRIPT)
	{
		check_fall_into_pit();
		if (current_player->state == PLAYER_FALLING_INTO_PIT)
		{
			current_object->animation_frame = 0xFFu;
			player_dispatch_state_again(from_floor);
			return;
		}
	}
	project_object();
	keep_player_on_screen(0u);
	add_player_to_lists();
	queue_sprite_at_floor();
}

/* Waiting to get up: the time runs out, or the button or the trackball cut it short. */
static void wait_hurt(void)
{
	if (current_player->state_timer-- > 1)
	{
		start_jump_if_pressed();
		if (current_player->state != PLAYER_JUMPING)
		{
			read_player_trackball();
			if ((current_player->trackball_x | current_player->trackball_y) != 0)
				current_player->state = PLAYER_WALKING;
		}
	}
	else
		current_player->state = PLAYER_WALKING;
	if (current_player->state == PLAYER_WALKING || current_player->state == PLAYER_JUMPING)
	{
		current_object->flags &= ~FLAG_TOUCHED;
		current_player->substate = 0u;
		current_object->speed = 0;
		current_player->animation_speed = 0;
	}
	update_player_blink();
	put_player_down();
	if ((current_object->flags & FLAG_HIDDEN) != 0u)
		return;
	queue_sprite_at_base();
}

/* An electric shock: 4 health off, thrown back from what gave it, in the shocked animation. */
static void start_shock(void)
{
	const struct object *toucher = NULL;

	lose_health_for_hit();
	current_player->invulnerable_timer = 600;
	current_object->flags &= ~(FLAG_HOLD_HEADING | FLAG_ATTACKING);
	current_player->control_lock = 0u;
	current_player->mishap_flag = 0xFFu;
	current_player->substate++;
	current_player->state_timer = 4;
	current_object->speed_z = -0x80000;
	toucher = object_or_first(current_object->touched_by);
	if (toucher->kind != CONTACT_ELECTRIC_POLE)
	{
		switch (toucher->spawn_arg_2_high)
		{
		case 0:
		case 4:
			current_object->speed_x = 0;
			current_object->speed_y = -0x40000;
			current_object->direction = 0x200u;
			break;
		case 1:
			current_object->speed_x = 0;
			current_object->speed_y = 0x40000;
			current_object->direction = 0u;
			break;
		case 2:
			current_object->speed_x = 0x40000;
			current_object->speed_y = 0;
			current_object->direction = 0x300u;
			break;
		case 3:
			current_object->speed_x = -0x40000;
			current_object->speed_y = 0;
			current_object->direction = 0x100u;
			break;
		}
	}
	else
	{
		current_object->speed_x = 0;
		current_object->speed_y = 0;
		current_object->direction = 0x300u;
	}
	face_movement_direction();
	set_animation_for_facing(character_table(sonic_shocked_animations_data, ray_shocked_animations_data, mighty_shocked_animations_data));
	restart_animation(2, 0u);
	play_sound(SOUND_SHOCK);
	play_character_voice(&voice_cry);
}

/* The phases of being hurt. */
enum
{
	HURT_HIT = 0,
	HURT_UNHARMED = 1,    /* knocked back without losing health */
	HURT_FLY = 2,
	HURT_LIE = 3,
	HURT_HOP_UP = 4,
	HURT_GET_UP = 5,
	HURT_WAIT = 6,
	HURT_SHOCK = 7,
	HURT_SHOCKED = 8,
	HURT_HIT_AGAIN = 9,
};

/* The shock's flashing frames, then on to flying back. */
static void shake_from_shock(void)
{
	if (animate_flagged_steps().at_last_step && current_player->state_timer-- <= 1)
	{
		current_player->substate = HURT_FLY;
		restore_normal_palette();
		player_hurt_set_animation();
		return;
	}
	current_object->sprite_palette = shocked_palettes[current_object->kind].palettes[current_object->animation_frame];
	update_screen_position();
	keep_player_on_screen(0u);
	add_player_to_lists();
	queue_sprite_at_base();
}

/* Hurt: hit (or shocked), knocked back, lying, hopping up and getting up. */
void player_state_hurt(uint32_t health_limit)
{
	if (current_player->hurt_contact_delay-- <= 1)
	{
		current_player->hurt_contact_delay = 0;
		check_zone_contact();
		health_limit = check_player_contacts(health_limit);
		if (current_player->state == PLAYER_SWEPT_AWAY)
		{
			player_dispatch_state_again(health_limit);
			return;
		}
	}
	push_player_out_of_wall();
	current_player->state = PLAYER_HURT;
	switch (current_player->substate)
	{
	case HURT_HIT:
	case HURT_HIT_AGAIN:
		if (dies_of_hit(health_limit))
			return;
		if (game->stage != 5u)
			lose_health_for_hit();
		current_player->invulnerable_timer = 600;
		current_object->flags &= ~FLAG_UNHARMED;
		player_hurt_knockback();
		return;
	case HURT_UNHARMED:
		current_object->flags |= FLAG_UNHARMED;
		player_hurt_knockback();
		return;
	case HURT_FLY:
		player_hurt_fly();
		return;
	case HURT_LIE:
		lie_hurt();
		return;
	case HURT_HOP_UP:
		hop_up_hurt(health_limit);
		return;
	case HURT_GET_UP:
		player_hurt_get_up();
		return;
	case HURT_WAIT:
		wait_hurt();
		return;
	case HURT_SHOCK:
		if (dies_of_hit(health_limit))
			return;
		start_shock();
		/* fall through */
	case HURT_SHOCKED:
		shake_from_shock();
		return;
	}
}

/* Thrown back by what hit the player (not pushed by some), up into the air. */
void player_hurt_knockback(void)
{
	const struct object *toucher = NULL;
	int32_t push = 0, push_x = 0, push_y = 0;

	current_object->flags &= ~(FLAG_TOUCHED | FLAG_ATTACKING | FLAG_HOLD_HEADING);
	current_player->control_lock = 0u;
	current_player->mishap_flag = 0xFFu;
	current_player->hurt_contact_delay = 10;
	current_player->substate = HURT_FLY;
	current_object->speed_z = -0x80000;
	if (current_object->floor_type == FLOOR_SLOW)
		current_object->speed_z >>= 1;
	toucher = object_or_first(current_object->touched_by);
	if (toucher->kind != CONTACT_HURT_IN_PLACE)
	{
		push = current_object->floor_type == FLOOR_SLOW ? 0x20000 : 0x40000;
		current_object->direction = toucher->direction;
		current_object->speed = push << 8;
		switch (current_object->direction)
		{
		case 0:
			push_y = -push;
			break;
		case 0x200:
			push_y = push;
			break;
		case 0x100:
			push_x = push;
			break;
		default:
			push_x = -push;
			break;
		}
	}
	current_object->speed_x = push_x;
	current_object->speed_y = push_y;
	face_movement_direction();
	play_sound(SOUND_HIT);
	play_character_voice(&voice_hurt);
	player_hurt_set_animation();
}

/* The hurt animation from its first step, the hurt flash every 3 frames (none when unharmed), then the
   flight. */
void player_hurt_set_animation(void)
{
	set_animation_for_facing(character_table(sonic_hurt_animations_data, ray_hurt_animations_data, mighty_hurt_animations_data));
	current_object->animation_frame = 0u;
	show_hurt_step();
	current_object->player_view.hurt_flash_period = 3u;
	if ((current_object->flags & FLAG_UNHARMED) != 0u)
		current_object->player_view.hurt_flash_period = 0xFFu;
	current_object->player_view.hurt_flash_timer = 3u;
	current_object->player_view.hurt_flash_on = 0u;
	player_hurt_fly();
}

/* Flying back from a hit (slower on a slowing floor, except from a geyser); it can drop into a pit, and a
   floor too far above sends it back. */
void player_hurt_fly(void)
{
	int32_t gravity = 0x6000;

	if (current_object->floor_type == FLOOR_SLOW && object_or_first(current_object->touched_by)->kind != CONTACT_GEYSER)
		gravity >>= 2;
	current_object->speed_z += gravity;
	current_player->previous_z = current_object->z;
	current_object->z += current_object->speed_z;
	current_player->previous_x = current_object->x;
	current_player->previous_y = current_object->y;
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	find_floor();
	check_fall_into_pit();
	if (current_player->state == PLAYER_FALLING_INTO_PIT)
	{
		current_object->animation_frame = 0xFFu;
		player_dispatch_state_again(0u);    /* the fall takes nothing */
		return;
	}
	if ((int16_t)(current_object->z_int - current_object->floor_z_int) >= 8)
	{
		current_object->x = current_player->previous_x;
		current_object->y = current_player->previous_y;
		current_object->floor_block = current_object->previous_floor_block;
		current_object->floor_z = current_object->previous_floor_z;
	}
	if (current_object->floor_z_int <= current_object->z_int)
	{
		current_player->substate++;
		current_player->state_timer = 2;
		current_object->z = current_object->floor_z;
		play_sound(SOUND_LANDING);
		current_object->animation_frame++;
		show_hurt_step();
	}
	else if (current_object->animation_frame == 0u && current_object->speed_z_int >= 0)
	{
		current_object->animation_frame++;
		show_hurt_step();
	}
	add_player_to_lists();
	project_object();
	if (game->current_game_mode != GAME_MODE_STAGE_08_RUSH)
		keep_player_on_screen(0u);
	queue_sprite_at_floor();
}

/* The hop lands: getting up. */
void player_hurt_land_after_hop(void)
{
	current_player->substate++;
	current_object->z = current_object->floor_z;
	current_object->animation_timer = 0;
	player_hurt_get_up();
}

/* Getting up; at the end of the animation the player is invulnerable for a while and blinks (unless the
   hit did it no harm). */
void player_hurt_get_up(void)
{
	current_object->animation_speed = 3;
	if (animate_flagged_steps().at_last_step)
	{
		current_player->substate++;
		current_player->mishap_flag = 0u;
		restore_normal_palette();
		set_floor_sprite_priority();
		current_object->player_view.hurt_flash_timer = 127u;
		current_player->state_timer = 30;
		if ((current_object->flags & FLAG_UNHARMED) == 0u)
		{
			current_player->invulnerable_timer = 120;
			current_object->flags |= FLAG_BLINKING;
		}
		if (current_object->health <= 0)
			set_state(PLAYER_DYING);
	}
	flash_while_hurt();
	put_player_down();
	queue_sprite_at_base();
}

/* The bouncing player's animation goes on a step, up to its step 6. */
static void advance_bounce_frame(void)
{
	if ((int8_t)current_object->animation_frame < 6)
	{
		current_object->animation_frame++;
		current_object->sprite_frame = current_object->animation->frames[current_object->animation_frame];
	}
}

/* The bounce is over: stopped, and facing back the way it came. */
static void turn_back_from_bounce(void)
{
	uint16_t heading = 0;

	current_object->flags &= ~FLAG_TOUCHED;
	current_player->substate = 0u;
	current_object->speed = 0;
	current_player->animation_speed = 0;
	heading = (current_player->target_heading + 0x200u) & 0x3FFu;
	current_player->target_heading = heading;
	current_player->heading = heading;
	current_player->facing_angle = heading;
	set_facing();
}

/* The hit of a wall or an object: the bounce for bounce_direction, up and back. */
static void begin_bounce(void)
{
	const struct player_bounce_record *records = NULL, *bounce = NULL;

	records = character_table(sonic_bounce_records_data, ray_bounce_records_data, mighty_bounce_records_data);
	bounce = &records[current_player->bounce_direction];
	current_object->direction = bounce->direction;
	current_object->sprite_flags &= ~SPRITE_FLIP_X;
	current_object->sprite_flags |= bounce->sprite_flags;
	current_object->animation = record_at(records, bounce->animation_offset);
	face_movement_direction();
	current_object->speed = 0x1000000;
	current_object->speed_z = -0x68000;
	current_player->bounce_speed_z = -0x68000;
	current_player->bounce_step = 0x34000;    /* the animation steps as speed_z passes bounce_speed_z */
	current_player->bounce_speed_z += current_player->bounce_step;
	set_speed_from_direction();
	current_object->sprite_frame = current_object->animation->frames[0];
	current_object->animation_frame = 0u;
	current_object->animation_timer = 3;
	current_object->animation_speed = 3;
	current_player->state_timer = 20;
	play_sound(SOUND_BOUNCE);
	add_player_to_lists();
	queue_sprite_at_floor();
}

/* In the air after the hit, and after the first landing once more at half the speed up. */
static void fly_from_bounce(void)
{
	int32_t rebound = 0;

	current_object->speed_z += current_object->floor_type == FLOOR_SLOW ? 0x2000 : 0x8000;
	current_player->previous_z = current_object->z;
	current_object->z += current_object->speed_z;
	current_player->previous_x = current_object->x;
	current_object->x += current_object->speed_x;
	current_player->previous_y = current_object->y;
	current_object->y += current_object->speed_y;
	find_floor();
	if (current_object->floor_z_int <= current_object->z_int)
	{
		current_player->substate++;
		current_object->z = current_object->floor_z;
		rebound = current_object->speed_z >> 1;
		current_object->speed_z = -rebound;
		current_player->bounce_speed_z = -rebound;
		current_player->bounce_step = rebound * 2 / 3;
		current_player->bounce_speed_z += current_player->bounce_step;
		advance_bounce_frame();
	}
	else if (current_player->bounce_speed_z <= current_object->speed_z)
	{
		current_player->bounce_speed_z += current_player->bounce_step;
		advance_bounce_frame();
	}
	update_player_blink();
	add_to_rider_list();
	project_object();
	keep_player_on_screen(0u);
	if ((current_object->flags & FLAG_HIDDEN) != 0u)
		return;
	queue_sprite_at_floor();
}

/* On the floor after the bounce, up to 20 frames; the button or the trackball end it. */
static void lie_after_bounce(void)
{
	if (current_player->state_timer-- > 1)
	{
		if (current_object->animation_speed < 0)
		{
			start_jump_if_pressed();
			if (current_player->state == PLAYER_JUMPING)
				turn_back_from_bounce();
			else
			{
				read_player_trackball();
				if ((current_player->trackball_x | current_player->trackball_y) != 0)
				{
					current_player->state = PLAYER_WALKING;
					turn_back_from_bounce();
				}
			}
		}
	}
	else
	{
		current_player->state = PLAYER_STANDING;
		turn_back_from_bounce();
	}
	if (current_object->animation_speed >= 0 && animate().at_last_step)
		current_object->animation_speed = -1;
	update_player_blink();
	update_screen_position();
	keep_player_on_screen(0u);
	if ((current_object->flags & FLAG_HIDDEN) != 0u)
		return;
	queue_sprite_at_base();
}

/* Phases of the bounce. */
enum
{
	BOUNCE_START = 0,
	BOUNCE_OUT = 1,
	BOUNCE_AGAIN = 2,
	BOUNCE_LIE = 3,
	BOUNCE_START_AGAIN = 4,
};

/* Bouncing off a wall or an object: back through the air with one rebound, then on the floor. */
void player_state_bouncing(void)
{
	push_player_out_of_wall();
	if ((current_object->flags & FLAG_IN_WALL) != 0u)
		current_player->state = PLAYER_BOUNCING;
	switch (current_player->substate)
	{
	case BOUNCE_START:
	case BOUNCE_START_AGAIN:
		current_player->substate++;
		begin_bounce();
		return;
	case BOUNCE_OUT:
	case BOUNCE_AGAIN:
		fly_from_bounce();
		return;
	case BOUNCE_LIE:
		lie_after_bounce();
		return;
	}
}
