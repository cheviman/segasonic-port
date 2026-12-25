/**
 *    Name:        player/carried_states.c
 *    Description: the player's states while the stage carries or holds them: thrown, carried off, trapped, riding, the final stage, tripped, swept away, climbing an object, pulled, held still, stuck on an object, caught, sinking, knocked off
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* the substates of PLAYER_HURT these states start it at */
enum { HURT_KNOCKED_BACK = 2, HURT_LYING = 3 };

enum { GRAVITY = 0x6000 };    /* added to speed_z each frame */

#define BRIDGE_STOPPED 0x1u    /* the flags of the bridge's plank */

const struct character_voice voice_yell = {
	SOUND_SONIC_CRY, SOUND_RAY_SCREAM, SOUND_MIGHTY_SCREAM
};
const struct character_voice voice_struggle = {
	SOUND_SONIC_STRUGGLE, SOUND_RAY_STRUGGLE, SOUND_MIGHTY_STRUGGLE
};
const struct character_voice voice_climb_step = {
	SOUND_SONIC_ENTRY, SOUND_RAY_ENTRY, SOUND_MIGHTY_ENTRY
};
static const struct character_voice voice_pulled = {
	SOUND_SONIC_CRY, SOUND_RAY_CRY, SOUND_MIGHTY_CRY
};
static const struct character_voice voice_tripped = {
	SOUND_SONIC_OVER_EDGE, SOUND_RAY_OVER_EDGE, SOUND_MIGHTY_OVER_EDGE
};
static const struct character_voice voice_scream = {
	SOUND_SONIC_SCREAM, SOUND_RAY_SCREAM, SOUND_MIGHTY_SCREAM
};
static const struct character_voice voice_skid = {
	SOUND_SONIC_VOICE_48, SOUND_RAY_VOICE_6D, SOUND_MIGHTY_VOICE_49
};
static const struct character_voice voice_dropped = {
	SOUND_SONIC_DROP, SOUND_RAY_DROP, SOUND_MIGHTY_OVER_EDGE
};
static const struct character_voice voice_caught = {
	SOUND_SONIC_TEETER, SOUND_RAY_TEETER, SOUND_MIGHTY_TEETER
};
static const struct character_voice voice_knocked_off = {
	SOUND_SONIC_HURT, SOUND_RAY_HURT, SOUND_MIGHTY_HURT
};

/* Of three values by the player's character */
uint16_t character_value(uint16_t sonic, uint16_t ray, uint16_t mighty)
{
	if (current_object->kind == CHARACTER_SONIC)
		return sonic;
	return current_object->kind == CHARACTER_RAY ? ray : mighty;
}

/* The same for three tables of the program's data */
const void *character_table(const void *sonic, const void *ray, const void *mighty)
{
	if (current_object->kind == CHARACTER_SONIC)
		return sonic;
	return current_object->kind == CHARACTER_RAY ? ray : mighty;
}

/* Plays the voice of the current object's character. */
void play_character_voice(const struct character_voice *voice)
{
	play_sound(character_value(voice->sonic, voice->ray, voice->mighty));
}

/* The animation for the way the player faces, from the table of them; returns that table's entry */
uint16_t set_animation_for_facing(const uint16_t *animations)
{
	const uint16_t offset = animations[current_player->facing];

	current_object->animation = record_at(animations, offset);
	return offset;
}

/* Restarts the animation at 'speed' frames a step; frame 0xFF shows the first step at once */
void restart_animation(int8_t speed, uint8_t frame)
{
	current_object->animation_frame = frame;
	current_object->animation_speed = speed;
	current_object->animation_timer = 0;
}

/* The current object starts an animation at a speed and a frame. */
void start_animation(const void *animation, int8_t speed, uint8_t frame)
{
	current_object->animation = animation;
	restart_animation(speed, frame);
}

/* The character's own colours, not attacking, free to turn */
void use_normal_look(void)
{
	current_object->sprite_palette = current_object->player_view.palette_list->normal_palette;
	current_object->flags &= ~(FLAG_ATTACKING | FLAG_HOLD_HEADING);
}

/* Takes 8 of the player's health: with more than that it comes back (player_respawn), else it is dying.
   True when it is dying. */
bool lose_8_health(void)
{
	if (current_object->health > 8)
	{
		current_object->health -= 8;
		current_object->handler = player_respawn;
		return false;
	}
	current_object->health = 0;
	current_player->state = PLAYER_DYING;
	current_player->substate = 0u;
	return true;
}

/* A frame of free flight, keeping the previous place */
void fly_a_frame(int32_t gravity)
{
	current_player->previous_z = current_object->z;
	current_object->speed_z += gravity;
	current_object->z += current_object->speed_z;
	current_player->previous_x = current_object->x;
	current_player->previous_y = current_object->y;
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
}

/* The character's hurt animation for its facing; its number of frames comes back. */
static uint16_t set_hurt_animation(void)
{
	return set_animation_for_facing(character_table(sonic_hurt_animations_data, ray_hurt_animations_data, mighty_hurt_animations_data));
}

/* The character's running animation for its facing. */
static void set_running_animation(void)
{
	set_animation_for_facing(character_table(sonic_running_animations_data, ray_running_animations_data, mighty_running_animations_data));
}

/* A hurt animation's steps: flags and a sprite frame a step, after its first number */
static const struct flagged_step *hurt_steps(void)
{
	return record_at(current_object->animation, 2u);
}

/* Shows the step animation_frame is at: its flips and its frame */
static void show_hurt_step(void)
{
	const struct flagged_step *step = &hurt_steps()[current_object->animation_frame];

	current_object->sprite_flags &= ~SPRITE_FLIPS;
	current_object->sprite_flags |= step->flags;
	current_object->sprite_frame = step->frame;
}

/* Turns to the hurt animation at step 'frame' */
static void start_hurt_animation(uint8_t frame)
{
	set_hurt_animation();
	current_object->animation_frame = frame;
	show_hurt_step();
}

/* Moves a coordinate towards a target by 1/2^shift of the way */
static void approach(int32_t *coordinate, int32_t target, unsigned shift)
{
	*coordinate += (int32_t)((uint32_t)target - *coordinate) >> shift;
}

/* Speeds up downwards and moves in z */
static void fall(int32_t gravity)
{
	current_object->speed_z += gravity;
	current_object->z += current_object->speed_z;
}

/* The screen y of the height 'z' over or under an object */
static int32_t screen_y_at(const struct object *object, int32_t z)
{
	return ((int32_t)((uint32_t)object->projected_y + z) >> 16) - game->view_y;
}

/* The square of the trackball's speed (the length of its motion), at most 1280 */
uint32_t squared_trackball_speed(void)
{
	const uint32_t x = current_player->trackball_x;
	const uint32_t y = current_player->trackball_y;
	uint32_t speed = square_root(x * x + y * y);

	speed *= speed;
	if ((int32_t)speed > 0x5000000)
		speed = 0x5000000u;
	return speed;
}

/* The speed the player's trackball asks for, the square of its length. */
static void set_speed_from_trackball_length(void)
{
	read_player_trackball();
	current_object->speed = squared_trackball_speed();
}

/* The block of the floor under the player */
static const struct floor_block *current_floor_block(void)
{
	return floor_block_at_offset(current_object->floor_block);
}

/* At a new scene_step the player is hurt again, for free and lying */
static void start_scene_hurt(void)
{
	current_player->scene_step_seen = game->scene_step;
	current_player->state = PLAYER_HURT;
	current_player->substate = HURT_KNOCKED_BACK;
	current_object->player_view.hurt_flash_period = 0xFFu;
	current_object->flags |= FLAG_UNHARMED;
}

/* The yell, and what queueing it left, which goes on as the health limit (bug kept): the sound queue's
   next place; in attract mode with sound, that or the sound's low bits; without sound, 'limit' still. */
static uint32_t play_yell_giving_limit(uint32_t limit)
{
	const uint8_t sound = character_value(voice_yell.sonic, voice_yell.ray, voice_yell.mighty);

	play_sound(sound);
	if (game->game_in_progress != 0u)
		return game->sound_queue_write;
	if (game->setting_advertise_sound == 0u)
		return limit;
	return (attract_sound_mask[sound >> 5] & (1u << (sound & 31u))) != 0u ? game->sound_queue_write : sound & 31u;
}

/* PLAYER_SCENE_THROWN, by scene_step: at each new step 0, 1 or 3 the player is lifted 160 (32 more for Ray, 64
   for Mighty) and falls hurt; at step 2 it is thrown up and back with a cry. Between steps it stands on its
   floor, or stays hurt. Bug kept: the health limit passed to player_state_hurt at a new step is a number of
   the hurt animations' table, or what queueing the cry left. */
void player_state_scene_thrown(uint32_t health_limit)
{
	switch (game->scene_step)
	{
	case 0:
	case 1:
	case 3:
		if (game->scene_step == current_player->scene_step_seen)
		{
			if (current_player->previous_state == PLAYER_HURT)
			{
				player_state_hurt(health_limit);
				return;
			}
			find_floor();
			current_object->z = current_object->floor_z;
			project_object();
			add_to_rider_list();
			player_animate_standing();
			return;
		}
		start_scene_hurt();
		current_object->z_int -= 160;
		current_object->z_int -= current_object->kind << 5;
		current_object->speed_z = 0;
		current_object->speed_x = 0;
		current_object->speed_y = 0;
		health_limit = set_hurt_animation();
		current_object->animation_frame = 0u;
		show_hurt_step();
		player_state_hurt(health_limit);
		return;
	case 2:
		if (game->scene_step == current_player->scene_step_seen)
		{
			player_state_hurt(health_limit);
			return;
		}
		start_scene_hurt();
		current_object->speed_z = -0xE0000;
		current_object->speed_x = 0;
		current_object->speed_y = 0x80000;
		current_object->direction = 512u;
		face_movement_direction();
		health_limit = set_hurt_animation();
		current_object->animation_frame = 0u;
		show_hurt_step();
		player_state_hurt(play_yell_giving_limit(health_limit));
		return;
	}
}

/* player_state_carried_off's sequence_step */
enum
{
	CARRIED_START = 0,
	CARRIED_ON_FLOOR,
	CARRIED_PULLED_DOWN,
	CARRIED_LAND,
	CARRIED_WAIT_FOR_SEESAW,
	CARRIED_LAUNCHED,
	CARRIED_FLY_TO_CARRIER,
	CARRIED_RESTART
};

/* Falls off the edge toward scene_object */
static void carried_off_pulled_down(void)
{
	if (current_object->animation_speed >= 0 && animate_and_move() != 0u)
		current_object->animation_speed = -1;
	if (current_object->z_int < 2496 && game->scene_object != NULL)
	{
		const struct object *target = game->scene_object;

		approach(&current_object->x, target->x, 4);
		approach(&current_object->y, target->y + ((uint32_t)current_object->player << 21), 4);
		approach(&current_object->z, target->z, 3);
	}
	else
		current_object->z += 0x40000;
	if (current_object->z_int >= 2512)
		current_player->sequence_step++;
	find_floor();
	project_object();
	queue_sprite();
}

/* Flies up off the screen */
static void carried_off_launched(void)
{
	current_object->z -= 0xC0000;
	animate();
	project_object();
	if (current_object->screen_y < 0)
		current_player->sequence_step++;
	queue_sprite();
}

/* Lies or stands on its floor until the seesaw launches it, which flies it at once */
static void carried_off_wait_for_seesaw(uint32_t health_limit)
{
	if (current_player->previous_state == PLAYER_HURT)
	{
		current_player->state = PLAYER_HURT;
		player_state_hurt(health_limit);
		return;
	}
	game->burning_boulder_released = 0xFFu;
	find_floor();
	current_object->z = current_object->floor_z;
	current_object->z_fraction -= 0x10u;
	project_object();
	health_limit = (uint16_t)current_object->sprite_offset_y;
	check_player_stalled();
	if (current_player->state == PLAYER_HURT)
	{
		player_state_hurt(health_limit);
		return;
	}
	if (game->seesaw_launched == 0u)
	{
		player_animate_standing();
		return;
	}
	current_player->sequence_step++;
	start_animation(character_table(sonic_seesaw_launch_animation_data, ray_seesaw_launch_animation_data, mighty_seesaw_launch_animation_data), 3, 0xFFu);
	play_character_voice(&voice_yell);
	carried_off_launched();
}

/* Flies to its carrier and is trapped there */
static void carried_off_fly_to_carrier(void)
{
	const struct object *carrier = game->player_carriers[current_object->player];

	approach(&current_object->x, carrier->x, 4);
	approach(&current_object->y, carrier->y, 4);
	approach(&current_object->z, carrier->z, 3);
	animate();
	project_object();
	if (current_object->z_int <= 1328)
	{
		current_player->state = PLAYER_TRAPPED;
		current_player->substate = 0u;
	}
	queue_sprite();
}

/* PLAYER_CARRIED_OFF (stage 8): runs on as previous_state while it has a floor; off the edge it falls, pulled
   toward scene_object, and lands hurt. Lying, it sets burning_boulder_released and waits until the seesaw
   throws it up off the screen; it flies to its carrier and is trapped there. */
void player_state_carried_off(uint32_t health_limit)
{
	switch (current_player->sequence_step)
	{
	case CARRIED_START:
	case CARRIED_RESTART:
		current_player->sequence_step++;
		current_object->speed_z = 0;
		current_object->speed = 0x5000000;
		use_normal_look();
		current_player->path_request = 47u;
		current_object->flags &= ~FLAG_TOUCHED;
		current_object->flags &= ~FLAG_IN_ZONE;
		current_player->control_lock = 0u;
		current_player->invulnerable_timer = 0;
		current_player->previous_state = PLAYER_RUNNING;
		current_object->z = current_object->floor_z;
		/* fall through */
	case CARRIED_ON_FLOOR:
		if (current_object->floor_block_high >= 0)
		{
			current_player->state = current_player->previous_state;
			player_move(health_limit);
			return;
		}
		current_player->sequence_step++;
		start_animation(character_table(sonic_near_edge_fall_animation_data, ray_near_edge_fall_animation_data, mighty_near_edge_fall_animation_data), 3, 0xFFu);
		play_character_voice(&voice_yell);
		/* fall through */
	case CARRIED_PULLED_DOWN:
		carried_off_pulled_down();
		return;
	case CARRIED_LAND:
		current_player->sequence_step++;
		current_player->state = PLAYER_HURT;
		current_player->previous_state = PLAYER_HURT;
		current_player->substate = HURT_LYING;
		current_object->player_view.hurt_flash_period = 0xFFu;
		current_object->flags |= FLAG_UNHARMED;
		current_object->flags &= ~FLAG_TOUCHED;
		current_object->flags &= ~FLAG_IN_ZONE;
		current_player->state_timer = 2;
		current_object->z = current_object->floor_z;
		current_object->speed_x = 0;
		current_object->speed_y = 0;
		current_player->path_request = 0u;
		current_player->path = 0u;
		start_hurt_animation(2u);
		/* bug kept: the step's number is the health limit */
		health_limit = current_object->animation_frame;
		/* fall through */
	case CARRIED_WAIT_FOR_SEESAW:
		carried_off_wait_for_seesaw(health_limit);
		return;
	case CARRIED_LAUNCHED:
		carried_off_launched();
		return;
	case CARRIED_FLY_TO_CARRIER:
		carried_off_fly_to_carrier();
		return;
	}
}

/* player_state_trapped's substate */
enum
{
	TRAPPED_START = 0,
	TRAPPED_CAUGHT,
	TRAPPED_STRUGGLE,
	TRAPPED_JUMP_OUT,
	TRAPPED_JUMP_OUT_2,
	TRAPPED_STAND,
	TRAPPED_RESTART
};

/* The flash and then the trap around the player, with its sound */
static void spawn_trap(void)
{
	struct object *flash = NULL, *trap = NULL;

	flash = allocate_object();
	if (flash == NULL)
		return;
	flash->sprite_flags = 0x1000u;
	flash->sprite_frame = 0xB4F0u;
	flash->sprite_palette = 0xD10u;
	flash->flags = 0u;
	flash->sprite_offset_x = 0;
	flash->sprite_offset_y = 0;
	flash->handler = trap_flash_start;
	flash->x = current_object->x;
	flash->y = current_object->y;
	flash->z = current_object->z;
	flash->animation_speed = 8;
	trap = allocate_object();
	if (trap == NULL)
		return;
	trap->sprite_flags = 0x1000u;
	trap->sprite_frame = 0xB4F8u;
	trap->sprite_palette = 0xD20u;
	trap->flags = 0u;
	trap->sprite_offset_x = 0;
	trap->sprite_offset_y = 2;
	trap->trap.player_block = current_object->player_view.block;
	trap->x = current_object->x;
	trap->y = current_object->y;
	trap->z = current_object->z;
	trap->handler = trap_start;
	play_sound(SOUND_HIT);
}

/* The trackball fills escape_progress, which drains when it rolls slowly; at 4 the player jumps out */
static void trapped_struggle(void)
{
	const uint32_t *struggle_animations = NULL;
	int16_t struggle = 0;

	set_speed_from_trackball_length();
	if (current_object->speed_int > 256)
		current_player->escape_progress += current_object->speed_int * 4u;
	else if (current_player->escape_progress <= 0x2000)
		current_player->escape_progress = 0;
	else
		current_player->escape_progress -= 0x2000;
	struggle = current_player->escape_progress_int;
	if (struggle >= 4)
		struggle = 4;
	struggle_animations = character_table(sonic_trap_struggle_animations_data, ray_trap_struggle_animations_data, mighty_trap_struggle_animations_data);
	/* the original's bug: entry 4 is past the table's end; it is the next table's first and, for Mighty, not an
	   animation at all, so it is stored and not followed */
	current_object->animation = data_link_if_any(struggle_animations[struggle]);
	animate();
	project_object();
	if (current_player->escape_progress_int < 4)
	{
		add_player_to_lists();
		queue_sprite();
		return;
	}
	current_player->substate++;
	current_object->sprite_frame = character_value(0xB4E8u, 0xB580u, 0xB468u);
	current_object->animation_timer = 16;
	current_object->animation_speed = 2;
	current_object->animation_frame = 0xFFu;
	current_object->speed_z = -0x80000;
	current_object->speed_x = 0x20000;
	current_object->direction = 768u;
	face_movement_direction();
	add_player_to_lists();
	queue_sprite();
}

/* PLAYER_TRAPPED: the trap's flash, the trap and its sound, the trapped animation, then a sign over the player
   and the struggle: a fast trackball fills escape_progress; at 4 the player jumps out, bounces once and
   stands. Tumbling leaves at once. */
void player_state_trapped(uint32_t health_limit)
{
	health_limit = check_player_contacts(health_limit);
	if (current_player->state == PLAYER_TUMBLING)
	{
		player_dispatch_state_again(health_limit);
		return;
	}
	switch (current_player->substate)
	{
	case TRAPPED_START:
	case TRAPPED_RESTART:
		current_player->substate++;
		start_animation(character_table(sonic_trapped_animation_data, ray_trapped_animation_data, mighty_trapped_animation_data), 2, 0xFFu);
		current_object->sprite_flags &= ~SPRITE_FLIP_X;
		spawn_trap();
		return;
	case TRAPPED_CAUGHT:
		if (animate().at_last_step)
		{
			current_player->substate++;
			restart_animation(4, 0xFFu);
			current_player->escape_progress = 0;
			spawn_listed_sign(current_object->x_int, current_object->y_int, SIGN_TRAPPED, current_object->z_int - 32);
		}
		project_object();
		queue_sprite();
		return;
	case TRAPPED_STRUGGLE:
		trapped_struggle();
		return;
	case TRAPPED_JUMP_OUT:
	case TRAPPED_JUMP_OUT_2:
		current_object->speed_z += GRAVITY;
		current_object->z += current_object->speed_z;
		current_object->x += current_object->speed_x;
		set_running_animation();
		animate_flagged_steps();
		find_floor();
		if (current_object->floor_z_int <= current_object->z_int)
		{
			current_player->substate++;
			current_object->z = current_object->floor_z;
			current_object->speed_z = -0x40000;
		}
		project_object();
		queue_sprite_at_floor();
		return;
	case TRAPPED_STAND:
		current_object->speed = 0;
		current_player->state = PLAYER_STANDING;
		current_player->substate = 0u;
		project_object();
		queue_sprite_at_base();
		return;
	}
}

/* Projects the trap's flash, then trap_flash_update. */
void trap_flash_start(void)
{
	project_object();
	current_object->handler = trap_flash_update;
}

/* The trap's flash: counts animation_speed down from 8 as a timer, drawn two frames out of four, then
   removed. */
void trap_flash_update(void)
{
	update_screen_position();
	if (current_object->animation_speed-- <= 1)
	{
		delete_current_object();
		return;
	}
	if ((current_object->animation_speed & 2u) != 0u)
		queue_sprite();
}

/* Projects the trap, then trap_update. */
void trap_start(void)
{
	project_object();
	current_object->handler = trap_update;
}

/* The trap: its open frame once its player has broken free; removed off screen. */
void trap_update(void)
{
	if (is_off_screen())
	{
		delete_current_object();
		return;
	}
	if ((int8_t)current_object->trap.player_block->substate >= TRAPPED_JUMP_OUT)
		current_object->sprite_frame = 0xB500u;
	update_screen_position();
	queue_sprite();
}

/* PLAYER_RIDING: the player hangs from its ride object (or from its platform, a plank of the bridge) until the
   bridge has stopped; then it starts climbing (start_climb). */
void player_state_riding(void)
{
	const struct object *ride = NULL;

	if (current_player->substate == 0u)
	{
		current_player->substate = 0xFFu;
		if (current_object->x_int <= 2784 && current_object->x_int >= 2656)
			current_player->ridden_object = NULL;
		if (current_object->y_int <= 3700)
			current_object->y = 0xE740000;
		else if (current_object->y_int >= 3826)
			current_object->y = 0xEF20000;
		if (current_object->z_int < 1328 || current_object->z_int > 1380)
			current_object->z = 0x5300000;
		use_normal_look();
		current_player->control_lock = 0u;
		current_object->sprite_flags &= ~SPRITE_ANCHOR;
		current_object->sprite_flags |= SPRITE_ANCHOR_FEET;
	}
	current_object->flags &= ~FLAG_ON_PLATFORM;
	current_object->flags &= ~FLAG_WAS_ON_PLATFORM;
	find_floor();
	if (current_player->ridden_object != NULL)
		ride = current_player->ridden_object;
	else
		ride = current_object->platform;
	current_object->x = ride->x;
	current_object->z = ride->z;
	current_object->z_int += 32;
	current_object->x_int += 16;
	project_object();
	current_object->sprite_frame = character_value(0xB2B8u, 0xB288u, 0xB2E8u);
	current_object->sprite_flags &= ~SPRITE_FLIP_X;
	if ((object_or_first(current_object->platform)->flags & BRIDGE_STOPPED) == 0u)
	{
		queue_sprite();
		return;
	}
	if (current_object->y_int < 3703)
		current_object->y = 0xE770000;
	if (current_object->y_int > 3797)
		current_object->y = 0xED50000;
	current_object->x_int -= 16;
	if (current_object->x_int <= 3089)
		current_object->x_int = 3097;
	start_climb();
	queue_sprite();
}

/* PLAYER_FINAL_STAGE: once the ending is over the player gets 200 rings and one more stage reached, leaves the
   game and goes to the continue countdown (9 seconds). */
void player_state_final_stage(void)
{
	if (game->ending_finished != 0u)
	{
		current_player->previous_z &= ~0xFF;
		current_player->in_game = 0;
		current_player->continue_seconds = 9;
		current_player->continue_frames = 0;
		current_player->state = PLAYER_CONTINUE;
		current_player->rings += 200u;
		current_player->stages_reached++;
	}
}

/* PLAYER_TRIPPED: the player hops flailing with a cry, still touching zones and players; when the hop starts
   falling it goes hurt. */
void player_state_tripped(void)
{
	uint16_t health_limit = 0;

	if (current_player->substate == 0u || current_player->substate == 2u)
	{
		current_player->substate++;
		use_normal_look();
		current_player->control_lock = 0u;
		current_player->state_timer = 0;
		current_object->speed = 0;
		current_object->speed_x = 0;
		current_object->speed_y = 0;
		current_object->speed_z = -0x80000;
		current_player->ground_speed = 0;
		current_player->previous_x = current_object->x;
		current_player->previous_y = current_object->y;
		start_animation(character_table(flail_animation_sonic_data, flail_animation_ray_data, flail_animation_mighty_data), 0, 0u);
		play_character_voice(&voice_tripped);
	}
	fall(GRAVITY);
	animate_flagged_steps();
	if (current_object->speed_z_int >= 0)
	{
		current_player->state = PLAYER_HURT;
		current_player->substate = HURT_KNOCKED_BACK;
		current_object->flags |= FLAG_UNHARMED;
		start_hurt_animation(0u);
	}
	project_object();
	health_limit = current_object->sprite_offset_y;
	check_zone_contact();
	check_player_contacts(health_limit);
	add_player_to_lists();
	queue_sprite_at_floor();
}

/* PLAYER_SWEPT_AWAY: caught in a swirl, the player circles chaser_object (turning toward it by
   swirl_turn_rate) while rising ever faster, flailing, with a cry; above the screen it loses 8 health. */
void player_state_swept_away(void)
{
	uint32_t angle = 0;
	const struct object *chaser = NULL;

	if (current_player->substate == 0u)
	{
		current_player->substate = 0xFFu;
		current_player->mishap_flag = 0xFFu;
		current_player->swirl_turn_rate = 544u;
		use_normal_look();
		current_object->speed = 0x2000000;
		current_object->speed_z = 0;
		chaser = object_or_first(game->chaser_object);
		angle = angle_of_vector(current_object->y_int - chaser->y_int, current_object->x_int - chaser->x_int);
		current_object->direction = (angle - 256u) & 0x3FFu;
		start_animation(character_table(flail_animation_sonic_data, flail_animation_ray_data, flail_animation_mighty_data), 3, 0u);
		play_character_voice(&voice_scream);
	}
	chaser = object_or_first(game->chaser_object);
	angle = angle_of_vector(chaser->y_int - current_object->y_int, chaser->x_int - current_object->x_int);
	current_object->direction -= divide_s16(((current_object->direction - angle) & 0x3FFu) << 4, current_player->swirl_turn_rate);
	current_object->direction &= 0x3FFu;
	current_object->speed += 0x100000;
	if (current_object->speed_int >= 2560)
		current_object->speed = 0xA000000;
	current_object->speed_z += 0x280;
	current_object->z -= current_object->speed_z;
	set_speed_from_direction();
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	project_object();
	animate_flagged_steps();
	if (current_object->screen_y > -64)
	{
		queue_sprite();
		return;
	}
	if (lose_8_health())
		current_object->screen_x = 160;
	queue_sprite();
}

/* Once x has reached climb_remaining the climb is over: the player stands */
static void finish_climb_at_top(void)
{
	if (current_player->climb_remaining > current_object->x_int)
		return;
	current_player->substate = 0u;
	current_player->state = PLAYER_STANDING;
	current_object->speed = 0;
	current_player->animation_speed = 0;
	current_object->sprite_flags &= ~SPRITE_ANCHOR;
	current_object->sprite_flags |= SPRITE_ANCHOR_FEET;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 10;
	current_object->flags &= ~FLAG_TOUCHED;
}

/* Queued over the climbed object, by the object it is part of and the holds the player has taken */
static void queue_climbing_player(void)
{
	const struct object *climbed = object_or_first(current_object->touched_by)->parent;

	current_player->draw_depth = (climbed->spawn_arg_1_low - current_player->object_climb_steps) * 4u + climbed->handle_rod.screen_y;
	queue_sprite_at_depth((uint16_t)(current_player->draw_depth + 2u));
}

/* player_state_climbing_object's substate */
enum { CLIMB_BEGIN = 0, CLIMB_PUSH, CLIMB_MOVE, CLIMB_RESTART };

/* Lets go of the climbed object and falls from the screen place it was at */
static void drop_from_climb(void)
{
	current_player->state = PLAYER_FALLING_OFF_EDGE;
	current_player->substate = 1u;
	current_player->ledge_side = 4;
	current_object->floor_block_low = -1;
	current_object->floor_block_high = -1;
	current_object->floor_z = 0x8000000;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 10;
	current_player->fall_draw_depth = screen_y_at(current_object, current_object->z);
	start_animation(character_table(sonic_near_edge_fall_animation_data, ray_near_edge_fall_animation_data, mighty_near_edge_fall_animation_data), 3, 0xFFu);
	current_object->sprite_flags &= ~SPRITE_ANCHOR;
	current_object->sprite_flags |= SPRITE_ANCHOR_HANGING;
	current_object->sprite_palette |= 0x8000u;
	current_object->projected_y -= 0x200000;
	current_object->sprite_layer = current_object->projected_y_int;
/* Sonic is drawn further to the left than the others */
	current_object->projected_x -= current_object->kind == CHARACTER_SONIC ? 24 : 20;
	current_object->speed_z = 0;
	if (current_object->health <= 8)
		play_character_voice(&voice_scream);
}

/* PLAYER_CLIMBING_OBJECT: climbs hand over hand along the touched object (begin, push, move) until it reaches
   climb_remaining, then stands. Where rods drop players, at x 1104 or less, it lets go and falls. */
void player_state_climbing_object(void)
{
	switch (current_player->substate)
	{
	case CLIMB_BEGIN:
	case CLIMB_RESTART:
		player_object_climb_begin();
		break;
	case CLIMB_PUSH:
		player_object_climb_push();
		break;
	case CLIMB_MOVE:
		player_object_climb_move();
		break;
	}
	update_player_blink();
	current_object->projected_x = current_player->screen_x_int;
	project_object();
	if (current_object->x_int <= 1104 && game->handle_rod_drop_players != 0u)
		drop_from_climb();
	finish_climb_at_top();
	queue_climbing_player();
}

/* Starts a climb along the touched object: at its place, without speed, with the character's climb animation
   (Ray's alternates between two, as climb_hand says). */
void player_object_climb_begin(void)
{
	const struct object *climbed = NULL;

	current_player->substate++;
	current_object->sprite_flags &= ~(SPRITE_FLIP_X | SPRITE_ANCHOR);
	current_object->sprite_flags |= SPRITE_ANCHOR_HANGING;
	current_object->speed = 0;
	current_player->animation_speed = 0;
	current_player->step_accumulator = 0;
	current_player->object_climb_steps = 1u;
	current_object->sprite_palette = current_object->player_view.palette_list->normal_palette;
	current_object->flags &= ~(FLAG_ATTACKING | FLAG_HOLD_HEADING);
	climbed = object_or_first(current_object->touched_by);
	current_object->x = climbed->x;
	current_object->y = climbed->y;
	current_object->z = 0x780000;
	current_object->sprite_offset_x = -16;
	current_object->sprite_offset_y = -38;
	current_player->screen_x = ((int32_t)((uint32_t)current_object->x + current_object->y) >> 8) * 181u;
	current_player->climb_start_x = current_object->x_int;
	current_object->animation = character_table(object_climb_animation_sonic_data, object_climb_animation_ray_data, object_climb_animation_mighty_data);
	current_player->climb_hand = 0;
	if (current_object->kind == CHARACTER_RAY)
	{
		current_object->sprite_offset_x = -22;
		current_object->sprite_offset_y = -51;
		current_player->climb_hand = -1;
	}
	current_object->sprite_frame = current_object->animation->frames[0];
}

/* Whether the hold above, 18 along and 9 up, would be on screen */
static bool next_hold_on_screen(void)
{
	const uint16_t x = current_player->screen_x_int + 18 - game->view_x;
	const uint16_t y = screen_y_at(current_object, current_object->z - 0x90000);

	return (uint16_t)(x - 16) < 288u && (uint16_t)(y - 16) < 192u;
}

/* Climbing: the trackball pushed up the object adds to step_accumulator; at 1024 the player takes a step (a
   hand left behind, the character's sound) if the next hold is on screen, else the push is lost. */
void player_object_climb_push(void)
{
	set_climb_speed_from_trackball();
	current_player->target_heading = current_object->direction;
	if (current_object->speed_int == 0 || ((current_object->direction - 896u) & 0x3FFu) >= 512u)
		return;
	current_player->step_accumulator_int += current_object->speed_int;
	if (current_player->step_accumulator_int < 1024)
		return;
	current_player->step_accumulator_int = 0;
	if (!next_hold_on_screen())
		return;
	current_player->substate++;
	current_player->object_climb_steps++;
	restart_animation(4, 0u);
	spawn_climb_hand();
	play_character_voice(&voice_climb_step);
}

/* When a climb step's animation ends the player pushes again, the hand changes and the player moves one hold
   up. */
void player_object_climb_move(void)
{
	uint32_t world_x = 0, world_y = 0;

	if (!animate().at_last_step)
		return;
	current_player->substate = CLIMB_PUSH;
	current_player->climb_hand = -current_player->climb_hand;
	if (current_player->climb_hand < 0)
	{
		current_object->animation = object_climb_animation_ray_data;
		current_object->sprite_offset_x = -22;
		current_object->sprite_offset_y = -51;
	}
	else if (current_player->climb_hand > 0)
	{
		current_object->animation = object_climb_animation_ray_2_data;
		current_object->sprite_offset_x = -16;
		current_object->sprite_offset_y = -42;
	}
	current_object->sprite_frame = current_object->animation->frames[0];
	current_player->screen_x += 0x120000;
	current_object->projected_y -= 0x90000;
	world_x = current_player->screen_x;
	world_y = current_object->projected_y * 2u;
	unproject_point(&world_x, &world_y);
	current_object->x = world_x;
	current_object->y = world_y;
}

/* Leaves a hand on the climbed object where the player is, in the player's colours. */
void spawn_climb_hand(void)
{
	struct object *hand = allocate_object();

	if (hand == NULL)
		return;
	hand->sprite_flags = 0x110Au;
	hand->sprite_palette = current_object->sprite_palette;
	hand->sprite_offset_x = current_object->sprite_offset_x;
	hand->sprite_offset_y = current_object->sprite_offset_y;
	hand->flags = 0u;
	hand->parent = current_object;
	if (current_player->climb_hand == 0)
		hand->sprite_frame = current_object->kind != CHARACTER_SONIC ? 0x8258u : 0x8300u;
	else
		hand->sprite_frame = current_player->climb_hand < 0 ? 0x82C8u : 0x82C0u;
	hand->projected_x = current_object->projected_x;
	hand->projected_y = current_object->projected_y;
	hand->z = current_object->z;
	hand->handler = climb_hand_update;
}

/* A hand left on the climbed object: drawn just over its player until the player stops climbing or its step
   animation starts step 4; then removed. */
void climb_hand_update(void)
{
	const struct object *owner = current_object->parent;
	const struct player *player = &game->players[owner->player];

	if (player->state == PLAYER_CLIMBING_OBJECT && (owner->animation_timer != owner->animation_speed || owner->animation_frame != 4u))
	{
		update_screen_position();
		queue_sprite_at_depth((uint16_t)(player->draw_depth + 5u));
		return;
	}
	delete_current_object();
}

/* player_state_pulled's substate */
enum
{
	PULLED_START = 0,
	PULLED_AFTER_OBJECT,
	PULLED_THROWN,
	PULLED_LANDED,
	PULLED_DRIFT,
	PULLED_SKID,
	PULLED_RESTART
};

/* Out of the drift: skids back the way it came, with a cry */
static void pulled_skid(void)
{
	uint16_t new_heading = 0;

	current_player->heading = 672u;
	new_heading = (current_player->heading + 512u) & 0x3FFu;
	current_player->target_heading = new_heading;
	current_player->facing_angle = new_heading;
	set_heading_direction();
	current_object->speed = 0x5000000;
	compute_ground_speed();
	current_player->substate = 0u;
	current_player->previous_state = current_player->state;
	current_player->state = PLAYER_SKIDDING;
	play_character_voice(&voice_skid);
	player_animate_skidding(0u);
}

/* The drift with the scroll, flailing, to x 3280 and back to x 1584 */
static void pulled_drift(void)
{
	current_player->control_lock = 127u;
	player_move_with_scroll();
	if (current_player->state == PLAYER_DYING)
	{
		player_dispatch_state_again(0u);    /* dying takes nothing */
		return;
	}
	if (current_object->handler != player_respawn)
	{
		current_object->animation = character_table(flail_animation_sonic_data, flail_animation_ray_data, flail_animation_mighty_data);
		animate_flagged_steps();
		if (current_object->x_int >= 3280)
			current_player->drift_turned_back = 0xFFu;
	}
	if (current_player->drift_turned_back != 0u && current_object->x_int <= 1584)
	{
		current_player->substate++;
		current_player->drift_done = 0xFFu;
		current_player->control_lock = 0u;
	}
}

/* Stands pulled, with a cry: how far it starts sets how hard it is pulled */
static void pulled_start(void)
{
	uint16_t pull_distance = 0;

	current_player->substate++;
	current_object->sprite_flags &= ~SPRITE_ANCHOR;
	current_object->sprite_flags |= SPRITE_ANCHOR_FEET;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 10;
	current_player->control_lock = 0u;
	use_normal_look();
	current_object->flags &= ~FLAG_TOUCHED;
	current_object->flags &= ~FLAG_ON_PLATFORM;
	current_object->flags &= ~FLAG_WAS_ON_PLATFORM;
	current_player->pull_angle = 768;
	pull_distance = (int32_t)(0x5D00000u - current_object->x) >> 12;
	current_player->pull_start_distance = pull_distance;
	current_player->pull_distance_factor = (int16_t)(4608 - pull_distance) >> 5;
	play_character_voice(&voice_pulled);
}

/* Thrown along +x, to the floor */
static void pulled_thrown(void)
{
	find_floor();
	if (current_object->floor_z_int <= current_object->z_int)
		current_player->substate++;
	fall(GRAVITY);
	current_player->previous_x = current_object->x;
	current_player->previous_y = current_object->y;
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	project_object();
	queue_sprite_at_floor();
}

/* PLAYER_PULLED: pulled after scene_object until scene_object points low enough, thrown along +x to the floor,
   carried with the scroll to x 3280 and back to x 1584; then it skids with a cry. */
void player_state_pulled(void)
{
	const struct object *puller = NULL;

	switch (current_player->substate)
	{
	case PULLED_START:
	case PULLED_RESTART:
		pulled_start();
		/* fall through */
	case PULLED_AFTER_OBJECT:
		puller = game->scene_object;
		approach(&current_object->x, puller->x, 3);
		approach(&current_object->z, puller->z, 3);
		current_player->pull_angle = puller->direction;
		project_object();
		if (current_player->pull_angle <= 464)
		{
			current_player->substate++;
			current_object->speed = 0;
			current_object->speed_x = 0xA0000;
			current_object->speed_y = 0;
			current_object->speed_z = 0;
		}
		update_player_blink();
		find_floor();
		queue_sprite_at_floor();
		return;
	case PULLED_THROWN:
		pulled_thrown();
		return;
	case PULLED_LANDED:
		current_player->substate++;
		current_player->drift_anim_step = 1u;
		current_player->previous_state = current_player->state;
		current_player->drift_turned_back = 0u;
		current_player->drift_done = 0u;
		current_object->speed = 0;
		current_player->ground_speed = 0;
		current_object->sprite_flags &= ~SPRITE_FLIP_Y;
		current_object->sprite_flags |= SPRITE_FLIP_X;
		restart_animation(2, 0u);
		/* fall through */
	case PULLED_DRIFT:
		pulled_drift();
		return;
	case PULLED_SKID:
		pulled_skid();
		return;
	}
}

/* Moves the player as the floor drifts with the scroll (scroll_drift_direction, at scroll_drift_speed) */
static void drift_with_scroll(void)
{
	const uint32_t direction = game->scroll_drift_direction;
	const uint32_t speed = game->scroll_drift_speed >> 14;
	const uint32_t dy = (int32_t)(cosine_table[direction] * speed) >> 8;

	current_player->previous_x = current_object->x;
	current_object->x += (int32_t)(sine_table[direction] * speed) >> 8;
	current_player->previous_y = current_object->y;
	current_object->y -= dy;
}

/* player_state_floor_8_sequence's sequence_step */
enum
{
	FLOOR_8_START = 0,
	FLOOR_8_WAIT_FOR_SCENE,
	FLOOR_8_DROP,
	FLOOR_8_FALL_IN,
	FLOOR_8_LANDED,
	FLOOR_8_HOP,
	FLOOR_8_START_RIDE,
	FLOOR_8_RIDE_TO_EDGE,
	FLOOR_8_SINK,
	FLOOR_8_START_SECOND_RIDE,
	FLOOR_8_SECOND_RIDE,
	FLOOR_8_FLOAT,
	FLOOR_8_STRUGGLE,
	FLOOR_8_THROWN_CLEAR,
	FLOOR_8_FALL_OUT,
	FLOOR_8_RECOVER,
	FLOOR_8_LAND_WALKING,
	FLOOR_8_RESTART
};

/* Appears above, hurt, and cries; the scroll stops */
static void floor_8_drop_in(void)
{
	current_player->sequence_step++;
	game->scroll_mode = SCROLL_STOPPED;
	current_object->player_view.hurt_flash_period = 0xFFu;
	current_object->flags |= FLAG_UNHARMED;
	current_player->flags &= ~PLAYER_FLAG_NO_SHADOW;
	current_object->z_int -= 160;
	current_object->z_int -= current_object->kind << 5;
	current_object->speed_z = 0;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_object->speed = 0;
	current_player->ground_speed = 0;
	current_object->direction = 512u;
	face_movement_direction();
	start_hurt_animation(0u);
	play_character_voice(&voice_dropped);
}

/* Falls until it lands on the floor, 2 frames before the next step. */
static void floor_8_fall_in(void)
{
	current_object->speed_z += GRAVITY;
	current_player->previous_z = current_object->z;
	current_object->z += current_object->speed_z;
	if (current_object->floor_z_int <= current_object->z_int)
	{
		current_player->sequence_step++;
		current_player->state_timer = 2;
		current_object->z = current_object->floor_z;
		current_object->animation_frame++;
		show_hurt_step();
	}
	else if (current_object->animation_frame == 0u && current_object->speed_z_int >= 0)
	{
		current_object->animation_frame++;
		show_hurt_step();
	}
	project_object();
	queue_sprite_at_floor();
}

/* Lies a moment, then hops and the scroll starts again */
static void floor_8_landed(void)
{
	if (current_player->state_timer-- <= 1)
	{
		current_player->sequence_step++;
		current_object->speed_z = -0x40000;
		current_object->animation_timer = 0;
		current_object->animation_speed = 3;
		current_object->speed_x = 0;
		current_object->speed_y = 0x40000;
		game->scroll_mode = SCROLL_AT_SPEED;
		game->scroll_speed = 16;
	}
	find_floor();
	project_object();
	queue_sprite_at_base();
}

/* Hops: flies until it lands, its animation held at frame 3. */
static void floor_8_hop(void)
{
	fly_a_frame(GRAVITY);
	if (current_object->floor_z_int <= current_object->z_int)
	{
		current_player->sequence_step++;
		current_object->z = current_object->floor_z;
	}
	if (current_object->animation_speed >= 0)
	{
		animate_flagged_steps();
		if (current_object->animation_frame == 3u)
			current_object->animation_speed = -1;
	}
	find_floor();
	project_object();
	queue_sprite_at_floor();
}

/* Drifts with the scroll until y 1266 */
static void floor_8_ride_to_edge(void)
{
	current_player->control_lock = 16u;
	player_move_with_scroll();
	if (current_player->state == PLAYER_DYING)
	{
		player_dispatch_state_again(0u);    /* dying takes nothing */
		return;
	}
	if (current_object->handler != player_respawn && current_object->y_int >= 1266)
	{
		current_player->sequence_step++;
		current_object->speed_z = 0;
	}
}

/* Drops 32 below the floor, drifting with it */
static void floor_8_sink(void)
{
	current_object->speed_z += GRAVITY;
	current_player->previous_z = current_object->z;
	current_object->z += current_object->speed_z;
	compute_scroll_drift(current_floor_block());
	drift_with_scroll();
	find_floor();
	current_object->floor_z_int += 32;
	if (current_object->floor_z_int <= current_object->z_int)
		current_player->sequence_step++;
	animate();
	project_object();
	queue_sprite_at_floor();
}

/* The second ride starts, the player's controls back. */
static void floor_8_start_second_ride(void)
{
	current_player->sequence_step++;
	current_player->control_lock = 0u;
	current_player->previous_state = current_player->state;
	current_object->sprite_flags &= ~SPRITE_FLIP_X;
	current_player->drift_anim_step = 1u;
	current_object->sprite_palette = (current_object->sprite_palette & 0x1FFFu) | 0x2000u;
	start_animation(character_table(sonic_floor_8_ride_animation_data, ray_floor_8_ride_animation_data, mighty_floor_8_ride_animation_data), 4, 0u);
	spawn_player_effect();
}

/* Drifts on from y 1266 to y 2480, stopping its own movement past y 2048; then it floats */
static void floor_8_second_ride(void)
{
	player_move_with_scroll();
	animate();
	if (current_player->state == PLAYER_DYING)
	{
		player_dispatch_state_again(0u);    /* dying takes nothing */
		return;
	}
	if (current_object->handler == player_respawn)
		return;
	if (game->scroll_drift_speed == 0u)
	{
		current_player->previous_y = current_object->y;
		current_object->y += 0x40000;
	}
	if (current_object->y_int >= 2048)
	{
		current_player->control_lock = 127u;
		current_object->speed = 0;
		current_player->ground_speed = 0;
	}
	if (current_object->y_int < 2480)
		return;
	current_player->sequence_step++;
	current_player->control_lock = 0u;
	current_player->state_timer = 600;
	current_object->speed_z = -0x20000;
	current_object->speed_x = 0;
	current_object->speed_y = 0x40000;
	current_object->animation = character_table(sonic_drift_animation_data, ray_drift_animation_data, mighty_drift_animation_data);
	current_object->sprite_flags |= SPRITE_FLIP_X;
	spawn_player_effect();
}

/* Floats to y 2588, where it is caught */
static void floor_8_float(void)
{
	fly_a_frame(0x2000);
	if (current_object->y_int < 2588)
	{
		animate();
		project_object();
		queue_sprite_at_floor();
		return;
	}
	current_player->sequence_step++;
	current_player->floor_8_struggle = 0;
	current_object->animation_frame = 0xFFu;
	current_object->flags &= ~FLAG_BACKWARD;
	current_object->sprite_flags &= ~SPRITE_FLIP_X;
	current_object->speed_z = 0;
	spawn_struggle_marker();
	spawn_listed_sign(current_object->x_int, current_object->y_int, SIGN_CAUGHT, current_object->z_int - 40);
	play_character_voice(&voice_caught);
	animate();
	project_object();
	queue_sprite_at_floor();
}

/* Broken free, it jumps clear until it can bounce on the floor */
static void floor_8_thrown_clear(void)
{
	fly_a_frame(GRAVITY);
	set_running_animation();
	animate_flagged_steps();
	if ((current_object->sprite_palette & 0x8000u) == 0u && current_object->speed_z_int >= 0)
		current_object->sprite_palette = (current_object->sprite_palette & 0x1FFFu) | 0x8000u;
	if (current_object->speed_z_int >= 0 && current_object->floor_z <= current_object->z)
	{
		current_object->z = current_object->floor_z;
		current_player->sequence_bounced = 0xFFu;
		current_object->speed_z = -current_object->speed_z >> 1;
		current_object->speed_x >>= 1;
		current_object->speed_y >>= 1;
		current_player->sequence_step = FLOOR_8_LAND_WALKING;
	}
	project_object();
	queue_sprite_at_floor();
}

/* Lost: falls out of the screen */
static void floor_8_fall_out(void)
{
	fall(GRAVITY);
	update_screen_position();
	keep_player_on_screen(0u);
	queue_sprite_at_floor();
}

/* Gets up, then walks again when state_timer runs out. */
static void floor_8_recover(void)
{
	animate();
	if (current_player->state_timer-- <= 1)
	{
		current_player->state = PLAYER_WALKING;
		current_player->substate = 0u;
		current_object->speed = 0;
	}
	project_object();
	queue_sprite_at_floor();
}

/* After the bounce, lands for good and recovers */
static void floor_8_land_walking(void)
{
	fly_a_frame(GRAVITY);
	animate_flagged_steps();
	if (current_object->speed_z_int < 0 || current_object->z < current_object->floor_z)
	{
		project_object();
		queue_sprite_at_floor();
		return;
	}
	current_player->sequence_step = FLOOR_8_RECOVER;
	current_object->z = current_object->floor_z;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_object->speed_z = 0;
	start_animation(character_table(sonic_floor_8_landing_animation_data, ray_floor_8_landing_animation_data, mighty_floor_8_landing_animation_data), 2, 0xFFu);
	current_player->state_timer = 60;
	current_object->sprite_flags &= ~SPRITE_FLIP_X;
	project_object();
	queue_sprite_at_floor();
}

/* PLAYER_FLOOR_8_SEQUENCE, by sequence_step: the player drops hurt from above with a cry, hops, rides the
   scroll, sinks into the floor, drifts on, floats and is caught: shaking free within 600 frames jumps it out
   to land walking, else it falls. */
void player_state_floor_8_sequence(void)
{
	switch (current_player->sequence_step)
	{
	case FLOOR_8_START:
	case FLOOR_8_RESTART:
		current_player->sequence_step++;
		current_player->flags |= PLAYER_FLAG_NO_SHADOW;
		current_player->sequence_bounced = 0u;
		if (game->scene_step == 2u)
			current_player->sequence_step++;
		return;
	case FLOOR_8_WAIT_FOR_SCENE:
		if (game->scene_step == 2u)
			current_player->sequence_step++;
		return;
	case FLOOR_8_DROP:
		floor_8_drop_in();
		/* fall through */
	case FLOOR_8_FALL_IN:
		floor_8_fall_in();
		return;
	case FLOOR_8_LANDED:
		floor_8_landed();
		return;
	case FLOOR_8_HOP:
		floor_8_hop();
		return;
	case FLOOR_8_START_RIDE:
		current_player->sequence_step++;
		current_player->drift_anim_step = 1u;
		current_player->previous_state = current_player->state;
		current_object->sprite_flags &= ~SPRITE_FLIP_Y;
		current_object->sprite_flags |= SPRITE_FLIP_X;
		restart_animation(4, 0u);
		/* fall through */
	case FLOOR_8_RIDE_TO_EDGE:
		floor_8_ride_to_edge();
		return;
	case FLOOR_8_SINK:
		floor_8_sink();
		return;
	case FLOOR_8_START_SECOND_RIDE:
		floor_8_start_second_ride();
		/* fall through */
	case FLOOR_8_SECOND_RIDE:
		floor_8_second_ride();
		return;
	case FLOOR_8_FLOAT:
		floor_8_float();
		return;
	case FLOOR_8_STRUGGLE:
		player_floor_8_sequence_struggle();
		return;
	case FLOOR_8_THROWN_CLEAR:
		floor_8_thrown_clear();
		return;
	case FLOOR_8_FALL_OUT:
		floor_8_fall_out();
		return;
	case FLOOR_8_RECOVER:
		floor_8_recover();
		return;
	case FLOOR_8_LAND_WALKING:
		floor_8_land_walking();
		return;
	}
}

/* Caught: a fast trackball adds to floor_8_struggle, which drops to 0 when the ball stops or rolls the
   wrong way; the escape frames follow it. At 1024 the player jumps out; when state_timer runs out, it falls. */
void player_floor_8_sequence_struggle(void)
{
	uint16_t frame = 0;
	const struct frame_animation *escape_animation = NULL;

	set_speed_from_trackball_length();
	current_player->target_heading = angle_of_vector(current_player->trackball_y, current_player->trackball_x);
	if (current_object->speed_int == 0 || ((current_player->target_heading - 640u) & 0x3FFu) < 257u)
		current_player->floor_8_struggle = 0;
	else
		current_player->floor_8_struggle += (uint16_t)current_object->speed_int >> 4;
	if (current_player->floor_8_struggle != 0)
	{
		escape_animation = character_table(floor_8_escape_animation_sonic_data, floor_8_escape_animation_ray_data, floor_8_escape_animation_mighty_data);
		current_object->animation = escape_animation;
		frame = (uint16_t)current_player->floor_8_struggle >> 8;
		if (escape_animation->last_frame < (int16_t)frame)
			frame = escape_animation->last_frame;
		current_object->sprite_frame = escape_animation->frames[frame];
	}
	else
	{
		current_object->animation = character_table(floor_8_idle_animation_sonic_data, floor_8_idle_animation_ray_data, floor_8_idle_animation_mighty_data);
		animate();
	}
	if (current_player->state_timer-- <= 1)
		current_player->sequence_step = FLOOR_8_FALL_OUT;
	if (current_player->floor_8_struggle >= 1024)
	{
		current_player->sequence_step++;
		current_object->speed_z = -0x80000;
		current_object->speed_y = 0x20000;
		current_object->speed_x = 0;
		restart_animation(2, 0u);
		current_object->direction = 512u;
		face_movement_direction();
	}
	update_screen_position();
	queue_sprite_at_floor();
}

/* drift_anim_step: how the drifting player is drawn */
enum
{
	DRIFT_UNSET = 0,
	DRIFT_STRAIGHT,
	DRIFT_TURNING_PLUS_X,
	DRIFT_PLUS_X,
	DRIFT_TURNING_MINUS_X,
	DRIFT_MINUS_X,
	DRIFT_TURNING_BACK,
	DRIFT_STRAIGHT_AGAIN
};

/* Drifting straight ahead */
static void animate_drift(void)
{
	current_object->flags &= ~FLAG_BACKWARD;
	current_object->animation = character_table(sonic_drift_animation_data, ray_drift_animation_data, mighty_drift_animation_data);
	animate();
}

/* One frame of a turn of the drift; at its last step drift_anim_step goes on to the next */
static void advance_drift_turn(void)
{
	if (animate().at_last_step)
		current_player->drift_anim_step++;
}

/* One frame of the turn back to drifting straight; at its last step it drifts straight again */
static void advance_drift_turn_back(void)
{
	if (animate().at_last_step)
	{
		current_object->animation_timer = 0;
		current_player->drift_anim_step = DRIFT_STRAIGHT;
	}
}

/* Starts a turn of the drift: its animation from the first frame. */
static void start_drift_turn(const void *animation, uint8_t step)
{
	current_player->drift_anim_step = step;
	current_object->animation = animation;
	current_object->animation_frame = 0xFFu;
	current_object->animation_timer = 0;
	current_object->flags &= ~FLAG_BACKWARD;
	advance_drift_turn();
}

/* The turn's animation run backward from its fourth frame */
static void start_drift_turn_back(const void *animation)
{
	current_player->drift_anim_step = DRIFT_TURNING_BACK;
	current_object->animation = animation;
	current_object->animation_frame = 3u;
	current_object->animation_timer = 0;
	current_object->flags |= FLAG_BACKWARD;
	advance_drift_turn_back();
}

/* The drift's direction is far enough to +x or to -x */
static bool heading_plus_x(void)
{
	const uint16_t angle = current_object->direction & 0x3FFu;

	return angle >= 64 && angle <= 448;
}

/* Is the object's direction towards -x (576 to 960)? */
static bool heading_minus_x(void)
{
	const uint16_t angle = current_object->direction & 0x3FFu;

	return angle >= 576 && angle <= 960;
}

/* Keeps turned to one side while the player goes fast that way, else turns back */
static void hold_drift_turn(bool heading_that_way, const void *turn_animation, const void *held_animation)
{
	if (current_object->speed_int <= 128 || !heading_that_way)
	{
		start_drift_turn_back(turn_animation);
		return;
	}
	current_object->flags &= ~FLAG_BACKWARD;
	current_object->animation = held_animation;
	animate();
}

/* The drift's animation: straight, turning to +x or -x, or turning back */
static void animate_drift_turns(void)
{
	switch (current_player->drift_anim_step)
	{
	case DRIFT_UNSET:
	case DRIFT_STRAIGHT:
	case DRIFT_STRAIGHT_AGAIN:
		if (current_object->speed_int > 128 && heading_minus_x())
			start_drift_turn(drift_minus_x_start_animation_data, DRIFT_TURNING_MINUS_X);
		else if (current_object->speed_int > 128 && heading_plus_x())
			start_drift_turn(drift_plus_x_start_animation_data, DRIFT_TURNING_PLUS_X);
		else
			animate_drift();
		break;
	case DRIFT_TURNING_PLUS_X:
	case DRIFT_TURNING_MINUS_X:
		advance_drift_turn();
		break;
	case DRIFT_PLUS_X:
		hold_drift_turn(heading_plus_x(), drift_plus_x_start_animation_data, drift_plus_x_animation_data);
		break;
	case DRIFT_MINUS_X:
		hold_drift_turn(heading_minus_x(), drift_minus_x_start_animation_data, drift_minus_x_animation_data);
		break;
	case DRIFT_TURNING_BACK:
		advance_drift_turn_back();
		break;
	}
}

/* The floor 8 sequence and the pull: the player steers as usual on its floor and is carried by the scroll
   (turned back toward -x once drift_turned_back, nudged 10 along x when the drift stops); drawn with the drift
   animations. */
void player_move_with_scroll(void)
{
	bool second_ride = false;

	if (current_player->hit_stop != 0u)
		current_player->hit_stop--;
	if (current_player->control_lock != 0u)
		current_player->control_lock--;
	push_player_out_of_wall();
	current_player->state = current_player->previous_state;
	current_player->push_x = 0;
	current_player->push_y = 0;
	find_floor();
	current_object->z = current_object->floor_z;
	if (current_player->state == PLAYER_FLOOR_8_SEQUENCE && current_player->sequence_step == FLOOR_8_SECOND_RIDE)
		current_object->z_int += 32;
	project_object();
	if (current_player->pushed_out == 0 && current_player->control_lock == 0u)
		player_steer();
	set_speed_from_player_speed();
	current_player->state = current_player->previous_state;
	if ((current_object->flags & FLAG_IN_WALL) == 0u)
		compute_scroll_drift(current_floor_block());
	if (current_player->state == PLAYER_PULLED && current_player->drift_turned_back != 0u)
		game->scroll_drift_direction = 768u;
	drift_with_scroll();
	if (current_player->state == PLAYER_PULLED && game->scroll_drift_speed == 0u)
	{
		current_player->control_lock = 60u;
		if (current_player->drift_turned_back != 0u)
		{
			current_object->x_int -= 10;
			current_object->direction = 768u;
		}
		else
		{
			current_object->x_int += 10;
			current_object->direction = 256u;
		}
	}
	if (current_player->hit_stop == 0u)
	{
		current_object->x += current_object->speed_x;
		current_object->y += current_object->speed_y;
	}
	keep_player_on_screen(0u);
	if (current_player->state == PLAYER_DYING || current_object->handler == player_respawn)
		return;
	add_player_to_lists();
	second_ride = current_player->state == PLAYER_FLOOR_8_SEQUENCE && current_player->sequence_step == FLOOR_8_SECOND_RIDE;
	if (!second_ride && current_player->state != PLAYER_PULLED)
		animate_drift_turns();
	if (current_player->state == PLAYER_FLOOR_8_SEQUENCE && current_player->sequence_step == FLOOR_8_SECOND_RIDE)
		queue_sprite_at_depth((uint16_t)(current_object->screen_y - 32));
	else
		queue_sprite();
}

/* Spawns an effect object a little along x, back along y and below the player, playing player_effect_animation
   once; returns it, NULL when no object is free. */
struct object *spawn_player_effect(void)
{
	struct object *effect = allocate_object();

	if (effect == NULL)
		return NULL;
	effect->sprite_flags = 0x1004u;
	effect->sprite_palette = 0xD190u;
	effect->handler = player_effect_start;
	effect->flags = 0u;
	effect->sprite_offset_x = 0;
	effect->sprite_offset_y = 0;
	effect->player_effect.depth_offset = 40;
	effect->x = current_object->x;
	effect->x_int += 32;
	effect->y = current_object->y;
	effect->y_int -= 16;
	effect->z = current_object->z;
	effect->z_int += 16;
	effect->animation = player_effect_animation_data;
	effect->animation_frame = 0xFFu;
	effect->animation_speed = 4;
	effect->animation_timer = 0;
	return effect;
}

/* Projects the effect object, then player_effect_update. */
void player_effect_start(void)
{
	project_object();
	current_object->handler = player_effect_update;
	player_effect_update();
}

/* Plays the effect's animation once, sorted at screen_y + depth_offset, then removes it. */
void player_effect_update(void)
{
	if (animate().at_last_step)
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	queue_sprite_at_depth((uint16_t)(current_object->screen_y + current_object->player_effect.depth_offset));
}

/* Spawns the marker that follows a caught player, in the player's colours. */
void spawn_struggle_marker(void)
{
	struct object *marker = allocate_object();

	if (marker == NULL)
		return;
	marker->sprite_flags = 0x1004u;
	marker->sprite_frame = 0x77A0u;
	marker->sprite_palette = (current_object->sprite_palette & 0x1FFFu) | 0x8000u;
	marker->handler = struggle_marker_update;
	marker->flags = 0u;
	marker->sprite_offset_x = 2;
	marker->sprite_offset_y = -15;
	marker->parent = current_object;
}

/* Follows its player (its parent) while that player is caught in the floor 8 sequence, sorted just above
   the player's floor; otherwise removed. */
void struggle_marker_update(void)
{
	const struct object *owner = current_object->parent;
	const struct player *player = &game->players[owner->player < 2u ? owner->player : 2u];

	if (player->state != PLAYER_FLOOR_8_SEQUENCE || player->sequence_step != FLOOR_8_STRUGGLE)
	{
		delete_current_object();
		return;
	}
	current_object->projected_x = owner->projected_x;
	current_object->projected_y = owner->projected_y;
	current_object->z = owner->z;
	update_screen_position();
	queue_sprite_at_depth((uint16_t)(screen_y_at(owner, owner->floor_z) + 1));
}

/* Places scene_object where the scene starts; then scene_object_update. */
void scene_object_start(void)
{
	current_object->x = 0x4D70000;
	current_object->y = 0x145B0000;
	current_object->z = 0x780000;
	current_object->scene_object_view.end_position = 23552u;
	current_object->scene_object_view.radius_x4 = 3984u;
	current_object->direction = 768u;
	current_object->handler = scene_object_update;
	game->scene_object = current_object;
}

/* From scroll 20464 to end_position the object circles in x and z, its circle growing each frame. Removed at
   end_position. */
void scene_object_update(void)
{
	uint32_t direction = 0, radius = 0;
	uint16_t radius_x4 = 0;

	if (game->scroll_position < 20464u)
		return;
	if (current_object->scene_object_view.end_position <= game->scroll_position)
	{
		delete_current_object();
		return;
	}
	current_object->scene_object_view.radius_x4 += 4u;
	current_object->direction = (current_object->direction - 15) & 0x3FF;
	direction = current_object->direction;
	radius_x4 = current_object->scene_object_view.radius_x4;
	radius = radius_x4 >> 2;
/* bug kept: a radius_x4 of 32768 or more makes the radius negative */
	if (radius_x4 >= 0x8000u)
		radius |= 0xFFFF0000u;
	current_object->x = sine_table[direction] * radius + 0x5D00000u;
	current_object->z = 0x780000u - cosine_table[direction] * radius;
}

/* PLAYER_HELD_STILL: does nothing. */
void player_state_held_still(void)
{
}

/* player_state_stuck_on_object's substate */
enum { STUCK_BEGIN = 0, STUCK_WAIT, STUCK_SHAKE, STUCK_JUMP_OUT, STUCK_RESTART };

/* PLAYER_STUCK_ON_OBJECT: begin, wait, shake, jump out. In a zone the zone's state takes over. */
void player_state_stuck_on_object(uint32_t health_limit)
{
	check_zone_contact();
	if ((current_object->flags & FLAG_IN_ZONE) != 0u)
	{
		player_dispatch_state_again(check_player_contacts(health_limit));
		return;
	}
	switch (current_player->substate)
	{
	case STUCK_BEGIN:
	case STUCK_RESTART:
		player_stuck_on_object_begin();
		break;
	case STUCK_WAIT:
		player_stuck_on_object_wait();
		break;
	case STUCK_SHAKE:
		player_stuck_on_object_shake();
		break;
	case STUCK_JUMP_OUT:
		player_stuck_on_object_jump_out();
		break;
	}
	update_screen_position();
	find_floor();
	keep_player_on_screen(0u);
	add_player_to_lists();
	queue_sprite();
}

/* Puts the player on the touched object in its character's stuck frame, with a sign above it and a sound. */
void player_stuck_on_object_begin(void)
{
	const struct object *held_by = NULL;

	current_player->substate++;
	held_by = object_or_first(current_object->touched_by);
	current_object->x = held_by->x;
	current_object->y = held_by->y;
	current_object->y_int -= 32;
	current_player->previous_x = current_object->x;
	current_player->previous_y = current_object->y;
	current_object->sprite_frame = character_value(0x1A40u, 0x5180u, 0x35C8u);
	current_object->sprite_flags &= ~SPRITE_FLIP_X;
	use_normal_look();
	current_player->control_lock = 0u;
	current_object->flags |= FLAG_NO_EDGE_PUSH;
	set_floor_sprite_priority();
	current_player->escape_progress = 0;
	current_player->state_timer = 30;
	spawn_listed_sign(current_object->x_int, current_object->y_int, SIGN_STUCK, current_object->z_int - 40);
	play_sound(SOUND_STUCK);
	project_object();
}

/* Waits state_timer frames, then shakes with the animation restarted and the character's voice. */
void player_stuck_on_object_wait(void)
{
	if (current_player->state_timer-- > 1)
		return;
	current_player->substate++;
	restart_animation(4, 0u);
	play_character_voice(&voice_struggle);
}

/* Shaking free: a fast trackball pulled the right way adds to escape_progress (a slow one clears it); the
   struggle frames follow it. At 49152 the escape animation and sound. */
void player_stuck_on_object_shake(void)
{
	int32_t struggle = 0;
	const uint32_t *struggle_animations = NULL;

	set_speed_from_trackball_length();
	current_player->target_heading = angle_of_vector(current_player->trackball_y, current_player->trackball_x);
	if (current_object->speed_int < 256)
		current_player->escape_progress = 0;
	else if (current_player->target_heading >= 384 && current_player->target_heading <= 896)
		current_player->escape_progress += current_object->speed_int;
	if (current_player->escape_progress == 0)
	{
		current_object->animation = character_table(sonic_stuck_animation_data, ray_stuck_animation_data, mighty_stuck_animation_data);
		animate();
		return;
	}
	struggle = current_player->escape_progress / 16384;
	if (struggle > 2)
		struggle = 2;
	struggle_animations = character_table(sonic_stuck_struggle_animations_data, ray_stuck_struggle_animations_data, mighty_stuck_struggle_animations_data);
	current_object->animation = data_link(struggle_animations[struggle]);
	animate();
	if (current_player->escape_progress < 49152)
		return;
	current_player->substate++;
	start_animation(character_table(sonic_stuck_escape_animation_data, ray_stuck_escape_animation_data, mighty_stuck_escape_animation_data), 3, 0xFFu);
	play_sound(SOUND_BREAK_FREE);
}

/* When the escape animation ends the player bounces off by its character's bounce record 1 (direction,
   flip, animation). */
void player_stuck_on_object_jump_out(void)
{
	const void *bounce_records = NULL;
	const struct player_bounce_record *bounce = NULL;

	if (!animate().at_last_step)
		return;
	current_player->bounce_direction = 1u;
	bounce_records = character_table(sonic_bounce_records_data, ray_bounce_records_data, mighty_bounce_records_data);
	bounce = (const struct player_bounce_record *)bounce_records + current_player->bounce_direction;
	current_object->direction = bounce->direction;
	current_object->sprite_flags &= ~SPRITE_FLIP_X;
	current_object->sprite_flags |= bounce->sprite_flags;
	current_object->animation = record_at(bounce_records, bounce->animation_offset);
	face_movement_direction();
	current_object->speed = 0x2000000;
	current_object->speed_z = -0x1A000;
	current_player->bounce_speed_z = -0x1A000;
	current_player->bounce_step = 0xD000;
	current_player->bounce_speed_z += current_player->bounce_step;
	set_speed_from_direction();
	current_object->sprite_frame = current_object->animation->frames[1];
	current_object->animation_frame = 0u;
	current_object->animation_timer = 3;
	current_object->animation_speed = 3;
	current_player->state_timer = 20;
	current_object->flags &= ~FLAG_NO_EDGE_PUSH;
	current_player->state = PLAYER_BOUNCING;
	current_player->substate = 1u;
}

/* player_state_caught's substate */
enum { CAUGHT_START = 0, CAUGHT_PULLED_DOWN, CAUGHT_UNDER, CAUGHT_RESTART };

/* Goes under: a splash, hurt, drawn behind */
static void caught_go_under(void)
{
	struct object *effect = spawn_player_effect();

	if (effect != NULL)
	{
		effect->sprite_palette &= 0xBFFFu;
		effect->player_effect.depth_offset = 112;
	}
	current_player->state = PLAYER_HURT;
	current_player->substate = HURT_KNOCKED_BACK;
	current_object->speed_z = 0;
	current_object->direction = 512u;
	face_movement_direction();
	start_hurt_animation(0u);
	current_object->player_view.hurt_flash_period = 0xFFu;
	current_object->sprite_palette &= 0x1FFFu;
	current_object->sprite_palette |= 0x4000u;
	play_sound(SOUND_SPLASH);
	find_floor();
	project_object();
	queue_sprite();
}

/* PLAYER_CAUGHT: the caught player falls off the edge, then cries, pulled toward scene_object on the rope
   bridge (else sinking); once low enough it leaves a splash and goes hurt. */
void player_state_caught(void)
{
	const struct object *catcher = NULL;

	switch (current_player->substate)
	{
	case CAUGHT_START:
	case CAUGHT_RESTART:
		current_player->substate++;
		start_animation(character_table(sonic_near_edge_fall_animation_data, ray_near_edge_fall_animation_data, mighty_near_edge_fall_animation_data), 3, 0xFFu);
		current_object->sprite_flags &= ~(SPRITE_FLIP_X | SPRITE_ANCHOR);
		current_object->sprite_flags |= SPRITE_ANCHOR_FEET;
		current_object->speed_z = 0;
		current_object->speed = 0;
		current_object->speed_x = 0;
		current_object->speed_y = 0;
		use_normal_look();
		current_object->flags &= ~FLAG_ON_PLATFORM;
		current_object->flags &= ~FLAG_WAS_ON_PLATFORM;
		current_player->control_lock = 0u;
		/* fall through */
	case CAUGHT_PULLED_DOWN:
		if (current_object->animation_speed >= 0 && animate_and_move() != 0u)
		{
			current_object->animation_speed = -1;
			play_character_voice(&voice_yell);
		}
		if (game->current_game_mode == GAME_MODE_ROPE_BRIDGE)
		{
			catcher = game->scene_object;
			approach(&current_object->x, catcher->x, 6);
			approach(&current_object->y, catcher->y + ((uint32_t)current_object->player << 21), 6);
			approach(&current_object->z, catcher->z, 3);
		}
		else
			current_object->z += 0x84000;
		if (current_object->z_int >= 1224)
			current_player->substate++;
		find_floor();
		project_object();
		queue_sprite();
		return;
	case CAUGHT_UNDER:
		caught_go_under();
		return;
	}
}

/* Moves a player not yet over a pit 12 further in from its edge */
static void move_in_from_edge(void)
{
	uint16_t edge = current_player->ledge_side;

	if (edge == 4u)
		edge = (uint8_t)current_player->ledge_direction;
	switch (edge)
	{
	case 0:
	case 4:
		current_object->y_int -= 12;
		break;
	case 1:
		current_object->x_int += 12;
		break;
	case 2:
		current_object->y_int += 12;
		break;
	case 3:
		current_object->x_int -= 12;
		break;
	}
}

/* The player starts to sink into the pit. */
static void start_sinking(void)
{
	struct object *effect = NULL;
	int32_t sink_z = 0;
	uint32_t i = 0;

	current_player->substate = 0xFFu;
	use_normal_look();
	current_player->state_timer = 30;
	current_object->sprite_flags &= ~SPRITE_ANCHOR;
	current_object->sprite_flags |= SPRITE_ANCHOR_FEET;
	current_object->sprite_palette &= 0x9FFFu;
	current_object->sprite_palette |= 0x2000u;
	if (current_player->previous_state != PLAYER_FALLING_INTO_PIT)
		move_in_from_edge();
	sink_z = current_floor_block()->type_index == 34u ? 0x1D80000 : 0x200000;
	current_object->floor_z = sink_z;
	current_object->z = sink_z;
	start_animation(character_table(sonic_pit_sinking_animation_data, ray_pit_sinking_animation_data, mighty_pit_sinking_animation_data), 4, 0xFFu);
	effect = spawn_player_effect();
	if (effect != NULL)
	{
		effect->sprite_palette &= 0x9FFFu;
		effect->sprite_palette |= 0x2000u;
		effect->player_effect.depth_offset = 112;
		effect->x_int -= 16;
		effect->handler = sinking_effect_update;
	}
	/* the clip entries cut the player at the floor */
	for (i = 0; i < 2; i++)
		set_clip_entry(&current_player->clips[i]);
	play_sound(SOUND_SPLASH);
}

/* Queues the player between its two clip entries, cut at the floor's screen y */
static void queue_cut_at_floor(void)
{
	uint32_t point_x = current_object->x;
	uint32_t point_y = current_object->y;

	project_point(current_object->floor_z, &point_x, &point_y);
	current_player->clips[0].sprite_frame = point_y;
	current_player->draw_depth = screen_y_at(current_object, current_object->floor_z);
	current_object = &current_player->clips[1];
	queue_sprite_at_depth(current_player->draw_depth);
	current_object = object_cursor;
	queue_sprite_at_depth(current_player->draw_depth);
	current_object = &current_player->clips[0];
	queue_sprite_at_depth(current_player->draw_depth);
}

/* PLAYER_SINKING: sinks into the floor with its animation, an effect and a sound; it slides along y and after
   30 frames goes down, cut at the floor. 32 under its floor it loses 8 health. */
void player_state_sinking(void)
{
	if (current_player->substate == 0u)
		start_sinking();
	animate();
	if (current_player->state_timer-- <= 1)
	{
		current_player->state_timer = 0;
		current_object->z += 0xA000;
	}
	current_object->y += 0x18000;
	project_object();
	if ((int16_t)(current_object->floor_z_int + 32) <= current_object->z_int)
	{
		lose_8_health();
		return;
	}
	queue_cut_at_floor();
}

/* The effect of a sinking player: slides along y with the player and plays its animation once, then is
   removed. */
void sinking_effect_update(void)
{
	current_object->y += 0x18000;
	if (animate().at_last_step)
	{
		delete_current_object();
		return;
	}
	project_object();
	queue_sprite_at_depth((uint16_t)(current_object->screen_y + current_object->player_effect.depth_offset));
}

/* player_state_knocked_off's substate */
enum { KNOCKED_OFF_START = 0, KNOCKED_OFF_FLY, KNOCKED_OFF_RESTART };

/* PLAYER_KNOCKED_OFF: with health left, player_knocked_off_start and then player_knocked_off_fly; with none,
   dying. */
void player_state_knocked_off(void)
{
	switch (current_player->substate)
	{
	case KNOCKED_OFF_START:
	case KNOCKED_OFF_RESTART:
		current_player->substate++;
		if (current_object->health != 0)
		{
			player_knocked_off_start();
			return;
		}
		current_player->state = PLAYER_DYING;
		current_player->substate = 0u;
		player_dispatch_state_again(0u);    /* dying takes nothing */
		return;
	case KNOCKED_OFF_FLY:
		player_knocked_off_fly();
		return;
	}
}

/* Knocked off: 600 frames invulnerable, a hop and a push along the toucher's direction (both halved on a slow
   floor), a sound and the character's cry, the hurt animation and flash; then player_knocked_off_fly. */
void player_knocked_off_start(void)
{
	int32_t push = 0;
	const struct object *toucher = NULL;

	current_player->invulnerable_timer = 600;
	current_object->flags &= ~FLAG_HOLD_HEADING;
	current_player->control_lock = 0u;
	current_player->mishap_flag = 0xFFu;
	current_player->hurt_contact_delay = 10;
	current_object->speed_z = -0x80000;
	if (current_object->floor_type == FLOOR_SLOW)
		current_object->speed_z >>= 1;
	toucher = object_or_first(current_object->touched_by);
	push = current_object->floor_type == FLOOR_SLOW ? 0x20000 : 0x40000;
	current_object->direction = toucher->direction;
	current_object->speed = push << 8;
	switch (current_object->direction)
	{
	case 0:
		current_object->speed_x = 0;
		current_object->speed_y = -push;
		break;
	case 256:
		current_object->speed_x = push;
		current_object->speed_y = 0;
		break;
	case 512:
		current_object->speed_x = 0;
		current_object->speed_y = push;
		break;
	default:
		current_object->speed_x = -push;
		current_object->speed_y = 0;
		break;
	}
	face_movement_direction();
	play_sound(SOUND_KNOCKED_OFF);
	play_character_voice(&voice_knocked_off);
	start_hurt_animation(0u);
	current_object->player_view.hurt_flash_period = 3u;
	current_object->player_view.hurt_flash_timer = 3u;
	current_object->player_view.hurt_flash_on = 0u;
	player_knocked_off_fly();
}

/* The knocked-off player flies (a quarter of the gravity on a slow floor), the second hurt frame once falling;
   below the screen it loses 8 health. */
void player_knocked_off_fly(void)
{
	fly_a_frame(current_object->floor_type == FLOOR_SLOW ? GRAVITY / 4 : GRAVITY);
	find_floor();
	if (current_object->animation_frame == 0u && current_object->speed_z_int >= 0)
	{
		current_object->animation_frame++;
		show_hurt_step();
	}
	project_object();
	if (current_object->screen_y >= 288)
		lose_8_health();
	queue_sprite_at_floor();
}
