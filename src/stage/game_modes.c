/**
 *    Name:        stage/game_modes.c
 *    Description: the game modes (run_game_mode) and what a stage frame runs: starting a stage, layer blending, the stage clear check, the player summary, stage slots and events, restart points, the player objects, the GAME OVER banner and the demo prompt
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include <stdbool.h>
#include <string.h>

#include "game.h"

/* The bits of the layers' blends, after names.h's */
#define LAYER_BLENDED 0x1000u
#define LAYER_BLEND_MASK 0x3Fu
#define BLEND_FACTOR_MASK 0xF00u
#define BLEND_ENABLED 0x800u

/* A stage clear banner's flags: it is the CLEARED one, not the stage's name */
#define BANNER_CLEARED 1u

/* True the first time the set-up of this bit is asked for; the bit stays set */
static bool set_up_once(uint32_t bit)
{
	const uint32_t done = game->stage_init_flags;

	game->stage_init_flags = done | bit;
	return (done & bit) == 0u;
}

/* A game is on, not a demo */
static bool game_running(void)
{
	return (int8_t)game->game_in_progress < 0;
}

/* A player who is not playing: status bit 7 clear */
static bool player_out(uint32_t player_number)
{
	return (game->player_statuses[player_number] & STATUS_IN_PLAY) == 0u;
}

/* With no player left, saves the mode and goes to game over, which the caller runs */
static bool game_over_without_players(void)
{
	if ((game->player_statuses[0] | game->player_statuses[1] | game->player_statuses[2] | game->player_status_spare) != 0u)
		return false;
	game->saved_game_mode = game->game_mode;
	game->game_mode = GAME_MODE_GAME_OVER;
	game->game_mode_timer = 0;
	return true;
}

/* Empties the lists of what can touch what. */
static void clear_contact_lists(void)
{
	game->hitter_list = NULL;
	game->touchable_list = NULL;
	game->platform_list = NULL;
	game->rider_list = NULL;
	game->wall_list = NULL;
	game->zone_list = NULL;
}

/* The camera's speeds and the stage's passing states, cleared as a scene is set up */
static void clear_stage_motion(void)
{
	game->unused_game_byte = 0u;
	game->camera_ground_speed_vx = 0u;
	game->camera_ground_speed_vy = 0u;
	game->camera_slope_speed_vx = 0u;
	game->camera_slope_speed_vy = 0u;
	game->camera_slope_speed = 0u;
	game->camera_slope_direction = 0u;
	game->camera_scroll_direction = 0u;
	game->unused_camera_speed_word = 0u;
	game->player_dropping_in = 0u;
	game->player_dropping_in_before = 0u;
	game->grey_screen_active = 0u;
	game->grey_screen_ended = 0u;
	game->player_mishap = 0u;
	game->all_players_path_request = 0u;
}

/* What a scene that does not start a stage clears as it is set up */
static void clear_scene_state(void)
{
	clear_stage_motion();
	game->game_mode_timer = 0;
	game->players_pulled = 0u;
	game->stage_exit_started = 0u;
	game->stage_06_shake = 0u;
}

/* The frame's contacts: zones, hits, walls and platforms. */
static void check_contacts(void)
{
	check_zones();
	check_hits();
	check_walls();
	check_platforms();
}

/* The spawners of what comes into view, each in turn. */
static void spawn_stage_objects(void)
{
	spawn_objects_by_type();
	spawn_ring_rows();
	spawn_walls();
	spawn_bridge_groups();
	spawn_object_groups();
	spawn_objects_by_handler();
}

/* The stage frame where the scroll stands: the floors near the view, the restart point, the spawners and
   the contacts */
static void run_stage_objects(void)
{
	find_nearby_floor_blocks();
	update_restart_point();
	spawn_stage_objects();
	check_contacts();
}

/* A stage's frame: the scroll, from speed, and its tiles, then run_stage_objects. */
void run_stage_frame(uint32_t speed)
{
	scroll_stage(speed);
	run_stage_objects();
}

/* Sets cleared_stages and, by it, the stage to play (stage_order); no stage set-up is done yet */
static void set_cleared_stages(uint16_t count)
{
	game->cleared_stages = count;
	game->stage = read_unaligned16(record_at(stage_order_data, count * 2u));    /* (at an odd address) */
	game->stage_init_flags = 0u;
}

/* One frame of the game: runs the mode game_mode names. A mode that changes game_mode runs the new one in
   the same frame (run_game_mode again). At most 4 deep in a frame: a mode, play, an event mode of
   stage_events (or the stage change), game over; an event mode reached from play does not go back to it in
   that frame. */
void CONSOLE_ORIGINAL(run_game_mode)(void)
{
	switch (game->game_mode)
	{
	case GAME_MODE_START_GAME:
	case GAME_MODE_NEW_GAME:
		game_mode_start_game();
		return;
	case GAME_MODE_INTRO:
		game_mode_intro();
		return;
	case GAME_MODE_START_STAGE:
	{
		uint32_t speed = 0u;

		start_stage(&speed);
		return;
	}
	case GAME_MODE_PLAY:
	case GAME_MODE_PLAY_5:
	case GAME_MODE_PLAY_6:
		game_mode_play_stage();
		return;
	case GAME_MODE_MAP:
		game_mode_map();
		return;
	case GAME_MODE_GAME_OVER:
		game_mode_game_over();
		return;
	case GAME_MODE_STAGE_SELECT:
		game_mode_stage_select();
		return;
	case GAME_MODE_SCROLL_ONLY:
		game_mode_scroll_only();
		return;
	case GAME_MODE_STAGE_05_SWITCH:
	case GAME_MODE_STAGE_05_SWITCH_B:
		game_mode_stage_05_switch();
		return;
	case GAME_MODE_STAGE_04_QUAKES:
		game_mode_stage_04_quakes();
		return;
	case GAME_MODE_STAGE_08_RUSH:
		game_mode_stage_08_rush();
		return;
	case GAME_MODE_CONTINUE:
		game_mode_continue();
		return;
	case GAME_MODE_MESSAGES:
		game_mode_messages();
		return;
	case GAME_MODE_STAGE_06_OPENING:
		game_mode_stage_06_opening();
		return;
	case GAME_MODE_SCREEN_WIPE:
		game_mode_screen_wipe();
		return;
	case GAME_MODE_STAGE_09_DRIFT:
		game_mode_stage_09_drift();
		return;
	case GAME_MODE_STAGE_09_WIPE:
		game_mode_stage_09_wipe();
		return;
	case GAME_MODE_STAGE_09_SPEECH:
		game_mode_stage_09_speech();
		return;
	case GAME_MODE_STAGE_03_END:
		game_mode_stage_03_end();
		return;
	case GAME_MODE_SCROLL_HELD:
		game_mode_scroll_held();
		return;
	case GAME_MODE_STAGE_CLEAR:
		game_mode_stage_clear();
		return;
	case GAME_MODE_ENDING:
		game_mode_ending();
		return;
	case GAME_MODE_ROPE_BRIDGE:
		game_mode_rope_bridge();
		return;
	case GAME_MODE_STAGE_08_SCRIPT:
		game_mode_stage_08_script();
		return;
	case GAME_MODE_CHARACTER_SELECT:
		game_mode_character_select();
		return;
	case GAME_MODE_STAGE_08_RIDE:
		game_mode_stage_08_ride();
		return;
	case GAME_MODE_RESULTS:
		game_mode_stage_results();
		return;
	case GAME_MODE_STAGE_CHANGE:
		game_mode_stage_change_fade();
		return;
	case GAME_MODE_ESCAPE:
		game_mode_escape();
		return;
	case GAME_MODE_YOU_FAILED:
		game_mode_you_failed();
		return;
	}
}

/* Starting a game or a demo: the screen and the player blocks cleared, no player playing, the player
   objects started. A game starts from no stage cleared and goes to character select; a demo takes its
   stage from demo_input and starts it. */
void game_mode_start_game(void)
{
	game->display_off_frames = 2u;
	video_display_off();
	video_text_clear();
	clear_first_page_and_scrolls();
	if (game_running())
	{
		set_cleared_stages(0u);
		game->current_screen = SYSTEM_MODE_GAME;
		game->game_frames = 0u;
	}
	else
		game->stage = game->demo_input->stage_number;
	game->stage_start_kind = 0u;
	game->player_statuses[0] = 0u;
	game->player_statuses[1] = 0u;
	game->player_statuses[2] = 0u;
	game->player_status_spare = STATUS_PLAYING;
	game->stage_init_flags = 0u;
	game->intro_character = -1;
	game->players_in_play = 0;
	set_screen_mode(0u);
	clear_player_blocks();
	start_player_objects();
	if (game_running())
		game->game_mode = GAME_MODE_CHARACTER_SELECT;
	else
	{
		game->stage_start_kind = 0xFFu;
		game->game_mode = GAME_MODE_START_STAGE;
	}
	game->current_game_mode = GAME_MODE_START_GAME;
	reset_electric_fence();
}

/* The contacts, the scroll and every stage gimmick as a stage starts them */
static void reset_stage_state(void)
{
	uint32_t i = 0u;

	clear_contact_lists();
	game->skip_player_summary = 0xFFu;
	clear_stage_motion();
	game->scroll_drift_vx = 0u;
	game->scroll_drift_vy = 0u;
	game->scroll_drift_speed = 0u;
	game->scroll_drift_direction = 0u;
	for (i = 0u; i < 3u; i++)
		game->players_finished[i] = 0u;
	game->goal_unlocked = 0u;
	for (i = 0u; i < 4u; i++)
		game->unused_player_flags[i] = 0u;
	game->unused_stage_byte = 0u;
	game->map_screen_active = 0u;
	game->per_player_view_mode = 0u;
	game->players_pulled = 0u;
	game->handle_rod_drop_players = 0u;
	game->stage_exit_started = 0u;
	game->chaser_object = NULL;
	game->scroll_resume_request = 0u;
	game->demo_prompt_shown = 0u;
	game->event_0d_active = 0u;
	game->players_frozen = 0u;
	game->rope_bridge_collapsing = 0u;
	game->barred_gate_closing = 0u;
	game->stage_08_riding = 0u;
	game->stage_08_ride_phase = 0u;
	game->ending_finished = 0u;
	game->stage_09_drift_fast = 0u;
	game->group_leader_0_held = 0u;
	game->group_leaders_1_3_held = 0u;
	game->sand_block_leader_active = 0u;
	game->chaser_stopped = 0u;
	game->sliding_door_opened = 0u;
	game->stage_b_sound_done = 0u;
	game->spiked_press_object = NULL;
	game->icicle_dropper_ready = 0xFFu;
}

/* A stage starts: cleared_stages + 1 (at most 14) if stage_start_kind is 0, player objects restarted
   unless it is negative, contact lists and stage state cleared; blending, view (a demo's start section
   from demo_input), map, goal, floors, spawns, stage_start_sounds[stage], palette; then play. In a game the
   lamps 0x15 (0x14 when cleared_stages is even and at least 2). speed takes the number of the last player
   object restarted, which a scroll before the player summary counts them moves by. */
void start_stage(uint32_t *speed)
{
	if (game->stage_start_kind == 0u)
	{
		set_cleared_stages(game->cleared_stages + 1u);
		if ((int8_t)game->cleared_stages > 14)
			set_cleared_stages((game->cleared_stages & 0xFF00u) | 14u);
	}
	if ((int8_t)game->stage_start_kind >= 0)
		*speed = restart_player_objects();
	reset_stage_state();
	apply_stage_layer_blending();
	start_stage_view();
	if (!game_running())
	{
		game->stage_start_section = game->demo_input->start_section;
		move_camera_to_start_section();
		game->demo_input = game->demo_input + 1;
	}
	load_stage_map_pointers();
	load_stage_goal();
	find_nearby_floor_blocks();
	start_spawns_by_type();
	play_sound(stage_start_sounds[game->stage]);
	game->game_mode = GAME_MODE_PLAY;
	game->current_game_mode = GAME_MODE_START_STAGE;
	game->stage_start_kind = 0u;
	if (game->game_in_progress != 0u)
	{
		const int16_t cleared = game->cleared_stages;

		platform_lamps_set(cleared >= 2 && (cleared & 1) != 0 ? 0x14u : 0x15u);
	}
	load_stage_palette();
}

/* A frame of play: the player summary (on stage 11 in a game it also closes joining, once); game over
   with no player left; the stage clear check; then, unless that changed the mode, the grey screen, the
   stage frame and the stage's events. A changed mode runs at once. */
void game_mode_play_stage(void)
{
	uint32_t speed = 0u;

	game->current_game_mode = GAME_MODE_PLAY;
	game->next_stage_slot_request = 0u;
	update_player_summary(&speed);
	if (game->game_in_progress != 0u && game->joining_closed == 0u && game->stage == 11u)
	{
		game->joining_closed = 0xFFu;
		game->players[0].hud_message_shown = 0u;
		game->players[1].hud_message_shown = 0u;
		game->players[2].hud_message_shown = 0u;
	}
	if (game_over_without_players())
	{
		run_game_mode();
		return;
	}
	check_stage_clear();
	if (game->game_mode == GAME_MODE_PLAY)
	{
		speed = update_grey_screen();
		continue_to_next_stage_slot();
		run_stage_frame(speed);
		run_stage_events();
		if (game->game_mode == GAME_MODE_PLAY)
			return;
	}
	run_game_mode();
}

/* The intro at a game's start (stage 7, how to play): set up once (contact lists and camera cleared, view
   at start section 6, map, goal, floors, spawns, palette, stage_start_sounds[stage]); then the stage frame
   without zones, rings, walls or groups, until a player in play presses the button or game_mode_timer
   reaches 540: then the stage starts. */
void game_mode_intro(void)
{
	bool skipped = false;

	if (set_up_once(INIT_INTRO))
	{
		clear_contact_lists();
		clear_scene_state();
		start_stage_view();
		game->stage_start_section = 6u;
		move_camera_to_start_section();
		load_stage_map_pointers();
		load_stage_goal();
		find_nearby_floor_blocks();
		start_spawns_by_type();
		load_stage_palette();
		game->current_game_mode = GAME_MODE_INTRO;
		play_sound(stage_start_sounds[game->stage]);
	}
	scroll_stage(0u);
	find_nearby_floor_blocks();
	update_restart_point();
	spawn_objects_by_type();
	spawn_objects_by_handler();
	check_hits();
	check_walls();
	check_platforms();
	/* a player in play presses the button */
	skipped = (game->player_statuses[0] == STATUS_PLAYING && (game->inputs_pressed & INPUT_1P_JUMP) != 0u)
		|| (game->player_statuses[1] == STATUS_PLAYING && (game->inputs_pressed & INPUT_2P_JUMP) != 0u)
		|| (game->player_statuses[2] == STATUS_PLAYING && (game->inputs_pressed & INPUT_3P_JUMP) != 0u);
	if (!skipped)
	{
		game->game_mode_timer++;
		if (game->game_mode_timer < 540)
			return;
	}
	game->game_mode = GAME_MODE_START_STAGE;
	game->system_mode_step = 0u;
}

/* Takes CONTINUE ? and its count off the screen. */
static void erase_continue_texts(void)
{
	const uint8_t *count_text = continue_text_data + 2;
	video_text_place count_cell = video_text_cell(24, 14);

	erase_text(continue_text_data);
	erase_text_here(0u, &count_text, &count_cell);
}

/* A continue taken: the saved mode goes on, with every player out and the contact lists empty. */
static void resume_after_continue(void)
{
	game->game_mode = game->saved_game_mode;
	game->player_statuses[0] = 0u;
	game->player_statuses[1] = 0u;
	game->player_statuses[2] = 0u;
	game->player_status_spare = STATUS_PLAYING;
	clear_contact_lists();
	erase_continue_texts();
}

/* The mode nothing sets: CONTINUE ? (printed while continue_count is 9) and continue_count at text cell
   (24, 14), down 1 a second (a button press at once); after 1 the texts go and the game is over. A start
   pressed with credits (by cabinet_config) puts every player out, empties the contact lists, erases the
   texts and returns to the saved mode. */
void game_mode_continue(void)
{
	bool start_1 = false, start_2 = false, start_3 = false;

	if (game->continue_count == 9u)
		draw_text(continue_text_data);
	game->current_game_mode = GAME_MODE_CONTINUE;
	check_contacts();
	if ((game->inputs_pressed & (INPUT_1P_JUMP | INPUT_2P_JUMP | INPUT_3P_JUMP)) != 0u)
		game->continue_second_frames = 60;
	game->continue_second_frames++;
	if (game->continue_second_frames >= 60)
	{
		game->continue_second_frames = 0;
		if ((int8_t)game->continue_count-- <= 1)
		{
			game->game_mode = GAME_MODE_GAME_OVER;
			game->game_mode_timer = 0;
			erase_continue_texts();
			return;
		}
	}
	draw_hex_2(game->continue_count, 0u, video_text_cell(24, 14));
	start_1 = game->credit_blocks[0].credits != 0u && (game->inputs_pressed & INPUT_1P_START) != 0u;
	start_2 = game->credit_blocks[1].credits != 0u && (game->inputs_pressed & INPUT_2P_START) != 0u;
	start_3 = game->credit_blocks[2].credits != 0u && (game->inputs_pressed & INPUT_3P_START) != 0u;
	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		if (game->credit_blocks[0].credits != 0u && (game->inputs_pressed & (INPUT_1P_START | INPUT_2P_START | INPUT_3P_START)) != 0u)
			resume_after_continue();
		return;
	case 2:
		if (start_2 || start_1)
			resume_after_continue();
		return;
	case 3:
		if (start_3 || start_2 || start_1)
			resume_after_continue();
		return;
	}
}

/* Between stages: on its first frame the voices stop and the map music starts; no blending; runs the island map screen
   (run_map_screen) and starts the next stage once map_screen_step reaches 5. */
void game_mode_map(void)
{
	if (game->current_game_mode != GAME_MODE_MAP)
	{
		play_sound(SOUND_STOP_VOICES);
		play_sound(SOUND_MUSIC_MAP);
	}
	game->current_game_mode = GAME_MODE_MAP;
	game->mixer_blend &= ~BLEND_ENABLED;
	run_map_screen();
	game->map_screen_active = 0xFFu;
	if (game->map_screen_step == 5u)
		game->game_mode = GAME_MODE_START_STAGE;
}

/* The first event of stages 3, 4, 10, 12 and 16: the stage frame (the scroll held on stage 4) while
   update_screen_wipe opens the screen's windows, then play once all four edges are in place. */
void game_mode_screen_wipe(void)
{

	game->current_game_mode = GAME_MODE_SCREEN_WIPE;
	if (game->stage == 4u)
		game->scroll_mode = 1u;
	run_stage_frame(0u);
	if (update_screen_wipe())
		game->game_mode = GAME_MODE_PLAY;
}

/* A banner of the stage clear screen, revealed a step at a time by its handler; the caller places it and
   gives it its animation. NULL with no object free. */
static struct object *allocate_clear_banner(handler_function handler, uint16_t flags)
{
	struct object *banner = allocate_object_outside_loop();

	if (banner == NULL)
		return NULL;
	banner->sprite_flags = 0x1002u;
	banner->sprite_palette = 0x89A0u;
	banner->handler = handler;
	banner->flags = flags;
	banner->stage_clear_banner.sparkle_offset = 16u;
	banner->animation_frame = 0xFFu;
	banner->animation_speed = 4;
	banner->animation_timer = 4;
	return banner;
}

/* The stage's name and, under it, CLEARED, with their sounds */
static void make_clear_banners(void)
{
	const struct stage_name_banner *name = record_at(stage_name_banners_data, stage_name_banners[(uint8_t)game->stage]);
	struct object *banner = allocate_clear_banner(stage_clear_banner_reveal, 0u);

	if (banner == NULL)
		return;
	banner->screen_x = name->screen_x;
	banner->screen_y = name->screen_y;
	banner->animation = (const void *)(name + 1);
	banner = allocate_clear_banner(cleared_banner_wait, BANNER_CLEARED);
	if (banner == NULL)
		return;
	banner->screen_x = cleared_banner_x;
	banner->screen_y = cleared_banner_y;
	banner->animation = cleared_banner_animation_data;
	play_sound(SOUND_STOP_ALL);
	play_sound(SOUND_MUSIC_STAGE_CLEAR);
}

/* A stage cleared: once, the clear timer and the two banners; they break from 120 frames before the timer
   runs out. The stage frame goes on; then the results. */
void game_mode_stage_clear(void)
{

	if (set_up_once(INIT_STAGE_CLEAR))
	{
		game->stage_name_shown = 0u;
		game->cleared_shown = 0u;
		game->banner_break = 0u;
		game->stage_clear_timer = 330u;
		game->stage_exit_started = 0u;
		make_clear_banners();
	}
	if ((int16_t)game->stage_clear_timer <= 120)
		game->banner_break = 0xFFu;
	game->current_game_mode = GAME_MODE_STAGE_CLEAR;
	game->next_stage_slot_request = 0u;
	run_stage_frame(0u);
	if ((int16_t)game->stage_clear_timer-- <= 1)
		game->game_mode = GAME_MODE_RESULTS;
}

/* A start with enough credits on the game over screen: a new game, at once. */
static void start_new_game(void)
{
	game->system_mode = SYSTEM_MODE_GAME;
	game->game_mode = GAME_MODE_START_GAME;
	game->system_mode_step = 0u;
	game_mode_start_game();
}

/* The layers' colour offsets off, but for the bitmap's */
static void stage_fade_offsets_off(void)
{
	game->mixer_text_blend &= ~MIXER_LAYER_BLENDED;
	game->mixer_ground_layer_blend &= ~MIXER_LAYER_BLENDED;
	game->mixer_middle_layer_blend &= ~MIXER_LAYER_BLENDED;
	game->mixer_front_layer_blend &= ~MIXER_LAYER_BLENDED;
	game->mixer_far_layer_blend &= ~MIXER_LAYER_BLENDED;
	game->mixer_sprite_control &= ~MIXER_SPRITES_BLENDED;
}

/* Game over: on its first frame everything stops, the game over voice (another on stage 17)
   and the lamps 0x1F; then the
   GAME OVER banner (its text after the ending) with the contacts running; from 120 frames back to the
   attract screens. A start with enough credits begins a new game. */
void game_mode_game_over(void)
{
	uint8_t credits_needed = 0u;

	if (game->game_mode_timer == 0)
	{
		queue_sound(SOUND_STOP_ALL);
		queue_sound(game->stage == 17u ? SOUND_GAME_OVER_VOICE_11 : SOUND_GAME_OVER_VOICE);
		game->joining_closed = 0u;
		game->character_select_timer = 0;
		platform_lamps_set(0x1Fu);
	}
	game->current_game_mode = GAME_MODE_GAME_OVER;
	if (game->ending_finished == 0u)
		draw_game_over_banner();
	else
	{
		queue_string_record(game_over_string_data);
	}
	check_contacts();
	game->game_mode_timer++;
	if (game->game_mode_timer >= 120)
	{
		game->game_in_progress = 0u;
		game->attract_step = 0u;
		game->demo_prompt_shown = 0u;
		game->stage_init_flags &= ~INIT_MESSAGE_1_ERASED;
		advance_attract_screen();
		game->display_off_frames = 2u;
		video_display_off();
		stage_fade_offsets_off();
		game->color_offset_red = 0u;
		game->color_offset_green = 0u;
		game->color_offset_blue = 0u;
	}
	credits_needed = game->free_play != 0u ? 0u : (uint8_t)game->credits_per_start;
	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		if (credits_needed <= game->credit_blocks[0].credits && (game->inputs_pressed & (INPUT_1P_START | INPUT_2P_START | INPUT_3P_START)) != 0u)
			start_new_game();
		return;
	case 2:
		break;
	case 3:
		if (credits_needed <= game->credit_blocks[2].credits && (game->inputs_pressed & INPUT_3P_START) != 0u)
		{
			start_new_game();
			return;
		}
		break;
	}
	if ((game->credit_blocks[1].credits >= credits_needed && (game->inputs_pressed & INPUT_2P_START) != 0u) || (game->credit_blocks[0].credits >= credits_needed && (game->inputs_pressed & INPUT_1P_START) != 0u))
		start_new_game();
}

/* Choosing characters at a game's start: set up once (contact lists, camera and characters_taken cleared;
   the stage's view, map pointers, goal, spawns and palette; the lamps 0x15), then the spawners and
   contacts each frame; the intro after at least 3 frames, once character_select_timer is 0. */
void game_mode_character_select(void)
{

	if (set_up_once(INIT_CHARACTER_SELECT))
	{
		clear_contact_lists();
		clear_scene_state();
		game->nearby_floor_block_count = 0u;
		game->characters_taken = 0u;
		game->players_in_join_chooser = 0u;
		game->free_character_count = 0u;
		game->character_select_timer &= 0xFF00;
		start_stage_view();
		load_stage_map_pointers();
		load_stage_goal();
		start_spawns_by_type();
		load_stage_palette();
		game->current_game_mode = GAME_MODE_CHARACTER_SELECT;
		platform_lamps_set(0x15u);
	}
	update_restart_point();
	spawn_objects_by_type();
	spawn_objects_by_handler();
	check_hits();
	check_walls();
	check_platforms();
	game->game_mode_timer++;
	if ((uint16_t)game->game_mode_timer >= 3u && game->character_select_timer == 0)
	{
		game->game_mode = GAME_MODE_INTRO;
		game->system_mode_step = 0u;
	}
}

/* The stage's results: once, the ring tally; the stage frame goes on until stage_results_done is set, then
   the map screen. */
void game_mode_stage_results(void)
{

	if (set_up_once(INIT_STAGE_RESULTS))
	{
		game->game_mode_timer = 480;
		start_ring_tally();
	}
	game->current_game_mode = GAME_MODE_RESULTS;
	game->next_stage_slot_request = 0u;
	run_stage_frame(0u);
	if (game->stage_results_done != 0u)
	{
		game->game_mode = GAME_MODE_MAP;
		game->game_mode_timer = 0;
	}
}

/* The layers' colour offsets, on for the two fades of a stage change. */
static void stage_fade_offsets_on(void)
{
	game->mixer_text_blend |= MIXER_LAYER_BLENDED;
	game->mixer_ground_layer_blend |= MIXER_LAYER_BLENDED;
	game->mixer_middle_layer_blend |= MIXER_LAYER_BLENDED;
	game->mixer_front_layer_blend |= MIXER_LAYER_BLENDED;
	game->mixer_far_layer_blend |= MIXER_LAYER_BLENDED;
	game->mixer_bitmap_blend |= MIXER_LAYER_BLENDED;
	game->mixer_sprite_control |= MIXER_SPRITES_BLENDED;
}

/* The stage frame while a stage change fades. */
static void run_fading_stage_frame(uint32_t speed)
{
	game->current_game_mode = GAME_MODE_STAGE_CHANGE;
	game->next_stage_slot_request = 0u;
	update_player_summary(&speed);
	continue_to_next_stage_slot();
	run_stage_frame(speed);
}

/* The stage change of stages 11-15: fades to black with the stage frame going on, then starts the next
   stage and fades it in from black (game_mode_timer -1) before play; stage 17 plays straight after it
   starts. The layers' colour offsets are on during the fades. */
void game_mode_stage_change_fade(void)
{
	uint32_t speed = 0u;

	if (game->game_mode_timer == 0)
	{
		game->game_mode_timer = 1;
		game->fade_step = FADE_STEP_SET_UP;
		stage_fade_offsets_on();
	}
	if (game->game_mode_timer < 0)
	{
		game->fade_kind = FADE_FROM_BLACK;
		update_fade();
		if (game->fade_kind >= 0)
		{
			run_fading_stage_frame(speed);
			return;
		}
		game->game_mode = GAME_MODE_PLAY;
		stage_fade_offsets_off();
		game->mixer_bitmap_blend &= ~MIXER_LAYER_BLENDED;
		run_game_mode();
		return;
	}
	game->fade_kind = FADE_TO_BLACK;
	update_fade();
	if (game->fade_kind >= 0)
	{
		run_fading_stage_frame(speed);
		return;
	}
	start_stage(&speed);
	game->game_mode = GAME_MODE_STAGE_CHANGE;
	game->game_mode_timer = -1;
	game->fade_step = FADE_STEP_SET_UP;
	stage_fade_offsets_on();
	if (game->stage != 17u)
	{
		run_fading_stage_frame(speed);
		return;
	}
	game->game_mode = GAME_MODE_PLAY;
}

/* A colour offset rises to 31 (white), a step every 4 frames; level counts the frames */
static void fade_to_white(uint16_t *level, uint16_t *offset)
{
	if ((int16_t)*offset < 31)
	{
		(*level)++;
		*offset = *level >> 2;
	}
}

/* YOU FAILED, from the stage 11 escape: once, every sound stops and the colour offsets come on; the screen whitens
   while the stage frame runs without the scroll; then game_mode_timer counts: YOU FAILED's sound at 2, the YOU
   FAILED text from 120, you_failed_done at 300; game over once no player is left. */
void game_mode_you_failed(void)
{
	uint32_t speed = 0u;

	if (game->game_mode_timer == 0)
	{
		game->game_mode_timer++;
		game->current_game_mode = GAME_MODE_YOU_FAILED;
		game->you_failed_done = 0u;
		game->you_failed_fade_red = 0u;
		game->you_failed_fade_green = 0u;
		game->you_failed_fade_blue = 0u;
		game->color_offset_red = 0u;
		game->color_offset_green = 0u;
		game->color_offset_blue = 0u;
		game->mixer_ground_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_middle_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_front_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_far_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_sprite_control |= MIXER_SPRITES_BLENDED;
		queue_sound(SOUND_STOP_ALL);
	}
	game->next_stage_slot_request = 0u;
	update_player_summary(&speed);
	run_stage_objects();
	fade_to_white(&game->you_failed_fade_red, &game->color_offset_red);
	fade_to_white(&game->you_failed_fade_green, &game->color_offset_green);
	fade_to_white(&game->you_failed_fade_blue, &game->color_offset_blue);
	if (game->you_failed_done == 0u && (int16_t)game->color_offset_red >= 31 && (int16_t)game->color_offset_green >= 31 && (int16_t)game->color_offset_blue >= 31)
		game->game_mode_timer++;
	if (game->game_mode_timer == 2)
		play_sound(SOUND_YOU_FAILED);
	if (game->game_mode_timer >= 120)
	{
		queue_string_record(you_failed_string_data);
		game->mixer_sprite_control &= ~MIXER_SPRITES_BLENDED;
	}
	if (game->game_mode_timer >= 300)
		game->you_failed_done = 0xFFu;
	game_over_without_players();
}

/* Unused: while the service button is held, player 1's button goes to the debug stage select (written with
   the step after it). */
void check_stage_select_buttons(void)
{
	if ((game->input_ports_active & INPUT_SERVICE) != 0u && (game->inputs_pressed & INPUT_1P_JUMP) != 0u)
		game->game_mode = GAME_MODE_STAGE_SELECT;
}

/* Adds player 1's trackball x motion to the step sum (restarting it when the direction changes) and
   returns a step: 1 each 64 counts one way, -1 the other, else 0. */
static int read_trackball_step(void)
{
	uint16_t *step_sum = &game->trackball_step_sums[0];
	const int16_t motion = game->trackballs[0].x;
	int step = 0;

	if ((int16_t)(*step_sum ^ motion) < 0)
		*step_sum = 0u;
	*step_sum = *step_sum + motion;
	if ((int16_t)*step_sum >= 64)
		step = 1;
	else if ((int16_t)*step_sum <= -64)
		step = -1;
	if (step != 0)
		*step_sum = 0u;
	return step;
}

/* The step sum from 0 and the trackball read once */
static void reset_trackball_step(void)
{
	game->trackball_step_sums[0] = 0u;
	read_trackball_step();
}

/* The debug stage select (only the unused check_stage_select_buttons sets it): once, stage 3, its texts,
   and the bitmap's text page cleared; player 1's trackball steps stage through 0-17, drawn at text
   cell (24, 21); start 1 takes cleared_stages from stage_select_cleared_values[stage] and starts it. */
void CONSOLE_ORIGINAL(game_mode_stage_select)(void)
{
	const uint8_t *text = NULL;
	video_text_place place = {0};
	int step = 0;

	if (set_up_once(INIT_STAGE_SELECT))
	{
		video_cell_place cell;
		uint32_t i = 0u;

		game->stage = 3u;
		text = stage_select_mode_text_data;
		place = video_text_cell(14, 20);
		print_text_here(&text, &place);
		text = stage_number_text_data;
		place = video_text_cell(18, 21);
		print_text_here(&text, &place);
		reset_trackball_step();
		cell = video_cell_at(0x38u, 0u, 0u);
		for (i = 0u; i < 0x3800u; i++)
		{
			video_tile_words(cell, 0u, 0u);
			video_cell_move(&cell, 2u);
		}
	}
	step = read_trackball_step();
	if (step != 0)
	{
		int16_t stage = game->stage + step;

		if (stage < 0)
			stage = 17;
		else if (stage > 17)
			stage = 0;
		game->stage = stage;
	}
	draw_hex_4(game->stage, 0u, video_text_cell(24, 21));
	if ((game->inputs_pressed & INPUT_1P_START) == 0u)
		return;
	set_cleared_stages(stage_select_cleared_values[game->stage]);
	game->game_mode = GAME_MODE_START_STAGE;
	game->stage_init_flags &= ~INIT_STAGE_SELECT;
	game->stage_start_kind = 1u;
	text = stage_select_mode_text_data;
	place = video_text_cell(14, 20);
	erase_text_here(0u, &text, &place);
	text = stage_number_text_data;
	place = video_text_cell(18, 21);
	erase_text_here(0u, &text, &place);
	text = stage_number_text_data;
	place = video_text_cell(24, 21);
	erase_text_here(0u, &text, &place);
}

/* A mode no code or stage event sets: only the scroll, the tile layers, continue_to_next_stage_slot and
   the nearby floor blocks; nothing changes the mode. */
void game_mode_scroll_only(void)
{

	scroll_stage(0u);
	continue_to_next_stage_slot();
	find_nearby_floor_blocks();
}

/* Stage 5's switch event, at scroll 256 (the second of its two modes is never set): with a player left,
   update_stage_05_event; with none, game over at once. */
void game_mode_stage_05_switch(void)
{
	game->current_game_mode = GAME_MODE_STAGE_05_SWITCH;
	if (game_over_without_players())
	{
		run_game_mode();
		return;
	}
	update_stage_05_event();
}

/* scene_step of stage 4's quakes */
enum quakes_step
{
	QUAKES_START,
	QUAKES_FIRST,
	QUAKES_SECOND,
	QUAKES_FINISH,
	QUAKES_START_2,
};

/* Stage 4's event at scroll 0: by scene_step the start (also step 4), the first quake, the second and the
   finish; then the scroll, tiles, restart point and the hit, wall and platform checks (no spawners). */
void game_mode_stage_04_quakes(void)
{

	game->current_game_mode = GAME_MODE_STAGE_04_QUAKES;
	switch (game->scene_step)
	{
	case QUAKES_START:
	case QUAKES_START_2:
		stage_04_quakes_start();
		break;
	case QUAKES_FIRST:
		stage_04_first_quake();
		break;
	case QUAKES_SECOND:
		stage_04_second_quake();
		break;
	case QUAKES_FINISH:
		stage_04_quakes_finish();
		break;
	}
	scroll_stage(0u);
	update_restart_point();
	check_hits();
	check_walls();
	check_platforms();
}

/* scene_step of stage 8's rush */
enum rush_step
{
	RUSH_START,
	RUSH_WAIT,
	RUSH_RUN,
	RUSH_START_2,
};

/* Stage 8's event at scroll 0: the players frozen for 180 frames, then the scroll runs at speed 28; with
   the stage frame going on (no zones), at scroll_position 2560 play goes on, the players free and the
   scroll following them. */
void game_mode_stage_08_rush(void)
{

	game->current_game_mode = GAME_MODE_STAGE_08_RUSH;
	if (game->scene_step == RUSH_START || game->scene_step == RUSH_START_2)
	{
		game->scene_timer = 180;
		game->event_0d_active = 0xFFu;
		game->players_frozen = 0xFFu;
		game->scene_step++;
	}
	if (game->scene_step == RUSH_RUN)
	{
		game->scroll_mode = SCROLL_AT_SPEED;
		game->scroll_speed = 28u;
	}
	else if (game->scene_timer-- <= 1)
	{
		game->scene_step++;
		game->scroll_mode = SCROLL_AT_SPEED;
		game->scroll_speed = 28u;
	}
	find_nearby_floor_blocks();
	scroll_stage(0u);
	spawn_stage_objects();
	check_hits();
	check_walls();
	check_platforms();
	if (game->scroll_position >= 2560u)
	{
		game->game_mode = GAME_MODE_PLAY;
		game->event_0d_active = 0u;
		game->players_frozen = 0u;
		game->scroll_mode = SCROLL_FOLLOW_PLAYERS;
	}
}

/* Stage 8's event at scroll 12544: set up on scene_step 0, then each entry of event_1a_scroll_script
   gives the scroll its mode and speed once scroll_position reaches its position (a negative one: once
   seesaw_launched is set and scene_timer runs out). The stage frame; game over with no player left; at
   scroll 24704 play goes on, following the players, at speed 5. */
void game_mode_stage_08_script(void)
{
	const struct event_1a_scroll_step *step = NULL;
	uint32_t speed = 0u;

	game->current_game_mode = GAME_MODE_STAGE_08_SCRIPT;
	if (game->scene_step == 0u)
	{
		game->scene_step++;
		game->players[0].sequence_step = 0u;
		game->players[1].sequence_step = 0u;
		game->players[2].sequence_step = 0u;
		game->event_1a_scroll_mode = event_1a_first_scroll_mode;
		game->event_1a_scroll_speed = event_1a_first_scroll_speed;
		game->seesaw_launched = 0u;
		game->scene_timer = 30;
		game->scene_object = NULL;
	}
	game->next_stage_slot_request = 0u;
	update_player_summary(&speed);
	if (game_over_without_players())
	{
		run_game_mode();
		return;
	}
	step = &event_1a_scroll_script_data[game->scene_step];
	if (game->scroll_position >= step->position)
	{
		game->event_1a_scroll_mode = step->mode;
		game->event_1a_scroll_speed = step->speed;
		game->scene_step++;
		step++;
	}
	else if ((int16_t)step->position < 0 && game->seesaw_launched != 0u && game->scene_timer-- <= 1)
	{
		game->scene_timer = 0;
		game->event_1a_scroll_mode = step->mode;
		game->event_1a_scroll_speed = step->speed;
		game->scene_step++;
		step++;
	}
	game->scroll_mode = game->event_1a_scroll_mode;
	game->scroll_speed = game->event_1a_scroll_speed;
	run_stage_frame(speed);
	if (game->scroll_position >= 24704u)
	{
		game->game_mode = GAME_MODE_PLAY;
		game->scroll_speed = 5;
		game->scroll_mode = SCROLL_FOLLOW_PLAYERS;
	}
}

/* scene_step of the messages */
enum messages_step
{
	MESSAGES_START,
	MESSAGES_STOP_SCROLL,
	MESSAGES_SHOW,
	MESSAGES_START_2,
};

/* A mode no code or stage event sets: by scene_step the start (also step 3), the scroll stopping and the
   messages; then the scroll, tiles, restart point, walls and the hit, wall and platform checks. */
void game_mode_messages(void)
{

	game->current_game_mode = GAME_MODE_MESSAGES;
	switch (game->scene_step)
	{
	case MESSAGES_START:
	case MESSAGES_START_2:
		messages_mode_start();
		break;
	case MESSAGES_STOP_SCROLL:
		messages_mode_stop_scroll();
		break;
	case MESSAGES_SHOW:
		messages_mode_show();
		break;
	}
	scroll_stage(0u);
	update_restart_point();
	spawn_walls();
	check_hits();
	check_walls();
	check_platforms();
}

/* scene_step of stage 6's opening scene */
enum opening_step
{
	OPENING_START,
	OPENING_SCENE,
	OPENING_LIGHTNING_START,
	OPENING_LIGHTNING,
	OPENING_START_2,
};

/* A frame of the opening scene's first part: at 420 frames the next part starts. */
static void stage_06_opening_frame(void)
{
	spawn_objects_by_handler();
	if (game->scene_timer == 360)
		game->stage_06_background_step = 3u;
	update_stage_06_background();
	if (game->scene_timer >= 240 && game->scene_timer <= 299 && (game->scene_timer & 7) == 0)
	{
		game->mixer_sprite_control |= MIXER_SPRITES_BLENDED;
		game->color_offset_red--;
		game->color_offset_green--;
		game->color_offset_blue--;
	}
	if (game->scene_timer >= 420)
	{
		game->scene_step++;
		game->stage_06_background_step = 5u;
	}
}

/* A frame of the opening scene's lightning, which ends in the stage. */
static void stage_06_lightning_frame(void)
{
	spawn_objects_by_handler();
	spawn_stage_06_lightning();
	update_stage_06_background();
	if (game->scene_timer >= 300)
		game->game_mode = GAME_MODE_START_STAGE;
}

/* Stage 6's opening scene (the first of a game): by scene_step, the opening objects and background for
   420 frames (background step 3 at 360; the colour offsets down 1 every 8 frames from 240 to 299),
   then background step 5, the offsets reset and 300 frames of lightning; then the stage. */
void game_mode_stage_06_opening(void)
{
	game->current_game_mode = GAME_MODE_STAGE_06_OPENING;
	switch (game->scene_step)
	{
	case OPENING_START:
	case OPENING_START_2:
		game->scene_step++;
		game->scene_timer = 1;
		stage_06_opening_frame();
		return;
	case OPENING_SCENE:
		game->scene_timer++;
		stage_06_opening_frame();
		return;
	case OPENING_LIGHTNING_START:
		game->scene_step++;
		game->mixer_sprite_control &= ~MIXER_SPRITES_BLENDED;
		game->color_offset_red = 0u;
		game->color_offset_green = 0u;
		game->color_offset_blue = 0u;
		game->scene_timer = 1;
		stage_06_lightning_frame();
		return;
	case OPENING_LIGHTNING:
		game->scene_timer++;
		stage_06_lightning_frame();
		return;
	}
}

/* Stage 9's event at scroll 19456: stage_09_drift_frame until scroll_position 32945, where the scroll stops
   until every player is out of play or done drifting; then a sign, no fast scroll, the scroll following the
   players and play, run at once. */
void game_mode_stage_09_drift(void)
{
	uint32_t done_count = 0u;
	uint32_t i = 0u;

	game->current_game_mode = GAME_MODE_STAGE_09_DRIFT;
	if (game->scroll_position < 32945u)
	{
		stage_09_drift_frame();
		return;
	}
	for (i = 0u; i < 3u; i++)
	{
		if (game->player_statuses[i] != STATUS_PLAYING || game->players[i].drift_done != 0u)
			done_count++;
	}
	if (done_count != 3u)
	{
		game->scroll_mode = SCROLL_STOPPED;
		stage_09_drift_frame();
		return;
	}
	spawn_sign(0x644u, 0x149Eu, 0xFu, 360u);
	game->stage_09_drift_fast = 0u;
	game->scroll_mode = SCROLL_FOLLOW_PLAYERS;
	game->game_mode = GAME_MODE_PLAY;
	run_game_mode();
}

/* scene_step of stage 9's opening wipe */
enum wipe_step
{
	WIPE_START,
	WIPE_OPENING,
	WIPE_DONE,
	WIPE_START_2,
};

/* Stage 9's event at scroll 0: the scroll held for 120 frames while update_screen_wipe opens the screen,
   then the scroll goes on; stage_09_drift_frame every frame, and from scroll_position 5804 play, run at
   once. */
void game_mode_stage_09_wipe(void)
{
	game->current_game_mode = GAME_MODE_STAGE_09_WIPE;
	switch (game->scene_step)
	{
	case WIPE_START:
	case WIPE_START_2:
		game->scene_step++;
		game->scene_timer = 120;
		break;
	case WIPE_OPENING:
		break;
	case WIPE_DONE:
		if (game->scroll_position < 5804u)
		{
			stage_09_drift_frame();
			return;
		}
		game->game_mode = GAME_MODE_PLAY;
		run_game_mode();
		return;
	}
	game->scroll_mode = SCROLL_STOPPED;
	if (game->scene_timer-- <= 1)
	{
		game->scene_step++;
		game->scroll_mode = SCROLL_AT_SPEED;
	}
	update_screen_wipe();
	stage_09_drift_frame();
}

/* scene_step of Eggman's speech on stage 9 */
enum speech_step
{
	SPEECH_START,
	SPEECH_WAITING,
	SPEECH_COUNTDOWN,
	SPEECH_START_2,
};

/* Once a player is in play and none in its floor 8 sequence has yet to bounce: an icicle dropper and
   Eggman's speech, then 300 frames to go. speed counts those still to bounce. */
static void start_stage_09_speech(uint32_t *speed)
{
	uint32_t playing = 0u;
	uint32_t i = 0u;
	struct object *dropper = NULL, *speech = NULL;

	for (i = 0u; i < 3u; i++)
	{
		if (game->player_statuses[i] != STATUS_PLAYING)
			continue;
		playing++;
		if (game->players[i].state == PLAYER_FLOOR_8_SEQUENCE && game->players[i].sequence_bounced == 0u)
			(*speed)++;
	}
	if (playing == 0u || *speed != 0u || game->free_object_count < 2)
		return;
	game->scene_step++;
	dropper = allocate_object_outside_loop();
	dropper->sprite_frame = 0u;
	dropper->handler = icicle_dropper_start;
	speech = object_or_held(allocate_object_outside_loop(), dropper);
	speech->sprite_frame = 2u;
	speech->handler = eggman_speech_start;
	game->scene_timer = 299;
}

/* Stage 9's event at scroll 6144, the scroll stopped: the speech (start_stage_09_speech), and 300 frames
   later play with the scroll following the players; a sign at scene_timer 60. The stage frame; game over
   with no player left. */
void game_mode_stage_09_speech(void)
{
	uint32_t speed = 0u;

	game->current_game_mode = GAME_MODE_STAGE_09_SPEECH;
	switch (game->scene_step)
	{
	case SPEECH_START:
	case SPEECH_START_2:
		game->scene_step++;
		break;
	case SPEECH_WAITING:
		start_stage_09_speech(&speed);
		break;
	case SPEECH_COUNTDOWN:
		if (game->scene_timer-- <= 1)
		{
			game->scroll_mode = SCROLL_FOLLOW_PLAYERS;
			game->game_mode = GAME_MODE_PLAY;
			run_game_mode();
			return;
		}
		break;
	}
	if (game->scene_timer == 60)
		spawn_sign(0xFDEFu, 0xAF0u, 0xEu, 40u);
	update_player_summary(&speed);
	game->scroll_mode = SCROLL_STOPPED;
	if (game_over_without_players())
	{
		run_game_mode();
		return;
	}
	run_stage_frame(speed);
}

/* Stage 3's event at scroll 41824: the stage frame with the scroll stopped until the stage clear check
   changes the mode (run at once); game over with no player left. */
void game_mode_stage_03_end(void)
{

	game->current_game_mode = GAME_MODE_STAGE_03_END;
	game->next_stage_slot_request = 0u;
	if (game_over_without_players())
	{
		run_game_mode();
		return;
	}
	check_stage_clear();
	if (game->game_mode != GAME_MODE_STAGE_03_END)
	{
		run_game_mode();
		return;
	}
	game->scroll_mode = SCROLL_STOPPED;
	run_stage_frame(0u);
}

/* Stage 3's event at scroll 7040 and 34320: the stage frame without the scroll or tiles until
   scroll_resume_request is set, then play with the scroll following the players; game over with no player
   left. */
void game_mode_scroll_held(void)
{
	uint32_t speed = 0u;

	game->current_game_mode = GAME_MODE_SCROLL_HELD;
	update_player_summary(&speed);
	if (game_over_without_players())
	{
		run_game_mode();
		return;
	}
	run_stage_objects();
	if (game->scroll_resume_request != 0u)
	{
		game->scroll_resume_request = 0u;
		game->scroll_mode = SCROLL_FOLLOW_PLAYERS;
		game->game_mode = GAME_MODE_PLAY;
	}
}

/* The last stage's (17) event at scroll 0: the ending. */
void game_mode_ending(void)
{
	game->current_game_mode = GAME_MODE_ENDING;
	update_ending();
}

/* Stage 16's event at scroll 3200: the player summary (game over with no player left); a player in play
   whose x passes 380 sets barred_gate_closing; then the rope bridge's frame. */
void game_mode_rope_bridge(void)
{
	uint32_t speed = 0u;
	uint32_t i = 0u;

	game->current_game_mode = GAME_MODE_ROPE_BRIDGE;
	game->next_stage_slot_request = 0u;
	update_player_summary(&speed);
	if (game_over_without_players())
	{
		run_game_mode();
		return;
	}
	/* stops at the player who passes, or at 3 */
	for (i = 0u; i < 3u; i++)
	{
		if (game->player_statuses[i] == STATUS_PLAYING && game->players[i].object->x_int > 380)
		{
			game->barred_gate_closing = 0xFFu;
			break;
		}
	}
	rope_bridge_frame(speed);
}

/* scene_step of stage 8's ride */
enum ride_step
{
	RIDE_START,
	RIDE_FOLLOW,
	RIDE_STOP,
	RIDE_SCROLL,
	RIDE_FOLLOW_2,
};

/* Stage 8's ride at scroll 31373: by scene_step following, stopping and scrolling on;
   the stage frame; game over with no player left; at scroll_position 33952 play goes on at scroll speed 5,
   with no planks in the first bridge. */
void game_mode_stage_08_ride(void)
{
	uint32_t speed = 0u;

	game->current_game_mode = GAME_MODE_STAGE_08_RIDE;
	if (game->scene_step == RIDE_START)
	{
		game->scene_step = RIDE_FOLLOW;
		game->stage_08_riding = 0u;
	}
	game->next_stage_slot_request = 0u;
	update_player_summary(&speed);
	if (game_over_without_players())
	{
		run_game_mode();
		return;
	}
	switch (game->scene_step)
	{
	case RIDE_START:
	case RIDE_FOLLOW:
	case RIDE_FOLLOW_2:
		stage_08_ride_follow();
		break;
	case RIDE_STOP:
		stage_08_ride_stop();
		break;
	case RIDE_SCROLL:
		stage_08_ride_scroll();
		break;
	}
	run_stage_frame(speed);
	if (game->scroll_position >= 33952u)
	{
		game->game_mode = GAME_MODE_PLAY;
		game->scroll_speed = 5;
		game->bridge_0_plank_count = 0u;
	}
}

/* The escape's alarm: at its first frame the flash, the camera shake, the earthquake and the escape's music; the music again
   at frame 780 */
static void run_escape_alarm(void)
{
	game->escape_alarm_timer++;
	if (game->escape_alarm_timer == 780u)
		play_sound(SOUND_MUSIC_ESCAPE);
	else if (game->escape_alarm_timer == 1u)
	{
		start_escape_alarm_flash();
		game->camera_shake_active = 1u;
		play_sound(SOUND_EARTHQUAKE);
		play_sound(SOUND_MUSIC_ESCAPE);
	}
}

/* The goal unlocked and every player finished or out; the original marks player 3 on player 1's byte, so
   player 3 out counts as player 1 finished */
static bool escape_over(void)
{
	return game->stage_exit_started != 0u
		&& (game->players_finished[0] == 0xFFu || player_out(0u) || player_out(2u))
		&& (game->players_finished[1] == 0xFFu || player_out(1u))
		&& game->players_finished[2] == 0xFFu && game->goal_unlocked == 0xFFu;
}

/* Stage 11's escape at scroll 3840: the countdown started once; the stage frame after the stage clear
   check (game over with no player left); the alarm once escape_started; the countdown runs until the
   escape is over; at 0 seconds, YOU FAILED. */
void game_mode_escape(void)
{
	uint32_t speed = 0u;

	game->current_game_mode = GAME_MODE_ESCAPE;
	if (game->scene_step == 0u)
	{
		game->scene_step = 0xFFu;
		game->unused_escape_byte = 0u;
		game->escape_alarm_timer = 0u;
		start_escape_countdown();
	}
	game->next_stage_slot_request = 0u;
	update_player_summary(&speed);
	if (game_over_without_players())
	{
		run_game_mode();
		return;
	}
	check_stage_clear();
	if (game->game_mode != GAME_MODE_ESCAPE)
	{
		run_game_mode();
		return;
	}
	run_stage_frame(speed);
	if (game->escape_started != 0u)
		run_escape_alarm();
	if (!escape_over() && game->no_player_in_play == 0u)
		update_escape_countdown();
	if (game->escape_seconds == 0u)
	{
		game->game_mode = GAME_MODE_YOU_FAILED;
		game->game_mode_timer = 0;
	}
}

/* The CLEARED banner, not drawn yet: once stage_name_shown is set it is revealed
   (stage_clear_banner_reveal). */
void cleared_banner_wait(void)
{
	if (game->stage_name_shown != 0u)
		current_object->handler = stage_clear_banner_reveal;
}

/* Reveals a stage clear banner a step at a time (its animation), a sparkle 16 further along at each step;
   at the last step it holds (stage_clear_banner_hold) and sets stage_name_shown, or cleared_shown for the
   CLEARED banner. */
void stage_clear_banner_reveal(void)
{
	if (current_object->animation_timer == current_object->animation_speed)
	{
		spawn_banner_sparkle(current_object->stage_clear_banner.sparkle_offset);
		current_object->stage_clear_banner.sparkle_offset += 16u;
	}
	if (animate().at_last_step)
	{
		current_object->handler = stage_clear_banner_hold;
		if ((current_object->flags & BANNER_CLEARED) != 0u)
			game->cleared_shown = 0xFFu;
		else
			game->stage_name_shown = 0xFFu;
	}
	stage_clear_banner_hold();
}

/* Makes an object one of the letters of the broken banner: its number (banner_letters_left) in kind, odd
   ones y-flipped, banner_letter_offset_x along from the banner */
static void start_banner_letter(struct object *letter)
{
	letter->sprite_flags = 0x1000u;
	if ((game->banner_letters_left & 1) != 0)
		letter->sprite_flags |= SPRITE_FLIP_Y;
	letter->sprite_palette = 0x8980u;
	letter->flags = 0u;
	letter->handler = banner_letter_spin;
	letter->kind = game->banner_letters_left;
	letter->animation = banner_letter_animation_data;
	letter->animation_frame = 0xFFu;
	letter->animation_timer = 0;
	letter->animation_speed = 2;
	/* the first letter is the banner itself, so the others start from where it moves to */
	letter->screen_x = current_object->screen_x;
	letter->screen_x += game->banner_letter_offset_x;
	game->banner_letter_offset_x += 16u;
	letter->screen_y = current_object->screen_y;
}

/* A shown stage clear banner: queued at depth 0xFF until banner_break; then a sound and it splits into
   letters (banner_letter_spin): itself and new objects, as many as its animation has last_frame, 16 apart
   from 8 past its x. */
void stage_clear_banner_hold(void)
{
	if (game->banner_break != 0u)
	{
		struct object *letter = current_object;

		play_sound(SOUND_SPEARS);
		game->banner_letters_left = current_object->animation->last_frame;
		game->banner_letter_offset_x = 8u;
		for (;;)
		{
			start_banner_letter(letter);
			if (game->banner_letters_left-- <= 1 || game->free_object_count == 0)
				break;
			letter = allocate_object();
		}
	}
	if ((int8_t)current_object->animation_frame >= 0)
		queue_sprite_at_depth(0xFFu);
}

/* A sparkle of a stage clear banner, playing animation with palette at the current object's place */
static void start_banner_sparkle(struct object *sparkle, uint16_t palette, const void *animation)
{
	sparkle->sprite_flags = 0x1000u;
	sparkle->sprite_palette = palette;
	sparkle->flags = 0u;
	sparkle->handler = banner_sparkle_animate;
	sparkle->animation = animation;
	sparkle->animation_frame = 0xFFu;
	sparkle->animation_timer = 0;
	sparkle->animation_speed = 2;
	sparkle->screen_x = current_object->screen_x;
	sparkle->screen_y = current_object->screen_y;
}

/* Spawns a ring sparkle offset_x along the banner from its screen position. */
void spawn_banner_sparkle(uint16_t offset_x)
{
	struct object *sparkle = NULL;

	game->sparkle_offset_x = offset_x;
	if (game->free_object_count == 0)
		return;
	sparkle = allocate_object();
	start_banner_sparkle(sparkle, 0x81B0u, ring_sparkle_animation_data);
	sparkle->screen_x += game->sparkle_offset_x;
}

/* A banner sparkle: animates, queued at depth 0xFF, and is removed when its animation wraps. */
void banner_sparkle_animate(void)
{
	if (animate().wrapped)
		delete_current_object();
	else
		queue_sprite_at_depth(0xFFu);
}

/* A letter of a broken stage clear banner: spins through banner_letter_animation, queued at depth 0xFF, and
   is removed at its end; at step 12 an odd letter (kind holds its number) spawns a sparkle, y-flipped when
   kind bit 1 is set. */
void banner_letter_spin(void)
{
	if (current_object->animation_speed == current_object->animation_timer && current_object->animation_frame == 12u && (current_object->kind & 1u) != 0u
		&& game->free_object_count != 0)
	{
		struct object *sparkle = allocate_object();

		start_banner_sparkle(sparkle, 0x8990u, banner_sparkle_animation_data);
		if ((current_object->kind & 2u) != 0u)
			sparkle->sprite_flags |= SPRITE_FLIP_Y;
	}
	if (animate().wrapped)
		delete_current_object();
	else
		queue_sprite_at_depth(0xFFu);
}

/* the records number the layers' settings from this one, the text plane's, by twos */
#define FIRST_LAYER_NUMBER 0x71C0u

/* Sets the stage's layer blending: clears the blending bit in the seven layer shadows from
   mixer_text_blend on, then for each entry of stage_layer_blending[stage] puts the entry's mask in the low
   6 bits of the layer shadow it names and sets the entry's bit there, and its blend factor in mixer_blend
   with the enable bit 11. */
void apply_stage_layer_blending(void)
{
	const struct layer_blend_list *list = record_at(stage_layer_blending_data, stage_layer_blending[game->stage]);
	const struct layer_blend_record *records = (const void *)(list + 1);
	/* the seven layer shadows from mixer_text_blend on */
	uint16_t *shadows = (uint16_t *)&game->blending;
	uint32_t i = 0u;

	for (i = 0u; i < 7u; i++)
		shadows[i] &= ~LAYER_BLENDED;
	for (i = 0u; i < list->count; i++)
	{
		const uint32_t layer = (uint32_t)(records[i].layer_number - FIRST_LAYER_NUMBER) / 2u;
		uint16_t *shadow;

		if (layer >= 7u)
			continue;
		shadow = &shadows[layer];
		*shadow &= ~LAYER_BLEND_MASK;
		*shadow |= records[i].blend_mask;
		*shadow |= 1u << (records[i].layer_bit & 31u);
		game->mixer_blend &= ~BLEND_FACTOR_MASK;
		game->mixer_blend |= records[i].blend_factor;
		game->mixer_blend |= BLEND_ENABLED;
	}
}

/* Once scroll_position reaches goal_scroll_position with stage_exit_started set (and player_status_spare
   0): players_finished is set for each player not playing (out, continuing, ranking, joining or waiting),
   and when all of them and goal_unlocked are set the stage is cleared: the stage clear mode, or the stage
   change on stages 11-15. False while the goal is not passed, with nothing checked. */
void check_stage_clear(void)
{
	uint32_t i = 0u;

	if (game->goal_scroll_position > game->scroll_position || game->player_status_spare != 0u || game->stage_exit_started == 0u)
		return;
	for (i = 0u; i < 3u; i++)
	{
		const uint8_t status = game->player_statuses[i];

		if (status == STATUS_OUT || status == STATUS_WAITING || status == STATUS_RANKING || status == STATUS_JOINING
			|| status == STATUS_CONTINUE)
			game->players_finished[i] = 0xFFu;
	}
	if (game->players_finished[0] == 0xFFu && game->players_finished[1] == 0xFFu && game->players_finished[2] == 0xFFu && game->goal_unlocked == 0xFFu)
	{
		game->game_mode_timer = 0;
		game->game_mode = game->stage >= 11u && game->stage <= 15u ? GAME_MODE_STAGE_CHANGE : GAME_MODE_STAGE_CLEAR;
	}
}

/* Zeroes the three player blocks. */
void clear_player_blocks(void)
{
	memset(game->players, 0, sizeof game->players);
}

/* The grey screen while a player asks for it: with grey_screen_request set in any player block,
   grey_screen_active and mixer_offset_select bits 1-4 are set; when none asks any more they are cleared
   and grey_screen_ended is set for that one frame. */
uint32_t update_grey_screen(void)
{
	uint32_t player = 0u;

	game->grey_screen_ended = 0u;
	while (player < 2u && game->players[player].grey_screen_request == 0u)
		player++;
	if (game->players[player].grey_screen_request != 0u)
	{
		game->grey_screen_active = 0xFFu;
		game->mixer_offset_select |= 0x1Eu;
	}
	else if (game->grey_screen_active != 0u)
	{
		game->grey_screen_ended = 0xFFu;
		game->grey_screen_active = 0u;
		game->mixer_offset_select &= ~0x1Eu;
	}
	/* the players after the first that asks, which the stage frame takes as its scroll's speed value */
	return 2u - player;
}

/* Sums up the players: player_dropping_in while one is dropping in (scroll mode 0 meanwhile, then the saved
   one back), no_player_in_play when none has status bit 7, player_mishap when a player still in has its
   mishap_flag (all three cleared), players_in_play (also in frame_speed's low byte, which a scroll mode with
   no speed of its own moves with). With
   skip_player_summary set it only clears the three flags. */
void update_player_summary(uint32_t *frame_speed)
{
	bool drop_in = false;
	uint8_t in_play = 0u;
	uint32_t i = 0u;

	if (set_up_once(INIT_PLAYER_SUMMARY))
		game->unused_summary_byte = 0u;
	game->player_dropping_in = 0u;
	game->no_player_in_play = 0u;
	game->player_mishap = 0u;
	if (game->skip_player_summary != 0u)
		return;
	for (i = 0u; i < 3u; i++)
	{
		if (game->player_statuses[i] == STATUS_ENTERING)
			drop_in = true;
		if (!player_out(i))
			in_play++;
	}
	if (!drop_in)
	{
		if (game->player_dropping_in_before != 0u)
			game->scroll_mode = game->saved_scroll_mode;
	}
	else
	{
		game->player_dropping_in = 0xFFu;
		if (game->player_dropping_in_before == 0u || game->scroll_mode != SCROLL_AT_SPEED)
			game->saved_scroll_mode = game->scroll_mode;
		game->scroll_mode = SCROLL_AT_SPEED;
		if (game->scroll_mode_script[-1].mode != SCROLL_AT_SPEED)
			game->scroll_speed = 5;
	}
	game->player_dropping_in_before = game->player_dropping_in;
	if (in_play == 0u)
		game->no_player_in_play = 0xFFu;
	for (i = 0u; i < 3u; i++)
	{
		struct object *linked = game->players[i].object;
		if ((linked->flags & FLAG_OUT_OF_PLAY) == 0u && game->players[i].mishap_flag != 0u)
		{
			game->player_mishap = 0xFFu;
			game->players[0].mishap_flag = 0u;
			game->players[1].mishap_flag = 0u;
			game->players[2].mishap_flag = 0u;
			break;
		}
	}
	game->players_in_play = in_play;
	*frame_speed = (*frame_speed & 0xFFFFFF00u) | in_play;
}

/* When next_stage_slot_request is set, which nothing does (it is only ever cleared): keeps the floor block
   where this stage links to the next (stage_link_points) and the one it reaches there, their x, y and
   height; then the next stage, its map pointers, and stage_init_flags bits 0-3 cleared. */
void continue_to_next_stage_slot(void)
{
	const struct stage_link_point *link = NULL;
	const struct floor_block *from = NULL, *to = NULL;

	if (game->next_stage_slot_request == 0u)
		return;
	link = record_at(stage_link_points_data, stage_link_points[game->stage]);
	from = floor_block_at_offset(link->from_block);
	game->stage_link_from_block = link->from_block;
	game->stage_link_from_x = from->x_min;
	game->stage_link_from_y = from->y_min;
	game->stage_link_from_height = from->height;
	to = floor_block_in(record_at(stage_floor_blocks_data, stage_floor_blocks[(uint16_t)(game->stage + 1u)]), link->to_block);
	game->stage_link_to_block = link->to_block;
	game->stage_link_to_x = to->x_min;
	game->stage_link_to_y = to->y_min;
	game->stage_link_to_height = to->height;
	game->stage++;
	load_stage_map_pointers();
	game->stage_init_flags &= ~0xFu;
}

/* Points current_restart_point, floor_blocks and floor_block_bounds at stage's lists
   (stage_restart_points, stage_floor_blocks, stage_floor_block_bounds). */
void load_stage_map_pointers(void)
{
	game->current_restart_point = record_at(stage_restart_points_data, stage_restart_points[game->stage]);
	game->floor_blocks = record_at(stage_floor_blocks_data, stage_floor_blocks[game->stage]);
	const uint32_t bounds_offset = stage_floor_block_bounds[game->stage];

	game->floor_block_bounds = record_at(stage_floor_block_bounds_data, bounds_offset);
}

/* The stage's events: once scroll_position reaches the next (scroll position, game mode) record of
   stage_events[stage], it switches to that mode (scene_step and scene_timer 0), unless the scroll is already
   256 or more past it (stage 17 takes it anyway); the cursor moves on either way. */
void run_stage_events(void)
{
	const struct stage_event *event = NULL;

	if (set_up_once(INIT_STAGE_EVENTS))
		game->stage_event_cursor = record_at(stage_events_data, stage_events[game->stage]);
	event = game->stage_event_cursor;
	if (event->position > game->scroll_position)
		return;
	if (game->stage == 17u || game->scroll_position - event->position < 256)
	{
		game->game_mode = event->next_game_mode;
		game->scene_step = 0u;
		game->scene_timer = 0;
	}
	game->stage_event_cursor = event + 1;
}

/* Moves current_restart_point on through the stage's restart records to the first that reaches past
   scroll_position. */
void update_restart_point(void)
{
	const struct restart_point *point = game->current_restart_point;

	while (point->until <= game->scroll_position)
		point++;
	game->current_restart_point = point;
}

/* Restarts the player objects for a stage from player_objects_alt (player_start_stage for each player,
   which reset_objects_from_list turns into player_resume or player_join, and the three shadows). */
uint32_t restart_player_objects(void)
{
	game->player_handler_list = player_restart_objects_data;
	return reset_objects_from_list();
}

/* Starts the player objects afresh from player_objects (player_1_start to player_3_start and the three
   shadows). */
void start_player_objects(void)
{
	game->player_handler_list = player_objects_data;
	reset_objects_from_list();
}

/* Empties the object list (reset_objects), then starts an object per handler of the player handler list (a
   count, then handlers), walking the players: player_start_stage becomes
   player_join for a player who is_joining, or player_resume when it is on its last health, continuing or in
   the ranking. Stops when no object is free. Returns the number of the last player restarted after the
   first. */
uint32_t reset_objects_from_list(void)
{
	const struct object_start_list *list = NULL;
	const uint32_t *handlers = NULL;
	uint32_t player_number = 0u;
	const struct player *player = &game->players[0];
	int32_t i = 0;

	reset_objects();
	list = game->player_handler_list;
	handlers = record_at(list, sizeof *list);
	/* the list's first object is made whatever its count says */
	for (i = 0; i == 0 || i < list->count; i++)
	{
		struct object *started = NULL;
		const struct object kept = *game->free_objects[game->free_object_count != 0 ? game->free_object_count - 1 : 0];

		if (i == 0)
			started = allocate_object_or_start_list();
		else
		{
			if (game->free_object_count == 0)
				break;
			started = allocate_object();
		}
		started->handler = function_of(handlers[i]);
		if (started->handler == player_start_stage)
		{
			/* the players come first in every list: each has the object it had, and goes on with its own members */
			started->player_view = kept.player_view;
			if (player->is_joining != 0u)
				started->handler = player_join;
			else
			{
				uint32_t slot = 0u;
				uint8_t status = 0u;

				if (i != 0)
				{
					player_number = player != &game->players[1] ? 2u : 1u;
					slot = player_number;
				}
				status = game->player_statuses[slot];
				if (status == STATUS_CONTINUE || status == STATUS_LAST_HEALTH || status == STATUS_RANKING)
					started->handler = player_resume;
			}
		}
		player++;
	}
	return player_number;
}

/* Draws the GAME OVER banner (sprite 0x89A0, palette 0x8970: the words with Eggman behind them) with the
   static sprite block, at screen 160, 108, queued on top of everything. */
void draw_game_over_banner(void)
{
	current_object = &game->banner_sprite;
	game->banner_sprite.sprite_flags = 0x1000u;
	game->banner_sprite.screen_x = 160u;
	game->banner_sprite.screen_y = 108u;
	game->banner_sprite.sprite_frame = 0x89A0u;
	game->banner_sprite.sprite_palette = 0x8970u;
	queue_sprite_on_top();
}

/* The demos' prompt: every 32 frames demo_prompt_shown flips, and on showing, the static sprite block is
   set to PUSH START BUTTON, or INSERT COIN(S) short of credits, at screen 160, 100. It is queued on top
   while shown in a demo; otherwise output bits 2-3 are cleared. */
void blink_demo_prompt(void)
{
	const bool in_demo = game->current_screen == SYSTEM_MODE_DEMO_1 || game->current_screen == SYSTEM_MODE_DEMO_2;

	if ((game->frame_counter & 0x1Fu) != 0u)
	{
		if (in_demo && game->demo_prompt_shown != 0u)
		{
			current_object = &game->banner_sprite;
			queue_sprite_on_top();
			return;
		}
	}
	else
	{
		uint16_t prompt_frame = 0x89B8u;

		game->demo_prompt_shown = ~game->demo_prompt_shown;
		if (game->demo_prompt_shown != 0u)
		{
			current_object = &game->banner_sprite;
			game->banner_sprite.sprite_flags = 0x1000u;
			game->banner_sprite.screen_x = 160u;
			game->banner_sprite.screen_y = 100u;
			game->banner_sprite.sprite_palette = 0x8960u;
			if (game->free_play == 0u && game->credit_blocks[0].credits < game->credits_per_start)
				prompt_frame = 0x89A8u;
			current_object->sprite_frame = prompt_frame;
			if (in_demo)
			{
				queue_sprite_on_top();
				return;
			}
		}
	}
	platform_outputs_set(platform_outputs() & ~0xCu);
}
