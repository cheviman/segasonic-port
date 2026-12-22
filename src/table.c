/**
 *    Name:        table.c
 *    Description: the registers the whole program shares, the code calls through memory slots reach (by address), and the reset entry
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"
#include "data_layout.h"

uint32_t r14, free_objects, fill_value, stack_pointer = 0x20FF00u;
struct player *current_player;
struct object *current_object;
struct object *first_object;
struct object *object_cursor;
struct object *last_object;

/* the same, for the runtime to keep a copy for each of the game's tasks (1: a pointer into the game's
   state, where the original holds its address) */
const game_register game_context[] = { { &r14, 0 }, { &current_player, 1 }, { &current_object, 1 }, { &free_objects, 0 }, { &first_object, 1 }, { &object_cursor, 1 }, { &last_object, 1 }, { &fill_value, 0 }, { &stack_pointer, 0 } };
const uint8_t game_context_registers[] = { 14, 18, 20, 21, 22, 23, 24, 26, 32 };
const size_t game_context_count = 9;

/* How call_code() runs metal_wall_rise from a slot that holds its address: with 0 for what it takes, and
   what it hands back dropped. */
void call_metal_wall_rise(void)
{
	metal_wall_rise(0);
}

/* How call_code() runs metal_wall_update from a slot that holds its address: with 0 for what it takes,
   and what it hands back dropped. */
void call_metal_wall_update(void)
{
	metal_wall_update(0);
}

/* How call_code() runs push_crate_move from a slot that holds its address: with 0 for what it takes, and
   what it hands back dropped. */
void call_push_crate_move(void)
{
	push_crate_move(0, 0, 0);
}

/* How call_code() runs spawn_objects_by_handler from a slot that holds its address: with 0 for what it
   takes, and what it hands back dropped. */
void call_spawn_objects_by_handler(void)
{
	uint32_t list_offset = 0, record = 0, object = 0;
	spawn_objects_by_handler(&list_offset, &record, &object);
}

/* How call_code() runs delete_object_and_children from a slot that holds its address: with 0 for what it
   takes, and what it hands back dropped. */
void call_delete_object_and_children(void)
{
	uint32_t deleted = 0, block_offset = 0, slope_height = 0;
	delete_object_and_children(&deleted, &block_offset, &slope_height);
}

/* How call_code() runs join_character_chooser_update from a slot that holds its address: with 0 for what
   it takes, and what it hands back dropped. */
void call_join_character_chooser_update(void)
{
	join_character_chooser_update(0);
}

/* the C function for each number: a slot's handler, which the runtime's call_function runs (0,
   NO_FUNCTION, is none: call_function refuses it, as a number past the table) */
void (*const game_functions[])(void) =
{
	NULL,
	cleared_banner_wait,
	stage_clear_banner_reveal,
	stage_clear_banner_hold,
	banner_sparkle_animate,
	banner_letter_spin,
	player_1_start,
	player_2_start,
	player_3_start,
	player_resume,
	player_join,
	player_start_stage,
	player_respawn,
	player_reset_joined,
	player_place,
	player_update,
	blown_away_effect_update,
	stuck_effect_update,
	trap_flash_start,
	trap_flash_update,
	trap_start,
	trap_update,
	climb_hand_update,
	player_effect_start,
	player_effect_update,
	struggle_marker_update,
	scene_object_start,
	scene_object_update,
	sinking_effect_update,
	skid_dust_update,
	slip_effect_update,
	shadow_1_start,
	shadow_2_start,
	shadow_3_start,
	shadow_update,
	tumble_effect_update,
	slip_piece_update,
	slip_pieces_update,
	climb_zone_effect_start,
	climb_zone_effect_update,
	intro_marker_update,
	vine_init,
	NULL,
	vine_swing,
	vine_bar_update,
	vine_scroll_stop_init,
	vine_scroll_stop_wait,
	vine_scroll_stop_hold,
	vine_scroll_stop_end,
	spike_panel_init,
	NULL,
	spike_panel_hold,
	spike_panel_update,
	spike_panel_base_draw,
	spike_panel_hitbox_update,
	spike_panel_part_idle,
	electric_pole_init,
	electric_pole_wait,
	electric_pole_rise,
	electric_pole_update,
	metal_wall_init,
	metal_wall_wait,
	call_metal_wall_rise,
	call_metal_wall_update,
	metal_wall_broken,
	flame_machine_init,
	NULL,
	NULL,
	NULL,
	NULL,
	flame_machine_update,
	flame_machine_remove,
	NULL,
	flame_machine_explosion_start,
	flame_machine_back_wall_update,
	flame_machine_arm_update,
	flame_machine_arm_rest,
	flame_machine_cannon_update,
	NULL,
	flame_machine_flame_burn,
	NULL,
	spiked_disc_hold,
	spiked_disc_drop,
	spiked_disc_roll,
	flame_machine_scroll_stop_wait,
	flame_machine_scroll_stop_hold,
	object_type_9_idle,
	NULL,
	flame_machine_wreck_draw,
	treadmill_init,
	NULL,
	NULL,
	NULL,
	treadmill_update,
	treadmill_roller_update,
	treadmill_gate_update,
	treadmill_gate_half_update,
	flame_jet_init,
	NULL,
	flame_jet_nozzle_update,
	flame_jet_pilot,
	flame_jet_ignite,
	flame_jet_burn,
	push_crate_init,
	NULL,
	push_crate_update,
	push_crate_break,
	call_push_crate_move,
	push_crate_stop_post_update,
	sign_start_from_type,
	handle_rod_init,
	NULL,
	NULL,
	handle_rod_handle_init,
	handle_rod_wait,
	handle_rod_start_swing,
	handle_rod_swing,
	handle_rod_hang,
	handle_rod_remove,
	handle_rod_handle_update,
	handle_rod_post_init,
	handle_rod_post_update,
	handle_rod_post_fall,
	spear_trap_init_100,
	spear_trap_init_300,
	spear_trap_wait,
	spear_trap_rise,
	spear_trap_stay_up,
	spear_trap_retract,
	ice_launcher_init,
	ice_launcher_update,
	NULL,
	ice_cube_slide,
	object_type_17_idle,
	padded_wall_init,
	NULL,
	padded_wall_update,
	wall_pad_update,
	cactus_init,
	cactus_update,
	NULL,
	whirlwind_aim,
	whirlwind_move,
	whirlwind_vanish,
	centipede_init,
	NULL,
	centipede_chase,
	centipede_leave,
	centipede_segment_wait,
	centipede_segment_follow,
	centipede_tail_wait,
	centipede_tail_follow,
	NULL,
	sand_puff_start,
	sand_puff_animate,
	crawler_init,
	NULL,
	crawler_head_update,
	crawler_segment_animate,
	crawler_segment_update,
	NULL,
	eggman_booth_slide_in,
	eggman_booth_animate,
	object_type_4_idle,
	wall_piece_init,
	wall_piece_draw,
	shaking_block_init,
	shaking_block_animate,
	sand_rock_init,
	sand_rock_update,
	snow_mound_init,
	snow_mound_update,
	rock_wall_init,
	rock_wall_update,
	NULL,
	eggman_teleport_init,
	eggman_teleport_animate,
	sand_arch_init,
	NULL,
	sand_arch_update,
	sand_arch_ball_init,
	sand_arch_ball_delay,
	sand_arch_ball_move,
	sand_arch_ball_gone,
	fence_post_init,
	NULL,
	fence_post_start,
	fence_post_update,
	fence_post_draw,
	NULL,
	bubble_column_init,
	bubble_column_animate,
	mine_init,
	mine_float,
	mine_fall,
	mine_sink,
	mine_explode,
	NULL,
	mine_splash_animate,
	eggman_scene_init,
	NULL,
	eggman_scene_wait,
	eggman_scene_pause,
	eggman_scene_talk,
	eggman_scene_press_button,
	eggman_scene_run_off,
	button_box_init,
	button_box_wait,
	button_box_rise,
	button_box_press,
	draw_button_box,
	sliding_door_init,
	sliding_door_wait,
	sliding_door_open,
	sliding_door_draw,
	lid_trap_init,
	lid_trap_update,
	turtle_init,
	turtle_wait,
	turtle_surface,
	turtle_drop_rings,
	turtle_swim,
	eel_init,
	NULL,
	NULL,
	eel_anchor_update,
	eel_anchor_wait_explode,
	eel_head_move,
	eel_segment_move,
	eel_head_explode_delay,
	eel_segment_explode_delay,
	eel_piece_explode,
	eel_piece_gone,
	breakable_panel_init,
	breakable_panel_wait,
	breakable_panel_break,
	draw_breakable_panel,
	white_puff_init,
	white_puff_animate,
	checker_pad_init,
	checker_pad_animate,
	static_triangle_init,
	static_triangle_animate,
	railing_init,
	NULL,
	railing_draw,
	railing_side_update,
	spike_gate_init,
	NULL,
	NULL,
	spike_gate_pillar_update,
	spike_gate_beam_rise,
	spike_gate_beam_hold,
	spike_gate_beam_drop,
	spike_gate_beam_wait,
	NULL,
	eel_den_init,
	eel_den_wait,
	eel_den_collapse,
	eel_den_draw,
	stepped_wall_init,
	stepped_wall_draw,
	debug_sprite_mover_update,
	escape_alarm_flash,
	ending_tower_animate,
	ending_debris_1_fly,
	ending_debris_2_fly,
	ending_debris_3_fly,
	ending_tower_blast_1,
	ending_tower_blast_2,
	ending_tower_blast_3,
	ending_horizon_blast_1,
	ending_horizon_blast_2,
	ending_horizon_blast_3,
	ending_horizon_blast_4,
	ending_horizon_blast_5,
	ending_horizon_blast_6,
	ending_horizon_blast_7,
	ending_horizon_blast_8,
	ending_horizon_blast_9,
	ending_big_explosion,
	ending_flash_to_white,
	ending_horizon_show,
	ending_dust_cloud_rise,
	ending_sonic_run_forward,
	ending_ray_run_forward,
	ending_mighty_run_forward,
	ending_road_scroll,
	ending_credits_fade_in,
	ending_credits_spawner_run,
	ending_music_play,
	ending_portrait_show,
	ending_name_plate_show,
	ending_credits_team_logo_scroll,
	ending_credits_director_scroll,
	ending_credits_program_scroll,
	ending_credits_design_scroll,
	ending_credits_sound_scroll,
	ending_credits_voice_actor_scroll,
	ending_credits_special_thanks_scroll,
	ending_window_open,
	ending_credits_fade_out,
	ending_eggman_scene_fade_in,
	ending_eggman_fly_in,
	ending_eggman_turn,
	ending_eggman_scene_fade_out,
	ending_close_up_fade_in,
	ending_eggman_fly_away,
	ending_sonic_run_across,
	ending_ray_run_across,
	ending_mighty_run_across,
	ring_spin,
	still_ring_wait,
	carried_ring_wait,
	carried_ring_spin,
	scattered_ring_wait,
	scattered_ring_live,
	scattered_ring_vanish,
	sparkle_start,
	sparkle_animate,
	gauge_ring_update,
	call_spawn_objects_by_handler,
	stage_03_floor_block_start,
	stage_03_floor_block_update,
	spiked_roller_start,
	spiked_roller_update,
	roller_fixed_zone_update,
	catapult_x_start,
	catapult_y_start,
	catapult_wait_for_platform,
	catapult_update,
	catapult_base_update,
	catapult_dummy_update,
	goal_unlocker_start,
	arrow_board_start,
	arrow_board_wait_for_platform,
	arrow_board_ride,
	pebble_start,
	pebble_update,
	propped_board_start,
	propped_board_update,
	board_prop_start,
	board_prop_update,
	boulder_start,
	boulder_wait,
	boulder_roll,
	door_wall_start,
	door_wall_wait_to_burst,
	door_roller_update,
	fireball_emitter_start,
	fireball_emitter_update,
	bouncing_fireball_update,
	knocked_object_fly,
	chaser_back_zone_check_parent,
	chaser_back_zone_update,
	roller_back_zone_update,
	machine_start,
	machine_run,
	machine_fire_update,
	fireball_start,
	fireball_fly,
	flame_start,
	flame_burn,
	rising_flame_update,
	how_to_play_button_hand_start,
	how_to_play_button_hand_update,
	how_to_play_trackball_hand_start,
	how_to_play_trackball_hand_update,
	how_to_play_panel_start,
	how_to_play_panel_show,
	opening_ground_start,
	opening_ground_run,
	opening_machine_start,
	opening_machine_update,
	player_pacer_start,
	player_pacer_update,
	exit_door_start,
	exit_door_wait_for_switch,
	exit_door_show,
	stage_05_floor_patch_start,
	stage_05_floor_patch_show,
	bubble_start,
	bubble_update,
	bubble_near_parent_update,
	spiked_press_start,
	spiked_press_update,
	cage_start,
	cage_bar_start,
	cage_bar_update,
	sign_start,
	sign_show_unless_mode_32,
	sign_show_while_player_busy,
	sign_show_until_goal_unlocked,
	sign_show_while_parent_still,
	sign_show_until_gate_closed,
	sign_show_until_cage_bar_hit,
	sign_show_unless_stage_0,
	sign_show,
	sign_follow_parent,
	sign_follow_player,
	screen_sign_show,
	floor_sign_update,
	spreading_flame_start,
	spreading_flame_burn,
	stage_03_end_pillar_show,
	exit_gate_update,
	ram_target_update,
	ram_target_part_update,
	eggman_speech_start,
	eggman_speech_run,
	scenery_sprite_start,
	scenery_sprite_draw_until_you_failed,
	scenery_sprite_draw,
	scenery_sprite_draw_until_offscreen,
	scenery_sprite_draw_wide_margin,
	scenery_sprite_cycle_palette_start,
	scenery_sprite_cycle_palette,
	fire_vent_spawner_start,
	fire_vent_spawner_update,
	fire_vent_start,
	fire_vent_update,
	fire_vent_burst_animate,
	group_leader_hold_start,
	group_leader_hold_wait,
	collapsing_bridge_plank_update,
	burning_boulder_start,
	burning_boulder_update,
	burning_boulder_flame_start,
	burning_boulder_flame_flicker,
	ember_emitter_start,
	ember_emitter_move,
	falling_ember_update,
	scene_carrier_start,
	scene_carrier_move,
	seesaw_start,
	seesaw_tilt,
	metal_platform_base_start,
	metal_platform_base_draw,
	metal_platform_start,
	metal_platform_update,
	fire_wall_start,
	fire_wall_rise,
	fire_trench_start,
	fire_trench_update,
	fire_trench_flame_burn,
	ridden_object_start,
	ridden_object_fall,
	ridden_object_follow,
	bridge_fire_start,
	bridge_fire_rise,
	lava_flow_start,
	lava_flow_wait,
	lava_flow_advance,
	lava_flow_segment_follow,
	lava_flame_burn,
	lava_steam_puff_update,
	ice_block_row_start,
	ice_block_update,
	ice_platform_leader_move,
	ice_platform_piece_update,
	ice_floor_start,
	ice_floor_block_update,
	icicle_dropper_start,
	icicle_dropper_move,
	icicle_dropper_finish,
	icicle_update,
	icicle_buried_part_draw,
	icicle_cracks_spread,
	icicle_shadow_follow,
	tornado_start,
	tornado_move,
	tornado_column_circle,
	tornado_hazard_update,
	tornado_rear_zone_follow,
	quicksand_start,
	quicksand_swirl,
	sinkhole_start,
	sinkhole_open,
	sand_patch_start,
	sand_patch_draw,
	rimmed_sinkhole_start,
	rimmed_sinkhole_open,
	rimmed_sinkhole_edge_zone_update,
	sand_block_leader_wait,
	sand_block_leader_move,
	sand_block_update,
	sand_face_update,
	sand_streams_update,
	sink_swirl_start,
	sink_swirl_animate,
	brick_wall_init,
	brick_wall_wait,
	brick_dust_animate,
	biting_head_init,
	biting_head_wait,
	biting_head_chase,
	fire_front_init,
	fire_front_chase,
	falling_grate_update,
	rising_saw_init,
	rising_saw_rise,
	saw_blade_update,
	saw_sparks_update,
	saw_shaft_update,
	grate_steps_init,
	build_grate_steps,
	grate_step_update,
	grate_step_debris_fly,
	build_saw_shaft_base,
	saw_shaft_base_draw,
	river_raft_spawner_init,
	river_raft_spawner_update,
	river_raft_update,
	river_raft_foam_update,
	clipped_copy_sprite_update,
	geyser_front_init,
	geyser_front_wait,
	geyser_front_rise,
	geyser_wait,
	geyser_erupt,
	waterfall_move,
	river_water_update,
	stone_block_init,
	stone_block_draw,
	geyser_line_move,
	geyser_burst_start,
	geyser_burst_erupt,
	propeller_machine_init,
	propeller_machine_chase,
	barred_gate_init,
	barred_gate_update,
	scene_anchor_init,
	scene_anchor_update,
	railing_spawner_init,
	railing_spawner_update,
	railing_segment_start,
	railing_segment_draw,
	NULL,
	call_delete_object_and_children,
	explosion_animate,
	released_ring_wait,
	released_ring_start,
	released_ring_bounce,
	NULL,
	debris_fly,
	build_ranking_display,
	NULL,
	NULL,
	ranking_title_spin_in,
	ranking_title_pause,
	ranking_title_rise,
	draw_ranking_title,
	ranking_display_scroll_in,
	ranking_display_hold,
	ranking_display_end,
	ranking_row_update,
	NULL,
	NULL,
	character_chooser_wait,
	character_chooser_turn,
	character_chooser_chosen,
	character_select_countdown_update,
	call_join_character_chooser_update,
	wall_update,
	crumbling_floor_update,
	group_leader_wait,
	group_leader_move,
	lava_rock_update,
	lava_column_start,
	lava_column_rise,
	lava_column_toss_start,
	lava_column_toss,
	lava_column_land,
	group_slot_trigger_update,
	rope_bridge_plank_update,
	falling_rock_bounce,
	stage_00_platform_start,
	stage_00_platform_stand,
	stage_00_platform_break,
	stage_00_geyser_rise,
	stage_00_geyser_column_start,
	stage_00_geyser_column_rise,
	rock_debris_fly,
	stage_06_lightning_animate,
	message_box_show,
	map_intro_update,
	map_screen_update,
	map_eggman_update,
	map_eggman_hands_update,
	title_emblem_animate,
	title_land_slide,
	timed_spawner_run,
	title_flying_craft_move,
	title_smoke_puff_animate,
	title_clouds_1_drift,
	title_clouds_2_drift,
	title_clouds_3_drift,
	title_sky_wave,
	ring_tally_percent_update,
	ring_tally_end_sound_wait,
	ring_tally_ticker_update,
	ring_tally_player_1_update,
	ring_tally_player_2_update,
	ring_tally_player_3_update,
	empty_vblank_hook,
	apply_video_registers,
	swap_sprite_buffers,
	swap_sprite_buffers_now,
	cancel_sprite_buffer_swap,
	irq_vblank_start,
	irq_vblank_end,
	irq_sound,
	irq_timer0,
	irq_timer1,
};

const size_t game_function_count = FUNCTION_COUNT;

const void *system_mode_handlers_data;
const void *attract_sequence_data;
const void *mixer_defaults_data;
const void *mixer_default_nbg0_data;
const void *mixer_default_nbg3_data;
const void *player_objects_data;
const void *player_objects_alt_data;
const void *stage_events_data;
const void *stage_link_points_data;
const void *stage_order_data;
const void *stage_select_cleared_values_data;
const void *stage_start_sounds_data;
const void *stage_layer_blending_data;
const void *stage_name_banners_data;
const void *cleared_banner_x_data;
const void *cleared_banner_y_data;
const void *cleared_banner_animation_data;
const void *banner_letter_animation_data;
const void *banner_sparkle_animation_data;
const void *floor_4_slow_run_steps_data;
const void *player_effect_animation_data;
const void *floor_8_idle_animation_sonic_data;
const void *floor_8_escape_animation_sonic_data;
const void *floor_8_idle_animation_ray_data;
const void *floor_8_escape_animation_ray_data;
const void *floor_8_idle_animation_mighty_data;
const void *floor_8_escape_animation_mighty_data;
const void *flail_animation_sonic_data;
const void *flail_animation_ray_data;
const void *flail_animation_mighty_data;
const void *object_climb_animation_sonic_data;
const void *object_climb_animation_ray_2_data;
const void *object_climb_animation_ray_data;
const void *object_climb_animation_mighty_data;
const void *hud_name_positions_3p_data;
const void *hud_name_positions_2p_data;
const void *hud_gauge_ring_palettes_data;
const void *hud_gauge_hit_palettes_data;
const void *hud_gauge_low_health_palettes_data;
const void *hud_portrait_hurt_palettes_sonic_data;
const void *hud_portrait_hurt_palettes_ray_data;
const void *hud_portrait_hurt_palettes_mighty_data;
const void *hud_portrait_low_health_palettes_sonic_data;
const void *hud_portrait_low_health_palettes_ray_data;
const void *hud_portrait_low_health_palettes_mighty_data;
const void *sink_depth_limits_data;
const void *climb_zone_effect_animation_data;
const void *intro_marker_animation_data;
const void *vine_scroll_stop_player_blocks_data;
const void *spike_panel_frame_sequence_data;
const void *spike_panel_step_durations_data;
const void *spike_panel_head_offsets_data;
const void *spike_panel_head_sprites_data;
const void *spike_panel_part_1_offsets_data;
const void *spike_panel_part_1_sprite_flags_data;
const void *spike_panel_part_1_sprites_data;
const void *spike_panel_part_2_offsets_data;
const void *spike_panel_part_2_sprites_data;
const void *electric_pole_rise_frames_data;
const void *electric_pole_sprites_data;
const void *electric_pole_front_spark_sprites_data;
const void *electric_pole_side_spark_sprites_data;
const void *electric_pole_side_spark_offsets_x_data;
const void *metal_wall_part_tables_data;
const void *metal_wall_sprites_data;
const void *metal_wall_dust_sprites_data;
const void *metal_wall_damage_frames_data;
const void *flame_machine_capsule_sprites_data;
const void *flame_machine_hit_palettes_data;
const void *flame_machine_rod_sprites_data;
const void *flame_machine_back_wall_offsets_data;
const void *flame_machine_back_wall_frames_data;
const void *flame_machine_arm_sprites_data;
const void *flame_machine_arm_part_sprites_data;
const void *flame_machine_arm_frames_data;
const void *flame_machine_arm_sway_offsets_data;
const void *flame_machine_cannon_hit_palettes_data;
const void *flame_machine_flame_offsets_data;
const void *flame_machine_flame_frames_data;
const void *flame_machine_flame_sprites_data;
const void *flame_machine_flame_shadow_sprites_data;
const void *flame_machine_flame_directions_data;
const void *spiked_disc_sprites_data;
const void *spiked_disc_hold_offsets_data;
const void *treadmill_belt_sprites_data;
const void *treadmill_lift_forces_data;
const void *treadmill_player_blocks_data;
const void *treadmill_roller_sprites_data;
const void *treadmill_roller_part_sprites_data;
const void *flame_jet_nozzle_sprites_data;
const void *flame_jet_flame_sprites_data;
const void *push_crate_break_sprites_data;
const void *push_crate_push_angles_data;
const void *ice_launcher_sprites_data;
const void *ice_launcher_frame_durations_data;
const void *ice_cube_speeds_data;
const void *ice_launcher_frames_data;
const void *ice_launcher_hitbox_sizes_data;
const void *ice_launcher_hitbox_offsets_data;
const void *wall_pad_frames_data;
const void *wall_pad_sprites_data;
const void *wall_pad_frame_durations_data;
const void *whirlwind_sprites_data;
const void *whirlwind_vanish_sprites_data;
const void *centipede_head_frames_data;
const void *sand_puff_frames_data;
const void *centipede_tail_frames_data;
const void *crawler_head_frames_data;
const void *crawler_tail_frames_data;
const void *crawler_walk_steps_data;
const void *crawler_segment_frames_data;
const void *crawler_collision_boxes_data;
const void *crawler_segment_offsets_data;
const void *crawler_tail_offsets_data;
const void *crawler_head_offsets_data;
const void *eggman_booth_frames_data;
const void *eggman_booth_frame_durations_data;
const void *eggman_booth_steps_data;
const void *wall_piece_frames_data;
const void *wall_piece_boxes_data;
const void *shaking_block_frames_data;
const void *shaking_block_boxes_data;
const void *sand_rock_crumble_frames_data;
const void *snow_mound_burst_frames_data;
const void *rock_wall_break_frames_data;
const void *rock_wall_sparkle_frames_data;
const void *rock_wall_glint_steps_data;
const void *rock_wall_glint_frames_data;
const void *eggman_teleport_steps_data;
const void *eggman_teleport_frames_data;
const void *eggman_teleport_durations_data;
const void *sand_arch_spray_frames_data;
const void *fence_post_offsets_data;
const void *fence_post_boxes_data;
const void *fence_post_box_offsets_data;
const void *fence_arc_flags_data;
const void *fence_arc_offsets_data;
const void *fence_arc_frames_data;
const void *mine_bubble_frames_data;
const void *mine_bubble_frames_2_data;
const void *mine_sink_steps_data;
const void *mine_frames_data;
const void *underwater_explosion_frames_data;
const void *underwater_explosion_durations_data;
const void *mine_flash_steps_data;
const void *mine_flash_palettes_data;
const void *mine_splash_frames_data;
const void *mine_splash_spray_frames_data;
const void *eggman_talk_steps_data;
const void *eggman_press_durations_data;
const void *eggman_talk_frames_data;
const void *eggman_press_frames_data;
const void *eggman_run_frames_data;
const void *eggman_scene_texts_data;
const void *eggman_scene_text_durations_data;
const void *eggman_scene_sounds_data;
const void *button_box_steps_data;
const void *button_box_durations_data;
const void *button_box_frames_data;
const void *lid_trap_close_steps_data;
const void *lid_trap_lid_frames_data;
const void *turtle_swim_frames_data;
const void *turtle_head_steps_data;
const void *turtle_head_frames_data;
const void *turtle_swim_speeds_data;
const void *eel_head_frames_data;
const void *eel_head_retract_frames_data;
const void *eel_head_extend_frames_data;
const void *eel_part_frames_data;
const void *eel_part_steps_data;
const void *eel_part_frames_2_data;
const void *breakable_panel_break_frames_data;
const void *breakable_panel_glow_steps_data;
const void *breakable_panel_glow_palettes_data;
const void *white_puff_frames_data;
const void *checker_pad_frames_data;
const void *static_triangle_frames_data;
const void *eel_den_collapse_frames_data;
const void *stage_block_map_widths_data;
const void *stage_block_maps_data;
const void *stage_section_directions_x_data;
const void *stage_section_directions_y_data;
const void *stage_section_limits_x_data;
const void *stage_section_limits_y_data;
const void *stage_section_ends_data;
const void *stage_scroll_ends_data;
const void *stage_initial_tile_sets_data;
const void *stage_camera_origins_x_data;
const void *stage_camera_origins_y_data;
const void *stage_view_offsets_x_data;
const void *stage_view_offsets_y_data;
const void *stage_scroll_modes_data;
const void *stage_fast_scroll_ranges_data;
const void *stage_section_speeds_data;
const void *stage_section_follow_speeds_data;
const void *stage_section_unused_data;
const void *stage_tile_sets_data;
const void *scroll_skip_value_lists_data;
const void *scroll_skip_last_points_data;
const void *stage_palette_sets_data;
const void *stage_tile_bank_bits_data;
const void *stage_layer_priorities_data;
const void *stage_layer_disables_data;
const void *stage_rowscroll_settings_data;
const void *stage_nbg3_widths_data;
const void *stage_nbg3_block_maps_data;
const void *timed_spawns_2_data;
const void *ending_tower_frames_data;
const void *ending_dust_cloud_frames_data;
const void *ending_road_frames_data;
const void *ending_music_cues_data;
const void *credits_team_logo_parts_data;
const void *credits_director_parts_data;
const void *credits_program_parts_data;
const void *credits_design_parts_data;
const void *credits_sound_parts_data;
const void *credits_voice_actor_parts_data;
const void *credits_special_thanks_parts_data;
const void *ending_portrait_frames_data;
const void *ending_name_plate_frames_data;
const void *ending_portrait_palettes_data;
const void *ending_portrait_backdrop_palettes_data;
const void *timed_spawns_3_data;
const void *ending_eggman_turn_frames_data;
const void *ending_sonic_run_frames_data;
const void *ending_ray_run_frames_data;
const void *ending_mighty_run_frames_data;
const void *ending_sonic_body_frames_data;
const void *ending_sonic_leg_frames_data;
const void *ending_ray_body_frames_data;
const void *ending_ray_leg_frames_data;
const void *ending_mighty_body_frames_data;
const void *ending_mighty_leg_frames_data;
const void *ending_debris_1_path_data;
const void *ending_debris_2_path_data;
const void *ending_debris_3_path_data;
const void *ending_tower_blast_frames_data;
const void *ending_horizon_blast_frames_data;
const void *ending_big_explosion_frames_data;
const void *ending_big_explosion_frames_2_data;
const void *stage_template_spawns_data;
const void *stage_object_templates_data;
const void *stage_template_0_sprite_frame_data;
const void *stage_template_0_sprite_palette_data;
const void *stage_template_0_hitbox_size_data;
const void *stage_template_0_animation_speed_data;
const void *stage_template_0_animation_timer_data;
const void *stage_template_0_animation_frame_data;
const void *stage_template_0_kind_data;
const void *stage_template_0_animation_data;
const void *stage_template_0_handler_data;
const void *stage_template_0_offset_x_data;
const void *stage_template_0_offset_y_data;
const void *stage_template_0_hitbox_height_data;
const void *ring_animation_data;
const void *ring_glint_animation_data;
const void *ring_sparkle_animation_data;
const void *stage_spawns_by_handler_data;
const void *spiked_roller_kinds_data;
const void *spiked_roller_layouts_data;
const void *spiked_roller_part_frames_data;
const void *catapult_launch_delays_data;
const void *object_pair_templates_data;
const void *stage_03_floor_block_kinds_data;
const void *spiked_roller_animation_data;
const void *spiked_roller_frames_data;
const void *spiked_roller_animation_speeds_data;
const void *spiked_roller_event_coords_data;
const void *spiked_roller_events_data;
const void *roller_wall_fragment_count_data;
const void *roller_wall_fragments_data;
const void *spiked_roller_rumble_delays_data;
const void *flame_animation_data;
const void *fireball_animation_data;
const void *fireball_emitter_lists_data;
const void *fireball_types_data;
const void *boulder_animation_data;
const void *door_fragments_data;
const void *door_roller_layout_data;
const void *object_steps_data;
const void *floor_sign_sprites_data;
const void *screen_sign_kinds_data;
const void *object_kinds_data;
const void *cage_bar_animation_data;
const void *bubble_animation_data;
const void *bubble_heights_data;
const void *pacer_end_positions_data;
const void *opening_ground_animation_data;
const void *opening_machine_landed_animation_data;
const void *opening_machine_fly_away_animation_data;
const void *opening_machine_leap_animation_data;
const void *how_to_play_button_hand_animation_data;
const void *how_to_play_button_hand_parts_data;
const void *how_to_play_trackball_animation_data;
const void *how_to_play_button_presses_data;
const void *machine_animation_data;
const void *machine_flame_animation_data;
const void *machine_fire_script_data;
const void *spawns_with_next_handler_data;
const void *fire_vent_list_data;
const void *fire_vent_blast_animation_data;
const void *fire_vent_blast_palettes_data;
const void *scenery_sprite_kinds_data;
const void *eggman_speech_scripts_data;
const void *ram_target_part_list_2_data;
const void *ram_target_part_list_3_data;
const void *scenery_sprite_palettes_data;
const void *ram_target_damage_script_data;
const void *ram_target_animation_data;
const void *ram_target_debris_count_data;
const void *ram_target_debris_data;
const void *ram_target_debris_animations_data;
const void *group_leader_hold_records_data;
const void *collapsing_bridge_plank_animation_data;
const void *burning_boulder_flame_layout_data;
const void *burning_boulder_roll_animation_data;
const void *falling_ember_animation_data;
const void *falling_ember_slope_burst_animation_data;
const void *falling_ember_burst_animation_data;
const void *burning_boulder_records_data;
const void *burning_boulder_roll_rates_data;
const void *seesaw_animation_data;
const void *scene_carrier_records_data;
const void *fire_trench_flame_heights_data;
const void *fire_trench_flame_animation_data;
const void *ember_emitter_end_positions_data;
const void *bridge_fire_script_data;
const void *lava_flow_animation_data;
const void *lava_flow_script_data;
const void *lava_steam_animation_data;
const void *lava_steam_puff_count_data;
const void *lava_steam_puff_offsets_data;
const void *lava_flame_animation_data;
const void *lava_flame_animation_2_data;
const void *fire_wall_animation_data;
const void *icicle_dropper_records_data;
const void *icicle_dropper_scripts_data;
const void *ice_floor_floors_data;
const void *icicle_crack_animation_data;
const void *sand_face_animation_data;
const void *sand_face_fall_animation_data;
const void *sand_stream_frames_data;
const void *sinkhole_animation_data;
const void *rimmed_sinkhole_animation_data;
const void *sinkhole_growth_records_data;
const void *quicksand_palettes_data;
const void *tornado_column_animation_data;
const void *tornado_column_top_frames_data;
const void *tornado_records_data;
const void *quicksand_animation_data;
const void *sink_swirl_effects_data;
const void *fire_front_paths_data;
const void *biting_head_paths_data;
const void *biting_head_frames_data;
const void *biting_head_move_frames_data;
const void *biting_head_bite_steps_data;
const void *biting_head_bite_step_records_data;
const void *biting_head_bounce_data;
const void *brick_animations_data;
const void *brick_wall_bricks_data;
const void *brick_wall_brick_records_data;
const void *brick_wall_dust_data;
const void *brick_wall_dust_records_data;
const void *brick_dust_animation_data;
const void *saw_blade_animation_data;
const void *saw_sparks_animation_data;
const void *rising_saw_paths_data;
const void *saw_shaft_animation_data;
const void *grate_step_cut_animation_data;
const void *grate_step_debris_data;
const void *geyser_animation_data;
const void *geyser_jet_animation_data;
const void *geyser_row_patterns_data;
const void *geyser_fronts_data;
const void *waterfall_animation_data;
const void *river_raft_spawners_data;
const void *river_raft_fall_animation_data;
const void *river_raft_foam_animation_data;
const void *river_raft_fall_palettes_data;
const void *stone_block_positions_data;
const void *geyser_line_starts_data;
const void *geyser_burst_animation_data;
const void *geyser_burst_spray_animation_data;
const void *propeller_machine_animation_data;
const void *propeller_machine_path_data;
const void *barred_gate_animation_data;
const void *scene_anchor_positions_data;
const void *railing_parts_data;
const void *player_block_offsets_data;
const void *distance_to_player_offsets_data;
const void *direction_to_player_offsets_data;
const void *explosion_frames_data;
const void *debris_frames_data;
const void *text_frames_data;
const void *ranking_initial_fields_data;
const void *ranking_letter_sprites_data;
const void *ranking_entry_x_data;
const void *ranking_entry_trackballs_data;
const void *ranking_entry_buttons_data;
const void *ranking_entry_blocks_data;
const void *default_ranking_data;
const void *ranking_portrait_frames_data;
const void *ranking_portrait_palettes_data;
const void *ranking_name_sprites_data;
const void *ranking_stage_sprites_data;
const void *chooser_idle_steps_data;
const void *chooser_portrait_frames_data;
const void *chooser_portrait_palettes_data;
const void *chooser_x_by_player_data;
const void *chooser_trackball_offsets_data;
const void *chooser_button_bits_data;
const void *character_taken_bits_data;
const void *chooser_player_labels_data;
const void *character_name_sprites_data;
const void *join_chooser_portraits_data;
const void *join_chooser_palettes_data;
const void *chooser_voice_sounds_data;
const void *player_select_title_palettes_data;
const void *join_chooser_blocks_data;
const void *wall_spawns_data;
const void *wall_kinds_data;
const void *wall_kind_second_sprites_data;
const void *falling_grate_animation_data;
const void *object_group_spawns_data;
const void *lava_column_animation_data;
const void *lava_rock_glow_palettes_data;
const void *ice_platform_piece_parts_2_data;
const void *stage_record_spawns_data;
const void *stage_object_records_2_data;
const void *rope_plank_frame_data;
const void *rope_plank_palette_data;
const void *rope_plank_animation_data;
const void *rope_plank_animation_2_data;
const void *rope_plank_hitbox_size_data;
const void *rope_bridge_rope_offsets_data;
const void *rope_bridge_rope_1_dy_data;
const void *rope_bridge_rope_2_dx_data;
const void *rope_bridge_rope_2_dy_data;
const void *wide_rope_bridge_rope_offsets_data;
const void *stage_00_rock_count_data;
const void *stage_00_rock_pieces_data;
const void *stage_00_platform_break_animation_data;
const void *stage_00_geyser_animation_data;
const void *stage_00_geyser_column_sprites_data;
const void *rock_debris_animations_data;
const void *stage_00_geyser_speeds_data;
const void *falling_rock_count_data;
const void *falling_rocks_data;
const void *event_0f_messages_data;
const void *stage_06_lightning_strikes_data;
const void *event_1a_first_scroll_mode_data;
const void *event_1a_first_scroll_speed_data;
const void *escape_countdown_digits_data;
const void *window_wipe_default_left_data;
const void *window_wipe_default_top_data;
const void *map_wipe_in_windows_data;
const void *map_wipe_out_windows_data;
const void *map_wipe_next_windows_data;
const void *map_marker_layouts_data;
const void *map_number_badge_sprites_data;
const void *stage_map_markers_data;
const void *stage_map_trails_data;
const void *map_eggman_gesture_frames_data;
const void *stage_map_icons_data;
const void *next_stage_map_icons_data;
const void *stage_map_sounds_1_data;
const void *stage_map_sounds_2_data;
const void *stage_map_sounds_3_data;
const void *title_sonic_rise_heights_data;
const void *title_ray_frames_data;
const void *title_mighty_frames_data;
const void *timed_spawns_data;
const void *title_smoke_puff_frames_data;
const void *stage_ring_bonus_percents_data;
const void *stage_ring_counts_data;
const void *ring_tally_blink_palettes_data;
const void *percent_digit_sprites_data;
const void *ring_tally_character_sounds_data;
const void *ring_tally_backdrop_palettes_data;
const void *ring_tally_digits_data;
const void *ring_tally_portraits_data;
const void *angle_octants_data;
const void *video_register_defaults_data;
const void *attract_sound_mask_data;
const void *sprite_control_init_data;
const void *sprite_buffer_swaps_data;
const void *line_direction_steps_data;
const void *eeprom_defaults_data;
const void *ram_test_patterns_data;
const void *rom_checksums_data;
const void *rom_checksum_ic8_data;
const void *common_start_prompt_texts_data;
const void *start_prompt_texts_data;
const void *common_start_prompt_position_data;
const void *start_prompt_positions_3p_data;
const void *start_prompt_position_p2_data;
const void *start_prompt_position_p3_data;
const void *start_prompt_positions_2p_data;
const void *common_credit_position_data;
const void *credit_positions_3p_data;
const void *credit_position_p2_data;
const void *credit_position_p3_data;
const void *credit_positions_2p_data;
const void *stage_spawns_by_type_data;
const void *sine_table_data;
const void *cosine_table_data;
const void *sine_of_300_data;
const void *cosine_of_300_data;
const void *angle_ratios_data;
const void *ending_eggman_flight_path_data;
const void *fraction_slash_top_rows_data;
const void *fraction_slash_bottom_rows_data;
const void *stage_palettes_data;
const void *stage_floor_blocks_data;
const void *no_floor_block_data;
const void *floor_slopes_data;
const void *floor_slope_factors_data;
const void *floor_slope_direction_tables_data;
const void *floor_types_data;
const void *floor_attribute_slopes_data;
const void *floor_attribute_wall_heights_data;
const void *stage_floor_block_bounds_data;
const void *sonic_standing_animations_data;
const void *mighty_standing_animations_data;
const void *ray_standing_animations_data;
const void *sonic_walking_animations_data;
const void *mighty_walking_animations_data;
const void *ray_walking_animations_data;
const void *sonic_running_animations_data;
const void *mighty_running_animations_data;
const void *ray_running_animations_data;
const void *sonic_running_fast_animations_data;
const void *mighty_running_fast_animations_data;
const void *ray_running_fast_animations_data;
const void *sonic_alternate_run_animations_data;
const void *mighty_alternate_run_animations_data;
const void *ray_alternate_run_animations_data;
const void *sonic_attack_jump_animations_data;
const void *sonic_plain_jump_animations_data;
const void *mighty_attack_jump_animations_data;
const void *mighty_plain_jump_animations_data;
const void *ray_attack_jump_animations_data;
const void *ray_plain_jump_animations_data;
const void *teetering_animations_data;
const void *sonic_near_edge_fall_animation_data;
const void *mighty_near_edge_fall_animation_data;
const void *ray_near_edge_fall_animation_data;
const void *sonic_far_edge_hang_animations_data;
const void *sonic_near_edge_hang_animations_data;
const void *mighty_far_edge_hang_animations_data;
const void *mighty_near_edge_hang_animations_data;
const void *ray_far_edge_hang_animations_data;
const void *ray_near_edge_hang_animations_data;
const void *sonic_climb_animation_data;
const void *sonic_climb_over_animation_data;
const void *sonic_climb_sideways_animation_data;
const void *mighty_climb_animation_data;
const void *mighty_climb_over_animation_data;
const void *mighty_climb_sideways_animation_data;
const void *ray_climb_animation_data;
const void *ray_climb_over_animation_data;
const void *ray_climb_sideways_animation_data;
const void *sonic_skid_animations_data;
const void *mighty_skid_animations_data;
const void *ray_skid_animations_data;
const void *sonic_hurt_animations_data;
const void *mighty_hurt_animations_data;
const void *ray_hurt_animations_data;
const void *sonic_shocked_animations_data;
const void *mighty_shocked_animations_data;
const void *ray_shocked_animations_data;
const void *attack_power_3_effect_animations_data;
const void *attack_power_4_effect_animations_data;
const void *sonic_bounce_records_data;
const void *ray_bounce_records_data;
const void *mighty_bounce_records_data;
const void *sonic_drift_animation_data;
const void *drift_minus_x_start_animation_data;
const void *drift_minus_x_animation_data;
const void *drift_plus_x_start_animation_data;
const void *drift_plus_x_animation_data;
const void *ray_drift_animation_data;
const void *mighty_drift_animation_data;
const void *sonic_geyser_hop_animation_data;
const void *ray_geyser_hop_animation_data;
const void *mighty_geyser_hop_animation_data;
const void *sonic_shrink_away_animation_data;
const void *ray_shrink_away_animation_data;
const void *mighty_shrink_away_animation_data;
const void *sonic_state_1b_animation_data;
const void *ray_state_1b_animation_data;
const void *mighty_state_1b_animation_data;
const void *sonic_opening_run_animation_data;
const void *sonic_opening_voice_animation_data;
const void *ray_opening_run_animation_data;
const void *ray_opening_voice_animation_data;
const void *mighty_opening_run_animation_data;
const void *mighty_opening_voice_animation_data;
const void *sonic_stuck_animation_data;
const void *ray_stuck_animation_data;
const void *mighty_stuck_animation_data;
const void *sonic_stuck_struggle_animations_data;
const void *sonic_stuck_escape_animation_data;
const void *ray_stuck_struggle_animations_data;
const void *ray_stuck_escape_animation_data;
const void *mighty_stuck_struggle_animations_data;
const void *mighty_stuck_escape_animation_data;
const void *stuck_effect_animation_data;
const void *ledge_recover_headings_data;
const void *floor_type_player_states_data;
const void *screen_edge_scroll_carry_flags_data;
const void *skid_dust_animation_data;
const void *player_palette_lists_data;
const void *floor_block_side_codes_data;
const void *heading_speed_factors_data;
const void *screen_edge_push_directions_data;
const void *max_health_by_setting_data;
const void *hud_gauge_positions_3p_data;
const void *hud_gauge_positions_2p_data;
const void *hud_portrait_positions_3p_data;
const void *hud_portrait_positions_2p_data;
const void *hud_portrait_sprites_data;
const void *hud_stage_rings_positions_data;
const void *floor_1_facing_bases_data;
const void *shocked_palettes_data;
const void *fall_sprite_priorities_data;
const void *hop_speeds_by_speed_data;
const void *shrink_away_positions_data;
const void *hud_prompt_positions_3p_data;
const void *hud_prompt_positions_2p_data;
const void *hud_text_positions_3p_data;
const void *hud_text_positions_2p_data;
const void *opening_scene_player_positions_data;
const void *sinking_shadow_animation_data;
const void *player_state_stops_move_data;
const void *stage_player_entries_data;
const void *sonic_floor_8_ride_animation_data;
const void *ray_floor_8_ride_animation_data;
const void *mighty_floor_8_ride_animation_data;
const void *sonic_floor_8_landing_animation_data;
const void *ray_floor_8_landing_animation_data;
const void *mighty_floor_8_landing_animation_data;
const void *hud_continue_positions_3p_data;
const void *hud_continue_positions_2p_data;
const void *hud_game_over_positions_3p_data;
const void *hud_game_over_positions_2p_data;
const void *hud_ring_count_positions_3p_data;
const void *hud_ring_count_positions_2p_data;
const void *stage_goals_data;
const void *stage_goal_exit_paths_data;
const void *sonic_stun_recover_animation_data;
const void *ray_stun_recover_animation_data;
const void *mighty_stun_recover_animation_data;
const void *ray_stunned_animation_data;
const void *tumble_effect_y_offsets_data;
const void *tumble_effect_depth_offsets_data;
const void *blown_away_effect_animation_data;
const void *tumble_effect_animation_data;
const void *sonic_tumble_animations_data;
const void *ray_tumble_animations_data;
const void *mighty_tumble_animations_data;
const void *sonic_knocked_out_animations_data;
const void *ray_knocked_out_animations_data;
const void *mighty_knocked_out_animations_data;
const void *sonic_seesaw_launch_animation_data;
const void *ray_seesaw_launch_animation_data;
const void *mighty_seesaw_launch_animation_data;
const void *sonic_trapped_animation_data;
const void *ray_trapped_animation_data;
const void *mighty_trapped_animation_data;
const void *sonic_trap_struggle_animations_data;
const void *ray_trap_struggle_animations_data;
const void *mighty_trap_struggle_animations_data;
const void *sonic_pit_sinking_animation_data;
const void *ray_pit_sinking_animation_data;
const void *mighty_pit_sinking_animation_data;
const void *pit_sinking_shadow_animation_data;
const void *edge_voice_scroll_ranges_data;
const void *stage_restart_points_data;
const void *player_path_offsets_data;
const void *sound_commands_data;
const void *bookkeeping_defaults_data;
const void *starting_health_by_vitality_data;
const void *test_menu_cursor_positions_data;
const void *game_assignments_cursor_positions_data;
const void *coin_assignments_cursor_positions_data;
const void *coin_manual_cursor_positions_data;
const void *bookkeeping_cursor_positions_data;
const void *backup_clear_cursor_positions_data;
const void *test_cursor_arrow_data;
const void *test_cursor_space_data;
const void *crt_test_color_bars_data;
const void *crt_test_border_lines_data;
const void *cabinet_type_texts_data;
const void *vitality_setting_numbers_data;
const void *credits_to_start_texts_data;
const void *coins_per_credit_texts_data;
const void *bonus_adder_texts_data;
const void *coin_setting_texts_data;
const void *coin_setting_texts_individual_data;
const void *individual_coin_setting_numbers_data;
const void *coin_setting_values_data;
const void *chute_1_credit_cell_positions_data;
const void *chute_2_credit_cell_positions_data;
const void *input_test_bits_3p_data;
const void *input_test_bits_2p_data;
const void *input_test_bits_no_start_3p_data;
const void *input_test_bits_no_start_2p_data;
const void *input_test_on_texts_3p_data;
const void *input_test_on_texts_2p_data;
const void *input_test_on_texts_no_start_3p_data;
const void *input_test_on_texts_no_start_2p_data;
const void *input_test_off_texts_3p_data;
const void *input_test_off_texts_2p_data;
const void *input_test_off_texts_no_start_3p_data;
const void *input_test_off_texts_no_start_2p_data;
const void *input_test_cursor_top_limits_data;
const void *input_test_cursor_bottom_limits_data;
const void *memory_test_good_offsets_data;
const void *memory_test_bad_offsets_data;
const void *small_large_texts_data;
const void *attract_demo_1_inputs_data;
const void *attract_demo_2_inputs_data;

/* the tables the game loads from its assets: their names, addresses and pointers */
const game_table game_tables[] =
{
	{ "system_mode_handlers", 0x000594u, &system_mode_handlers_data },
	{ "attract_sequence", 0x0005B4u, &attract_sequence_data },
	{ "mixer_defaults", 0x0005BCu, &mixer_defaults_data },
	{ "mixer_default_nbg0", 0x0005DEu, &mixer_default_nbg0_data },
	{ "mixer_default_nbg3", 0x0005E4u, &mixer_default_nbg3_data },
	{ "player_objects", 0x002405u, &player_objects_data },
	{ "player_objects_alt", 0x00241Fu, &player_objects_alt_data },
	{ "stage_events", 0x002492u, &stage_events_data },
	{ "stage_link_points", 0x002520u, &stage_link_points_data },
	{ "stage_order", 0x002639u, &stage_order_data },
	{ "stage_select_cleared_values", 0x00265Bu, &stage_select_cleared_values_data },
	{ "stage_start_sounds", 0x002681u, &stage_start_sounds_data },
	{ "stage_layer_blending", 0x002694u, &stage_layer_blending_data },
	{ "stage_name_banners", 0x0026CFu, &stage_name_banners_data },
	{ "cleared_banner_x", 0x0026F5u, &cleared_banner_x_data },
	{ "cleared_banner_y", 0x0026F7u, &cleared_banner_y_data },
	{ "cleared_banner_animation", 0x0026F9u, &cleared_banner_animation_data },
	{ "banner_letter_animation", 0x00279Du, &banner_letter_animation_data },
	{ "banner_sparkle_animation", 0x0027BDu, &banner_sparkle_animation_data },
	{ "floor_4_slow_run_steps", 0x0050AFu, &floor_4_slow_run_steps_data },
	{ "player_effect_animation", 0x009BF7u, &player_effect_animation_data },
	{ "floor_8_idle_animation_sonic", 0x009C05u, &floor_8_idle_animation_sonic_data },
	{ "floor_8_escape_animation_sonic", 0x009C13u, &floor_8_escape_animation_sonic_data },
	{ "floor_8_idle_animation_ray", 0x009C1Du, &floor_8_idle_animation_ray_data },
	{ "floor_8_escape_animation_ray", 0x009C2Bu, &floor_8_escape_animation_ray_data },
	{ "floor_8_idle_animation_mighty", 0x009C35u, &floor_8_idle_animation_mighty_data },
	{ "floor_8_escape_animation_mighty", 0x009C43u, &floor_8_escape_animation_mighty_data },
	{ "flail_animation_sonic", 0x009C4Du, &flail_animation_sonic_data },
	{ "flail_animation_ray", 0x009C6Fu, &flail_animation_ray_data },
	{ "flail_animation_mighty", 0x009C91u, &flail_animation_mighty_data },
	{ "object_climb_animation_sonic", 0x009CB3u, &object_climb_animation_sonic_data },
	{ "object_climb_animation_ray_2", 0x009CC1u, &object_climb_animation_ray_2_data },
	{ "object_climb_animation_ray", 0x009CCFu, &object_climb_animation_ray_data },
	{ "object_climb_animation_mighty", 0x009CDDu, &object_climb_animation_mighty_data },
	{ "hud_name_positions_3p", 0x00CD12u, &hud_name_positions_3p_data },
	{ "hud_name_positions_2p", 0x00CD18u, &hud_name_positions_2p_data },
	{ "hud_gauge_ring_palettes", 0x00CD37u, &hud_gauge_ring_palettes_data },
	{ "hud_gauge_hit_palettes", 0x00CD4Du, &hud_gauge_hit_palettes_data },
	{ "hud_gauge_low_health_palettes", 0x00CD55u, &hud_gauge_low_health_palettes_data },
	{ "hud_portrait_hurt_palettes_sonic", 0x00CD63u, &hud_portrait_hurt_palettes_sonic_data },
	{ "hud_portrait_hurt_palettes_ray", 0x00CD6Bu, &hud_portrait_hurt_palettes_ray_data },
	{ "hud_portrait_hurt_palettes_mighty", 0x00CD73u, &hud_portrait_hurt_palettes_mighty_data },
	{ "hud_portrait_low_health_palettes_sonic", 0x00CD7Bu, &hud_portrait_low_health_palettes_sonic_data },
	{ "hud_portrait_low_health_palettes_ray", 0x00CD89u, &hud_portrait_low_health_palettes_ray_data },
	{ "hud_portrait_low_health_palettes_mighty", 0x00CD97u, &hud_portrait_low_health_palettes_mighty_data },
	{ "sink_depth_limits", 0x00E453u, &sink_depth_limits_data },
	{ "climb_zone_effect_animation", 0x00E459u, &climb_zone_effect_animation_data },
	{ "intro_marker_animation", 0x00E46Du, &intro_marker_animation_data },
	{ "vine_scroll_stop_player_blocks", 0x00F07Bu, &vine_scroll_stop_player_blocks_data },
	{ "spike_panel_frame_sequence", 0x00F46Bu, &spike_panel_frame_sequence_data },
	{ "spike_panel_step_durations", 0x00F474u, &spike_panel_step_durations_data },
	{ "spike_panel_head_offsets", 0x00F486u, &spike_panel_head_offsets_data },
	{ "spike_panel_head_sprites", 0x00F49Eu, &spike_panel_head_sprites_data },
	{ "spike_panel_part_1_offsets", 0x00F4DAu, &spike_panel_part_1_offsets_data },
	{ "spike_panel_part_1_sprite_flags", 0x00F4FEu, &spike_panel_part_1_sprite_flags_data },
	{ "spike_panel_part_1_sprites", 0x00F50Au, &spike_panel_part_1_sprites_data },
	{ "spike_panel_part_2_offsets", 0x00F516u, &spike_panel_part_2_offsets_data },
	{ "spike_panel_part_2_sprites", 0x00F52Eu, &spike_panel_part_2_sprites_data },
	{ "electric_pole_rise_frames", 0x00F736u, &electric_pole_rise_frames_data },
	{ "electric_pole_sprites", 0x00F741u, &electric_pole_sprites_data },
	{ "electric_pole_front_spark_sprites", 0x00F751u, &electric_pole_front_spark_sprites_data },
	{ "electric_pole_side_spark_sprites", 0x00F75Fu, &electric_pole_side_spark_sprites_data },
	{ "electric_pole_side_spark_offsets_x", 0x00F779u, &electric_pole_side_spark_offsets_x_data },
	{ "metal_wall_part_tables", 0x00FB08u, &metal_wall_part_tables_data },
	{ "metal_wall_sprites", 0x00FB20u, &metal_wall_sprites_data },
	{ "metal_wall_dust_sprites", 0x00FBC0u, &metal_wall_dust_sprites_data },
	{ "metal_wall_damage_frames", 0x00FBE0u, &metal_wall_damage_frames_data },
	{ "flame_machine_capsule_sprites", 0x01002Bu, &flame_machine_capsule_sprites_data },
	{ "flame_machine_hit_palettes", 0x010045u, &flame_machine_hit_palettes_data },
	{ "flame_machine_rod_sprites", 0x010196u, &flame_machine_rod_sprites_data },
	{ "flame_machine_back_wall_offsets", 0x0101A0u, &flame_machine_back_wall_offsets_data },
	{ "flame_machine_back_wall_frames", 0x0101B8u, &flame_machine_back_wall_frames_data },
	{ "flame_machine_arm_sprites", 0x010351u, &flame_machine_arm_sprites_data },
	{ "flame_machine_arm_part_sprites", 0x01036Bu, &flame_machine_arm_part_sprites_data },
	{ "flame_machine_arm_frames", 0x010385u, &flame_machine_arm_frames_data },
	{ "flame_machine_arm_sway_offsets", 0x01039Eu, &flame_machine_arm_sway_offsets_data },
	{ "flame_machine_cannon_hit_palettes", 0x01042Du, &flame_machine_cannon_hit_palettes_data },
	{ "flame_machine_flame_offsets", 0x010575u, &flame_machine_flame_offsets_data },
	{ "flame_machine_flame_frames", 0x01057Du, &flame_machine_flame_frames_data },
	{ "flame_machine_flame_sprites", 0x0105F4u, &flame_machine_flame_sprites_data },
	{ "flame_machine_flame_shadow_sprites", 0x01060Au, &flame_machine_flame_shadow_sprites_data },
	{ "flame_machine_flame_directions", 0x010610u, &flame_machine_flame_directions_data },
	{ "spiked_disc_sprites", 0x0107AFu, &spiked_disc_sprites_data },
	{ "spiked_disc_hold_offsets", 0x0107B7u, &spiked_disc_hold_offsets_data },
	{ "treadmill_belt_sprites", 0x010B84u, &treadmill_belt_sprites_data },
	{ "treadmill_lift_forces", 0x010B94u, &treadmill_lift_forces_data },
	{ "treadmill_player_blocks", 0x010BD0u, &treadmill_player_blocks_data },
	{ "treadmill_roller_sprites", 0x010C43u, &treadmill_roller_sprites_data },
	{ "treadmill_roller_part_sprites", 0x010C4Bu, &treadmill_roller_part_sprites_data },
	{ "flame_jet_nozzle_sprites", 0x010FDAu, &flame_jet_nozzle_sprites_data },
	{ "flame_jet_flame_sprites", 0x0111A5u, &flame_jet_flame_sprites_data },
	{ "push_crate_break_sprites", 0x0113F9u, &push_crate_break_sprites_data },
	{ "push_crate_push_angles", 0x0113FFu, &push_crate_push_angles_data },
	{ "ice_launcher_sprites", 0x011E18u, &ice_launcher_sprites_data },
	{ "ice_launcher_frame_durations", 0x011E34u, &ice_launcher_frame_durations_data },
	{ "ice_cube_speeds", 0x011E3Eu, &ice_cube_speeds_data },
	{ "ice_launcher_frames", 0x011E48u, &ice_launcher_frames_data },
	{ "ice_launcher_hitbox_sizes", 0x011E57u, &ice_launcher_hitbox_sizes_data },
	{ "ice_launcher_hitbox_offsets", 0x011E8Fu, &ice_launcher_hitbox_offsets_data },
	{ "wall_pad_frames", 0x01205Bu, &wall_pad_frames_data },
	{ "wall_pad_sprites", 0x012066u, &wall_pad_sprites_data },
	{ "wall_pad_frame_durations", 0x012070u, &wall_pad_frame_durations_data },
	{ "whirlwind_sprites", 0x0122F1u, &whirlwind_sprites_data },
	{ "whirlwind_vanish_sprites", 0x0122F9u, &whirlwind_vanish_sprites_data },
	{ "centipede_head_frames", 0x012726u, &centipede_head_frames_data },
	{ "sand_puff_frames", 0x012736u, &sand_puff_frames_data },
	{ "centipede_tail_frames", 0x01273Cu, &centipede_tail_frames_data },
	{ "crawler_head_frames", 0x012AD0u, &crawler_head_frames_data },
	{ "crawler_tail_frames", 0x012AD4u, &crawler_tail_frames_data },
	{ "crawler_walk_steps", 0x012AD8u, &crawler_walk_steps_data },
	{ "crawler_segment_frames", 0x012AE4u, &crawler_segment_frames_data },
	{ "crawler_collision_boxes", 0x012AF4u, &crawler_collision_boxes_data },
	{ "crawler_segment_offsets", 0x012B00u, &crawler_segment_offsets_data },
	{ "crawler_tail_offsets", 0x012B14u, &crawler_tail_offsets_data },
	{ "crawler_head_offsets", 0x012B1Cu, &crawler_head_offsets_data },
	{ "eggman_booth_frames", 0x012C35u, &eggman_booth_frames_data },
	{ "eggman_booth_frame_durations", 0x012C53u, &eggman_booth_frame_durations_data },
	{ "eggman_booth_steps", 0x012C62u, &eggman_booth_steps_data },
	{ "wall_piece_frames", 0x012CFCu, &wall_piece_frames_data },
	{ "wall_piece_boxes", 0x012D08u, &wall_piece_boxes_data },
	{ "shaking_block_frames", 0x012E3Cu, &shaking_block_frames_data },
	{ "shaking_block_boxes", 0x012E48u, &shaking_block_boxes_data },
	{ "sand_rock_crumble_frames", 0x012F9Du, &sand_rock_crumble_frames_data },
	{ "snow_mound_burst_frames", 0x0131E9u, &snow_mound_burst_frames_data },
	{ "rock_wall_break_frames", 0x0133AFu, &rock_wall_break_frames_data },
	{ "rock_wall_sparkle_frames", 0x0133CBu, &rock_wall_sparkle_frames_data },
	{ "rock_wall_glint_steps", 0x0133FFu, &rock_wall_glint_steps_data },
	{ "rock_wall_glint_frames", 0x013413u, &rock_wall_glint_frames_data },
	{ "eggman_teleport_steps", 0x0134E5u, &eggman_teleport_steps_data },
	{ "eggman_teleport_frames", 0x013541u, &eggman_teleport_frames_data },
	{ "eggman_teleport_durations", 0x013581u, &eggman_teleport_durations_data },
	{ "sand_arch_spray_frames", 0x0138BDu, &sand_arch_spray_frames_data },
	{ "fence_post_offsets", 0x013A65u, &fence_post_offsets_data },
	{ "fence_post_boxes", 0x013A75u, &fence_post_boxes_data },
	{ "fence_post_box_offsets", 0x013A85u, &fence_post_box_offsets_data },
	{ "fence_arc_flags", 0x013A8Du, &fence_arc_flags_data },
	{ "fence_arc_offsets", 0x013A95u, &fence_arc_offsets_data },
	{ "fence_arc_frames", 0x013AA5u, &fence_arc_frames_data },
	{ "mine_bubble_frames", 0x013B3Fu, &mine_bubble_frames_data },
	{ "mine_bubble_frames_2", 0x013B67u, &mine_bubble_frames_2_data },
	{ "mine_sink_steps", 0x013EC7u, &mine_sink_steps_data },
	{ "mine_frames", 0x013ECFu, &mine_frames_data },
	{ "underwater_explosion_frames", 0x013ED9u, &underwater_explosion_frames_data },
	{ "underwater_explosion_durations", 0x013F05u, &underwater_explosion_durations_data },
	{ "mine_flash_steps", 0x013F1Bu, &mine_flash_steps_data },
	{ "mine_flash_palettes", 0x013F27u, &mine_flash_palettes_data },
	{ "mine_splash_frames", 0x013FF8u, &mine_splash_frames_data },
	{ "mine_splash_spray_frames", 0x01402Cu, &mine_splash_spray_frames_data },
	{ "eggman_talk_steps", 0x014255u, &eggman_talk_steps_data },
	{ "eggman_press_durations", 0x01425Fu, &eggman_press_durations_data },
	{ "eggman_talk_frames", 0x01426Du, &eggman_talk_frames_data },
	{ "eggman_press_frames", 0x014273u, &eggman_press_frames_data },
	{ "eggman_run_frames", 0x014281u, &eggman_run_frames_data },
	{ "eggman_scene_texts", 0x014291u, &eggman_scene_texts_data },
	{ "eggman_scene_text_durations", 0x014294u, &eggman_scene_text_durations_data },
	{ "eggman_scene_sounds", 0x01429Au, &eggman_scene_sounds_data },
	{ "button_box_steps", 0x014345u, &button_box_steps_data },
	{ "button_box_durations", 0x014368u, &button_box_durations_data },
	{ "button_box_frames", 0x0143AEu, &button_box_frames_data },
	{ "lid_trap_close_steps", 0x014647u, &lid_trap_close_steps_data },
	{ "lid_trap_lid_frames", 0x01464Bu, &lid_trap_lid_frames_data },
	{ "turtle_swim_frames", 0x014917u, &turtle_swim_frames_data },
	{ "turtle_head_steps", 0x014937u, &turtle_head_steps_data },
	{ "turtle_head_frames", 0x014947u, &turtle_head_frames_data },
	{ "turtle_swim_speeds", 0x014951u, &turtle_swim_speeds_data },
	{ "eel_head_frames", 0x014FB8u, &eel_head_frames_data },
	{ "eel_head_retract_frames", 0x014FBEu, &eel_head_retract_frames_data },
	{ "eel_head_extend_frames", 0x014FC6u, &eel_head_extend_frames_data },
	{ "eel_part_frames", 0x014FCCu, &eel_part_frames_data },
	{ "eel_part_steps", 0x01500Au, &eel_part_steps_data },
	{ "eel_part_frames_2", 0x015022u, &eel_part_frames_2_data },
	{ "breakable_panel_break_frames", 0x015180u, &breakable_panel_break_frames_data },
	{ "breakable_panel_glow_steps", 0x0151A2u, &breakable_panel_glow_steps_data },
	{ "breakable_panel_glow_palettes", 0x0151BFu, &breakable_panel_glow_palettes_data },
	{ "white_puff_frames", 0x015239u, &white_puff_frames_data },
	{ "checker_pad_frames", 0x0152A0u, &checker_pad_frames_data },
	{ "static_triangle_frames", 0x01533Bu, &static_triangle_frames_data },
	{ "eel_den_collapse_frames", 0x015814u, &eel_den_collapse_frames_data },
	{ "stage_block_map_widths", 0x017C49u, &stage_block_map_widths_data },
	{ "stage_block_maps", 0x017C5Cu, &stage_block_maps_data },
	{ "stage_section_directions_x", 0x01884Au, &stage_section_directions_x_data },
	{ "stage_section_directions_y", 0x018870u, &stage_section_directions_y_data },
	{ "stage_section_limits_x", 0x018DFAu, &stage_section_limits_x_data },
	{ "stage_section_limits_y", 0x018E20u, &stage_section_limits_y_data },
	{ "stage_section_ends", 0x0193E0u, &stage_section_ends_data },
	{ "stage_scroll_ends", 0x0196ECu, &stage_scroll_ends_data },
	{ "stage_initial_tile_sets", 0x019712u, &stage_initial_tile_sets_data },
	{ "stage_camera_origins_x", 0x01975Au, &stage_camera_origins_x_data },
	{ "stage_camera_origins_y", 0x019780u, &stage_camera_origins_y_data },
	{ "stage_view_offsets_x", 0x0197A6u, &stage_view_offsets_x_data },
	{ "stage_view_offsets_y", 0x0197CCu, &stage_view_offsets_y_data },
	{ "stage_scroll_modes", 0x0197F2u, &stage_scroll_modes_data },
	{ "stage_fast_scroll_ranges", 0x01A128u, &stage_fast_scroll_ranges_data },
	{ "stage_section_speeds", 0x01A162u, &stage_section_speeds_data },
	{ "stage_section_follow_speeds", 0x01A565u, &stage_section_follow_speeds_data },
	{ "stage_section_unused", 0x01A667u, &stage_section_unused_data },
	{ "stage_tile_sets", 0x01A695u, &stage_tile_sets_data },
	{ "scroll_skip_value_lists", 0x01AD04u, &scroll_skip_value_lists_data },
	{ "scroll_skip_last_points", 0x01AD10u, &scroll_skip_last_points_data },
	{ "stage_palette_sets", 0x01B174u, &stage_palette_sets_data },
	{ "stage_tile_bank_bits", 0x01B1C0u, &stage_tile_bank_bits_data },
	{ "stage_layer_priorities", 0x01B231u, &stage_layer_priorities_data },
	{ "stage_layer_disables", 0x01B27Du, &stage_layer_disables_data },
	{ "stage_rowscroll_settings", 0x01B290u, &stage_rowscroll_settings_data },
	{ "stage_nbg3_widths", 0x01BADAu, &stage_nbg3_widths_data },
	{ "stage_nbg3_block_maps", 0x01BAEDu, &stage_nbg3_block_maps_data },
	{ "timed_spawns_2", 0x01C49Cu, &timed_spawns_2_data },
	{ "ending_tower_frames", 0x01C4F8u, &ending_tower_frames_data },
	{ "ending_dust_cloud_frames", 0x01C636u, &ending_dust_cloud_frames_data },
	{ "ending_road_frames", 0x01C825u, &ending_road_frames_data },
	{ "ending_music_cues", 0x01C9CAu, &ending_music_cues_data },
	{ "credits_team_logo_parts", 0x01CC3Du, &credits_team_logo_parts_data },
	{ "credits_director_parts", 0x01CD01u, &credits_director_parts_data },
	{ "credits_program_parts", 0x01CDEFu, &credits_program_parts_data },
	{ "credits_design_parts", 0x01CEFEu, &credits_design_parts_data },
	{ "credits_sound_parts", 0x01D004u, &credits_sound_parts_data },
	{ "credits_voice_actor_parts", 0x01D113u, &credits_voice_actor_parts_data },
	{ "credits_special_thanks_parts", 0x01D25Du, &credits_special_thanks_parts_data },
	{ "ending_portrait_frames", 0x01D2E4u, &ending_portrait_frames_data },
	{ "ending_name_plate_frames", 0x01D2F4u, &ending_name_plate_frames_data },
	{ "ending_portrait_palettes", 0x01D308u, &ending_portrait_palettes_data },
	{ "ending_portrait_backdrop_palettes", 0x01D318u, &ending_portrait_backdrop_palettes_data },
	{ "timed_spawns_3", 0x01D372u, &timed_spawns_3_data },
	{ "ending_eggman_turn_frames", 0x01D957u, &ending_eggman_turn_frames_data },
	{ "ending_sonic_run_frames", 0x01E006u, &ending_sonic_run_frames_data },
	{ "ending_ray_run_frames", 0x01E020u, &ending_ray_run_frames_data },
	{ "ending_mighty_run_frames", 0x01E03Au, &ending_mighty_run_frames_data },
	{ "ending_sonic_body_frames", 0x01E054u, &ending_sonic_body_frames_data },
	{ "ending_sonic_leg_frames", 0x01E058u, &ending_sonic_leg_frames_data },
	{ "ending_ray_body_frames", 0x01E060u, &ending_ray_body_frames_data },
	{ "ending_ray_leg_frames", 0x01E064u, &ending_ray_leg_frames_data },
	{ "ending_mighty_body_frames", 0x01E06Cu, &ending_mighty_body_frames_data },
	{ "ending_mighty_leg_frames", 0x01E070u, &ending_mighty_leg_frames_data },
	{ "ending_debris_1_path", 0x01E078u, &ending_debris_1_path_data },
	{ "ending_debris_2_path", 0x01E10Eu, &ending_debris_2_path_data },
	{ "ending_debris_3_path", 0x01E194u, &ending_debris_3_path_data },
	{ "ending_tower_blast_frames", 0x01E22Au, &ending_tower_blast_frames_data },
	{ "ending_horizon_blast_frames", 0x01E254u, &ending_horizon_blast_frames_data },
	{ "ending_big_explosion_frames", 0x01E282u, &ending_big_explosion_frames_data },
	{ "ending_big_explosion_frames_2", 0x01E300u, &ending_big_explosion_frames_2_data },
	{ "stage_template_spawns", 0x01F206u, &stage_template_spawns_data },
	{ "stage_object_templates", 0x01F4D2u, &stage_object_templates_data },
	{ "stage_template_0_sprite_frame", 0x01F4D4u, &stage_template_0_sprite_frame_data },
	{ "stage_template_0_sprite_palette", 0x01F4D6u, &stage_template_0_sprite_palette_data },
	{ "stage_template_0_hitbox_size", 0x01F4D8u, &stage_template_0_hitbox_size_data },
	{ "stage_template_0_animation_speed", 0x01F4DCu, &stage_template_0_animation_speed_data },
	{ "stage_template_0_animation_timer", 0x01F4DDu, &stage_template_0_animation_timer_data },
	{ "stage_template_0_animation_frame", 0x01F4DEu, &stage_template_0_animation_frame_data },
	{ "stage_template_0_kind", 0x01F4DFu, &stage_template_0_kind_data },
	{ "stage_template_0_animation", 0x01F4E0u, &stage_template_0_animation_data },
	{ "stage_template_0_handler", 0x01F4E4u, &stage_template_0_handler_data },
	{ "stage_template_0_offset_x", 0x01F4E8u, &stage_template_0_offset_x_data },
	{ "stage_template_0_offset_y", 0x01F4E9u, &stage_template_0_offset_y_data },
	{ "stage_template_0_hitbox_height", 0x01F4EAu, &stage_template_0_hitbox_height_data },
	{ "ring_animation", 0x01F56Eu, &ring_animation_data },
	{ "ring_glint_animation", 0x01F5ACu, &ring_glint_animation_data },
	{ "ring_sparkle_animation", 0x01F5CEu, &ring_sparkle_animation_data },
	{ "stage_spawns_by_handler", 0x081224u, &stage_spawns_by_handler_data },
	{ "spiked_roller_kinds", 0x082066u, &spiked_roller_kinds_data },
	{ "spiked_roller_layouts", 0x08219Cu, &spiked_roller_layouts_data },
	{ "spiked_roller_part_frames", 0x0821DCu, &spiked_roller_part_frames_data },
	{ "catapult_launch_delays", 0x08224Au, &catapult_launch_delays_data },
	{ "object_pair_templates", 0x082250u, &object_pair_templates_data },
	{ "stage_03_floor_block_kinds", 0x082284u, &stage_03_floor_block_kinds_data },
	{ "spiked_roller_animation", 0x0822D0u, &spiked_roller_animation_data },
	{ "spiked_roller_frames", 0x0822D2u, &spiked_roller_frames_data },
	{ "spiked_roller_animation_speeds", 0x0822E4u, &spiked_roller_animation_speeds_data },
	{ "spiked_roller_event_coords", 0x082302u, &spiked_roller_event_coords_data },
	{ "spiked_roller_events", 0x082306u, &spiked_roller_events_data },
	{ "roller_wall_fragment_count", 0x08234Cu, &roller_wall_fragment_count_data },
	{ "roller_wall_fragments", 0x08234Eu, &roller_wall_fragments_data },
	{ "spiked_roller_rumble_delays", 0x082396u, &spiked_roller_rumble_delays_data },
	{ "flame_animation", 0x083119u, &flame_animation_data },
	{ "fireball_animation", 0x083123u, &fireball_animation_data },
	{ "fireball_emitter_lists", 0x083185u, &fireball_emitter_lists_data },
	{ "fireball_types", 0x0832B9u, &fireball_types_data },
	{ "boulder_animation", 0x083335u, &boulder_animation_data },
	{ "door_fragments", 0x08334Fu, &door_fragments_data },
	{ "door_roller_layout", 0x0833EFu, &door_roller_layout_data },
	{ "object_steps", 0x08340Du, &object_steps_data },
	{ "floor_sign_sprites", 0x084FA7u, &floor_sign_sprites_data },
	{ "screen_sign_kinds", 0x084FA9u, &screen_sign_kinds_data },
	{ "object_kinds", 0x084FB5u, &object_kinds_data },
	{ "cage_bar_animation", 0x085171u, &cage_bar_animation_data },
	{ "bubble_animation", 0x085179u, &bubble_animation_data },
	{ "bubble_heights", 0x08518Du, &bubble_heights_data },
	{ "pacer_end_positions", 0x08519Bu, &pacer_end_positions_data },
	{ "opening_ground_animation", 0x0851A3u, &opening_ground_animation_data },
	{ "opening_machine_landed_animation", 0x0851AFu, &opening_machine_landed_animation_data },
	{ "opening_machine_fly_away_animation", 0x0851F9u, &opening_machine_fly_away_animation_data },
	{ "opening_machine_leap_animation", 0x085243u, &opening_machine_leap_animation_data },
	{ "how_to_play_button_hand_animation", 0x08526Du, &how_to_play_button_hand_animation_data },
	{ "how_to_play_button_hand_parts", 0x085277u, &how_to_play_button_hand_parts_data },
	{ "how_to_play_trackball_animation", 0x0852ADu, &how_to_play_trackball_animation_data },
	{ "how_to_play_button_presses", 0x0852B7u, &how_to_play_button_presses_data },
	{ "machine_animation", 0x0852D1u, &machine_animation_data },
	{ "machine_flame_animation", 0x0852DFu, &machine_flame_animation_data },
	{ "machine_fire_script", 0x0852E9u, &machine_fire_script_data },
	{ "spawns_with_next_handler", 0x08530Du, &spawns_with_next_handler_data },
	{ "fire_vent_list", 0x085C33u, &fire_vent_list_data },
	{ "fire_vent_blast_animation", 0x085CB5u, &fire_vent_blast_animation_data },
	{ "fire_vent_blast_palettes", 0x085CF7u, &fire_vent_blast_palettes_data },
	{ "scenery_sprite_kinds", 0x085D1Fu, &scenery_sprite_kinds_data },
	{ "eggman_speech_scripts", 0x085DE3u, &eggman_speech_scripts_data },
	{ "ram_target_part_list_2", 0x085E53u, &ram_target_part_list_2_data },
	{ "ram_target_part_list_3", 0x085E65u, &ram_target_part_list_3_data },
	{ "scenery_sprite_palettes", 0x085E7Fu, &scenery_sprite_palettes_data },
	{ "ram_target_damage_script", 0x085E8Du, &ram_target_damage_script_data },
	{ "ram_target_animation", 0x085E9Fu, &ram_target_animation_data },
	{ "ram_target_debris_count", 0x085ED3u, &ram_target_debris_count_data },
	{ "ram_target_debris", 0x085ED5u, &ram_target_debris_data },
	{ "ram_target_debris_animations", 0x085F05u, &ram_target_debris_animations_data },
	{ "group_leader_hold_records", 0x085F4Du, &group_leader_hold_records_data },
	{ "collapsing_bridge_plank_animation", 0x087A91u, &collapsing_bridge_plank_animation_data },
	{ "burning_boulder_flame_layout", 0x087AA3u, &burning_boulder_flame_layout_data },
	{ "burning_boulder_roll_animation", 0x087B03u, &burning_boulder_roll_animation_data },
	{ "falling_ember_animation", 0x087B21u, &falling_ember_animation_data },
	{ "falling_ember_slope_burst_animation", 0x087B35u, &falling_ember_slope_burst_animation_data },
	{ "falling_ember_burst_animation", 0x087B4Bu, &falling_ember_burst_animation_data },
	{ "burning_boulder_records", 0x087B61u, &burning_boulder_records_data },
	{ "burning_boulder_roll_rates", 0x087B79u, &burning_boulder_roll_rates_data },
	{ "seesaw_animation", 0x087BC5u, &seesaw_animation_data },
	{ "scene_carrier_records", 0x087BD9u, &scene_carrier_records_data },
	{ "fire_trench_flame_heights", 0x087C43u, &fire_trench_flame_heights_data },
	{ "fire_trench_flame_animation", 0x087C89u, &fire_trench_flame_animation_data },
	{ "ember_emitter_end_positions", 0x087CD1u, &ember_emitter_end_positions_data },
	{ "bridge_fire_script", 0x087CD9u, &bridge_fire_script_data },
	{ "lava_flow_animation", 0x087D05u, &lava_flow_animation_data },
	{ "lava_flow_script", 0x087D21u, &lava_flow_script_data },
	{ "lava_steam_animation", 0x087D41u, &lava_steam_animation_data },
	{ "lava_steam_puff_count", 0x087D4Fu, &lava_steam_puff_count_data },
	{ "lava_steam_puff_offsets", 0x087D51u, &lava_steam_puff_offsets_data },
	{ "lava_flame_animation", 0x087D61u, &lava_flame_animation_data },
	{ "lava_flame_animation_2", 0x087D6Fu, &lava_flame_animation_2_data },
	{ "fire_wall_animation", 0x087D7Du, &fire_wall_animation_data },
	{ "icicle_dropper_records", 0x088F35u, &icicle_dropper_records_data },
	{ "icicle_dropper_scripts", 0x088FC1u, &icicle_dropper_scripts_data },
	{ "ice_floor_floors", 0x0890B9u, &ice_floor_floors_data },
	{ "icicle_crack_animation", 0x0890C1u, &icicle_crack_animation_data },
	{ "sand_face_animation", 0x08A5FCu, &sand_face_animation_data },
	{ "sand_face_fall_animation", 0x08A606u, &sand_face_fall_animation_data },
	{ "sand_stream_frames", 0x08A612u, &sand_stream_frames_data },
	{ "sinkhole_animation", 0x08A65Eu, &sinkhole_animation_data },
	{ "rimmed_sinkhole_animation", 0x08A666u, &rimmed_sinkhole_animation_data },
	{ "sinkhole_growth_records", 0x08A66Eu, &sinkhole_growth_records_data },
	{ "quicksand_palettes", 0x08A686u, &quicksand_palettes_data },
	{ "tornado_column_animation", 0x08A6A4u, &tornado_column_animation_data },
	{ "tornado_column_top_frames", 0x08A6B4u, &tornado_column_top_frames_data },
	{ "tornado_records", 0x08A6C0u, &tornado_records_data },
	{ "quicksand_animation", 0x08A7DCu, &quicksand_animation_data },
	{ "sink_swirl_effects", 0x08A80Eu, &sink_swirl_effects_data },
	{ "fire_front_paths", 0x08BDA1u, &fire_front_paths_data },
	{ "biting_head_paths", 0x08BE25u, &biting_head_paths_data },
	{ "biting_head_frames", 0x08BE5Fu, &biting_head_frames_data },
	{ "biting_head_move_frames", 0x08BE61u, &biting_head_move_frames_data },
	{ "biting_head_bite_steps", 0x08BE69u, &biting_head_bite_steps_data },
	{ "biting_head_bite_step_records", 0x08BE6Bu, &biting_head_bite_step_records_data },
	{ "biting_head_bounce", 0x08BEB5u, &biting_head_bounce_data },
	{ "brick_animations", 0x08BED5u, &brick_animations_data },
	{ "brick_wall_bricks", 0x08BF01u, &brick_wall_bricks_data },
	{ "brick_wall_brick_records", 0x08BF03u, &brick_wall_brick_records_data },
	{ "brick_wall_dust", 0x08BFABu, &brick_wall_dust_data },
	{ "brick_wall_dust_records", 0x08BFADu, &brick_wall_dust_records_data },
	{ "brick_dust_animation", 0x08BFD5u, &brick_dust_animation_data },
	{ "saw_blade_animation", 0x08BFE9u, &saw_blade_animation_data },
	{ "saw_sparks_animation", 0x08BFF3u, &saw_sparks_animation_data },
	{ "rising_saw_paths", 0x08C001u, &rising_saw_paths_data },
	{ "saw_shaft_animation", 0x08C0CDu, &saw_shaft_animation_data },
	{ "grate_step_cut_animation", 0x08C0DDu, &grate_step_cut_animation_data },
	{ "grate_step_debris", 0x08C0E9u, &grate_step_debris_data },
	{ "geyser_animation", 0x08D81Eu, &geyser_animation_data },
	{ "geyser_jet_animation", 0x08D854u, &geyser_jet_animation_data },
	{ "geyser_row_patterns", 0x08D862u, &geyser_row_patterns_data },
	{ "geyser_fronts", 0x08D89Au, &geyser_fronts_data },
	{ "waterfall_animation", 0x08D998u, &waterfall_animation_data },
	{ "river_raft_spawners", 0x08D9AAu, &river_raft_spawners_data },
	{ "river_raft_fall_animation", 0x08DAC6u, &river_raft_fall_animation_data },
	{ "river_raft_foam_animation", 0x08DAD2u, &river_raft_foam_animation_data },
	{ "river_raft_fall_palettes", 0x08DAE6u, &river_raft_fall_palettes_data },
	{ "stone_block_positions", 0x08DAF0u, &stone_block_positions_data },
	{ "geyser_line_starts", 0x08DB10u, &geyser_line_starts_data },
	{ "geyser_burst_animation", 0x08DB50u, &geyser_burst_animation_data },
	{ "geyser_burst_spray_animation", 0x08DB62u, &geyser_burst_spray_animation_data },
	{ "propeller_machine_animation", 0x08DBC6u, &propeller_machine_animation_data },
	{ "propeller_machine_path", 0x08DBD8u, &propeller_machine_path_data },
	{ "barred_gate_animation", 0x08DC10u, &barred_gate_animation_data },
	{ "scene_anchor_positions", 0x08DC1Cu, &scene_anchor_positions_data },
	{ "railing_parts", 0x08DC24u, &railing_parts_data },
	{ "player_block_offsets", 0x08E2D5u, &player_block_offsets_data },
	{ "distance_to_player_offsets", 0x08E2E1u, &distance_to_player_offsets_data },
	{ "direction_to_player_offsets", 0x08E2E7u, &direction_to_player_offsets_data },
	{ "explosion_frames", 0x08E4D2u, &explosion_frames_data },
	{ "debris_frames", 0x08E87Eu, &debris_frames_data },
	{ "text_frames", 0x08E9C9u, &text_frames_data },
	{ "ranking_initial_fields", 0x08EF7Fu, &ranking_initial_fields_data },
	{ "ranking_letter_sprites", 0x08EF85u, &ranking_letter_sprites_data },
	{ "ranking_entry_x", 0x08EFDDu, &ranking_entry_x_data },
	{ "ranking_entry_trackballs", 0x08EFE9u, &ranking_entry_trackballs_data },
	{ "ranking_entry_buttons", 0x08EFF5u, &ranking_entry_buttons_data },
	{ "ranking_entry_blocks", 0x08F0CFu, &ranking_entry_blocks_data },
	{ "default_ranking", 0x08F1B5u, &default_ranking_data },
	{ "ranking_portrait_frames", 0x08F876u, &ranking_portrait_frames_data },
	{ "ranking_portrait_palettes", 0x08F972u, &ranking_portrait_palettes_data },
	{ "ranking_name_sprites", 0x08F978u, &ranking_name_sprites_data },
	{ "ranking_stage_sprites", 0x08F984u, &ranking_stage_sprites_data },
	{ "chooser_idle_steps", 0x09031Du, &chooser_idle_steps_data },
	{ "chooser_portrait_frames", 0x090321u, &chooser_portrait_frames_data },
	{ "chooser_portrait_palettes", 0x090339u, &chooser_portrait_palettes_data },
	{ "chooser_x_by_player", 0x09033Fu, &chooser_x_by_player_data },
	{ "chooser_trackball_offsets", 0x09034Bu, &chooser_trackball_offsets_data },
	{ "chooser_button_bits", 0x090351u, &chooser_button_bits_data },
	{ "character_taken_bits", 0x090354u, &character_taken_bits_data },
	{ "chooser_player_labels", 0x090357u, &chooser_player_labels_data },
	{ "character_name_sprites", 0x09035Du, &character_name_sprites_data },
	{ "join_chooser_portraits", 0x090363u, &join_chooser_portraits_data },
	{ "join_chooser_palettes", 0x090369u, &join_chooser_palettes_data },
	{ "chooser_voice_sounds", 0x09036Fu, &chooser_voice_sounds_data },
	{ "player_select_title_palettes", 0x09037Bu, &player_select_title_palettes_data },
	{ "join_chooser_blocks", 0x090395u, &join_chooser_blocks_data },
	{ "wall_spawns", 0x0903A2u, &wall_spawns_data },
	{ "wall_kinds", 0x090A72u, &wall_kinds_data },
	{ "wall_kind_second_sprites", 0x090A84u, &wall_kind_second_sprites_data },
	{ "falling_grate_animation", 0x0920EDu, &falling_grate_animation_data },
	{ "object_group_spawns", 0x0920F9u, &object_group_spawns_data },
	{ "lava_column_animation", 0x09350Bu, &lava_column_animation_data },
	{ "lava_rock_glow_palettes", 0x093527u, &lava_rock_glow_palettes_data },
	{ "ice_platform_piece_parts_2", 0x09356Bu, &ice_platform_piece_parts_2_data },
	{ "stage_record_spawns", 0x093EC9u, &stage_record_spawns_data },
	{ "stage_object_records_2", 0x093F59u, &stage_object_records_2_data },
	{ "rope_plank_frame", 0x093F5Bu, &rope_plank_frame_data },
	{ "rope_plank_palette", 0x093F5Du, &rope_plank_palette_data },
	{ "rope_plank_animation", 0x093F63u, &rope_plank_animation_data },
	{ "rope_plank_animation_2", 0x093F67u, &rope_plank_animation_2_data },
	{ "rope_plank_hitbox_size", 0x093F6Bu, &rope_plank_hitbox_size_data },
	{ "rope_bridge_rope_offsets", 0x094001u, &rope_bridge_rope_offsets_data },
	{ "rope_bridge_rope_1_dy", 0x094003u, &rope_bridge_rope_1_dy_data },
	{ "rope_bridge_rope_2_dx", 0x094005u, &rope_bridge_rope_2_dx_data },
	{ "rope_bridge_rope_2_dy", 0x094007u, &rope_bridge_rope_2_dy_data },
	{ "wide_rope_bridge_rope_offsets", 0x094009u, &wide_rope_bridge_rope_offsets_data },
	{ "stage_00_rock_count", 0x0955A0u, &stage_00_rock_count_data },
	{ "stage_00_rock_pieces", 0x0955A2u, &stage_00_rock_pieces_data },
	{ "stage_00_platform_break_animation", 0x095662u, &stage_00_platform_break_animation_data },
	{ "stage_00_geyser_animation", 0x09566Au, &stage_00_geyser_animation_data },
	{ "stage_00_geyser_column_sprites", 0x095676u, &stage_00_geyser_column_sprites_data },
	{ "rock_debris_animations", 0x09567Eu, &rock_debris_animations_data },
	{ "stage_00_geyser_speeds", 0x09569Cu, &stage_00_geyser_speeds_data },
	{ "falling_rock_count", 0x0956A8u, &falling_rock_count_data },
	{ "falling_rocks", 0x0956AAu, &falling_rocks_data },
	{ "event_0f_messages", 0x0957FAu, &event_0f_messages_data },
	{ "stage_06_lightning_strikes", 0x09582Eu, &stage_06_lightning_strikes_data },
	{ "event_1a_first_scroll_mode", 0x095940u, &event_1a_first_scroll_mode_data },
	{ "event_1a_first_scroll_speed", 0x095942u, &event_1a_first_scroll_speed_data },
	{ "escape_countdown_digits", 0x095962u, &escape_countdown_digits_data },
	{ "window_wipe_default_left", 0x0967FBu, &window_wipe_default_left_data },
	{ "window_wipe_default_top", 0x096804u, &window_wipe_default_top_data },
	{ "map_wipe_in_windows", 0x096A4Bu, &map_wipe_in_windows_data },
	{ "map_wipe_out_windows", 0x096ABDu, &map_wipe_out_windows_data },
	{ "map_wipe_next_windows", 0x096B2Fu, &map_wipe_next_windows_data },
	{ "map_marker_layouts", 0x096BC7u, &map_marker_layouts_data },
	{ "map_number_badge_sprites", 0x096C21u, &map_number_badge_sprites_data },
	{ "stage_map_markers", 0x096CB5u, &stage_map_markers_data },
	{ "stage_map_trails", 0x096CC8u, &stage_map_trails_data },
	{ "map_eggman_gesture_frames", 0x096D78u, &map_eggman_gesture_frames_data },
	{ "stage_map_icons", 0x096D87u, &stage_map_icons_data },
	{ "next_stage_map_icons", 0x096DA9u, &next_stage_map_icons_data },
	{ "stage_map_sounds_1", 0x096DCBu, &stage_map_sounds_1_data },
	{ "stage_map_sounds_2", 0x096DDDu, &stage_map_sounds_2_data },
	{ "stage_map_sounds_3", 0x096DEFu, &stage_map_sounds_3_data },
	{ "title_sonic_rise_heights", 0x096E0Fu, &title_sonic_rise_heights_data },
	{ "title_ray_frames", 0x097316u, &title_ray_frames_data },
	{ "title_mighty_frames", 0x097330u, &title_mighty_frames_data },
	{ "timed_spawns", 0x097419u, &timed_spawns_data },
	{ "title_smoke_puff_frames", 0x097538u, &title_smoke_puff_frames_data },
	{ "stage_ring_bonus_percents", 0x09864Eu, &stage_ring_bonus_percents_data },
	{ "stage_ring_counts", 0x09865Fu, &stage_ring_counts_data },
	{ "ring_tally_blink_palettes", 0x098900u, &ring_tally_blink_palettes_data },
	{ "percent_digit_sprites", 0x098908u, &percent_digit_sprites_data },
	{ "ring_tally_character_sounds", 0x098E7Du, &ring_tally_character_sounds_data },
	{ "ring_tally_backdrop_palettes", 0x098E80u, &ring_tally_backdrop_palettes_data },
	{ "ring_tally_digits", 0x098E8Eu, &ring_tally_digits_data },
	{ "ring_tally_portraits", 0x098EA2u, &ring_tally_portraits_data },
	{ "angle_octants", 0x09A666u, &angle_octants_data },
	{ "video_register_defaults", 0x09A676u, &video_register_defaults_data },
	{ "attract_sound_mask", 0x09A692u, &attract_sound_mask_data },
	{ "sprite_control_init", 0x09A6B2u, &sprite_control_init_data },
	{ "sprite_buffer_swaps", 0x09A6CCu, &sprite_buffer_swaps_data },
	{ "line_direction_steps", 0x09C4D2u, &line_direction_steps_data },
	{ "eeprom_defaults", 0x09C580u, &eeprom_defaults_data },
	{ "ram_test_patterns", 0x09ED5Cu, &ram_test_patterns_data },
	{ "rom_checksums", 0x09F08Cu, &rom_checksums_data },
	{ "rom_checksum_ic8", 0x09F08Eu, &rom_checksum_ic8_data },
	{ "common_start_prompt_texts", 0x09FEDEu, &common_start_prompt_texts_data },
	{ "start_prompt_texts", 0x09FEE6u, &start_prompt_texts_data },
	{ "common_start_prompt_position", 0x09FFCCu, &common_start_prompt_position_data },
	{ "start_prompt_positions_3p", 0x09FFCEu, &start_prompt_positions_3p_data },
	{ "start_prompt_position_p2", 0x09FFD0u, &start_prompt_position_p2_data },
	{ "start_prompt_position_p3", 0x09FFD2u, &start_prompt_position_p3_data },
	{ "start_prompt_positions_2p", 0x09FFD4u, &start_prompt_positions_2p_data },
	{ "common_credit_position", 0x09FFD8u, &common_credit_position_data },
	{ "credit_positions_3p", 0x09FFDAu, &credit_positions_3p_data },
	{ "credit_position_p2", 0x09FFDCu, &credit_position_p2_data },
	{ "credit_position_p3", 0x09FFDEu, &credit_position_p3_data },
	{ "credit_positions_2p", 0x09FFE0u, &credit_positions_2p_data },
	{ "stage_spawns_by_type", 0x100168u, &stage_spawns_by_type_data },
	{ "sine_table", 0x101632u, &sine_table_data },
	{ "cosine_table", 0x101832u, &cosine_table_data },
	{ "sine_of_300", 0x101C32u, &sine_of_300_data },
	{ "cosine_of_300", 0x101E32u, &cosine_of_300_data },
	{ "angle_ratios", 0x102034u, &angle_ratios_data },
	{ "ending_eggman_flight_path", 0x103B76u, &ending_eggman_flight_path_data },
	{ "fraction_slash_top_rows", 0x104BCAu, &fraction_slash_top_rows_data },
	{ "fraction_slash_bottom_rows", 0x104BCEu, &fraction_slash_bottom_rows_data },
	{ "stage_palettes", 0x108CD0u, &stage_palettes_data },
	{ "stage_floor_blocks", 0x10B6CCu, &stage_floor_blocks_data },
	{ "no_floor_block", 0x10B70Au, &no_floor_block_data },
	{ "floor_slopes", 0x10DF44u, &floor_slopes_data },
	{ "floor_slope_factors", 0x10DF46u, &floor_slope_factors_data },
	{ "floor_slope_direction_tables", 0x10DF4Au, &floor_slope_direction_tables_data },
	{ "floor_types", 0x10E14Cu, &floor_types_data },
	{ "floor_attribute_slopes", 0x10E150u, &floor_attribute_slopes_data },
	{ "floor_attribute_wall_heights", 0x10E152u, &floor_attribute_wall_heights_data },
	{ "stage_floor_block_bounds", 0x10E29Cu, &stage_floor_block_bounds_data },
	{ "sonic_standing_animations", 0x10F6CCu, &sonic_standing_animations_data },
	{ "mighty_standing_animations", 0x10F90Cu, &mighty_standing_animations_data },
	{ "ray_standing_animations", 0x10FB4Cu, &ray_standing_animations_data },
	{ "sonic_walking_animations", 0x10FD8Cu, &sonic_walking_animations_data },
	{ "mighty_walking_animations", 0x1101CCu, &mighty_walking_animations_data },
	{ "ray_walking_animations", 0x11060Cu, &ray_walking_animations_data },
	{ "sonic_running_animations", 0x110A4Cu, &sonic_running_animations_data },
	{ "mighty_running_animations", 0x110D0Cu, &mighty_running_animations_data },
	{ "ray_running_animations", 0x110FCCu, &ray_running_animations_data },
	{ "sonic_running_fast_animations", 0x11128Cu, &sonic_running_fast_animations_data },
	{ "mighty_running_fast_animations", 0x11154Cu, &mighty_running_fast_animations_data },
	{ "ray_running_fast_animations", 0x11180Cu, &ray_running_fast_animations_data },
	{ "sonic_alternate_run_animations", 0x111ACCu, &sonic_alternate_run_animations_data },
	{ "mighty_alternate_run_animations", 0x111D8Cu, &mighty_alternate_run_animations_data },
	{ "ray_alternate_run_animations", 0x11204Cu, &ray_alternate_run_animations_data },
	{ "sonic_attack_jump_animations", 0x11230Eu, &sonic_attack_jump_animations_data },
	{ "sonic_plain_jump_animations", 0x1123FEu, &sonic_plain_jump_animations_data },
	{ "mighty_attack_jump_animations", 0x1124EEu, &mighty_attack_jump_animations_data },
	{ "mighty_plain_jump_animations", 0x1125DEu, &mighty_plain_jump_animations_data },
	{ "ray_attack_jump_animations", 0x1126CEu, &ray_attack_jump_animations_data },
	{ "ray_plain_jump_animations", 0x1127BEu, &ray_plain_jump_animations_data },
	{ "teetering_animations", 0x1128AEu, &teetering_animations_data },
	{ "sonic_near_edge_fall_animation", 0x1128D8u, &sonic_near_edge_fall_animation_data },
	{ "mighty_near_edge_fall_animation", 0x11293Cu, &mighty_near_edge_fall_animation_data },
	{ "ray_near_edge_fall_animation", 0x1129A0u, &ray_near_edge_fall_animation_data },
	{ "sonic_far_edge_hang_animations", 0x1129E6u, &sonic_far_edge_hang_animations_data },
	{ "sonic_near_edge_hang_animations", 0x112A20u, &sonic_near_edge_hang_animations_data },
	{ "mighty_far_edge_hang_animations", 0x112A5Au, &mighty_far_edge_hang_animations_data },
	{ "mighty_near_edge_hang_animations", 0x112A96u, &mighty_near_edge_hang_animations_data },
	{ "ray_far_edge_hang_animations", 0x112AD2u, &ray_far_edge_hang_animations_data },
	{ "ray_near_edge_hang_animations", 0x112B1Eu, &ray_near_edge_hang_animations_data },
	{ "sonic_climb_animation", 0x112B6Au, &sonic_climb_animation_data },
	{ "sonic_climb_over_animation", 0x112B84u, &sonic_climb_over_animation_data },
	{ "sonic_climb_sideways_animation", 0x112BAEu, &sonic_climb_sideways_animation_data },
	{ "mighty_climb_animation", 0x112BBCu, &mighty_climb_animation_data },
	{ "mighty_climb_over_animation", 0x112BD6u, &mighty_climb_over_animation_data },
	{ "mighty_climb_sideways_animation", 0x112C00u, &mighty_climb_sideways_animation_data },
	{ "ray_climb_animation", 0x112C0Eu, &ray_climb_animation_data },
	{ "ray_climb_over_animation", 0x112C28u, &ray_climb_over_animation_data },
	{ "ray_climb_sideways_animation", 0x112C52u, &ray_climb_sideways_animation_data },
	{ "sonic_skid_animations", 0x112C60u, &sonic_skid_animations_data },
	{ "mighty_skid_animations", 0x112E60u, &mighty_skid_animations_data },
	{ "ray_skid_animations", 0x113060u, &ray_skid_animations_data },
	{ "sonic_hurt_animations", 0x113260u, &sonic_hurt_animations_data },
	{ "mighty_hurt_animations", 0x1133B0u, &mighty_hurt_animations_data },
	{ "ray_hurt_animations", 0x113500u, &ray_hurt_animations_data },
	{ "sonic_shocked_animations", 0x113650u, &sonic_shocked_animations_data },
	{ "mighty_shocked_animations", 0x1136F8u, &mighty_shocked_animations_data },
	{ "ray_shocked_animations", 0x1137A0u, &ray_shocked_animations_data },
	{ "attack_power_3_effect_animations", 0x113848u, &attack_power_3_effect_animations_data },
	{ "attack_power_4_effect_animations", 0x113918u, &attack_power_4_effect_animations_data },
	{ "sonic_bounce_records", 0x1139E8u, &sonic_bounce_records_data },
	{ "ray_bounce_records", 0x113A28u, &ray_bounce_records_data },
	{ "mighty_bounce_records", 0x113A68u, &mighty_bounce_records_data },
	{ "sonic_drift_animation", 0x113AA8u, &sonic_drift_animation_data },
	{ "drift_minus_x_start_animation", 0x113AB2u, &drift_minus_x_start_animation_data },
	{ "drift_minus_x_animation", 0x113ABAu, &drift_minus_x_animation_data },
	{ "drift_plus_x_start_animation", 0x113AC4u, &drift_plus_x_start_animation_data },
	{ "drift_plus_x_animation", 0x113ACCu, &drift_plus_x_animation_data },
	{ "ray_drift_animation", 0x113AD6u, &ray_drift_animation_data },
	{ "mighty_drift_animation", 0x113ADEu, &mighty_drift_animation_data },
	{ "sonic_geyser_hop_animation", 0x113AF0u, &sonic_geyser_hop_animation_data },
	{ "ray_geyser_hop_animation", 0x113AFCu, &ray_geyser_hop_animation_data },
	{ "mighty_geyser_hop_animation", 0x113B08u, &mighty_geyser_hop_animation_data },
	{ "sonic_shrink_away_animation", 0x113B14u, &sonic_shrink_away_animation_data },
	{ "ray_shrink_away_animation", 0x113B22u, &ray_shrink_away_animation_data },
	{ "mighty_shrink_away_animation", 0x113B30u, &mighty_shrink_away_animation_data },
	{ "sonic_state_1b_animation", 0x113B3Eu, &sonic_state_1b_animation_data },
	{ "ray_state_1b_animation", 0x113B50u, &ray_state_1b_animation_data },
	{ "mighty_state_1b_animation", 0x113B62u, &mighty_state_1b_animation_data },
	{ "sonic_opening_run_animation", 0x113B74u, &sonic_opening_run_animation_data },
	{ "sonic_opening_voice_animation", 0x113B8Eu, &sonic_opening_voice_animation_data },
	{ "ray_opening_run_animation", 0x113BA8u, &ray_opening_run_animation_data },
	{ "ray_opening_voice_animation", 0x113BC2u, &ray_opening_voice_animation_data },
	{ "mighty_opening_run_animation", 0x113BDCu, &mighty_opening_run_animation_data },
	{ "mighty_opening_voice_animation", 0x113BF6u, &mighty_opening_voice_animation_data },
	{ "sonic_stuck_animation", 0x113C10u, &sonic_stuck_animation_data },
	{ "ray_stuck_animation", 0x113C1Eu, &ray_stuck_animation_data },
	{ "mighty_stuck_animation", 0x113C2Cu, &mighty_stuck_animation_data },
	{ "sonic_stuck_struggle_animations", 0x113C3Au, &sonic_stuck_struggle_animations_data },
	{ "sonic_stuck_escape_animation", 0x113C58u, &sonic_stuck_escape_animation_data },
	{ "ray_stuck_struggle_animations", 0x113C5Eu, &ray_stuck_struggle_animations_data },
	{ "ray_stuck_escape_animation", 0x113C7Cu, &ray_stuck_escape_animation_data },
	{ "mighty_stuck_struggle_animations", 0x113C82u, &mighty_stuck_struggle_animations_data },
	{ "mighty_stuck_escape_animation", 0x113CA0u, &mighty_stuck_escape_animation_data },
	{ "stuck_effect_animation", 0x113CA6u, &stuck_effect_animation_data },
	{ "ledge_recover_headings", 0x113CD1u, &ledge_recover_headings_data },
	{ "floor_type_player_states", 0x113CD9u, &floor_type_player_states_data },
	{ "screen_edge_scroll_carry_flags", 0x113CE7u, &screen_edge_scroll_carry_flags_data },
	{ "skid_dust_animation", 0x113D13u, &skid_dust_animation_data },
	{ "player_palette_lists", 0x113D59u, &player_palette_lists_data },
	{ "floor_block_side_codes", 0x113E95u, &floor_block_side_codes_data },
	{ "heading_speed_factors", 0x113EC0u, &heading_speed_factors_data },
	{ "screen_edge_push_directions", 0x113EE0u, &screen_edge_push_directions_data },
	{ "max_health_by_setting", 0x113EF2u, &max_health_by_setting_data },
	{ "hud_gauge_positions_3p", 0x113F10u, &hud_gauge_positions_3p_data },
	{ "hud_gauge_positions_2p", 0x113F1Cu, &hud_gauge_positions_2p_data },
	{ "hud_portrait_positions_3p", 0x113F24u, &hud_portrait_positions_3p_data },
	{ "hud_portrait_positions_2p", 0x113F30u, &hud_portrait_positions_2p_data },
	{ "hud_portrait_sprites", 0x113F38u, &hud_portrait_sprites_data },
	{ "hud_stage_rings_positions", 0x113F44u, &hud_stage_rings_positions_data },
	{ "floor_1_facing_bases", 0x113F4Au, &floor_1_facing_bases_data },
	{ "shocked_palettes", 0x113F4Fu, &shocked_palettes_data },
	{ "fall_sprite_priorities", 0x113F7Fu, &fall_sprite_priorities_data },
	{ "hop_speeds_by_speed", 0x113F9Fu, &hop_speeds_by_speed_data },
	{ "shrink_away_positions", 0x113FABu, &shrink_away_positions_data },
	{ "hud_prompt_positions_3p", 0x113FB7u, &hud_prompt_positions_3p_data },
	{ "hud_prompt_positions_2p", 0x113FBDu, &hud_prompt_positions_2p_data },
	{ "hud_text_positions_3p", 0x113FEBu, &hud_text_positions_3p_data },
	{ "hud_text_positions_2p", 0x113FF1u, &hud_text_positions_2p_data },
	{ "opening_scene_player_positions", 0x11402Eu, &opening_scene_player_positions_data },
	{ "sinking_shadow_animation", 0x11406Cu, &sinking_shadow_animation_data },
	{ "player_state_stops_move", 0x114074u, &player_state_stops_move_data },
	{ "stage_player_entries", 0x1140AEu, &stage_player_entries_data },
	{ "sonic_floor_8_ride_animation", 0x1140D4u, &sonic_floor_8_ride_animation_data },
	{ "ray_floor_8_ride_animation", 0x1140DCu, &ray_floor_8_ride_animation_data },
	{ "mighty_floor_8_ride_animation", 0x1140E4u, &mighty_floor_8_ride_animation_data },
	{ "sonic_floor_8_landing_animation", 0x1140ECu, &sonic_floor_8_landing_animation_data },
	{ "ray_floor_8_landing_animation", 0x1140FEu, &ray_floor_8_landing_animation_data },
	{ "mighty_floor_8_landing_animation", 0x114110u, &mighty_floor_8_landing_animation_data },
	{ "hud_continue_positions_3p", 0x114122u, &hud_continue_positions_3p_data },
	{ "hud_continue_positions_2p", 0x114128u, &hud_continue_positions_2p_data },
	{ "hud_game_over_positions_3p", 0x114158u, &hud_game_over_positions_3p_data },
	{ "hud_game_over_positions_2p", 0x11415Eu, &hud_game_over_positions_2p_data },
	{ "hud_ring_count_positions_3p", 0x114190u, &hud_ring_count_positions_3p_data },
	{ "hud_ring_count_positions_2p", 0x114196u, &hud_ring_count_positions_2p_data },
	{ "stage_goals", 0x11419Au, &stage_goals_data },
	{ "stage_goal_exit_paths", 0x1141A0u, &stage_goal_exit_paths_data },
	{ "sonic_stun_recover_animation", 0x114244u, &sonic_stun_recover_animation_data },
	{ "ray_stun_recover_animation", 0x114262u, &ray_stun_recover_animation_data },
	{ "mighty_stun_recover_animation", 0x114280u, &mighty_stun_recover_animation_data },
	{ "ray_stunned_animation", 0x11429Eu, &ray_stunned_animation_data },
	{ "tumble_effect_y_offsets", 0x1142AEu, &tumble_effect_y_offsets_data },
	{ "tumble_effect_depth_offsets", 0x1142C4u, &tumble_effect_depth_offsets_data },
	{ "blown_away_effect_animation", 0x1142E4u, &blown_away_effect_animation_data },
	{ "tumble_effect_animation", 0x1142F6u, &tumble_effect_animation_data },
	{ "sonic_tumble_animations", 0x11430Eu, &sonic_tumble_animations_data },
	{ "ray_tumble_animations", 0x1144DEu, &ray_tumble_animations_data },
	{ "mighty_tumble_animations", 0x1146AEu, &mighty_tumble_animations_data },
	{ "sonic_knocked_out_animations", 0x11487Eu, &sonic_knocked_out_animations_data },
	{ "ray_knocked_out_animations", 0x1148F6u, &ray_knocked_out_animations_data },
	{ "mighty_knocked_out_animations", 0x11496Eu, &mighty_knocked_out_animations_data },
	{ "sonic_seesaw_launch_animation", 0x1149D6u, &sonic_seesaw_launch_animation_data },
	{ "ray_seesaw_launch_animation", 0x1149E2u, &ray_seesaw_launch_animation_data },
	{ "mighty_seesaw_launch_animation", 0x1149EEu, &mighty_seesaw_launch_animation_data },
	{ "sonic_trapped_animation", 0x1149FAu, &sonic_trapped_animation_data },
	{ "ray_trapped_animation", 0x114A34u, &ray_trapped_animation_data },
	{ "mighty_trapped_animation", 0x114A66u, &mighty_trapped_animation_data },
	{ "sonic_trap_struggle_animations", 0x114AA0u, &sonic_trap_struggle_animations_data },
	{ "ray_trap_struggle_animations", 0x114AB0u, &ray_trap_struggle_animations_data },
	{ "mighty_trap_struggle_animations", 0x114AC0u, &mighty_trap_struggle_animations_data },
	{ "sonic_pit_sinking_animation", 0x114B18u, &sonic_pit_sinking_animation_data },
	{ "ray_pit_sinking_animation", 0x114B20u, &ray_pit_sinking_animation_data },
	{ "mighty_pit_sinking_animation", 0x114B28u, &mighty_pit_sinking_animation_data },
	{ "pit_sinking_shadow_animation", 0x114B30u, &pit_sinking_shadow_animation_data },
	{ "edge_voice_scroll_ranges", 0x114B38u, &edge_voice_scroll_ranges_data },
	{ "stage_restart_points", 0x114B84u, &stage_restart_points_data },
	{ "player_path_offsets", 0x115528u, &player_path_offsets_data },
	{ "sound_commands", 0x115A32u, &sound_commands_data },
	{ "bookkeeping_defaults", 0x115B60u, &bookkeeping_defaults_data },
	{ "starting_health_by_vitality", 0x115B92u, &starting_health_by_vitality_data },
	{ "test_menu_cursor_positions", 0x115BA3u, &test_menu_cursor_positions_data },
	{ "game_assignments_cursor_positions", 0x115BBBu, &game_assignments_cursor_positions_data },
	{ "coin_assignments_cursor_positions", 0x115BCCu, &coin_assignments_cursor_positions_data },
	{ "coin_manual_cursor_positions", 0x115BD7u, &coin_manual_cursor_positions_data },
	{ "bookkeeping_cursor_positions", 0x115BE2u, &bookkeeping_cursor_positions_data },
	{ "backup_clear_cursor_positions", 0x115BE3u, &backup_clear_cursor_positions_data },
	{ "test_cursor_arrow", 0x115CEBu, &test_cursor_arrow_data },
	{ "test_cursor_space", 0x115CEDu, &test_cursor_space_data },
	{ "crt_test_color_bars", 0x115D3Fu, &crt_test_color_bars_data },
	{ "crt_test_border_lines", 0x115D53u, &crt_test_border_lines_data },
	{ "cabinet_type_texts", 0x115F2Eu, &cabinet_type_texts_data },
	{ "vitality_setting_numbers", 0x115FC0u, &vitality_setting_numbers_data },
	{ "credits_to_start_texts", 0x1161DDu, &credits_to_start_texts_data },
	{ "coins_per_credit_texts", 0x116422u, &coins_per_credit_texts_data },
	{ "bonus_adder_texts", 0x1164BFu, &bonus_adder_texts_data },
	{ "coin_setting_texts", 0x116711u, &coin_setting_texts_data },
	{ "coin_setting_texts_individual", 0x116779u, &coin_setting_texts_individual_data },
	{ "individual_coin_setting_numbers", 0x1167B5u, &individual_coin_setting_numbers_data },
	{ "coin_setting_values", 0x116EC5u, &coin_setting_values_data },
	{ "chute_1_credit_cell_positions", 0x116F2Du, &chute_1_credit_cell_positions_data },
	{ "chute_2_credit_cell_positions", 0x116F3Fu, &chute_2_credit_cell_positions_data },
	{ "input_test_bits_3p", 0x117080u, &input_test_bits_3p_data },
	{ "input_test_bits_2p", 0x117082u, &input_test_bits_2p_data },
	{ "input_test_bits_no_start_3p", 0x11708Au, &input_test_bits_no_start_3p_data },
	{ "input_test_bits_no_start_2p", 0x11708Bu, &input_test_bits_no_start_2p_data },
	{ "input_test_on_texts_3p", 0x117091u, &input_test_on_texts_3p_data },
	{ "input_test_on_texts_2p", 0x117099u, &input_test_on_texts_2p_data },
	{ "input_test_on_texts_no_start_3p", 0x1170B9u, &input_test_on_texts_no_start_3p_data },
	{ "input_test_on_texts_no_start_2p", 0x1170BDu, &input_test_on_texts_no_start_2p_data },
	{ "input_test_off_texts_3p", 0x1170D5u, &input_test_off_texts_3p_data },
	{ "input_test_off_texts_2p", 0x1170DDu, &input_test_off_texts_2p_data },
	{ "input_test_off_texts_no_start_3p", 0x1170FDu, &input_test_off_texts_no_start_3p_data },
	{ "input_test_off_texts_no_start_2p", 0x117101u, &input_test_off_texts_no_start_2p_data },
	{ "input_test_cursor_top_limits", 0x1171FDu, &input_test_cursor_top_limits_data },
	{ "input_test_cursor_bottom_limits", 0x117205u, &input_test_cursor_bottom_limits_data },
	{ "memory_test_good_offsets", 0x11775Au, &memory_test_good_offsets_data },
	{ "memory_test_bad_offsets", 0x117780u, &memory_test_bad_offsets_data },
	{ "small_large_texts", 0x11786Du, &small_large_texts_data },
	{ "attract_demo_1_inputs", 0x117876u, &attract_demo_1_inputs_data },
	{ "attract_demo_2_inputs", 0x118876u, &attract_demo_2_inputs_data },
};

const size_t game_table_count = 723;

/* what the program's data holds (data_layout.h), for the loader */
extern const data_struct data_struct_animation_step;
extern const data_struct data_struct_back_zone_record;
extern const data_struct data_struct_biting_head_bite_step;
extern const data_struct data_struct_biting_head_path_entry;
extern const data_struct data_struct_biting_head_path_start;
extern const data_struct data_struct_block_tile_sets;
extern const data_struct data_struct_boot_register_values;
extern const data_struct data_struct_brick_dust_puff;
extern const data_struct data_struct_brick_look;
extern const data_struct data_struct_brick_wall_brick;
extern const data_struct data_struct_bridge_fire_script_entry;
extern const data_struct data_struct_bridge_sag_depths;
extern const data_struct data_struct_burning_boulder_flame_offset;
extern const data_struct data_struct_burning_boulder_record;
extern const data_struct data_struct_cage_bar_animation;
extern const data_struct data_struct_character_bit_numbers;
extern const data_struct data_struct_chase_step_at_scroll;
extern const data_struct data_struct_chase_step_with_limit;
extern const data_struct data_struct_chooser_voice_row;
extern const data_struct data_struct_coin_setting_value;
extern const data_struct data_struct_crawler_piece_offset;
extern const data_struct data_struct_crawler_walk_row;
extern const data_struct data_struct_credit_part;
extern const data_struct data_struct_crt_test_color_bar_row;
extern const data_struct data_struct_crt_test_line;
extern const data_struct data_struct_debris_path_step;
extern const data_struct data_struct_default_ranking_record;
extern const data_struct data_struct_demo_header;
extern const data_struct data_struct_demo_trackball_deltas;
extern const data_struct data_struct_door_fragment;
extern const data_struct data_struct_door_roller_spawn;
extern const data_struct data_struct_dust_cloud_frame;
extern const data_struct data_struct_edge_hang_animations;
extern const data_struct data_struct_edge_voice_scroll_range;
extern const data_struct data_struct_eggman_speech_arguments;
extern const data_struct data_struct_eggman_speech_step;
extern const data_struct data_struct_ending_explosion_frame;
extern const data_struct data_struct_ending_music_cue;
extern const data_struct data_struct_ending_sprite_frames;
extern const data_struct data_struct_ending_timed_frame;
extern const data_struct data_struct_ending_timed_palette;
extern const data_struct data_struct_ending_tower_frame;
extern const data_struct data_struct_event_0f_message;
extern const data_struct data_struct_event_1a_scroll_step;
extern const data_struct data_struct_fall_sprite_priority_sides;
extern const data_struct data_struct_falling_ember_speed;
extern const data_struct data_struct_falling_rock;
extern const data_struct data_struct_fast_scroll_starts;
extern const data_struct data_struct_fence_offset;
extern const data_struct data_struct_fence_post_box;
extern const data_struct data_struct_fence_post_box_offset;
extern const data_struct data_struct_fire_front_path_start;
extern const data_struct data_struct_fire_vent_spawn;
extern const data_struct data_struct_fireball_emitter_list;
extern const data_struct data_struct_fireball_shot;
extern const data_struct data_struct_fireball_type;
extern const data_struct data_struct_flagged_animation_start;
extern const data_struct data_struct_flagged_step;
extern const data_struct data_struct_flame_machine_arm_sway;
extern const data_struct data_struct_flame_machine_offset;
extern const data_struct data_struct_floor_attribute_record;
extern const data_struct data_struct_floor_block;
extern const data_struct data_struct_floor_block_type;
extern const data_struct data_struct_floor_outline;
extern const data_struct data_struct_floor_outline_corner;
extern const data_struct data_struct_floor_outline_list;
extern const data_struct data_struct_floor_slope;
extern const data_struct data_struct_floor_type_player_state;
extern const data_struct data_struct_font_rows_1bpp;
extern const data_struct data_struct_font_rows_2bpp;
extern const data_struct data_struct_formatted_text;
extern const data_struct data_struct_fraction_font_row_longs;
extern const data_struct data_struct_frame_animation;
extern const data_struct data_struct_geyser_front_record;
extern const data_struct data_struct_geyser_line_start;
extern const data_struct data_struct_geyser_line_step;
extern const data_struct data_struct_geyser_rise_step;
extern const data_struct data_struct_geyser_row_delay_choice;
extern const data_struct data_struct_grate_debris_piece;
extern const data_struct data_struct_grate_step_debris_list;
extern const data_struct data_struct_group_leader_hold_record;
extern const data_struct data_struct_group_slot_trigger_record;
extern const data_struct data_struct_group_spawn_record;
extern const data_struct data_struct_handler_spawn_record;
extern const data_struct data_struct_hitbox_offset_pair;
extern const data_struct data_struct_hitbox_size_and_offset;
extern const data_struct data_struct_hitbox_size_pair;
extern const data_struct data_struct_how_to_play_button_press;
extern const data_struct data_struct_hud_cycle_palettes;
extern const data_struct data_struct_hud_palette_cycle;
extern const data_struct data_struct_hud_portrait_sprite;
extern const data_struct data_struct_hud_step_list;
extern const data_struct data_struct_ice_leader_spawn;
extern const data_struct data_struct_icicle_dropper_record;
extern const data_struct data_struct_icicle_dropper_step;
extern const data_struct data_struct_input_test_bit_numbers;
extern const data_struct data_struct_input_test_cursor_limits;
extern const data_struct data_struct_input_test_texts;
extern const data_struct data_struct_knocked_out_entry;
extern const data_struct data_struct_lava_steam_puff_offset;
extern const data_struct data_struct_layer_blend_list;
extern const data_struct data_struct_layer_blend_record;
extern const data_struct data_struct_leader_spawn;
extern const data_struct data_struct_line_direction_step;
extern const data_struct data_struct_listed_geyser;
extern const data_struct data_struct_machine_fire_script_step;
extern const data_struct data_struct_machine_fireball_spawn;
extern const data_struct data_struct_machine_fireball_spawns;
extern const data_struct data_struct_map_eggman_gestures;
extern const data_struct data_struct_map_icon_position;
extern const data_struct data_struct_map_marker_blink;
extern const data_struct data_struct_map_marker_layout;
extern const data_struct data_struct_memory_test_result_offsets;
extern const data_struct data_struct_message_box_kind;
extern const data_struct data_struct_metal_wall_part_offset;
extern const data_struct data_struct_metal_wall_part_sprites;
extern const data_struct data_struct_nbg3_block_pages;
extern const data_struct data_struct_nbg3_quadrants;
extern const data_struct data_struct_nbg_layer_priorities;
extern const data_struct data_struct_object_pair_template;
extern const data_struct data_struct_object_start_handlers;
extern const data_struct data_struct_object_start_list;
extern const data_struct data_struct_object_start_place;
extern const data_struct data_struct_object_type_record;
extern const data_struct data_struct_opening_scene_position;
extern const data_struct data_struct_palette_list_entry;
extern const data_struct data_struct_palette_load_list;
extern const data_struct data_struct_palette_pens_1_15;
extern const data_struct data_struct_palette_repeat_counts;
extern const data_struct data_struct_palette_repeat_source;
extern const data_struct data_struct_part_list_offsets;
extern const data_struct data_struct_placed_text;
extern const data_struct data_struct_player_bounce_record;
extern const data_struct data_struct_player_facing_animation_offsets;
extern const data_struct data_struct_player_palette_list;
extern const data_struct data_struct_player_path_step;
extern const data_struct data_struct_propeller_machine_animation_step;
extern const data_struct data_struct_ram_target_damage_step;
extern const data_struct data_struct_ram_test_pattern_bytes;
extern const data_struct data_struct_ram_test_pattern_words;
extern const data_struct data_struct_ranking_portrait_frame_list;
extern const data_struct data_struct_ranking_row_number;
extern const data_struct data_struct_restart_point;
extern const data_struct data_struct_restart_point_record;
extern const data_struct data_struct_ring_row;
extern const data_struct data_struct_ring_tally_portrait;
extern const data_struct data_struct_ring_tally_result_faces;
extern const data_struct data_struct_rising_saw_path_start;
extern const data_struct data_struct_river_raft_entry;
extern const data_struct data_struct_rock_debris_piece;
extern const data_struct data_struct_rom_check_bytes;
extern const data_struct data_struct_rom_chip_checksums;
extern const data_struct data_struct_rope_bridge_rope_offset;
extern const data_struct data_struct_sand_block_part_list;
extern const data_struct data_struct_scene_carrier_record;
extern const data_struct data_struct_scenery_kind_record;
extern const data_struct data_struct_screen_edge_push;
extern const data_struct data_struct_screen_point;
extern const data_struct data_struct_screen_sign_kind;
extern const data_struct data_struct_scroll_mode_step;
extern const data_struct data_struct_scroll_quadrant_sines;
extern const data_struct data_struct_section_camera_limits;
extern const data_struct data_struct_section_directions;
extern const data_struct data_struct_section_end_positions;
extern const data_struct data_struct_section_follow_speeds;
extern const data_struct data_struct_section_scroll_speeds;
extern const data_struct data_struct_section_values;
extern const data_struct data_struct_shocked_palette_row;
extern const data_struct data_struct_sign_kind;
extern const data_struct data_struct_sine_and_cosine;
extern const data_struct data_struct_sink_swirl_effect;
extern const data_struct data_struct_sinkhole_growth;
extern const data_struct data_struct_slope_speed_pair;
extern const data_struct data_struct_sound_command_bytes;
extern const data_struct data_struct_spike_panel_part_offset;
extern const data_struct data_struct_spike_panel_screen_offset;
extern const data_struct data_struct_spiked_disc_hold_offset;
extern const data_struct data_struct_spiked_roller_chase_step;
extern const data_struct data_struct_spiked_roller_event;
extern const data_struct data_struct_spiked_roller_kind;
extern const data_struct data_struct_spiked_roller_layout;
extern const data_struct data_struct_spiked_roller_part;
extern const data_struct data_struct_spiked_roller_start_frames;
extern const data_struct data_struct_sprite_buffer_swap;
extern const data_struct data_struct_sprite_control_settings;
extern const data_struct data_struct_sprite_cycle_palettes;
extern const data_struct data_struct_sprite_frame_numbers;
extern const data_struct data_struct_sprite_frame_record;
extern const data_struct data_struct_sprite_palette_cycle;
extern const data_struct data_struct_sprite_string_chars;
extern const data_struct data_struct_stage_03_floor_block_animation;
extern const data_struct data_struct_stage_03_floor_block_kind;
extern const data_struct data_struct_stage_03_floor_block_shape;
extern const data_struct data_struct_stage_06_lightning_strike;
extern const data_struct data_struct_stage_event;
extern const data_struct data_struct_stage_goal;
extern const data_struct data_struct_stage_goal_line_range;
extern const data_struct data_struct_stage_link_point;
extern const data_struct data_struct_stage_name_banner;
extern const data_struct data_struct_stage_object_record;
extern const data_struct data_struct_stage_object_record_2;
extern const data_struct data_struct_stage_object_template;
extern const data_struct data_struct_stage_palette;
extern const data_struct data_struct_stage_section_list_offsets;
extern const data_struct data_struct_stage_start_point;
extern const data_struct data_struct_stage_start_tile_sets;
extern const data_struct data_struct_start_prompt_text_offsets;
extern const data_struct data_struct_stone_block_position;
extern const data_struct data_struct_string_record;
extern const data_struct data_struct_struggle_animation_pointers;
extern const data_struct data_struct_teeter_animation_offsets;
extern const data_struct data_struct_teeter_record;
extern const data_struct data_struct_test_cursor_characters;
extern const data_struct data_struct_text_cell_position;
extern const data_struct data_struct_text_layer_string;
extern const data_struct data_struct_tile_bank_selects;
extern const data_struct data_struct_tile_set_vram_scripts;
extern const data_struct data_struct_tilemap_long_skip;
extern const data_struct data_struct_tilemap_skip;
extern const data_struct data_struct_timed_spawn;
extern const data_struct data_struct_title_smoke_puff_sprites;
extern const data_struct data_struct_title_sonic_loop_codes;
extern const data_struct data_struct_title_wave_sines;
extern const data_struct data_struct_tornado_hazard;
extern const data_struct data_struct_tornado_path_step;
extern const data_struct data_struct_tornado_start_record;
extern const data_struct data_struct_type_spawn_record;
extern const data_struct data_struct_video_register_defaults_tail;
extern const data_struct data_struct_vram_script;
extern const data_struct data_struct_vram_script_address;
extern const data_struct data_struct_vram_script_byte_cells;
extern const data_struct data_struct_vram_script_cell_run;
extern const data_struct data_struct_vram_script_cells;
extern const data_struct data_struct_vram_script_low_bytes;
extern const data_struct data_struct_vram_script_page_clear;
extern const data_struct data_struct_vram_script_word_cells;
extern const data_struct data_struct_wall_kind_offsets;
extern const data_struct data_struct_wall_kind_parts;
extern const data_struct data_struct_wall_spawn;
extern const data_struct data_struct_wipe_window;
static const data_field fields_animation_step[] =
{
	{ "frame", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "dx", 0x2u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0x3u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_animation_step = { "animation_step", 0x4u, fields_animation_step, 3u, NULL, 0u };

static const data_field fields_back_zone_record[] =
{
	{ "limit", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "handler", 0x2u, 4u, 0u, 1, NULL, NULL, NULL, 1u },
};
const data_struct data_struct_back_zone_record = { "back_zone_record", 0x6u, fields_back_zone_record, 2u, NULL, 0u };

static const data_field fields_biting_head_bite_step[] =
{
	{ "jaw_frame", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "hold", 0x2u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_biting_head_bite_step = { "biting_head_bite_step", 0x4u, fields_biting_head_bite_step, 2u, NULL, 0u };

static const data_field fields_biting_head_path_entry[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "limit", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "screen_threshold", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "catch_up_factor", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "base_speed", 0x8u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "wait", 0xAu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "direction", 0xCu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_biting_head_path_entry = { "biting_head_path_entry", 0xEu, fields_biting_head_path_entry, 7u, NULL, 0u };

static const data_field fields_biting_head_path_start[] =
{
	{ "x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_biting_head_path_start = { "biting_head_path_start", 0x4u, fields_biting_head_path_start, 2u, NULL, 0u };

static const data_field fields_block_tile_sets[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_block_tile_sets = { "block_tile_sets", 0x1u, fields_block_tile_sets, 1u, NULL, 0u };

static const data_field fields_boot_register_values[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_boot_register_values = { "boot_register_values", 0x1u, fields_boot_register_values, 1u, NULL, 0u };

static const data_field fields_brick_dust_puff[] =
{
	{ "sprite_flags", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "offset_x", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "offset_y", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "delay", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_brick_dust_puff = { "brick_dust_puff", 0x8u, fields_brick_dust_puff, 4u, NULL, 0u };

static const data_field fields_brick_look[] =
{
	{ "palette", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_brick_look = { "brick_look", 0x2u, fields_brick_look, 1u, NULL, 0u };

static const data_field fields_brick_wall_brick[] =
{
	{ "sprite_flags", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "offset_x", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "offset_y", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "speed_x", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "speed_y", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "look", 0xAu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_brick_wall_brick = { "brick_wall_brick", 0xCu, fields_brick_wall_brick, 6u, NULL, 0u };

static const data_field fields_bridge_fire_script_entry[] =
{
	{ "height", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "position", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "screen_threshold", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "catch_up_factor", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "base_speed", 0x8u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "wait", 0xAu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_bridge_fire_script_entry = { "bridge_fire_script_entry", 0xCu, fields_bridge_fire_script_entry, 6u, NULL, 0u };

static const data_field fields_bridge_sag_depths[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_bridge_sag_depths = { "bridge_sag_depths", 0x1u, fields_bridge_sag_depths, 1u, NULL, 0u };

static const data_field fields_burning_boulder_flame_offset[] =
{
	{ "dx", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "animation", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_burning_boulder_flame_offset = { "burning_boulder_flame_offset", 0x6u, fields_burning_boulder_flame_offset, 3u, NULL, 0u };

static const data_field fields_burning_boulder_record[] =
{
	{ "x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "start_delay", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "path", 0x4u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_burning_boulder_record = { "burning_boulder_record", 0x8u, fields_burning_boulder_record, 3u, NULL, 0u };

static const data_field fields_cage_bar_animation[] =
{
	{ "last_frame", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "broken_frame", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_cage_bar_animation = { "cage_bar_animation", 0x8u, fields_cage_bar_animation, 2u, NULL, 0u };

static const data_field fields_character_bit_numbers[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_character_bit_numbers = { "character_bit_numbers", 0x1u, fields_character_bit_numbers, 1u, NULL, 0u };

static const data_field fields_chase_step_at_scroll[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "screen_threshold", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "catch_up_factor", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "base_speed", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "wait", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_chase_step_at_scroll = { "chase_step_at_scroll", 0xAu, fields_chase_step_at_scroll, 5u, NULL, 0u };

static const data_field fields_chase_step_with_limit[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "limit", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "screen_threshold", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "catch_up_factor", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "base_speed", 0x8u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "wait", 0xAu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_chase_step_with_limit = { "chase_step_with_limit", 0xCu, fields_chase_step_with_limit, 6u, NULL, 0u };

static const data_field fields_chooser_voice_row[] =
{
	{ "sounds", 0x0u, 1u, 0u, 4, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_chooser_voice_row = { "chooser_voice_row", 0x4u, fields_chooser_voice_row, 1u, NULL, 0u };

static const data_field fields_coin_setting_value[] =
{
	{ "coins_per_credit", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "bonus_coins", 0x1u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "chute_1_coin_value", 0x2u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "chute_2_coin_value", 0x3u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_coin_setting_value = { "coin_setting_value", 0x4u, fields_coin_setting_value, 4u, NULL, 0u };

static const data_field fields_crawler_piece_offset[] =
{
	{ "dx", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_crawler_piece_offset = { "crawler_piece_offset", 0x4u, fields_crawler_piece_offset, 2u, NULL, 0u };

static const data_field fields_crawler_walk_row[] =
{
	{ "steps", 0x0u, 1u, 0u, 6, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_crawler_walk_row = { "crawler_walk_row", 0x6u, fields_crawler_walk_row, 1u, NULL, 0u };

static const data_field fields_credit_part[] =
{
	{ "sprite_frame", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "screen_y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_palette", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "slot", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_credit_part = { "credit_part", 0x8u, fields_credit_part, 4u, NULL, 0u };

static const data_field fields_crt_test_color_bar_row[] =
{
	{ "x", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "first_color", 0x4u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_crt_test_color_bar_row = { "crt_test_color_bar_row", 0x5u, fields_crt_test_color_bar_row, 3u, NULL, 0u };

static const data_field fields_crt_test_line[] =
{
	{ "start_x", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "start_y", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "end_x", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "end_y", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_crt_test_line = { "crt_test_line", 0x8u, fields_crt_test_line, 4u, NULL, 0u };

static const data_field fields_debris_path_step[] =
{
	{ "end_time", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "screen_x", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "screen_y", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_frame", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_debris_path_step = { "debris_path_step", 0x8u, fields_debris_path_step, 4u, NULL, 0u };

static const data_field fields_default_ranking_record[] =
{
	{ "rings", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "character_and_stages", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "first_letter", 0x4u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "second_letter", 0x5u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "third_letter", 0x6u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "letters_pad", 0x7u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_default_ranking_record = { "default_ranking_record", 0x8u, fields_default_ranking_record, 6u, NULL, 0u };

static const data_field fields_demo_header[] =
{
	{ "stage_number", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "start_section", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_demo_header = { "demo_header", 0x10u, fields_demo_header, 2u, NULL, 0u };

static const data_field fields_demo_trackball_deltas[] =
{
	{ "element", 0x0u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_demo_trackball_deltas = { "demo_trackball_deltas", 0x1u, fields_demo_trackball_deltas, 1u, NULL, 0u };

static const data_field fields_door_fragment[] =
{
	{ "animation", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_door_fragment = { "door_fragment", 0xAu, fields_door_fragment, 1u, NULL, 0u };

static const data_field fields_door_roller_spawn[] =
{
	{ "x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "first_frame", 0x4u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_door_roller_spawn = { "door_roller_spawn", 0x6u, fields_door_roller_spawn, 3u, NULL, 0u };

static const data_field fields_dust_cloud_frame[] =
{
	{ "screen_y", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_dust_cloud_frame = { "dust_cloud_frame", 0x4u, fields_dust_cloud_frame, 2u, NULL, 0u };

static const data_field fields_edge_hang_animations[] =
{
	{ "hold_frame", 0x36u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "let_go_frame", 0x38u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "slip_piece_frame", 0x3Au, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_edge_hang_animations = { "edge_hang_animations", 0x3Cu, fields_edge_hang_animations, 3u, NULL, 0u };

static const data_field fields_edge_voice_scroll_range[] =
{
	{ "start", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "length", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_edge_voice_scroll_range = { "edge_voice_scroll_range", 0x4u, fields_edge_voice_scroll_range, 2u, NULL, 0u };

static const data_field fields_eggman_speech_arguments[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_eggman_speech_arguments = { "eggman_speech_arguments", 0x2u, fields_eggman_speech_arguments, 1u, NULL, 0u };

static const data_field fields_eggman_speech_step[] =
{
	{ "delay", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "command", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "arguments", 0x4u, 2u, 0u, -1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_eggman_speech_step = { "eggman_speech_step", 0x4u, fields_eggman_speech_step, 3u, NULL, 0u };

static const data_field fields_ending_explosion_frame[] =
{
	{ "sprite_frame", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_flags", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ending_explosion_frame = { "ending_explosion_frame", 0x4u, fields_ending_explosion_frame, 2u, NULL, 0u };

static const data_field fields_ending_music_cue[] =
{
	{ "time", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sound_id", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ending_music_cue = { "ending_music_cue", 0x4u, fields_ending_music_cue, 2u, NULL, 0u };

static const data_field fields_ending_sprite_frames[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ending_sprite_frames = { "ending_sprite_frames", 0x2u, fields_ending_sprite_frames, 1u, NULL, 0u };

static const data_field fields_ending_timed_frame[] =
{
	{ "end_time", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ending_timed_frame = { "ending_timed_frame", 0x4u, fields_ending_timed_frame, 2u, NULL, 0u };

static const data_field fields_ending_timed_palette[] =
{
	{ "end_time", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_palette", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ending_timed_palette = { "ending_timed_palette", 0x4u, fields_ending_timed_palette, 2u, NULL, 0u };

static const data_field fields_ending_tower_frame[] =
{
	{ "end_time", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_palette", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ending_tower_frame = { "ending_tower_frame", 0x6u, fields_ending_tower_frame, 3u, NULL, 0u };

static const data_field fields_event_0f_message[] =
{
	{ "show_time", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "screen_x", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "screen_y", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "kind", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "frames", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_event_0f_message = { "event_0f_message", 0xAu, fields_event_0f_message, 5u, NULL, 0u };

static const data_field fields_event_1a_scroll_step[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "mode", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "speed", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_event_1a_scroll_step = { "event_1a_scroll_step", 0x6u, fields_event_1a_scroll_step, 3u, NULL, 0u };

static const data_field fields_fall_sprite_priority_sides[] =
{
	{ "element", 0x0u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_fall_sprite_priority_sides = { "fall_sprite_priority_sides", 0x1u, fields_fall_sprite_priority_sides, 1u, NULL, 0u };

static const data_field fields_falling_ember_speed[] =
{
	{ "speed_z", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "speed_y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_falling_ember_speed = { "falling_ember_speed", 0x4u, fields_falling_ember_speed, 2u, NULL, 0u };

static const data_field fields_falling_rock[] =
{
	{ "x", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "z", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "speed_x", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "speed_y", 0x8u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "animation", 0xAu, 4u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_falling_rock = { "falling_rock", 0xEu, fields_falling_rock, 6u, NULL, 0u };

static const data_field fields_fast_scroll_starts[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_fast_scroll_starts = { "fast_scroll_starts", 0x2u, fields_fast_scroll_starts, 1u, NULL, 0u };

static const data_field fields_fence_offset[] =
{
	{ "dx", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_fence_offset = { "fence_offset", 0x4u, fields_fence_offset, 2u, NULL, 0u };

static const data_field fields_fence_post_box[] =
{
	{ "size_x", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "size_y", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_fence_post_box = { "fence_post_box", 0x4u, fields_fence_post_box, 2u, NULL, 0u };

static const data_field fields_fence_post_box_offset[] =
{
	{ "x", 0x0u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x1u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_fence_post_box_offset = { "fence_post_box_offset", 0x2u, fields_fence_post_box_offset, 2u, NULL, 0u };

static const data_field fields_fire_front_path_start[] =
{
	{ "x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "floor_z", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "direction", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_fire_front_path_start = { "fire_front_path_start", 0x8u, fields_fire_front_path_start, 4u, NULL, 0u };

static const data_field fields_fire_vent_spawn[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "x", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "z", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "blast_delay", 0x8u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_fire_vent_spawn = { "fire_vent_spawn", 0xAu, fields_fire_vent_spawn, 5u, NULL, 0u };

static const data_field fields_fireball_emitter_list[] =
{
	{ "x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "floor_z", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_fireball_emitter_list = { "fireball_emitter_list", 0x6u, fields_fireball_emitter_list, 3u, NULL, 0u };

static const data_field fields_fireball_shot[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "x", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "speed_y", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "speed_z", 0x8u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "type", 0xAu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_fireball_shot = { "fireball_shot", 0xCu, fields_fireball_shot, 6u, NULL, 0u };

static const data_field fields_fireball_type[] =
{
	{ "sprite_flags", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_palette", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_scale", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "hitbox_height", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "hitbox_size_x", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_offset_x", 0xAu, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_offset_y", 0xBu, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "hitbox_centre_x", 0xCu, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "hitbox_centre_y", 0xDu, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "animation", 0xEu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_fireball_type = { "fireball_type", 0x10u, fields_fireball_type, 10u, NULL, 0u };

static const data_field fields_flagged_animation_start[] =
{
	{ "last_step", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "first_flags", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "first_frame", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "second_flags", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_flagged_animation_start = { "flagged_animation_start", 0x8u, fields_flagged_animation_start, 4u, NULL, 0u };

static const data_field fields_flagged_step[] =
{
	{ "flags", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_flagged_step = { "flagged_step", 0x4u, fields_flagged_step, 2u, NULL, 0u };

static const data_field fields_flame_machine_arm_sway[] =
{
	{ "dx", 0x0u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0x1u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_flame_machine_arm_sway = { "flame_machine_arm_sway", 0x2u, fields_flame_machine_arm_sway, 2u, NULL, 0u };

static const data_field fields_flame_machine_offset[] =
{
	{ "dx", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_flame_machine_offset = { "flame_machine_offset", 0x4u, fields_flame_machine_offset, 2u, NULL, 0u };

static const data_field fields_floor_attribute_record[] =
{
	{ "push_x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "push_y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "x_per_rise", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "height", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "top_z", 0x8u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "along_min", 0xAu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "along_length", 0xCu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "rise", 0xEu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_floor_attribute_record = { "floor_attribute_record", 0x10u, fields_floor_attribute_record, 8u, NULL, 0u };

static const data_field fields_floor_block[] =
{
	{ "x_min", 0x0u, 4u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "x_max", 0x4u, 4u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y_min", 0x8u, 4u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y_max", 0xCu, 4u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "height", 0x10u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "type_index", 0x12u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "slope", 0x13u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "fall_priorities", 0x14u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "travel_direction", 0x15u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_floor_block = { "floor_block", 0x16u, fields_floor_block, 9u, NULL, 0u };

static const data_field fields_floor_block_type[] =
{
	{ "floor_type", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "floor_attribute", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_floor_block_type = { "floor_block_type", 0x4u, fields_floor_block_type, 2u, NULL, 0u };

static const data_field fields_floor_outline[] =
{
	{ "left_x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "left_y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "right_x", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "right_y", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "top_x", 0x8u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "top_y", 0xAu, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "bottom_x", 0xCu, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "bottom_y", 0xEu, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_floor_outline = { "floor_outline", 0x10u, fields_floor_outline, 8u, NULL, 0u };

static const data_field fields_floor_outline_corner[] =
{
	{ "x", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_floor_outline_corner = { "floor_outline_corner", 0x4u, fields_floor_outline_corner, 2u, NULL, 0u };

static const data_field fields_floor_outline_list[] =
{
	{ "count", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_floor_outline_list = { "floor_outline_list", 0x2u, fields_floor_outline_list, 1u, NULL, 0u };

static const data_field fields_floor_slope[] =
{
	{ "flags", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "factor", 0x2u, 4u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "direction_table", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_floor_slope = { "floor_slope", 0x8u, fields_floor_slope, 3u, NULL, 0u };

static const data_field fields_floor_type_player_state[] =
{
	{ "state", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_floor_type_player_state = { "floor_type_player_state", 0x1u, fields_floor_type_player_state, 1u, NULL, 0u };

static const data_field fields_font_rows_1bpp[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_font_rows_1bpp = { "font_rows_1bpp", 0x1u, fields_font_rows_1bpp, 1u, NULL, 0u };

static const data_field fields_font_rows_2bpp[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_font_rows_2bpp = { "font_rows_2bpp", 0x2u, fields_font_rows_2bpp, 1u, NULL, 0u };

static const data_field fields_formatted_text[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_formatted_text = { "formatted_text", 0x1u, fields_formatted_text, 1u, NULL, 0u };

static const data_field fields_fraction_font_row_longs[] =
{
	{ "element", 0x0u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_fraction_font_row_longs = { "fraction_font_row_longs", 0x4u, fields_fraction_font_row_longs, 1u, NULL, 0u };

static const data_field fields_frame_animation[] =
{
	{ "last_frame", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "frames", 0x2u, 2u, 0u, -1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_frame_animation = { "frame_animation", 0x2u, fields_frame_animation, 2u, NULL, 0u };

static const data_field fields_geyser_front_record[] =
{
	{ "start_z", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "top_height", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "geyser_list", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_geyser_front_record = { "geyser_front_record", 0x6u, fields_geyser_front_record, 3u, NULL, 0u };

static const data_field fields_geyser_line_start[] =
{
	{ "x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "z", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "script", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_geyser_line_start = { "geyser_line_start", 0x8u, fields_geyser_line_start, 4u, NULL, 0u };

static const data_field fields_geyser_line_step[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y_limit", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "speed", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "wait", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_geyser_line_step = { "geyser_line_step", 0x8u, fields_geyser_line_step, 4u, NULL, 0u };

static const data_field fields_geyser_rise_step[] =
{
	{ "frames", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "rise_speed", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_geyser_rise_step = { "geyser_rise_step", 0x4u, fields_geyser_rise_step, 2u, NULL, 0u };

static const data_field fields_geyser_row_delay_choice[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_geyser_row_delay_choice = { "geyser_row_delay_choice", 0x1u, fields_geyser_row_delay_choice, 1u, NULL, 0u };

static const data_field fields_grate_debris_piece[] =
{
	{ "dx", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "speed_x", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "speed_z", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "animation", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_grate_debris_piece = { "grate_debris_piece", 0xAu, fields_grate_debris_piece, 5u, NULL, 0u };

static const data_field fields_grate_step_debris_list[] =
{
	{ "count", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_grate_step_debris_list = { "grate_step_debris_list", 0x2u, fields_grate_step_debris_list, 1u, NULL, 0u };

static const data_field fields_group_leader_hold_record[] =
{
	{ "leader", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "direction", 0x1u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "coordinate", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "end_position", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "which_flag", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_group_leader_hold_record = { "group_leader_hold_record", 0x8u, fields_group_leader_hold_record, 5u, NULL, 0u };

static const data_field fields_group_slot_trigger_record[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "slot", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "delay", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_group_slot_trigger_record = { "group_slot_trigger_record", 0x6u, fields_group_slot_trigger_record, 3u, NULL, 0u };

static const data_field fields_group_spawn_record[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "kind", 0x2u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "leader", 0x3u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "takes_slot", 0x4u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "floor_block", 0x6u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "member_count", 0xAu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "step_x", 0xCu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "step_y", 0xEu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "direction", 0x10u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "member_x", 0x12u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "member_y", 0x14u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "member_template", 0x16u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_group_spawn_record = { "group_spawn_record", 0x18u, fields_group_spawn_record, 12u, NULL, 0u };

static const data_field fields_handler_spawn_record[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "x", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "handler_arg", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "handler", 0x8u, 4u, 0u, 1, NULL, NULL, NULL, 1u },
};
const data_struct data_struct_handler_spawn_record = { "handler_spawn_record", 0xCu, fields_handler_spawn_record, 5u, NULL, 0u };

static const data_field fields_hitbox_offset_pair[] =
{
	{ "x", 0x0u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x1u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_hitbox_offset_pair = { "hitbox_offset_pair", 0x2u, fields_hitbox_offset_pair, 2u, NULL, 0u };

static const data_field fields_hitbox_size_and_offset[] =
{
	{ "size_x", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "size_y", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "offset_x", 0x4u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "offset_y", 0x5u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_hitbox_size_and_offset = { "hitbox_size_and_offset", 0x6u, fields_hitbox_size_and_offset, 4u, NULL, 0u };

static const data_field fields_hitbox_size_pair[] =
{
	{ "size_x", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "size_y", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_hitbox_size_pair = { "hitbox_size_pair", 0x4u, fields_hitbox_size_pair, 2u, NULL, 0u };

static const data_field fields_how_to_play_button_press[] =
{
	{ "press_time", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_how_to_play_button_press = { "how_to_play_button_press", 0x4u, fields_how_to_play_button_press, 2u, NULL, 0u };

static const data_field fields_hud_cycle_palettes[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_hud_cycle_palettes = { "hud_cycle_palettes", 0x2u, fields_hud_cycle_palettes, 1u, NULL, 0u };

static const data_field fields_hud_palette_cycle[] =
{
	{ "last_index", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_hud_palette_cycle = { "hud_palette_cycle", 0x2u, fields_hud_palette_cycle, 1u, NULL, 0u };

static const data_field fields_hud_portrait_sprite[] =
{
	{ "frame", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "palette", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_hud_portrait_sprite = { "hud_portrait_sprite", 0x4u, fields_hud_portrait_sprite, 2u, NULL, 0u };

static const data_field fields_hud_step_list[] =
{
	{ "last_index", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "steps", 0x2u, 2u, 0u, -1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_hud_step_list = { "hud_step_list", 0x2u, fields_hud_step_list, 2u, NULL, 0u };

static const data_field fields_ice_leader_spawn[] =
{
	{ "leader", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "end_position", 0x1u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "reference_x", 0x3u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "x", 0x5u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x7u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "z", 0x9u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ice_leader_spawn = { "ice_leader_spawn", 0xBu, fields_ice_leader_spawn, 6u, NULL, 0u };

static const data_field fields_icicle_dropper_record[] =
{
	{ "x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "z", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "direction", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "flags", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "script", 0xAu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_icicle_dropper_record = { "icicle_dropper_record", 0xCu, fields_icicle_dropper_record, 6u, NULL, 0u };

static const data_field fields_icicle_dropper_step[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "screen_threshold", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "catch_up_factor", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "base_speed", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "wait", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "end_coordinate", 0xAu, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_icicle_dropper_step = { "icicle_dropper_step", 0xCu, fields_icicle_dropper_step, 6u, NULL, 0u };

static const data_field fields_input_test_bit_numbers[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_input_test_bit_numbers = { "input_test_bit_numbers", 0x1u, fields_input_test_bit_numbers, 1u, NULL, 0u };

static const data_field fields_input_test_cursor_limits[] =
{
	{ "element", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_input_test_cursor_limits = { "input_test_cursor_limits", 0x2u, fields_input_test_cursor_limits, 1u, NULL, 0u };

static const data_field fields_input_test_texts[] =
{
	{ "element", 0x0u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_input_test_texts = { "input_test_texts", 0x4u, fields_input_test_texts, 1u, NULL, 0u };

static const data_field fields_knocked_out_entry[] =
{
	{ "sprite_flags", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "animation_offset", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_knocked_out_entry = { "knocked_out_entry", 0x4u, fields_knocked_out_entry, 2u, NULL, 0u };

static const data_field fields_lava_steam_puff_offset[] =
{
	{ "dx", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_lava_steam_puff_offset = { "lava_steam_puff_offset", 0x4u, fields_lava_steam_puff_offset, 2u, NULL, 0u };

static const data_field fields_layer_blend_list[] =
{
	{ "count", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_layer_blend_list = { "layer_blend_list", 0x1u, fields_layer_blend_list, 1u, NULL, 0u };

static const data_field fields_layer_blend_record[] =
{
	{ "blend_mask", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "layer_bit", 0x1u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "shadow_offset", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "blend_factor", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_layer_blend_record = { "layer_blend_record", 0x6u, fields_layer_blend_record, 4u, NULL, 0u };

static const data_field fields_leader_spawn[] =
{
	{ "leader", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "x", 0x1u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x3u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "z", 0x5u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "direction", 0x7u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "path", 0x9u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_leader_spawn = { "leader_spawn", 0xBu, fields_leader_spawn, 6u, NULL, 0u };

static const data_field fields_line_direction_step[] =
{
	{ "row_step", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "column_step", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_line_direction_step = { "line_direction_step", 0x4u, fields_line_direction_step, 2u, NULL, 0u };

static const data_field fields_listed_geyser[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "x", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "z", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "erupt_position", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_listed_geyser = { "listed_geyser", 0xAu, fields_listed_geyser, 5u, NULL, 0u };

static const data_field fields_machine_fire_script_step[] =
{
	{ "height", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "screen_threshold", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "catch_up_factor", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "base_speed", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "wait", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_machine_fire_script_step = { "machine_fire_script_step", 0xAu, fields_machine_fire_script_step, 5u, NULL, 0u };

static const data_field fields_machine_fireball_spawn[] =
{
	{ "x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "target_x", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "target_y", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "z", 0x8u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "next_handler", 0xAu, 4u, 0u, 1, NULL, NULL, NULL, 1u },
};
const data_struct data_struct_machine_fireball_spawn = { "machine_fireball_spawn", 0xEu, fields_machine_fireball_spawn, 6u, NULL, 0u };

static const data_field fields_machine_fireball_spawns[] =
{
	{ "count", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_machine_fireball_spawns = { "machine_fireball_spawns", 0x2u, fields_machine_fireball_spawns, 1u, NULL, 0u };

static const data_field fields_map_eggman_gestures[] =
{
	{ "element", 0x0u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_map_eggman_gestures = { "map_eggman_gestures", 0x1u, fields_map_eggman_gestures, 1u, NULL, 0u };

static const data_field fields_map_icon_position[] =
{
	{ "x", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_map_icon_position = { "map_icon_position", 0x4u, fields_map_icon_position, 2u, NULL, 0u };

static const data_field fields_map_marker_blink[] =
{
	{ "sprite_layer", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "screen_x", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "screen_y", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_frame", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_palette", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_map_marker_blink = { "map_marker_blink", 0xAu, fields_map_marker_blink, 5u, NULL, 0u };

static const data_field fields_map_marker_layout[] =
{
	{ "sprite_layer", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "screen_x", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "screen_y", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_frame", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_palette", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "cleared_palette", 0xAu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_map_marker_layout = { "map_marker_layout", 0xCu, fields_map_marker_layout, 6u, NULL, 0u };

static const data_field fields_memory_test_result_offsets[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_memory_test_result_offsets = { "memory_test_result_offsets", 0x2u, fields_memory_test_result_offsets, 1u, NULL, 0u };

static const data_field fields_message_box_kind[] =
{
	{ "sprite_frame", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "palette", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "width", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "height", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_message_box_kind = { "message_box_kind", 0x8u, fields_message_box_kind, 4u, NULL, 0u };

static const data_field fields_metal_wall_part_offset[] =
{
	{ "dx", 0x0u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0x1u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_metal_wall_part_offset = { "metal_wall_part_offset", 0x2u, fields_metal_wall_part_offset, 2u, NULL, 0u };

static const data_field fields_metal_wall_part_sprites[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_metal_wall_part_sprites = { "metal_wall_part_sprites", 0x2u, fields_metal_wall_part_sprites, 1u, NULL, 0u };

static const data_field fields_nbg3_block_pages[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_nbg3_block_pages = { "nbg3_block_pages", 0x1u, fields_nbg3_block_pages, 1u, NULL, 0u };

static const data_field fields_nbg3_quadrants[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_nbg3_quadrants = { "nbg3_quadrants", 0x1u, fields_nbg3_quadrants, 1u, NULL, 0u };

static const data_field fields_nbg_layer_priorities[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_nbg_layer_priorities = { "nbg_layer_priorities", 0x1u, fields_nbg_layer_priorities, 1u, NULL, 0u };

static const data_field fields_object_pair_template[] =
{
	{ "handler", 0x0u, 4u, 0u, 1, NULL, NULL, NULL, 1u },
	{ "animation", 0x4u, 4u, 0u, 1, NULL, "rom", NULL, 0u },
	{ "sprite_offset_x", 0x8u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_offset_y", 0x9u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "launch_kind", 0xAu, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "base_hitbox_size_x", 0xCu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "base_hitbox_size_y", 0xEu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "base_hitbox_offset_x", 0x10u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "base_hitbox_offset_y", 0x11u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "base_handler", 0x12u, 4u, 0u, 1, NULL, NULL, NULL, 1u },
	{ "base_animation", 0x16u, 4u, 0u, 1, NULL, "rom", NULL, 0u },
};
const data_struct data_struct_object_pair_template = { "object_pair_template", 0x1Au, fields_object_pair_template, 11u, NULL, 0u };

static const data_field fields_object_start_handlers[] =
{
	{ "element", 0x0u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_object_start_handlers = { "object_start_handlers", 0x4u, fields_object_start_handlers, 1u, NULL, 0u };

static const data_field fields_object_start_list[] =
{
	{ "count", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_object_start_list = { "object_start_list", 0x2u, fields_object_start_list, 1u, NULL, 0u };

static const data_field fields_object_start_place[] =
{
	{ "x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "floor_z", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "end_position", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_object_start_place = { "object_start_place", 0x8u, fields_object_start_place, 4u, NULL, 0u };

static const data_field fields_object_type_record[] =
{
	{ "part_count", 0x0u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "handler", 0x4u, 4u, 0u, 1, NULL, NULL, NULL, 1u },
};
const data_struct data_struct_object_type_record = { "object_type_record", 0x8u, fields_object_type_record, 2u, NULL, 0u };

static const data_field fields_opening_scene_position[] =
{
	{ "screen_x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "projected_y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "zoom", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_opening_scene_position = { "opening_scene_position", 0x6u, fields_opening_scene_position, 3u, NULL, 0u };

static const data_field fields_palette_list_entry[] =
{
	{ "source", 0x0u, 4u, 0u, 1, NULL, "rom", NULL, 0u },
	{ "palette_offset", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "copy_mode", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_palette_list_entry = { "palette_list_entry", 0x8u, fields_palette_list_entry, 3u, NULL, 0u };

static const data_field fields_palette_load_list[] =
{
	{ "entry_count", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_palette_load_list = { "palette_load_list", 0x2u, fields_palette_load_list, 1u, NULL, 0u };

static const data_field fields_palette_pens_1_15[] =
{
	{ "pens_1_2", 0x0u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "pens_3_4", 0x4u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "pens_5_6", 0x8u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "pens_7_8", 0xCu, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "pens_9_10", 0x10u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "pens_11_12", 0x14u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "pens_13_14", 0x18u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "pen_15", 0x1Cu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_palette_pens_1_15 = { "palette_pens_1_15", 0x1Eu, fields_palette_pens_1_15, 8u, NULL, 0u };

static const data_field fields_palette_repeat_counts[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_palette_repeat_counts = { "palette_repeat_counts", 0x2u, fields_palette_repeat_counts, 1u, NULL, 0u };

static const data_field fields_palette_repeat_source[] =
{
	{ "palettes", 0x0u, 4u, 0u, 1, NULL, "rom", NULL, 0u },
};
const data_struct data_struct_palette_repeat_source = { "palette_repeat_source", 0x4u, fields_palette_repeat_source, 1u, NULL, 0u };

static const data_field fields_part_list_offsets[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_part_list_offsets = { "part_list_offsets", 0x2u, fields_part_list_offsets, 1u, NULL, 0u };

static const data_field fields_placed_text[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "string", 0x2u, 1u, 0u, -1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_placed_text = { "placed_text", 0x2u, fields_placed_text, 2u, NULL, 0u };

static const data_field fields_player_bounce_record[] =
{
	{ "direction", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_flags", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "animation_offset", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_player_bounce_record = { "player_bounce_record", 0x6u, fields_player_bounce_record, 3u, NULL, 0u };

static const data_field fields_player_facing_animation_offsets[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_player_facing_animation_offsets = { "player_facing_animation_offsets", 0x2u, fields_player_facing_animation_offsets, 1u, NULL, 0u };

static const data_field fields_player_palette_list[] =
{
	{ "last_index", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "normal_palette", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_player_palette_list = { "player_palette_list", 0x8u, fields_player_palette_list, 2u, NULL, 0u };

static const data_field fields_player_path_step[] =
{
	{ "speed", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "x_or_wait", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "flags", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_player_path_step = { "player_path_step", 0x8u, fields_player_path_step, 4u, NULL, 0u };

static const data_field fields_propeller_machine_animation_step[] =
{
	{ "parts_6_9_frame", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "part_4_frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_propeller_machine_animation_step = { "propeller_machine_animation_step", 0x4u, fields_propeller_machine_animation_step, 2u, NULL, 0u };

static const data_field fields_ram_target_damage_step[] =
{
	{ "hits", 0x0u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "animation", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ram_target_damage_step = { "ram_target_damage_step", 0x4u, fields_ram_target_damage_step, 2u, NULL, 0u };

static const data_field fields_ram_test_pattern_bytes[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ram_test_pattern_bytes = { "ram_test_pattern_bytes", 0x1u, fields_ram_test_pattern_bytes, 1u, NULL, 0u };

static const data_field fields_ram_test_pattern_words[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ram_test_pattern_words = { "ram_test_pattern_words", 0x2u, fields_ram_test_pattern_words, 1u, NULL, 0u };

static const data_field fields_ranking_portrait_frame_list[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ranking_portrait_frame_list = { "ranking_portrait_frame_list", 0x2u, fields_ranking_portrait_frame_list, 1u, NULL, 0u };

static const data_field fields_ranking_row_number[] =
{
	{ "tens_code", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "units_code", 0x1u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ranking_row_number = { "ranking_row_number", 0x2u, fields_ranking_row_number, 2u, NULL, 0u };

static const data_field fields_restart_point[] =
{
	{ "until", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "kind", 0x2u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "screen_y", 0x3u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "x", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y_or_height", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_restart_point = { "restart_point", 0x8u, fields_restart_point, 5u, NULL, 0u };

static const data_field fields_restart_point_record[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_restart_point_record = { "restart_point_record", 0x8u, fields_restart_point_record, 1u, NULL, 0u };

static const data_field fields_ring_row[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "template_offset", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "ring_count", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "x", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "dx", 0xAu, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0xBu, 1u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ring_row = { "ring_row", 0xCu, fields_ring_row, 7u, NULL, 0u };

static const data_field fields_ring_tally_portrait[] =
{
	{ "sprite_palette", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "no_bonus_frame", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "bonus_frame", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ring_tally_portrait = { "ring_tally_portrait", 0x8u, fields_ring_tally_portrait, 4u, NULL, 0u };

static const data_field fields_ring_tally_result_faces[] =
{
	{ "no_bonus_frame", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "bonus_frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_ring_tally_result_faces = { "ring_tally_result_faces", 0x4u, fields_ring_tally_result_faces, 2u, NULL, 0u };

static const data_field fields_rising_saw_path_start[] =
{
	{ "x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "z", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_rising_saw_path_start = { "rising_saw_path_start", 0x6u, fields_rising_saw_path_start, 3u, NULL, 0u };

static const data_field fields_river_raft_entry[] =
{
	{ "distance", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "speed", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "floor_block", 0x4u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_river_raft_entry = { "river_raft_entry", 0x8u, fields_river_raft_entry, 3u, NULL, 0u };

static const data_field fields_rock_debris_piece[] =
{
	{ "sprite_flags", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "offset_x", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "offset_y", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "speed_x", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "speed_y", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "animation_offset", 0xAu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_rock_debris_piece = { "rock_debris_piece", 0xCu, fields_rock_debris_piece, 6u, NULL, 0u };

static const data_field fields_rom_check_bytes[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_rom_check_bytes = { "rom_check_bytes", 0x1u, fields_rom_check_bytes, 1u, NULL, 0u };

static const data_field fields_rom_chip_checksums[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_rom_chip_checksums = { "rom_chip_checksums", 0x2u, fields_rom_chip_checksums, 1u, NULL, 0u };

static const data_field fields_rope_bridge_rope_offset[] =
{
	{ "dx", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_rope_bridge_rope_offset = { "rope_bridge_rope_offset", 0x4u, fields_rope_bridge_rope_offset, 2u, NULL, 0u };

static const data_field fields_sand_block_part_list[] =
{
	{ "count", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "first_palette", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_sand_block_part_list = { "sand_block_part_list", 0xAu, fields_sand_block_part_list, 2u, NULL, 0u };

static const data_field fields_scene_carrier_record[] =
{
	{ "x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "z", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "speed_x", 0x6u, 4u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "speed_y", 0xAu, 4u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "speed_z", 0xEu, 4u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "end_position", 0x12u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_scene_carrier_record = { "scene_carrier_record", 0x14u, fields_scene_carrier_record, 7u, NULL, 0u };

static const data_field fields_scenery_kind_record[] =
{
	{ "sprite_flags", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_palette", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "depth_offset", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "handler", 0x8u, 4u, 0u, 1, NULL, NULL, NULL, 1u },
};
const data_struct data_struct_scenery_kind_record = { "scenery_kind_record", 0xCu, fields_scenery_kind_record, 5u, NULL, 0u };

static const data_field fields_screen_edge_push[] =
{
	{ "limit_direction", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "push_direction", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_screen_edge_push = { "screen_edge_push", 0x4u, fields_screen_edge_push, 2u, NULL, 0u };

static const data_field fields_screen_point[] =
{
	{ "x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_screen_point = { "screen_point", 0x4u, fields_screen_point, 2u, NULL, 0u };

static const data_field fields_screen_sign_kind[] =
{
	{ "sprite_frame", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "duration", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "palette_list_offset", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_screen_sign_kind = { "screen_sign_kind", 0x6u, fields_screen_sign_kind, 3u, NULL, 0u };

static const data_field fields_scroll_mode_step[] =
{
	{ "mode", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "duration", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_scroll_mode_step = { "scroll_mode_step", 0x4u, fields_scroll_mode_step, 2u, NULL, 0u };

static const data_field fields_scroll_quadrant_sines[] =
{
	{ "element", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_scroll_quadrant_sines = { "scroll_quadrant_sines", 0x2u, fields_scroll_quadrant_sines, 1u, NULL, 0u };

static const data_field fields_section_camera_limits[] =
{
	{ "element", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_section_camera_limits = { "section_camera_limits", 0x2u, fields_section_camera_limits, 1u, NULL, 0u };

static const data_field fields_section_directions[] =
{
	{ "element", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_section_directions = { "section_directions", 0x2u, fields_section_directions, 1u, NULL, 0u };

static const data_field fields_section_end_positions[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_section_end_positions = { "section_end_positions", 0x2u, fields_section_end_positions, 1u, NULL, 0u };

static const data_field fields_section_follow_speeds[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_section_follow_speeds = { "section_follow_speeds", 0x1u, fields_section_follow_speeds, 1u, NULL, 0u };

static const data_field fields_section_scroll_speeds[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_section_scroll_speeds = { "section_scroll_speeds", 0x1u, fields_section_scroll_speeds, 1u, NULL, 0u };

static const data_field fields_section_values[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_section_values = { "section_values", 0x2u, fields_section_values, 1u, NULL, 0u };

static const data_field fields_shocked_palette_row[] =
{
	{ "palettes", 0x0u, 2u, 0u, 8, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_shocked_palette_row = { "shocked_palette_row", 0x10u, fields_shocked_palette_row, 1u, NULL, 0u };

static const data_field fields_sign_kind[] =
{
	{ "z", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "duration", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "palette_list_offset", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "handler", 0x8u, 4u, 0u, 1, NULL, NULL, NULL, 1u },
};
const data_struct data_struct_sign_kind = { "sign_kind", 0xCu, fields_sign_kind, 5u, NULL, 0u };

static const data_field fields_sine_and_cosine[] =
{
	{ "sine", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "cosine", 0x200u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_sine_and_cosine = { "sine_and_cosine", 0x202u, fields_sine_and_cosine, 2u, NULL, 0u };

static const data_field fields_sink_swirl_effect[] =
{
	{ "depth_offset", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "streak_animation", 0x2u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "puff_animation", 0x6u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_sink_swirl_effect = { "sink_swirl_effect", 0xAu, fields_sink_swirl_effect, 3u, NULL, 0u };

static const data_field fields_sinkhole_growth[] =
{
	{ "zoom_step", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "open_delay", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_sinkhole_growth = { "sinkhole_growth", 0x4u, fields_sinkhole_growth, 2u, NULL, 0u };

static const data_field fields_slope_speed_pair[] =
{
	{ "speed_factor", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "direction", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_slope_speed_pair = { "slope_speed_pair", 0x4u, fields_slope_speed_pair, 2u, NULL, 0u };

static const data_field fields_sound_command_bytes[] =
{
	{ "group", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "number", 0x1u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_sound_command_bytes = { "sound_command_bytes", 0x2u, fields_sound_command_bytes, 2u, NULL, 0u };

static const data_field fields_spike_panel_part_offset[] =
{
	{ "dx", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dz", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_spike_panel_part_offset = { "spike_panel_part_offset", 0x6u, fields_spike_panel_part_offset, 3u, NULL, 0u };

static const data_field fields_spike_panel_screen_offset[] =
{
	{ "dx", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dy", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_spike_panel_screen_offset = { "spike_panel_screen_offset", 0x4u, fields_spike_panel_screen_offset, 2u, NULL, 0u };

static const data_field fields_spiked_disc_hold_offset[] =
{
	{ "dx", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "dz", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_spiked_disc_hold_offset = { "spiked_disc_hold_offset", 0x4u, fields_spiked_disc_hold_offset, 2u, NULL, 0u };

static const data_field fields_spiked_roller_chase_step[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "screen_threshold", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "catch_up_factor", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "base_speed", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "wait", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_spiked_roller_chase_step = { "spiked_roller_chase_step", 0xAu, fields_spiked_roller_chase_step, 5u, NULL, 0u };

static const data_field fields_spiked_roller_event[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "test", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "coordinate", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "state", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_spiked_roller_event = { "spiked_roller_event", 0x8u, fields_spiked_roller_event, 4u, NULL, 0u };

static const data_field fields_spiked_roller_kind[] =
{
	{ "part_count", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "layout", 0x1u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "first_state", 0x3u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "back_zone", 0x5u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_spiked_roller_kind = { "spiked_roller_kind", 0x7u, fields_spiked_roller_kind, 4u, NULL, 0u };

static const data_field fields_spiked_roller_layout[] =
{
	{ "step_x", 0x0u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "step_y", 0x1u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_spiked_roller_layout = { "spiked_roller_layout", 0x10u, fields_spiked_roller_layout, 2u, NULL, 0u };

static const data_field fields_spiked_roller_part[] =
{
	{ "sprite_flags", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "hitbox_size_x", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "hitbox_size_y", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "path_direction", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "flags", 0x8u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "hitbox_offset_x", 0xCu, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "hitbox_offset_y", 0xDu, 1u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_spiked_roller_part = { "spiked_roller_part", 0xEu, fields_spiked_roller_part, 7u, NULL, 0u };

static const data_field fields_spiked_roller_start_frames[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_spiked_roller_start_frames = { "spiked_roller_start_frames", 0x1u, fields_spiked_roller_start_frames, 1u, NULL, 0u };

static const data_field fields_sprite_buffer_swap[] =
{
	{ "back_buffer_offset", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "list_jump", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_sprite_buffer_swap = { "sprite_buffer_swap", 0x4u, fields_sprite_buffer_swap, 2u, NULL, 0u };

static const data_field fields_sprite_control_settings[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_sprite_control_settings = { "sprite_control_settings", 0x1u, fields_sprite_control_settings, 1u, NULL, 0u };

static const data_field fields_sprite_cycle_palettes[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_sprite_cycle_palettes = { "sprite_cycle_palettes", 0x2u, fields_sprite_cycle_palettes, 1u, NULL, 0u };

static const data_field fields_sprite_frame_numbers[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_sprite_frame_numbers = { "sprite_frame_numbers", 0x2u, fields_sprite_frame_numbers, 1u, NULL, 0u };

static const data_field fields_sprite_frame_record[] =
{
	{ "width", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "height", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "bank_bits", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "address", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_sprite_frame_record = { "sprite_frame_record", 0x8u, fields_sprite_frame_record, 4u, NULL, 0u };

static const data_field fields_sprite_palette_cycle[] =
{
	{ "last_index", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "palettes", 0x2u, 2u, 0u, -1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_sprite_palette_cycle = { "sprite_palette_cycle", 0x2u, fields_sprite_palette_cycle, 2u, NULL, 0u };

static const data_field fields_sprite_string_chars[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_sprite_string_chars = { "sprite_string_chars", 0x1u, fields_sprite_string_chars, 1u, NULL, 0u };

static const data_field fields_stage_03_floor_block_animation[] =
{
	{ "last_frame", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "first_frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_03_floor_block_animation = { "stage_03_floor_block_animation", 0x8u, fields_stage_03_floor_block_animation, 2u, NULL, 0u };

static const data_field fields_stage_03_floor_block_kind[] =
{
	{ "shape", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "fall_flag", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_03_floor_block_kind = { "stage_03_floor_block_kind", 0x4u, fields_stage_03_floor_block_kind, 2u, NULL, 0u };

static const data_field fields_stage_03_floor_block_shape[] =
{
	{ "sprite_offset_x", 0x0u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_offset_y", 0x1u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "depth_offset", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_03_floor_block_shape = { "stage_03_floor_block_shape", 0x4u, fields_stage_03_floor_block_shape, 3u, NULL, 0u };

static const data_field fields_stage_06_lightning_strike[] =
{
	{ "strike_time", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "screen_x", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "screen_y", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "animation", 0x6u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_06_lightning_strike = { "stage_06_lightning_strike", 0xAu, fields_stage_06_lightning_strike, 4u, NULL, 0u };

static const data_field fields_stage_event[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "next_game_mode", 0x2u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_event = { "stage_event", 0x4u, fields_stage_event, 2u, NULL, 0u };

static const data_field fields_stage_goal[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "direction", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "line", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "exit_path", 0x6u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_goal = { "stage_goal", 0xCu, fields_stage_goal, 4u, NULL, 0u };

static const data_field fields_stage_goal_line_range[] =
{
	{ "line_min", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "line_max", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_goal_line_range = { "stage_goal_line_range", 0x4u, fields_stage_goal_line_range, 2u, NULL, 0u };

static const data_field fields_stage_link_point[] =
{
	{ "from_block", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "to_block", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_link_point = { "stage_link_point", 0x4u, fields_stage_link_point, 2u, NULL, 0u };

static const data_field fields_stage_name_banner[] =
{
	{ "screen_x", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "screen_y", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_name_banner = { "stage_name_banner", 0x4u, fields_stage_name_banner, 2u, NULL, 0u };

static const data_field fields_stage_object_record[] =
{
	{ "sprite_flags", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_palette", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "handler", 0x6u, 4u, 0u, 1, NULL, NULL, NULL, 1u },
	{ "animation", 0xAu, 4u, 0u, 1, NULL, "rom", NULL, 0u },
	{ "hitbox_size_x", 0xEu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "hitbox_size_y", 0x10u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_offset_x", 0x12u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_offset_y", 0x13u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "depth_offset", 0x14u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_object_record = { "stage_object_record", 0x16u, fields_stage_object_record, 10u, NULL, 0u };

static const data_field fields_stage_object_record_2[] =
{
	{ "sprite_flags", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_palette", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "handler", 0x6u, 4u, 0u, 1, NULL, NULL, NULL, 1u },
	{ "animation", 0xAu, 4u, 0u, 1, NULL, "rom", NULL, 0u },
	{ "odd_member_animation", 0xEu, 4u, 0u, 1, NULL, "rom", NULL, 0u },
	{ "hitbox_size_x", 0x12u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "hitbox_size_y", 0x14u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "depth_offset", 0x16u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_object_record_2 = { "stage_object_record_2", 0x18u, fields_stage_object_record_2, 9u, NULL, 0u };

static const data_field fields_stage_object_template[] =
{
	{ "sprite_flags", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_frame", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_palette", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "hitbox_size_x", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "hover_height", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "animation_speed", 0xAu, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "animation_timer", 0xBu, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "animation_frame", 0xCu, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "kind", 0xDu, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "animation", 0xEu, 4u, 0u, 1, NULL, "rom", NULL, 0u },
	{ "handler", 0x12u, 4u, 0u, 1, NULL, NULL, NULL, 1u },
	{ "sprite_offset_x", 0x16u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_offset_y", 0x17u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "hitbox_height", 0x18u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_object_template = { "stage_object_template", 0x1Au, fields_stage_object_template, 14u, NULL, 0u };

static const data_field fields_stage_palette[] =
{
	{ "source", 0x0u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "halfword_count", 0x4u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_palette = { "stage_palette", 0x8u, fields_stage_palette, 2u, NULL, 0u };

static const data_field fields_stage_section_list_offsets[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, "section_values@", NULL, 0u },
};
const data_struct data_struct_stage_section_list_offsets = { "stage_section_list_offsets", 0x2u, fields_stage_section_list_offsets, 1u, NULL, 0u };

static const data_field fields_stage_start_point[] =
{
	{ "spacing_shift", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "x", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_start_point = { "stage_start_point", 0x6u, fields_stage_start_point, 3u, NULL, 0u };

static const data_field fields_stage_start_tile_sets[] =
{
	{ "element", 0x0u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stage_start_tile_sets = { "stage_start_tile_sets", 0x4u, fields_stage_start_tile_sets, 1u, NULL, 0u };

static const data_field fields_start_prompt_text_offsets[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_start_prompt_text_offsets = { "start_prompt_text_offsets", 0x2u, fields_start_prompt_text_offsets, 1u, NULL, 0u };

static const data_field fields_stone_block_position[] =
{
	{ "x", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "z", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "depth_offset", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_stone_block_position = { "stone_block_position", 0x8u, fields_stone_block_position, 4u, NULL, 0u };

static const data_field fields_string_record[] =
{
	{ "x", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "palette", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "scale", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_string_record = { "string_record", 0x8u, fields_string_record, 4u, NULL, 0u };

static const data_field fields_struggle_animation_pointers[] =
{
	{ "element", 0x0u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_struggle_animation_pointers = { "struggle_animation_pointers", 0x4u, fields_struggle_animation_pointers, 1u, NULL, 0u };

static const data_field fields_teeter_animation_offsets[] =
{
	{ "offsets", 0x0u, 2u, 0u, 2, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_teeter_animation_offsets = { "teeter_animation_offsets", 0x4u, fields_teeter_animation_offsets, 1u, NULL, 0u };

static const data_field fields_teeter_record[] =
{
	{ "first_frame", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_teeter_record = { "teeter_record", 0x2u, fields_teeter_record, 1u, NULL, 0u };

static const data_field fields_test_cursor_characters[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_test_cursor_characters = { "test_cursor_characters", 0x1u, fields_test_cursor_characters, 1u, NULL, 0u };

static const data_field fields_text_cell_position[] =
{
	{ "column", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "row", 0x1u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_text_cell_position = { "text_cell_position", 0x2u, fields_text_cell_position, 2u, NULL, 0u };

static const data_field fields_text_layer_string[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_text_layer_string = { "text_layer_string", 0x1u, fields_text_layer_string, 1u, NULL, 0u };

static const data_field fields_tile_bank_selects[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_tile_bank_selects = { "tile_bank_selects", 0x1u, fields_tile_bank_selects, 1u, NULL, 0u };

static const data_field fields_tile_set_vram_scripts[] =
{
	{ "element", 0x0u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_tile_set_vram_scripts = { "tile_set_vram_scripts", 0x4u, fields_tile_set_vram_scripts, 1u, NULL, 0u };

static const data_field fields_tilemap_long_skip[] =
{
	{ "cells", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_tilemap_long_skip = { "tilemap_long_skip", 0x2u, fields_tilemap_long_skip, 1u, NULL, 0u };

static const data_field fields_tilemap_skip[] =
{
	{ "cells", 0x0u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_tilemap_skip = { "tilemap_skip", 0x1u, fields_tilemap_skip, 1u, NULL, 0u };

static const data_field fields_timed_spawn[] =
{
	{ "time", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "handler_offset", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_timed_spawn = { "timed_spawn", 0x4u, fields_timed_spawn, 2u, NULL, 0u };

static const data_field fields_title_smoke_puff_sprites[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_title_smoke_puff_sprites = { "title_smoke_puff_sprites", 0x2u, fields_title_smoke_puff_sprites, 1u, NULL, 0u };

static const data_field fields_title_sonic_loop_codes[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_title_sonic_loop_codes = { "title_sonic_loop_codes", 0x1u, fields_title_sonic_loop_codes, 1u, NULL, 0u };

static const data_field fields_title_wave_sines[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_title_wave_sines = { "title_wave_sines", 0x2u, fields_title_wave_sines, 1u, NULL, 0u };

static const data_field fields_tornado_hazard[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "coordinate", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_tornado_hazard = { "tornado_hazard", 0x4u, fields_tornado_hazard, 2u, NULL, 0u };

static const data_field fields_tornado_path_step[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "coordinate", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "screen_threshold", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "catch_up_factor", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "base_speed", 0x8u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "wait", 0xAu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "direction", 0xCu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_tornado_path_step = { "tornado_path_step", 0xEu, fields_tornado_path_step, 7u, NULL, 0u };

static const data_field fields_tornado_start_record[] =
{
	{ "x", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "hazard_list_offset", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "whirlwind_list_offset", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_tornado_start_record = { "tornado_start_record", 0x8u, fields_tornado_start_record, 4u, NULL, 0u };

static const data_field fields_type_spawn_record[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "projected_x", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "projected_y", 0x4u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "z", 0x6u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "object_type", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "spawn_arg_1", 0xAu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "spawn_arg_2", 0xCu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_type_spawn_record = { "type_spawn_record", 0xEu, fields_type_spawn_record, 7u, NULL, 0u };

static const data_field fields_video_register_defaults_tail[] =
{
	{ "text_backdrop_control", 0x0u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "bitmap_scroll", 0x4u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "bitmap_control", 0x8u, 4u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_video_register_defaults_tail = { "video_register_defaults_tail", 0xCu, fields_video_register_defaults_tail, 3u, NULL, 0u };

static const data_field fields_vram_script[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_vram_script = { "vram_script", 0x1u, fields_vram_script, 1u, NULL, 0u };

static const data_field fields_vram_script_address[] =
{
	{ "cell", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_vram_script_address = { "vram_script_address", 0x2u, fields_vram_script_address, 1u, NULL, 0u };

static const data_field fields_vram_script_byte_cells[] =
{
	{ "count", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "high_byte", 0x1u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_vram_script_byte_cells = { "vram_script_byte_cells", 0x2u, fields_vram_script_byte_cells, 2u, NULL, 0u };

static const data_field fields_vram_script_cell_run[] =
{
	{ "count", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "cell", 0x1u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_vram_script_cell_run = { "vram_script_cell_run", 0x3u, fields_vram_script_cell_run, 2u, NULL, 0u };

static const data_field fields_vram_script_cells[] =
{
	{ "element", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_vram_script_cells = { "vram_script_cells", 0x2u, fields_vram_script_cells, 1u, NULL, 0u };

static const data_field fields_vram_script_low_bytes[] =
{
	{ "element", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_vram_script_low_bytes = { "vram_script_low_bytes", 0x1u, fields_vram_script_low_bytes, 1u, NULL, 0u };

static const data_field fields_vram_script_page_clear[] =
{
	{ "cell", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "pages", 0x2u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_vram_script_page_clear = { "vram_script_page_clear", 0x3u, fields_vram_script_page_clear, 2u, NULL, 0u };

static const data_field fields_vram_script_word_cells[] =
{
	{ "count", 0x0u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_vram_script_word_cells = { "vram_script_word_cells", 0x1u, fields_vram_script_word_cells, 1u, NULL, 0u };

static const data_field fields_wall_kind_offsets[] =
{
	{ "hitbox_offset_x", 0x0u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "hitbox_offset_y", 0x1u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_offset_x", 0x2u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "sprite_offset_y", 0x3u, 1u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "direction", 0x4u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_wall_kind_offsets = { "wall_kind_offsets", 0x6u, fields_wall_kind_offsets, 5u, NULL, 0u };

static const data_field fields_wall_kind_parts[] =
{
	{ "size_x", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "size_y", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "palette", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "part_step_x", 0x6u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "part_step_y", 0x7u, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "part_sprite", 0x8u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "second_offset_x", 0xAu, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "second_offset_y", 0xBu, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "second_sprite", 0xCu, 2u, 1u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_wall_kind_parts = { "wall_kind_parts", 0xEu, fields_wall_kind_parts, 9u, NULL, 0u };

static const data_field fields_wall_spawn[] =
{
	{ "position", 0x0u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "end_position", 0x2u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "x", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "y", 0x6u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "z", 0x8u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "kind", 0xAu, 2u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "part_count", 0xCu, 1u, 0u, 1, NULL, NULL, NULL, 0u },
	{ "depth_from_next", 0xDu, 1u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_wall_spawn = { "wall_spawn", 0xEu, fields_wall_spawn, 8u, NULL, 0u };

static const data_field fields_wipe_window[] =
{
	{ "left", 0x0u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "top", 0x2u, 2u, 1u, 1, NULL, NULL, NULL, 0u },
	{ "frames", 0x4u, 2u, 0u, 1, NULL, NULL, NULL, 0u },
};
const data_struct data_struct_wipe_window = { "wipe_window", 0x6u, fields_wipe_window, 3u, NULL, 0u };

const data_struct *const game_data_structs[] =
{
	&data_struct_animation_step,
	&data_struct_back_zone_record,
	&data_struct_biting_head_bite_step,
	&data_struct_biting_head_path_entry,
	&data_struct_biting_head_path_start,
	&data_struct_block_tile_sets,
	&data_struct_boot_register_values,
	&data_struct_brick_dust_puff,
	&data_struct_brick_look,
	&data_struct_brick_wall_brick,
	&data_struct_bridge_fire_script_entry,
	&data_struct_bridge_sag_depths,
	&data_struct_burning_boulder_flame_offset,
	&data_struct_burning_boulder_record,
	&data_struct_cage_bar_animation,
	&data_struct_character_bit_numbers,
	&data_struct_chase_step_at_scroll,
	&data_struct_chase_step_with_limit,
	&data_struct_chooser_voice_row,
	&data_struct_coin_setting_value,
	&data_struct_crawler_piece_offset,
	&data_struct_crawler_walk_row,
	&data_struct_credit_part,
	&data_struct_crt_test_color_bar_row,
	&data_struct_crt_test_line,
	&data_struct_debris_path_step,
	&data_struct_default_ranking_record,
	&data_struct_demo_header,
	&data_struct_demo_trackball_deltas,
	&data_struct_door_fragment,
	&data_struct_door_roller_spawn,
	&data_struct_dust_cloud_frame,
	&data_struct_edge_hang_animations,
	&data_struct_edge_voice_scroll_range,
	&data_struct_eggman_speech_arguments,
	&data_struct_eggman_speech_step,
	&data_struct_ending_explosion_frame,
	&data_struct_ending_music_cue,
	&data_struct_ending_sprite_frames,
	&data_struct_ending_timed_frame,
	&data_struct_ending_timed_palette,
	&data_struct_ending_tower_frame,
	&data_struct_event_0f_message,
	&data_struct_event_1a_scroll_step,
	&data_struct_fall_sprite_priority_sides,
	&data_struct_falling_ember_speed,
	&data_struct_falling_rock,
	&data_struct_fast_scroll_starts,
	&data_struct_fence_offset,
	&data_struct_fence_post_box,
	&data_struct_fence_post_box_offset,
	&data_struct_fire_front_path_start,
	&data_struct_fire_vent_spawn,
	&data_struct_fireball_emitter_list,
	&data_struct_fireball_shot,
	&data_struct_fireball_type,
	&data_struct_flagged_animation_start,
	&data_struct_flagged_step,
	&data_struct_flame_machine_arm_sway,
	&data_struct_flame_machine_offset,
	&data_struct_floor_attribute_record,
	&data_struct_floor_block,
	&data_struct_floor_block_type,
	&data_struct_floor_outline,
	&data_struct_floor_outline_corner,
	&data_struct_floor_outline_list,
	&data_struct_floor_slope,
	&data_struct_floor_type_player_state,
	&data_struct_font_rows_1bpp,
	&data_struct_font_rows_2bpp,
	&data_struct_formatted_text,
	&data_struct_fraction_font_row_longs,
	&data_struct_frame_animation,
	&data_struct_geyser_front_record,
	&data_struct_geyser_line_start,
	&data_struct_geyser_line_step,
	&data_struct_geyser_rise_step,
	&data_struct_geyser_row_delay_choice,
	&data_struct_grate_debris_piece,
	&data_struct_grate_step_debris_list,
	&data_struct_group_leader_hold_record,
	&data_struct_group_slot_trigger_record,
	&data_struct_group_spawn_record,
	&data_struct_handler_spawn_record,
	&data_struct_hitbox_offset_pair,
	&data_struct_hitbox_size_and_offset,
	&data_struct_hitbox_size_pair,
	&data_struct_how_to_play_button_press,
	&data_struct_hud_cycle_palettes,
	&data_struct_hud_palette_cycle,
	&data_struct_hud_portrait_sprite,
	&data_struct_hud_step_list,
	&data_struct_ice_leader_spawn,
	&data_struct_icicle_dropper_record,
	&data_struct_icicle_dropper_step,
	&data_struct_input_test_bit_numbers,
	&data_struct_input_test_cursor_limits,
	&data_struct_input_test_texts,
	&data_struct_knocked_out_entry,
	&data_struct_lava_steam_puff_offset,
	&data_struct_layer_blend_list,
	&data_struct_layer_blend_record,
	&data_struct_leader_spawn,
	&data_struct_line_direction_step,
	&data_struct_listed_geyser,
	&data_struct_machine_fire_script_step,
	&data_struct_machine_fireball_spawn,
	&data_struct_machine_fireball_spawns,
	&data_struct_map_eggman_gestures,
	&data_struct_map_icon_position,
	&data_struct_map_marker_blink,
	&data_struct_map_marker_layout,
	&data_struct_memory_test_result_offsets,
	&data_struct_message_box_kind,
	&data_struct_metal_wall_part_offset,
	&data_struct_metal_wall_part_sprites,
	&data_struct_nbg3_block_pages,
	&data_struct_nbg3_quadrants,
	&data_struct_nbg_layer_priorities,
	&data_struct_object_pair_template,
	&data_struct_object_start_handlers,
	&data_struct_object_start_list,
	&data_struct_object_start_place,
	&data_struct_object_type_record,
	&data_struct_opening_scene_position,
	&data_struct_palette_list_entry,
	&data_struct_palette_load_list,
	&data_struct_palette_pens_1_15,
	&data_struct_palette_repeat_counts,
	&data_struct_palette_repeat_source,
	&data_struct_part_list_offsets,
	&data_struct_placed_text,
	&data_struct_player_bounce_record,
	&data_struct_player_facing_animation_offsets,
	&data_struct_player_palette_list,
	&data_struct_player_path_step,
	&data_struct_propeller_machine_animation_step,
	&data_struct_ram_target_damage_step,
	&data_struct_ram_test_pattern_bytes,
	&data_struct_ram_test_pattern_words,
	&data_struct_ranking_portrait_frame_list,
	&data_struct_ranking_row_number,
	&data_struct_restart_point,
	&data_struct_restart_point_record,
	&data_struct_ring_row,
	&data_struct_ring_tally_portrait,
	&data_struct_ring_tally_result_faces,
	&data_struct_rising_saw_path_start,
	&data_struct_river_raft_entry,
	&data_struct_rock_debris_piece,
	&data_struct_rom_check_bytes,
	&data_struct_rom_chip_checksums,
	&data_struct_rope_bridge_rope_offset,
	&data_struct_sand_block_part_list,
	&data_struct_scene_carrier_record,
	&data_struct_scenery_kind_record,
	&data_struct_screen_edge_push,
	&data_struct_screen_point,
	&data_struct_screen_sign_kind,
	&data_struct_scroll_mode_step,
	&data_struct_scroll_quadrant_sines,
	&data_struct_section_camera_limits,
	&data_struct_section_directions,
	&data_struct_section_end_positions,
	&data_struct_section_follow_speeds,
	&data_struct_section_scroll_speeds,
	&data_struct_section_values,
	&data_struct_shocked_palette_row,
	&data_struct_sign_kind,
	&data_struct_sine_and_cosine,
	&data_struct_sink_swirl_effect,
	&data_struct_sinkhole_growth,
	&data_struct_slope_speed_pair,
	&data_struct_sound_command_bytes,
	&data_struct_spike_panel_part_offset,
	&data_struct_spike_panel_screen_offset,
	&data_struct_spiked_disc_hold_offset,
	&data_struct_spiked_roller_chase_step,
	&data_struct_spiked_roller_event,
	&data_struct_spiked_roller_kind,
	&data_struct_spiked_roller_layout,
	&data_struct_spiked_roller_part,
	&data_struct_spiked_roller_start_frames,
	&data_struct_sprite_buffer_swap,
	&data_struct_sprite_control_settings,
	&data_struct_sprite_cycle_palettes,
	&data_struct_sprite_frame_numbers,
	&data_struct_sprite_frame_record,
	&data_struct_sprite_palette_cycle,
	&data_struct_sprite_string_chars,
	&data_struct_stage_03_floor_block_animation,
	&data_struct_stage_03_floor_block_kind,
	&data_struct_stage_03_floor_block_shape,
	&data_struct_stage_06_lightning_strike,
	&data_struct_stage_event,
	&data_struct_stage_goal,
	&data_struct_stage_goal_line_range,
	&data_struct_stage_link_point,
	&data_struct_stage_name_banner,
	&data_struct_stage_object_record,
	&data_struct_stage_object_record_2,
	&data_struct_stage_object_template,
	&data_struct_stage_palette,
	&data_struct_stage_section_list_offsets,
	&data_struct_stage_start_point,
	&data_struct_stage_start_tile_sets,
	&data_struct_start_prompt_text_offsets,
	&data_struct_stone_block_position,
	&data_struct_string_record,
	&data_struct_struggle_animation_pointers,
	&data_struct_teeter_animation_offsets,
	&data_struct_teeter_record,
	&data_struct_test_cursor_characters,
	&data_struct_text_cell_position,
	&data_struct_text_layer_string,
	&data_struct_tile_bank_selects,
	&data_struct_tile_set_vram_scripts,
	&data_struct_tilemap_long_skip,
	&data_struct_tilemap_skip,
	&data_struct_timed_spawn,
	&data_struct_title_smoke_puff_sprites,
	&data_struct_title_sonic_loop_codes,
	&data_struct_title_wave_sines,
	&data_struct_tornado_hazard,
	&data_struct_tornado_path_step,
	&data_struct_tornado_start_record,
	&data_struct_type_spawn_record,
	&data_struct_video_register_defaults_tail,
	&data_struct_vram_script,
	&data_struct_vram_script_address,
	&data_struct_vram_script_byte_cells,
	&data_struct_vram_script_cell_run,
	&data_struct_vram_script_cells,
	&data_struct_vram_script_low_bytes,
	&data_struct_vram_script_page_clear,
	&data_struct_vram_script_word_cells,
	&data_struct_wall_kind_offsets,
	&data_struct_wall_kind_parts,
	&data_struct_wall_spawn,
	&data_struct_wipe_window,
};

const size_t game_data_struct_count = 240;

const data_table game_table_layouts[] =
{
	{ "system_mode_handlers", 0x000594u, 4u, 0u, 0u, NULL, NULL },
	{ "attract_sequence", 0x0005B4u, 1u, 0u, 0u, NULL, NULL },
	{ "mixer_defaults", 0x0005BCu, 2u, 0u, 0u, NULL, NULL },
	{ "mixer_default_nbg0", 0x0005DEu, 2u, 0u, 0u, NULL, NULL },
	{ "mixer_default_nbg3", 0x0005E4u, 2u, 0u, 0u, NULL, NULL },
	{ "player_objects", 0x002405u, 0u, 0u, 0u, NULL, NULL },
	{ "player_objects_alt", 0x00241Fu, 0u, 0u, 0u, NULL, NULL },
	{ "stage_events", 0x002492u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_link_points", 0x002520u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_order", 0x002639u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_select_cleared_values", 0x00265Bu, 2u, 0u, 0u, NULL, NULL },
	{ "stage_start_sounds", 0x002681u, 1u, 0u, 0u, NULL, NULL },
	{ "stage_layer_blending", 0x002694u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_name_banners", 0x0026CFu, 2u, 0u, 0u, NULL, NULL },
	{ "cleared_banner_x", 0x0026F5u, 2u, 0u, 0u, NULL, NULL },
	{ "cleared_banner_y", 0x0026F7u, 2u, 0u, 0u, NULL, NULL },
	{ "cleared_banner_animation", 0x0026F9u, 0u, 0u, 0u, NULL, NULL },
	{ "banner_letter_animation", 0x00279Du, 0u, 0u, 0u, NULL, NULL },
	{ "banner_sparkle_animation", 0x0027BDu, 0u, 0u, 0u, NULL, NULL },
	{ "floor_4_slow_run_steps", 0x0050AFu, 1u, 0u, 0u, NULL, NULL },
	{ "player_effect_animation", 0x009BF7u, 0u, 0u, 0u, NULL, NULL },
	{ "floor_8_idle_animation_sonic", 0x009C05u, 0u, 0u, 0u, NULL, NULL },
	{ "floor_8_escape_animation_sonic", 0x009C13u, 0u, 0u, 0u, NULL, NULL },
	{ "floor_8_idle_animation_ray", 0x009C1Du, 0u, 0u, 0u, NULL, NULL },
	{ "floor_8_escape_animation_ray", 0x009C2Bu, 0u, 0u, 0u, NULL, NULL },
	{ "floor_8_idle_animation_mighty", 0x009C35u, 0u, 0u, 0u, NULL, NULL },
	{ "floor_8_escape_animation_mighty", 0x009C43u, 0u, 0u, 0u, NULL, NULL },
	{ "flail_animation_sonic", 0x009C4Du, 0u, 0u, 0u, NULL, NULL },
	{ "flail_animation_ray", 0x009C6Fu, 0u, 0u, 0u, NULL, NULL },
	{ "flail_animation_mighty", 0x009C91u, 0u, 0u, 0u, NULL, NULL },
	{ "object_climb_animation_sonic", 0x009CB3u, 0u, 0u, 0u, NULL, NULL },
	{ "object_climb_animation_ray_2", 0x009CC1u, 0u, 0u, 0u, NULL, NULL },
	{ "object_climb_animation_ray", 0x009CCFu, 0u, 0u, 0u, NULL, NULL },
	{ "object_climb_animation_mighty", 0x009CDDu, 0u, 0u, 0u, NULL, NULL },
	{ "hud_name_positions_3p", 0x00CD12u, 2u, 0u, 0u, NULL, NULL },
	{ "hud_name_positions_2p", 0x00CD18u, 2u, 0u, 0u, NULL, NULL },
	{ "hud_gauge_ring_palettes", 0x00CD37u, 0u, 0u, 0u, NULL, NULL },
	{ "hud_gauge_hit_palettes", 0x00CD4Du, 0u, 0u, 0u, NULL, NULL },
	{ "hud_gauge_low_health_palettes", 0x00CD55u, 0u, 0u, 0u, NULL, NULL },
	{ "hud_portrait_hurt_palettes_sonic", 0x00CD63u, 0u, 0u, 0u, NULL, NULL },
	{ "hud_portrait_hurt_palettes_ray", 0x00CD6Bu, 0u, 0u, 0u, NULL, NULL },
	{ "hud_portrait_hurt_palettes_mighty", 0x00CD73u, 0u, 0u, 0u, NULL, NULL },
	{ "hud_portrait_low_health_palettes_sonic", 0x00CD7Bu, 0u, 0u, 0u, NULL, NULL },
	{ "hud_portrait_low_health_palettes_ray", 0x00CD89u, 0u, 0u, 0u, NULL, NULL },
	{ "hud_portrait_low_health_palettes_mighty", 0x00CD97u, 0u, 0u, 0u, NULL, NULL },
	{ "sink_depth_limits", 0x00E453u, 2u, 1u, 0u, NULL, NULL },
	{ "climb_zone_effect_animation", 0x00E459u, 0u, 0u, 0u, NULL, NULL },
	{ "intro_marker_animation", 0x00E46Du, 0u, 0u, 0u, NULL, NULL },
	{ "vine_scroll_stop_player_blocks", 0x00F07Bu, 4u, 0u, 0u, NULL, "player" },
	{ "spike_panel_frame_sequence", 0x00F46Bu, 1u, 0u, 0u, NULL, NULL },
	{ "spike_panel_step_durations", 0x00F474u, 2u, 0u, 0u, NULL, NULL },
	{ "spike_panel_head_offsets", 0x00F486u, 0u, 0u, 0u, &data_struct_spike_panel_screen_offset, NULL },
	{ "spike_panel_head_sprites", 0x00F49Eu, 2u, 0u, 0u, NULL, NULL },
	{ "spike_panel_part_1_offsets", 0x00F4DAu, 0u, 0u, 0u, &data_struct_spike_panel_part_offset, NULL },
	{ "spike_panel_part_1_sprite_flags", 0x00F4FEu, 2u, 0u, 0u, NULL, NULL },
	{ "spike_panel_part_1_sprites", 0x00F50Au, 2u, 0u, 0u, NULL, NULL },
	{ "spike_panel_part_2_offsets", 0x00F516u, 0u, 0u, 0u, &data_struct_spike_panel_screen_offset, NULL },
	{ "spike_panel_part_2_sprites", 0x00F52Eu, 2u, 0u, 0u, NULL, NULL },
	{ "electric_pole_rise_frames", 0x00F736u, 1u, 0u, 0u, NULL, NULL },
	{ "electric_pole_sprites", 0x00F741u, 2u, 0u, 0u, NULL, NULL },
	{ "electric_pole_front_spark_sprites", 0x00F751u, 2u, 0u, 0u, NULL, NULL },
	{ "electric_pole_side_spark_sprites", 0x00F75Fu, 2u, 0u, 0u, NULL, NULL },
	{ "electric_pole_side_spark_offsets_x", 0x00F779u, 2u, 1u, 0u, NULL, NULL },
	{ "metal_wall_part_tables", 0x00FB08u, 4u, 0u, 0u, NULL, "metal_wall_part_sprites" },
	{ "metal_wall_sprites", 0x00FB20u, 2u, 0u, 0u, NULL, NULL },
	{ "metal_wall_dust_sprites", 0x00FBC0u, 2u, 0u, 0u, NULL, NULL },
	{ "metal_wall_damage_frames", 0x00FBE0u, 1u, 0u, 0u, NULL, NULL },
	{ "flame_machine_capsule_sprites", 0x01002Bu, 2u, 0u, 0u, NULL, NULL },
	{ "flame_machine_hit_palettes", 0x010045u, 2u, 0u, 0u, NULL, NULL },
	{ "flame_machine_rod_sprites", 0x010196u, 2u, 0u, 0u, NULL, NULL },
	{ "flame_machine_back_wall_offsets", 0x0101A0u, 0u, 0u, 0u, &data_struct_flame_machine_offset, NULL },
	{ "flame_machine_back_wall_frames", 0x0101B8u, 1u, 0u, 0u, NULL, NULL },
	{ "flame_machine_arm_sprites", 0x010351u, 2u, 0u, 0u, NULL, NULL },
	{ "flame_machine_arm_part_sprites", 0x01036Bu, 2u, 0u, 0u, NULL, NULL },
	{ "flame_machine_arm_frames", 0x010385u, 1u, 0u, 0u, NULL, NULL },
	{ "flame_machine_arm_sway_offsets", 0x01039Eu, 0u, 0u, 0u, &data_struct_flame_machine_arm_sway, NULL },
	{ "flame_machine_cannon_hit_palettes", 0x01042Du, 2u, 0u, 0u, NULL, NULL },
	{ "flame_machine_flame_offsets", 0x010575u, 0u, 0u, 0u, &data_struct_flame_machine_offset, NULL },
	{ "flame_machine_flame_frames", 0x01057Du, 1u, 0u, 0u, NULL, NULL },
	{ "flame_machine_flame_sprites", 0x0105F4u, 2u, 0u, 0u, NULL, NULL },
	{ "flame_machine_flame_shadow_sprites", 0x01060Au, 2u, 0u, 0u, NULL, NULL },
	{ "flame_machine_flame_directions", 0x010610u, 2u, 0u, 0u, NULL, NULL },
	{ "spiked_disc_sprites", 0x0107AFu, 2u, 0u, 0u, NULL, NULL },
	{ "spiked_disc_hold_offsets", 0x0107B7u, 0u, 0u, 0u, &data_struct_spiked_disc_hold_offset, NULL },
	{ "treadmill_belt_sprites", 0x010B84u, 2u, 0u, 0u, NULL, NULL },
	{ "treadmill_lift_forces", 0x010B94u, 4u, 0u, 0u, NULL, NULL },
	{ "treadmill_player_blocks", 0x010BD0u, 4u, 0u, 0u, NULL, "player" },
	{ "treadmill_roller_sprites", 0x010C43u, 2u, 0u, 0u, NULL, NULL },
	{ "treadmill_roller_part_sprites", 0x010C4Bu, 2u, 0u, 0u, NULL, NULL },
	{ "flame_jet_nozzle_sprites", 0x010FDAu, 2u, 0u, 0u, NULL, NULL },
	{ "flame_jet_flame_sprites", 0x0111A5u, 2u, 0u, 0u, NULL, NULL },
	{ "push_crate_break_sprites", 0x0113F9u, 2u, 0u, 0u, NULL, NULL },
	{ "push_crate_push_angles", 0x0113FFu, 4u, 0u, 0u, NULL, NULL },
	{ "ice_launcher_sprites", 0x011E18u, 2u, 0u, 0u, NULL, NULL },
	{ "ice_launcher_frame_durations", 0x011E34u, 2u, 0u, 0u, NULL, NULL },
	{ "ice_cube_speeds", 0x011E3Eu, 2u, 0u, 0u, NULL, NULL },
	{ "ice_launcher_frames", 0x011E48u, 1u, 0u, 0u, NULL, NULL },
	{ "ice_launcher_hitbox_sizes", 0x011E57u, 0u, 0u, 0u, &data_struct_hitbox_size_pair, NULL },
	{ "ice_launcher_hitbox_offsets", 0x011E8Fu, 0u, 0u, 0u, &data_struct_hitbox_offset_pair, NULL },
	{ "wall_pad_frames", 0x01205Bu, 1u, 0u, 0u, NULL, NULL },
	{ "wall_pad_sprites", 0x012066u, 2u, 0u, 0u, NULL, NULL },
	{ "wall_pad_frame_durations", 0x012070u, 2u, 0u, 0u, NULL, NULL },
	{ "whirlwind_sprites", 0x0122F1u, 2u, 0u, 0u, NULL, NULL },
	{ "whirlwind_vanish_sprites", 0x0122F9u, 2u, 0u, 0u, NULL, NULL },
	{ "centipede_head_frames", 0x012726u, 2u, 0u, 0u, NULL, NULL },
	{ "sand_puff_frames", 0x012736u, 2u, 0u, 0u, NULL, NULL },
	{ "centipede_tail_frames", 0x01273Cu, 2u, 0u, 0u, NULL, NULL },
	{ "crawler_head_frames", 0x012AD0u, 2u, 0u, 0u, NULL, NULL },
	{ "crawler_tail_frames", 0x012AD4u, 2u, 0u, 0u, NULL, NULL },
	{ "crawler_walk_steps", 0x012AD8u, 0u, 0u, 0u, &data_struct_crawler_walk_row, NULL },
	{ "crawler_segment_frames", 0x012AE4u, 2u, 0u, 0u, NULL, NULL },
	{ "crawler_collision_boxes", 0x012AF4u, 0u, 0u, 0u, &data_struct_hitbox_size_and_offset, NULL },
	{ "crawler_segment_offsets", 0x012B00u, 0u, 0u, 0u, &data_struct_crawler_piece_offset, NULL },
	{ "crawler_tail_offsets", 0x012B14u, 0u, 0u, 0u, &data_struct_crawler_piece_offset, NULL },
	{ "crawler_head_offsets", 0x012B1Cu, 0u, 0u, 0u, &data_struct_crawler_piece_offset, NULL },
	{ "eggman_booth_frames", 0x012C35u, 2u, 0u, 0u, NULL, NULL },
	{ "eggman_booth_frame_durations", 0x012C53u, 1u, 0u, 0u, NULL, NULL },
	{ "eggman_booth_steps", 0x012C62u, 1u, 0u, 0u, NULL, NULL },
	{ "wall_piece_frames", 0x012CFCu, 2u, 0u, 0u, NULL, NULL },
	{ "wall_piece_boxes", 0x012D08u, 0u, 0u, 0u, &data_struct_hitbox_size_and_offset, NULL },
	{ "shaking_block_frames", 0x012E3Cu, 2u, 0u, 0u, NULL, NULL },
	{ "shaking_block_boxes", 0x012E48u, 0u, 0u, 0u, &data_struct_hitbox_size_and_offset, NULL },
	{ "sand_rock_crumble_frames", 0x012F9Du, 2u, 0u, 0u, NULL, NULL },
	{ "snow_mound_burst_frames", 0x0131E9u, 2u, 0u, 0u, NULL, NULL },
	{ "rock_wall_break_frames", 0x0133AFu, 2u, 0u, 0u, NULL, NULL },
	{ "rock_wall_sparkle_frames", 0x0133CBu, 2u, 0u, 0u, NULL, NULL },
	{ "rock_wall_glint_steps", 0x0133FFu, 1u, 0u, 0u, NULL, NULL },
	{ "rock_wall_glint_frames", 0x013413u, 2u, 0u, 0u, NULL, NULL },
	{ "eggman_teleport_steps", 0x0134E5u, 1u, 0u, 0u, NULL, NULL },
	{ "eggman_teleport_frames", 0x013541u, 2u, 0u, 0u, NULL, NULL },
	{ "eggman_teleport_durations", 0x013581u, 2u, 0u, 0u, NULL, NULL },
	{ "sand_arch_spray_frames", 0x0138BDu, 2u, 0u, 0u, NULL, NULL },
	{ "fence_post_offsets", 0x013A65u, 0u, 0u, 0u, &data_struct_fence_offset, NULL },
	{ "fence_post_boxes", 0x013A75u, 0u, 0u, 0u, &data_struct_fence_post_box, NULL },
	{ "fence_post_box_offsets", 0x013A85u, 0u, 0u, 0u, &data_struct_fence_post_box_offset, NULL },
	{ "fence_arc_flags", 0x013A8Du, 2u, 0u, 0u, NULL, NULL },
	{ "fence_arc_offsets", 0x013A95u, 0u, 0u, 0u, &data_struct_fence_offset, NULL },
	{ "fence_arc_frames", 0x013AA5u, 2u, 0u, 0u, NULL, NULL },
	{ "mine_bubble_frames", 0x013B3Fu, 2u, 0u, 0u, NULL, NULL },
	{ "mine_bubble_frames_2", 0x013B67u, 2u, 0u, 0u, NULL, NULL },
	{ "mine_sink_steps", 0x013EC7u, 1u, 0u, 0u, NULL, NULL },
	{ "mine_frames", 0x013ECFu, 2u, 0u, 0u, NULL, NULL },
	{ "underwater_explosion_frames", 0x013ED9u, 2u, 0u, 0u, NULL, NULL },
	{ "underwater_explosion_durations", 0x013F05u, 1u, 0u, 0u, NULL, NULL },
	{ "mine_flash_steps", 0x013F1Bu, 1u, 0u, 0u, NULL, NULL },
	{ "mine_flash_palettes", 0x013F27u, 2u, 0u, 0u, NULL, NULL },
	{ "mine_splash_frames", 0x013FF8u, 2u, 0u, 0u, NULL, NULL },
	{ "mine_splash_spray_frames", 0x01402Cu, 2u, 0u, 0u, NULL, NULL },
	{ "eggman_talk_steps", 0x014255u, 1u, 0u, 0u, NULL, NULL },
	{ "eggman_press_durations", 0x01425Fu, 2u, 0u, 0u, NULL, NULL },
	{ "eggman_talk_frames", 0x01426Du, 2u, 0u, 0u, NULL, NULL },
	{ "eggman_press_frames", 0x014273u, 2u, 0u, 0u, NULL, NULL },
	{ "eggman_run_frames", 0x014281u, 2u, 0u, 0u, NULL, NULL },
	{ "eggman_scene_texts", 0x014291u, 1u, 0u, 0u, NULL, NULL },
	{ "eggman_scene_text_durations", 0x014294u, 2u, 0u, 0u, NULL, NULL },
	{ "eggman_scene_sounds", 0x01429Au, 2u, 0u, 0u, NULL, NULL },
	{ "button_box_steps", 0x014345u, 1u, 0u, 0u, NULL, NULL },
	{ "button_box_durations", 0x014368u, 2u, 0u, 0u, NULL, NULL },
	{ "button_box_frames", 0x0143AEu, 2u, 0u, 0u, NULL, NULL },
	{ "lid_trap_close_steps", 0x014647u, 1u, 0u, 0u, NULL, NULL },
	{ "lid_trap_lid_frames", 0x01464Bu, 2u, 0u, 0u, NULL, NULL },
	{ "turtle_swim_frames", 0x014917u, 2u, 0u, 0u, NULL, NULL },
	{ "turtle_head_steps", 0x014937u, 1u, 0u, 0u, NULL, NULL },
	{ "turtle_head_frames", 0x014947u, 2u, 0u, 0u, NULL, NULL },
	{ "turtle_swim_speeds", 0x014951u, 2u, 0u, 0u, NULL, NULL },
	{ "eel_head_frames", 0x014FB8u, 2u, 0u, 0u, NULL, NULL },
	{ "eel_head_retract_frames", 0x014FBEu, 2u, 0u, 0u, NULL, NULL },
	{ "eel_head_extend_frames", 0x014FC6u, 2u, 0u, 0u, NULL, NULL },
	{ "eel_part_frames", 0x014FCCu, 2u, 0u, 0u, NULL, NULL },
	{ "eel_part_steps", 0x01500Au, 1u, 0u, 0u, NULL, NULL },
	{ "eel_part_frames_2", 0x015022u, 2u, 0u, 0u, NULL, NULL },
	{ "breakable_panel_break_frames", 0x015180u, 2u, 0u, 0u, NULL, NULL },
	{ "breakable_panel_glow_steps", 0x0151A2u, 1u, 0u, 0u, NULL, NULL },
	{ "breakable_panel_glow_palettes", 0x0151BFu, 2u, 0u, 0u, NULL, NULL },
	{ "white_puff_frames", 0x015239u, 2u, 0u, 0u, NULL, NULL },
	{ "checker_pad_frames", 0x0152A0u, 2u, 0u, 0u, NULL, NULL },
	{ "static_triangle_frames", 0x01533Bu, 2u, 0u, 0u, NULL, NULL },
	{ "eel_den_collapse_frames", 0x015814u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_block_map_widths", 0x017C49u, 1u, 0u, 0u, NULL, NULL },
	{ "stage_block_maps", 0x017C5Cu, 2u, 0u, 0u, NULL, NULL },
	{ "stage_section_directions_x", 0x01884Au, 2u, 0u, 0u, NULL, NULL },
	{ "stage_section_directions_y", 0x018870u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_section_limits_x", 0x018DFAu, 2u, 0u, 0u, NULL, NULL },
	{ "stage_section_limits_y", 0x018E20u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_section_ends", 0x0193E0u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_scroll_ends", 0x0196ECu, 2u, 0u, 0u, NULL, NULL },
	{ "stage_initial_tile_sets", 0x019712u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_camera_origins_x", 0x01975Au, 2u, 1u, 0u, NULL, NULL },
	{ "stage_camera_origins_y", 0x019780u, 2u, 1u, 0u, NULL, NULL },
	{ "stage_view_offsets_x", 0x0197A6u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_view_offsets_y", 0x0197CCu, 2u, 0u, 0u, NULL, NULL },
	{ "stage_scroll_modes", 0x0197F2u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_fast_scroll_ranges", 0x01A128u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_section_speeds", 0x01A162u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_section_follow_speeds", 0x01A565u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_section_unused", 0x01A667u, 4u, 0u, 0u, NULL, NULL },
	{ "stage_tile_sets", 0x01A695u, 4u, 0u, 0u, NULL, NULL },
	{ "scroll_skip_value_lists", 0x01AD04u, 4u, 0u, 0u, NULL, "stage_section_list_offsets" },
	{ "scroll_skip_last_points", 0x01AD10u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_palette_sets", 0x01B174u, 4u, 0u, 0u, NULL, NULL },
	{ "stage_tile_bank_bits", 0x01B1C0u, 1u, 0u, 0u, NULL, NULL },
	{ "stage_layer_priorities", 0x01B231u, 1u, 0u, 0u, NULL, NULL },
	{ "stage_layer_disables", 0x01B27Du, 1u, 0u, 0u, NULL, NULL },
	{ "stage_rowscroll_settings", 0x01B290u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_nbg3_widths", 0x01BADAu, 1u, 0u, 0u, NULL, NULL },
	{ "stage_nbg3_block_maps", 0x01BAEDu, 4u, 0u, 0u, NULL, NULL },
	{ "timed_spawns_2", 0x01C49Cu, 0u, 0u, 0u, NULL, NULL },
	{ "ending_tower_frames", 0x01C4F8u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_dust_cloud_frames", 0x01C636u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_road_frames", 0x01C825u, 2u, 0u, 0u, NULL, NULL },
	{ "ending_music_cues", 0x01C9CAu, 0u, 0u, 0u, NULL, NULL },
	{ "credits_team_logo_parts", 0x01CC3Du, 0u, 0u, 0u, NULL, NULL },
	{ "credits_director_parts", 0x01CD01u, 0u, 0u, 0u, NULL, NULL },
	{ "credits_program_parts", 0x01CDEFu, 0u, 0u, 0u, NULL, NULL },
	{ "credits_design_parts", 0x01CEFEu, 0u, 0u, 0u, NULL, NULL },
	{ "credits_sound_parts", 0x01D004u, 0u, 0u, 0u, NULL, NULL },
	{ "credits_voice_actor_parts", 0x01D113u, 0u, 0u, 0u, NULL, NULL },
	{ "credits_special_thanks_parts", 0x01D25Du, 0u, 0u, 0u, NULL, NULL },
	{ "ending_portrait_frames", 0x01D2E4u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_name_plate_frames", 0x01D2F4u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_portrait_palettes", 0x01D308u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_portrait_backdrop_palettes", 0x01D318u, 0u, 0u, 0u, NULL, NULL },
	{ "timed_spawns_3", 0x01D372u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_eggman_turn_frames", 0x01D957u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_sonic_run_frames", 0x01E006u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_ray_run_frames", 0x01E020u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_mighty_run_frames", 0x01E03Au, 0u, 0u, 0u, NULL, NULL },
	{ "ending_sonic_body_frames", 0x01E054u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_sonic_leg_frames", 0x01E058u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_ray_body_frames", 0x01E060u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_ray_leg_frames", 0x01E064u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_mighty_body_frames", 0x01E06Cu, 0u, 0u, 0u, NULL, NULL },
	{ "ending_mighty_leg_frames", 0x01E070u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_debris_1_path", 0x01E078u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_debris_2_path", 0x01E10Eu, 0u, 0u, 0u, NULL, NULL },
	{ "ending_debris_3_path", 0x01E194u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_tower_blast_frames", 0x01E22Au, 0u, 0u, 0u, NULL, NULL },
	{ "ending_horizon_blast_frames", 0x01E254u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_big_explosion_frames", 0x01E282u, 0u, 0u, 0u, NULL, NULL },
	{ "ending_big_explosion_frames_2", 0x01E300u, 0u, 0u, 0u, NULL, NULL },
	{ "stage_template_spawns", 0x01F206u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_object_templates", 0x01F4D2u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_template_0_sprite_frame", 0x01F4D4u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_template_0_sprite_palette", 0x01F4D6u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_template_0_hitbox_size", 0x01F4D8u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_template_0_animation_speed", 0x01F4DCu, 1u, 0u, 0u, NULL, NULL },
	{ "stage_template_0_animation_timer", 0x01F4DDu, 1u, 0u, 0u, NULL, NULL },
	{ "stage_template_0_animation_frame", 0x01F4DEu, 1u, 0u, 0u, NULL, NULL },
	{ "stage_template_0_kind", 0x01F4DFu, 1u, 0u, 0u, NULL, NULL },
	{ "stage_template_0_animation", 0x01F4E0u, 4u, 0u, 0u, NULL, "rom" },
	{ "stage_template_0_handler", 0x01F4E4u, 4u, 0u, 0u, NULL, "rom" },
	{ "stage_template_0_offset_x", 0x01F4E8u, 1u, 0u, 0u, NULL, NULL },
	{ "stage_template_0_offset_y", 0x01F4E9u, 1u, 0u, 0u, NULL, NULL },
	{ "stage_template_0_hitbox_height", 0x01F4EAu, 2u, 0u, 0u, NULL, NULL },
	{ "ring_animation", 0x01F56Eu, 0u, 0u, 0u, NULL, NULL },
	{ "ring_glint_animation", 0x01F5ACu, 0u, 0u, 0u, NULL, NULL },
	{ "ring_sparkle_animation", 0x01F5CEu, 0u, 0u, 0u, NULL, NULL },
	{ "stage_spawns_by_handler", 0x081224u, 2u, 0u, 0u, NULL, NULL },
	{ "spiked_roller_kinds", 0x082066u, 2u, 0u, 0u, NULL, NULL },
	{ "spiked_roller_layouts", 0x08219Cu, 1u, 0u, 0u, NULL, NULL },
	{ "spiked_roller_part_frames", 0x0821DCu, 1u, 0u, 0u, NULL, NULL },
	{ "catapult_launch_delays", 0x08224Au, 2u, 0u, 0u, NULL, NULL },
	{ "object_pair_templates", 0x082250u, 0u, 0u, 0u, NULL, NULL },
	{ "stage_03_floor_block_kinds", 0x082284u, 0u, 0u, 0u, &data_struct_stage_03_floor_block_kind, NULL },
	{ "spiked_roller_animation", 0x0822D0u, 0u, 0u, 0u, NULL, NULL },
	{ "spiked_roller_frames", 0x0822D2u, 2u, 0u, 0u, NULL, NULL },
	{ "spiked_roller_animation_speeds", 0x0822E4u, 1u, 0u, 0u, NULL, NULL },
	{ "spiked_roller_event_coords", 0x082302u, 2u, 0u, 0u, NULL, NULL },
	{ "spiked_roller_events", 0x082306u, 2u, 0u, 0u, NULL, NULL },
	{ "roller_wall_fragment_count", 0x08234Cu, 2u, 0u, 0u, NULL, NULL },
	{ "roller_wall_fragments", 0x08234Eu, 0u, 0u, 0u, &data_struct_rock_debris_piece, NULL },
	{ "spiked_roller_rumble_delays", 0x082396u, 1u, 0u, 0u, NULL, NULL },
	{ "flame_animation", 0x083119u, 0u, 0u, 0u, NULL, NULL },
	{ "fireball_animation", 0x083123u, 0u, 0u, 0u, NULL, NULL },
	{ "fireball_emitter_lists", 0x083185u, 2u, 0u, 0u, NULL, NULL },
	{ "fireball_types", 0x0832B9u, 2u, 0u, 0u, NULL, NULL },
	{ "boulder_animation", 0x083335u, 0u, 0u, 0u, NULL, NULL },
	{ "door_fragments", 0x08334Fu, 2u, 0u, 0u, NULL, NULL },
	{ "door_roller_layout", 0x0833EFu, 0u, 0u, 0u, &data_struct_door_roller_spawn, NULL },
	{ "object_steps", 0x08340Du, 2u, 0u, 0u, NULL, NULL },
	{ "floor_sign_sprites", 0x084FA7u, 2u, 0u, 0u, NULL, NULL },
	{ "screen_sign_kinds", 0x084FA9u, 0u, 0u, 0u, &data_struct_screen_sign_kind, NULL },
	{ "object_kinds", 0x084FB5u, 0u, 0u, 0u, NULL, NULL },
	{ "cage_bar_animation", 0x085171u, 0u, 0u, 0u, NULL, NULL },
	{ "bubble_animation", 0x085179u, 0u, 0u, 0u, NULL, NULL },
	{ "bubble_heights", 0x08518Du, 2u, 0u, 0u, NULL, NULL },
	{ "pacer_end_positions", 0x08519Bu, 2u, 0u, 0u, NULL, NULL },
	{ "opening_ground_animation", 0x0851A3u, 0u, 0u, 0u, NULL, NULL },
	{ "opening_machine_landed_animation", 0x0851AFu, 0u, 0u, 0u, NULL, NULL },
	{ "opening_machine_fly_away_animation", 0x0851F9u, 0u, 0u, 0u, NULL, NULL },
	{ "opening_machine_leap_animation", 0x085243u, 0u, 0u, 0u, NULL, NULL },
	{ "how_to_play_button_hand_animation", 0x08526Du, 0u, 0u, 0u, NULL, NULL },
	{ "how_to_play_button_hand_parts", 0x085277u, 0u, 0u, 0u, NULL, NULL },
	{ "how_to_play_trackball_animation", 0x0852ADu, 0u, 0u, 0u, NULL, NULL },
	{ "how_to_play_button_presses", 0x0852B7u, 0u, 0u, 0u, NULL, NULL },
	{ "machine_animation", 0x0852D1u, 0u, 0u, 0u, NULL, NULL },
	{ "machine_flame_animation", 0x0852DFu, 0u, 0u, 0u, NULL, NULL },
	{ "machine_fire_script", 0x0852E9u, 0u, 0u, 0u, NULL, NULL },
	{ "spawns_with_next_handler", 0x08530Du, 2u, 0u, 0u, NULL, NULL },
	{ "fire_vent_list", 0x085C33u, 0u, 0u, 0u, NULL, NULL },
	{ "fire_vent_blast_animation", 0x085CB5u, 0u, 0u, 0u, NULL, NULL },
	{ "fire_vent_blast_palettes", 0x085CF7u, 2u, 0u, 0u, NULL, NULL },
	{ "scenery_sprite_kinds", 0x085D1Fu, 2u, 0u, 0u, NULL, NULL },
	{ "eggman_speech_scripts", 0x085DE3u, 2u, 0u, 0u, NULL, NULL },
	{ "ram_target_part_list_2", 0x085E53u, 0u, 0u, 0u, NULL, NULL },
	{ "ram_target_part_list_3", 0x085E65u, 0u, 0u, 0u, NULL, NULL },
	{ "scenery_sprite_palettes", 0x085E7Fu, 0u, 0u, 0u, NULL, NULL },
	{ "ram_target_damage_script", 0x085E8Du, 0u, 0u, 0u, NULL, NULL },
	{ "ram_target_animation", 0x085E9Fu, 0u, 0u, 0u, NULL, NULL },
	{ "ram_target_debris_count", 0x085ED3u, 2u, 0u, 0u, NULL, NULL },
	{ "ram_target_debris", 0x085ED5u, 0u, 0u, 0u, &data_struct_rock_debris_piece, NULL },
	{ "ram_target_debris_animations", 0x085F05u, 0u, 0u, 0u, NULL, NULL },
	{ "group_leader_hold_records", 0x085F4Du, 2u, 0u, 0u, NULL, NULL },
	{ "collapsing_bridge_plank_animation", 0x087A91u, 0u, 0u, 0u, NULL, NULL },
	{ "burning_boulder_flame_layout", 0x087AA3u, 0u, 0u, 0u, NULL, NULL },
	{ "burning_boulder_roll_animation", 0x087B03u, 0u, 0u, 0u, NULL, NULL },
	{ "falling_ember_animation", 0x087B21u, 0u, 0u, 0u, NULL, NULL },
	{ "falling_ember_slope_burst_animation", 0x087B35u, 0u, 0u, 0u, NULL, NULL },
	{ "falling_ember_burst_animation", 0x087B4Bu, 0u, 0u, 0u, NULL, NULL },
	{ "burning_boulder_records", 0x087B61u, 0u, 0u, 0u, NULL, NULL },
	{ "burning_boulder_roll_rates", 0x087B79u, 1u, 0u, 0u, NULL, NULL },
	{ "seesaw_animation", 0x087BC5u, 0u, 0u, 0u, NULL, NULL },
	{ "scene_carrier_records", 0x087BD9u, 2u, 0u, 0u, NULL, NULL },
	{ "fire_trench_flame_heights", 0x087C43u, 2u, 0u, 0u, NULL, NULL },
	{ "fire_trench_flame_animation", 0x087C89u, 0u, 0u, 0u, NULL, NULL },
	{ "ember_emitter_end_positions", 0x087CD1u, 2u, 0u, 0u, NULL, NULL },
	{ "bridge_fire_script", 0x087CD9u, 0u, 0u, 0u, NULL, NULL },
	{ "lava_flow_animation", 0x087D05u, 0u, 0u, 0u, NULL, NULL },
	{ "lava_flow_script", 0x087D21u, 0u, 0u, 0u, NULL, NULL },
	{ "lava_steam_animation", 0x087D41u, 0u, 0u, 0u, NULL, NULL },
	{ "lava_steam_puff_count", 0x087D4Fu, 2u, 0u, 0u, NULL, NULL },
	{ "lava_steam_puff_offsets", 0x087D51u, 0u, 0u, 0u, NULL, NULL },
	{ "lava_flame_animation", 0x087D61u, 0u, 0u, 0u, NULL, NULL },
	{ "lava_flame_animation_2", 0x087D6Fu, 0u, 0u, 0u, NULL, NULL },
	{ "fire_wall_animation", 0x087D7Du, 0u, 0u, 0u, NULL, NULL },
	{ "icicle_dropper_records", 0x088F35u, 2u, 0u, 0u, NULL, NULL },
	{ "icicle_dropper_scripts", 0x088FC1u, 0u, 0u, 0u, NULL, NULL },
	{ "ice_floor_floors", 0x0890B9u, 4u, 0u, 0u, NULL, NULL },
	{ "icicle_crack_animation", 0x0890C1u, 0u, 0u, 0u, NULL, NULL },
	{ "sand_face_animation", 0x08A5FCu, 0u, 0u, 0u, NULL, NULL },
	{ "sand_face_fall_animation", 0x08A606u, 0u, 0u, 0u, NULL, NULL },
	{ "sand_stream_frames", 0x08A612u, 2u, 0u, 0u, NULL, NULL },
	{ "sinkhole_animation", 0x08A65Eu, 0u, 0u, 0u, NULL, NULL },
	{ "rimmed_sinkhole_animation", 0x08A666u, 0u, 0u, 0u, NULL, NULL },
	{ "sinkhole_growth_records", 0x08A66Eu, 0u, 0u, 0u, NULL, NULL },
	{ "quicksand_palettes", 0x08A686u, 0u, 0u, 0u, NULL, NULL },
	{ "tornado_column_animation", 0x08A6A4u, 0u, 0u, 0u, NULL, NULL },
	{ "tornado_column_top_frames", 0x08A6B4u, 2u, 0u, 0u, NULL, NULL },
	{ "tornado_records", 0x08A6C0u, 2u, 0u, 0u, NULL, NULL },
	{ "quicksand_animation", 0x08A7DCu, 0u, 0u, 0u, NULL, NULL },
	{ "sink_swirl_effects", 0x08A80Eu, 0u, 0u, 0u, &data_struct_sink_swirl_effect, NULL },
	{ "fire_front_paths", 0x08BDA1u, 2u, 0u, 0u, NULL, NULL },
	{ "biting_head_paths", 0x08BE25u, 2u, 0u, 0u, NULL, NULL },
	{ "biting_head_frames", 0x08BE5Fu, 2u, 0u, 0u, NULL, NULL },
	{ "biting_head_move_frames", 0x08BE61u, 2u, 0u, 0u, NULL, NULL },
	{ "biting_head_bite_steps", 0x08BE69u, 2u, 0u, 0u, NULL, NULL },
	{ "biting_head_bite_step_records", 0x08BE6Bu, 0u, 0u, 0u, NULL, NULL },
	{ "biting_head_bounce", 0x08BEB5u, 1u, 1u, 0u, NULL, NULL },
	{ "brick_animations", 0x08BED5u, 0u, 0u, 0u, NULL, NULL },
	{ "brick_wall_bricks", 0x08BF01u, 2u, 0u, 0u, NULL, NULL },
	{ "brick_wall_brick_records", 0x08BF03u, 0u, 0u, 0u, NULL, NULL },
	{ "brick_wall_dust", 0x08BFABu, 2u, 0u, 0u, NULL, NULL },
	{ "brick_wall_dust_records", 0x08BFADu, 0u, 0u, 0u, NULL, NULL },
	{ "brick_dust_animation", 0x08BFD5u, 0u, 0u, 0u, NULL, NULL },
	{ "saw_blade_animation", 0x08BFE9u, 0u, 0u, 0u, NULL, NULL },
	{ "saw_sparks_animation", 0x08BFF3u, 0u, 0u, 0u, NULL, NULL },
	{ "rising_saw_paths", 0x08C001u, 2u, 0u, 0u, NULL, NULL },
	{ "saw_shaft_animation", 0x08C0CDu, 0u, 0u, 0u, NULL, NULL },
	{ "grate_step_cut_animation", 0x08C0DDu, 0u, 0u, 0u, NULL, NULL },
	{ "grate_step_debris", 0x08C0E9u, 2u, 0u, 0u, NULL, NULL },
	{ "geyser_animation", 0x08D81Eu, 0u, 0u, 0u, NULL, NULL },
	{ "geyser_jet_animation", 0x08D854u, 0u, 0u, 0u, NULL, NULL },
	{ "geyser_row_patterns", 0x08D862u, 2u, 0u, 0u, NULL, NULL },
	{ "geyser_fronts", 0x08D89Au, 2u, 0u, 0u, NULL, NULL },
	{ "waterfall_animation", 0x08D998u, 0u, 0u, 0u, NULL, NULL },
	{ "river_raft_spawners", 0x08D9AAu, 2u, 0u, 0u, NULL, NULL },
	{ "river_raft_fall_animation", 0x08DAC6u, 0u, 0u, 0u, NULL, NULL },
	{ "river_raft_foam_animation", 0x08DAD2u, 0u, 0u, 0u, NULL, NULL },
	{ "river_raft_fall_palettes", 0x08DAE6u, 2u, 0u, 0u, NULL, NULL },
	{ "stone_block_positions", 0x08DAF0u, 0u, 0u, 0u, &data_struct_stone_block_position, NULL },
	{ "geyser_line_starts", 0x08DB10u, 0u, 0u, 0u, &data_struct_geyser_line_start, NULL },
	{ "geyser_burst_animation", 0x08DB50u, 0u, 0u, 0u, NULL, NULL },
	{ "geyser_burst_spray_animation", 0x08DB62u, 0u, 0u, 0u, NULL, NULL },
	{ "propeller_machine_animation", 0x08DBC6u, 0u, 0u, 0u, NULL, NULL },
	{ "propeller_machine_path", 0x08DBD8u, 0u, 0u, 0u, NULL, NULL },
	{ "barred_gate_animation", 0x08DC10u, 0u, 0u, 0u, NULL, NULL },
	{ "scene_anchor_positions", 0x08DC1Cu, 0u, 0u, 0u, &data_struct_object_start_place, NULL },
	{ "railing_parts", 0x08DC24u, 0u, 0u, 0u, NULL, NULL },
	{ "player_block_offsets", 0x08E2D5u, 4u, 0u, 0u, NULL, "player" },
	{ "distance_to_player_offsets", 0x08E2E1u, 2u, 0u, 0u, NULL, NULL },
	{ "direction_to_player_offsets", 0x08E2E7u, 2u, 0u, 0u, NULL, NULL },
	{ "explosion_frames", 0x08E4D2u, 2u, 0u, 0u, NULL, NULL },
	{ "debris_frames", 0x08E87Eu, 2u, 0u, 0u, NULL, NULL },
	{ "text_frames", 0x08E9C9u, 2u, 0u, 0u, NULL, "sprite_frame_record" },
	{ "ranking_initial_fields", 0x08EF7Fu, 2u, 0u, 0u, NULL, NULL },
	{ "ranking_letter_sprites", 0x08EF85u, 2u, 0u, 0u, NULL, NULL },
	{ "ranking_entry_x", 0x08EFDDu, 2u, 0u, 0u, NULL, NULL },
	{ "ranking_entry_trackballs", 0x08EFE9u, 4u, 0u, 0u, NULL, "trackball_motion" },
	{ "ranking_entry_buttons", 0x08EFF5u, 1u, 0u, 0u, NULL, NULL },
	{ "ranking_entry_blocks", 0x08F0CFu, 4u, 0u, 0u, NULL, "object.ranking_entry" },
	{ "default_ranking", 0x08F1B5u, 1u, 0u, 0u, NULL, NULL },
	{ "ranking_portrait_frames", 0x08F876u, 4u, 0u, 0u, NULL, "ranking_portrait_frame_list" },
	{ "ranking_portrait_palettes", 0x08F972u, 2u, 0u, 0u, NULL, NULL },
	{ "ranking_name_sprites", 0x08F978u, 2u, 0u, 0u, NULL, NULL },
	{ "ranking_stage_sprites", 0x08F984u, 2u, 0u, 0u, NULL, NULL },
	{ "chooser_idle_steps", 0x09031Du, 1u, 0u, 0u, NULL, NULL },
	{ "chooser_portrait_frames", 0x090321u, 2u, 0u, 0u, NULL, NULL },
	{ "chooser_portrait_palettes", 0x090339u, 2u, 0u, 0u, NULL, NULL },
	{ "chooser_x_by_player", 0x09033Fu, 2u, 0u, 0u, NULL, NULL },
	{ "chooser_trackball_offsets", 0x09034Bu, 2u, 0u, 0u, NULL, NULL },
	{ "chooser_button_bits", 0x090351u, 1u, 0u, 0u, NULL, NULL },
	{ "character_taken_bits", 0x090354u, 1u, 0u, 0u, NULL, NULL },
	{ "chooser_player_labels", 0x090357u, 2u, 0u, 0u, NULL, NULL },
	{ "character_name_sprites", 0x09035Du, 2u, 0u, 0u, NULL, NULL },
	{ "join_chooser_portraits", 0x090363u, 2u, 0u, 0u, NULL, NULL },
	{ "join_chooser_palettes", 0x090369u, 2u, 0u, 0u, NULL, NULL },
	{ "chooser_voice_sounds", 0x09036Fu, 0u, 0u, 0u, &data_struct_chooser_voice_row, NULL },
	{ "player_select_title_palettes", 0x09037Bu, 2u, 0u, 0u, NULL, NULL },
	{ "join_chooser_blocks", 0x090395u, 4u, 0u, 0u, NULL, "object.join_character_chooser" },
	{ "wall_spawns", 0x0903A2u, 2u, 0u, 0u, NULL, NULL },
	{ "wall_kinds", 0x090A72u, 0u, 0u, 0u, NULL, NULL },
	{ "wall_kind_second_sprites", 0x090A84u, 2u, 1u, 0u, NULL, NULL },
	{ "falling_grate_animation", 0x0920EDu, 0u, 0u, 0u, NULL, NULL },
	{ "object_group_spawns", 0x0920F9u, 2u, 0u, 0u, NULL, NULL },
	{ "lava_column_animation", 0x09350Bu, 0u, 0u, 0u, NULL, NULL },
	{ "lava_rock_glow_palettes", 0x093527u, 0u, 0u, 0u, NULL, NULL },
	{ "ice_platform_piece_parts_2", 0x09356Bu, 0u, 0u, 0u, NULL, NULL },
	{ "stage_record_spawns", 0x093EC9u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_object_records_2", 0x093F59u, 2u, 0u, 0u, NULL, NULL },
	{ "rope_plank_frame", 0x093F5Bu, 2u, 0u, 0u, NULL, NULL },
	{ "rope_plank_palette", 0x093F5Du, 2u, 0u, 0u, NULL, NULL },
	{ "rope_plank_animation", 0x093F63u, 4u, 0u, 0u, NULL, "rom" },
	{ "rope_plank_animation_2", 0x093F67u, 4u, 0u, 0u, NULL, "rom" },
	{ "rope_plank_hitbox_size", 0x093F6Bu, 2u, 0u, 0u, NULL, NULL },
	{ "rope_bridge_rope_offsets", 0x094001u, 2u, 1u, 0u, NULL, NULL },
	{ "rope_bridge_rope_1_dy", 0x094003u, 2u, 1u, 0u, NULL, NULL },
	{ "rope_bridge_rope_2_dx", 0x094005u, 2u, 1u, 0u, NULL, NULL },
	{ "rope_bridge_rope_2_dy", 0x094007u, 2u, 1u, 0u, NULL, NULL },
	{ "wide_rope_bridge_rope_offsets", 0x094009u, 2u, 1u, 0u, NULL, NULL },
	{ "stage_00_rock_count", 0x0955A0u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_00_rock_pieces", 0x0955A2u, 0u, 0u, 0u, NULL, NULL },
	{ "stage_00_platform_break_animation", 0x095662u, 0u, 0u, 0u, NULL, NULL },
	{ "stage_00_geyser_animation", 0x09566Au, 0u, 0u, 0u, NULL, NULL },
	{ "stage_00_geyser_column_sprites", 0x095676u, 2u, 0u, 0u, NULL, NULL },
	{ "rock_debris_animations", 0x09567Eu, 0u, 0u, 0u, NULL, NULL },
	{ "stage_00_geyser_speeds", 0x09569Cu, 0u, 0u, 0u, NULL, NULL },
	{ "falling_rock_count", 0x0956A8u, 2u, 0u, 0u, NULL, NULL },
	{ "falling_rocks", 0x0956AAu, 0u, 0u, 0u, NULL, NULL },
	{ "event_0f_messages", 0x0957FAu, 0u, 0u, 0u, NULL, NULL },
	{ "stage_06_lightning_strikes", 0x09582Eu, 0u, 0u, 0u, NULL, NULL },
	{ "event_1a_first_scroll_mode", 0x095940u, 2u, 0u, 0u, NULL, NULL },
	{ "event_1a_first_scroll_speed", 0x095942u, 2u, 0u, 0u, NULL, NULL },
	{ "escape_countdown_digits", 0x095962u, 2u, 0u, 0u, NULL, NULL },
	{ "window_wipe_default_left", 0x0967FBu, 2u, 0u, 0u, NULL, NULL },
	{ "window_wipe_default_top", 0x096804u, 2u, 0u, 0u, NULL, NULL },
	{ "map_wipe_in_windows", 0x096A4Bu, 0u, 0u, 0u, NULL, NULL },
	{ "map_wipe_out_windows", 0x096ABDu, 0u, 0u, 0u, NULL, NULL },
	{ "map_wipe_next_windows", 0x096B2Fu, 0u, 0u, 0u, NULL, NULL },
	{ "map_marker_layouts", 0x096BC7u, 0u, 0u, 0u, NULL, NULL },
	{ "map_number_badge_sprites", 0x096C21u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_map_markers", 0x096CB5u, 1u, 0u, 0u, NULL, NULL },
	{ "stage_map_trails", 0x096CC8u, 4u, 0u, 0u, NULL, NULL },
	{ "map_eggman_gesture_frames", 0x096D78u, 1u, 1u, 0u, NULL, NULL },
	{ "stage_map_icons", 0x096D87u, 2u, 0u, 0u, NULL, NULL },
	{ "next_stage_map_icons", 0x096DA9u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_map_sounds_1", 0x096DCBu, 1u, 0u, 0u, NULL, NULL },
	{ "stage_map_sounds_2", 0x096DDDu, 1u, 0u, 0u, NULL, NULL },
	{ "stage_map_sounds_3", 0x096DEFu, 1u, 0u, 0u, NULL, NULL },
	{ "title_sonic_rise_heights", 0x096E0Fu, 1u, 0u, 0u, NULL, NULL },
	{ "title_ray_frames", 0x097316u, 2u, 0u, 0u, NULL, NULL },
	{ "title_mighty_frames", 0x097330u, 2u, 0u, 0u, NULL, NULL },
	{ "timed_spawns", 0x097419u, 0u, 0u, 0u, NULL, NULL },
	{ "title_smoke_puff_frames", 0x097538u, 0u, 0u, 0u, NULL, NULL },
	{ "stage_ring_bonus_percents", 0x09864Eu, 1u, 0u, 0u, NULL, NULL },
	{ "stage_ring_counts", 0x09865Fu, 1u, 0u, 0u, NULL, NULL },
	{ "ring_tally_blink_palettes", 0x098900u, 2u, 0u, 0u, NULL, NULL },
	{ "percent_digit_sprites", 0x098908u, 2u, 0u, 0u, NULL, NULL },
	{ "ring_tally_character_sounds", 0x098E7Du, 1u, 0u, 0u, NULL, NULL },
	{ "ring_tally_backdrop_palettes", 0x098E80u, 2u, 0u, 0u, NULL, NULL },
	{ "ring_tally_digits", 0x098E8Eu, 2u, 0u, 0u, NULL, NULL },
	{ "ring_tally_portraits", 0x098EA2u, 4u, 0u, 0u, NULL, NULL },
	{ "angle_octants", 0x09A666u, 2u, 0u, 0u, NULL, NULL },
	{ "video_register_defaults", 0x09A676u, 2u, 0u, 0u, NULL, NULL },
	{ "attract_sound_mask", 0x09A692u, 4u, 0u, 0u, NULL, NULL },
	{ "sprite_control_init", 0x09A6B2u, 0u, 0u, 0u, NULL, NULL },
	{ "sprite_buffer_swaps", 0x09A6CCu, 0u, 0u, 0u, &data_struct_sprite_buffer_swap, NULL },
	{ "line_direction_steps", 0x09C4D2u, 0u, 0u, 0u, &data_struct_line_direction_step, NULL },
	{ "eeprom_defaults", 0x09C580u, 1u, 0u, 0u, NULL, NULL },
	{ "ram_test_patterns", 0x09ED5Cu, 4u, 0u, 0u, NULL, "ram_test_pattern_bytes" },
	{ "rom_checksums", 0x09F08Cu, 2u, 0u, 0u, NULL, NULL },
	{ "rom_checksum_ic8", 0x09F08Eu, 2u, 0u, 0u, NULL, NULL },
	{ "common_start_prompt_texts", 0x09FEDEu, 2u, 0u, 0u, NULL, NULL },
	{ "start_prompt_texts", 0x09FEE6u, 2u, 0u, 0u, NULL, NULL },
	{ "common_start_prompt_position", 0x09FFCCu, 2u, 0u, 0u, NULL, NULL },
	{ "start_prompt_positions_3p", 0x09FFCEu, 2u, 0u, 0u, NULL, NULL },
	{ "start_prompt_position_p2", 0x09FFD0u, 2u, 0u, 0u, NULL, NULL },
	{ "start_prompt_position_p3", 0x09FFD2u, 2u, 0u, 0u, NULL, NULL },
	{ "start_prompt_positions_2p", 0x09FFD4u, 2u, 0u, 0u, NULL, NULL },
	{ "common_credit_position", 0x09FFD8u, 2u, 0u, 0u, NULL, NULL },
	{ "credit_positions_3p", 0x09FFDAu, 2u, 0u, 0u, NULL, NULL },
	{ "credit_position_p2", 0x09FFDCu, 2u, 0u, 0u, NULL, NULL },
	{ "credit_position_p3", 0x09FFDEu, 2u, 0u, 0u, NULL, NULL },
	{ "credit_positions_2p", 0x09FFE0u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_spawns_by_type", 0x100168u, 4u, 0u, 0u, NULL, NULL },
	{ "sine_table", 0x101632u, 2u, 1u, 0u, NULL, NULL },
	{ "cosine_table", 0x101832u, 2u, 1u, 0u, NULL, NULL },
	{ "sine_of_300", 0x101C32u, 2u, 1u, 0u, NULL, NULL },
	{ "cosine_of_300", 0x101E32u, 2u, 1u, 0u, NULL, NULL },
	{ "angle_ratios", 0x102034u, 1u, 0u, 0u, NULL, NULL },
	{ "ending_eggman_flight_path", 0x103B76u, 0u, 0u, 0u, NULL, NULL },
	{ "fraction_slash_top_rows", 0x104BCAu, 4u, 0u, 0u, NULL, NULL },
	{ "fraction_slash_bottom_rows", 0x104BCEu, 4u, 0u, 0u, NULL, NULL },
	{ "stage_palettes", 0x108CD0u, 0u, 0u, 0u, &data_struct_stage_palette, NULL },
	{ "stage_floor_blocks", 0x10B6CCu, 2u, 0u, 0u, NULL, NULL },
	{ "no_floor_block", 0x10B70Au, 0u, 0u, 0u, NULL, NULL },
	{ "floor_slopes", 0x10DF44u, 0u, 0u, 0u, &data_struct_floor_slope, NULL },
	{ "floor_slope_factors", 0x10DF46u, 4u, 0u, 0u, NULL, NULL },
	{ "floor_slope_direction_tables", 0x10DF4Au, 2u, 0u, 0u, NULL, NULL },
	{ "floor_types", 0x10E14Cu, 0u, 0u, 0u, &data_struct_floor_block_type, NULL },
	{ "floor_attribute_slopes", 0x10E150u, 2u, 1u, 0u, NULL, NULL },
	{ "floor_attribute_wall_heights", 0x10E152u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_floor_block_bounds", 0x10E29Cu, 2u, 0u, 0u, NULL, NULL },
	{ "sonic_standing_animations", 0x10F6CCu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_standing_animations", 0x10F90Cu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_standing_animations", 0x10FB4Cu, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_walking_animations", 0x10FD8Cu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_walking_animations", 0x1101CCu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_walking_animations", 0x11060Cu, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_running_animations", 0x110A4Cu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_running_animations", 0x110D0Cu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_running_animations", 0x110FCCu, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_running_fast_animations", 0x11128Cu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_running_fast_animations", 0x11154Cu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_running_fast_animations", 0x11180Cu, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_alternate_run_animations", 0x111ACCu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_alternate_run_animations", 0x111D8Cu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_alternate_run_animations", 0x11204Cu, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_attack_jump_animations", 0x11230Eu, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_plain_jump_animations", 0x1123FEu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_attack_jump_animations", 0x1124EEu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_plain_jump_animations", 0x1125DEu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_attack_jump_animations", 0x1126CEu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_plain_jump_animations", 0x1127BEu, 0u, 0u, 0u, NULL, NULL },
	{ "teetering_animations", 0x1128AEu, 0u, 0u, 0u, &data_struct_teeter_animation_offsets, NULL },
	{ "sonic_near_edge_fall_animation", 0x1128D8u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_near_edge_fall_animation", 0x11293Cu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_near_edge_fall_animation", 0x1129A0u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_far_edge_hang_animations", 0x1129E6u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_near_edge_hang_animations", 0x112A20u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_far_edge_hang_animations", 0x112A5Au, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_near_edge_hang_animations", 0x112A96u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_far_edge_hang_animations", 0x112AD2u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_near_edge_hang_animations", 0x112B1Eu, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_climb_animation", 0x112B6Au, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_climb_over_animation", 0x112B84u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_climb_sideways_animation", 0x112BAEu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_climb_animation", 0x112BBCu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_climb_over_animation", 0x112BD6u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_climb_sideways_animation", 0x112C00u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_climb_animation", 0x112C0Eu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_climb_over_animation", 0x112C28u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_climb_sideways_animation", 0x112C52u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_skid_animations", 0x112C60u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_skid_animations", 0x112E60u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_skid_animations", 0x113060u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_hurt_animations", 0x113260u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_hurt_animations", 0x1133B0u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_hurt_animations", 0x113500u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_shocked_animations", 0x113650u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_shocked_animations", 0x1136F8u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_shocked_animations", 0x1137A0u, 0u, 0u, 0u, NULL, NULL },
	{ "attack_power_3_effect_animations", 0x113848u, 0u, 0u, 0u, NULL, NULL },
	{ "attack_power_4_effect_animations", 0x113918u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_bounce_records", 0x1139E8u, 2u, 0u, 0u, NULL, NULL },
	{ "ray_bounce_records", 0x113A28u, 2u, 0u, 0u, NULL, NULL },
	{ "mighty_bounce_records", 0x113A68u, 2u, 0u, 0u, NULL, NULL },
	{ "sonic_drift_animation", 0x113AA8u, 0u, 0u, 0u, NULL, NULL },
	{ "drift_minus_x_start_animation", 0x113AB2u, 0u, 0u, 0u, NULL, NULL },
	{ "drift_minus_x_animation", 0x113ABAu, 0u, 0u, 0u, NULL, NULL },
	{ "drift_plus_x_start_animation", 0x113AC4u, 0u, 0u, 0u, NULL, NULL },
	{ "drift_plus_x_animation", 0x113ACCu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_drift_animation", 0x113AD6u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_drift_animation", 0x113ADEu, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_geyser_hop_animation", 0x113AF0u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_geyser_hop_animation", 0x113AFCu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_geyser_hop_animation", 0x113B08u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_shrink_away_animation", 0x113B14u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_shrink_away_animation", 0x113B22u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_shrink_away_animation", 0x113B30u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_state_1b_animation", 0x113B3Eu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_state_1b_animation", 0x113B50u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_state_1b_animation", 0x113B62u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_opening_run_animation", 0x113B74u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_opening_voice_animation", 0x113B8Eu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_opening_run_animation", 0x113BA8u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_opening_voice_animation", 0x113BC2u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_opening_run_animation", 0x113BDCu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_opening_voice_animation", 0x113BF6u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_stuck_animation", 0x113C10u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_stuck_animation", 0x113C1Eu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_stuck_animation", 0x113C2Cu, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_stuck_struggle_animations", 0x113C3Au, 4u, 0u, 0u, NULL, "rom" },
	{ "sonic_stuck_escape_animation", 0x113C58u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_stuck_struggle_animations", 0x113C5Eu, 4u, 0u, 0u, NULL, "rom" },
	{ "ray_stuck_escape_animation", 0x113C7Cu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_stuck_struggle_animations", 0x113C82u, 4u, 0u, 0u, NULL, "rom" },
	{ "mighty_stuck_escape_animation", 0x113CA0u, 0u, 0u, 0u, NULL, NULL },
	{ "stuck_effect_animation", 0x113CA6u, 0u, 0u, 0u, NULL, NULL },
	{ "ledge_recover_headings", 0x113CD1u, 2u, 0u, 0u, NULL, NULL },
	{ "floor_type_player_states", 0x113CD9u, 0u, 0u, 0u, &data_struct_floor_type_player_state, NULL },
	{ "screen_edge_scroll_carry_flags", 0x113CE7u, 1u, 1u, 0u, NULL, NULL },
	{ "skid_dust_animation", 0x113D13u, 0u, 0u, 0u, NULL, NULL },
	{ "player_palette_lists", 0x113D59u, 4u, 0u, 0u, NULL, "rom" },
	{ "floor_block_side_codes", 0x113E95u, 1u, 0u, 0u, NULL, NULL },
	{ "heading_speed_factors", 0x113EC0u, 2u, 0u, 0u, NULL, NULL },
	{ "screen_edge_push_directions", 0x113EE0u, 0u, 0u, 0u, &data_struct_screen_edge_push, NULL },
	{ "max_health_by_setting", 0x113EF2u, 2u, 0u, 0u, NULL, NULL },
	{ "hud_gauge_positions_3p", 0x113F10u, 0u, 0u, 0u, &data_struct_screen_point, NULL },
	{ "hud_gauge_positions_2p", 0x113F1Cu, 0u, 0u, 0u, &data_struct_screen_point, NULL },
	{ "hud_portrait_positions_3p", 0x113F24u, 0u, 0u, 0u, &data_struct_screen_point, NULL },
	{ "hud_portrait_positions_2p", 0x113F30u, 0u, 0u, 0u, &data_struct_screen_point, NULL },
	{ "hud_portrait_sprites", 0x113F38u, 0u, 0u, 0u, &data_struct_hud_portrait_sprite, NULL },
	{ "hud_stage_rings_positions", 0x113F44u, 2u, 0u, 0u, NULL, NULL },
	{ "floor_1_facing_bases", 0x113F4Au, 1u, 0u, 0u, NULL, NULL },
	{ "shocked_palettes", 0x113F4Fu, 0u, 0u, 0u, &data_struct_shocked_palette_row, NULL },
	{ "fall_sprite_priorities", 0x113F7Fu, 1u, 1u, 0u, NULL, NULL },
	{ "hop_speeds_by_speed", 0x113F9Fu, 2u, 1u, 0u, NULL, NULL },
	{ "shrink_away_positions", 0x113FABu, 0u, 0u, 0u, &data_struct_screen_point, NULL },
	{ "hud_prompt_positions_3p", 0x113FB7u, 2u, 0u, 0u, NULL, NULL },
	{ "hud_prompt_positions_2p", 0x113FBDu, 2u, 0u, 0u, NULL, NULL },
	{ "hud_text_positions_3p", 0x113FEBu, 2u, 0u, 0u, NULL, NULL },
	{ "hud_text_positions_2p", 0x113FF1u, 2u, 0u, 0u, NULL, NULL },
	{ "opening_scene_player_positions", 0x11402Eu, 2u, 0u, 0u, NULL, NULL },
	{ "sinking_shadow_animation", 0x11406Cu, 0u, 0u, 0u, NULL, NULL },
	{ "player_state_stops_move", 0x114074u, 1u, 0u, 0u, NULL, NULL },
	{ "stage_player_entries", 0x1140AEu, 2u, 0u, 0u, NULL, NULL },
	{ "sonic_floor_8_ride_animation", 0x1140D4u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_floor_8_ride_animation", 0x1140DCu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_floor_8_ride_animation", 0x1140E4u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_floor_8_landing_animation", 0x1140ECu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_floor_8_landing_animation", 0x1140FEu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_floor_8_landing_animation", 0x114110u, 0u, 0u, 0u, NULL, NULL },
	{ "hud_continue_positions_3p", 0x114122u, 2u, 0u, 0u, NULL, NULL },
	{ "hud_continue_positions_2p", 0x114128u, 2u, 0u, 0u, NULL, NULL },
	{ "hud_game_over_positions_3p", 0x114158u, 2u, 0u, 0u, NULL, NULL },
	{ "hud_game_over_positions_2p", 0x11415Eu, 2u, 0u, 0u, NULL, NULL },
	{ "hud_ring_count_positions_3p", 0x114190u, 2u, 0u, 0u, NULL, NULL },
	{ "hud_ring_count_positions_2p", 0x114196u, 2u, 0u, 0u, NULL, NULL },
	{ "stage_goals", 0x11419Au, 2u, 0u, 0u, NULL, NULL },
	{ "stage_goal_exit_paths", 0x1141A0u, 1u, 0u, 0u, NULL, NULL },
	{ "sonic_stun_recover_animation", 0x114244u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_stun_recover_animation", 0x114262u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_stun_recover_animation", 0x114280u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_stunned_animation", 0x11429Eu, 0u, 0u, 0u, NULL, NULL },
	{ "tumble_effect_y_offsets", 0x1142AEu, 2u, 0u, 0u, NULL, NULL },
	{ "tumble_effect_depth_offsets", 0x1142C4u, 2u, 1u, 0u, NULL, NULL },
	{ "blown_away_effect_animation", 0x1142E4u, 0u, 0u, 0u, NULL, NULL },
	{ "tumble_effect_animation", 0x1142F6u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_tumble_animations", 0x11430Eu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_tumble_animations", 0x1144DEu, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_tumble_animations", 0x1146AEu, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_knocked_out_animations", 0x11487Eu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_knocked_out_animations", 0x1148F6u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_knocked_out_animations", 0x11496Eu, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_seesaw_launch_animation", 0x1149D6u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_seesaw_launch_animation", 0x1149E2u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_seesaw_launch_animation", 0x1149EEu, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_trapped_animation", 0x1149FAu, 0u, 0u, 0u, NULL, NULL },
	{ "ray_trapped_animation", 0x114A34u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_trapped_animation", 0x114A66u, 0u, 0u, 0u, NULL, NULL },
	{ "sonic_trap_struggle_animations", 0x114AA0u, 4u, 0u, 0u, NULL, "rom" },
	{ "ray_trap_struggle_animations", 0x114AB0u, 4u, 0u, 0u, NULL, "rom" },
	{ "mighty_trap_struggle_animations", 0x114AC0u, 4u, 0u, 0u, NULL, "rom" },
	{ "sonic_pit_sinking_animation", 0x114B18u, 0u, 0u, 0u, NULL, NULL },
	{ "ray_pit_sinking_animation", 0x114B20u, 0u, 0u, 0u, NULL, NULL },
	{ "mighty_pit_sinking_animation", 0x114B28u, 0u, 0u, 0u, NULL, NULL },
	{ "pit_sinking_shadow_animation", 0x114B30u, 0u, 0u, 0u, NULL, NULL },
	{ "edge_voice_scroll_ranges", 0x114B38u, 0u, 0u, 0u, &data_struct_edge_voice_scroll_range, NULL },
	{ "stage_restart_points", 0x114B84u, 2u, 0u, 0u, NULL, NULL },
	{ "player_path_offsets", 0x115528u, 2u, 0u, 0u, NULL, NULL },
	{ "sound_commands", 0x115A32u, 2u, 0u, 0u, NULL, NULL },
	{ "bookkeeping_defaults", 0x115B60u, 2u, 0u, 0u, NULL, NULL },
	{ "starting_health_by_vitality", 0x115B92u, 1u, 0u, 0u, NULL, NULL },
	{ "test_menu_cursor_positions", 0x115BA3u, 1u, 0u, 0u, NULL, NULL },
	{ "game_assignments_cursor_positions", 0x115BBBu, 1u, 0u, 0u, NULL, NULL },
	{ "coin_assignments_cursor_positions", 0x115BCCu, 1u, 0u, 0u, NULL, NULL },
	{ "coin_manual_cursor_positions", 0x115BD7u, 1u, 0u, 0u, NULL, NULL },
	{ "bookkeeping_cursor_positions", 0x115BE2u, 1u, 0u, 0u, NULL, NULL },
	{ "backup_clear_cursor_positions", 0x115BE3u, 1u, 0u, 0u, NULL, NULL },
	{ "test_cursor_arrow", 0x115CEBu, 1u, 0u, 0u, NULL, NULL },
	{ "test_cursor_space", 0x115CEDu, 1u, 0u, 0u, NULL, NULL },
	{ "crt_test_color_bars", 0x115D3Fu, 0u, 0u, 0u, NULL, NULL },
	{ "crt_test_border_lines", 0x115D53u, 2u, 0u, 0u, NULL, NULL },
	{ "cabinet_type_texts", 0x115F2Eu, 4u, 0u, 0u, NULL, "rom" },
	{ "vitality_setting_numbers", 0x115FC0u, 2u, 0u, 0u, NULL, NULL },
	{ "credits_to_start_texts", 0x1161DDu, 4u, 0u, 0u, NULL, "rom" },
	{ "coins_per_credit_texts", 0x116422u, 4u, 0u, 0u, NULL, "rom" },
	{ "bonus_adder_texts", 0x1164BFu, 4u, 0u, 0u, NULL, "rom" },
	{ "coin_setting_texts", 0x116711u, 4u, 0u, 0u, NULL, "rom" },
	{ "coin_setting_texts_individual", 0x116779u, 4u, 0u, 0u, NULL, "rom" },
	{ "individual_coin_setting_numbers", 0x1167B5u, 1u, 0u, 0u, NULL, NULL },
	{ "coin_setting_values", 0x116EC5u, 0u, 0u, 0u, &data_struct_coin_setting_value, NULL },
	{ "chute_1_credit_cell_positions", 0x116F2Du, 1u, 0u, 0u, NULL, NULL },
	{ "chute_2_credit_cell_positions", 0x116F3Fu, 1u, 0u, 0u, NULL, NULL },
	{ "input_test_bits_3p", 0x117080u, 1u, 0u, 0u, NULL, NULL },
	{ "input_test_bits_2p", 0x117082u, 1u, 0u, 0u, NULL, NULL },
	{ "input_test_bits_no_start_3p", 0x11708Au, 1u, 0u, 0u, NULL, NULL },
	{ "input_test_bits_no_start_2p", 0x11708Bu, 1u, 0u, 0u, NULL, NULL },
	{ "input_test_on_texts_3p", 0x117091u, 4u, 0u, 0u, NULL, "rom" },
	{ "input_test_on_texts_2p", 0x117099u, 4u, 0u, 0u, NULL, "rom" },
	{ "input_test_on_texts_no_start_3p", 0x1170B9u, 4u, 0u, 0u, NULL, "rom" },
	{ "input_test_on_texts_no_start_2p", 0x1170BDu, 4u, 0u, 0u, NULL, "rom" },
	{ "input_test_off_texts_3p", 0x1170D5u, 4u, 0u, 0u, NULL, "rom" },
	{ "input_test_off_texts_2p", 0x1170DDu, 4u, 0u, 0u, NULL, "rom" },
	{ "input_test_off_texts_no_start_3p", 0x1170FDu, 4u, 0u, 0u, NULL, "rom" },
	{ "input_test_off_texts_no_start_2p", 0x117101u, 4u, 0u, 0u, NULL, "rom" },
	{ "input_test_cursor_top_limits", 0x1171FDu, 2u, 1u, 0u, NULL, NULL },
	{ "input_test_cursor_bottom_limits", 0x117205u, 2u, 1u, 0u, NULL, NULL },
	{ "memory_test_good_offsets", 0x11775Au, 2u, 0u, 0u, NULL, NULL },
	{ "memory_test_bad_offsets", 0x117780u, 2u, 0u, 0u, NULL, NULL },
	{ "small_large_texts", 0x11786Du, 4u, 0u, 0u, NULL, "rom" },
	{ "attract_demo_1_inputs", 0x117876u, 0u, 0u, 0u, NULL, NULL },
	{ "attract_demo_2_inputs", 0x118876u, 0u, 0u, 0u, NULL, NULL },
};

/* the code at the reset vector */
void game_entry(void)
{
	reset();
}
