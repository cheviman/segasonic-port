/**
 *    Name:        table.c
 *    Description: the variables the whole program shares, the functions the state names by number, and the game's first function
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"
#include "records.h"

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

const uint8_t *attract_sequence;
const struct video_mixing_table *mixer_defaults;
const struct object_start_list *player_objects;
const struct object_start_list *player_restart_objects;
const uint8_t *bridge_sag_curve;
const struct stage_event *const *stage_events;
const struct stage_link_point *const *stage_link_points;
const uint8_t *stage_select_mode_text;
const uint8_t *stage_number_text;
const uint8_t *continue_text;
const struct string_record *game_over_string;
const struct string_record *you_failed_string;
const uint16_t *stage_order;
const uint16_t *stage_select_cleared_values;
const uint8_t *stage_start_sounds;
const struct layer_blend_list *const *stage_layer_blending;
const struct stage_name_banner *const *stage_name_banners;
const uint16_t *cleared_banner_x;
const uint16_t *cleared_banner_y;
const struct frame_animation *cleared_banner_animation;
const struct frame_animation *banner_letter_animation;
const struct frame_animation *banner_sparkle_animation;
const uint8_t *slow_floor_run_steps;
const struct frame_animation *player_effect_animation;
const struct frame_animation *floor_8_idle_animation_sonic;
const struct frame_animation *floor_8_escape_animation_sonic;
const struct frame_animation *floor_8_idle_animation_ray;
const struct frame_animation *floor_8_escape_animation_ray;
const struct frame_animation *floor_8_idle_animation_mighty;
const struct frame_animation *floor_8_escape_animation_mighty;
const struct frame_animation *flail_animation_sonic;
const struct frame_animation *flail_animation_ray;
const struct frame_animation *flail_animation_mighty;
const struct frame_animation *object_climb_animation_sonic;
const struct frame_animation *object_climb_animation_ray_2;
const struct frame_animation *object_climb_animation_ray;
const struct frame_animation *object_climb_animation_mighty;
const uint16_t *hud_name_positions_3p;
const uint16_t *hud_name_positions_2p;
const uint8_t *hud_mighty_name_text;
const struct hud_step_list *hud_gauge_ring_palettes;
const struct hud_step_list *hud_gauge_hit_palettes;
const struct hud_step_list *hud_gauge_low_health_palettes;
const struct hud_step_list *hud_portrait_hurt_palettes_sonic;
const struct hud_step_list *hud_portrait_hurt_palettes_ray;
const struct hud_step_list *hud_portrait_hurt_palettes_mighty;
const struct hud_step_list *hud_portrait_low_health_palettes_sonic;
const struct hud_step_list *hud_portrait_low_health_palettes_ray;
const struct hud_step_list *hud_portrait_low_health_palettes_mighty;
const uint8_t *hud_no_continue_text;
const int16_t *sink_depth_limits;
const struct frame_animation *climb_zone_effect_animation;
const struct frame_animation *intro_marker_animation;
const uint8_t *spike_panel_frame_sequence;
const uint16_t *spike_panel_step_durations;
const struct spike_panel_screen_offset *spike_panel_head_offsets;
const uint16_t *spike_panel_head_sprites;
const struct spike_panel_part_offset *spike_panel_part_1_offsets;
const uint16_t *spike_panel_part_1_sprite_flags;
const uint16_t *spike_panel_part_1_sprites;
const struct spike_panel_screen_offset *spike_panel_part_2_offsets;
const uint16_t *spike_panel_part_2_sprites;
const uint8_t *electric_pole_rise_frames;
const uint16_t *electric_pole_sprites;
const uint16_t *electric_pole_front_spark_sprites;
const uint16_t *electric_pole_side_spark_sprites;
const int16_t *electric_pole_side_spark_offsets_x;
const struct metal_wall_parts *metal_wall_parts;
const uint16_t *metal_wall_sprites;
const uint16_t *metal_wall_dust_sprites;
const uint8_t *metal_wall_damage_frames;
const uint16_t *flame_machine_capsule_sprites;
const uint16_t *flame_machine_hit_palettes;
const uint16_t *flame_machine_rod_sprites;
const struct flame_machine_offset *flame_machine_back_wall_offsets;
const uint8_t *flame_machine_back_wall_frames;
const uint16_t *flame_machine_arm_sprites;
const uint16_t *flame_machine_arm_part_sprites;
const uint8_t *flame_machine_arm_frames;
const struct flame_machine_arm_sway *flame_machine_arm_sway_offsets;
const uint16_t *flame_machine_cannon_hit_palettes;
const struct flame_machine_offset *flame_machine_flame_offsets;
const uint8_t *flame_machine_flame_frames;
const uint16_t *flame_machine_flame_sprites;
const uint16_t *flame_machine_flame_shadow_sprites;
const uint16_t *flame_machine_flame_directions;
const uint16_t *spiked_disc_sprites;
const struct spiked_disc_hold_offset *spiked_disc_hold_offsets;
const uint16_t *treadmill_belt_sprites;
const uint32_t *treadmill_lift_forces;
const uint16_t *treadmill_roller_sprites;
const uint16_t *treadmill_roller_part_sprites;
const uint16_t *flame_jet_nozzle_sprites;
const uint16_t *flame_jet_flame_sprites;
const uint16_t *push_crate_break_sprites;
const uint32_t *push_crate_push_angles;
const uint16_t *ice_launcher_sprites;
const uint16_t *ice_launcher_frame_durations;
const uint16_t *ice_cube_speeds;
const uint8_t *ice_launcher_frames;
const struct hitbox_size_pair *ice_launcher_hitbox_sizes;
const struct hitbox_offset_pair *ice_launcher_hitbox_offsets;
const uint8_t *wall_pad_frames;
const uint16_t *wall_pad_sprites;
const uint16_t *wall_pad_frame_durations;
const uint16_t *whirlwind_sprites;
const uint16_t *whirlwind_vanish_sprites;
const uint16_t *centipede_head_frames;
const uint16_t *sand_puff_frames;
const uint16_t *centipede_tail_frames;
const uint16_t *crawler_head_frames;
const uint16_t *crawler_tail_frames;
const struct crawler_walk_row *crawler_walk_steps;
const uint16_t *crawler_segment_frames;
const struct hitbox_size_and_offset *crawler_collision_boxes;
const struct crawler_piece_offset *crawler_segment_offsets;
const struct crawler_piece_offset *crawler_tail_offsets;
const struct crawler_piece_offset *crawler_head_offsets;
const uint16_t *eggman_booth_frames;
const uint8_t *eggman_booth_frame_durations;
const uint8_t *eggman_booth_steps;
const uint16_t *wall_piece_frames;
const struct hitbox_size_and_offset *wall_piece_boxes;
const uint16_t (*shaking_block_frames)[3];
const struct hitbox_size_and_offset *shaking_block_boxes;
const uint16_t *sand_rock_crumble_frames;
const uint16_t *snow_mound_burst_frames;
const uint16_t *rock_wall_break_frames;
const uint16_t *rock_wall_sparkle_frames;
const uint8_t *rock_wall_glint_steps;
const uint16_t *rock_wall_glint_frames;
const uint8_t *eggman_teleport_steps;
const uint16_t *eggman_teleport_frames;
const uint16_t *eggman_teleport_durations;
const uint16_t *sand_arch_spray_frames;
const struct fence_offset *fence_post_offsets;
const struct fence_post_box *fence_post_boxes;
const struct fence_post_box_offset *fence_post_box_offsets;
const uint16_t *fence_arc_flags;
const struct fence_offset *fence_arc_offsets;
const uint16_t *fence_arc_frames;
const uint16_t *mine_bubble_frames;
const uint16_t *mine_bubble_frames_middle;
const uint8_t *mine_sink_steps;
const uint16_t *mine_frames;
const uint16_t *underwater_explosion_frames;
const uint8_t *underwater_explosion_durations;
const uint8_t *mine_flash_steps;
const uint16_t *mine_flash_palettes;
const uint16_t *mine_splash_frames;
const uint16_t *mine_splash_spray_frames;
const uint8_t *eggman_talk_steps;
const uint16_t *eggman_press_durations;
const uint16_t *eggman_talk_frames;
const uint16_t *eggman_press_frames;
const uint16_t *eggman_run_frames;
const uint8_t *eggman_scene_texts;
const uint16_t *eggman_scene_text_durations;
const uint16_t *eggman_scene_sounds;
const uint8_t *button_box_steps;
const uint16_t *button_box_durations;
const uint16_t *button_box_frames;
const uint8_t *lid_trap_close_steps;
const uint16_t *lid_trap_lid_frames;
const uint16_t *turtle_swim_frames;
const uint8_t *turtle_head_steps;
const uint16_t *turtle_head_frames;
const uint16_t *turtle_swim_speeds;
const uint16_t *eel_head_frames;
const uint16_t *eel_head_retract_frames;
const uint16_t *eel_head_extend_frames;
const uint16_t *eel_part_frames;
const uint8_t *eel_part_steps;
const uint16_t *eel_inner_part_frames;
const uint16_t *breakable_panel_break_frames;
const uint8_t *breakable_panel_glow_steps;
const uint16_t *breakable_panel_glow_palettes;
const uint16_t *white_puff_frames;
const uint16_t *checker_pad_frames;
const uint16_t *static_triangle_frames;
const uint16_t *eel_den_collapse_frames;
const uint8_t *stage_block_map_widths;
const uint8_t *const *stage_block_maps;
const int16_t *const *stage_section_directions_x;
const int16_t *const *stage_section_directions_y;
const int16_t *const *stage_section_limits_x;
const int16_t *const *stage_section_limits_y;
const uint16_t *const *stage_section_ends;
const uint16_t *stage_scroll_ends;
const uint32_t *const *stage_initial_tile_sets;
const int16_t *stage_camera_origins_x;
const int16_t *stage_camera_origins_y;
const uint16_t *stage_view_offsets_x;
const uint16_t *stage_view_offsets_y;
const struct scroll_mode_step *const *stage_scroll_modes;
const uint16_t *const *stage_fast_scroll_ranges;
const uint8_t *const *stage_section_speeds;
const uint8_t *const *stage_section_follow_speeds;
const struct stage_tile_set *const *stage_tile_sets;
const uint8_t *scroll_skip_panel_text;
const uint8_t *scroll_skip_blank_text;
const struct scroll_skip_values *const *scroll_skip_value_lists;
const uint16_t *scroll_skip_last_points;
const struct palette_row *ground_layer_picture_palette;
const struct palette_load_list *const *stage_palette_sets;
const uint8_t *stage_tile_bank_bits;
const uint8_t (*stage_layer_priorities)[4];
const uint8_t *stage_layer_disables;
const uint16_t *stage_rowscroll_settings;
const uint8_t *stage_far_layer_widths;
const uint8_t *const *stage_far_layer_block_maps;
const uint8_t (*far_layer_quadrant_grid)[3];
const struct timed_spawn *timed_spawns_2;
const struct ending_tower_frame *ending_tower_frames;
const struct dust_cloud_frame *ending_dust_cloud_frames;
const uint16_t *ending_road_frames;
const struct ending_music_cue *ending_music_cues;
const struct credit_part *credits_team_logo_parts;
const struct credit_part *credits_director_parts;
const struct credit_part *credits_program_parts;
const struct credit_part *credits_design_parts;
const struct credit_part *credits_sound_parts;
const struct credit_part *credits_voice_actor_parts;
const struct credit_part *credits_special_thanks_parts;
const struct ending_timed_frame *ending_portrait_frames;
const struct ending_timed_frame *ending_name_plate_frames;
const struct ending_timed_palette *ending_portrait_palettes;
const struct ending_timed_palette *ending_portrait_backdrop_palettes;
const struct timed_spawn *timed_spawns_3;
const struct ending_timed_frame *ending_eggman_turn_frames;
const uint16_t *ending_sonic_run_frames;
const uint16_t *ending_ray_run_frames;
const uint16_t *ending_mighty_run_frames;
const uint16_t *ending_sonic_body_frames;
const uint16_t *ending_sonic_leg_frames;
const uint16_t *ending_ray_body_frames;
const uint16_t *ending_ray_leg_frames;
const uint16_t *ending_mighty_body_frames;
const uint16_t *ending_mighty_leg_frames;
const struct debris_path_step *ending_debris_1_path;
const struct debris_path_step *ending_debris_2_path;
const struct debris_path_step *ending_debris_3_path;
const uint16_t *ending_tower_blast_frames;
const uint16_t *ending_horizon_blast_frames;
const struct ending_explosion_frame *ending_big_explosion_frames;
const struct ending_explosion_frame *ending_big_explosion_frames_2;
const struct ring_row *const *stage_template_spawns;
const struct stage_object_template *stage_object_templates;
const struct frame_animation *ring_animation;
const struct frame_animation *ring_glint_animation;
const struct frame_animation *ring_sparkle_animation;
const struct handler_spawn_record *const *stage_spawns_by_handler;
const struct spiked_roller_kind *const *spiked_roller_kinds;
const uint8_t *spiked_roller_part_frames;
const uint16_t *catapult_launch_delays;
const struct object_pair_template *object_pair_templates;
const struct stage_03_floor_block_kind *stage_03_floor_block_kinds;
const struct frame_animation *spiked_roller_animation;
const uint16_t *spiked_roller_frames;
const uint8_t *spiked_roller_animation_speeds;
const struct spiked_roller_event *const *spiked_roller_events;
const uint16_t *roller_wall_fragment_count;
const struct rock_debris_piece *roller_wall_fragments;
const uint8_t *spiked_roller_rumble_delays;
const struct frame_animation *flame_animation;
const struct frame_animation *fireball_animation;
const struct fireball_emitter_list *const *fireball_emitter_lists;
const struct frame_animation *boulder_animation;
const struct door_fragment *door_fragments;
const struct door_roller_spawn *door_roller_layout;
const struct back_zone_record *object_steps;
const uint16_t *floor_sign_sprites;
const struct screen_sign_kind *screen_sign_kinds;
const struct sign_kind *object_kinds;
const struct frame_animation *cage_bar_animation;
const struct frame_animation *bubble_animation;
const uint16_t *bubble_heights;
const uint16_t *pacer_end_positions;
const struct frame_animation *opening_ground_animation;
const struct part_list_animation *opening_machine_landed_animation;
const struct part_list_animation *opening_machine_fly_away_animation;
const struct part_list_animation *opening_machine_leap_animation;
const struct part_list_animation *how_to_play_button_hand_animation;
const struct sprite_part_list *how_to_play_button_hand_parts;
const struct frame_animation *how_to_play_trackball_animation;
const struct how_to_play_button_press *how_to_play_button_presses;
const struct frame_animation *machine_animation;
const struct frame_animation *machine_flame_animation;
const struct machine_fire_script_step *machine_fire_script;
const struct machine_fireball_list *machine_fireballs;
const struct fire_vent_spawn *fire_vent_list;
const struct frame_animation *fire_vent_blast_animation;
const struct sprite_palette_cycle *fire_vent_glow_palettes;
const uint16_t *fire_vent_blast_palettes;
const struct scenery_kind_record *const *scenery_sprite_kinds;
const struct eggman_speech_step *const *eggman_speech_scripts;
const struct sprite_part_list *ram_target_part_list_2;
const struct sprite_part_list *ram_target_part_list_3;
const struct sprite_palette_cycle *scenery_sprite_palettes;
const struct ram_target_damage_step *ram_target_damage_script;
const struct frame_animation *ram_target_animation;
const uint16_t *ram_target_debris_count;
const struct rock_debris_piece *ram_target_debris;
const struct group_leader_hold_record *const *group_leader_hold_records;
const struct frame_animation *collapsing_bridge_plank_animation;
const struct burning_boulder_flame_offset *burning_boulder_flame_layout;
const struct frame_animation *burning_boulder_roll_animation;
const struct falling_ember_speed *falling_ember_speeds;
const struct frame_animation *falling_ember_animation;
const struct frame_animation *falling_ember_slope_burst_animation;
const struct frame_animation *falling_ember_burst_animation;
const struct burning_boulder_record *burning_boulder_records;
const uint8_t *burning_boulder_roll_rates;
const struct sprite_part_list *seesaw_parts;
const struct frame_animation *seesaw_animation;
const struct scene_carrier_record *const *scene_carrier_records;
const struct sprite_part_list *fire_wall_parts;
const uint16_t *fire_trench_flame_heights;
const struct frame_animation *fire_trench_flame_animation;
const uint16_t *ember_emitter_end_positions;
const struct bridge_fire_script_entry *bridge_fire_script;
const struct frame_animation *lava_flow_animation;
const struct sprite_part_list *lava_flow_parts;
const struct chase_step_with_limit *lava_flow_script;
const struct frame_animation *lava_steam_animation;
const uint16_t *lava_steam_puff_count;
const struct lava_steam_puff_offset *lava_steam_puff_offsets;
const struct frame_animation *lava_flame_animation;
const struct frame_animation *lava_flame_animation_2;
const struct frame_animation *fire_wall_animation;
const struct icicle_dropper_record *const *icicle_dropper_records;
const struct ice_floor *ice_floors;
const struct frame_animation *icicle_crack_animation;
const struct frame_animation *sand_face_animation;
const struct frame_animation *sand_face_fall_animation;
const uint16_t *sand_stream_frames;
const struct sprite_part_list *sand_face_parts;
const struct sprite_part_list *sand_stream_parts;
const struct frame_animation *sinkhole_animation;
const struct frame_animation *rimmed_sinkhole_animation;
const struct sinkhole_growth *sinkhole_growth_records;
const struct sprite_palette_cycle *quicksand_palettes;
const struct frame_animation *tornado_column_animation;
const uint16_t *tornado_column_top_frames;
const struct tornado_start_record *const *tornado_records;
const struct tornado_path_step *tornado_kind_0_end_record;
const struct sprite_part_list *quicksand_parts;
const struct frame_animation *quicksand_animation;
const struct sink_swirl_effect *sink_swirl_effects;
const struct fire_front_path_start *const *fire_front_paths;
const struct biting_head_path_start *const *biting_head_paths;
const uint16_t *biting_head_frames;
const uint16_t *biting_head_move_frames;
const uint16_t *biting_head_bite_steps;
const struct biting_head_bite_step *biting_head_bite_step_records;
const struct sprite_part_list *biting_head_parts;
const int8_t *biting_head_bounce;
const uint8_t *biting_head_clip_entry;
const uint16_t *brick_wall_bricks;
const struct brick_wall_brick *brick_wall_brick_records;
const uint16_t *brick_wall_dust;
const struct brick_dust_puff *brick_wall_dust_records;
const struct frame_animation *brick_dust_animation;
const struct frame_animation *saw_blade_animation;
const struct frame_animation *saw_sparks_animation;
const struct rising_saw_path_start *const *rising_saw_paths;
const struct frame_animation *saw_shaft_animation;
const struct frame_animation *grate_step_cut_animation;
const struct grate_step_debris_list *grate_step_debris;
const struct frame_animation *geyser_animation;
const struct frame_animation *geyser_jet_animation;
const uint8_t *title_copyright_text;
const uint16_t *geyser_row_delays;
const uint8_t *wall_editor_far_label;
const uint8_t *wall_editor_near_label;
const struct map_marker_blink *map_marker_blink_sprites;
const struct palette_row *title_sky_cycle_palettes;
const struct palette_row *stage_04_cycle_palettes;
const struct palette_row *stage_09_cycle_palettes;
const struct palette_row *stage_06_cycle_palettes_0;
const struct palette_row *stage_06_cycle_palettes_1;
const struct palette_row *stage_0a_cycle_palettes_1;
const struct palette_row *stage_0a_cycle_palettes_0;
const struct palette_row *stage_0c_cycle_palettes;
const struct palette_row *stage_0d_0e_cycle_palettes;
const struct palette_row *stage_0f_cycle_palettes_0;
const struct palette_row *stage_0f_cycle_palettes_1;
const struct palette_row *stage_10_cycle_palettes_0;
const struct palette_row *stage_10_cycle_palettes_1;
const struct palette_row *ending_eggman_cycle_palettes;
const struct object_type_record *object_types;
const uint8_t *bookkeeping_chute_3_erase_text;
const uint8_t *bookkeeping_text;
const uint8_t *chute_1_coin_text;
const uint8_t *chute_1_coins_text;
const uint8_t *chute_2_coin_text;
const uint8_t *chute_2_coins_text;
const uint8_t *coin_assignments_common_text;
const uint8_t *coin_assignments_text;
const uint8_t *coin_chute_2_label_erase_text;
const uint8_t *coin_chute_labels_text;
const uint8_t *coin_chute_type_common_text;
const uint8_t *coin_chute_type_individual_text;
const uint8_t *coin_credit_rows_erase_text;
const uint8_t *coin_manual_page_common_text;
const uint8_t *coin_manual_page_text;
const uint8_t *coin_setting_erase_text;
const uint8_t *coin_setting_number_erase_text;
const uint8_t *coin_setting_number_manual_text;
const uint8_t *coin_setting_text_1;
const uint8_t *coin_setting_text_1_individual;
const uint8_t *coin_setting_text_manual;
const uint8_t *coin_setting_text_manual_individual;
const uint8_t *credits_label_text;
const uint8_t *fraction_digit_font;
const uint8_t *free_play_text;
const uint8_t *two_credits_one_play_text;
const struct sprite_frame_record *sprite_frame_records;
const uint8_t *const *geyser_row_patterns;
const struct geyser_front_record *const *geyser_fronts;
const struct sprite_part_list *waterfall_parts;
const struct frame_animation *waterfall_animation;
const struct river_raft_spawner_record *const *river_raft_spawners;
const struct frame_animation *river_raft_fall_animation;
const struct frame_animation *river_raft_foam_animation;
const uint16_t *river_raft_fall_palettes;
const struct stone_block_position *stone_block_positions;
const struct geyser_line_start *geyser_line_starts;
const struct frame_animation *geyser_burst_animation;
const struct frame_animation *geyser_burst_spray_animation;
const struct sprite_part_list *propeller_machine_parts;
const struct propeller_machine_animation *propeller_machine_animation;
const struct chase_step_with_limit *propeller_machine_path;
const struct frame_animation *barred_gate_animation;
const struct object_start_place *scene_anchor_positions;
const struct sprite_part_list *railing_parts;
const uint16_t *direction_to_player_offsets;
const uint16_t *explosion_frames;
const uint16_t *debris_frames;
const uint16_t *text_frames;
const uint16_t *ranking_letter_sprites;
const uint16_t *ranking_entry_x;
const uint8_t *ranking_entry_buttons;
const uint8_t (*ranking_rank_texts)[10];
const uint8_t (*countdown_second_texts)[3];
const uint8_t *out_of_rank_text;
const struct default_ranking_record *default_ranking;
const struct ranking_row_number *ranking_row_numbers;
const uint16_t *const *ranking_portrait_frames;
const uint16_t *ranking_portrait_palettes;
const uint16_t *ranking_name_sprites;
const uint16_t *ranking_stage_sprites;
const uint8_t *chooser_idle_steps;
const uint16_t *chooser_portrait_frames;
const uint16_t *chooser_portrait_palettes;
const uint16_t *chooser_x_by_player;
const uint8_t *chooser_button_bits;
const uint8_t *character_taken_bits;
const uint16_t *chooser_player_labels;
const uint16_t *character_name_sprites;
const uint16_t *join_chooser_portraits;
const uint16_t *join_chooser_palettes;
const struct chooser_voice_row *chooser_voice_sounds;
const uint16_t *player_select_title_palettes;
const struct wall_spawn *const *wall_spawns;
const struct wall_kind *wall_kinds;
const struct frame_animation *falling_grate_animation;
const struct group_spawn_record *const *object_group_spawns;
const struct stage_object_record *stage_object_records;
const struct sprite_part_list *lava_rock_parts;
const struct frame_animation *lava_column_animation;
const struct sprite_part_list *lava_column_parts;
const struct sprite_palette_cycle *lava_rock_glow_palettes;
const struct sprite_part_list *ice_platform_falling_piece_parts;
const struct group_spawn_record *const *bridge_spawns;
const struct bridge_plank_record *bridge_plank_records;
const struct rope_bridge_rope_offset *rope_bridge_rope_offsets;
const struct rope_bridge_rope_offset *wide_rope_bridge_rope_offsets;
const uint16_t *stage_00_rock_count;
const struct rock_debris_piece *stage_00_rock_pieces;
const struct frame_animation *stage_00_platform_break_animation;
const struct frame_animation *stage_00_geyser_animation;
const uint16_t *stage_00_geyser_column_sprites;
const struct geyser_rise_step *stage_00_geyser_speeds;
const uint16_t *falling_rock_count;
const struct falling_rock *falling_rocks;
const struct message_box_kind *message_box_kinds;
const struct messages_mode_entry *messages_mode_list;
const struct stage_06_lightning_strike *stage_06_lightning_strikes;
const struct event_1a_scroll_step *event_1a_scroll_script;
const uint16_t *event_1a_first_scroll_mode;
const uint16_t *event_1a_first_scroll_speed;
const uint16_t *escape_countdown_digits;
const struct wipe_window *map_wipe_in_windows;
const struct wipe_window *map_wipe_out_windows;
const struct wipe_window *map_wipe_next_windows;
const struct map_icon_position *map_stage_positions;
const struct map_marker_layout *map_marker_layouts;
const uint8_t *stage_map_markers;
const struct map_trail *const *stage_map_trails;
const int8_t *map_eggman_gesture_frames;
const uint16_t *stage_map_icons;
const uint16_t *next_stage_map_icons;
const uint8_t *stage_map_sounds_1;
const uint8_t *stage_map_sounds_2;
const uint8_t *stage_map_sounds_3;
const uint8_t *title_sonic_loop_frames;
const uint8_t *title_sonic_rise_heights;
const uint16_t *title_ray_frames;
const uint16_t *title_mighty_frames;
const struct timed_spawn *timed_spawns;
const uint16_t *title_smoke_puff_frames;
const uint8_t *stage_ring_bonus_percents;
const uint8_t *stage_ring_counts;
const uint16_t *ring_tally_blink_palettes;
const uint16_t *percent_digit_sprites;
const uint8_t *ring_tally_character_sounds;
const uint16_t *ring_tally_backdrop_palettes;
const uint16_t *ring_tally_digits;
const struct ring_tally_portrait *const *ring_tally_portraits;
const uint16_t *angle_octants;
const struct video_registers_table *video_setting_defaults;
const uint32_t *attract_sound_mask;
const uint8_t *sprite_control_init;
const uint16_t *sprite_list_header;
const struct sprite_buffer_swap *sprite_buffer_swaps;
const struct line_direction_step *line_direction_steps;
const uint16_t *eeprom_defaults;
const uint8_t *default_settings;
const uint16_t *const *ram_test_patterns;
const uint16_t *rom_checksums;
const uint16_t *rom_checksum_ic8;
const uint8_t *const *common_start_prompt_texts;
const uint8_t *const *start_prompt_texts;
const uint16_t *common_start_prompt_position;
const uint16_t *start_prompt_positions_3p;
const uint16_t *start_prompt_position_p2;
const uint16_t *start_prompt_position_p3;
const uint16_t *start_prompt_positions_2p;
const uint16_t *common_credit_position;
const uint16_t *credit_positions_3p;
const uint16_t *credit_position_p2;
const uint16_t *credit_position_p3;
const uint16_t *credit_positions_2p;
const struct type_spawn_record *const *stage_spawns_by_type;
const int16_t *sine_table;
const int16_t *cosine_table;
const int16_t *sine_of_300;
const int16_t *cosine_of_300;
const uint8_t *angle_ratios;
const uint16_t *text_font;
const uint8_t *text_font_rows;
const struct screen_point *ending_eggman_flight_path;
const uint32_t *fraction_slash_top_rows;
const uint32_t *fraction_slash_bottom_rows;
const uint8_t *warning_screen_text;
const struct palette_load_list *default_palette_list;
const struct palette_load_list *tile_bank_1_palette_list;
const struct palette_load_list *tile_bank_0_palette_list;
const struct stage_palette *stage_palettes;
const struct floor_block_list *const *stage_floor_blocks;
const struct floor_block *no_floor_block;
const struct floor_slope *floor_slopes;
const struct slope_speed_pair *slope_speed_direction_pairs;
const struct floor_block_type *floor_types;
const struct climb_wall *climb_walls;
const struct floor_push *pushing_floors;
const struct slippery_floor *slippery_floors;
const struct floor_push *liquid_floors;
const struct floor_outline_list *const *stage_floor_block_bounds;
const struct frame_animation *const *sonic_standing_animations;
const struct frame_animation *const *mighty_standing_animations;
const struct frame_animation *const *ray_standing_animations;
const struct frame_animation *const *sonic_walking_animations;
const struct frame_animation *const *mighty_walking_animations;
const struct frame_animation *const *ray_walking_animations;
const struct frame_animation *const *sonic_running_animations;
const struct frame_animation *const *mighty_running_animations;
const struct frame_animation *const *ray_running_animations;
const struct frame_animation *const *sonic_running_fast_animations;
const struct frame_animation *const *mighty_running_fast_animations;
const struct frame_animation *const *ray_running_fast_animations;
const struct frame_animation *const *sonic_alternate_run_animations;
const struct frame_animation *const *mighty_alternate_run_animations;
const struct frame_animation *const *ray_alternate_run_animations;
const struct attack_jump_animation *const *sonic_attack_jump_animations;
const struct frame_animation *const *sonic_plain_jump_animations;
const struct attack_jump_animation *const *mighty_attack_jump_animations;
const struct frame_animation *const *mighty_plain_jump_animations;
const struct attack_jump_animation *const *ray_attack_jump_animations;
const struct frame_animation *const *ray_plain_jump_animations;
const struct teeter_sides *teetering_animations;
const struct frame_animation *sonic_near_edge_fall_animation;
const struct frame_animation *mighty_near_edge_fall_animation;
const struct frame_animation *ray_near_edge_fall_animation;
const struct edge_hang_animations *sonic_far_edge_hang_animations;
const struct edge_hang_animations *sonic_near_edge_hang_animations;
const struct edge_hang_animations *mighty_far_edge_hang_animations;
const struct edge_hang_animations *mighty_near_edge_hang_animations;
const struct edge_hang_animations *ray_far_edge_hang_animations;
const struct edge_hang_animations *ray_near_edge_hang_animations;
const struct frame_animation *sonic_climb_animation;
const struct frame_animation *sonic_climb_over_animation;
const struct frame_animation *sonic_climb_sideways_animation;
const struct frame_animation *mighty_climb_animation;
const struct frame_animation *mighty_climb_over_animation;
const struct frame_animation *mighty_climb_sideways_animation;
const struct frame_animation *ray_climb_animation;
const struct frame_animation *ray_climb_over_animation;
const struct frame_animation *ray_climb_sideways_animation;
const struct frame_animation *const *sonic_skid_animations;
const struct frame_animation *const *mighty_skid_animations;
const struct frame_animation *const *ray_skid_animations;
const struct frame_animation *const *sonic_hurt_animations;
const struct frame_animation *const *mighty_hurt_animations;
const struct frame_animation *const *ray_hurt_animations;
const struct frame_animation *const *sonic_shocked_animations;
const struct frame_animation *const *mighty_shocked_animations;
const struct frame_animation *const *ray_shocked_animations;
const struct frame_animation *const *attack_power_3_effect_animations;
const struct frame_animation *const *attack_power_4_effect_animations;
const struct player_bounce_record *sonic_bounce_records;
const struct player_bounce_record *ray_bounce_records;
const struct player_bounce_record *mighty_bounce_records;
const struct frame_animation *sonic_drift_animation;
const struct frame_animation *drift_minus_x_start_animation;
const struct frame_animation *drift_minus_x_animation;
const struct frame_animation *drift_plus_x_start_animation;
const struct frame_animation *drift_plus_x_animation;
const struct frame_animation *ray_drift_animation;
const struct frame_animation *mighty_drift_animation;
const struct frame_animation *sonic_geyser_hop_animation;
const struct frame_animation *ray_geyser_hop_animation;
const struct frame_animation *mighty_geyser_hop_animation;
const struct frame_animation *sonic_shrink_away_animation;
const struct frame_animation *ray_shrink_away_animation;
const struct frame_animation *mighty_shrink_away_animation;
const struct frame_animation *sonic_short_animation;
const struct frame_animation *ray_short_animation;
const struct frame_animation *mighty_short_animation;
const struct frame_animation *sonic_opening_run_animation;
const struct frame_animation *sonic_opening_voice_animation;
const struct frame_animation *ray_opening_run_animation;
const struct frame_animation *ray_opening_voice_animation;
const struct frame_animation *mighty_opening_run_animation;
const struct frame_animation *mighty_opening_voice_animation;
const struct frame_animation *sonic_stuck_animation;
const struct frame_animation *ray_stuck_animation;
const struct frame_animation *mighty_stuck_animation;
const struct frame_animation *const *sonic_stuck_struggle_animations;
const struct frame_animation *sonic_stuck_escape_animation;
const struct frame_animation *const *ray_stuck_struggle_animations;
const struct frame_animation *ray_stuck_escape_animation;
const struct frame_animation *const *mighty_stuck_struggle_animations;
const struct frame_animation *mighty_stuck_escape_animation;
const struct frame_animation *stuck_effect_animation;
const uint16_t *ledge_recover_headings;
const struct floor_type_player_state *floor_type_player_states;
const int8_t (*screen_edge_scroll_carry_flags)[4];
const struct frame_animation *skid_dust_animation;
const struct player_palette_list *const (*player_palette_lists)[3];
const uint8_t *floor_block_side_codes;
const uint16_t *heading_speed_factors;
const struct screen_edge_push *screen_edge_push_directions;
const struct health_setting *max_health_by_setting;
const struct screen_point *hud_gauge_positions_3p;
const struct screen_point *hud_gauge_positions_2p;
const struct screen_point *hud_portrait_positions_3p;
const struct screen_point *hud_portrait_positions_2p;
const struct hud_portrait_sprite *hud_portrait_sprites;
const uint16_t *hud_stage_rings_positions;
const uint8_t *platform_run_facings;
const struct shocked_palette_row *shocked_palettes;
const int8_t (*fall_sprite_priorities)[4];
const int16_t *hop_speeds_by_speed;
const struct screen_point *shrink_away_positions;
const uint16_t *hud_prompt_positions_3p;
const uint16_t *hud_prompt_positions_2p;
const uint8_t *hud_wait_text;
const uint16_t *hud_text_positions_3p;
const uint16_t *hud_text_positions_2p;
const uint8_t *hud_message_blank_text;
const struct opening_scene_position (*opening_scene_player_positions)[3];
const uint8_t *attack_text;
const struct frame_animation *sinking_shadow_animation;
const uint8_t *player_state_stops_move;
const uint16_t *stage_player_entries;
const struct frame_animation *sonic_floor_8_ride_animation;
const struct frame_animation *ray_floor_8_ride_animation;
const struct frame_animation *mighty_floor_8_ride_animation;
const struct frame_animation *sonic_floor_8_landing_animation;
const struct frame_animation *ray_floor_8_landing_animation;
const struct frame_animation *mighty_floor_8_landing_animation;
const uint16_t *hud_continue_positions_3p;
const uint16_t *hud_continue_positions_2p;
const uint8_t *hud_continue_text;
const uint16_t *hud_game_over_positions_3p;
const uint16_t *hud_game_over_positions_2p;
const uint8_t *hud_game_over_text;
const uint8_t *hud_ring_count_blank_text;
const uint16_t *hud_ring_count_positions_3p;
const uint16_t *hud_ring_count_positions_2p;
const struct stage_goal *const *stage_goals;
const struct frame_animation *sonic_stun_recover_animation;
const struct frame_animation *ray_stun_recover_animation;
const struct frame_animation *mighty_stun_recover_animation;
const struct frame_animation *ray_stunned_animation;
const uint16_t *tumble_effect_y_offsets;
const int16_t *tumble_effect_depth_offsets;
const struct frame_animation *blown_away_effect_animation;
const struct frame_animation *tumble_effect_animation;
const struct frame_animation *const *sonic_tumble_animations;
const struct frame_animation *const *ray_tumble_animations;
const struct frame_animation *const *mighty_tumble_animations;
const struct knocked_out_entry *sonic_knocked_out_animations;
const struct knocked_out_entry *ray_knocked_out_animations;
const struct knocked_out_entry *mighty_knocked_out_animations;
const struct frame_animation *sonic_seesaw_launch_animation;
const struct frame_animation *ray_seesaw_launch_animation;
const struct frame_animation *mighty_seesaw_launch_animation;
const struct frame_animation *sonic_trapped_animation;
const struct frame_animation *ray_trapped_animation;
const struct frame_animation *mighty_trapped_animation;
const struct frame_animation *const *sonic_trap_struggle_animations;
const struct frame_animation *const *ray_trap_struggle_animations;
const struct frame_animation *const *mighty_trap_struggle_animations;
const struct frame_animation *sonic_pit_sinking_animation;
const struct frame_animation *ray_pit_sinking_animation;
const struct frame_animation *mighty_pit_sinking_animation;
const struct frame_animation *pit_sinking_shadow_animation;
const struct edge_voice_scroll_range *edge_voice_scroll_ranges;
const struct stage_restart_list *const *stage_restart_points;
const struct player_path_step *const *player_paths;
const struct sound_command_bytes *sound_commands;
const uint16_t *bookkeeping_defaults;
const uint8_t *starting_health_by_vitality;
const struct text_cell_position *test_menu_cursor_positions;
const struct text_cell_position *game_assignments_cursor_positions;
const struct text_cell_position *coin_assignments_cursor_positions;
const struct text_cell_position *coin_manual_cursor_positions;
const struct text_cell_position *bookkeeping_cursor_positions;
const struct text_cell_position *backup_clear_cursor_positions;
const uint8_t *test_menu_text;
const uint8_t *individual_mode_text;
const uint8_t *test_menu_output_test_text;
const uint8_t *continue_mode_text;
const uint8_t *test_cursor_arrow;
const uint8_t *test_cursor_space;
const uint8_t *sound_test_text;
const struct crt_test_color_bar_row *crt_test_color_bars;
const struct crt_test_line *crt_test_border_lines;
const uint8_t *crt_test_1_text;
const uint8_t *crt_test_2_text;
const uint8_t *game_assignments_text;
const uint8_t *monitor_flip_normal_text;
const uint8_t *monitor_flip_reverse_text;
const uint8_t *const *cabinet_type_texts;
const uint8_t *moving_seat_erase_text;
const uint8_t *advertise_sound_off_text;
const uint8_t *advertise_sound_on_text;
const uint8_t *start_button_use_text;
const uint8_t *start_button_no_use_text;
const uint8_t *moving_seat_use_text;
const uint8_t *moving_seat_no_use_text;
const uint16_t *vitality_setting_numbers;
const uint8_t *output_test_seat_text;
const uint8_t *output_test_no_use_text;
const uint8_t *output_test_text;
const uint8_t *output_test_1p_on_text;
const uint8_t *output_test_1p_off_text;
const uint8_t *output_test_2p_on_text;
const uint8_t *output_test_2p_off_text;
const uint8_t *const *credits_to_start_texts;
const uint8_t *const *coins_per_credit_texts;
const uint8_t *const *bonus_adder_texts;
const uint8_t *const *coin_setting_texts;
const uint8_t *const *coin_setting_texts_individual;
const uint8_t *individual_coin_setting_numbers;
const struct coin_setting_value *coin_setting_values;
const struct text_cell_position *chute_1_credit_cell_positions;
const struct text_cell_position *chute_2_credit_cell_positions;
const uint8_t *input_test_start_erase_text;
const uint8_t *input_test_text_3p;
const uint8_t *input_test_text;
const uint8_t *input_test_chute_3_text;
const uint8_t *input_test_chute_2_text;
const uint8_t *input_test_bits_3p;
const uint8_t *input_test_bits_2p;
const uint8_t *input_test_bits_no_start_3p;
const uint8_t *input_test_bits_no_start_2p;
const uint8_t *const *input_test_on_texts_3p;
const uint8_t *const *input_test_on_texts_2p;
const uint8_t *const *input_test_on_texts_no_start_3p;
const uint8_t *const *input_test_on_texts_no_start_2p;
const uint8_t *const *input_test_off_texts_3p;
const uint8_t *const *input_test_off_texts_2p;
const uint8_t *const *input_test_off_texts_no_start_3p;
const uint8_t *const *input_test_off_texts_no_start_2p;
const uint8_t *input_test_coin_1_on_text;
const uint8_t *input_test_coin_1_off_text;
const uint8_t *input_test_coin_2_on_text;
const uint8_t *input_test_coin_2_off_text;
const uint8_t *input_test_coin_3_on_text;
const uint8_t *input_test_coin_3_off_text;
const uint8_t *input_test_trackball_1_good_text;
const uint8_t *input_test_trackball_2_good_text;
const uint8_t *input_test_trackball_3_good_text;
const int16_t *input_test_cursor_top_limits;
const int16_t *input_test_cursor_bottom_limits;
const uint8_t *backup_clear_text;
const uint8_t *backup_clear_done_text;
const uint8_t *backup_clear_completed_text;
const uint8_t *memory_test_text;
const uint8_t *memory_test_done_text;
const uint8_t *memory_test_error_text;
const uint8_t *memory_test_dashes_text;
const uint8_t *const *memory_test_good_texts;
const uint8_t *const *memory_test_bad_texts;
const uint8_t *eeprom_caution_text;
const uint8_t *const *small_large_texts;
const struct attract_demo *attract_demo_1_recording;
const struct attract_demo *attract_demo_2_recording;
const uint8_t *stage_0c_far_layer_script;
const uint8_t *stage_0d_far_layer_script;
const uint8_t *stage_0e_far_layer_script;
const uint8_t *stage_0f_far_layer_script;
const uint8_t *clear_tile_page_00_script;
const uint8_t *clear_tile_page_03_script;
const uint8_t *clear_tile_page_0a_script;
const uint8_t *clear_tile_page_0b_script;
const uint8_t *clear_tile_page_0c_script;
const uint8_t *clear_tile_page_0d_script;
const uint8_t *clear_tile_page_0f_script;
const uint8_t *clear_tile_page_10_script;
const uint8_t *clear_tile_page_11_script;
const uint8_t *clear_tile_page_12_script;
const uint8_t *clear_tile_page_05_script;
const uint8_t *clear_tile_page_06_script;
const uint8_t *clear_tile_page_07_script;
const uint8_t *clear_tile_page_08_script;
const uint8_t *stage_00_tower_top_page_1_script;
const uint8_t *stage_00_tower_top_page_3_script;
const uint8_t *stage_00_tower_top_page_0_script;
const uint8_t *stage_00_tower_top_page_2_script;
const uint8_t *stage_00_exit_tower_wall_script;
const uint8_t *stage_00_exit_beam_script;
const uint8_t *stage_00_exit_beam_end_script;
const uint8_t *stage_00_exit_zoom_page_0_script;
const uint8_t *stage_00_exit_zoom_page_1_script;
const uint8_t *stage_00_exit_zoom_page_2_script;
const uint8_t *cloudy_horizon_script;
const uint8_t *stage_06_island_tower_script;
const uint8_t *stage_06_upper_jaw_script;
const uint8_t *stage_06_lower_jaw_script;
const uint8_t *stage_06_forest_script;
const uint8_t *stage_00_coast_script;
const uint8_t *stage_00_horizon_script;
const uint8_t *blue_sky_script;
const uint8_t *aerial_city_script;
const uint8_t *default_far_layer_script;
const uint8_t *stage_04_far_layer_script;
const uint8_t *stage_04_far_layer_fill_script;
const uint8_t *map_monitor_script;
const uint8_t *map_eggman_head_script;
const uint8_t *stage_0a_far_layer_script;
const uint8_t *stage_10_far_layer_script;
const uint8_t *ending_eggman_machine_script;
const uint8_t *ending_stripes_script;
const uint8_t *sonic_head_pattern_script;
const uint8_t *ending_logo_script;
const uint8_t *ending_bars_script;
const uint8_t *winners_dont_use_drugs_script;
const uint8_t *recycle_it_script;
const uint8_t *stage_08_far_layer_script;
const uint8_t *title_sky_script;
const uint8_t *title_waving_background_script;

/* the loader's place for a table that is declared with its records' type */
#define TYPED_TABLE(table) ((const void **)&(table))
/* one of plain values: bytes, or numbers (or structures of nothing but numbers) of 16 or 32 bits */
#define BYTES(table)  TYPED_TABLE(table), TABLE_VALUES, &bytes_layout
#define HALVES(table) TYPED_TABLE(table), TABLE_VALUES, &halves_layout
#define WORDS(table)  TYPED_TABLE(table), TABLE_VALUES, &words_layout

/* the tables the game loads from its assets: their names, addresses and pointers */
const game_table game_tables[] =
{
	{ "attract_sequence", BYTES(attract_sequence) },
	{ "mixer_defaults", HALVES(mixer_defaults), sizeof(struct video_mixing_table) / 2u },
	{ "player_objects", TYPED_TABLE(player_objects), TABLE_RECORDS, &object_start_list_layout, 1u },
	{ "player_objects_alt", TYPED_TABLE(player_restart_objects), TABLE_RECORDS, &object_start_list_layout, 1u },
	{ "bridge_sag_curve", BYTES(bridge_sag_curve) },
	{ "stage_events", TYPED_TABLE(stage_events), TABLE_LISTS, &stage_event_layout, 19u },
	{ "stage_link_points", TYPED_TABLE(stage_link_points), TABLE_LISTS, &stage_link_point_layout, 19u },
	{ "stage_select_mode_text", BYTES(stage_select_mode_text) },
	{ "stage_number_text", BYTES(stage_number_text) },
	{ "continue_text", BYTES(continue_text) },
	{ "game_over_string", TYPED_TABLE(game_over_string), TABLE_RECORDS, &string_record_layout },
	{ "you_failed_string", TYPED_TABLE(you_failed_string), TABLE_RECORDS, &string_record_layout },
	{ "stage_order", HALVES(stage_order) },
	{ "stage_select_cleared_values", HALVES(stage_select_cleared_values) },
	{ "stage_start_sounds", BYTES(stage_start_sounds) },
	{ "stage_layer_blending", TYPED_TABLE(stage_layer_blending), TABLE_LISTS, &layer_blend_list_layout, 19u },
	{ "stage_name_banners", TYPED_TABLE(stage_name_banners), TABLE_LISTS, &stage_name_banner_layout, 19u },
	{ "cleared_banner_x", HALVES(cleared_banner_x) },
	{ "cleared_banner_y", HALVES(cleared_banner_y) },
	{ "cleared_banner_animation", HALVES(cleared_banner_animation) },
	{ "banner_letter_animation", HALVES(banner_letter_animation) },
	{ "banner_sparkle_animation", HALVES(banner_sparkle_animation) },
	{ "floor_4_slow_run_steps", BYTES(slow_floor_run_steps) },
	{ "player_effect_animation", HALVES(player_effect_animation) },
	{ "floor_8_idle_animation_sonic", HALVES(floor_8_idle_animation_sonic) },
	{ "floor_8_escape_animation_sonic", HALVES(floor_8_escape_animation_sonic) },
	{ "floor_8_idle_animation_ray", HALVES(floor_8_idle_animation_ray) },
	{ "floor_8_escape_animation_ray", HALVES(floor_8_escape_animation_ray) },
	{ "floor_8_idle_animation_mighty", HALVES(floor_8_idle_animation_mighty) },
	{ "floor_8_escape_animation_mighty", HALVES(floor_8_escape_animation_mighty) },
	{ "flail_animation_sonic", HALVES(flail_animation_sonic) },
	{ "flail_animation_ray", HALVES(flail_animation_ray) },
	{ "flail_animation_mighty", HALVES(flail_animation_mighty) },
	{ "object_climb_animation_sonic", HALVES(object_climb_animation_sonic) },
	{ "object_climb_animation_ray_2", HALVES(object_climb_animation_ray_2) },
	{ "object_climb_animation_ray", HALVES(object_climb_animation_ray) },
	{ "object_climb_animation_mighty", HALVES(object_climb_animation_mighty) },
	{ "hud_name_positions_3p", HALVES(hud_name_positions_3p) },
	{ "hud_name_positions_2p", HALVES(hud_name_positions_2p) },
	{ "hud_mighty_name_text", BYTES(hud_mighty_name_text) },
	{ "hud_gauge_ring_palettes", HALVES(hud_gauge_ring_palettes) },
	{ "hud_gauge_hit_palettes", HALVES(hud_gauge_hit_palettes) },
	{ "hud_gauge_low_health_palettes", HALVES(hud_gauge_low_health_palettes) },
	{ "hud_portrait_hurt_palettes_sonic", HALVES(hud_portrait_hurt_palettes_sonic) },
	{ "hud_portrait_hurt_palettes_ray", HALVES(hud_portrait_hurt_palettes_ray) },
	{ "hud_portrait_hurt_palettes_mighty", HALVES(hud_portrait_hurt_palettes_mighty) },
	{ "hud_portrait_low_health_palettes_sonic", HALVES(hud_portrait_low_health_palettes_sonic) },
	{ "hud_portrait_low_health_palettes_ray", HALVES(hud_portrait_low_health_palettes_ray) },
	{ "hud_portrait_low_health_palettes_mighty", HALVES(hud_portrait_low_health_palettes_mighty) },
	{ "hud_no_continue_text", BYTES(hud_no_continue_text) },
	{ "sink_depth_limits", HALVES(sink_depth_limits) },
	{ "climb_zone_effect_animation", HALVES(climb_zone_effect_animation) },
	{ "intro_marker_animation", HALVES(intro_marker_animation) },
	{ "spike_panel_frame_sequence", BYTES(spike_panel_frame_sequence) },
	{ "spike_panel_step_durations", HALVES(spike_panel_step_durations) },
	{ "spike_panel_head_offsets", HALVES(spike_panel_head_offsets) },
	{ "spike_panel_head_sprites", HALVES(spike_panel_head_sprites) },
	{ "spike_panel_part_1_offsets", HALVES(spike_panel_part_1_offsets) },
	{ "spike_panel_part_1_sprite_flags", HALVES(spike_panel_part_1_sprite_flags) },
	{ "spike_panel_part_1_sprites", HALVES(spike_panel_part_1_sprites) },
	{ "spike_panel_part_2_offsets", HALVES(spike_panel_part_2_offsets) },
	{ "spike_panel_part_2_sprites", HALVES(spike_panel_part_2_sprites) },
	{ "electric_pole_rise_frames", BYTES(electric_pole_rise_frames) },
	{ "electric_pole_sprites", HALVES(electric_pole_sprites) },
	{ "electric_pole_front_spark_sprites", HALVES(electric_pole_front_spark_sprites) },
	{ "electric_pole_side_spark_sprites", HALVES(electric_pole_side_spark_sprites) },
	{ "electric_pole_side_spark_offsets_x", HALVES(electric_pole_side_spark_offsets_x) },
	{ "metal_wall_part_tables", TYPED_TABLE(metal_wall_parts), TABLE_RECORDS, &metal_wall_parts_layout, 1u },
	{ "metal_wall_sprites", HALVES(metal_wall_sprites) },
	{ "metal_wall_dust_sprites", HALVES(metal_wall_dust_sprites) },
	{ "metal_wall_damage_frames", BYTES(metal_wall_damage_frames) },
	{ "flame_machine_capsule_sprites", HALVES(flame_machine_capsule_sprites) },
	{ "flame_machine_hit_palettes", HALVES(flame_machine_hit_palettes) },
	{ "flame_machine_rod_sprites", HALVES(flame_machine_rod_sprites) },
	{ "flame_machine_back_wall_offsets", HALVES(flame_machine_back_wall_offsets) },
	{ "flame_machine_back_wall_frames", BYTES(flame_machine_back_wall_frames) },
	{ "flame_machine_arm_sprites", HALVES(flame_machine_arm_sprites) },
	{ "flame_machine_arm_part_sprites", HALVES(flame_machine_arm_part_sprites) },
	{ "flame_machine_arm_frames", BYTES(flame_machine_arm_frames) },
	{ "flame_machine_arm_sway_offsets", BYTES(flame_machine_arm_sway_offsets) },
	{ "flame_machine_cannon_hit_palettes", HALVES(flame_machine_cannon_hit_palettes) },
	{ "flame_machine_flame_offsets", HALVES(flame_machine_flame_offsets) },
	{ "flame_machine_flame_frames", BYTES(flame_machine_flame_frames) },
	{ "flame_machine_flame_sprites", HALVES(flame_machine_flame_sprites) },
	{ "flame_machine_flame_shadow_sprites", HALVES(flame_machine_flame_shadow_sprites) },
	{ "flame_machine_flame_directions", HALVES(flame_machine_flame_directions) },
	{ "spiked_disc_sprites", HALVES(spiked_disc_sprites) },
	{ "spiked_disc_hold_offsets", HALVES(spiked_disc_hold_offsets) },
	{ "treadmill_belt_sprites", HALVES(treadmill_belt_sprites) },
	{ "treadmill_lift_forces", WORDS(treadmill_lift_forces) },
	{ "treadmill_roller_sprites", HALVES(treadmill_roller_sprites) },
	{ "treadmill_roller_part_sprites", HALVES(treadmill_roller_part_sprites) },
	{ "flame_jet_nozzle_sprites", HALVES(flame_jet_nozzle_sprites) },
	{ "flame_jet_flame_sprites", HALVES(flame_jet_flame_sprites) },
	{ "push_crate_break_sprites", HALVES(push_crate_break_sprites) },
	{ "push_crate_push_angles", WORDS(push_crate_push_angles) },
	{ "ice_launcher_sprites", HALVES(ice_launcher_sprites) },
	{ "ice_launcher_frame_durations", HALVES(ice_launcher_frame_durations) },
	{ "ice_cube_speeds", HALVES(ice_cube_speeds) },
	{ "ice_launcher_frames", BYTES(ice_launcher_frames) },
	{ "ice_launcher_hitbox_sizes", HALVES(ice_launcher_hitbox_sizes) },
	{ "ice_launcher_hitbox_offsets", BYTES(ice_launcher_hitbox_offsets) },
	{ "wall_pad_frames", BYTES(wall_pad_frames) },
	{ "wall_pad_sprites", HALVES(wall_pad_sprites) },
	{ "wall_pad_frame_durations", HALVES(wall_pad_frame_durations) },
	{ "whirlwind_sprites", HALVES(whirlwind_sprites) },
	{ "whirlwind_vanish_sprites", HALVES(whirlwind_vanish_sprites) },
	{ "centipede_head_frames", HALVES(centipede_head_frames) },
	{ "sand_puff_frames", HALVES(sand_puff_frames) },
	{ "centipede_tail_frames", HALVES(centipede_tail_frames) },
	{ "crawler_head_frames", HALVES(crawler_head_frames) },
	{ "crawler_tail_frames", HALVES(crawler_tail_frames) },
	{ "crawler_walk_steps", BYTES(crawler_walk_steps) },
	{ "crawler_segment_frames", HALVES(crawler_segment_frames) },
	{ "crawler_collision_boxes", TYPED_TABLE(crawler_collision_boxes), TABLE_RECORDS, &hitbox_size_and_offset_layout },
	{ "crawler_segment_offsets", HALVES(crawler_segment_offsets) },
	{ "crawler_tail_offsets", HALVES(crawler_tail_offsets) },
	{ "crawler_head_offsets", HALVES(crawler_head_offsets) },
	{ "eggman_booth_frames", HALVES(eggman_booth_frames) },
	{ "eggman_booth_frame_durations", BYTES(eggman_booth_frame_durations) },
	{ "eggman_booth_steps", BYTES(eggman_booth_steps) },
	{ "wall_piece_frames", HALVES(wall_piece_frames) },
	{ "wall_piece_boxes", TYPED_TABLE(wall_piece_boxes), TABLE_RECORDS, &hitbox_size_and_offset_layout },
	{ "shaking_block_frames", HALVES(shaking_block_frames) },
	{ "shaking_block_boxes", TYPED_TABLE(shaking_block_boxes), TABLE_RECORDS, &hitbox_size_and_offset_layout },
	{ "sand_rock_crumble_frames", HALVES(sand_rock_crumble_frames) },
	{ "snow_mound_burst_frames", HALVES(snow_mound_burst_frames) },
	{ "rock_wall_break_frames", HALVES(rock_wall_break_frames) },
	{ "rock_wall_sparkle_frames", HALVES(rock_wall_sparkle_frames) },
	{ "rock_wall_glint_steps", BYTES(rock_wall_glint_steps) },
	{ "rock_wall_glint_frames", HALVES(rock_wall_glint_frames) },
	{ "eggman_teleport_steps", BYTES(eggman_teleport_steps) },
	{ "eggman_teleport_frames", HALVES(eggman_teleport_frames) },
	{ "eggman_teleport_durations", HALVES(eggman_teleport_durations) },
	{ "sand_arch_spray_frames", HALVES(sand_arch_spray_frames) },
	{ "fence_post_offsets", HALVES(fence_post_offsets) },
	{ "fence_post_boxes", HALVES(fence_post_boxes) },
	{ "fence_post_box_offsets", BYTES(fence_post_box_offsets) },
	{ "fence_arc_flags", HALVES(fence_arc_flags) },
	{ "fence_arc_offsets", HALVES(fence_arc_offsets) },
	{ "fence_arc_frames", HALVES(fence_arc_frames) },
	{ "mine_bubble_frames", HALVES(mine_bubble_frames) },
	{ "mine_bubble_frames_2", HALVES(mine_bubble_frames_middle) },
	{ "mine_sink_steps", BYTES(mine_sink_steps) },
	{ "mine_frames", HALVES(mine_frames) },
	{ "underwater_explosion_frames", HALVES(underwater_explosion_frames) },
	{ "underwater_explosion_durations", BYTES(underwater_explosion_durations) },
	{ "mine_flash_steps", BYTES(mine_flash_steps) },
	{ "mine_flash_palettes", HALVES(mine_flash_palettes) },
	{ "mine_splash_frames", HALVES(mine_splash_frames) },
	{ "mine_splash_spray_frames", HALVES(mine_splash_spray_frames) },
	{ "eggman_talk_steps", BYTES(eggman_talk_steps) },
	{ "eggman_press_durations", HALVES(eggman_press_durations) },
	{ "eggman_talk_frames", HALVES(eggman_talk_frames) },
	{ "eggman_press_frames", HALVES(eggman_press_frames) },
	{ "eggman_run_frames", HALVES(eggman_run_frames) },
	{ "eggman_scene_texts", BYTES(eggman_scene_texts) },
	{ "eggman_scene_text_durations", HALVES(eggman_scene_text_durations) },
	{ "eggman_scene_sounds", HALVES(eggman_scene_sounds) },
	{ "button_box_steps", BYTES(button_box_steps) },
	{ "button_box_durations", HALVES(button_box_durations) },
	{ "button_box_frames", HALVES(button_box_frames) },
	{ "lid_trap_close_steps", BYTES(lid_trap_close_steps) },
	{ "lid_trap_lid_frames", HALVES(lid_trap_lid_frames) },
	{ "turtle_swim_frames", HALVES(turtle_swim_frames) },
	{ "turtle_head_steps", BYTES(turtle_head_steps) },
	{ "turtle_head_frames", HALVES(turtle_head_frames) },
	{ "turtle_swim_speeds", HALVES(turtle_swim_speeds) },
	{ "eel_head_frames", HALVES(eel_head_frames) },
	{ "eel_head_retract_frames", HALVES(eel_head_retract_frames) },
	{ "eel_head_extend_frames", HALVES(eel_head_extend_frames) },
	{ "eel_part_frames", HALVES(eel_part_frames) },
	{ "eel_part_steps", BYTES(eel_part_steps) },
	{ "eel_part_frames_2", HALVES(eel_inner_part_frames) },
	{ "breakable_panel_break_frames", HALVES(breakable_panel_break_frames) },
	{ "breakable_panel_glow_steps", BYTES(breakable_panel_glow_steps) },
	{ "breakable_panel_glow_palettes", HALVES(breakable_panel_glow_palettes) },
	{ "white_puff_frames", HALVES(white_puff_frames) },
	{ "checker_pad_frames", HALVES(checker_pad_frames) },
	{ "static_triangle_frames", HALVES(static_triangle_frames) },
	{ "eel_den_collapse_frames", HALVES(eel_den_collapse_frames) },
	{ "stage_block_map_widths", BYTES(stage_block_map_widths) },
	{ "stage_block_maps", TYPED_TABLE(stage_block_maps), TABLE_LISTS, &bytes_layout, 19u },
	{ "stage_section_directions_x", TYPED_TABLE(stage_section_directions_x), TABLE_LISTS, &halves_layout, 19u },
	{ "stage_section_directions_y", TYPED_TABLE(stage_section_directions_y), TABLE_LISTS, &halves_layout, 19u },
	{ "stage_section_limits_x", TYPED_TABLE(stage_section_limits_x), TABLE_LISTS, &halves_layout, 19u },
	{ "stage_section_limits_y", TYPED_TABLE(stage_section_limits_y), TABLE_LISTS, &halves_layout, 19u },
	{ "stage_section_ends", TYPED_TABLE(stage_section_ends), TABLE_LISTS, &halves_layout, 19u },
	{ "stage_scroll_ends", HALVES(stage_scroll_ends) },
	{ "stage_initial_tile_sets", TYPED_TABLE(stage_initial_tile_sets), TABLE_LISTS, &words_layout, 19u },
	{ "stage_camera_origins_x", HALVES(stage_camera_origins_x) },
	{ "stage_camera_origins_y", HALVES(stage_camera_origins_y) },
	{ "stage_view_offsets_x", HALVES(stage_view_offsets_x) },
	{ "stage_view_offsets_y", HALVES(stage_view_offsets_y) },
	{ "stage_scroll_modes", TYPED_TABLE(stage_scroll_modes), TABLE_LISTS, &halves_layout, 19u },
	{ "stage_fast_scroll_ranges", TYPED_TABLE(stage_fast_scroll_ranges), TABLE_LISTS, &halves_layout, 19u },
	{ "stage_section_speeds", TYPED_TABLE(stage_section_speeds), TABLE_LISTS, &bytes_layout, 19u },
	{ "stage_section_follow_speeds", TYPED_TABLE(stage_section_follow_speeds), TABLE_LISTS, &bytes_layout, 19u },
	{ "stage_tile_sets", TYPED_TABLE(stage_tile_sets), TABLE_LINKS, &stage_tile_set_layout, 19u },
	{ "scroll_skip_panel_text", BYTES(scroll_skip_panel_text) },
	{ "scroll_skip_blank_text", BYTES(scroll_skip_blank_text) },
	{ "scroll_skip_value_lists", TYPED_TABLE(scroll_skip_value_lists), TABLE_LINKS, &scroll_skip_values_layout, 3u },
	{ "scroll_skip_last_points", HALVES(scroll_skip_last_points) },
	{ "ground_layer_picture_palette", HALVES(ground_layer_picture_palette) },
	{ "stage_palette_sets", TYPED_TABLE(stage_palette_sets), TABLE_LINKS, &palette_load_list_layout, 20u },
	{ "stage_tile_bank_bits", BYTES(stage_tile_bank_bits) },
	{ "stage_layer_priorities", BYTES(stage_layer_priorities) },
	{ "stage_layer_disables", BYTES(stage_layer_disables) },
	{ "stage_rowscroll_settings", HALVES(stage_rowscroll_settings) },
	{ "stage_far_layer_widths", BYTES(stage_far_layer_widths) },
	{ "stage_far_layer_block_maps", TYPED_TABLE(stage_far_layer_block_maps), TABLE_LINKS, &bytes_layout, 20u },
	{ "far_layer_quadrant_grid", BYTES(far_layer_quadrant_grid) },
	{ "timed_spawns_2", HALVES(timed_spawns_2) },
	{ "ending_tower_frames", HALVES(ending_tower_frames) },
	{ "ending_dust_cloud_frames", HALVES(ending_dust_cloud_frames) },
	{ "ending_road_frames", HALVES(ending_road_frames) },
	{ "ending_music_cues", HALVES(ending_music_cues) },
	{ "credits_team_logo_parts", HALVES(credits_team_logo_parts) },
	{ "credits_director_parts", HALVES(credits_director_parts) },
	{ "credits_program_parts", HALVES(credits_program_parts) },
	{ "credits_design_parts", HALVES(credits_design_parts) },
	{ "credits_sound_parts", HALVES(credits_sound_parts) },
	{ "credits_voice_actor_parts", HALVES(credits_voice_actor_parts) },
	{ "credits_special_thanks_parts", HALVES(credits_special_thanks_parts) },
	{ "ending_portrait_frames", HALVES(ending_portrait_frames) },
	{ "ending_name_plate_frames", HALVES(ending_name_plate_frames) },
	{ "ending_portrait_palettes", HALVES(ending_portrait_palettes) },
	{ "ending_portrait_backdrop_palettes", HALVES(ending_portrait_backdrop_palettes) },
	{ "timed_spawns_3", HALVES(timed_spawns_3) },
	{ "ending_eggman_turn_frames", HALVES(ending_eggman_turn_frames) },
	{ "ending_sonic_run_frames", HALVES(ending_sonic_run_frames) },
	{ "ending_ray_run_frames", HALVES(ending_ray_run_frames) },
	{ "ending_mighty_run_frames", HALVES(ending_mighty_run_frames) },
	{ "ending_sonic_body_frames", HALVES(ending_sonic_body_frames) },
	{ "ending_sonic_leg_frames", HALVES(ending_sonic_leg_frames) },
	{ "ending_ray_body_frames", HALVES(ending_ray_body_frames) },
	{ "ending_ray_leg_frames", HALVES(ending_ray_leg_frames) },
	{ "ending_mighty_body_frames", HALVES(ending_mighty_body_frames) },
	{ "ending_mighty_leg_frames", HALVES(ending_mighty_leg_frames) },
	{ "ending_debris_1_path", HALVES(ending_debris_1_path) },
	{ "ending_debris_2_path", HALVES(ending_debris_2_path) },
	{ "ending_debris_3_path", HALVES(ending_debris_3_path) },
	{ "ending_tower_blast_frames", HALVES(ending_tower_blast_frames) },
	{ "ending_horizon_blast_frames", HALVES(ending_horizon_blast_frames) },
	{ "ending_big_explosion_frames", HALVES(ending_big_explosion_frames) },
	{ "ending_big_explosion_frames_2", HALVES(ending_big_explosion_frames_2) },
	{ "stage_template_spawns", TYPED_TABLE(stage_template_spawns), TABLE_LISTS, &ring_row_layout, 19u },
	{ "stage_object_templates", TYPED_TABLE(stage_object_templates), TABLE_RECORDS, &stage_object_template_layout },
	{ "ring_animation", HALVES(ring_animation) },
	{ "ring_glint_animation", HALVES(ring_glint_animation) },
	{ "ring_sparkle_animation", HALVES(ring_sparkle_animation) },
	{ "stage_spawns_by_handler", TYPED_TABLE(stage_spawns_by_handler), TABLE_LISTS, &handler_spawn_record_layout, 19u },
	{ "spiked_roller_kinds", TYPED_TABLE(spiked_roller_kinds), TABLE_LISTS, &spiked_roller_kind_layout },
	{ "spiked_roller_part_frames", BYTES(spiked_roller_part_frames) },
	{ "catapult_launch_delays", HALVES(catapult_launch_delays) },
	{ "object_pair_templates", TYPED_TABLE(object_pair_templates), TABLE_RECORDS, &object_pair_template_layout },
	{ "stage_03_floor_block_kinds", TYPED_TABLE(stage_03_floor_block_kinds), TABLE_RECORDS, &stage_03_floor_block_kind_layout, 7u },
	{ "spiked_roller_animation", HALVES(spiked_roller_animation) },
	{ "spiked_roller_frames", HALVES(spiked_roller_frames) },
	{ "spiked_roller_animation_speeds", BYTES(spiked_roller_animation_speeds) },
	{ "spiked_roller_events", TYPED_TABLE(spiked_roller_events), TABLE_LISTS, &halves_layout },
	{ "roller_wall_fragment_count", HALVES(roller_wall_fragment_count) },
	{ "roller_wall_fragments", TYPED_TABLE(roller_wall_fragments), TABLE_RECORDS, &rock_debris_piece_layout },
	{ "spiked_roller_rumble_delays", BYTES(spiked_roller_rumble_delays) },
	{ "flame_animation", HALVES(flame_animation) },
	{ "fireball_animation", TYPED_TABLE(fireball_animation), TABLE_RECORDS, &moving_animation_layout, 1u },
	{ "fireball_emitter_lists", TYPED_TABLE(fireball_emitter_lists), TABLE_LISTS, &fireball_emitter_list_layout },
	{ "boulder_animation", HALVES(boulder_animation) },
	{ "door_fragments", TYPED_TABLE(door_fragments), TABLE_RECORDS, &door_fragment_layout },
	{ "door_roller_layout", TYPED_TABLE(door_roller_layout), TABLE_RECORDS, &door_roller_spawn_layout },
	{ "object_steps", TYPED_TABLE(object_steps), TABLE_RECORDS, &back_zone_record_layout },
	{ "floor_sign_sprites", HALVES(floor_sign_sprites) },
	{ "screen_sign_kinds", TYPED_TABLE(screen_sign_kinds), TABLE_RECORDS, &screen_sign_kind_layout },
	{ "object_kinds", TYPED_TABLE(object_kinds), TABLE_RECORDS, &sign_kind_layout },
	{ "cage_bar_animation", HALVES(cage_bar_animation) },
	{ "bubble_animation", HALVES(bubble_animation) },
	{ "bubble_heights", HALVES(bubble_heights) },
	{ "pacer_end_positions", HALVES(pacer_end_positions) },
	{ "opening_ground_animation", HALVES(opening_ground_animation) },
	{ "opening_machine_landed_animation", TYPED_TABLE(opening_machine_landed_animation), TABLE_RECORDS, &part_list_animation_layout, 1u },
	{ "opening_machine_fly_away_animation", TYPED_TABLE(opening_machine_fly_away_animation), TABLE_RECORDS, &part_list_animation_layout, 1u },
	{ "opening_machine_leap_animation", TYPED_TABLE(opening_machine_leap_animation), TABLE_RECORDS, &part_list_animation_layout, 1u },
	{ "how_to_play_button_hand_animation", TYPED_TABLE(how_to_play_button_hand_animation), TABLE_RECORDS, &part_list_animation_layout, 1u },
	{ "how_to_play_button_hand_parts", TYPED_TABLE(how_to_play_button_hand_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "how_to_play_trackball_animation", HALVES(how_to_play_trackball_animation) },
	{ "how_to_play_button_presses", HALVES(how_to_play_button_presses) },
	{ "machine_animation", HALVES(machine_animation) },
	{ "machine_flame_animation", HALVES(machine_flame_animation) },
	{ "machine_fire_script", HALVES(machine_fire_script) },
	{ "spawns_with_next_handler", TYPED_TABLE(machine_fireballs), TABLE_RECORDS, &machine_fireball_list_layout, 1u },
	{ "fire_vent_list", HALVES(fire_vent_list) },
	{ "fire_vent_blast_animation", HALVES(fire_vent_blast_animation) },
	{ "fire_vent_glow_palettes", HALVES(fire_vent_glow_palettes) },
	{ "fire_vent_blast_palettes", HALVES(fire_vent_blast_palettes) },
	{ "scenery_sprite_kinds", TYPED_TABLE(scenery_sprite_kinds), TABLE_LISTS, &scenery_kind_record_layout, 14u },
	{ "eggman_speech_scripts", TYPED_TABLE(eggman_speech_scripts), TABLE_LISTS, &eggman_speech_step_layout },
	{ "ram_target_part_list_2", TYPED_TABLE(ram_target_part_list_2), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "ram_target_part_list_3", TYPED_TABLE(ram_target_part_list_3), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "scenery_sprite_palettes", HALVES(scenery_sprite_palettes) },
	{ "ram_target_damage_script", TYPED_TABLE(ram_target_damage_script), TABLE_RECORDS, &ram_target_damage_step_layout },
	{ "ram_target_animation", HALVES(ram_target_animation) },
	{ "ram_target_debris_count", HALVES(ram_target_debris_count) },
	{ "ram_target_debris", TYPED_TABLE(ram_target_debris), TABLE_RECORDS, &ram_target_piece_layout },
	{ "group_leader_hold_records", TYPED_TABLE(group_leader_hold_records), TABLE_LISTS, &group_leader_hold_record_layout, 5u },
	{ "collapsing_bridge_plank_animation", HALVES(collapsing_bridge_plank_animation) },
	{ "burning_boulder_flame_layout", TYPED_TABLE(burning_boulder_flame_layout), TABLE_RECORDS, &burning_boulder_flame_offset_layout },
	{ "burning_boulder_roll_animation", HALVES(burning_boulder_roll_animation) },
	{ "falling_ember_speeds", HALVES(falling_ember_speeds) },
	{ "falling_ember_animation", HALVES(falling_ember_animation) },
	{ "falling_ember_slope_burst_animation", HALVES(falling_ember_slope_burst_animation) },
	{ "falling_ember_burst_animation", HALVES(falling_ember_burst_animation) },
	{ "burning_boulder_records", TYPED_TABLE(burning_boulder_records), TABLE_RECORDS, &burning_boulder_record_layout },
	{ "burning_boulder_roll_rates", BYTES(burning_boulder_roll_rates) },
	{ "seesaw_parts", TYPED_TABLE(seesaw_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "seesaw_animation", HALVES(seesaw_animation) },
	{ "scene_carrier_records", TYPED_TABLE(scene_carrier_records), TABLE_LISTS, &scene_carrier_record_layout },
	{ "fire_wall_parts", TYPED_TABLE(fire_wall_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "fire_trench_flame_heights", HALVES(fire_trench_flame_heights) },
	{ "fire_trench_flame_animation", HALVES(fire_trench_flame_animation) },
	{ "ember_emitter_end_positions", HALVES(ember_emitter_end_positions) },
	{ "bridge_fire_script", HALVES(bridge_fire_script) },
	{ "lava_flow_animation", HALVES(lava_flow_animation) },
	{ "lava_flow_parts", TYPED_TABLE(lava_flow_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "lava_flow_script", HALVES(lava_flow_script) },
	{ "lava_steam_animation", HALVES(lava_steam_animation) },
	{ "lava_steam_puff_count", HALVES(lava_steam_puff_count) },
	{ "lava_steam_puff_offsets", HALVES(lava_steam_puff_offsets) },
	{ "lava_flame_animation", HALVES(lava_flame_animation) },
	{ "lava_flame_animation_2", HALVES(lava_flame_animation_2) },
	{ "fire_wall_animation", HALVES(fire_wall_animation) },
	{ "icicle_dropper_records", TYPED_TABLE(icicle_dropper_records), TABLE_LISTS, &icicle_dropper_record_layout },
	{ "ice_floor_floors", TYPED_TABLE(ice_floors), TABLE_RECORDS, &ice_floor_layout, 2u },
	{ "icicle_crack_animation", TYPED_TABLE(icicle_crack_animation), TABLE_RECORDS, &moving_animation_layout, 1u },
	{ "sand_face_animation", HALVES(sand_face_animation) },
	{ "sand_face_fall_animation", HALVES(sand_face_fall_animation) },
	{ "sand_stream_frames", HALVES(sand_stream_frames) },
	{ "sand_face_parts", TYPED_TABLE(sand_face_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "sand_stream_parts", TYPED_TABLE(sand_stream_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "sinkhole_animation", HALVES(sinkhole_animation) },
	{ "rimmed_sinkhole_animation", HALVES(rimmed_sinkhole_animation) },
	{ "sinkhole_growth_records", HALVES(sinkhole_growth_records) },
	{ "quicksand_palettes", HALVES(quicksand_palettes) },
	{ "tornado_column_animation", HALVES(tornado_column_animation) },
	{ "tornado_column_top_frames", HALVES(tornado_column_top_frames) },
	{ "tornado_records", TYPED_TABLE(tornado_records), TABLE_LISTS, &tornado_start_record_layout },
	{ "tornado_kind_0_end_record", HALVES(tornado_kind_0_end_record) },
	{ "quicksand_parts", TYPED_TABLE(quicksand_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "quicksand_animation", HALVES(quicksand_animation) },
	{ "sink_swirl_effects", TYPED_TABLE(sink_swirl_effects), TABLE_RECORDS, &sink_swirl_effect_layout },
	{ "fire_front_paths", TYPED_TABLE(fire_front_paths), TABLE_LISTS, &fire_front_path_start_layout },
	{ "biting_head_paths", TYPED_TABLE(biting_head_paths), TABLE_LISTS, &biting_head_path_start_layout },
	{ "biting_head_frames", HALVES(biting_head_frames) },
	{ "biting_head_move_frames", HALVES(biting_head_move_frames) },
	{ "biting_head_bite_steps", HALVES(biting_head_bite_steps) },
	{ "biting_head_bite_step_records", TYPED_TABLE(biting_head_bite_step_records), TABLE_RECORDS, &biting_head_bite_step_layout },
	{ "biting_head_parts", TYPED_TABLE(biting_head_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "biting_head_bounce", BYTES(biting_head_bounce) },
	{ "biting_head_clip_entry", BYTES(biting_head_clip_entry) },
	{ "brick_wall_bricks", HALVES(brick_wall_bricks) },
	{ "brick_wall_brick_records", TYPED_TABLE(brick_wall_brick_records), TABLE_RECORDS, &brick_wall_brick_layout },
	{ "brick_wall_dust", HALVES(brick_wall_dust) },
	{ "brick_wall_dust_records", HALVES(brick_wall_dust_records) },
	{ "brick_dust_animation", HALVES(brick_dust_animation) },
	{ "saw_blade_animation", HALVES(saw_blade_animation) },
	{ "saw_sparks_animation", HALVES(saw_sparks_animation) },
	{ "rising_saw_paths", TYPED_TABLE(rising_saw_paths), TABLE_LISTS, &rising_saw_path_start_layout },
	{ "saw_shaft_animation", HALVES(saw_shaft_animation) },
	{ "grate_step_cut_animation", HALVES(grate_step_cut_animation) },
	{ "grate_step_debris", TYPED_TABLE(grate_step_debris), TABLE_RECORDS, &grate_step_debris_list_layout, 1u },
	{ "geyser_animation", TYPED_TABLE(geyser_animation), TABLE_RECORDS, &moving_animation_layout, 1u },
	{ "geyser_jet_animation", TYPED_TABLE(geyser_jet_animation), TABLE_RECORDS, &moving_animation_layout, 1u },
	{ "geyser_row_patterns", TYPED_TABLE(geyser_row_patterns), TABLE_LISTS, &bytes_layout },
	{ "geyser_fronts", TYPED_TABLE(geyser_fronts), TABLE_LISTS, &geyser_front_record_layout },
	{ "waterfall_parts", TYPED_TABLE(waterfall_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "waterfall_animation", HALVES(waterfall_animation) },
	{ "river_raft_spawners", TYPED_TABLE(river_raft_spawners), TABLE_LISTS, &river_raft_spawner_record_layout },
	{ "river_raft_fall_animation", HALVES(river_raft_fall_animation) },
	{ "river_raft_foam_animation", HALVES(river_raft_foam_animation) },
	{ "river_raft_fall_palettes", HALVES(river_raft_fall_palettes) },
	{ "stone_block_positions", HALVES(stone_block_positions) },
	{ "geyser_line_starts", TYPED_TABLE(geyser_line_starts), TABLE_RECORDS, &geyser_line_start_layout },
	{ "geyser_burst_animation", HALVES(geyser_burst_animation) },
	{ "geyser_burst_spray_animation", HALVES(geyser_burst_spray_animation) },
	{ "propeller_machine_parts", TYPED_TABLE(propeller_machine_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "propeller_machine_animation", HALVES(propeller_machine_animation) },
	{ "propeller_machine_path", HALVES(propeller_machine_path) },
	{ "barred_gate_animation", HALVES(barred_gate_animation) },
	{ "scene_anchor_positions", HALVES(scene_anchor_positions) },
	{ "railing_parts", TYPED_TABLE(railing_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "direction_to_player_offsets", HALVES(direction_to_player_offsets) },
	{ "explosion_frames", HALVES(explosion_frames) },
	{ "debris_frames", HALVES(debris_frames) },
	{ "text_frames", HALVES(text_frames) },
	{ "ranking_letter_sprites", HALVES(ranking_letter_sprites) },
	{ "ranking_entry_x", HALVES(ranking_entry_x) },
	{ "ranking_entry_buttons", BYTES(ranking_entry_buttons) },
	{ "ranking_rank_texts", BYTES(ranking_rank_texts) },
	{ "countdown_second_texts", BYTES(countdown_second_texts) },
	{ "out_of_rank_text", BYTES(out_of_rank_text) },
	{ "default_ranking", TYPED_TABLE(default_ranking), TABLE_RECORDS, &default_ranking_record_layout },
	{ "ranking_row_numbers", BYTES(ranking_row_numbers) },
	{ "ranking_portrait_frames", TYPED_TABLE(ranking_portrait_frames), TABLE_LINKS, &halves_layout, 3u },
	{ "ranking_portrait_palettes", HALVES(ranking_portrait_palettes) },
	{ "ranking_name_sprites", HALVES(ranking_name_sprites) },
	{ "ranking_stage_sprites", HALVES(ranking_stage_sprites) },
	{ "chooser_idle_steps", BYTES(chooser_idle_steps) },
	{ "chooser_portrait_frames", HALVES(chooser_portrait_frames) },
	{ "chooser_portrait_palettes", HALVES(chooser_portrait_palettes) },
	{ "chooser_x_by_player", HALVES(chooser_x_by_player) },
	{ "chooser_button_bits", BYTES(chooser_button_bits) },
	{ "character_taken_bits", BYTES(character_taken_bits) },
	{ "chooser_player_labels", HALVES(chooser_player_labels) },
	{ "character_name_sprites", HALVES(character_name_sprites) },
	{ "join_chooser_portraits", HALVES(join_chooser_portraits) },
	{ "join_chooser_palettes", HALVES(join_chooser_palettes) },
	{ "chooser_voice_sounds", BYTES(chooser_voice_sounds) },
	{ "player_select_title_palettes", HALVES(player_select_title_palettes) },
	{ "wall_spawns", TYPED_TABLE(wall_spawns), TABLE_LISTS, &wall_spawn_layout, 19u },
	{ "wall_kinds", TYPED_TABLE(wall_kinds), TABLE_RECORDS, &wall_kind_layout },
	{ "falling_grate_animation", HALVES(falling_grate_animation) },
	{ "object_group_spawns", TYPED_TABLE(object_group_spawns), TABLE_LISTS, &group_spawn_record_layout, 19u },
	{ "stage_object_records", TYPED_TABLE(stage_object_records), TABLE_RECORDS, &stage_object_record_layout },
	{ "lava_rock_parts", TYPED_TABLE(lava_rock_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "lava_column_animation", HALVES(lava_column_animation) },
	{ "lava_column_parts", TYPED_TABLE(lava_column_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "lava_rock_glow_palettes", HALVES(lava_rock_glow_palettes) },
	{ "ice_platform_piece_parts_2", TYPED_TABLE(ice_platform_falling_piece_parts), TABLE_RECORDS, &sprite_part_list_layout, 1u },
	{ "stage_record_spawns", TYPED_TABLE(bridge_spawns), TABLE_LISTS, &bridge_spawn_record_layout, 19u },
	{ "stage_object_records_2", TYPED_TABLE(bridge_plank_records), TABLE_RECORDS, &bridge_plank_record_layout },
	{ "rope_bridge_rope_offsets", HALVES(rope_bridge_rope_offsets) },
	{ "wide_rope_bridge_rope_offsets", HALVES(wide_rope_bridge_rope_offsets) },
	{ "stage_00_rock_count", HALVES(stage_00_rock_count) },
	{ "stage_00_rock_pieces", TYPED_TABLE(stage_00_rock_pieces), TABLE_RECORDS, &rock_debris_piece_layout },
	{ "stage_00_platform_break_animation", HALVES(stage_00_platform_break_animation) },
	{ "stage_00_geyser_animation", HALVES(stage_00_geyser_animation) },
	{ "stage_00_geyser_column_sprites", HALVES(stage_00_geyser_column_sprites) },
	{ "stage_00_geyser_speeds", HALVES(stage_00_geyser_speeds) },
	{ "falling_rock_count", HALVES(falling_rock_count) },
	{ "falling_rocks", TYPED_TABLE(falling_rocks), TABLE_RECORDS, &falling_rock_layout },
	{ "message_box_kinds", HALVES(message_box_kinds) },
	{ "event_0f_messages", HALVES(messages_mode_list) },
	{ "stage_06_lightning_strikes", TYPED_TABLE(stage_06_lightning_strikes), TABLE_RECORDS, &stage_06_lightning_strike_layout },
	{ "event_1a_scroll_script", HALVES(event_1a_scroll_script) },
	{ "event_1a_first_scroll_mode", HALVES(event_1a_first_scroll_mode) },
	{ "event_1a_first_scroll_speed", HALVES(event_1a_first_scroll_speed) },
	{ "escape_countdown_digits", HALVES(escape_countdown_digits) },
	{ "map_wipe_in_windows", HALVES(map_wipe_in_windows) },
	{ "map_wipe_out_windows", HALVES(map_wipe_out_windows) },
	{ "map_wipe_next_windows", HALVES(map_wipe_next_windows) },
	{ "map_stage_positions", HALVES(map_stage_positions) },
	{ "map_marker_layouts", HALVES(map_marker_layouts) },
	{ "stage_map_markers", BYTES(stage_map_markers) },
	{ "stage_map_trails", TYPED_TABLE(stage_map_trails), TABLE_LINKS, &map_trail_layout, 20u },
	{ "map_eggman_gesture_frames", BYTES(map_eggman_gesture_frames) },
	{ "stage_map_icons", HALVES(stage_map_icons) },
	{ "next_stage_map_icons", HALVES(next_stage_map_icons) },
	{ "stage_map_sounds_1", BYTES(stage_map_sounds_1) },
	{ "stage_map_sounds_2", BYTES(stage_map_sounds_2) },
	{ "stage_map_sounds_3", BYTES(stage_map_sounds_3) },
	{ "title_sonic_loop_frames", BYTES(title_sonic_loop_frames) },
	{ "title_sonic_rise_heights", BYTES(title_sonic_rise_heights) },
	{ "title_ray_frames", HALVES(title_ray_frames) },
	{ "title_mighty_frames", HALVES(title_mighty_frames) },
	{ "timed_spawns", HALVES(timed_spawns) },
	{ "title_smoke_puff_frames", HALVES(title_smoke_puff_frames) },
	{ "stage_ring_bonus_percents", BYTES(stage_ring_bonus_percents) },
	{ "stage_ring_counts", BYTES(stage_ring_counts) },
	{ "ring_tally_blink_palettes", HALVES(ring_tally_blink_palettes) },
	{ "percent_digit_sprites", HALVES(percent_digit_sprites) },
	{ "ring_tally_character_sounds", BYTES(ring_tally_character_sounds) },
	{ "ring_tally_backdrop_palettes", HALVES(ring_tally_backdrop_palettes) },
	{ "ring_tally_digits", HALVES(ring_tally_digits) },
	{ "ring_tally_portraits", TYPED_TABLE(ring_tally_portraits), TABLE_LINKS, &halves_layout, 3u },
	{ "angle_octants", HALVES(angle_octants) },
	{ "video_register_defaults", HALVES(video_setting_defaults) },
	{ "attract_sound_mask", WORDS(attract_sound_mask) },
	{ "sprite_control_init", BYTES(sprite_control_init) },
	{ "sprite_list_header", HALVES(sprite_list_header) },
	{ "sprite_buffer_swaps", HALVES(sprite_buffer_swaps) },
	{ "line_direction_steps", HALVES(line_direction_steps) },
	{ "eeprom_defaults", HALVES(eeprom_defaults) },
	{ "default_settings", BYTES(default_settings) },
	{ "ram_test_patterns", TYPED_TABLE(ram_test_patterns), TABLE_LINKS, &halves_layout, 6u },
	{ "rom_checksums", HALVES(rom_checksums) },
	{ "rom_checksum_ic8", HALVES(rom_checksum_ic8) },
	{ "common_start_prompt_texts", TYPED_TABLE(common_start_prompt_texts), TABLE_LISTS, &bytes_layout, 4u },
	{ "start_prompt_texts", TYPED_TABLE(start_prompt_texts), TABLE_LISTS, &bytes_layout, 4u },
	{ "common_start_prompt_position", HALVES(common_start_prompt_position) },
	{ "start_prompt_positions_3p", HALVES(start_prompt_positions_3p) },
	{ "start_prompt_position_p2", HALVES(start_prompt_position_p2) },
	{ "start_prompt_position_p3", HALVES(start_prompt_position_p3) },
	{ "start_prompt_positions_2p", HALVES(start_prompt_positions_2p) },
	{ "common_credit_position", HALVES(common_credit_position) },
	{ "credit_positions_3p", HALVES(credit_positions_3p) },
	{ "credit_position_p2", HALVES(credit_position_p2) },
	{ "credit_position_p3", HALVES(credit_position_p3) },
	{ "credit_positions_2p", HALVES(credit_positions_2p) },
	{ "stage_spawns_by_type", TYPED_TABLE(stage_spawns_by_type), TABLE_LINKS, &halves_layout, 19u },
	{ "sine_table", HALVES(sine_table) },
	{ "cosine_table", HALVES(cosine_table) },
	{ "sine_of_300", HALVES(sine_of_300) },
	{ "cosine_of_300", HALVES(cosine_of_300) },
	{ "angle_ratios", BYTES(angle_ratios) },
	{ "text_font", HALVES(text_font) },
	{ "text_font", BYTES(text_font_rows), 0u, NULL, FONT_4BPP_CHARACTERS * 32u },
	{ "ending_eggman_flight_path", HALVES(ending_eggman_flight_path) },
	{ "fraction_slash_top_rows", WORDS(fraction_slash_top_rows) },
	{ "fraction_slash_bottom_rows", WORDS(fraction_slash_bottom_rows) },
	{ "warning_screen_text", BYTES(warning_screen_text) },
	{ "default_palette_list", TYPED_TABLE(default_palette_list), TABLE_RECORDS, &palette_load_list_layout, 1u },
	{ "tile_bank_1_palette_list", TYPED_TABLE(tile_bank_1_palette_list), TABLE_RECORDS, &palette_load_list_layout, 1u },
	{ "tile_bank_0_palette_list", TYPED_TABLE(tile_bank_0_palette_list), TABLE_RECORDS, &palette_load_list_layout, 1u },
	{ "stage_palettes", TYPED_TABLE(stage_palettes), TABLE_RECORDS, &stage_palette_layout, 20u },
	{ "stage_floor_blocks", TYPED_TABLE(stage_floor_blocks), TABLE_LISTS, &floor_block_list_layout, 19u },
	{ "no_floor_block", TYPED_TABLE(no_floor_block), TABLE_RECORDS, &floor_block_layout, 1u },
	{ "floor_slopes", TYPED_TABLE(floor_slopes), TABLE_RECORDS, &floor_slope_layout, 17u },
	{ "slope_speed_direction_pairs", HALVES(slope_speed_direction_pairs) },
	{ "floor_types", TYPED_TABLE(floor_types), TABLE_RECORDS, &floor_block_type_layout, 40u },
	{ "floor_types", TYPED_TABLE(climb_walls), TABLE_RECORDS, &climb_wall_layout, 7u, NULL, 160u },
	{ "floor_types", HALVES(pushing_floors), 0u, NULL, 280u },
	{ "floor_types", HALVES(slippery_floors), 0u, NULL, 284u },
	{ "floor_types", HALVES(liquid_floors), 0u, NULL, 320u },
	{ "stage_floor_block_bounds", TYPED_TABLE(stage_floor_block_bounds), TABLE_LISTS, &floor_outline_list_layout, 19u },
	{ "sonic_standing_animations", TYPED_TABLE(sonic_standing_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "mighty_standing_animations", TYPED_TABLE(mighty_standing_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "ray_standing_animations", TYPED_TABLE(ray_standing_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "sonic_walking_animations", TYPED_TABLE(sonic_walking_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "mighty_walking_animations", TYPED_TABLE(mighty_walking_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "ray_walking_animations", TYPED_TABLE(ray_walking_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "sonic_running_animations", TYPED_TABLE(sonic_running_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "mighty_running_animations", TYPED_TABLE(mighty_running_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "ray_running_animations", TYPED_TABLE(ray_running_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "sonic_running_fast_animations", TYPED_TABLE(sonic_running_fast_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "mighty_running_fast_animations", TYPED_TABLE(mighty_running_fast_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "ray_running_fast_animations", TYPED_TABLE(ray_running_fast_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "sonic_alternate_run_animations", TYPED_TABLE(sonic_alternate_run_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "mighty_alternate_run_animations", TYPED_TABLE(mighty_alternate_run_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "ray_alternate_run_animations", TYPED_TABLE(ray_alternate_run_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "sonic_attack_jump_animations", TYPED_TABLE(sonic_attack_jump_animations), TABLE_LISTS, &attack_jump_animation_layout, 16u },
	{ "sonic_plain_jump_animations", TYPED_TABLE(sonic_plain_jump_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "mighty_attack_jump_animations", TYPED_TABLE(mighty_attack_jump_animations), TABLE_LISTS, &attack_jump_animation_layout, 16u },
	{ "mighty_plain_jump_animations", TYPED_TABLE(mighty_plain_jump_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "ray_attack_jump_animations", TYPED_TABLE(ray_attack_jump_animations), TABLE_LISTS, &attack_jump_animation_layout, 16u },
	{ "ray_plain_jump_animations", TYPED_TABLE(ray_plain_jump_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "teetering_animations", TYPED_TABLE(teetering_animations), TABLE_RECORDS, &teeter_sides_layout, 3u },
	{ "sonic_near_edge_fall_animation", TYPED_TABLE(sonic_near_edge_fall_animation), TABLE_RECORDS, &moving_animation_layout, 1u },
	{ "mighty_near_edge_fall_animation", TYPED_TABLE(mighty_near_edge_fall_animation), TABLE_RECORDS, &moving_animation_layout, 1u },
	{ "ray_near_edge_fall_animation", TYPED_TABLE(ray_near_edge_fall_animation), TABLE_RECORDS, &moving_animation_layout, 1u },
	{ "sonic_far_edge_hang_animations", TYPED_TABLE(sonic_far_edge_hang_animations), TABLE_RECORDS, &edge_hang_animations_layout, 1u },
	{ "sonic_near_edge_hang_animations", TYPED_TABLE(sonic_near_edge_hang_animations), TABLE_RECORDS, &edge_hang_animations_layout, 1u },
	{ "mighty_far_edge_hang_animations", TYPED_TABLE(mighty_far_edge_hang_animations), TABLE_RECORDS, &edge_hang_animations_layout, 1u },
	{ "mighty_near_edge_hang_animations", TYPED_TABLE(mighty_near_edge_hang_animations), TABLE_RECORDS, &edge_hang_animations_layout, 1u },
	{ "ray_far_edge_hang_animations", TYPED_TABLE(ray_far_edge_hang_animations), TABLE_RECORDS, &edge_hang_animations_layout, 1u },
	{ "ray_near_edge_hang_animations", TYPED_TABLE(ray_near_edge_hang_animations), TABLE_RECORDS, &edge_hang_animations_layout, 1u },
	{ "sonic_climb_animation", HALVES(sonic_climb_animation) },
	{ "sonic_climb_over_animation", TYPED_TABLE(sonic_climb_over_animation), TABLE_RECORDS, &moving_animation_layout, 1u },
	{ "sonic_climb_sideways_animation", HALVES(sonic_climb_sideways_animation) },
	{ "mighty_climb_animation", HALVES(mighty_climb_animation) },
	{ "mighty_climb_over_animation", TYPED_TABLE(mighty_climb_over_animation), TABLE_RECORDS, &moving_animation_layout, 1u },
	{ "mighty_climb_sideways_animation", HALVES(mighty_climb_sideways_animation) },
	{ "ray_climb_animation", HALVES(ray_climb_animation) },
	{ "ray_climb_over_animation", TYPED_TABLE(ray_climb_over_animation), TABLE_RECORDS, &moving_animation_layout, 1u },
	{ "ray_climb_sideways_animation", HALVES(ray_climb_sideways_animation) },
	{ "sonic_skid_animations", TYPED_TABLE(sonic_skid_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "mighty_skid_animations", TYPED_TABLE(mighty_skid_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "ray_skid_animations", TYPED_TABLE(ray_skid_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "sonic_hurt_animations", TYPED_TABLE(sonic_hurt_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "mighty_hurt_animations", TYPED_TABLE(mighty_hurt_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "ray_hurt_animations", TYPED_TABLE(ray_hurt_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "sonic_shocked_animations", TYPED_TABLE(sonic_shocked_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "mighty_shocked_animations", TYPED_TABLE(mighty_shocked_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "ray_shocked_animations", TYPED_TABLE(ray_shocked_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "attack_power_3_effect_animations", TYPED_TABLE(attack_power_3_effect_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "attack_power_4_effect_animations", TYPED_TABLE(attack_power_4_effect_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "sonic_bounce_records", TYPED_TABLE(sonic_bounce_records), TABLE_RECORDS, &player_bounce_record_layout, 4u },
	{ "ray_bounce_records", TYPED_TABLE(ray_bounce_records), TABLE_RECORDS, &player_bounce_record_layout, 4u },
	{ "mighty_bounce_records", TYPED_TABLE(mighty_bounce_records), TABLE_RECORDS, &player_bounce_record_layout, 4u },
	{ "sonic_drift_animation", HALVES(sonic_drift_animation) },
	{ "drift_minus_x_start_animation", HALVES(drift_minus_x_start_animation) },
	{ "drift_minus_x_animation", HALVES(drift_minus_x_animation) },
	{ "drift_plus_x_start_animation", HALVES(drift_plus_x_start_animation) },
	{ "drift_plus_x_animation", HALVES(drift_plus_x_animation) },
	{ "ray_drift_animation", HALVES(ray_drift_animation) },
	{ "mighty_drift_animation", HALVES(mighty_drift_animation) },
	{ "sonic_geyser_hop_animation", HALVES(sonic_geyser_hop_animation) },
	{ "ray_geyser_hop_animation", HALVES(ray_geyser_hop_animation) },
	{ "mighty_geyser_hop_animation", HALVES(mighty_geyser_hop_animation) },
	{ "sonic_shrink_away_animation", HALVES(sonic_shrink_away_animation) },
	{ "ray_shrink_away_animation", HALVES(ray_shrink_away_animation) },
	{ "mighty_shrink_away_animation", HALVES(mighty_shrink_away_animation) },
	{ "sonic_state_1b_animation", HALVES(sonic_short_animation) },
	{ "ray_state_1b_animation", HALVES(ray_short_animation) },
	{ "mighty_state_1b_animation", HALVES(mighty_short_animation) },
	{ "sonic_opening_run_animation", HALVES(sonic_opening_run_animation) },
	{ "sonic_opening_voice_animation", HALVES(sonic_opening_voice_animation) },
	{ "ray_opening_run_animation", HALVES(ray_opening_run_animation) },
	{ "ray_opening_voice_animation", HALVES(ray_opening_voice_animation) },
	{ "mighty_opening_run_animation", HALVES(mighty_opening_run_animation) },
	{ "mighty_opening_voice_animation", HALVES(mighty_opening_voice_animation) },
	{ "sonic_stuck_animation", HALVES(sonic_stuck_animation) },
	{ "ray_stuck_animation", HALVES(ray_stuck_animation) },
	{ "mighty_stuck_animation", HALVES(mighty_stuck_animation) },
	{ "sonic_stuck_struggle_animations", TYPED_TABLE(sonic_stuck_struggle_animations), TABLE_LINKS, &halves_layout, 3u },
	{ "sonic_stuck_escape_animation", HALVES(sonic_stuck_escape_animation) },
	{ "ray_stuck_struggle_animations", TYPED_TABLE(ray_stuck_struggle_animations), TABLE_LINKS, &halves_layout, 3u },
	{ "ray_stuck_escape_animation", HALVES(ray_stuck_escape_animation) },
	{ "mighty_stuck_struggle_animations", TYPED_TABLE(mighty_stuck_struggle_animations), TABLE_LINKS, &halves_layout, 3u },
	{ "mighty_stuck_escape_animation", HALVES(mighty_stuck_escape_animation) },
	{ "stuck_effect_animation", HALVES(stuck_effect_animation) },
	{ "ledge_recover_headings", HALVES(ledge_recover_headings) },
	{ "floor_type_player_states", BYTES(floor_type_player_states) },
	{ "screen_edge_scroll_carry_flags", BYTES(screen_edge_scroll_carry_flags) },
	{ "skid_dust_animation", HALVES(skid_dust_animation) },
	{ "player_palette_lists", TYPED_TABLE(player_palette_lists), TABLE_LINKS, &halves_layout, 57u },
	{ "floor_block_side_codes", BYTES(floor_block_side_codes) },
	{ "heading_speed_factors", HALVES(heading_speed_factors) },
	{ "screen_edge_push_directions", HALVES(screen_edge_push_directions) },
	{ "max_health_by_setting", HALVES(max_health_by_setting) },
	{ "hud_gauge_positions_3p", HALVES(hud_gauge_positions_3p) },
	{ "hud_gauge_positions_2p", HALVES(hud_gauge_positions_2p) },
	{ "hud_portrait_positions_3p", HALVES(hud_portrait_positions_3p) },
	{ "hud_portrait_positions_2p", HALVES(hud_portrait_positions_2p) },
	{ "hud_portrait_sprites", HALVES(hud_portrait_sprites) },
	{ "hud_stage_rings_positions", HALVES(hud_stage_rings_positions) },
	{ "floor_1_facing_bases", BYTES(platform_run_facings) },
	{ "shocked_palettes", HALVES(shocked_palettes) },
	{ "fall_sprite_priorities", BYTES(fall_sprite_priorities) },
	{ "hop_speeds_by_speed", HALVES(hop_speeds_by_speed) },
	{ "shrink_away_positions", HALVES(shrink_away_positions) },
	{ "hud_prompt_positions_3p", HALVES(hud_prompt_positions_3p) },
	{ "hud_prompt_positions_2p", HALVES(hud_prompt_positions_2p) },
	{ "hud_wait_text", BYTES(hud_wait_text) },
	{ "hud_text_positions_3p", HALVES(hud_text_positions_3p) },
	{ "hud_text_positions_2p", HALVES(hud_text_positions_2p) },
	{ "hud_message_blank_text", BYTES(hud_message_blank_text) },
	{ "opening_scene_player_positions", HALVES(opening_scene_player_positions) },
	{ "attack_text", BYTES(attack_text) },
	{ "sinking_shadow_animation", HALVES(sinking_shadow_animation) },
	{ "player_state_stops_move", BYTES(player_state_stops_move) },
	{ "stage_player_entries", HALVES(stage_player_entries) },
	{ "sonic_floor_8_ride_animation", HALVES(sonic_floor_8_ride_animation) },
	{ "ray_floor_8_ride_animation", HALVES(ray_floor_8_ride_animation) },
	{ "mighty_floor_8_ride_animation", HALVES(mighty_floor_8_ride_animation) },
	{ "sonic_floor_8_landing_animation", HALVES(sonic_floor_8_landing_animation) },
	{ "ray_floor_8_landing_animation", HALVES(ray_floor_8_landing_animation) },
	{ "mighty_floor_8_landing_animation", HALVES(mighty_floor_8_landing_animation) },
	{ "hud_continue_positions_3p", HALVES(hud_continue_positions_3p) },
	{ "hud_continue_positions_2p", HALVES(hud_continue_positions_2p) },
	{ "hud_continue_text", BYTES(hud_continue_text) },
	{ "hud_game_over_positions_3p", HALVES(hud_game_over_positions_3p) },
	{ "hud_game_over_positions_2p", HALVES(hud_game_over_positions_2p) },
	{ "hud_game_over_text", BYTES(hud_game_over_text) },
	{ "hud_ring_count_blank_text", BYTES(hud_ring_count_blank_text) },
	{ "hud_ring_count_positions_3p", HALVES(hud_ring_count_positions_3p) },
	{ "hud_ring_count_positions_2p", HALVES(hud_ring_count_positions_2p) },
	{ "stage_goals", TYPED_TABLE(stage_goals), TABLE_LISTS, &stage_goal_layout, 19u },
	{ "sonic_stun_recover_animation", HALVES(sonic_stun_recover_animation) },
	{ "ray_stun_recover_animation", HALVES(ray_stun_recover_animation) },
	{ "mighty_stun_recover_animation", HALVES(mighty_stun_recover_animation) },
	{ "ray_stunned_animation", HALVES(ray_stunned_animation) },
	{ "tumble_effect_y_offsets", HALVES(tumble_effect_y_offsets) },
	{ "tumble_effect_depth_offsets", HALVES(tumble_effect_depth_offsets) },
	{ "blown_away_effect_animation", HALVES(blown_away_effect_animation) },
	{ "tumble_effect_animation", HALVES(tumble_effect_animation) },
	{ "sonic_tumble_animations", TYPED_TABLE(sonic_tumble_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "ray_tumble_animations", TYPED_TABLE(ray_tumble_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "mighty_tumble_animations", TYPED_TABLE(mighty_tumble_animations), TABLE_LISTS, &halves_layout, 16u },
	{ "sonic_knocked_out_animations", TYPED_TABLE(sonic_knocked_out_animations), TABLE_RECORDS, &knocked_out_entry_layout, 4u },
	{ "ray_knocked_out_animations", TYPED_TABLE(ray_knocked_out_animations), TABLE_RECORDS, &knocked_out_entry_layout, 4u },
	{ "mighty_knocked_out_animations", TYPED_TABLE(mighty_knocked_out_animations), TABLE_RECORDS, &knocked_out_entry_layout, 4u },
	{ "sonic_seesaw_launch_animation", HALVES(sonic_seesaw_launch_animation) },
	{ "ray_seesaw_launch_animation", HALVES(ray_seesaw_launch_animation) },
	{ "mighty_seesaw_launch_animation", HALVES(mighty_seesaw_launch_animation) },
	{ "sonic_trapped_animation", HALVES(sonic_trapped_animation) },
	{ "ray_trapped_animation", HALVES(ray_trapped_animation) },
	{ "mighty_trapped_animation", HALVES(mighty_trapped_animation) },
	{ "sonic_trap_struggle_animations", TYPED_TABLE(sonic_trap_struggle_animations), TABLE_LINKS, &halves_layout, 5u },
	{ "ray_trap_struggle_animations", TYPED_TABLE(ray_trap_struggle_animations), TABLE_LINKS, &halves_layout, 5u },
	{ "mighty_trap_struggle_animations", TYPED_TABLE(mighty_trap_struggle_animations), TABLE_LINKS, &halves_layout, 5u },
	{ "sonic_pit_sinking_animation", HALVES(sonic_pit_sinking_animation) },
	{ "ray_pit_sinking_animation", HALVES(ray_pit_sinking_animation) },
	{ "mighty_pit_sinking_animation", HALVES(mighty_pit_sinking_animation) },
	{ "pit_sinking_shadow_animation", HALVES(pit_sinking_shadow_animation) },
	{ "edge_voice_scroll_ranges", HALVES(edge_voice_scroll_ranges) },
	{ "stage_restart_points", TYPED_TABLE(stage_restart_points), TABLE_LISTS, &stage_restart_list_layout, 19u },
	{ "player_path_offsets", TYPED_TABLE(player_paths), TABLE_LISTS, &halves_layout, 86u },
	{ "sound_commands", BYTES(sound_commands) },
	{ "bookkeeping_defaults", HALVES(bookkeeping_defaults) },
	{ "starting_health_by_vitality", BYTES(starting_health_by_vitality) },
	{ "test_menu_cursor_positions", BYTES(test_menu_cursor_positions) },
	{ "game_assignments_cursor_positions", BYTES(game_assignments_cursor_positions) },
	{ "coin_assignments_cursor_positions", BYTES(coin_assignments_cursor_positions) },
	{ "coin_manual_cursor_positions", BYTES(coin_manual_cursor_positions) },
	{ "bookkeeping_cursor_positions", BYTES(bookkeeping_cursor_positions) },
	{ "backup_clear_cursor_positions", BYTES(backup_clear_cursor_positions) },
	{ "test_menu_text", BYTES(test_menu_text) },
	{ "individual_mode_text", BYTES(individual_mode_text) },
	{ "test_menu_output_test_text", BYTES(test_menu_output_test_text) },
	{ "continue_mode_text", BYTES(continue_mode_text) },
	{ "test_cursor_arrow", BYTES(test_cursor_arrow) },
	{ "test_cursor_space", BYTES(test_cursor_space) },
	{ "sound_test_text", BYTES(sound_test_text) },
	{ "crt_test_color_bars", TYPED_TABLE(crt_test_color_bars), TABLE_RECORDS, &crt_test_color_bar_row_layout, 4u },
	{ "crt_test_border_lines", HALVES(crt_test_border_lines) },
	{ "crt_test_1_text", BYTES(crt_test_1_text) },
	{ "crt_test_2_text", BYTES(crt_test_2_text) },
	{ "game_assignments_text", BYTES(game_assignments_text) },
	{ "monitor_flip_normal_text", BYTES(monitor_flip_normal_text) },
	{ "monitor_flip_reverse_text", BYTES(monitor_flip_reverse_text) },
	{ "cabinet_type_texts", TYPED_TABLE(cabinet_type_texts), TABLE_LINKS, &bytes_layout, 2u },
	{ "moving_seat_erase_text", BYTES(moving_seat_erase_text) },
	{ "advertise_sound_off_text", BYTES(advertise_sound_off_text) },
	{ "advertise_sound_on_text", BYTES(advertise_sound_on_text) },
	{ "start_button_use_text", BYTES(start_button_use_text) },
	{ "start_button_no_use_text", BYTES(start_button_no_use_text) },
	{ "moving_seat_use_text", BYTES(moving_seat_use_text) },
	{ "moving_seat_no_use_text", BYTES(moving_seat_no_use_text) },
	{ "vitality_setting_numbers", HALVES(vitality_setting_numbers) },
	{ "output_test_seat_text", BYTES(output_test_seat_text) },
	{ "output_test_no_use_text", BYTES(output_test_no_use_text) },
	{ "output_test_text", BYTES(output_test_text) },
	{ "output_test_1p_on_text", BYTES(output_test_1p_on_text) },
	{ "output_test_1p_off_text", BYTES(output_test_1p_off_text) },
	{ "output_test_2p_on_text", BYTES(output_test_2p_on_text) },
	{ "output_test_2p_off_text", BYTES(output_test_2p_off_text) },
	{ "credits_to_start_texts", TYPED_TABLE(credits_to_start_texts), TABLE_LINKS, &bytes_layout, 2u },
	{ "coins_per_credit_texts", TYPED_TABLE(coins_per_credit_texts), TABLE_LINKS, &bytes_layout, 10u },
	{ "bonus_adder_texts", TYPED_TABLE(bonus_adder_texts), TABLE_LINKS, &bytes_layout, 10u },
	{ "coin_setting_texts", TYPED_TABLE(coin_setting_texts), TABLE_LINKS, &bytes_layout, 26u },
	{ "coin_setting_texts_individual", TYPED_TABLE(coin_setting_texts_individual), TABLE_LINKS, &bytes_layout, 15u },
	{ "individual_coin_setting_numbers", BYTES(individual_coin_setting_numbers) },
	{ "coin_setting_values", BYTES(coin_setting_values) },
	{ "chute_1_credit_cell_positions", BYTES(chute_1_credit_cell_positions) },
	{ "chute_2_credit_cell_positions", BYTES(chute_2_credit_cell_positions) },
	{ "input_test_start_erase_text", BYTES(input_test_start_erase_text) },
	{ "input_test_text_3p", BYTES(input_test_text_3p) },
	{ "input_test_text", BYTES(input_test_text) },
	{ "input_test_chute_3_text", BYTES(input_test_chute_3_text) },
	{ "input_test_chute_2_text", BYTES(input_test_chute_2_text) },
	{ "input_test_bits_3p", BYTES(input_test_bits_3p) },
	{ "input_test_bits_2p", BYTES(input_test_bits_2p) },
	{ "input_test_bits_no_start_3p", BYTES(input_test_bits_no_start_3p) },
	{ "input_test_bits_no_start_2p", BYTES(input_test_bits_no_start_2p) },
	{ "input_test_on_texts_3p", TYPED_TABLE(input_test_on_texts_3p), TABLE_LINKS, &bytes_layout, 10u },
	{ "input_test_on_texts_2p", TYPED_TABLE(input_test_on_texts_2p), TABLE_LINKS, &bytes_layout, 8u },
	{ "input_test_on_texts_no_start_3p", TYPED_TABLE(input_test_on_texts_no_start_3p), TABLE_LINKS, &bytes_layout, 7u },
	{ "input_test_on_texts_no_start_2p", TYPED_TABLE(input_test_on_texts_no_start_2p), TABLE_LINKS, &bytes_layout, 6u },
	{ "input_test_off_texts_3p", TYPED_TABLE(input_test_off_texts_3p), TABLE_LINKS, &bytes_layout, 10u },
	{ "input_test_off_texts_2p", TYPED_TABLE(input_test_off_texts_2p), TABLE_LINKS, &bytes_layout, 8u },
	{ "input_test_off_texts_no_start_3p", TYPED_TABLE(input_test_off_texts_no_start_3p), TABLE_LINKS, &bytes_layout, 7u },
	{ "input_test_off_texts_no_start_2p", TYPED_TABLE(input_test_off_texts_no_start_2p), TABLE_LINKS, &bytes_layout, 6u },
	{ "input_test_coin_1_on_text", BYTES(input_test_coin_1_on_text) },
	{ "input_test_coin_1_off_text", BYTES(input_test_coin_1_off_text) },
	{ "input_test_coin_2_on_text", BYTES(input_test_coin_2_on_text) },
	{ "input_test_coin_2_off_text", BYTES(input_test_coin_2_off_text) },
	{ "input_test_coin_3_on_text", BYTES(input_test_coin_3_on_text) },
	{ "input_test_coin_3_off_text", BYTES(input_test_coin_3_off_text) },
	{ "input_test_trackball_1_good_text", BYTES(input_test_trackball_1_good_text) },
	{ "input_test_trackball_2_good_text", BYTES(input_test_trackball_2_good_text) },
	{ "input_test_trackball_3_good_text", BYTES(input_test_trackball_3_good_text) },
	{ "input_test_cursor_top_limits", HALVES(input_test_cursor_top_limits) },
	{ "input_test_cursor_bottom_limits", HALVES(input_test_cursor_bottom_limits) },
	{ "backup_clear_text", BYTES(backup_clear_text) },
	{ "backup_clear_done_text", BYTES(backup_clear_done_text) },
	{ "backup_clear_completed_text", BYTES(backup_clear_completed_text) },
	{ "memory_test_text", BYTES(memory_test_text) },
	{ "memory_test_done_text", BYTES(memory_test_done_text) },
	{ "memory_test_error_text", BYTES(memory_test_error_text) },
	{ "memory_test_dashes_text", BYTES(memory_test_dashes_text) },
	{ "memory_test_good_offsets", TYPED_TABLE(memory_test_good_texts), TABLE_LISTS, &bytes_layout, 19u, "memory_test_result_texts" },
	{ "memory_test_bad_offsets", TYPED_TABLE(memory_test_bad_texts), TABLE_LISTS, &bytes_layout, 19u, "memory_test_result_texts" },
	{ "eeprom_caution_text", BYTES(eeprom_caution_text) },
	{ "small_large_texts", TYPED_TABLE(small_large_texts), TABLE_LINKS, &bytes_layout, 2u },
	{ "attract_demo_1_inputs", TYPED_TABLE(attract_demo_1_recording), TABLE_RECORDS, &attract_demo_layout, 1u },
	{ "attract_demo_2_inputs", TYPED_TABLE(attract_demo_2_recording), TABLE_RECORDS, &attract_demo_layout, 1u },
	{ "stage_0c_far_layer_script", BYTES(stage_0c_far_layer_script) },
	{ "stage_0d_far_layer_script", BYTES(stage_0d_far_layer_script) },
	{ "stage_0e_far_layer_script", BYTES(stage_0e_far_layer_script) },
	{ "stage_0f_far_layer_script", BYTES(stage_0f_far_layer_script) },
	{ "clear_tile_page_00_script", BYTES(clear_tile_page_00_script) },
	{ "clear_tile_page_03_script", BYTES(clear_tile_page_03_script) },
	{ "clear_tile_page_0a_script", BYTES(clear_tile_page_0a_script) },
	{ "clear_tile_page_0b_script", BYTES(clear_tile_page_0b_script) },
	{ "clear_tile_page_0c_script", BYTES(clear_tile_page_0c_script) },
	{ "clear_tile_page_0d_script", BYTES(clear_tile_page_0d_script) },
	{ "clear_tile_page_0f_script", BYTES(clear_tile_page_0f_script) },
	{ "clear_tile_page_10_script", BYTES(clear_tile_page_10_script) },
	{ "clear_tile_page_11_script", BYTES(clear_tile_page_11_script) },
	{ "clear_tile_page_12_script", BYTES(clear_tile_page_12_script) },
	{ "clear_tile_page_05_script", BYTES(clear_tile_page_05_script) },
	{ "clear_tile_page_06_script", BYTES(clear_tile_page_06_script) },
	{ "clear_tile_page_07_script", BYTES(clear_tile_page_07_script) },
	{ "clear_tile_page_08_script", BYTES(clear_tile_page_08_script) },
	{ "stage_00_tower_top_page_1_script", BYTES(stage_00_tower_top_page_1_script) },
	{ "stage_00_tower_top_page_3_script", BYTES(stage_00_tower_top_page_3_script) },
	{ "stage_00_tower_top_page_0_script", BYTES(stage_00_tower_top_page_0_script) },
	{ "stage_00_tower_top_page_2_script", BYTES(stage_00_tower_top_page_2_script) },
	{ "stage_00_exit_tower_wall_script", BYTES(stage_00_exit_tower_wall_script) },
	{ "stage_00_exit_beam_script", BYTES(stage_00_exit_beam_script) },
	{ "stage_00_exit_beam_end_script", BYTES(stage_00_exit_beam_end_script) },
	{ "stage_00_exit_zoom_page_0_script", BYTES(stage_00_exit_zoom_page_0_script) },
	{ "stage_00_exit_zoom_page_1_script", BYTES(stage_00_exit_zoom_page_1_script) },
	{ "stage_00_exit_zoom_page_2_script", BYTES(stage_00_exit_zoom_page_2_script) },
	{ "cloudy_horizon_script", BYTES(cloudy_horizon_script) },
	{ "stage_06_island_tower_script", BYTES(stage_06_island_tower_script) },
	{ "stage_06_upper_jaw_script", BYTES(stage_06_upper_jaw_script) },
	{ "stage_06_lower_jaw_script", BYTES(stage_06_lower_jaw_script) },
	{ "stage_06_forest_script", BYTES(stage_06_forest_script) },
	{ "stage_00_coast_script", BYTES(stage_00_coast_script) },
	{ "stage_00_horizon_script", BYTES(stage_00_horizon_script) },
	{ "blue_sky_script", BYTES(blue_sky_script) },
	{ "aerial_city_script", BYTES(aerial_city_script) },
	{ "default_far_layer_script", BYTES(default_far_layer_script) },
	{ "stage_04_far_layer_script", BYTES(stage_04_far_layer_script) },
	{ "stage_04_far_layer_fill_script", BYTES(stage_04_far_layer_fill_script) },
	{ "map_monitor_script", BYTES(map_monitor_script) },
	{ "map_eggman_head_script", BYTES(map_eggman_head_script) },
	{ "stage_0a_far_layer_script", BYTES(stage_0a_far_layer_script) },
	{ "stage_10_far_layer_script", BYTES(stage_10_far_layer_script) },
	{ "ending_eggman_machine_script", BYTES(ending_eggman_machine_script) },
	{ "ending_stripes_script", BYTES(ending_stripes_script) },
	{ "sonic_head_pattern_script", BYTES(sonic_head_pattern_script) },
	{ "ending_logo_script", BYTES(ending_logo_script) },
	{ "ending_bars_script", BYTES(ending_bars_script) },
	{ "winners_dont_use_drugs_script", BYTES(winners_dont_use_drugs_script) },
	{ "recycle_it_script", BYTES(recycle_it_script) },
	{ "stage_08_far_layer_script", BYTES(stage_08_far_layer_script) },
	{ "title_sky_script", BYTES(title_sky_script) },
	{ "title_waving_background_script", BYTES(title_waving_background_script) },
	{ "title_copyright_text", BYTES(title_copyright_text) },
	{ "geyser_row_delays", HALVES(geyser_row_delays) },
	{ "wall_editor_far_label", BYTES(wall_editor_far_label) },
	{ "wall_editor_near_label", BYTES(wall_editor_near_label) },
	{ "map_marker_blink_sprites", HALVES(map_marker_blink_sprites) },
	{ "title_sky_cycle_palettes", HALVES(title_sky_cycle_palettes) },
	{ "stage_04_cycle_palettes", HALVES(stage_04_cycle_palettes) },
	{ "stage_09_cycle_palettes", HALVES(stage_09_cycle_palettes) },
	{ "stage_06_cycle_palettes_0", HALVES(stage_06_cycle_palettes_0) },
	{ "stage_06_cycle_palettes_1", HALVES(stage_06_cycle_palettes_1) },
	{ "stage_0a_cycle_palettes_1", HALVES(stage_0a_cycle_palettes_1) },
	{ "stage_0a_cycle_palettes_0", HALVES(stage_0a_cycle_palettes_0) },
	{ "stage_0c_cycle_palettes", HALVES(stage_0c_cycle_palettes) },
	{ "stage_0d_0e_cycle_palettes", HALVES(stage_0d_0e_cycle_palettes) },
	{ "stage_0f_cycle_palettes_0", HALVES(stage_0f_cycle_palettes_0) },
	{ "stage_0f_cycle_palettes_1", HALVES(stage_0f_cycle_palettes_1) },
	{ "stage_10_cycle_palettes_0", HALVES(stage_10_cycle_palettes_0) },
	{ "stage_10_cycle_palettes_1", HALVES(stage_10_cycle_palettes_1) },
	{ "ending_eggman_cycle_palettes", HALVES(ending_eggman_cycle_palettes) },
	{ "object_types", TYPED_TABLE(object_types), TABLE_RECORDS, &object_type_record_layout },
	{ "bookkeeping_chute_3_erase_text", BYTES(bookkeeping_chute_3_erase_text) },
	{ "bookkeeping_text", BYTES(bookkeeping_text) },
	{ "chute_1_coin_text", BYTES(chute_1_coin_text) },
	{ "chute_1_coins_text", BYTES(chute_1_coins_text) },
	{ "chute_2_coin_text", BYTES(chute_2_coin_text) },
	{ "chute_2_coins_text", BYTES(chute_2_coins_text) },
	{ "coin_assignments_common_text", BYTES(coin_assignments_common_text) },
	{ "coin_assignments_text", BYTES(coin_assignments_text) },
	{ "coin_chute_2_label_erase_text", BYTES(coin_chute_2_label_erase_text) },
	{ "coin_chute_labels_text", BYTES(coin_chute_labels_text) },
	{ "coin_chute_type_common_text", BYTES(coin_chute_type_common_text) },
	{ "coin_chute_type_individual_text", BYTES(coin_chute_type_individual_text) },
	{ "coin_credit_rows_erase_text", BYTES(coin_credit_rows_erase_text) },
	{ "coin_manual_page_common_text", BYTES(coin_manual_page_common_text) },
	{ "coin_manual_page_text", BYTES(coin_manual_page_text) },
	{ "coin_setting_erase_text", BYTES(coin_setting_erase_text) },
	{ "coin_setting_number_erase_text", BYTES(coin_setting_number_erase_text) },
	{ "coin_setting_number_manual_text", BYTES(coin_setting_number_manual_text) },
	{ "coin_setting_text_1", BYTES(coin_setting_text_1) },
	{ "coin_setting_text_1_individual", BYTES(coin_setting_text_1_individual) },
	{ "coin_setting_text_manual", BYTES(coin_setting_text_manual) },
	{ "coin_setting_text_manual_individual", BYTES(coin_setting_text_manual_individual) },
	{ "credits_label_text", BYTES(credits_label_text) },
	{ "fraction_digit_font", BYTES(fraction_digit_font) },
	{ "free_play_text", BYTES(free_play_text) },
	{ "two_credits_one_play_text", BYTES(two_credits_one_play_text) },
	{ "sprite_frame_records", HALVES(sprite_frame_records) },
};

const size_t game_table_count = sizeof game_tables / sizeof game_tables[0];

/* the game's first function */
void game_entry(void)
{
	reset();
}
