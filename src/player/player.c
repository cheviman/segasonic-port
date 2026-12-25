/**
 *    Name:        player/player.c
 *    Description: the player: starting, joining, resetting and placing a player, player_update, the movement (screen edges, trackball, turning, jumps, walls), the shadow, the floor checks, the restart point, the checks of every frame, and check_player_contacts (what touching each kind of object does)
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* an object a player's attack hit: the flag the player uses to attack */
#define OBJECT_HIT 0x40u

/* floor_z: none under the player, and past which the floor is a pit */
#define NO_FLOOR_Z 0x8000000
#define NO_FLOOR_Z_INT 2048
#define PIT_Z_INT 2047

/* the fastest a player runs and climbs (speed, 16.16) */
#define MAX_SPEED 0x5000000
#define MAX_CLIMB_SPEED 0x3000000

/* sink_depth of a player that drowns */
#define SINK_DEATH_DEPTH 0x2000

/* substates that start a state at a phase */
enum state_phase
{
	OVER_EDGE_JUMPED = 1,
	HURT_PADDED_WALL = 1,
	CLIMB_ON_WALL = 3,
	HURT_ELECTRIC = 7,
};

#define CATAPULT_FIRED 1u
#define ROD_GRABBABLE_ANGLE 768u
#define TUMBLE_EFFECT_END_FRAME 11

/* restart_point's kinds: a map place (two of them) or a screen point on the ground */
enum restart_kind
{
	RESTART_MAP = 0,
	RESTART_SCREEN = 1,
	RESTART_MAP_2 = 2,
};

/* player_path_step's flags */
#define PATH_JUMP 1u
#define PATH_PASS_BY 2u

/* the characters' voices, by character: Sonic, Ray, Mighty */
static const enum sound_id join_voices[3] = {SOUND_SONIC_JOIN, SOUND_RAY_JOIN, SOUND_MIGHTY_JOIN};
static const enum sound_id return_voices[3] = {SOUND_SONIC_RESTART, SOUND_RAY_RESTART, SOUND_MIGHTY_RESTART};
static const enum sound_id edge_voices[3] = {SOUND_SONIC_SCREEN_EDGE, SOUND_RAY_SCREEN_EDGE, SOUND_MIGHTY_SCREEN_EDGE};
static const enum sound_id sink_voices[3] = {SOUND_SONIC_CRY, SOUND_RAY_CRY, SOUND_MIGHTY_CRY};

/* One of three: by character (another object's than the current) or by player number (0, 1, else the third). */
static uint32_t pick_of_three(uint32_t index, uint32_t first, uint32_t second, uint32_t third)
{
	if (index == 0u)
		return first;
	return index == 1u ? second : third;
}

/* The state of a player that does not play: waiting to join, or not playing for the third player on a 2-player
   cabinet. */
static uint8_t out_of_game_state(void)
{
	if ((game->cabinet_config & 1u) == 0u && current_object->player == 2u)
		return PLAYER_NOT_PLAYING;
	return PLAYER_WAITING_TO_JOIN;
}

/* Changes the player's state, keeping the one it leaves in previous_state. */
static void change_state_keeping_previous(uint8_t state)
{
	current_player->previous_state = current_player->state;
	current_player->state = state;
}

/* The floor_types record of the floor the player is on. */
static const struct floor_attribute_record *current_floor_attribute(void)
{
	return record_at(floor_types_data, current_object->floor_attribute);
}

/* Takes back this frame's move: the previous x and y, floor block and floor height. */
static void return_to_previous_floor(void)
{
	current_object->x = current_player->previous_x;
	current_object->y = current_player->previous_y;
	current_object->floor_block = current_object->previous_floor_block;
	current_object->floor_z = current_object->previous_floor_z;
}

/* Stops the player dead, with 3 frames of free turning. */
static void halt_player(void)
{
	current_object->speed = 0;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_player->free_turn_timer = 3u;
	current_object->flags |= FLAG_HALTED;
}

/* Bounces the player off toward side 'direction'. Bug kept: bounce_speed_z loses its low byte here. */
static void start_bounce(uint8_t direction)
{
	current_player->bounce_direction = direction;
	current_player->bounce_speed_z &= ~0xFF;
	current_player->state = PLAYER_BOUNCING;
	current_player->substate = 0u;
}

/* Player 1's object starts: player = 0, then player_start. */
void player_1_start(void)
{
	current_object->player = 0u;
	player_start();
}

/* Player 2's object starts: player = 1, then player_start. */
void player_2_start(void)
{
	current_object->player = 1u;
	player_start();
}

/* Player 3's object starts: player = 2, then player_start. */
void player_3_start(void)
{
	current_object->player = 2u;
	player_start();
}

/* A new game for the player object: links it with its player (current_player), health = starting_health,
   no rings, kind = its character, not playing yet, two full-screen clip entries; in_game 1 when try_join
   succeeds. Next comes player_start_stage. */
void player_start(void)
{
	uint32_t i = 0;

	take_current_player();
	game->unused_player_start_byte = 3u;
	current_player->joined_health_setting = game->health_setting;
	current_player->object = current_object;
	memset(&current_object->player_view, 0, sizeof current_object->player_view);
	current_object->player_view.block = current_player;
	/* what the attract mode leaves there: hurt before it sets these, the first player stays in the flash's palette */
	if (current_object->player == 0u)
	{
		current_object->player_view.hurt_flash_on = 0x2Du;
		current_object->player_view.hurt_flash_period = 1u;
	}
	current_object->health = game->starting_health;
	current_object->handler = player_start_stage;
	current_player->state = out_of_game_state();
	current_player->stages_reached = 1u;
	current_player->path_request = 0u;
	current_player->unused_start_byte = 0u;
	current_player->rings = 0u;
	current_player->is_joining = 0u;
	current_player->ending_done = 0u;
	current_player->ending_step = 0u;
	current_player->rings_to_health = 0;
	current_object->kind = current_object->player;
	for (i = 0; i < 2; i++)
		set_clip_entry(&current_player->clips[i]);
	current_player->in_game = 0;
	if (try_join() != 0u)
		current_player->in_game = 1;
}

/* Makes player_update the handler, for a player already in the stage (reset_objects_from_list sets it). */
void player_resume(void)
{
	current_object->handler = player_update;
}

/* The handler of a player who paid to join: the character select (player_select_character) until it is done,
   except during the game's own character select; then player_reset_joined. */
void player_join(void)
{
	take_current_player();
	if (game->current_game_mode != GAME_MODE_CHARACTER_SELECT || game->game_mode != GAME_MODE_CHARACTER_SELECT)
	{
		game->player_statuses[current_object->player] = STATUS_JOINING;
		player_select_character();
		if (current_player->substate != 0u)
			return;
	}
	current_object->handler = player_reset_joined;
	player_reset_joined();
}

/* The player's handler at a stage start: marked as starting a stage, no rings of the stage yet, the HUD
   (player_hud_init), then player_restart. */
void player_start_stage(void)
{
	take_current_player();
	current_object->flags |= FLAG_STAGE_START;
	current_player->flags &= ~PLAYER_FLAG_JOINED;
	current_player->stage_rings = 0u;
	player_hud_init();
	player_restart();
}

/* The handler set for a player that comes back after losing health (off screen, sunk, fallen):
   player_restart without the stage-start flag. */
void player_respawn(void)
{
	current_object->flags &= ~FLAG_STAGE_START;
	player_restart();
}

/* Restarts the player: in a game (in_game above 0) player_reset; otherwise it does not play: in_game 0,
   out_of_game_state, player_update as its handler. */
void player_restart(void)
{
	take_current_player();
	current_player->flags &= ~PLAYER_FLAG_JOINED;
	if (current_player->in_game > 0)
	{
		player_reset();
		return;
	}
	current_player->previous_z &= ~0xFF;
	current_player->in_game = 0;
	current_player->state = out_of_game_state();
	current_object->handler = player_update;
}

/* After joining: marked as joined, health = starting_health, rings_to_health 0 and, unless a stage exit
   is under way, unused_player_flags and players_finished cleared for it; then player_reset. */
void player_reset_joined(void)
{
	current_object->flags &= ~FLAG_STAGE_START;
	take_current_player();
	current_player->flags |= PLAYER_FLAG_JOINED;
	current_object->health = game->starting_health;
	current_player->rings_to_health = 0;
	if (game->stage_exit_started == 0u)
	{
		game->unused_player_flags[current_object->player] = 0u;
		game->players_finished[current_object->player] = 0u;
	}
	player_reset();
}

/* Clears what a restart leaves behind: speeds, floor, walk, path, timers and what the player was doing. */
static void clear_player_motion(void)
{
	current_object->speed = 0;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_object->speed_z = 0;
	current_object->sprite_layer = 0u;
	current_object->z = 0;
	current_player->previous_z = NO_FLOOR_Z;
	current_player->trackball_x = 0;
	current_player->trackball_y = 0;
	current_player->substate = 0u;
	current_player->control_lock = 0u;
	current_player->hit_stop = 0u;
	current_player->ignore_screen_edges = 0u;
	current_player->walk_cycle = 0;
	current_player->walk_pending_x = 0;
	current_player->walk_pending_y = 0;
	current_object->previous_floor_block = 0;
	current_object->screen_x = 0;
	current_object->screen_y = 0;
	current_player->path = 0u;
	current_player->mishap_flag = 0u;
	current_player->scene_step_seen = 0u;
	current_player->speed_scale = 0u;
	current_player->goal_step = 0u;
	current_player->entry_step = 0u;
	current_player->zone_sign_spawned = 0u;
	current_player->flags &= PLAYER_FLAG_JOINED;
	current_player->unused_reset_word = 0u;
	current_player->ridden_object = NULL;
	current_player->splash_zone = 0u;
	current_player->was_in_splash_zone = 0u;
	current_player->stage_b_path_done = 0u;
	current_player->hurt_contact_delay = 0;
	current_player->stall_frames = 0;
	current_player->state = PLAYER_STANDING;
	current_player->enter_on_respawn = 0u;
}

/* Resets the player for a start or a respawn: speeds, movement, path and timers cleared, standing, 120
   frames invulnerable and blinking unless a stage starts, the stage's palette for its character; plays its
   character's join or return voice unless a stage starts or the character select runs; then player_place. */
void player_reset(void)
{
	current_object->sprite_palette &= 0x5FFFu;
	current_player->invulnerable_timer = 0;
	current_object->flags &= ~FLAG_BLINKING;
	if ((current_object->flags & FLAG_STAGE_START) == 0u)
	{
		current_player->invulnerable_timer = 120;
		current_object->flags |= FLAG_BLINKING;
	}
	current_object->sprite_flags = 0x104u;
	current_object->sprite_frame = 0xCF0u;
	current_object->sprite_scale = 0x100;
	current_object->flags &= (FLAG_STAGE_START | FLAG_BLINKING);
	clear_player_motion();
	if (game->game_in_progress != 0u && (current_object->flags & FLAG_STAGE_START) != 0u)
		current_player->enter_on_respawn = 0xFFu;
	current_player->facing = 8u;
	current_player->target_heading = 512u;
	current_player->heading = 512u;
	current_player->facing_angle = 512u;
	current_object->hitbox_size_x = 8u;
	current_object->hitbox_size_y = 0u;
	current_object->hitbox_height = 24u;
	current_player->grey_screen_request = 0u;
	current_player->unused_reset_byte = 120u;
	current_player->sink_depth = 0x100;
	current_player->free_turn_timer = 2u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 10;
	current_object->animation_frame = 0u;
	current_object->animation_timer = 0;
	current_object->animation = (const void *)sonic_walking_animations_data;
	/* three palette lists a stage, one a character */
	current_object->player_view.palette_list = data_link(player_palette_lists[game->stage * 3u + current_object->kind]);
	current_object->sprite_palette = current_object->player_view.palette_list->normal_palette;
	if ((current_object->flags & FLAG_STAGE_START) != 0u || game->current_game_mode == GAME_MODE_CHARACTER_SELECT)
	{
		player_place();
		return;
	}
	if ((current_player->flags & PLAYER_FLAG_JOINED) != 0u)
		play_sound(join_voices[current_object->kind]);
	else
		play_sound(return_voices[current_object->kind]);
	player_place();
}

/* The player takes its place on its floor: drawn from there, in the lists, with its HUD; one that has just
   joined outside a stage exit and stage 8's opening gets mishap_flag. */
static void show_placed_player(void)
{
	current_player->previous_z = current_object->floor_z;
	current_object->previous_floor_z = current_object->floor_z;
	project_object();
	current_player->screen_x_int = current_object->projected_x;
	current_player->screen_x_fraction = 0u;
	remember_platform();
	add_player_to_lists();
	player_hud_start();
	if (game->stage_exit_started == 0u && game->event_0d_active == 0u && (current_player->flags & PLAYER_FLAG_JOINED) != 0u)
		current_player->mishap_flag = 0xFFu;
}

/* Places the player at its restart point on its floor (start_climb_at_spawn on a wall) and sets
   entry_status and player_status: entering over a pit or while touched or in a zone, waiting for the
   scene (set_player_entry_by_scene), else playing, staying the handler while it waits; then
   add_player_to_lists and player_hud_start. */
void player_place(void)
{
	uint8_t entry_status = STATUS_ENTERING;
	handler_function handler = player_place;
	uint32_t climb_scale = 0;

	take_current_player();
	/* start_climb_at_spawn takes what find_floor returns: the restart point's offset when no block
	   was searched */
	climb_scale = place_player_at_restart_point();
	find_floor_handing_back(&climb_scale, NULL);
	current_object->z = current_object->floor_z;
	current_player->substate = 0u;
	current_player->state = PLAYER_STANDING;
	start_climb_at_spawn(climb_scale);
	if (current_object->floor_z_int < PIT_Z_INT)
	{
		if (current_player->previous_z_int == NO_FLOOR_Z_INT)
			entry_status = STATUS_PLAYING;
		else if ((current_object->flags & FLAG_TOUCHED) == 0u && (current_object->flags & FLAG_IN_ZONE) == 0u)
		{
			entry_status = STATUS_PLAYING;
			handler = player_update;
		}
	}
	current_object->handler = handler;
	current_player->entry_status = entry_status;
	set_player_entry_by_scene();
	game->player_statuses[current_object->player] = current_player->entry_status;
	game->player_status_spare = 0u;
	current_object->flags &= ~FLAG_WAITING;
	if (current_player->entry_status != STATUS_WAITING)
	{
		show_placed_player();
		return;
	}
	current_object->flags |= FLAG_WAITING;
	check_player_stalled();
	if (current_player->state != PLAYER_HURT)
	{
		show_placed_player();
		return;
	}
	current_object->handler = player_update;
	current_player->entry_status = STATUS_PLAYING;
	game->player_statuses[current_object->player] = current_player->entry_status;
}

/* The player object's handler: the hurt output and the HUD, invulnerable_timer counting down to -1, the
   entry path, goal and scene checks that force states, then the code of its state. The health_limit the
   HUD drawing leaves goes on to that code: see check_player_contacts. */
void player_update(void)
{
	uint16_t health_limit = 0;

	take_current_player();
	current_object->flags &= ~FLAG_STAGE_START;
	game->skip_player_summary = 0u;
	update_hurt_output();
	health_limit = player_hud_update();
	current_player->invulnerable_timer--;
	if (current_player->invulnerable_timer < 0)
		current_player->invulnerable_timer = -1;
	check_stage_entry_path();
	check_player_reached_goal();
	check_scene_states();
	player_dispatch_state(health_limit);
}

/* Set by player_dispatch_state_again, read by player_dispatch_state's loop. */
static struct
{
	bool asked;
	uint16_t health_limit;
} state_again;

/* A state that hands the player on to another one asks for it as its last act: player_dispatch_state
   runs it once the state has returned. */
void player_dispatch_state_again(uint16_t health_limit)
{
	state_again.asked = true;
	state_again.health_limit = health_limit;
}

/* One state of the player's: player_move for the moving ones, its own function for each other. */
static void player_run_state(uint16_t health_limit)
{
	switch (current_player->state)
	{
	case PLAYER_STANDING:
	case PLAYER_WALKING:
	case PLAYER_FALLING:
	case PLAYER_JUMPING:
	case PLAYER_SKIDDING:
	case PLAYER_RUNNING:
	case PLAYER_RUNNING_FAST:
	case PLAYER_HOPPING:
	case PLAYER_MOVING_2:
		player_move(health_limit);
		return;
	case PLAYER_INACTIVE:
		player_state_inactive();
		return;
	case PLAYER_TEETERING:
		player_state_teetering();
		return;
	case PLAYER_FALLING_OFF_EDGE:
		player_state_falling_off_edge();
		return;
	case PLAYER_OVER_EDGE:
		player_state_over_edge();
		return;
	case PLAYER_DROPPING:
		player_state_dropping();
		return;
	case PLAYER_FALLING_INTO_PIT:
		player_state_falling_into_pit();
		return;
	case PLAYER_CLIMBING:
		player_state_climbing(health_limit);
		return;
	case PLAYER_WAITING_TO_JOIN:
	case PLAYER_NOT_PLAYING:
		player_state_not_playing();
		return;
	case PLAYER_HURT:
		player_state_hurt(health_limit);
		return;
	case PLAYER_BOUNCING:
		player_state_bouncing();
		return;
	case PLAYER_LAUNCHED:
	case PLAYER_LAUNCHED_2:
	case PLAYER_LAUNCHED_3:
	case PLAYER_LAUNCHED_4:
		player_state_launched();
		return;
	case PLAYER_HELD:
		player_state_held(health_limit);
		return;
	case PLAYER_DYING:
		player_state_dying();
		return;
	case PLAYER_STAGE_SCENE:
		player_state_stage_scene(health_limit);
		return;
	case PLAYER_SCENE_THROWN:
		player_state_scene_thrown(health_limit);
		return;
	case PLAYER_INACTIVE_2:
		player_state_inactive_unused();
		return;
	case PLAYER_SHORT_ANIMATION:
		player_state_short_animation();
		return;
	case PLAYER_OPENING_SCENE:
		player_state_opening_scene();
		return;
	case PLAYER_STUCK:
		player_state_stuck();
		return;
	case PLAYER_INTRO_TURN:
		player_state_intro_turn(health_limit);
		return;
	case PLAYER_BLOWN_AWAY:
		player_state_blown_away();
		return;
	case PLAYER_TUMBLING:
		player_state_tumbling(health_limit);
		return;
	case PLAYER_STAGE_EXIT:
		player_state_stage_exit(health_limit);
		return;
	case PLAYER_IN_ZONE:
		player_state_in_zone(health_limit);
		return;
	case PLAYER_CONTINUE:
		player_state_continue();
		return;
	case PLAYER_OUT_OF_GAME:
		player_state_out_of_game();
		return;
	case PLAYER_FLOOR_8_SEQUENCE:
		player_state_floor_8_sequence();
		return;
	case PLAYER_PULLED:
		player_state_pulled();
		return;
	case PLAYER_CLIMBING_OBJECT:
		player_state_climbing_object();
		return;
	case PLAYER_SWEPT_AWAY:
		player_state_swept_away();
		return;
	case PLAYER_TRIPPED:
		player_state_tripped();
		return;
	case PLAYER_ENTERING_STAGE:
		player_state_entering_stage(health_limit);
		return;
	case PLAYER_FINAL_STAGE:
		player_state_final_stage();
		return;
	case PLAYER_STUCK_ON_OBJECT:
		player_state_stuck_on_object(health_limit);
		return;
	case PLAYER_HELD_STILL:
		player_state_held_still();
		return;
	case PLAYER_GAME_OVER:
		player_state_game_over();
		return;
	case PLAYER_STUNNED:
		player_state_stunned(health_limit);
		return;
	case PLAYER_CAUGHT:
		player_state_caught();
		return;
	case PLAYER_CARRIED_OFF:
		player_state_carried_off(health_limit);
		return;
	case PLAYER_TRAPPED:
		player_state_trapped(health_limit);
		return;
	case PLAYER_SINKING:
		player_state_sinking();
		return;
	case PLAYER_CHOOSING_CHARACTER:
		player_state_choosing_character();
		return;
	case PLAYER_RIDING:
		player_state_riding();
		return;
	case PLAYER_KNOCKED_OFF:
		player_state_knocked_off();
		return;
	case PLAYER_STAGE_B_SEQUENCE:
		player_state_stage_b_sequence(health_limit);
		return;
	case PLAYER_YOU_FAILED:
		player_state_you_failed();
		return;
	}
}

/* Runs the code of the player's state: player_move for the moving states, a function of its own for each
   other state. A state that hands the player on to another one asks for it (player_dispatch_state_again)
   and this loops, so the new state runs in the same frame. Nothing bounds the turns: while player_move
   steers nothing (control lock, pushed out, in the air) a state that called it can run again.
   health_limit is what the HUD left: it goes through the states to check_player_contacts (with health
   settings 1-3 and two or more playing it shows: a bug kept). */
void player_dispatch_state(uint16_t health_limit)
{
	for (;;)
	{
		state_again.asked = false;
		player_run_state(health_limit);
		if (!state_again.asked)
			return;
		health_limit = state_again.health_limit;
	}
}

/* Off screen (but in stage 8 before scroll 16384) the player loses 8 health and respawns, or dies when
   that empties it; stage 5 only respawns it. Near an edge it sets screen_edge, says its edge voice once
   with 2 or more players in the stage's range, is pushed back and, on edges the scroll pushes, moves
   with the camera. Returns what the player's next check_player_contacts takes as health_limit: the one
   it came with, or what was last worked out here. */
uint16_t keep_player_on_screen(uint16_t health_limit)
{
	int16_t base_x = 0, base_y = 0;
	uint16_t edge = 0, scroll_direction = 0, direction_row = 0;
	uint32_t slope_direction = 0, slope_factor = 0, slope_speed = 0, push_y = 0;
	const struct edge_voice_scroll_range *voice_range = NULL;

	if (game->nearby_floor_blocks_locked != 0u || (current_object->flags & FLAG_ON_PATH) != 0u)
		return health_limit;
	health_limit = current_object->sprite_offset_y;
	base_x = current_object->screen_x - current_object->sprite_offset_x;
	base_y = current_object->screen_y - current_object->sprite_offset_y;
	if ((game->stage != 8u || game->scroll_position >= 16384u) && ((uint16_t)(base_x + 0x10u) >= 0x160u || (uint16_t)(base_y + 0xE0u) >= 0x1E0u))
	{
		if (game->stage != 5u)
			lose_8_health();
		else
			current_object->handler = player_respawn;
		return health_limit;
	}
	if ((current_object->flags & FLAG_NO_EDGE_PUSH) != 0u || current_player->ignore_screen_edges != 0u || current_object->floor_z_int >= PIT_Z_INT)
		return health_limit;
	if (base_x <= 16)
		edge = SIDE_X_MIN;
	else if (base_x >= 296)
		edge = SIDE_X_MAX;
	else
	{
		if (current_player->state == PLAYER_JUMPING)
			base_y -= 9;
		base_y += current_object->floor_z_int - current_object->z_int;
		if (base_y <= 32)
			edge = SIDE_Y_MIN;
		else if (base_y >= 208)
			edge = SIDE_Y_MAX;
		else
			return health_limit;
	}
	current_player->screen_edge = edge;
	if ((current_player->flags & PLAYER_FLAG_EDGE_VOICE) == 0u)
	{
		voice_range = &edge_voice_scroll_ranges[game->stage];
		if ((uint16_t)(game->scroll_position - voice_range->start) < voice_range->length && game->players_in_play >= 2)
		{
			play_sound(edge_voices[current_object->kind]);
			current_player->flags |= PLAYER_FLAG_EDGE_VOICE;
		}
	}
	slope_factor = 0u;
	if ((current_object->floor_slope | current_object->floor_type) != 0u)
		slope_factor = floor_slope_factors[current_object->floor_slope * 2u];
	compute_camera_slope_speed(slope_factor);
	if (game->camera_slope_speed == 0u)
		return push_player_from_screen_edge();
	scroll_direction = game->camera_scroll_direction;
	direction_row = ((uint8_t)scroll_direction != 0u ? 4u : 0u) + (scroll_direction >> 8);
	if (screen_edge_scroll_carry_flags[direction_row * 4u + current_player->screen_edge] >= 0)
		return push_player_from_screen_edge();
	push_player_from_screen_edge();
	slope_direction = (int16_t)game->camera_slope_direction;
	slope_speed = game->camera_slope_speed >> 14;
	current_object->x += (int32_t)(sine_table[slope_direction] * slope_speed) >> 8;
	current_player->previous_x = current_object->x;
	push_y = (int32_t)(cosine_table[slope_direction] * slope_speed) >> 8;
	current_object->y -= push_y;
	current_player->previous_y = current_object->y;
	return push_y;
}

/* Pushes the player 2 pixels along the angle screen_edge_push_directions gives for screen_edge; when its
   direction is not within a quarter turn after that entry's direction, it first goes back to its
   previous position, floor block and floor_z. Returns the step's y, negated: what check_player_contacts
   takes next as health_limit. */
uint16_t push_player_from_screen_edge(void)
{
	const struct screen_edge_push *push = &screen_edge_push_directions[current_player->screen_edge];
	int32_t step_x = 0, step_y = 0;

	if (((current_object->direction - push->limit_direction) & 0x3FFu) >= 0x101u)
		return_to_previous_floor();
	polar_to_xy(push->push_direction, 512u, &step_x, &step_y);
	current_object->x += step_x;
	current_object->y += step_y;
	current_player->previous_x = current_object->x;
	current_player->previous_y = current_object->y;
	return -step_y;
}

/* Turns the camera's movement (camera_velocity_x/y) into scroll_drift_speed and scroll_drift_direction
   for floor block block: on a flat block its length and angle (y counting double), on a slope y slowed
   by the slope's factor and the block's own direction; also camera_scroll_direction. Skipped when block
   and velocity are unchanged. */
void compute_scroll_drift(const struct floor_block *block)
{
	int32_t divisor = 0;
	uint32_t vx = 0, vy = 0;

	if (game->scroll_drift_block == block && game->scroll_drift_vx == (uint32_t)game->camera_velocity_x && game->scroll_drift_vy == (uint32_t)game->camera_velocity_y)
		return;
	game->unused_drift_byte = 0u;
	game->scroll_drift_block = block;
	if (block->slope == 0u)
	{
		vx = game->camera_velocity_x >> 5;
		vy = game->camera_velocity_y >> 4;
		game->scroll_drift_speed = square_root(vx * vx + vy * vy) << 13;
		game->scroll_drift_direction = (angle_of_vector(game->camera_velocity_y >> 8, game->camera_velocity_x >> 9) + 0x80u) & 0x3FFu;
	}
	else
	{
		divisor = floor_slope_factors[block->slope * 2u];
		if (divisor < 0)
			divisor = -divisor;
		vy = game->camera_velocity_y;
		divisor += 0x10000u;
		game->unused_drift_divisor = divisor;
		vy = divide_s32(vy << 11, divisor);
		vx = game->camera_velocity_x >> 5;
		game->scroll_drift_speed = square_root(vx * vx + vy * vy) << 13;
		game->scroll_drift_direction = block->travel_direction << 8;
	}
	game->camera_scroll_direction = angle_of_vector(game->camera_velocity_y >> 5, game->camera_velocity_x >> 5);
	game->scroll_drift_vx = game->camera_velocity_x;
	game->scroll_drift_vy = game->camera_velocity_y;
}

/* The slip effect player_state_dropping spawns: animates and is deleted when its animation is back at
   frame 0; drawn on top when its direction (the ledge_side) is SIDE_Y_MAX or more, else under
   everything. */
void slip_effect_update(void)
{
	animate();
	if (current_object->animation_frame == 0u)
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	if ((int16_t)current_object->direction >= SIDE_Y_MAX)
	{
		queue_sprite_in_bucket(0u);
		return;
	}
	queue_sprite_in_bucket(255u);
}

/* The length of (x, y), squared, as the game measures speeds: the root cut to 16 bits and squared again. */
static uint32_t squared_length(uint32_t x, uint32_t y)
{
	const uint32_t length = square_root(x * x + y * y);

	return length * length;
}

/* Sets the player's speed from its trackball: the length of (trackball_x, trackball_y) squared, at most
   MAX_SPEED, along its angle (direction = angle + 128), then speed_x and speed_y
   (set_speed_from_direction). */
uint16_t set_speed_from_trackball(void)
{
	uint32_t speed = 0, angle = 0;

	read_player_trackball();
	speed = squared_length(current_player->trackball_x, current_player->trackball_y);
	if ((int32_t)speed > MAX_SPEED)
		speed = MAX_SPEED;
	current_object->speed = speed;
	angle = angle_of_vector(current_player->trackball_y, current_player->trackball_x);
	current_object->direction = (angle + 0x80u) & 0x3FFu;
	return set_speed_from_direction();
}

/* As set_speed_from_trackball for climbing: speed at most MAX_CLIMB_SPEED and direction the trackball's angle
   itself. */
uint32_t set_climb_speed_from_trackball(void)
{
	uint32_t speed = 0;

	read_player_trackball();
	speed = squared_length(current_player->trackball_x, current_player->trackball_y);
	if ((int32_t)speed > MAX_CLIMB_SPEED)
		speed = MAX_CLIMB_SPEED;
	current_object->speed = speed;
	current_object->direction = angle_of_vector(current_player->trackball_y, current_player->trackball_x);
	return set_speed_from_direction();
}

/* Sets the speed from the trackball (set_speed_from_trackball) and adds to ledge_pullback the part of it
   that points back from the ledge on ledge_side (SIDE_NONE: none). */
uint16_t update_ledge_pullback(void)
{
	const uint16_t cos_speed = set_speed_from_trackball();

	switch (current_player->ledge_side)
	{
	case SIDE_Y_MIN:
	case 5:
		if (current_object->speed_y_int >= 0)
			current_player->ledge_pullback += current_object->speed_y_int;
		break;
	case SIDE_X_MAX:
		if (current_object->speed_x_int < 0)
			current_player->ledge_pullback -= current_object->speed_x_int;
		break;
	case SIDE_Y_MAX:
		if (current_object->speed_y_int < 0)
			current_player->ledge_pullback -= current_object->speed_y_int;
		break;
	case SIDE_X_MIN:
		if (current_object->speed_x_int >= 0)
			current_player->ledge_pullback += current_object->speed_x_int;
		break;
	}
	return cos_speed;
}

/* Which side of its previous floor block the object has gone past, SIDE_NONE while still inside. */
int16_t get_ledge_side(void)
{
	const struct floor_block *block = floor_block_at_offset(current_object->previous_floor_block);

	if (current_object->x < block->x_min)
		return SIDE_X_MIN;
	if (current_object->x > block->x_max)
		return SIDE_X_MAX;
	if (current_object->y < block->y_min)
		return SIDE_Y_MIN;
	if (current_object->y > block->y_max)
		return SIDE_Y_MAX;
	return SIDE_NONE;
}

/* The screen depth of the floor the player last stood on. */
static uint16_t previous_floor_depth(void)
{
	return ((int32_t)((uint32_t)current_object->projected_y + current_object->previous_floor_z) >> 16) - game->view_y;
}

/* Blocks a player never runs off: it teeters at their edge, however fast. */
static bool block_always_teeters(const struct floor_block *block)
{
	return block->type_index == 18u || block->type_index == 35u || block->type_index == 24u || block->type_index == 25u;
}

/* A jump with no floor block under it: over the edge it left, falling, drawn behind what it left. */
static void jump_over_edge(void)
{
	uint32_t side = 0;

	change_state_keeping_previous(PLAYER_OVER_EDGE);
	current_player->substate = OVER_EDGE_JUMPED;
	side = get_ledge_side();
	if (side == SIDE_NONE)
		side = (floor_block_at_offset(current_object->previous_floor_block)->travel_direction + 2u) & 3u;
	current_player->ledge_side = side;
	current_player->fall_draw_depth = previous_floor_depth();
	if (current_object->floor_type == FLOOR_PLATFORM)
	{
		if (current_player->ledge_side < SIDE_Y_MAX)
			current_player->fall_draw_depth = object_or_first(current_object->platform)->draw_depth - 1u;
		current_player->fall_draw_depth -= 16u;
	}
	else if (current_player->ledge_side < SIDE_Y_MAX)
		current_player->fall_draw_depth -= game->stage == 10u ? 48u : 16u;
	current_object->flags &= ~FLAG_AT_OBJECT_EDGE;
	if (floor_block_at_offset(current_object->previous_floor_block)->type_index == BLOCK_OBJECT_EDGE || current_object->floor_type == FLOOR_PLATFORM)
	{
		current_object->flags |= FLAG_AT_OBJECT_EDGE;
		current_player->edge_object = object_or_first(current_object->platform)->parent;
	}
	current_player->heading = current_object->direction;
	current_player->ledge_pullback = 0;
	current_player->slip_distance = 0;
	current_player->control_lock = 0u;
	current_object->sprite_palette = current_object->player_view.palette_list->normal_palette;
	current_object->flags &= ~FLAG_ATTACKING;
	current_object->flags &= ~FLAG_ON_SINKHOLE_EDGE;
	current_player->flags |= PLAYER_FLAG_OVER_EDGE;
	current_object->flags &= ~FLAG_HOLD_HEADING;
}

/* Jumping with no floor block under it, the player goes over the edge; on the ground over a pit it
   teeters, or goes over when faster than 2 pixels a frame off most blocks, or with PLAYER_FLAG_NO_TEETER.
   Hopping or jumping over a floor: check_fall_into_pit. */
void check_player_floor_edge(void)
{
	uint8_t next_state = 0;

	if (current_player->state == PLAYER_HOPPING)
		check_fall_into_pit();
	else if (current_player->state == PLAYER_JUMPING)
	{
		if (current_object->floor_block >= 0)
			check_fall_into_pit();
		else
			jump_over_edge();
	}
	else if (current_player->state != PLAYER_FALLING && current_object->floor_z_int > PIT_Z_INT)
	{
		if ((current_player->flags & PLAYER_FLAG_NO_TEETER) != 0u)
		{
			change_state_keeping_previous(PLAYER_OVER_EDGE);
			current_player->substate = 0u;
			if (current_object->speed_int < 512)
				polar_to_xy(current_object->direction, 256u, &current_object->speed_x, &current_object->speed_y);
		}
		else
		{
			current_player->substate = 0u;
			next_state = PLAYER_TEETERING;
			if (current_object->floor_type != FLOOR_PLATFORM && (current_object->flags & FLAG_WAS_ON_PLATFORM) == 0u
			    && !block_always_teeters(floor_block_at_offset(current_object->previous_floor_block)) && current_object->speed_int > 512)
				next_state = PLAYER_OVER_EDGE;
			change_state_keeping_previous(next_state);
		}
	}
}

/* Over a pit (not on a spring floor), a player falling or still (speed_z not negative) at or below its
   previous floor's height falls into it. */
void check_fall_into_pit(void)
{
	if (current_object->speed_z_int >= 0 && current_object->floor_z_int >= PIT_Z_INT && current_object->floor_type != FLOOR_SPRING && current_object->previous_floor_z_int <= current_object->z_int)
	{
		current_player->substate = 0u;
		current_player->state = PLAYER_FALLING_INTO_PIT;
	}
}

/* Puts the player object in hitter_list and rider_list for this frame's contact checks. */
void add_player_to_lists(void)
{
	add_to_hitter_list();
	add_to_rider_list();
}

/* Copies "on a platform this frame" into "was on one", so the next frame knows the player was on
   one. */
void remember_platform(void)
{
	current_object->flags_low &= ~FLAG_WAS_ON_PLATFORM;
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
		current_object->flags_low |= FLAG_WAS_ON_PLATFORM;
}

/* While invulnerable_timer runs on a blinking player, toggles hidden each frame; once it
   is out, clears both, so the player shows. */
void update_player_blink(void)
{
	if (current_player->invulnerable_timer < 0)
	{
		current_object->flags &= ~FLAG_HIDDEN;
		current_object->flags &= ~FLAG_BLINKING;
		return;
	}
	if ((current_object->flags & FLAG_BLINKING) == 0u)
		return;
	toggle_hidden();
}

/* Hides or shows the player: the blink. */
void toggle_hidden(void)
{
	current_object->flags ^= FLAG_HIDDEN;
}

/* Unless players_frozen: on a spring floor the player hops unless jump_delay is 2; elsewhere, once
   jump_delay has run out, not falling and with no control_lock, start_jump_if_pressed. */
void check_player_jump(void)
{
	int8_t jump_delay = 0;

	if (game->players_frozen != 0u)
		return;
	if (current_object->floor_type == FLOOR_SPRING)
	{
		if (current_player->jump_delay != 2)
		{
			current_player->state = PLAYER_HOPPING;
			current_player->substate = 0u;
			current_player->ledge_side = -1;
		}
		return;
	}
	jump_delay = current_player->jump_delay;
	current_player->jump_delay = jump_delay - 1;
	if (jump_delay < 1)
	{
		current_player->jump_delay = 0;
		if (current_player->state != PLAYER_FALLING && current_player->control_lock == 0u)
			start_jump_if_pressed();
	}
}

/* Starts a jump when the player's button (its own input bit, in a game or outside one) is newly pressed,
   unless pushed_out or on a path. */
void start_jump_if_pressed(void)
{
	uint32_t button_bit = 0;

	if (current_player->pushed_out != 0 || current_player->path != 0u)
		return;
	if (game->game_in_progress != 0u)
		button_bit = pick_of_three(current_object->player, 16u, 24u, 18u);
	else
		button_bit = pick_of_three(current_object->player, 25u, 26u, 27u);
	if ((game->inputs_pressed & (1u << button_bit)) != 0u)
	{
		current_player->state = PLAYER_JUMPING;
		current_player->substate = 0u;
		current_player->ledge_side = -1;
	}
}

/* Faces the player's movement and throws it back with a hop: off a wall, or off what it attacked. */
static void hop_back(void)
{
	face_movement_direction();
	current_object->speed = 0x4000000;
	current_object->speed_z = -0x18000;
	current_player->state_timer = 6;
}

/* Stops the player and stands it. */
static void halt_and_stand(void)
{
	halt_player();
	change_state_keeping_previous(PLAYER_STANDING);
}

/* In a wall's box the player goes back to its previous place and floor, for 30 frames per wall. Jumping or
   hopping it bounces off; at 2 pixels a frame or more, or on a slow floor, it turns along the wall
   (push_player_out_of_wall_deflect); else it stops. Not on a path. */
void push_player_out_of_wall(void)
{
	uint32_t angle = 0;
	uint16_t bounce_direction = 0;
	int8_t wall_timer = 0;
	bool still_blocking = true;

	if (current_player->path_request != 0u || current_player->path != 0u || game->all_players_path_request != 0u)
		return;
	if ((current_object->flags & FLAG_IN_WALL) == 0u)
	{
		current_player->last_wall = NULL;
		return;
	}
	if (current_player->last_wall != current_object->wall)
	{
		current_player->wall_timer = 30;
		current_player->last_wall = current_object->wall;
	}
	else
	{
		wall_timer = current_player->wall_timer;
		current_player->wall_timer = wall_timer - 1;
		if (wall_timer <= 1)
		{
			current_player->wall_timer = 0;
			still_blocking = false;
		}
	}
	if (still_blocking)
	{
		if ((game->stage != 8u || game->scroll_position >= 16384u) && current_player->state != PLAYER_FLOOR_8_SEQUENCE && current_player->state != PLAYER_PULLED)
			current_object->flags |= FLAG_NO_EDGE_PUSH;
		return_to_previous_floor();
		current_player->control_lock = 0u;
	}
	if (current_player->state == PLAYER_JUMPING || current_player->state == PLAYER_HOPPING)
	{
		current_object->direction = ((current_object->wall->direction << 8) + 0x200u) & 0x3FFu;
		hop_back();
		current_object->flags |= FLAG_HOLD_HEADING;
		current_player->control_lock = 10u;
	}
	else if (game->current_game_mode == GAME_MODE_STAGE_05_SWITCH || current_player->state == PLAYER_HURT || current_player->state == PLAYER_TUMBLING)
		halt_and_stand();
	else if (current_player->state == PLAYER_FLOOR_8_SEQUENCE || current_player->state == PLAYER_PULLED)
	{
		angle = (game->scroll_drift_direction + 0x200u) & 0x3FFu;
		bounce_direction = sonic_bounce_records[current_object->wall->direction_low * 3u];
		angle = (angle - bounce_direction) & 0x3FFu;
		if (angle < 512u)
			bounce_direction -= 128u;
		else
			bounce_direction += 128u;
		game->scroll_drift_direction = bounce_direction & 0x3FFu;
		push_player_out_of_wall_deflect();
	}
	else if (current_object->floor_type == FLOOR_SLOW || current_object->speed_int >= 512)
		push_player_out_of_wall_deflect();
	else
		halt_and_stand();
}

/* Turns the player along the wall: direction = the wall's sonic_bounce_records angle - or + 128, by the
   side the player came from, with control_lock 4; in stage 8 before scroll 16384 it is sent straight
   back instead. */
void push_player_out_of_wall_deflect(void)
{
	const uint16_t wall_direction = sonic_bounce_records[current_object->wall->direction_low * 3u];
	const int16_t angle = (current_object->direction + 0x200u - wall_direction) & 0x3FFu;

	current_object->direction = (angle < 0x200 ? wall_direction - 0x80u : wall_direction + 0x80u) & 0x3FFu;
	current_player->control_lock = 4u;
	if (game->stage == 8u && game->scroll_position < 16384u)
		current_object->direction = ((current_object->wall->direction << 8) + 0x200u) & 0x3FFu;
}

/* Steers the player in the air: speed goes to the trackball's (its length squared, at most MAX_SPEED) at
   once when higher, by 1/32 of the gap when lower; the trackball turns target_heading unless steering is
   off; then turn_player. */
void player_steer_in_air(void)
{
	uint32_t input_speed = 0;
	int32_t speed = 0;

	read_player_trackball();
	input_speed = squared_length(current_player->trackball_x, current_player->trackball_y);
	if ((int32_t)input_speed > MAX_SPEED)
		input_speed = MAX_SPEED;
	speed = current_object->speed;
	if ((int32_t)input_speed <= speed)
		current_object->speed += (int32_t)(input_speed - speed) >> 5;
	else
		current_object->speed = input_speed;
	if ((current_player->trackball_x | current_player->trackball_y) != 0 && (current_object->flags & FLAG_HOLD_HEADING) == 0u)
		set_target_heading_from_trackball();
	turn_player();
}

/* The states steering does not take the player out of. */
static bool steering_keeps_state(void)
{
	return current_player->state == PLAYER_JUMPING || current_player->state == PLAYER_HOPPING || current_player->state == PLAYER_FLOOR_8_SEQUENCE || current_player->state == PLAYER_PULLED || current_player->state == PLAYER_HELD_STILL;
}

/* Steers the player on the ground: a path gives the speed (player_steer_approach_speed); else the
   trackball (zeroed while players_frozen) or a push turns target_heading (unless steering is off) and
   sets the speed (player_steer_speed_from_trackball); with no input it slows down and, under speed 32,
   stops and stands. */
void player_steer(void)
{
	const uint32_t wanted_speed = follow_player_path();

	if (current_player->path != 0u)
	{
		player_steer_approach_speed(wanted_speed);
		return;
	}
	read_player_trackball();
	if (game->players_frozen != 0u)
	{
		current_player->trackball_x = 0;
		current_player->trackball_y = 0;
	}
	if (steering_keeps_state() || (current_player->trackball_x | current_player->trackball_y) != 0 || (current_player->push_x | current_player->push_y) != 0)
	{
		if ((current_object->flags & FLAG_HOLD_HEADING) == 0u)
			set_target_heading_from_trackball();
		player_steer_speed_from_trackball();
		return;
	}
	if (current_object->speed_int >= 32)
	{
		player_steer_speed_from_trackball();
		return;
	}
	current_object->speed = 0;
	change_state_keeping_previous(PLAYER_STANDING);
	player_steer_turn_and_ground_speed();
}

/* The wanted speed is 1.5 x the length of trackball + push squared, at most MAX_SPEED; a quarter of it
   in quicksand (none once caught), slowed by sink_depth on a quicksand floor (setting struggle_speed),
   3/8 of it on a slow floor; then player_steer_approach_speed. */
void player_steer_speed_from_trackball(void)
{
	uint32_t wanted_speed = squared_length(current_player->trackball_x + current_player->push_x, current_player->trackball_y + current_player->push_y);

	wanted_speed += wanted_speed >> 1;
	if ((int32_t)wanted_speed > MAX_SPEED)
		wanted_speed = MAX_SPEED;
	if ((current_object->flags & FLAG_IN_QUICKSAND) != 0u)
	{
		wanted_speed >>= 2;
		if ((current_player->flags & PLAYER_FLAG_CAUGHT) != 0u)
		{
			wanted_speed = 0u;
			current_object->speed = 0;
		}
	}
	if (current_object->floor_block >= 0 && current_object->floor_type == FLOOR_QUICKSAND)
	{
		current_player->struggle_speed = wanted_speed >> 16;
		wanted_speed = (wanted_speed >> 10) * (uint16_t)(0x100u - ((uint16_t)current_player->sink_depth >> 8) * 6u);
	}
	if (current_object->floor_type == FLOOR_SLOW)
		wanted_speed = (wanted_speed >> 8) * 0x60u;
	player_steer_approach_speed(wanted_speed);
}

/* Brings speed toward wanted_speed (apply_speed_scale): up at once and down 1/32 of the gap (up 1/32,
   down 1/64 on a slippery floor), sets animation_speed, and picks standing, walking, running or fast
   running by it, unless steering keeps the state; then player_steer_turn_and_ground_speed. */
void player_steer_approach_speed(uint32_t wanted_speed)
{
	uint8_t next_state = 0;
	int16_t animation_speed_int = 0, run_threshold = 0;
	uint32_t input_animation_speed = 0;
	int32_t speed = 0, animation_speed = 0;

	wanted_speed = apply_speed_scale(wanted_speed);
	speed = current_object->speed;
	if (current_object->floor_type == FLOOR_SLIPPERY && current_player->path == 0u)
		current_object->speed += (int32_t)(wanted_speed - speed) >> ((int32_t)wanted_speed <= speed ? 6 : 5);
	else if ((int32_t)wanted_speed <= speed)
		current_object->speed += (int32_t)(wanted_speed - speed) >> 5;
	else
		current_object->speed = wanted_speed;
	if (current_object->floor_type != FLOOR_SLIPPERY && (current_player->push_x | current_player->push_y) == 0 && current_player->speed_scale == 0u)
		current_player->animation_speed = current_object->speed;
	else if ((current_player->trackball_x | current_player->trackball_y) == 0 && (current_object->floor_type == FLOOR_SLIPPERY || current_player->animation_speed_int < 32))
		current_player->animation_speed = 0;
	else
	{
		input_animation_speed = squared_length(current_player->trackball_x, current_player->trackball_y);
		input_animation_speed += input_animation_speed >> 1;
		if ((int32_t)input_animation_speed > MAX_SPEED)
			input_animation_speed = MAX_SPEED;
		animation_speed = current_player->animation_speed;
		if ((int32_t)input_animation_speed <= animation_speed)
			current_player->animation_speed += (int32_t)(input_animation_speed - animation_speed) >> 5;
		else
			current_player->animation_speed = input_animation_speed;
	}
	if (steering_keeps_state())
	{
		player_steer_turn_and_ground_speed();
		return;
	}
	animation_speed_int = current_player->animation_speed_int;
	next_state = PLAYER_STANDING;
	if (animation_speed_int != 0)
	{
		next_state = PLAYER_WALKING;
		run_threshold = current_object->floor_type == FLOOR_SLOW ? 192 : 512;
		if (run_threshold < animation_speed_int)
			next_state = current_object->floor_type != FLOOR_SLOW && animation_speed_int > 1264 ? PLAYER_RUNNING_FAST : PLAYER_RUNNING;
	}
	change_state_keeping_previous(next_state);
	player_steer_turn_and_ground_speed();
}

/* On a slope the ground speed, rounded down to 1/4096 (halves up), is scaled by the
   slope_speed_direction_pairs record for the slope and the direction, which also gives the direction. */
static void apply_floor_slope(void)
{
	const uint32_t slope_table = floor_slope_direction_tables[current_object->floor_slope << 2];
	const struct slope_speed_pair *pair = record_at(slope_speed_direction_pairs_data, slope_table + (current_object->direction >> 6) * 4u);
	const uint32_t speed = current_player->ground_speed;

	current_player->ground_speed = ((speed >> 12) + ((speed >> 11) & 1u)) * pair->speed_factor;
	current_object->direction = pair->direction;
}

/* Runs turn_player, then sets ground_speed: speed scaled by heading_speed_factors for the heading (speed
   itself in quicksand), and on a slope by the slope_speed_direction_pairs entry, which also sets
   direction (as compute_ground_speed). */
void player_steer_turn_and_ground_speed(void)
{
	turn_player();
	if ((current_object->flags & FLAG_IN_QUICKSAND) == 0u)
		current_player->ground_speed = ((uint32_t)current_object->speed >> 8) * heading_speed_factors[((current_player->heading + 0x20u) & 0x3FFu) >> 6];
	else
		current_player->ground_speed = current_object->speed;
	if (current_object->floor_slope != 0u)
		apply_floor_slope();
}

/* Sets facing_angle to the angle of the trackball (x, 1.5 y) when it moves; target_heading =
   facing_angle, or with a push the angle of trackball plus push_x/push_y (y 1.5 times unless in
   quicksand). */
void set_target_heading_from_trackball(void)
{
	uint32_t push_dy = 0;

	if ((current_player->trackball_x | current_player->trackball_y) != 0)
		current_player->facing_angle = angle_of_vector((int32_t)(current_player->trackball_y * 0x180u) >> 8, current_player->trackball_x);
	if ((current_player->push_x | current_player->push_y) == 0)
	{
		current_player->target_heading = current_player->facing_angle;
		return;
	}
	push_dy = current_player->trackball_y;
	if ((current_object->flags & FLAG_IN_QUICKSAND) == 0u)
		push_dy = (int32_t)(push_dy * 0x180u) >> 8;
	push_dy = (uint16_t)(push_dy + current_player->push_y);
	current_player->target_heading = angle_of_vector(push_dy, current_player->trackball_x + current_player->push_x);
}

/* Turns heading toward target_heading: at once at 2 pixels a frame or less, while free_turn_timer runs,
   in quicksand, falling, jumping, hopping or in the stage sequences; else by at most 24576 / speed_int a
   frame, a quarter turn or more making it skid. Then set_heading_direction. */
void turn_player(void)
{
	int16_t max_turn = 0, heading_delta = 0;
	uint16_t turn = 0;

	if (current_player->free_turn_timer != 0u || current_player->state == PLAYER_FALLING || current_player->state == PLAYER_JUMPING || current_player->state == PLAYER_HOPPING || current_player->state == PLAYER_FLOOR_8_SEQUENCE || current_player->state == PLAYER_PULLED || (current_object->flags & FLAG_IN_QUICKSAND) != 0u || current_object->speed_int <= 512)
	{
		current_player->heading = current_player->target_heading & 0x3FFu;
		set_heading_direction();
		return;
	}
	max_turn = divide_s32(0x180000u, (uint16_t)current_object->speed_int);
	/* a turn is 1024 of heading: scaled to 16 bits, the difference takes the short way round */
	heading_delta = (current_player->target_heading << 6) - (current_player->heading << 6);
	turn = heading_delta < 0 ? -heading_delta : heading_delta;
	if (turn >= 0x4000u)
	{
		current_player->substate = 0u;
		change_state_keeping_previous(PLAYER_SKIDDING);
		set_heading_direction();
		return;
	}
	if (turn > max_turn)
		turn = max_turn;
	if (heading_delta < 0)
		current_player->heading = (current_player->heading - (turn >> 6)) & 0x3FFu;
	else
		current_player->heading = (current_player->heading + (turn >> 6)) & 0x3FFu;
	set_heading_direction();
}

/* Sets heading_snapped to heading rounded to one of 16 directions and direction to that + 128, then
   set_facing. */
void set_heading_direction(void)
{
	uint32_t snapped_heading = 0;

	snapped_heading = (current_player->heading + 0x20u) & 0x3C0u;
	current_player->heading_snapped = snapped_heading;
	current_object->direction = (snapped_heading + 0x80u) & 0x3C0u;
	set_facing();
}

/* Sets facing to facing_angle rounded to one of 16 directions. */
void set_facing(void)
{
	current_player->facing = ((uint16_t)(current_player->facing_angle + 0x20u) >> 6) & 0xFu;
}

/* Turns the player to face its movement: heading, target_heading and facing_angle = direction - 160,
   then set_facing. */
void face_movement_direction(void)
{
	const uint16_t facing = (current_object->direction - 0xA0u) & 0x3FFu;

	current_player->target_heading = facing;
	current_player->heading = facing;
	current_player->facing_angle = facing;
	set_facing();
}

/* Sets ground_speed: speed scaled by heading_speed_factors for the heading; on a slope it is scaled by
   the slope_speed_direction_pairs entry for floor_slope and direction, which also gives the direction. */
void compute_ground_speed(void)
{
	const uint16_t speed_factor = heading_speed_factors[((current_player->heading + 0x20u) & 0x3FFu) >> 6];

	current_player->ground_speed = ((uint32_t)current_object->speed >> 8) * speed_factor;
	if (current_object->floor_slope != 0u)
		apply_floor_slope();
}

/* One axis of the trackball's motion: its lowest bit dropped, times 256, the sign kept. */
static int16_t trackball_axis(int16_t motion)
{
	if (motion >= 0)
		return (motion & ~1u) << 8;
	return 0u - (((0u - motion) & 0xFFFEu) << 8);
}

/* Reads the player's trackball motion into trackball_x and trackball_y: each axis with its lowest bit dropped
   and scaled by 256, sign kept. */
void read_player_trackball(void)
{
	const struct trackball_motion *motion = &game->trackballs[current_object->player < 2u ? current_object->player : 2u];

	current_player->trackball_x = trackball_axis(motion->x);
	current_player->trackball_y = trackball_axis(motion->y);
}

/* Player 1's shadow object starts: player = 0, then shadow_start. */
void shadow_1_start(void)
{
	current_object->player = 0u;
	shadow_start();
}

/* Player 2's shadow object starts: player = 1, then shadow_start. */
void shadow_2_start(void)
{
	current_object->player = 1u;
	shadow_start();
}

/* Player 3's shadow object starts: player = 2, then shadow_start. */
void shadow_3_start(void)
{
	current_object->player = 2u;
	shadow_start();
}

/* Sets up the player's shadow object (shadow_update) and its piece for the attack effect; in stage 9 a
   second piece for a copy of the effect on a slippery floor. */
void shadow_start(void)
{
	struct object *effect = NULL, *reflection = NULL;

	current_object->sprite_flags = 0x1008u;
	current_object->sprite_palette = 0x1FFEu;
	current_object->sprite_frame = 0x5D90u;
	current_object->sprite_scale = 0x100;
	current_object->flags = 0u;
	current_object->sprite_layer = 0u;
	current_object->z = 0;
	current_object->shadow.flicker_timer = 0;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = -2;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 2;
	current_object->animation_timer = 0;
	current_object->handler = shadow_update;
	current_object->child = NULL;
	effect = allocate_piece();
	if (effect == NULL)
		return;
	effect->sprite_flags = 0x1004u;
	effect->parent = current_object;
	current_object->child = effect;
	effect->child = NULL;
	if (game->stage != 9u)
		return;
	reflection = allocate_piece();
	if (reflection == NULL)
		return;
	reflection->sprite_flags = 0x1088u;
	reflection->parent = effect;
	effect->child = reflection;
}

/* Gives an object's palette the priority bits of another's. */
static void take_priority_bits(struct object *object, const struct object *from)
{
	object->sprite_palette = (object->sprite_palette & 0x9FFFu) | (from->sprite_palette & 0x6000u);
}

/* The states that draw neither a shadow nor an attack effect. */
static bool player_has_no_shadow(const struct player *player, const struct object *body)
{
	switch (player->state)
	{
	case PLAYER_LAUNCHED_3:
	case PLAYER_LAUNCHED_4:
	case PLAYER_HELD:
	case PLAYER_STUCK:
	case PLAYER_CLIMBING_OBJECT:
	case PLAYER_HELD_STILL:
	case PLAYER_CHOOSING_CHARACTER:
	case PLAYER_RIDING:
	case PLAYER_YOU_FAILED:
		return true;
	}
	if (player->state == PLAYER_INTRO_TURN && (uint8_t)game->intro_character != body->kind)
		return true;
	if (player->state == PLAYER_TRAPPED && (int8_t)player->substate < 3)
		return true;
	if (player->state == PLAYER_FLOOR_8_SEQUENCE && ((player->sequence_step >= 8 && player->sequence_step <= 12) || player->sequence_step == 14u))
		return true;
	return (body->flags & FLAG_WAITING) != 0u || (game->current_game_mode == GAME_MODE_STAGE_05_SWITCH && (int8_t)game->scene_step >= 6);
}

/* Counts the shadow's flicker timer down: hidden for one frame each time it runs out. */
static void flicker_shadow(void)
{
	const int8_t timer = current_object->shadow.flicker_timer;

	current_object->shadow.flicker_timer = timer - 1;
	if (timer <= 1)
	{
		current_object->shadow.flicker_timer = 2;
		current_object->flags |= FLAG_HIDDEN;
	}
}

/* Stage 9's reflection of the player in the floor: its frame, mirrored below the floor height. */
static void draw_reflection(const struct object *body)
{
	current_object->projected_x = body->projected_x;
	current_object->projected_y = body->projected_y;
	current_object->z = (uint32_t)body->floor_z - body->z + body->floor_z;
	current_object->sprite_frame = body->sprite_frame;
	current_object->sprite_palette = (body->sprite_palette & 0x1FFFu) | 0x2000u;
	current_object->sprite_flags = 0x1188u | (body->sprite_flags & SPRITE_FLIP_X);
	update_screen_position();
	queue_sprite_at_depth((uint16_t)(current_object->screen_y - 24u));
}

/* The shadow of a player sinking into a pit. */
static void draw_pit_sinking_shadow(const struct object *body)
{
	current_object->projected_x = body->projected_x;
	current_object->projected_y = body->projected_y;
	current_object->z = body->floor_block < 0 ? body->previous_floor_z : body->floor_z;
	current_object->z_int += 8u;
	current_object->sprite_flags = 0x1004u;
	current_object->flags &= ~FLAG_HIDDEN;
	current_object->sprite_palette = 0x2D50u;
	take_priority_bits(current_object, body);
	current_object->animation = pit_sinking_shadow_animation_data;
	animate();
	update_screen_position();
	queue_sprite_at_depth((uint16_t)(current_object->screen_y + 16u));
}

/* The shadow on the player's floor: flickering on short-slide and slow floors (and stage 16's blocks of
   type 32), and while the player was on a platform or past step 1 of stage 8's scroll. */
static void draw_floor_shadow(const struct player *player, const struct object *body)
{
	current_object->projected_x = body->projected_x;
	current_object->projected_y = body->projected_y;
	current_object->projected_y_int -= 3u;
	current_object->z = body->floor_z;
	current_object->sprite_flags = 0x1008u;
	current_object->sprite_frame = 0x5D90u;
	current_object->flags &= ~FLAG_HIDDEN;
	if (body->floor_type == FLOOR_SHORT_SLIDE)
	{
		current_object->sprite_palette = 0x87A0u;
		flicker_shadow();
	}
	else if (body->floor_type == FLOOR_SLOW || (game->stage == 16u && floor_block_at_offset(body->floor_block)->type_index == 32u))
	{
		current_object->sprite_palette = 0x7A0u;
		flicker_shadow();
	}
	else if ((game->current_game_mode != GAME_MODE_STAGE_08_SCRIPT || (uint8_t)game->group_slot_index != 0u || (int8_t)player->sequence_step < 2) && (body->flags & FLAG_WAS_ON_PLATFORM) == 0u)
	{
		current_object->sprite_palette = 0x1FFEu;
	}
	else
	{
		current_object->sprite_palette = 0x87A0u;
		flicker_shadow();
	}
	take_priority_bits(current_object, body);
	update_screen_position();
	if (game->per_player_view_mode != 0u && game->scroll_position >= 42480u)
		current_object->screen_y = ((int32_t)((uint32_t)current_object->projected_y + current_object->z) >> 16) - player->own_view_y + current_object->sprite_offset_y;
	if ((current_object->flags & FLAG_HIDDEN) == 0u)
		queue_sprite();
}

/* The shadow of a player in quicksand or liquid: it cuts the player at the surface on screen, and
   PLAYER_FLAG_CUT_AT_FLOOR. */
static void draw_sinking_shadow(struct player *player, const struct object *body)
{
	const uint32_t z = body->floor_block < 0 ? body->previous_floor_z : body->floor_z;
	uint32_t point_x = 0, point_y = 0;

	player->flags |= PLAYER_FLAG_CUT_AT_FLOOR;
	current_object->projected_x = body->projected_x;
	current_object->projected_y = body->projected_y;
	current_object->z = z;
	point_x = body->x;
	point_y = body->y;
	project_point(z, &point_x, &point_y);
	player->clips[0].sprite_frame = point_y;
	current_object->sprite_flags = 0u;
	current_object->flags &= ~FLAG_HIDDEN;
	current_object->sprite_palette = 0x1020u;
	current_object->sprite_scale = 0x120;
	take_priority_bits(current_object, body);
	current_object->animation = sinking_shadow_animation_data;
	animate();
	update_screen_position();
	queue_sprite_at_depth((uint16_t)(current_object->screen_y + 16u));
}

/* The shadow of stage 6's opening (GAME_MODE_STAGE_06_OPENING), by scene_step. */
static void draw_scene_shadow(void)
{
	const struct object *body = NULL;
	uint32_t scale = 0;

	switch (game->scene_step)
	{
	case 0:
	case 1:
	case 4:
		current_object->sprite_flags = 0u;
		current_object->sprite_scale = 0x200;
		current_object->sprite_palette = 0x160u;
		body = game->players[current_object->player].object;
		current_object->screen_x = body->screen_x;
		current_object->screen_y = body->screen_y;
		current_object->screen_y -= 8u;
		queue_sprite_at_depth((uint16_t)(current_object->screen_y - 8u));
		return;
	case 2:
		current_object->sprite_flags = 0u;
		current_object->sprite_frame = 0x1B60u;
		current_object->sprite_palette = 0x8130u;
		current_object->sprite_width = 0;
		current_object->sprite_height = 8;
		return;
	case 3:
		body = game->players[current_object->player].object;
		current_object->sprite_scale = body->sprite_scale;
		current_object->screen_x = body->screen_x;
		current_object->screen_y = body->screen_y;
		scale = (uint16_t)current_object->sprite_scale;
		current_object->screen_x += (int32_t)(current_object->sprite_width * scale) >> 8;
		current_object->screen_y += (int32_t)(current_object->sprite_height * scale) >> 8;
		queue_sprite();
		return;
	}
}

/* Draws the player's shadow: on its floor, flickering on some floors, sinking in quicksand and liquid (which
   cut the player), the player's reflection in stage 9 on mirror and slippery floors, or the opening
   scene's by scene_step; none over a pit. Then draw_attack_effect. */
void shadow_update(void)
{
	struct player *player = &game->players[current_object->player];
	struct object *body = player->object;

	reflection_owner = body;
	player->flags &= ~PLAYER_FLAG_CUT_AT_FLOOR;
	if ((player->flags & PLAYER_FLAG_NO_SHADOW) != 0u || player->state == PLAYER_WAITING_TO_JOIN || player->state == PLAYER_CONTINUE || player->state == PLAYER_OUT_OF_GAME || player->state == PLAYER_DYING || player->state == PLAYER_GAME_OVER || player->state == PLAYER_NOT_PLAYING)
		return;
	if (player->state == PLAYER_LAUNCHED_2)
	{
		draw_attack_effect(player);
		return;
	}
	if (player_has_no_shadow(player, body))
		return;
	if (game->current_game_mode == GAME_MODE_STAGE_06_OPENING)
	{
		draw_scene_shadow();
		return;
	}
	if (game->stage == 9u && (body->floor_type == FLOOR_MIRROR || (body->floor_type == FLOOR_SLIPPERY && (body->flags & FLAG_WAS_ON_PLATFORM) == 0u)))
	{
		if (body->floor_block >= 0)
			draw_reflection(body);
	}
	else if (player->state == PLAYER_SWEPT_AWAY || (body->floor_type != FLOOR_QUICKSAND && (body->flags & FLAG_IN_QUICKSAND) == 0u && body->floor_type != FLOOR_LIQUID))
	{
		if (player->state == PLAYER_SINKING)
		{
			draw_pit_sinking_shadow(body);
		}
		else
		{
			if (game->player_statuses[current_object->player] == STATUS_WAITING)
				return;
			if (body->floor_block >= 0)
				draw_floor_shadow(player, body);
		}
	}
	else if (player->state != PLAYER_FALLING_OFF_EDGE && player->state != PLAYER_DROPPING && player->state != PLAYER_OVER_EDGE && player->state != PLAYER_FALLING_INTO_PIT)
	{
		draw_sinking_shadow(player, body);
	}
	draw_attack_effect(player);
}

/* Draws the attack effect (the shadow's piece) over the player while it attacks with attack_power 3 or
   more: the frame for its attack_power, facing and animation_frame, its character's palette, just in
   front of it; on a slippery floor the second piece (stage 9) copies it. */
void draw_attack_effect(struct player *player)
{
	const struct object *body = player->object;
	const uint16_t *effect_animations = NULL;
	const struct flagged_step *step = NULL;
	struct object *effect = NULL, *reflection = NULL;

	if ((body->flags & FLAG_ATTACKING) == 0u || player->attack_power <= 2 || player->state == PLAYER_FALLING_INTO_PIT || player->state == PLAYER_CLIMBING || (body->flags & FLAG_IN_QUICKSAND) != 0u || (body->flags & FLAG_ON_SINKHOLE_EDGE) != 0u || current_object->child == NULL)
		return;
	effect = current_object->child;
	effect_animations = player->attack_power > 3 ? attack_power_4_effect_animations_data : attack_power_3_effect_animations_data;
	/* the table starts with each facing's byte offset to its steps, 2 short */
	step = (const struct flagged_step *)record_at(effect_animations, effect_animations[player->facing] + 2u) + body->animation_frame;
	effect->sprite_flags = (effect->sprite_flags & ~0xC0u) | step->flags;
	effect->sprite_frame = step->frame;
	effect->sprite_palette = pick_of_three(body->kind, 0x8320u, 0x8700u, 0x8710u);
	take_priority_bits(effect, body);
	effect->screen_x = body->screen_x;
	effect->screen_y = body->screen_y;
	current_object = effect;
	queue_sprite_at_depth((uint16_t)(current_object->screen_y + 8u));
	current_object = object_cursor;
	if (body->floor_block < 0 || effect->child == NULL || body->floor_type != FLOOR_SLIPPERY || (body->flags & FLAG_WAS_ON_PLATFORM) != 0u)
		return;
	reflection = effect->child;
	reflection->screen_x = current_object->screen_x;
	reflection->screen_y = current_object->screen_y;
	reflection->sprite_frame = effect->sprite_frame;
	reflection->sprite_flags = (reflection->sprite_flags & ~SPRITE_FLIP_X) | (effect->sprite_flags & SPRITE_FLIP_X);
	reflection->sprite_palette = (effect->sprite_palette & 0x1FFFu) | (object_cursor->sprite_palette & 0xE000u);
	current_object = reflection;
	queue_sprite();
	current_object = object_cursor;
}

/* Puts the player's z on step_floor_z; previous_z keeps the old one. */
static void snap_to_step_floor(void)
{
	current_player->previous_z = current_object->z;
	current_object->z = game->step_floor_z;
}

/* Sets step_floor_z, the height the player stands on: its floor_z, or a flat platform's z (snapped to at
   once over a block of type 36, which carries platforms); then check_player_step_against_floor. In stage
   8 before scroll 16384 the player just snaps to its floor. */
void check_player_step(void)
{
	const struct object *platform = NULL;

	game->step_floor_z = current_object->floor_z;
	if (game->stage == 8u && game->scroll_position < 16384u)
	{
		snap_to_step_floor();
		return;
	}
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
	{
		platform = current_object->platform;
		if (platform->floor_slope == 0u)
		{
			game->step_floor_z = platform->z;
			if (floor_block_at_offset(current_object->previous_floor_block)->type_index == 36u)
			{
				snap_to_step_floor();
				return;
			}
		}
	}
	check_player_step_against_floor();
}

/* Puts the player on step_floor_z: on a path or within 8, z snaps to it (previous_z keeps the old z); a
   lower floor starts a fall; a higher one blocks it unless sloped: back to its previous place and floor,
   bouncing away from the block's side at 5 pixels a frame or more, else stopping. */
void check_player_step_against_floor(void)
{
	int16_t height_diff = 0;
	uint16_t side = 0;

	if (current_player->path != 0u)
	{
		snap_to_step_floor();
		return;
	}
	height_diff = current_object->z_int - game->step_floor_z_int;
	if (height_diff >= -8 && height_diff <= 8)
	{
		snap_to_step_floor();
		return;
	}
	if (height_diff < 0)
	{
		if (current_player->state != PLAYER_FALLING)
		{
			current_player->state = PLAYER_FALLING;
			current_player->substate = 0u;
		}
		return;
	}
	if (current_object->floor_slope != 0u)
	{
		snap_to_step_floor();
		return;
	}
	game->step_blocking_floor_block = current_object->floor_block;
	return_to_previous_floor();
	current_player->control_lock = 0u;
	if (current_object->speed_int >= 1280)
	{
		side = get_floor_block_side(floor_block_at_offset(game->step_blocking_floor_block), current_object->x, current_object->y);
		start_bounce((side + 2u) & 3u);
		return;
	}
	halt_player();
	current_player->state = PLAYER_STANDING;
	if (game->step_floor_z > current_object->z)
	{
		current_player->state = PLAYER_FALLING;
		current_player->substate = 0u;
	}
}

/* When the player has moved over a floor block at least 8 higher than its last and is below its top,
   puts it back at its previous position and floor and turns it 128 to one side of straight away from the
   side it hit (get_floor_block_side), facing that way, with control_lock 10 and no steering. */
void bounce_off_wall_in_air(void)
{
	const struct floor_block *block = NULL;
	uint16_t new_direction = 0;

	if (current_object->z_int <= current_object->floor_z_int || (int16_t)(current_object->previous_floor_z_int - current_object->floor_z_int) < 8)
		return;
	block = floor_block_at_offset(current_object->floor_block);
	return_to_previous_floor();
	new_direction = get_floor_block_side(block, current_object->x, current_object->y);
	new_direction = ((new_direction << 8) + 0x200u) & 0x3FFu;
	if ((int16_t)((current_object->direction << 6) - (new_direction << 6)) >= 0)
		new_direction += 384u;
	else
		new_direction -= 384u;
	current_object->direction = new_direction & 0x3FFu;
	face_movement_direction();
	current_player->control_lock = 10u;
	current_object->flags |= FLAG_HOLD_HEADING;
}

/* Which side of the floor block the point x, y is on (y_max is not checked: the point is taken to be outside
   the block). */
uint16_t get_floor_block_side(const struct floor_block *block, int32_t x, int32_t y)
{
	if (x < block->x_min)
		return SIDE_X_MIN;
	if (x > block->x_max)
		return SIDE_X_MAX;
	return block->y_min <= y ? SIDE_Y_MAX : SIDE_Y_MIN;
}

/* Unused: as get_floor_block_side with the corners: hands back the outcode of x, y against block (1 past
   x_max, 2 before x_min, 4 before y_min, 8 past y_max) and the side from floor_block_side_codes[outcode]. */
void get_floor_block_side_or_corner(const struct floor_block *block, int32_t x, int32_t y, uint32_t *outcode, uint32_t *side_code)
{
	uint32_t bits = 0;

	if (x < block->x_min)
		bits |= 2u;
	else if (x > block->x_max)
		bits |= 1u;
	if (y < block->y_min)
		bits |= 4u;
	else if (y > block->y_max)
		bits |= 8u;
	*side_code = floor_block_side_codes[bits];
	*outcode = bits;
}

/* Puts the player at its restart point: the record at current_restart_point as a map x, y or a screen point
   on the ground, players 2 apart in x (the third on the other side); at a stage start in a game (not the
   intro) the record before the stage's list, x + player shifted by its spacing_shift. Returns the x offset it
   gave the player. */
uint32_t place_player_at_restart_point(void)
{
	const struct restart_point *restart = NULL;
	const struct stage_start_point *start = NULL;
	uint32_t offset = 0, x = 0, y = 0;

	if ((current_object->flags & FLAG_STAGE_START) != 0u && game->game_in_progress != 0u && game->current_game_mode != GAME_MODE_INTRO)
	{
		start = (const struct stage_start_point *)record_at(stage_restart_points_data, stage_restart_points[game->stage]) - 1;
		current_object->x_int = start->x;
		offset = (uint32_t)current_object->player << start->spacing_shift;
		current_object->x_int += offset;
		current_object->x_fraction = 0u;
		current_object->y_int = start->y;
		current_object->y_fraction = 0u;
		return offset;
	}
	restart = game->current_restart_point;
	switch (restart->kind)
	{
	case RESTART_MAP:
	case RESTART_MAP_2:
		current_object->x_int = restart->x;
		offset = current_object->player == 2u ? 0xFFFEu : current_object->player * 2u;
		current_object->x_int += offset;
		current_object->x_fraction = 0u;
		current_object->y_int = restart->y_or_height;
		current_object->y_fraction = 0u;
		return offset;
	case RESTART_SCREEN:
		x = restart->x;
		y = restart->screen_y;
		screen_point_to_ground((uint32_t)restart->y_or_height << 16, &x, &y);
		offset = (current_object->player == 2u ? 0xFFFFu : current_object->player) << 17;
		current_object->x = x + offset;
		current_object->y = y;
		return offset;
	}
	unreachable();
}

/* Hands back in step_x and step_y a step of 2 pixels from the player toward the ground point under the
   screen's centre at its z; check_player_contacts_solid pushes the player out with it. Returns the
   step's y, negated: what check_player_contacts takes next as health_limit. */
uint16_t aim_at_screen_centre(int32_t *step_x, int32_t *step_y)
{
	uint32_t centre_x = 160u, centre_y = 112u;
	uint32_t dx = 0;
	uint16_t dy = 0;

	screen_point_to_ground(current_object->z, &centre_x, &centre_y);
	dx = (int32_t)(centre_x - current_object->x) >> 12;
	dy = (int32_t)(centre_y - current_object->y) >> 12;
	polar_to_xy(angle_of_vector(dy, dx), 512u, step_x, step_y);
	return -*step_y;
}

/* Every few frames swaps the player's sprite_palette between its own (from palette_list) and
   0x83B0. */
void flash_hurt_palette(void)
{
	uint16_t palette = 0;
	int8_t flash_timer = 0;
	uint8_t flashing = 0;

	flash_timer = current_object->player_view.hurt_flash_timer;
	current_object->player_view.hurt_flash_timer = flash_timer - 1u;
	if (flash_timer > 1)
		return;
	current_object->player_view.hurt_flash_timer = current_object->player_view.hurt_flash_period;
	palette = current_object->player_view.palette_list->normal_palette;
	flashing = ~current_object->player_view.hurt_flash_on;
	current_object->player_view.hurt_flash_on = flashing;
	if (flashing != 0u)
		palette = 0x83B0u;
	current_object->sprite_palette = palette;
}

/* Sets the player's sprite priority bits (the top three bits of sprite_palette) for its floor: 0x4000 on
   a slow floor, 0xA000 on a conveyor when the block it came from is one too. */
void set_floor_sprite_priority(void)
{
	if (current_object->floor_type == FLOOR_SLOW)
		current_object->sprite_palette = (current_object->sprite_palette & 0x1FFFu) | 0x4000u;
	if (floor_types[floor_block_at_offset(current_object->previous_floor_block)->type_index].floor_type == FLOOR_CONVEYOR && current_object->floor_type == FLOOR_CONVEYOR)
		current_object->sprite_palette = (current_object->sprite_palette & 0x1FFFu) | 0xA000u;
}

/* While the quicksand holds the player, its floor_z and z go lower the nearer its centre it is, and once
   caught it sinks: sink_depth grows by 0x33 a frame, added to z; at SINK_DEATH_DEPTH it loses 8 health
   and respawns, or dies. Returns what the next check_player_contacts takes as health_limit: taken from
   the drop, or the one it came with. */
uint16_t update_quicksand_object(uint16_t health_limit)
{
	uint32_t drop = 0;

	if ((current_object->flags & FLAG_IN_QUICKSAND) == 0u)
		return health_limit;
	drop = 0x4EC4u * (uint16_t)(104u - current_object->touch_distance);
	current_object->floor_z += drop;
	current_object->z = current_object->floor_z;
	if ((current_player->flags & PLAYER_FLAG_CAUGHT) == 0u)
		return drop;
	current_player->sink_depth += 0x33u;
	current_object->z += (uint32_t)(uint16_t)current_player->sink_depth << 8;
	if (current_player->sink_depth >= SINK_DEATH_DEPTH)
		lose_8_health();
	return drop;
}

/* On a quicksand floor the player sinks: sink_depth grows 0x33 a frame less struggle_speed / 16 (at
   least 0x100, and 0xA0 back when past the floor's sink_depth_limits entry), z = floor_z + sink_depth <<
   8; at SINK_DEATH_DEPTH it loses 8 health and respawns, or dies. Returns what the next
   check_player_contacts takes as health_limit: sink_depth << 8 when it moved the player, else the one it
   came with. */
uint16_t update_sinking_floor(uint16_t health_limit)
{
	uint32_t drop = 0;

	if (current_object->floor_type != FLOOR_QUICKSAND)
		return health_limit;
	if (current_object->floor_block >= 0)
	{
		current_player->sink_depth += 0x33u;
		current_player->sink_depth -= current_player->struggle_speed >> 4;
		if (current_player->sink_depth < 0x100)
			current_player->sink_depth = 0x100;
		if (sink_depth_limits[current_object->floor_attribute] < current_player->sink_depth)
			current_player->sink_depth -= 0xA0u;
		drop = (uint16_t)current_player->sink_depth << 8;
		current_object->z = current_object->floor_z + drop;
		health_limit = drop;
	}
	if (current_player->sink_depth >= SINK_DEATH_DEPTH)
		lose_8_health();
	return health_limit;
}

/* Carries the player with a moving floor: on a slippery floor whose attribute's ride is 1, x +=
   moving_floor_object's speed_x; on a conveyor, y += its platform's speed_y (not while jumping, nor
   while teetering off a block that is not one). */
void apply_moving_floor(void)
{
	if (current_object->floor_type == FLOOR_SLIPPERY && current_floor_attribute()->ride == 1u)
		current_object->x += game->moving_floor_object->speed_x;
	if (current_player->state != PLAYER_JUMPING && (current_player->state != PLAYER_TEETERING || floor_types[floor_block_at_offset(current_object->previous_floor_block)->type_index].floor_type == FLOOR_CONVEYOR) && current_object->floor_type == FLOOR_CONVEYOR)
		current_object->y += object_or_first(current_object->platform)->speed_y;
}

/* When check_zones put the player in a zone (the zone its partner): a treadmill's sends it to
   PLAYER_IN_ZONE; heavy, solid, flame, roller, tornado and ram-target ones count as a touch for
   check_player_contacts. */
void check_zone_contact(void)
{
	if ((current_object->flags & FLAG_IN_ZONE) == 0u)
		return;
	switch (current_object->zone_partner->kind)
	{
	case CONTACT_TREADMILL:
		current_player->state = PLAYER_IN_ZONE;
		current_player->substate = 0u;
		break;
	case CONTACT_HEAVY:
	case CONTACT_SOLID_STURDY:
	case CONTACT_FLAME:
	case CONTACT_ROLLER:
	case CONTACT_TORNADO:
	case CONTACT_RAM_TARGET:
		current_object->flags |= FLAG_TOUCHED;
		current_object->touched_by = current_object->zone_partner;
		break;
	}
}

/* With enter_on_respawn set, a stage that has an entry path (stage_player_entries) sends the player to
   enter the stage; otherwise enter_on_respawn is cleared. */
void check_stage_entry_path(void)
{
	if (current_player->enter_on_respawn == 0u)
		return;
	if (stage_player_entries[game->stage] != 0u)
		change_state_keeping_previous(PLAYER_ENTERING_STAGE);
	else
		current_player->enter_on_respawn = 0u;
}

/* Loads the stage's goal from its stage_goals record: goal_scroll_position, goal_direction, goal_line,
   goal_line_min and goal_line_max. */
void load_stage_goal(void)
{
	const struct stage_goal *goal = record_at(stage_goals_data, stage_goals[game->stage]);
	const struct stage_goal_line_range *range = record_at(goal, 8u);

	game->goal_scroll_position = goal->position;
	game->goal_direction = goal->direction;
	game->goal_line = goal->line;
	game->goal_line_min = range->line_min;
	game->goal_line_max = range->line_max;
}

/* Whether a position along the goal line is within its range (any when goal_line_min is 0). */
static bool within_goal_line(int16_t position)
{
	return game->goal_line_min == 0 || (game->goal_line_min <= position && position <= game->goal_line_max);
}

/* Ends the stage for the player once scroll_position reaches goal_scroll_position and it crosses goal_line
   toward goal_direction (between goal_line_min and goal_line_max unless 0). Stage 0 goes to its scene at once;
   stage 4 ends when goal_unlocked; stage 5 takes scene path 11, or 17 once the spiked press has stood 600
   frames. */
void check_player_reached_goal(void)
{
	bool crossed = false;

	if ((current_object->flags & FLAG_OUT_OF_PLAY) != 0u || current_object->health == 0 || current_player->state == PLAYER_FALLING_INTO_PIT || current_player->state == PLAYER_OUT_OF_GAME || current_object->floor_z_int == NO_FLOOR_Z_INT || game->current_game_mode == GAME_MODE_YOU_FAILED || current_player->state == PLAYER_SWEPT_AWAY)
		return;
	switch (game->stage)
	{
	case 0:
		change_state_keeping_previous(PLAYER_STAGE_SCENE);
		return;
	case 1: case 2: case 3: case 6: case 7: case 8: case 9: case 10: case 11: case 12:
	case 13: case 14: case 15: case 16: case 17: case 18: case 19:
		if (game->scroll_position < game->goal_scroll_position)
			return;
		switch (game->goal_direction)
		{
		case SIDE_Y_MIN:
		case 4:
			crossed = within_goal_line(current_object->x_int) && current_object->y_int <= game->goal_line;
			break;
		case SIDE_X_MAX:
			crossed = within_goal_line(current_object->y_int) && game->goal_line <= current_object->x_int;
			break;
		case SIDE_Y_MAX:
			crossed = within_goal_line(current_object->x_int) && game->goal_line <= current_object->y_int;
			break;
		case SIDE_X_MIN:
			crossed = within_goal_line(current_object->y_int) && current_object->x_int <= game->goal_line;
			break;
		}
		if (crossed)
			change_state_keeping_previous(PLAYER_STAGE_EXIT);
		return;
	case 4:
		if (game->goal_scroll_position <= game->scroll_position && game->goal_unlocked != 0u)
			current_player->state = PLAYER_STAGE_EXIT;
		return;
	case 5:
		if (game->scroll_position < game->goal_scroll_position)
			return;
		if (within_goal_line(current_object->y_int) && game->goal_line <= current_object->x_int)
		{
			change_state_keeping_previous(PLAYER_STAGE_SCENE);
			current_player->scene_path = 11u;
		}
		else if (game->spiked_press_object != NULL && game->spiked_press_object->spiked_press.stopped_frames >= 600)
		{
			change_state_keeping_previous(PLAYER_STAGE_SCENE);
			current_player->scene_path = 17u;
		}
		return;
	}
}

/* Spawns the tumble effect over the player (tumble_effect_animation, tumble_effect_update), flipped when
   the player's facing is 1 to 7. */
void spawn_tumble_effect(void)
{
	struct object *effect = allocate_object();

	if (effect == NULL)
		return;
	effect->sprite_flags = 0x1004u;
	effect->sprite_palette = 0x8360u;
	effect->sprite_offset_x = 0;
	effect->sprite_offset_y = 0;
	effect->flags = 0u;
	effect->handler = tumble_effect_update;
	effect->animation = tumble_effect_animation_data;
	effect->parent = current_object;
	if (current_player->facing >= 1 && current_player->facing <= 7)
		effect->sprite_flags |= SPRITE_FLIP_X;
}

/* The tumble effect: at its player's screen position, deleted once the player stops tumbling or its
   animation_frame reaches its end; its frame follows the player's animation_frame (moved by
   tumble_effect_y_offsets), drawn by the player's draw_depth and facing. */
void tumble_effect_update(void)
{
	const struct object *body = current_object->parent;
	const struct player *player = NULL;
	uint8_t frame = 0;

	current_object->screen_x = body->screen_x;
	current_object->screen_y = body->screen_y;
	player = &game->players[body->player < 2u ? body->player : 2u];
	if (player->state != PLAYER_TUMBLING || (int8_t)body->animation_frame >= TUMBLE_EFFECT_END_FRAME)
	{
		delete_current_object();
		return;
	}
	frame = body->animation_frame;
	current_object->sprite_frame = current_object->animation->frames[frame];
	current_object->screen_y += tumble_effect_y_offsets[frame];
	queue_sprite_at_depth((uint16_t)(player->draw_depth - 16u + tumble_effect_depth_offsets[player->facing]));
}

/* Hands back target_speed x speed_scale / 16 when speed_scale is set, else target_speed. */
uint32_t apply_speed_scale(uint32_t target_speed)
{
	if (current_player->speed_scale != 0u)
		target_speed = (target_speed * current_player->speed_scale) >> 4;
	return target_speed;
}

/* The player waits for the scene: player_place staying its handler. */
static void wait_for_scene(void)
{
	current_player->entry_status = STATUS_WAITING;
	current_object->handler = player_place;
}

/* The player starts in a scene state, playing at once. */
static void enter_in_state(uint8_t state)
{
	current_player->state = state;
	current_player->entry_status = STATUS_PLAYING;
	current_object->handler = player_update;
}

/* Lets the scene decide how the player enters: it waits in several game modes and events (a stage exit, the
   results, the collapsing rope bridge, the ride...), or starts in a scene state (the opening scene, the intro,
   the ending, the character select). */
void set_player_entry_by_scene(void)
{
	if (game->current_game_mode == GAME_MODE_STAGE_05_SWITCH && (int8_t)game->scene_step > 1)
		wait_for_scene();
	if (game->current_game_mode == GAME_MODE_START_STAGE && game->player_statuses[current_object->player] == STATUS_WAITING)
		wait_for_scene();
	if (game->current_game_mode == GAME_MODE_STAGE_06_OPENING)
	{
		if ((current_object->flags & FLAG_STAGE_START) != 0u)
		{
			current_object->flags &= ~FLAG_STAGE_START;
			enter_in_state(PLAYER_OPENING_SCENE);
		}
		else
			wait_for_scene();
	}
	/* no floor block under it: only floor_block's upper bits are tested */
	if (game->current_game_mode == GAME_MODE_INTRO && ((uint32_t)current_object->floor_block >> 16) != 0xFFFFu)
		enter_in_state(PLAYER_INTRO_TURN);
	if (game->current_game_mode == GAME_MODE_ENDING)
		enter_in_state(PLAYER_FINAL_STAGE);
	if (game->current_game_mode == GAME_MODE_CHARACTER_SELECT && game->game_mode == GAME_MODE_CHARACTER_SELECT)
		enter_in_state(PLAYER_CHOOSING_CHARACTER);
	if (game->stage_exit_started != 0u || game->current_game_mode == GAME_MODE_RESULTS || game->current_game_mode == GAME_MODE_STAGE_08_SCRIPT || game->stage_08_ride_phase != 0u || (game->current_game_mode == GAME_MODE_ROPE_BRIDGE && game->rope_bridge_collapsing != 0u))
		wait_for_scene();
	else if ((current_object->flags & FLAG_STAGE_START) == 0u && (game->current_game_mode == GAME_MODE_STAGE_08_RUSH || game->current_game_mode == GAME_MODE_STAGE_09_WIPE || (game->current_game_mode == GAME_MODE_STAGE_09_DRIFT && game->stage_09_drift_fast != 0u)))
		wait_for_scene();
}

/* Unless the player's seat is absent: in a game, pay_and_join with the cost of a continue; with no game in
   progress it counts as joined at once. Hands back -1 when joined, else 0. */
uint32_t try_continue(void)
{
	if (current_player->state == PLAYER_NOT_PLAYING)
		return 0u;
	if (game->game_in_progress != 0u)
		return pay_and_join(1u);
	return 0xFFFFFFFFu;
}

/* As try_continue with the cost of a start (credits_per_start). */
uint32_t try_join(void)
{
	if (current_player->state == PLAYER_NOT_PLAYING)
		return 0u;
	if (game->game_in_progress != 0u)
		return pay_and_join(game->credits_per_start);
	return 0xFFFFFFFFu;
}

/* Forces on a playing player the states of the current game mode and events: stage 8's opening, the
   intro, the ending, the collapsing rope bridge, stage 8's scroll and ride (spawn_player_ride first),
   the stage exit, being pulled, stage 11's sequence (y up to 1280) and YOU FAILED. */
void check_scene_states(void)
{
	if (current_player->state == PLAYER_WAITING_TO_JOIN || current_player->state == PLAYER_CONTINUE || current_player->state == PLAYER_OUT_OF_GAME || current_player->state == PLAYER_DYING || current_player->state == PLAYER_GAME_OVER || current_player->state == PLAYER_NOT_PLAYING)
		return;
	if (game->stage == 5u && current_object->y_int >= 1024)
		game->scroll_mode = SCROLL_FOLLOW_PLAYERS;
	if (game->current_game_mode == GAME_MODE_STAGE_08_RUSH)
		change_state_keeping_previous(PLAYER_SCENE_THROWN);
	if (game->current_game_mode == GAME_MODE_INTRO)
		change_state_keeping_previous(PLAYER_INTRO_TURN);
	if (game->current_game_mode == GAME_MODE_ENDING)
		change_state_keeping_previous(PLAYER_FINAL_STAGE);
	if (game->current_game_mode == GAME_MODE_ROPE_BRIDGE && current_player->state != PLAYER_CAUGHT && game->rope_bridge_collapsing != 0u)
	{
		current_player->substate = 0u;
		change_state_keeping_previous(PLAYER_CAUGHT);
	}
	if (game->current_game_mode == GAME_MODE_STAGE_08_SCRIPT && current_player->state != PLAYER_TRAPPED)
		change_state_keeping_previous(PLAYER_CARRIED_OFF);
	if (game->current_game_mode == GAME_MODE_STAGE_08_RIDE && game->stage_08_ride_phase != 0u)
	{
		if (game->stage_08_riding == 0u)
		{
			spawn_player_ride();
		}
		else if (current_player->state != PLAYER_FALLING_OFF_EDGE && current_player->state != PLAYER_FALLING_INTO_PIT && current_player->state != PLAYER_CLIMBING)
		{
			change_state_keeping_previous(PLAYER_RIDING);
			if (current_player->previous_state != PLAYER_RIDING)
				current_player->substate = 0u;
		}
	}
	if (game->current_game_mode == GAME_MODE_STAGE_CLEAR || game->current_game_mode == GAME_MODE_RESULTS || game->current_game_mode == GAME_MODE_MAP)
	{
		current_player->state = PLAYER_STAGE_EXIT;
		current_player->goal_step = game->stage == 4u ? 4u : 2u;
	}
	if (current_player->state != PLAYER_PULLED && current_player->state != PLAYER_FALLING_OFF_EDGE && current_player->state != PLAYER_DROPPING && current_player->state != PLAYER_FALLING_INTO_PIT && game->players_pulled != 0u)
	{
		change_state_keeping_previous(PLAYER_PULLED);
		current_player->substate = 0u;
	}
	if (game->current_game_mode == GAME_MODE_PLAY && game->stage == 0xBu && current_object->health != 0 && current_player->state != PLAYER_FALLING_INTO_PIT && current_object->floor_z_int != 0x800 && current_player->ending_done == 0u && current_object->y_int <= 0x500)
		change_state_keeping_previous(PLAYER_STAGE_B_SEQUENCE);
	if (game->current_game_mode == GAME_MODE_YOU_FAILED)
		change_state_keeping_previous(PLAYER_YOU_FAILED);
}

/* The half of the block the player is over: before its middle in x, or from it on. */
static uint32_t half_of_block_side(const struct floor_block *block)
{
	const int32_t middle = (((uint32_t)block->x_max - block->x_min) >> 1) + block->x_min;

	return middle <= current_object->x ? SIDE_X_MAX : SIDE_X_MIN;
}

/* Gives the sprite the priority bits of entry 'side' of a fall_sprite_priorities row; a negative entry
   leaves them. */
static void apply_fall_priority(uint8_t row, uint32_t side)
{
	const int8_t *sides = record_at(fall_sprite_priorities_data, row * 4u);
	const int8_t priority = sides[side];

	if (priority >= 0)
		current_object->sprite_palette = (current_object->sprite_palette & 0x9FFFu) | (priority << 13);
}

/* Sets the player's sprite priority bits for its fall into a pit from fall_sprite_priorities: the entry
   of the block it fell from, by ledge_side (ledge_direction when inside), or by the half of the block it
   is over when the block it left is a platform's edge or end, or its current one is a diagonal or a
   two-depths block. */
void set_fall_sprite_priority(void)
{
	const struct floor_block *previous = floor_block_at_offset(current_object->previous_floor_block);
	const struct floor_block *block = NULL;
	uint32_t side = 0;

	if (previous->type_index == BLOCK_PLATFORM_END || previous->type_index == BLOCK_PLATFORM_EDGE)
	{
		apply_fall_priority(previous->fall_priorities, half_of_block_side(previous));
		return;
	}
	block = floor_block_at_offset(current_object->floor_block);
	if (block->type_index == BLOCK_PLATFORM_DIAGONAL || block->type_index == BLOCK_TWO_DEPTHS)
	{
		apply_fall_priority(block->fall_priorities, half_of_block_side(block));
		return;
	}
	side = (uint8_t)current_player->ledge_side;
	if (side == SIDE_NONE)
		side = (uint8_t)current_player->ledge_direction;
	apply_fall_priority(previous->fall_priorities, side);
}

/* Starts the player's climb animation, its character's, mirrored unless the wall's axis is set. */
static void set_climb_animation(void)
{
	const void *animation = sonic_climb_animation_data;

	if (current_object->kind != CHARACTER_SONIC)
		animation = current_object->kind == CHARACTER_RAY ? ray_climb_animation_data : mighty_climb_animation_data;
	start_animation(animation, 3, 0xFFu);
	current_object->sprite_flags |= SPRITE_FLIP_X;
	if (current_floor_attribute()->axis != 0u)
		current_object->sprite_flags &= ~SPRITE_FLIP_X;
}

/* On a wall to climb a player placed there starts climbing: its character's climb animation, z raised by
   the wall's rise (its floor_types record) times how far it is into the block, climb_remaining and
   climb_base_z set; climbing on the wall. Bug kept: climbed_height's upper part is what the caller
   passed (the restart point's offset when no block was searched), and it takes part in the product. */
void start_climb_at_spawn(uint32_t climbed_height)
{
	const struct floor_attribute_record *attribute = NULL;
	const struct floor_block *block = NULL;
	int32_t distance = 0;

	if (current_object->floor_type != FLOOR_CLIMB_WALL)
		return;
	set_climb_animation();
	attribute = current_floor_attribute();
	current_player->climb_remaining = attribute->height;
	climbed_height = (climbed_height & ~0xFFFFu) | attribute->rise;
	block = floor_block_at_offset(current_object->floor_block);
	if (attribute->axis == 0u)
		distance = (uint32_t)current_object->x - block->x_min;
	else
		distance = (uint32_t)block->y_max - current_object->y;
	climbed_height *= distance >> 8;
	current_object->z -= climbed_height;
	current_player->climb_remaining -= climbed_height >> 16;
	current_player->climb_base_z_int = block->height;
	current_player->climb_base_z_fraction = 0u;
	current_player->step_accumulator = 0;
	current_player->substate = CLIMB_ON_WALL;
	current_player->state = PLAYER_CLIMBING;
}

/* On a wall to climb starts the riding player climbing: its character's climb animation,
   x + 0x41000, climb_base_z from the floor block, climb_remaining from its floor attribute's height less
   its height above climb_base_z; climbing on the wall. */
void start_climb(void)
{
	if (current_object->floor_type != FLOOR_CLIMB_WALL)
		return;
	set_climb_animation();
	current_object->x += 0x41000u;
	current_player->climb_base_z_int = floor_block_at_offset(current_object->floor_block)->height;
	current_player->climb_base_z_fraction = 0u;
	current_player->climb_remaining = current_floor_attribute()->height;
	current_player->climb_remaining -= current_player->climb_base_z_int - current_object->z_int;
	project_object();
	current_player->screen_x_int = current_object->projected_x;
	current_player->screen_x_fraction = 0u;
	current_player->step_accumulator = 0;
	current_player->substate = CLIMB_ON_WALL;
	current_player->state = PLAYER_CLIMBING;
}

/* Unused: the push added into the player's speed (at most MAX_SPEED) and heading, then cleared. Bug
   kept: push_x and push_y are read as 32 bits, each taking what follows it, and the clear also zeroes
   animation_speed's low part. */
void add_push_to_player_motion(void)
{
	uint16_t dy = 0;
	uint32_t sum_dx = 0, sum_dy = 0;

	if ((current_player->push_x | current_player->push_y) == 0)
	{
		current_player->push_x = 0;
		current_player->push_y = 0;
		current_player->animation_speed &= 0xFFFF0000u;
		return;
	}
	polar_to_xy(current_player->heading_snapped, current_object->speed_int, &game->push_motion_x, &game->push_motion_y);
	game->push_motion_x += (uint16_t)current_player->push_x | (uint32_t)(uint16_t)current_player->push_y << 16;
	game->push_motion_y += (uint16_t)current_player->push_y | ((current_player->animation_speed & 0xFFFFu) << 16u);
	sum_dx = game->push_motion_x >> 4;
	game->push_motion_x = sum_dx;
	sum_dy = game->push_motion_y >> 4;
	game->push_motion_y = sum_dy;
	sum_dx = sum_dx * sum_dx + sum_dy * sum_dy;
	sum_dx = square_root(sum_dx);
	current_object->speed = (uint16_t)sum_dx << 12;
	if (current_object->speed_int < 0)
		current_object->speed = 0;
	if (current_object->speed > MAX_SPEED)
		current_object->speed = MAX_SPEED;
	sum_dx = game->push_motion_x;
	dy = game->push_motion_y;
	sum_dx = angle_of_vector(dy, sum_dx);
	current_player->heading = sum_dx;
	current_player->push_x = 0;
	current_player->push_y = 0;
	current_player->animation_speed &= 0xFFFF0000u;
}

/* Sets push_x and push_y from the floor: cleared, then the floor_types record's push added on slow,
   liquid, pushing (not while hopping) and slippery floors (with an attribute), not while invulnerable.
   In quicksand it leaves the push alone. */
void apply_floor_push(void)
{
	const struct floor_attribute_record *attribute = NULL;

	if ((current_object->flags & FLAG_IN_QUICKSAND) != 0u)
		return;
	current_player->push_x = 0;
	current_player->push_y = 0;
	if (current_player->invulnerable_timer < 0 && ((current_object->floor_type == FLOOR_SLIPPERY && current_object->floor_attribute != 0u) || current_object->floor_type == FLOOR_LIQUID || current_object->floor_type == FLOOR_SLOW || (current_object->floor_type == FLOOR_PUSHING && current_player->state != PLAYER_HOPPING)))
	{
		attribute = current_floor_attribute();
		current_player->push_x += attribute->push_x;
		current_player->push_y += attribute->push_y;
	}
}

/* For Mighty slipping off a ledge (player_state_dropping): one piece with a frame from the player's
   animation, at the player's position, that waits 16 frames before it falls (slip_piece_update). */
void spawn_slip_piece(void)
{
	struct object *piece = NULL;

	piece = allocate_object();
	if (piece == NULL)
		return;
	piece->sprite_flags = 0x1004u | (current_object->sprite_flags & SPRITE_FLIP_X);
	piece->sprite_frame = ((const struct edge_hang_animations *)(const void *)current_object->animation)->slip_piece_frame;
	piece->sprite_palette = current_object->sprite_palette;
	piece->sprite_offset_x = current_object->sprite_offset_x;
	piece->sprite_offset_y = current_object->sprite_offset_y;
	piece->flags = 0u;
	piece->handler = slip_piece_update;
	piece->slip_piece_wait = 16u;
	piece->speed_z = 0;
	piece->direction = current_player->ledge_side;
	piece->x = current_object->x;
	piece->y = current_object->y;
	piece->z = current_object->z;
	current_object = piece;
	project_object();
	current_object = object_cursor;
}

/* Mighty's slip piece: deleted off screen; waits while slip_piece_wait counts down from
   16, then falls (gravity 0x6000); drawn at its base when its direction (the ledge_side) is SIDE_Y_MAX
   or more, else under everything. */
void slip_piece_update(void)
{
	int16_t wait = 0;

	if (is_off_screen())
	{
		delete_current_object();
		return;
	}
	wait = current_object->slip_piece_wait;
	current_object->slip_piece_wait = wait - 1;
	if (wait <= 1)
	{
		current_object->speed_z += 0x6000u;
		current_object->z += current_object->speed_z;
	}
	update_screen_position();
	if ((int16_t)current_object->direction >= SIDE_Y_MAX)
		queue_sprite_at_base();
	else
		queue_sprite_in_bucket(255u);
}

/* For Ray slipping off a ledge: two pieces (the player's animation + 0x3A) thrown up (speed_z
   -0x80000) and apart at 0x8000 in x (ledge sides SIDE_Y_MIN, SIDE_Y_MAX and SIDE_NONE) or y (SIDE_X_MAX and SIDE_X_MIN), run by slip_pieces_update;
   needs 2 free objects. */
void spawn_slip_pieces(void)
{
	struct object *piece = NULL;

	if (game->free_object_count < 2)
		return;
	game->slip_piece_speed = 0x8000u;
	for (game->slip_pieces_left = 2; game->slip_pieces_left > 0; game->slip_pieces_left--)
	{
		piece = allocate_object();
		piece->sprite_flags = 0x1000u;
		piece->animation = record_at(current_object->animation, 58u);
		piece->sprite_palette = current_object->sprite_palette;
		piece->sprite_offset_x = 0;
		piece->sprite_offset_y = 0;
		piece->flags = 0u;
		piece->handler = slip_pieces_update;
		piece->speed_z = -0x80000;
		piece->direction = current_player->ledge_side;
		piece->animation_frame = 0u;
		piece->animation_speed = 4;
		piece->animation_timer = 0;
		piece->x = current_object->x;
		piece->y = current_object->y;
		piece->z = current_object->z;
		switch (piece->direction)
		{
		case SIDE_Y_MIN:
		case SIDE_Y_MAX:
		case SIDE_NONE:
			piece->speed_x = game->slip_piece_speed;
			piece->speed_y = 0;
			break;
		case SIDE_X_MAX:
		case SIDE_X_MIN:
			piece->speed_y = game->slip_piece_speed;
			piece->speed_x = 0;
			break;
		}
		/* the second goes the other way */
		game->slip_piece_speed = -game->slip_piece_speed;
	}
}

/* Ray's two slip pieces: each moves by speed_x and speed_y, falls (gravity 0x6000), animates and is
   deleted off screen (margins 32 and 80); drawn at its base when its direction (the ledge_side) is
   SIDE_Y_MAX or more, else under everything. */
void slip_pieces_update(void)
{
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	current_object->speed_z += 0x6000u;
	current_object->z += current_object->speed_z;
	project_object();
	if (is_off_screen_margin(32u, 80u))
	{
		delete_current_object();
		return;
	}
	animate();
	if ((int16_t)current_object->direction >= SIDE_Y_MAX)
		queue_sprite_at_base();
	else
		queue_sprite_in_bucket(255u);
}

/* The player's autopilot: takes a new path from path_request or all_players_path_request
   (follow_player_path_start) or runs the current one (follow_player_path_run), and hands back the speed
   to aim for on a path (0 with none). */
uint32_t follow_player_path(void)
{
	if (current_player->path_request != 0u)
	{
		current_player->path = current_player->path_request;
		current_player->path_request = 0u;
		return follow_player_path_start();
	}
	if (game->all_players_path_request == 0u)
		return current_player->path != 0u ? follow_player_path_run() : 0u;
	if (current_player->path == game->all_players_path_request)
		return follow_player_path_run();
	current_player->path = game->all_players_path_request;
	return follow_player_path_start();
}

/* Starts path on the player: path_pointer from player_path_offsets[path + player], speed 0, z on its
   floor, walking, not attacking, steering on and FLAG_AIM_AT_ONCE (so the first aim sets heading too); then its
   first record. */
uint32_t follow_player_path_start(void)
{
	const uint8_t entry = (uint8_t)(current_player->path + current_object->player);

	current_player->path_pointer = record_at(player_path_offsets_data, player_path_offsets[entry]);
	current_object->speed = 0;
	current_object->z = current_object->floor_z;
	current_object->speed_z = 0;
	current_player->state_timer = 0;
	use_normal_look();
	current_player->control_lock = 0u;
	current_player->state = PLAYER_WALKING;
	current_object->flags |= FLAG_AIM_AT_ONCE;
	return follow_player_path_load_record();
}

/* Runs the current path: during a wait the speed to aim for is 0 (speed stopped below 32) until
   path_wait runs out; else the player heads for the record's point until within 8 in x and y (at once
   with PATH_PASS_BY), then the next record. */
uint32_t follow_player_path_run(void)
{
	const struct player_path_step *step = NULL;
	int16_t wait = 0;

	game->all_players_path_request = 0u;
	if (current_player->path_wait == 0)
	{
		step = current_player->path_pointer;
		if ((step->flags & PATH_PASS_BY) == 0u && ((uint16_t)(current_object->x_int - step->x_or_wait + 8u) >= 0x11u || (uint16_t)(current_object->y_int - step->y + 8u) >= 0x11u))
			return follow_player_path_aim_at_point();
		return follow_player_path_next_record();
	}
	wait = current_player->path_wait;
	current_player->path_wait = wait - 1;
	if (wait <= 1)
		return follow_player_path_next_record();
	if (current_object->speed_int < 32)
		current_object->speed = 0;
	return 0u;
}

/* Moves path_pointer to the next record unless its speed is negative, which ends the path (path = 0). */
uint32_t follow_player_path_next_record(void)
{
	const struct player_path_step *next = current_player->path_pointer + 1;

	if (next->speed >= 0)
	{
		current_player->path_pointer = next;
		return follow_player_path_load_record();
	}
	current_player->path = 0u;
	return follow_player_path_target_speed();
}

/* Starts the path record at path_pointer: path_speed from it; PATH_JUMP makes the player jump; a speed
   of 0 makes it wait path_wait (the record's second value) frames, else it heads for the record's point
   (follow_player_path_aim_at_point). */
uint32_t follow_player_path_load_record(void)
{
	const struct player_path_step *step = current_player->path_pointer;

	current_player->path_speed = step->speed;
	if ((step->flags & PATH_JUMP) != 0u)
	{
		current_player->state = PLAYER_JUMPING;
		current_player->substate = 0u;
		current_player->ledge_side = -1;
	}
	if (current_player->path_speed != 0u)
	{
		current_player->path_wait = 0;
		return follow_player_path_aim_at_point();
	}
	current_player->path_wait = step->x_or_wait;
	return follow_player_path_target_speed();
}

/* Turns target_heading and facing_angle toward the point of the current path record (its x and y) and,
   on a path's first record (FLAG_AIM_AT_ONCE, cleared here), heading too; then
   follow_player_path_target_speed. */
uint32_t follow_player_path_aim_at_point(void)
{
	const struct player_path_step *step = current_player->path_pointer;
	const uint16_t dx = step->x_or_wait - current_object->x_int;
	const uint16_t dy = step->y - current_object->y_int;
	const uint32_t heading = (angle_of_vector(dy, dx) - 128u) & 0x3FFu;

	current_player->target_heading = heading;
	current_player->facing_angle = heading;
	if ((current_object->flags & FLAG_AIM_AT_ONCE) != 0u)
		current_player->heading = heading;
	current_object->flags &= ~FLAG_AIM_AT_ONCE;
	return follow_player_path_target_speed();
}

/* Hands back path_speed << 16 as the speed to aim for; a slow path (32 or less) gives 0, and stops the
   player, once its speed is under 32. */
uint32_t follow_player_path_target_speed(void)
{
	const int32_t target_speed = (uint32_t)current_player->path_speed << 16;

	if (target_speed <= 0x200000 && current_object->speed_int < 32)
	{
		current_object->speed = 0;
		return 0u;
	}
	return target_speed;
}

/* The player's state 'state', from its substate 0. */
static void set_contact_state(uint8_t state)
{
	current_player->state = state;
	current_player->substate = 0u;
}

/* Caps the player's health at its setting's maximum, left in the low byte of health_limit; then nothing
   holds the player. */
static void cap_player_health(uint16_t *health_limit)
{
	*health_limit = (*health_limit & 0xFF00u) | (uint8_t)max_health_by_setting[current_player->joined_health_setting * 2u];
	if (current_object->health > (int8_t)*health_limit)
		current_object->health = *health_limit;
	check_player_contacts_clear_state();
}

/* Counts a touched ring. Health settings 0 and 4: a health each; else one for every 4 rings (settings 1
   and 2) or 8 (3), half as many with 2 or more playing. The count's limit is built in health_limit's low
   byte, over what its high byte held. */
static void collect_ring(uint16_t *health_limit)
{
	current_player->stage_rings++;
	current_player->rings++;
	current_player->flags |= PLAYER_FLAG_GOT_RING;
	switch (game->health_setting)
	{
	case 0:
	case 4:
		current_object->health++;
		cap_player_health(health_limit);
		return;
	case 1:
	case 2:
		*health_limit = (*health_limit & 0xFF00u) | 4u;
		break;
	case 3:
		*health_limit = (*health_limit & 0xFF00u) | 8u;
		break;
	}
	if (game->players_in_play >= 2)
		*health_limit >>= 1;
	current_player->rings_to_health++;
	if (current_player->rings_to_health >= (int8_t)*health_limit)
	{
		current_object->health++;
		current_player->rings_to_health = 0;
	}
	cap_player_health(health_limit);
}

/* Puts the player in state 'state' for a hazard; a new one (not the last one) also gives its substate and
   hurt_contact_delay 2. */
static void take_hazard(struct object *toucher, uint8_t substate, uint8_t state)
{
	if (current_player->last_hazard != toucher)
	{
		current_player->substate = substate;
		current_player->last_hazard = toucher;
		current_player->hurt_contact_delay = 2;
	}
	current_player->state = state;
}

/* Takes back this frame's move, z too. */
static void return_to_previous_place(void)
{
	return_to_previous_floor();
	current_object->z = current_player->previous_z;
}

/* Bounces the player off what it ran into, toward the side its direction, half a quadrant on, falls in. */
static void bounce_off_contact(void)
{
	start_bounce(((current_object->direction + 0x80u) & 0x3FFu) >> 8);
}

/* Stands the player against the spiked box: stopped, its normal palette, steering again and not
   attacking. */
static void stand_against_box(void)
{
	halt_player();
	current_player->control_lock = 0u;
	current_player->state = PLAYER_STANDING;
	current_player->state_timer = -1;
	use_normal_look();
	current_object->flags &= ~FLAG_BOX_BUSY;
	current_object->flags &= ~FLAG_CANNOT_BE_HELD;
}

/* The player against a moving box: a jumping player that touched a side of it attacks it; otherwise it goes
   back to its previous place, and either stands (or bounces, at 5 pixels a frame or more) or, before the
   box in x or inside it, is carried along with the box. */
static void touch_box(struct object *box, uint16_t *health_limit)
{
	uint16_t sides = 0;
	uint32_t box_x = 0, box_y = 0;

	game->contact_saved_x = current_object->x;
	game->contact_saved_y = current_object->y;
	return_to_previous_place();
	sides = side_of_box(box);
	/* bug kept: the box's y offset stays in health_limit, and collect_ring halves what it finds
	   there */
	*health_limit = box->hitbox_offset_y;
	game->contact_box_side = sides;
	if (sides != BOX_SIDE_LOW_X && sides != 0u && current_player->state == PLAYER_JUMPING)
	{
		check_player_contacts_attack(box);
		return;
	}
	current_object->flags |= FLAG_NO_EDGE_PUSH;
	if (game->contact_box_side != 0u)
	{
		if (game->contact_box_side != BOX_SIDE_LOW_X)
		{
			if (current_object->speed_int < 1280)
				stand_against_box();
			else
				bounce_off_contact();
			return;
		}
		current_object->x = game->contact_saved_x;
		current_object->y = game->contact_saved_y;
	}
	box_x = box->speed_x;
	box_y = box->speed_y * 2u;
	unproject_point(&box_x, &box_y);
	current_object->x += box_x * 2u;
	current_player->previous_x = current_object->x;
	current_object->y += box_y;
	current_player->previous_y = current_object->y;
	stand_against_box();
}

/* The player falls off where it is (the edge of a sinkhole), with the direction and twice the speed it had;
   heading and ledge_side come from the object. */
static void fall_from_contact(const struct object *toucher, uint16_t *health_limit)
{
	current_object->flags |= FLAG_ON_SINKHOLE_EDGE;
	current_player->flags &= ~PLAYER_FLAG_NO_TEETER;
	current_player->flags &= ~PLAYER_FLAG_OVER_EDGE;
	if (current_player->state == PLAYER_OVER_EDGE || current_player->state == PLAYER_DROPPING)
		return;
	if (current_object->speed_x == 0 && current_object->speed_y == 0)
	{
		current_object->speed = 0;
		current_object->direction = toucher->direction;
	}
	if (current_player->state == PLAYER_SKIDDING && current_object->speed_int == 0)
	{
		current_object->speed = 0x1000000;
		set_speed_from_direction();
	}
	change_state_keeping_previous(PLAYER_OVER_EDGE);
	current_player->substate = OVER_EDGE_JUMPED;
	current_object->floor_block = -1;
	current_object->floor_z = NO_FLOOR_Z;
	current_player->ledge_pullback = 0;
	current_player->slip_distance = 0;
	current_player->control_lock = 0u;
	current_object->flags &= ~FLAG_AT_OBJECT_EDGE;
	use_normal_look();
	current_player->heading = toucher->direction;
	current_object->speed_x = current_object->speed_x * 2u;
	current_object->speed_y = current_object->speed_y * 2u;
	current_player->ledge_side = toucher->direction >> 8;
	*health_limit = previous_floor_depth();
	current_player->fall_draw_depth = *health_limit;
}

/* Sets push_x and push_y 0x6000 long toward the object the player touches; returns the cosine part,
   which check_player_contacts takes next as health_limit. */
static uint16_t push_toward_contact(void)
{
	const struct object *toucher = object_or_first(current_object->touched_by);
	const uint16_t dx = toucher->x_int - current_object->x_int;
	const uint16_t dy = toucher->y_int - current_object->y_int;
	const uint32_t angle = (angle_of_vector(dy, dx) - 128u) & 0x3FFu;
	const uint32_t cosine_part = (int32_t)(cosine_table[angle] * 0x6000u) >> 16;

	current_player->push_x = (int32_t)(sine_table[angle] * 0x6000u) >> 16;
	current_player->push_y = -cosine_part;
	return cosine_part;
}

/* Quicksand: FLAG_IN_QUICKSAND (its sound on the first frame), touch_distance replaced by its square root;
   from 8 down the player is caught (a splash and a sound the first time). Pushes the player toward it. */
static void sink_into_contact(uint16_t *health_limit)
{
	const bool already_in = (current_object->flags & FLAG_IN_QUICKSAND) != 0u;
	bool already_caught = false;

	current_object->flags |= FLAG_IN_QUICKSAND;
	if (!already_in)
		play_sound(sink_voices[current_object->kind]);
	current_object->touch_distance = square_root((uint16_t)current_object->touch_distance);
	if (current_object->touch_distance <= 8)
	{
		already_caught = (current_player->flags & PLAYER_FLAG_CAUGHT) != 0u;
		current_player->flags |= PLAYER_FLAG_CAUGHT;
		if (!already_caught)
		{
			current_player->sink_depth = 0;
			current_player->mishap_flag = 0xFFu;
			play_character_voice(&voice_struggle);
			spawn_sink_swirl();
		}
	}
	*health_limit = push_toward_contact();
}

/* The object the player touches, when there is something to do with it; else NULL: on a path (but paths
   20 to 22), untouched, an object with FLAG_NO_CONTACT, or a hazard while invulnerable. */
static struct object *contact_to_act_on(void)
{
	struct object *object = NULL;

	if (current_player->path_request != 0u || game->all_players_path_request != 0u || (current_player->path != 0u && (current_player->path < 20 || current_player->path > 22)) || (current_object->flags & FLAG_TOUCHED) == 0u)
		return NULL;
	object = object_or_first(current_object->touched_by);
	if ((object->flags & FLAG_NO_CONTACT) != 0u)
		return NULL;
	if (object->kind != CONTACT_GRAB)
		current_object->flags &= ~FLAG_GRIP;
	/* the kinds that an invulnerable player goes through */
	switch (object->kind)
	{
	case CONTACT_SOLID:
	case CONTACT_ELECTRIC_POLE:
	case CONTACT_FIREBALL:
	case CONTACT_MOVING_BOX:
	case CONTACT_QUICKSAND:
	case CONTACT_WHIRLWIND:
	case CONTACT_FIRE_SPAWNER:
	case CONTACT_HURT_IN_PLACE:
		if (current_player->invulnerable_timer >= 0)
			return NULL;
		break;
	}
	return object;
}

/* The contacts that hurt, tumble, stun or blow away the player; false when object is not one of them. */
static bool apply_hazard_contact(struct object *object)
{
	switch (object->kind)
	{
	case CONTACT_CRAWLER:
	case CONTACT_HAZARD_2:
	case CONTACT_HAZARD_3:
	case CONTACT_TREADMILL:
		check_player_contacts_hurt_unless_invulnerable(object);
		return true;
	case CONTACT_HEAVY:
	case CONTACT_CRAWLER_SHELL:
	case CONTACT_ROLLER:
	case CONTACT_ICICLE:
		check_player_contacts_hurt(object);
		return true;
	case CONTACT_PADDED_WALL:
		check_player_contacts_attack_or_hurt(HURT_PADDED_WALL, object);
		return true;
	case CONTACT_FENCE_POST:
	case CONTACT_ELECTRIC_POLE:
		take_hazard(object, HURT_ELECTRIC, PLAYER_HURT);
		return true;
	case CONTACT_HURT_IN_PLACE:
		take_hazard(object, 0u, PLAYER_HURT);
		return true;
	case CONTACT_FLAME:
	case CONTACT_FIREBALL:
		take_hazard(object, 0u, PLAYER_TUMBLING);
		return true;
	case CONTACT_SPIKE_PANEL:
		if (current_player->state != PLAYER_STUNNED)
			set_contact_state(PLAYER_STUNNED);
		return true;
	case CONTACT_FIRE_BLAST:
	case CONTACT_FIRE_SPAWNER:
		set_contact_state(PLAYER_BLOWN_AWAY);
		return true;
	case CONTACT_GEYSER:
		current_object->flags |= FLAG_NO_EDGE_PUSH;
		check_player_contacts_hurt_unless_invulnerable(object);
		return true;
	case CONTACT_GEYSER_FRONT:
		current_object->flags |= FLAG_NO_EDGE_PUSH;
		check_player_contacts_hurt(object);
		return true;
	}
	return false;
}

/* A jumping player is held by a grab or a vine. */
static void hold_jumping_player(struct object *object)
{
	if ((current_object->flags & FLAG_CANNOT_BE_HELD) != 0u || current_player->state != PLAYER_JUMPING)
		return;
	current_player->holder = object;
	set_contact_state(PLAYER_HELD);
	current_object->sprite_flags &= ~SPRITE_FLIP_X;
	current_object->sprite_frame = character_value(0x1B10u, 0x5230u, 0x3678u);
	use_normal_look();
}

/* A propped board: a jumping player attacks it, a slow one is stopped by it, a fast one sticks to it. */
static void touch_propped_board(struct object *object, uint16_t *health_limit)
{
	if (current_player->state == PLAYER_JUMPING)
		check_player_contacts_attack(object);
	else if (current_object->speed_int < 512)
		*health_limit = check_player_contacts_solid(*health_limit, object);
	else
		set_contact_state(PLAYER_STUCK);
}

/* A rod's handle is grabbed once its rod is at the grabbable angle. */
static void grab_rod(const struct object *object)
{
	const struct object *rod = object->parent;

	if (rod->handle_rod.angle != ROD_GRABBABLE_ANGLE)
		return;
	set_contact_state(PLAYER_CLIMBING_OBJECT);
	current_player->climb_remaining = object->spawn_arg_2;
}

/* What touching an object does to the player, by the kind of the object in touched_by: rings give rings
   and health, hazards hurt or tumble it, solid kinds stop or bounce it, others launch, hold, catch or
   sink it. health_limit is what the last HUD drawing, floor or screen edge routine left: the ring count
   builds its limit in its low byte, and, a bug kept, its bit 8 shows with two or more playing. Returns
   it as the contact left it, for the next check. */
uint16_t check_player_contacts(uint16_t health_limit)
{
	struct object *object = contact_to_act_on();

	if (object == NULL)
	{
		check_player_contacts_clear_state();
		return health_limit;
	}
	if (apply_hazard_contact(object))
		return health_limit;
	switch (object->kind)
	{
	case CONTACT_RING:
	case CONTACT_RING_2:
		collect_ring(&health_limit);
		break;
	case CONTACT_SOLID:
	case CONTACT_SOLID_STURDY:
	case CONTACT_CRATE:
	case CONTACT_RAM_TARGET:
		health_limit = check_player_contacts_solid(health_limit, object);
		break;
	case CONTACT_CATAPULT:
	case CONTACT_CATAPULT_HIGH:
		if (object->catapult.state == CATAPULT_FIRED)
		{
			current_player->state = PLAYER_LAUNCHED;
			current_player->substate = object->kind == CONTACT_CATAPULT_HIGH;
		}
		break;
	case CONTACT_GRAB:
	case CONTACT_VINE:
		hold_jumping_player(object);
		break;
	case CONTACT_PROPPED_BOARD:
		touch_propped_board(object, &health_limit);
		break;
	case CONTACT_MOVING_BOX:
		touch_box(object, &health_limit);
		break;
	case CONTACT_ROD_HANDLE:
		grab_rod(object);
		break;
	case CONTACT_SINKHOLE_EDGE:
		fall_from_contact(object, &health_limit);
		break;
	case CONTACT_QUICKSAND:
		sink_into_contact(&health_limit);
		break;
	case CONTACT_SINKHOLE_RIM:
		current_player->flags |= PLAYER_FLAG_NO_TEETER;
		current_object->flags &= ~FLAG_ON_SINKHOLE_EDGE;
		break;
	case CONTACT_TORNADO:
		if ((current_player->flags & PLAYER_FLAG_CAUGHT) == 0u)
			set_contact_state(PLAYER_SWEPT_AWAY);
		break;
	case CONTACT_WHIRLWIND:
		if (current_player->state != PLAYER_TRIPPED && current_player->state != PLAYER_TEETERING && current_player->state != PLAYER_OVER_EDGE
		    && current_player->state != PLAYER_HURT && current_object->floor_type != FLOOR_QUICKSAND && current_object->floor_type != FLOOR_LIQUID)
			set_contact_state(PLAYER_TRIPPED);
		break;
	case CONTACT_LID_TRAP:
		set_contact_state(PLAYER_STUCK_ON_OBJECT);
		break;
	case CONTACT_GRIP:
		set_contact_state(PLAYER_HELD_STILL);
		break;
	case CONTACT_RISING_SAW:
		set_contact_state(PLAYER_KNOCKED_OFF);
		break;
	}
	return health_limit;
}

/* Nothing holds the player: not pushed out, no last hazard or damaged object (the next touch counts as
   new), not gripping, halted or in quicksand, and teetering again. */
void check_player_contacts_clear_state(void)
{
	current_player->pushed_out = 0;
	current_player->last_hazard = NULL;
	current_player->last_damaged = NULL;
	current_object->flags &= ~FLAG_GRIP;
	current_object->flags &= ~FLAG_HALTED;
	current_object->flags &= ~FLAG_IN_QUICKSAND;
	current_player->flags &= ~PLAYER_FLAG_NO_TEETER;
}

/* Ignores toucher while invulnerable_timer runs (check_player_contacts_clear_state); else
   check_player_contacts_hurt. */
void check_player_contacts_hurt_unless_invulnerable(struct object *toucher)
{
	if (current_player->invulnerable_timer >= 0)
	{
		check_player_contacts_clear_state();
		return;
	}
	check_player_contacts_hurt(toucher);
}

/* Hurts the player with substate 0 (check_player_contacts_attack_or_hurt), so a jumping player attacks
   instead. */
void check_player_contacts_hurt(struct object *toucher)
{
	check_player_contacts_attack_or_hurt(0u, toucher);
}

/* A jumping player attacks toucher (check_player_contacts_attack); otherwise it is hurt, taking
   new_substate and hurt_contact_delay 2 only for a new toucher. */
void check_player_contacts_attack_or_hurt(uint8_t new_substate, struct object *toucher)
{
	if (current_player->state == PLAYER_JUMPING)
		check_player_contacts_attack(toucher);
	else
		take_hazard(toucher, new_substate, PLAYER_HURT);
}

/* Sends the player out of what holds it, toward the screen centre (aimed the first frame). */
static void push_player_out_of_solid(uint16_t *health_limit)
{
	int32_t step_x = 0, step_y = 0;

	if (current_player->pushed_out == 0)
	{
		*health_limit = aim_at_screen_centre(&step_x, &step_y);
		current_player->push_out_x = step_x;
		current_player->push_out_y = step_y;
		current_object->speed = 0;
		current_player->ground_speed = 0;
	}
	current_player->pushed_out = -1;
	current_player->previous_x = current_object->x;
	current_player->previous_y = current_object->y;
	current_object->x += current_player->push_out_x;
	current_object->y += current_player->push_out_y;
	current_player->jump_delay = 2;
	current_player->state = PLAYER_STANDING;
}

/* The solid object stops the player: back to its previous place and floor, bouncing at 5 pixels a frame or
   more (not off a crate), else standing. */
static void block_player(const struct object *toucher)
{
	current_object->flags |= FLAG_NO_EDGE_PUSH;
	return_to_previous_place();
	if (toucher->kind != CONTACT_CRATE && current_object->speed_int >= 1280)
	{
		bounce_off_contact();
		return;
	}
	halt_player();
	current_player->control_lock = 0u;
	current_player->state = PLAYER_STANDING;
}

/* The player against a solid object: jumping, it attacks it; otherwise it goes back to its previous place
   and floor and bounces at 5 pixels a frame or more (not off a crate) or stops. After 30 frames on the same
   object it is pushed out toward the screen centre (pushed_out); climbing, it undoes the climb step. Returns
   health_limit, which aiming the push replaces. */
uint16_t check_player_contacts_solid(uint16_t health_limit, struct object *toucher)
{
	int8_t push_out_delay = 0;

	if (current_player->state == PLAYER_JUMPING)
	{
		check_player_contacts_attack(toucher);
		return health_limit;
	}
	if (current_player->state == PLAYER_CLIMBING)
	{
		if (current_player->invulnerable_timer >= 0)
		{
			check_player_contacts_clear_state();
			return health_limit;
		}
		if (current_player->pushed_out != 0)
			return health_limit;
		if (current_player->last_hazard != toucher)
		{
			current_player->push_out_delay = 30;
			current_player->last_hazard = toucher;
		}
		push_out_delay = current_player->push_out_delay;
		current_player->push_out_delay = push_out_delay - 1;
		if (push_out_delay <= 1)
			current_player->pushed_out = -1;
		current_player->screen_x = current_player->saved_screen_x;
		current_object->projected_y = current_player->saved_screen_y;
		current_object->z = current_player->previous_z;
		current_player->climb_remaining = current_player->saved_climb_remaining;
		current_object->animation_speed = -1;
		current_object->animation_frame = 0u;
		current_player->step_accumulator = 0;
		current_player->side_step_accumulator = 0;
		return health_limit;
	}
	if (current_player->state == PLAYER_STUNNED)
		return health_limit;
	if (current_player->pushed_out < 0)
	{
		push_player_out_of_solid(&health_limit);
		return health_limit;
	}
	if (current_player->last_hazard != toucher)
	{
		current_player->push_out_delay = 30;
		current_player->last_hazard = toucher;
		block_player(toucher);
		return health_limit;
	}
	push_out_delay = current_player->push_out_delay;
	current_player->push_out_delay = push_out_delay - 1;
	if (push_out_delay <= 1)
		push_player_out_of_solid(&health_limit);
	else
		block_player(toucher);
	return health_limit;
}

/* The kinds that take a hit without giving way. */
static bool is_sturdy(uint8_t kind)
{
	return kind == CONTACT_SOLID_STURDY || kind == CONTACT_HEAVY || kind == CONTACT_PADDED_WALL || kind == CONTACT_CRAWLER_SHELL || kind == CONTACT_FENCE_POST
	       || kind == CONTACT_PROPPED_BOARD || kind == CONTACT_ROLLER || kind == CONTACT_MOVING_BOX;
}

/* A jumping player hits toucher once: toucher is marked hit and loses attack_power health. If that finishes
   it and it is not sturdy, the player gets hit_stop 3; else it is thrown back with a hop, along toucher's
   direction (FLAG_SENDS_ITS_WAY) or back the way it came. */
void check_player_contacts_attack(struct object *toucher)
{
	int8_t attack_power = 0, health = 0;

	if (current_player->last_damaged == toucher)
		return;
	current_player->last_damaged = toucher;
	toucher->flags |= OBJECT_HIT;
	attack_power = current_player->attack_power;
	health = toucher->health;
	toucher->health = health - attack_power;
	if (health <= attack_power && !is_sturdy(toucher->kind))
	{
		current_player->hit_stop = 3u;
		return;
	}
	current_object->flags |= FLAG_HOLD_HEADING;
	if ((toucher->flags & FLAG_SENDS_ITS_WAY) != 0u)
		current_object->direction = toucher->direction;
	else if (current_object->speed_int != 0)
		current_object->direction = (current_object->direction + 0x200u) & 0x3FFu;
	else
		current_object->direction = toucher->direction & 0x3FFu;
	hop_back();
	current_object->x = current_player->previous_x;
	current_object->y = current_player->previous_y;
}
