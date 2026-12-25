/**
 *    Name:        ram.h
 *    Description: the game's variables, data tables and structures
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#ifndef SONIC_RAM_H
#define SONIC_RAM_H


/* the tables of the game's data (table.c) */
extern const void *attract_sequence_data;
#define attract_sequence ((const uint8_t *)attract_sequence_data)
extern const void *mixer_defaults_data;
#define mixer_defaults (*(const uint16_t *)mixer_defaults_data)
extern const void *mixer_default_ground_layer_data;
#define mixer_default_ground_layer (*(const uint16_t *)mixer_default_ground_layer_data)
extern const void *mixer_default_far_layer_data;
#define mixer_default_far_layer (*(const uint16_t *)mixer_default_far_layer_data)
extern const void *stage_events_data;
#define stage_events ((const uint16_t *)stage_events_data)
extern const void *stage_link_points_data;
#define stage_link_points ((const uint16_t *)stage_link_points_data)
extern const void *stage_order_data;
#define stage_order (*(const uint16_t *)stage_order_data)
extern const void *stage_select_cleared_values_data;
#define stage_select_cleared_values ((const uint16_t *)stage_select_cleared_values_data)
extern const void *stage_start_sounds_data;
#define stage_start_sounds ((const uint8_t *)stage_start_sounds_data)
extern const void *stage_layer_blending_data;
#define stage_layer_blending ((const uint16_t *)stage_layer_blending_data)
extern const void *stage_name_banners_data;
#define stage_name_banners ((const uint16_t *)stage_name_banners_data)
extern const void *cleared_banner_x_data;
#define cleared_banner_x (*(const uint16_t *)cleared_banner_x_data)
extern const void *cleared_banner_y_data;
#define cleared_banner_y (*(const uint16_t *)cleared_banner_y_data)
extern const void *slow_floor_run_steps_data;
#define slow_floor_run_steps ((const uint8_t *)slow_floor_run_steps_data)
extern const void *hud_name_positions_3p_data;
#define hud_name_positions_3p ((const uint16_t *)hud_name_positions_3p_data)
extern const void *hud_name_positions_2p_data;
#define hud_name_positions_2p ((const uint16_t *)hud_name_positions_2p_data)
extern const void *sink_depth_limits_data;
#define sink_depth_limits ((const int16_t *)sink_depth_limits_data)
extern const void *spike_panel_frame_sequence_data;
#define spike_panel_frame_sequence ((const uint8_t *)spike_panel_frame_sequence_data)
extern const void *spike_panel_step_durations_data;
#define spike_panel_step_durations ((const uint16_t *)spike_panel_step_durations_data)
extern const void *spike_panel_head_sprites_data;
#define spike_panel_head_sprites ((const uint16_t *)spike_panel_head_sprites_data)
extern const void *spike_panel_part_1_sprite_flags_data;
#define spike_panel_part_1_sprite_flags ((const uint16_t *)spike_panel_part_1_sprite_flags_data)
extern const void *spike_panel_part_1_sprites_data;
#define spike_panel_part_1_sprites ((const uint16_t *)spike_panel_part_1_sprites_data)
extern const void *spike_panel_part_2_sprites_data;
#define spike_panel_part_2_sprites ((const uint16_t *)spike_panel_part_2_sprites_data)
extern const void *electric_pole_rise_frames_data;
#define electric_pole_rise_frames ((const uint8_t *)electric_pole_rise_frames_data)
extern const void *electric_pole_sprites_data;
#define electric_pole_sprites ((const uint16_t *)electric_pole_sprites_data)
extern const void *electric_pole_front_spark_sprites_data;
#define electric_pole_front_spark_sprites ((const uint16_t *)electric_pole_front_spark_sprites_data)
extern const void *electric_pole_side_spark_sprites_data;
#define electric_pole_side_spark_sprites ((const uint16_t *)electric_pole_side_spark_sprites_data)
extern const void *electric_pole_side_spark_offsets_x_data;
#define electric_pole_side_spark_offsets_x ((const int16_t *)electric_pole_side_spark_offsets_x_data)
extern const void *metal_wall_part_tables_data;
#define metal_wall_part_tables ((const uint32_t *)metal_wall_part_tables_data)
extern const void *metal_wall_sprites_data;
#define metal_wall_sprites ((const uint16_t *)metal_wall_sprites_data)
extern const void *metal_wall_dust_sprites_data;
#define metal_wall_dust_sprites ((const uint16_t *)metal_wall_dust_sprites_data)
extern const void *metal_wall_damage_frames_data;
#define metal_wall_damage_frames ((const uint8_t *)metal_wall_damage_frames_data)
extern const void *flame_machine_capsule_sprites_data;
#define flame_machine_capsule_sprites ((const uint16_t *)flame_machine_capsule_sprites_data)
extern const void *flame_machine_hit_palettes_data;
#define flame_machine_hit_palettes ((const uint16_t *)flame_machine_hit_palettes_data)
extern const void *flame_machine_rod_sprites_data;
#define flame_machine_rod_sprites ((const uint16_t *)flame_machine_rod_sprites_data)
extern const void *flame_machine_back_wall_frames_data;
#define flame_machine_back_wall_frames ((const uint8_t *)flame_machine_back_wall_frames_data)
extern const void *flame_machine_arm_sprites_data;
#define flame_machine_arm_sprites ((const uint16_t *)flame_machine_arm_sprites_data)
extern const void *flame_machine_arm_part_sprites_data;
#define flame_machine_arm_part_sprites ((const uint16_t *)flame_machine_arm_part_sprites_data)
extern const void *flame_machine_arm_frames_data;
#define flame_machine_arm_frames ((const uint8_t *)flame_machine_arm_frames_data)
extern const void *flame_machine_cannon_hit_palettes_data;
#define flame_machine_cannon_hit_palettes ((const uint16_t *)flame_machine_cannon_hit_palettes_data)
extern const void *flame_machine_flame_frames_data;
#define flame_machine_flame_frames ((const uint8_t *)flame_machine_flame_frames_data)
extern const void *flame_machine_flame_sprites_data;
#define flame_machine_flame_sprites ((const uint16_t *)flame_machine_flame_sprites_data)
extern const void *flame_machine_flame_shadow_sprites_data;
#define flame_machine_flame_shadow_sprites ((const uint16_t *)flame_machine_flame_shadow_sprites_data)
extern const void *flame_machine_flame_directions_data;
#define flame_machine_flame_directions ((const uint16_t *)flame_machine_flame_directions_data)
extern const void *spiked_disc_sprites_data;
#define spiked_disc_sprites ((const uint16_t *)spiked_disc_sprites_data)
extern const void *treadmill_belt_sprites_data;
#define treadmill_belt_sprites ((const uint16_t *)treadmill_belt_sprites_data)
extern const void *treadmill_lift_forces_data;
#define treadmill_lift_forces ((const uint32_t *)treadmill_lift_forces_data)
extern const void *treadmill_roller_sprites_data;
#define treadmill_roller_sprites ((const uint16_t *)treadmill_roller_sprites_data)
extern const void *treadmill_roller_part_sprites_data;
#define treadmill_roller_part_sprites ((const uint16_t *)treadmill_roller_part_sprites_data)
extern const void *flame_jet_nozzle_sprites_data;
#define flame_jet_nozzle_sprites ((const uint16_t *)flame_jet_nozzle_sprites_data)
extern const void *flame_jet_flame_sprites_data;
#define flame_jet_flame_sprites ((const uint16_t *)flame_jet_flame_sprites_data)
extern const void *push_crate_break_sprites_data;
#define push_crate_break_sprites ((const uint16_t *)push_crate_break_sprites_data)
extern const void *push_crate_push_angles_data;
#define push_crate_push_angles ((const uint32_t *)push_crate_push_angles_data)
extern const void *ice_launcher_sprites_data;
#define ice_launcher_sprites ((const uint16_t *)ice_launcher_sprites_data)
extern const void *ice_launcher_frame_durations_data;
#define ice_launcher_frame_durations ((const uint16_t *)ice_launcher_frame_durations_data)
extern const void *ice_cube_speeds_data;
#define ice_cube_speeds ((const uint16_t *)ice_cube_speeds_data)
extern const void *ice_launcher_frames_data;
#define ice_launcher_frames ((const uint8_t *)ice_launcher_frames_data)
extern const void *wall_pad_frames_data;
#define wall_pad_frames ((const uint8_t *)wall_pad_frames_data)
extern const void *wall_pad_sprites_data;
#define wall_pad_sprites ((const uint16_t *)wall_pad_sprites_data)
extern const void *wall_pad_frame_durations_data;
#define wall_pad_frame_durations ((const uint16_t *)wall_pad_frame_durations_data)
extern const void *whirlwind_sprites_data;
#define whirlwind_sprites ((const uint16_t *)whirlwind_sprites_data)
extern const void *whirlwind_vanish_sprites_data;
#define whirlwind_vanish_sprites ((const uint16_t *)whirlwind_vanish_sprites_data)
extern const void *centipede_head_frames_data;
#define centipede_head_frames ((const uint16_t *)centipede_head_frames_data)
extern const void *sand_puff_frames_data;
#define sand_puff_frames ((const uint16_t *)sand_puff_frames_data)
extern const void *centipede_tail_frames_data;
#define centipede_tail_frames ((const uint16_t *)centipede_tail_frames_data)
extern const void *crawler_head_frames_data;
#define crawler_head_frames ((const uint16_t *)crawler_head_frames_data)
extern const void *crawler_tail_frames_data;
#define crawler_tail_frames ((const uint16_t *)crawler_tail_frames_data)
extern const void *crawler_segment_frames_data;
#define crawler_segment_frames ((const uint16_t *)crawler_segment_frames_data)
extern const void *eggman_booth_frames_data;
#define eggman_booth_frames ((const uint16_t *)eggman_booth_frames_data)
extern const void *eggman_booth_frame_durations_data;
#define eggman_booth_frame_durations ((const uint8_t *)eggman_booth_frame_durations_data)
extern const void *eggman_booth_steps_data;
#define eggman_booth_steps ((const uint8_t *)eggman_booth_steps_data)
extern const void *wall_piece_frames_data;
#define wall_piece_frames ((const uint16_t *)wall_piece_frames_data)
extern const void *shaking_block_frames_data;
#define shaking_block_frames ((const uint16_t *)shaking_block_frames_data)
extern const void *sand_rock_crumble_frames_data;
#define sand_rock_crumble_frames ((const uint16_t *)sand_rock_crumble_frames_data)
extern const void *snow_mound_burst_frames_data;
#define snow_mound_burst_frames ((const uint16_t *)snow_mound_burst_frames_data)
extern const void *rock_wall_break_frames_data;
#define rock_wall_break_frames ((const uint16_t *)rock_wall_break_frames_data)
extern const void *rock_wall_sparkle_frames_data;
#define rock_wall_sparkle_frames ((const uint16_t *)rock_wall_sparkle_frames_data)
extern const void *rock_wall_glint_steps_data;
#define rock_wall_glint_steps ((const uint8_t *)rock_wall_glint_steps_data)
extern const void *rock_wall_glint_frames_data;
#define rock_wall_glint_frames ((const uint16_t *)rock_wall_glint_frames_data)
extern const void *eggman_teleport_steps_data;
#define eggman_teleport_steps ((const uint8_t *)eggman_teleport_steps_data)
extern const void *eggman_teleport_frames_data;
#define eggman_teleport_frames ((const uint16_t *)eggman_teleport_frames_data)
extern const void *eggman_teleport_durations_data;
#define eggman_teleport_durations ((const uint16_t *)eggman_teleport_durations_data)
extern const void *sand_arch_spray_frames_data;
#define sand_arch_spray_frames ((const uint16_t *)sand_arch_spray_frames_data)
extern const void *fence_arc_flags_data;
#define fence_arc_flags ((const uint16_t *)fence_arc_flags_data)
extern const void *fence_arc_frames_data;
#define fence_arc_frames ((const uint16_t *)fence_arc_frames_data)
extern const void *mine_bubble_frames_data;
#define mine_bubble_frames ((const uint16_t *)mine_bubble_frames_data)
extern const void *mine_bubble_frames_middle_data;
#define mine_bubble_frames_middle ((const uint16_t *)mine_bubble_frames_middle_data)
extern const void *mine_sink_steps_data;
#define mine_sink_steps ((const uint8_t *)mine_sink_steps_data)
extern const void *mine_frames_data;
#define mine_frames ((const uint16_t *)mine_frames_data)
extern const void *underwater_explosion_frames_data;
#define underwater_explosion_frames ((const uint16_t *)underwater_explosion_frames_data)
extern const void *underwater_explosion_durations_data;
#define underwater_explosion_durations ((const uint8_t *)underwater_explosion_durations_data)
extern const void *mine_flash_steps_data;
#define mine_flash_steps ((const uint8_t *)mine_flash_steps_data)
extern const void *mine_flash_palettes_data;
#define mine_flash_palettes ((const uint16_t *)mine_flash_palettes_data)
extern const void *mine_splash_frames_data;
#define mine_splash_frames ((const uint16_t *)mine_splash_frames_data)
extern const void *mine_splash_spray_frames_data;
#define mine_splash_spray_frames ((const uint16_t *)mine_splash_spray_frames_data)
extern const void *eggman_talk_steps_data;
#define eggman_talk_steps ((const uint8_t *)eggman_talk_steps_data)
extern const void *eggman_press_durations_data;
#define eggman_press_durations ((const uint16_t *)eggman_press_durations_data)
extern const void *eggman_talk_frames_data;
#define eggman_talk_frames ((const uint16_t *)eggman_talk_frames_data)
extern const void *eggman_press_frames_data;
#define eggman_press_frames ((const uint16_t *)eggman_press_frames_data)
extern const void *eggman_run_frames_data;
#define eggman_run_frames ((const uint16_t *)eggman_run_frames_data)
extern const void *eggman_scene_texts_data;
#define eggman_scene_texts ((const uint8_t *)eggman_scene_texts_data)
extern const void *eggman_scene_text_durations_data;
#define eggman_scene_text_durations ((const uint16_t *)eggman_scene_text_durations_data)
extern const void *eggman_scene_sounds_data;
#define eggman_scene_sounds ((const uint16_t *)eggman_scene_sounds_data)
extern const void *button_box_steps_data;
#define button_box_steps ((const uint8_t *)button_box_steps_data)
extern const void *button_box_durations_data;
#define button_box_durations ((const uint16_t *)button_box_durations_data)
extern const void *button_box_frames_data;
#define button_box_frames ((const uint16_t *)button_box_frames_data)
extern const void *lid_trap_close_steps_data;
#define lid_trap_close_steps ((const uint8_t *)lid_trap_close_steps_data)
extern const void *lid_trap_lid_frames_data;
#define lid_trap_lid_frames ((const uint16_t *)lid_trap_lid_frames_data)
extern const void *turtle_swim_frames_data;
#define turtle_swim_frames ((const uint16_t *)turtle_swim_frames_data)
extern const void *turtle_head_steps_data;
#define turtle_head_steps ((const uint8_t *)turtle_head_steps_data)
extern const void *turtle_head_frames_data;
#define turtle_head_frames ((const uint16_t *)turtle_head_frames_data)
extern const void *turtle_swim_speeds_data;
#define turtle_swim_speeds ((const uint16_t *)turtle_swim_speeds_data)
extern const void *eel_head_frames_data;
#define eel_head_frames ((const uint16_t *)eel_head_frames_data)
extern const void *eel_head_retract_frames_data;
#define eel_head_retract_frames ((const uint16_t *)eel_head_retract_frames_data)
extern const void *eel_head_extend_frames_data;
#define eel_head_extend_frames ((const uint16_t *)eel_head_extend_frames_data)
extern const void *eel_part_frames_data;
#define eel_part_frames ((const uint16_t *)eel_part_frames_data)
extern const void *eel_part_steps_data;
#define eel_part_steps ((const uint8_t *)eel_part_steps_data)
extern const void *eel_inner_part_frames_data;
#define eel_inner_part_frames ((const uint16_t *)eel_inner_part_frames_data)
extern const void *breakable_panel_break_frames_data;
#define breakable_panel_break_frames ((const uint16_t *)breakable_panel_break_frames_data)
extern const void *breakable_panel_glow_steps_data;
#define breakable_panel_glow_steps ((const uint8_t *)breakable_panel_glow_steps_data)
extern const void *breakable_panel_glow_palettes_data;
#define breakable_panel_glow_palettes ((const uint16_t *)breakable_panel_glow_palettes_data)
extern const void *white_puff_frames_data;
#define white_puff_frames ((const uint16_t *)white_puff_frames_data)
extern const void *checker_pad_frames_data;
#define checker_pad_frames ((const uint16_t *)checker_pad_frames_data)
extern const void *static_triangle_frames_data;
#define static_triangle_frames ((const uint16_t *)static_triangle_frames_data)
extern const void *eel_den_collapse_frames_data;
#define eel_den_collapse_frames ((const uint16_t *)eel_den_collapse_frames_data)
extern const void *stage_block_map_widths_data;
#define stage_block_map_widths ((const uint8_t *)stage_block_map_widths_data)
extern const void *stage_block_maps_data;
#define stage_block_maps ((const uint16_t *)stage_block_maps_data)
extern const void *stage_section_directions_x_data;
#define stage_section_directions_x ((const uint16_t *)stage_section_directions_x_data)
extern const void *stage_section_directions_y_data;
#define stage_section_directions_y ((const uint16_t *)stage_section_directions_y_data)
extern const void *stage_section_limits_x_data;
#define stage_section_limits_x ((const uint16_t *)stage_section_limits_x_data)
extern const void *stage_section_limits_y_data;
#define stage_section_limits_y ((const uint16_t *)stage_section_limits_y_data)
extern const void *stage_section_ends_data;
#define stage_section_ends ((const uint16_t *)stage_section_ends_data)
extern const void *stage_scroll_ends_data;
#define stage_scroll_ends ((const uint16_t *)stage_scroll_ends_data)
extern const void *stage_initial_tile_sets_data;
#define stage_initial_tile_sets ((const uint16_t *)stage_initial_tile_sets_data)
extern const void *stage_camera_origins_x_data;
#define stage_camera_origins_x ((const int16_t *)stage_camera_origins_x_data)
extern const void *stage_camera_origins_y_data;
#define stage_camera_origins_y ((const int16_t *)stage_camera_origins_y_data)
extern const void *stage_view_offsets_x_data;
#define stage_view_offsets_x ((const uint16_t *)stage_view_offsets_x_data)
extern const void *stage_view_offsets_y_data;
#define stage_view_offsets_y ((const uint16_t *)stage_view_offsets_y_data)
extern const void *stage_scroll_modes_data;
#define stage_scroll_modes ((const uint16_t *)stage_scroll_modes_data)
extern const void *stage_fast_scroll_ranges_data;
#define stage_fast_scroll_ranges ((const uint16_t *)stage_fast_scroll_ranges_data)
extern const void *stage_section_speeds_data;
#define stage_section_speeds ((const uint16_t *)stage_section_speeds_data)
extern const void *stage_section_follow_speeds_data;
#define stage_section_follow_speeds ((const uint16_t *)stage_section_follow_speeds_data)
extern const void *stage_tile_sets_data;
#define stage_tile_sets ((const uint32_t *)stage_tile_sets_data)
extern const void *scroll_skip_value_lists_data;
#define scroll_skip_value_lists ((const uint32_t *)scroll_skip_value_lists_data)
extern const void *scroll_skip_last_points_data;
#define scroll_skip_last_points ((const uint16_t *)scroll_skip_last_points_data)
extern const void *stage_palette_sets_data;
#define stage_palette_sets ((const uint32_t *)stage_palette_sets_data)
extern const void *stage_tile_bank_bits_data;
#define stage_tile_bank_bits (*(const uint8_t *)stage_tile_bank_bits_data)
extern const void *stage_layer_priorities_data;
#define stage_layer_priorities (*(const uint8_t *)stage_layer_priorities_data)
extern const void *stage_layer_disables_data;
#define stage_layer_disables ((const uint8_t *)stage_layer_disables_data)
extern const void *stage_rowscroll_settings_data;
#define stage_rowscroll_settings ((const uint16_t *)stage_rowscroll_settings_data)
extern const void *stage_far_layer_widths_data;
#define stage_far_layer_widths ((const uint8_t *)stage_far_layer_widths_data)
extern const void *stage_far_layer_block_maps_data;
#define stage_far_layer_block_maps ((const uint32_t *)stage_far_layer_block_maps_data)
extern const void *ending_road_frames_data;
#define ending_road_frames ((const uint16_t *)ending_road_frames_data)
extern const void *stage_template_spawns_data;
#define stage_template_spawns ((const uint16_t *)stage_template_spawns_data)
extern const void *stage_object_templates_data;
#define stage_object_templates (*(const uint16_t *)stage_object_templates_data)
extern const void *stage_spawns_by_handler_data;
#define stage_spawns_by_handler ((const uint16_t *)stage_spawns_by_handler_data)
extern const void *spiked_roller_kinds_data;
#define spiked_roller_kinds ((const uint16_t *)spiked_roller_kinds_data)
extern const void *spiked_roller_layouts_data;
#define spiked_roller_layouts (*(const uint8_t *)spiked_roller_layouts_data)
extern const void *spiked_roller_part_frames_data;
#define spiked_roller_part_frames (*(const uint8_t *)spiked_roller_part_frames_data)
extern const void *catapult_launch_delays_data;
#define catapult_launch_delays ((const uint16_t *)catapult_launch_delays_data)
extern const void *spiked_roller_frames_data;
#define spiked_roller_frames ((const uint16_t *)spiked_roller_frames_data)
extern const void *spiked_roller_animation_speeds_data;
#define spiked_roller_animation_speeds ((const uint8_t *)spiked_roller_animation_speeds_data)
extern const void *spiked_roller_events_data;
#define spiked_roller_events ((const uint16_t *)spiked_roller_events_data)
extern const void *roller_wall_fragment_count_data;
#define roller_wall_fragment_count (*(const uint16_t *)roller_wall_fragment_count_data)
extern const void *spiked_roller_rumble_delays_data;
#define spiked_roller_rumble_delays ((const uint8_t *)spiked_roller_rumble_delays_data)
extern const void *fireball_emitter_lists_data;
#define fireball_emitter_lists ((const uint16_t *)fireball_emitter_lists_data)
extern const void *fireball_types_data;
#define fireball_types (*(const uint16_t *)fireball_types_data)
extern const void *door_fragments_data;
#define door_fragments (*(const uint16_t *)door_fragments_data)
extern const void *object_steps_data;
#define object_steps ((const uint16_t *)object_steps_data)
extern const void *floor_sign_sprites_data;
#define floor_sign_sprites ((const uint16_t *)floor_sign_sprites_data)
extern const void *bubble_heights_data;
#define bubble_heights ((const uint16_t *)bubble_heights_data)
extern const void *pacer_end_positions_data;
#define pacer_end_positions ((const uint16_t *)pacer_end_positions_data)
extern const void *machine_fireball_count_data;
#define machine_fireball_count (*(const uint16_t *)machine_fireball_count_data)
extern const void *fire_vent_blast_palettes_data;
#define fire_vent_blast_palettes ((const uint16_t *)fire_vent_blast_palettes_data)
extern const void *scenery_sprite_kinds_data;
#define scenery_sprite_kinds ((const uint16_t *)scenery_sprite_kinds_data)
extern const void *eggman_speech_scripts_data;
#define eggman_speech_scripts ((const uint16_t *)eggman_speech_scripts_data)
extern const void *ram_target_debris_count_data;
#define ram_target_debris_count (*(const uint16_t *)ram_target_debris_count_data)
extern const void *group_leader_hold_records_data;
#define group_leader_hold_records ((const uint16_t *)group_leader_hold_records_data)
extern const void *burning_boulder_roll_rates_data;
#define burning_boulder_roll_rates ((const uint8_t *)burning_boulder_roll_rates_data)
extern const void *scene_carrier_records_data;
#define scene_carrier_records ((const uint16_t *)scene_carrier_records_data)
extern const void *fire_trench_flame_heights_data;
#define fire_trench_flame_heights ((const uint16_t *)fire_trench_flame_heights_data)
extern const void *ember_emitter_end_positions_data;
#define ember_emitter_end_positions ((const uint16_t *)ember_emitter_end_positions_data)
extern const void *lava_steam_puff_count_data;
#define lava_steam_puff_count (*(const uint16_t *)lava_steam_puff_count_data)
extern const void *icicle_dropper_records_data;
#define icicle_dropper_records ((const uint16_t *)icicle_dropper_records_data)
extern const void *ice_floor_floors_data;
#define ice_floor_floors ((const uint32_t *)ice_floor_floors_data)
extern const void *sand_stream_frames_data;
#define sand_stream_frames ((const uint16_t *)sand_stream_frames_data)
extern const void *tornado_column_top_frames_data;
#define tornado_column_top_frames ((const uint16_t *)tornado_column_top_frames_data)
extern const void *tornado_records_data;
#define tornado_records ((const uint16_t *)tornado_records_data)
extern const void *fire_front_paths_data;
#define fire_front_paths ((const uint16_t *)fire_front_paths_data)
extern const void *biting_head_paths_data;
#define biting_head_paths ((const uint16_t *)biting_head_paths_data)
extern const void *biting_head_frames_data;
#define biting_head_frames (*(const uint16_t *)biting_head_frames_data)
extern const void *biting_head_move_frames_data;
#define biting_head_move_frames (*(const uint16_t *)biting_head_move_frames_data)
extern const void *biting_head_bite_steps_data;
#define biting_head_bite_steps (*(const uint16_t *)biting_head_bite_steps_data)
extern const void *biting_head_bounce_data;
#define biting_head_bounce ((const int8_t *)biting_head_bounce_data)
extern const void *brick_wall_bricks_data;
#define brick_wall_bricks (*(const uint16_t *)brick_wall_bricks_data)
extern const void *brick_wall_dust_data;
#define brick_wall_dust (*(const uint16_t *)brick_wall_dust_data)
extern const void *rising_saw_paths_data;
#define rising_saw_paths ((const uint16_t *)rising_saw_paths_data)
extern const void *grate_step_debris_data;
#define grate_step_debris (*(const uint16_t *)grate_step_debris_data)
extern const void *geyser_row_patterns_data;
#define geyser_row_patterns ((const uint16_t *)geyser_row_patterns_data)
extern const void *geyser_fronts_data;
#define geyser_fronts ((const uint16_t *)geyser_fronts_data)
extern const void *river_raft_spawners_data;
#define river_raft_spawners ((const uint16_t *)river_raft_spawners_data)
extern const void *river_raft_fall_palettes_data;
#define river_raft_fall_palettes ((const uint16_t *)river_raft_fall_palettes_data)
extern const void *direction_to_player_offsets_data;
#define direction_to_player_offsets ((const uint16_t *)direction_to_player_offsets_data)
extern const void *explosion_frames_data;
#define explosion_frames ((const uint16_t *)explosion_frames_data)
extern const void *debris_frames_data;
#define debris_frames ((const uint16_t *)debris_frames_data)
extern const void *text_frames_data;
#define text_frames ((const uint16_t *)text_frames_data)
extern const void *ranking_letter_sprites_data;
#define ranking_letter_sprites ((const uint16_t *)ranking_letter_sprites_data)
extern const void *ranking_entry_x_data;
#define ranking_entry_x ((const uint16_t *)ranking_entry_x_data)
extern const void *ranking_entry_buttons_data;
#define ranking_entry_buttons ((const uint8_t *)ranking_entry_buttons_data)
extern const void *default_ranking_data;
#define default_ranking (*(const uint8_t *)default_ranking_data)
extern const void *ranking_portrait_frames_data;
#define ranking_portrait_frames ((const uint32_t *)ranking_portrait_frames_data)
extern const void *ranking_portrait_palettes_data;
#define ranking_portrait_palettes ((const uint16_t *)ranking_portrait_palettes_data)
extern const void *ranking_name_sprites_data;
#define ranking_name_sprites ((const uint16_t *)ranking_name_sprites_data)
extern const void *ranking_stage_sprites_data;
#define ranking_stage_sprites ((const uint16_t *)ranking_stage_sprites_data)
extern const void *chooser_idle_steps_data;
#define chooser_idle_steps ((const uint8_t *)chooser_idle_steps_data)
extern const void *chooser_portrait_frames_data;
#define chooser_portrait_frames ((const uint16_t *)chooser_portrait_frames_data)
extern const void *chooser_portrait_palettes_data;
#define chooser_portrait_palettes ((const uint16_t *)chooser_portrait_palettes_data)
extern const void *chooser_x_by_player_data;
#define chooser_x_by_player ((const uint16_t *)chooser_x_by_player_data)
extern const void *chooser_button_bits_data;
#define chooser_button_bits ((const uint8_t *)chooser_button_bits_data)
extern const void *chooser_player_labels_data;
#define chooser_player_labels ((const uint16_t *)chooser_player_labels_data)
extern const void *character_name_sprites_data;
#define character_name_sprites ((const uint16_t *)character_name_sprites_data)
extern const void *join_chooser_portraits_data;
#define join_chooser_portraits ((const uint16_t *)join_chooser_portraits_data)
extern const void *join_chooser_palettes_data;
#define join_chooser_palettes ((const uint16_t *)join_chooser_palettes_data)
extern const void *player_select_title_palettes_data;
#define player_select_title_palettes ((const uint16_t *)player_select_title_palettes_data)
extern const void *wall_spawns_data;
#define wall_spawns ((const uint16_t *)wall_spawns_data)
extern const void *object_group_spawns_data;
#define object_group_spawns ((const uint16_t *)object_group_spawns_data)
extern const void *bridge_spawns_data;
#define bridge_spawns ((const uint16_t *)bridge_spawns_data)
extern const void *bridge_plank_records_data;
extern const void *rope_plank_animation_data;
#define rope_plank_animation (*(const uint32_t *)rope_plank_animation_data)
extern const void *rope_plank_animation_odd_data;
#define rope_plank_animation_odd (*(const uint32_t *)rope_plank_animation_odd_data)
extern const void *rope_plank_hitbox_size_data;
#define rope_plank_hitbox_size (*(const uint16_t *)rope_plank_hitbox_size_data)
extern const void *rope_plank_rope_0_dx_data;
#define rope_plank_rope_0_dx (*(const int16_t *)rope_plank_rope_0_dx_data)
extern const void *rope_bridge_rope_1_dy_data;
#define rope_bridge_rope_1_dy (*(const int16_t *)rope_bridge_rope_1_dy_data)
extern const void *rope_bridge_rope_2_dx_data;
#define rope_bridge_rope_2_dx (*(const int16_t *)rope_bridge_rope_2_dx_data)
extern const void *rope_bridge_rope_2_dy_data;
#define rope_bridge_rope_2_dy (*(const int16_t *)rope_bridge_rope_2_dy_data)
extern const void *wide_rope_bridge_rope_offsets_data;
#define wide_rope_bridge_rope_offsets (*(const int16_t *)wide_rope_bridge_rope_offsets_data)
extern const void *stage_00_rock_count_data;
#define stage_00_rock_count (*(const uint16_t *)stage_00_rock_count_data)
extern const void *stage_00_geyser_column_sprites_data;
#define stage_00_geyser_column_sprites ((const uint16_t *)stage_00_geyser_column_sprites_data)
extern const void *falling_rock_count_data;
#define falling_rock_count (*(const uint16_t *)falling_rock_count_data)
extern const void *event_1a_first_scroll_mode_data;
#define event_1a_first_scroll_mode (*(const uint16_t *)event_1a_first_scroll_mode_data)
extern const void *event_1a_first_scroll_speed_data;
#define event_1a_first_scroll_speed (*(const uint16_t *)event_1a_first_scroll_speed_data)
extern const void *escape_countdown_digits_data;
#define escape_countdown_digits ((const uint16_t *)escape_countdown_digits_data)
extern const void *map_number_badge_sprites_data;
#define map_number_badge_sprites ((const uint16_t *)map_number_badge_sprites_data)
extern const void *stage_map_markers_data;
#define stage_map_markers ((const uint8_t *)stage_map_markers_data)
extern const void *stage_map_trails_data;
#define stage_map_trails ((const uint32_t *)stage_map_trails_data)
extern const void *map_eggman_gesture_frames_data;
#define map_eggman_gesture_frames (*(const int8_t *)map_eggman_gesture_frames_data)
extern const void *stage_map_icons_data;
#define stage_map_icons ((const uint16_t *)stage_map_icons_data)
extern const void *next_stage_map_icons_data;
#define next_stage_map_icons ((const uint16_t *)next_stage_map_icons_data)
extern const void *stage_map_sounds_1_data;
#define stage_map_sounds_1 ((const uint8_t *)stage_map_sounds_1_data)
extern const void *stage_map_sounds_2_data;
#define stage_map_sounds_2 ((const uint8_t *)stage_map_sounds_2_data)
extern const void *stage_map_sounds_3_data;
#define stage_map_sounds_3 ((const uint8_t *)stage_map_sounds_3_data)
extern const void *title_sonic_rise_heights_data;
#define title_sonic_rise_heights ((const uint8_t *)title_sonic_rise_heights_data)
extern const void *title_ray_frames_data;
#define title_ray_frames ((const uint16_t *)title_ray_frames_data)
extern const void *title_mighty_frames_data;
#define title_mighty_frames ((const uint16_t *)title_mighty_frames_data)
extern const void *stage_ring_bonus_percents_data;
#define stage_ring_bonus_percents ((const uint8_t *)stage_ring_bonus_percents_data)
extern const void *stage_ring_counts_data;
#define stage_ring_counts ((const uint8_t *)stage_ring_counts_data)
extern const void *ring_tally_blink_palettes_data;
#define ring_tally_blink_palettes ((const uint16_t *)ring_tally_blink_palettes_data)
extern const void *percent_digit_sprites_data;
#define percent_digit_sprites ((const uint16_t *)percent_digit_sprites_data)
extern const void *ring_tally_character_sounds_data;
#define ring_tally_character_sounds ((const uint8_t *)ring_tally_character_sounds_data)
extern const void *ring_tally_backdrop_palettes_data;
#define ring_tally_backdrop_palettes ((const uint16_t *)ring_tally_backdrop_palettes_data)
extern const void *ring_tally_digits_data;
#define ring_tally_digits ((const uint16_t *)ring_tally_digits_data)
extern const void *ring_tally_portraits_data;
#define ring_tally_portraits ((const uint32_t *)ring_tally_portraits_data)
extern const void *angle_octants_data;
#define angle_octants ((const uint16_t *)angle_octants_data)
extern const void *video_setting_defaults_data;
extern const void *attract_sound_mask_data;
#define attract_sound_mask ((const uint32_t *)attract_sound_mask_data)
extern const void *eeprom_defaults_data;
#define eeprom_defaults (*(const uint8_t *)eeprom_defaults_data)
extern const void *ram_test_patterns_data;
#define ram_test_patterns ((const uint32_t *)ram_test_patterns_data)
extern const void *rom_checksums_data;
#define rom_checksums (*(const uint16_t *)rom_checksums_data)
extern const void *rom_checksum_ic8_data;
#define rom_checksum_ic8 (*(const uint16_t *)rom_checksum_ic8_data)
extern const void *common_start_prompt_texts_data;
#define common_start_prompt_texts (*(const uint16_t *)common_start_prompt_texts_data)
extern const void *start_prompt_texts_data;
#define start_prompt_texts (*(const uint16_t *)start_prompt_texts_data)
extern const void *common_start_prompt_position_data;
#define common_start_prompt_position (*(const uint16_t *)common_start_prompt_position_data)
extern const void *start_prompt_positions_3p_data;
#define start_prompt_positions_3p ((const uint16_t *)start_prompt_positions_3p_data)
extern const void *start_prompt_position_p2_data;
#define start_prompt_position_p2 (*(const uint16_t *)start_prompt_position_p2_data)
extern const void *start_prompt_position_p3_data;
#define start_prompt_position_p3 (*(const uint16_t *)start_prompt_position_p3_data)
extern const void *start_prompt_positions_2p_data;
#define start_prompt_positions_2p ((const uint16_t *)start_prompt_positions_2p_data)
extern const void *common_credit_position_data;
#define common_credit_position (*(const uint16_t *)common_credit_position_data)
extern const void *credit_positions_3p_data;
#define credit_positions_3p ((const uint16_t *)credit_positions_3p_data)
extern const void *credit_position_p2_data;
#define credit_position_p2 (*(const uint16_t *)credit_position_p2_data)
extern const void *credit_position_p3_data;
#define credit_position_p3 (*(const uint16_t *)credit_position_p3_data)
extern const void *credit_positions_2p_data;
#define credit_positions_2p ((const uint16_t *)credit_positions_2p_data)
extern const void *stage_spawns_by_type_data;
#define stage_spawns_by_type ((const uint32_t *)stage_spawns_by_type_data)
extern const void *sine_table_data;
#define sine_table ((const int16_t *)sine_table_data)
extern const void *cosine_table_data;
#define cosine_table ((const int16_t *)cosine_table_data)
extern const void *sine_of_300_data;
#define sine_of_300 (*(const int16_t *)sine_of_300_data)
extern const void *cosine_of_300_data;
#define cosine_of_300 (*(const int16_t *)cosine_of_300_data)
extern const void *angle_ratios_data;
#define angle_ratios (*(const uint8_t *)angle_ratios_data)
#define angle_ratio_table ((const uint8_t *)angle_ratios_data)
extern const void *fraction_slash_top_rows_data;
#define fraction_slash_top_rows (*(const uint32_t *)fraction_slash_top_rows_data)
extern const void *fraction_slash_bottom_rows_data;
#define fraction_slash_bottom_rows (*(const uint32_t *)fraction_slash_bottom_rows_data)
extern const void *stage_floor_blocks_data;
#define stage_floor_blocks ((const uint16_t *)stage_floor_blocks_data)
extern const void *floor_slope_factors_data;
#define floor_slope_factors ((const uint32_t *)floor_slope_factors_data)
extern const void *floor_slope_direction_tables_data;
#define floor_slope_direction_tables ((const uint16_t *)floor_slope_direction_tables_data)
extern const void *stage_floor_block_bounds_data;
#define stage_floor_block_bounds ((const uint16_t *)stage_floor_block_bounds_data)
extern const void *sonic_bounce_records_data;
#define sonic_bounce_records ((const uint16_t *)sonic_bounce_records_data)
extern const void *ray_bounce_records_data;
#define ray_bounce_records (*(const uint16_t *)ray_bounce_records_data)
extern const void *mighty_bounce_records_data;
#define mighty_bounce_records (*(const uint16_t *)mighty_bounce_records_data)
extern const void *sonic_stuck_struggle_animations_data;
#define sonic_stuck_struggle_animations (*(const uint32_t *)sonic_stuck_struggle_animations_data)
extern const void *ray_stuck_struggle_animations_data;
#define ray_stuck_struggle_animations (*(const uint32_t *)ray_stuck_struggle_animations_data)
extern const void *mighty_stuck_struggle_animations_data;
#define mighty_stuck_struggle_animations (*(const uint32_t *)mighty_stuck_struggle_animations_data)
extern const void *ledge_recover_headings_data;
#define ledge_recover_headings ((const uint16_t *)ledge_recover_headings_data)
extern const void *screen_edge_scroll_carry_flags_data;
#define screen_edge_scroll_carry_flags ((const int8_t *)screen_edge_scroll_carry_flags_data)
extern const void *player_palette_lists_data;
#define player_palette_lists ((const uint32_t *)player_palette_lists_data)
extern const void *floor_block_side_codes_data;
#define floor_block_side_codes ((const uint8_t *)floor_block_side_codes_data)
extern const void *heading_speed_factors_data;
#define heading_speed_factors ((const uint16_t *)heading_speed_factors_data)
extern const void *max_health_by_setting_data;
#define max_health_by_setting ((const uint16_t *)max_health_by_setting_data)
extern const void *hud_stage_rings_positions_data;
#define hud_stage_rings_positions ((const uint16_t *)hud_stage_rings_positions_data)
extern const void *platform_run_facings_data;
#define platform_run_facings ((const uint8_t *)platform_run_facings_data)
extern const void *fall_sprite_priorities_data;
#define fall_sprite_priorities (*(const int8_t *)fall_sprite_priorities_data)
extern const void *hop_speeds_by_speed_data;
#define hop_speeds_by_speed ((const int16_t *)hop_speeds_by_speed_data)
extern const void *hud_prompt_positions_3p_data;
#define hud_prompt_positions_3p ((const uint16_t *)hud_prompt_positions_3p_data)
extern const void *hud_prompt_positions_2p_data;
#define hud_prompt_positions_2p ((const uint16_t *)hud_prompt_positions_2p_data)
extern const void *hud_text_positions_3p_data;
#define hud_text_positions_3p ((const uint16_t *)hud_text_positions_3p_data)
extern const void *hud_text_positions_2p_data;
#define hud_text_positions_2p ((const uint16_t *)hud_text_positions_2p_data)
extern const void *opening_scene_player_positions_data;
#define opening_scene_player_positions (*(const uint16_t *)opening_scene_player_positions_data)
extern const void *player_state_stops_move_data;
#define player_state_stops_move ((const uint8_t *)player_state_stops_move_data)
extern const void *stage_player_entries_data;
#define stage_player_entries ((const uint16_t *)stage_player_entries_data)
extern const void *hud_continue_positions_3p_data;
#define hud_continue_positions_3p ((const uint16_t *)hud_continue_positions_3p_data)
extern const void *hud_continue_positions_2p_data;
#define hud_continue_positions_2p ((const uint16_t *)hud_continue_positions_2p_data)
extern const void *hud_game_over_positions_3p_data;
#define hud_game_over_positions_3p ((const uint16_t *)hud_game_over_positions_3p_data)
extern const void *hud_game_over_positions_2p_data;
#define hud_game_over_positions_2p ((const uint16_t *)hud_game_over_positions_2p_data)
extern const void *hud_ring_count_positions_3p_data;
#define hud_ring_count_positions_3p ((const uint16_t *)hud_ring_count_positions_3p_data)
extern const void *hud_ring_count_positions_2p_data;
#define hud_ring_count_positions_2p ((const uint16_t *)hud_ring_count_positions_2p_data)
extern const void *stage_goals_data;
#define stage_goals ((const uint16_t *)stage_goals_data)
extern const void *stage_goal_exit_paths_data;
#define stage_goal_exit_paths ((const uint8_t *)stage_goal_exit_paths_data)
extern const void *tumble_effect_y_offsets_data;
#define tumble_effect_y_offsets ((const uint16_t *)tumble_effect_y_offsets_data)
extern const void *tumble_effect_depth_offsets_data;
#define tumble_effect_depth_offsets ((const int16_t *)tumble_effect_depth_offsets_data)
extern const void *sonic_trap_struggle_animations_data;
#define sonic_trap_struggle_animations (*(const uint32_t *)sonic_trap_struggle_animations_data)
extern const void *ray_trap_struggle_animations_data;
#define ray_trap_struggle_animations (*(const uint32_t *)ray_trap_struggle_animations_data)
extern const void *mighty_trap_struggle_animations_data;
#define mighty_trap_struggle_animations (*(const uint32_t *)mighty_trap_struggle_animations_data)
extern const void *stage_restart_points_data;
#define stage_restart_points ((const uint16_t *)stage_restart_points_data)
extern const void *player_path_offsets_data;
#define player_path_offsets ((const uint16_t *)player_path_offsets_data)
extern const void *sound_commands_data;
#define sound_commands (*(const uint16_t *)sound_commands_data)
extern const void *bookkeeping_defaults_data;
#define bookkeeping_defaults (*(const uint16_t *)bookkeeping_defaults_data)
extern const void *starting_health_by_vitality_data;
#define starting_health_by_vitality ((const uint8_t *)starting_health_by_vitality_data)
extern const void *test_menu_cursor_positions_data;
#define test_menu_cursor_positions (*(const uint8_t *)test_menu_cursor_positions_data)
extern const void *game_assignments_cursor_positions_data;
#define game_assignments_cursor_positions (*(const uint8_t *)game_assignments_cursor_positions_data)
extern const void *coin_assignments_cursor_positions_data;
#define coin_assignments_cursor_positions (*(const uint8_t *)coin_assignments_cursor_positions_data)
extern const void *coin_manual_cursor_positions_data;
#define coin_manual_cursor_positions (*(const uint8_t *)coin_manual_cursor_positions_data)
extern const void *bookkeeping_cursor_positions_data;
#define bookkeeping_cursor_positions (*(const uint8_t *)bookkeeping_cursor_positions_data)
extern const void *backup_clear_cursor_positions_data;
#define backup_clear_cursor_positions (*(const uint8_t *)backup_clear_cursor_positions_data)
extern const void *test_cursor_arrow_data;
#define test_cursor_arrow (*(const uint8_t *)test_cursor_arrow_data)
extern const void *test_cursor_space_data;
#define test_cursor_space (*(const uint8_t *)test_cursor_space_data)
extern const void *crt_test_border_lines_data;
#define crt_test_border_lines (*(const uint16_t *)crt_test_border_lines_data)
extern const void *cabinet_type_texts_data;
#define cabinet_type_texts ((const uint32_t *)cabinet_type_texts_data)
extern const void *vitality_setting_numbers_data;
#define vitality_setting_numbers ((const uint16_t *)vitality_setting_numbers_data)
extern const void *credits_to_start_texts_data;
#define credits_to_start_texts ((const uint32_t *)credits_to_start_texts_data)
extern const void *coins_per_credit_texts_data;
#define coins_per_credit_texts ((const uint32_t *)coins_per_credit_texts_data)
extern const void *bonus_adder_texts_data;
#define bonus_adder_texts ((const uint32_t *)bonus_adder_texts_data)
extern const void *coin_setting_texts_data;
#define coin_setting_texts ((const uint32_t *)coin_setting_texts_data)
extern const void *coin_setting_texts_individual_data;
#define coin_setting_texts_individual ((const uint32_t *)coin_setting_texts_individual_data)
extern const void *individual_coin_setting_numbers_data;
#define individual_coin_setting_numbers ((const uint8_t *)individual_coin_setting_numbers_data)
extern const void *chute_1_credit_cell_positions_data;
#define chute_1_credit_cell_positions (*(const uint8_t *)chute_1_credit_cell_positions_data)
extern const void *chute_2_credit_cell_positions_data;
#define chute_2_credit_cell_positions (*(const uint8_t *)chute_2_credit_cell_positions_data)
extern const void *input_test_bits_3p_data;
#define input_test_bits_3p (*(const uint8_t *)input_test_bits_3p_data)
extern const void *input_test_bits_2p_data;
#define input_test_bits_2p (*(const uint8_t *)input_test_bits_2p_data)
extern const void *input_test_bits_no_start_3p_data;
#define input_test_bits_no_start_3p (*(const uint8_t *)input_test_bits_no_start_3p_data)
extern const void *input_test_bits_no_start_2p_data;
#define input_test_bits_no_start_2p (*(const uint8_t *)input_test_bits_no_start_2p_data)
extern const void *input_test_on_texts_3p_data;
#define input_test_on_texts_3p (*(const uint32_t *)input_test_on_texts_3p_data)
extern const void *input_test_on_texts_2p_data;
#define input_test_on_texts_2p (*(const uint32_t *)input_test_on_texts_2p_data)
extern const void *input_test_on_texts_no_start_3p_data;
#define input_test_on_texts_no_start_3p (*(const uint32_t *)input_test_on_texts_no_start_3p_data)
extern const void *input_test_on_texts_no_start_2p_data;
#define input_test_on_texts_no_start_2p (*(const uint32_t *)input_test_on_texts_no_start_2p_data)
extern const void *input_test_off_texts_3p_data;
#define input_test_off_texts_3p (*(const uint32_t *)input_test_off_texts_3p_data)
extern const void *input_test_off_texts_2p_data;
#define input_test_off_texts_2p (*(const uint32_t *)input_test_off_texts_2p_data)
extern const void *input_test_off_texts_no_start_3p_data;
#define input_test_off_texts_no_start_3p (*(const uint32_t *)input_test_off_texts_no_start_3p_data)
extern const void *input_test_off_texts_no_start_2p_data;
#define input_test_off_texts_no_start_2p (*(const uint32_t *)input_test_off_texts_no_start_2p_data)
extern const void *input_test_cursor_top_limits_data;
#define input_test_cursor_top_limits (*(const int16_t *)input_test_cursor_top_limits_data)
extern const void *input_test_cursor_bottom_limits_data;
#define input_test_cursor_bottom_limits (*(const int16_t *)input_test_cursor_bottom_limits_data)
extern const void *memory_test_good_offsets_data;
#define memory_test_good_offsets (*(const uint16_t *)memory_test_good_offsets_data)
extern const void *memory_test_bad_offsets_data;
#define memory_test_bad_offsets (*(const uint16_t *)memory_test_bad_offsets_data)
extern const void *small_large_texts_data;
#define small_large_texts ((const uint32_t *)small_large_texts_data)

/* more of them */
extern const void *ground_layer_picture_palette_data;
extern const void *title_copyright_text_data;
extern const void *map_marker_blink_sprites_data;
extern const void *geyser_row_delays_data;
extern const void *wall_editor_far_label_data;
extern const void *wall_editor_near_label_data;
extern const void *title_sky_cycle_palettes_data;
extern const void *stage_04_cycle_palettes_data;
extern const void *stage_09_cycle_palettes_data;
extern const void *stage_06_cycle_palettes_0_data;
extern const void *stage_06_cycle_palettes_1_data;
extern const void *stage_0a_cycle_palettes_1_data;
extern const void *stage_0a_cycle_palettes_0_data;
extern const void *stage_0c_cycle_palettes_data;
extern const void *stage_0d_0e_cycle_palettes_data;
extern const void *stage_0f_cycle_palettes_0_data;
extern const void *stage_0f_cycle_palettes_1_data;
extern const void *stage_10_cycle_palettes_0_data;
extern const void *stage_10_cycle_palettes_1_data;
extern const void *ending_eggman_cycle_palettes_data;
extern const void *blank_tile_set_lists_data;
extern const void *object_types_data;
extern const void *bookkeeping_chute_3_erase_text_data;
extern const void *bookkeeping_text_data;
extern const void *chute_1_coin_text_data;
extern const void *chute_1_coins_text_data;
extern const void *chute_2_coin_text_data;
extern const void *chute_2_coins_text_data;
extern const void *coin_assignments_common_text_data;
extern const void *coin_assignments_text_data;
extern const void *coin_chute_2_label_erase_text_data;
extern const void *coin_chute_labels_text_data;
extern const void *coin_chute_type_common_text_data;
extern const void *coin_chute_type_individual_text_data;
extern const void *coin_credit_rows_erase_text_data;
extern const void *coin_manual_page_common_text_data;
extern const void *coin_manual_page_text_data;
extern const void *coin_setting_erase_text_data;
extern const void *coin_setting_number_erase_text_data;
extern const void *coin_setting_number_manual_text_data;
extern const void *coin_setting_text_1_data;
extern const void *coin_setting_text_1_individual_data;
extern const void *coin_setting_text_manual_data;
extern const void *coin_setting_text_manual_individual_data;
extern const void *credits_label_text_data;
extern const void *fraction_digit_font_data;
extern const void *free_play_text_data;
extern const void *two_credits_one_play_text_data;
extern const void *sprite_frame_records_data;

/* numbers the code uses, by name */
#define FRAMES_PER_SECOND 0x3Cu
#define FRAMES_PER_MINUTE 0xDFBu
#define STAGE_05_SWITCHED_TILE_SETS 0x32A03u
#define FRAMES_PER_HOUR 0x346A7u
#define INITIALS_TAK 0xA0013u
#define INITIALS_SEX 0x170412u
#define INITIALS_XXX 0x171717u
#define INITIALS_X_X 0x172B17u
#define INITIALS_XX_ 0x2B1717u
#define FRAMES_PER_DAY 0x4E9FA0u

/* the game's structures */
#pragma pack(push, 1)
struct sprite_part
{
	uint16_t frame;
	uint16_t flags;
	int8_t dx;
	int8_t dy;
	uint16_t palette;
};
struct sprite_part_list
{
	uint16_t count;
	struct sprite_part parts[16];
};
#pragma pack(pop)
#include "state_objects.h"
#pragma pack(push, 1)
struct object_type_record
{
	uint32_t part_count;
	uint32_t handler;
};

struct type_spawn_record
{
	uint16_t position;
	uint16_t projected_x;
	int16_t projected_y;
	int16_t z;
	uint16_t object_type;
	uint16_t spawn_arg_1;
	uint16_t spawn_arg_2;
};

struct handler_spawn_record
{
	uint16_t position;
	uint16_t x;
	uint16_t y;
	uint16_t handler_arg;
	uint32_t handler;
};

struct object_start_list
{
	uint16_t count;
};

struct machine_fireball_spawns
{
	uint16_t count;
};

struct machine_fireball_spawn
{
	int16_t x;
	int16_t y;
	int16_t target_x;
	int16_t target_y;
	int16_t z;
	uint32_t next_handler;
};

struct ring_row
{
	uint16_t position;
	uint16_t template_offset;
	int16_t ring_count;
	uint16_t x;
	uint16_t y;
	int8_t dx;
	int8_t dy;
};

struct group_spawn_record
{
	uint16_t position;
	uint8_t kind;
	uint8_t leader;
	uint8_t takes_slot;
	uint8_t pad_05[0x1];
	uint32_t floor_block;
	uint16_t member_count;
	uint16_t step_x;
	uint16_t step_y;
	uint16_t direction;
	uint16_t member_x;
	uint16_t member_y;
	uint16_t member_template;
};

struct sprite_buffer_swap
{
	uint16_t back_buffer_offset;
	uint16_t list_jump;
};

struct sine_and_cosine
{
	uint16_t sine;
	uint8_t pad_02[0x1FE];
	uint16_t cosine;
};

struct floor_attribute_record
{
	union
	{
		int16_t push_x;
		struct { LOW_HIGH(uint8_t axis, uint8_t axis_unused) };
	};
	int16_t push_y;
	union
	{
		int16_t x_per_rise;
		struct { LOW_HIGH(uint8_t ride, uint8_t ride_unused) };
	};
	int16_t height;
	int16_t top_z;
	uint16_t along_min;
	uint16_t along_length;
	uint16_t rise;
};

struct floor_block_type
{
	LOW_HIGH(uint8_t floor_type, uint8_t floor_type_unused)
	uint16_t floor_attribute;
};

struct floor_outline_list
{
	uint16_t count;
};

struct floor_outline
{
	int16_t left_x;
	int16_t left_y;
	int16_t right_x;
	int16_t right_y;
	int16_t top_x;
	int16_t top_y;
	int16_t bottom_x;
	int16_t bottom_y;
};

struct floor_outline_corner
{
	uint16_t x;
	uint16_t y;
};

struct stage_event
{
	uint16_t position;
	uint8_t next_game_mode;
	uint8_t pad_03[0x1];
};

struct stage_link_point
{
	uint16_t from_block;
	uint16_t to_block;
};

struct layer_blend_list
{
	uint8_t count;
};

struct layer_blend_record
{
	uint8_t blend_mask;
	uint8_t layer_bit;
	uint16_t layer_number;
	uint16_t blend_factor;
};

struct stage_palette
{
	uint32_t source;
	uint32_t palette_colour_count;
};

struct stage_name_banner
{
	uint16_t screen_x;
	uint16_t screen_y;
};

struct scroll_mode_step
{
	uint16_t mode;
	uint16_t duration;
};

struct messages_mode_entry
{
	int16_t show_time;
	uint16_t screen_x;
	uint16_t screen_y;
	uint16_t kind;
	uint16_t frames;
};

struct message_box_kind
{
	uint16_t sprite_frame;
	uint16_t palette;
	uint16_t width;
	uint16_t height;
};

struct stage_06_lightning_strike
{
	int16_t strike_time;
	uint16_t screen_x;
	uint16_t screen_y;
	uint32_t animation;
};

struct event_1a_scroll_step
{
	uint16_t position;
	uint16_t mode;
	uint16_t speed;
};

struct stage_03_floor_block_kind
{
	uint16_t shape;
	uint16_t fall_flag;
};

struct stage_03_floor_block_shape
{
	int8_t sprite_offset_x;
	int8_t sprite_offset_y;
	uint16_t depth_offset;
};

struct stage_03_floor_block_animation
{
	int16_t last_frame;
	uint16_t first_frame;
	uint8_t pad_04[0x4];
};

struct rock_debris_piece
{
	uint16_t sprite_flags;
	uint16_t offset_x;
	uint16_t offset_y;
	uint16_t speed_x;
	uint16_t speed_y;
	uint16_t animation_offset;
};

struct spiked_roller_kind
{
	uint8_t part_count;
	uint16_t layout;
	uint16_t first_state;
	uint16_t back_zone;
};

struct spiked_roller_chase_step
{
	uint16_t position;
	int16_t screen_threshold;
	int16_t catch_up_factor;
	int16_t base_speed;
	uint16_t wait;
};

struct spiked_roller_layout
{
	int8_t step_x;
	int8_t step_y;
	uint8_t pad_02[0xE];
};

struct spiked_roller_part
{
	uint16_t sprite_flags;
	uint16_t hitbox_size_x;
	uint16_t hitbox_size_y;
	uint16_t path_direction;
	uint32_t flags;
	int8_t hitbox_offset_x;
	int8_t hitbox_offset_y;
};

struct spiked_roller_event
{
	uint16_t position;
	uint16_t test;
	int16_t coordinate;
	uint16_t state;
};

struct door_roller_spawn
{
	int16_t x;
	int16_t y;
	uint8_t first_frame;
	uint8_t pad_05[0x1];
};

struct door_fragment
{
	uint8_t pad_00[0x8];
	uint16_t animation;
};

struct fireball_emitter_list
{
	int16_t x;
	int16_t y;
	int16_t floor_z;
};

struct fireball_type
{
	uint16_t sprite_flags;
	uint16_t sprite_palette;
	int16_t sprite_scale;
	uint16_t hitbox_height;
	uint16_t hitbox_size_x;
	int8_t sprite_offset_x;
	int8_t sprite_offset_y;
	int8_t hitbox_centre_x;
	int8_t hitbox_centre_y;
	uint16_t animation;
};

struct machine_fire_script_step
{
	int16_t height;
	int16_t screen_threshold;
	int16_t catch_up_factor;
	int16_t base_speed;
	uint16_t wait;
};

struct cage_bar_animation
{
	int16_t last_frame;
	uint8_t pad_02[0x4];
	uint16_t broken_frame;
};

struct fire_vent_spawn
{
	uint16_t position;
	int16_t x;
	int16_t y;
	int16_t z;
	int16_t blast_delay;
};

struct icicle_dropper_record
{
	int16_t x;
	int16_t y;
	int16_t z;
	uint16_t direction;
	uint16_t flags;
	uint16_t script;
};

struct icicle_dropper_step
{
	uint16_t position;
	int16_t screen_threshold;
	int16_t catch_up_factor;
	int16_t base_speed;
	uint16_t wait;
	int16_t end_coordinate;
};

struct sink_swirl_effect
{
	int16_t depth_offset;
	uint32_t streak_animation;
	uint32_t puff_animation;
};

struct object_start_place
{
	int16_t x;
	int16_t y;
	int16_t floor_z;
	uint16_t end_position;
};

struct river_raft_entry
{
	int16_t distance;
	uint16_t speed;
	uint32_t floor_block;
};

struct geyser_front_record
{
	int16_t start_z;
	int16_t top_height;
	uint16_t geyser_list;
};

struct chase_step_at_scroll
{
	uint16_t position;
	int16_t screen_threshold;
	int16_t catch_up_factor;
	int16_t base_speed;
	uint16_t wait;
};

struct listed_geyser
{
	uint16_t position;
	uint16_t x;
	uint16_t y;
	uint16_t z;
	uint16_t erupt_position;
};

struct stone_block_position
{
	int16_t x;
	int16_t y;
	int16_t z;
	int16_t depth_offset;
};

struct geyser_line_start
{
	int16_t x;
	int16_t y;
	int16_t z;
	uint16_t script;
};

struct geyser_line_step
{
	uint16_t position;
	int16_t y_limit;
	int16_t speed;
	int16_t wait;
};

struct propeller_machine_animation_step
{
	uint16_t parts_6_9_frame;
	uint16_t part_4_frame;
};

struct rope_bridge_rope_offset
{
	int16_t dx;
	int16_t dy;
};

struct spike_panel_screen_offset
{
	int16_t dx;
	int16_t dy;
};

struct spike_panel_part_offset
{
	int16_t dx;
	int16_t dy;
	int16_t dz;
};

struct flame_machine_offset
{
	int16_t dx;
	int16_t dy;
};

struct flame_machine_arm_sway
{
	int8_t dx;
	int8_t dy;
};

struct spiked_disc_hold_offset
{
	int16_t dx;
	int16_t dz;
};

struct hitbox_size_pair
{
	uint16_t size_x;
	uint16_t size_y;
};

struct hitbox_offset_pair
{
	int8_t x;
	int8_t y;
};

struct crawler_walk_row
{
	uint8_t steps[0x6];
};

struct hitbox_size_and_offset
{
	uint16_t size_x;
	uint16_t size_y;
	int8_t offset_x;
	int8_t offset_y;
};

struct crawler_piece_offset
{
	int16_t dx;
	int16_t dy;
};

struct fence_offset
{
	uint16_t dx;
	int16_t dy;
};

struct fence_post_box
{
	uint16_t size_x;
	uint16_t size_y;
};

struct fence_post_box_offset
{
	int8_t x;
	int8_t y;
};

struct sprite_palette_cycle
{
	uint16_t last_index;
	uint16_t palettes[];
};

struct hud_step_list
{
	uint16_t last_index;
	uint16_t steps[];
};

struct eggman_speech_step
{
	int16_t delay;
	uint16_t command;
	uint16_t arguments[];
};

struct how_to_play_button_press
{
	uint16_t press_time;
	uint16_t frame;
};

struct coin_setting_value
{
	uint8_t coins_per_credit;
	uint8_t bonus_coins;
	uint8_t chute_1_coin_value;
	uint8_t chute_2_coin_value;
};

struct ending_tower_frame
{
	int16_t end_time;
	uint16_t sprite_frame;
	uint16_t sprite_palette;
};

struct ending_explosion_frame
{
	uint16_t sprite_frame;
	uint16_t sprite_flags;
};

struct ending_music_cue
{
	int16_t time;
	uint16_t sound_id;
};

struct ending_timed_frame
{
	int16_t end_time;
	uint16_t sprite_frame;
};

struct ending_timed_palette
{
	int16_t end_time;
	uint16_t sprite_palette;
};

struct scenery_kind_record
{
	uint16_t sprite_flags;
	uint16_t sprite_frame;
	uint16_t sprite_palette;
	int16_t depth_offset;
	uint32_t handler;
};

struct group_leader_hold_record
{
	uint8_t leader;
	uint8_t direction;
	int16_t coordinate;
	uint16_t end_position;
	uint16_t which_flag;
};

struct tornado_start_record
{
	uint16_t x;
	uint16_t y;
	uint16_t hazard_list_offset;
	uint16_t whirlwind_list_offset;
};

struct tornado_path_step
{
	uint16_t position;
	int16_t coordinate;
	int16_t screen_threshold;
	int16_t catch_up_factor;
	int16_t base_speed;
	uint16_t wait;
	uint16_t direction;
};

struct default_ranking_record
{
	uint16_t rings;
	uint16_t character_and_stages;
	uint8_t first_letter;
	uint8_t second_letter;
	uint8_t third_letter;
	uint8_t letters_pad;
};

struct wall_kind_offsets
{
	int8_t hitbox_offset_x;
	int8_t hitbox_offset_y;
	int8_t sprite_offset_x;
	int8_t sprite_offset_y;
	uint8_t direction;
	uint8_t pad_05[0x1];
};

struct wall_kind_parts
{
	uint16_t size_x;
	uint16_t size_y;
	uint16_t palette;
	uint8_t part_step_x;
	uint8_t part_step_y;
	int16_t part_sprite;
	uint8_t second_offset_x;
	uint8_t second_offset_y;
	int16_t second_sprite;
};

struct timed_spawn
{
	int16_t time;
	uint16_t handler_offset;
};

struct crt_test_color_bar_row
{
	uint16_t x;
	uint16_t y;
	uint8_t first_color;
};

struct sound_command_bytes
{
	uint8_t group;
	uint8_t number;
};

struct chooser_voice_row
{
	uint8_t sounds[0x4];
};

struct map_icon_position
{
	uint16_t x;
	uint16_t y;
};

struct crt_test_line
{
	uint16_t start_x;
	uint16_t start_y;
	uint16_t end_x;
	uint16_t end_y;
};

struct screen_sign_kind
{
	uint16_t sprite_frame;
	uint16_t duration;
	uint16_t palette_list_offset;
};

struct ram_target_damage_step
{
	int8_t hits;
	uint8_t pad_01[0x1];
	uint16_t animation;
};

struct falling_rock
{
	uint16_t x;
	uint16_t y;
	uint16_t z;
	int16_t speed_x;
	int16_t speed_y;
	uint32_t animation;
};

struct line_direction_step
{
	int16_t row_step;
	int16_t column_step;
};

struct flood_fill_record
{
	uint16_t direction_and_y;
	uint16_t right_x;
	uint32_t right_address;
	uint16_t left_x;
	uint32_t left_address;
	uint16_t parent_right_x;
	uint32_t parent_right_address;
	uint16_t parent_left_x;
	uint32_t parent_left_address;
};

struct floor_block
{
	int32_t x_min;
	int32_t x_max;
	int32_t y_min;
	int32_t y_max;
	int16_t height;
	uint8_t type_index;
	uint8_t slope;
	uint8_t fall_priorities;
	uint8_t travel_direction;
};

struct bridge_load
{
	uint8_t count;
	union
	{
		uint8_t pad_01[0x4F];
		uint8_t entries[0x4F];    /* the planks of its loads */
	};
};

struct stage_object_record
{
	uint16_t sprite_flags;
	uint16_t sprite_frame;
	uint16_t sprite_palette;
	uint32_t handler;
	uint32_t animation;
	uint16_t hitbox_size_x;
	uint16_t hitbox_size_y;
	int8_t sprite_offset_x;
	int8_t sprite_offset_y;
	int16_t depth_offset;
};

struct bridge_plank_record
{
	uint16_t sprite_flags;
	uint16_t sprite_frame;
	uint16_t sprite_palette;
	uint32_t handler;
	uint32_t animation;
	uint32_t odd_member_animation;
	uint16_t hitbox_size_x;
	uint16_t hitbox_size_y;
	int16_t depth_offset;
};

struct stage_object_template
{
	uint16_t sprite_flags;
	uint16_t sprite_frame;
	uint16_t sprite_palette;
	uint16_t hitbox_size_x;
	uint16_t hover_height;
	int8_t animation_speed;
	int8_t animation_timer;
	uint8_t animation_frame;
	uint8_t kind;
	uint32_t animation;
	uint32_t handler;
	int8_t sprite_offset_x;
	int8_t sprite_offset_y;
	uint16_t hitbox_height;
};

struct frame_animation
{
	int16_t last_frame;
	uint16_t frames[];
};

struct animation_step
{
	uint16_t frame;
	int8_t dx;
	int8_t dy;
};

struct sign_kind
{
	int16_t z;
	uint16_t sprite_frame;
	uint16_t duration;
	uint16_t palette_list_offset;
	uint32_t handler;
};

struct back_zone_record
{
	uint16_t limit;
	uint32_t handler;
};

struct metal_wall_part_offset
{
	int8_t dx;
	int8_t dy;
};

struct wall_spawn
{
	uint16_t position;
	uint16_t end_position;
	uint16_t x;
	uint16_t y;
	uint16_t z;
	uint16_t kind;
	uint8_t part_count;
	uint8_t depth_from_next;
};

struct object_pair_template
{
	uint32_t handler;
	uint32_t animation;
	int8_t sprite_offset_x;
	int8_t sprite_offset_y;
	uint8_t launch_kind;
	uint8_t pad_0B[0x1];
	uint16_t base_hitbox_size_x;
	uint16_t base_hitbox_size_y;
	int8_t base_hitbox_offset_x;
	int8_t base_hitbox_offset_y;
	uint32_t base_handler;
	uint32_t base_animation;
};

struct fireball_shot
{
	uint16_t position;
	int16_t x;
	int16_t dy;
	int16_t speed_y;
	int16_t speed_z;
	uint16_t type;
};

struct tornado_hazard
{
	uint16_t position;
	int16_t coordinate;
};

struct sinkhole_growth
{
	uint16_t zoom_step;
	uint16_t open_delay;
};

struct centipede_path_point
{
	int16_t projected_x;
	int16_t projected_y;
};


struct grate_debris_piece
{
	int16_t dx;
	int16_t dy;
	int16_t speed_x;
	int16_t speed_z;
	uint16_t animation;
};

struct opening_scene_position
{
	int16_t screen_x;
	int16_t projected_y;
	uint16_t zoom;
};

struct leader_spawn
{
	uint8_t leader;
	int16_t x;
	int16_t y;
	int16_t z;
	uint16_t direction;
	uint16_t path;
};

struct ice_leader_spawn
{
	uint8_t leader;
	uint16_t end_position;
	int16_t reference_x;
	int16_t x;
	int16_t y;
	int16_t z;
};

struct credit_block
{
	uint8_t coins;
	uint8_t credits;
	uint8_t bonus_coins;
	uint8_t changed;
};

struct trackball_motion
{
	int16_t x;
	int16_t y;
};

struct flagged_step
{
	uint16_t flags;
	uint16_t frame;
};

struct player_palette_list
{
	uint16_t last_index;
	uint16_t normal_palette;
	uint8_t pad_04[0x4];
};

struct edge_voice_scroll_range
{
	uint16_t start;
	uint16_t length;
};

struct screen_edge_push
{
	uint16_t limit_direction;
	uint16_t push_direction;
};

struct slope_speed_pair
{
	uint16_t speed_factor;
	uint16_t direction;
};

struct floor_type_player_state
{
	uint8_t state;
};

struct teeter_record
{
	uint16_t first_frame;
};

struct teeter_animation_offsets
{
	uint16_t offsets[0x2];
};

struct shocked_palette_row
{
	uint16_t palettes[0x8];
};

struct edge_hang_animations
{
	uint8_t pad_00[0x16];
	uint8_t climb_back_animation[0x6];    /* animations, at these places */
	uint8_t drop_animation[0x6];
	uint8_t slip_effect_animation[0x14];
	uint16_t hold_frame;
	uint16_t let_go_frame;
	uint16_t slip_piece_frame;
};

struct player_bounce_record
{
	uint16_t direction;
	uint16_t sprite_flags;
	uint16_t animation_offset;
};

struct knocked_out_entry
{
	uint16_t sprite_flags;
	uint16_t animation_offset;
};

struct restart_point
{
	uint16_t until;
	uint8_t kind;
	uint8_t screen_y;
	uint16_t x;
	uint16_t y_or_height;
};

struct stage_start_point
{
	uint16_t spacing_shift;
	uint16_t x;
	uint16_t y;
};

struct stage_goal
{
	uint16_t position;
	uint16_t direction;
	uint16_t line;
	uint8_t exit_path;
	uint8_t pad_07[0x5];
};

struct stage_goal_line_range
{
	uint16_t line_min;
	uint16_t line_max;
};

struct player_path_step
{
	int16_t speed;
	uint16_t x_or_wait;
	uint16_t y;
	uint16_t flags;
};

struct hud_portrait_sprite
{
	uint16_t frame;
	uint16_t palette;
};

struct hud_palette_cycle
{
	uint16_t last_index;
};

struct floor_slope
{
	uint16_t flags;
	int32_t factor;
	uint16_t direction_table;
};

struct flagged_animation_start
{
	uint16_t last_step;
	uint16_t first_flags;
	uint16_t first_frame;
	uint16_t second_flags;
};

struct debris_path_step
{
	int16_t end_time;
	int16_t screen_x;
	int16_t screen_y;
	uint16_t sprite_frame;
};

struct dust_cloud_frame
{
	int16_t screen_y;
	uint16_t sprite_frame;
};

struct credit_part
{
	uint16_t sprite_frame;
	int16_t screen_y;
	uint16_t sprite_palette;
	uint16_t slot;
};

struct screen_point
{
	int16_t x;
	int16_t y;
};

struct map_marker_layout
{
	uint16_t sprite_layer;
	int16_t screen_x;
	int16_t screen_y;
	uint16_t sprite_frame;
	uint16_t sprite_palette;
	uint16_t cleared_palette;
};

struct map_marker_blink
{
	uint16_t sprite_layer;
	int16_t screen_x;
	int16_t screen_y;
	uint16_t sprite_frame;
	uint16_t sprite_palette;
};

struct wipe_window
{
	int16_t left;
	int16_t top;
	uint16_t frames;
};

struct ranking_record
{
	int16_t rings;
	uint8_t character;
	uint8_t stages_reached;
	uint8_t first_initial;
	uint8_t second_initial;
	uint8_t third_initial;
	uint8_t initials_pad;
};

struct ranking_row_number
{
	uint8_t tens_code;
	uint8_t units_code;
};

struct ring_tally_portrait
{
	uint16_t sprite_palette;
	uint16_t sprite_frame;
	uint16_t no_bonus_frame;
	uint16_t bonus_frame;
};

struct ring_tally_result_faces
{
	uint16_t no_bonus_frame;
	uint16_t bonus_frame;
};

struct geyser_rise_step
{
	uint16_t frames;
	uint16_t rise_speed;
};

struct palette_cycle
{
	uint8_t delay;
	int8_t frame_count;
	uint8_t pad_02[0x1];
	int8_t frame;
	int8_t timer;
};

struct coin_counter
{
	uint8_t on_frames;
	uint8_t off_frames;
	uint8_t pending_coins;
	uint8_t chute_multiplier;
};

struct text_cell_position
{
	int8_t column;
	uint8_t row;
};

struct polygon_span
{
	uint32_t address;
	int16_t length;
};

struct picture_colour_slot
{
	uint8_t next;
	uint8_t previous;
	uint8_t colour;
};

/* What video/shapes.c keeps at bitmap_draw_buffer, one use at a time (the flood fill's queue runs past the
   buffer: kept bug), and video/bitmap.c while it unpacks a picture */
union bitmap_draw_area
{
	struct picture_colour_slot colours[16];
	struct polygon_span spans[0x320];
	uint16_t points[0x980];
	struct flood_fill_record queue[234];
};

struct quad_vertex
{
	int16_t x;
	int16_t y;
};

struct saved_bitmap_rect
{
	uint32_t row_bits;
	uint32_t rows;
};

struct demo_header
{
	uint16_t stage_number;
	uint16_t start_section;
	uint8_t pad_04[0xC];
};

/* 16 colours of the program's data, what the copy queue takes; as bytes: the title's are at an odd address */
struct palette_row
{
	uint16_t colours[16];
};

struct sprite_frame_record
{
	uint16_t width;
	uint16_t height;
	uint16_t bank_bits;
	uint16_t address;
};

struct string_record
{
	uint16_t x;
	uint16_t y;
	uint16_t palette;
	uint16_t scale;
	uint8_t string[];
};

struct placed_text
{
	uint16_t position;
	uint8_t string[];
};

struct tilemap_skip
{
	int8_t cells;
};

struct tilemap_long_skip
{
	int16_t cells;
};

struct layer_script_address
{
	uint16_t cell;
};

struct layer_script_cell_run
{
	uint8_t count;
	uint16_t cell;
};

struct layer_script_byte_cells
{
	uint8_t count;
	uint8_t high_byte;
};

struct layer_script_word_cells
{
	uint8_t count;
};

struct layer_script_page_clear
{
	uint16_t cell;
	uint8_t pages;
};

/* What follows a layer script's command. */
union layer_script_data
{
	struct layer_script_address address;
	struct layer_script_cell_run run;
	struct layer_script_byte_cells bytes;
	struct layer_script_word_cells words;
	struct layer_script_page_clear clear;
	struct tilemap_skip skip;
	struct tilemap_long_skip long_skip;
};

struct palette_load_list
{
	uint16_t entry_count;
};

struct palette_list_entry
{
	uint32_t source;
	uint16_t palette_offset;
	uint16_t copy_mode;
};

struct palette_pens_1_15
{
	uint32_t pens_1_2;
	uint32_t pens_3_4;
	uint32_t pens_5_6;
	uint32_t pens_7_8;
	uint32_t pens_9_10;
	uint32_t pens_11_12;
	uint32_t pens_13_14;
	uint16_t pen_15;
};

struct palette_repeat_source
{
	uint32_t palettes;
};

struct chase_step_with_limit
{
	uint16_t position;
	int16_t limit;
	int16_t screen_threshold;
	int16_t catch_up_factor;
	int16_t base_speed;
	uint16_t wait;
};

struct biting_head_path_entry
{
	uint16_t position;
	int16_t limit;
	int16_t screen_threshold;
	int16_t catch_up_factor;
	int16_t base_speed;
	uint16_t wait;
	uint16_t direction;
};

struct bridge_fire_script_entry
{
	int16_t height;
	uint16_t position;
	int16_t screen_threshold;
	int16_t catch_up_factor;
	int16_t base_speed;
	uint16_t wait;
};

struct fire_front_path_start
{
	int16_t x;
	int16_t y;
	int16_t floor_z;
	uint16_t direction;
};

struct biting_head_path_start
{
	int16_t x;
	int16_t y;
};

struct rising_saw_path_start
{
	int16_t x;
	int16_t y;
	int16_t z;
};

struct brick_wall_brick
{
	uint16_t sprite_flags;
	uint16_t offset_x;
	uint16_t offset_y;
	uint16_t speed_x;
	uint16_t speed_y;
	uint16_t look;
};

struct brick_look
{
	uint16_t palette;
};

struct brick_dust_puff
{
	uint16_t sprite_flags;
	uint16_t offset_x;
	uint16_t offset_y;
	uint16_t delay;
};

struct biting_head_bite_step
{
	uint16_t jaw_frame;
	uint8_t hold;
	uint8_t pad_03[0x1];
};

struct grate_step_debris_list
{
	int16_t count;
};

struct burning_boulder_record
{
	int16_t x;
	int16_t start_delay;
	uint32_t path;
};

struct burning_boulder_flame_offset
{
	int16_t dx;
	int16_t dy;
	uint16_t animation;
};

struct falling_ember_speed
{
	int16_t speed_z;
	int16_t speed_y;
};

struct scene_carrier_record
{
	int16_t x;
	int16_t y;
	int16_t z;
	int32_t speed_x;
	int32_t speed_y;
	int32_t speed_z;
	uint16_t end_position;
};

struct lava_steam_puff_offset
{
	int16_t dx;
	int16_t dy;
};

struct group_slot_trigger_record
{
	uint16_t position;
	int16_t slot;
	uint16_t delay;
};

#pragma pack(pop)

/* what the state keeps, and no data has */
struct palette_set_cycle
{
	const struct palette_row *frames;
	uint32_t dest;
	uint8_t timer;
	uint8_t rows_left;
	uint8_t delay;
	uint8_t rows;
	int8_t frame;
	int8_t frame_count;
};

struct queued_string
{
	int16_t x;
	int16_t y;
	uint16_t palette;
	uint16_t scale;
	const uint8_t *text;
};

struct vblank_copy
{
	const uint16_t *source;
	uint32_t dest;
	uint16_t halfwords;
};

_Static_assert(sizeof(struct object_type_record) == 0x8, "struct object_type_record has the size of the data's records");
_Static_assert(sizeof(struct type_spawn_record) == 0xE, "struct type_spawn_record has the size of the data's records");
_Static_assert(sizeof(struct handler_spawn_record) == 0xC, "struct handler_spawn_record has the size of the data's records");
_Static_assert(sizeof(struct object_start_list) == 0x2, "struct object_start_list has the size of the data's records");
_Static_assert(sizeof(struct machine_fireball_spawns) == 0x2, "struct machine_fireball_spawns has the size of the data's records");
_Static_assert(sizeof(struct machine_fireball_spawn) == 0xE, "struct machine_fireball_spawn has the size of the data's records");
_Static_assert(sizeof(struct ring_row) == 0xC, "struct ring_row has the size of the data's records");
_Static_assert(sizeof(struct group_spawn_record) == 0x18, "struct group_spawn_record has the size of the data's records");
_Static_assert(sizeof(struct sprite_buffer_swap) == 0x4, "struct sprite_buffer_swap has the size of the data's records");
_Static_assert(sizeof(struct sine_and_cosine) == 0x202, "struct sine_and_cosine has the size of the data's records");
_Static_assert(sizeof(struct floor_attribute_record) == 0x10, "struct floor_attribute_record has the size of the data's records");
_Static_assert(sizeof(struct floor_block_type) == 0x4, "struct floor_block_type has the size of the data's records");
_Static_assert(sizeof(struct floor_outline_list) == 0x2, "struct floor_outline_list has the size of the data's records");
_Static_assert(sizeof(struct floor_outline) == 0x10, "struct floor_outline has the size of the data's records");
_Static_assert(sizeof(struct floor_outline_corner) == 0x4, "struct floor_outline_corner has the size of the data's records");
_Static_assert(sizeof(struct stage_event) == 0x4, "struct stage_event has the size of the data's records");
_Static_assert(sizeof(struct stage_link_point) == 0x4, "struct stage_link_point has the size of the data's records");
_Static_assert(sizeof(struct layer_blend_list) == 0x1, "struct layer_blend_list has the size of the data's records");
_Static_assert(sizeof(struct layer_blend_record) == 0x6, "struct layer_blend_record has the size of the data's records");
_Static_assert(sizeof(struct stage_palette) == 0x8, "struct stage_palette has the size of the data's records");
_Static_assert(sizeof(struct stage_name_banner) == 0x4, "struct stage_name_banner has the size of the data's records");
_Static_assert(sizeof(struct scroll_mode_step) == 0x4, "struct scroll_mode_step has the size of the data's records");
_Static_assert(sizeof(struct messages_mode_entry) == 0xA, "struct event_0f_message has the size of the data's records");
_Static_assert(sizeof(struct message_box_kind) == 0x8, "struct message_box_kind has the size of the data's records");
_Static_assert(sizeof(struct stage_06_lightning_strike) == 0xA, "struct stage_06_lightning_strike has the size of the data's records");
_Static_assert(sizeof(struct event_1a_scroll_step) == 0x6, "struct event_1a_scroll_step has the size of the data's records");
_Static_assert(sizeof(struct stage_03_floor_block_kind) == 0x4, "struct stage_03_floor_block_kind has the size of the data's records");
_Static_assert(sizeof(struct stage_03_floor_block_shape) == 0x4, "struct stage_03_floor_block_shape has the size of the data's records");
_Static_assert(sizeof(struct stage_03_floor_block_animation) == 0x8, "struct stage_03_floor_block_animation has the size of the data's records");
_Static_assert(sizeof(struct rock_debris_piece) == 0xC, "struct rock_debris_piece has the size of the data's records");
_Static_assert(sizeof(struct spiked_roller_kind) == 0x7, "struct spiked_roller_kind has the size of the data's records");
_Static_assert(sizeof(struct spiked_roller_chase_step) == 0xA, "struct spiked_roller_chase_step has the size of the data's records");
_Static_assert(sizeof(struct spiked_roller_layout) == 0x10, "struct spiked_roller_layout has the size of the data's records");
_Static_assert(sizeof(struct spiked_roller_part) == 0xE, "struct spiked_roller_part has the size of the data's records");
_Static_assert(sizeof(struct spiked_roller_event) == 0x8, "struct spiked_roller_event has the size of the data's records");
_Static_assert(sizeof(struct door_roller_spawn) == 0x6, "struct door_roller_spawn has the size of the data's records");
_Static_assert(sizeof(struct door_fragment) == 0xA, "struct door_fragment has the size of the data's records");
_Static_assert(sizeof(struct fireball_emitter_list) == 0x6, "struct fireball_emitter_list has the size of the data's records");
_Static_assert(sizeof(struct fireball_type) == 0x10, "struct fireball_type has the size of the data's records");
_Static_assert(sizeof(struct machine_fire_script_step) == 0xA, "struct machine_fire_script_step has the size of the data's records");
_Static_assert(sizeof(struct cage_bar_animation) == 0x8, "struct cage_bar_animation has the size of the data's records");
_Static_assert(sizeof(struct fire_vent_spawn) == 0xA, "struct fire_vent_spawn has the size of the data's records");
_Static_assert(sizeof(struct icicle_dropper_record) == 0xC, "struct icicle_dropper_record has the size of the data's records");
_Static_assert(sizeof(struct icicle_dropper_step) == 0xC, "struct icicle_dropper_step has the size of the data's records");
_Static_assert(sizeof(struct sink_swirl_effect) == 0xA, "struct sink_swirl_effect has the size of the data's records");
_Static_assert(sizeof(struct object_start_place) == 0x8, "struct object_start_place has the size of the data's records");
_Static_assert(sizeof(struct river_raft_entry) == 0x8, "struct river_raft_entry has the size of the data's records");
_Static_assert(sizeof(struct geyser_front_record) == 0x6, "struct geyser_front_record has the size of the data's records");
_Static_assert(sizeof(struct chase_step_at_scroll) == 0xA, "struct chase_step_at_scroll has the size of the data's records");
_Static_assert(sizeof(struct listed_geyser) == 0xA, "struct listed_geyser has the size of the data's records");
_Static_assert(sizeof(struct stone_block_position) == 0x8, "struct stone_block_position has the size of the data's records");
_Static_assert(sizeof(struct geyser_line_start) == 0x8, "struct geyser_line_start has the size of the data's records");
_Static_assert(sizeof(struct geyser_line_step) == 0x8, "struct geyser_line_step has the size of the data's records");
_Static_assert(sizeof(struct propeller_machine_animation_step) == 0x4, "struct propeller_machine_animation_step has the size of the data's records");
_Static_assert(sizeof(struct rope_bridge_rope_offset) == 0x4, "struct rope_bridge_rope_offset has the size of the data's records");
_Static_assert(sizeof(struct spike_panel_screen_offset) == 0x4, "struct spike_panel_screen_offset has the size of the data's records");
_Static_assert(sizeof(struct spike_panel_part_offset) == 0x6, "struct spike_panel_part_offset has the size of the data's records");
_Static_assert(sizeof(struct flame_machine_offset) == 0x4, "struct flame_machine_offset has the size of the data's records");
_Static_assert(sizeof(struct flame_machine_arm_sway) == 0x2, "struct flame_machine_arm_sway has the size of the data's records");
_Static_assert(sizeof(struct spiked_disc_hold_offset) == 0x4, "struct spiked_disc_hold_offset has the size of the data's records");
_Static_assert(sizeof(struct hitbox_size_pair) == 0x4, "struct hitbox_size_pair has the size of the data's records");
_Static_assert(sizeof(struct hitbox_offset_pair) == 0x2, "struct hitbox_offset_pair has the size of the data's records");
_Static_assert(sizeof(struct crawler_walk_row) == 0x6, "struct crawler_walk_row has the size of the data's records");
_Static_assert(sizeof(struct hitbox_size_and_offset) == 0x6, "struct hitbox_size_and_offset has the size of the data's records");
_Static_assert(sizeof(struct crawler_piece_offset) == 0x4, "struct crawler_piece_offset has the size of the data's records");
_Static_assert(sizeof(struct fence_offset) == 0x4, "struct fence_offset has the size of the data's records");
_Static_assert(sizeof(struct fence_post_box) == 0x4, "struct fence_post_box has the size of the data's records");
_Static_assert(sizeof(struct fence_post_box_offset) == 0x2, "struct fence_post_box_offset has the size of the data's records");
_Static_assert(sizeof(struct sprite_palette_cycle) == 0x2, "struct sprite_palette_cycle has the size of the data's records");
_Static_assert(sizeof(struct hud_step_list) == 0x2, "struct hud_step_list has the size of the data's records");
_Static_assert(sizeof(struct eggman_speech_step) == 0x4, "struct eggman_speech_step has the size of the data's records");
_Static_assert(sizeof(struct how_to_play_button_press) == 0x4, "struct how_to_play_button_press has the size of the data's records");
_Static_assert(sizeof(struct coin_setting_value) == 0x4, "struct coin_setting_value has the size of the data's records");
_Static_assert(sizeof(struct ending_tower_frame) == 0x6, "struct ending_tower_frame has the size of the data's records");
_Static_assert(sizeof(struct ending_explosion_frame) == 0x4, "struct ending_explosion_frame has the size of the data's records");
_Static_assert(sizeof(struct ending_music_cue) == 0x4, "struct ending_music_cue has the size of the data's records");
_Static_assert(sizeof(struct ending_timed_frame) == 0x4, "struct ending_timed_frame has the size of the data's records");
_Static_assert(sizeof(struct ending_timed_palette) == 0x4, "struct ending_timed_palette has the size of the data's records");
_Static_assert(sizeof(struct scenery_kind_record) == 0xC, "struct scenery_kind_record has the size of the data's records");
_Static_assert(sizeof(struct group_leader_hold_record) == 0x8, "struct group_leader_hold_record has the size of the data's records");
_Static_assert(sizeof(struct tornado_start_record) == 0x8, "struct tornado_start_record has the size of the data's records");
_Static_assert(sizeof(struct tornado_path_step) == 0xE, "struct tornado_path_step has the size of the data's records");
_Static_assert(sizeof(struct default_ranking_record) == 0x8, "struct default_ranking_record has the size of the data's records");
_Static_assert(sizeof(struct wall_kind_offsets) == 0x6, "struct wall_kind_offsets has the size of the data's records");
_Static_assert(sizeof(struct wall_kind_parts) == 0xE, "struct wall_kind_parts has the size of the data's records");
_Static_assert(sizeof(struct timed_spawn) == 0x4, "struct timed_spawn has the size of the data's records");
_Static_assert(sizeof(struct crt_test_color_bar_row) == 0x5, "struct crt_test_color_bar_row has the size of the data's records");
_Static_assert(sizeof(struct sound_command_bytes) == 0x2, "struct sound_command_bytes has the size of the data's records");
_Static_assert(sizeof(struct chooser_voice_row) == 0x4, "struct chooser_voice_row has the size of the data's records");
_Static_assert(sizeof(struct map_icon_position) == 0x4, "struct map_icon_position has the size of the data's records");
_Static_assert(sizeof(struct crt_test_line) == 0x8, "struct crt_test_line has the size of the data's records");
_Static_assert(sizeof(struct screen_sign_kind) == 0x6, "struct screen_sign_kind has the size of the data's records");
_Static_assert(sizeof(struct ram_target_damage_step) == 0x4, "struct ram_target_damage_step has the size of the data's records");
_Static_assert(sizeof(struct falling_rock) == 0xE, "struct falling_rock has the size of the data's records");
_Static_assert(sizeof(struct line_direction_step) == 0x4, "struct line_direction_step has the size of the data's records");
_Static_assert(sizeof(struct flood_fill_record) == 0x1A, "struct flood_fill_record has the size of the game's blocks");
_Static_assert(sizeof(struct floor_block) == 0x16, "struct floor_block has the size of the data's records");
_Static_assert(sizeof(struct bridge_load) == 0x50, "struct bridge_load has the size of the game's blocks");
_Static_assert(sizeof(struct stage_object_record) == 0x16, "struct stage_object_record has the size of the data's records");
_Static_assert(sizeof(struct bridge_plank_record) == 0x18, "struct stage_object_record_2 has the size of the data's records");
_Static_assert(sizeof(struct stage_object_template) == 0x1A, "struct stage_object_template has the size of the data's records");
_Static_assert(sizeof(struct sprite_part_list) == 0x82, "struct sprite_part_list has the size of the game's blocks");
_Static_assert(sizeof(struct sprite_part) == 0x8, "struct sprite_part has the size of the game's blocks");
_Static_assert(sizeof(struct frame_animation) == 0x2, "struct frame_animation has the size of the data's records");
_Static_assert(sizeof(struct animation_step) == 0x4, "struct animation_step has the size of the data's records");
_Static_assert(sizeof(struct sign_kind) == 0xC, "struct sign_kind has the size of the data's records");
_Static_assert(sizeof(struct back_zone_record) == 0x6, "struct back_zone_record has the size of the data's records");
_Static_assert(sizeof(struct metal_wall_part_offset) == 0x2, "struct metal_wall_part_offset has the size of the data's records");
_Static_assert(sizeof(struct wall_spawn) == 0xE, "struct wall_spawn has the size of the data's records");
_Static_assert(sizeof(struct object_pair_template) == 0x1A, "struct object_pair_template has the size of the data's records");
_Static_assert(sizeof(struct fireball_shot) == 0xC, "struct fireball_shot has the size of the data's records");
_Static_assert(sizeof(struct tornado_hazard) == 0x4, "struct tornado_hazard has the size of the data's records");
_Static_assert(sizeof(struct sinkhole_growth) == 0x4, "struct sinkhole_growth has the size of the data's records");
_Static_assert(sizeof(struct centipede_path_point) == 0x4, "struct centipede_path_point has the size of the game's blocks");
_Static_assert(sizeof(struct grate_debris_piece) == 0xA, "struct grate_debris_piece has the size of the data's records");
_Static_assert(sizeof(struct opening_scene_position) == 0x6, "struct opening_scene_position has the size of the data's records");
_Static_assert(sizeof(struct leader_spawn) == 0xB, "struct leader_spawn has the size of the data's records");
_Static_assert(sizeof(struct ice_leader_spawn) == 0xB, "struct ice_leader_spawn has the size of the data's records");
_Static_assert(sizeof(struct credit_block) == 0x4, "struct credit_block has the size of the game's blocks");
_Static_assert(sizeof(struct trackball_motion) == 0x4, "struct trackball_motion has the size of the game's blocks");
_Static_assert(sizeof(struct flagged_step) == 0x4, "struct flagged_step has the size of the data's records");
_Static_assert(sizeof(struct player_palette_list) == 0x8, "struct player_palette_list has the size of the data's records");
_Static_assert(sizeof(struct edge_voice_scroll_range) == 0x4, "struct edge_voice_scroll_range has the size of the data's records");
_Static_assert(sizeof(struct screen_edge_push) == 0x4, "struct screen_edge_push has the size of the data's records");
_Static_assert(sizeof(struct slope_speed_pair) == 0x4, "struct slope_speed_pair has the size of the data's records");
_Static_assert(sizeof(struct floor_type_player_state) == 0x1, "struct floor_type_player_state has the size of the data's records");
_Static_assert(sizeof(struct teeter_record) == 0x2, "struct teeter_record has the size of the data's records");
_Static_assert(sizeof(struct teeter_animation_offsets) == 0x4, "struct teeter_animation_offsets has the size of the data's records");
_Static_assert(sizeof(struct shocked_palette_row) == 0x10, "struct shocked_palette_row has the size of the data's records");
_Static_assert(sizeof(struct edge_hang_animations) == 0x3C, "struct edge_hang_animations has the size of the data's records");
_Static_assert(sizeof(struct player_bounce_record) == 0x6, "struct player_bounce_record has the size of the data's records");
_Static_assert(sizeof(struct knocked_out_entry) == 0x4, "struct knocked_out_entry has the size of the data's records");
_Static_assert(sizeof(struct restart_point) == 0x8, "struct restart_point has the size of the data's records");
_Static_assert(sizeof(struct stage_start_point) == 0x6, "struct stage_start_point has the size of the data's records");
_Static_assert(sizeof(struct stage_goal) == 0xC, "struct stage_goal has the size of the data's records");
_Static_assert(sizeof(struct stage_goal_line_range) == 0x4, "struct stage_goal_line_range has the size of the data's records");
_Static_assert(sizeof(struct player_path_step) == 0x8, "struct player_path_step has the size of the data's records");
_Static_assert(sizeof(struct hud_portrait_sprite) == 0x4, "struct hud_portrait_sprite has the size of the data's records");
_Static_assert(sizeof(struct hud_palette_cycle) == 0x2, "struct hud_palette_cycle has the size of the data's records");
_Static_assert(sizeof(struct floor_slope) == 0x8, "struct floor_slope has the size of the data's records");
_Static_assert(sizeof(struct flagged_animation_start) == 0x8, "struct flagged_animation_start has the size of the data's records");
_Static_assert(sizeof(struct debris_path_step) == 0x8, "struct debris_path_step has the size of the data's records");
_Static_assert(sizeof(struct dust_cloud_frame) == 0x4, "struct dust_cloud_frame has the size of the data's records");
_Static_assert(sizeof(struct credit_part) == 0x8, "struct credit_part has the size of the data's records");
_Static_assert(sizeof(struct screen_point) == 0x4, "struct screen_point has the size of the data's records");
_Static_assert(sizeof(struct map_marker_layout) == 0xC, "struct map_marker_layout has the size of the data's records");
_Static_assert(sizeof(struct map_marker_blink) == 0xA, "struct map_marker_blink has the size of the data's records");
_Static_assert(sizeof(struct wipe_window) == 0x6, "struct wipe_window has the size of the data's records");
_Static_assert(sizeof(struct ranking_record) == 0x8, "struct ranking_record has the size of the game's blocks");
_Static_assert(sizeof(struct ranking_row_number) == 0x2, "struct ranking_row_number has the size of the data's records");
_Static_assert(sizeof(struct ring_tally_portrait) == 0x8, "struct ring_tally_portrait has the size of the data's records");
_Static_assert(sizeof(struct ring_tally_result_faces) == 0x4, "struct ring_tally_result_faces has the size of the data's records");
_Static_assert(sizeof(struct geyser_rise_step) == 0x4, "struct geyser_rise_step has the size of the data's records");
_Static_assert(sizeof(struct palette_cycle) == 0x5, "struct palette_cycle has the size of the game's blocks");
_Static_assert(sizeof(struct coin_counter) == 0x4, "struct coin_counter has the size of the game's blocks");
_Static_assert(sizeof(struct text_cell_position) == 0x2, "struct text_cell_position has the size of the data's records");
_Static_assert(sizeof(struct polygon_span) == 0x6, "struct polygon_span has the size of the game's blocks");
_Static_assert(sizeof(struct quad_vertex) == 0x4, "struct quad_vertex has the size of the game's blocks");
_Static_assert(sizeof(struct picture_colour_slot) == 0x3, "struct picture_colour_slot has the size of the game's blocks");
_Static_assert(sizeof(struct saved_bitmap_rect) == 0x8, "struct saved_bitmap_rect has the size of the game's blocks");
_Static_assert(sizeof(struct demo_header) == 0x10, "struct demo_header has the size of the data's records");
_Static_assert(sizeof(struct sprite_frame_record) == 0x8, "struct sprite_frame_record has the size of the data's records");
_Static_assert(sizeof(struct string_record) == 0x8, "struct string_record has the size of the data's records");
_Static_assert(sizeof(struct placed_text) == 0x2, "struct placed_text has the size of the data's records");
_Static_assert(sizeof(struct tilemap_skip) == 0x1, "struct tilemap_skip has the size of the data's records");
_Static_assert(sizeof(struct tilemap_long_skip) == 0x2, "struct tilemap_long_skip has the size of the data's records");
_Static_assert(sizeof(struct layer_script_address) == 0x2, "struct layer_script_address has the size of the data's records");
_Static_assert(sizeof(struct layer_script_cell_run) == 0x3, "struct layer_script_cell_run has the size of the data's records");
_Static_assert(sizeof(struct layer_script_byte_cells) == 0x2, "struct layer_script_byte_cells has the size of the data's records");
_Static_assert(sizeof(struct layer_script_word_cells) == 0x1, "struct layer_script_word_cells has the size of the data's records");
_Static_assert(sizeof(struct layer_script_page_clear) == 0x3, "struct layer_script_page_clear has the size of the data's records");
_Static_assert(sizeof(struct palette_load_list) == 0x2, "struct palette_load_list has the size of the data's records");
_Static_assert(sizeof(struct palette_list_entry) == 0x8, "struct palette_list_entry has the size of the data's records");
_Static_assert(sizeof(struct palette_pens_1_15) == 0x1E, "struct palette_pens_1_15 has the size of the data's records");
_Static_assert(sizeof(struct palette_repeat_source) == 0x4, "struct palette_repeat_source has the size of the data's records");
_Static_assert(sizeof(struct chase_step_with_limit) == 0xC, "struct chase_step_with_limit has the size of the data's records");
_Static_assert(sizeof(struct biting_head_path_entry) == 0xE, "struct biting_head_path_entry has the size of the data's records");
_Static_assert(sizeof(struct bridge_fire_script_entry) == 0xC, "struct bridge_fire_script_entry has the size of the data's records");
_Static_assert(sizeof(struct fire_front_path_start) == 0x8, "struct fire_front_path_start has the size of the data's records");
_Static_assert(sizeof(struct biting_head_path_start) == 0x4, "struct biting_head_path_start has the size of the data's records");
_Static_assert(sizeof(struct rising_saw_path_start) == 0x6, "struct rising_saw_path_start has the size of the data's records");
_Static_assert(sizeof(struct brick_wall_brick) == 0xC, "struct brick_wall_brick has the size of the data's records");
_Static_assert(sizeof(struct brick_look) == 0x2, "struct brick_look has the size of the data's records");
_Static_assert(sizeof(struct brick_dust_puff) == 0x8, "struct brick_dust_puff has the size of the data's records");
_Static_assert(sizeof(struct biting_head_bite_step) == 0x4, "struct biting_head_bite_step has the size of the data's records");
_Static_assert(sizeof(struct grate_step_debris_list) == 0x2, "struct grate_step_debris_list has the size of the data's records");
_Static_assert(sizeof(struct burning_boulder_record) == 0x8, "struct burning_boulder_record has the size of the data's records");
_Static_assert(sizeof(struct burning_boulder_flame_offset) == 0x6, "struct burning_boulder_flame_offset has the size of the data's records");
_Static_assert(sizeof(struct falling_ember_speed) == 0x4, "struct falling_ember_speed has the size of the data's records");
_Static_assert(sizeof(struct scene_carrier_record) == 0x14, "struct scene_carrier_record has the size of the data's records");
_Static_assert(sizeof(struct lava_steam_puff_offset) == 0x4, "struct lava_steam_puff_offset has the size of the data's records");
_Static_assert(sizeof(struct group_slot_trigger_record) == 0x6, "struct group_slot_trigger_record has the size of the data's records");

/* the same records, where a script or a text is read byte by byte */
#define PLACED_TEXT_IN(bytes) ((const struct placed_text *)(bytes))
#define TILEMAP_SKIP_IN(bytes) ((const struct tilemap_skip *)(bytes))
#define TILEMAP_LONG_SKIP_IN(bytes) ((const struct tilemap_long_skip *)(bytes))
#define LAYER_SCRIPT_DATA(bytes) ((const union layer_script_data *)(bytes))
#define LAYER_SCRIPT_CELLS_IN(bytes) ((const uint16_t *)(bytes))

/* the program ROM's tables of records, by name: name[i].field */
extern const void *spike_panel_head_offsets_data;
#define spike_panel_head_offsets ((const struct spike_panel_screen_offset *)(spike_panel_head_offsets_data))
extern const void *spike_panel_part_1_offsets_data;
#define spike_panel_part_1_offsets ((const struct spike_panel_part_offset *)(spike_panel_part_1_offsets_data))
extern const void *spike_panel_part_2_offsets_data;
#define spike_panel_part_2_offsets ((const struct spike_panel_screen_offset *)(spike_panel_part_2_offsets_data))
extern const void *flame_machine_back_wall_offsets_data;
#define flame_machine_back_wall_offsets ((const struct flame_machine_offset *)(flame_machine_back_wall_offsets_data))
extern const void *flame_machine_arm_sway_offsets_data;
#define flame_machine_arm_sway_offsets ((const struct flame_machine_arm_sway *)(flame_machine_arm_sway_offsets_data))
extern const void *flame_machine_flame_offsets_data;
#define flame_machine_flame_offsets ((const struct flame_machine_offset *)(flame_machine_flame_offsets_data))
extern const void *spiked_disc_hold_offsets_data;
#define spiked_disc_hold_offsets ((const struct spiked_disc_hold_offset *)(spiked_disc_hold_offsets_data))
extern const void *ice_launcher_hitbox_sizes_data;
#define ice_launcher_hitbox_sizes ((const struct hitbox_size_pair *)(ice_launcher_hitbox_sizes_data))
extern const void *ice_launcher_hitbox_offsets_data;
#define ice_launcher_hitbox_offsets ((const struct hitbox_offset_pair *)(ice_launcher_hitbox_offsets_data))
extern const void *crawler_walk_steps_data;
#define crawler_walk_steps ((const struct crawler_walk_row *)(crawler_walk_steps_data))
extern const void *crawler_collision_boxes_data;
#define crawler_collision_boxes ((const struct hitbox_size_and_offset *)(crawler_collision_boxes_data))
extern const void *crawler_segment_offsets_data;
#define crawler_segment_offsets ((const struct crawler_piece_offset *)(crawler_segment_offsets_data))
extern const void *crawler_tail_offsets_data;
#define crawler_tail_offsets ((const struct crawler_piece_offset *)(crawler_tail_offsets_data))
extern const void *crawler_head_offsets_data;
#define crawler_head_offsets ((const struct crawler_piece_offset *)(crawler_head_offsets_data))
extern const void *wall_piece_boxes_data;
#define wall_piece_boxes ((const struct hitbox_size_and_offset *)(wall_piece_boxes_data))
extern const void *shaking_block_boxes_data;
#define shaking_block_boxes ((const struct hitbox_size_and_offset *)(shaking_block_boxes_data))
extern const void *fence_post_offsets_data;
#define fence_post_offsets ((const struct fence_offset *)(fence_post_offsets_data))
extern const void *fence_post_boxes_data;
#define fence_post_boxes ((const struct fence_post_box *)(fence_post_boxes_data))
extern const void *fence_post_box_offsets_data;
#define fence_post_box_offsets ((const struct fence_post_box_offset *)(fence_post_box_offsets_data))
extern const void *fence_arc_offsets_data;
#define fence_arc_offsets ((const struct fence_offset *)(fence_arc_offsets_data))
extern const void *stage_03_floor_block_kinds_data;
#define stage_03_floor_block_kinds ((const struct stage_03_floor_block_kind *)(stage_03_floor_block_kinds_data))
extern const void *roller_wall_fragments_data;
#define roller_wall_fragments ((const struct rock_debris_piece *)(roller_wall_fragments_data))
extern const void *door_roller_layout_data;
#define door_roller_layout ((const struct door_roller_spawn *)(door_roller_layout_data))
extern const void *screen_sign_kinds_data;
#define screen_sign_kinds ((const struct screen_sign_kind *)(screen_sign_kinds_data))
extern const void *ram_target_debris_data;
#define ram_target_debris ((const struct rock_debris_piece *)(ram_target_debris_data))
extern const void *sink_swirl_effects_data;
#define sink_swirl_effects ((const struct sink_swirl_effect *)(sink_swirl_effects_data))
extern const void *stone_block_positions_data;
#define stone_block_positions ((const struct stone_block_position *)(stone_block_positions_data))
extern const void *geyser_line_starts_data;
#define geyser_line_starts ((const struct geyser_line_start *)(geyser_line_starts_data))
extern const void *scene_anchor_positions_data;
#define scene_anchor_positions ((const struct object_start_place *)(scene_anchor_positions_data))
extern const void *character_taken_bits_data;
#define character_taken_bits ((const uint8_t *)(character_taken_bits_data))
extern const void *chooser_voice_sounds_data;
#define chooser_voice_sounds ((const struct chooser_voice_row *)(chooser_voice_sounds_data))
extern const void *sprite_buffer_swaps_data;
#define sprite_buffer_swaps ((const struct sprite_buffer_swap *)(sprite_buffer_swaps_data))
extern const void *line_direction_steps_data;
#define line_direction_steps ((const struct line_direction_step *)(line_direction_steps_data))
extern const void *stage_palettes_data;
#define stage_palettes ((const struct stage_palette *)(stage_palettes_data))
extern const void *floor_slopes_data;
#define floor_slopes ((const struct floor_slope *)(floor_slopes_data))
extern const void *floor_types_data;
#define floor_types ((const struct floor_block_type *)(floor_types_data))
extern const void *teetering_animations_data;
#define teetering_animations ((const struct teeter_animation_offsets *)(teetering_animations_data))
extern const void *floor_type_player_states_data;
#define floor_type_player_states ((const struct floor_type_player_state *)(floor_type_player_states_data))
extern const void *screen_edge_push_directions_data;
#define screen_edge_push_directions ((const struct screen_edge_push *)(screen_edge_push_directions_data))
extern const void *hud_gauge_positions_3p_data;
#define hud_gauge_positions_3p ((const struct screen_point *)(hud_gauge_positions_3p_data))
extern const void *hud_gauge_positions_2p_data;
#define hud_gauge_positions_2p ((const struct screen_point *)(hud_gauge_positions_2p_data))
extern const void *hud_portrait_positions_3p_data;
#define hud_portrait_positions_3p ((const struct screen_point *)(hud_portrait_positions_3p_data))
extern const void *hud_portrait_positions_2p_data;
#define hud_portrait_positions_2p ((const struct screen_point *)(hud_portrait_positions_2p_data))
extern const void *hud_portrait_sprites_data;
#define hud_portrait_sprites ((const struct hud_portrait_sprite *)(hud_portrait_sprites_data))
extern const void *shocked_palettes_data;
#define shocked_palettes ((const struct shocked_palette_row *)(shocked_palettes_data))
extern const void *shrink_away_positions_data;
#define shrink_away_positions ((const struct screen_point *)(shrink_away_positions_data))
extern const void *edge_voice_scroll_ranges_data;
#define edge_voice_scroll_ranges ((const struct edge_voice_scroll_range *)(edge_voice_scroll_ranges_data))
extern const void *coin_setting_values_data;
#define coin_setting_values ((const struct coin_setting_value *)(coin_setting_values_data))

#include "state_game.h"
extern struct game *game;

#endif
