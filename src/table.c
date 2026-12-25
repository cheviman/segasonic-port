/**
 *    Name:        table.c
 *    Description: the variables the whole program shares, the functions the state names by number, and the game's first function
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* the game's state */
static struct game state;
struct game *game = &state;

int16_t stale_depth;
struct player *current_player;
const struct object *reflection_owner;
struct object *current_object;
struct object *first_object;
struct object *object_cursor;
struct object *last_object;

/* spawn_objects_by_handler as a handler, dropping what it returns. */
void call_spawn_objects_by_handler(void)
{
	spawn_objects_by_handler();
}

/* delete_object_and_children as a handler, dropping what it returns. */
void call_delete_object_and_children(void)
{
	delete_object_and_children();
}

/* the functions the program's data names: a place of the data that holds one has its row here (0 is none), which the
   loader finds by the name */
const game_function game_functions[] =
{
	{ NULL, NULL },
	{ "player_1_start", player_1_start },
	{ "player_2_start", player_2_start },
	{ "player_3_start", player_3_start },
	{ "player_start_stage", player_start_stage },
	{ "scene_object_start", scene_object_start },
	{ "shadow_1_start", shadow_1_start },
	{ "shadow_2_start", shadow_2_start },
	{ "shadow_3_start", shadow_3_start },
	{ "vine_init", vine_init },
	{ "vine_scroll_stop_init", vine_scroll_stop_init },
	{ "spike_panel_init", spike_panel_init },
	{ "electric_pole_init", electric_pole_init },
	{ "metal_wall_init", metal_wall_init },
	{ "flame_machine_init", flame_machine_init },
	{ "flame_machine_scroll_stop_wait", flame_machine_scroll_stop_wait },
	{ "unused_object_idle", unused_object_idle },
	{ "treadmill_init", treadmill_init },
	{ "flame_jet_init", flame_jet_init },
	{ "push_crate_init", push_crate_init },
	{ "sign_start_from_type", sign_start_from_type },
	{ "handle_rod_init", handle_rod_init },
	{ "spear_trap_init_facing_plus_x", spear_trap_init_facing_plus_x },
	{ "spear_trap_init_facing_minus_x", spear_trap_init_facing_minus_x },
	{ "ice_launcher_init", ice_launcher_init },
	{ "inert_object_update", inert_object_update },
	{ "padded_wall_init", padded_wall_init },
	{ "cactus_init", cactus_init },
	{ "centipede_init", centipede_init },
	{ "crawler_init", crawler_init },
	{ "object_type_4_idle", object_type_4_idle },
	{ "wall_piece_init", wall_piece_init },
	{ "shaking_block_init", shaking_block_init },
	{ "sand_rock_init", sand_rock_init },
	{ "snow_mound_init", snow_mound_init },
	{ "rock_wall_init", rock_wall_init },
	{ "eggman_teleport_init", eggman_teleport_init },
	{ "sand_arch_init", sand_arch_init },
	{ "fence_post_init", fence_post_init },
	{ "bubble_column_init", bubble_column_init },
	{ "mine_init", mine_init },
	{ "eggman_scene_init", eggman_scene_init },
	{ "sliding_door_init", sliding_door_init },
	{ "lid_trap_init", lid_trap_init },
	{ "turtle_init", turtle_init },
	{ "eel_init", eel_init },
	{ "breakable_panel_init", breakable_panel_init },
	{ "white_puff_init", white_puff_init },
	{ "checker_pad_init", checker_pad_init },
	{ "static_triangle_init", static_triangle_init },
	{ "railing_init", railing_init },
	{ "spike_gate_init", spike_gate_init },
	{ "eel_den_init", eel_den_init },
	{ "stepped_wall_init", stepped_wall_init },
	{ "ring_spin", ring_spin },
	{ "still_ring_wait", still_ring_wait },
	{ "carried_ring_wait", carried_ring_wait },
	{ "stage_03_floor_block_start", stage_03_floor_block_start },
	{ "spiked_roller_start", spiked_roller_start },
	{ "catapult_x_start", catapult_x_start },
	{ "catapult_y_start", catapult_y_start },
	{ "catapult_update", catapult_update },
	{ "catapult_base_update", catapult_base_update },
	{ "goal_unlocker_start", goal_unlocker_start },
	{ "arrow_board_start", arrow_board_start },
	{ "pebble_start", pebble_start },
	{ "propped_board_start", propped_board_start },
	{ "boulder_start", boulder_start },
	{ "door_wall_start", door_wall_start },
	{ "fireball_emitter_start", fireball_emitter_start },
	{ "boulder_back_zone_update", boulder_back_zone_update },
	{ "chaser_back_zone_update", chaser_back_zone_update },
	{ "machine_start", machine_start },
	{ "flame_start", flame_start },
	{ "rising_flame_update", rising_flame_update },
	{ "how_to_play_button_hand_start", how_to_play_button_hand_start },
	{ "how_to_play_trackball_hand_start", how_to_play_trackball_hand_start },
	{ "how_to_play_panel_start", how_to_play_panel_start },
	{ "opening_ground_start", opening_ground_start },
	{ "opening_machine_start", opening_machine_start },
	{ "player_pacer_start", player_pacer_start },
	{ "exit_door_start", exit_door_start },
	{ "stage_05_floor_patch_start", stage_05_floor_patch_start },
	{ "bubble_start", bubble_start },
	{ "spiked_press_start", spiked_press_start },
	{ "cage_start", cage_start },
	{ "sign_start", sign_start },
	{ "sign_show_unless_you_failed", sign_show_unless_you_failed },
	{ "sign_show_while_player_busy", sign_show_while_player_busy },
	{ "sign_show_until_goal_unlocked", sign_show_until_goal_unlocked },
	{ "sign_show_while_parent_still", sign_show_while_parent_still },
	{ "sign_show_until_gate_closed", sign_show_until_gate_closed },
	{ "sign_show_until_cage_bar_hit", sign_show_until_cage_bar_hit },
	{ "sign_show_unless_stage_0", sign_show_unless_stage_0 },
	{ "sign_show", sign_show },
	{ "sign_follow_parent", sign_follow_parent },
	{ "sign_follow_player", sign_follow_player },
	{ "eggman_speech_start", eggman_speech_start },
	{ "scenery_sprite_start", scenery_sprite_start },
	{ "scenery_sprite_draw_until_you_failed", scenery_sprite_draw_until_you_failed },
	{ "scenery_sprite_draw", scenery_sprite_draw },
	{ "scenery_sprite_draw_until_offscreen", scenery_sprite_draw_until_offscreen },
	{ "scenery_sprite_draw_wide_margin", scenery_sprite_draw_wide_margin },
	{ "scenery_sprite_cycle_palette_start", scenery_sprite_cycle_palette_start },
	{ "fire_vent_spawner_start", fire_vent_spawner_start },
	{ "group_leader_hold_start", group_leader_hold_start },
	{ "collapsing_bridge_plank_update", collapsing_bridge_plank_update },
	{ "burning_boulder_start", burning_boulder_start },
	{ "ember_emitter_start", ember_emitter_start },
	{ "scene_carrier_start", scene_carrier_start },
	{ "seesaw_start", seesaw_start },
	{ "metal_platform_base_start", metal_platform_base_start },
	{ "metal_platform_start", metal_platform_start },
	{ "fire_trench_start", fire_trench_start },
	{ "bridge_fire_start", bridge_fire_start },
	{ "lava_flow_start", lava_flow_start },
	{ "ice_block_row_start", ice_block_row_start },
	{ "ice_platform_piece_update", ice_platform_piece_update },
	{ "ice_floor_start", ice_floor_start },
	{ "icicle_dropper_start", icicle_dropper_start },
	{ "tornado_start", tornado_start },
	{ "quicksand_start", quicksand_start },
	{ "sinkhole_start", sinkhole_start },
	{ "sand_patch_start", sand_patch_start },
	{ "rimmed_sinkhole_start", rimmed_sinkhole_start },
	{ "sand_block_update", sand_block_update },
	{ "brick_wall_init", brick_wall_init },
	{ "biting_head_init", biting_head_init },
	{ "fire_front_init", fire_front_init },
	{ "falling_grate_update", falling_grate_update },
	{ "rising_saw_init", rising_saw_init },
	{ "grate_steps_init", grate_steps_init },
	{ "build_saw_shaft_base", build_saw_shaft_base },
	{ "river_raft_spawner_init", river_raft_spawner_init },
	{ "geyser_front_init", geyser_front_init },
	{ "river_water_update", river_water_update },
	{ "stone_block_init", stone_block_init },
	{ "propeller_machine_init", propeller_machine_init },
	{ "barred_gate_init", barred_gate_init },
	{ "scene_anchor_init", scene_anchor_init },
	{ "railing_spawner_init", railing_spawner_init },
	{ "crumbling_floor_update", crumbling_floor_update },
	{ "lava_rock_update", lava_rock_update },
	{ "rope_bridge_plank_update", rope_bridge_plank_update },
	{ "stage_00_platform_start", stage_00_platform_start },
};

const size_t game_function_count = sizeof game_functions / sizeof game_functions[0];

/* timed_spawns: the function each record's offset leads to */
const handler_function timed_spawns_handlers[6] =
{
	title_clouds_1_drift,
	title_clouds_3_drift,
	title_clouds_2_drift,
	title_flying_craft_move,
	title_clouds_3_drift,
	title_clouds_2_drift,
};

/* timed_spawns_2: the function each record's offset leads to */
const handler_function timed_spawns_2_handlers[22] =
{
	ending_debris_1_fly,
	ending_debris_2_fly,
	ending_tower_blast_2,
	ending_horizon_blast_7,
	ending_debris_3_fly,
	ending_tower_blast_3,
	ending_horizon_blast_2,
	ending_horizon_blast_8,
	ending_tower_blast_1,
	ending_tower_blast_2,
	ending_tower_blast_3,
	ending_horizon_blast_1,
	ending_horizon_blast_4,
	ending_horizon_blast_7,
	ending_horizon_blast_8,
	ending_horizon_blast_2,
	ending_horizon_blast_3,
	ending_horizon_blast_5,
	ending_horizon_blast_6,
	ending_horizon_blast_9,
	ending_big_explosion,
	ending_flash_to_white,
};

/* timed_spawns_3: the function each record's offset leads to */
const handler_function timed_spawns_3_handlers[9] =
{
	ending_portrait_show,
	ending_name_plate_show,
	ending_credits_team_logo_scroll,
	ending_credits_director_scroll,
	ending_credits_program_scroll,
	ending_credits_design_scroll,
	ending_credits_sound_scroll,
	ending_credits_voice_actor_scroll,
	ending_credits_special_thanks_scroll,
};

const void *attract_sequence_data;
const void *mixer_defaults_data;
const void *mixer_default_ground_layer_data;
const void *mixer_default_far_layer_data;
const struct object_start_list *player_objects_data;
const struct object_start_list *player_restart_objects_data;
const uint8_t *bridge_sag_curve_data;
const void *stage_events_data;
const void *stage_link_points_data;
const uint8_t *stage_select_mode_text_data;
const uint8_t *stage_number_text_data;
const uint8_t *continue_text_data;
const struct string_record *game_over_string_data;
const struct string_record *you_failed_string_data;
const void *stage_order_data;
const void *stage_select_cleared_values_data;
const void *stage_start_sounds_data;
const void *stage_layer_blending_data;
const void *stage_name_banners_data;
const void *cleared_banner_x_data;
const void *cleared_banner_y_data;
const struct frame_animation *cleared_banner_animation_data;
const struct frame_animation *banner_letter_animation_data;
const struct frame_animation *banner_sparkle_animation_data;
const void *slow_floor_run_steps_data;
const struct frame_animation *player_effect_animation_data;
const struct frame_animation *floor_8_idle_animation_sonic_data;
const struct frame_animation *floor_8_escape_animation_sonic_data;
const struct frame_animation *floor_8_idle_animation_ray_data;
const struct frame_animation *floor_8_escape_animation_ray_data;
const struct frame_animation *floor_8_idle_animation_mighty_data;
const struct frame_animation *floor_8_escape_animation_mighty_data;
const struct frame_animation *flail_animation_sonic_data;
const struct frame_animation *flail_animation_ray_data;
const struct frame_animation *flail_animation_mighty_data;
const struct frame_animation *object_climb_animation_sonic_data;
const struct frame_animation *object_climb_animation_ray_2_data;
const struct frame_animation *object_climb_animation_ray_data;
const struct frame_animation *object_climb_animation_mighty_data;
const void *hud_name_positions_3p_data;
const void *hud_name_positions_2p_data;
const uint8_t *hud_mighty_name_text_data;
const struct hud_step_list *hud_gauge_ring_palettes_data;
const struct hud_step_list *hud_gauge_hit_palettes_data;
const struct hud_step_list *hud_gauge_low_health_palettes_data;
const struct hud_step_list *hud_portrait_hurt_palettes_sonic_data;
const struct hud_step_list *hud_portrait_hurt_palettes_ray_data;
const struct hud_step_list *hud_portrait_hurt_palettes_mighty_data;
const struct hud_step_list *hud_portrait_low_health_palettes_sonic_data;
const struct hud_step_list *hud_portrait_low_health_palettes_ray_data;
const struct hud_step_list *hud_portrait_low_health_palettes_mighty_data;
const uint8_t *hud_no_continue_text_data;
const void *sink_depth_limits_data;
const struct frame_animation *climb_zone_effect_animation_data;
const struct frame_animation *intro_marker_animation_data;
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
const void *mine_bubble_frames_middle_data;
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
const void *eel_inner_part_frames_data;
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
const void *stage_tile_sets_data;
const uint8_t *scroll_skip_panel_text_data;
const uint8_t *scroll_skip_blank_text_data;
const void *scroll_skip_value_lists_data;
const void *scroll_skip_last_points_data;
const void *ground_layer_picture_palette_data;
const void *stage_palette_sets_data;
const void *stage_tile_bank_bits_data;
const void *stage_layer_priorities_data;
const void *stage_layer_disables_data;
const void *stage_rowscroll_settings_data;
const void *stage_far_layer_widths_data;
const void *stage_far_layer_block_maps_data;
const uint8_t *far_layer_quadrant_grid_data;
const struct timed_spawn *timed_spawns_2_data;
const struct ending_tower_frame *ending_tower_frames_data;
const struct dust_cloud_frame *ending_dust_cloud_frames_data;
const void *ending_road_frames_data;
const struct ending_music_cue *ending_music_cues_data;
const struct credit_part *credits_team_logo_parts_data;
const struct credit_part *credits_director_parts_data;
const struct credit_part *credits_program_parts_data;
const struct credit_part *credits_design_parts_data;
const struct credit_part *credits_sound_parts_data;
const struct credit_part *credits_voice_actor_parts_data;
const struct credit_part *credits_special_thanks_parts_data;
const struct ending_timed_frame *ending_portrait_frames_data;
const struct ending_timed_frame *ending_name_plate_frames_data;
const struct ending_timed_palette *ending_portrait_palettes_data;
const struct ending_timed_palette *ending_portrait_backdrop_palettes_data;
const struct timed_spawn *timed_spawns_3_data;
const struct ending_timed_frame *ending_eggman_turn_frames_data;
const uint16_t *ending_sonic_run_frames_data;
const uint16_t *ending_ray_run_frames_data;
const uint16_t *ending_mighty_run_frames_data;
const uint16_t *ending_sonic_body_frames_data;
const uint16_t *ending_sonic_leg_frames_data;
const uint16_t *ending_ray_body_frames_data;
const uint16_t *ending_ray_leg_frames_data;
const uint16_t *ending_mighty_body_frames_data;
const uint16_t *ending_mighty_leg_frames_data;
const struct debris_path_step *ending_debris_1_path_data;
const struct debris_path_step *ending_debris_2_path_data;
const struct debris_path_step *ending_debris_3_path_data;
const uint16_t *ending_tower_blast_frames_data;
const uint16_t *ending_horizon_blast_frames_data;
const struct ending_explosion_frame *ending_big_explosion_frames_data;
const struct ending_explosion_frame *ending_big_explosion_frames_2_data;
const void *stage_template_spawns_data;
const void *stage_object_templates_data;
const struct frame_animation *ring_animation_data;
const struct frame_animation *ring_glint_animation_data;
const struct frame_animation *ring_sparkle_animation_data;
const void *stage_spawns_by_handler_data;
const void *spiked_roller_kinds_data;
const void *spiked_roller_layouts_data;
const void *spiked_roller_part_frames_data;
const void *catapult_launch_delays_data;
const struct object_pair_template *object_pair_templates_data;
const void *stage_03_floor_block_kinds_data;
const struct frame_animation *spiked_roller_animation_data;
const void *spiked_roller_frames_data;
const void *spiked_roller_animation_speeds_data;
const void *spiked_roller_events_data;
const void *roller_wall_fragment_count_data;
const void *roller_wall_fragments_data;
const void *spiked_roller_rumble_delays_data;
const struct frame_animation *flame_animation_data;
const struct frame_animation *fireball_animation_data;
const void *fireball_emitter_lists_data;
const void *fireball_types_data;
const struct frame_animation *blank_fireball_animation_data;
const struct frame_animation *boulder_animation_data;
const void *door_fragments_data;
const void *door_roller_layout_data;
const void *object_steps_data;
const void *floor_sign_sprites_data;
const void *screen_sign_kinds_data;
const struct sign_kind *object_kinds_data;
const struct sprite_palette_cycle *sign_palette_lists_data;
const struct frame_animation *cage_bar_animation_data;
const struct frame_animation *bubble_animation_data;
const void *bubble_heights_data;
const void *pacer_end_positions_data;
const struct frame_animation *opening_ground_animation_data;
const struct frame_animation *opening_machine_landed_animation_data;
const struct frame_animation *opening_machine_fly_away_animation_data;
const struct frame_animation *opening_machine_leap_animation_data;
const struct frame_animation *how_to_play_button_hand_animation_data;
const struct sprite_part_list *how_to_play_button_hand_parts_data;
const struct frame_animation *how_to_play_trackball_animation_data;
const struct how_to_play_button_press *how_to_play_button_presses_data;
const struct frame_animation *machine_animation_data;
const struct frame_animation *machine_flame_animation_data;
const struct machine_fire_script_step *machine_fire_script_data;
const void *machine_fireball_count_data;
const struct fire_vent_spawn *fire_vent_list_data;
const struct frame_animation *fire_vent_blast_animation_data;
const struct sprite_palette_cycle *fire_vent_glow_palettes_data;
const void *fire_vent_blast_palettes_data;
const void *scenery_sprite_kinds_data;
const void *eggman_speech_scripts_data;
const struct sprite_part_list *ram_target_part_list_2_data;
const struct sprite_part_list *ram_target_part_list_3_data;
const struct sprite_palette_cycle *scenery_sprite_palettes_data;
const void *ram_target_damage_script_data;
const struct frame_animation *ram_target_animation_data;
const void *ram_target_debris_count_data;
const void *ram_target_debris_data;
const struct frame_animation *ram_target_debris_animations_data;
const void *group_leader_hold_records_data;
const struct frame_animation *collapsing_bridge_plank_animation_data;
const struct burning_boulder_flame_offset *burning_boulder_flame_layout_data;
const struct frame_animation *burning_boulder_flame_animations_data;
const struct frame_animation *burning_boulder_roll_animation_data;
const struct falling_ember_speed *falling_ember_speeds_data;
const struct frame_animation *falling_ember_animation_data;
const struct frame_animation *falling_ember_slope_burst_animation_data;
const struct frame_animation *falling_ember_burst_animation_data;
const struct burning_boulder_record *burning_boulder_records_data;
const void *burning_boulder_roll_rates_data;
const uint8_t *seesaw_parts_data;
const struct frame_animation *seesaw_animation_data;
const void *scene_carrier_records_data;
const uint8_t *fire_wall_parts_data;
const void *fire_trench_flame_heights_data;
const struct frame_animation *fire_trench_flame_animation_data;
const void *ember_emitter_end_positions_data;
const struct bridge_fire_script_entry *bridge_fire_script_data;
const struct frame_animation *lava_flow_animation_data;
const uint8_t *lava_flow_parts_data;
const struct chase_step_with_limit *lava_flow_script_data;
const struct frame_animation *lava_steam_animation_data;
const void *lava_steam_puff_count_data;
const struct lava_steam_puff_offset *lava_steam_puff_offsets_data;
const struct frame_animation *lava_flame_animation_data;
const struct frame_animation *lava_flame_animation_2_data;
const struct frame_animation *fire_wall_animation_data;
const void *icicle_dropper_records_data;
const void *icicle_dropper_scripts_data;
const void *ice_floor_floors_data;
const struct frame_animation *icicle_crack_animation_data;
const struct frame_animation *sand_face_animation_data;
const struct frame_animation *sand_face_fall_animation_data;
const void *sand_stream_frames_data;
const uint16_t *sand_face_parts_data;
const uint16_t *sand_stream_parts_data;
const struct frame_animation *sinkhole_animation_data;
const struct frame_animation *rimmed_sinkhole_animation_data;
const struct sinkhole_growth *sinkhole_growth_records_data;
const struct sprite_palette_cycle *quicksand_palettes_data;
const struct frame_animation *tornado_column_animation_data;
const void *tornado_column_top_frames_data;
const void *tornado_records_data;
const struct tornado_path_step *tornado_kind_0_end_record_data;
const struct tornado_hazard *tornado_hazard_lists_data;
const uint16_t *quicksand_parts_data;
const struct frame_animation *quicksand_animation_data;
const uint16_t *tornado_whirlwind_lists_data;
const void *sink_swirl_effects_data;
const void *fire_front_paths_data;
const void *biting_head_paths_data;
const void *biting_head_frames_data;
const void *biting_head_move_frames_data;
const void *biting_head_bite_steps_data;
const struct biting_head_bite_step *biting_head_bite_step_records_data;
const uint8_t *biting_head_parts_data;
const void *biting_head_bounce_data;
const uint8_t *biting_head_clip_entry_data;
const struct brick_look *brick_animations_data;
const void *brick_wall_bricks_data;
const struct brick_wall_brick *brick_wall_brick_records_data;
const void *brick_wall_dust_data;
const struct brick_dust_puff *brick_wall_dust_records_data;
const struct frame_animation *brick_dust_animation_data;
const struct frame_animation *saw_blade_animation_data;
const struct frame_animation *saw_sparks_animation_data;
const void *rising_saw_paths_data;
const struct frame_animation *saw_shaft_animation_data;
const struct frame_animation *grate_step_cut_animation_data;
const void *grate_step_debris_data;
const struct frame_animation *grate_step_debris_animations_data;
const struct frame_animation *geyser_animation_data;
const struct frame_animation *geyser_jet_animation_data;
const void *title_copyright_text_data;
const void *geyser_row_delays_data;
const void *wall_editor_far_label_data;
const void *wall_editor_near_label_data;
const void *map_marker_blink_sprites_data;
const void *title_sky_cycle_palettes_data;
const void *stage_04_cycle_palettes_data;
const void *stage_09_cycle_palettes_data;
const void *stage_06_cycle_palettes_0_data;
const void *stage_06_cycle_palettes_1_data;
const void *stage_0a_cycle_palettes_1_data;
const void *stage_0a_cycle_palettes_0_data;
const void *stage_0c_cycle_palettes_data;
const void *stage_0d_0e_cycle_palettes_data;
const void *stage_0f_cycle_palettes_0_data;
const void *stage_0f_cycle_palettes_1_data;
const void *stage_10_cycle_palettes_0_data;
const void *stage_10_cycle_palettes_1_data;
const void *ending_eggman_cycle_palettes_data;
const void *blank_tile_set_lists_data;
const void *object_types_data;
const void *bookkeeping_chute_3_erase_text_data;
const void *bookkeeping_text_data;
const void *chute_1_coin_text_data;
const void *chute_1_coins_text_data;
const void *chute_2_coin_text_data;
const void *chute_2_coins_text_data;
const void *coin_assignments_common_text_data;
const void *coin_assignments_text_data;
const void *coin_chute_2_label_erase_text_data;
const void *coin_chute_labels_text_data;
const void *coin_chute_type_common_text_data;
const void *coin_chute_type_individual_text_data;
const void *coin_credit_rows_erase_text_data;
const void *coin_manual_page_common_text_data;
const void *coin_manual_page_text_data;
const void *coin_setting_erase_text_data;
const void *coin_setting_number_erase_text_data;
const void *coin_setting_number_manual_text_data;
const void *coin_setting_text_1_data;
const void *coin_setting_text_1_individual_data;
const void *coin_setting_text_manual_data;
const void *coin_setting_text_manual_individual_data;
const void *credits_label_text_data;
const void *fraction_digit_font_data;
const void *free_play_text_data;
const void *two_credits_one_play_text_data;
const void *sprite_frame_records_data;
const void *geyser_row_patterns_data;
const void *geyser_fronts_data;
const void *geyser_lists_data;
const uint16_t *waterfall_parts_data;
const struct frame_animation *waterfall_animation_data;
const void *river_raft_spawners_data;
const struct frame_animation *river_raft_fall_animation_data;
const struct frame_animation *river_raft_foam_animation_data;
const void *river_raft_fall_palettes_data;
const void *stone_block_positions_data;
const void *geyser_line_starts_data;
const struct geyser_line_step *geyser_line_scripts_data;
const struct frame_animation *geyser_burst_animation_data;
const struct frame_animation *geyser_burst_spray_animation_data;
const uint16_t *propeller_machine_parts_data;
const struct frame_animation *propeller_machine_animation_data;
const struct chase_step_with_limit *propeller_machine_path_data;
const struct frame_animation *barred_gate_animation_data;
const void *scene_anchor_positions_data;
const struct sprite_part_list *railing_parts_data;
const void *direction_to_player_offsets_data;
const void *explosion_frames_data;
const void *debris_frames_data;
const void *text_frames_data;
const void *ranking_letter_sprites_data;
const void *ranking_entry_x_data;
const void *ranking_entry_buttons_data;
const uint8_t *ranking_rank_texts_data;
const uint8_t *countdown_second_texts_data;
const uint8_t *out_of_rank_text_data;
const void *default_ranking_data;
const struct ranking_row_number *ranking_row_numbers_data;
const void *ranking_portrait_frames_data;
const void *ranking_portrait_palettes_data;
const void *ranking_name_sprites_data;
const void *ranking_stage_sprites_data;
const void *chooser_idle_steps_data;
const void *chooser_portrait_frames_data;
const void *chooser_portrait_palettes_data;
const void *chooser_x_by_player_data;
const void *chooser_button_bits_data;
const void *character_taken_bits_data;
const void *chooser_player_labels_data;
const void *character_name_sprites_data;
const void *join_chooser_portraits_data;
const void *join_chooser_palettes_data;
const void *chooser_voice_sounds_data;
const void *player_select_title_palettes_data;
const void *wall_spawns_data;
const void *wall_kinds_data;
const struct frame_animation *falling_grate_animation_data;
const void *object_group_spawns_data;
const void *stage_object_records_data;
const uint8_t *lava_rock_parts_data;
const struct frame_animation *lava_column_animation_data;
const uint8_t *lava_column_parts_data;
const struct sprite_palette_cycle *lava_rock_glow_palettes_data;
const void *group_slot_triggers_data;
const struct sprite_part_list *ice_platform_falling_piece_parts_data;
const void *group_leader_data_data;
const void *bridge_spawns_data;
const void *bridge_plank_records_data;
const void *rope_plank_animation_data;
const void *rope_plank_animation_odd_data;
const void *rope_plank_hitbox_size_data;
const void *rope_plank_rope_0_dx_data;
const void *rope_bridge_rope_1_dy_data;
const void *rope_bridge_rope_2_dx_data;
const void *rope_bridge_rope_2_dy_data;
const void *wide_rope_bridge_rope_offsets_data;
const void *stage_00_rock_count_data;
const struct rock_debris_piece *stage_00_rock_pieces_data;
const struct frame_animation *stage_00_platform_break_animation_data;
const struct frame_animation *stage_00_geyser_animation_data;
const void *stage_00_geyser_column_sprites_data;
const struct frame_animation *rock_debris_animations_data;
const struct geyser_rise_step *stage_00_geyser_speeds_data;
const void *falling_rock_count_data;
const struct falling_rock *falling_rocks_data;
const struct message_box_kind *message_box_kinds_data;
const struct messages_mode_entry *messages_mode_list_data;
const struct stage_06_lightning_strike *stage_06_lightning_strikes_data;
const struct event_1a_scroll_step *event_1a_scroll_script_data;
const void *event_1a_first_scroll_mode_data;
const void *event_1a_first_scroll_speed_data;
const void *escape_countdown_digits_data;
const struct wipe_window *map_wipe_in_windows_data;
const struct wipe_window *map_wipe_out_windows_data;
const struct wipe_window *map_wipe_next_windows_data;
const struct map_icon_position *map_stage_positions_data;
const struct map_marker_layout *map_marker_layouts_data;
const void *map_number_badge_sprites_data;
const void *stage_map_markers_data;
const void *stage_map_trails_data;
const void *map_eggman_gesture_frames_data;
const void *stage_map_icons_data;
const void *next_stage_map_icons_data;
const void *stage_map_sounds_1_data;
const void *stage_map_sounds_2_data;
const void *stage_map_sounds_3_data;
const uint8_t *title_sonic_loop_frames_data;
const void *title_sonic_rise_heights_data;
const void *title_ray_frames_data;
const void *title_mighty_frames_data;
const struct timed_spawn *timed_spawns_data;
const uint16_t *title_smoke_puff_frames_data;
const void *stage_ring_bonus_percents_data;
const void *stage_ring_counts_data;
const void *ring_tally_blink_palettes_data;
const void *percent_digit_sprites_data;
const void *ring_tally_character_sounds_data;
const void *ring_tally_backdrop_palettes_data;
const void *ring_tally_digits_data;
const void *ring_tally_portraits_data;
const void *angle_octants_data;
const void *video_setting_defaults_data;
const void *attract_sound_mask_data;
const uint8_t *sprite_control_init_data;
const void *sprite_list_header_data;
const void *sprite_buffer_swaps_data;
const void *line_direction_steps_data;
const void *eeprom_defaults_data;
const uint8_t *default_settings_data;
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
const uint8_t *text_font_data;
const struct screen_point *ending_eggman_flight_path_data;
const void *fraction_slash_top_rows_data;
const void *fraction_slash_bottom_rows_data;
const uint8_t *warning_screen_text_data;
const uint8_t *default_palette_list_data;
const uint8_t *tile_bank_1_palette_list_data;
const uint8_t *tile_bank_0_palette_list_data;
const void *stage_palettes_data;
const void *stage_floor_blocks_data;
const struct floor_block *no_floor_block_data;
const void *floor_slopes_data;
const void *floor_slope_factors_data;
const void *floor_slope_direction_tables_data;
const struct slope_speed_pair *slope_speed_direction_pairs_data;
const void *floor_types_data;
const void *stage_floor_block_bounds_data;
const uint16_t *sonic_standing_animations_data;
const uint16_t *mighty_standing_animations_data;
const uint16_t *ray_standing_animations_data;
const uint16_t *sonic_walking_animations_data;
const uint16_t *mighty_walking_animations_data;
const uint16_t *ray_walking_animations_data;
const uint16_t *sonic_running_animations_data;
const uint16_t *mighty_running_animations_data;
const uint16_t *ray_running_animations_data;
const uint16_t *sonic_running_fast_animations_data;
const uint16_t *mighty_running_fast_animations_data;
const uint16_t *ray_running_fast_animations_data;
const uint16_t *sonic_alternate_run_animations_data;
const uint16_t *mighty_alternate_run_animations_data;
const uint16_t *ray_alternate_run_animations_data;
const uint16_t *sonic_attack_jump_animations_data;
const uint16_t *sonic_plain_jump_animations_data;
const uint16_t *mighty_attack_jump_animations_data;
const uint16_t *mighty_plain_jump_animations_data;
const uint16_t *ray_attack_jump_animations_data;
const uint16_t *ray_plain_jump_animations_data;
const void *teetering_animations_data;
const struct frame_animation *sonic_near_edge_fall_animation_data;
const struct frame_animation *mighty_near_edge_fall_animation_data;
const struct frame_animation *ray_near_edge_fall_animation_data;
const uint16_t *sonic_far_edge_hang_animations_data;
const uint16_t *sonic_near_edge_hang_animations_data;
const uint16_t *mighty_far_edge_hang_animations_data;
const uint16_t *mighty_near_edge_hang_animations_data;
const uint16_t *ray_far_edge_hang_animations_data;
const uint16_t *ray_near_edge_hang_animations_data;
const struct frame_animation *sonic_climb_animation_data;
const struct frame_animation *sonic_climb_over_animation_data;
const struct frame_animation *sonic_climb_sideways_animation_data;
const struct frame_animation *mighty_climb_animation_data;
const struct frame_animation *mighty_climb_over_animation_data;
const struct frame_animation *mighty_climb_sideways_animation_data;
const struct frame_animation *ray_climb_animation_data;
const struct frame_animation *ray_climb_over_animation_data;
const struct frame_animation *ray_climb_sideways_animation_data;
const uint16_t *sonic_skid_animations_data;
const uint16_t *mighty_skid_animations_data;
const uint16_t *ray_skid_animations_data;
const uint16_t *sonic_hurt_animations_data;
const uint16_t *mighty_hurt_animations_data;
const uint16_t *ray_hurt_animations_data;
const uint16_t *sonic_shocked_animations_data;
const uint16_t *mighty_shocked_animations_data;
const uint16_t *ray_shocked_animations_data;
const uint16_t *attack_power_3_effect_animations_data;
const uint16_t *attack_power_4_effect_animations_data;
const void *sonic_bounce_records_data;
const void *ray_bounce_records_data;
const void *mighty_bounce_records_data;
const struct frame_animation *sonic_drift_animation_data;
const struct frame_animation *drift_minus_x_start_animation_data;
const struct frame_animation *drift_minus_x_animation_data;
const struct frame_animation *drift_plus_x_start_animation_data;
const struct frame_animation *drift_plus_x_animation_data;
const struct frame_animation *ray_drift_animation_data;
const struct frame_animation *mighty_drift_animation_data;
const struct frame_animation *sonic_geyser_hop_animation_data;
const struct frame_animation *ray_geyser_hop_animation_data;
const struct frame_animation *mighty_geyser_hop_animation_data;
const struct frame_animation *sonic_shrink_away_animation_data;
const struct frame_animation *ray_shrink_away_animation_data;
const struct frame_animation *mighty_shrink_away_animation_data;
const struct frame_animation *sonic_short_animation_data;
const struct frame_animation *ray_short_animation_data;
const struct frame_animation *mighty_short_animation_data;
const struct frame_animation *sonic_opening_run_animation_data;
const struct frame_animation *sonic_opening_voice_animation_data;
const struct frame_animation *ray_opening_run_animation_data;
const struct frame_animation *ray_opening_voice_animation_data;
const struct frame_animation *mighty_opening_run_animation_data;
const struct frame_animation *mighty_opening_voice_animation_data;
const struct frame_animation *sonic_stuck_animation_data;
const struct frame_animation *ray_stuck_animation_data;
const struct frame_animation *mighty_stuck_animation_data;
const void *sonic_stuck_struggle_animations_data;
const struct frame_animation *sonic_stuck_escape_animation_data;
const void *ray_stuck_struggle_animations_data;
const struct frame_animation *ray_stuck_escape_animation_data;
const void *mighty_stuck_struggle_animations_data;
const struct frame_animation *mighty_stuck_escape_animation_data;
const struct frame_animation *stuck_effect_animation_data;
const void *ledge_recover_headings_data;
const void *floor_type_player_states_data;
const void *screen_edge_scroll_carry_flags_data;
const struct frame_animation *skid_dust_animation_data;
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
const void *platform_run_facings_data;
const void *shocked_palettes_data;
const void *fall_sprite_priorities_data;
const void *hop_speeds_by_speed_data;
const void *shrink_away_positions_data;
const void *hud_prompt_positions_3p_data;
const void *hud_prompt_positions_2p_data;
const uint8_t *hud_wait_text_data;
const void *hud_text_positions_3p_data;
const void *hud_text_positions_2p_data;
const uint8_t *hud_message_blank_text_data;
const void *opening_scene_player_positions_data;
const uint8_t *attack_text_data;
const struct frame_animation *sinking_shadow_animation_data;
const void *player_state_stops_move_data;
const void *stage_player_entries_data;
const struct frame_animation *sonic_floor_8_ride_animation_data;
const struct frame_animation *ray_floor_8_ride_animation_data;
const struct frame_animation *mighty_floor_8_ride_animation_data;
const struct frame_animation *sonic_floor_8_landing_animation_data;
const struct frame_animation *ray_floor_8_landing_animation_data;
const struct frame_animation *mighty_floor_8_landing_animation_data;
const void *hud_continue_positions_3p_data;
const void *hud_continue_positions_2p_data;
const uint8_t *hud_continue_text_data;
const void *hud_game_over_positions_3p_data;
const void *hud_game_over_positions_2p_data;
const uint8_t *hud_game_over_text_data;
const uint8_t *hud_ring_count_blank_text_data;
const void *hud_ring_count_positions_3p_data;
const void *hud_ring_count_positions_2p_data;
const void *stage_goals_data;
const void *stage_goal_exit_paths_data;
const struct frame_animation *sonic_stun_recover_animation_data;
const struct frame_animation *ray_stun_recover_animation_data;
const struct frame_animation *mighty_stun_recover_animation_data;
const struct frame_animation *ray_stunned_animation_data;
const void *tumble_effect_y_offsets_data;
const void *tumble_effect_depth_offsets_data;
const struct frame_animation *blown_away_effect_animation_data;
const struct frame_animation *tumble_effect_animation_data;
const uint16_t *sonic_tumble_animations_data;
const uint16_t *ray_tumble_animations_data;
const uint16_t *mighty_tumble_animations_data;
const uint16_t *sonic_knocked_out_animations_data;
const uint16_t *ray_knocked_out_animations_data;
const uint16_t *mighty_knocked_out_animations_data;
const struct frame_animation *sonic_seesaw_launch_animation_data;
const struct frame_animation *ray_seesaw_launch_animation_data;
const struct frame_animation *mighty_seesaw_launch_animation_data;
const struct frame_animation *sonic_trapped_animation_data;
const struct frame_animation *ray_trapped_animation_data;
const struct frame_animation *mighty_trapped_animation_data;
const void *sonic_trap_struggle_animations_data;
const void *ray_trap_struggle_animations_data;
const void *mighty_trap_struggle_animations_data;
const struct frame_animation *sonic_pit_sinking_animation_data;
const struct frame_animation *ray_pit_sinking_animation_data;
const struct frame_animation *mighty_pit_sinking_animation_data;
const struct frame_animation *pit_sinking_shadow_animation_data;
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
const uint8_t *test_menu_text_data;
const uint8_t *individual_mode_text_data;
const uint8_t *test_menu_output_test_text_data;
const uint8_t *continue_mode_text_data;
const void *test_cursor_arrow_data;
const void *test_cursor_space_data;
const uint8_t *sound_test_text_data;
const struct crt_test_color_bar_row *crt_test_color_bars_data;
const void *crt_test_border_lines_data;
const uint8_t *crt_test_1_text_data;
const uint8_t *crt_test_2_text_data;
const uint8_t *game_assignments_text_data;
const uint8_t *monitor_flip_normal_text_data;
const uint8_t *monitor_flip_reverse_text_data;
const void *cabinet_type_texts_data;
const uint8_t *moving_seat_erase_text_data;
const uint8_t *advertise_sound_off_text_data;
const uint8_t *advertise_sound_on_text_data;
const uint8_t *start_button_use_text_data;
const uint8_t *start_button_no_use_text_data;
const uint8_t *moving_seat_use_text_data;
const uint8_t *moving_seat_no_use_text_data;
const void *vitality_setting_numbers_data;
const uint8_t *output_test_seat_text_data;
const uint8_t *output_test_no_use_text_data;
const uint8_t *output_test_text_data;
const uint8_t *output_test_1p_on_text_data;
const uint8_t *output_test_1p_off_text_data;
const uint8_t *output_test_2p_on_text_data;
const uint8_t *output_test_2p_off_text_data;
const void *credits_to_start_texts_data;
const void *coins_per_credit_texts_data;
const void *bonus_adder_texts_data;
const void *coin_setting_texts_data;
const void *coin_setting_texts_individual_data;
const void *individual_coin_setting_numbers_data;
const void *coin_setting_values_data;
const void *chute_1_credit_cell_positions_data;
const void *chute_2_credit_cell_positions_data;
const uint8_t *input_test_start_erase_text_data;
const uint8_t *input_test_text_3p_data;
const uint8_t *input_test_text_data;
const uint8_t *input_test_chute_3_text_data;
const uint8_t *input_test_chute_2_text_data;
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
const uint8_t *input_test_coin_1_on_text_data;
const uint8_t *input_test_coin_1_off_text_data;
const uint8_t *input_test_coin_2_on_text_data;
const uint8_t *input_test_coin_2_off_text_data;
const uint8_t *input_test_coin_3_on_text_data;
const uint8_t *input_test_coin_3_off_text_data;
const uint8_t *input_test_trackball_1_good_text_data;
const uint8_t *input_test_trackball_2_good_text_data;
const uint8_t *input_test_trackball_3_good_text_data;
const void *input_test_cursor_top_limits_data;
const void *input_test_cursor_bottom_limits_data;
const uint8_t *backup_clear_text_data;
const uint8_t *backup_clear_done_text_data;
const uint8_t *backup_clear_completed_text_data;
const uint8_t *memory_test_text_data;
const uint8_t *memory_test_done_text_data;
const uint8_t *memory_test_error_text_data;
const uint8_t *memory_test_dashes_text_data;
const uint8_t *memory_test_result_texts_data;
const void *memory_test_good_offsets_data;
const void *memory_test_bad_offsets_data;
const uint8_t *eeprom_caution_text_data;
const void *small_large_texts_data;
const struct demo_header *attract_demo_1_inputs_data;
const struct demo_header *attract_demo_2_inputs_data;
const uint8_t *stage_0c_far_layer_script_data;
const uint8_t *stage_0d_far_layer_script_data;
const uint8_t *stage_0e_far_layer_script_data;
const uint8_t *stage_0f_far_layer_script_data;
const uint8_t *clear_tile_page_00_script_data;
const uint8_t *clear_tile_page_03_script_data;
const uint8_t *clear_tile_page_0a_script_data;
const uint8_t *clear_tile_page_0b_script_data;
const uint8_t *clear_tile_page_0c_script_data;
const uint8_t *clear_tile_page_0d_script_data;
const uint8_t *clear_tile_page_0f_script_data;
const uint8_t *clear_tile_page_10_script_data;
const uint8_t *clear_tile_page_11_script_data;
const uint8_t *clear_tile_page_12_script_data;
const uint8_t *clear_tile_page_05_script_data;
const uint8_t *clear_tile_page_06_script_data;
const uint8_t *clear_tile_page_07_script_data;
const uint8_t *clear_tile_page_08_script_data;
const uint8_t *stage_00_tower_top_page_1_script_data;
const uint8_t *stage_00_tower_top_page_3_script_data;
const uint8_t *stage_00_tower_top_page_0_script_data;
const uint8_t *stage_00_tower_top_page_2_script_data;
const uint8_t *stage_00_exit_tower_wall_script_data;
const uint8_t *stage_00_exit_beam_script_data;
const uint8_t *stage_00_exit_beam_end_script_data;
const uint8_t *stage_00_exit_zoom_page_0_script_data;
const uint8_t *stage_00_exit_zoom_page_1_script_data;
const uint8_t *stage_00_exit_zoom_page_2_script_data;
const uint8_t *cloudy_horizon_script_data;
const uint8_t *stage_06_island_tower_script_data;
const uint8_t *stage_06_upper_jaw_script_data;
const uint8_t *stage_06_lower_jaw_script_data;
const uint8_t *stage_06_forest_script_data;
const uint8_t *stage_00_coast_script_data;
const uint8_t *stage_00_horizon_script_data;
const uint8_t *blue_sky_script_data;
const uint8_t *aerial_city_script_data;
const uint8_t *default_far_layer_script_data;
const uint8_t *stage_04_far_layer_script_data;
const uint8_t *stage_04_far_layer_fill_script_data;
const uint8_t *map_monitor_script_data;
const uint8_t *map_eggman_head_script_data;
const uint8_t *stage_0a_far_layer_script_data;
const uint8_t *stage_10_far_layer_script_data;
const uint8_t *ending_eggman_machine_script_data;
const uint8_t *ending_stripes_script_data;
const uint8_t *sonic_head_pattern_script_data;
const uint8_t *ending_logo_script_data;
const uint8_t *ending_bars_script_data;
const uint8_t *winners_dont_use_drugs_script_data;
const uint8_t *recycle_it_script_data;
const uint8_t *stage_08_far_layer_script_data;
const uint8_t *title_sky_script_data;
const uint8_t *title_waving_background_script_data;

/* the loader's place for a table that is declared with its records' type */
#define TYPED_TABLE(table) ((const void **)&(table))

/* the tables the game loads from its assets: their names, addresses and pointers */
const game_table game_tables[] =
{
	{ "attract_sequence", &attract_sequence_data },
	{ "mixer_defaults", &mixer_defaults_data },
	{ "mixer_default_ground_layer", &mixer_default_ground_layer_data },
	{ "mixer_default_far_layer", &mixer_default_far_layer_data },
	{ "player_objects", TYPED_TABLE(player_objects_data) },
	{ "player_objects_alt", TYPED_TABLE(player_restart_objects_data) },
	{ "bridge_sag_curve", TYPED_TABLE(bridge_sag_curve_data) },
	{ "stage_events", &stage_events_data },
	{ "stage_link_points", &stage_link_points_data },
	{ "stage_select_mode_text", TYPED_TABLE(stage_select_mode_text_data) },
	{ "stage_number_text", TYPED_TABLE(stage_number_text_data) },
	{ "continue_text", TYPED_TABLE(continue_text_data) },
	{ "game_over_string", TYPED_TABLE(game_over_string_data) },
	{ "you_failed_string", TYPED_TABLE(you_failed_string_data) },
	{ "stage_order", &stage_order_data },
	{ "stage_select_cleared_values", &stage_select_cleared_values_data },
	{ "stage_start_sounds", &stage_start_sounds_data },
	{ "stage_layer_blending", &stage_layer_blending_data },
	{ "stage_name_banners", &stage_name_banners_data },
	{ "cleared_banner_x", &cleared_banner_x_data },
	{ "cleared_banner_y", &cleared_banner_y_data },
	{ "cleared_banner_animation", TYPED_TABLE(cleared_banner_animation_data) },
	{ "banner_letter_animation", TYPED_TABLE(banner_letter_animation_data) },
	{ "banner_sparkle_animation", TYPED_TABLE(banner_sparkle_animation_data) },
	{ "floor_4_slow_run_steps", &slow_floor_run_steps_data },
	{ "player_effect_animation", TYPED_TABLE(player_effect_animation_data) },
	{ "floor_8_idle_animation_sonic", TYPED_TABLE(floor_8_idle_animation_sonic_data) },
	{ "floor_8_escape_animation_sonic", TYPED_TABLE(floor_8_escape_animation_sonic_data) },
	{ "floor_8_idle_animation_ray", TYPED_TABLE(floor_8_idle_animation_ray_data) },
	{ "floor_8_escape_animation_ray", TYPED_TABLE(floor_8_escape_animation_ray_data) },
	{ "floor_8_idle_animation_mighty", TYPED_TABLE(floor_8_idle_animation_mighty_data) },
	{ "floor_8_escape_animation_mighty", TYPED_TABLE(floor_8_escape_animation_mighty_data) },
	{ "flail_animation_sonic", TYPED_TABLE(flail_animation_sonic_data) },
	{ "flail_animation_ray", TYPED_TABLE(flail_animation_ray_data) },
	{ "flail_animation_mighty", TYPED_TABLE(flail_animation_mighty_data) },
	{ "object_climb_animation_sonic", TYPED_TABLE(object_climb_animation_sonic_data) },
	{ "object_climb_animation_ray_2", TYPED_TABLE(object_climb_animation_ray_2_data) },
	{ "object_climb_animation_ray", TYPED_TABLE(object_climb_animation_ray_data) },
	{ "object_climb_animation_mighty", TYPED_TABLE(object_climb_animation_mighty_data) },
	{ "hud_name_positions_3p", &hud_name_positions_3p_data },
	{ "hud_name_positions_2p", &hud_name_positions_2p_data },
	{ "hud_mighty_name_text", TYPED_TABLE(hud_mighty_name_text_data) },
	{ "hud_gauge_ring_palettes", TYPED_TABLE(hud_gauge_ring_palettes_data) },
	{ "hud_gauge_hit_palettes", TYPED_TABLE(hud_gauge_hit_palettes_data) },
	{ "hud_gauge_low_health_palettes", TYPED_TABLE(hud_gauge_low_health_palettes_data) },
	{ "hud_portrait_hurt_palettes_sonic", TYPED_TABLE(hud_portrait_hurt_palettes_sonic_data) },
	{ "hud_portrait_hurt_palettes_ray", TYPED_TABLE(hud_portrait_hurt_palettes_ray_data) },
	{ "hud_portrait_hurt_palettes_mighty", TYPED_TABLE(hud_portrait_hurt_palettes_mighty_data) },
	{ "hud_portrait_low_health_palettes_sonic", TYPED_TABLE(hud_portrait_low_health_palettes_sonic_data) },
	{ "hud_portrait_low_health_palettes_ray", TYPED_TABLE(hud_portrait_low_health_palettes_ray_data) },
	{ "hud_portrait_low_health_palettes_mighty", TYPED_TABLE(hud_portrait_low_health_palettes_mighty_data) },
	{ "hud_no_continue_text", TYPED_TABLE(hud_no_continue_text_data) },
	{ "sink_depth_limits", &sink_depth_limits_data },
	{ "climb_zone_effect_animation", TYPED_TABLE(climb_zone_effect_animation_data) },
	{ "intro_marker_animation", TYPED_TABLE(intro_marker_animation_data) },
	{ "spike_panel_frame_sequence", &spike_panel_frame_sequence_data },
	{ "spike_panel_step_durations", &spike_panel_step_durations_data },
	{ "spike_panel_head_offsets", &spike_panel_head_offsets_data },
	{ "spike_panel_head_sprites", &spike_panel_head_sprites_data },
	{ "spike_panel_part_1_offsets", &spike_panel_part_1_offsets_data },
	{ "spike_panel_part_1_sprite_flags", &spike_panel_part_1_sprite_flags_data },
	{ "spike_panel_part_1_sprites", &spike_panel_part_1_sprites_data },
	{ "spike_panel_part_2_offsets", &spike_panel_part_2_offsets_data },
	{ "spike_panel_part_2_sprites", &spike_panel_part_2_sprites_data },
	{ "electric_pole_rise_frames", &electric_pole_rise_frames_data },
	{ "electric_pole_sprites", &electric_pole_sprites_data },
	{ "electric_pole_front_spark_sprites", &electric_pole_front_spark_sprites_data },
	{ "electric_pole_side_spark_sprites", &electric_pole_side_spark_sprites_data },
	{ "electric_pole_side_spark_offsets_x", &electric_pole_side_spark_offsets_x_data },
	{ "metal_wall_part_tables", &metal_wall_part_tables_data },
	{ "metal_wall_sprites", &metal_wall_sprites_data },
	{ "metal_wall_dust_sprites", &metal_wall_dust_sprites_data },
	{ "metal_wall_damage_frames", &metal_wall_damage_frames_data },
	{ "flame_machine_capsule_sprites", &flame_machine_capsule_sprites_data },
	{ "flame_machine_hit_palettes", &flame_machine_hit_palettes_data },
	{ "flame_machine_rod_sprites", &flame_machine_rod_sprites_data },
	{ "flame_machine_back_wall_offsets", &flame_machine_back_wall_offsets_data },
	{ "flame_machine_back_wall_frames", &flame_machine_back_wall_frames_data },
	{ "flame_machine_arm_sprites", &flame_machine_arm_sprites_data },
	{ "flame_machine_arm_part_sprites", &flame_machine_arm_part_sprites_data },
	{ "flame_machine_arm_frames", &flame_machine_arm_frames_data },
	{ "flame_machine_arm_sway_offsets", &flame_machine_arm_sway_offsets_data },
	{ "flame_machine_cannon_hit_palettes", &flame_machine_cannon_hit_palettes_data },
	{ "flame_machine_flame_offsets", &flame_machine_flame_offsets_data },
	{ "flame_machine_flame_frames", &flame_machine_flame_frames_data },
	{ "flame_machine_flame_sprites", &flame_machine_flame_sprites_data },
	{ "flame_machine_flame_shadow_sprites", &flame_machine_flame_shadow_sprites_data },
	{ "flame_machine_flame_directions", &flame_machine_flame_directions_data },
	{ "spiked_disc_sprites", &spiked_disc_sprites_data },
	{ "spiked_disc_hold_offsets", &spiked_disc_hold_offsets_data },
	{ "treadmill_belt_sprites", &treadmill_belt_sprites_data },
	{ "treadmill_lift_forces", &treadmill_lift_forces_data },
	{ "treadmill_roller_sprites", &treadmill_roller_sprites_data },
	{ "treadmill_roller_part_sprites", &treadmill_roller_part_sprites_data },
	{ "flame_jet_nozzle_sprites", &flame_jet_nozzle_sprites_data },
	{ "flame_jet_flame_sprites", &flame_jet_flame_sprites_data },
	{ "push_crate_break_sprites", &push_crate_break_sprites_data },
	{ "push_crate_push_angles", &push_crate_push_angles_data },
	{ "ice_launcher_sprites", &ice_launcher_sprites_data },
	{ "ice_launcher_frame_durations", &ice_launcher_frame_durations_data },
	{ "ice_cube_speeds", &ice_cube_speeds_data },
	{ "ice_launcher_frames", &ice_launcher_frames_data },
	{ "ice_launcher_hitbox_sizes", &ice_launcher_hitbox_sizes_data },
	{ "ice_launcher_hitbox_offsets", &ice_launcher_hitbox_offsets_data },
	{ "wall_pad_frames", &wall_pad_frames_data },
	{ "wall_pad_sprites", &wall_pad_sprites_data },
	{ "wall_pad_frame_durations", &wall_pad_frame_durations_data },
	{ "whirlwind_sprites", &whirlwind_sprites_data },
	{ "whirlwind_vanish_sprites", &whirlwind_vanish_sprites_data },
	{ "centipede_head_frames", &centipede_head_frames_data },
	{ "sand_puff_frames", &sand_puff_frames_data },
	{ "centipede_tail_frames", &centipede_tail_frames_data },
	{ "crawler_head_frames", &crawler_head_frames_data },
	{ "crawler_tail_frames", &crawler_tail_frames_data },
	{ "crawler_walk_steps", &crawler_walk_steps_data },
	{ "crawler_segment_frames", &crawler_segment_frames_data },
	{ "crawler_collision_boxes", &crawler_collision_boxes_data },
	{ "crawler_segment_offsets", &crawler_segment_offsets_data },
	{ "crawler_tail_offsets", &crawler_tail_offsets_data },
	{ "crawler_head_offsets", &crawler_head_offsets_data },
	{ "eggman_booth_frames", &eggman_booth_frames_data },
	{ "eggman_booth_frame_durations", &eggman_booth_frame_durations_data },
	{ "eggman_booth_steps", &eggman_booth_steps_data },
	{ "wall_piece_frames", &wall_piece_frames_data },
	{ "wall_piece_boxes", &wall_piece_boxes_data },
	{ "shaking_block_frames", &shaking_block_frames_data },
	{ "shaking_block_boxes", &shaking_block_boxes_data },
	{ "sand_rock_crumble_frames", &sand_rock_crumble_frames_data },
	{ "snow_mound_burst_frames", &snow_mound_burst_frames_data },
	{ "rock_wall_break_frames", &rock_wall_break_frames_data },
	{ "rock_wall_sparkle_frames", &rock_wall_sparkle_frames_data },
	{ "rock_wall_glint_steps", &rock_wall_glint_steps_data },
	{ "rock_wall_glint_frames", &rock_wall_glint_frames_data },
	{ "eggman_teleport_steps", &eggman_teleport_steps_data },
	{ "eggman_teleport_frames", &eggman_teleport_frames_data },
	{ "eggman_teleport_durations", &eggman_teleport_durations_data },
	{ "sand_arch_spray_frames", &sand_arch_spray_frames_data },
	{ "fence_post_offsets", &fence_post_offsets_data },
	{ "fence_post_boxes", &fence_post_boxes_data },
	{ "fence_post_box_offsets", &fence_post_box_offsets_data },
	{ "fence_arc_flags", &fence_arc_flags_data },
	{ "fence_arc_offsets", &fence_arc_offsets_data },
	{ "fence_arc_frames", &fence_arc_frames_data },
	{ "mine_bubble_frames", &mine_bubble_frames_data },
	{ "mine_bubble_frames_2", &mine_bubble_frames_middle_data },
	{ "mine_sink_steps", &mine_sink_steps_data },
	{ "mine_frames", &mine_frames_data },
	{ "underwater_explosion_frames", &underwater_explosion_frames_data },
	{ "underwater_explosion_durations", &underwater_explosion_durations_data },
	{ "mine_flash_steps", &mine_flash_steps_data },
	{ "mine_flash_palettes", &mine_flash_palettes_data },
	{ "mine_splash_frames", &mine_splash_frames_data },
	{ "mine_splash_spray_frames", &mine_splash_spray_frames_data },
	{ "eggman_talk_steps", &eggman_talk_steps_data },
	{ "eggman_press_durations", &eggman_press_durations_data },
	{ "eggman_talk_frames", &eggman_talk_frames_data },
	{ "eggman_press_frames", &eggman_press_frames_data },
	{ "eggman_run_frames", &eggman_run_frames_data },
	{ "eggman_scene_texts", &eggman_scene_texts_data },
	{ "eggman_scene_text_durations", &eggman_scene_text_durations_data },
	{ "eggman_scene_sounds", &eggman_scene_sounds_data },
	{ "button_box_steps", &button_box_steps_data },
	{ "button_box_durations", &button_box_durations_data },
	{ "button_box_frames", &button_box_frames_data },
	{ "lid_trap_close_steps", &lid_trap_close_steps_data },
	{ "lid_trap_lid_frames", &lid_trap_lid_frames_data },
	{ "turtle_swim_frames", &turtle_swim_frames_data },
	{ "turtle_head_steps", &turtle_head_steps_data },
	{ "turtle_head_frames", &turtle_head_frames_data },
	{ "turtle_swim_speeds", &turtle_swim_speeds_data },
	{ "eel_head_frames", &eel_head_frames_data },
	{ "eel_head_retract_frames", &eel_head_retract_frames_data },
	{ "eel_head_extend_frames", &eel_head_extend_frames_data },
	{ "eel_part_frames", &eel_part_frames_data },
	{ "eel_part_steps", &eel_part_steps_data },
	{ "eel_part_frames_2", &eel_inner_part_frames_data },
	{ "breakable_panel_break_frames", &breakable_panel_break_frames_data },
	{ "breakable_panel_glow_steps", &breakable_panel_glow_steps_data },
	{ "breakable_panel_glow_palettes", &breakable_panel_glow_palettes_data },
	{ "white_puff_frames", &white_puff_frames_data },
	{ "checker_pad_frames", &checker_pad_frames_data },
	{ "static_triangle_frames", &static_triangle_frames_data },
	{ "eel_den_collapse_frames", &eel_den_collapse_frames_data },
	{ "stage_block_map_widths", &stage_block_map_widths_data },
	{ "stage_block_maps", &stage_block_maps_data },
	{ "stage_section_directions_x", &stage_section_directions_x_data },
	{ "stage_section_directions_y", &stage_section_directions_y_data },
	{ "stage_section_limits_x", &stage_section_limits_x_data },
	{ "stage_section_limits_y", &stage_section_limits_y_data },
	{ "stage_section_ends", &stage_section_ends_data },
	{ "stage_scroll_ends", &stage_scroll_ends_data },
	{ "stage_initial_tile_sets", &stage_initial_tile_sets_data },
	{ "stage_camera_origins_x", &stage_camera_origins_x_data },
	{ "stage_camera_origins_y", &stage_camera_origins_y_data },
	{ "stage_view_offsets_x", &stage_view_offsets_x_data },
	{ "stage_view_offsets_y", &stage_view_offsets_y_data },
	{ "stage_scroll_modes", &stage_scroll_modes_data },
	{ "stage_fast_scroll_ranges", &stage_fast_scroll_ranges_data },
	{ "stage_section_speeds", &stage_section_speeds_data },
	{ "stage_section_follow_speeds", &stage_section_follow_speeds_data },
	{ "stage_tile_sets", &stage_tile_sets_data },
	{ "scroll_skip_panel_text", TYPED_TABLE(scroll_skip_panel_text_data) },
	{ "scroll_skip_blank_text", TYPED_TABLE(scroll_skip_blank_text_data) },
	{ "scroll_skip_value_lists", &scroll_skip_value_lists_data },
	{ "scroll_skip_last_points", &scroll_skip_last_points_data },
	{ "ground_layer_picture_palette", &ground_layer_picture_palette_data },
	{ "stage_palette_sets", &stage_palette_sets_data },
	{ "stage_tile_bank_bits", &stage_tile_bank_bits_data },
	{ "stage_layer_priorities", &stage_layer_priorities_data },
	{ "stage_layer_disables", &stage_layer_disables_data },
	{ "stage_rowscroll_settings", &stage_rowscroll_settings_data },
	{ "stage_far_layer_widths", &stage_far_layer_widths_data },
	{ "stage_far_layer_block_maps", &stage_far_layer_block_maps_data },
	{ "far_layer_quadrant_grid", TYPED_TABLE(far_layer_quadrant_grid_data) },
	{ "timed_spawns_2", TYPED_TABLE(timed_spawns_2_data) },
	{ "ending_tower_frames", TYPED_TABLE(ending_tower_frames_data) },
	{ "ending_dust_cloud_frames", TYPED_TABLE(ending_dust_cloud_frames_data) },
	{ "ending_road_frames", &ending_road_frames_data },
	{ "ending_music_cues", TYPED_TABLE(ending_music_cues_data) },
	{ "credits_team_logo_parts", TYPED_TABLE(credits_team_logo_parts_data) },
	{ "credits_director_parts", TYPED_TABLE(credits_director_parts_data) },
	{ "credits_program_parts", TYPED_TABLE(credits_program_parts_data) },
	{ "credits_design_parts", TYPED_TABLE(credits_design_parts_data) },
	{ "credits_sound_parts", TYPED_TABLE(credits_sound_parts_data) },
	{ "credits_voice_actor_parts", TYPED_TABLE(credits_voice_actor_parts_data) },
	{ "credits_special_thanks_parts", TYPED_TABLE(credits_special_thanks_parts_data) },
	{ "ending_portrait_frames", TYPED_TABLE(ending_portrait_frames_data) },
	{ "ending_name_plate_frames", TYPED_TABLE(ending_name_plate_frames_data) },
	{ "ending_portrait_palettes", TYPED_TABLE(ending_portrait_palettes_data) },
	{ "ending_portrait_backdrop_palettes", TYPED_TABLE(ending_portrait_backdrop_palettes_data) },
	{ "timed_spawns_3", TYPED_TABLE(timed_spawns_3_data) },
	{ "ending_eggman_turn_frames", TYPED_TABLE(ending_eggman_turn_frames_data) },
	{ "ending_sonic_run_frames", TYPED_TABLE(ending_sonic_run_frames_data) },
	{ "ending_ray_run_frames", TYPED_TABLE(ending_ray_run_frames_data) },
	{ "ending_mighty_run_frames", TYPED_TABLE(ending_mighty_run_frames_data) },
	{ "ending_sonic_body_frames", TYPED_TABLE(ending_sonic_body_frames_data) },
	{ "ending_sonic_leg_frames", TYPED_TABLE(ending_sonic_leg_frames_data) },
	{ "ending_ray_body_frames", TYPED_TABLE(ending_ray_body_frames_data) },
	{ "ending_ray_leg_frames", TYPED_TABLE(ending_ray_leg_frames_data) },
	{ "ending_mighty_body_frames", TYPED_TABLE(ending_mighty_body_frames_data) },
	{ "ending_mighty_leg_frames", TYPED_TABLE(ending_mighty_leg_frames_data) },
	{ "ending_debris_1_path", TYPED_TABLE(ending_debris_1_path_data) },
	{ "ending_debris_2_path", TYPED_TABLE(ending_debris_2_path_data) },
	{ "ending_debris_3_path", TYPED_TABLE(ending_debris_3_path_data) },
	{ "ending_tower_blast_frames", TYPED_TABLE(ending_tower_blast_frames_data) },
	{ "ending_horizon_blast_frames", TYPED_TABLE(ending_horizon_blast_frames_data) },
	{ "ending_big_explosion_frames", TYPED_TABLE(ending_big_explosion_frames_data) },
	{ "ending_big_explosion_frames_2", TYPED_TABLE(ending_big_explosion_frames_2_data) },
	{ "stage_template_spawns", &stage_template_spawns_data },
	{ "stage_object_templates", &stage_object_templates_data },
	{ "ring_animation", TYPED_TABLE(ring_animation_data) },
	{ "ring_glint_animation", TYPED_TABLE(ring_glint_animation_data) },
	{ "ring_sparkle_animation", TYPED_TABLE(ring_sparkle_animation_data) },
	{ "stage_spawns_by_handler", &stage_spawns_by_handler_data },
	{ "spiked_roller_kinds", &spiked_roller_kinds_data },
	{ "spiked_roller_layouts", &spiked_roller_layouts_data },
	{ "spiked_roller_part_frames", &spiked_roller_part_frames_data },
	{ "catapult_launch_delays", &catapult_launch_delays_data },
	{ "object_pair_templates", TYPED_TABLE(object_pair_templates_data) },
	{ "stage_03_floor_block_kinds", &stage_03_floor_block_kinds_data },
	{ "spiked_roller_animation", TYPED_TABLE(spiked_roller_animation_data) },
	{ "spiked_roller_frames", &spiked_roller_frames_data },
	{ "spiked_roller_animation_speeds", &spiked_roller_animation_speeds_data },
	{ "spiked_roller_events", &spiked_roller_events_data },
	{ "roller_wall_fragment_count", &roller_wall_fragment_count_data },
	{ "roller_wall_fragments", &roller_wall_fragments_data },
	{ "spiked_roller_rumble_delays", &spiked_roller_rumble_delays_data },
	{ "flame_animation", TYPED_TABLE(flame_animation_data) },
	{ "fireball_animation", TYPED_TABLE(fireball_animation_data) },
	{ "fireball_emitter_lists", &fireball_emitter_lists_data },
	{ "fireball_types", &fireball_types_data },
	{ "blank_fireball_animation", TYPED_TABLE(blank_fireball_animation_data) },
	{ "boulder_animation", TYPED_TABLE(boulder_animation_data) },
	{ "door_fragments", &door_fragments_data },
	{ "door_roller_layout", &door_roller_layout_data },
	{ "object_steps", &object_steps_data },
	{ "floor_sign_sprites", &floor_sign_sprites_data },
	{ "screen_sign_kinds", &screen_sign_kinds_data },
	{ "object_kinds", TYPED_TABLE(object_kinds_data) },
	{ "sign_palette_lists", TYPED_TABLE(sign_palette_lists_data) },
	{ "cage_bar_animation", TYPED_TABLE(cage_bar_animation_data) },
	{ "bubble_animation", TYPED_TABLE(bubble_animation_data) },
	{ "bubble_heights", &bubble_heights_data },
	{ "pacer_end_positions", &pacer_end_positions_data },
	{ "opening_ground_animation", TYPED_TABLE(opening_ground_animation_data) },
	{ "opening_machine_landed_animation", TYPED_TABLE(opening_machine_landed_animation_data) },
	{ "opening_machine_fly_away_animation", TYPED_TABLE(opening_machine_fly_away_animation_data) },
	{ "opening_machine_leap_animation", TYPED_TABLE(opening_machine_leap_animation_data) },
	{ "how_to_play_button_hand_animation", TYPED_TABLE(how_to_play_button_hand_animation_data) },
	{ "how_to_play_button_hand_parts", TYPED_TABLE(how_to_play_button_hand_parts_data) },
	{ "how_to_play_trackball_animation", TYPED_TABLE(how_to_play_trackball_animation_data) },
	{ "how_to_play_button_presses", TYPED_TABLE(how_to_play_button_presses_data) },
	{ "machine_animation", TYPED_TABLE(machine_animation_data) },
	{ "machine_flame_animation", TYPED_TABLE(machine_flame_animation_data) },
	{ "machine_fire_script", TYPED_TABLE(machine_fire_script_data) },
	{ "spawns_with_next_handler", &machine_fireball_count_data },
	{ "fire_vent_list", TYPED_TABLE(fire_vent_list_data) },
	{ "fire_vent_blast_animation", TYPED_TABLE(fire_vent_blast_animation_data) },
	{ "fire_vent_glow_palettes", TYPED_TABLE(fire_vent_glow_palettes_data) },
	{ "fire_vent_blast_palettes", &fire_vent_blast_palettes_data },
	{ "scenery_sprite_kinds", &scenery_sprite_kinds_data },
	{ "eggman_speech_scripts", &eggman_speech_scripts_data },
	{ "ram_target_part_list_2", TYPED_TABLE(ram_target_part_list_2_data) },
	{ "ram_target_part_list_3", TYPED_TABLE(ram_target_part_list_3_data) },
	{ "scenery_sprite_palettes", TYPED_TABLE(scenery_sprite_palettes_data) },
	{ "ram_target_damage_script", &ram_target_damage_script_data },
	{ "ram_target_animation", TYPED_TABLE(ram_target_animation_data) },
	{ "ram_target_debris_count", &ram_target_debris_count_data },
	{ "ram_target_debris", &ram_target_debris_data },
	{ "ram_target_debris_animations", TYPED_TABLE(ram_target_debris_animations_data) },
	{ "group_leader_hold_records", &group_leader_hold_records_data },
	{ "collapsing_bridge_plank_animation", TYPED_TABLE(collapsing_bridge_plank_animation_data) },
	{ "burning_boulder_flame_layout", TYPED_TABLE(burning_boulder_flame_layout_data) },
	{ "burning_boulder_flame_animations", TYPED_TABLE(burning_boulder_flame_animations_data) },
	{ "burning_boulder_roll_animation", TYPED_TABLE(burning_boulder_roll_animation_data) },
	{ "falling_ember_speeds", TYPED_TABLE(falling_ember_speeds_data) },
	{ "falling_ember_animation", TYPED_TABLE(falling_ember_animation_data) },
	{ "falling_ember_slope_burst_animation", TYPED_TABLE(falling_ember_slope_burst_animation_data) },
	{ "falling_ember_burst_animation", TYPED_TABLE(falling_ember_burst_animation_data) },
	{ "burning_boulder_records", TYPED_TABLE(burning_boulder_records_data) },
	{ "burning_boulder_roll_rates", &burning_boulder_roll_rates_data },
	{ "seesaw_parts", TYPED_TABLE(seesaw_parts_data) },
	{ "seesaw_animation", TYPED_TABLE(seesaw_animation_data) },
	{ "scene_carrier_records", &scene_carrier_records_data },
	{ "fire_wall_parts", TYPED_TABLE(fire_wall_parts_data) },
	{ "fire_trench_flame_heights", &fire_trench_flame_heights_data },
	{ "fire_trench_flame_animation", TYPED_TABLE(fire_trench_flame_animation_data) },
	{ "ember_emitter_end_positions", &ember_emitter_end_positions_data },
	{ "bridge_fire_script", TYPED_TABLE(bridge_fire_script_data) },
	{ "lava_flow_animation", TYPED_TABLE(lava_flow_animation_data) },
	{ "lava_flow_parts", TYPED_TABLE(lava_flow_parts_data) },
	{ "lava_flow_script", TYPED_TABLE(lava_flow_script_data) },
	{ "lava_steam_animation", TYPED_TABLE(lava_steam_animation_data) },
	{ "lava_steam_puff_count", &lava_steam_puff_count_data },
	{ "lava_steam_puff_offsets", TYPED_TABLE(lava_steam_puff_offsets_data) },
	{ "lava_flame_animation", TYPED_TABLE(lava_flame_animation_data) },
	{ "lava_flame_animation_2", TYPED_TABLE(lava_flame_animation_2_data) },
	{ "fire_wall_animation", TYPED_TABLE(fire_wall_animation_data) },
	{ "icicle_dropper_records", &icicle_dropper_records_data },
	{ "icicle_dropper_scripts", &icicle_dropper_scripts_data },
	{ "ice_floor_floors", &ice_floor_floors_data },
	{ "icicle_crack_animation", TYPED_TABLE(icicle_crack_animation_data) },
	{ "sand_face_animation", TYPED_TABLE(sand_face_animation_data) },
	{ "sand_face_fall_animation", TYPED_TABLE(sand_face_fall_animation_data) },
	{ "sand_stream_frames", &sand_stream_frames_data },
	{ "sand_face_parts", TYPED_TABLE(sand_face_parts_data) },
	{ "sand_stream_parts", TYPED_TABLE(sand_stream_parts_data) },
	{ "sinkhole_animation", TYPED_TABLE(sinkhole_animation_data) },
	{ "rimmed_sinkhole_animation", TYPED_TABLE(rimmed_sinkhole_animation_data) },
	{ "sinkhole_growth_records", TYPED_TABLE(sinkhole_growth_records_data) },
	{ "quicksand_palettes", TYPED_TABLE(quicksand_palettes_data) },
	{ "tornado_column_animation", TYPED_TABLE(tornado_column_animation_data) },
	{ "tornado_column_top_frames", &tornado_column_top_frames_data },
	{ "tornado_records", &tornado_records_data },
	{ "tornado_kind_0_end_record", TYPED_TABLE(tornado_kind_0_end_record_data) },
	{ "tornado_hazard_lists", TYPED_TABLE(tornado_hazard_lists_data) },
	{ "quicksand_parts", TYPED_TABLE(quicksand_parts_data) },
	{ "quicksand_animation", TYPED_TABLE(quicksand_animation_data) },
	{ "tornado_whirlwind_lists", TYPED_TABLE(tornado_whirlwind_lists_data) },
	{ "sink_swirl_effects", &sink_swirl_effects_data },
	{ "fire_front_paths", &fire_front_paths_data },
	{ "biting_head_paths", &biting_head_paths_data },
	{ "biting_head_frames", &biting_head_frames_data },
	{ "biting_head_move_frames", &biting_head_move_frames_data },
	{ "biting_head_bite_steps", &biting_head_bite_steps_data },
	{ "biting_head_bite_step_records", TYPED_TABLE(biting_head_bite_step_records_data) },
	{ "biting_head_parts", TYPED_TABLE(biting_head_parts_data) },
	{ "biting_head_bounce", &biting_head_bounce_data },
	{ "biting_head_clip_entry", TYPED_TABLE(biting_head_clip_entry_data) },
	{ "brick_animations", TYPED_TABLE(brick_animations_data) },
	{ "brick_wall_bricks", &brick_wall_bricks_data },
	{ "brick_wall_brick_records", TYPED_TABLE(brick_wall_brick_records_data) },
	{ "brick_wall_dust", &brick_wall_dust_data },
	{ "brick_wall_dust_records", TYPED_TABLE(brick_wall_dust_records_data) },
	{ "brick_dust_animation", TYPED_TABLE(brick_dust_animation_data) },
	{ "saw_blade_animation", TYPED_TABLE(saw_blade_animation_data) },
	{ "saw_sparks_animation", TYPED_TABLE(saw_sparks_animation_data) },
	{ "rising_saw_paths", &rising_saw_paths_data },
	{ "saw_shaft_animation", TYPED_TABLE(saw_shaft_animation_data) },
	{ "grate_step_cut_animation", TYPED_TABLE(grate_step_cut_animation_data) },
	{ "grate_step_debris", &grate_step_debris_data },
	{ "grate_step_debris_animations", TYPED_TABLE(grate_step_debris_animations_data) },
	{ "geyser_animation", TYPED_TABLE(geyser_animation_data) },
	{ "geyser_jet_animation", TYPED_TABLE(geyser_jet_animation_data) },
	{ "geyser_row_patterns", &geyser_row_patterns_data },
	{ "geyser_fronts", &geyser_fronts_data },
	{ "geyser_lists", &geyser_lists_data },
	{ "waterfall_parts", TYPED_TABLE(waterfall_parts_data) },
	{ "waterfall_animation", TYPED_TABLE(waterfall_animation_data) },
	{ "river_raft_spawners", &river_raft_spawners_data },
	{ "river_raft_fall_animation", TYPED_TABLE(river_raft_fall_animation_data) },
	{ "river_raft_foam_animation", TYPED_TABLE(river_raft_foam_animation_data) },
	{ "river_raft_fall_palettes", &river_raft_fall_palettes_data },
	{ "stone_block_positions", &stone_block_positions_data },
	{ "geyser_line_starts", &geyser_line_starts_data },
	{ "geyser_line_scripts", TYPED_TABLE(geyser_line_scripts_data) },
	{ "geyser_burst_animation", TYPED_TABLE(geyser_burst_animation_data) },
	{ "geyser_burst_spray_animation", TYPED_TABLE(geyser_burst_spray_animation_data) },
	{ "propeller_machine_parts", TYPED_TABLE(propeller_machine_parts_data) },
	{ "propeller_machine_animation", TYPED_TABLE(propeller_machine_animation_data) },
	{ "propeller_machine_path", TYPED_TABLE(propeller_machine_path_data) },
	{ "barred_gate_animation", TYPED_TABLE(barred_gate_animation_data) },
	{ "scene_anchor_positions", &scene_anchor_positions_data },
	{ "railing_parts", TYPED_TABLE(railing_parts_data) },
	{ "direction_to_player_offsets", &direction_to_player_offsets_data },
	{ "explosion_frames", &explosion_frames_data },
	{ "debris_frames", &debris_frames_data },
	{ "text_frames", &text_frames_data },
	{ "ranking_letter_sprites", &ranking_letter_sprites_data },
	{ "ranking_entry_x", &ranking_entry_x_data },
	{ "ranking_entry_buttons", &ranking_entry_buttons_data },
	{ "ranking_rank_texts", TYPED_TABLE(ranking_rank_texts_data) },
	{ "countdown_second_texts", TYPED_TABLE(countdown_second_texts_data) },
	{ "out_of_rank_text", TYPED_TABLE(out_of_rank_text_data) },
	{ "default_ranking", &default_ranking_data },
	{ "ranking_row_numbers", TYPED_TABLE(ranking_row_numbers_data) },
	{ "ranking_portrait_frames", &ranking_portrait_frames_data },
	{ "ranking_portrait_palettes", &ranking_portrait_palettes_data },
	{ "ranking_name_sprites", &ranking_name_sprites_data },
	{ "ranking_stage_sprites", &ranking_stage_sprites_data },
	{ "chooser_idle_steps", &chooser_idle_steps_data },
	{ "chooser_portrait_frames", &chooser_portrait_frames_data },
	{ "chooser_portrait_palettes", &chooser_portrait_palettes_data },
	{ "chooser_x_by_player", &chooser_x_by_player_data },
	{ "chooser_button_bits", &chooser_button_bits_data },
	{ "character_taken_bits", &character_taken_bits_data },
	{ "chooser_player_labels", &chooser_player_labels_data },
	{ "character_name_sprites", &character_name_sprites_data },
	{ "join_chooser_portraits", &join_chooser_portraits_data },
	{ "join_chooser_palettes", &join_chooser_palettes_data },
	{ "chooser_voice_sounds", &chooser_voice_sounds_data },
	{ "player_select_title_palettes", &player_select_title_palettes_data },
	{ "wall_spawns", &wall_spawns_data },
	{ "wall_kinds", &wall_kinds_data },
	{ "falling_grate_animation", TYPED_TABLE(falling_grate_animation_data) },
	{ "object_group_spawns", &object_group_spawns_data },
	{ "stage_object_records", &stage_object_records_data },
	{ "lava_rock_parts", TYPED_TABLE(lava_rock_parts_data) },
	{ "lava_column_animation", TYPED_TABLE(lava_column_animation_data) },
	{ "lava_column_parts", TYPED_TABLE(lava_column_parts_data) },
	{ "lava_rock_glow_palettes", TYPED_TABLE(lava_rock_glow_palettes_data) },
	{ "group_slot_triggers", &group_slot_triggers_data },
	{ "ice_platform_piece_parts_2", TYPED_TABLE(ice_platform_falling_piece_parts_data) },
	{ "group_leader_data", &group_leader_data_data },
	{ "stage_record_spawns", &bridge_spawns_data },
	{ "stage_object_records_2", &bridge_plank_records_data },
	{ "rope_plank_animation", &rope_plank_animation_data },
	{ "rope_plank_animation_2", &rope_plank_animation_odd_data },
	{ "rope_plank_hitbox_size", &rope_plank_hitbox_size_data },
	{ "rope_bridge_rope_offsets", &rope_plank_rope_0_dx_data },
	{ "rope_bridge_rope_1_dy", &rope_bridge_rope_1_dy_data },
	{ "rope_bridge_rope_2_dx", &rope_bridge_rope_2_dx_data },
	{ "rope_bridge_rope_2_dy", &rope_bridge_rope_2_dy_data },
	{ "wide_rope_bridge_rope_offsets", &wide_rope_bridge_rope_offsets_data },
	{ "stage_00_rock_count", &stage_00_rock_count_data },
	{ "stage_00_rock_pieces", TYPED_TABLE(stage_00_rock_pieces_data) },
	{ "stage_00_platform_break_animation", TYPED_TABLE(stage_00_platform_break_animation_data) },
	{ "stage_00_geyser_animation", TYPED_TABLE(stage_00_geyser_animation_data) },
	{ "stage_00_geyser_column_sprites", &stage_00_geyser_column_sprites_data },
	{ "rock_debris_animations", TYPED_TABLE(rock_debris_animations_data) },
	{ "stage_00_geyser_speeds", TYPED_TABLE(stage_00_geyser_speeds_data) },
	{ "falling_rock_count", &falling_rock_count_data },
	{ "falling_rocks", TYPED_TABLE(falling_rocks_data) },
	{ "message_box_kinds", TYPED_TABLE(message_box_kinds_data) },
	{ "event_0f_messages", TYPED_TABLE(messages_mode_list_data) },
	{ "stage_06_lightning_strikes", TYPED_TABLE(stage_06_lightning_strikes_data) },
	{ "event_1a_scroll_script", TYPED_TABLE(event_1a_scroll_script_data) },
	{ "event_1a_first_scroll_mode", &event_1a_first_scroll_mode_data },
	{ "event_1a_first_scroll_speed", &event_1a_first_scroll_speed_data },
	{ "escape_countdown_digits", &escape_countdown_digits_data },
	{ "map_wipe_in_windows", TYPED_TABLE(map_wipe_in_windows_data) },
	{ "map_wipe_out_windows", TYPED_TABLE(map_wipe_out_windows_data) },
	{ "map_wipe_next_windows", TYPED_TABLE(map_wipe_next_windows_data) },
	{ "map_stage_positions", TYPED_TABLE(map_stage_positions_data) },
	{ "map_marker_layouts", TYPED_TABLE(map_marker_layouts_data) },
	{ "map_number_badge_sprites", &map_number_badge_sprites_data },
	{ "stage_map_markers", &stage_map_markers_data },
	{ "stage_map_trails", &stage_map_trails_data },
	{ "map_eggman_gesture_frames", &map_eggman_gesture_frames_data },
	{ "stage_map_icons", &stage_map_icons_data },
	{ "next_stage_map_icons", &next_stage_map_icons_data },
	{ "stage_map_sounds_1", &stage_map_sounds_1_data },
	{ "stage_map_sounds_2", &stage_map_sounds_2_data },
	{ "stage_map_sounds_3", &stage_map_sounds_3_data },
	{ "title_sonic_loop_frames", TYPED_TABLE(title_sonic_loop_frames_data) },
	{ "title_sonic_rise_heights", &title_sonic_rise_heights_data },
	{ "title_ray_frames", &title_ray_frames_data },
	{ "title_mighty_frames", &title_mighty_frames_data },
	{ "timed_spawns", TYPED_TABLE(timed_spawns_data) },
	{ "title_smoke_puff_frames", TYPED_TABLE(title_smoke_puff_frames_data) },
	{ "stage_ring_bonus_percents", &stage_ring_bonus_percents_data },
	{ "stage_ring_counts", &stage_ring_counts_data },
	{ "ring_tally_blink_palettes", &ring_tally_blink_palettes_data },
	{ "percent_digit_sprites", &percent_digit_sprites_data },
	{ "ring_tally_character_sounds", &ring_tally_character_sounds_data },
	{ "ring_tally_backdrop_palettes", &ring_tally_backdrop_palettes_data },
	{ "ring_tally_digits", &ring_tally_digits_data },
	{ "ring_tally_portraits", &ring_tally_portraits_data },
	{ "angle_octants", &angle_octants_data },
	{ "video_register_defaults", &video_setting_defaults_data },
	{ "attract_sound_mask", &attract_sound_mask_data },
	{ "sprite_control_init", TYPED_TABLE(sprite_control_init_data) },
	{ "sprite_list_header", &sprite_list_header_data },
	{ "sprite_buffer_swaps", &sprite_buffer_swaps_data },
	{ "line_direction_steps", &line_direction_steps_data },
	{ "eeprom_defaults", &eeprom_defaults_data },
	{ "default_settings", TYPED_TABLE(default_settings_data) },
	{ "ram_test_patterns", &ram_test_patterns_data },
	{ "rom_checksums", &rom_checksums_data },
	{ "rom_checksum_ic8", &rom_checksum_ic8_data },
	{ "common_start_prompt_texts", &common_start_prompt_texts_data },
	{ "start_prompt_texts", &start_prompt_texts_data },
	{ "common_start_prompt_position", &common_start_prompt_position_data },
	{ "start_prompt_positions_3p", &start_prompt_positions_3p_data },
	{ "start_prompt_position_p2", &start_prompt_position_p2_data },
	{ "start_prompt_position_p3", &start_prompt_position_p3_data },
	{ "start_prompt_positions_2p", &start_prompt_positions_2p_data },
	{ "common_credit_position", &common_credit_position_data },
	{ "credit_positions_3p", &credit_positions_3p_data },
	{ "credit_position_p2", &credit_position_p2_data },
	{ "credit_position_p3", &credit_position_p3_data },
	{ "credit_positions_2p", &credit_positions_2p_data },
	{ "stage_spawns_by_type", &stage_spawns_by_type_data },
	{ "sine_table", &sine_table_data },
	{ "cosine_table", &cosine_table_data },
	{ "sine_of_300", &sine_of_300_data },
	{ "cosine_of_300", &cosine_of_300_data },
	{ "angle_ratios", &angle_ratios_data },
	{ "text_font", TYPED_TABLE(text_font_data) },
	{ "ending_eggman_flight_path", TYPED_TABLE(ending_eggman_flight_path_data) },
	{ "fraction_slash_top_rows", &fraction_slash_top_rows_data },
	{ "fraction_slash_bottom_rows", &fraction_slash_bottom_rows_data },
	{ "warning_screen_text", TYPED_TABLE(warning_screen_text_data) },
	{ "default_palette_list", TYPED_TABLE(default_palette_list_data) },
	{ "tile_bank_1_palette_list", TYPED_TABLE(tile_bank_1_palette_list_data) },
	{ "tile_bank_0_palette_list", TYPED_TABLE(tile_bank_0_palette_list_data) },
	{ "stage_palettes", &stage_palettes_data },
	{ "stage_floor_blocks", &stage_floor_blocks_data },
	{ "no_floor_block", TYPED_TABLE(no_floor_block_data) },
	{ "floor_slopes", &floor_slopes_data },
	{ "floor_slope_factors", &floor_slope_factors_data },
	{ "floor_slope_direction_tables", &floor_slope_direction_tables_data },
	{ "slope_speed_direction_pairs", TYPED_TABLE(slope_speed_direction_pairs_data) },
	{ "floor_types", &floor_types_data },
	{ "stage_floor_block_bounds", &stage_floor_block_bounds_data },
	{ "sonic_standing_animations", TYPED_TABLE(sonic_standing_animations_data) },
	{ "mighty_standing_animations", TYPED_TABLE(mighty_standing_animations_data) },
	{ "ray_standing_animations", TYPED_TABLE(ray_standing_animations_data) },
	{ "sonic_walking_animations", TYPED_TABLE(sonic_walking_animations_data) },
	{ "mighty_walking_animations", TYPED_TABLE(mighty_walking_animations_data) },
	{ "ray_walking_animations", TYPED_TABLE(ray_walking_animations_data) },
	{ "sonic_running_animations", TYPED_TABLE(sonic_running_animations_data) },
	{ "mighty_running_animations", TYPED_TABLE(mighty_running_animations_data) },
	{ "ray_running_animations", TYPED_TABLE(ray_running_animations_data) },
	{ "sonic_running_fast_animations", TYPED_TABLE(sonic_running_fast_animations_data) },
	{ "mighty_running_fast_animations", TYPED_TABLE(mighty_running_fast_animations_data) },
	{ "ray_running_fast_animations", TYPED_TABLE(ray_running_fast_animations_data) },
	{ "sonic_alternate_run_animations", TYPED_TABLE(sonic_alternate_run_animations_data) },
	{ "mighty_alternate_run_animations", TYPED_TABLE(mighty_alternate_run_animations_data) },
	{ "ray_alternate_run_animations", TYPED_TABLE(ray_alternate_run_animations_data) },
	{ "sonic_attack_jump_animations", TYPED_TABLE(sonic_attack_jump_animations_data) },
	{ "sonic_plain_jump_animations", TYPED_TABLE(sonic_plain_jump_animations_data) },
	{ "mighty_attack_jump_animations", TYPED_TABLE(mighty_attack_jump_animations_data) },
	{ "mighty_plain_jump_animations", TYPED_TABLE(mighty_plain_jump_animations_data) },
	{ "ray_attack_jump_animations", TYPED_TABLE(ray_attack_jump_animations_data) },
	{ "ray_plain_jump_animations", TYPED_TABLE(ray_plain_jump_animations_data) },
	{ "teetering_animations", &teetering_animations_data },
	{ "sonic_near_edge_fall_animation", TYPED_TABLE(sonic_near_edge_fall_animation_data) },
	{ "mighty_near_edge_fall_animation", TYPED_TABLE(mighty_near_edge_fall_animation_data) },
	{ "ray_near_edge_fall_animation", TYPED_TABLE(ray_near_edge_fall_animation_data) },
	{ "sonic_far_edge_hang_animations", TYPED_TABLE(sonic_far_edge_hang_animations_data) },
	{ "sonic_near_edge_hang_animations", TYPED_TABLE(sonic_near_edge_hang_animations_data) },
	{ "mighty_far_edge_hang_animations", TYPED_TABLE(mighty_far_edge_hang_animations_data) },
	{ "mighty_near_edge_hang_animations", TYPED_TABLE(mighty_near_edge_hang_animations_data) },
	{ "ray_far_edge_hang_animations", TYPED_TABLE(ray_far_edge_hang_animations_data) },
	{ "ray_near_edge_hang_animations", TYPED_TABLE(ray_near_edge_hang_animations_data) },
	{ "sonic_climb_animation", TYPED_TABLE(sonic_climb_animation_data) },
	{ "sonic_climb_over_animation", TYPED_TABLE(sonic_climb_over_animation_data) },
	{ "sonic_climb_sideways_animation", TYPED_TABLE(sonic_climb_sideways_animation_data) },
	{ "mighty_climb_animation", TYPED_TABLE(mighty_climb_animation_data) },
	{ "mighty_climb_over_animation", TYPED_TABLE(mighty_climb_over_animation_data) },
	{ "mighty_climb_sideways_animation", TYPED_TABLE(mighty_climb_sideways_animation_data) },
	{ "ray_climb_animation", TYPED_TABLE(ray_climb_animation_data) },
	{ "ray_climb_over_animation", TYPED_TABLE(ray_climb_over_animation_data) },
	{ "ray_climb_sideways_animation", TYPED_TABLE(ray_climb_sideways_animation_data) },
	{ "sonic_skid_animations", TYPED_TABLE(sonic_skid_animations_data) },
	{ "mighty_skid_animations", TYPED_TABLE(mighty_skid_animations_data) },
	{ "ray_skid_animations", TYPED_TABLE(ray_skid_animations_data) },
	{ "sonic_hurt_animations", TYPED_TABLE(sonic_hurt_animations_data) },
	{ "mighty_hurt_animations", TYPED_TABLE(mighty_hurt_animations_data) },
	{ "ray_hurt_animations", TYPED_TABLE(ray_hurt_animations_data) },
	{ "sonic_shocked_animations", TYPED_TABLE(sonic_shocked_animations_data) },
	{ "mighty_shocked_animations", TYPED_TABLE(mighty_shocked_animations_data) },
	{ "ray_shocked_animations", TYPED_TABLE(ray_shocked_animations_data) },
	{ "attack_power_3_effect_animations", TYPED_TABLE(attack_power_3_effect_animations_data) },
	{ "attack_power_4_effect_animations", TYPED_TABLE(attack_power_4_effect_animations_data) },
	{ "sonic_bounce_records", &sonic_bounce_records_data },
	{ "ray_bounce_records", &ray_bounce_records_data },
	{ "mighty_bounce_records", &mighty_bounce_records_data },
	{ "sonic_drift_animation", TYPED_TABLE(sonic_drift_animation_data) },
	{ "drift_minus_x_start_animation", TYPED_TABLE(drift_minus_x_start_animation_data) },
	{ "drift_minus_x_animation", TYPED_TABLE(drift_minus_x_animation_data) },
	{ "drift_plus_x_start_animation", TYPED_TABLE(drift_plus_x_start_animation_data) },
	{ "drift_plus_x_animation", TYPED_TABLE(drift_plus_x_animation_data) },
	{ "ray_drift_animation", TYPED_TABLE(ray_drift_animation_data) },
	{ "mighty_drift_animation", TYPED_TABLE(mighty_drift_animation_data) },
	{ "sonic_geyser_hop_animation", TYPED_TABLE(sonic_geyser_hop_animation_data) },
	{ "ray_geyser_hop_animation", TYPED_TABLE(ray_geyser_hop_animation_data) },
	{ "mighty_geyser_hop_animation", TYPED_TABLE(mighty_geyser_hop_animation_data) },
	{ "sonic_shrink_away_animation", TYPED_TABLE(sonic_shrink_away_animation_data) },
	{ "ray_shrink_away_animation", TYPED_TABLE(ray_shrink_away_animation_data) },
	{ "mighty_shrink_away_animation", TYPED_TABLE(mighty_shrink_away_animation_data) },
	{ "sonic_state_1b_animation", TYPED_TABLE(sonic_short_animation_data) },
	{ "ray_state_1b_animation", TYPED_TABLE(ray_short_animation_data) },
	{ "mighty_state_1b_animation", TYPED_TABLE(mighty_short_animation_data) },
	{ "sonic_opening_run_animation", TYPED_TABLE(sonic_opening_run_animation_data) },
	{ "sonic_opening_voice_animation", TYPED_TABLE(sonic_opening_voice_animation_data) },
	{ "ray_opening_run_animation", TYPED_TABLE(ray_opening_run_animation_data) },
	{ "ray_opening_voice_animation", TYPED_TABLE(ray_opening_voice_animation_data) },
	{ "mighty_opening_run_animation", TYPED_TABLE(mighty_opening_run_animation_data) },
	{ "mighty_opening_voice_animation", TYPED_TABLE(mighty_opening_voice_animation_data) },
	{ "sonic_stuck_animation", TYPED_TABLE(sonic_stuck_animation_data) },
	{ "ray_stuck_animation", TYPED_TABLE(ray_stuck_animation_data) },
	{ "mighty_stuck_animation", TYPED_TABLE(mighty_stuck_animation_data) },
	{ "sonic_stuck_struggle_animations", &sonic_stuck_struggle_animations_data },
	{ "sonic_stuck_escape_animation", TYPED_TABLE(sonic_stuck_escape_animation_data) },
	{ "ray_stuck_struggle_animations", &ray_stuck_struggle_animations_data },
	{ "ray_stuck_escape_animation", TYPED_TABLE(ray_stuck_escape_animation_data) },
	{ "mighty_stuck_struggle_animations", &mighty_stuck_struggle_animations_data },
	{ "mighty_stuck_escape_animation", TYPED_TABLE(mighty_stuck_escape_animation_data) },
	{ "stuck_effect_animation", TYPED_TABLE(stuck_effect_animation_data) },
	{ "ledge_recover_headings", &ledge_recover_headings_data },
	{ "floor_type_player_states", &floor_type_player_states_data },
	{ "screen_edge_scroll_carry_flags", &screen_edge_scroll_carry_flags_data },
	{ "skid_dust_animation", TYPED_TABLE(skid_dust_animation_data) },
	{ "player_palette_lists", &player_palette_lists_data },
	{ "floor_block_side_codes", &floor_block_side_codes_data },
	{ "heading_speed_factors", &heading_speed_factors_data },
	{ "screen_edge_push_directions", &screen_edge_push_directions_data },
	{ "max_health_by_setting", &max_health_by_setting_data },
	{ "hud_gauge_positions_3p", &hud_gauge_positions_3p_data },
	{ "hud_gauge_positions_2p", &hud_gauge_positions_2p_data },
	{ "hud_portrait_positions_3p", &hud_portrait_positions_3p_data },
	{ "hud_portrait_positions_2p", &hud_portrait_positions_2p_data },
	{ "hud_portrait_sprites", &hud_portrait_sprites_data },
	{ "hud_stage_rings_positions", &hud_stage_rings_positions_data },
	{ "floor_1_facing_bases", &platform_run_facings_data },
	{ "shocked_palettes", &shocked_palettes_data },
	{ "fall_sprite_priorities", &fall_sprite_priorities_data },
	{ "hop_speeds_by_speed", &hop_speeds_by_speed_data },
	{ "shrink_away_positions", &shrink_away_positions_data },
	{ "hud_prompt_positions_3p", &hud_prompt_positions_3p_data },
	{ "hud_prompt_positions_2p", &hud_prompt_positions_2p_data },
	{ "hud_wait_text", TYPED_TABLE(hud_wait_text_data) },
	{ "hud_text_positions_3p", &hud_text_positions_3p_data },
	{ "hud_text_positions_2p", &hud_text_positions_2p_data },
	{ "hud_message_blank_text", TYPED_TABLE(hud_message_blank_text_data) },
	{ "opening_scene_player_positions", &opening_scene_player_positions_data },
	{ "attack_text", TYPED_TABLE(attack_text_data) },
	{ "sinking_shadow_animation", TYPED_TABLE(sinking_shadow_animation_data) },
	{ "player_state_stops_move", &player_state_stops_move_data },
	{ "stage_player_entries", &stage_player_entries_data },
	{ "sonic_floor_8_ride_animation", TYPED_TABLE(sonic_floor_8_ride_animation_data) },
	{ "ray_floor_8_ride_animation", TYPED_TABLE(ray_floor_8_ride_animation_data) },
	{ "mighty_floor_8_ride_animation", TYPED_TABLE(mighty_floor_8_ride_animation_data) },
	{ "sonic_floor_8_landing_animation", TYPED_TABLE(sonic_floor_8_landing_animation_data) },
	{ "ray_floor_8_landing_animation", TYPED_TABLE(ray_floor_8_landing_animation_data) },
	{ "mighty_floor_8_landing_animation", TYPED_TABLE(mighty_floor_8_landing_animation_data) },
	{ "hud_continue_positions_3p", &hud_continue_positions_3p_data },
	{ "hud_continue_positions_2p", &hud_continue_positions_2p_data },
	{ "hud_continue_text", TYPED_TABLE(hud_continue_text_data) },
	{ "hud_game_over_positions_3p", &hud_game_over_positions_3p_data },
	{ "hud_game_over_positions_2p", &hud_game_over_positions_2p_data },
	{ "hud_game_over_text", TYPED_TABLE(hud_game_over_text_data) },
	{ "hud_ring_count_blank_text", TYPED_TABLE(hud_ring_count_blank_text_data) },
	{ "hud_ring_count_positions_3p", &hud_ring_count_positions_3p_data },
	{ "hud_ring_count_positions_2p", &hud_ring_count_positions_2p_data },
	{ "stage_goals", &stage_goals_data },
	{ "stage_goal_exit_paths", &stage_goal_exit_paths_data },
	{ "sonic_stun_recover_animation", TYPED_TABLE(sonic_stun_recover_animation_data) },
	{ "ray_stun_recover_animation", TYPED_TABLE(ray_stun_recover_animation_data) },
	{ "mighty_stun_recover_animation", TYPED_TABLE(mighty_stun_recover_animation_data) },
	{ "ray_stunned_animation", TYPED_TABLE(ray_stunned_animation_data) },
	{ "tumble_effect_y_offsets", &tumble_effect_y_offsets_data },
	{ "tumble_effect_depth_offsets", &tumble_effect_depth_offsets_data },
	{ "blown_away_effect_animation", TYPED_TABLE(blown_away_effect_animation_data) },
	{ "tumble_effect_animation", TYPED_TABLE(tumble_effect_animation_data) },
	{ "sonic_tumble_animations", TYPED_TABLE(sonic_tumble_animations_data) },
	{ "ray_tumble_animations", TYPED_TABLE(ray_tumble_animations_data) },
	{ "mighty_tumble_animations", TYPED_TABLE(mighty_tumble_animations_data) },
	{ "sonic_knocked_out_animations", TYPED_TABLE(sonic_knocked_out_animations_data) },
	{ "ray_knocked_out_animations", TYPED_TABLE(ray_knocked_out_animations_data) },
	{ "mighty_knocked_out_animations", TYPED_TABLE(mighty_knocked_out_animations_data) },
	{ "sonic_seesaw_launch_animation", TYPED_TABLE(sonic_seesaw_launch_animation_data) },
	{ "ray_seesaw_launch_animation", TYPED_TABLE(ray_seesaw_launch_animation_data) },
	{ "mighty_seesaw_launch_animation", TYPED_TABLE(mighty_seesaw_launch_animation_data) },
	{ "sonic_trapped_animation", TYPED_TABLE(sonic_trapped_animation_data) },
	{ "ray_trapped_animation", TYPED_TABLE(ray_trapped_animation_data) },
	{ "mighty_trapped_animation", TYPED_TABLE(mighty_trapped_animation_data) },
	{ "sonic_trap_struggle_animations", &sonic_trap_struggle_animations_data },
	{ "ray_trap_struggle_animations", &ray_trap_struggle_animations_data },
	{ "mighty_trap_struggle_animations", &mighty_trap_struggle_animations_data },
	{ "sonic_pit_sinking_animation", TYPED_TABLE(sonic_pit_sinking_animation_data) },
	{ "ray_pit_sinking_animation", TYPED_TABLE(ray_pit_sinking_animation_data) },
	{ "mighty_pit_sinking_animation", TYPED_TABLE(mighty_pit_sinking_animation_data) },
	{ "pit_sinking_shadow_animation", TYPED_TABLE(pit_sinking_shadow_animation_data) },
	{ "edge_voice_scroll_ranges", &edge_voice_scroll_ranges_data },
	{ "stage_restart_points", &stage_restart_points_data },
	{ "player_path_offsets", &player_path_offsets_data },
	{ "sound_commands", &sound_commands_data },
	{ "bookkeeping_defaults", &bookkeeping_defaults_data },
	{ "starting_health_by_vitality", &starting_health_by_vitality_data },
	{ "test_menu_cursor_positions", &test_menu_cursor_positions_data },
	{ "game_assignments_cursor_positions", &game_assignments_cursor_positions_data },
	{ "coin_assignments_cursor_positions", &coin_assignments_cursor_positions_data },
	{ "coin_manual_cursor_positions", &coin_manual_cursor_positions_data },
	{ "bookkeeping_cursor_positions", &bookkeeping_cursor_positions_data },
	{ "backup_clear_cursor_positions", &backup_clear_cursor_positions_data },
	{ "test_menu_text", TYPED_TABLE(test_menu_text_data) },
	{ "individual_mode_text", TYPED_TABLE(individual_mode_text_data) },
	{ "test_menu_output_test_text", TYPED_TABLE(test_menu_output_test_text_data) },
	{ "continue_mode_text", TYPED_TABLE(continue_mode_text_data) },
	{ "test_cursor_arrow", &test_cursor_arrow_data },
	{ "test_cursor_space", &test_cursor_space_data },
	{ "sound_test_text", TYPED_TABLE(sound_test_text_data) },
	{ "crt_test_color_bars", TYPED_TABLE(crt_test_color_bars_data) },
	{ "crt_test_border_lines", &crt_test_border_lines_data },
	{ "crt_test_1_text", TYPED_TABLE(crt_test_1_text_data) },
	{ "crt_test_2_text", TYPED_TABLE(crt_test_2_text_data) },
	{ "game_assignments_text", TYPED_TABLE(game_assignments_text_data) },
	{ "monitor_flip_normal_text", TYPED_TABLE(monitor_flip_normal_text_data) },
	{ "monitor_flip_reverse_text", TYPED_TABLE(monitor_flip_reverse_text_data) },
	{ "cabinet_type_texts", &cabinet_type_texts_data },
	{ "moving_seat_erase_text", TYPED_TABLE(moving_seat_erase_text_data) },
	{ "advertise_sound_off_text", TYPED_TABLE(advertise_sound_off_text_data) },
	{ "advertise_sound_on_text", TYPED_TABLE(advertise_sound_on_text_data) },
	{ "start_button_use_text", TYPED_TABLE(start_button_use_text_data) },
	{ "start_button_no_use_text", TYPED_TABLE(start_button_no_use_text_data) },
	{ "moving_seat_use_text", TYPED_TABLE(moving_seat_use_text_data) },
	{ "moving_seat_no_use_text", TYPED_TABLE(moving_seat_no_use_text_data) },
	{ "vitality_setting_numbers", &vitality_setting_numbers_data },
	{ "output_test_seat_text", TYPED_TABLE(output_test_seat_text_data) },
	{ "output_test_no_use_text", TYPED_TABLE(output_test_no_use_text_data) },
	{ "output_test_text", TYPED_TABLE(output_test_text_data) },
	{ "output_test_1p_on_text", TYPED_TABLE(output_test_1p_on_text_data) },
	{ "output_test_1p_off_text", TYPED_TABLE(output_test_1p_off_text_data) },
	{ "output_test_2p_on_text", TYPED_TABLE(output_test_2p_on_text_data) },
	{ "output_test_2p_off_text", TYPED_TABLE(output_test_2p_off_text_data) },
	{ "credits_to_start_texts", &credits_to_start_texts_data },
	{ "coins_per_credit_texts", &coins_per_credit_texts_data },
	{ "bonus_adder_texts", &bonus_adder_texts_data },
	{ "coin_setting_texts", &coin_setting_texts_data },
	{ "coin_setting_texts_individual", &coin_setting_texts_individual_data },
	{ "individual_coin_setting_numbers", &individual_coin_setting_numbers_data },
	{ "coin_setting_values", &coin_setting_values_data },
	{ "chute_1_credit_cell_positions", &chute_1_credit_cell_positions_data },
	{ "chute_2_credit_cell_positions", &chute_2_credit_cell_positions_data },
	{ "input_test_start_erase_text", TYPED_TABLE(input_test_start_erase_text_data) },
	{ "input_test_text_3p", TYPED_TABLE(input_test_text_3p_data) },
	{ "input_test_text", TYPED_TABLE(input_test_text_data) },
	{ "input_test_chute_3_text", TYPED_TABLE(input_test_chute_3_text_data) },
	{ "input_test_chute_2_text", TYPED_TABLE(input_test_chute_2_text_data) },
	{ "input_test_bits_3p", &input_test_bits_3p_data },
	{ "input_test_bits_2p", &input_test_bits_2p_data },
	{ "input_test_bits_no_start_3p", &input_test_bits_no_start_3p_data },
	{ "input_test_bits_no_start_2p", &input_test_bits_no_start_2p_data },
	{ "input_test_on_texts_3p", &input_test_on_texts_3p_data },
	{ "input_test_on_texts_2p", &input_test_on_texts_2p_data },
	{ "input_test_on_texts_no_start_3p", &input_test_on_texts_no_start_3p_data },
	{ "input_test_on_texts_no_start_2p", &input_test_on_texts_no_start_2p_data },
	{ "input_test_off_texts_3p", &input_test_off_texts_3p_data },
	{ "input_test_off_texts_2p", &input_test_off_texts_2p_data },
	{ "input_test_off_texts_no_start_3p", &input_test_off_texts_no_start_3p_data },
	{ "input_test_off_texts_no_start_2p", &input_test_off_texts_no_start_2p_data },
	{ "input_test_coin_1_on_text", TYPED_TABLE(input_test_coin_1_on_text_data) },
	{ "input_test_coin_1_off_text", TYPED_TABLE(input_test_coin_1_off_text_data) },
	{ "input_test_coin_2_on_text", TYPED_TABLE(input_test_coin_2_on_text_data) },
	{ "input_test_coin_2_off_text", TYPED_TABLE(input_test_coin_2_off_text_data) },
	{ "input_test_coin_3_on_text", TYPED_TABLE(input_test_coin_3_on_text_data) },
	{ "input_test_coin_3_off_text", TYPED_TABLE(input_test_coin_3_off_text_data) },
	{ "input_test_trackball_1_good_text", TYPED_TABLE(input_test_trackball_1_good_text_data) },
	{ "input_test_trackball_2_good_text", TYPED_TABLE(input_test_trackball_2_good_text_data) },
	{ "input_test_trackball_3_good_text", TYPED_TABLE(input_test_trackball_3_good_text_data) },
	{ "input_test_cursor_top_limits", &input_test_cursor_top_limits_data },
	{ "input_test_cursor_bottom_limits", &input_test_cursor_bottom_limits_data },
	{ "backup_clear_text", TYPED_TABLE(backup_clear_text_data) },
	{ "backup_clear_done_text", TYPED_TABLE(backup_clear_done_text_data) },
	{ "backup_clear_completed_text", TYPED_TABLE(backup_clear_completed_text_data) },
	{ "memory_test_text", TYPED_TABLE(memory_test_text_data) },
	{ "memory_test_done_text", TYPED_TABLE(memory_test_done_text_data) },
	{ "memory_test_error_text", TYPED_TABLE(memory_test_error_text_data) },
	{ "memory_test_dashes_text", TYPED_TABLE(memory_test_dashes_text_data) },
	{ "memory_test_result_texts", TYPED_TABLE(memory_test_result_texts_data) },
	{ "memory_test_good_offsets", &memory_test_good_offsets_data },
	{ "memory_test_bad_offsets", &memory_test_bad_offsets_data },
	{ "eeprom_caution_text", TYPED_TABLE(eeprom_caution_text_data) },
	{ "small_large_texts", &small_large_texts_data },
	{ "attract_demo_1_inputs", TYPED_TABLE(attract_demo_1_inputs_data) },
	{ "attract_demo_2_inputs", TYPED_TABLE(attract_demo_2_inputs_data) },
	{ "stage_0c_far_layer_script", TYPED_TABLE(stage_0c_far_layer_script_data) },
	{ "stage_0d_far_layer_script", TYPED_TABLE(stage_0d_far_layer_script_data) },
	{ "stage_0e_far_layer_script", TYPED_TABLE(stage_0e_far_layer_script_data) },
	{ "stage_0f_far_layer_script", TYPED_TABLE(stage_0f_far_layer_script_data) },
	{ "clear_tile_page_00_script", TYPED_TABLE(clear_tile_page_00_script_data) },
	{ "clear_tile_page_03_script", TYPED_TABLE(clear_tile_page_03_script_data) },
	{ "clear_tile_page_0a_script", TYPED_TABLE(clear_tile_page_0a_script_data) },
	{ "clear_tile_page_0b_script", TYPED_TABLE(clear_tile_page_0b_script_data) },
	{ "clear_tile_page_0c_script", TYPED_TABLE(clear_tile_page_0c_script_data) },
	{ "clear_tile_page_0d_script", TYPED_TABLE(clear_tile_page_0d_script_data) },
	{ "clear_tile_page_0f_script", TYPED_TABLE(clear_tile_page_0f_script_data) },
	{ "clear_tile_page_10_script", TYPED_TABLE(clear_tile_page_10_script_data) },
	{ "clear_tile_page_11_script", TYPED_TABLE(clear_tile_page_11_script_data) },
	{ "clear_tile_page_12_script", TYPED_TABLE(clear_tile_page_12_script_data) },
	{ "clear_tile_page_05_script", TYPED_TABLE(clear_tile_page_05_script_data) },
	{ "clear_tile_page_06_script", TYPED_TABLE(clear_tile_page_06_script_data) },
	{ "clear_tile_page_07_script", TYPED_TABLE(clear_tile_page_07_script_data) },
	{ "clear_tile_page_08_script", TYPED_TABLE(clear_tile_page_08_script_data) },
	{ "stage_00_tower_top_page_1_script", TYPED_TABLE(stage_00_tower_top_page_1_script_data) },
	{ "stage_00_tower_top_page_3_script", TYPED_TABLE(stage_00_tower_top_page_3_script_data) },
	{ "stage_00_tower_top_page_0_script", TYPED_TABLE(stage_00_tower_top_page_0_script_data) },
	{ "stage_00_tower_top_page_2_script", TYPED_TABLE(stage_00_tower_top_page_2_script_data) },
	{ "stage_00_exit_tower_wall_script", TYPED_TABLE(stage_00_exit_tower_wall_script_data) },
	{ "stage_00_exit_beam_script", TYPED_TABLE(stage_00_exit_beam_script_data) },
	{ "stage_00_exit_beam_end_script", TYPED_TABLE(stage_00_exit_beam_end_script_data) },
	{ "stage_00_exit_zoom_page_0_script", TYPED_TABLE(stage_00_exit_zoom_page_0_script_data) },
	{ "stage_00_exit_zoom_page_1_script", TYPED_TABLE(stage_00_exit_zoom_page_1_script_data) },
	{ "stage_00_exit_zoom_page_2_script", TYPED_TABLE(stage_00_exit_zoom_page_2_script_data) },
	{ "cloudy_horizon_script", TYPED_TABLE(cloudy_horizon_script_data) },
	{ "stage_06_island_tower_script", TYPED_TABLE(stage_06_island_tower_script_data) },
	{ "stage_06_upper_jaw_script", TYPED_TABLE(stage_06_upper_jaw_script_data) },
	{ "stage_06_lower_jaw_script", TYPED_TABLE(stage_06_lower_jaw_script_data) },
	{ "stage_06_forest_script", TYPED_TABLE(stage_06_forest_script_data) },
	{ "stage_00_coast_script", TYPED_TABLE(stage_00_coast_script_data) },
	{ "stage_00_horizon_script", TYPED_TABLE(stage_00_horizon_script_data) },
	{ "blue_sky_script", TYPED_TABLE(blue_sky_script_data) },
	{ "aerial_city_script", TYPED_TABLE(aerial_city_script_data) },
	{ "default_far_layer_script", TYPED_TABLE(default_far_layer_script_data) },
	{ "stage_04_far_layer_script", TYPED_TABLE(stage_04_far_layer_script_data) },
	{ "stage_04_far_layer_fill_script", TYPED_TABLE(stage_04_far_layer_fill_script_data) },
	{ "map_monitor_script", TYPED_TABLE(map_monitor_script_data) },
	{ "map_eggman_head_script", TYPED_TABLE(map_eggman_head_script_data) },
	{ "stage_0a_far_layer_script", TYPED_TABLE(stage_0a_far_layer_script_data) },
	{ "stage_10_far_layer_script", TYPED_TABLE(stage_10_far_layer_script_data) },
	{ "ending_eggman_machine_script", TYPED_TABLE(ending_eggman_machine_script_data) },
	{ "ending_stripes_script", TYPED_TABLE(ending_stripes_script_data) },
	{ "sonic_head_pattern_script", TYPED_TABLE(sonic_head_pattern_script_data) },
	{ "ending_logo_script", TYPED_TABLE(ending_logo_script_data) },
	{ "ending_bars_script", TYPED_TABLE(ending_bars_script_data) },
	{ "winners_dont_use_drugs_script", TYPED_TABLE(winners_dont_use_drugs_script_data) },
	{ "recycle_it_script", TYPED_TABLE(recycle_it_script_data) },
	{ "stage_08_far_layer_script", TYPED_TABLE(stage_08_far_layer_script_data) },
	{ "title_sky_script", TYPED_TABLE(title_sky_script_data) },
	{ "title_waving_background_script", TYPED_TABLE(title_waving_background_script_data) },
	{ "title_copyright_text", &title_copyright_text_data },
	{ "geyser_row_delays", &geyser_row_delays_data },
	{ "wall_editor_far_label", &wall_editor_far_label_data },
	{ "wall_editor_near_label", &wall_editor_near_label_data },
	{ "map_marker_blink_sprites", &map_marker_blink_sprites_data },
	{ "title_sky_cycle_palettes", &title_sky_cycle_palettes_data },
	{ "stage_04_cycle_palettes", &stage_04_cycle_palettes_data },
	{ "stage_09_cycle_palettes", &stage_09_cycle_palettes_data },
	{ "stage_06_cycle_palettes_0", &stage_06_cycle_palettes_0_data },
	{ "stage_06_cycle_palettes_1", &stage_06_cycle_palettes_1_data },
	{ "stage_0a_cycle_palettes_1", &stage_0a_cycle_palettes_1_data },
	{ "stage_0a_cycle_palettes_0", &stage_0a_cycle_palettes_0_data },
	{ "stage_0c_cycle_palettes", &stage_0c_cycle_palettes_data },
	{ "stage_0d_0e_cycle_palettes", &stage_0d_0e_cycle_palettes_data },
	{ "stage_0f_cycle_palettes_0", &stage_0f_cycle_palettes_0_data },
	{ "stage_0f_cycle_palettes_1", &stage_0f_cycle_palettes_1_data },
	{ "stage_10_cycle_palettes_0", &stage_10_cycle_palettes_0_data },
	{ "stage_10_cycle_palettes_1", &stage_10_cycle_palettes_1_data },
	{ "ending_eggman_cycle_palettes", &ending_eggman_cycle_palettes_data },
	{ "blank_tile_set_lists", &blank_tile_set_lists_data },
	{ "object_types", &object_types_data },
	{ "bookkeeping_chute_3_erase_text", &bookkeeping_chute_3_erase_text_data },
	{ "bookkeeping_text", &bookkeeping_text_data },
	{ "chute_1_coin_text", &chute_1_coin_text_data },
	{ "chute_1_coins_text", &chute_1_coins_text_data },
	{ "chute_2_coin_text", &chute_2_coin_text_data },
	{ "chute_2_coins_text", &chute_2_coins_text_data },
	{ "coin_assignments_common_text", &coin_assignments_common_text_data },
	{ "coin_assignments_text", &coin_assignments_text_data },
	{ "coin_chute_2_label_erase_text", &coin_chute_2_label_erase_text_data },
	{ "coin_chute_labels_text", &coin_chute_labels_text_data },
	{ "coin_chute_type_common_text", &coin_chute_type_common_text_data },
	{ "coin_chute_type_individual_text", &coin_chute_type_individual_text_data },
	{ "coin_credit_rows_erase_text", &coin_credit_rows_erase_text_data },
	{ "coin_manual_page_common_text", &coin_manual_page_common_text_data },
	{ "coin_manual_page_text", &coin_manual_page_text_data },
	{ "coin_setting_erase_text", &coin_setting_erase_text_data },
	{ "coin_setting_number_erase_text", &coin_setting_number_erase_text_data },
	{ "coin_setting_number_manual_text", &coin_setting_number_manual_text_data },
	{ "coin_setting_text_1", &coin_setting_text_1_data },
	{ "coin_setting_text_1_individual", &coin_setting_text_1_individual_data },
	{ "coin_setting_text_manual", &coin_setting_text_manual_data },
	{ "coin_setting_text_manual_individual", &coin_setting_text_manual_individual_data },
	{ "credits_label_text", &credits_label_text_data },
	{ "fraction_digit_font", &fraction_digit_font_data },
	{ "free_play_text", &free_play_text_data },
	{ "two_credits_one_play_text", &two_credits_one_play_text_data },
	{ "sprite_frame_records", &sprite_frame_records_data },
};

const size_t game_table_count = sizeof game_tables / sizeof game_tables[0];

/* the game's first function */
void game_entry(void)
{
	reset();
}
