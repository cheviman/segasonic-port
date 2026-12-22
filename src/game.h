/**
 *    Name:        game.h
 *    Description: prototypes of the game's functions and the addresses of the code it keeps in memory slots
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#ifndef SONIC_GAME_H
#define SONIC_GAME_H

#include "game/support.h"
#include "ram.h"

/* registers the whole program shares */
extern uint32_t r14, free_objects, fill_value, stack_pointer;
extern struct player *current_player;
extern struct object *current_object;
extern struct object *first_object;
extern struct object *object_cursor;
extern struct object *last_object;

/* the number of each function the game's state holds in a slot: an index into game_functions[] */
enum game_function
{
	NO_FUNCTION,
	FUNCTION_cleared_banner_wait,
	FUNCTION_stage_clear_banner_reveal,
	FUNCTION_stage_clear_banner_hold,
	FUNCTION_banner_sparkle_animate,
	FUNCTION_banner_letter_spin,
	FUNCTION_player_1_start,
	FUNCTION_player_2_start,
	FUNCTION_player_3_start,
	FUNCTION_player_resume,
	FUNCTION_player_join,
	FUNCTION_player_start_stage,
	FUNCTION_player_respawn,
	FUNCTION_player_reset_joined,
	FUNCTION_player_place,
	FUNCTION_player_update,
	FUNCTION_blown_away_effect_update,
	FUNCTION_stuck_effect_update,
	FUNCTION_trap_flash_start,
	FUNCTION_trap_flash_update,
	FUNCTION_trap_start,
	FUNCTION_trap_update,
	FUNCTION_climb_hand_update,
	FUNCTION_player_effect_start,
	FUNCTION_player_effect_update,
	FUNCTION_struggle_marker_update,
	FUNCTION_scene_object_start,
	FUNCTION_scene_object_update,
	FUNCTION_sinking_effect_update,
	FUNCTION_skid_dust_update,
	FUNCTION_slip_effect_update,
	FUNCTION_shadow_1_start,
	FUNCTION_shadow_2_start,
	FUNCTION_shadow_3_start,
	FUNCTION_shadow_update,
	FUNCTION_tumble_effect_update,
	FUNCTION_slip_piece_update,
	FUNCTION_slip_pieces_update,
	FUNCTION_climb_zone_effect_start,
	FUNCTION_climb_zone_effect_update,
	FUNCTION_intro_marker_update,
	FUNCTION_vine_init,
	FUNCTION_SPAWNED_BY_vine_init,
	FUNCTION_vine_swing,
	FUNCTION_vine_bar_update,
	FUNCTION_vine_scroll_stop_init,
	FUNCTION_vine_scroll_stop_wait,
	FUNCTION_vine_scroll_stop_hold,
	FUNCTION_vine_scroll_stop_end,
	FUNCTION_spike_panel_init,
	FUNCTION_SPAWNED_BY_spike_panel_init,
	FUNCTION_spike_panel_hold,
	FUNCTION_spike_panel_update,
	FUNCTION_spike_panel_base_draw,
	FUNCTION_spike_panel_hitbox_update,
	FUNCTION_spike_panel_part_idle,
	FUNCTION_electric_pole_init,
	FUNCTION_electric_pole_wait,
	FUNCTION_electric_pole_rise,
	FUNCTION_electric_pole_update,
	FUNCTION_metal_wall_init,
	FUNCTION_metal_wall_wait,
	FUNCTION_metal_wall_rise,
	FUNCTION_metal_wall_update,
	FUNCTION_metal_wall_broken,
	FUNCTION_flame_machine_init,
	FUNCTION_SPAWNED_BY_flame_machine_init,
	FUNCTION_SPAWNED_BY_flame_machine_init_2,
	FUNCTION_SPAWNED_BY_flame_machine_init_3,
	FUNCTION_SPAWNED_BY_flame_machine_init_4,
	FUNCTION_flame_machine_update,
	FUNCTION_flame_machine_remove,
	FUNCTION_SPAWNED_BY_flame_machine_destroyed,
	FUNCTION_flame_machine_explosion_start,
	FUNCTION_flame_machine_back_wall_update,
	FUNCTION_flame_machine_arm_update,
	FUNCTION_flame_machine_arm_rest,
	FUNCTION_flame_machine_cannon_update,
	FUNCTION_SPAWNED_BY_flame_machine_cannon_update,
	FUNCTION_flame_machine_flame_burn,
	FUNCTION_SPAWNED_BY_flame_machine_arm_take_disc,
	FUNCTION_spiked_disc_hold,
	FUNCTION_spiked_disc_drop,
	FUNCTION_spiked_disc_roll,
	FUNCTION_flame_machine_scroll_stop_wait,
	FUNCTION_flame_machine_scroll_stop_hold,
	FUNCTION_object_type_9_idle,
	FUNCTION_SPAWNED_BY_flame_machine_destroyed_2,
	FUNCTION_flame_machine_wreck_draw,
	FUNCTION_treadmill_init,
	FUNCTION_SPAWNED_BY_treadmill_init,
	FUNCTION_SPAWNED_BY_treadmill_init_2,
	FUNCTION_SPAWNED_BY_treadmill_init_3,
	FUNCTION_treadmill_update,
	FUNCTION_treadmill_roller_update,
	FUNCTION_treadmill_gate_update,
	FUNCTION_treadmill_gate_half_update,
	FUNCTION_flame_jet_init,
	FUNCTION_SPAWNED_BY_flame_jet_init,
	FUNCTION_flame_jet_nozzle_update,
	FUNCTION_flame_jet_pilot,
	FUNCTION_flame_jet_ignite,
	FUNCTION_flame_jet_burn,
	FUNCTION_push_crate_init,
	FUNCTION_SPAWNED_BY_push_crate_init,
	FUNCTION_push_crate_update,
	FUNCTION_push_crate_break,
	FUNCTION_push_crate_move,
	FUNCTION_push_crate_stop_post_update,
	FUNCTION_sign_start_from_type,
	FUNCTION_handle_rod_init,
	FUNCTION_SPAWNED_BY_handle_rod_init,
	FUNCTION_SPAWNED_BY_handle_rod_init_2,
	FUNCTION_handle_rod_handle_init,
	FUNCTION_handle_rod_wait,
	FUNCTION_handle_rod_start_swing,
	FUNCTION_handle_rod_swing,
	FUNCTION_handle_rod_hang,
	FUNCTION_handle_rod_remove,
	FUNCTION_handle_rod_handle_update,
	FUNCTION_handle_rod_post_init,
	FUNCTION_handle_rod_post_update,
	FUNCTION_handle_rod_post_fall,
	FUNCTION_spear_trap_init_100,
	FUNCTION_spear_trap_init_300,
	FUNCTION_spear_trap_wait,
	FUNCTION_spear_trap_rise,
	FUNCTION_spear_trap_stay_up,
	FUNCTION_spear_trap_retract,
	FUNCTION_ice_launcher_init,
	FUNCTION_ice_launcher_update,
	FUNCTION_SPAWNED_BY_ice_launcher_update,
	FUNCTION_ice_cube_slide,
	FUNCTION_object_type_17_idle,
	FUNCTION_padded_wall_init,
	FUNCTION_SPAWNED_BY_padded_wall_init,
	FUNCTION_padded_wall_update,
	FUNCTION_wall_pad_update,
	FUNCTION_cactus_init,
	FUNCTION_cactus_update,
	FUNCTION_SPAWNED_BY_spawn_whirlwind,
	FUNCTION_whirlwind_aim,
	FUNCTION_whirlwind_move,
	FUNCTION_whirlwind_vanish,
	FUNCTION_centipede_init,
	FUNCTION_SPAWNED_BY_centipede_init,
	FUNCTION_centipede_chase,
	FUNCTION_centipede_leave,
	FUNCTION_centipede_segment_wait,
	FUNCTION_centipede_segment_follow,
	FUNCTION_centipede_tail_wait,
	FUNCTION_centipede_tail_follow,
	FUNCTION_SPAWNED_BY_spawn_centipede_sand_puff,
	FUNCTION_sand_puff_start,
	FUNCTION_sand_puff_animate,
	FUNCTION_crawler_init,
	FUNCTION_SPAWNED_BY_crawler_init,
	FUNCTION_crawler_head_update,
	FUNCTION_crawler_segment_animate,
	FUNCTION_crawler_segment_update,
	FUNCTION_SPAWNED_BY_spawn_eggman_booth,
	FUNCTION_eggman_booth_slide_in,
	FUNCTION_eggman_booth_animate,
	FUNCTION_object_type_4_idle,
	FUNCTION_wall_piece_init,
	FUNCTION_wall_piece_draw,
	FUNCTION_shaking_block_init,
	FUNCTION_shaking_block_animate,
	FUNCTION_sand_rock_init,
	FUNCTION_sand_rock_update,
	FUNCTION_snow_mound_init,
	FUNCTION_snow_mound_update,
	FUNCTION_rock_wall_init,
	FUNCTION_rock_wall_update,
	FUNCTION_SPAWNED_BY_spawn_eggman_teleport,
	FUNCTION_eggman_teleport_init,
	FUNCTION_eggman_teleport_animate,
	FUNCTION_sand_arch_init,
	FUNCTION_SPAWNED_BY_sand_arch_init,
	FUNCTION_sand_arch_update,
	FUNCTION_sand_arch_ball_init,
	FUNCTION_sand_arch_ball_delay,
	FUNCTION_sand_arch_ball_move,
	FUNCTION_sand_arch_ball_gone,
	FUNCTION_fence_post_init,
	FUNCTION_SPAWNED_BY_fence_post_init,
	FUNCTION_fence_post_start,
	FUNCTION_fence_post_update,
	FUNCTION_fence_post_draw,
	FUNCTION_SPAWNED_BY_spawn_bubble_column,
	FUNCTION_bubble_column_init,
	FUNCTION_bubble_column_animate,
	FUNCTION_mine_init,
	FUNCTION_mine_float,
	FUNCTION_mine_fall,
	FUNCTION_mine_sink,
	FUNCTION_mine_explode,
	FUNCTION_SPAWNED_BY_spawn_mine_splash,
	FUNCTION_mine_splash_animate,
	FUNCTION_eggman_scene_init,
	FUNCTION_SPAWNED_BY_eggman_scene_init,
	FUNCTION_eggman_scene_wait,
	FUNCTION_eggman_scene_pause,
	FUNCTION_eggman_scene_talk,
	FUNCTION_eggman_scene_press_button,
	FUNCTION_eggman_scene_run_off,
	FUNCTION_button_box_init,
	FUNCTION_button_box_wait,
	FUNCTION_button_box_rise,
	FUNCTION_button_box_press,
	FUNCTION_draw_button_box,
	FUNCTION_sliding_door_init,
	FUNCTION_sliding_door_wait,
	FUNCTION_sliding_door_open,
	FUNCTION_sliding_door_draw,
	FUNCTION_lid_trap_init,
	FUNCTION_lid_trap_update,
	FUNCTION_turtle_init,
	FUNCTION_turtle_wait,
	FUNCTION_turtle_surface,
	FUNCTION_turtle_drop_rings,
	FUNCTION_turtle_swim,
	FUNCTION_eel_init,
	FUNCTION_SPAWNED_BY_eel_init,
	FUNCTION_SPAWNED_BY_eel_init_2,
	FUNCTION_eel_anchor_update,
	FUNCTION_eel_anchor_wait_explode,
	FUNCTION_eel_head_move,
	FUNCTION_eel_segment_move,
	FUNCTION_eel_head_explode_delay,
	FUNCTION_eel_segment_explode_delay,
	FUNCTION_eel_piece_explode,
	FUNCTION_eel_piece_gone,
	FUNCTION_breakable_panel_init,
	FUNCTION_breakable_panel_wait,
	FUNCTION_breakable_panel_break,
	FUNCTION_draw_breakable_panel,
	FUNCTION_white_puff_init,
	FUNCTION_white_puff_animate,
	FUNCTION_checker_pad_init,
	FUNCTION_checker_pad_animate,
	FUNCTION_static_triangle_init,
	FUNCTION_static_triangle_animate,
	FUNCTION_railing_init,
	FUNCTION_SPAWNED_BY_railing_init,
	FUNCTION_railing_draw,
	FUNCTION_railing_side_update,
	FUNCTION_spike_gate_init,
	FUNCTION_SPAWNED_BY_spike_gate_init,
	FUNCTION_SPAWNED_BY_spike_gate_init_2,
	FUNCTION_spike_gate_pillar_update,
	FUNCTION_spike_gate_beam_rise,
	FUNCTION_spike_gate_beam_hold,
	FUNCTION_spike_gate_beam_drop,
	FUNCTION_spike_gate_beam_wait,
	FUNCTION_SPAWNED_BY_spawn_eel_den,
	FUNCTION_eel_den_init,
	FUNCTION_eel_den_wait,
	FUNCTION_eel_den_collapse,
	FUNCTION_eel_den_draw,
	FUNCTION_stepped_wall_init,
	FUNCTION_stepped_wall_draw,
	FUNCTION_debug_sprite_mover_update,
	FUNCTION_escape_alarm_flash,
	FUNCTION_ending_tower_animate,
	FUNCTION_ending_debris_1_fly,
	FUNCTION_ending_debris_2_fly,
	FUNCTION_ending_debris_3_fly,
	FUNCTION_ending_tower_blast_1,
	FUNCTION_ending_tower_blast_2,
	FUNCTION_ending_tower_blast_3,
	FUNCTION_ending_horizon_blast_1,
	FUNCTION_ending_horizon_blast_2,
	FUNCTION_ending_horizon_blast_3,
	FUNCTION_ending_horizon_blast_4,
	FUNCTION_ending_horizon_blast_5,
	FUNCTION_ending_horizon_blast_6,
	FUNCTION_ending_horizon_blast_7,
	FUNCTION_ending_horizon_blast_8,
	FUNCTION_ending_horizon_blast_9,
	FUNCTION_ending_big_explosion,
	FUNCTION_ending_flash_to_white,
	FUNCTION_ending_horizon_show,
	FUNCTION_ending_dust_cloud_rise,
	FUNCTION_ending_sonic_run_forward,
	FUNCTION_ending_ray_run_forward,
	FUNCTION_ending_mighty_run_forward,
	FUNCTION_ending_road_scroll,
	FUNCTION_ending_credits_fade_in,
	FUNCTION_ending_credits_spawner_run,
	FUNCTION_ending_music_play,
	FUNCTION_ending_portrait_show,
	FUNCTION_ending_name_plate_show,
	FUNCTION_ending_credits_team_logo_scroll,
	FUNCTION_ending_credits_director_scroll,
	FUNCTION_ending_credits_program_scroll,
	FUNCTION_ending_credits_design_scroll,
	FUNCTION_ending_credits_sound_scroll,
	FUNCTION_ending_credits_voice_actor_scroll,
	FUNCTION_ending_credits_special_thanks_scroll,
	FUNCTION_ending_window_open,
	FUNCTION_ending_credits_fade_out,
	FUNCTION_ending_eggman_scene_fade_in,
	FUNCTION_ending_eggman_fly_in,
	FUNCTION_ending_eggman_turn,
	FUNCTION_ending_eggman_scene_fade_out,
	FUNCTION_ending_close_up_fade_in,
	FUNCTION_ending_eggman_fly_away,
	FUNCTION_ending_sonic_run_across,
	FUNCTION_ending_ray_run_across,
	FUNCTION_ending_mighty_run_across,
	FUNCTION_ring_spin,
	FUNCTION_still_ring_wait,
	FUNCTION_carried_ring_wait,
	FUNCTION_carried_ring_spin,
	FUNCTION_scattered_ring_wait,
	FUNCTION_scattered_ring_live,
	FUNCTION_scattered_ring_vanish,
	FUNCTION_sparkle_start,
	FUNCTION_sparkle_animate,
	FUNCTION_gauge_ring_update,
	FUNCTION_spawn_objects_by_handler,
	FUNCTION_stage_03_floor_block_start,
	FUNCTION_stage_03_floor_block_update,
	FUNCTION_spiked_roller_start,
	FUNCTION_spiked_roller_update,
	FUNCTION_roller_fixed_zone_update,
	FUNCTION_catapult_x_start,
	FUNCTION_catapult_y_start,
	FUNCTION_catapult_wait_for_platform,
	FUNCTION_catapult_update,
	FUNCTION_catapult_base_update,
	FUNCTION_catapult_dummy_update,
	FUNCTION_goal_unlocker_start,
	FUNCTION_arrow_board_start,
	FUNCTION_arrow_board_wait_for_platform,
	FUNCTION_arrow_board_ride,
	FUNCTION_pebble_start,
	FUNCTION_pebble_update,
	FUNCTION_propped_board_start,
	FUNCTION_propped_board_update,
	FUNCTION_board_prop_start,
	FUNCTION_board_prop_update,
	FUNCTION_boulder_start,
	FUNCTION_boulder_wait,
	FUNCTION_boulder_roll,
	FUNCTION_door_wall_start,
	FUNCTION_door_wall_wait_to_burst,
	FUNCTION_door_roller_update,
	FUNCTION_fireball_emitter_start,
	FUNCTION_fireball_emitter_update,
	FUNCTION_bouncing_fireball_update,
	FUNCTION_knocked_object_fly,
	FUNCTION_chaser_back_zone_check_parent,
	FUNCTION_chaser_back_zone_update,
	FUNCTION_roller_back_zone_update,
	FUNCTION_machine_start,
	FUNCTION_machine_run,
	FUNCTION_machine_fire_update,
	FUNCTION_fireball_start,
	FUNCTION_fireball_fly,
	FUNCTION_flame_start,
	FUNCTION_flame_burn,
	FUNCTION_rising_flame_update,
	FUNCTION_how_to_play_button_hand_start,
	FUNCTION_how_to_play_button_hand_update,
	FUNCTION_how_to_play_trackball_hand_start,
	FUNCTION_how_to_play_trackball_hand_update,
	FUNCTION_how_to_play_panel_start,
	FUNCTION_how_to_play_panel_show,
	FUNCTION_opening_ground_start,
	FUNCTION_opening_ground_run,
	FUNCTION_opening_machine_start,
	FUNCTION_opening_machine_update,
	FUNCTION_player_pacer_start,
	FUNCTION_player_pacer_update,
	FUNCTION_exit_door_start,
	FUNCTION_exit_door_wait_for_switch,
	FUNCTION_exit_door_show,
	FUNCTION_stage_05_floor_patch_start,
	FUNCTION_stage_05_floor_patch_show,
	FUNCTION_bubble_start,
	FUNCTION_bubble_update,
	FUNCTION_bubble_near_parent_update,
	FUNCTION_spiked_press_start,
	FUNCTION_spiked_press_update,
	FUNCTION_cage_start,
	FUNCTION_cage_bar_start,
	FUNCTION_cage_bar_update,
	FUNCTION_sign_start,
	FUNCTION_sign_show_unless_mode_32,
	FUNCTION_sign_show_while_player_busy,
	FUNCTION_sign_show_until_goal_unlocked,
	FUNCTION_sign_show_while_parent_still,
	FUNCTION_sign_show_until_gate_closed,
	FUNCTION_sign_show_until_cage_bar_hit,
	FUNCTION_sign_show_unless_stage_0,
	FUNCTION_sign_show,
	FUNCTION_sign_follow_parent,
	FUNCTION_sign_follow_player,
	FUNCTION_screen_sign_show,
	FUNCTION_floor_sign_update,
	FUNCTION_spreading_flame_start,
	FUNCTION_spreading_flame_burn,
	FUNCTION_stage_03_end_pillar_show,
	FUNCTION_exit_gate_update,
	FUNCTION_ram_target_update,
	FUNCTION_ram_target_part_update,
	FUNCTION_eggman_speech_start,
	FUNCTION_eggman_speech_run,
	FUNCTION_scenery_sprite_start,
	FUNCTION_scenery_sprite_draw_until_you_failed,
	FUNCTION_scenery_sprite_draw,
	FUNCTION_scenery_sprite_draw_until_offscreen,
	FUNCTION_scenery_sprite_draw_wide_margin,
	FUNCTION_scenery_sprite_cycle_palette_start,
	FUNCTION_scenery_sprite_cycle_palette,
	FUNCTION_fire_vent_spawner_start,
	FUNCTION_fire_vent_spawner_update,
	FUNCTION_fire_vent_start,
	FUNCTION_fire_vent_update,
	FUNCTION_fire_vent_burst_animate,
	FUNCTION_group_leader_hold_start,
	FUNCTION_group_leader_hold_wait,
	FUNCTION_collapsing_bridge_plank_update,
	FUNCTION_burning_boulder_start,
	FUNCTION_burning_boulder_update,
	FUNCTION_burning_boulder_flame_start,
	FUNCTION_burning_boulder_flame_flicker,
	FUNCTION_ember_emitter_start,
	FUNCTION_ember_emitter_move,
	FUNCTION_falling_ember_update,
	FUNCTION_scene_carrier_start,
	FUNCTION_scene_carrier_move,
	FUNCTION_seesaw_start,
	FUNCTION_seesaw_tilt,
	FUNCTION_metal_platform_base_start,
	FUNCTION_metal_platform_base_draw,
	FUNCTION_metal_platform_start,
	FUNCTION_metal_platform_update,
	FUNCTION_fire_wall_start,
	FUNCTION_fire_wall_rise,
	FUNCTION_fire_trench_start,
	FUNCTION_fire_trench_update,
	FUNCTION_fire_trench_flame_burn,
	FUNCTION_ridden_object_start,
	FUNCTION_ridden_object_fall,
	FUNCTION_ridden_object_follow,
	FUNCTION_bridge_fire_start,
	FUNCTION_bridge_fire_rise,
	FUNCTION_lava_flow_start,
	FUNCTION_lava_flow_wait,
	FUNCTION_lava_flow_advance,
	FUNCTION_lava_flow_segment_follow,
	FUNCTION_lava_flame_burn,
	FUNCTION_lava_steam_puff_update,
	FUNCTION_ice_block_row_start,
	FUNCTION_ice_block_update,
	FUNCTION_ice_platform_leader_move,
	FUNCTION_ice_platform_piece_update,
	FUNCTION_ice_floor_start,
	FUNCTION_ice_floor_block_update,
	FUNCTION_icicle_dropper_start,
	FUNCTION_icicle_dropper_move,
	FUNCTION_icicle_dropper_finish,
	FUNCTION_icicle_update,
	FUNCTION_icicle_buried_part_draw,
	FUNCTION_icicle_cracks_spread,
	FUNCTION_icicle_shadow_follow,
	FUNCTION_tornado_start,
	FUNCTION_tornado_move,
	FUNCTION_tornado_column_circle,
	FUNCTION_tornado_hazard_update,
	FUNCTION_tornado_rear_zone_follow,
	FUNCTION_quicksand_start,
	FUNCTION_quicksand_swirl,
	FUNCTION_sinkhole_start,
	FUNCTION_sinkhole_open,
	FUNCTION_sand_patch_start,
	FUNCTION_sand_patch_draw,
	FUNCTION_rimmed_sinkhole_start,
	FUNCTION_rimmed_sinkhole_open,
	FUNCTION_rimmed_sinkhole_edge_zone_update,
	FUNCTION_sand_block_leader_wait,
	FUNCTION_sand_block_leader_move,
	FUNCTION_sand_block_update,
	FUNCTION_sand_face_update,
	FUNCTION_sand_streams_update,
	FUNCTION_sink_swirl_start,
	FUNCTION_sink_swirl_animate,
	FUNCTION_brick_wall_init,
	FUNCTION_brick_wall_wait,
	FUNCTION_brick_dust_animate,
	FUNCTION_biting_head_init,
	FUNCTION_biting_head_wait,
	FUNCTION_biting_head_chase,
	FUNCTION_fire_front_init,
	FUNCTION_fire_front_chase,
	FUNCTION_falling_grate_update,
	FUNCTION_rising_saw_init,
	FUNCTION_rising_saw_rise,
	FUNCTION_saw_blade_update,
	FUNCTION_saw_sparks_update,
	FUNCTION_saw_shaft_update,
	FUNCTION_grate_steps_init,
	FUNCTION_build_grate_steps,
	FUNCTION_grate_step_update,
	FUNCTION_grate_step_debris_fly,
	FUNCTION_build_saw_shaft_base,
	FUNCTION_saw_shaft_base_draw,
	FUNCTION_river_raft_spawner_init,
	FUNCTION_river_raft_spawner_update,
	FUNCTION_river_raft_update,
	FUNCTION_river_raft_foam_update,
	FUNCTION_clipped_copy_sprite_update,
	FUNCTION_geyser_front_init,
	FUNCTION_geyser_front_wait,
	FUNCTION_geyser_front_rise,
	FUNCTION_geyser_wait,
	FUNCTION_geyser_erupt,
	FUNCTION_waterfall_move,
	FUNCTION_river_water_update,
	FUNCTION_stone_block_init,
	FUNCTION_stone_block_draw,
	FUNCTION_geyser_line_move,
	FUNCTION_geyser_burst_start,
	FUNCTION_geyser_burst_erupt,
	FUNCTION_propeller_machine_init,
	FUNCTION_propeller_machine_chase,
	FUNCTION_barred_gate_init,
	FUNCTION_barred_gate_update,
	FUNCTION_scene_anchor_init,
	FUNCTION_scene_anchor_update,
	FUNCTION_railing_spawner_init,
	FUNCTION_railing_spawner_update,
	FUNCTION_railing_segment_start,
	FUNCTION_railing_segment_draw,
	FUNCTION_SPAWNED_BY_spawn_objects_by_type,
	FUNCTION_delete_object_and_children,
	FUNCTION_explosion_animate,
	FUNCTION_released_ring_wait,
	FUNCTION_released_ring_start,
	FUNCTION_released_ring_bounce,
	FUNCTION_SPAWNED_BY_spawn_debris,
	FUNCTION_debris_fly,
	FUNCTION_build_ranking_display,
	FUNCTION_SPAWNED_BY_build_ranking_display,
	FUNCTION_SPAWNED_BY_build_ranking_display_2,
	FUNCTION_ranking_title_spin_in,
	FUNCTION_ranking_title_pause,
	FUNCTION_ranking_title_rise,
	FUNCTION_draw_ranking_title,
	FUNCTION_ranking_display_scroll_in,
	FUNCTION_ranking_display_hold,
	FUNCTION_ranking_display_end,
	FUNCTION_ranking_row_update,
	FUNCTION_SPAWNED_BY_start_character_chooser,
	FUNCTION_SPAWNED_BY_start_character_chooser_2,
	FUNCTION_character_chooser_wait,
	FUNCTION_character_chooser_turn,
	FUNCTION_character_chooser_chosen,
	FUNCTION_character_select_countdown_update,
	FUNCTION_join_character_chooser_update,
	FUNCTION_wall_update,
	FUNCTION_crumbling_floor_update,
	FUNCTION_group_leader_wait,
	FUNCTION_group_leader_move,
	FUNCTION_lava_rock_update,
	FUNCTION_lava_column_start,
	FUNCTION_lava_column_rise,
	FUNCTION_lava_column_toss_start,
	FUNCTION_lava_column_toss,
	FUNCTION_lava_column_land,
	FUNCTION_group_slot_trigger_update,
	FUNCTION_rope_bridge_plank_update,
	FUNCTION_falling_rock_bounce,
	FUNCTION_stage_00_platform_start,
	FUNCTION_stage_00_platform_stand,
	FUNCTION_stage_00_platform_break,
	FUNCTION_stage_00_geyser_rise,
	FUNCTION_stage_00_geyser_column_start,
	FUNCTION_stage_00_geyser_column_rise,
	FUNCTION_rock_debris_fly,
	FUNCTION_stage_06_lightning_animate,
	FUNCTION_message_box_show,
	FUNCTION_map_intro_update,
	FUNCTION_map_screen_update,
	FUNCTION_map_eggman_update,
	FUNCTION_map_eggman_hands_update,
	FUNCTION_title_emblem_animate,
	FUNCTION_title_land_slide,
	FUNCTION_timed_spawner_run,
	FUNCTION_title_flying_craft_move,
	FUNCTION_title_smoke_puff_animate,
	FUNCTION_title_clouds_1_drift,
	FUNCTION_title_clouds_2_drift,
	FUNCTION_title_clouds_3_drift,
	FUNCTION_title_sky_wave,
	FUNCTION_ring_tally_percent_update,
	FUNCTION_ring_tally_end_sound_wait,
	FUNCTION_ring_tally_ticker_update,
	FUNCTION_ring_tally_player_1_update,
	FUNCTION_ring_tally_player_2_update,
	FUNCTION_ring_tally_player_3_update,
	FUNCTION_empty_vblank_hook,
	FUNCTION_apply_video_registers,
	FUNCTION_swap_sprite_buffers,
	FUNCTION_swap_sprite_buffers_now,
	FUNCTION_cancel_sprite_buffer_swap,
	FUNCTION_irq_vblank_start,
	FUNCTION_irq_vblank_end,
	FUNCTION_irq_sound,
	FUNCTION_irq_timer0,
	FUNCTION_irq_timer1,
	FUNCTION_COUNT    /* (how many numbers there are) */
};
uint32_t function_number(uint32_t address);     /* the number of the function at a V70 address read
                                                   out of the program ROM's tables (the projection's) */
uint32_t object_handler(const struct object *object);
void object_set_handler(struct object *object, uint32_t function);
uint32_t object_next_handler(const struct object *object);
void object_set_next_handler(struct object *object, uint32_t function);
uint32_t function_address(uint32_t number);    /* where the original has a function (projection.c) */
void call_metal_wall_rise(void);
void call_metal_wall_update(void);
void call_push_crate_move(void);
void call_spawn_objects_by_handler(void);
void call_delete_object_and_children(void);
void call_join_character_chooser_update(void);

/* arcade/board_memory_tests.c: the test mode's RAM tests of the board's chips (work, video, sprite, palette and sound RAM): they test the board */
void test_work_ram(void);
void test_work_ram_verify(void);
void test_video_ram(void);
void test_video_ram_verify(void);
void test_sprite_ram(void);
void test_sprite_ram_verify(void);
void test_palette_ram(void);
void test_palette_ram_verify_first_half(void);
void test_palette_ram_fill_second_half(void);
void test_palette_ram_verify_second_half(void);
void test_sound_ram(void);
void test_sound_ram_verify(void);

/* engine/contacts.c: contacts between objects and players: the zones, the hitter, touchable, rider, platform and wall lists, and the checks that pair them */
uint16_t check_zones(uint16_t box_edge);
uint8_t add_to_zone_list(uint32_t old_head);
void check_hits(uint32_t *p_box_edge, uint32_t *p_distance, uint32_t *p_dy, uint32_t *p_edge_or_centre_y, uint32_t *p_radius, uint32_t *p_centre_offset, uint32_t *p_previous);
void check_hit(struct object *other, struct object *hitter, uint32_t *p_box_edge, uint32_t *p_distance, uint32_t *p_dy, uint32_t *p_edge_or_centre_y, uint32_t *p_radius, uint32_t *p_centre_offset, uint32_t *p_previous);
void add_to_hitter_list(void);
uint16_t add_to_touchable_list(uint32_t old_head);
void add_to_rider_list(void);
void add_to_platform_list(void);
void check_platforms(uint32_t *p_middle, uint32_t *p_plank, uint32_t *p_span, uint32_t *p_sag, uint32_t *p_sag_step, uint32_t *p_load_count, uint32_t *p_passes_left, uint32_t *p_platform, uint32_t *p_load_list);
void compute_bridge_sag(struct bridge_load *load_list, uint16_t plank_count, uint32_t *p_middle, uint32_t *p_plank, uint32_t *p_span, uint32_t *p_sag, uint32_t *p_sag_step, uint32_t *p_count, uint32_t *p_passes_left, uint32_t *p_load_entry, uint32_t *p_sag_curve);
void add_to_wall_list(void);
uint16_t check_walls(uint16_t hitbox_offset);

/* engine/geometry.c: between the map and the screen: projecting objects, the floor under a point, unprojecting a screen point; square roots, angles and BCD */
void side_of_box(struct object *other, uint32_t *p_hitbox_offset_y, uint32_t *p_sides);
uint32_t set_speed_from_direction(void);
void polar_to_xy(uint32_t *p_cos_part, uint32_t *p_angle, uint32_t *p_length);
uint16_t set_speed_from_player_speed(void);
void project_object(uint32_t *p_screen_y, uint32_t *p_depth);
void update_screen_position(uint32_t *p_screen_y, uint32_t *p_depth);
void project_point(uint32_t z, uint32_t *p_projected_y, uint32_t *p_point_x, uint32_t *p_point_y);
void point_to_screen(uint16_t projected_x, uint32_t z, uint32_t *p_projected_y, uint32_t *p_screen_x, uint32_t *p_screen_y);
uint16_t project_object_2(void);
void find_nearby_floor_blocks(uint32_t *p_corner_y, uint32_t *p_floor_block, uint32_t *p_bounds_offset, uint32_t *p_nearby_count, uint32_t *p_corners_left, uint32_t *p_left, uint32_t *p_right);
void find_floor(uint32_t *p_x, uint32_t *p_y, uint32_t *p_block_offset, uint32_t *p_slope_height, uint32_t *p_cursor);
void find_floor_no_block(uint32_t *p_x, uint32_t *p_slope_height, uint32_t *p_cursor);
void find_floor_set_floor_z(const struct floor_block *block, uint32_t *p_x, uint32_t *p_slope_height, uint32_t *p_cursor);
void get_floor_z_at_point(uint32_t x, uint32_t y, uint32_t *p_floor_z, uint32_t *p_block);
uint32_t find_floor_block_at_point(uint32_t x, uint32_t y);
void screen_point_to_ground(uint32_t z, uint32_t *p_point_x, uint32_t *p_point_y);
void unproject_point(uint32_t *p_point_x, uint32_t *p_point_y);
uint32_t square_root(uint32_t value);
void angle_of_vector(uint32_t dy, uint32_t *p_dx, uint32_t *p_octant);
uint32_t convert_from_bcd(uint32_t value);
void convert_to_bcd(uint32_t *p_value, uint32_t *p_digit);
void convert_64_to_bcd(uint32_t *p_number_low, uint32_t *p_number_high, uint32_t *p_bcd_high);

/* engine/objects.c: the object system: the object list and its two pools, allocating, linking and deleting objects, spawning them from the stage lists (by type, by handler, in groups led by a leader), and what the stage objects share */
void move_object_to_next_stage_slot(void);
void next_random(uint32_t *p_random_value, uint32_t *p_words_left, uint32_t *p_random_offset);
void create_child_shadow_unscaled(uint32_t shadow);
void create_child_shadow_9ffe(uint16_t scale, uint32_t shadow);
void create_child_shadow(uint16_t scale, struct object *shadow);
void draw_child_shadow(void);
uint32_t is_floor_block_off_screen(void);
uint32_t is_off_screen(void);
uint32_t is_off_screen_margin(uint16_t margin_x, uint16_t margin_y);
uint32_t check_left_screen(void);
uint32_t check_left_screen_margin(uint16_t margin);
uint32_t check_left_screen_margins(uint16_t margin, uint16_t unseen_margin);
void allocate_object_outside_loop(uint32_t *p_free_count, struct object **p_object);
void delete_object_outside_loop(struct object *object, uint32_t *p_free_count, struct object **p_previous);
void spawn_objects_by_handler(uint32_t *p_list_offset, uint32_t *p_record, uint32_t *p_object);
void reset_linked_objects_flag(void);
void start_spawns_by_type(void);
void spawn_objects_by_type(struct object **p_player_object, uint32_t *p_player_index, uint32_t *p_first, uint32_t *p_projected_x, uint32_t *p_projected_y, uint32_t *p_object_type, uint32_t *p_object);
void count_active_players(struct object **p_player_object, uint32_t *p_player_index);
void spawn_object_with_pieces(uint32_t return_address, uint32_t *p_spawned, uint32_t *p_piece_count, uint32_t *p_free_count, uint32_t *p_first, uint32_t *p_block);
void add_pieces_to_current_object(uint32_t *p_spawned, uint32_t *p_free_count, uint32_t *p_first, uint32_t *p_block);
void add_object_pieces(uint32_t *p_spawned, uint32_t *p_piece_count, uint32_t *p_free_count, uint32_t *p_first, uint32_t *p_block);
void spawn_objects(uint32_t return_address, uint32_t *p_spawned, struct object **p_first, uint32_t *p_block);
void unlink_child_chain(struct object *object);
void init_object(uint32_t object);
void init_object_2(uint32_t object);
void init_object_fields(struct object *object, uint8_t mode);
void clear_object_speeds(void);
void init_object_fields_tail(struct object *object, uint8_t mode);
void move_object_projected(uint32_t *p_screen_y, uint32_t *p_block_offset, uint32_t *p_slope_height, uint32_t *p_cursor);
void unproject_object(uint32_t *p_screen_y, uint32_t *p_block_offset, uint32_t *p_slope_height, uint32_t *p_cursor);
uint8_t update_screen_position_no_offset(void);
void move_object_projected_no_floor(void);
uint8_t is_on_screen(void);
void delete_if_off_screen(uint32_t *p_deleted, uint32_t *p_block_offset, uint32_t *p_slope_height);
void delete_object_and_children(uint32_t *p_deleted, uint32_t *p_block_offset, uint32_t *p_slope_height);
void copy_position_to(struct object *object);
void place_sprite_near_cursor(uint16_t offset_x, uint16_t offset_y);
void copy_position_to_cursor(void);
void copy_position_from_cursor(void);
void copy_screen_position_from_cursor(void);
uint32_t face_nearest_player(uint32_t direction, uint32_t octant);
void find_nearest_player_x(void);
uint32_t face_object(struct object *target);
uint32_t distance_to_object(struct object *target);
uint32_t direction_to_object(struct object *target);
void distance_xy_to_object(struct object *target, uint32_t *p_distance_x, uint32_t *p_distance_y);
void fall_to_floor(uint32_t *p_height, uint32_t *p_over_pit, uint32_t *p_z);
uint8_t place_sprite_at_cursor_floor(void);
void direction_to_speed(uint32_t speed, uint32_t *p_direction, uint32_t *p_speed_x, uint32_t *p_speed_y);
uint16_t cursor_floor_screen_y(uint32_t floor_screen_y);
void explode_object_medium(void);
void explode_object(void);
void explosion_animate(void);
void drop_rings(uint32_t shadow, uint32_t *p_allocated, uint32_t *p_release_delay, uint32_t *p_random_value, uint32_t *p_ring);
void released_ring_wait(void);
void released_ring_start(void);
void released_ring_bounce(void);
void released_ring_move(uint32_t cursor);
struct object *spawn_debris(uint32_t spawned, uint16_t count, uint32_t block, struct object *piece);
void debris_fly(void);
void spawn_object_groups(uint32_t *p_list_offset, uint32_t *p_free_stack, uint32_t *p_slope_z, uint32_t *p_count, uint32_t *p_object);
void spawn_object_groups_mark_silent(uint32_t record, uint32_t *p_list_offset, uint32_t *p_slope_z, uint32_t *p_count, uint32_t *p_object);
void spawn_object_groups_no_depth_step(uint32_t record, uint32_t *p_list_offset, uint32_t *p_slope_z, uint32_t *p_count, uint32_t *p_object);
void spawn_object_groups_build_group(uint32_t record, uint32_t *p_list_offset, uint32_t *p_slope_z, uint32_t *p_count, uint32_t *p_object);
void crumbling_floor_update(void);
void crumbling_floor_crack(void);
void crumbling_floor_play_crack_steps(void);
void crumbling_floor_start_falling(void);
void crumbling_floor_draw(void);
void spawn_group_leader(const struct leader_spawn *record, uint32_t *p_spawned, uint32_t *p_leader);
void group_leader_wait(void);
void group_leader_move(void);
void group_leader_read_script(void);
void group_leader_move_step(void);
void spawn_object_groups_2(uint32_t *p_list_offset, uint32_t *p_count, uint32_t *p_object);
void spawn_object_groups_2_pick_bridge(uint32_t record, uint32_t *p_list_offset, uint32_t *p_count, uint32_t *p_object);
void spawn_object_groups_2_build_group(uint32_t record, uint32_t plank_count_var, uint32_t *p_list_offset, uint32_t *p_count, uint32_t *p_object);
void reset_objects(uint32_t *p_block, uint32_t *p_stack_slot);
void reset_objects_alt(void);
void run_objects(void);
void reset_object_list(void);
void take_free_object(uint32_t *p_free_count, struct object **p_object);
struct object *allocate_object_or_start_list(struct object *object);
void allocate_object(uint32_t *p_free_count, struct object **p_object);
void link_object(struct object *object);
void allocate_object_after_current(void);
void delete_current_object(void);
void push_free_object(void);
void delete_next_object(void);
void delete_object(struct object *object, uint32_t *p_free_count, struct object **p_previous);
void reset_object_pool_2(uint32_t *p_block, uint32_t *p_stack_slot);
void reset_object_pool_2_alt(void);
void allocate_object_2(uint32_t *p_free_count, uint32_t *p_free_stack, struct object **p_object);
uint32_t free_object_2(uint16_t object);

/* engine/sprites.c: animation and the sprite list: animation steps (frames, flips, moves, offsets, multi-part sprites), part palette cycles, the depth buckets, build_sprite_list and the buffer swap at VBLANK */
void cycle_part_palettes(void);
void animate_with_flags(uint32_t *p_frame, uint32_t *p_at_last_step);
void animate_step_with_flags(uint32_t *p_frame, uint32_t *p_at_last_step);
void animate(uint32_t *p_frame, uint32_t *p_wrapped, uint32_t *p_at_last_step);
void animate_step(uint32_t *p_frame, uint32_t *p_wrapped, uint32_t *p_at_last_step);
uint8_t animate_and_move(uint32_t at_last_step);
uint32_t animate_around_anchor(void);
void set_step_around_anchor(uint32_t frame, const struct animation_step *steps);
uint8_t animate_with_screen_offset(uint32_t at_last_step);
void apply_step_screen_offset(void);
void add_step_screen_offset(uint32_t step_offset);
void animate_part_list(void);
void animate_part_list_step(void);
void animate_all_parts(uint32_t *p_at_last_step, uint32_t *p_part);
void init_sprites_without_swaps(void);
void init_sprites_swapping_every_frame(void);
void init_sprites(uint32_t *p_end_mark, uint32_t *p_source);
void init_sprites_from_frame_wait(uint32_t *p_end_mark, uint32_t *p_source);
void init_sprite_hardware(uint32_t *p_end_mark, uint32_t *p_source);
struct object *clear_sprite_buckets(void);
uint16_t queue_sprite(uint32_t depth);
void queue_sprite_at_depth(struct object **p_bucket_head, uint32_t *p_depth);
void queue_sprite_in_layer(void);
void queue_sprite_on_top(void);
void queue_sprite_in_bucket(uint32_t bucket);
uint16_t queue_sprite_at_floor(void);
uint16_t queue_sprite_at_previous_floor(void);
uint16_t queue_sprite_at_base(uint32_t depth);
uint16_t depth_to_bucket(uint32_t bucket, uint16_t depth);
void queue_sprite_at_depth_offset(uint16_t depth, uint8_t bucket_offset);
void queue_sprite_at_previous_floor_2(void);
void get_previous_floor_bucket(uint32_t top_bucket, uint32_t *p_floor_depth, uint32_t *p_bucket);
void swap_sprite_buffers(void);
void swap_sprite_buffers_now(void);
void cancel_sprite_buffer_swap(void);
void load_sized_frame_address_at_row(uint16_t row);
void load_sized_frame_address(void);
void load_frame_size(void);
void build_sprite_list(uint32_t *p_height, uint32_t *p_scale_x, uint32_t *p_scale_y, uint32_t *p_sprite_flags, uint32_t *p_part_cursor, video_sprite_place *p_sprite_entry);

/* objects/eggman.c: Eggman: his booth that slides in during his speeches, the speech scripts (stages 3, 8, A), his scene with the button box in stage B and the sliding door, his teleport (never spawned) */
void spawn_eggman_booth(uint32_t spawned, uint32_t piece_count, uint32_t booth, uint32_t *p_free_count, uint32_t *p_block);
void eggman_booth_slide_in(void);
void eggman_booth_animate(void);
void draw_eggman_booth(void);
void spawn_eggman_teleport(uint32_t free_count, uint32_t teleport, uint32_t block);
void eggman_teleport_init(void);
void eggman_teleport_animate(void);
void eggman_scene_init(void);
void eggman_scene_wait(void);
void eggman_scene_pause(void);
void eggman_scene_talk(void);
void eggman_scene_press_button(void);
void eggman_scene_run_off(void);
void eggman_scene_move(void);
void button_box_init(void);
void button_box_wait(void);
void button_box_rise(void);
void button_box_press(void);
void draw_button_box(void);
void sliding_door_init(void);
void sliding_door_wait(void);
void sliding_door_open(void);
void sliding_door_draw(void);
void eggman_speech_start(void);
void eggman_speech_run(void);

/* objects/intro.c: the scenes that start a game: stage 6's opening (the rushing ground, the giant machine head) and stage 7's how to play (the panel, the hands on the button and the trackball, the metal wall that rises and breaks) */
void metal_wall_init(void);
void metal_wall_wait(void);
void metal_wall_rise(uint32_t octant);
void metal_wall_update(uint32_t octant);
void metal_wall_broken(void);
void metal_wall_draw(void);
void how_to_play_button_hand_start(void);
void how_to_play_button_hand_update(void);
void how_to_play_trackball_hand_start(void);
void how_to_play_trackball_hand_update(void);
void how_to_play_panel_start(void);
void how_to_play_panel_show(void);
void opening_ground_start(void);
void opening_ground_run(void);
void opening_machine_start(void);
void opening_machine_update(void);
void opening_machine_leap_in(void);
void opening_machine_approach(void);
void opening_machine_lunge(void);
void opening_machine_show_mouth(void);
void opening_machine_engulf(void);
void opening_machine_hold(void);
void draw_opening_machine_shadow(void);
void draw_opening_machine_shadow_spare_return(void);

/* objects/rings.c: rings: the stage rows, spinning, carried and scattered rings, sparkles; the unused gauge ring and template spawner */
void spawn_ring_rows(uint32_t *p_stage_list_offset, uint32_t *p_free_stack, uint32_t *p_slope_height, uint32_t *p_object);
void ring_spin(void);
void ring_spin_keep_spinning(uint32_t sparkle);
void still_ring_wait(void);
void carried_ring_wait(void);
void carried_ring_spin(void);
void carried_ring_keep_spinning(uint32_t sparkle);
void carried_ring_spin_spare_return(void);
void scatter_rings_fixed(uint32_t count, uint32_t *p_random_value, uint32_t *p_allocated);
void scatter_rings_random(uint32_t random_value, uint32_t count, uint32_t *p_allocated, uint32_t *p_ring);
void scatter_rings(uint32_t count, uint32_t *p_random_value, uint32_t *p_allocated, uint32_t *p_ring);
void scattered_ring_wait(void);
void scattered_ring_live(void);
void move_scattered_ring(uint32_t cursor);
void scattered_ring_vanish(void);
void spawn_ring_sparkle(uint32_t sparkle);
void spawn_ring_glint(uint32_t sparkle);
void init_sparkle_object(struct object *sparkle);
void sparkle_start(void);
void sparkle_animate(void);
void spawn_gauge_ring(uint32_t ring);
void gauge_ring_update(void);
void gauge_ring_rise(void);
void gauge_ring_fall_into_gauge(void);
void spawn_stage_template_0(uint16_t x, uint16_t y, uint16_t z, uint32_t object);
void spawn_stage_template(uint16_t template_index, uint16_t x, uint16_t y, uint16_t z, uint32_t object);

/* objects/shared.c: objects several stages use: the signs, the scenery sprites, the walls players and objects bounce off, the zones behind the chasers, the pacer that keeps two players together, the hold on a group leader; object types 4 and 13; the crawler, which nothing spawns */
void animate_sign(void);
void sign_start_from_type(void);
void crawler_init(void);
void crawler_head_update(void);
void crawler_segment_animate(void);
void crawler_segment_update(void);
void crawler_step(void);
void object_type_4_idle(void);
struct object *spawn_chaser_back_zone(uint32_t zone_index, struct object *zone);
void chaser_back_zone_check_parent(void);
void chaser_back_zone_update(void);
void spawn_roller_back_zone(uint32_t zone_index, uint32_t zone);
void roller_back_zone_update(void);
void player_pacer_start(void);
void player_pacer_update(void);
void get_pacing_axis(struct player *player, uint32_t *p_axis_field, uint32_t *p_decreasing);
void sign_start(void);
void spawn_sign(uint16_t x, uint16_t y, uint16_t kind, uint16_t z, uint32_t *p_depth, uint32_t *p_sign);
uint32_t spawn_sign_2(uint16_t x, uint16_t y, uint16_t kind, uint16_t z, uint32_t sign);
void place_sign(uint16_t x, uint16_t y, uint32_t kind, uint16_t z, uint32_t *p_depth, uint32_t *p_sign);
void init_sign_from_kind(uint32_t record, uint32_t *p_depth, uint32_t *p_sign);
void sign_show_unless_mode_32(void);
void sign_show_while_player_busy(void);
void sign_show_until_goal_unlocked(void);
void sign_show_while_parent_still(void);
void sign_show_until_gate_closed(void);
void sign_show_until_cage_bar_hit(void);
void sign_show_unless_stage_0(void);
void sign_show(void);
void sign_follow_parent(void);
void sign_follow_player(void);
void screen_sign_start(void);
void spawn_screen_sign(uint16_t screen_x, uint16_t screen_y, uint16_t kind, uint32_t sign);
void spawn_screen_sign_2(uint16_t screen_x, uint16_t screen_y, uint16_t kind, uint32_t sign);
void place_screen_sign(uint16_t screen_x, uint16_t screen_y, uint32_t kind, struct object *sign);
void screen_sign_show(void);
void floor_sign_start(void);
void floor_sign_update(void);
void scenery_sprite_start(void);
void scenery_sprite_draw_until_you_failed(void);
void scenery_sprite_draw(void);
void scenery_sprite_draw_until_offscreen(void);
void scenery_sprite_draw_wide_margin(void);
void scenery_sprite_cycle_palette_start(void);
void scenery_sprite_cycle_palette(void);
void group_leader_hold_start(void);
void group_leader_hold_wait(void);
void spawn_walls(uint32_t *p_spawns_offset, uint32_t *p_part_size, uint32_t *p_second_sprite, uint32_t *p_point_y, uint32_t *p_z, uint32_t *p_wall);
void wall_update(void);
uint32_t wall_update_list_and_draw(uint32_t edge_x);
void wall_update_spare_return(void);
uint32_t check_wall_left_screen(void);
void wall_editor_set_side_label(void);
void wall_editor_draw_arrow(uint32_t marker_x, uint32_t marker_y);
void wall_editor_draw_arrow_at_z(uint32_t marker_x, uint32_t marker_y, uint32_t marker_z);
void wall_editor_draw_pattern_number(void);
void wall_editor_rebuild_parts(uint32_t part);
void build_wall_parts(uint32_t *p_part_size, uint32_t *p_second_sprite, uint32_t *p_part);

/* objects/stage_03.c: stage 3's objects: the spiked panels and the electric poles, the crate pushed to a post, the breakable panel, the spiked roller that chases the players (also in stage E) and the floor that crumbles at the finale, the machine at 8300 with its fire and fireballs, the fire vents, the end pillar */
void spike_panel_init(void);
void spike_panel_hold(void);
void spike_panel_update(void);
void spike_panel_base_draw(void);
void spike_panel_hitbox_update(void);
void spike_panel_part_idle(void);
void electric_pole_init(void);
void electric_pole_wait(void);
void electric_pole_rise(void);
void electric_pole_update(void);
void electric_pole_draw(void);
void push_crate_init(void);
void push_crate_update(void);
void push_crate_break(void);
void push_crate_move(uint32_t cursor, uint32_t random_value, uint32_t ring);
void push_crate_stop_post_update(void);
void push_crate_release_all_rings(uint32_t *p_allocated, uint32_t *p_random_value, uint32_t *p_ring);
void push_crate_release_rings(uint32_t seed, uint32_t *p_allocated, uint32_t *p_random_value, uint32_t *p_ring);
void breakable_panel_init(void);
void breakable_panel_wait(void);
void breakable_panel_break(void);
void draw_breakable_panel(void);
void stage_03_floor_block_start(void);
void stage_03_floor_block_update(void);
void spiked_roller_start(void);
void spiked_roller_update(void);
void spiked_roller_chase(void);
void spiked_roller_chase_read_script(void);
void spiked_roller_chase_move_step(void);
void spiked_roller_chase_rumble(void);
void spiked_roller_chase_check_event(void);
void spiked_roller_fall_off_ledge(void);
void spiked_roller_fall(void);
void spiked_roller_follow_leader(void);
void spiked_roller_wait_hidden(void);
void spiked_roller_drop_in(void);
void spiked_roller_ram(void);
void spiked_roller_ram_charge(void);
void spiked_roller_ram_pause(void);
void spiked_roller_ram_back_off(void);
void spiked_roller_ram_wait(void);
void spiked_roller_remove(void);
void spiked_roller_crash_into_machine(void);
void spiked_roller_sink_and_jump(void);
uint32_t spiked_roller_burst_out(uint32_t burst_y);
void spiked_roller_smash_wall(void);
void spiked_roller_wait_for_turn(void);
void spiked_roller_wait_to_burst_out(void);
void spiked_roller_shift_box(void);
void spiked_roller_spawn_fixed_zone(void);
void roller_fixed_zone_update(void);
void machine_start(void);
void machine_run(void);
void machine_fire_update(void);
void machine_fire_read_script(void);
void machine_fire_climb_step(void);
void start_fireball_flipped(void);
void fireball_start(void);
void init_fireball_flight(void);
void fireball_fly(void);
void flame_start(void);
void flame_burn(void);
void rising_flame_update(void);
void rising_flame_init(void);
void rising_flame_rise(void);
void rising_flame_spawn_next(void);
void rising_flame_wait_offscreen(void);
struct object *spawn_stage_03_end_pillar(struct object *pillar);
void stage_03_end_pillar_show(void);
void exit_gate_start(uint32_t sign);
void exit_gate_update(void);
void ram_target_start(void);
void ram_target_update(void);
void ram_target_check_hits(void);
void ram_target_draw(void);
uint16_t ram_target_burst(struct object *piece, uint32_t unused_value);
void ram_target_part_start(void);
void ram_target_part_update(void);
void fire_vent_spawner_start(void);
void fire_vent_spawner_update(void);
void fire_vent_start(void);
void fire_vent_update(void);
void fire_vent_blast(void);
void fire_vent_draw(void);
void fire_vent_burst_animate(void);

/* objects/stage_04.c: stage 4's objects: the vines, the catapults, arrow boards, pebbles, the propped board, boulders, the door wall at the start and the rollers behind it, the fireball emitter and the bouncing fireballs, the electric fence and the flame machine at the end */
void vine_init(void);
void vine_swing(void);
void vine_bar_update(void);
void vine_scroll_stop_init(void);
void vine_scroll_stop_wait(void);
void vine_scroll_stop_hold(void);
void vine_scroll_stop_end(void);
void flame_machine_init(void);
void flame_machine_update(void);
void flame_machine_draw(void);
void flame_machine_destroyed(uint32_t free_count, uint32_t first, uint32_t block);
void flame_machine_update_spare_return(void);
void flame_machine_remove(void);
void flame_machine_explosion_start(void);
void flame_machine_back_wall_update(void);
void flame_machine_arm_update(void);
void flame_machine_arm_rest(void);
uint32_t flame_machine_arm_draw(uint32_t rod_depth);
void flame_machine_cannon_update(void);
void flame_machine_flame_burn(void);
void flame_machine_arm_take_disc(uint32_t free_count, uint32_t disc, uint32_t block);
void spiked_disc_hold(void);
void spiked_disc_drop(void);
void spiked_disc_draw_held(void);
void spiked_disc_roll(void);
void spiked_disc_draw_shadow(void);
void spiked_disc_spin(void);
void flame_machine_scroll_stop_wait(void);
void flame_machine_scroll_stop_hold(void);
void object_type_9_idle(void);
void flame_machine_wreck_draw(void);
void fence_post_init(void);
void fence_post_start(void);
void fence_post_update(void);
void fence_post_draw(void);
void catapult_x_start(void);
void catapult_y_start(void);
void catapult_wait_for_platform(void);
void catapult_y_start_on_floor(uint32_t object);
void catapult_x_start_on_floor(uint32_t object);
void catapult_wait_for_platform_setup(uint32_t template_offset, uint32_t object);
void catapult_update(void);
void catapult_wait_for_rider(void);
void catapult_launch(void);
void catapult_swing_up(void);
void catapult_hold_up(void);
void catapult_swing_down(void);
void catapult_wait_for_scroll(void);
void catapult_base_update(void);
void catapult_dummy_update(void);
void goal_unlocker_start(void);
void arrow_board_start(void);
void arrow_board_wait_for_platform(void);
void arrow_board_ride(void);
void pebble_start(void);
void pebble_update(void);
void propped_board_start(void);
void propped_board_update(void);
void board_prop_start(void);
void board_prop_update(void);
void release_board_rings(void);
void boulder_start(void);
void boulder_wait(void);
void boulder_roll(void);
void door_wall_start(void);
void door_wall_wait_to_burst(void);
void spawn_door_rollers(uint32_t *p_block_offset, uint32_t *p_slope_height, uint32_t *p_object);
void door_roller_update(void);
void door_roller_wait(void);
void door_roller_drop(void);
void door_roller_roll_out(void);
void door_roller_ride(void);
void fireball_emitter_start(void);
void fireball_emitter_update(void);
void bouncing_fireball_update(void);
void bouncing_fireball_update_spare_return(void);
void bouncing_fireball_knocked_away(void);
void knocked_object_fly(void);

/* objects/stage_05.c: stage 5's objects: the exit door, the floor patch, the bubbles, the spiked press, the cage */
void exit_door_start(void);
void exit_door_wait_for_switch(void);
void exit_door_show(void);
void stage_05_floor_patch_start(void);
void stage_05_floor_patch_show(void);
void bubble_start(void);
void bubble_update(void);
void bubble_near_parent_update(void);
void bubble_pop(void);
void spiked_press_start(void);
void spiked_press_update(void);
void cage_start(void);
void cage_bar_start(void);
void cage_bar_update(void);

/* objects/stage_08.c: stage 8's objects, the lava: the treadmill that raises a gate, the flame jets, the rock wall, the collapsing log bridge, the burning boulders and embers, the carriers and the seesaw, the metal platform and the fire wall, the fire trenches, the lava flow under the hanging bridge, the rock slabs and the lava columns */
void treadmill_init(void);
void treadmill_update(void);
void treadmill_roller_update(void);
void treadmill_gate_update(void);
void treadmill_gate_half_update(void);
void flame_jet_init(void);
void flame_jet_nozzle_update(void);
void flame_jet_pilot(void);
void flame_jet_ignite(void);
void flame_jet_burn(void);
void rock_wall_init(void);
void rock_wall_update(void);
void collapsing_bridge_plank_update(void);
void burning_boulder_start(void);
void burning_boulder_update(void);
void burning_boulder_flame_start(void);
void burning_boulder_flame_flicker(void);
void ember_emitter_start(void);
void ember_emitter_move(void);
void falling_ember_update(void);
void scene_carrier_start(void);
void scene_carrier_move(void);
void seesaw_start(void);
void seesaw_tilt(void);
void metal_platform_base_start(void);
void metal_platform_base_draw(void);
void metal_platform_start(void);
void metal_platform_update(void);
void fire_wall_start(void);
void fire_wall_rise(void);
void fire_trench_start(void);
void fire_trench_update(void);
void spawn_fire_trench_flames(void);
void fire_trench_flame_burn(void);
void ridden_object_start(void);
void ridden_object_fall(void);
void ridden_object_follow(void);
void bridge_fire_start(void);
void bridge_fire_rise(void);
void bridge_fire_read_script(void);
void bridge_fire_climb_step(void);
void lava_flow_start(void);
void lava_flow_wait(void);
void lava_flow_advance(void);
void lava_flow_read_script(void);
void lava_flow_move_step(void);
void extend_lava_flow(uint32_t block);
void lava_flow_segment_follow(void);
struct object *spawn_lava_flame(uint32_t random_value, struct object *flame);
void lava_flame_burn(void);
void spawn_lava_steam(void);
void lava_steam_puff_update(void);
void lava_rock_update(void);
void lava_rock_erupt(uint32_t block);
void lava_rock_draw_at_previous_floor(void);
struct object *spawn_lava_column(struct object *block);
void lava_column_start(void);
void lava_column_rise(void);
void lava_column_toss_start(void);
void lava_column_toss(void);
void lava_column_land(void);
void lava_column_land_in_place(void);
void lava_column_become_bubble(void);
void spawn_group_slot_trigger(const struct leader_spawn *record, uint32_t *p_spawned, uint32_t *p_count, uint32_t *p_trigger);
void group_slot_trigger_update(void);

/* objects/stage_09.c: stage 9's objects, the ice: the handle rod between two posts, the spear traps, the ice cube launcher, the padded wall, the snow mound, the ice blocks and the moving ice platform, the crumbling ice floor, the icicles */
void handle_rod_init(void);
void handle_rod_handle_init(void);
void handle_rod_wait(void);
void handle_rod_start_swing(void);
void handle_rod_swing(void);
void handle_rod_hang(void);
void handle_rod_remove(void);
void handle_rod_handle_update(void);
void handle_rod_post_init(void);
void handle_rod_post_update(void);
void handle_rod_post_fall(void);
void spear_trap_init_100(void);
void spear_trap_init_300(void);
void spear_trap_init(void);
void spear_trap_wait(void);
void spear_trap_rise(void);
void spear_trap_stay_up(void);
void spear_trap_retract(void);
void spear_trap_draw_touchable(void);
uint32_t spear_trap_draw(uint32_t spear_height);
void ice_launcher_init(void);
void ice_launcher_update(void);
void ice_cube_slide(void);
void object_type_17_idle(void);
void padded_wall_init(void);
void padded_wall_update(void);
void wall_pad_update(void);
void snow_mound_init(void);
void snow_mound_update(void);
void snow_mound_burst(void);
void snow_mound_draw(void);
void ice_block_row_start(void);
void ice_block_update(void);
void spawn_ice_platform_leader(const struct ice_leader_spawn *record, uint32_t *p_spawned, uint32_t *p_travel, uint32_t *p_leader);
void ice_platform_leader_move(void);
void ice_platform_piece_update(void);
void ice_floor_start(void);
void ice_floor_block_update(void);
void icicle_dropper_start(void);
void icicle_dropper_move(void);
void icicle_dropper_coordinate_reached(uint32_t path_cursor);
void icicle_dropper_check_scroll_position(const struct icicle_dropper_step *path_cursor);
void icicle_dropper_load_record(uint32_t path_cursor);
void icicle_dropper_move_step(void);
void icicle_dropper_choose_speed(uint32_t slope_height, uint32_t cursor);
void icicle_dropper_catch_up_speed(uint32_t slope_height, uint32_t cursor);
void icicle_dropper_move_at_speed(uint16_t move_speed, uint32_t slope_height, uint32_t cursor);
void icicle_dropper_finish(void);
void drop_icicle_row(uint32_t random_value, struct object *block);
void icicle_update(void);
void icicle_buried_part_draw(void);
void icicle_cracks_spread(void);
void icicle_shadow_follow(void);
void set_icicle_wall_box(void);

/* objects/stage_0a.c: stage A's objects, the sand: the cactus, the centipede, the wall pieces, the shaking blocks, the sand rock, the sand arch, the stepped wall, the tornado and the whirlwinds it throws, quicksand, sinkholes, the collapsing sand blocks */
void cactus_init(void);
void cactus_update(void);
uint32_t spawn_whirlwind(uint32_t spawned, uint32_t free_count, uint32_t whirlwind, uint32_t object);
void whirlwind_aim(void);
void whirlwind_move(void);
void whirlwind_vanish(void);
void centipede_init(void);
void centipede_chase(void);
void centipede_leave(void);
uint32_t centipede_move(uint32_t block);
void centipede_segment_wait(void);
void centipede_segment_follow(void);
void centipede_tail_wait(void);
void centipede_tail_follow(void);
uint8_t centipede_follow_path(void);
void centipede_hop(uint32_t *p_height, uint32_t *p_z);
void draw_centipede_piece(void);
void spawn_centipede_sand_puff(uint32_t spawned, uint32_t free_count, uint32_t puff, uint32_t block);
void sand_puff_start(void);
void sand_puff_animate(void);
void wall_piece_init(void);
void wall_piece_draw(void);
void shaking_block_init(void);
void shaking_block_animate(void);
void sand_rock_init(void);
void sand_rock_update(void);
void sand_rock_crumble(void);
void sand_rock_draw(void);
void sand_rock_draw_piece(void);
void sand_arch_init(void);
void sand_arch_update(void);
void sand_arch_ball_init(void);
void sand_arch_ball_delay(void);
void sand_arch_ball_move(void);
void sand_arch_ball_gone(void);
void sand_arch_ball_bob(void);
void stepped_wall_init(void);
void stepped_wall_draw(void);
void tornado_start(void);
void tornado_move(void);
void tornado_load_record(uint32_t path_cursor);
void tornado_remove_with_columns(void);
void tornado_move_step(void);
void tornado_choose_speed(void);
void tornado_catch_up_speed(void);
void tornado_move_at_speed(uint16_t move_speed);
void tornado_column_circle(void);
void spawn_tornado_hazard(uint32_t x, uint32_t y, uint32_t z, uint32_t hazard);
void tornado_hazard_update(void);
uint32_t tornado_throw_whirlwinds(uint8_t spawned, uint32_t free_count, uint32_t whirlwind, uint32_t object);
struct object *spawn_tornado_rear_zone(struct object *zone);
void tornado_rear_zone_follow(void);
void quicksand_start(void);
void quicksand_swirl(void);
void sinkhole_start(void);
void sinkhole_open(void);
void sand_patch_start(void);
void sand_patch_draw(void);
void rimmed_sinkhole_start(void);
void rimmed_sinkhole_open(void);
void rimmed_sinkhole_edge_zone_update(void);
void spawn_sand_block_leader(const struct leader_spawn *record, uint32_t *p_spawned, uint32_t *p_leader);
void sand_block_leader_wait(void);
void sand_block_leader_move(void);
void sand_block_leader_read_script(void);
void sand_block_leader_move_step(void);
void sand_block_update(void);
void sand_face_update(void);
void sand_streams_update(void);
struct object *spawn_sink_swirl(struct object *allocated);
void sink_swirl_start(void);
void sink_swirl_animate(void);

/* objects/stage_10.c: stage 10's objects, the river: the mines and the bubble column, the lid trap, the turtle, the eel and its den, the rafts, the geysers, the waterfall and the river water, the propeller machine that chases the players, the barred gate, the rope bridge */
void spawn_bubble_column(uint32_t spawned, uint32_t free_count, uint32_t column, uint32_t block);
void bubble_column_init(void);
void bubble_column_animate(void);
void mine_init(void);
void mine_float(void);
void mine_fall(void);
void mine_sink(void);
void mine_explode(void);
void animate_sinking_mine(void);
uint32_t draw_mine_with_bubbles(uint32_t bubble_depth);
void flash_mine_palette(uint8_t sinking);
void spawn_mine_splash(uint32_t spawned, uint32_t free_count, uint32_t splash, uint32_t block);
void mine_splash_animate(void);
void lid_trap_init(void);
void lid_trap_update(void);
void turtle_init(void);
void turtle_wait(void);
void turtle_surface(void);
void turtle_drop_rings(void);
void turtle_swim(void);
void eel_init(void);
void eel_anchor_update(void);
void eel_anchor_wait_explode(void);
void eel_anchor_stretch(void);
void eel_anchor_draw_shadow(void);
void eel_anchor_wait_explode_spare_return(void);
void eel_head_move(void);
void eel_segment_move(void);
void draw_eel_piece_parts(void);
void place_eel_piece(void);
void eel_head_explode_delay(void);
void eel_segment_explode_delay(void);
void eel_piece_start_explosion(void);
void eel_piece_explode(void);
void eel_piece_gone(void);
void spawn_eel_den(uint32_t spawned, uint32_t free_count, uint32_t den, uint32_t block);
void eel_den_init(void);
void eel_den_wait(void);
void eel_den_collapse(void);
void eel_den_draw(void);
void river_raft_spawner_init(void);
void river_raft_spawner_update(void);
void river_raft_update(void);
void river_raft_foam_update(void);
void clipped_copy_sprite_start(uint32_t copy);
void clipped_copy_sprite_update(void);
void geyser_front_init(void);
void geyser_front_wait(void);
void geyser_front_rise(void);
void geyser_front_read_script(void);
void geyser_front_rise_step(void);
uint32_t geyser_front_spawn_geyser_row(uint32_t row_z);
void geyser_front_rise_sound(void);
void spawn_listed_geyser(uint32_t *p_geyser, uint32_t *p_geyser_z);
void spawn_geyser(uint32_t x, uint32_t y, uint32_t z, uint16_t wait, uint32_t *p_spawned, uint32_t *p_geyser);
void geyser_wait(void);
void geyser_erupt(void);
void spawn_waterfall(const struct leader_spawn *record, uint32_t *p_spawned, uint32_t *p_free_stack, uint32_t *p_block);
void waterfall_move(void);
void waterfall_read_script(void);
void waterfall_move_step(void);
void river_water_update(void);
void stone_block_init(void);
void stone_block_draw(void);
void spawn_geyser_line(uint32_t line);
void geyser_line_move(void);
void spawn_geyser_burst(void);
void geyser_burst_start(void);
void geyser_burst_erupt(void);
void propeller_machine_init(void);
void propeller_machine_chase(void);
void propeller_machine_read_script(void);
void propeller_machine_chase_step(void);
void barred_gate_init(void);
void barred_gate_update(void);
void scene_anchor_init(void);
void scene_anchor_update(void);
void railing_spawner_init(void);
void railing_spawner_update(void);
void railing_segment_start(void);
void railing_segment_draw(void);
void rope_bridge_plank_update(void);
void rope_bridge_plank_start_falling(void);
void rope_bridge_plank_check_rider_and_draw(void);
void draw_rope_bridge_ropes(void);
void event_19_check_rope_bridge(uint32_t position, uint32_t in_play_count, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void event_12_stage_frame(uint16_t pressed, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);

/* objects/stages_0b_0f.c: the objects of stages B to F: the chasers (the brick wall that bursts, the biting head, the fire front) and the flames that spread ahead of it, the spike gate, the falling grates, the rising saws and the steps they cut, the puffs, the checkered pad, the static triangle, the railing */
void white_puff_init(void);
void white_puff_animate(void);
void checker_pad_init(void);
void checker_pad_animate(void);
void static_triangle_init(void);
void static_triangle_animate(void);
void railing_init(void);
void railing_draw(void);
void railing_side_update(void);
void spike_gate_init(void);
void spike_gate_pillar_update(void);
void spike_gate_beam_rise(void);
void spike_gate_beam_hold(void);
void spike_gate_beam_drop(void);
void spike_gate_beam_wait(void);
void spike_gate_beam_update(void);
void spreading_flame_start(void);
void spreading_flame_burn(void);
void brick_wall_init(void);
void brick_wall_wait(void);
void brick_dust_animate(void);
void biting_head_init(void);
void biting_head_wait(void);
void biting_head_chase(void);
void biting_head_read_script(void);
void biting_head_load_record(uint32_t path_cursor);
void biting_head_chase_step(void);
void biting_head_choose_speed(void);
void biting_head_catch_up_speed(void);
void biting_head_move_at_speed(uint16_t move_speed);
void fire_front_init(void);
void fire_front_chase(void);
void fire_front_read_script(void);
void fire_front_load_record(uint32_t path_cursor);
void fire_front_chase_step(void);
void falling_grate_update(void);
void rising_saw_init(void);
void rising_saw_rise(void);
void saw_blade_update(void);
void saw_sparks_update(void);
void saw_shaft_update(void);
void grate_steps_init(void);
void build_grate_steps(void);
void grate_step_update(void);
void spawn_grate_step_debris(void);
void grate_step_debris_fly(void);
void build_saw_shaft_base(void);
void saw_shaft_base_draw(void);

/* player/carried_states.c: the player's states while the stage carries or holds them: thrown, carried off, trapped, riding, the final stage, tripped, swept away, climbing an object, pulled, held still, stuck on an object, caught, sinking, knocked off */
void player_state_scene_thrown(uint32_t depth, uint32_t cursor);
void player_state_carried_off(uint32_t depth, uint32_t cursor);
void player_state_trapped(uint32_t depth, uint32_t cursor);
void trap_flash_start(void);
void trap_flash_update(void);
void trap_start(void);
void trap_update(void);
void player_state_riding(void);
void player_state_final_stage(void);
void player_state_tripped(uint32_t cursor);
void player_state_swept_away(void);
void player_state_climbing_object(uint32_t cursor);
void player_object_climb_begin(void);
void player_object_climb_push(uint32_t cursor);
void player_object_climb_move(void);
void spawn_climb_hand(uint32_t hand);
void climb_hand_update(void);
void player_state_pulled(uint32_t cursor);
void player_state_floor_8_sequence(uint32_t cursor);
void player_floor_8_sequence_struggle(void);
void player_move_with_scroll(uint32_t *p_depth, uint32_t *p_cursor);
struct object *spawn_player_effect(struct object *effect);
void player_effect_start(void);
void player_effect_update(void);
struct object *spawn_struggle_marker(struct object *marker);
void struggle_marker_update(void);
void scene_object_start(void);
void scene_object_update(void);
void player_state_held_still(void);
void player_state_stuck_on_object(uint32_t depth, uint32_t cursor);
void player_stuck_on_object_begin(uint32_t sign);
void player_stuck_on_object_wait(void);
void player_stuck_on_object_shake(void);
void player_stuck_on_object_jump_out(void);
void player_state_caught(struct object *cursor);
void player_state_sinking(struct object *cursor);
void sinking_effect_update(void);
void player_state_knocked_off(uint16_t depth, uint32_t cursor);
void player_knocked_off_start(void);
void player_knocked_off_fly(void);

/* player/effects.c: around the players: the skid dust, the HUD (gauge, portrait, ring count, start prompt, messages), the ride of game mode 0x1C, joining with a character select, the result bonus, the climb zone splash, the intro marker */
void spawn_skid_dust(uint32_t dust);
void skid_dust_update(void);
void player_hud_init(void);
void player_hud_start(void);
void player_hud_update(uint32_t *p_digit_attribute, video_text_place *p_text_position);
uint32_t draw_player_start_prompt(void);
void animate_hud_palette(uint32_t *p_list_index, uint32_t *p_wrapped);
void animate_hud_tiles(uint32_t *p_list_index, uint32_t *p_wrapped);
uint32_t blink_player_hud_message(uint32_t text, video_text_place text_position);
void draw_player_stage_rings(void);
struct object *spawn_player_ride(struct object *object);
void player_select_character(uint32_t player_number);
void give_result_bonus(struct player *player);
void spawn_climb_zone_effect(uint32_t object);
void climb_zone_effect_start(void);
void climb_zone_effect_update(void);
void spawn_intro_marker(uint32_t object);
void intro_marker_update(void);
void update_hurt_output(void);
void check_player_stalled(void);

/* player/player.c: the player: starting, joining, resetting and placing a player, player_update, the movement (screen edges, trackball, turning, jumps, walls), the shadow, the floor checks, the restart point, the checks of every frame, and check_player_contacts (what touching each kind of object does) */
void player_1_start(void);
void player_2_start(void);
void player_3_start(void);
void player_start(void);
void player_resume(void);
void player_join(void);
void player_start_stage(void);
void player_respawn(void);
void player_restart(void);
void player_reset_joined(void);
void player_reset(void);
void player_place(void);
void player_update(void);
void player_dispatch_state(uint16_t depth, uint32_t cursor);
uint16_t keep_player_on_screen(uint32_t depth);
uint16_t push_player_from_screen_edge(void);
void compute_scroll_drift(const struct floor_block *block, uint8_t drift_byte);
void slip_effect_update(void);
uint16_t set_speed_from_trackball(void);
uint32_t set_climb_speed_from_trackball(void);
uint16_t update_ledge_pullback(void);
void get_ledge_side(uint32_t *p_side, uint32_t *p_block);
void check_player_floor_edge(uint32_t *p_depth, uint32_t *p_block);
void check_fall_into_pit(void);
void add_player_to_lists(void);
void remember_platform(void);
void update_player_blink(void);
void toggle_hidden(void);
void check_player_jump(void);
void start_jump_if_pressed(void);
void push_player_out_of_wall(uint32_t *p_angle, uint32_t *p_push_direction, uint32_t *p_record_index);
void push_player_out_of_wall_deflect(uint32_t *p_angle, uint32_t *p_push_direction, uint32_t *p_record_index);
void player_steer_in_air(void);
void player_steer(uint32_t wanted_speed);
void player_steer_speed_from_trackball(void);
void player_steer_approach_speed(uint32_t wanted_speed);
void player_steer_turn_and_ground_speed(void);
void set_target_heading_from_trackball(void);
void turn_player(void);
void set_heading_direction(void);
uint32_t set_facing(uint32_t facing);
uint32_t face_movement_direction(uint32_t facing);
uint16_t compute_ground_speed(void);
void read_player_trackball(void);
void shadow_1_start(void);
void shadow_2_start(void);
void shadow_3_start(void);
void shadow_start(void);
void shadow_update(void);
void draw_attack_effect(struct player *player);
void check_player_step(uint32_t *p_height_diff, uint32_t *p_cursor);
void check_player_step_against_floor(uint32_t *p_height_diff, uint32_t *p_cursor);
void bounce_off_wall_in_air(void);
uint16_t get_floor_block_side(uint32_t floor_block, uint32_t x, uint32_t y);
void get_floor_block_side_or_corner(const struct floor_block *block, uint32_t x, uint32_t y, uint32_t *p_outcode, uint32_t *p_side_code);
uint32_t place_player_at_restart_point(void);
void aim_at_screen_centre(uint32_t *p_cos_part, uint32_t *p_dx, uint32_t *p_dy);
void flash_hurt_palette(void);
void set_floor_sprite_priority(void);
uint16_t update_quicksand_object(uint32_t sink_offset);
uint16_t update_sinking_floor(uint32_t sink_offset);
void apply_moving_floor(void);
void check_zone_contact(void);
void check_stage_entry_path(void);
void load_stage_goal(void);
void check_player_reached_goal(void);
void spawn_tumble_effect(uint32_t effect);
void tumble_effect_update(void);
uint32_t apply_speed_scale(uint32_t target_speed);
void set_player_entry_by_scene(void);
uint32_t try_continue(uint8_t cost);
uint32_t try_join(void);
uint32_t pay_and_join(uint8_t cost, uint32_t joined);
uint32_t check_scene_states(uint32_t object);
void set_fall_sprite_priority(void);
void start_climb_at_spawn(uint32_t climbed_height);
void start_climb(void);
void add_push_to_player_motion(void);
void apply_floor_push(void);
struct object *spawn_slip_piece(struct object *piece);
void slip_piece_update(void);
void spawn_slip_pieces(struct object *piece);
void slip_pieces_update(void);
uint32_t follow_player_path(uint32_t target_speed);
uint32_t follow_player_path_start(void);
uint32_t follow_player_path_run(void);
uint32_t follow_player_path_next_record(void);
uint32_t follow_player_path_load_record(void);
uint32_t follow_player_path_aim_at_point(void);
uint32_t follow_player_path_target_speed(void);
void check_player_contacts(uint32_t *p_health_limit, uint32_t *p_cursor);
void check_player_contacts_clear_state(void);
void check_player_contacts_hurt_unless_invulnerable(struct object *toucher);
void check_player_contacts_hurt(struct object *toucher);
void check_player_contacts_attack_or_hurt(uint8_t new_substate, struct object *toucher);
uint16_t check_player_contacts_solid(uint32_t health_limit, struct object *toucher);
void check_player_contacts_attack(struct object *toucher);

/* player/scene_states.c: the player's states in scenes and stage events: out of the game, continue, entering and leaving a stage, tumbling, blown away, the intro and opening scenes, stunned, choosing a character, YOU FAILED, held, stuck */
void player_state_out_of_game(void);
void player_state_continue(void);
void player_state_in_zone(uint32_t depth, uint32_t cursor);
void player_in_zone_steer(uint32_t cursor);
void player_state_entering_stage(uint32_t depth, uint32_t cursor);
void player_state_stage_exit(uint16_t depth, uint32_t cursor);
void player_state_tumbling(uint32_t depth, uint32_t cursor);
void player_tumbling_start(uint32_t cursor);
void player_tumbling_knock_with_toucher_speed(struct object *toucher, uint32_t effect);
void player_tumbling_set_launch_speed(struct object *toucher, uint32_t effect);
void player_tumbling_launch(struct object *toucher, uint32_t effect);
void player_tumbling_fly(void);
void player_state_blown_away(uint32_t cursor);
void blown_away_effect_update(void);
void player_state_intro_turn(uint16_t depth, uint32_t cursor);
void player_state_opening_scene(void);
void player_state_opening_scene_spare_return(void);
void shadow_update_spare_return(void);
void player_state_stage_scene(uint16_t depth, uint32_t cursor);
void player_state_stunned(uint32_t depth, uint32_t cursor);
void player_state_choosing_character(uint32_t cursor);
void player_state_you_failed(void);
void player_state_held(uint16_t depth, uint32_t cursor);
void player_state_stuck(uint32_t cursor);
void player_stuck_begin(uint32_t object);
void player_stuck_wait_release(void);
void player_stuck_shake(void);
void player_stuck_jump_out(void);
void stuck_effect_update(void);
void player_state_stage_b_sequence(uint32_t depth, uint32_t cursor);

/* player/states.c: the player's states in play: standing, walking, running, falling and jumping (player_move, player_animate), teetering on a ledge and going over it, dropping, falling into a pit, climbing a wall, skidding, hopping, dying, launched, hurt, bouncing */
void player_move(uint32_t depth, uint32_t cursor);
void player_move_check_edge(uint32_t depth, uint32_t cursor);
void player_animate(uint16_t depth, uint32_t cursor);
void player_animate_standing(void);
void player_animate_walking(void);
void player_animate_running_fast(void);
void player_animate_running(void);
void player_animate_run_cycle(const uint8_t *animation_table);
void player_animate_run_cycle_alternate(void);
void player_animate_run_from_table(const uint8_t *animation_table);
void player_animate_falling(void);
void player_state_inactive(void);
void player_animate_jumping(uint32_t sign);
void player_animate_jumping_land(void);
void player_draw(void);
void player_state_teetering(uint32_t cursor);
void player_state_falling_off_edge(void);
void player_state_falling_off_edge_spare_return(void);
void player_state_over_edge(uint32_t jump_offset, uint32_t cursor);
void player_over_edge_check_pull_up(uint32_t cursor);
void player_over_edge_drop(uint32_t cursor);
void player_over_edge_hang_finish(uint32_t cursor);
void player_state_dropping(uint32_t cursor);
void player_state_dropping_spare_return(void);
void player_state_falling_into_pit(void);
void player_state_falling_into_pit_spare_return(void);
void player_state_climbing(uint32_t depth, uint32_t cursor);
void player_climbing_start(uint32_t cursor, uint32_t attribute_record);
void player_climbing_grab_wall(uint32_t cursor, const struct floor_attribute_record *attribute_record);
void player_climbing_descend_over_edge(uint32_t cursor, uint32_t attribute_record);
void player_climbing_begin_climb(uint32_t cursor, uint32_t attribute_record);
void player_climbing_move(uint32_t cursor, uint32_t attribute_record);
void player_climbing_side_step(uint32_t cos_speed, uint32_t cursor, const struct floor_attribute_record *attribute_record);
void player_climbing_check_vertical_step(uint32_t cursor, uint32_t attribute_record);
void player_climbing_start_vertical_step(uint32_t cursor, uint32_t attribute_record);
void player_climbing_animate_vertical_step(uint32_t cursor, const struct floor_attribute_record *attribute_record);
void player_climbing_update_position(uint32_t cursor, const struct floor_attribute_record *attribute_record);
void player_climbing_pull_up(const struct floor_attribute_record *attribute_record);
void player_state_not_playing(void);
void player_animate_skidding(uint16_t depth, uint32_t cursor);
void player_animate_skidding_slow_down(uint32_t cursor);
void player_state_game_over(uint32_t jump_offset);
void player_state_short_animation(void);
void player_state_inactive_2(void);
void player_animate_hopping(void);
void player_state_dying(void);
void player_state_launched(void);
void player_state_launched_spare_return(void);
void player_launch_angle_200(void);
void player_launch_angle_100(void);
void player_launch(void);
void player_launched_fly(void);
void player_launched_land(void);
void player_state_hurt(uint32_t depth, uint32_t cursor);
void player_hurt_knockback(uint32_t cursor);
void player_hurt_set_animation(uint32_t cursor);
void player_hurt_fly(uint32_t depth, uint32_t cursor);
void player_hurt_land_after_hop(void);
void player_hurt_get_up(void);
void player_state_hurt_spare_return(void);
void player_state_bouncing(void);

/* scenes/character_select.c: choosing a character: the PLAYER SELECT chooser at a new game and the chooser of a player joining */
void reset_character_select(void);
void start_character_chooser(uint32_t block);
void character_chooser_wait(void);
void character_chooser_confirm(void);
void character_chooser_idle(void);
void draw_character_chooser_labels(void);
void character_chooser_turn(void);
void character_chooser_chosen(void);
void character_select_countdown_update(void);
uint32_t start_join_character_chooser(void);
void join_character_chooser_update(uint32_t text_x);
void join_character_chooser_take_character(void);
void count_free_characters(uint32_t *p_characters_left, uint32_t *p_character, uint32_t *p_taken_bit);

/* scenes/ending.c: stage 0x11, the ending: the runners, the tower and the explosions, the flash to white, the credits (portraits, name plates, scrolling blocks), Eggman flying away and the three running across */
void build_ending_scene(uint32_t *p_write_index_address, uint32_t *p_tile_bank_bits, uint32_t *p_color, uint32_t *p_row_pairs_left, uint32_t *p_blocks_per_row, uint32_t *p_scene_actor);
void init_ending_scene_object(struct object *object);
void ending_tower_animate(void);
void ending_debris_1_fly(void);
void ending_debris_2_fly(void);
void ending_debris_3_fly(void);
void ending_tower_blast_1(void);
void ending_tower_blast_2(void);
void ending_tower_blast_3(void);
void ending_horizon_blast_1(void);
void ending_horizon_blast_2(void);
void ending_horizon_blast_3(void);
void ending_horizon_blast_4(void);
void ending_horizon_blast_5(void);
void ending_horizon_blast_6(void);
void ending_horizon_blast_7(void);
void ending_horizon_blast_8(void);
void ending_horizon_blast_9(void);
void start_ending_blast(void);
void ending_big_explosion(void);
void ending_flash_to_white(void);
void animate_horizon_blast(void);
void draw_ending_blast_frame_copy(uint32_t frame_entry);
void animate_tower_blast(void);
void draw_ending_blast_frame(uint32_t frame_entry);
void animate_ending_debris(const struct debris_path_step *path);
void run_timed_spawns_2(uint32_t object);
void ending_horizon_show(void);
void ending_dust_cloud_rise(void);
void ending_sonic_run_forward(void);
void ending_ray_run_forward(void);
void ending_mighty_run_forward(void);
void ending_road_scroll(void);
void ending_credits_fade_in(void);
void ending_credits_spawner_run(void);
uint32_t load_credits_palettes(void);
void ending_music_play(void);
void ending_portrait_show(void);
void ending_name_plate_show(void);
void ending_credits_team_logo_scroll(void);
void ending_credits_director_scroll(void);
void scroll_credits_block(void);
void ending_credits_program_scroll(void);
void ending_credits_design_scroll(void);
void ending_credits_sound_scroll(void);
void ending_credits_voice_actor_scroll(void);
void ending_credits_special_thanks_scroll(void);
void scroll_credits_sprite(void);
void wrap_credits_scroll_timer(void);
void init_credits_sprite(void);
void run_timed_spawns_3(void);
void animate_ending_runner(const uint8_t *frame_entry);
void ending_window_open(void);
void ending_credits_fade_out(void);
void ending_eggman_scene_fade_in(void);
void ending_eggman_fly_in(void);
void init_eggman_smoke_puff(struct object *piece);
void ending_eggman_turn(void);
void ending_eggman_scene_fade_out(void);
void ending_close_up_fade_in(void);
void ending_eggman_fly_away(void);
void ending_eggman_fly_away_spare_return(void);
void ending_sonic_run_across(void);
void ending_ray_run_across(void);
void ending_mighty_run_across(void);
void init_ending_runner_across(void);
void animate_ending_runner_across(void);

/* scenes/map.c: the map screen between stages (game mode 4): the wipe, the island map, the trail, the markers, Eggman */
uint32_t run_map_screen(uint32_t bottom_speed, uint32_t object);
void run_map_screen_wait_for_wipe(uint32_t edges_done);
void map_intro_update(void);
void move_map_stage_icon(void);
void draw_map_markers_and_trail(void);
void map_screen_draw_flipping_icon(void);
void map_screen_update(void);
void map_eggman_update(void);
void map_eggman_hands_update(void);
void map_eggman_draw_plain(void);
void map_eggman_draw_plain_2(void);
void draw_map_eggman(void);
void start_map_trail(void);
void next_map_trail_segment(const struct screen_point *trail_point);
void draw_map_trail_dot(uint32_t object);
uint32_t draw_map_stage_markers(uint32_t badge_offset);
void blink_current_map_marker(void);
uint32_t start_window_wipe(const struct wipe_window *record);
void update_screen_wipe(uint32_t *p_clip_right, uint32_t *p_clip_top, uint32_t *p_clip_bottom, uint32_t *p_edges_done);

/* scenes/ranking.c: the ranking: entering initials at game over, loading and resetting the table, the TOP15 display */
uint16_t start_ranking_entry(void);
uint16_t enter_ranking_initials(uint32_t jump_offset, uint16_t record);
uint16_t enter_ranking_initials_count_down(uint32_t button_bit, uint32_t record);
uint16_t enter_ranking_initials_save_record(uint32_t record);
uint32_t load_ranking(void);
uint32_t reset_ranking(void);
uint32_t copy_ranking_records(uint32_t source, uint32_t dest, uint32_t count);
uint8_t ascii_to_ranking_letter(uint8_t letter);
void start_ranking_display(uint32_t display, uint32_t *p_rows, uint32_t *p_source);
void build_ranking_display(void);
void ranking_title_spin_in(void);
void ranking_title_pause(void);
void ranking_title_rise(void);
void draw_ranking_title(void);
void ranking_display_scroll_in(void);
void ranking_display_hold(void);
void drift_ranking_background(void);
void ranking_display_end(void);
void ranking_row_update(void);

/* scenes/ring_tally.c: the ring tally after a stage (game mode 0x1D): the total and the players' panels */
void start_ring_tally(uint32_t *p_stage_rings_3, uint32_t *p_player_3_out_flags, uint32_t *p_ring_total, struct object **p_p2_object, struct object **p_p3_object, struct object **p_object);
void pick_ring_bonus_players(uint32_t *p_player_1_rings, uint32_t *p_player_2_rings, uint32_t *p_player_3_rings);
void ring_tally_percent_update(void);
void ring_tally_percent_set_digits(uint8_t shown_percent);
void ring_tally_percent_draw_digits(void);
void update_ring_tally_percent(void);
void ring_tally_end_sound_wait(void);
void ring_tally_ticker_update(void);
void ring_tally_player_1_update(void);
void ring_tally_player_2_update(void);
void ring_tally_player_3_update(void);
void ring_tally_player_3_update_spare_return(void);
void build_ring_tally_panel(uint32_t character);
void update_ring_tally_panel(void);
void update_ring_tally_panel_count_up(void);
void update_ring_tally_panel_tail(void);
void cycle_ring_tally_backdrop_palette(void);

/* scenes/title.c: the title screen: the SEGA logo, the emblem, the land, the craft, Sonic's loop, the clouds and the sky */
void run_title_screen(video_text_place text_position, uint32_t *p_color, uint32_t *p_row_pairs_left, uint32_t *p_blocks_per_row, uint32_t *p_text);
void title_emblem_animate(void);
void title_emblem_animate_spare_return(void);
void draw_title_emblem_part(void);
void title_land_slide(void);
void timed_spawner_run(void);
void title_flying_craft_move(void);
void title_smoke_puff_animate(void);
void init_title_puff_sprite(struct object *puff);
void title_clouds_1_drift(void);
void title_clouds_2_drift(void);
void title_clouds_3_drift(void);
void init_title_cloud_block(struct object *cloud);
void drift_title_cloud(void);
void drift_title_cloud_2(void);
void title_sky_wave(void);
void run_sega_logo(video_text_place logo_block, uint32_t *p_color, uint32_t *p_row_pairs_left, uint32_t *p_blocks_per_row, uint32_t *p_lower_row_cursor);
void set_sega_logo_sprite(void);

/* stage/camera.c: the stage view, the scroll and the camera: the view set-up and the tile sets around it, the scroll modes and the screen edges the players push, the camera's speeds, shake and path along the sections, the fades between stages, the start section of the demos and the unused scroll skip panel */
uint32_t compute_camera_ground_speed(uint32_t octant);
uint32_t compute_camera_slope_speed(uint32_t octant, uint32_t slope_factor);
void init_stage_view(uint32_t *p_direction_y, uint32_t *p_direction_x, uint32_t *p_count, uint32_t *p_stage_offset);
void update_stage_tile_layers(uint32_t *p_shifted_tile_set, uint32_t *p_copy_entry, uint32_t *p_columns_left, uint32_t *p_palette_count, uint32_t *p_stage_number, uint32_t *p_row_skip, uint32_t *p_cycle, uint32_t *p_block_cursor, uint32_t *p_dest);
void reload_changed_tile_set(uint32_t *p_shifted_tile_set, uint32_t *p_slots_left, uint32_t *p_set_shift, uint32_t *p_slot_tile_set, uint32_t *p_loaded_shift, uint32_t *p_script, uint32_t *p_dest);
void load_tile_set(uint32_t tile_set, uint32_t *p_count, uint32_t *p_stage_offset, uint32_t *p_script, uint32_t *p_dest);
uint32_t get_tile_set_script_bank(uint32_t script);
uint32_t get_tile_set_list_bank(uint32_t script_list);
void get_tile_set_list(uint32_t tile_set, uint32_t *p_stage_offset, uint32_t *p_script_list);
void clamp_camera_pixels(void);
void update_scroll(uint32_t *p_position, uint32_t *p_speed, uint32_t *p_speed_value, uint32_t *p_next_scroll_position, struct object **p_second_player_object, struct object **p_third_player_object, uint32_t *p_end_script, uint32_t *p_dest, uint32_t *p_player_block_3);
uint8_t is_player_pushing_edge(uint8_t pushing, struct object *object);
uint8_t is_player_at_diagonal_edge_30(uint32_t at_edge, struct object *object, uint16_t edge_offset);
uint8_t is_player_at_diagonal_edge_f0(uint32_t at_edge, struct object *object, uint16_t edge_offset);
uint8_t is_player_at_diagonal_edge_c0(uint32_t at_edge, struct object *object, uint16_t edge_offset);
uint8_t is_player_at_diagonal_edge_60(uint32_t at_edge, struct object *object, uint16_t edge_offset);
uint8_t is_player_at_right_edge(uint32_t at_edge, struct object *object);
uint8_t is_player_at_left_edge(uint32_t at_edge, struct object *object);
uint8_t is_player_at_top_edge(uint32_t at_edge, struct object *object);
uint8_t is_player_at_bottom_edge(uint32_t at_edge, struct object *object);
void set_screen_push_edges(uint32_t quadrant_bits, uint32_t *p_count, uint32_t *p_sine_entry);
uint8_t is_player_facing_scroll(uint32_t facing, uint16_t heading, uint16_t sine_entry);
void is_direction_in_quadrant(uint32_t count, uint32_t *p_found, uint32_t *p_sine_entry);
void scroll_slowing_down(uint32_t *p_other_list, uint32_t *p_speed, uint32_t *p_speed_value, uint32_t *p_next_scroll_position, uint32_t *p_range, uint32_t *p_quadrant_cursor);
void scroll_speeding_up(uint32_t *p_other_list, uint32_t *p_speed, uint32_t *p_speed_value, uint32_t *p_next_scroll_position, uint32_t *p_range, uint32_t *p_quadrant_cursor);
void scroll_at_scroll_speed(uint32_t *p_other_list, uint32_t *p_speed, uint32_t *p_speed_value, uint32_t *p_next_scroll_position, uint32_t *p_range, uint32_t *p_quadrant_cursor);
void advance_scroll_unless_ended(uint32_t *p_other_list, uint32_t *p_speed, uint32_t *p_speed_value, uint32_t *p_next_scroll_position, uint32_t *p_range, uint32_t *p_quadrant_cursor);
void advance_scroll(uint32_t *p_other_list, uint32_t *p_speed, uint32_t *p_speed_value, uint32_t *p_next_scroll_position, uint32_t *p_range, uint32_t *p_quadrant_cursor);
void set_camera_velocity(uint32_t *p_scroll_y, uint32_t *p_speed, uint32_t *p_speed_value, uint32_t *p_next_scroll_position, uint32_t *p_range, uint32_t *p_quadrant_cursor);
void update_background_scroll(uint32_t *p_fast_scroll_start, uint32_t *p_scroll_y, uint32_t *p_speed, uint32_t *p_speed_value, uint32_t *p_next_scroll_position, uint32_t *p_range, uint32_t *p_quadrant_cursor);
void update_scroll_at_end(uint32_t *p_position, uint32_t *p_speed, uint32_t *p_speed_value, uint32_t *p_next_scroll_position, uint32_t *p_end_script, uint32_t *p_dest);
void spawn_debug_sprite_mover(uint32_t object);
void debug_sprite_mover_update(void);
void start_stage_view(uint32_t *p_direction_y, uint32_t *p_direction_x, uint32_t *p_count, uint32_t *p_stage_offset);
void call_run_map_screen(uint32_t object);
void run_stage_05_switch(uint32_t speed, uint32_t *p_scroll_y, uint32_t *p_speed_value, uint32_t *p_dest);
uint16_t update_fade(uint16_t delta);
void update_stage_00_exit_scene(uint32_t dest, uint32_t *p_speed_value, uint32_t *p_script);
void clamp_colour_offsets(void);
uint32_t update_camera_with_shake(void);
uint32_t set_nbg0_scroll_from_camera(uint32_t scroll_x);
uint32_t update_camera_view(void);
uint32_t update_camera_view_y(uint32_t y);
uint16_t move_camera_along_path(uint32_t speed);
void advance_camera_scroll_x_y(uint32_t speed);
void advance_camera_x_y(uint32_t speed);
void advance_camera_y_scroll(uint32_t speed);
void advance_camera_y(uint32_t speed);
void advance_camera_x_scroll(uint32_t speed);
void advance_camera_x(uint32_t speed);
void advance_scroll_position(uint16_t speed);
void snap_camera_to_section_end(void);
void run_scroll_skip_mode(void);
void scroll_skip_next_point(void);
void scroll_skip_previous_point(void);
void scroll_skip_check_exit(void);
void scroll_skip_erase_panel(void);
void scroll_skip_check_call(void);
void move_camera_to_start_section(uint32_t *p_y, uint32_t *p_section_offset, uint32_t *p_stage_index);
void load_camera_start_section(uint32_t *p_section_offset, uint32_t *p_stage_index);
void index_stage_list_pair(uint32_t section_offset, uint32_t stage_offset, uint32_t *p_first_entry, uint32_t *p_second_entry);
uint32_t scroll_skip_x_position_cell(void);
uint32_t scroll_skip_y_position_cell(void);
uint32_t scroll_skip_total_cell(void);
void scroll_skip_draw_values(void);
void scroll_skip_print_panel(void);
void clear_bitmap_lower_half(void);

/* stage/events.c: the scripted game modes run_game_mode jumps into and what they spawn: platforms, rocks, lightning, message boxes, the escape alarm and countdown */
void escape_alarm_flash(void);
void event_0f_start(void);
void event_0f_stop_scroll(void);
void event_0f_show_messages(uint32_t *p_frames, uint32_t *p_box);
void spawn_falling_rocks(struct object *object);
void falling_rock_bounce(void);
void event_0c_start(uint32_t *p_block_offset, uint32_t *p_slope_height, uint32_t *p_object);
uint32_t event_0c_first_quake(uint32_t write_index_address);
void event_0c_second_quake(uint32_t *p_part_size, uint32_t *p_point_y, uint32_t *p_z, uint32_t *p_wall);
void event_0c_finish(void);
void update_stage_05_event(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor, uint32_t *p_rock_y);
void stage_05_event_show_message_11(uint32_t part_size, uint32_t box);
void stage_05_event_show_message_12(uint32_t part_size, uint32_t box);
void stage_05_event_show_message(uint32_t part_size, uint16_t screen_y, uint16_t kind, uint32_t box, uint32_t *p_sag, uint32_t *p_frames, uint32_t *p_z, uint32_t *p_platform);
void stage_05_event_step_3_frame(uint32_t part_size, uint32_t wall, uint32_t *p_sag, uint32_t *p_point_y, uint32_t *p_z, uint32_t *p_platform);
void stage_00_platform_start(void);
void stage_00_platform_stand(void);
void stage_00_platform_break(void);
void stage_00_geyser_rise(void);
void stage_00_geyser_column_start(void);
void stage_00_geyser_column_rise(void);
void rock_debris_fly(void);
void event_1c_follow(void);
void event_1c_stop(void);
void event_1c_scroll(void);
void update_ending(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_platform);
void spawn_stage_06_lightning(uint32_t *p_record, uint32_t *p_bolt);
void stage_06_lightning_animate(void);
uint32_t spawn_message_box(uint16_t screen_x, uint16_t screen_y, uint16_t kind, uint16_t frames, uint32_t box);
void spawn_message_box_2(uint16_t screen_x, uint16_t screen_y, uint16_t kind, uint16_t frames, uint32_t box);
void place_message_box(uint16_t screen_x, uint16_t screen_y, uint32_t kind, uint16_t frames, struct object *box);
void message_box_show(void);
void start_escape_countdown(uint32_t *p_free_stack, uint32_t *p_count, uint32_t *p_digit);
void update_escape_countdown(void);
void start_escape_alarm_flash(uint32_t flash);

/* stage/game_modes.c: the game modes (run_game_mode) and what a stage frame runs: starting a stage, layer blending, the stage clear check, the player summary, stage slots and events, restart points, the player objects, the GAME OVER banner and the demo prompt */
void run_game_mode(uint16_t pressed, uint32_t position, uint32_t speed, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_start_game(uint32_t *p_count, uint32_t *p_list_cursor);
void start_stage(uint32_t stage_offset, uint32_t *p_write_index_address, uint32_t *p_floor_block, uint32_t *p_bounds_offset, uint32_t *p_corners_left, uint32_t *p_palette_record, uint32_t *p_source, uint32_t *p_object);
void game_mode_play_stage(uint32_t pressed, uint32_t position, uint32_t in_play_count, uint32_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_intro(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_continue(uint32_t position, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
uint32_t game_mode_stage_end_fade(uint32_t bottom_speed, uint32_t object);
void game_mode_screen_wipe(uint32_t position, uint32_t speed, uint32_t edges_done, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_stage_clear(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_game_over(uint32_t box_edge, uint32_t position, uint16_t scale, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_character_select(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_stage_results(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_stage_change_fade(uint16_t delta, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_you_failed(uint32_t box_edge, uint32_t position, uint32_t in_play_count, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void check_stage_select_buttons(void);
void game_mode_stage_select(uint32_t *p_count, uint32_t *p_list_cursor);
void game_mode_event_09(uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_0A(uint16_t pressed, uint32_t position, uint32_t speed, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_0C(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_0D(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_1A(uint16_t pressed, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_0F(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_10(uint32_t random_value, uint32_t object, uint32_t *p_rolls_left, uint32_t *p_words_left, uint32_t *p_list_cursor);
void game_mode_event_12(uint32_t pressed, uint32_t position, uint32_t done_count, uint16_t next_scroll_position, struct player *object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_13(uint16_t pressed, uint32_t position, uint32_t in_play_count, uint32_t edges_done, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_14(uint32_t pressed, uint32_t position, uint32_t unbounced_count, uint16_t x, struct object *object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_15(uint16_t pressed, uint32_t position, uint32_t speed, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_16(uint16_t box_edge, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_18(uint32_t position, uint32_t speed, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_19(uint16_t pressed, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_1C(uint16_t pressed, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void game_mode_event_1F(uint16_t pressed, uint32_t position, uint32_t in_play_count, uint16_t next_scroll_position, uint32_t object, uint32_t *p_speed_value, uint32_t *p_count, uint32_t *p_cycle, uint32_t *p_list_cursor);
void cleared_banner_wait(void);
void stage_clear_banner_reveal(void);
void stage_clear_banner_hold(void);
void spawn_banner_sparkle(uint16_t offset_x);
void banner_sparkle_animate(void);
void banner_letter_spin(void);
void apply_stage_layer_blending(uint32_t *p_layer_bit, uint32_t *p_count);
void check_stage_clear(uint32_t *p_count, uint32_t *p_finished_flag, uint32_t *p_status);
uint16_t clear_player_blocks(void);
uint32_t update_grey_screen(void);
void update_player_summary(uint32_t *p_in_play_count, uint32_t *p_count, uint32_t *p_cursor, uint32_t *p_player_object);
void continue_to_next_stage_slot(uint32_t *p_table_offset, uint32_t *p_link_record, uint32_t *p_block);
void load_stage_map_pointers(uint32_t *p_table_offset, uint32_t *p_bounds_list);
void run_stage_events(uint32_t *p_table_offset, uint32_t *p_event);
void reset_trackball_step(uint32_t player_number);
void read_trackball_step(uint32_t *p_player_number, uint32_t *p_trackball);
uint32_t update_restart_point(uint32_t position);
uint32_t start_player_objects_alt(uint32_t object);
uint16_t start_player_objects(uint32_t object);
void reset_objects_from_list(uint32_t object, uint32_t *p_player_number, uint32_t *p_handler_cursor);
void draw_game_over_banner(void);
uint16_t blink_demo_prompt(uint16_t prompt_frame, uint32_t credit_block);

/* stage/layers.c: the stage's background: the palettes animated per stage, the palette sets and the backdrop, and the tilemap layers NBG0-NBG3 (pictures, mixing, per-stage scroll) */
void update_stage_06_background(uint32_t random_value, uint32_t dest, uint32_t *p_rolls_left, uint32_t *p_words_left, uint32_t *p_source);
void animate_stage_palette(uint32_t *p_copy_offset, uint32_t *p_copy_entry, uint32_t *p_palette_count, uint32_t *p_cycle, uint32_t *p_source, uint32_t *p_dest);
void skip_stage_palette_animation(void);
void animate_palette_stage_10(uint32_t *p_copy_offset, uint32_t *p_copy_entry, uint32_t *p_palette_count, uint32_t *p_cycle, uint32_t *p_source, video_colour_place *p_dest);
void animate_palette_stage_0c(uint32_t *p_copy_offset, uint32_t *p_copy_entry, uint32_t *p_palette_count, uint32_t *p_cycle, uint32_t *p_source, video_colour_place *p_dest);
void animate_palette_stage_0d_0e(uint32_t *p_copy_offset, uint32_t *p_copy_entry, uint32_t *p_palette_count, uint32_t *p_cycle, uint32_t *p_source, video_colour_place *p_dest);
void animate_palette_stage_0f(uint32_t *p_copy_offset, uint32_t *p_copy_entry, uint32_t *p_palette_count, uint32_t *p_cycle, uint32_t *p_source, video_colour_place *p_dest);
void animate_palette_stage_0a(uint32_t *p_copy_offset, uint32_t *p_copy_entry, uint32_t *p_palette_count, uint32_t *p_cycle, uint32_t *p_source, video_colour_place *p_dest);
void animate_palette_stage_09(uint32_t *p_copy_offset, uint32_t *p_copy_entry, uint32_t *p_palette_count, uint32_t *p_cycle, uint32_t *p_source, video_colour_place *p_dest);
void animate_palette_stage_04(uint32_t *p_copy_offset, uint32_t *p_copy_entry, uint32_t *p_palette_count, uint32_t *p_cycle, uint32_t *p_source, video_colour_place *p_dest);
void cycle_palette(struct palette_cycle *cycle, uint16_t halfwords, uint32_t *p_copy_offset, uint32_t *p_copy_entry, uint32_t *p_palette_count, uint32_t *p_source, video_colour_place *p_dest);
uint16_t cycle_palette_set_0(uint16_t source);
uint16_t cycle_palette_set_1(uint16_t source);
uint16_t cycle_palette_set(uint32_t source);
void load_stage_palette_set(uint32_t *p_tile_bank_bits, uint32_t *p_dest);
void load_palette_set_and_backdrop(uint32_t stage_index, uint32_t *p_tile_bank_bits, uint32_t *p_source, uint32_t *p_dest);
void set_backdrop_color_19aa(void);
uint32_t init_nbg0_picture_screen(void);
void show_winners_dont_use_drugs_screen(void);
void show_recycle_it_screen(void);
void show_nbg0_picture(uint32_t *p_copy_entry, uint32_t *p_rows, uint32_t *p_source, uint32_t *p_dest);
uint32_t set_stage_layer_mixing(void);
uint32_t init_nbg1_layer(uint32_t dest);
void update_nbg1_scroll(void);
void skip_nbg1_scroll(void);
void set_nbg1_scroll_to_camera(void);
uint32_t init_nbg2_layer(uint32_t dest);
uint32_t update_nbg2_scroll(uint32_t position);
void set_nbg2_scroll_to_camera(void);
void skip_nbg2_scroll(void);
void set_nbg2_scroll_to_camera_2(void);
uint32_t set_nbg2_scroll_stages_03_07(void);
void set_nbg2_scroll_stage_04(void);
void init_nbg3_layer(uint32_t dest);
void init_nbg3_layer_cleared_pages(uint32_t dest);
void set_nbg3_pages_5_6(void);
void set_nbg3_page_5_flags(uint32_t *p_count, uint32_t *p_dest);
void update_nbg3_scroll(uint32_t *p_scroll_y, uint32_t *p_quadrants, uint32_t *p_speed_value, uint32_t *p_next_scroll_position, uint32_t *p_quadrant_cursor);
void select_nbg3_pages(uint32_t *p_block_pages, uint32_t *p_quadrants, uint32_t *p_byte_mask, uint32_t *p_shift, uint32_t *p_quadrant_cursor);
void get_nbg3_block(void);
void load_stage_palette(uint32_t *p_palette_record, uint32_t *p_source, video_colour_place *p_dest);

/* system/coins.c: coins and credits: the coin inputs and counters, the credits and start prompts drawn outside a game */
void apply_settings(void);
void update_coins(void);
void pulse_coin_counter(uint32_t counter_bit, struct coin_counter *counter_state, uint16_t service_credits, uint16_t coin_credits);
uint16_t add_service_credit(uint16_t service_credits, struct credit_block *credit_block, uint8_t max_credits);
uint16_t add_coin(uint32_t chute_offset, uint32_t pending_offset, uint32_t bookkeeping_chute, uint16_t coin_credits, struct credit_block *credit_block, uint8_t max_credits);
void save_credits(void);
uint32_t copy_credit_counts(uint32_t dest, struct credit_block *credit_block);
void draw_attract_credits(uint32_t *p_credits, uint32_t *p_blink_bit, uint32_t *p_message_text, uint32_t *p_text_position);
void erase_attract_credits(void);
void blink_start_prompt(struct credit_block *credit_block, uint32_t prompt_texts, uint32_t *p_blink_bit, uint32_t *p_text, video_text_place *p_text_position, uint32_t *p_r14);
void erase_start_prompt(video_text_place text_position, uint32_t prompt_texts);
void draw_credit_count(struct credit_block *credit_block, uint32_t *p_credits, uint32_t *p_coins_per_credit, uint32_t *p_text, video_text_place *p_text_position);
void draw_credit_count_now(struct credit_block *credit_block, uint32_t *p_credits, uint32_t *p_coins_per_credit, uint32_t *p_text, video_text_place *p_text_position);
void build_fraction_glyph(uint32_t numerator, uint32_t denominator, uint32_t *p_numerator_top_rows, uint32_t *p_numerator_bottom_rows, uint32_t *p_denominator_top_rows, uint32_t *p_denominator_bottom_rows);
void erase_credit_count(video_text_place text_position);
uint32_t add_to_credit_pool(uint32_t credits_to_add);
void take_from_credit_pool(uint8_t credits_to_take);

/* system/main.c: the machine's main program: power-on and boot, the frame loop, the attract mode and the system modes, the frame wait and the controls, the interrupt handlers, the reset vector */
void boot(void);
void run_frame(uint32_t pressed, uint32_t released, uint32_t input_cursor, uint32_t count, uint32_t trackball_port, uint32_t trackball_cursor, uint32_t *p_scale, uint32_t *p_cursor, uint32_t *p_height);
void run_frame_check_p2_start(uint16_t credits, uint32_t blink_bit, uint32_t credits_needed, uint32_t count, uint32_t message_text, uint32_t text_position, uint32_t *p_scale, uint32_t *p_cursor, uint32_t *p_height);
void run_frame_start_game(uint16_t credits, uint32_t blink_bit, uint32_t credits_needed, uint32_t count, uint32_t message_text, uint32_t text_position, uint32_t *p_scale, uint32_t *p_cursor, uint32_t *p_height);
void attract_title(uint32_t *p_color, uint32_t *p_row_pairs_left, uint32_t *p_blocks_per_row, uint32_t *p_text);
void attract_ranking(uint32_t *p_rows, uint32_t *p_source);
void attract_demo_1(uint16_t pressed, uint32_t released, uint32_t input_cursor, uint16_t cursor, uint32_t trackball_cursor, uint32_t *p_scale, uint32_t *p_count, uint32_t *p_height, uint32_t *p_trackball_port);
void attract_demo_2(uint16_t pressed, uint32_t released, uint32_t input_cursor, uint16_t cursor, uint32_t trackball_cursor, uint32_t *p_scale, uint32_t *p_count, uint32_t *p_height, uint32_t *p_trackball_port);
void advance_attract_screen(void);
void init_system(uint32_t *p_polynomial, uint32_t *p_words_left);
void init_mixer(void);
void init_io_ports(void);
void clear_work_ram(void);
uint32_t init_game_settings(void);
void delay_after_reset(void);
uint32_t wait_for_frames(void);
void wait_for_frame(uint32_t *p_pressed, uint32_t *p_released, uint32_t *p_input_cursor, uint32_t *p_count, uint32_t *p_trackball_port, uint32_t *p_trackball_cursor);
void read_controls(uint32_t *p_inputs, uint32_t *p_pressed, uint32_t *p_released, uint32_t *p_input_cursor, uint32_t *p_count, uint32_t *p_trackball_port, uint32_t *p_trackball_cursor);
uint32_t play_demo_buttons(uint32_t inputs);
void play_demo_trackballs(uint32_t *p_count, uint32_t *p_demo_cursor, uint32_t *p_trackball_cursor);
void pause_on_start_3(void);
void split_frame_count(uint32_t frames, uint32_t frames_high, uint32_t *p_seconds, uint32_t *p_minutes, uint32_t *p_hours, uint32_t *p_days);
void attract_warning(uint32_t *p_pixels, uint32_t *p_text);
void system_mode_idle(void);
void wait_attract_timer(void);
void irq_vblank_start(void);
void irq_vblank_end(void);
void irq_sound(void);
void irq_timer0(void);
void irq_timer1(void);
void int_default(uint32_t *p_source, uint32_t *p_dest, uint32_t *p_copies_left, uint32_t *p_copy_entry);
void int_vector_02(uint32_t *p_source, uint32_t *p_dest, uint32_t *p_copies_left, uint32_t *p_copy_entry);
void run_vblank_copies(uint32_t *p_source, uint32_t *p_dest, uint32_t *p_copies_left, uint32_t *p_copy_entry);
void send_sound_command(void);
void read_service_inputs(void);
void count_frames_and_check_test_switch(void);
void reset(void);

/* system/settings.c: what the board keeps when it is off: the settings in the 93C46 EEPROM and the bookkeeping in the backup RAM, with their checksums */
uint32_t compute_crc16_strided(uint32_t crc, uint32_t count, uint32_t data, uint32_t byte_gap);
void eeprom_lock(void);
void eeprom_unlock(void);
uint32_t eeprom_read_word_at(uint32_t data, uint8_t command);
void load_settings(uint32_t crc);
void eeprom_read_all_and_enable_interrupts(uint32_t data);
void eeprom_read_all(uint32_t data);
void eeprom_write_word_at(uint16_t data, uint8_t command);
void eeprom_save_and_lock(uint32_t *p_command, uint32_t *p_words_left);
void eeprom_save(uint32_t *p_command, uint32_t *p_words_left);
void eeprom_read_word(uint8_t command, uint32_t port_f, uint32_t port_d, uint32_t *p_data, uint32_t *p_lines);
uint8_t eeprom_write_word(uint16_t data, uint8_t lines, uint8_t command, uint32_t port_f, uint32_t port_d);
uint8_t eeprom_send_command(uint8_t lines, uint8_t command, uint32_t port_d);
void eeprom_select(uint32_t *p_lines, uint32_t *p_port_f, uint32_t *p_port_d);
uint16_t compute_eeprom_backup_checksum(void);
void compute_eeprom_checksum(uint32_t *p_crc, uint32_t *p_polynomial);
void compute_eeprom_crc(uint32_t *p_crc, uint32_t *p_polynomial);
uint8_t eeprom_deselect(uint8_t lines, uint32_t port_d);
uint32_t eeprom_set_lines(uint32_t data, uint8_t lines, uint32_t port_d);
void load_bookkeeping(void);
void reset_bookkeeping(void);
uint32_t update_bookkeeping_checksum(void);
void compute_bookkeeping_crc(uint32_t *p_crc, uint32_t *p_data);
void compute_crc16(uint32_t count, uint32_t *p_crc, uint32_t *p_data, uint32_t *p_polynomial);
uint16_t compute_crc16_alternate_bytes(uint32_t data, uint32_t count);
void add_play_time(void);
void record_player_game(void);

/* system/sound.c: the sound the game asks the Z80 for: init_sound, play_sound and the sound queue */
uint32_t init_sound(void);
void set_port_d_bit_3_if_sound_allowed(void);
void queue_coin_sound(void);
void play_sound(uint8_t sound_id, uint32_t *p_write_index, uint32_t *p_write_index_address);
void queue_sound(uint8_t sound_id, uint32_t *p_write_index, uint32_t *p_write_index_address);

/* system/test_mode.c: the test mode: the menu, the memory, input and sound tests, the CRT test, the game and coin assignments, the bookkeeping screen, the backup clear, the output test, the exit */
void start_test_mode(uint32_t *p_color, uint32_t *p_blocks_per_row);
void run_test_mode(uint32_t pressed, uint16_t count, uint32_t *p_color, uint32_t *p_blocks_per_row);
void test_menu(void);
void draw_test_menu(void);
void toggle_test_continue_mode(void);
void test_memory(uint32_t *p_results_left, uint32_t *p_blocks_per_row);
void check_rom_checksums(void);
void BOARD_ORIGINAL(check_rom_checksums)(void);
void test_inputs(uint16_t count, uint32_t *p_panel_color, uint32_t *p_blocks_per_row);
void move_input_test_cursors(uint32_t count, uint32_t text, uint32_t *p_cursors_left, uint32_t *p_height);
uint8_t get_trackball_quadrant(uint8_t dx, uint8_t dy, uint32_t quadrant);
void test_sound(void);
void wrap_sound_test_number(void);
void wrap_sound_test_number_down(void);
void test_crt(uint32_t start_y, uint32_t *p_color, uint32_t *p_blocks_per_row);
void test_game_assignments(uint32_t *p_color, uint32_t *p_blocks_per_row);
void draw_vitality_setting(uint32_t *p_color, uint32_t *p_blocks_per_row);
void draw_difficulty_setting(uint32_t *p_color, uint32_t *p_blocks_per_row);
uint32_t test_coin_assignments(uint32_t color);
void test_coin_assignments_draw_main_page(void);
void test_coin_assignments_spare_return(void);
void apply_coin_setting(void);
void draw_coin_setting_number(uint32_t setting_number);
uint32_t test_coin_assignments_manual_page(uint32_t color);
void test_coin_assignments_spare_return_2(void);
void clamp_coin_setting(uint32_t setting);
uint32_t draw_coin_credit_table(void);
const struct text_cell_position *draw_coin_credit_cell(uint16_t multiplier, uint16_t coins, const struct text_cell_position *cell_position);
void draw_test_hex_4(uint16_t value, video_text_place text_position);
void draw_test_hex_2(uint8_t value, video_text_place text_position);
void test_bookkeeping(void);
uint32_t test_backup_clear(uint32_t polynomial);
void test_outputs(void);
void exit_test_mode(void);
void flip_test_coordinates(uint32_t *p_left, uint32_t *p_top, uint32_t *p_right, uint32_t *p_bottom);
void blink_test_cursor(void);
void draw_blinking_test_cursor(const uint8_t *cursor_char);
void erase_test_cursor(const struct text_cell_position *cursor_positions);
void set_test_cursor(void);
uint16_t check_moving_seat_dip(uint16_t words_left);

/* video/bitmap.c: the bitmap layer: clearing it, its address, scroll and window, pixels, lines, spans and rectangles; an unused packed picture decoder and LZ unpacker */
void draw_packed_picture(uint32_t picture);
void init_picture_unpacker(uint32_t *p_colour_cache, uint32_t *p_newest_slot, uint32_t *p_done_bits);
void init_picture_colour_cache(struct picture_colour_slot *colour_cache);
void read_picture_size(uint32_t stream, uint32_t *p_width, uint32_t *p_height);
void unpack_picture_pixels(uint32_t stream, uint32_t width, uint16_t height, uint32_t colour_cache, uint32_t newest_slot, uint32_t done_bits);
void read_picture_colour(uint32_t stream, uint32_t colour_cache, uint32_t *p_colour, uint32_t *p_newest_slot);
void rotate_bitmap_for_monitor_flip(void);
void init_bitmap_layer(uint8_t is_8bpp);
void get_bitmap_address_2(uint16_t x, uint16_t y);
void set_bitmap_scroll_2(uint16_t scroll_x, uint16_t scroll_y, uint8_t is_8bpp);
void set_bitmap_window_2(uint16_t left, uint16_t top, uint16_t right, uint16_t bottom);
void set_bitmap_clip_2(uint16_t left, uint16_t top, uint16_t right, uint16_t bottom);
void unpack_lz_bytes(uint32_t packed, uint32_t dest);
void clear_bitmap_layer(uint8_t is_8bpp, uint32_t *p_top, uint32_t *p_color, uint32_t *p_inner_count, uint32_t *p_row_pairs_left, uint32_t *p_blocks_per_row, uint32_t *p_lower_row_cursor);
void get_bitmap_address(uint16_t x, uint16_t y);
void set_bitmap_scroll(uint16_t scroll_x, uint16_t scroll_y, uint8_t is_8bpp);
void set_bitmap_window(uint16_t left, uint16_t top, uint16_t right, uint16_t bottom);
void set_bitmap_clip(uint16_t left, uint16_t top, uint16_t right, uint16_t bottom);
void draw_pixel(uint32_t x, uint32_t y, uint8_t color);
uint32_t read_pixel(uint32_t x, uint32_t y);
void draw_line(uint32_t end_x, uint32_t end_y, uint32_t *p_start_x, uint32_t *p_start_y, uint32_t *p_color, uint32_t *p_unclipped_y);
void fill_span_8bpp(uint32_t length, uint32_t *p_blocks, uint32_t *p_pixel_address, uint32_t *p_color);
uint32_t draw_vertical_line_8bpp(uint32_t pixel_address, uint8_t color, uint32_t length);
void draw_vertical_span_8bpp(uint32_t row_step, uint8_t color, uint32_t *p_pixel_address, uint32_t *p_length);
uint32_t draw_line_shallow_even_pixel(uint32_t pixel_address, uint16_t fraction, uint8_t low_nibble_color, uint8_t high_nibble_color, uint16_t slope, uint32_t steps_left, uint8_t high_nibble_mask, uint32_t row_step);
uint32_t draw_line_shallow_odd_pixel(uint32_t pixel_address, uint16_t fraction, uint8_t low_nibble_color, uint8_t high_nibble_color, uint16_t slope, uint32_t steps_left, uint8_t high_nibble_mask, uint32_t row_step);
uint32_t draw_line_shallow_set_high_nibble(uint8_t pixel_byte, uint32_t pixel_address, uint16_t fraction, uint8_t low_nibble_color, uint8_t high_nibble_color, uint16_t slope, uint32_t steps_left, uint8_t high_nibble_mask, uint32_t row_step);
void fill_span_4bpp(uint16_t end_x, uint32_t *p_start_x, uint32_t *p_start_y, uint32_t *p_color, uint32_t *p_length);
void draw_vertical_span_4bpp(uint16_t start_x, uint32_t row_step, uint32_t *p_start_y, uint32_t *p_color, uint32_t *p_length);
void draw_vertical_span_4bpp_here(uint8_t start_x, uint32_t row_step, uint32_t *p_pixel_address, uint32_t *p_color, uint32_t *p_length);
void draw_dotted_line_8bpp(uint32_t start_x, uint32_t start_y, uint32_t end_x, uint32_t end_y, uint8_t color);
void draw_rect_outline(uint32_t left, uint32_t top, uint32_t width, uint32_t height, uint32_t color);
uint32_t draw_rect_sides_8bpp(uint32_t pixel_address, uint32_t width, uint32_t height, uint8_t color);
uint32_t draw_rect_top_bottom_8bpp(uint32_t pixel_address, uint32_t width, uint32_t height, uint32_t color);
void fill_rect(uint32_t left, uint32_t top, uint32_t right, uint32_t bottom, uint32_t *p_color, uint32_t *p_blocks_per_row);
void fill_rect_unclipped(uint32_t left, uint32_t right, uint32_t bottom, uint32_t *p_top, uint32_t *p_color, uint32_t *p_inner_count, uint32_t *p_row_pairs_left, uint32_t *p_blocks_per_row, uint32_t *p_lower_row_cursor);

/* video/shapes.c: shapes on the bitmap layer, mostly unused: triangles, quadrilaterals, circles, flood fill, saved rectangles, and the clipping the lines and rectangles use */
void fill_triangle(uint32_t top_x, uint32_t top_y, uint32_t middle_x, uint32_t middle_y, uint32_t bottom_x, uint32_t bottom_y, uint8_t color);
uint32_t fill_triangle_sorted(uint32_t top_x, uint32_t top_y, uint32_t middle_x, uint32_t middle_y, uint32_t bottom_x, uint32_t bottom_y, uint8_t color, uint32_t row_bytes, struct polygon_span *span_cursor);
uint32_t fill_flat_top_triangle(uint32_t left_x, uint32_t top_y, uint32_t right_x, uint32_t bottom_x, uint32_t height, uint8_t color, struct polygon_span *span_cursor);
void fill_span_list_from_r8(uint32_t span_count, uint8_t polygon_color);
void fill_span_list(uint32_t span_count, uint32_t color);
void fill_quad(uint32_t left_x, uint32_t top_y, uint32_t second_x, uint32_t second_y, uint32_t third_x, uint32_t third_y, uint32_t bottom_x, uint32_t bottom_y, uint8_t fill_color);
void draw_circle_polygon(uint32_t center_x, uint32_t center_y, uint32_t radius, uint8_t circle_color, uint32_t color);
void draw_circle(uint16_t x, uint16_t y, uint16_t radius, uint8_t color);
void plot_circle_point_4bpp(uint32_t point_x, uint32_t point_y, uint8_t high_color, uint8_t low_color, uint32_t bitmap_base, uint16_t window_left, uint16_t window_top, uint16_t window_right, uint16_t window_bottom);
void plot_circle_point_8bpp(uint32_t point_x, uint32_t point_y, uint8_t color, uint32_t bitmap_base, uint16_t window_left, uint16_t window_top, uint16_t window_right, uint16_t window_bottom);
void flood_fill(uint16_t seed_x, uint16_t seed_y, uint8_t fill_color, uint8_t border_color);
void flood_fill_push_span(uint8_t border_color, uint32_t window_left, uint32_t window_right, uint8_t direction, uint32_t left_x, uint8_t y, uint32_t fill_pattern, uint32_t *p_right_address, uint32_t *p_right_x);
void flood_fill_span(uint8_t border_color, uint32_t window_left, uint32_t window_right, uint32_t fill_pattern, uint32_t *p_left_x, uint32_t *p_right_address, uint32_t *p_right_x);
void flood_fill_span_left_pair(uint32_t scan_count, uint8_t pixel_count, uint8_t border_color, uint32_t window_right, uint32_t fill_pattern, uint32_t seed_address, uint32_t *p_left_x, uint32_t *p_right_address, uint32_t *p_right_x);
void flood_fill_span_left_pixel(uint8_t pixel, uint32_t scan_count, uint8_t pixel_count, uint8_t border_color, uint32_t window_right, uint32_t fill_pattern, uint32_t seed_address, uint32_t *p_left_x, uint32_t *p_right_address, uint32_t *p_right_x);
void flood_fill_span_set_left_x(uint8_t border_color, uint32_t window_right, uint32_t fill_pattern, uint32_t seed_address, uint32_t *p_left_x, uint32_t *p_right_address, uint32_t *p_right_x);
void flood_fill_span_scan_right(uint8_t border_color, uint32_t window_right, uint32_t left_x, uint32_t fill_pattern, uint32_t seed_address, uint32_t *p_right_address, uint32_t *p_right_x);
void flood_fill_span_right_pair(uint32_t scan_count, uint8_t pixel_count, uint8_t border_color, uint32_t left_x, uint32_t fill_pattern, uint16_t seed_address, uint32_t *p_right_cursor, uint32_t *p_right_x);
void flood_fill_span_right_pixel(uint8_t pixel, uint32_t scan_count, uint8_t pixel_count, uint8_t border_color, uint32_t left_x, uint32_t fill_pattern, uint16_t seed_address, uint32_t *p_right_cursor, uint32_t *p_right_x);
void flood_fill_span_set_right_x(uint32_t left_x, uint32_t fill_pattern, uint16_t seed_address, uint32_t *p_right_cursor, uint32_t *p_right_x);
uint32_t flood_fill_span_fill_run(uint32_t left_x, uint32_t fill_pattern, uint32_t fill_start, uint32_t right_x);
uint32_t flood_fill_scan_seed_rows(uint8_t border_color, uint32_t window_left, uint16_t window_top, uint32_t window_right, uint16_t window_bottom, uint32_t scan_x, uint16_t y, uint32_t fill_pattern);
uint32_t flood_fill_scan_row(uint8_t border_color, uint32_t window_left, uint32_t window_right, uint32_t direction, uint8_t y, uint32_t fill_pattern);
uint32_t flood_fill_scan_span_rows(uint8_t border_color, uint32_t window_left, uint16_t window_top, uint32_t window_right, uint16_t window_bottom, uint32_t scan_x, uint16_t y, uint32_t fill_pattern);
uint32_t flood_fill_scan_row_skip_parent(uint8_t border_color, uint32_t window_left, uint32_t window_right, uint32_t direction, uint32_t scan_x, uint8_t y, uint32_t fill_pattern);
uint32_t flood_fill_skip_parent_right(uint8_t border_color, uint32_t window_left, uint32_t window_right, uint8_t direction, uint32_t scan_x, uint8_t y, uint32_t fill_pattern);
void fill_span_at_point(uint32_t point_x, uint32_t point_y, uint8_t fill_color, uint8_t border_color, uint32_t right_cursor);
void fill_span_at_point_left_byte(uint32_t scan_count, uint8_t fill_color, uint8_t border_color, uint32_t left_x, uint32_t right_cursor, uint32_t right_x);
void fill_span_at_point_left_even_pixel(uint8_t pixel_byte, uint32_t scan_count, uint8_t fill_color, uint8_t border_color, uint32_t left_x, uint32_t right_cursor, uint32_t right_x);
void fill_span_at_point_scan_right(uint8_t fill_color, uint8_t border_color, uint32_t left_x, uint32_t right_cursor, uint32_t right_x);
void fill_span_at_point_right_byte(uint32_t scan_count, uint8_t fill_color, uint8_t border_color, uint32_t left_x, uint32_t right_cursor, uint32_t right_x);
void fill_span_at_point_right_odd_pixel(uint8_t pixel_byte, uint32_t scan_count, uint8_t fill_color, uint8_t border_color, uint32_t left_x, uint32_t right_cursor, uint32_t right_x);
void fill_span_at_point_fill_run(uint32_t fill_color, uint32_t left_x, uint32_t fill_start, uint32_t right_x);
void save_bitmap_rect(uint16_t left, uint16_t top, uint32_t right, uint32_t bottom, struct saved_bitmap_rect *buffer);
void draw_saved_bitmap_rect(struct saved_bitmap_rect *buffer);
void get_window_outcode(uint32_t *p_start_x, uint32_t *p_start_y, uint32_t *p_end_x, uint32_t *p_end_y, uint32_t *p_outcode);
void get_point_outcode(uint32_t *p_point_x, uint32_t *p_point_y, uint32_t *p_outcode);
void clip_line_to_window(uint32_t outcode, uint32_t end_outcode, uint32_t *p_start_x, uint32_t *p_start_y, uint32_t *p_end_x, uint32_t *p_end_y, uint32_t *p_unclipped_y);
void clip_line_end_inside(void);
void clip_line_to_left_edge(uint32_t end_x, uint32_t end_y, uint32_t *p_start_x, uint32_t *p_start_y, uint32_t *p_unclipped_y);
void clip_line_to_right_edge(uint32_t end_x, uint32_t end_y, uint32_t *p_start_x, uint32_t *p_start_y, uint32_t *p_unclipped_y);
void clip_line_at_x(uint32_t end_x, uint32_t end_y, uint32_t dx, uint32_t *p_start_x, uint32_t *p_start_y, uint32_t *p_unclipped_y);
void clip_line_to_top_edge(uint32_t end_x, uint32_t end_y, uint32_t *p_start_x, uint32_t *p_start_y, uint32_t *p_unclipped_y);
void clip_line_to_bottom_edge(uint32_t end_x, uint32_t end_y, uint32_t *p_start_x, uint32_t *p_start_y, uint32_t *p_unclipped_y);
void clip_line_at_y(uint32_t end_x, uint32_t end_y, uint32_t dy, uint32_t *p_start_x, uint32_t *p_start_y, uint32_t *p_unclipped_y);
void clip_rect_to_window(uint32_t *p_left, uint32_t *p_top, uint32_t *p_right, uint32_t *p_bottom, uint32_t *p_window_min, uint32_t *p_unclipped_edges);

/* video/text.c: text: the text layer's font, printing and erasing text, lines, fractions and digits, and the strings drawn with sprites */
void queue_string_record(uint32_t record, uint16_t y, uint32_t scale, uint32_t *p_palette, uint32_t *p_text);
void queue_string_at(uint32_t x, uint16_t y, uint32_t *p_palette, uint32_t *p_scale, uint32_t *p_text);
void queue_string(uint32_t x, uint16_t y, uint8_t mode, uint32_t *p_palette, uint32_t *p_scale, uint32_t *p_text);
void draw_queued_strings(uint16_t size, uint32_t width, video_sprite_place sprite_entry, uint32_t *p_scale, uint32_t *p_cursor, uint32_t *p_height, uint32_t *p_string_started);
void load_text_font(uint32_t *p_pixels, uint32_t *p_color_index);
void clear_text_layer(uint32_t *p_value, uint32_t *p_count, video_text_place *p_dest);
void expand_font(uint8_t color, uint32_t count, uint32_t source, uint32_t dest, uint32_t *p_pixels, uint32_t *p_color_index);
void expand_font_2bpp(uint8_t color, uint32_t count, uint32_t source, uint32_t dest);
void expand_font_2bpp_transparent(uint8_t color, uint32_t count, uint32_t pixels, uint32_t opaque_mask, uint32_t source, uint32_t dest);
void draw_fraction(uint16_t attribute, uint32_t *p_numerator, uint32_t *p_denominator, video_text_place *p_text_position);
void print_text_list(uint32_t *p_text, video_text_place *p_text_position);
void print_text(uint32_t *p_text, video_text_place *p_text_position);
void print_text_here(uint32_t *p_cell, uint32_t *p_text, video_text_place *p_text_position);
void erase_text_list(const struct placed_text *text);
uint32_t erase_text(uint32_t text);
void erase_text_here(uint16_t cell, uint32_t *p_text, video_text_place *p_text_position);
void print_text_lines(uint32_t *p_text, video_text_place *p_text_position);
void erase_text_lines(uint32_t *p_text, video_text_place *p_text_position);
void print_formatted_text(uint32_t text);
void formatted_text_position_single(const struct placed_text *text, video_text_place text_position);
void formatted_text_attribute_single(uint32_t text, video_text_place text_position);
void formatted_text_single(uint16_t cell, uint32_t text, video_text_place text_position);
void formatted_text_skip_single(uint16_t cell, const struct tilemap_skip *text, video_text_place text_position);
void formatted_text_skip_long_single(uint16_t cell, const struct tilemap_long_skip *text, video_text_place text_position);
void formatted_text_position_double(const struct placed_text *text, video_text_place text_position);
void formatted_text_attribute_double(uint32_t text, video_text_place text_position);
void formatted_text_double(uint16_t cell, uint32_t text, video_text_place text_position);
void formatted_text_skip_double(uint16_t cell, const struct tilemap_skip *text, video_text_place text_position);
void formatted_text_skip_long_double(uint16_t cell, const struct tilemap_long_skip *text, video_text_place text_position);
void formatted_text_position_triple(const struct placed_text *text, video_text_place text_position);
void formatted_text_attribute_triple(uint32_t text, video_text_place text_position);
void formatted_text_triple(uint16_t cell, uint32_t text, video_text_place text_position);
void formatted_text_skip_triple(uint16_t cell, const struct tilemap_skip *text, video_text_place text_position);
void formatted_text_skip_long_triple(uint16_t cell, const struct tilemap_long_skip *text, video_text_place text_position);
void erase_formatted_text(uint32_t cell, uint32_t text);
void erase_formatted_text_position_single(uint32_t cell, const struct placed_text *text, video_text_place text_position);
void erase_formatted_text_attribute_single(uint32_t cell, uint32_t text, video_text_place text_position);
void erase_formatted_text_single(uint32_t cell, uint32_t text, video_text_place text_position);
void erase_formatted_text_skip_single(uint32_t cell, const struct tilemap_skip *text, video_text_place text_position);
void erase_formatted_text_position_double(uint32_t cell, const struct placed_text *text, video_text_place text_position);
void erase_formatted_text_attribute_double(uint32_t cell, uint32_t text, video_text_place text_position);
void erase_formatted_text_double(uint32_t cell, uint32_t text, video_text_place text_position);
void erase_formatted_text_skip_double(uint32_t cell, const struct tilemap_skip *text, video_text_place text_position);
void erase_formatted_text_position_triple(uint32_t cell, const struct placed_text *text, video_text_place text_position);
void erase_formatted_text_attribute_triple(uint32_t cell, uint32_t text, video_text_place text_position);
void erase_formatted_text_triple(uint32_t cell, uint32_t text, video_text_place text_position);
void erase_formatted_text_skip_triple(uint32_t cell, const struct tilemap_skip *text, video_text_place text_position);
void draw_hex_2(uint32_t value, uint32_t attribute, video_text_place text_position);
void draw_hex_4(uint32_t value, uint32_t *p_attribute, video_text_place *p_text_position);
void draw_hex_6(uint32_t value, uint32_t attribute, video_text_place text_position);
void draw_hex_8(uint32_t value, uint32_t attribute, video_text_place text_position);
void draw_hex_digits(uint32_t value, uint32_t digit_count, uint32_t *p_attribute, video_text_place *p_text_position);
void draw_credit_digits(uint32_t value, uint32_t *p_attribute, video_text_place *p_text_position);
void draw_bcd_4(uint32_t value, uint32_t attribute, video_text_place text_position);
void draw_bcd_6(uint32_t value, uint32_t attribute, video_text_place text_position);
void draw_bcd_8(uint32_t value, uint32_t attribute, video_text_place text_position);
void draw_bcd_digits(uint32_t value, uint32_t digit_count, uint32_t *p_attribute, video_text_place *p_text_position);

/* video/video.c: the board's video: the video registers and the screen mode, block copies and fills, palette RAM and its copies at VBLANK, the VRAM scripts that build the tilemaps */
void init_video_registers(void);
uint32_t clear_page_0_and_scroll(void);
void init_video_registers_layers_off(void);
void empty_vblank_hook(void);
void apply_video_registers(void);
uint32_t set_screen_mode(uint16_t mode);
void copy_blocks(uint32_t count, uint32_t *p_source, uint32_t *p_dest);
void clear_blocks(uint32_t *p_value, uint32_t *p_count, uint32_t *p_dest);
uint32_t fill_halfwords(uint16_t value, uint32_t count, uint32_t dest);
void run_vram_script(uint32_t *p_count, uint32_t *p_script, uint32_t *p_dest);
void vram_script_end(void);
void vram_script_set_address(uint32_t script_code, uint32_t *p_script, video_cell_place *p_dest);
void vram_script_skip(uint32_t *p_script, video_cell_place *p_dest);
void vram_script_skip_long(uint32_t *p_script, video_cell_place *p_dest);
void vram_script_fill(uint32_t *p_count, uint32_t *p_script, video_cell_place *p_dest);
void vram_script_count_up(uint32_t *p_count, uint32_t *p_script, video_cell_place *p_dest);
void vram_script_count_down(uint32_t *p_count, uint32_t *p_script, video_cell_place *p_dest);
void vram_script_bytes(uint32_t *p_count, uint32_t *p_script, video_cell_place *p_dest);
void vram_script_words(uint32_t *p_count, uint32_t *p_script, video_cell_place *p_dest);
void vram_script_words_to_dictionary(uint32_t *p_count, uint32_t *p_script, video_cell_place *p_dest, uint32_t *p_dictionary_cursor);
void vram_script_clear_pages(uint32_t *p_script, video_cell_place *p_dest);
void vram_script_fill_down(uint32_t *p_count, uint32_t *p_script, video_cell_place *p_dest);
void vram_script_fill_up(uint32_t *p_count, uint32_t *p_script, video_cell_place *p_dest);
void vram_script_fill_down_wide(uint32_t *p_count, uint32_t *p_script, video_cell_place *p_dest);
void vram_script_repeat(video_cell_place dest, uint32_t *p_count, uint32_t *p_script);
void erase_vram_script(uint32_t script, video_cell_place dest);
void erase_vram_script_end(void);
void erase_vram_script_fill(uint16_t cell, uint32_t *p_script, video_cell_place *p_dest);
void erase_vram_script_bytes(uint16_t cell, uint32_t *p_script, video_cell_place *p_dest);
void erase_vram_script_words(uint16_t cell, uint32_t *p_script, video_cell_place *p_dest);
void erase_vram_script_fill_down(uint16_t cell, uint32_t *p_script, video_cell_place *p_dest);
void erase_vram_script_fill_up(uint16_t cell, uint32_t *p_script, video_cell_place *p_dest);
void erase_vram_script_fill_down_wide(uint16_t cell, uint32_t *p_script, video_cell_place *p_dest);
const struct vram_script_cell_run *erase_vram_script_repeat(uint16_t cell, const struct vram_script_cell_run *script, video_cell_place dest);
uint32_t load_default_palettes(void);
void load_palette_list(uint32_t palette_list, uint32_t *p_source, uint32_t *p_dest);
void copy_palettes_with_pen_0(uint16_t pen_0_color, uint32_t size, uint32_t *p_source, video_colour_place *p_dest);
void copy_palette_block(uint32_t size, uint32_t *p_source, video_colour_place *p_dest);
void repeat_palette_block(uint32_t size, uint32_t *p_source, video_colour_place *p_dest, uint32_t *p_palette_list);
void queue_vblank_copy(uint32_t source, video_colour_place dest, uint16_t halfwords, uint32_t *p_copy_offset, uint32_t *p_copy_entry);

/* (labels of the data the C reaches by a pointer: the loader gives them as it gives the tables) */
extern const void *player_objects_data;
extern const void *player_objects_alt_data;
extern const void *cleared_banner_animation_data;
extern const void *banner_letter_animation_data;
extern const void *banner_sparkle_animation_data;
extern const void *player_effect_animation_data;
extern const void *floor_8_idle_animation_sonic_data;
extern const void *floor_8_escape_animation_sonic_data;
extern const void *floor_8_idle_animation_ray_data;
extern const void *floor_8_escape_animation_ray_data;
extern const void *floor_8_idle_animation_mighty_data;
extern const void *floor_8_escape_animation_mighty_data;
extern const void *flail_animation_sonic_data;
extern const void *flail_animation_ray_data;
extern const void *flail_animation_mighty_data;
extern const void *object_climb_animation_sonic_data;
extern const void *object_climb_animation_ray_2_data;
extern const void *object_climb_animation_ray_data;
extern const void *object_climb_animation_mighty_data;
extern const void *hud_gauge_ring_palettes_data;
extern const void *hud_gauge_hit_palettes_data;
extern const void *hud_gauge_low_health_palettes_data;
extern const void *hud_portrait_hurt_palettes_sonic_data;
extern const void *hud_portrait_hurt_palettes_ray_data;
extern const void *hud_portrait_hurt_palettes_mighty_data;
extern const void *hud_portrait_low_health_palettes_sonic_data;
extern const void *hud_portrait_low_health_palettes_ray_data;
extern const void *hud_portrait_low_health_palettes_mighty_data;
extern const void *climb_zone_effect_animation_data;
extern const void *intro_marker_animation_data;
extern const void *timed_spawns_2_data;
extern const void *ending_tower_frames_data;
extern const void *ending_dust_cloud_frames_data;
extern const void *ending_music_cues_data;
extern const void *credits_team_logo_parts_data;
extern const void *credits_director_parts_data;
extern const void *credits_program_parts_data;
extern const void *credits_design_parts_data;
extern const void *credits_sound_parts_data;
extern const void *credits_voice_actor_parts_data;
extern const void *credits_special_thanks_parts_data;
extern const void *ending_portrait_frames_data;
extern const void *ending_name_plate_frames_data;
extern const void *ending_portrait_palettes_data;
extern const void *ending_portrait_backdrop_palettes_data;
extern const void *timed_spawns_3_data;
extern const void *ending_eggman_turn_frames_data;
extern const void *ending_sonic_run_frames_data;
extern const void *ending_ray_run_frames_data;
extern const void *ending_mighty_run_frames_data;
extern const void *ending_sonic_body_frames_data;
extern const void *ending_sonic_leg_frames_data;
extern const void *ending_ray_body_frames_data;
extern const void *ending_ray_leg_frames_data;
extern const void *ending_mighty_body_frames_data;
extern const void *ending_mighty_leg_frames_data;
extern const void *ending_debris_1_path_data;
extern const void *ending_debris_2_path_data;
extern const void *ending_debris_3_path_data;
extern const void *ending_tower_blast_frames_data;
extern const void *ending_horizon_blast_frames_data;
extern const void *ending_big_explosion_frames_data;
extern const void *ending_big_explosion_frames_2_data;
extern const void *ring_animation_data;
extern const void *ring_glint_animation_data;
extern const void *ring_sparkle_animation_data;
extern const void *object_pair_templates_data;
extern const void *spiked_roller_animation_data;
extern const void *flame_animation_data;
extern const void *fireball_animation_data;
extern const void *boulder_animation_data;
extern const void *object_kinds_data;
extern const void *cage_bar_animation_data;
extern const void *bubble_animation_data;
extern const void *opening_ground_animation_data;
extern const void *opening_machine_landed_animation_data;
extern const void *opening_machine_fly_away_animation_data;
extern const void *opening_machine_leap_animation_data;
extern const void *how_to_play_button_hand_animation_data;
extern const void *how_to_play_button_hand_parts_data;
extern const void *how_to_play_trackball_animation_data;
extern const void *how_to_play_button_presses_data;
extern const void *machine_animation_data;
extern const void *machine_flame_animation_data;
extern const void *machine_fire_script_data;
extern const void *fire_vent_list_data;
extern const void *fire_vent_blast_animation_data;
extern const void *ram_target_part_list_2_data;
extern const void *ram_target_part_list_3_data;
extern const void *scenery_sprite_palettes_data;
extern const void *ram_target_damage_script_data;
extern const void *ram_target_animation_data;
extern const void *ram_target_debris_animations_data;
extern const void *collapsing_bridge_plank_animation_data;
extern const void *burning_boulder_flame_layout_data;
extern const void *burning_boulder_roll_animation_data;
extern const void *falling_ember_animation_data;
extern const void *falling_ember_slope_burst_animation_data;
extern const void *falling_ember_burst_animation_data;
extern const void *burning_boulder_records_data;
extern const void *seesaw_animation_data;
extern const void *fire_trench_flame_animation_data;
extern const void *bridge_fire_script_data;
extern const void *lava_flow_animation_data;
extern const void *lava_flow_script_data;
extern const void *lava_steam_animation_data;
extern const void *lava_steam_puff_offsets_data;
extern const void *lava_flame_animation_data;
extern const void *lava_flame_animation_2_data;
extern const void *fire_wall_animation_data;
extern const void *icicle_dropper_scripts_data;
extern const void *icicle_crack_animation_data;
extern const void *sand_face_animation_data;
extern const void *sand_face_fall_animation_data;
extern const void *sinkhole_animation_data;
extern const void *rimmed_sinkhole_animation_data;
extern const void *sinkhole_growth_records_data;
extern const void *quicksand_palettes_data;
extern const void *tornado_column_animation_data;
extern const void *quicksand_animation_data;
extern const void *biting_head_bite_step_records_data;
extern const void *brick_animations_data;
extern const void *brick_wall_brick_records_data;
extern const void *brick_wall_dust_records_data;
extern const void *brick_dust_animation_data;
extern const void *saw_blade_animation_data;
extern const void *saw_sparks_animation_data;
extern const void *saw_shaft_animation_data;
extern const void *grate_step_cut_animation_data;
extern const void *geyser_animation_data;
extern const void *geyser_jet_animation_data;
extern const void *waterfall_animation_data;
extern const void *river_raft_fall_animation_data;
extern const void *river_raft_foam_animation_data;
extern const void *geyser_burst_animation_data;
extern const void *geyser_burst_spray_animation_data;
extern const void *propeller_machine_animation_data;
extern const void *propeller_machine_path_data;
extern const void *barred_gate_animation_data;
extern const void *railing_parts_data;
extern const void *wall_kinds_data;
extern const void *falling_grate_animation_data;
extern const void *lava_column_animation_data;
extern const void *lava_rock_glow_palettes_data;
extern const void *ice_platform_piece_parts_2_data;
extern const void *stage_00_rock_pieces_data;
extern const void *stage_00_platform_break_animation_data;
extern const void *stage_00_geyser_animation_data;
extern const void *rock_debris_animations_data;
extern const void *stage_00_geyser_speeds_data;
extern const void *falling_rocks_data;
extern const void *event_0f_messages_data;
extern const void *stage_06_lightning_strikes_data;
extern const void *map_wipe_in_windows_data;
extern const void *map_wipe_out_windows_data;
extern const void *map_wipe_next_windows_data;
extern const void *map_marker_layouts_data;
extern const void *timed_spawns_data;
extern const void *title_smoke_puff_frames_data;
extern const void *sprite_control_init_data;
extern const void *ending_eggman_flight_path_data;
extern const void *no_floor_block_data;
extern const void *sonic_standing_animations_data;
extern const void *mighty_standing_animations_data;
extern const void *ray_standing_animations_data;
extern const void *sonic_walking_animations_data;
extern const void *mighty_walking_animations_data;
extern const void *ray_walking_animations_data;
extern const void *sonic_running_animations_data;
extern const void *mighty_running_animations_data;
extern const void *ray_running_animations_data;
extern const void *sonic_running_fast_animations_data;
extern const void *mighty_running_fast_animations_data;
extern const void *ray_running_fast_animations_data;
extern const void *sonic_alternate_run_animations_data;
extern const void *mighty_alternate_run_animations_data;
extern const void *ray_alternate_run_animations_data;
extern const void *sonic_attack_jump_animations_data;
extern const void *sonic_plain_jump_animations_data;
extern const void *mighty_attack_jump_animations_data;
extern const void *mighty_plain_jump_animations_data;
extern const void *ray_attack_jump_animations_data;
extern const void *ray_plain_jump_animations_data;
extern const void *sonic_near_edge_fall_animation_data;
extern const void *mighty_near_edge_fall_animation_data;
extern const void *ray_near_edge_fall_animation_data;
extern const void *sonic_far_edge_hang_animations_data;
extern const void *sonic_near_edge_hang_animations_data;
extern const void *mighty_far_edge_hang_animations_data;
extern const void *mighty_near_edge_hang_animations_data;
extern const void *ray_far_edge_hang_animations_data;
extern const void *ray_near_edge_hang_animations_data;
extern const void *sonic_climb_animation_data;
extern const void *sonic_climb_over_animation_data;
extern const void *sonic_climb_sideways_animation_data;
extern const void *mighty_climb_animation_data;
extern const void *mighty_climb_over_animation_data;
extern const void *mighty_climb_sideways_animation_data;
extern const void *ray_climb_animation_data;
extern const void *ray_climb_over_animation_data;
extern const void *ray_climb_sideways_animation_data;
extern const void *sonic_skid_animations_data;
extern const void *mighty_skid_animations_data;
extern const void *ray_skid_animations_data;
extern const void *sonic_hurt_animations_data;
extern const void *mighty_hurt_animations_data;
extern const void *ray_hurt_animations_data;
extern const void *sonic_shocked_animations_data;
extern const void *mighty_shocked_animations_data;
extern const void *ray_shocked_animations_data;
extern const void *attack_power_3_effect_animations_data;
extern const void *attack_power_4_effect_animations_data;
extern const void *sonic_drift_animation_data;
extern const void *drift_minus_x_start_animation_data;
extern const void *drift_minus_x_animation_data;
extern const void *drift_plus_x_start_animation_data;
extern const void *drift_plus_x_animation_data;
extern const void *ray_drift_animation_data;
extern const void *mighty_drift_animation_data;
extern const void *sonic_geyser_hop_animation_data;
extern const void *ray_geyser_hop_animation_data;
extern const void *mighty_geyser_hop_animation_data;
extern const void *sonic_shrink_away_animation_data;
extern const void *ray_shrink_away_animation_data;
extern const void *mighty_shrink_away_animation_data;
extern const void *sonic_state_1b_animation_data;
extern const void *ray_state_1b_animation_data;
extern const void *mighty_state_1b_animation_data;
extern const void *sonic_opening_run_animation_data;
extern const void *sonic_opening_voice_animation_data;
extern const void *ray_opening_run_animation_data;
extern const void *ray_opening_voice_animation_data;
extern const void *mighty_opening_run_animation_data;
extern const void *mighty_opening_voice_animation_data;
extern const void *sonic_stuck_animation_data;
extern const void *ray_stuck_animation_data;
extern const void *mighty_stuck_animation_data;
extern const void *sonic_stuck_escape_animation_data;
extern const void *ray_stuck_escape_animation_data;
extern const void *mighty_stuck_escape_animation_data;
extern const void *stuck_effect_animation_data;
extern const void *skid_dust_animation_data;
extern const void *sinking_shadow_animation_data;
extern const void *sonic_floor_8_ride_animation_data;
extern const void *ray_floor_8_ride_animation_data;
extern const void *mighty_floor_8_ride_animation_data;
extern const void *sonic_floor_8_landing_animation_data;
extern const void *ray_floor_8_landing_animation_data;
extern const void *mighty_floor_8_landing_animation_data;
extern const void *sonic_stun_recover_animation_data;
extern const void *ray_stun_recover_animation_data;
extern const void *mighty_stun_recover_animation_data;
extern const void *ray_stunned_animation_data;
extern const void *blown_away_effect_animation_data;
extern const void *tumble_effect_animation_data;
extern const void *sonic_tumble_animations_data;
extern const void *ray_tumble_animations_data;
extern const void *mighty_tumble_animations_data;
extern const void *sonic_knocked_out_animations_data;
extern const void *ray_knocked_out_animations_data;
extern const void *mighty_knocked_out_animations_data;
extern const void *sonic_seesaw_launch_animation_data;
extern const void *ray_seesaw_launch_animation_data;
extern const void *mighty_seesaw_launch_animation_data;
extern const void *sonic_trapped_animation_data;
extern const void *ray_trapped_animation_data;
extern const void *mighty_trapped_animation_data;
extern const void *sonic_pit_sinking_animation_data;
extern const void *ray_pit_sinking_animation_data;
extern const void *mighty_pit_sinking_animation_data;
extern const void *pit_sinking_shadow_animation_data;
extern const void *crt_test_color_bars_data;
extern const void *attract_demo_1_inputs_data;
extern const void *attract_demo_2_inputs_data;

/* the fields that hold the address of a place of the program's data: their bytes keep the original's
   address, and these give and take the pointer (memory.ROM_ACCESSORS) */
#define game_current_restart_point(game_of) ((const struct restart_point *)rom_pointer((game_of)->current_restart_point))

static inline void game_set_current_restart_point(struct game *game_of, const void *place)
{
	game_of->current_restart_point = address_of(place);
}

#define game_demo_input(game_of) ((const struct demo_header *)rom_pointer((game_of)->demo_input))

static inline void game_set_demo_input(struct game *game_of, const void *place)
{
	game_of->demo_input = address_of(place);
}

#define game_event_0f_message_cursor(game_of) ((const struct event_0f_message *)rom_pointer((game_of)->event_0f_message_cursor))

static inline void game_set_event_0f_message_cursor(struct game *game_of, const void *place)
{
	game_of->event_0f_message_cursor = address_of(place);
}

#define game_fire_vent_cursor(game_of) ((const struct fire_vent_spawn *)rom_pointer((game_of)->fire_vent_cursor))

static inline void game_set_fire_vent_cursor(struct game *game_of, const void *place)
{
	game_of->fire_vent_cursor = address_of(place);
}

#define game_floor_block_bounds(game_of) ((const struct floor_outline_list *)rom_pointer((game_of)->floor_block_bounds))

static inline void game_set_floor_block_bounds(struct game *game_of, const void *place)
{
	game_of->floor_block_bounds = address_of(place);
}

#define game_floor_blocks(game_of) ((const void *)rom_pointer((game_of)->floor_blocks))

static inline void game_set_floor_blocks(struct game *game_of, const void *place)
{
	game_of->floor_blocks = address_of(place);
}

#define game_group_spawn_cursor(game_of) ((const struct group_spawn_record *)rom_pointer((game_of)->group_spawn_cursor))

static inline void game_set_group_spawn_cursor(struct game *game_of, const void *place)
{
	game_of->group_spawn_cursor = address_of(place);
}

#define game_group_spawn_cursor_2(game_of) ((const struct group_spawn_record *)rom_pointer((game_of)->group_spawn_cursor_2))

static inline void game_set_group_spawn_cursor_2(struct game *game_of, const void *place)
{
	game_of->group_spawn_cursor_2 = address_of(place);
}

#define game_handler_spawn_cursor(game_of) ((const struct handler_spawn_record *)rom_pointer((game_of)->handler_spawn_cursor))

static inline void game_set_handler_spawn_cursor(struct game *game_of, const void *place)
{
	game_of->handler_spawn_cursor = address_of(place);
}

#define game_player_handler_list(game_of) ((const void *)rom_pointer((game_of)->player_handler_list))

static inline void game_set_player_handler_list(struct game *game_of, const void *place)
{
	game_of->player_handler_list = address_of(place);
}

#define game_ring_spawn_cursor(game_of) ((const struct ring_row *)rom_pointer((game_of)->ring_spawn_cursor))

static inline void game_set_ring_spawn_cursor(struct game *game_of, const void *place)
{
	game_of->ring_spawn_cursor = address_of(place);
}

#define game_roller_part_frame_cursor(game_of) ((const uint8_t *)rom_pointer((game_of)->roller_part_frame_cursor))

static inline void game_set_roller_part_frame_cursor(struct game *game_of, const void *place)
{
	game_of->roller_part_frame_cursor = address_of(place);
}

#define game_scroll_drift_block(game_of) ((const struct floor_block *)rom_pointer((game_of)->scroll_drift_block))

static inline void game_set_scroll_drift_block(struct game *game_of, const void *place)
{
	game_of->scroll_drift_block = address_of(place);
}

#define game_scroll_mode_script(game_of) ((const struct scroll_mode_step *)rom_pointer((game_of)->scroll_mode_script))

static inline void game_set_scroll_mode_script(struct game *game_of, const void *place)
{
	game_of->scroll_mode_script = address_of(place);
}

#define game_section_end_list(game_of) ((const uint16_t *)rom_pointer((game_of)->section_end_list))

static inline void game_set_section_end_list(struct game *game_of, const void *place)
{
	game_of->section_end_list = address_of(place);
}

#define game_section_limit_x_list(game_of) ((const int16_t *)rom_pointer((game_of)->section_limit_x_list))

static inline void game_set_section_limit_x_list(struct game *game_of, const void *place)
{
	game_of->section_limit_x_list = address_of(place);
}

#define game_section_limit_y_list(game_of) ((const int16_t *)rom_pointer((game_of)->section_limit_y_list))

static inline void game_set_section_limit_y_list(struct game *game_of, const void *place)
{
	game_of->section_limit_y_list = address_of(place);
}

#define game_stage_06_lightning_cursor(game_of) ((const struct stage_06_lightning_strike *)rom_pointer((game_of)->stage_06_lightning_cursor))

static inline void game_set_stage_06_lightning_cursor(struct game *game_of, const void *place)
{
	game_of->stage_06_lightning_cursor = address_of(place);
}

#define game_stage_event_cursor(game_of) ((const struct stage_event *)rom_pointer((game_of)->stage_event_cursor))

static inline void game_set_stage_event_cursor(struct game *game_of, const void *place)
{
	game_of->stage_event_cursor = address_of(place);
}

#define game_test_cursor_positions(game_of) ((const struct text_cell_position *)rom_pointer((game_of)->test_cursor_positions))

static inline void game_set_test_cursor_positions(struct game *game_of, const void *place)
{
	game_of->test_cursor_positions = address_of(place);
}

#define game_wall_spawn_cursor(game_of) ((const struct wall_spawn *)rom_pointer((game_of)->wall_spawn_cursor))

static inline void game_set_wall_spawn_cursor(struct game *game_of, const void *place)
{
	game_of->wall_spawn_cursor = address_of(place);
}

#define object_animate_ending_body_frames(object_of) ((const uint16_t *)rom_pointer((object_of)->animate_ending.body_frames))

static inline void object_set_animate_ending_body_frames(struct object *object_of, const void *place)
{
	object_of->animate_ending.body_frames = address_of(place);
}

#define object_animate_hud_anim(object_of) ((const struct hud_step_list *)rom_pointer((object_of)->animate_hud.anim))

static inline void object_set_animate_hud_anim(struct object *object_of, const void *place)
{
	object_of->animate_hud.anim = address_of(place);
}

#define object_animation(object_of) ((const struct frame_animation *)rom_pointer((object_of)->animation))

static inline void object_set_animation(struct object *object_of, const void *place)
{
	object_of->animation = address_of(place);
}

#define object_bridge_fire_path(object_of) ((const struct bridge_fire_script_entry *)rom_pointer((object_of)->bridge_fire.path))

static inline void object_set_bridge_fire_path(struct object *object_of, const void *place)
{
	object_of->bridge_fire.path = address_of(place);
}

#define object_burning_boulder_path(object_of) ((const struct chase_step_with_limit *)rom_pointer((object_of)->burning_boulder.path))

static inline void object_set_burning_boulder_path(struct object *object_of, const void *place)
{
	object_of->burning_boulder.path = address_of(place);
}

#define object_check_player_palette_list(object_of) ((const struct player_palette_list *)rom_pointer((object_of)->check_player.palette_list))

static inline void object_set_check_player_palette_list(struct object *object_of, const void *place)
{
	object_of->check_player.palette_list = address_of(place);
}

#define object_door_wall_fragment(object_of) ((const struct door_fragment *)rom_pointer((object_of)->door_wall.fragment))

static inline void object_set_door_wall_fragment(struct object *object_of, const void *place)
{
	object_of->door_wall.fragment = address_of(place);
}

#define object_drop_icicle_row_path(object_of) ((const struct icicle_dropper_step *)rom_pointer((object_of)->drop_icicle_row.path))

static inline void object_set_drop_icicle_row_path(struct object *object_of, const void *place)
{
	object_of->drop_icicle_row.path = address_of(place);
}

#define object_ending_eggman_fly_in_path(object_of) ((const struct screen_point *)rom_pointer((object_of)->ending_eggman_fly_in.path))

static inline void object_set_ending_eggman_fly_in_path(struct object *object_of, const void *place)
{
	object_of->ending_eggman_fly_in.path = address_of(place);
}

#define object_fire_front_path(object_of) ((const struct chase_step_with_limit *)rom_pointer((object_of)->fire_front.path))

static inline void object_set_fire_front_path(struct object *object_of, const void *place)
{
	object_of->fire_front.path = address_of(place);
}

#define object_fireball_emitter_shot(object_of) ((const struct fireball_shot *)rom_pointer((object_of)->fireball_emitter.shot))

static inline void object_set_fireball_emitter_shot(struct object *object_of, const void *place)
{
	object_of->fireball_emitter.shot = address_of(place);
}

#define object_flash_hurt_palette_palette_list(object_of) ((const struct player_palette_list *)rom_pointer((object_of)->flash_hurt_palette.palette_list))

static inline void object_set_flash_hurt_palette_palette_list(struct object *object_of, const void *place)
{
	object_of->flash_hurt_palette.palette_list = address_of(place);
}

#define object_floor_z(object_of) ((const void *)rom_pointer((object_of)->floor_z))

static inline void object_set_floor_z(struct object *object_of, const void *place)
{
	object_of->floor_z = address_of(place);
}

#define object_follow_player_path_palette_list(object_of) ((const struct player_palette_list *)rom_pointer((object_of)->follow_player_path.palette_list))

static inline void object_set_follow_player_path_palette_list(struct object *object_of, const void *place)
{
	object_of->follow_player_path.palette_list = address_of(place);
}

#define object_geyser_front_path(object_of) ((const struct chase_step_with_limit *)rom_pointer((object_of)->geyser_front.path))

static inline void object_set_geyser_front_path(struct object *object_of, const void *place)
{
	object_of->geyser_front.path = address_of(place);
}

#define object_geyser_front_row_pattern(object_of) ((const uint8_t *)rom_pointer((object_of)->geyser_front.row_pattern))

static inline void object_set_geyser_front_row_pattern(struct object *object_of, const void *place)
{
	object_of->geyser_front.row_pattern = address_of(place);
}

#define object_geyser_line_path(object_of) ((const struct geyser_line_step *)rom_pointer((object_of)->geyser_line.path))

static inline void object_set_geyser_line_path(struct object *object_of, const void *place)
{
	object_of->geyser_line.path = address_of(place);
}

#define object_group_leader_move_path(object_of) ((const struct chase_step_at_scroll *)rom_pointer((object_of)->group_leader_move.path))

static inline void object_set_group_leader_move_path(struct object *object_of, const void *place)
{
	object_of->group_leader_move.path = address_of(place);
}

#define object_group_slot_trigger_next_trigger(object_of) ((const struct group_slot_trigger_record *)rom_pointer((object_of)->group_slot_trigger.next_trigger))

static inline void object_set_group_slot_trigger_next_trigger(struct object *object_of, const void *place)
{
	object_of->group_slot_trigger.next_trigger = address_of(place);
}

#define object_how_to_play_button_hand_next_press(object_of) ((const struct how_to_play_button_press *)rom_pointer((object_of)->how_to_play_button_hand.next_press))

static inline void object_set_how_to_play_button_hand_next_press(struct object *object_of, const void *place)
{
	object_of->how_to_play_button_hand.next_press = address_of(place);
}

#define object_icicle_dropper_path(object_of) ((const struct icicle_dropper_step *)rom_pointer((object_of)->icicle_dropper.path))

static inline void object_set_icicle_dropper_path(struct object *object_of, const void *place)
{
	object_of->icicle_dropper.path = address_of(place);
}

#define object_lava_flow_path(object_of) ((const struct chase_step_with_limit *)rom_pointer((object_of)->lava_flow.path))

static inline void object_set_lava_flow_path(struct object *object_of, const void *place)
{
	object_of->lava_flow.path = address_of(place);
}

#define object_lava_rock_palette_list(object_of) ((const void *)rom_pointer((object_of)->lava_rock.palette_list))

static inline void object_set_lava_rock_palette_list(struct object *object_of, const void *place)
{
	object_of->lava_rock.palette_list = address_of(place);
}

#define object_machine_fire_path(object_of) ((const struct machine_fire_script_step *)rom_pointer((object_of)->machine_fire.path))

static inline void object_set_machine_fire_path(struct object *object_of, const void *place)
{
	object_of->machine_fire.path = address_of(place);
}

#define object_map_eggman_gesture_list(object_of) ((const int8_t *)rom_pointer((object_of)->map_eggman.gesture_list))

static inline void object_set_map_eggman_gesture_list(struct object *object_of, const void *place)
{
	object_of->map_eggman.gesture_list = address_of(place);
}

#define object_part_list(object_of) ((const void *)rom_pointer(program_halves32(&(object_of)->part_list)))

static inline void object_set_part_list(struct object *object_of, const void *place)
{
	set_halves32(&object_of->part_list, address_of(place));
}

#define object_player_object_climb_palette_list(object_of) ((const struct player_palette_list *)rom_pointer((object_of)->player_object_climb.palette_list))

static inline void object_set_player_object_climb_palette_list(struct object *object_of, const void *place)
{
	object_of->player_object_climb.palette_list = address_of(place);
}

#define object_player_view_palette_list(object_of) ((const struct player_palette_list *)rom_pointer((object_of)->player_view.palette_list))

static inline void object_set_player_view_palette_list(struct object *object_of, const void *place)
{
	object_of->player_view.palette_list = address_of(place);
}

#define object_propeller_machine_path(object_of) ((const struct chase_step_with_limit *)rom_pointer((object_of)->propeller_machine.path))

static inline void object_set_propeller_machine_path(struct object *object_of, const void *place)
{
	object_of->propeller_machine.path = address_of(place);
}

#define object_quicksand_palette_list(object_of) ((const void *)rom_pointer((object_of)->quicksand.palette_list))

static inline void object_set_quicksand_palette_list(struct object *object_of, const void *place)
{
	object_of->quicksand.palette_list = address_of(place);
}

#define object_ram_target_damage_script(object_of) ((const struct ram_target_damage_step *)rom_pointer((object_of)->ram_target.damage_script))

static inline void object_set_ram_target_damage_script(struct object *object_of, const void *place)
{
	object_of->ram_target.damage_script = address_of(place);
}

#define object_rising_saw_path(object_of) ((const struct chase_step_with_limit *)rom_pointer((object_of)->rising_saw.path))

static inline void object_set_rising_saw_path(struct object *object_of, const void *place)
{
	object_of->rising_saw.path = address_of(place);
}

#define object_river_raft_spawner_entry(object_of) ((const struct river_raft_entry *)rom_pointer((object_of)->river_raft_spawner.entry))

static inline void object_set_river_raft_spawner_entry(struct object *object_of, const void *place)
{
	object_of->river_raft_spawner.entry = address_of(place);
}

#define object_sand_block_leader_path(object_of) ((const struct chase_step_at_scroll *)rom_pointer((object_of)->sand_block_leader.path))

static inline void object_set_sand_block_leader_path(struct object *object_of, const void *place)
{
	object_of->sand_block_leader.path = address_of(place);
}

#define object_scenery_sprite_palette_list(object_of) ((const void *)rom_pointer((object_of)->scenery_sprite.palette_list))

static inline void object_set_scenery_sprite_palette_list(struct object *object_of, const void *place)
{
	object_of->scenery_sprite.palette_list = address_of(place);
}

#define object_spawn_listed_geyser_next_listed_geyser(object_of) ((const struct listed_geyser *)rom_pointer(program_halves32(&(object_of)->spawn_listed_geyser.next_listed_geyser)))

static inline void object_set_spawn_listed_geyser_next_listed_geyser(struct object *object_of, const void *place)
{
	set_halves32(&object_of->spawn_listed_geyser.next_listed_geyser, address_of(place));
}

#define object_speed_x(object_of) ((const void *)rom_pointer((object_of)->speed_x))

static inline void object_set_speed_x(struct object *object_of, const void *place)
{
	object_of->speed_x = address_of(place);
}

#define object_spiked_roller_path(object_of) ((const struct spiked_roller_chase_step *)rom_pointer((object_of)->spiked_roller.path))

static inline void object_set_spiked_roller_path(struct object *object_of, const void *place)
{
	object_of->spiked_roller.path = address_of(place);
}

#define object_tornado_path(object_of) ((const struct tornado_path_step *)rom_pointer((object_of)->tornado.path))

static inline void object_set_tornado_path(struct object *object_of, const void *place)
{
	object_of->tornado.path = address_of(place);
}

#define object_update_ring_tally_panel_result_frames(object_of) ((const struct ring_tally_result_faces *)rom_pointer((object_of)->update_ring_tally_panel.result_frames))

static inline void object_set_update_ring_tally_panel_result_frames(struct object *object_of, const void *place)
{
	object_of->update_ring_tally_panel.result_frames = address_of(place);
}

#define object_waterfall_path(object_of) ((const struct chase_step_at_scroll *)rom_pointer((object_of)->waterfall.path))

static inline void object_set_waterfall_path(struct object *object_of, const void *place)
{
	object_of->waterfall.path = address_of(place);
}

#define object_x(object_of) ((const void *)rom_pointer((object_of)->x))

static inline void object_set_x(struct object *object_of, const void *place)
{
	object_of->x = address_of(place);
}

#define object_y(object_of) ((const void *)rom_pointer((object_of)->y))

static inline void object_set_y(struct object *object_of, const void *place)
{
	object_of->y = address_of(place);
}

#define object_z(object_of) ((const void *)rom_pointer((object_of)->z))

static inline void object_set_z(struct object *object_of, const void *place)
{
	object_of->z = address_of(place);
}

#define player_path_pointer(player_of) ((const struct player_path_step *)rom_pointer((player_of)->path_pointer))

static inline void player_set_path_pointer(struct player *player_of, const void *place)
{
	player_of->path_pointer = address_of(place);
}

/* the links between records: a halfword that holds where an object is, in its holder's page (FFFF: none) */
#define OBJECT_NONE 0xFFFFu

/* a link is an object's place in the work RAM, its low 16 bits */
static inline struct object *object_from_link(uint16_t link)
{
	return OBJECT(WORK_RAM | link);
}

static inline uint16_t link_of_object(const struct object *object)
{
	return (uint16_t)address_of(object);
}

static inline void game_set_biting_head(const struct object *other)
{
	game->biting_head = link_of_object(other);
}

static inline struct object *game_chaser_object(void)
{
	return object_from_link(game->chaser_object);
}

static inline void game_set_chaser_object(const struct object *other)
{
	game->chaser_object = link_of_object(other);
}

static inline void game_set_current_icicle_dropper(const struct object *other)
{
	game->current_icicle_dropper = link_of_object(other);
}

static inline struct object *game_deleted_child(void)
{
	return object_from_link(game->deleted_child);
}

static inline struct object *game_escape_tens_digit(void)
{
	return object_from_link(game->escape_tens_digit);
}

static inline struct object *game_escape_units_digit(void)
{
	return object_from_link(game->escape_units_digit);
}

static inline void game_set_first_object_link(const struct object *other)
{
	game->first_object_link = link_of_object(other);
}

static inline struct object *game_group_leader_1(void)
{
	return object_from_link(game->group_leader_1);
}

static inline struct object *game_hitter_list(void)
{
	return object_from_link(game->hitter_list);
}

static inline void game_set_hitter_list(const struct object *other)
{
	game->hitter_list = link_of_object(other);
}

static inline void game_set_last_object_link(const struct object *other)
{
	game->last_object_link = link_of_object(other);
}

static inline struct object *game_lead_burning_boulder(void)
{
	return object_from_link(game->lead_burning_boulder);
}

static inline void game_set_lead_burning_boulder(const struct object *other)
{
	game->lead_burning_boulder = link_of_object(other);
}

static inline struct object *game_moving_floor_object(void)
{
	return object_from_link(game->moving_floor_object);
}

static inline struct object *game_opening_machine_object(void)
{
	return object_from_link(game->opening_machine_object);
}

static inline void game_set_opening_machine_object(const struct object *other)
{
	game->opening_machine_object = link_of_object(other);
}

static inline void game_set_platform_list(const struct object *other)
{
	game->platform_list = link_of_object(other);
}

static inline struct object *game_propped_board_object(void)
{
	return object_from_link(game->propped_board_object);
}

static inline void game_set_propped_board_object(const struct object *other)
{
	game->propped_board_object = link_of_object(other);
}

static inline void game_set_rider_list(const struct object *other)
{
	game->rider_list = link_of_object(other);
}

static inline struct object *game_rising_fire_object(void)
{
	return object_from_link(game->rising_fire_object);
}

static inline void game_set_rising_fire_object(const struct object *other)
{
	game->rising_fire_object = link_of_object(other);
}

static inline struct object *game_scene_object(void)
{
	return object_from_link(game->scene_object);
}

static inline void game_set_scene_object(const struct object *other)
{
	game->scene_object = link_of_object(other);
}

static inline struct object *game_screen_sprite_block(void)
{
	return object_from_link(game->screen_sprite_block);
}

static inline void game_set_screen_sprite_block(const struct object *other)
{
	game->screen_sprite_block = link_of_object(other);
}

static inline struct object *game_spiked_press_object(void)
{
	return object_from_link(game->spiked_press_object);
}

static inline void game_set_spiked_press_object(const struct object *other)
{
	game->spiked_press_object = link_of_object(other);
}

static inline struct object *game_stage_00_geyser(void)
{
	return object_from_link(game->stage_00_geyser);
}

static inline void game_set_stage_00_geyser(const struct object *other)
{
	game->stage_00_geyser = link_of_object(other);
}

static inline struct object *game_stage_00_platform(void)
{
	return object_from_link(game->stage_00_platform);
}

static inline void game_set_stage_00_platform(const struct object *other)
{
	game->stage_00_platform = link_of_object(other);
}

static inline void game_set_touchable_list(const struct object *other)
{
	game->touchable_list = link_of_object(other);
}

static inline struct object *game_wall_list(void)
{
	return object_from_link(game->wall_list);
}

static inline void game_set_wall_list(const struct object *other)
{
	game->wall_list = link_of_object(other);
}

static inline struct object *game_zone_list(void)
{
	return object_from_link(game->zone_list);
}

static inline void game_set_zone_list(const struct object *other)
{
	game->zone_list = link_of_object(other);
}

static inline void object_set_anchor_x(struct object *object, const struct object *other)
{
	object->anchor_x = link_of_object(other);
}

static inline struct object *object_burning_boulder_flame_boulder(const struct object *object)
{
	return object_from_link(object->burning_boulder_flame.boulder);
}

static inline void object_set_burning_boulder_flame_boulder(struct object *object, const struct object *other)
{
	object->burning_boulder_flame.boulder = link_of_object(other);
}

static inline struct object *object_child(const struct object *object)
{
	return object_from_link(object->child);
}

static inline void object_set_child(struct object *object, const struct object *other)
{
	object->child = link_of_object(other);
}

static inline struct object *object_clipped_copy_sprite_copy_object(const struct object *object)
{
	return object_from_link(object->clipped_copy_sprite.copy_object);
}

static inline void object_set_clipped_copy_sprite_copy_object(struct object *object, const struct object *other)
{
	object->clipped_copy_sprite.copy_object = link_of_object(other);
}

static inline struct object *object_collapsing_bridge_plank_previous_plank(const struct object *object)
{
	return object_from_link(object->collapsing_bridge_plank.previous_plank);
}

static inline struct object *object_draw_next(const struct object *object)
{
	return object_from_link(object->draw_next);
}

static inline void object_set_draw_next(struct object *object, const struct object *other)
{
	object->draw_next = link_of_object(other);
}

static inline void object_set_handle_rod_handle_rod(struct object *object, const struct object *other)
{
	object->handle_rod_handle.rod = link_of_object(other);
}

static inline struct object *object_hit_list_next(const struct object *object)
{
	return object_from_link(object->hit_list_next);
}

static inline struct object *object_next(const struct object *object)
{
	return object_from_link(object->next);
}

static inline void object_set_next(struct object *object, const struct object *other)
{
	object->next = link_of_object(other);
}

static inline struct object *object_parent(const struct object *object)
{
	return object_from_link(object->parent);
}

static inline void object_set_parent(struct object *object, const struct object *other)
{
	object->parent = link_of_object(other);
}

static inline struct object *object_platform(const struct object *object)
{
	return object_from_link(object->platform);
}

static inline void object_set_platform(struct object *object, const struct object *other)
{
	object->platform = link_of_object(other);
}

static inline struct object *object_platform_list_next(const struct object *object)
{
	return object_from_link(object->platform_list_next);
}

static inline struct object *object_previous(const struct object *object)
{
	return object_from_link(object->previous);
}

static inline void object_set_previous(struct object *object, const struct object *other)
{
	object->previous = link_of_object(other);
}

static inline struct object *object_rimmed_sinkhole_edge_zone(const struct object *object)
{
	return object_from_link(object->rimmed_sinkhole.edge_zone);
}

static inline void object_set_rimmed_sinkhole_edge_zone(struct object *object, const struct object *other)
{
	object->rimmed_sinkhole.edge_zone = link_of_object(other);
}

static inline struct object *object_sand_block_face_object(const struct object *object)
{
	return object_from_link(object->sand_block.face_object);
}

static inline void object_set_sand_block_face_object(struct object *object, const struct object *other)
{
	object->sand_block.face_object = link_of_object(other);
}

static inline struct object *object_spiked_roller_leader(const struct object *object)
{
	return object_from_link(object->spiked_roller.leader);
}

static inline void object_set_spiked_roller_leader(struct object *object, const struct object *other)
{
	object->spiked_roller.leader = link_of_object(other);
}

static inline struct object *object_sprite_frame(const struct object *object)
{
	return object_from_link(object->sprite_frame);
}

static inline struct object *object_touched_by(const struct object *object)
{
	return object_from_link(object->touched_by);
}

static inline void object_set_touched_by(struct object *object, const struct object *other)
{
	object->touched_by = link_of_object(other);
}

static inline struct object *object_vine_bar_vine(const struct object *object)
{
	return object_from_link(object->vine_bar.vine);
}

static inline void object_set_vine_bar_vine(struct object *object, const struct object *other)
{
	object->vine_bar.vine = link_of_object(other);
}

static inline struct object *object_wall(const struct object *object)
{
	return object_from_link(object->wall);
}

static inline void object_set_wall(struct object *object, const struct object *other)
{
	object->wall = link_of_object(other);
}

static inline struct object *player_edge_object(const struct player *player)
{
	return object_from_link(player->edge_object);
}

static inline struct object *player_holder(const struct player *player)
{
	return object_from_link(player->holder);
}

static inline struct object *player_hud_gauge(const struct player *player)
{
	return object_from_link(player->hud_gauge);
}

static inline struct object *player_hud_portrait(const struct player *player)
{
	return object_from_link(player->hud_portrait);
}

static inline struct object *player_hud_ring_effect(const struct player *player)
{
	return object_from_link(player->hud_ring_effect);
}

static inline void player_set_last_damaged(struct player *player, const struct object *other)
{
	player->last_damaged = link_of_object(other);
}

static inline void player_set_last_hazard(struct player *player, const struct object *other)
{
	player->last_hazard = link_of_object(other);
}

static inline struct object *player_linked_object(const struct player *player)
{
	return object_from_link(player->object);
}

static inline void player_set_linked_object(struct player *player, const struct object *other)
{
	player->object = link_of_object(other);
}

static inline struct object *player_ridden_object(const struct player *player)
{
	return object_from_link(player->ridden_object);
}

static inline void player_set_ridden_object(struct player *player, const struct object *other)
{
	player->ridden_object = link_of_object(other);
}

/* the same record, read as a player */
static inline struct player *object_as_player(struct object *object)
{
	return (struct player *)(void *)object;
}

/* the same record, read as a object */
static inline struct object *player_as_object(struct player *player)
{
	return (struct object *)(void *)player;
}

/* pointer_to() for a number that may be no address: a register a call left as it was. NULL where pointer_to()
   would stop the program. */
static inline void *pointer_if_any(uint32_t address)
{
	const uint32_t area = (address >> 20) & 0xfu;

	if (area < 0x5u || area == 0x7u || area == 0xfu)
		return pointer_to(address);
	return NULL;
}

#endif
