/**
 *    Name:        ram.h
 *    Description: the game's variables, tables, board registers and structures
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#ifndef SONIC_RAM_H
#define SONIC_RAM_H

/* the game's variables in work RAM (the original code reaches them from R25, which holds
   GAME_VARIABLES; some code adds offsets it reads from tables) */
#define GAME_VARIABLES 0x208000u
#define bridge_0_load_ADDRESS 0x209400u
#define bridge_0_sag_ADDRESS 0x209450u
#define bridge_1_load_ADDRESS 0x209500u
#define bridge_1_sag_ADDRESS 0x209550u
#define wall_editor_arrow_count_ADDRESS 0x209600u
#define group_slots_ADDRESS 0x209F00u
#define nearby_floor_blocks_ADDRESS 0x209F82u
#define bitmap_draw_buffer_ADDRESS 0x20B500u
#define string_queue_ADDRESS 0x20C802u
#define palette_cycle_0_ADDRESS 0x20CA00u
#define palette_cycle_1_ADDRESS 0x20CA05u
#define ranking_ADDRESS 0x20CE00u
#define centipede_path_ADDRESS 0x20D0EAu
#define wall_editor_side_text_ADDRESS 0x20DA43u
#define bridge_1_plank_count_ADDRESS 0x20E542u
#define player_status_ADDRESS 0x20E590u
#define player_2_status_ADDRESS 0x20E591u
#define bridge_0_last_plank_ADDRESS 0x20E5A4u
#define bridge_1_last_plank_ADDRESS 0x20E5A6u
#define cleared_stages_ADDRESS 0x20E5C4u
#define players_finished_ADDRESS 0x20E5E0u
#define group_leader_0_held_ADDRESS 0x20E652u
#define group_leaders_1_3_held_ADDRESS 0x20E654u
#define escape_tens_digit_ADDRESS 0x20E65Au
#define free_object_stack_ADDRESS 0x20E900u
#define free_object_stack_2_ADDRESS 0x20EA10u
#define sound_queue_write_ADDRESS 0x20ED81u
#define sound_queue_ADDRESS 0x20ED82u
#define vblank_copies_ADDRESS 0x20EE02u
#define frames_to_wait_ADDRESS 0x20F000u
#define inputs_released_ADDRESS 0x20F024u
#define trackball_1_x_ADDRESS 0x20F062u
#define hitter_list_ADDRESS 0x20F07Eu
#define touchable_list_ADDRESS 0x20F080u
#define bridge_0_plank_count_ADDRESS 0x20F0B0u
#define trackball_step_sums_ADDRESS 0x20F0B6u
#define temp_0_ADDRESS 0x20F0EAu
#define mixer_text_blend_ADDRESS 0x20F1C0u
#define nbg0_scroll_x_ADDRESS 0x20F280u
#define video_registers_latched_ADDRESS 0x20F2C2u
#define vram_script_dictionary_ADDRESS 0x20F300u
#define coin_counter_1_on_ADDRESS 0x20F406u
#define coin_counter_2_on_ADDRESS 0x20F40Au
#define p1_coins_ADDRESS 0x20F412u
#define p2_coins_ADDRESS 0x20F416u
#define p3_coins_ADDRESS 0x20F41Au
#define stage_order_copy_ADDRESS 0x20F500u
#define eeprom_magic_ADDRESS 0x20F600u
#define eeprom_write_count_ADDRESS 0x20F60Au
#define setting_advertise_sound_ADDRESS 0x20F60Eu
#define setting_coins_per_credit_ADDRESS 0x20F60Fu
#define setting_chute_1_multiplier_ADDRESS 0x20F610u
#define setting_chute_2_multiplier_ADDRESS 0x20F611u
#define setting_bonus_adder_ADDRESS 0x20F612u
#define eeprom_backup_ADDRESS 0x20F640u
#define sprite_buckets_ADDRESS 0x20FA02u

/* work RAM as one family of functions uses it (their scratch variables) */

/* data in the program ROM the code reads */
extern const void *system_mode_handlers_data;
#define system_mode_handlers ((const uint32_t *)system_mode_handlers_data)
extern const void *attract_sequence_data;
#define attract_sequence ((const uint8_t *)attract_sequence_data)
#define mixer_defaults_ADDRESS 0x0005BCu
extern const void *mixer_defaults_data;
#define mixer_defaults (*(const uint16_t *)mixer_defaults_data)
extern const void *mixer_default_nbg0_data;
#define mixer_default_nbg0 (*(const uint16_t *)mixer_default_nbg0_data)
extern const void *mixer_default_nbg3_data;
#define mixer_default_nbg3 (*(const uint16_t *)mixer_default_nbg3_data)
#define stage_events_ADDRESS 0x002492u
extern const void *stage_events_data;
#define stage_events ((const uint16_t *)stage_events_data)
#define stage_link_points_ADDRESS 0x002520u
extern const void *stage_link_points_data;
#define stage_link_points ((const uint16_t *)stage_link_points_data)
#define stage_order_ADDRESS 0x002639u
extern const void *stage_order_data;
#define stage_order (*(const uint16_t *)stage_order_data)
extern const void *stage_select_cleared_values_data;
#define stage_select_cleared_values ((const uint16_t *)stage_select_cleared_values_data)
extern const void *stage_start_sounds_data;
#define stage_start_sounds ((const uint8_t *)stage_start_sounds_data)
#define stage_layer_blending_ADDRESS 0x002694u
extern const void *stage_layer_blending_data;
#define stage_layer_blending ((const uint16_t *)stage_layer_blending_data)
#define stage_name_banners_ADDRESS 0x0026CFu
extern const void *stage_name_banners_data;
#define stage_name_banners ((const uint16_t *)stage_name_banners_data)
extern const void *cleared_banner_x_data;
#define cleared_banner_x (*(const uint16_t *)cleared_banner_x_data)
extern const void *cleared_banner_y_data;
#define cleared_banner_y (*(const uint16_t *)cleared_banner_y_data)
extern const void *floor_4_slow_run_steps_data;
#define floor_4_slow_run_steps ((const uint8_t *)floor_4_slow_run_steps_data)
extern const void *hud_name_positions_3p_data;
#define hud_name_positions_3p ((const uint16_t *)hud_name_positions_3p_data)
extern const void *hud_name_positions_2p_data;
#define hud_name_positions_2p ((const uint16_t *)hud_name_positions_2p_data)
extern const void *sink_depth_limits_data;
#define sink_depth_limits ((const int16_t *)sink_depth_limits_data)
extern const void *vine_scroll_stop_player_blocks_data;
#define vine_scroll_stop_player_blocks ((const uint32_t *)vine_scroll_stop_player_blocks_data)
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
extern const void *treadmill_player_blocks_data;
#define treadmill_player_blocks ((const uint32_t *)treadmill_player_blocks_data)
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
extern const void *mine_bubble_frames_2_data;
#define mine_bubble_frames_2 ((const uint16_t *)mine_bubble_frames_2_data)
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
extern const void *eel_part_frames_2_data;
#define eel_part_frames_2 ((const uint16_t *)eel_part_frames_2_data)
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
#define stage_block_maps_ADDRESS 0x017C5Cu
extern const void *stage_block_maps_data;
#define stage_block_maps ((const uint16_t *)stage_block_maps_data)
#define stage_section_directions_x_ADDRESS 0x01884Au
extern const void *stage_section_directions_x_data;
#define stage_section_directions_x ((const uint16_t *)stage_section_directions_x_data)
#define stage_section_directions_y_ADDRESS 0x018870u
extern const void *stage_section_directions_y_data;
#define stage_section_directions_y ((const uint16_t *)stage_section_directions_y_data)
#define stage_section_limits_x_ADDRESS 0x018DFAu
extern const void *stage_section_limits_x_data;
#define stage_section_limits_x ((const uint16_t *)stage_section_limits_x_data)
#define stage_section_limits_y_ADDRESS 0x018E20u
extern const void *stage_section_limits_y_data;
#define stage_section_limits_y ((const uint16_t *)stage_section_limits_y_data)
#define stage_section_ends_ADDRESS 0x0193E0u
extern const void *stage_section_ends_data;
#define stage_section_ends ((const uint16_t *)stage_section_ends_data)
extern const void *stage_scroll_ends_data;
#define stage_scroll_ends ((const uint16_t *)stage_scroll_ends_data)
#define stage_initial_tile_sets_ADDRESS 0x019712u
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
#define stage_scroll_modes_ADDRESS 0x0197F2u
extern const void *stage_scroll_modes_data;
#define stage_scroll_modes ((const uint16_t *)stage_scroll_modes_data)
#define stage_fast_scroll_ranges_ADDRESS 0x01A128u
extern const void *stage_fast_scroll_ranges_data;
#define stage_fast_scroll_ranges ((const uint16_t *)stage_fast_scroll_ranges_data)
#define stage_section_speeds_ADDRESS 0x01A162u
extern const void *stage_section_speeds_data;
#define stage_section_speeds ((const uint16_t *)stage_section_speeds_data)
#define stage_section_follow_speeds_ADDRESS 0x01A565u
extern const void *stage_section_follow_speeds_data;
#define stage_section_follow_speeds ((const uint16_t *)stage_section_follow_speeds_data)
extern const void *stage_section_unused_data;
#define stage_section_unused ((const uint32_t *)stage_section_unused_data)
extern const void *stage_tile_sets_data;
#define stage_tile_sets ((const uint32_t *)stage_tile_sets_data)
extern const void *scroll_skip_value_lists_data;
#define scroll_skip_value_lists ((const uint32_t *)scroll_skip_value_lists_data)
extern const void *scroll_skip_last_points_data;
#define scroll_skip_last_points ((const uint16_t *)scroll_skip_last_points_data)
extern const void *stage_palette_sets_data;
#define stage_palette_sets ((const uint32_t *)stage_palette_sets_data)
#define stage_tile_bank_bits_ADDRESS 0x01B1C0u
extern const void *stage_tile_bank_bits_data;
#define stage_tile_bank_bits (*(const uint8_t *)stage_tile_bank_bits_data)
#define stage_layer_priorities_ADDRESS 0x01B231u
extern const void *stage_layer_priorities_data;
#define stage_layer_priorities (*(const uint8_t *)stage_layer_priorities_data)
extern const void *stage_layer_disables_data;
#define stage_layer_disables ((const uint8_t *)stage_layer_disables_data)
extern const void *stage_rowscroll_settings_data;
#define stage_rowscroll_settings ((const uint16_t *)stage_rowscroll_settings_data)
extern const void *stage_nbg3_widths_data;
#define stage_nbg3_widths ((const uint8_t *)stage_nbg3_widths_data)
extern const void *stage_nbg3_block_maps_data;
#define stage_nbg3_block_maps ((const uint32_t *)stage_nbg3_block_maps_data)
extern const void *ending_road_frames_data;
#define ending_road_frames ((const uint16_t *)ending_road_frames_data)
#define stage_template_spawns_ADDRESS 0x01F206u
extern const void *stage_template_spawns_data;
#define stage_template_spawns ((const uint16_t *)stage_template_spawns_data)
#define stage_object_templates_ADDRESS 0x01F4D2u
extern const void *stage_object_templates_data;
#define stage_object_templates (*(const uint16_t *)stage_object_templates_data)
extern const void *stage_template_0_sprite_frame_data;
#define stage_template_0_sprite_frame (*(const uint16_t *)stage_template_0_sprite_frame_data)
extern const void *stage_template_0_sprite_palette_data;
#define stage_template_0_sprite_palette (*(const uint16_t *)stage_template_0_sprite_palette_data)
extern const void *stage_template_0_hitbox_size_data;
#define stage_template_0_hitbox_size (*(const uint16_t *)stage_template_0_hitbox_size_data)
extern const void *stage_template_0_animation_speed_data;
#define stage_template_0_animation_speed (*(const uint8_t *)stage_template_0_animation_speed_data)
extern const void *stage_template_0_animation_timer_data;
#define stage_template_0_animation_timer (*(const uint8_t *)stage_template_0_animation_timer_data)
extern const void *stage_template_0_animation_frame_data;
#define stage_template_0_animation_frame (*(const uint8_t *)stage_template_0_animation_frame_data)
extern const void *stage_template_0_kind_data;
#define stage_template_0_kind (*(const uint8_t *)stage_template_0_kind_data)
extern const void *stage_template_0_animation_data;
#define stage_template_0_animation (*(const uint32_t *)stage_template_0_animation_data)
extern const void *stage_template_0_handler_data;
#define stage_template_0_handler (*(const uint32_t *)stage_template_0_handler_data)
extern const void *stage_template_0_offset_x_data;
#define stage_template_0_offset_x (*(const uint8_t *)stage_template_0_offset_x_data)
extern const void *stage_template_0_offset_y_data;
#define stage_template_0_offset_y (*(const uint8_t *)stage_template_0_offset_y_data)
extern const void *stage_template_0_hitbox_height_data;
#define stage_template_0_hitbox_height (*(const uint16_t *)stage_template_0_hitbox_height_data)
#define stage_spawns_by_handler_ADDRESS 0x081224u
extern const void *stage_spawns_by_handler_data;
#define stage_spawns_by_handler ((const uint16_t *)stage_spawns_by_handler_data)
#define spiked_roller_kinds_ADDRESS 0x082066u
extern const void *spiked_roller_kinds_data;
#define spiked_roller_kinds ((const uint16_t *)spiked_roller_kinds_data)
#define spiked_roller_layouts_ADDRESS 0x08219Cu
extern const void *spiked_roller_layouts_data;
#define spiked_roller_layouts (*(const uint8_t *)spiked_roller_layouts_data)
#define spiked_roller_part_frames_ADDRESS 0x0821DCu
extern const void *spiked_roller_part_frames_data;
#define spiked_roller_part_frames (*(const uint8_t *)spiked_roller_part_frames_data)
extern const void *catapult_launch_delays_data;
#define catapult_launch_delays ((const uint16_t *)catapult_launch_delays_data)
extern const void *spiked_roller_frames_data;
#define spiked_roller_frames ((const uint16_t *)spiked_roller_frames_data)
extern const void *spiked_roller_animation_speeds_data;
#define spiked_roller_animation_speeds ((const uint8_t *)spiked_roller_animation_speeds_data)
extern const void *spiked_roller_event_coords_data;
#define spiked_roller_event_coords ((const uint16_t *)spiked_roller_event_coords_data)
#define spiked_roller_events_ADDRESS 0x082306u
extern const void *spiked_roller_events_data;
#define spiked_roller_events ((const uint16_t *)spiked_roller_events_data)
extern const void *roller_wall_fragment_count_data;
#define roller_wall_fragment_count (*(const uint16_t *)roller_wall_fragment_count_data)
extern const void *spiked_roller_rumble_delays_data;
#define spiked_roller_rumble_delays ((const uint8_t *)spiked_roller_rumble_delays_data)
#define fireball_emitter_lists_ADDRESS 0x083185u
extern const void *fireball_emitter_lists_data;
#define fireball_emitter_lists ((const uint16_t *)fireball_emitter_lists_data)
#define fireball_types_ADDRESS 0x0832B9u
extern const void *fireball_types_data;
#define fireball_types (*(const uint16_t *)fireball_types_data)
#define door_fragments_ADDRESS 0x08334Fu
extern const void *door_fragments_data;
#define door_fragments (*(const uint16_t *)door_fragments_data)
#define object_steps_ADDRESS 0x08340Du
extern const void *object_steps_data;
#define object_steps ((const uint16_t *)object_steps_data)
extern const void *floor_sign_sprites_data;
#define floor_sign_sprites ((const uint16_t *)floor_sign_sprites_data)
extern const void *bubble_heights_data;
#define bubble_heights ((const uint16_t *)bubble_heights_data)
extern const void *pacer_end_positions_data;
#define pacer_end_positions ((const uint16_t *)pacer_end_positions_data)
#define spawns_with_next_handler_ADDRESS 0x08530Du
extern const void *spawns_with_next_handler_data;
#define spawns_with_next_handler (*(const uint16_t *)spawns_with_next_handler_data)
extern const void *fire_vent_blast_palettes_data;
#define fire_vent_blast_palettes ((const uint16_t *)fire_vent_blast_palettes_data)
#define scenery_sprite_kinds_ADDRESS 0x085D1Fu
extern const void *scenery_sprite_kinds_data;
#define scenery_sprite_kinds ((const uint16_t *)scenery_sprite_kinds_data)
#define eggman_speech_scripts_ADDRESS 0x085DE3u
extern const void *eggman_speech_scripts_data;
#define eggman_speech_scripts ((const uint16_t *)eggman_speech_scripts_data)
extern const void *ram_target_debris_count_data;
#define ram_target_debris_count (*(const uint16_t *)ram_target_debris_count_data)
#define group_leader_hold_records_ADDRESS 0x085F4Du
extern const void *group_leader_hold_records_data;
#define group_leader_hold_records ((const uint16_t *)group_leader_hold_records_data)
extern const void *burning_boulder_roll_rates_data;
#define burning_boulder_roll_rates ((const uint8_t *)burning_boulder_roll_rates_data)
#define scene_carrier_records_ADDRESS 0x087BD9u
extern const void *scene_carrier_records_data;
#define scene_carrier_records ((const uint16_t *)scene_carrier_records_data)
extern const void *fire_trench_flame_heights_data;
#define fire_trench_flame_heights ((const uint16_t *)fire_trench_flame_heights_data)
extern const void *ember_emitter_end_positions_data;
#define ember_emitter_end_positions ((const uint16_t *)ember_emitter_end_positions_data)
extern const void *lava_steam_puff_count_data;
#define lava_steam_puff_count (*(const uint16_t *)lava_steam_puff_count_data)
#define icicle_dropper_records_ADDRESS 0x088F35u
extern const void *icicle_dropper_records_data;
#define icicle_dropper_records ((const uint16_t *)icicle_dropper_records_data)
extern const void *ice_floor_floors_data;
#define ice_floor_floors ((const uint32_t *)ice_floor_floors_data)
extern const void *sand_stream_frames_data;
#define sand_stream_frames ((const uint16_t *)sand_stream_frames_data)
extern const void *tornado_column_top_frames_data;
#define tornado_column_top_frames ((const uint16_t *)tornado_column_top_frames_data)
#define tornado_records_ADDRESS 0x08A6C0u
extern const void *tornado_records_data;
#define tornado_records ((const uint16_t *)tornado_records_data)
#define fire_front_paths_ADDRESS 0x08BDA1u
extern const void *fire_front_paths_data;
#define fire_front_paths ((const uint16_t *)fire_front_paths_data)
#define biting_head_paths_ADDRESS 0x08BE25u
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
#define rising_saw_paths_ADDRESS 0x08C001u
extern const void *rising_saw_paths_data;
#define rising_saw_paths ((const uint16_t *)rising_saw_paths_data)
#define grate_step_debris_ADDRESS 0x08C0E9u
extern const void *grate_step_debris_data;
#define grate_step_debris (*(const uint16_t *)grate_step_debris_data)
#define geyser_row_patterns_ADDRESS 0x08D862u
extern const void *geyser_row_patterns_data;
#define geyser_row_patterns ((const uint16_t *)geyser_row_patterns_data)
#define geyser_fronts_ADDRESS 0x08D89Au
extern const void *geyser_fronts_data;
#define geyser_fronts ((const uint16_t *)geyser_fronts_data)
#define river_raft_spawners_ADDRESS 0x08D9AAu
extern const void *river_raft_spawners_data;
#define river_raft_spawners ((const uint16_t *)river_raft_spawners_data)
extern const void *river_raft_fall_palettes_data;
#define river_raft_fall_palettes ((const uint16_t *)river_raft_fall_palettes_data)
extern const void *player_block_offsets_data;
#define player_block_offsets ((const uint32_t *)player_block_offsets_data)
extern const void *distance_to_player_offsets_data;
#define distance_to_player_offsets ((const uint16_t *)distance_to_player_offsets_data)
extern const void *direction_to_player_offsets_data;
#define direction_to_player_offsets ((const uint16_t *)direction_to_player_offsets_data)
extern const void *explosion_frames_data;
#define explosion_frames ((const uint16_t *)explosion_frames_data)
extern const void *debris_frames_data;
#define debris_frames ((const uint16_t *)debris_frames_data)
extern const void *text_frames_data;
#define text_frames ((const uint16_t *)text_frames_data)
extern const void *ranking_initial_fields_data;
#define ranking_initial_fields ((const uint16_t *)ranking_initial_fields_data)
extern const void *ranking_letter_sprites_data;
#define ranking_letter_sprites ((const uint16_t *)ranking_letter_sprites_data)
extern const void *ranking_entry_x_data;
#define ranking_entry_x ((const uint16_t *)ranking_entry_x_data)
extern const void *ranking_entry_trackballs_data;
#define ranking_entry_trackballs ((const uint32_t *)ranking_entry_trackballs_data)
extern const void *ranking_entry_buttons_data;
#define ranking_entry_buttons ((const uint8_t *)ranking_entry_buttons_data)
extern const void *ranking_entry_blocks_data;
#define ranking_entry_blocks ((const uint32_t *)ranking_entry_blocks_data)
#define default_ranking_ADDRESS 0x08F1B5u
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
extern const void *chooser_trackball_offsets_data;
#define chooser_trackball_offsets ((const uint16_t *)chooser_trackball_offsets_data)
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
extern const void *join_chooser_blocks_data;
#define join_chooser_blocks ((const uint32_t *)join_chooser_blocks_data)
#define wall_spawns_ADDRESS 0x0903A2u
extern const void *wall_spawns_data;
#define wall_spawns ((const uint16_t *)wall_spawns_data)
extern const void *wall_kind_second_sprites_data;
#define wall_kind_second_sprites ((const int16_t *)wall_kind_second_sprites_data)
#define object_group_spawns_ADDRESS 0x0920F9u
extern const void *object_group_spawns_data;
#define object_group_spawns ((const uint16_t *)object_group_spawns_data)
#define stage_record_spawns_ADDRESS 0x093EC9u
extern const void *stage_record_spawns_data;
#define stage_record_spawns ((const uint16_t *)stage_record_spawns_data)
#define stage_object_records_2_ADDRESS 0x093F59u
extern const void *stage_object_records_2_data;
#define stage_object_records_2 (*(const uint16_t *)stage_object_records_2_data)
extern const void *rope_plank_frame_data;
#define rope_plank_frame (*(const uint16_t *)rope_plank_frame_data)
extern const void *rope_plank_palette_data;
#define rope_plank_palette (*(const uint16_t *)rope_plank_palette_data)
extern const void *rope_plank_animation_data;
#define rope_plank_animation (*(const uint32_t *)rope_plank_animation_data)
extern const void *rope_plank_animation_2_data;
#define rope_plank_animation_2 (*(const uint32_t *)rope_plank_animation_2_data)
#define rope_plank_hitbox_size_ADDRESS 0x093F6Bu
extern const void *rope_plank_hitbox_size_data;
#define rope_plank_hitbox_size (*(const uint16_t *)rope_plank_hitbox_size_data)
#define rope_bridge_rope_offsets_ADDRESS 0x094001u
extern const void *rope_bridge_rope_offsets_data;
#define rope_bridge_rope_offsets (*(const int16_t *)rope_bridge_rope_offsets_data)
extern const void *rope_bridge_rope_1_dy_data;
#define rope_bridge_rope_1_dy (*(const int16_t *)rope_bridge_rope_1_dy_data)
extern const void *rope_bridge_rope_2_dx_data;
#define rope_bridge_rope_2_dx (*(const int16_t *)rope_bridge_rope_2_dx_data)
extern const void *rope_bridge_rope_2_dy_data;
#define rope_bridge_rope_2_dy (*(const int16_t *)rope_bridge_rope_2_dy_data)
#define wide_rope_bridge_rope_offsets_ADDRESS 0x094009u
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
extern const void *window_wipe_default_left_data;
#define window_wipe_default_left (*(const uint16_t *)window_wipe_default_left_data)
extern const void *window_wipe_default_top_data;
#define window_wipe_default_top (*(const uint16_t *)window_wipe_default_top_data)
extern const void *map_number_badge_sprites_data;
#define map_number_badge_sprites ((const uint16_t *)map_number_badge_sprites_data)
extern const void *stage_map_markers_data;
#define stage_map_markers ((const uint8_t *)stage_map_markers_data)
extern const void *stage_map_trails_data;
#define stage_map_trails ((const uint32_t *)stage_map_trails_data)
#define map_eggman_gesture_frames_ADDRESS 0x096D78u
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
#define video_register_defaults_ADDRESS 0x09A676u
extern const void *video_register_defaults_data;
#define video_register_defaults (*(const uint16_t *)video_register_defaults_data)
extern const void *attract_sound_mask_data;
#define attract_sound_mask ((const uint32_t *)attract_sound_mask_data)
#define eeprom_defaults_ADDRESS 0x09C580u
extern const void *eeprom_defaults_data;
#define eeprom_defaults (*(const uint8_t *)eeprom_defaults_data)
extern const void *ram_test_patterns_data;
#define ram_test_patterns ((const uint32_t *)ram_test_patterns_data)
extern const void *rom_checksums_data;
#define rom_checksums (*(const uint16_t *)rom_checksums_data)
extern const void *rom_checksum_ic8_data;
#define rom_checksum_ic8 (*(const uint16_t *)rom_checksum_ic8_data)
#define common_start_prompt_texts_ADDRESS 0x09FEDEu
extern const void *common_start_prompt_texts_data;
#define common_start_prompt_texts (*(const uint16_t *)common_start_prompt_texts_data)
#define start_prompt_texts_ADDRESS 0x09FEE6u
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
#define sine_table_ADDRESS 0x101632u
extern const void *sine_table_data;
#define sine_table ((const int16_t *)sine_table_data)
extern const void *cosine_table_data;
#define cosine_table ((const int16_t *)cosine_table_data)
extern const void *sine_of_300_data;
#define sine_of_300 (*(const int16_t *)sine_of_300_data)
extern const void *cosine_of_300_data;
#define cosine_of_300 (*(const int16_t *)cosine_of_300_data)
#define angle_ratios_ADDRESS 0x102034u
extern const void *angle_ratios_data;
#define angle_ratios (*(const uint8_t *)angle_ratios_data)
extern const void *fraction_slash_top_rows_data;
#define fraction_slash_top_rows (*(const uint32_t *)fraction_slash_top_rows_data)
extern const void *fraction_slash_bottom_rows_data;
#define fraction_slash_bottom_rows (*(const uint32_t *)fraction_slash_bottom_rows_data)
#define stage_floor_blocks_ADDRESS 0x10B6CCu
extern const void *stage_floor_blocks_data;
#define stage_floor_blocks ((const uint16_t *)stage_floor_blocks_data)
extern const void *floor_slope_factors_data;
#define floor_slope_factors ((const uint32_t *)floor_slope_factors_data)
extern const void *floor_slope_direction_tables_data;
#define floor_slope_direction_tables ((const uint16_t *)floor_slope_direction_tables_data)
extern const void *floor_attribute_slopes_data;
#define floor_attribute_slopes ((const int16_t *)floor_attribute_slopes_data)
extern const void *floor_attribute_wall_heights_data;
#define floor_attribute_wall_heights ((const uint16_t *)floor_attribute_wall_heights_data)
#define stage_floor_block_bounds_ADDRESS 0x10E29Cu
extern const void *stage_floor_block_bounds_data;
#define stage_floor_block_bounds ((const uint16_t *)stage_floor_block_bounds_data)
#define sonic_bounce_records_ADDRESS 0x1139E8u
extern const void *sonic_bounce_records_data;
#define sonic_bounce_records ((const uint16_t *)sonic_bounce_records_data)
#define ray_bounce_records_ADDRESS 0x113A28u
extern const void *ray_bounce_records_data;
#define ray_bounce_records (*(const uint16_t *)ray_bounce_records_data)
#define mighty_bounce_records_ADDRESS 0x113A68u
extern const void *mighty_bounce_records_data;
#define mighty_bounce_records (*(const uint16_t *)mighty_bounce_records_data)
#define sonic_stuck_struggle_animations_ADDRESS 0x113C3Au
extern const void *sonic_stuck_struggle_animations_data;
#define sonic_stuck_struggle_animations (*(const uint32_t *)sonic_stuck_struggle_animations_data)
#define ray_stuck_struggle_animations_ADDRESS 0x113C5Eu
extern const void *ray_stuck_struggle_animations_data;
#define ray_stuck_struggle_animations (*(const uint32_t *)ray_stuck_struggle_animations_data)
#define mighty_stuck_struggle_animations_ADDRESS 0x113C82u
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
extern const void *floor_1_facing_bases_data;
#define floor_1_facing_bases ((const uint8_t *)floor_1_facing_bases_data)
#define fall_sprite_priorities_ADDRESS 0x113F7Fu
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
#define opening_scene_player_positions_ADDRESS 0x11402Eu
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
#define stage_goals_ADDRESS 0x11419Au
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
#define stage_restart_points_ADDRESS 0x114B84u
extern const void *stage_restart_points_data;
#define stage_restart_points ((const uint16_t *)stage_restart_points_data)
#define player_path_offsets_ADDRESS 0x115528u
extern const void *player_path_offsets_data;
#define player_path_offsets ((const uint16_t *)player_path_offsets_data)
#define sound_commands_ADDRESS 0x115A32u
extern const void *sound_commands_data;
#define sound_commands (*(const uint16_t *)sound_commands_data)
#define bookkeeping_defaults_ADDRESS 0x115B60u
extern const void *bookkeeping_defaults_data;
#define bookkeeping_defaults (*(const uint16_t *)bookkeeping_defaults_data)
extern const void *starting_health_by_vitality_data;
#define starting_health_by_vitality ((const uint8_t *)starting_health_by_vitality_data)
#define test_menu_cursor_positions_ADDRESS 0x115BA3u
extern const void *test_menu_cursor_positions_data;
#define test_menu_cursor_positions (*(const uint8_t *)test_menu_cursor_positions_data)
#define game_assignments_cursor_positions_ADDRESS 0x115BBBu
extern const void *game_assignments_cursor_positions_data;
#define game_assignments_cursor_positions (*(const uint8_t *)game_assignments_cursor_positions_data)
#define coin_assignments_cursor_positions_ADDRESS 0x115BCCu
extern const void *coin_assignments_cursor_positions_data;
#define coin_assignments_cursor_positions (*(const uint8_t *)coin_assignments_cursor_positions_data)
#define coin_manual_cursor_positions_ADDRESS 0x115BD7u
extern const void *coin_manual_cursor_positions_data;
#define coin_manual_cursor_positions (*(const uint8_t *)coin_manual_cursor_positions_data)
#define bookkeeping_cursor_positions_ADDRESS 0x115BE2u
extern const void *bookkeeping_cursor_positions_data;
#define bookkeeping_cursor_positions (*(const uint8_t *)bookkeeping_cursor_positions_data)
#define backup_clear_cursor_positions_ADDRESS 0x115BE3u
extern const void *backup_clear_cursor_positions_data;
#define backup_clear_cursor_positions (*(const uint8_t *)backup_clear_cursor_positions_data)
#define test_cursor_arrow_ADDRESS 0x115CEBu
extern const void *test_cursor_arrow_data;
#define test_cursor_arrow (*(const uint8_t *)test_cursor_arrow_data)
#define test_cursor_space_ADDRESS 0x115CEDu
extern const void *test_cursor_space_data;
#define test_cursor_space (*(const uint8_t *)test_cursor_space_data)
#define crt_test_border_lines_ADDRESS 0x115D53u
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
#define chute_1_credit_cell_positions_ADDRESS 0x116F2Du
extern const void *chute_1_credit_cell_positions_data;
#define chute_1_credit_cell_positions (*(const uint8_t *)chute_1_credit_cell_positions_data)
#define chute_2_credit_cell_positions_ADDRESS 0x116F3Fu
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
#define input_test_on_texts_3p_ADDRESS 0x117091u
extern const void *input_test_on_texts_3p_data;
#define input_test_on_texts_3p (*(const uint32_t *)input_test_on_texts_3p_data)
#define input_test_on_texts_2p_ADDRESS 0x117099u
extern const void *input_test_on_texts_2p_data;
#define input_test_on_texts_2p (*(const uint32_t *)input_test_on_texts_2p_data)
#define input_test_on_texts_no_start_3p_ADDRESS 0x1170B9u
extern const void *input_test_on_texts_no_start_3p_data;
#define input_test_on_texts_no_start_3p (*(const uint32_t *)input_test_on_texts_no_start_3p_data)
#define input_test_on_texts_no_start_2p_ADDRESS 0x1170BDu
extern const void *input_test_on_texts_no_start_2p_data;
#define input_test_on_texts_no_start_2p (*(const uint32_t *)input_test_on_texts_no_start_2p_data)
#define input_test_off_texts_3p_ADDRESS 0x1170D5u
extern const void *input_test_off_texts_3p_data;
#define input_test_off_texts_3p (*(const uint32_t *)input_test_off_texts_3p_data)
#define input_test_off_texts_2p_ADDRESS 0x1170DDu
extern const void *input_test_off_texts_2p_data;
#define input_test_off_texts_2p (*(const uint32_t *)input_test_off_texts_2p_data)
#define input_test_off_texts_no_start_3p_ADDRESS 0x1170FDu
extern const void *input_test_off_texts_no_start_3p_data;
#define input_test_off_texts_no_start_3p (*(const uint32_t *)input_test_off_texts_no_start_3p_data)
#define input_test_off_texts_no_start_2p_ADDRESS 0x117101u
extern const void *input_test_off_texts_no_start_2p_data;
#define input_test_off_texts_no_start_2p (*(const uint32_t *)input_test_off_texts_no_start_2p_data)
#define input_test_cursor_top_limits_ADDRESS 0x1171FDu
extern const void *input_test_cursor_top_limits_data;
#define input_test_cursor_top_limits (*(const int16_t *)input_test_cursor_top_limits_data)
#define input_test_cursor_bottom_limits_ADDRESS 0x117205u
extern const void *input_test_cursor_bottom_limits_data;
#define input_test_cursor_bottom_limits (*(const int16_t *)input_test_cursor_bottom_limits_data)
#define memory_test_good_offsets_ADDRESS 0x11775Au
extern const void *memory_test_good_offsets_data;
#define memory_test_good_offsets (*(const uint16_t *)memory_test_good_offsets_data)
#define memory_test_bad_offsets_ADDRESS 0x117780u
extern const void *memory_test_bad_offsets_data;
#define memory_test_bad_offsets (*(const uint16_t *)memory_test_bad_offsets_data)
extern const void *small_large_texts_data;
#define small_large_texts ((const uint32_t *)small_large_texts_data)

/* the board's registers (read and written through the bus) */
#define memory_test_video_word 0x30CA50u
#define video_control 0x31FF00u
#define sound_command 0x700700u
#define sound_command_group 0x700701u
#define bookkeeping_checksum 0x701F00u
#define bookkeeping_coin_credits 0x701F02u
#define bookkeeping_service_credits 0x701F04u
#define bookkeeping_coin_chute_1 0x701F06u
#define bookkeeping_coin_chute_2 0x701F08u
#define bookkeeping_coin_chute_3 0x701F0Au
#define bookkeeping_games 0x701F0Cu
#define bookkeeping_longest_game 0x701F0Eu
#define bookkeeping_power_on_time 0x701F12u
#define bookkeeping_power_on_time_high 0x701F16u
#define bookkeeping_play_time 0x701F18u
#define bookkeeping_play_time_high 0x701F1Cu
#define bookkeeping_player_time 0x701F1Eu
#define bookkeeping_player_time_high 0x701F22u
#define bookkeeping_shortest_game 0x701F24u
#define bookkeeping_rom_stamp 0x701F28u
#define saved_credits 0x701F2Eu
#define bookkeeping_backup 0x701F42u
#define bookkeeping_backup_power_on_time 0x701F52u
#define bookkeeping_backup_power_on_time_high 0x701F56u
#define bookkeeping_backup_rom_stamp 0x701F68u
#define saved_credits_backup 0x701F6Eu
#define saved_ranking 0x701F82u
#define ranking_checksum 0x701FFAu
#define moving_seat_dip 0x701FFEu
#define sound_cpu_hold 0x701FFFu
#define io_port_c 0xC00004u
#define io_port_d 0xC00006u
#define io_port_f 0xC0000Au
#define io_port_g 0xC0000Cu
#define io_direction 0xC0001Eu
#define cabinet_events 0xC00074u
#define irq_vectors 0xD00000u
#define irq_mask 0xD00006u

/* data in the program ROM symbols.txt labels */
#define player_objects_ADDRESS 0x002405u
#define player_objects_alt_ADDRESS 0x00241Fu
#define bridge_sag_curve_ADDRESS 0x002471u
#define stage_select_mode_text_ADDRESS 0x00255Au
#define stage_number_text_ADDRESS 0x00256Du
#define continue_text_ADDRESS 0x0025C2u
#define game_over_string_ADDRESS 0x0025D0u
#define you_failed_string_ADDRESS 0x0025FAu
#define cleared_banner_animation_ADDRESS 0x0026F9u
#define banner_letter_animation_ADDRESS 0x00279Du
#define banner_sparkle_animation_ADDRESS 0x0027BDu
#define player_effect_animation_ADDRESS 0x009BF7u
#define floor_8_idle_animation_sonic_ADDRESS 0x009C05u
#define floor_8_escape_animation_sonic_ADDRESS 0x009C13u
#define floor_8_idle_animation_ray_ADDRESS 0x009C1Du
#define floor_8_escape_animation_ray_ADDRESS 0x009C2Bu
#define floor_8_idle_animation_mighty_ADDRESS 0x009C35u
#define floor_8_escape_animation_mighty_ADDRESS 0x009C43u
#define flail_animation_sonic_ADDRESS 0x009C4Du
#define flail_animation_ray_ADDRESS 0x009C6Fu
#define flail_animation_mighty_ADDRESS 0x009C91u
#define object_climb_animation_sonic_ADDRESS 0x009CB3u
#define object_climb_animation_ray_2_ADDRESS 0x009CC1u
#define object_climb_animation_ray_ADDRESS 0x009CCFu
#define object_climb_animation_mighty_ADDRESS 0x009CDDu
#define hud_mighty_name_text_ADDRESS 0x00CD2Fu
#define hud_gauge_ring_palettes_ADDRESS 0x00CD37u
#define hud_gauge_hit_palettes_ADDRESS 0x00CD4Du
#define hud_gauge_low_health_palettes_ADDRESS 0x00CD55u
#define hud_portrait_hurt_palettes_sonic_ADDRESS 0x00CD63u
#define hud_portrait_hurt_palettes_ray_ADDRESS 0x00CD6Bu
#define hud_portrait_hurt_palettes_mighty_ADDRESS 0x00CD73u
#define hud_portrait_low_health_palettes_sonic_ADDRESS 0x00CD7Bu
#define hud_portrait_low_health_palettes_ray_ADDRESS 0x00CD89u
#define hud_portrait_low_health_palettes_mighty_ADDRESS 0x00CD97u
#define hud_no_continue_text_ADDRESS 0x00CDA5u
#define climb_zone_effect_animation_ADDRESS 0x00E459u
#define intro_marker_animation_ADDRESS 0x00E46Du
#define scroll_skip_panel_text_ADDRESS 0x01ABBAu
#define scroll_skip_blank_text_ADDRESS 0x01AC54u
#define nbg0_picture_palette_ADDRESS 0x01B154u
#define nbg3_quadrant_grid_ADDRESS 0x01BCBCu
#define timed_spawns_2_ADDRESS 0x01C49Cu
#define ending_tower_frames_ADDRESS 0x01C4F8u
#define ending_dust_cloud_frames_ADDRESS 0x01C636u
#define ending_music_cues_ADDRESS 0x01C9CAu
#define credits_team_logo_parts_ADDRESS 0x01CC3Du
#define credits_director_parts_ADDRESS 0x01CD01u
#define credits_program_parts_ADDRESS 0x01CDEFu
#define credits_design_parts_ADDRESS 0x01CEFEu
#define credits_sound_parts_ADDRESS 0x01D004u
#define credits_voice_actor_parts_ADDRESS 0x01D113u
#define credits_special_thanks_parts_ADDRESS 0x01D25Du
#define ending_portrait_frames_ADDRESS 0x01D2E4u
#define ending_name_plate_frames_ADDRESS 0x01D2F4u
#define ending_portrait_palettes_ADDRESS 0x01D308u
#define ending_portrait_backdrop_palettes_ADDRESS 0x01D318u
#define timed_spawns_3_ADDRESS 0x01D372u
#define ending_eggman_turn_frames_ADDRESS 0x01D957u
#define ending_sonic_run_frames_ADDRESS 0x01E006u
#define ending_ray_run_frames_ADDRESS 0x01E020u
#define ending_mighty_run_frames_ADDRESS 0x01E03Au
#define ending_sonic_body_frames_ADDRESS 0x01E054u
#define ending_sonic_leg_frames_ADDRESS 0x01E058u
#define ending_ray_body_frames_ADDRESS 0x01E060u
#define ending_ray_leg_frames_ADDRESS 0x01E064u
#define ending_mighty_body_frames_ADDRESS 0x01E06Cu
#define ending_mighty_leg_frames_ADDRESS 0x01E070u
#define ending_debris_1_path_ADDRESS 0x01E078u
#define ending_debris_2_path_ADDRESS 0x01E10Eu
#define ending_debris_3_path_ADDRESS 0x01E194u
#define ending_tower_blast_frames_ADDRESS 0x01E22Au
#define ending_horizon_blast_frames_ADDRESS 0x01E254u
#define ending_big_explosion_frames_ADDRESS 0x01E282u
#define ending_big_explosion_frames_2_ADDRESS 0x01E300u
#define ring_animation_ADDRESS 0x01F56Eu
#define ring_glint_animation_ADDRESS 0x01F5ACu
#define ring_sparkle_animation_ADDRESS 0x01F5CEu
#define object_pair_templates_ADDRESS 0x082250u
#define spiked_roller_animation_ADDRESS 0x0822D0u
#define flame_animation_ADDRESS 0x083119u
#define fireball_animation_ADDRESS 0x083123u
#define blank_fireball_animation_ADDRESS 0x083329u
#define boulder_animation_ADDRESS 0x083335u
#define object_kinds_ADDRESS 0x084FB5u
#define sign_palette_lists_ADDRESS 0x08514Du
#define cage_bar_animation_ADDRESS 0x085171u
#define bubble_animation_ADDRESS 0x085179u
#define opening_ground_animation_ADDRESS 0x0851A3u
#define opening_machine_landed_animation_ADDRESS 0x0851AFu
#define opening_machine_fly_away_animation_ADDRESS 0x0851F9u
#define opening_machine_leap_animation_ADDRESS 0x085243u
#define how_to_play_button_hand_animation_ADDRESS 0x08526Du
#define how_to_play_button_hand_parts_ADDRESS 0x085277u
#define how_to_play_trackball_animation_ADDRESS 0x0852ADu
#define how_to_play_button_presses_ADDRESS 0x0852B7u
#define machine_animation_ADDRESS 0x0852D1u
#define machine_flame_animation_ADDRESS 0x0852DFu
#define machine_fire_script_ADDRESS 0x0852E9u
#define fire_vent_list_ADDRESS 0x085C33u
#define fire_vent_blast_animation_ADDRESS 0x085CB5u
#define fire_vent_glow_palettes_ADDRESS 0x085CDFu
#define ram_target_part_list_2_ADDRESS 0x085E53u
#define ram_target_part_list_3_ADDRESS 0x085E65u
#define scenery_sprite_palettes_ADDRESS 0x085E7Fu
#define ram_target_damage_script_ADDRESS 0x085E8Du
#define ram_target_animation_ADDRESS 0x085E9Fu
#define ram_target_debris_animations_ADDRESS 0x085F05u
#define collapsing_bridge_plank_animation_ADDRESS 0x087A91u
#define burning_boulder_flame_layout_ADDRESS 0x087AA3u
#define burning_boulder_flame_animations_ADDRESS 0x087ABBu
#define burning_boulder_roll_animation_ADDRESS 0x087B03u
#define falling_ember_speeds_ADDRESS 0x087B11u
#define falling_ember_animation_ADDRESS 0x087B21u
#define falling_ember_slope_burst_animation_ADDRESS 0x087B35u
#define falling_ember_burst_animation_ADDRESS 0x087B4Bu
#define burning_boulder_records_ADDRESS 0x087B61u
#define seesaw_parts_ADDRESS 0x087BABu
#define seesaw_animation_ADDRESS 0x087BC5u
#define fire_wall_parts_ADDRESS 0x087C31u
#define fire_trench_flame_animation_ADDRESS 0x087C89u
#define bridge_fire_script_ADDRESS 0x087CD9u
#define lava_flow_animation_ADDRESS 0x087D05u
#define lava_flow_parts_ADDRESS 0x087D0Fu
#define lava_flow_script_ADDRESS 0x087D21u
#define lava_steam_animation_ADDRESS 0x087D41u
#define lava_steam_puff_offsets_ADDRESS 0x087D51u
#define lava_flame_animation_ADDRESS 0x087D61u
#define lava_flame_animation_2_ADDRESS 0x087D6Fu
#define fire_wall_animation_ADDRESS 0x087D7Du
#define icicle_dropper_scripts_ADDRESS 0x088FC1u
#define icicle_crack_animation_ADDRESS 0x0890C1u
#define sand_face_animation_ADDRESS 0x08A5FCu
#define sand_face_fall_animation_ADDRESS 0x08A606u
#define sand_face_parts_ADDRESS 0x08A61Au
#define sand_stream_parts_ADDRESS 0x08A62Cu
#define sinkhole_animation_ADDRESS 0x08A65Eu
#define rimmed_sinkhole_animation_ADDRESS 0x08A666u
#define sinkhole_growth_records_ADDRESS 0x08A66Eu
#define quicksand_palettes_ADDRESS 0x08A686u
#define tornado_column_animation_ADDRESS 0x08A6A4u
#define tornado_kind_0_end_record_ADDRESS 0x08A72Eu
#define tornado_hazard_lists_ADDRESS 0x08A79Eu
#define quicksand_parts_ADDRESS 0x08A7BAu
#define quicksand_animation_ADDRESS 0x08A7DCu
#define tornado_whirlwind_lists_ADDRESS 0x08A7E4u
#define biting_head_bite_step_records_ADDRESS 0x08BE6Bu
#define biting_head_parts_ADDRESS 0x08BE83u
#define biting_head_clip_entry_ADDRESS 0x08BEC1u
#define brick_animations_ADDRESS 0x08BED5u
#define brick_wall_brick_records_ADDRESS 0x08BF03u
#define brick_wall_dust_records_ADDRESS 0x08BFADu
#define brick_dust_animation_ADDRESS 0x08BFD5u
#define saw_blade_animation_ADDRESS 0x08BFE9u
#define saw_sparks_animation_ADDRESS 0x08BFF3u
#define saw_shaft_animation_ADDRESS 0x08C0CDu
#define grate_step_cut_animation_ADDRESS 0x08C0DDu
#define grate_step_debris_animations_ADDRESS 0x08C11Du
#define geyser_animation_ADDRESS 0x08D81Eu
#define geyser_jet_animation_ADDRESS 0x08D854u
#define geyser_row_delays_ADDRESS 0x08D886u
#define geyser_lists_ADDRESS 0x08D902u
#define waterfall_parts_ADDRESS 0x08D97Eu
#define waterfall_animation_ADDRESS 0x08D998u
#define river_raft_fall_animation_ADDRESS 0x08DAC6u
#define river_raft_foam_animation_ADDRESS 0x08DAD2u
#define geyser_line_scripts_ADDRESS 0x08DB20u
#define geyser_burst_animation_ADDRESS 0x08DB50u
#define geyser_burst_spray_animation_ADDRESS 0x08DB62u
#define propeller_machine_parts_ADDRESS 0x08DB6Cu
#define propeller_machine_animation_ADDRESS 0x08DBC6u
#define propeller_machine_path_ADDRESS 0x08DBD8u
#define barred_gate_animation_ADDRESS 0x08DC10u
#define railing_parts_ADDRESS 0x08DC24u
#define ranking_rank_texts_ADDRESS 0x08EFF8u
#define countdown_second_texts_ADDRESS 0x08F08Eu
#define out_of_rank_text_ADDRESS 0x08F0DBu
#define ranking_row_numbers_ADDRESS 0x08F858u
#define wall_kinds_ADDRESS 0x090A72u
#define wall_editor_far_label_ADDRESS 0x090CBDu
#define wall_editor_near_label_ADDRESS 0x090CD2u
#define falling_grate_animation_ADDRESS 0x0920EDu
#define stage_object_records_ADDRESS 0x093269u
#define lava_rock_parts_ADDRESS 0x0934F9u
#define lava_column_animation_ADDRESS 0x09350Bu
#define lava_column_parts_ADDRESS 0x093515u
#define lava_rock_glow_palettes_ADDRESS 0x093527u
#define group_slot_triggers_ADDRESS 0x093539u
#define ice_platform_piece_parts_2_ADDRESS 0x09356Bu
#define group_leader_data_ADDRESS 0x09357Du
#define stage_00_rock_pieces_ADDRESS 0x0955A2u
#define stage_00_platform_break_animation_ADDRESS 0x095662u
#define stage_00_geyser_animation_ADDRESS 0x09566Au
#define rock_debris_animations_ADDRESS 0x09567Eu
#define stage_00_geyser_speeds_ADDRESS 0x09569Cu
#define falling_rocks_ADDRESS 0x0956AAu
#define message_box_kinds_ADDRESS 0x09571Au
#define event_0f_messages_ADDRESS 0x0957FAu
#define stage_06_lightning_strikes_ADDRESS 0x09582Eu
#define event_1a_scroll_script_ADDRESS 0x09593Eu
#define event_1a_scroll_script_step_1_ADDRESS 0x095944u
#define map_wipe_in_windows_ADDRESS 0x096A4Bu
#define map_wipe_out_windows_ADDRESS 0x096ABDu
#define map_wipe_next_windows_ADDRESS 0x096B2Fu
#define map_stage_positions_ADDRESS 0x096B9Bu
#define map_marker_layouts_ADDRESS 0x096BC7u
#define title_sonic_loop_frames_ADDRESS 0x096E02u
#define timed_spawns_ADDRESS 0x097419u
#define title_smoke_puff_frames_ADDRESS 0x097538u
#define title_sky_cycle_palettes_ADDRESS 0x097F69u
#define sprite_control_init_ADDRESS 0x09A6B2u
#define sprite_list_header_ADDRESS 0x09A6B6u
#define default_settings_ADDRESS 0x09C58Eu
#define vector_table_ADDRESS 0x09F000u
#define two_credits_one_play_text_ADDRESS 0x09FF84u
#define credits_label_text_ADDRESS 0x09FFAEu
#define free_play_text_ADDRESS 0x09FFC0u
#define text_font_ADDRESS 0x102136u
#define ending_eggman_flight_path_ADDRESS 0x103B76u
#define fraction_digit_font_ADDRESS 0x104B76u
#define warning_screen_text_ADDRESS 0x104BD2u
#define default_palette_list_ADDRESS 0x104D60u
#define tile_bank_1_palette_list_ADDRESS 0x1076AEu
#define tile_bank_0_palette_list_ADDRESS 0x1076BCu
#define stage_04_cycle_palettes_ADDRESS 0x107FB0u
#define stage_09_cycle_palettes_ADDRESS 0x1080B0u
#define stage_06_cycle_palettes_0_ADDRESS 0x108290u
#define stage_06_cycle_palettes_1_ADDRESS 0x108350u
#define stage_0a_cycle_palettes_1_ADDRESS 0x108410u
#define stage_0a_cycle_palettes_0_ADDRESS 0x108550u
#define stage_0c_cycle_palettes_ADDRESS 0x108610u
#define stage_0d_0e_cycle_palettes_ADDRESS 0x108710u
#define stage_0f_cycle_palettes_0_ADDRESS 0x108810u
#define stage_0f_cycle_palettes_1_ADDRESS 0x1088D0u
#define stage_10_cycle_palettes_0_ADDRESS 0x108990u
#define stage_10_cycle_palettes_1_ADDRESS 0x108A90u
#define ending_eggman_cycle_palettes_ADDRESS 0x108B90u
#define no_floor_block_ADDRESS 0x10B70Au
#define slope_speed_direction_pairs_ADDRESS 0x10DFCCu
#define sonic_standing_animations_ADDRESS 0x10F6CCu
#define mighty_standing_animations_ADDRESS 0x10F90Cu
#define ray_standing_animations_ADDRESS 0x10FB4Cu
#define sonic_walking_animations_ADDRESS 0x10FD8Cu
#define mighty_walking_animations_ADDRESS 0x1101CCu
#define ray_walking_animations_ADDRESS 0x11060Cu
#define sonic_running_animations_ADDRESS 0x110A4Cu
#define mighty_running_animations_ADDRESS 0x110D0Cu
#define ray_running_animations_ADDRESS 0x110FCCu
#define sonic_running_fast_animations_ADDRESS 0x11128Cu
#define mighty_running_fast_animations_ADDRESS 0x11154Cu
#define ray_running_fast_animations_ADDRESS 0x11180Cu
#define sonic_alternate_run_animations_ADDRESS 0x111ACCu
#define mighty_alternate_run_animations_ADDRESS 0x111D8Cu
#define ray_alternate_run_animations_ADDRESS 0x11204Cu
#define sonic_attack_jump_animations_ADDRESS 0x11230Eu
#define sonic_plain_jump_animations_ADDRESS 0x1123FEu
#define mighty_attack_jump_animations_ADDRESS 0x1124EEu
#define mighty_plain_jump_animations_ADDRESS 0x1125DEu
#define ray_attack_jump_animations_ADDRESS 0x1126CEu
#define ray_plain_jump_animations_ADDRESS 0x1127BEu
#define sonic_near_edge_fall_animation_ADDRESS 0x1128D8u
#define sonic_far_edge_teeter_animation_ADDRESS 0x1128EEu
#define mighty_near_edge_fall_animation_ADDRESS 0x11293Cu
#define ray_near_edge_fall_animation_ADDRESS 0x1129A0u
#define sonic_far_edge_hang_animations_ADDRESS 0x1129E6u
#define sonic_near_edge_hang_animations_ADDRESS 0x112A20u
#define mighty_far_edge_hang_animations_ADDRESS 0x112A5Au
#define mighty_near_edge_hang_animations_ADDRESS 0x112A96u
#define ray_far_edge_hang_animations_ADDRESS 0x112AD2u
#define ray_near_edge_hang_animations_ADDRESS 0x112B1Eu
#define sonic_climb_animation_ADDRESS 0x112B6Au
#define sonic_climb_over_animation_ADDRESS 0x112B84u
#define sonic_climb_sideways_animation_ADDRESS 0x112BAEu
#define mighty_climb_animation_ADDRESS 0x112BBCu
#define mighty_climb_over_animation_ADDRESS 0x112BD6u
#define mighty_climb_sideways_animation_ADDRESS 0x112C00u
#define ray_climb_animation_ADDRESS 0x112C0Eu
#define ray_climb_over_animation_ADDRESS 0x112C28u
#define ray_climb_sideways_animation_ADDRESS 0x112C52u
#define sonic_skid_animations_ADDRESS 0x112C60u
#define mighty_skid_animations_ADDRESS 0x112E60u
#define ray_skid_animations_ADDRESS 0x113060u
#define sonic_hurt_animations_ADDRESS 0x113260u
#define mighty_hurt_animations_ADDRESS 0x1133B0u
#define ray_hurt_animations_ADDRESS 0x113500u
#define sonic_shocked_animations_ADDRESS 0x113650u
#define mighty_shocked_animations_ADDRESS 0x1136F8u
#define ray_shocked_animations_ADDRESS 0x1137A0u
#define attack_power_3_effect_animations_ADDRESS 0x113848u
#define attack_power_4_effect_animations_ADDRESS 0x113918u
#define sonic_drift_animation_ADDRESS 0x113AA8u
#define drift_minus_x_start_animation_ADDRESS 0x113AB2u
#define drift_minus_x_animation_ADDRESS 0x113ABAu
#define drift_plus_x_start_animation_ADDRESS 0x113AC4u
#define drift_plus_x_animation_ADDRESS 0x113ACCu
#define ray_drift_animation_ADDRESS 0x113AD6u
#define mighty_drift_animation_ADDRESS 0x113ADEu
#define sonic_geyser_hop_animation_ADDRESS 0x113AF0u
#define ray_geyser_hop_animation_ADDRESS 0x113AFCu
#define mighty_geyser_hop_animation_ADDRESS 0x113B08u
#define sonic_shrink_away_animation_ADDRESS 0x113B14u
#define ray_shrink_away_animation_ADDRESS 0x113B22u
#define mighty_shrink_away_animation_ADDRESS 0x113B30u
#define sonic_state_1b_animation_ADDRESS 0x113B3Eu
#define ray_state_1b_animation_ADDRESS 0x113B50u
#define mighty_state_1b_animation_ADDRESS 0x113B62u
#define sonic_opening_run_animation_ADDRESS 0x113B74u
#define sonic_opening_voice_animation_ADDRESS 0x113B8Eu
#define ray_opening_run_animation_ADDRESS 0x113BA8u
#define ray_opening_voice_animation_ADDRESS 0x113BC2u
#define mighty_opening_run_animation_ADDRESS 0x113BDCu
#define mighty_opening_voice_animation_ADDRESS 0x113BF6u
#define sonic_stuck_animation_ADDRESS 0x113C10u
#define ray_stuck_animation_ADDRESS 0x113C1Eu
#define mighty_stuck_animation_ADDRESS 0x113C2Cu
#define sonic_stuck_escape_animation_ADDRESS 0x113C58u
#define ray_stuck_escape_animation_ADDRESS 0x113C7Cu
#define mighty_stuck_escape_animation_ADDRESS 0x113CA0u
#define stuck_effect_animation_ADDRESS 0x113CA6u
#define skid_dust_animation_ADDRESS 0x113D13u
#define hud_wait_text_ADDRESS 0x113FDDu
#define hud_message_blank_text_ADDRESS 0x113FF5u
#define attack_text_ADDRESS 0x114064u
#define sinking_shadow_animation_ADDRESS 0x11406Cu
#define sonic_floor_8_ride_animation_ADDRESS 0x1140D4u
#define ray_floor_8_ride_animation_ADDRESS 0x1140DCu
#define mighty_floor_8_ride_animation_ADDRESS 0x1140E4u
#define sonic_floor_8_landing_animation_ADDRESS 0x1140ECu
#define ray_floor_8_landing_animation_ADDRESS 0x1140FEu
#define mighty_floor_8_landing_animation_ADDRESS 0x114110u
#define hud_continue_text_ADDRESS 0x11412Cu
#define hud_game_over_text_ADDRESS 0x114162u
#define hud_ring_count_blank_text_ADDRESS 0x114183u
#define sonic_stun_recover_animation_ADDRESS 0x114244u
#define ray_stun_recover_animation_ADDRESS 0x114262u
#define mighty_stun_recover_animation_ADDRESS 0x114280u
#define ray_stunned_animation_ADDRESS 0x11429Eu
#define blown_away_effect_animation_ADDRESS 0x1142E4u
#define tumble_effect_animation_ADDRESS 0x1142F6u
#define sonic_tumble_animations_ADDRESS 0x11430Eu
#define ray_tumble_animations_ADDRESS 0x1144DEu
#define mighty_tumble_animations_ADDRESS 0x1146AEu
#define sonic_knocked_out_animations_ADDRESS 0x11487Eu
#define ray_knocked_out_animations_ADDRESS 0x1148F6u
#define mighty_knocked_out_animations_ADDRESS 0x11496Eu
#define sonic_seesaw_launch_animation_ADDRESS 0x1149D6u
#define ray_seesaw_launch_animation_ADDRESS 0x1149E2u
#define mighty_seesaw_launch_animation_ADDRESS 0x1149EEu
#define sonic_trapped_animation_ADDRESS 0x1149FAu
#define ray_trapped_animation_ADDRESS 0x114A34u
#define mighty_trapped_animation_ADDRESS 0x114A66u
#define sonic_pit_sinking_animation_ADDRESS 0x114B18u
#define ray_pit_sinking_animation_ADDRESS 0x114B20u
#define mighty_pit_sinking_animation_ADDRESS 0x114B28u
#define pit_sinking_shadow_animation_ADDRESS 0x114B30u
#define test_menu_text_ADDRESS 0x115BE9u
#define individual_mode_text_ADDRESS 0x115CBAu
#define test_menu_output_test_text_ADDRESS 0x115CCAu
#define continue_mode_text_ADDRESS 0x115CDBu
#define sound_test_text_ADDRESS 0x115CEFu
#define crt_test_color_bars_ADDRESS 0x115D3Fu
#define crt_test_1_text_ADDRESS 0x115D73u
#define crt_test_2_text_ADDRESS 0x115DCEu
#define game_assignments_text_ADDRESS 0x115DFFu
#define monitor_flip_normal_text_ADDRESS 0x115F13u
#define monitor_flip_reverse_text_ADDRESS 0x115F21u
#define moving_seat_erase_text_ADDRESS 0x115F46u
#define advertise_sound_off_text_ADDRESS 0x115F74u
#define advertise_sound_on_text_ADDRESS 0x115F7Du
#define start_button_use_text_ADDRESS 0x115F86u
#define start_button_no_use_text_ADDRESS 0x115F95u
#define moving_seat_use_text_ADDRESS 0x115FA3u
#define moving_seat_no_use_text_ADDRESS 0x115FB2u
#define output_test_seat_text_ADDRESS 0x115FC8u
#define output_test_no_use_text_ADDRESS 0x11601Bu
#define output_test_text_ADDRESS 0x116029u
#define output_test_1p_on_text_ADDRESS 0x116064u
#define output_test_1p_off_text_ADDRESS 0x11606Du
#define output_test_2p_on_text_ADDRESS 0x116076u
#define output_test_2p_off_text_ADDRESS 0x11607Fu
#define coin_assignments_common_text_ADDRESS 0x116088u
#define coin_assignments_text_ADDRESS 0x116099u
#define coin_chute_2_label_erase_text_ADDRESS 0x116148u
#define coin_chute_labels_text_ADDRESS 0x11615Bu
#define coin_chute_type_individual_text_ADDRESS 0x11617Fu
#define coin_chute_type_common_text_ADDRESS 0x11619Fu
#define coin_setting_number_manual_text_ADDRESS 0x1161E5u
#define coin_setting_number_erase_text_ADDRESS 0x1161F1u
#define coin_manual_page_common_text_ADDRESS 0x1161FEu
#define coin_manual_page_text_ADDRESS 0x116277u
#define chute_1_coin_text_ADDRESS 0x116386u
#define chute_1_coins_text_ADDRESS 0x116391u
#define chute_2_coin_text_ADDRESS 0x11639Cu
#define chute_2_coins_text_ADDRESS 0x1163A7u
#define coin_credit_rows_erase_text_ADDRESS 0x1163B2u
#define coin_setting_erase_text_ADDRESS 0x116632u
#define coin_setting_text_1_ADDRESS 0x1167C4u
#define coin_setting_text_1_individual_ADDRESS 0x1167D8u
#define coin_setting_text_manual_ADDRESS 0x116E9Fu
#define coin_setting_text_manual_individual_ADDRESS 0x116EB1u
#define input_test_start_erase_text_ADDRESS 0x116F51u
#define input_test_text_3p_ADDRESS 0x116F7Du
#define input_test_text_ADDRESS 0x116FA7u
#define input_test_chute_3_text_ADDRESS 0x117072u
#define input_test_chute_2_text_ADDRESS 0x117078u
#define input_test_coin_1_on_text_ADDRESS 0x1171A9u
#define input_test_coin_1_off_text_ADDRESS 0x1171B2u
#define input_test_coin_2_on_text_ADDRESS 0x1171BBu
#define input_test_coin_2_off_text_ADDRESS 0x1171C4u
#define input_test_coin_3_on_text_ADDRESS 0x1171CDu
#define input_test_coin_3_off_text_ADDRESS 0x1171D6u
#define input_test_trackball_1_good_text_ADDRESS 0x1171DFu
#define input_test_trackball_2_good_text_ADDRESS 0x1171E9u
#define input_test_trackball_3_good_text_ADDRESS 0x1171F3u
#define backup_clear_text_ADDRESS 0x11720Du
#define backup_clear_done_text_ADDRESS 0x117275u
#define backup_clear_completed_text_ADDRESS 0x11727Bu
#define bookkeeping_text_ADDRESS 0x117292u
#define bookkeeping_chute_3_erase_text_ADDRESS 0x1173E8u
#define memory_test_text_ADDRESS 0x1173FBu
#define memory_test_done_text_ADDRESS 0x1174D0u
#define memory_test_error_text_ADDRESS 0x117526u
#define memory_test_dashes_text_ADDRESS 0x117544u
#define memory_test_result_texts_ADDRESS 0x1175DEu
#define eeprom_caution_text_ADDRESS 0x1177A6u
#define attract_demo_1_inputs_ADDRESS 0x117876u
#define attract_demo_2_inputs_ADDRESS 0x118876u
#define stage_03_end_script_1_ADDRESS 0x145A46u
#define stage_03_end_script_3_ADDRESS 0x146161u
#define stage_03_end_script_2_ADDRESS 0x146DD1u
#define stage_0c_nbg3_script_ADDRESS 0x158E53u
#define stage_0d_nbg3_script_ADDRESS 0x15902Bu
#define stage_0e_nbg3_script_ADDRESS 0x1593D4u
#define stage_0f_nbg3_script_ADDRESS 0x15979Cu
#define blank_tile_set_lists_ADDRESS 0x170602u
#define clear_tile_page_00_script_ADDRESS 0x17064Au
#define clear_tile_page_03_script_ADDRESS 0x170692u
#define clear_tile_page_0a_script_ADDRESS 0x1706C2u
#define clear_tile_page_0b_script_ADDRESS 0x1706DAu
#define clear_tile_page_0c_script_ADDRESS 0x1706F2u
#define clear_tile_page_0d_script_ADDRESS 0x17070Au
#define clear_tile_page_0f_script_ADDRESS 0x170722u
#define clear_tile_page_10_script_ADDRESS 0x17073Au
#define clear_tile_page_11_script_ADDRESS 0x170752u
#define clear_tile_page_12_script_ADDRESS 0x17076Au
#define clear_tile_page_05_script_ADDRESS 0x170782u
#define clear_tile_page_06_script_ADDRESS 0x17079Au
#define clear_tile_page_07_script_ADDRESS 0x1707B2u
#define clear_tile_page_08_script_ADDRESS 0x1707CAu
#define stage_00_tower_top_page_1_script_ADDRESS 0x1707E2u
#define stage_00_tower_top_page_3_script_ADDRESS 0x170819u
#define stage_00_tower_top_page_0_script_ADDRESS 0x17098Au
#define stage_00_tower_top_page_2_script_ADDRESS 0x170BC1u
#define stage_00_exit_tower_wall_script_ADDRESS 0x170D3Bu
#define stage_00_exit_beam_script_ADDRESS 0x170E58u
#define stage_00_exit_beam_end_script_ADDRESS 0x170EE5u
#define stage_00_exit_zoom_page_0_script_ADDRESS 0x170F35u
#define stage_00_exit_zoom_page_1_script_ADDRESS 0x171242u
#define stage_00_exit_zoom_page_2_script_ADDRESS 0x1712D4u
#define cloudy_horizon_script_ADDRESS 0x1715D3u
#define stage_06_island_tower_script_ADDRESS 0x171663u
#define stage_06_upper_jaw_script_ADDRESS 0x1716C1u
#define stage_06_lower_jaw_script_ADDRESS 0x17176Eu
#define stage_06_forest_script_ADDRESS 0x171882u
#define stage_00_coast_script_ADDRESS 0x1718B6u
#define stage_00_horizon_script_ADDRESS 0x171BABu
#define blue_sky_script_ADDRESS 0x171BEBu
#define aerial_city_script_ADDRESS 0x171C77u
#define default_nbg3_script_ADDRESS 0x172005u
#define stage_04_nbg3_script_ADDRESS 0x172175u
#define stage_04_nbg3_fill_script_ADDRESS 0x1721B9u
#define map_monitor_script_ADDRESS 0x1721D1u
#define map_eggman_head_script_ADDRESS 0x172339u
#define stage_0a_nbg3_script_ADDRESS 0x172386u
#define stage_10_nbg3_script_ADDRESS 0x17242Au
#define ending_eggman_machine_script_ADDRESS 0x1725B2u
#define ending_stripes_script_ADDRESS 0x172653u
#define sonic_head_pattern_script_ADDRESS 0x17280Au
#define ending_logo_script_ADDRESS 0x1729B2u
#define ending_bars_script_ADDRESS 0x172A84u
#define winners_dont_use_drugs_script_ADDRESS 0x172B46u
#define recycle_it_script_ADDRESS 0x172C25u
#define stage_08_nbg3_script_ADDRESS 0x172CEDu
#define title_sky_script_ADDRESS 0x172D11u
#define title_waving_background_script_ADDRESS 0x172D41u

/* numbers the code uses, by name (symbols.txt constant lines) */
#define FRAMES_PER_SECOND 0x3Cu
#define FRAMES_PER_MINUTE 0xDFBu
#define IC8_BYTES 0x1F000u
#define IC17_BYTES 0x20000u
#define STAGE_05_SWITCHED_TILE_SETS 0x32A03u
#define FRAMES_PER_HOUR 0x346A7u
#define IC9_BYTES 0x3FFFFu
#define IC18_BYTES 0x40000u
#define IC8_START 0x80000u
#define INITIALS_TAK 0xA0013u
#define IC18_START 0x100000u
#define IC9_START 0x100001u
#define INITIALS_SEX 0x170412u
#define INITIALS_XXX 0x171717u
#define INITIALS_X_X 0x172B17u
#define INITIALS_XX_ 0x2B1717u
#define FRAMES_PER_DAY 0x4E9FA0u

/* the game's structures in work RAM */
#pragma pack(push, 1)
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
struct object
{
	union
	{
		uint8_t be_bytes[0xA0];
		uint32_t credit_part_slot;
		uint16_t draw_next;
		struct
		{
			uint8_t be_pad_0[0x2];
			uint16_t sprite_flags;
		};
		struct
		{
			uint8_t be_pad_1[0x4];
			uint32_t part_list;
		};
		struct
		{
			uint8_t be_pad_2[0x4];
			uint16_t sprite_frame;
		};
		struct
		{
			uint8_t be_pad_3[0x6];
			uint16_t sprite_palette;
		};
		struct
		{
			uint8_t be_pad_4[0x8];
			uint16_t sprite_scale;
		};
		struct
		{
			uint8_t be_pad_5[0xA];
			uint16_t sprite_layer;
		};
		struct
		{
			uint8_t be_pad_6[0xC];
			int16_t screen_y;
		};
		struct
		{
			uint8_t be_pad_7[0xE];
			int16_t screen_x;
		};
		struct
		{
			uint8_t be_pad_8[0x10];
			uint16_t hitbox_size_y;
		};
		struct
		{
			uint8_t be_pad_9[0x10];
			int8_t hitbox_centre_y;
		};
		struct
		{
			uint8_t be_pad_19[0x10];
			struct
			{
				union
				{
					uint32_t player_block;
					int8_t turn_direction;
					struct
					{
						uint8_t be_pad_10[0x1];
						uint8_t name_changed;
					};
					struct
					{
						uint8_t be_pad_11[0x7C];
						uint16_t turn_timer;
					};
					struct
					{
						uint8_t be_pad_12[0x7E];
						int16_t step_timer;
					};
					struct
					{
						uint8_t be_pad_13[0x80];
						uint8_t character;
					};
					struct
					{
						uint8_t be_pad_14[0x81];
						uint8_t idle_step;
					};
					struct
					{
						uint8_t be_pad_15[0x84];
						uint16_t left_count;
					};
					struct
					{
						uint8_t be_pad_16[0x84];
						uint8_t left_turns;
					};
					struct
					{
						uint8_t be_pad_17[0x86];
						uint16_t right_count;
					};
					struct
					{
						uint8_t be_pad_18[0x86];
						uint8_t right_turns;
					};
				};
			} character_chooser;
		};
		struct
		{
			uint8_t be_pad_23[0x10];
			struct
			{
				union
				{
					uint32_t player_block;
					int8_t turn_direction;
					struct
					{
						uint8_t be_pad_20[0x7E];
						uint16_t countdown;
					};
					struct
					{
						uint8_t be_pad_21[0x80];
						uint8_t character;
					};
					struct
					{
						uint8_t be_pad_22[0x81];
						uint8_t portrait_changed;
					};
				};
			} join_character_chooser;
		};
		struct
		{
			uint8_t be_pad_37[0x10];
			struct
			{
				union
				{
					uint32_t player_block;
					struct
					{
						uint8_t be_pad_24[0x16];
						uint16_t rank;
					};
					struct
					{
						uint8_t be_pad_25[0x2C];
						uint32_t trackball;
					};
					struct
					{
						uint8_t be_pad_26[0x30];
						uint32_t initials;
					};
					struct
					{
						uint8_t be_pad_27[0x30];
						uint8_t initials_pad;
					};
					struct
					{
						uint8_t be_pad_28[0x31];
						uint8_t third_initial;
					};
					struct
					{
						uint8_t be_pad_29[0x32];
						uint8_t second_initial;
					};
					struct
					{
						uint8_t be_pad_30[0x33];
						uint8_t first_initial;
					};
					struct
					{
						uint8_t be_pad_31[0x34];
						uint8_t stages_reached;
					};
					struct
					{
						uint8_t be_pad_32[0x35];
						uint8_t character;
					};
					struct
					{
						uint8_t be_pad_33[0x36];
						int16_t rings;
					};
					struct
					{
						uint8_t be_pad_34[0x7C];
						uint16_t time_left;
					};
					struct
					{
						uint8_t be_pad_35[0x7E];
						uint16_t out_of_rank_timer;
					};
					struct
					{
						uint8_t be_pad_36[0x81];
						uint8_t button_bit;
					};
				};
			} ranking_entry;
		};
		struct
		{
			uint8_t be_pad_38[0x11];
			int8_t hitbox_centre_x;
		};
		struct
		{
			uint8_t be_pad_40[0x11];
			struct
			{
				union
				{
					uint8_t name_changed;
					struct
					{
						uint8_t be_pad_39[0x7F];
						uint8_t character;
					};
				};
			} draw_character_chooser_labels;
		};
		struct
		{
			uint8_t be_pad_41[0x12];
			uint16_t hitbox_size_x;
		};
		struct
		{
			uint8_t be_pad_42[0x13];
			uint8_t shadow_blink;
		};
		struct
		{
			uint8_t be_pad_43[0x14];
			int16_t anchor_y;
		};
		struct
		{
			uint8_t be_pad_47[0x14];
			struct
			{
				union
				{
					int32_t base_x;
					struct
					{
						uint8_t be_pad_44[0x7A];
						int16_t depth_offset;
					};
					struct
					{
						uint8_t be_pad_45[0x81];
						uint8_t phase_step;
					};
					struct
					{
						uint8_t be_pad_46[0x82];
						uint8_t segment_count;
					};
				};
			} vine_init;
		};
		struct
		{
			uint8_t be_pad_53[0x14];
			struct
			{
				union
				{
					int32_t base_x;
					int16_t base_x_int;
					struct
					{
						uint8_t be_pad_48[0x44];
						uint32_t segment_angle;
					};
					struct
					{
						uint8_t be_pad_49[0x44];
						int16_t segment_angle_int;
					};
					struct
					{
						uint8_t be_pad_50[0x7A];
						int16_t depth_offset;
					};
					struct
					{
						uint8_t be_pad_51[0x7D];
						uint8_t holding;
					};
					struct
					{
						uint8_t be_pad_52[0x80];
						uint8_t curl_scale;
					};
				};
			} vine_swing;
		};
		struct
		{
			uint8_t be_pad_54[0x16];
			int16_t anchor_x;
		};
		struct
		{
			uint8_t be_pad_55[0x18];
			int16_t sprite_height;
		};
		struct
		{
			uint8_t be_pad_56[0x1A];
			int16_t sprite_width;
		};
		struct
		{
			uint8_t be_pad_57[0x1C];
			uint32_t handler;
		};
		struct
		{
			uint8_t be_pad_58[0x1C];
			uint16_t handler_high;
		};
		struct
		{
			uint8_t be_pad_59[0x1E];
			uint16_t handler_low;
		};
		struct
		{
			uint8_t be_pad_60[0x20];
			uint16_t previous;
		};
		struct
		{
			uint8_t be_pad_61[0x22];
			uint16_t next;
		};
		struct
		{
			uint8_t be_pad_62[0x24];
			uint16_t parent;
		};
		struct
		{
			uint8_t be_pad_63[0x24];
			int8_t hud_anim_timer;
		};
		struct
		{
			uint8_t be_pad_67[0x24];
			struct
			{
				union
				{
					int8_t anim_timer;
					struct
					{
						uint8_t be_pad_64[0x1];
						uint8_t anim_delay;
					};
					struct
					{
						uint8_t be_pad_65[0x2];
						uint8_t frame;
					};
					struct
					{
						uint8_t be_pad_66[0x4];
						uint32_t anim;
					};
				};
			} animate_hud;
		};
		struct
		{
			uint8_t be_pad_71[0x24];
			struct
			{
				union
				{
					uint16_t boulder;
					struct
					{
						uint8_t be_pad_68[0x68];
						int16_t pause_timer;
					};
					struct
					{
						uint8_t be_pad_69[0x6A];
						int16_t offset_y;
					};
					struct
					{
						uint8_t be_pad_70[0x6C];
						int16_t offset_x;
					};
				};
			} burning_boulder_flame;
		};
		struct
		{
			uint8_t be_pad_74[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_72[0x6A];
						uint16_t step_timer;
					};
					struct
					{
						uint8_t be_pad_73[0x6D];
						uint8_t step;
					};
				};
			} button_box;
		};
		struct
		{
			uint8_t be_pad_75[0x24];
			struct
			{
				union
				{
					uint16_t parent;
				};
			} chaser_back_zone_check_parent;
		};
		struct
		{
			uint8_t be_pad_82[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_76[0x66];
						uint16_t step_timer;
					};
					struct
					{
						uint8_t be_pad_77[0x6A];
						int16_t frame_timer;
					};
					struct
					{
						uint8_t be_pad_78[0x6C];
						uint8_t moving;
					};
					struct
					{
						uint8_t be_pad_79[0x6D];
						int8_t walk_step;
					};
					struct
					{
						uint8_t be_pad_80[0x72];
						uint8_t on_platform;
					};
					struct
					{
						uint8_t be_pad_81[0x73];
						uint8_t variant;
					};
				};
			} crawler;
		};
		struct
		{
			uint8_t be_pad_89[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_83[0x62];
						int16_t blast_delay;
					};
					struct
					{
						uint8_t be_pad_84[0x65];
						uint8_t burst_state;
					};
					struct
					{
						uint8_t be_pad_85[0x67];
						uint8_t palette_timer;
					};
					struct
					{
						uint8_t be_pad_86[0x68];
						uint8_t palette_delay;
					};
					struct
					{
						uint8_t be_pad_87[0x69];
						uint8_t palette_index;
					};
					struct
					{
						uint8_t be_pad_88[0x6A];
						uint32_t palette_list;
					};
				};
			} fire_vent;
		};
		struct
		{
			uint8_t be_pad_92[0x24];
			struct
			{
				union
				{
					uint32_t arc_angle;
					struct
					{
						uint8_t be_pad_90[0x5A];
						uint8_t state;
					};
					struct
					{
						uint8_t be_pad_91[0x6A];
						int16_t flight_timer;
					};
				};
			} fireball_fly;
		};
		struct
		{
			uint8_t be_pad_95[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_93[0x6A];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_94[0x6C];
						uint16_t erupt_delay;
					};
				};
			} geyser_wait;
		};
		struct
		{
			uint8_t be_pad_104[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_96[0x66];
						int16_t swing_accel;
					};
					struct
					{
						uint8_t be_pad_97[0x68];
						int16_t angle_speed;
					};
					struct
					{
						uint8_t be_pad_98[0x68];
						int8_t angle_speed_int;
					};
					struct
					{
						uint8_t be_pad_99[0x6A];
						uint16_t angle;
					};
					struct
					{
						uint8_t be_pad_100[0x6C];
						uint8_t swing_side;
					};
					struct
					{
						uint8_t be_pad_101[0x70];
						uint16_t end_position;
					};
					struct
					{
						uint8_t be_pad_102[0x72];
						uint8_t drops_players;
					};
					struct
					{
						uint8_t be_pad_103[0x73];
						uint8_t handle_count;
					};
				};
			} handle_rod;
		};
		struct
		{
			uint8_t be_pad_111[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_105[0x66];
						uint16_t rod;
					};
					struct
					{
						uint8_t be_pad_106[0x68];
						int16_t rod_angle_speed;
					};
					struct
					{
						uint8_t be_pad_107[0x6A];
						uint16_t start_angle;
					};
					struct
					{
						uint8_t be_pad_108[0x6C];
						uint16_t index_word;
					};
					struct
					{
						uint8_t be_pad_109[0x6C];
						uint8_t grip;
					};
					struct
					{
						uint8_t be_pad_110[0x6D];
						uint8_t index;
					};
				};
			} handle_rod_handle;
		};
		struct
		{
			uint8_t be_pad_114[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_112[0x66];
						uint16_t blink_timer_word;
					};
					struct
					{
						uint8_t be_pad_113[0x67];
						uint8_t blink_timer;
					};
				};
			} icicle_shadow;
		};
		struct
		{
			uint8_t be_pad_127[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_115[0x4A];
						int16_t erupt_delay;
					};
					struct
					{
						uint8_t be_pad_116[0x4C];
						uint8_t member;
					};
					struct
					{
						uint8_t be_pad_117[0x4D];
						uint8_t state;
					};
					struct
					{
						uint8_t be_pad_118[0x5E];
						uint16_t rise_limit;
					};
					struct
					{
						uint8_t be_pad_119[0x62];
						uint16_t group_slot;
					};
					struct
					{
						uint8_t be_pad_120[0x64];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_121[0x67];
						uint8_t palette_timer;
					};
					struct
					{
						uint8_t be_pad_122[0x68];
						uint8_t palette_delay;
					};
					struct
					{
						uint8_t be_pad_123[0x69];
						uint8_t palette_index;
					};
					struct
					{
						uint8_t be_pad_124[0x6A];
						uint32_t palette_list;
					};
					struct
					{
						uint8_t be_pad_125[0x6E];
						int16_t depth_offset;
					};
					struct
					{
						uint8_t be_pad_126[0x73];
						uint8_t takes_slot;
					};
				};
			} lava_rock;
		};
		struct
		{
			uint8_t be_pad_131[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_128[0x68];
						uint16_t frame;
					};
					struct
					{
						uint8_t be_pad_129[0x6A];
						int16_t timer;
					};
					struct
					{
						uint8_t be_pad_130[0x6D];
						uint8_t state;
					};
				};
			} metal_platform;
		};
		struct
		{
			uint8_t be_pad_139[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_132[0x68];
						int16_t ring_timer;
					};
					struct
					{
						uint8_t be_pad_133[0x6A];
						uint16_t frame_count;
					};
					struct
					{
						uint8_t be_pad_134[0x6C];
						uint8_t stopped;
					};
					struct
					{
						uint8_t be_pad_135[0x6D];
						uint8_t break_frame;
					};
					struct
					{
						uint8_t be_pad_136[0x70];
						int16_t ring_count;
					};
					struct
					{
						uint8_t be_pad_137[0x72];
						uint8_t post_distance;
					};
					struct
					{
						uint8_t be_pad_138[0x73];
						uint8_t push_quadrant;
					};
				};
			} push_crate;
		};
		struct
		{
			uint8_t be_pad_143[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_140[0x6C];
						uint8_t remove;
					};
					struct
					{
						uint8_t be_pad_141[0x6D];
						uint8_t animate;
					};
					struct
					{
						uint8_t be_pad_142[0x72];
						uint16_t row;
					};
				};
			} ranking_row;
		};
		struct
		{
			uint8_t be_pad_149[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_144[0x6A];
						int16_t bob_phase;
					};
					struct
					{
						uint8_t be_pad_145[0x6C];
						uint8_t row_position;
					};
					struct
					{
						uint8_t be_pad_146[0x6D];
						int8_t balls_gone;
					};
					struct
					{
						uint8_t be_pad_147[0x72];
						int8_t ball_count;
					};
					struct
					{
						uint8_t be_pad_148[0x73];
						uint8_t row_direction;
					};
				};
			} sand_arch;
		};
		struct
		{
			uint8_t be_pad_150[0x24];
			struct
			{
				union
				{
					uint16_t parent;
				};
			} sand_streams;
		};
		struct
		{
			uint8_t be_pad_155[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_151[0x64];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_152[0x68];
						int16_t sound_timer;
					};
					struct
					{
						uint8_t be_pad_153[0x6A];
						uint8_t state;
					};
					struct
					{
						uint8_t be_pad_154[0x6C];
						int16_t next_shaft_z;
					};
				};
			} saw_blade;
		};
		struct
		{
			uint8_t be_pad_156[0x24];
			struct
			{
				union
				{
					uint16_t parent;
				};
			} saw_sparks;
		};
		struct
		{
			uint8_t be_pad_162[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_157[0x66];
						uint16_t trigger_delay;
					};
					struct
					{
						uint8_t be_pad_158[0x6A];
						int16_t step_timer;
					};
					struct
					{
						uint8_t be_pad_159[0x6C];
						int8_t step;
					};
					struct
					{
						uint8_t be_pad_160[0x6D];
						int8_t frame_index;
					};
					struct
					{
						uint8_t be_pad_161[0x72];
						uint8_t start_step;
					};
				};
			} spike_panel;
		};
		struct
		{
			uint8_t be_pad_166[0x24];
			struct
			{
				union
				{
					uint16_t parent;
					struct
					{
						uint8_t be_pad_163[0x6A];
						uint16_t spin_toggle;
					};
					struct
					{
						uint8_t be_pad_164[0x6C];
						uint8_t arm_frame;
					};
					struct
					{
						uint8_t be_pad_165[0x6D];
						uint8_t spin_frame;
					};
				};
			} spiked_disc;
		};
		struct
		{
			uint8_t be_pad_167[0x24];
			struct
			{
				union
				{
					uint16_t parent;
				};
			} treadmill_roller;
		};
		struct
		{
			uint8_t be_pad_168[0x26];
			uint16_t direction;
		};
		struct
		{
			uint8_t be_pad_169[0x26];
			uint8_t direction_high;
		};
		struct
		{
			uint8_t be_pad_177[0x26];
			struct
			{
				union
				{
					uint8_t arm_index;
					struct
					{
						uint8_t be_pad_170[0x1];
						int8_t side;
					};
					struct
					{
						uint8_t be_pad_171[0x66];
						int16_t rest_timer;
					};
					struct
					{
						uint8_t be_pad_172[0x66];
						int8_t sway_count;
					};
					struct
					{
						uint8_t be_pad_173[0x67];
						uint8_t sway_toggle;
					};
					struct
					{
						uint8_t be_pad_174[0x68];
						uint16_t frame_toggle;
					};
					struct
					{
						uint8_t be_pad_175[0x6A];
						uint8_t sway_step;
					};
					struct
					{
						uint8_t be_pad_176[0x6B];
						uint8_t frame_index;
					};
				};
			} flame_machine_arm;
		};
		struct
		{
			uint8_t be_pad_180[0x26];
			struct
			{
				union
				{
					uint16_t vine;
					struct
					{
						uint8_t be_pad_178[0x68];
						int16_t anchor_z;
					};
					struct
					{
						uint8_t be_pad_179[0x6B];
						uint8_t holding;
					};
				};
			} vine_bar;
		};
		struct
		{
			uint8_t be_pad_181[0x27];
			uint8_t direction_low;
		};
		struct
		{
			uint8_t be_pad_185[0x27];
			struct
			{
				union
				{
					int8_t previous_health;
					struct
					{
						uint8_t be_pad_182[0x5D];
						uint16_t destroyed_frames;
					};
					struct
					{
						uint8_t be_pad_183[0x63];
						uint16_t time_left;
					};
					struct
					{
						uint8_t be_pad_184[0x67];
						uint16_t flash_frame_count;
					};
				};
			} flame_machine_update;
		};
		struct
		{
			uint8_t be_pad_186[0x28];
			uint32_t hud_anim;
		};
		struct
		{
			uint8_t be_pad_187[0x28];
			int16_t projected_x;
		};
		struct
		{
			uint8_t be_pad_188[0x28];
			int8_t letter_code;
		};
		struct
		{
			uint8_t be_pad_189[0x29];
			uint8_t letter_fraction;
		};
		struct
		{
			uint8_t be_pad_190[0x2A];
			uint16_t child;
		};
		struct
		{
			uint8_t be_pad_191[0x2C];
			int32_t projected_y;
		};
		struct
		{
			uint8_t be_pad_192[0x2C];
			int16_t projected_y_int;
		};
		struct
		{
			uint8_t be_pad_193[0x2D];
			uint8_t piece_value;
		};
		struct
		{
			uint8_t be_pad_194[0x2E];
			uint16_t projected_y_fraction;
		};
		struct
		{
			uint8_t be_pad_195[0x2E];
			int8_t piece_frame;
		};
		struct
		{
			uint8_t be_pad_196[0x2F];
			int8_t hud_anim_repeats;
		};
		struct
		{
			uint8_t be_pad_197[0x30];
			uint32_t flags;
		};
		struct
		{
			uint8_t be_pad_198[0x30];
			int16_t timer;
		};
		struct
		{
			uint8_t be_pad_204[0x30];
			struct
			{
				union
				{
					int16_t timer;
					struct
					{
						uint8_t be_pad_199[0x10];
						uint32_t legs;
					};
					struct
					{
						uint8_t be_pad_200[0x20];
						uint32_t leg_frames;
					};
					struct
					{
						uint8_t be_pad_201[0x24];
						uint32_t body_frames;
					};
					struct
					{
						uint8_t be_pad_202[0x30];
						uint16_t cycle_count;
					};
					struct
					{
						uint8_t be_pad_203[0x33];
						int8_t frame_index;
					};
				};
			} animate_ending;
		};
		struct
		{
			uint8_t be_pad_206[0x30];
			struct
			{
				union
				{
					int16_t timer;
					struct
					{
						uint8_t be_pad_205[0x33];
						uint8_t frame_index;
					};
				};
			} draw_ending_blast_frame;
		};
		struct
		{
			uint8_t be_pad_216[0x30];
			struct
			{
				union
				{
					int16_t base_x;
					struct
					{
						uint8_t be_pad_207[0x6];
						int32_t offset_y;
					};
					struct
					{
						uint8_t be_pad_208[0xA];
						int32_t offset_x;
					};
					struct
					{
						uint8_t be_pad_209[0xE];
						int32_t step_y;
					};
					struct
					{
						uint8_t be_pad_210[0x12];
						int32_t step_x;
					};
					struct
					{
						uint8_t be_pad_211[0x16];
						int16_t base_y;
					};
					struct
					{
						uint8_t be_pad_212[0x1D];
						uint16_t segment_timer;
					};
					struct
					{
						uint8_t be_pad_213[0x1F];
						uint32_t next_trail_point;
					};
					struct
					{
						uint8_t be_pad_214[0x27];
						uint16_t segment_frames;
					};
					struct
					{
						uint8_t be_pad_215[0x29];
						int8_t trail_done;
					};
				};
			} draw_map_trail_dot;
		};
		struct
		{
			uint8_t be_pad_223[0x30];
			struct
			{
				union
				{
					int16_t timer;
					struct
					{
						uint8_t be_pad_217[0x2];
						uint8_t step;
					};
					struct
					{
						uint8_t be_pad_218[0x3];
						uint8_t started;
					};
					struct
					{
						uint8_t be_pad_219[0x4];
						uint32_t part_3;
					};
					struct
					{
						uint8_t be_pad_220[0x30];
						int16_t cycle_count;
					};
					struct
					{
						uint8_t be_pad_221[0x32];
						uint8_t list_index;
					};
					struct
					{
						uint8_t be_pad_222[0x33];
						uint8_t frame_index;
					};
				};
			} ending;
		};
		struct
		{
			uint8_t be_pad_236[0x30];
			struct
			{
				union
				{
					int16_t timer;
					struct
					{
						uint8_t be_pad_224[0x2];
						uint8_t step;
					};
					struct
					{
						uint8_t be_pad_225[0x3];
						uint8_t started;
					};
					struct
					{
						uint8_t be_pad_226[0x4];
						uint32_t puff_2;
					};
					struct
					{
						uint8_t be_pad_227[0x8];
						uint32_t puff_1;
					};
					struct
					{
						uint8_t be_pad_228[0x10];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_229[0x14];
						uint32_t exhaust_flame;
					};
					struct
					{
						uint8_t be_pad_230[0x18];
						uint32_t puff_7;
					};
					struct
					{
						uint8_t be_pad_231[0x1C];
						uint32_t puff_6;
					};
					struct
					{
						uint8_t be_pad_232[0x20];
						uint32_t puff_5;
					};
					struct
					{
						uint8_t be_pad_233[0x24];
						uint32_t puff_4;
					};
					struct
					{
						uint8_t be_pad_234[0x28];
						uint32_t puff_3;
					};
					struct
					{
						uint8_t be_pad_235[0x2C];
						uint32_t puff_8;
					};
				};
			} ending_eggman_fly_in;
		};
		struct
		{
			uint8_t be_pad_239[0x30];
			struct
			{
				union
				{
					int16_t step_timer;
					struct
					{
						uint8_t be_pad_237[0x3];
						uint8_t started;
					};
					struct
					{
						uint8_t be_pad_238[0x32];
						uint8_t counting_up;
					};
				};
			} escape_alarm_flash;
		};
		struct
		{
			uint8_t be_pad_246[0x30];
			struct
			{
				union
				{
					int16_t base_x;
					struct
					{
						uint8_t be_pad_240[0x2];
						int16_t timer;
					};
					struct
					{
						uint8_t be_pad_241[0x6];
						int32_t offset_y;
					};
					struct
					{
						uint8_t be_pad_242[0xA];
						int32_t offset_x;
					};
					struct
					{
						uint8_t be_pad_243[0xE];
						int32_t step_y;
					};
					struct
					{
						uint8_t be_pad_244[0x12];
						int32_t step_x;
					};
					struct
					{
						uint8_t be_pad_245[0x16];
						int16_t base_y;
					};
				};
			} map_intro;
		};
		struct
		{
			uint8_t be_pad_257[0x30];
			struct
			{
				union
				{
					int16_t base_x;
					struct
					{
						uint8_t be_pad_247[0x2];
						int16_t timer;
					};
					struct
					{
						uint8_t be_pad_248[0xE];
						int32_t step_y;
					};
					struct
					{
						uint8_t be_pad_249[0x12];
						int32_t step_x;
					};
					struct
					{
						uint8_t be_pad_250[0x16];
						int16_t base_y;
					};
					struct
					{
						uint8_t be_pad_251[0x18];
						int8_t blink_phase;
					};
					struct
					{
						uint8_t be_pad_252[0x1B];
						uint16_t marker_blink_count;
					};
					struct
					{
						uint8_t be_pad_253[0x23];
						int16_t target_y;
					};
					struct
					{
						uint8_t be_pad_254[0x25];
						int16_t target_x;
					};
					struct
					{
						uint8_t be_pad_255[0x29];
						int8_t trail_done;
					};
					struct
					{
						uint8_t be_pad_256[0x2A];
						int16_t blink_frames;
					};
				};
			} map_screen;
		};
		struct
		{
			uint8_t be_pad_265[0x30];
			struct
			{
				union
				{
					int16_t base_x;
					struct
					{
						uint8_t be_pad_258[0x2];
						int16_t timer;
					};
					struct
					{
						uint8_t be_pad_259[0x6];
						int32_t offset_y;
					};
					struct
					{
						uint8_t be_pad_260[0xA];
						int32_t offset_x;
					};
					struct
					{
						uint8_t be_pad_261[0xE];
						int32_t step_y;
					};
					struct
					{
						uint8_t be_pad_262[0x12];
						int32_t step_x;
					};
					struct
					{
						uint8_t be_pad_263[0x16];
						int16_t base_y;
					};
					struct
					{
						uint8_t be_pad_264[0x18];
						uint8_t blink_phase;
					};
				};
			} move_map_stage_icon;
		};
		struct
		{
			uint8_t be_pad_275[0x30];
			struct
			{
				union
				{
					int16_t base_x;
					struct
					{
						uint8_t be_pad_266[0xA];
						int32_t offset_x;
					};
					struct
					{
						uint8_t be_pad_267[0xE];
						int32_t step_y;
					};
					struct
					{
						uint8_t be_pad_268[0x12];
						int32_t step_x;
					};
					struct
					{
						uint8_t be_pad_269[0x16];
						int16_t base_y;
					};
					struct
					{
						uint8_t be_pad_270[0x1F];
						uint32_t next_trail_point;
					};
					struct
					{
						uint8_t be_pad_271[0x23];
						int16_t target_y;
					};
					struct
					{
						uint8_t be_pad_272[0x25];
						int16_t target_x;
					};
					struct
					{
						uint8_t be_pad_273[0x27];
						uint16_t segment_frames;
					};
					struct
					{
						uint8_t be_pad_274[0x29];
						int8_t trail_done;
					};
				};
			} next_map_trail_segment;
		};
		struct
		{
			uint8_t be_pad_281[0x30];
			struct
			{
				union
				{
					uint16_t roll_delay;
					struct
					{
						uint8_t be_pad_276[0x3];
						uint8_t started;
					};
					struct
					{
						uint8_t be_pad_277[0x4];
						uint32_t tens_digit;
					};
					struct
					{
						uint8_t be_pad_278[0x2E];
						uint16_t results_timer;
					};
					struct
					{
						uint8_t be_pad_279[0x30];
						uint16_t blink_delay;
					};
					struct
					{
						uint8_t be_pad_280[0x33];
						uint8_t blink_index;
					};
				};
			} ring_tally_percent_view;
		};
		struct
		{
			uint8_t be_pad_293[0x30];
			struct
			{
				union
				{
					uint16_t step_delay;
					struct
					{
						uint8_t be_pad_282[0x3];
						uint8_t started;
					};
					struct
					{
						uint8_t be_pad_283[0x4];
						uint32_t part_3;
					};
					struct
					{
						uint8_t be_pad_284[0x8];
						uint32_t backdrop;
					};
					struct
					{
						uint8_t be_pad_285[0x10];
						uint32_t bonus_label;
					};
					struct
					{
						uint8_t be_pad_286[0x20];
						uint32_t hundreds_digit;
					};
					struct
					{
						uint8_t be_pad_287[0x24];
						uint32_t tens_digit;
					};
					struct
					{
						uint8_t be_pad_288[0x28];
						uint32_t units_digit;
					};
					struct
					{
						uint8_t be_pad_289[0x30];
						uint16_t palette_delay;
					};
					struct
					{
						uint8_t be_pad_290[0x32];
						uint8_t step;
					};
					struct
					{
						uint8_t be_pad_291[0x33];
						int8_t rings_counted;
					};
					struct
					{
						uint8_t be_pad_292[0x3B];
						uint8_t character;
					};
				};
			} ring_tally_player;
		};
		struct
		{
			uint8_t be_pad_295[0x30];
			struct
			{
				union
				{
					int16_t timer;
					struct
					{
						uint8_t be_pad_294[0x3];
						uint8_t started;
					};
				};
			} ring_tally_ticker;
		};
		struct
		{
			uint8_t be_pad_297[0x30];
			struct
			{
				union
				{
					int16_t timer;
					struct
					{
						uint8_t be_pad_296[0x32];
						uint8_t list_index;
					};
				};
			} run_timed_spawns;
		};
		struct
		{
			uint8_t be_pad_299[0x30];
			struct
			{
				union
				{
					int16_t timer;
					struct
					{
						uint8_t be_pad_298[0x2];
						uint8_t scrolled_out;
					};
				};
			} scroll_credits;
		};
		struct
		{
			uint8_t be_pad_302[0x30];
			struct
			{
				union
				{
					int16_t timer;
					struct
					{
						uint8_t be_pad_300[0x3];
						uint8_t started;
					};
					struct
					{
						uint8_t be_pad_301[0x33];
						uint8_t frame_index;
					};
				};
			} start_ending_blast;
		};
		struct
		{
			uint8_t be_pad_305[0x30];
			struct
			{
				union
				{
					int16_t timer;
					struct
					{
						uint8_t be_pad_303[0x3];
						uint8_t started;
					};
					struct
					{
						uint8_t be_pad_304[0x32];
						uint8_t list_index;
					};
				};
			} timed_spawner;
		};
		struct
		{
			uint8_t be_pad_310[0x30];
			struct
			{
				union
				{
					int16_t timer;
					struct
					{
						uint8_t be_pad_306[0x1];
						uint8_t timer_low;
					};
					struct
					{
						uint8_t be_pad_307[0x3];
						uint8_t started;
					};
					struct
					{
						uint8_t be_pad_308[0x4];
						uint32_t emblem_bottom_left;
					};
					struct
					{
						uint8_t be_pad_309[0x32];
						uint8_t frame_index;
					};
				};
			} title;
		};
		struct
		{
			uint8_t be_pad_313[0x30];
			struct
			{
				union
				{
					int16_t timer;
					struct
					{
						uint8_t be_pad_311[0x3];
						uint8_t started;
					};
					struct
					{
						uint8_t be_pad_312[0x4];
						uint32_t cloud_4;
					};
				};
			} title_clouds;
		};
		struct
		{
			uint8_t be_pad_326[0x30];
			struct
			{
				union
				{
					uint16_t step_delay;
					struct
					{
						uint8_t be_pad_314[0x4];
						uint32_t part_3;
					};
					struct
					{
						uint8_t be_pad_315[0x8];
						uint32_t backdrop;
					};
					struct
					{
						uint8_t be_pad_316[0x10];
						uint32_t bonus_label;
					};
					struct
					{
						uint8_t be_pad_317[0x20];
						uint32_t hundreds_digit;
					};
					struct
					{
						uint8_t be_pad_318[0x24];
						uint32_t tens_digit;
					};
					struct
					{
						uint8_t be_pad_319[0x28];
						uint32_t units_digit;
					};
					struct
					{
						uint8_t be_pad_320[0x2C];
						uint32_t result_frames;
					};
					struct
					{
						uint8_t be_pad_321[0x32];
						uint8_t step;
					};
					struct
					{
						uint8_t be_pad_322[0x33];
						int8_t rings_counted;
					};
					struct
					{
						uint8_t be_pad_323[0x36];
						uint8_t gets_bonus;
					};
					struct
					{
						uint8_t be_pad_324[0x37];
						int8_t ring_total;
					};
					struct
					{
						uint8_t be_pad_325[0x3B];
						uint8_t character;
					};
				};
			} update_ring_tally_panel;
		};
		struct
		{
			uint8_t be_pad_327[0x31];
			struct
			{
				union
				{
					uint8_t timer_low;
				};
			} animate_ending_debris;
		};
		struct
		{
			uint8_t be_pad_328[0x32];
			uint16_t flags_low;
		};
		struct
		{
			uint8_t be_pad_329[0x32];
			uint8_t step;
		};
		struct
		{
			uint8_t be_pad_330[0x32];
			struct
			{
				union
				{
					uint16_t step_timer;
				};
			} blink_current_map_marker;
		};
		struct
		{
			uint8_t be_pad_335[0x32];
			struct
			{
				union
				{
					uint16_t timer;
					struct
					{
						uint8_t be_pad_331[0x18];
						uint8_t unused_step;
					};
					struct
					{
						uint8_t be_pad_332[0x1D];
						uint32_t gesture_list;
					};
					struct
					{
						uint8_t be_pad_333[0x28];
						uint16_t hold_frames;
					};
					struct
					{
						uint8_t be_pad_334[0x2C];
						uint8_t sound_step;
					};
				};
			} map_eggman;
		};
		struct
		{
			uint8_t be_pad_338[0x32];
			struct
			{
				union
				{
					uint16_t timer;
					struct
					{
						uint8_t be_pad_336[0x17];
						uint8_t frame_step_pad;
					};
					struct
					{
						uint8_t be_pad_337[0x18];
						uint8_t frame_step;
					};
				};
			} map_eggman_hands;
		};
		struct
		{
			uint8_t be_pad_339[0x33];
			uint8_t flags_low_byte;
		};
		struct
		{
			uint8_t be_pad_340[0x34];
			uint8_t kind;
		};
		struct
		{
			uint8_t be_pad_348[0x34];
			struct
			{
				union
				{
					uint32_t part_3;
					struct
					{
						uint8_t be_pad_341[0x4];
						uint32_t backdrop;
					};
					struct
					{
						uint8_t be_pad_342[0xC];
						uint32_t bonus_label;
					};
					struct
					{
						uint8_t be_pad_343[0x1C];
						uint32_t hundreds_digit;
					};
					struct
					{
						uint8_t be_pad_344[0x20];
						uint32_t tens_digit;
					};
					struct
					{
						uint8_t be_pad_345[0x24];
						uint32_t units_digit;
					};
					struct
					{
						uint8_t be_pad_346[0x28];
						uint32_t result_frames;
					};
					struct
					{
						uint8_t be_pad_347[0x32];
						uint8_t gets_bonus;
					};
				};
			} build_ring_tally_panel;
		};
		struct
		{
			uint8_t be_pad_349[0x35];
			uint8_t animation_frame;
		};
		struct
		{
			uint8_t be_pad_350[0x36];
			int8_t animation_timer;
		};
		struct
		{
			uint8_t be_pad_351[0x37];
			uint8_t animation_speed;
		};
		struct
		{
			uint8_t be_pad_352[0x38];
			int32_t z;
		};
		struct
		{
			uint8_t be_pad_353[0x38];
			int16_t z_int;
		};
		struct
		{
			uint8_t be_pad_354[0x3A];
			uint16_t z_fraction;
		};
		struct
		{
			uint8_t be_pad_355[0x3C];
			int32_t speed_z;
		};
		struct
		{
			uint8_t be_pad_356[0x3C];
			int16_t speed_z_int;
		};
		struct
		{
			uint8_t be_pad_361[0x3C];
			struct
			{
				union
				{
					uint16_t base_y;
					struct
					{
						uint8_t be_pad_357[0x2];
						uint16_t turn_speed;
					};
					struct
					{
						uint8_t be_pad_358[0xC];
						int32_t drop_height;
					};
					struct
					{
						uint8_t be_pad_359[0x12];
						uint8_t step;
					};
					struct
					{
						uint8_t be_pad_360[0x13];
						int8_t hop_timer;
					};
				};
			} gauge_ring;
		};
		struct
		{
			uint8_t be_pad_371[0x3D];
			struct
			{
				union
				{
					uint8_t holding_back;
					struct
					{
						uint8_t be_pad_362[0x1];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_363[0x3];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_364[0x5];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_365[0x7];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_366[0x9];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_367[0x1B];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_368[0x50];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_369[0x51];
						uint16_t hold_start_position;
					};
					struct
					{
						uint8_t be_pad_370[0x53];
						int16_t wait_timer;
					};
				};
			} group_leader_move;
		};
		struct
		{
			uint8_t be_pad_372[0x3E];
			uint16_t speed_z_fraction;
		};
		struct
		{
			uint8_t be_pad_373[0x40];
			int32_t speed_y;
		};
		struct
		{
			uint8_t be_pad_374[0x40];
			int16_t speed_y_int;
		};
		struct
		{
			uint8_t be_pad_375[0x42];
			uint16_t speed_y_fraction;
		};
		struct
		{
			uint8_t be_pad_379[0x42];
			struct
			{
				union
				{
					uint8_t rides_platform;
					struct
					{
						uint8_t be_pad_376[0x1];
						uint8_t launch_kind;
					};
					struct
					{
						uint8_t be_pad_377[0x2];
						uint16_t launch_position;
					};
					struct
					{
						uint8_t be_pad_378[0x5];
						uint8_t state;
					};
				};
			} catapult;
		};
		struct
		{
			uint8_t be_pad_384[0x43];
			struct
			{
				union
				{
					uint8_t edge_flags;
					struct
					{
						uint8_t be_pad_380[0x1];
						uint8_t depth_from_next;
					};
					struct
					{
						uint8_t be_pad_381[0x4B];
						uint16_t end_position;
					};
					struct
					{
						uint8_t be_pad_382[0x4D];
						uint8_t no_second_sprite;
					};
					struct
					{
						uint8_t be_pad_383[0x4E];
						uint8_t invisible;
					};
				};
			} wall_update;
		};
		struct
		{
			uint8_t be_pad_385[0x44];
			int32_t speed_x;
		};
		struct
		{
			uint8_t be_pad_386[0x44];
			int16_t speed_x_int;
		};
		struct
		{
			uint8_t be_pad_387[0x44];
			struct
			{
				union
				{
					uint8_t depth_from_next;
				};
			} wall_editor;
		};
		struct
		{
			uint8_t be_pad_392[0x45];
			struct
			{
				union
				{
					uint8_t shake_step;
					struct
					{
						uint8_t be_pad_388[0x1];
						int16_t shake_strength;
					};
					struct
					{
						uint8_t be_pad_389[0x2];
						uint8_t shake_strength_low;
					};
					struct
					{
						uint8_t be_pad_390[0x49];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_391[0x4B];
						int16_t shake_dx;
					};
				};
			} propped_board;
		};
		struct
		{
			uint8_t be_pad_393[0x46];
			uint16_t speed_x_fraction;
		};
		struct
		{
			uint8_t be_pad_394[0x47];
			uint8_t speed_x_low_byte;
		};
		struct
		{
			uint8_t be_pad_395[0x48];
			int32_t previous_floor_z;
		};
		struct
		{
			uint8_t be_pad_396[0x48];
			int16_t previous_floor_z_int;
		};
		struct
		{
			uint8_t be_pad_397[0x4A];
			uint16_t previous_floor_z_fraction;
		};
		struct
		{
			uint8_t be_pad_399[0x4B];
			struct
			{
				union
				{
					uint16_t marker_blink_count;
					struct
					{
						uint8_t be_pad_398[0xE];
						int8_t trail_done;
					};
				};
			} draw_map_stage_markers;
		};
		struct
		{
			uint8_t be_pad_400[0x4C];
			int32_t floor_z;
		};
		struct
		{
			uint8_t be_pad_401[0x4C];
			int16_t floor_z_int;
		};
		struct
		{
			uint8_t be_pad_404[0x4D];
			struct
			{
				union
				{
					uint16_t segment_timer;
					struct
					{
						uint8_t be_pad_402[0xA];
						uint16_t segment_frames;
					};
					struct
					{
						uint8_t be_pad_403[0xC];
						int8_t trail_done;
					};
				};
			} start_map_trail;
		};
		struct
		{
			uint8_t be_pad_405[0x4E];
			uint16_t floor_z_fraction;
		};
		struct
		{
			uint8_t be_pad_406[0x50];
			int32_t y;
		};
		struct
		{
			uint8_t be_pad_407[0x50];
			int16_t y_int;
		};
		struct
		{
			uint8_t be_pad_408[0x52];
			uint16_t y_fraction;
		};
		struct
		{
			uint8_t be_pad_409[0x54];
			int32_t x;
		};
		struct
		{
			uint8_t be_pad_410[0x54];
			int16_t x_int;
		};
		struct
		{
			uint8_t be_pad_411[0x56];
			uint16_t x_fraction;
		};
		struct
		{
			uint8_t be_pad_412[0x58];
			uint32_t animation;
		};
		struct
		{
			uint8_t be_pad_426[0x58];
			struct
			{
				union
				{
					int8_t bounce_index;
					struct
					{
						uint8_t be_pad_413[0x1];
						uint8_t bob_counter;
					};
					struct
					{
						uint8_t be_pad_414[0x2];
						int8_t bite_timer;
					};
					struct
					{
						uint8_t be_pad_415[0x3];
						uint8_t bite_step;
					};
					struct
					{
						uint8_t be_pad_416[0x28];
						int16_t wait_timer;
					};
					struct
					{
						uint8_t be_pad_417[0x2A];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_418[0x2B];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_419[0x2C];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_420[0x2E];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_421[0x30];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_422[0x32];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_423[0x34];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_424[0x36];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_425[0x3E];
						uint16_t hold_start_position;
					};
				};
			} biting_head_view;
		};
		struct
		{
			uint8_t be_pad_427[0x58];
			struct
			{
				union
				{
					uint32_t animation;
				};
			} cage_bar;
		};
		struct
		{
			uint8_t be_pad_428[0x58];
			struct
			{
				union
				{
					uint32_t shot;
				};
			} fireball_emitter;
		};
		struct
		{
			uint8_t be_pad_437[0x58];
			struct
			{
				union
				{
					uint32_t animation;
					struct
					{
						uint8_t be_pad_429[0x4];
						int16_t floor_block_high;
					};
					struct
					{
						uint8_t be_pad_430[0x6];
						int16_t floor_block_low;
					};
					struct
					{
						uint8_t be_pad_431[0x26];
						uint8_t health_pad;
					};
					struct
					{
						uint8_t be_pad_432[0x33];
						uint8_t hurt_flash_timer;
					};
					struct
					{
						uint8_t be_pad_433[0x34];
						uint8_t hurt_flash_period;
					};
					struct
					{
						uint8_t be_pad_434[0x35];
						uint8_t hurt_flash_on;
					};
					struct
					{
						uint8_t be_pad_435[0x36];
						uint32_t palette_list;
					};
					struct
					{
						uint8_t be_pad_436[0x44];
						uint32_t block;
					};
				};
			} player_view;
		};
		struct
		{
			uint8_t be_pad_439[0x58];
			struct
			{
				union
				{
					uint32_t animation;
					struct
					{
						uint8_t be_pad_438[0x36];
						uint32_t palette_list;
					};
				};
			} player_object_climb;
		};
		struct
		{
			uint8_t be_pad_440[0x58];
			struct
			{
				union
				{
					uint32_t animation;
				};
			} player_state_bouncing;
		};
		struct
		{
			uint8_t be_pad_441[0x58];
			struct
			{
				union
				{
					uint32_t animation;
				};
			} player_state_dropping;
		};
		struct
		{
			uint8_t be_pad_442[0x58];
			struct
			{
				union
				{
					uint32_t animation;
				};
			} player_stuck_jump_out;
		};
		struct
		{
			uint8_t be_pad_443[0x58];
			struct
			{
				union
				{
					uint32_t animation;
				};
			} player_stuck_on_object_jump_out;
		};
		struct
		{
			uint8_t be_pad_446[0x58];
			struct
			{
				union
				{
					uint32_t animation;
					struct
					{
						uint8_t be_pad_444[0x30];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_445[0x35];
						uint8_t state;
					};
				};
			} river_raft_update;
		};
		struct
		{
			uint8_t be_pad_450[0x58];
			struct
			{
				union
				{
					uint32_t animation;
					struct
					{
						uint8_t be_pad_447[0x19];
						uint8_t state;
					};
					struct
					{
						uint8_t be_pad_448[0x30];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_449[0x3A];
						int16_t depth_offset;
					};
				};
			} river_water;
		};
		struct
		{
			uint8_t be_pad_451[0x58];
			struct
			{
				union
				{
					uint32_t animation;
				};
			} seesaw;
		};
		struct
		{
			uint8_t be_pad_452[0x58];
			struct
			{
				union
				{
					uint32_t animation;
				};
			} skid_dust;
		};
		struct
		{
			uint8_t be_pad_453[0x58];
			struct
			{
				union
				{
					uint32_t animation;
				};
			} spawn_slip_piece;
		};
		struct
		{
			uint8_t be_pad_454[0x58];
			struct
			{
				union
				{
					uint32_t animation;
				};
			} stage_03_floor_block;
		};
		struct
		{
			uint8_t be_pad_456[0x58];
			struct
			{
				union
				{
					uint32_t animation;
					struct
					{
						uint8_t be_pad_455[0x38];
						uint16_t sparkle_offset;
					};
				};
			} stage_clear_banner;
		};
		struct
		{
			uint8_t be_pad_457[0x58];
			struct
			{
				union
				{
					uint32_t animation;
				};
			} tumble_effect;
		};
		struct
		{
			uint8_t be_pad_474[0x5A];
			struct
			{
				union
				{
					int16_t move_frames;
					struct
					{
						uint8_t be_pad_458[0x18];
						uint8_t off_screen;
					};
					struct
					{
						uint8_t be_pad_459[0x19];
						int8_t sound_timer;
					};
					struct
					{
						uint8_t be_pad_460[0x24];
						uint8_t state;
					};
					struct
					{
						uint8_t be_pad_461[0x26];
						int16_t wait_timer;
					};
					struct
					{
						uint8_t be_pad_462[0x28];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_463[0x29];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_464[0x2A];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_465[0x2C];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_466[0x2E];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_467[0x30];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_468[0x32];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_469[0x34];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_470[0x3A];
						int32_t fixed_projected_x;
					};
					struct
					{
						uint8_t be_pad_471[0x3A];
						int16_t projected_x_whole;
					};
					struct
					{
						uint8_t be_pad_472[0x3C];
						uint16_t projected_x_fraction;
					};
					struct
					{
						uint8_t be_pad_473[0x40];
						uint16_t hold_start_position;
					};
				};
			} machine_fire;
		};
		struct
		{
			uint8_t be_pad_475[0x5C];
			int32_t floor_block;
		};
		struct
		{
			uint8_t be_pad_493[0x5C];
			struct
			{
				union
				{
					int16_t floor_block_high;
					struct
					{
						uint8_t be_pad_476[0x24];
						int16_t wait_timer;
					};
					struct
					{
						uint8_t be_pad_477[0x26];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_478[0x27];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_479[0x28];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_480[0x2A];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_481[0x2C];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_482[0x2E];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_483[0x30];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_484[0x32];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_485[0x32];
						uint16_t path_high;
					};
					struct
					{
						uint8_t be_pad_486[0x36];
						uint8_t rumble_timer;
					};
					struct
					{
						uint8_t be_pad_487[0x37];
						uint8_t state;
					};
					struct
					{
						uint8_t be_pad_488[0x3A];
						uint16_t hold_start_position;
					};
					struct
					{
						uint8_t be_pad_489[0x3C];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_490[0x3E];
						int16_t start_delay;
					};
					struct
					{
						uint8_t be_pad_491[0x40];
						int16_t slow_timer;
					};
					struct
					{
						uint8_t be_pad_492[0x42];
						uint16_t depth_offset;
					};
				};
			} burning_boulder;
		};
		struct
		{
			uint8_t be_pad_496[0x5C];
			struct
			{
				union
				{
					int16_t floor_block_high;
					struct
					{
						uint8_t be_pad_494[0x34];
						uint8_t travel_direction;
					};
					struct
					{
						uint8_t be_pad_495[0x35];
						uint8_t state;
					};
				};
			} falling_ember;
		};
		struct
		{
			uint8_t be_pad_497[0x5C];
			struct
			{
				union
				{
					uint16_t floor_block_high;
				};
			} set_player_entry_by_scene;
		};
		struct
		{
			uint8_t be_pad_500[0x5E];
			struct
			{
				union
				{
					uint16_t results_timer;
					struct
					{
						uint8_t be_pad_498[0x2];
						uint16_t blink_delay;
					};
					struct
					{
						uint8_t be_pad_499[0x5];
						uint8_t blink_index;
					};
				};
			} update_ring_tally_percent;
		};
		struct
		{
			uint8_t be_pad_501[0x60];
			int32_t previous_floor_block;
		};
		struct
		{
			uint8_t be_pad_502[0x60];
			uint16_t cycle_count;
		};
		struct
		{
			uint8_t be_pad_504[0x60];
			struct
			{
				union
				{
					uint16_t palette_delay;
					struct
					{
						uint8_t be_pad_503[0x3];
						int8_t palette_index;
					};
				};
			} cycle_ring_tally_backdrop_palette;
		};
		struct
		{
			uint8_t be_pad_505[0x63];
			struct
			{
				union
				{
					uint8_t frame_index;
				};
			} animate_horizon_blast;
		};
		struct
		{
			uint8_t be_pad_506[0x63];
			struct
			{
				union
				{
					uint8_t frame_index;
				};
			} animate_tower_blast;
		};
		struct
		{
			uint8_t be_pad_507[0x64];
			int8_t sprite_offset_x;
		};
		struct
		{
			uint8_t be_pad_508[0x65];
			int8_t sprite_offset_y;
		};
		struct
		{
			uint8_t be_pad_509[0x66];
			uint16_t hitbox_height;
		};
		struct
		{
			uint8_t be_pad_510[0x66];
			uint8_t tally_gets_bonus;
		};
		struct
		{
			uint8_t be_pad_511[0x68];
			uint16_t hit_list_next;
		};
		struct
		{
			uint8_t be_pad_528[0x68];
			struct
			{
				union
				{
					uint32_t next_listed_geyser;
					struct
					{
						uint8_t be_pad_512[0x16];
						int16_t sound_timer;
					};
					struct
					{
						uint8_t be_pad_513[0x18];
						int16_t wait_timer;
					};
					struct
					{
						uint8_t be_pad_514[0x1A];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_515[0x1B];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_516[0x1C];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_517[0x1E];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_518[0x20];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_519[0x22];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_520[0x24];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_521[0x26];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_522[0x2A];
						uint32_t row_pattern;
					};
					struct
					{
						uint8_t be_pad_523[0x2E];
						uint16_t hold_start_position;
					};
					struct
					{
						uint8_t be_pad_524[0x30];
						int32_t fixed_projected_x;
					};
					struct
					{
						uint8_t be_pad_525[0x30];
						int16_t projected_x_whole;
					};
					struct
					{
						uint8_t be_pad_526[0x32];
						uint16_t projected_x_fraction;
					};
					struct
					{
						uint8_t be_pad_527[0x36];
						int16_t top_height;
					};
				};
			} geyser_front;
		};
		struct
		{
			uint8_t be_pad_529[0x68];
			struct
			{
				union
				{
					uint32_t next_listed_geyser;
				};
			} spawn_listed_geyser;
		};
		struct
		{
			uint8_t be_pad_530[0x6A];
			uint16_t touched_by;
		};
		struct
		{
			uint8_t be_pad_531[0x6A];
			struct
			{
				union
				{
					uint16_t touched_by;
				};
			} player_state_stuck;
		};
		struct
		{
			uint8_t be_pad_532[0x6A];
			struct
			{
				union
				{
					uint16_t touched_by;
				};
			} player_stuck_wait_release;
		};
		struct
		{
			uint8_t be_pad_533[0x6B];
			uint8_t tally_character;
		};
		struct
		{
			uint8_t be_pad_534[0x6C];
			int16_t touch_distance;
		};
		struct
		{
			uint8_t be_pad_535[0x6E];
			int32_t speed;
		};
		struct
		{
			uint8_t be_pad_536[0x6E];
			int16_t speed_int;
		};
		struct
		{
			uint8_t be_pad_537[0x70];
			uint16_t speed_fraction;
		};
		struct
		{
			uint8_t be_pad_538[0x70];
			uint8_t member_number;
		};
		struct
		{
			uint8_t be_pad_550[0x70];
			struct
			{
				union
				{
					uint8_t plank_index;
					struct
					{
						uint8_t be_pad_539[0x1];
						uint8_t state;
					};
					struct
					{
						uint8_t be_pad_540[0x12];
						uint16_t roll_timer;
					};
					struct
					{
						uint8_t be_pad_541[0x14];
						uint16_t roll_frames;
					};
					struct
					{
						uint8_t be_pad_542[0x17];
						uint8_t swing_count;
					};
					struct
					{
						uint8_t be_pad_543[0x18];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_544[0x1A];
						int32_t angle_speed;
					};
					struct
					{
						uint8_t be_pad_545[0x1E];
						uint32_t angle;
					};
					struct
					{
						uint8_t be_pad_546[0x1E];
						int16_t angle_whole;
					};
					struct
					{
						uint8_t be_pad_547[0x22];
						int16_t depth_offset;
					};
					struct
					{
						uint8_t be_pad_548[0x24];
						uint8_t bridge;
					};
					struct
					{
						uint8_t be_pad_549[0x28];
						uint16_t previous_plank;
					};
				};
			} collapsing_bridge_plank;
		};
		struct
		{
			uint8_t be_pad_555[0x70];
			struct
			{
				union
				{
					uint8_t member;
					struct
					{
						uint8_t be_pad_551[0x1];
						uint8_t state;
					};
					struct
					{
						uint8_t be_pad_552[0x18];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_553[0x22];
						int16_t depth_offset;
					};
					struct
					{
						uint8_t be_pad_554[0x27];
						uint8_t icicle_landed;
					};
				};
			} ice_platform_piece;
		};
		struct
		{
			uint8_t be_pad_562[0x70];
			struct
			{
				union
				{
					uint8_t plank_index;
					struct
					{
						uint8_t be_pad_556[0x1];
						uint8_t state;
					};
					struct
					{
						uint8_t be_pad_557[0x16];
						uint16_t group_slot;
					};
					struct
					{
						uint8_t be_pad_558[0x18];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_559[0x22];
						int16_t depth_offset;
					};
					struct
					{
						uint8_t be_pad_560[0x24];
						uint8_t bridge;
					};
					struct
					{
						uint8_t be_pad_561[0x27];
						int8_t takes_slot;
					};
				};
			} rope_bridge_plank;
		};
		struct
		{
			uint8_t be_pad_563[0x71];
			uint8_t member_state;
		};
		struct
		{
			uint8_t be_pad_568[0x71];
			struct
			{
				union
				{
					uint8_t state;
					struct
					{
						uint8_t be_pad_564[0xF];
						uint8_t silent_row;
					};
					struct
					{
						uint8_t be_pad_565[0x17];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_566[0x21];
						int16_t depth_offset;
					};
					struct
					{
						uint8_t be_pad_567[0x29];
						uint16_t normal_palette;
					};
				};
			} crumbling_floor;
		};
		struct
		{
			uint8_t be_pad_571[0x71];
			struct
			{
				union
				{
					uint8_t state;
					struct
					{
						uint8_t be_pad_569[0x15];
						uint16_t group_slot;
					};
					struct
					{
						uint8_t be_pad_570[0x26];
						int8_t takes_slot;
					};
				};
			} draw_rope_bridge_ropes;
		};
		struct
		{
			uint8_t be_pad_575[0x71];
			struct
			{
				union
				{
					uint8_t state;
					struct
					{
						uint8_t be_pad_572[0x17];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_573[0x1F];
						int16_t rattle_step;
					};
					struct
					{
						uint8_t be_pad_574[0x21];
						int16_t depth_offset;
					};
				};
			} falling_grate;
		};
		struct
		{
			uint8_t be_pad_579[0x71];
			struct
			{
				union
				{
					uint8_t state;
					struct
					{
						uint8_t be_pad_576[0x15];
						uint16_t face_object;
					};
					struct
					{
						uint8_t be_pad_577[0x17];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_578[0x21];
						int16_t depth_offset;
					};
				};
			} sand_block;
		};
		struct
		{
			uint8_t be_pad_580[0x72];
			uint16_t platform_list_next;
		};
		struct
		{
			uint8_t be_pad_600[0x72];
			struct
			{
				union
				{
					uint32_t event_offset_long;
					uint16_t event_offset;
					struct
					{
						uint8_t be_pad_581[0x2];
						uint16_t roller_kind;
					};
					struct
					{
						uint8_t be_pad_582[0xE];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_583[0x10];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_584[0x12];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_585[0x16];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_586[0x18];
						uint16_t leader;
					};
					struct
					{
						uint8_t be_pad_587[0x1A];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_588[0x1C];
						int16_t wait_timer;
					};
					struct
					{
						uint8_t be_pad_589[0x1E];
						uint16_t state_word;
					};
					struct
					{
						uint8_t be_pad_590[0x1E];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_591[0x1F];
						uint8_t state;
					};
					struct
					{
						uint8_t be_pad_592[0x20];
						uint8_t rumble_off_screen;
					};
					struct
					{
						uint8_t be_pad_593[0x21];
						uint8_t rumble_timer;
					};
					struct
					{
						uint8_t be_pad_594[0x22];
						uint16_t path_direction;
					};
					struct
					{
						uint8_t be_pad_595[0x24];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_596[0x28];
						uint8_t pause_timer;
					};
					struct
					{
						uint8_t be_pad_597[0x29];
						uint8_t substate;
					};
					struct
					{
						uint8_t be_pad_598[0x2B];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_599[0x2C];
						uint16_t hold_start_position;
					};
				};
			} spiked_roller;
		};
		struct
		{
			uint8_t be_pad_614[0x72];
			struct
			{
				union
				{
					uint8_t off_screen;
					struct
					{
						uint8_t be_pad_601[0x1];
						uint8_t sound_timer;
					};
					struct
					{
						uint8_t be_pad_602[0xE];
						int16_t wait_timer;
					};
					struct
					{
						uint8_t be_pad_603[0x10];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_604[0x11];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_605[0x12];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_606[0x14];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_607[0x16];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_608[0x18];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_609[0x1A];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_610[0x1C];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_611[0x20];
						uint16_t columns;
					};
					struct
					{
						uint8_t be_pad_612[0x22];
						uint16_t rotation_angle;
					};
					struct
					{
						uint8_t be_pad_613[0x24];
						uint16_t hold_start_position;
					};
				};
			} tornado;
		};
		struct
		{
			uint8_t be_pad_615[0x74];
			uint16_t platform;
		};
		struct
		{
			uint8_t be_pad_616[0x76];
			uint8_t floor_slope;
		};
		struct
		{
			uint8_t be_pad_617[0x77];
			uint8_t floor_type;
		};
		struct
		{
			uint8_t be_pad_618[0x78];
			uint16_t wall;
		};
		struct
		{
			uint8_t be_pad_619[0x7A];
			uint16_t floor_attribute;
		};
		struct
		{
			uint8_t be_pad_620[0x7C];
			int8_t hitbox_offset_x;
		};
		struct
		{
			uint8_t be_pad_621[0x7D];
			int8_t hitbox_offset_y;
		};
		struct
		{
			uint8_t be_pad_622[0x7E];
			uint8_t var_7F;
		};
		struct
		{
			uint8_t be_pad_638[0x7E];
			struct
			{
				union
				{
					uint8_t state;
					struct
					{
						uint8_t be_pad_623[0x2];
						int16_t wait_timer;
					};
					struct
					{
						uint8_t be_pad_624[0x4];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_625[0x5];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_626[0x6];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_627[0x8];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_628[0xA];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_629[0xC];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_630[0xE];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_631[0x10];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_632[0x14];
						int32_t fixed_projected_x;
					};
					struct
					{
						uint8_t be_pad_633[0x14];
						int16_t projected_x_whole;
					};
					struct
					{
						uint8_t be_pad_634[0x16];
						uint16_t projected_x_fraction;
					};
					struct
					{
						uint8_t be_pad_635[0x18];
						uint16_t hold_start_position;
					};
					struct
					{
						uint8_t be_pad_636[0x1C];
						uint8_t sound_timer;
					};
					struct
					{
						uint8_t be_pad_637[0x1D];
						uint8_t off_screen;
					};
				};
			} bridge_fire;
		};
		struct
		{
			uint8_t be_pad_641[0x7E];
			struct
			{
				union
				{
					uint8_t state;
					struct
					{
						uint8_t be_pad_639[0x14];
						int16_t target_x;
					};
					struct
					{
						uint8_t be_pad_640[0x1A];
						int16_t target_y;
					};
				};
			} fireball_start;
		};
		struct
		{
			uint8_t be_pad_645[0x7E];
			struct
			{
				union
				{
					uint8_t state;
					struct
					{
						uint8_t be_pad_642[0x10];
						int16_t flight_timer;
					};
					struct
					{
						uint8_t be_pad_643[0x14];
						int16_t target_x;
					};
					struct
					{
						uint8_t be_pad_644[0x1A];
						int16_t target_y;
					};
				};
			} init_fireball_flight;
		};
		struct
		{
			uint8_t be_pad_650[0x7E];
			struct
			{
				union
				{
					int16_t pickup_delay;
					struct
					{
						uint8_t be_pad_646[0x8];
						int16_t projected_x_carry_int;
					};
					struct
					{
						uint8_t be_pad_647[0xE];
						uint16_t release_delay;
					};
					struct
					{
						uint8_t be_pad_648[0x12];
						int16_t lifetime;
					};
					struct
					{
						uint8_t be_pad_649[0x16];
						int32_t bounce_speed;
					};
				};
			} released_ring;
		};
		struct
		{
			uint8_t be_pad_652[0x7E];
			struct
			{
				union
				{
					uint16_t spawn_scroll_position;
					struct
					{
						uint8_t be_pad_651[0x12];
						uint16_t unused_glint_timer;
					};
				};
			} ring_spin;
		};
		struct
		{
			uint8_t be_pad_654[0x7E];
			struct
			{
				union
				{
					uint8_t state;
					struct
					{
						uint8_t be_pad_653[0x12];
						uint8_t off_screen;
					};
				};
			} rising_flame;
		};
		struct
		{
			uint8_t be_pad_657[0x7E];
			struct
			{
				union
				{
					uint16_t spawn_scroll_position;
					struct
					{
						uint8_t be_pad_655[0x10];
						uint16_t hover_height;
					};
					struct
					{
						uint8_t be_pad_656[0x12];
						uint16_t glint_timer;
					};
				};
			} row_ring;
		};
		struct
		{
			uint8_t be_pad_659[0x7E];
			struct
			{
				union
				{
					int16_t pickup_delay;
					struct
					{
						uint8_t be_pad_658[0x12];
						int16_t lifetime;
					};
				};
			} scattered_ring;
		};
		struct
		{
			uint8_t be_pad_660[0x7F];
			int8_t health;
		};
		struct
		{
			uint8_t be_pad_661[0x80];
			uint16_t var_90;
		};
		struct
		{
			uint8_t be_pad_662[0x80];
			uint8_t var_91;
		};
		struct
		{
			uint8_t be_pad_672[0x80];
			struct
			{
				union
				{
					int16_t wait_timer;
					struct
					{
						uint8_t be_pad_663[0x2];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_664[0x3];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_665[0x4];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_666[0x6];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_667[0x8];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_668[0xA];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_669[0xC];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_670[0xE];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_671[0x16];
						uint16_t hold_start_position;
					};
				};
			} fire_front;
		};
		struct
		{
			uint8_t be_pad_679[0x80];
			struct
			{
				union
				{
					int16_t wait_timer;
					struct
					{
						uint8_t be_pad_673[0x2];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_674[0x3];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_675[0x8];
						int16_t speed;
					};
					struct
					{
						uint8_t be_pad_676[0xE];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_677[0x14];
						int16_t travel;
					};
					struct
					{
						uint8_t be_pad_678[0x16];
						uint16_t hold_start_position;
					};
				};
			} geyser_line;
		};
		struct
		{
			uint8_t be_pad_684[0x80];
			struct
			{
				union
				{
					uint8_t silent_row;
					struct
					{
						uint8_t be_pad_680[0x6];
						uint16_t group_slot;
					};
					struct
					{
						uint8_t be_pad_681[0x12];
						int16_t depth_offset;
					};
					struct
					{
						uint8_t be_pad_682[0x18];
						uint16_t previous_member;
					};
					struct
					{
						uint8_t be_pad_683[0x1A];
						uint16_t normal_palette;
					};
				};
			} group_member;
		};
		struct
		{
			uint8_t be_pad_701[0x80];
			struct
			{
				union
				{
					int16_t wait_timer;
					struct
					{
						uint8_t be_pad_685[0x2];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_686[0x3];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_687[0x4];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_688[0x6];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_689[0x8];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_690[0xA];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_691[0xC];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_692[0xE];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_693[0x12];
						uint16_t record_flags;
					};
					struct
					{
						uint8_t be_pad_694[0x12];
						uint8_t last_dropper;
					};
					struct
					{
						uint8_t be_pad_695[0x13];
						uint8_t rides_platform;
					};
					struct
					{
						uint8_t be_pad_696[0x14];
						int16_t travel;
					};
					struct
					{
						uint8_t be_pad_697[0x16];
						uint16_t hold_start_position;
					};
					struct
					{
						uint8_t be_pad_698[0x18];
						int32_t platform_offset;
					};
					struct
					{
						uint8_t be_pad_699[0x18];
						int16_t platform_offset_int;
					};
					struct
					{
						uint8_t be_pad_700[0x1E];
						uint16_t finish_timer;
					};
				};
			} icicle_dropper;
		};
		struct
		{
			uint8_t be_pad_713[0x80];
			struct
			{
				union
				{
					int16_t wait_timer;
					struct
					{
						uint8_t be_pad_702[0x2];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_703[0x3];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_704[0x4];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_705[0x6];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_706[0x8];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_707[0xA];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_708[0xC];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_709[0xE];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_710[0x12];
						uint16_t unused_word;
					};
					struct
					{
						uint8_t be_pad_711[0x16];
						uint16_t hold_start_position;
					};
					struct
					{
						uint8_t be_pad_712[0x1B];
						uint8_t sound_timer;
					};
				};
			} lava_flow;
		};
		struct
		{
			uint8_t be_pad_724[0x80];
			struct
			{
				union
				{
					int16_t wait_timer;
					struct
					{
						uint8_t be_pad_714[0x2];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_715[0x3];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_716[0x4];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_717[0x6];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_718[0x8];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_719[0xA];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_720[0xC];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_721[0xE];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_722[0x14];
						uint16_t sound_timer;
					};
					struct
					{
						uint8_t be_pad_723[0x16];
						uint16_t hold_start_position;
					};
				};
			} propeller_machine;
		};
		struct
		{
			uint8_t be_pad_737[0x80];
			struct
			{
				union
				{
					int16_t wait_timer;
					struct
					{
						uint8_t be_pad_725[0x2];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_726[0x3];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_727[0x4];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_728[0x6];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_729[0x8];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_730[0xA];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_731[0xC];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_732[0xE];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_733[0x12];
						int32_t fixed_projected_x;
					};
					struct
					{
						uint8_t be_pad_734[0x12];
						int16_t projected_x_whole;
					};
					struct
					{
						uint8_t be_pad_735[0x14];
						uint16_t projected_x_fraction;
					};
					struct
					{
						uint8_t be_pad_736[0x16];
						uint16_t hold_start_position;
					};
				};
			} rising_saw;
		};
		struct
		{
			uint8_t be_pad_743[0x80];
			struct
			{
				union
				{
					uint32_t last_raft_speed;
					struct
					{
						uint8_t be_pad_738[0x4];
						int32_t last_raft_y;
					};
					struct
					{
						uint8_t be_pad_739[0x4];
						int16_t last_raft_y_int;
					};
					struct
					{
						uint8_t be_pad_740[0x8];
						uint32_t list_start;
					};
					struct
					{
						uint8_t be_pad_741[0xC];
						uint16_t end_position;
					};
					struct
					{
						uint8_t be_pad_742[0xE];
						uint32_t entry;
					};
				};
			} river_raft_spawner;
		};
		struct
		{
			uint8_t be_pad_753[0x80];
			struct
			{
				union
				{
					int16_t wait_timer;
					struct
					{
						uint8_t be_pad_744[0x2];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_745[0x3];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_746[0x4];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_747[0x6];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_748[0x8];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_749[0xA];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_750[0xC];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_751[0xE];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_752[0x16];
						uint16_t hold_start_position;
					};
				};
			} sand_block_leader;
		};
		struct
		{
			uint8_t be_pad_756[0x80];
			struct
			{
				union
				{
					uint32_t reached_top;
					struct
					{
						uint8_t be_pad_754[0x4];
						uint8_t sound_1e_timer;
					};
					struct
					{
						uint8_t be_pad_755[0x5];
						uint8_t sound_c_timer;
					};
				};
			} treadmill_gate_update;
		};
		struct
		{
			uint8_t be_pad_767[0x80];
			struct
			{
				union
				{
					int16_t wait_timer;
					struct
					{
						uint8_t be_pad_757[0x2];
						uint8_t hold_timer;
					};
					struct
					{
						uint8_t be_pad_758[0x3];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_759[0x4];
						int16_t saved_base_speed;
					};
					struct
					{
						uint8_t be_pad_760[0x6];
						int16_t saved_threshold;
					};
					struct
					{
						uint8_t be_pad_761[0x8];
						int16_t base_speed;
					};
					struct
					{
						uint8_t be_pad_762[0xA];
						uint16_t catch_up_factor;
					};
					struct
					{
						uint8_t be_pad_763[0xC];
						int16_t screen_threshold;
					};
					struct
					{
						uint8_t be_pad_764[0xE];
						uint32_t path;
					};
					struct
					{
						uint8_t be_pad_765[0x14];
						uint16_t sound_timer;
					};
					struct
					{
						uint8_t be_pad_766[0x16];
						uint16_t hold_start_position;
					};
				};
			} waterfall;
		};
		struct
		{
			uint8_t be_pad_772[0x81];
			struct
			{
				union
				{
					int8_t standing;
					struct
					{
						uint8_t be_pad_768[0x3];
						uint16_t side;
					};
					struct
					{
						uint8_t be_pad_769[0xD];
						int16_t base_y;
					};
					struct
					{
						uint8_t be_pad_770[0xF];
						int16_t base_x;
					};
					struct
					{
						uint8_t be_pad_771[0x11];
						int16_t depth_offset;
					};
				};
			} lava_column;
		};
		struct
		{
			uint8_t be_pad_773[0x82];
			uint8_t var_8F;
		};
		struct
		{
			uint8_t be_pad_777[0x82];
			struct
			{
				union
				{
					uint32_t height_offset;
					struct
					{
						uint8_t be_pad_774[0xC];
						uint16_t explode_delay;
					};
					struct
					{
						uint8_t be_pad_775[0xE];
						int8_t stretch_step;
					};
					struct
					{
						uint8_t be_pad_776[0x12];
						uint8_t den_number;
					};
				};
			} eel_segment;
		};
		struct
		{
			uint8_t be_pad_779[0x82];
			struct
			{
				union
				{
					uint16_t end_position;
					struct
					{
						uint8_t be_pad_778[0x2];
						int16_t travel;
					};
				};
			} ice_platform_leader;
		};
		struct
		{
			uint8_t be_pad_782[0x82];
			struct
			{
				union
				{
					uint32_t height_offset;
					struct
					{
						uint8_t be_pad_780[0xC];
						uint16_t wave_angle;
					};
					struct
					{
						uint8_t be_pad_781[0x14];
						uint16_t wave_amplitude;
					};
				};
			} place_eel_piece;
		};
		struct
		{
			uint8_t be_pad_787[0x82];
			struct
			{
				union
				{
					uint8_t hold_timer;
					struct
					{
						uint8_t be_pad_783[0x1];
						uint8_t holding_back;
					};
					struct
					{
						uint8_t be_pad_784[0xA];
						int16_t stopped_frames;
					};
					struct
					{
						uint8_t be_pad_785[0xC];
						int16_t frame_count;
					};
					struct
					{
						uint8_t be_pad_786[0xE];
						int16_t sound_timer;
					};
				};
			} spiked_press;
		};
		struct
		{
			uint8_t be_pad_788[0x83];
			uint8_t var_8E;
		};
		struct
		{
			uint8_t be_pad_789[0x84];
			uint16_t var_8C;
		};
		struct
		{
			uint8_t be_pad_793[0x84];
			struct
			{
				union
				{
					uint16_t triggered;
					struct
					{
						uint8_t be_pad_790[0xD];
						uint8_t over_pit;
					};
					struct
					{
						uint8_t be_pad_791[0x12];
						uint8_t on_platform;
					};
					struct
					{
						uint8_t be_pad_792[0x13];
						uint8_t variant;
					};
				};
			} crawler_head;
		};
		struct
		{
			uint8_t be_pad_799[0x84];
			struct
			{
				union
				{
					uint16_t draw_depth;
					struct
					{
						uint8_t be_pad_794[0x3];
						int8_t phase;
					};
					struct
					{
						uint8_t be_pad_795[0x4];
						int32_t zoom_speed;
					};
					struct
					{
						uint8_t be_pad_796[0x8];
						int32_t zoom;
					};
					struct
					{
						uint8_t be_pad_797[0x8];
						int16_t zoom_int;
					};
					struct
					{
						uint8_t be_pad_798[0xD];
						uint8_t scene_step_seen;
					};
				};
			} opening_machine;
		};
		struct
		{
			uint8_t be_pad_804[0x84];
			struct
			{
				union
				{
					uint16_t unscaled_hitbox_size_x;
					struct
					{
						uint8_t be_pad_800[0x4];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_801[0x6];
						uint16_t edge_zone;
					};
					struct
					{
						uint8_t be_pad_802[0x8];
						uint16_t open_position;
					};
					struct
					{
						uint8_t be_pad_803[0xC];
						uint16_t zoom_step;
					};
				};
			} rimmed_sinkhole;
		};
		struct
		{
			uint8_t be_pad_810[0x84];
			struct
			{
				union
				{
					uint16_t unscaled_hitbox_size_x;
					struct
					{
						uint8_t be_pad_805[0x2];
						int8_t unscaled_offset_y;
					};
					struct
					{
						uint8_t be_pad_806[0x3];
						int8_t unscaled_offset_x;
					};
					struct
					{
						uint8_t be_pad_807[0x4];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_808[0x8];
						uint16_t open_position;
					};
					struct
					{
						uint8_t be_pad_809[0xC];
						uint16_t zoom_step;
					};
				};
			} sinkhole;
		};
		struct
		{
			uint8_t be_pad_811[0x86];
			uint16_t var_8A;
		};
		struct
		{
			uint8_t be_pad_812[0x86];
			struct
			{
				union
				{
					int32_t projected_x_carry;
					int16_t projected_x_carry_int;
				};
			} move_object_projected;
		};
		struct
		{
			uint8_t be_pad_818[0x86];
			struct
			{
				union
				{
					int16_t depth_offset;
					struct
					{
						uint8_t be_pad_813[0x2];
						uint16_t unused_stage;
					};
					struct
					{
						uint8_t be_pad_814[0x5];
						uint8_t palette_timer;
					};
					struct
					{
						uint8_t be_pad_815[0x6];
						uint8_t palette_delay;
					};
					struct
					{
						uint8_t be_pad_816[0x7];
						uint8_t palette_index;
					};
					struct
					{
						uint8_t be_pad_817[0x8];
						uint32_t palette_list;
					};
				};
			} scenery_sprite;
		};
		struct
		{
			uint8_t be_pad_819[0x88];
			uint16_t draw_depth;
		};
		struct
		{
			uint8_t be_pad_821[0x88];
			struct
			{
				union
				{
					uint16_t draw_depth;
					struct
					{
						uint8_t be_pad_820[0x8];
						uint16_t copy_object;
					};
				};
			} clipped_copy_sprite;
		};
		struct
		{
			uint8_t be_pad_826[0x88];
			struct
			{
				union
				{
					uint16_t growth_rate_high;
					struct
					{
						uint8_t be_pad_822[0x2];
						int16_t growth_rate;
					};
					struct
					{
						uint8_t be_pad_823[0x4];
						uint16_t angle;
					};
					struct
					{
						uint8_t be_pad_824[0x6];
						uint16_t frame_phase;
					};
					struct
					{
						uint8_t be_pad_825[0x9];
						int8_t frame_index;
					};
				};
			} flame_jet;
		};
		struct
		{
			uint8_t be_pad_831[0x88];
			struct
			{
				union
				{
					uint16_t draw_depth;
					struct
					{
						uint8_t be_pad_827[0x4];
						int16_t shake_offset;
					};
					struct
					{
						uint8_t be_pad_828[0x6];
						int16_t shake_duration;
					};
					struct
					{
						uint8_t be_pad_829[0x8];
						uint8_t shake_timer;
					};
					struct
					{
						uint8_t be_pad_830[0x9];
						uint8_t state;
					};
				};
			} ice_floor_block;
		};
		struct
		{
			uint8_t be_pad_838[0x88];
			struct
			{
				union
				{
					uint16_t draw_depth;
					struct
					{
						uint8_t be_pad_832[0x4];
						uint16_t line_coordinate;
					};
					struct
					{
						uint8_t be_pad_833[0x7];
						uint8_t state;
					};
					struct
					{
						uint8_t be_pad_834[0x8];
						int16_t timer;
					};
					struct
					{
						uint8_t be_pad_835[0xA];
						uint16_t dropper_flags;
					};
					struct
					{
						uint8_t be_pad_836[0xA];
						uint8_t counts_goal;
					};
					struct
					{
						uint8_t be_pad_837[0xB];
						uint8_t rides_platform;
					};
				};
			} icicle_update;
		};
		struct
		{
			uint8_t be_pad_842[0x88];
			struct
			{
				union
				{
					uint32_t damage_script;
					struct
					{
						uint8_t be_pad_839[0x5];
						int8_t hit_count;
					};
					struct
					{
						uint8_t be_pad_840[0x6];
						uint16_t variant;
					};
					struct
					{
						uint8_t be_pad_841[0x9];
						int8_t appear_state;
					};
				};
			} ram_target;
		};
		struct
		{
			uint8_t be_pad_843[0x89];
			uint8_t var_88_low;
		};
		struct
		{
			uint8_t be_pad_844[0x8A];
			uint16_t var_86;
		};
		struct
		{
			uint8_t be_pad_848[0x8A];
			struct
			{
				union
				{
					uint16_t variant;
					struct
					{
						uint8_t be_pad_845[0x2];
						uint16_t draw_depth;
					};
					struct
					{
						uint8_t be_pad_846[0x4];
						uint16_t base_y;
					};
					struct
					{
						uint8_t be_pad_847[0x6];
						uint16_t base_x;
					};
				};
			} bubble_pop;
		};
		struct
		{
			uint8_t be_pad_851[0x8A];
			struct
			{
				union
				{
					uint16_t variant;
					struct
					{
						uint8_t be_pad_849[0x4];
						uint16_t base_y;
					};
					struct
					{
						uint8_t be_pad_850[0x6];
						uint16_t base_x;
					};
				};
			} bubble_start;
		};
		struct
		{
			uint8_t be_pad_854[0x8A];
			struct
			{
				union
				{
					uint16_t hop_timer;
					struct
					{
						uint8_t be_pad_852[0x4];
						uint16_t wobble_angle;
					};
					struct
					{
						uint8_t be_pad_853[0x6];
						int8_t path_write_index;
					};
				};
			} centipede;
		};
		struct
		{
			uint8_t be_pad_856[0x8A];
			struct
			{
				union
				{
					uint16_t hop_timer;
					struct
					{
						uint8_t be_pad_855[0x4];
						int16_t path_index;
					};
				};
			} centipede_segment;
		};
		struct
		{
			uint8_t be_pad_859[0x8A];
			struct
			{
				union
				{
					uint16_t hop_timer;
					struct
					{
						uint8_t be_pad_857[0x4];
						int16_t path_index;
					};
					struct
					{
						uint8_t be_pad_858[0xA];
						uint32_t segment_ahead;
					};
				};
			} centipede_tail;
		};
		struct
		{
			uint8_t be_pad_864[0x8A];
			struct
			{
				union
				{
					uint16_t beam_phase;
					struct
					{
						uint8_t be_pad_860[0x2];
						uint16_t flicker_phase;
					};
					struct
					{
						uint8_t be_pad_861[0x4];
						uint16_t step_timer;
					};
					struct
					{
						uint8_t be_pad_862[0x6];
						uint8_t frame_index;
					};
					struct
					{
						uint8_t be_pad_863[0x7];
						uint8_t step;
					};
				};
			} eggman_teleport;
		};
		struct
		{
			uint8_t be_pad_865[0x8A];
			struct
			{
				union
				{
					uint16_t time_left;
				};
			} flame_machine_init;
		};
		struct
		{
			uint8_t be_pad_868[0x8A];
			struct
			{
				union
				{
					int8_t copied_animation_timer;
					struct
					{
						uint8_t be_pad_866[0x1];
						uint8_t copied_animation_speed;
					};
					struct
					{
						uint8_t be_pad_867[0x2];
						int16_t cut_z;
					};
				};
			} grate_step_update;
		};
		struct
		{
			uint8_t be_pad_872[0x8A];
			struct
			{
				union
				{
					uint16_t which_flag;
					struct
					{
						uint8_t be_pad_869[0x2];
						uint16_t end_position;
					};
					struct
					{
						uint8_t be_pad_870[0x4];
						int16_t coordinate;
					};
					struct
					{
						uint8_t be_pad_871[0x7];
						uint8_t leader;
					};
				};
			} group_leader_hold;
		};
		struct
		{
			uint8_t be_pad_879[0x8A];
			struct
			{
				union
				{
					uint16_t part_3_frame;
					struct
					{
						uint8_t be_pad_873[0x2];
						int16_t part_3_count;
					};
					struct
					{
						uint8_t be_pad_874[0x4];
						int16_t frame_count;
					};
					struct
					{
						uint8_t be_pad_875[0x6];
						uint8_t bursting;
					};
					struct
					{
						uint8_t be_pad_876[0x7];
						int8_t burst_frame;
					};
					struct
					{
						uint8_t be_pad_877[0xC];
						uint8_t random_scatter;
					};
					struct
					{
						uint8_t be_pad_878[0xD];
						uint8_t ring_count;
					};
				};
			} snow_mound;
		};
		struct
		{
			uint8_t be_pad_881[0x8A];
			struct
			{
				union
				{
					int32_t spear_z;
					struct
					{
						uint8_t be_pad_880[0x4];
						uint16_t phase_timer;
					};
				};
			} spear_trap;
		};
		struct
		{
			uint8_t be_pad_886[0x8A];
			struct
			{
				union
				{
					uint16_t spin_step;
					struct
					{
						uint8_t be_pad_882[0x2];
						int16_t timer;
					};
					struct
					{
						uint8_t be_pad_883[0x4];
						uint16_t spin_angle;
					};
					struct
					{
						uint8_t be_pad_884[0x6];
						uint8_t self_copied_byte;
					};
					struct
					{
						uint8_t be_pad_885[0x7];
						int8_t frame_index;
					};
				};
			} whirlwind;
		};
		struct
		{
			uint8_t be_pad_890[0x8B];
			struct
			{
				union
				{
					uint8_t palette_timer;
					struct
					{
						uint8_t be_pad_887[0x1];
						uint8_t palette_delay;
					};
					struct
					{
						uint8_t be_pad_888[0x2];
						uint8_t palette_index;
					};
					struct
					{
						uint8_t be_pad_889[0x3];
						uint32_t palette_list;
					};
				};
			} animate_sign;
		};
		struct
		{
			uint8_t be_pad_894[0x8B];
			struct
			{
				union
				{
					uint8_t palette_timer;
					struct
					{
						uint8_t be_pad_891[0x1];
						uint8_t palette_delay;
					};
					struct
					{
						uint8_t be_pad_892[0x2];
						uint8_t palette_index;
					};
					struct
					{
						uint8_t be_pad_893[0x3];
						uint32_t palette_list;
					};
				};
			} cycle_part_palettes;
		};
		struct
		{
			uint8_t be_pad_898[0x8B];
			struct
			{
				union
				{
					uint8_t flash_timer;
					struct
					{
						uint8_t be_pad_895[0x1];
						uint8_t flash_period;
					};
					struct
					{
						uint8_t be_pad_896[0x2];
						uint8_t flash_on;
					};
					struct
					{
						uint8_t be_pad_897[0x3];
						uint32_t palette_list;
					};
				};
			} flash_hurt_palette;
		};
		struct
		{
			uint8_t be_pad_902[0x8B];
			struct
			{
				union
				{
					uint8_t palette_timer;
					struct
					{
						uint8_t be_pad_899[0x1];
						uint8_t palette_delay;
					};
					struct
					{
						uint8_t be_pad_900[0x2];
						uint8_t palette_index;
					};
					struct
					{
						uint8_t be_pad_901[0x3];
						uint32_t palette_list;
					};
				};
			} quicksand;
		};
		struct
		{
			uint8_t be_pad_906[0x8B];
			struct
			{
				union
				{
					uint8_t palette_timer;
					struct
					{
						uint8_t be_pad_903[0x1];
						uint8_t palette_delay;
					};
					struct
					{
						uint8_t be_pad_904[0x2];
						uint8_t palette_index;
					};
					struct
					{
						uint8_t be_pad_905[0x3];
						uint32_t palette_list;
					};
				};
			} screen_sign;
		};
		struct
		{
			uint8_t be_pad_907[0x8C];
			uint16_t var_84;
		};
		struct
		{
			uint8_t be_pad_908[0x8C];
			uint8_t var_85;
		};
		struct
		{
			uint8_t be_pad_909[0x8C];
			struct
			{
				union
				{
					uint16_t draw_depth;
				};
			} bubble_near_parent_update;
		};
		struct
		{
			uint8_t be_pad_910[0x8C];
			struct
			{
				union
				{
					uint16_t draw_depth;
				};
			} bubble_update;
		};
		struct
		{
			uint8_t be_pad_914[0x8C];
			struct
			{
				union
				{
					int32_t row_projected_y;
					struct
					{
						uint8_t be_pad_911[0x4];
						int16_t rows_left;
					};
					struct
					{
						uint8_t be_pad_912[0x6];
						int32_t row_projected_x;
					};
					struct
					{
						uint8_t be_pad_913[0x6];
						int16_t row_projected_x_whole;
					};
				};
			} build_grate_steps;
		};
		struct
		{
			uint8_t be_pad_917[0x8C];
			struct
			{
				union
				{
					uint16_t spiral_speed;
					struct
					{
						uint8_t be_pad_915[0x2];
						uint16_t angle;
					};
					struct
					{
						uint8_t be_pad_916[0x4];
						uint8_t lifted;
					};
				};
			} cactus;
		};
		struct
		{
			uint8_t be_pad_921[0x8C];
			struct
			{
				union
				{
					uint16_t lifetime;
					struct
					{
						uint8_t be_pad_918[0x2];
						uint16_t frame_timer;
					};
					struct
					{
						uint8_t be_pad_919[0x4];
						int8_t last_frame;
					};
					struct
					{
						uint8_t be_pad_920[0x5];
						int8_t frame_index;
					};
				};
			} debris;
		};
		struct
		{
			uint8_t be_pad_923[0x8C];
			struct
			{
				union
				{
					int16_t slide_y;
					struct
					{
						uint8_t be_pad_922[0x5];
						uint8_t step;
					};
				};
			} draw_eggman_booth;
		};
		struct
		{
			uint8_t be_pad_929[0x8C];
			struct
			{
				union
				{
					uint16_t frame_timer;
					struct
					{
						uint8_t be_pad_924[0x2];
						uint16_t explode_delay;
					};
					struct
					{
						uint8_t be_pad_925[0x4];
						int8_t stretch_step;
					};
					struct
					{
						uint8_t be_pad_926[0x5];
						int8_t frame_index;
					};
					struct
					{
						uint8_t be_pad_927[0x8];
						uint8_t den_number;
					};
					struct
					{
						uint8_t be_pad_928[0x9];
						uint8_t facing;
					};
				};
			} eel_head;
		};
		struct
		{
			uint8_t be_pad_932[0x8C];
			struct
			{
				union
				{
					int16_t slide_y;
					struct
					{
						uint8_t be_pad_930[0x2];
						int16_t step_timer;
					};
					struct
					{
						uint8_t be_pad_931[0x5];
						uint8_t step;
					};
				};
			} eggman_booth;
		};
		struct
		{
			uint8_t be_pad_936[0x8C];
			struct
			{
				union
				{
					uint16_t talk_timer;
					struct
					{
						uint8_t be_pad_933[0x2];
						uint16_t step_timer;
					};
					struct
					{
						uint8_t be_pad_934[0x4];
						uint8_t phase;
					};
					struct
					{
						uint8_t be_pad_935[0x5];
						int8_t step;
					};
				};
			} eggman_scene;
		};
		struct
		{
			uint8_t be_pad_938[0x8C];
			struct
			{
				union
				{
					uint32_t script;
					struct
					{
						uint8_t be_pad_937[0x4];
						int16_t frame_count;
					};
				};
			} eggman_speech;
		};
		struct
		{
			uint8_t be_pad_943[0x8C];
			struct
			{
				union
				{
					uint16_t draw_offset_y;
					struct
					{
						uint8_t be_pad_939[0x2];
						uint16_t frame_toggle;
					};
					struct
					{
						uint8_t be_pad_940[0x4];
						int16_t frame_index_word;
					};
					struct
					{
						uint8_t be_pad_941[0x4];
						int8_t last_frame;
					};
					struct
					{
						uint8_t be_pad_942[0x5];
						int8_t frame_index;
					};
				};
			} electric_pole;
		};
		struct
		{
			uint8_t be_pad_946[0x8C];
			struct
			{
				union
				{
					uint16_t end_position;
					struct
					{
						uint8_t be_pad_944[0x2];
						int16_t spawn_timer;
					};
					struct
					{
						uint8_t be_pad_945[0x4];
						uint8_t travel_direction;
					};
				};
			} ember_emitter;
		};
		struct
		{
			uint8_t be_pad_950[0x8C];
			struct
			{
				union
				{
					int16_t pause_timer;
					struct
					{
						uint8_t be_pad_947[0x2];
						uint16_t frame_phase;
					};
					struct
					{
						uint8_t be_pad_948[0x4];
						int8_t frame_index;
					};
					struct
					{
						uint8_t be_pad_949[0x5];
						uint8_t frame;
					};
				};
			} flame_machine_back_wall;
		};
		struct
		{
			uint8_t be_pad_952[0x8C];
			struct
			{
				union
				{
					uint16_t flash_timer;
					struct
					{
						uint8_t be_pad_951[0x4];
						uint8_t flash_step;
					};
				};
			} flash_mine_palette;
		};
		struct
		{
			uint8_t be_pad_955[0x8C];
			struct
			{
				union
				{
					int32_t row_projected_y;
					struct
					{
						uint8_t be_pad_953[0x4];
						int16_t rows_left;
					};
					struct
					{
						uint8_t be_pad_954[0x6];
						int16_t row_projected_x;
					};
				};
			} grate_steps;
		};
		struct
		{
			uint8_t be_pad_962[0x8C];
			struct
			{
				union
				{
					uint16_t dust_timer;
					struct
					{
						uint8_t be_pad_956[0x2];
						int16_t frame_count;
					};
					struct
					{
						uint8_t be_pad_957[0x4];
						int8_t rise_limit;
					};
					struct
					{
						uint8_t be_pad_958[0x5];
						int8_t frame_index;
					};
					struct
					{
						uint8_t be_pad_959[0x8];
						uint8_t ring_count;
					};
					struct
					{
						uint8_t be_pad_960[0x9];
						uint8_t flipped;
					};
					struct
					{
						uint8_t be_pad_961[0xB];
						uint8_t last_health;
					};
				};
			} metal_wall;
		};
		struct
		{
			uint8_t be_pad_966[0x8C];
			struct
			{
				union
				{
					int16_t hold_timer;
					struct
					{
						uint8_t be_pad_963[0x3];
						uint8_t rows_remove_pad;
					};
					struct
					{
						uint8_t be_pad_964[0x4];
						uint8_t rows_remove;
					};
					struct
					{
						uint8_t be_pad_965[0x5];
						uint8_t rows_animate;
					};
				};
			} ranking_display;
		};
		struct
		{
			uint8_t be_pad_970[0x8C];
			struct
			{
				union
				{
					uint16_t twinkle_delay;
					struct
					{
						uint8_t be_pad_967[0x2];
						int16_t frame_count;
					};
					struct
					{
						uint8_t be_pad_968[0x4];
						uint8_t breaking;
					};
					struct
					{
						uint8_t be_pad_969[0x5];
						int8_t break_frame;
					};
				};
			} rock_wall;
		};
		struct
		{
			uint8_t be_pad_972[0x8C];
			struct
			{
				union
				{
					int16_t frame_index;
					struct
					{
						uint8_t be_pad_971[0x2];
						uint16_t lifetime;
					};
				};
			} sand_puff;
		};
		struct
		{
			uint8_t be_pad_973[0x8C];
			struct
			{
				union
				{
					int16_t cut_z;
				};
			} spawn_grate_step_debris;
		};
		struct
		{
			uint8_t be_pad_974[0x8D];
			uint8_t var_84_low;
		};
		struct
		{
			uint8_t be_pad_976[0x8D];
			struct
			{
				union
				{
					int8_t pieces_left;
					struct
					{
						uint8_t be_pad_975[0x1];
						uint32_t fragment;
					};
				};
			} door_wall;
		};
		struct
		{
			uint8_t be_pad_977[0x8D];
			struct
			{
				union
				{
					uint8_t unused_state;
				};
			} river_raft_foam;
		};
		struct
		{
			uint8_t be_pad_978[0x8E];
			uint16_t var_82;
		};
		struct
		{
			uint8_t be_pad_979[0x8E];
			uint8_t var_83;
		};
		struct
		{
			uint8_t be_pad_981[0x8E];
			struct
			{
				union
				{
					uint16_t frame_timer;
					struct
					{
						uint8_t be_pad_980[0x3];
						int8_t frame_index;
					};
				};
			} breakable_panel;
		};
		struct
		{
			uint8_t be_pad_983[0x8E];
			struct
			{
				union
				{
					uint16_t frame_timer;
					struct
					{
						uint8_t be_pad_982[0x3];
						int8_t frame_index;
					};
				};
			} bubble_column;
		};
		struct
		{
			uint8_t be_pad_986[0x8E];
			struct
			{
				union
				{
					uint16_t hover_height;
					struct
					{
						uint8_t be_pad_984[0x2];
						uint8_t glint_timer_high;
					};
					struct
					{
						uint8_t be_pad_985[0x3];
						uint8_t glint_timer;
					};
				};
			} carried_ring;
		};
		struct
		{
			uint8_t be_pad_987[0x8E];
			struct
			{
				union
				{
					int16_t path_index;
				};
			} centipede_follow_path;
		};
		struct
		{
			uint8_t be_pad_988[0x8E];
			struct
			{
				union
				{
					uint32_t palette_list;
				};
			} check_player;
		};
		struct
		{
			uint8_t be_pad_991[0x8E];
			struct
			{
				union
				{
					uint16_t frame_timer;
					struct
					{
						uint8_t be_pad_989[0x2];
						uint16_t frame_index_word;
					};
					struct
					{
						uint8_t be_pad_990[0x3];
						int8_t frame_index;
					};
				};
			} checker_pad;
		};
		struct
		{
			uint8_t be_pad_993[0x8E];
			struct
			{
				union
				{
					int16_t roll_out_timer;
					uint8_t off_screen;
					struct
					{
						uint8_t be_pad_992[0x3];
						uint8_t state;
					};
				};
			} door_roller;
		};
		struct
		{
			uint8_t be_pad_995[0x8E];
			struct
			{
				union
				{
					int16_t roll_out_timer;
					struct
					{
						uint8_t be_pad_994[0x3];
						uint8_t state;
					};
				};
			} door_roller_roll_out;
		};
		struct
		{
			uint8_t be_pad_998[0x8E];
			struct
			{
				union
				{
					uint32_t path;
					struct
					{
						uint8_t be_pad_996[0x4];
						uint16_t dropper_flags;
					};
					struct
					{
						uint8_t be_pad_997[0x5];
						uint8_t rides_platform;
					};
				};
			} drop_icicle_row;
		};
		struct
		{
			uint8_t be_pad_1004[0x8E];
			struct
			{
				union
				{
					uint16_t pause_timer;
					struct
					{
						uint8_t be_pad_999[0x2];
						int8_t stretch_step;
					};
					struct
					{
						uint8_t be_pad_1000[0x3];
						uint8_t pausing;
					};
					struct
					{
						uint8_t be_pad_1001[0x7];
						int8_t piece_count;
					};
					struct
					{
						uint8_t be_pad_1002[0x8];
						uint8_t den_number;
					};
					struct
					{
						uint8_t be_pad_1003[0x9];
						uint8_t facing;
					};
				};
			} eel_anchor;
		};
		struct
		{
			uint8_t be_pad_1006[0x8E];
			struct
			{
				union
				{
					uint16_t frame_timer;
					struct
					{
						uint8_t be_pad_1005[0x3];
						int8_t frame_index;
					};
				};
			} eel_den;
		};
		struct
		{
			uint8_t be_pad_1009[0x8E];
			struct
			{
				union
				{
					uint16_t frame_timer;
					struct
					{
						uint8_t be_pad_1007[0x2];
						int8_t stretch_step;
					};
					struct
					{
						uint8_t be_pad_1008[0x3];
						int8_t frame_index;
					};
				};
			} eel_piece;
		};
		struct
		{
			uint8_t be_pad_1012[0x8E];
			struct
			{
				union
				{
					uint16_t frame_toggle;
					struct
					{
						uint8_t be_pad_1010[0x2];
						int8_t last_frame;
					};
					struct
					{
						uint8_t be_pad_1011[0x3];
						int8_t frame_index;
					};
				};
			} explode_object;
		};
		struct
		{
			uint8_t be_pad_1015[0x8E];
			struct
			{
				union
				{
					uint16_t frame_toggle;
					struct
					{
						uint8_t be_pad_1013[0x2];
						int8_t last_frame;
					};
					struct
					{
						uint8_t be_pad_1014[0x3];
						int8_t frame_index;
					};
				};
			} explosion;
		};
		struct
		{
			uint8_t be_pad_1017[0x8E];
			struct
			{
				union
				{
					uint16_t frame_toggle;
					struct
					{
						uint8_t be_pad_1016[0x3];
						uint8_t frame_index;
					};
				};
			} flame_machine_flame;
		};
		struct
		{
			uint8_t be_pad_1018[0x8E];
			struct
			{
				union
				{
					uint32_t palette_list;
				};
			} follow_player_path;
		};
		struct
		{
			uint8_t be_pad_1019[0x8E];
			struct
			{
				union
				{
					uint16_t draw_depth;
				};
			} geyser_erupt;
		};
		struct
		{
			uint8_t be_pad_1021[0x8E];
			struct
			{
				union
				{
					uint32_t next_trigger;
					struct
					{
						uint8_t be_pad_1020[0x2];
						uint16_t next_trigger_low;
					};
				};
			} group_slot_trigger;
		};
		struct
		{
			uint8_t be_pad_1022[0x8E];
			struct
			{
				union
				{
					uint32_t next_press;
				};
			} how_to_play_button_hand;
		};
		struct
		{
			uint8_t be_pad_1027[0x8E];
			struct
			{
				union
				{
					uint16_t step_timer;
					struct
					{
						uint8_t be_pad_1023[0x2];
						int8_t last_step;
					};
					struct
					{
						uint8_t be_pad_1024[0x3];
						int8_t step;
					};
					struct
					{
						uint8_t be_pad_1025[0x8];
						uint8_t step_duration_index;
					};
					struct
					{
						uint8_t be_pad_1026[0x9];
						uint8_t cube_speed_index;
					};
				};
			} ice_launcher;
		};
		struct
		{
			uint8_t be_pad_1029[0x8E];
			struct
			{
				union
				{
					uint16_t timer;
					struct
					{
						uint8_t be_pad_1028[0x3];
						int8_t frame_index;
					};
				};
			} mine;
		};
		struct
		{
			uint8_t be_pad_1031[0x8E];
			struct
			{
				union
				{
					uint16_t frame_timer;
					struct
					{
						uint8_t be_pad_1030[0x3];
						int8_t frame_index;
					};
				};
			} mine_splash;
		};
		struct
		{
			uint8_t be_pad_1032[0x8E];
			struct
			{
				union
				{
					int16_t pause_timer;
				};
			} ranking_title;
		};
		struct
		{
			uint8_t be_pad_1036[0x8E];
			struct
			{
				union
				{
					int16_t frame_count;
					struct
					{
						uint8_t be_pad_1033[0x2];
						uint8_t crumbling;
					};
					struct
					{
						uint8_t be_pad_1034[0x3];
						int8_t crumble_frame;
					};
					struct
					{
						uint8_t be_pad_1035[0x9];
						uint8_t ring_count;
					};
				};
			} sand_rock;
		};
		struct
		{
			uint8_t be_pad_1038[0x8E];
			struct
			{
				union
				{
					uint16_t radius_x4;
					struct
					{
						uint8_t be_pad_1037[0x2];
						uint16_t end_position;
					};
				};
			} scene_object_view;
		};
		struct
		{
			uint8_t be_pad_1040[0x8E];
			struct
			{
				union
				{
					uint16_t frame_timer;
					struct
					{
						uint8_t be_pad_1039[0x3];
						int8_t frame_index;
					};
				};
			} shaking_block;
		};
		struct
		{
			uint8_t be_pad_1041[0x8E];
			struct
			{
				union
				{
					uint16_t open_delay;
				};
			} sliding_door;
		};
		struct
		{
			uint8_t be_pad_1043[0x8E];
			struct
			{
				union
				{
					uint16_t pause_timer;
					struct
					{
						uint8_t be_pad_1042[0x2];
						int8_t bounce_count;
					};
				};
			} spike_gate_beam;
		};
		struct
		{
			uint8_t be_pad_1046[0x8E];
			struct
			{
				union
				{
					uint16_t frame_timer;
					struct
					{
						uint8_t be_pad_1044[0x2];
						uint8_t frame_index_high;
					};
					struct
					{
						uint8_t be_pad_1045[0x3];
						int8_t frame_index;
					};
				};
			} static_triangle;
		};
		struct
		{
			uint8_t be_pad_1047[0x8E];
			struct
			{
				union
				{
					uint32_t player_block;
				};
			} trap;
		};
		struct
		{
			uint8_t be_pad_1049[0x8E];
			struct
			{
				union
				{
					uint16_t stroke_timer;
					struct
					{
						uint8_t be_pad_1048[0x3];
						uint8_t stroke_step;
					};
				};
			} turtle;
		};
		struct
		{
			uint8_t be_pad_1051[0x8E];
			struct
			{
				union
				{
					uint16_t frame_timer;
					struct
					{
						uint8_t be_pad_1050[0x3];
						uint8_t frame_step;
					};
				};
			} wall_pad;
		};
		struct
		{
			uint8_t be_pad_1053[0x8E];
			struct
			{
				union
				{
					uint16_t frame_timer;
					struct
					{
						uint8_t be_pad_1052[0x3];
						uint8_t frame_index;
					};
				};
			} white_puff;
		};
		struct
		{
			uint8_t be_pad_1054[0x8F];
			uint8_t var_82_low;
		};
		struct
		{
			uint8_t be_pad_1056[0x8F];
			struct
			{
				union
				{
					int8_t pause_timer;
					struct
					{
						uint8_t be_pad_1055[0x1];
						uint8_t step;
					};
				};
			} how_to_play_trackball_hand;
		};
		struct
		{
			uint8_t be_pad_1057[0x8F];
			struct
			{
				union
				{
					uint8_t state;
				};
			} ice_block;
		};
		struct
		{
			uint8_t be_pad_1058[0x8F];
			struct
			{
				union
				{
					uint8_t state;
				};
			} saw_shaft_base_draw;
		};
		struct
		{
			uint8_t be_pad_1060[0x8F];
			struct
			{
				union
				{
					uint8_t state;
					struct
					{
						uint8_t be_pad_1059[0x1];
						int16_t next_step_z;
					};
				};
			} saw_shaft_update;
		};
		struct
		{
			uint8_t be_pad_1061[0x90];
			uint8_t var_81;
		};
		struct
		{
			uint8_t be_pad_1062[0x90];
			struct
			{
				union
				{
					uint16_t draw_depth;
				};
			} board_prop;
		};
		struct
		{
			uint8_t be_pad_1063[0x90];
			struct
			{
				union
				{
					int16_t wait_timer;
				};
			} boulder;
		};
		struct
		{
			uint8_t be_pad_1064[0x90];
			struct
			{
				union
				{
					int16_t wait_timer;
				};
			} brick_dust;
		};
		struct
		{
			uint8_t be_pad_1066[0x90];
			struct
			{
				union
				{
					uint8_t no_second_sprite;
					struct
					{
						uint8_t be_pad_1065[0x1];
						uint8_t invisible;
					};
				};
			} build_wall_parts;
		};
		struct
		{
			uint8_t be_pad_1067[0x90];
			struct
			{
				union
				{
					uint16_t end_position;
				};
			} chaser_back_zone;
		};
		struct
		{
			uint8_t be_pad_1071[0x90];
			struct
			{
				union
				{
					int8_t stretch_step;
					struct
					{
						uint8_t be_pad_1068[0x4];
						uint8_t wave_step;
					};
					struct
					{
						uint8_t be_pad_1069[0x5];
						uint8_t piece_count;
					};
					struct
					{
						uint8_t be_pad_1070[0x7];
						uint8_t facing;
					};
				};
			} eel_init;
		};
		struct
		{
			uint8_t be_pad_1072[0x90];
			struct
			{
				union
				{
					int16_t flame_timer;
				};
			} fire_trench_start;
		};
		struct
		{
			uint8_t be_pad_1073[0x90];
			struct
			{
				union
				{
					int16_t flame_timer;
				};
			} fire_trench_update;
		};
		struct
		{
			uint8_t be_pad_1075[0x90];
			struct
			{
				union
				{
					uint8_t fallen;
					struct
					{
						uint8_t be_pad_1074[0x1];
						uint8_t handle_index;
					};
				};
			} handle_rod_post;
		};
		struct
		{
			uint8_t be_pad_1076[0x90];
			struct
			{
				union
				{
					int16_t blocks_left;
				};
			} ice_block_row;
		};
		struct
		{
			uint8_t be_pad_1077[0x90];
			struct
			{
				union
				{
					int16_t next_depth;
				};
			} icicle_cracks;
		};
		struct
		{
			uint8_t be_pad_1078[0x90];
			struct
			{
				union
				{
					uint8_t sprung;
				};
			} lid_trap;
		};
		struct
		{
			uint8_t be_pad_1079[0x90];
			struct
			{
				union
				{
					uint16_t last_spawn_position;
				};
			} railing_spawner;
		};
		struct
		{
			uint8_t be_pad_1080[0x90];
			struct
			{
				union
				{
					int16_t limit;
				};
			} roller_back_zone;
		};
		struct
		{
			uint8_t be_pad_1081[0x90];
			struct
			{
				union
				{
					uint16_t end_position;
				};
			} scene_anchor;
		};
		struct
		{
			uint8_t be_pad_1082[0x90];
			struct
			{
				union
				{
					uint16_t end_position;
				};
			} scene_carrier;
		};
		struct
		{
			uint8_t be_pad_1083[0x90];
			struct
			{
				union
				{
					int16_t wait_timer;
				};
			} spawn_group_leader;
		};
		struct
		{
			uint8_t be_pad_1084[0x90];
			struct
			{
				union
				{
					uint16_t draw_depth;
				};
			} stuck_effect;
		};
		struct
		{
			uint8_t be_pad_1085[0x91];
			uint8_t var_80;
		};
		struct
		{
			uint8_t be_pad_1086[0x91];
			struct
			{
				union
				{
					uint8_t sink_step;
				};
			} animate_sinking_mine;
		};
		struct
		{
			uint8_t be_pad_1087[0x91];
			struct
			{
				union
				{
					uint8_t shown_seconds;
				};
			} character_select_countdown;
		};
		struct
		{
			uint8_t be_pad_1088[0x91];
			struct
			{
				union
				{
					int8_t frame_index;
				};
			} draw_breakable_panel;
		};
		struct
		{
			uint8_t be_pad_1089[0x91];
			struct
			{
				union
				{
					int8_t flicker_timer;
				};
			} shadow;
		};
		struct
		{
			uint8_t be_pad_1090[0x91];
			struct
			{
				union
				{
					uint8_t belt_phase;
				};
			} treadmill_update;
		};
		struct
		{
			uint8_t be_pad_1091[0x92];
			uint16_t var_96;
		};
		struct
		{
			uint8_t be_pad_1093[0x92];
			struct
			{
				union
				{
					int32_t fixed_projected_x;
					int16_t projected_x_whole;
					struct
					{
						uint8_t be_pad_1092[0x2];
						uint16_t projected_x_fraction;
					};
				};
			} build_saw_shaft_base;
		};
		struct
		{
			uint8_t be_pad_1095[0x92];
			struct
			{
				union
				{
					int32_t fixed_projected_x;
					int16_t projected_x_whole;
					struct
					{
						uint8_t be_pad_1094[0x2];
						uint16_t projected_x_fraction;
					};
				};
			} grate_step_debris_view;
		};
		struct
		{
			uint8_t be_pad_1096[0x92];
			struct
			{
				union
				{
					int16_t depth_offset;
				};
			} player_effect;
		};
		struct
		{
			uint8_t be_pad_1097[0x92];
			struct
			{
				union
				{
					int16_t depth_offset;
				};
			} sand_face;
		};
		struct
		{
			uint8_t be_pad_1098[0x92];
			struct
			{
				union
				{
					int16_t depth_offset;
				};
			} sink_swirl;
		};
		struct
		{
			uint8_t be_pad_1099[0x92];
			struct
			{
				union
				{
					int16_t depth_offset;
				};
			} sinking_effect;
		};
		struct
		{
			uint8_t be_pad_1101[0x92];
			struct
			{
				union
				{
					int16_t depth_offset;
					struct
					{
						uint8_t be_pad_1100[0x5];
						uint8_t takes_slot;
					};
				};
			} spawn_lava_column;
		};
		struct
		{
			uint8_t be_pad_1102[0x92];
			struct
			{
				union
				{
					int16_t depth_offset;
				};
			} stone_block;
		};
		struct
		{
			uint8_t be_pad_1103[0x94];
			uint16_t spawn_arg_2;
		};
		struct
		{
			uint8_t be_pad_1104[0x94];
			uint8_t spawn_arg_2_high;
		};
		struct
		{
			uint8_t be_pad_1107[0x94];
			struct
			{
				union
				{
					uint8_t arc_phase;
					struct
					{
						uint8_t be_pad_1105[0x1];
						uint8_t row_direction;
					};
					struct
					{
						uint8_t be_pad_1106[0x3];
						uint8_t extra_posts;
					};
				};
			} fence_post;
		};
		struct
		{
			uint8_t be_pad_1108[0x95];
			uint8_t spawn_arg_2_low;
		};
		struct
		{
			uint8_t be_pad_1109[0x96];
			uint16_t spawn_arg_1;
		};
		struct
		{
			uint8_t be_pad_1110[0x96];
			uint8_t spawn_arg_1_high;
		};
		struct
		{
			uint8_t be_pad_1111[0x97];
			uint8_t spawn_arg_1_low;
		};
		struct
		{
			uint8_t be_pad_1112[0x98];
			uint16_t var_9A;
		};
		struct
		{
			uint8_t be_pad_1113[0x99];
			uint8_t player;
		};
		struct
		{
			uint8_t be_pad_1114[0x9A];
			uint16_t var_98;
		};
		struct
		{
			uint8_t be_pad_1115[0x9A];
			uint8_t var_99;
		};
		struct
		{
			uint8_t be_pad_1116[0x9C];
			uint32_t next_handler;
		};
	};
};
#else
struct object
{
	union
	{
		uint32_t credit_part_slot;
		uint16_t draw_next;
		struct
		{
			uint8_t pad_00[0x2];
			uint16_t sprite_flags;
		};
	};
	union
	{
		uint32_t part_list;
		uint16_t sprite_frame;
		struct
		{
			uint8_t pad_04[0x2];
			uint16_t sprite_palette;
		};
	};
	uint16_t sprite_scale;
	uint16_t sprite_layer;
	int16_t screen_y;
	int16_t screen_x;
	union
	{
		struct
		{
			union
			{
				uint16_t hitbox_size_x;
				uint8_t shadow_blink;
			};
			union
			{
				uint16_t hitbox_size_y;
				int8_t hitbox_centre_x;
				struct
				{
					uint8_t pad_12[0x1];
					int8_t hitbox_centre_y;
				};
			};
			int16_t anchor_x;
			int16_t anchor_y;
			int16_t sprite_height;
			int16_t sprite_width;
			union
			{
				uint32_t handler;
				uint16_t handler_low;
				struct
				{
					uint8_t pad_1C[0x2];
					uint16_t handler_high;
				};
			};
			uint16_t previous;
			uint16_t next;
			union
			{
				uint16_t direction;
				uint8_t direction_low;
				struct
				{
					uint8_t pad_24[0x1];
					uint8_t direction_high;
				};
			};
			union
			{
				uint16_t parent;
				struct
				{
					uint8_t pad_26[0x1];
					int8_t hud_anim_timer;
				};
			};
			union
			{
				uint32_t hud_anim;
				uint16_t child;
				struct
				{
					uint8_t pad_28[0x2];
					union
					{
						int16_t projected_x;
						uint8_t letter_fraction;
						struct
						{
							uint8_t pad_2A[0x1];
							int8_t letter_code;
						};
					};
				};
			};
			union
			{
				int32_t projected_y;
				int8_t hud_anim_repeats;
				uint16_t projected_y_fraction;
				struct
				{
					uint8_t pad_2C[0x1];
					int8_t piece_frame;
					union
					{
						int16_t projected_y_int;
						uint8_t piece_value;
					};
				};
			};
			union
			{
				uint32_t flags;
				uint8_t flags_low_byte;
				uint16_t flags_low;
				struct
				{
					uint8_t pad_30[0x1];
					uint8_t step;
					int16_t timer;
				};
			};
			union
			{
				int32_t speed_x;
				uint8_t speed_x_low_byte;
				uint16_t speed_x_fraction;
				struct
				{
					uint8_t pad_34[0x2];
					int16_t speed_x_int;
				};
			};
			union
			{
				int32_t speed_y;
				uint16_t speed_y_fraction;
				struct
				{
					uint8_t pad_38[0x2];
					int16_t speed_y_int;
				};
			};
			union
			{
				int32_t speed_z;
				uint16_t speed_z_fraction;
				struct
				{
					uint8_t pad_3C[0x2];
					int16_t speed_z_int;
				};
			};
			union
			{
				int32_t z;
				uint16_t z_fraction;
				struct
				{
					uint8_t pad_40[0x2];
					int16_t z_int;
				};
			};
			uint8_t animation_speed;
			int8_t animation_timer;
			uint8_t animation_frame;
			uint8_t kind;
			uint32_t animation;
			union
			{
				int32_t x;
				uint16_t x_fraction;
				struct
				{
					uint8_t pad_4C[0x2];
					int16_t x_int;
				};
			};
			union
			{
				int32_t y;
				uint16_t y_fraction;
				struct
				{
					uint8_t pad_50[0x2];
					int16_t y_int;
				};
			};
			union
			{
				int32_t floor_z;
				uint16_t floor_z_fraction;
				struct
				{
					uint8_t pad_54[0x2];
					int16_t floor_z_int;
				};
			};
			union
			{
				int32_t previous_floor_z;
				uint16_t previous_floor_z_fraction;
				struct
				{
					uint8_t pad_58[0x2];
					int16_t previous_floor_z_int;
				};
			};
			int32_t floor_block;
			union
			{
				int32_t previous_floor_block;
				struct
				{
					uint8_t pad_60[0x2];
					uint16_t cycle_count;
				};
			};
			int8_t sprite_offset_x;
			int8_t sprite_offset_y;
			union
			{
				uint16_t hitbox_height;
				struct
				{
					uint8_t pad_66[0x1];
					uint8_t tally_gets_bonus;
				};
			};
			uint16_t hit_list_next;
			union
			{
				uint16_t touched_by;
				uint8_t tally_character;
			};
			int16_t touch_distance;
			union
			{
				int32_t speed;
				uint8_t member_state;
				uint16_t speed_fraction;
				struct
				{
					uint8_t pad_6E[0x1];
					uint8_t member_number;
					int16_t speed_int;
				};
			};
			uint16_t platform_list_next;
			uint16_t platform;
			uint8_t floor_slope;
			uint8_t floor_type;
			uint16_t wall;
			uint16_t floor_attribute;
			int8_t hitbox_offset_x;
			int8_t hitbox_offset_y;
			int8_t health;
			uint8_t var_7F;
			uint8_t var_80;
			uint8_t var_81;
			union
			{
				uint16_t var_82;
				uint8_t var_82_low;
				struct
				{
					uint8_t pad_82[0x1];
					uint8_t var_83;
				};
			};
			union
			{
				uint16_t var_84;
				uint8_t var_84_low;
				struct
				{
					uint8_t pad_84[0x1];
					uint8_t var_85;
				};
			};
			uint16_t var_86;
			union
			{
				uint16_t draw_depth;
				uint8_t var_88_low;
			};
			uint16_t var_8A;
			uint16_t var_8C;
			uint8_t var_8E;
			uint8_t var_8F;
			union
			{
				uint16_t var_90;
				struct
				{
					uint8_t pad_90[0x1];
					uint8_t var_91;
				};
			};
			union
			{
				uint16_t spawn_arg_1;
				uint8_t spawn_arg_1_low;
				struct
				{
					uint8_t pad_92[0x1];
					uint8_t spawn_arg_1_high;
				};
			};
			union
			{
				uint16_t spawn_arg_2;
				uint8_t spawn_arg_2_low;
				struct
				{
					uint8_t pad_94[0x1];
					uint8_t spawn_arg_2_high;
				};
			};
			uint16_t var_96;
			union
			{
				uint16_t var_98;
				struct
				{
					uint8_t pad_98[0x1];
					uint8_t var_99;
				};
			};
			union
			{
				uint16_t var_9A;
				uint8_t player;
			};
			uint32_t next_handler;
		};
		struct
		{
			uint8_t pad_10[0x22];
			int16_t timer;
			uint8_t pad_34[0x4];
			uint32_t legs;
			uint8_t pad_3C[0x10];
			uint32_t body_frames;
			uint32_t leg_frames;
			uint8_t pad_54[0xC];
			int8_t frame_index;
			uint8_t pad_61[0x1];
			uint16_t cycle_count;
		} animate_ending;
		struct
		{
			uint8_t pad_10[0x22];
			uint8_t timer_low;
		} animate_ending_debris;
		struct
		{
			uint8_t pad_10[0x50];
			uint8_t frame_index;
		} animate_horizon_blast;
		struct
		{
			uint8_t pad_10[0x15];
			uint8_t frame;
			uint8_t anim_delay;
			int8_t anim_timer;
			uint32_t anim;
		} animate_hud;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t palette_list;
			uint8_t palette_index;
			uint8_t palette_delay;
			uint8_t palette_timer;
		} animate_sign;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t sink_step;
		} animate_sinking_mine;
		struct
		{
			uint8_t pad_10[0x50];
			uint8_t frame_index;
		} animate_tower_blast;
		struct
		{
			uint8_t pad_10[0x38];
			uint8_t bite_step;
			int8_t bite_timer;
			uint8_t bob_counter;
			int8_t bounce_index;
			uint8_t pad_4C[0x34];
			uint32_t path;
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			uint16_t hold_start_position;
		} biting_head_view;
		struct
		{
			uint8_t pad_10[0x20];
			uint16_t step_timer;
		} blink_current_map_marker;
		struct
		{
			uint8_t pad_10[0x70];
			uint16_t draw_depth;
		} board_prop;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t wait_timer;
		} boulder;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			uint8_t pad_81[0x1];
			uint16_t frame_timer;
		} breakable_panel;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t wait_timer;
		} brick_dust;
		struct
		{
			uint8_t pad_10[0x6F];
			uint8_t state;
			uint32_t path;
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			uint16_t hold_start_position;
			union
			{
				int32_t fixed_projected_x;
				uint16_t projected_x_fraction;
				struct
				{
					uint8_t pad_94[0x2];
					int16_t projected_x_whole;
				};
			};
			uint8_t off_screen;
			uint8_t sound_timer;
		} bridge_fire;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			uint8_t pad_81[0x1];
			uint16_t frame_timer;
		} bubble_column;
		struct
		{
			uint8_t pad_10[0x74];
			uint16_t draw_depth;
		} bubble_near_parent_update;
		struct
		{
			uint8_t pad_10[0x70];
			uint16_t base_x;
			uint16_t base_y;
			uint16_t draw_depth;
			uint16_t variant;
		} bubble_pop;
		struct
		{
			uint8_t pad_10[0x70];
			uint16_t base_x;
			uint16_t base_y;
			uint8_t pad_84[0x2];
			uint16_t variant;
		} bubble_start;
		struct
		{
			uint8_t pad_10[0x74];
			uint16_t draw_depth;
		} bubble_update;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t rows_left;
			int32_t row_projected_y;
			uint8_t pad_86[0xE];
			union
			{
				int32_t row_projected_x;
				struct
				{
					uint8_t pad_94[0x2];
					int16_t row_projected_x_whole;
				};
			};
		} build_grate_steps;
		struct
		{
			uint8_t pad_10[0x28];
			uint32_t bonus_label;
			uint8_t pad_3C[0x4];
			uint32_t backdrop;
			uint32_t part_3;
			uint32_t units_digit;
			uint32_t tens_digit;
			uint32_t hundreds_digit;
			uint8_t pad_54[0x8];
			uint32_t result_frames;
			uint8_t pad_60[0x7];
			uint8_t gets_bonus;
		} build_ring_tally_panel;
		struct
		{
			uint8_t pad_10[0x84];
			union
			{
				int32_t fixed_projected_x;
				uint16_t projected_x_fraction;
				struct
				{
					uint8_t pad_94[0x2];
					int16_t projected_x_whole;
				};
			};
		} build_saw_shaft_base;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t invisible;
			uint8_t no_second_sprite;
		} build_wall_parts;
		struct
		{
			uint8_t pad_10[0x4E];
			int16_t floor_block_high;
			uint8_t pad_60[0x20];
			union
			{
				uint32_t path;
				struct
				{
					uint8_t pad_80[0x2];
					uint16_t path_high;
				};
			};
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			uint16_t hold_start_position;
			uint8_t pad_94[0x2];
			uint8_t state;
			uint8_t rumble_timer;
			int16_t start_delay;
			uint16_t draw_depth;
			uint16_t depth_offset;
			int16_t slow_timer;
		} burning_boulder;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t boulder;
			uint8_t pad_28[0x58];
			int16_t offset_x;
			int16_t offset_y;
			int16_t pause_timer;
		} burning_boulder_flame;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x58];
			uint8_t step;
			uint8_t pad_81[0x1];
			uint16_t step_timer;
		} button_box;
		struct
		{
			uint8_t pad_10[0x71];
			uint8_t lifted;
			uint16_t angle;
			uint16_t spiral_speed;
		} cactus;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
		} cage_bar;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t glint_timer;
			uint8_t glint_timer_high;
			uint16_t hover_height;
		} carried_ring;
		struct
		{
			uint8_t pad_10[0x24];
			uint8_t state;
			uint8_t pad_35[0x1];
			uint16_t launch_position;
			uint8_t launch_kind;
			uint8_t rides_platform;
		} catapult;
		struct
		{
			uint8_t pad_10[0x71];
			int8_t path_write_index;
			uint16_t wobble_angle;
			uint8_t pad_84[0x2];
			uint16_t hop_timer;
		} centipede;
		struct
		{
			uint8_t pad_10[0x72];
			int16_t path_index;
		} centipede_follow_path;
		struct
		{
			uint8_t pad_10[0x72];
			int16_t path_index;
			uint8_t pad_84[0x2];
			uint16_t hop_timer;
		} centipede_segment;
		struct
		{
			uint8_t pad_10[0x72];
			int16_t path_index;
			uint8_t pad_84[0x2];
			uint16_t hop_timer;
			uint8_t pad_88[0xA];
			uint32_t segment_ahead;
		} centipede_tail;
		struct
		{
			union
			{
				uint32_t player_block;
				struct
				{
					uint8_t pad_10[0x2];
					uint8_t name_changed;
					int8_t turn_direction;
				};
			};
			uint8_t pad_14[0x6C];
			uint8_t idle_step;
			uint8_t character;
			int16_t step_timer;
			uint16_t turn_timer;
			uint8_t pad_86[0xC];
			union
			{
				uint16_t right_count;
				struct
				{
					uint8_t pad_92[0x1];
					uint8_t right_turns;
				};
			};
			union
			{
				uint16_t left_count;
				struct
				{
					uint8_t pad_94[0x1];
					uint8_t left_turns;
				};
			};
		} character_chooser;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t shown_seconds;
		} character_select_countdown;
		struct
		{
			uint8_t pad_10[0x70];
			uint16_t end_position;
		} chaser_back_zone;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
		} chaser_back_zone_check_parent;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t palette_list;
		} check_player;
		struct
		{
			uint8_t pad_10[0x70];
			union
			{
				uint16_t frame_index_word;
				int8_t frame_index;
			};
			uint16_t frame_timer;
		} checker_pad;
		struct
		{
			uint8_t pad_10[0x70];
			uint16_t copy_object;
			uint8_t pad_82[0x6];
			uint16_t draw_depth;
		} clipped_copy_sprite;
		struct
		{
			uint8_t pad_10[0x5E];
			uint8_t state;
			uint8_t plank_index;
			uint8_t pad_70[0x10];
			union
			{
				uint32_t angle;
				struct
				{
					uint8_t pad_80[0x2];
					int16_t angle_whole;
				};
			};
			int32_t angle_speed;
			uint16_t draw_depth;
			uint8_t swing_count;
			uint8_t pad_8B[0x1];
			uint16_t roll_frames;
			uint16_t roll_timer;
			uint8_t pad_90[0x5];
			uint8_t bridge;
			int16_t depth_offset;
			uint8_t pad_98[0x2];
			uint16_t previous_plank;
		} collapsing_bridge_plank;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x58];
			int8_t walk_step;
			uint8_t moving;
			int16_t frame_timer;
			uint8_t pad_84[0x2];
			uint16_t step_timer;
			uint8_t pad_88[0xA];
			uint8_t variant;
			uint8_t on_platform;
		} crawler;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t over_pit;
			uint8_t pad_81[0xB];
			uint16_t triggered;
			uint8_t pad_8E[0x4];
			uint8_t variant;
			uint8_t on_platform;
		} crawler_head;
		struct
		{
			uint8_t pad_10[0x5E];
			uint8_t state;
			uint8_t pad_6F[0x19];
			uint16_t draw_depth;
			uint8_t pad_8A[0x7];
			uint8_t silent_row;
			uint8_t pad_92[0x4];
			int16_t depth_offset;
			uint16_t normal_palette;
		} crumbling_floor;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t palette_list;
			uint8_t palette_index;
			uint8_t palette_delay;
			uint8_t palette_timer;
		} cycle_part_palettes;
		struct
		{
			uint8_t pad_10[0x50];
			int8_t palette_index;
			uint8_t pad_61[0x1];
			uint16_t palette_delay;
		} cycle_ring_tally_backdrop_palette;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			int8_t last_frame;
			uint16_t frame_timer;
			uint16_t lifetime;
		} debris;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t state;
			uint8_t pad_81[0x1];
			union
			{
				int16_t roll_out_timer;
				struct
				{
					uint8_t pad_82[0x1];
					uint8_t off_screen;
				};
			};
		} door_roller;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t state;
			uint8_t pad_81[0x1];
			int16_t roll_out_timer;
		} door_roller_roll_out;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t fragment;
			int8_t pieces_left;
		} door_wall;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
		} draw_breakable_panel;
		struct
		{
			uint8_t pad_10[0x2];
			uint8_t name_changed;
			uint8_t pad_13[0x6E];
			uint8_t character;
		} draw_character_chooser_labels;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t step;
			uint8_t pad_81[0x3];
			int16_t slide_y;
		} draw_eggman_booth;
		struct
		{
			uint8_t pad_10[0x22];
			int16_t timer;
			uint8_t pad_34[0x2C];
			uint8_t frame_index;
		} draw_ending_blast_frame;
		struct
		{
			uint8_t pad_10[0x3A];
			int8_t trail_done;
			uint8_t pad_4B[0xC];
			uint16_t marker_blink_count;
		} draw_map_stage_markers;
		struct
		{
			uint8_t pad_10[0x22];
			int16_t base_x;
			int16_t base_y;
			int32_t step_x;
			int32_t step_y;
			int32_t offset_x;
			int32_t offset_y;
			uint8_t pad_46[0x4];
			int8_t trail_done;
			uint16_t segment_frames;
			uint8_t pad_4D[0x4];
			uint32_t next_trail_point;
			uint16_t segment_timer;
		} draw_map_trail_dot;
		struct
		{
			uint8_t pad_10[0x5E];
			uint8_t state;
			uint8_t pad_6F[0x1B];
			uint16_t group_slot;
			uint8_t pad_8C[0x6];
			int8_t takes_slot;
		} draw_rope_bridge_ropes;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t path;
			uint8_t pad_84[0x12];
			union
			{
				uint16_t dropper_flags;
				uint8_t rides_platform;
			};
		} drop_icicle_row;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t pausing;
			int8_t stretch_step;
			uint16_t pause_timer;
			uint8_t pad_84[0xE];
			uint8_t facing;
			uint8_t den_number;
			int8_t piece_count;
		} eel_anchor;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			uint8_t pad_81[0x1];
			uint16_t frame_timer;
		} eel_den;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			int8_t stretch_step;
			uint16_t explode_delay;
			uint16_t frame_timer;
			uint8_t pad_86[0xE];
			uint8_t facing;
			uint8_t den_number;
		} eel_head;
		struct
		{
			uint8_t pad_10[0x71];
			int8_t stretch_step;
			uint8_t pad_82[0x10];
			uint8_t facing;
			uint8_t pad_93[0x1];
			uint8_t piece_count;
			uint8_t wave_step;
		} eel_init;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			int8_t stretch_step;
			uint16_t frame_timer;
		} eel_piece;
		struct
		{
			uint8_t pad_10[0x71];
			int8_t stretch_step;
			uint16_t explode_delay;
			uint8_t pad_84[0x8];
			uint32_t height_offset;
			uint8_t pad_90[0x5];
			uint8_t den_number;
		} eel_segment;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t step;
			uint8_t pad_81[0x1];
			int16_t step_timer;
			int16_t slide_y;
		} eggman_booth;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t step;
			uint8_t phase;
			uint16_t step_timer;
			uint16_t talk_timer;
		} eggman_scene;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t frame_count;
			uint32_t script;
		} eggman_speech;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t step;
			uint8_t frame_index;
			uint16_t step_timer;
			uint16_t flicker_phase;
			uint16_t beam_phase;
		} eggman_teleport;
		struct
		{
			uint8_t pad_10[0x70];
			union
			{
				int16_t frame_index_word;
				int8_t frame_index;
				struct
				{
					uint8_t pad_80[0x1];
					int8_t last_frame;
				};
			};
			uint16_t frame_toggle;
			uint16_t draw_offset_y;
		} electric_pole;
		struct
		{
			uint8_t pad_10[0x71];
			uint8_t travel_direction;
			int16_t spawn_timer;
			uint16_t end_position;
		} ember_emitter;
		struct
		{
			uint8_t pad_10[0x20];
			uint8_t started;
			uint8_t step;
			int16_t timer;
			uint8_t pad_34[0x10];
			uint32_t part_3;
			uint8_t pad_48[0x18];
			uint8_t frame_index;
			uint8_t list_index;
			int16_t cycle_count;
		} ending;
		struct
		{
			uint8_t pad_10[0x20];
			uint8_t started;
			uint8_t step;
			int16_t timer;
			uint32_t exhaust_flame;
			uint32_t path;
			uint8_t pad_3C[0x4];
			uint32_t puff_1;
			uint32_t puff_2;
			uint32_t puff_3;
			uint32_t puff_4;
			uint32_t puff_5;
			uint32_t puff_6;
			uint32_t puff_7;
			uint32_t puff_8;
		} ending_eggman_fly_in;
		struct
		{
			uint8_t pad_10[0x20];
			uint8_t started;
			uint8_t pad_31[0x1];
			int16_t step_timer;
			uint8_t pad_34[0x2D];
			uint8_t counting_up;
		} escape_alarm_flash;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			int8_t last_frame;
			uint16_t frame_toggle;
		} explode_object;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			int8_t last_frame;
			uint16_t frame_toggle;
		} explosion;
		struct
		{
			uint8_t pad_10[0x4E];
			int16_t floor_block_high;
			uint8_t pad_60[0x20];
			uint8_t state;
			uint8_t travel_direction;
		} falling_ember;
		struct
		{
			uint8_t pad_10[0x5E];
			uint8_t state;
			uint8_t pad_6F[0x11];
			int16_t rattle_step;
			uint8_t pad_82[0x6];
			uint16_t draw_depth;
			uint8_t pad_8A[0xC];
			int16_t depth_offset;
		} falling_grate;
		struct
		{
			uint8_t pad_10[0x82];
			uint8_t extra_posts;
			uint8_t pad_93[0x1];
			uint8_t row_direction;
			uint8_t arc_phase;
		} fence_post;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t path;
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			uint16_t hold_start_position;
		} fire_front;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t flame_timer;
		} fire_trench_start;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t flame_timer;
		} fire_trench_update;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x58];
			uint32_t palette_list;
			uint8_t palette_index;
			uint8_t palette_delay;
			uint8_t palette_timer;
			uint8_t pad_87[0x1];
			uint8_t burst_state;
			uint8_t pad_89[0x1];
			int16_t blast_delay;
		} fire_vent;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t shot;
		} fireball_emitter;
		struct
		{
			uint8_t pad_10[0x14];
			uint32_t arc_angle;
			uint8_t pad_28[0x57];
			uint8_t state;
			uint8_t pad_80[0x2];
			int16_t flight_timer;
		} fireball_fly;
		struct
		{
			uint8_t pad_10[0x6F];
			uint8_t state;
			uint8_t pad_80[0x16];
			int16_t target_x;
			uint8_t pad_98[0x2];
			int16_t target_y;
		} fireball_start;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			uint8_t pad_81[0x1];
			uint16_t frame_phase;
			uint16_t angle;
			int16_t growth_rate;
			uint16_t growth_rate_high;
		} flame_jet;
		struct
		{
			uint8_t pad_10[0x14];
			int8_t side;
			uint8_t arm_index;
			uint8_t pad_26[0x5A];
			uint8_t frame_index;
			uint8_t sway_step;
			uint16_t frame_toggle;
			union
			{
				int16_t rest_timer;
				uint8_t sway_toggle;
				struct
				{
					uint8_t pad_84[0x1];
					int8_t sway_count;
				};
			};
		} flame_machine_arm;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t frame;
			int8_t frame_index;
			uint16_t frame_phase;
			int16_t pause_timer;
		} flame_machine_back_wall;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t frame_index;
			uint8_t pad_81[0x1];
			uint16_t frame_toggle;
		} flame_machine_flame;
		struct
		{
			uint8_t pad_10[0x76];
			uint16_t time_left;
		} flame_machine_init;
		struct
		{
			uint8_t pad_10[0x14];
			int8_t previous_health;
			uint8_t pad_25[0x5D];
			uint16_t flash_frame_count;
			uint8_t pad_84[0x2];
			uint16_t time_left;
			uint8_t pad_88[0x4];
			uint16_t destroyed_frames;
		} flame_machine_update;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t palette_list;
			uint8_t flash_on;
			uint8_t flash_period;
			uint8_t flash_timer;
		} flash_hurt_palette;
		struct
		{
			uint8_t pad_10[0x71];
			uint8_t flash_step;
			uint8_t pad_82[0x2];
			uint16_t flash_timer;
		} flash_mine_palette;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t palette_list;
		} follow_player_path;
		struct
		{
			uint8_t pad_10[0x2C];
			uint16_t turn_speed;
			uint16_t base_y;
			uint8_t pad_40[0x14];
			int8_t hop_timer;
			uint8_t step;
			uint8_t pad_56[0x2];
			int32_t drop_height;
		} gauge_ring;
		struct
		{
			uint8_t pad_10[0x72];
			uint16_t draw_depth;
		} geyser_erupt;
		struct
		{
			uint8_t pad_10[0x58];
			uint32_t next_listed_geyser;
			uint8_t pad_6C[0x12];
			int16_t sound_timer;
			uint32_t path;
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			uint16_t hold_start_position;
			uint32_t row_pattern;
			union
			{
				int32_t fixed_projected_x;
				uint16_t projected_x_fraction;
				struct
				{
					uint8_t pad_98[0x2];
					int16_t projected_x_whole;
				};
			};
			int16_t top_height;
		} geyser_front;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t path;
			uint8_t pad_84[0x4];
			int16_t speed;
			uint8_t pad_8A[0x4];
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			uint16_t hold_start_position;
			int16_t travel;
		} geyser_line;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x58];
			uint16_t erupt_delay;
			uint16_t draw_depth;
		} geyser_wait;
		struct
		{
			uint8_t pad_10[0x84];
			union
			{
				int32_t fixed_projected_x;
				uint16_t projected_x_fraction;
				struct
				{
					uint8_t pad_94[0x2];
					int16_t projected_x_whole;
				};
			};
		} grate_step_debris_view;
		struct
		{
			uint8_t pad_10[0x74];
			int16_t cut_z;
			uint8_t copied_animation_speed;
			int8_t copied_animation_timer;
		} grate_step_update;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t rows_left;
			int32_t row_projected_y;
			uint8_t pad_86[0x10];
			int16_t row_projected_x;
		} grate_steps;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t leader;
			uint8_t pad_81[0x1];
			int16_t coordinate;
			uint16_t end_position;
			uint16_t which_flag;
		} group_leader_hold;
		struct
		{
			uint8_t pad_10[0x24];
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t pad_3F[0x9];
			uint32_t path;
			uint8_t pad_4C[0x34];
			int16_t wait_timer;
			uint16_t hold_start_position;
			uint8_t hold_timer;
		} group_leader_move;
		struct
		{
			uint8_t pad_10[0x7A];
			uint16_t group_slot;
			uint8_t pad_8C[0x5];
			uint8_t silent_row;
			uint8_t pad_92[0x4];
			int16_t depth_offset;
			uint16_t normal_palette;
			uint16_t previous_member;
		} group_member;
		struct
		{
			uint8_t pad_10[0x70];
			union
			{
				uint32_t next_trigger;
				uint16_t next_trigger_low;
			};
		} group_slot_trigger;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x59];
			uint8_t swing_side;
			uint16_t angle;
			union
			{
				int16_t angle_speed;
				struct
				{
					uint8_t pad_84[0x1];
					int8_t angle_speed_int;
				};
			};
			int16_t swing_accel;
			uint8_t pad_88[0xA];
			uint8_t handle_count;
			uint8_t drops_players;
			uint16_t end_position;
		} handle_rod;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x58];
			union
			{
				uint16_t index_word;
				uint8_t index;
				struct
				{
					uint8_t pad_80[0x1];
					uint8_t grip;
				};
			};
			uint16_t start_angle;
			int16_t rod_angle_speed;
			uint16_t rod;
		} handle_rod_handle;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t handle_index;
			uint8_t fallen;
		} handle_rod_post;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t next_press;
		} how_to_play_button_hand;
		struct
		{
			uint8_t pad_10[0x71];
			uint8_t step;
			int8_t pause_timer;
		} how_to_play_trackball_hand;
		struct
		{
			uint8_t pad_10[0x72];
			uint8_t state;
		} ice_block;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t blocks_left;
		} ice_block_row;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t state;
			uint8_t shake_timer;
			int16_t shake_duration;
			int16_t shake_offset;
			uint8_t pad_86[0x2];
			uint16_t draw_depth;
		} ice_floor_block;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t step;
			int8_t last_step;
			uint16_t step_timer;
			uint8_t pad_84[0xE];
			uint8_t cube_speed_index;
			uint8_t step_duration_index;
		} ice_launcher;
		struct
		{
			uint8_t pad_10[0x7C];
			int16_t travel;
			uint16_t end_position;
		} ice_platform_leader;
		struct
		{
			uint8_t pad_10[0x5E];
			uint8_t state;
			uint8_t member;
			uint8_t pad_70[0x18];
			uint16_t draw_depth;
			uint8_t pad_8A[0x8];
			uint8_t icicle_landed;
			uint8_t pad_93[0x3];
			int16_t depth_offset;
		} ice_platform_piece;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t next_depth;
		} icicle_cracks;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t path;
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			uint16_t hold_start_position;
			int16_t travel;
			union
			{
				uint16_t record_flags;
				uint8_t rides_platform;
				struct
				{
					uint8_t pad_96[0x1];
					uint8_t last_dropper;
				};
			};
			union
			{
				int32_t platform_offset;
				struct
				{
					uint8_t pad_98[0x2];
					int16_t platform_offset_int;
				};
			};
			uint16_t finish_timer;
		} icicle_dropper;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x5E];
			union
			{
				uint16_t blink_timer_word;
				uint8_t blink_timer;
			};
		} icicle_shadow;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t timer;
			uint8_t state;
			uint8_t pad_83[0x1];
			uint16_t line_coordinate;
			uint8_t pad_86[0x2];
			uint16_t draw_depth;
			uint8_t pad_8A[0xC];
			union
			{
				uint16_t dropper_flags;
				uint8_t rides_platform;
				struct
				{
					uint8_t pad_96[0x1];
					uint8_t counts_goal;
				};
			};
		} icicle_update;
		struct
		{
			uint8_t pad_10[0x6F];
			uint8_t state;
			uint8_t pad_80[0x2];
			int16_t flight_timer;
			uint8_t pad_84[0x12];
			int16_t target_x;
			uint8_t pad_98[0x2];
			int16_t target_y;
		} init_fireball_flight;
		struct
		{
			union
			{
				uint32_t player_block;
				struct
				{
					uint8_t pad_10[0x3];
					int8_t turn_direction;
				};
			};
			uint8_t pad_14[0x6C];
			uint8_t portrait_changed;
			uint8_t character;
			uint16_t countdown;
		} join_character_chooser;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t base_x;
			int16_t base_y;
			uint8_t pad_84[0x8];
			uint16_t side;
			uint8_t pad_8E[0x2];
			int8_t standing;
			uint8_t pad_91[0x5];
			int16_t depth_offset;
		} lava_column;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t path;
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			uint16_t hold_start_position;
			uint8_t pad_94[0x2];
			uint16_t unused_word;
			uint8_t sound_timer;
		} lava_flow;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x46];
			uint8_t state;
			uint8_t member;
			int16_t erupt_delay;
			uint8_t pad_72[0xE];
			uint32_t palette_list;
			uint8_t palette_index;
			uint8_t palette_delay;
			uint8_t palette_timer;
			uint8_t pad_87[0x1];
			uint16_t draw_depth;
			uint16_t group_slot;
			uint8_t pad_8C[0x2];
			uint16_t rise_limit;
			uint8_t pad_90[0x2];
			uint8_t takes_slot;
			uint8_t pad_93[0x3];
			int16_t depth_offset;
		} lava_rock;
		struct
		{
			uint8_t pad_10[0x71];
			uint8_t sprung;
		} lid_trap;
		struct
		{
			uint8_t pad_10[0x38];
			int16_t move_frames;
			uint8_t pad_4A[0x28];
			int8_t sound_timer;
			uint8_t off_screen;
			uint8_t pad_74[0xB];
			uint8_t state;
			uint32_t path;
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			union
			{
				int32_t fixed_projected_x;
				uint16_t projected_x_fraction;
				struct
				{
					uint8_t pad_92[0x2];
					int16_t projected_x_whole;
				};
			};
			uint8_t pad_96[0x2];
			uint16_t hold_start_position;
		} machine_fire;
		struct
		{
			uint8_t pad_10[0x20];
			uint16_t timer;
			uint8_t pad_32[0x16];
			uint16_t hold_frames;
			uint8_t pad_4A[0x7];
			uint32_t gesture_list;
			uint8_t pad_55[0x4];
			uint8_t unused_step;
			uint8_t pad_5A[0x3];
			uint8_t sound_step;
		} map_eggman;
		struct
		{
			uint8_t pad_10[0x20];
			uint16_t timer;
			uint8_t pad_32[0x27];
			uint8_t frame_step;
			uint8_t frame_step_pad;
		} map_eggman_hands;
		struct
		{
			uint8_t pad_10[0x20];
			int16_t timer;
			int16_t base_x;
			int16_t base_y;
			int32_t step_x;
			int32_t step_y;
			int32_t offset_x;
			int32_t offset_y;
		} map_intro;
		struct
		{
			uint8_t pad_10[0x20];
			int16_t timer;
			int16_t base_x;
			int16_t base_y;
			int32_t step_x;
			int32_t step_y;
			uint8_t pad_3E[0xA];
			int16_t blink_frames;
			int8_t trail_done;
			uint8_t pad_4B[0x2];
			int16_t target_x;
			int16_t target_y;
			uint8_t pad_51[0x6];
			uint16_t marker_blink_count;
			uint8_t pad_59[0x2];
			int8_t blink_phase;
		} map_screen;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x58];
			uint8_t state;
			uint8_t pad_81[0x1];
			int16_t timer;
			uint16_t frame;
		} metal_platform;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			int8_t rise_limit;
			int16_t frame_count;
			uint16_t dust_timer;
			uint8_t pad_86[0xC];
			uint8_t last_health;
			uint8_t pad_93[0x1];
			uint8_t flipped;
			uint8_t ring_count;
		} metal_wall;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			uint8_t pad_81[0x1];
			uint16_t timer;
		} mine;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			uint8_t pad_81[0x1];
			uint16_t frame_timer;
		} mine_splash;
		struct
		{
			uint8_t pad_10[0x20];
			int16_t timer;
			int16_t base_x;
			int16_t base_y;
			int32_t step_x;
			int32_t step_y;
			int32_t offset_x;
			int32_t offset_y;
			uint8_t pad_46[0x15];
			uint8_t blink_phase;
		} move_map_stage_icon;
		struct
		{
			uint8_t pad_10[0x78];
			union
			{
				int32_t projected_x_carry;
				struct
				{
					uint8_t pad_88[0x2];
					int16_t projected_x_carry_int;
				};
			};
		} move_object_projected;
		struct
		{
			uint8_t pad_10[0x22];
			int16_t base_x;
			int16_t base_y;
			int32_t step_x;
			int32_t step_y;
			int32_t offset_x;
			uint8_t pad_42[0x8];
			int8_t trail_done;
			uint16_t segment_frames;
			int16_t target_x;
			int16_t target_y;
			uint32_t next_trail_point;
		} next_map_trail_segment;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t scene_step_seen;
			uint8_t pad_81[0x1];
			union
			{
				int32_t zoom;
				struct
				{
					uint8_t pad_82[0x2];
					int16_t zoom_int;
				};
			};
			int32_t zoom_speed;
			int8_t phase;
			uint8_t pad_8B[0x1];
			uint16_t draw_depth;
		} opening_machine;
		struct
		{
			uint8_t pad_10[0x72];
			uint16_t wave_angle;
			uint8_t pad_84[0x8];
			uint32_t height_offset;
			uint8_t pad_90[0x2];
			uint16_t wave_amplitude;
		} place_eel_piece;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
			uint8_t pad_4C[0x10];
			int16_t floor_block_low;
			int16_t floor_block_high;
			uint8_t pad_60[0x1F];
			uint8_t health_pad;
			uint32_t palette_list;
			uint8_t hurt_flash_on;
			uint8_t hurt_flash_period;
			uint8_t hurt_flash_timer;
			uint8_t pad_87[0x15];
			uint32_t block;
		} player_view;
		struct
		{
			uint8_t pad_10[0x86];
			int16_t depth_offset;
		} player_effect;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
			uint8_t pad_4C[0x34];
			uint32_t palette_list;
		} player_object_climb;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
		} player_state_bouncing;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
		} player_state_dropping;
		struct
		{
			uint8_t pad_10[0x5A];
			uint16_t touched_by;
		} player_state_stuck;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
		} player_stuck_jump_out;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
		} player_stuck_on_object_jump_out;
		struct
		{
			uint8_t pad_10[0x5A];
			uint16_t touched_by;
		} player_stuck_wait_release;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t path;
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			uint16_t hold_start_position;
			uint16_t sound_timer;
		} propeller_machine;
		struct
		{
			uint8_t pad_10[0x24];
			union
			{
				int16_t shake_strength;
				uint8_t shake_strength_low;
			};
			uint8_t shake_step;
			uint8_t pad_37[0x49];
			int16_t shake_dx;
			uint16_t draw_depth;
		} propped_board;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x58];
			uint8_t break_frame;
			uint8_t stopped;
			uint16_t frame_count;
			int16_t ring_timer;
			uint8_t pad_86[0xC];
			uint8_t push_quadrant;
			uint8_t post_distance;
			int16_t ring_count;
		} push_crate;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t palette_list;
			uint8_t palette_index;
			uint8_t palette_delay;
			uint8_t palette_timer;
		} quicksand;
		struct
		{
			uint8_t pad_10[0x70];
			uint16_t last_spawn_position;
		} railing_spawner;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t appear_state;
			uint8_t pad_81[0x1];
			uint16_t variant;
			int8_t hit_count;
			uint8_t pad_85[0x1];
			uint32_t damage_script;
		} ram_target;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t rows_animate;
			uint8_t rows_remove;
			uint8_t rows_remove_pad;
			uint8_t pad_83[0x1];
			int16_t hold_timer;
		} ranking_display;
		struct
		{
			uint32_t player_block;
			uint8_t pad_14[0x10];
			uint16_t rank;
			uint8_t pad_26[0xE];
			int16_t rings;
			uint8_t character;
			uint8_t stages_reached;
			union
			{
				uint32_t initials;
				uint8_t first_initial;
				struct
				{
					uint8_t pad_38[0x1];
					uint8_t second_initial;
					uint8_t third_initial;
					uint8_t initials_pad;
				};
			};
			uint32_t trackball;
			uint8_t pad_40[0x40];
			uint8_t button_bit;
			uint8_t pad_81[0x1];
			uint16_t out_of_rank_timer;
			uint16_t time_left;
		} ranking_entry;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x58];
			uint8_t animate;
			uint8_t remove;
			uint8_t pad_82[0x10];
			uint16_t row;
		} ranking_row;
		struct
		{
			uint8_t pad_10[0x72];
			int16_t pause_timer;
		} ranking_title;
		struct
		{
			uint8_t pad_10[0x6E];
			int16_t pickup_delay;
			int16_t lifetime;
			uint8_t pad_82[0x2];
			uint16_t release_delay;
			uint8_t pad_86[0x4];
			int16_t projected_x_carry_int;
			uint8_t pad_8C[0x6];
			int32_t bounce_speed;
		} released_ring;
		struct
		{
			uint8_t pad_10[0x70];
			uint16_t zoom_step;
			uint8_t pad_82[0x2];
			uint16_t open_position;
			uint16_t edge_zone;
			uint16_t draw_depth;
			uint8_t pad_8A[0x2];
			uint16_t unscaled_hitbox_size_x;
		} rimmed_sinkhole;
		struct
		{
			uint8_t pad_10[0x6E];
			uint16_t spawn_scroll_position;
			uint16_t unused_glint_timer;
		} ring_spin;
		struct
		{
			uint8_t pad_10[0x20];
			uint8_t started;
			uint8_t pad_31[0x1];
			uint16_t roll_delay;
			uint8_t pad_34[0x10];
			uint32_t tens_digit;
			uint8_t pad_48[0x14];
			uint16_t results_timer;
			uint8_t pad_5E[0x2];
			uint8_t blink_index;
			uint8_t pad_61[0x1];
			uint16_t blink_delay;
		} ring_tally_percent_view;
		struct
		{
			uint8_t pad_10[0x20];
			uint8_t started;
			uint8_t pad_31[0x1];
			uint16_t step_delay;
			uint8_t pad_34[0x4];
			uint32_t bonus_label;
			uint8_t pad_3C[0x4];
			uint32_t backdrop;
			uint32_t part_3;
			uint32_t units_digit;
			uint32_t tens_digit;
			uint32_t hundreds_digit;
			uint8_t pad_54[0xC];
			int8_t rings_counted;
			uint8_t step;
			uint16_t palette_delay;
			uint8_t pad_64[0x6];
			uint8_t character;
		} ring_tally_player;
		struct
		{
			uint8_t pad_10[0x20];
			uint8_t started;
			uint8_t pad_31[0x1];
			int16_t timer;
		} ring_tally_ticker;
		struct
		{
			uint8_t pad_10[0x6F];
			uint8_t state;
			uint8_t pad_80[0x1];
			uint8_t off_screen;
		} rising_flame;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t path;
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			uint16_t hold_start_position;
			union
			{
				int32_t fixed_projected_x;
				uint16_t projected_x_fraction;
				struct
				{
					uint8_t pad_94[0x2];
					int16_t projected_x_whole;
				};
			};
		} rising_saw;
		struct
		{
			uint8_t pad_10[0x74];
			uint8_t unused_state;
		} river_raft_foam;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t entry;
			uint16_t end_position;
			uint32_t list_start;
			union
			{
				int32_t last_raft_y;
				struct
				{
					uint8_t pad_8A[0x2];
					int16_t last_raft_y_int;
				};
			};
			uint32_t last_raft_speed;
		} river_raft_spawner;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
			uint8_t pad_4C[0x38];
			uint8_t state;
			uint8_t pad_85[0x3];
			uint16_t draw_depth;
		} river_raft_update;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
			uint8_t pad_4C[0x22];
			uint8_t state;
			uint8_t pad_6F[0x19];
			uint16_t draw_depth;
			uint8_t pad_8A[0xC];
			int16_t depth_offset;
		} river_water;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t break_frame;
			uint8_t breaking;
			int16_t frame_count;
			uint16_t twinkle_delay;
		} rock_wall;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t limit;
		} roller_back_zone;
		struct
		{
			uint8_t pad_10[0x5E];
			uint8_t state;
			uint8_t plank_index;
			uint8_t pad_70[0x18];
			uint16_t draw_depth;
			uint16_t group_slot;
			uint8_t pad_8C[0x6];
			int8_t takes_slot;
			uint8_t pad_93[0x2];
			uint8_t bridge;
			int16_t depth_offset;
		} rope_bridge_plank;
		struct
		{
			uint8_t pad_10[0x6E];
			uint16_t spawn_scroll_position;
			uint16_t glint_timer;
			uint16_t hover_height;
		} row_ring;
		struct
		{
			uint8_t pad_10[0x22];
			int16_t timer;
			uint8_t pad_34[0x2D];
			uint8_t list_index;
		} run_timed_spawns;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x58];
			int8_t balls_gone;
			uint8_t row_position;
			int16_t bob_phase;
			uint8_t pad_84[0xE];
			uint8_t row_direction;
			int8_t ball_count;
		} sand_arch;
		struct
		{
			uint8_t pad_10[0x5E];
			uint8_t state;
			uint8_t pad_6F[0x19];
			uint16_t draw_depth;
			uint16_t face_object;
			uint8_t pad_8C[0xA];
			int16_t depth_offset;
		} sand_block;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t path;
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			uint16_t hold_start_position;
		} sand_block_leader;
		struct
		{
			uint8_t pad_10[0x86];
			int16_t depth_offset;
		} sand_face;
		struct
		{
			uint8_t pad_10[0x72];
			uint16_t lifetime;
			int16_t frame_index;
		} sand_puff;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t crumble_frame;
			uint8_t crumbling;
			int16_t frame_count;
			uint8_t pad_84[0xE];
			uint8_t ring_count;
		} sand_rock;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
		} sand_streams;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x58];
			int16_t next_shaft_z;
			uint8_t pad_82[0x1];
			uint8_t state;
			int16_t sound_timer;
			uint8_t pad_86[0x2];
			uint16_t draw_depth;
		} saw_blade;
		struct
		{
			uint8_t pad_10[0x72];
			uint8_t state;
		} saw_shaft_base_draw;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t next_step_z;
			uint8_t state;
		} saw_shaft_update;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
		} saw_sparks;
		struct
		{
			uint8_t pad_10[0x6E];
			int16_t pickup_delay;
			int16_t lifetime;
		} scattered_ring;
		struct
		{
			uint8_t pad_10[0x70];
			uint16_t end_position;
		} scene_anchor;
		struct
		{
			uint8_t pad_10[0x70];
			uint16_t end_position;
		} scene_carrier;
		struct
		{
			uint8_t pad_10[0x70];
			uint16_t end_position;
			uint16_t radius_x4;
		} scene_object_view;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t palette_list;
			uint8_t palette_index;
			uint8_t palette_delay;
			uint8_t palette_timer;
			uint8_t pad_87[0x1];
			uint16_t unused_stage;
			int16_t depth_offset;
		} scenery_sprite;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t palette_list;
			uint8_t palette_index;
			uint8_t palette_delay;
			uint8_t palette_timer;
		} screen_sign;
		struct
		{
			uint8_t pad_10[0x21];
			uint8_t scrolled_out;
			int16_t timer;
		} scroll_credits;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
		} seesaw;
		struct
		{
			uint8_t pad_10[0x4E];
			uint16_t floor_block_high;
		} set_player_entry_by_scene;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t flicker_timer;
		} shadow;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			uint8_t pad_81[0x1];
			uint16_t frame_timer;
		} shaking_block;
		struct
		{
			uint8_t pad_10[0x86];
			int16_t depth_offset;
		} sink_swirl;
		struct
		{
			uint8_t pad_10[0x70];
			uint16_t zoom_step;
			uint8_t pad_82[0x2];
			uint16_t open_position;
			uint8_t pad_86[0x2];
			uint16_t draw_depth;
			int8_t unscaled_offset_x;
			int8_t unscaled_offset_y;
			uint16_t unscaled_hitbox_size_x;
		} sinkhole;
		struct
		{
			uint8_t pad_10[0x86];
			int16_t depth_offset;
		} sinking_effect;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
		} skid_dust;
		struct
		{
			uint8_t pad_10[0x72];
			uint16_t open_delay;
		} sliding_door;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t burst_frame;
			uint8_t bursting;
			int16_t frame_count;
			int16_t part_3_count;
			uint16_t part_3_frame;
			uint8_t pad_88[0xA];
			uint8_t ring_count;
			uint8_t random_scatter;
		} snow_mound;
		struct
		{
			uint8_t pad_10[0x74];
			int16_t cut_z;
		} spawn_grate_step_debris;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t wait_timer;
		} spawn_group_leader;
		struct
		{
			uint8_t pad_10[0x82];
			uint8_t takes_slot;
			uint8_t pad_93[0x3];
			int16_t depth_offset;
		} spawn_lava_column;
		struct
		{
			uint8_t pad_10[0x58];
			uint32_t next_listed_geyser;
		} spawn_listed_geyser;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
		} spawn_slip_piece;
		struct
		{
			uint8_t pad_10[0x72];
			uint16_t phase_timer;
			int32_t spear_z;
		} spear_trap;
		struct
		{
			uint8_t pad_10[0x71];
			int8_t bounce_count;
			uint16_t pause_timer;
		} spike_gate_beam;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x58];
			int8_t frame_index;
			int8_t step;
			int16_t step_timer;
			uint8_t pad_84[0x2];
			uint16_t trigger_delay;
			uint8_t pad_88[0xB];
			uint8_t start_step;
		} spike_panel;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
			uint8_t pad_28[0x58];
			uint8_t spin_frame;
			uint8_t arm_frame;
			uint16_t spin_toggle;
		} spiked_disc;
		struct
		{
			uint8_t pad_10[0x70];
			int16_t sound_timer;
			int16_t frame_count;
			int16_t stopped_frames;
			uint8_t pad_86[0x8];
			uint8_t holding_back;
			uint8_t hold_timer;
		} spiked_press;
		struct
		{
			uint8_t pad_10[0x62];
			union
			{
				uint32_t event_offset_long;
				uint16_t event_offset;
				struct
				{
					uint8_t pad_72[0x2];
					uint16_t roller_kind;
				};
			};
			uint8_t pad_76[0xA];
			union
			{
				uint16_t state_word;
				uint8_t state;
				struct
				{
					uint8_t pad_80[0x1];
					uint8_t holding_back;
				};
			};
			int16_t wait_timer;
			int16_t saved_base_speed;
			uint16_t leader;
			int16_t screen_threshold;
			uint32_t path;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			uint16_t path_direction;
			uint8_t rumble_timer;
			uint8_t rumble_off_screen;
			uint8_t substate;
			uint8_t pause_timer;
			uint8_t pad_9A[0x2];
			uint16_t hold_start_position;
			uint8_t hold_timer;
		} spiked_roller;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
		} stage_03_floor_block;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
			uint8_t pad_4C[0x34];
			uint16_t sparkle_offset;
		} stage_clear_banner;
		struct
		{
			uint8_t pad_10[0x20];
			uint8_t started;
			uint8_t pad_31[0x1];
			int16_t timer;
			uint8_t pad_34[0x2C];
			uint8_t frame_index;
		} start_ending_blast;
		struct
		{
			uint8_t pad_10[0x3A];
			int8_t trail_done;
			uint16_t segment_frames;
			uint8_t pad_4D[0x8];
			uint16_t segment_timer;
		} start_map_trail;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			uint8_t frame_index_high;
			uint16_t frame_timer;
		} static_triangle;
		struct
		{
			uint8_t pad_10[0x86];
			int16_t depth_offset;
		} stone_block;
		struct
		{
			uint8_t pad_10[0x70];
			uint16_t draw_depth;
		} stuck_effect;
		struct
		{
			uint8_t pad_10[0x20];
			uint8_t started;
			uint8_t pad_31[0x1];
			int16_t timer;
			uint8_t pad_34[0x2D];
			uint8_t list_index;
		} timed_spawner;
		struct
		{
			uint8_t pad_10[0x20];
			uint8_t started;
			uint8_t pad_31[0x1];
			union
			{
				int16_t timer;
				uint8_t timer_low;
			};
			uint8_t pad_34[0x10];
			uint32_t emblem_bottom_left;
			uint8_t pad_48[0x19];
			uint8_t frame_index;
		} title;
		struct
		{
			uint8_t pad_10[0x20];
			uint8_t started;
			uint8_t pad_31[0x1];
			int16_t timer;
			uint8_t pad_34[0x10];
			uint32_t cloud_4;
		} title_clouds;
		struct
		{
			uint8_t pad_10[0x62];
			uint8_t sound_timer;
			uint8_t off_screen;
			uint8_t pad_74[0xC];
			uint32_t path;
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			uint16_t hold_start_position;
			uint16_t rotation_angle;
			uint16_t columns;
		} tornado;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t player_block;
		} trap;
		struct
		{
			uint8_t pad_10[0x7C];
			uint8_t sound_c_timer;
			uint8_t sound_1e_timer;
			uint32_t reached_top;
		} treadmill_gate_update;
		struct
		{
			uint8_t pad_10[0x16];
			uint16_t parent;
		} treadmill_roller;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t belt_phase;
		} treadmill_update;
		struct
		{
			uint8_t pad_10[0x38];
			uint32_t animation;
		} tumble_effect;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t stroke_step;
			uint8_t pad_81[0x1];
			uint16_t stroke_timer;
		} turtle;
		struct
		{
			uint8_t pad_10[0x22];
			uint16_t step_delay;
			uint8_t pad_34[0x4];
			uint32_t bonus_label;
			uint8_t pad_3C[0x4];
			uint32_t backdrop;
			uint32_t part_3;
			uint32_t units_digit;
			uint32_t tens_digit;
			uint32_t hundreds_digit;
			uint8_t pad_54[0x8];
			uint32_t result_frames;
			int8_t rings_counted;
			uint8_t step;
			uint8_t pad_62[0x4];
			int8_t ring_total;
			uint8_t gets_bonus;
			uint8_t pad_68[0x2];
			uint8_t character;
		} update_ring_tally_panel;
		struct
		{
			uint8_t pad_10[0x4C];
			uint16_t results_timer;
			uint8_t pad_5E[0x2];
			uint8_t blink_index;
			uint8_t pad_61[0x1];
			uint16_t blink_delay;
		} update_ring_tally_percent;
		struct
		{
			uint8_t pad_10[0x14];
			uint16_t vine;
			uint8_t pad_26[0x5A];
			uint8_t holding;
			uint8_t pad_81[0x1];
			int16_t anchor_z;
		} vine_bar;
		struct
		{
			uint8_t pad_10[0x4];
			int32_t base_x;
			uint8_t pad_18[0x6A];
			int16_t depth_offset;
			uint8_t pad_84[0xF];
			uint8_t segment_count;
			uint8_t phase_step;
		} vine_init;
		struct
		{
			uint8_t pad_10[0x4];
			union
			{
				int32_t base_x;
				struct
				{
					uint8_t pad_14[0x2];
					int16_t base_x_int;
				};
			};
			uint8_t pad_18[0x30];
			union
			{
				uint32_t segment_angle;
				struct
				{
					uint8_t pad_48[0x2];
					int16_t segment_angle_int;
				};
			};
			uint8_t pad_4C[0x34];
			uint8_t holding;
			uint8_t pad_81[0x1];
			int16_t depth_offset;
			uint8_t pad_84[0x11];
			uint8_t curl_scale;
		} vine_swing;
		struct
		{
			uint8_t pad_10[0x27];
			uint8_t depth_from_next;
		} wall_editor;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t frame_step;
			uint8_t pad_81[0x1];
			uint16_t frame_timer;
		} wall_pad;
		struct
		{
			uint8_t pad_10[0x27];
			uint8_t depth_from_next;
			uint8_t edge_flags;
			uint8_t pad_39[0x47];
			uint8_t invisible;
			uint8_t no_second_sprite;
			uint16_t end_position;
		} wall_update;
		struct
		{
			uint8_t pad_10[0x70];
			uint32_t path;
			int16_t screen_threshold;
			uint16_t catch_up_factor;
			int16_t base_speed;
			int16_t saved_threshold;
			int16_t saved_base_speed;
			uint8_t holding_back;
			uint8_t hold_timer;
			int16_t wait_timer;
			uint16_t hold_start_position;
			uint16_t sound_timer;
		} waterfall;
		struct
		{
			uint8_t pad_10[0x70];
			int8_t frame_index;
			uint8_t self_copied_byte;
			uint16_t spin_angle;
			int16_t timer;
			uint16_t spin_step;
		} whirlwind;
		struct
		{
			uint8_t pad_10[0x70];
			uint8_t frame_index;
			uint8_t pad_81[0x1];
			uint16_t frame_timer;
		} white_puff;
	};
};
#endif
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
struct object_piece
{
	union
	{
		uint8_t be_bytes[0x30];
		uint32_t credit_part_slot;
		uint16_t draw_next;
		struct
		{
			uint8_t object_piece_be_pad_0[0x2];
			uint16_t sprite_flags;
		};
		struct
		{
			uint8_t object_piece_be_pad_1[0x4];
			uint32_t part_list;
		};
		struct
		{
			uint8_t object_piece_be_pad_2[0x4];
			uint16_t sprite_frame;
		};
		struct
		{
			uint8_t object_piece_be_pad_3[0x6];
			uint16_t sprite_palette;
		};
		struct
		{
			uint8_t object_piece_be_pad_4[0x8];
			uint16_t sprite_scale;
		};
		struct
		{
			uint8_t object_piece_be_pad_5[0xA];
			uint16_t sprite_layer;
		};
		struct
		{
			uint8_t object_piece_be_pad_6[0xC];
			int16_t screen_y;
		};
		struct
		{
			uint8_t object_piece_be_pad_7[0xE];
			int16_t screen_x;
		};
		struct
		{
			uint8_t object_piece_be_pad_8[0x10];
			uint16_t hitbox_size_y;
		};
		struct
		{
			uint8_t object_piece_be_pad_9[0x10];
			int8_t hitbox_centre_y;
		};
		struct
		{
			uint8_t object_piece_be_pad_10[0x11];
			int8_t hitbox_centre_x;
		};
		struct
		{
			uint8_t object_piece_be_pad_11[0x12];
			uint16_t hitbox_size_x;
		};
		struct
		{
			uint8_t object_piece_be_pad_12[0x13];
			uint8_t shadow_blink;
		};
		struct
		{
			uint8_t object_piece_be_pad_13[0x14];
			int16_t anchor_y;
		};
		struct
		{
			uint8_t object_piece_be_pad_14[0x16];
			int16_t anchor_x;
		};
		struct
		{
			uint8_t object_piece_be_pad_15[0x18];
			int16_t sprite_height;
		};
		struct
		{
			uint8_t object_piece_be_pad_16[0x1A];
			int16_t sprite_width;
		};
		struct
		{
			uint8_t object_piece_be_pad_17[0x1C];
			uint32_t handler;
		};
		struct
		{
			uint8_t object_piece_be_pad_18[0x1C];
			uint16_t handler_high;
		};
		struct
		{
			uint8_t object_piece_be_pad_19[0x1E];
			uint16_t handler_low;
		};
		struct
		{
			uint8_t object_piece_be_pad_20[0x20];
			uint16_t previous;
		};
		struct
		{
			uint8_t object_piece_be_pad_21[0x22];
			uint16_t next;
		};
		struct
		{
			uint8_t object_piece_be_pad_22[0x24];
			uint16_t parent;
		};
		struct
		{
			uint8_t object_piece_be_pad_23[0x24];
			int8_t hud_anim_timer;
		};
		struct
		{
			uint8_t object_piece_be_pad_24[0x26];
			uint16_t direction;
		};
		struct
		{
			uint8_t object_piece_be_pad_25[0x26];
			uint8_t direction_high;
		};
		struct
		{
			uint8_t object_piece_be_pad_26[0x27];
			uint8_t direction_low;
		};
		struct
		{
			uint8_t object_piece_be_pad_27[0x28];
			uint32_t hud_anim;
		};
		struct
		{
			uint8_t object_piece_be_pad_28[0x28];
			int16_t projected_x;
		};
		struct
		{
			uint8_t object_piece_be_pad_29[0x28];
			int8_t letter_code;
		};
		struct
		{
			uint8_t object_piece_be_pad_30[0x29];
			uint8_t letter_fraction;
		};
		struct
		{
			uint8_t object_piece_be_pad_31[0x2A];
			uint16_t child;
		};
		struct
		{
			uint8_t object_piece_be_pad_32[0x2C];
			int32_t projected_y;
		};
		struct
		{
			uint8_t object_piece_be_pad_33[0x2C];
			int16_t projected_y_int;
		};
		struct
		{
			uint8_t object_piece_be_pad_34[0x2D];
			uint8_t piece_value;
		};
		struct
		{
			uint8_t object_piece_be_pad_35[0x2E];
			uint16_t projected_y_fraction;
		};
		struct
		{
			uint8_t object_piece_be_pad_36[0x2E];
			int8_t piece_frame;
		};
		struct
		{
			uint8_t object_piece_be_pad_37[0x2F];
			int8_t hud_anim_repeats;
		};
	};
};
#else
struct object_piece
{
	union
	{
		uint8_t bytes[0x30];
		uint32_t credit_part_slot;
		uint16_t draw_next;
		struct
		{
			uint8_t object_piece_pad_0[0x2];
			uint16_t sprite_flags;
		};
		struct
		{
			uint8_t object_piece_pad_1[0x4];
			uint32_t part_list;
		};
		struct
		{
			uint8_t object_piece_pad_2[0x4];
			uint16_t sprite_frame;
		};
		struct
		{
			uint8_t object_piece_pad_3[0x6];
			uint16_t sprite_palette;
		};
		struct
		{
			uint8_t object_piece_pad_4[0x8];
			uint16_t sprite_scale;
		};
		struct
		{
			uint8_t object_piece_pad_5[0xA];
			uint16_t sprite_layer;
		};
		struct
		{
			uint8_t object_piece_pad_6[0xC];
			int16_t screen_y;
		};
		struct
		{
			uint8_t object_piece_pad_7[0xE];
			int16_t screen_x;
		};
		struct
		{
			uint8_t object_piece_pad_8[0x10];
			uint16_t hitbox_size_x;
		};
		struct
		{
			uint8_t object_piece_pad_9[0x10];
			uint8_t shadow_blink;
		};
		struct
		{
			uint8_t object_piece_pad_10[0x12];
			uint16_t hitbox_size_y;
		};
		struct
		{
			uint8_t object_piece_pad_11[0x12];
			int8_t hitbox_centre_x;
		};
		struct
		{
			uint8_t object_piece_pad_12[0x13];
			int8_t hitbox_centre_y;
		};
		struct
		{
			uint8_t object_piece_pad_13[0x14];
			int16_t anchor_x;
		};
		struct
		{
			uint8_t object_piece_pad_14[0x16];
			int16_t anchor_y;
		};
		struct
		{
			uint8_t object_piece_pad_15[0x18];
			int16_t sprite_height;
		};
		struct
		{
			uint8_t object_piece_pad_16[0x1A];
			int16_t sprite_width;
		};
		struct
		{
			uint8_t object_piece_pad_17[0x1C];
			uint32_t handler;
		};
		struct
		{
			uint8_t object_piece_pad_18[0x1C];
			uint16_t handler_low;
		};
		struct
		{
			uint8_t object_piece_pad_19[0x1E];
			uint16_t handler_high;
		};
		struct
		{
			uint8_t object_piece_pad_20[0x20];
			uint16_t previous;
		};
		struct
		{
			uint8_t object_piece_pad_21[0x22];
			uint16_t next;
		};
		struct
		{
			uint8_t object_piece_pad_22[0x24];
			uint16_t direction;
		};
		struct
		{
			uint8_t object_piece_pad_23[0x24];
			uint8_t direction_low;
		};
		struct
		{
			uint8_t object_piece_pad_24[0x25];
			uint8_t direction_high;
		};
		struct
		{
			uint8_t object_piece_pad_25[0x26];
			uint16_t parent;
		};
		struct
		{
			uint8_t object_piece_pad_26[0x27];
			int8_t hud_anim_timer;
		};
		struct
		{
			uint8_t object_piece_pad_27[0x28];
			uint32_t hud_anim;
		};
		struct
		{
			uint8_t object_piece_pad_28[0x28];
			uint16_t child;
		};
		struct
		{
			uint8_t object_piece_pad_29[0x2A];
			int16_t projected_x;
		};
		struct
		{
			uint8_t object_piece_pad_30[0x2A];
			uint8_t letter_fraction;
		};
		struct
		{
			uint8_t object_piece_pad_31[0x2B];
			int8_t letter_code;
		};
		struct
		{
			uint8_t object_piece_pad_32[0x2C];
			int32_t projected_y;
		};
		struct
		{
			uint8_t object_piece_pad_33[0x2C];
			int8_t hud_anim_repeats;
		};
		struct
		{
			uint8_t object_piece_pad_34[0x2C];
			uint16_t projected_y_fraction;
		};
		struct
		{
			uint8_t object_piece_pad_35[0x2D];
			int8_t piece_frame;
		};
		struct
		{
			uint8_t object_piece_pad_36[0x2E];
			int16_t projected_y_int;
		};
		struct
		{
			uint8_t object_piece_pad_37[0x2E];
			uint8_t piece_value;
		};
	};
};
#endif

#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
struct player
{
	union
	{
		uint8_t be_bytes[0x200];
		uint8_t state;
		struct
		{
			uint8_t be_pad_0[0x1];
			uint8_t facing;
		};
		struct
		{
			uint8_t be_pad_1[0x3];
			uint8_t substate;
		};
		struct
		{
			uint8_t be_pad_2[0x4];
			int16_t state_timer;
		};
		struct
		{
			uint8_t be_pad_3[0x6];
			uint8_t control_lock;
		};
		struct
		{
			uint8_t be_pad_4[0x7];
			int8_t jump_delay;
		};
		struct
		{
			uint8_t be_pad_5[0x8];
			uint8_t standing_started;
		};
		struct
		{
			uint8_t be_pad_6[0x9];
			uint8_t is_joining;
		};
		struct
		{
			uint8_t be_pad_7[0xA];
			int16_t trackball_x;
		};
		struct
		{
			uint8_t be_pad_8[0xC];
			int16_t trackball_y;
		};
		struct
		{
			uint8_t be_pad_9[0xE];
			int16_t invulnerable_timer;
		};
		struct
		{
			uint8_t be_pad_10[0x12];
			uint16_t heading;
		};
		struct
		{
			uint8_t be_pad_11[0x14];
			uint16_t object;
		};
		struct
		{
			uint8_t be_pad_12[0x1A];
			uint16_t last_hazard;
		};
		struct
		{
			uint8_t be_pad_13[0x1C];
			int32_t scene_hop_z;
		};
		struct
		{
			uint8_t be_pad_14[0x1C];
			int16_t scene_hop_z_int;
		};
		struct
		{
			uint8_t be_pad_15[0x20];
			int16_t ledge_pullback;
		};
		struct
		{
			uint8_t be_pad_16[0x22];
			int16_t ledge_side;
		};
		struct
		{
			uint8_t be_pad_17[0x24];
			int32_t slip_distance;
		};
		struct
		{
			uint8_t be_pad_18[0x28];
			uint16_t target_heading;
		};
		struct
		{
			uint8_t be_pad_19[0x2C];
			int16_t climb_remaining;
		};
		struct
		{
			uint8_t be_pad_20[0x2E];
			uint8_t climb_from_top;
		};
		struct
		{
			uint8_t be_pad_21[0x2F];
			uint8_t hit_stop;
		};
		struct
		{
			uint8_t be_pad_22[0x30];
			int32_t step_accumulator;
		};
		struct
		{
			uint8_t be_pad_23[0x30];
			int16_t step_accumulator_int;
		};
		struct
		{
			uint8_t be_pad_24[0x32];
			uint16_t step_accumulator_low;
		};
		struct
		{
			uint8_t be_pad_25[0x34];
			int32_t screen_x;
		};
		struct
		{
			uint8_t be_pad_26[0x34];
			int16_t screen_x_int;
		};
		struct
		{
			uint8_t be_pad_27[0x36];
			uint16_t screen_x_fraction;
		};
		struct
		{
			uint8_t be_pad_28[0x38];
			int8_t in_game;
		};
		struct
		{
			uint8_t be_pad_29[0x39];
			uint8_t unused_hud_byte;
		};
		struct
		{
			uint8_t be_pad_30[0x3C];
			int32_t skid_slowdown;
		};
		struct
		{
			uint8_t be_pad_31[0x40];
			int32_t skid_speed_slowdown;
		};
		struct
		{
			uint8_t be_pad_32[0x46];
			uint8_t free_turn_timer;
		};
		struct
		{
			uint8_t be_pad_33[0x48];
			int8_t skid_dust_timer;
		};
		struct
		{
			uint8_t be_pad_34[0x49];
			uint8_t bounce_direction;
		};
		struct
		{
			uint8_t be_pad_35[0x4A];
			int32_t bounce_speed_z;
		};
		struct
		{
			uint8_t be_pad_36[0x4E];
			int32_t bounce_step;
		};
		struct
		{
			uint8_t be_pad_37[0x52];
			uint8_t previous_state;
		};
		struct
		{
			uint8_t be_pad_38[0x53];
			uint8_t ignore_screen_edges;
		};
		struct
		{
			uint8_t be_pad_39[0x54];
			uint8_t drift_turned_back;
		};
		struct
		{
			uint8_t be_pad_40[0x55];
			uint8_t drift_done;
		};
		struct
		{
			uint8_t be_pad_41[0x56];
			uint16_t pull_distance_factor;
		};
		struct
		{
			uint8_t be_pad_42[0x58];
			uint16_t unused_hud_word;
		};
		struct
		{
			uint8_t be_pad_43[0x5C];
			uint32_t path_pointer;
		};
		struct
		{
			uint8_t be_pad_44[0x64];
			int32_t ground_speed;
		};
		struct
		{
			uint8_t be_pad_45[0x64];
			uint16_t ground_speed_int;
		};
		struct
		{
			uint8_t be_pad_46[0x68];
			int16_t walk_cycle;
		};
		struct
		{
			uint8_t be_pad_47[0x68];
			uint8_t walk_cycle_high;
		};
		struct
		{
			uint8_t be_pad_48[0x6A];
			int32_t walk_pending_x;
		};
		struct
		{
			uint8_t be_pad_49[0x6E];
			int32_t walk_pending_y;
		};
		struct
		{
			uint8_t be_pad_50[0x72];
			int8_t attack_power;
		};
		struct
		{
			uint8_t be_pad_51[0x73];
			uint8_t alternate_run_toggle;
		};
		struct
		{
			uint8_t be_pad_52[0x75];
			uint8_t joined_health_setting;
		};
		struct
		{
			uint8_t be_pad_53[0x76];
			int32_t previous_x;
		};
		struct
		{
			uint8_t be_pad_54[0x7A];
			int32_t previous_y;
		};
		struct
		{
			uint8_t be_pad_55[0x7E];
			int32_t previous_z;
		};
		struct
		{
			uint8_t be_pad_56[0x7E];
			int16_t previous_z_int;
		};
		struct
		{
			uint8_t be_pad_57[0x81];
			uint8_t previous_z_low;
		};
		struct
		{
			uint8_t be_pad_58[0x84];
			uint16_t screen_edge;
		};
		struct
		{
			uint8_t be_pad_59[0x86];
			uint16_t hud_portrait;
		};
		struct
		{
			uint8_t be_pad_60[0x88];
			uint16_t hud_gauge;
		};
		struct
		{
			uint8_t be_pad_61[0x8A];
			uint16_t heading_snapped;
		};
		struct
		{
			uint8_t be_pad_62[0x94];
			uint32_t push_xy;
		};
		struct
		{
			uint8_t be_pad_63[0x94];
			int16_t push_y;
		};
		struct
		{
			uint8_t be_pad_64[0x96];
			int16_t push_x;
		};
		struct
		{
			uint8_t be_pad_65[0x98];
			int32_t animation_speed;
		};
		struct
		{
			uint8_t be_pad_66[0x98];
			int16_t animation_speed_int;
		};
		struct
		{
			uint8_t be_pad_67[0x9C];
			uint16_t holder;
		};
		struct
		{
			uint8_t be_pad_68[0x9F];
			uint8_t grey_screen_request;
		};
		struct
		{
			uint8_t be_pad_69[0xA0];
			int8_t pushed_out;
		};
		struct
		{
			uint8_t be_pad_70[0xA1];
			int8_t push_out_delay;
		};
		struct
		{
			uint8_t be_pad_71[0xA2];
			int32_t push_out_x;
		};
		struct
		{
			uint8_t be_pad_72[0xA6];
			int32_t push_out_y;
		};
		struct
		{
			uint8_t be_pad_73[0xAA];
			uint16_t fall_draw_depth;
		};
		struct
		{
			uint8_t be_pad_74[0xAC];
			uint16_t jump_first_tile;
		};
		struct
		{
			uint8_t be_pad_75[0xB0];
			uint16_t path_speed;
		};
		struct
		{
			uint8_t be_pad_76[0xB2];
			uint8_t path;
		};
		struct
		{
			uint8_t be_pad_77[0xB3];
			uint8_t unused_reset_byte;
		};
		struct
		{
			uint8_t be_pad_78[0xB4];
			uint8_t mishap_flag;
		};
		struct
		{
			uint8_t be_pad_79[0xB5];
			uint8_t saved_substate;
		};
		struct
		{
			uint8_t be_pad_80[0xB6];
			uint16_t facing_angle;
		};
		struct
		{
			uint8_t be_pad_81[0xB8];
			uint8_t scene_step_seen;
		};
		struct
		{
			uint8_t be_pad_82[0xB9];
			uint8_t path_request;
		};
		struct
		{
			uint8_t be_pad_83[0xBA];
			int32_t scene_zoom;
		};
		struct
		{
			uint8_t be_pad_84[0xBA];
			uint16_t scene_zoom_int;
		};
		struct
		{
			uint8_t be_pad_85[0xBC];
			uint16_t scene_zoom_fraction;
		};
		struct
		{
			uint8_t be_pad_86[0xBE];
			int8_t hud_blink_timer;
		};
		struct
		{
			uint8_t be_pad_87[0xBF];
			uint8_t hud_blink_on;
		};
		struct
		{
			uint8_t be_pad_88[0xC0];
			int16_t path_wait;
		};
		struct
		{
			uint8_t be_pad_89[0xC2];
			uint8_t entry_status;
		};
		struct
		{
			uint8_t be_pad_90[0xC3];
			int8_t hurt_contact_delay;
		};
		struct
		{
			uint8_t be_pad_91[0xC4];
			uint16_t speed_scale;
		};
		struct
		{
			uint8_t be_pad_92[0xC6];
			uint16_t last_damaged;
		};
		struct
		{
			uint8_t be_pad_93[0xC8];
			int32_t escape_progress;
		};
		struct
		{
			uint8_t be_pad_94[0xC8];
			int16_t escape_progress_int;
		};
		struct
		{
			uint8_t be_pad_95[0xCA];
			int16_t escape_progress_low;
		};
		struct
		{
			uint8_t be_pad_96[0xCC];
			uint16_t draw_depth;
		};
		struct
		{
			uint8_t be_pad_97[0xCE];
			int32_t side_step_accumulator;
		};
		struct
		{
			uint8_t be_pad_98[0xCE];
			int16_t side_step_accumulator_int;
		};
		struct
		{
			uint8_t be_pad_99[0xD2];
			int32_t saved_screen_x;
		};
		struct
		{
			uint8_t be_pad_100[0xD6];
			int32_t saved_screen_y;
		};
		struct
		{
			uint8_t be_pad_101[0xDA];
			uint16_t saved_climb_remaining;
		};
		struct
		{
			uint8_t be_pad_102[0xDC];
			uint8_t goal_step;
		};
		struct
		{
			uint8_t be_pad_103[0xDD];
			uint8_t effect_spawned;
		};
		struct
		{
			uint8_t be_pad_104[0xDE];
			uint16_t own_view_y;
		};
		struct
		{
			uint8_t be_pad_105[0xE0];
			uint16_t last_wall;
		};
		struct
		{
			uint8_t be_pad_106[0xE2];
			int8_t wall_timer;
		};
		struct
		{
			uint8_t be_pad_107[0xE3];
			uint8_t drift_anim_step;
		};
		struct
		{
			uint8_t be_pad_108[0xE4];
			uint16_t continue_countdown;
		};
		struct
		{
			uint8_t be_pad_109[0xE4];
			int8_t continue_seconds;
		};
		struct
		{
			uint8_t be_pad_110[0xE5];
			int8_t continue_frames;
		};
		struct
		{
			uint8_t be_pad_111[0xE6];
			uint16_t pull_angle;
		};
		struct
		{
			uint8_t be_pad_112[0xE8];
			uint16_t pull_start_distance;
		};
		struct
		{
			uint8_t be_pad_113[0xEA];
			uint8_t sequence_step;
		};
		struct
		{
			uint8_t be_pad_114[0xEB];
			int8_t ledge_direction;
		};
		struct
		{
			uint8_t be_pad_115[0xEC];
			uint16_t struggle_speed;
		};
		struct
		{
			uint8_t be_pad_116[0xEE];
			int16_t sink_depth;
		};
		struct
		{
			uint8_t be_pad_117[0xF4];
			uint16_t ground_clip_bottom;
		};
		struct
		{
			uint8_t be_pad_118[0x114];
			uint32_t flags;
		};
		struct
		{
			uint8_t be_pad_119[0x118];
			uint16_t swirl_turn_rate;
		};
		struct
		{
			uint8_t be_pad_120[0x11A];
			uint16_t unused_reset_word;
		};
		struct
		{
			uint8_t be_pad_121[0x11C];
			uint8_t unused_jump_byte;
		};
		struct
		{
			uint8_t be_pad_122[0x11D];
			uint8_t enter_on_respawn;
		};
		struct
		{
			uint8_t be_pad_123[0x11E];
			uint16_t object_climb_steps;
		};
		struct
		{
			uint8_t be_pad_124[0x120];
			int8_t climb_hand;
		};
		struct
		{
			uint8_t be_pad_125[0x122];
			uint8_t entry_step;
		};
		struct
		{
			uint8_t be_pad_126[0x123];
			uint8_t hud_message_shown;
		};
		struct
		{
			uint8_t be_pad_127[0x124];
			int16_t jump_frames;
		};
		struct
		{
			uint8_t be_pad_128[0x126];
			uint16_t hud_ring_effect;
		};
		struct
		{
			uint8_t be_pad_129[0x128];
			uint8_t scene_path;
		};
		struct
		{
			uint8_t be_pad_130[0x129];
			uint8_t ending_step;
		};
		struct
		{
			uint8_t be_pad_131[0x12A];
			uint16_t edge_object;
		};
		struct
		{
			uint8_t be_pad_132[0x12C];
			uint16_t stage_rings_shown;
		};
		struct
		{
			uint8_t be_pad_133[0x12E];
			uint8_t fast_climb;
		};
		struct
		{
			uint8_t be_pad_134[0x12F];
			uint8_t sequence_bounced;
		};
		struct
		{
			uint8_t be_pad_135[0x130];
			int32_t climb_base_z;
		};
		struct
		{
			uint8_t be_pad_136[0x130];
			int16_t climb_base_z_int;
		};
		struct
		{
			uint8_t be_pad_137[0x132];
			uint16_t climb_base_z_fraction;
		};
		struct
		{
			uint8_t be_pad_138[0x134];
			uint8_t ending_done;
		};
		struct
		{
			uint8_t be_pad_139[0x135];
			uint8_t game_over_done;
		};
		struct
		{
			uint8_t be_pad_140[0x136];
			uint8_t unused_start_byte;
		};
		struct
		{
			uint8_t be_pad_141[0x137];
			uint8_t stages_reached;
		};
		struct
		{
			uint8_t be_pad_142[0x138];
			uint16_t ridden_object;
		};
		struct
		{
			uint8_t be_pad_143[0x13A];
			uint16_t rings;
		};
		struct
		{
			uint8_t be_pad_144[0x13C];
			uint16_t stage_rings;
		};
		struct
		{
			uint8_t be_pad_145[0x13E];
			uint8_t splash_zone;
		};
		struct
		{
			uint8_t be_pad_146[0x13F];
			uint8_t was_in_splash_zone;
		};
		struct
		{
			uint8_t be_pad_147[0x140];
			uint8_t stage_b_path_done;
		};
		struct
		{
			uint8_t be_pad_148[0x141];
			int8_t rings_to_health;
		};
		struct
		{
			uint8_t be_pad_149[0x144];
			uint16_t hud_gauge_flags;
		};
		struct
		{
			uint8_t be_pad_150[0x146];
			uint16_t hud_gauge_tile;
		};
		struct
		{
			uint8_t be_pad_151[0x148];
			uint16_t hud_gauge_palette;
		};
		struct
		{
			uint8_t be_pad_152[0x14A];
			uint16_t hud_gauge_address;
		};
		struct
		{
			uint8_t be_pad_153[0x14E];
			uint16_t hud_gauge_y;
		};
		struct
		{
			uint8_t be_pad_154[0x150];
			uint16_t hud_gauge_x;
		};
		struct
		{
			uint8_t be_pad_155[0x15A];
			uint16_t hud_gauge_height;
		};
		struct
		{
			uint8_t be_pad_156[0x166];
			uint8_t hud_gauge_health;
		};
		struct
		{
			uint8_t be_pad_157[0x167];
			uint8_t hud_gauge_frame;
		};
		struct
		{
			uint8_t be_pad_158[0x168];
			uint8_t hud_gauge_anim_delay;
		};
		struct
		{
			uint8_t be_pad_159[0x16A];
			uint32_t hud_gauge_anim;
		};
		struct
		{
			uint8_t be_pad_160[0x16E];
			uint8_t hud_gauge_anim_repeats;
		};
		struct
		{
			uint8_t be_pad_161[0x16F];
			uint8_t hud_gauge_reset;
		};
		struct
		{
			uint8_t be_pad_162[0x174];
			uint16_t hud_portrait_flags;
		};
		struct
		{
			uint8_t be_pad_163[0x176];
			uint16_t hud_portrait_tile;
		};
		struct
		{
			uint8_t be_pad_164[0x178];
			uint16_t hud_portrait_palette;
		};
		struct
		{
			uint8_t be_pad_165[0x17E];
			uint16_t hud_portrait_y;
		};
		struct
		{
			uint8_t be_pad_166[0x180];
			uint16_t hud_portrait_x;
		};
		struct
		{
			uint8_t be_pad_167[0x18A];
			uint16_t hud_portrait_height;
		};
		struct
		{
			uint8_t be_pad_168[0x197];
			uint8_t hud_portrait_frame;
		};
		struct
		{
			uint8_t be_pad_169[0x198];
			uint8_t hud_portrait_anim_delay;
		};
		struct
		{
			uint8_t be_pad_170[0x19A];
			uint32_t hud_portrait_anim;
		};
		struct
		{
			uint8_t be_pad_171[0x19E];
			uint8_t hud_portrait_anim_repeats;
		};
		struct
		{
			uint8_t be_pad_172[0x1A4];
			uint16_t hud_ring_effect_flags;
		};
		struct
		{
			uint8_t be_pad_173[0x1A8];
			uint16_t hud_ring_effect_palette;
		};
		struct
		{
			uint8_t be_pad_174[0x1AE];
			uint16_t hud_ring_effect_y;
		};
		struct
		{
			uint8_t be_pad_175[0x1B0];
			uint16_t hud_ring_effect_x;
		};
		struct
		{
			uint8_t be_pad_176[0x1C7];
			uint8_t hud_ring_effect_frame;
		};
		struct
		{
			uint8_t be_pad_177[0x1C8];
			uint8_t hud_ring_effect_anim_delay;
		};
		struct
		{
			uint8_t be_pad_178[0x1C9];
			uint8_t hud_ring_effect_anim_timer;
		};
		struct
		{
			uint8_t be_pad_179[0x1CA];
			uint32_t hud_ring_effect_anim;
		};
		struct
		{
			uint8_t be_pad_180[0x1D2];
			uint32_t join_time;
		};
		struct
		{
			uint8_t be_pad_181[0x1D6];
			uint16_t last_scroll;
		};
		struct
		{
			uint8_t be_pad_182[0x1D8];
			int16_t stall_frames;
		};
	};
};
#else
struct player
{
	uint8_t state;
	uint8_t facing;
	uint8_t pad_02[0x1];
	uint8_t substate;
	int16_t state_timer;
	uint8_t control_lock;
	int8_t jump_delay;
	uint8_t standing_started;
	uint8_t is_joining;
	int16_t trackball_x;
	int16_t trackball_y;
	int16_t invulnerable_timer;
	uint8_t pad_10[0x2];
	uint16_t heading;
	uint16_t object;
	uint8_t pad_16[0x4];
	uint16_t last_hazard;
	union
	{
		int32_t scene_hop_z;
		struct
		{
			uint8_t pad_1C[0x2];
			int16_t scene_hop_z_int;
		};
	};
	int16_t ledge_pullback;
	int16_t ledge_side;
	int32_t slip_distance;
	uint16_t target_heading;
	uint8_t pad_2A[0x2];
	int16_t climb_remaining;
	uint8_t climb_from_top;
	uint8_t hit_stop;
	union
	{
		int32_t step_accumulator;
		uint16_t step_accumulator_low;
		struct
		{
			uint8_t pad_30[0x2];
			int16_t step_accumulator_int;
		};
	};
	union
	{
		int32_t screen_x;
		uint16_t screen_x_fraction;
		struct
		{
			uint8_t pad_34[0x2];
			int16_t screen_x_int;
		};
	};
	int8_t in_game;
	uint8_t unused_hud_byte;
	uint8_t pad_3A[0x2];
	int32_t skid_slowdown;
	int32_t skid_speed_slowdown;
	uint8_t pad_44[0x2];
	uint8_t free_turn_timer;
	uint8_t pad_47[0x1];
	int8_t skid_dust_timer;
	uint8_t bounce_direction;
	int32_t bounce_speed_z;
	int32_t bounce_step;
	uint8_t previous_state;
	uint8_t ignore_screen_edges;
	uint8_t drift_turned_back;
	uint8_t drift_done;
	uint16_t pull_distance_factor;
	uint16_t unused_hud_word;
	uint8_t pad_5A[0x2];
	uint32_t path_pointer;
	uint8_t pad_60[0x4];
	union
	{
		int32_t ground_speed;
		struct
		{
			uint8_t pad_64[0x2];
			uint16_t ground_speed_int;
		};
	};
	union
	{
		int16_t walk_cycle;
		struct
		{
			uint8_t pad_68[0x1];
			uint8_t walk_cycle_high;
		};
	};
	int32_t walk_pending_x;
	int32_t walk_pending_y;
	int8_t attack_power;
	uint8_t alternate_run_toggle;
	uint8_t pad_74[0x1];
	uint8_t joined_health_setting;
	int32_t previous_x;
	int32_t previous_y;
	union
	{
		int32_t previous_z;
		uint8_t previous_z_low;
		struct
		{
			uint8_t pad_7E[0x2];
			int16_t previous_z_int;
		};
	};
	uint8_t pad_82[0x2];
	uint16_t screen_edge;
	uint16_t hud_portrait;
	uint16_t hud_gauge;
	uint16_t heading_snapped;
	uint8_t pad_8C[0x8];
	union
	{
		uint32_t push_xy;
		int16_t push_x;
		struct
		{
			uint8_t pad_94[0x2];
			int16_t push_y;
		};
	};
	union
	{
		int32_t animation_speed;
		struct
		{
			uint8_t pad_98[0x2];
			int16_t animation_speed_int;
		};
	};
	uint16_t holder;
	uint8_t pad_9E[0x1];
	uint8_t grey_screen_request;
	int8_t pushed_out;
	int8_t push_out_delay;
	int32_t push_out_x;
	int32_t push_out_y;
	uint16_t fall_draw_depth;
	uint16_t jump_first_tile;
	uint8_t pad_AE[0x2];
	uint16_t path_speed;
	uint8_t path;
	uint8_t unused_reset_byte;
	uint8_t mishap_flag;
	uint8_t saved_substate;
	uint16_t facing_angle;
	uint8_t scene_step_seen;
	uint8_t path_request;
	union
	{
		int32_t scene_zoom;
		uint16_t scene_zoom_fraction;
		struct
		{
			uint8_t pad_BA[0x2];
			uint16_t scene_zoom_int;
		};
	};
	int8_t hud_blink_timer;
	uint8_t hud_blink_on;
	int16_t path_wait;
	uint8_t entry_status;
	int8_t hurt_contact_delay;
	uint16_t speed_scale;
	uint16_t last_damaged;
	union
	{
		int32_t escape_progress;
		int16_t escape_progress_low;
		struct
		{
			uint8_t pad_C8[0x2];
			int16_t escape_progress_int;
		};
	};
	uint16_t draw_depth;
	union
	{
		int32_t side_step_accumulator;
		struct
		{
			uint8_t pad_CE[0x2];
			int16_t side_step_accumulator_int;
		};
	};
	int32_t saved_screen_x;
	int32_t saved_screen_y;
	uint16_t saved_climb_remaining;
	uint8_t goal_step;
	uint8_t effect_spawned;
	uint16_t own_view_y;
	uint16_t last_wall;
	int8_t wall_timer;
	uint8_t drift_anim_step;
	union
	{
		uint16_t continue_countdown;
		int8_t continue_frames;
		struct
		{
			uint8_t pad_E4[0x1];
			int8_t continue_seconds;
		};
	};
	uint16_t pull_angle;
	uint16_t pull_start_distance;
	uint8_t sequence_step;
	int8_t ledge_direction;
	uint16_t struggle_speed;
	int16_t sink_depth;
	uint8_t pad_F0[0x4];
	uint16_t ground_clip_bottom;
	uint8_t pad_F6[0x1E];
	uint32_t flags;
	uint16_t swirl_turn_rate;
	uint16_t unused_reset_word;
	uint8_t unused_jump_byte;
	uint8_t enter_on_respawn;
	uint16_t object_climb_steps;
	int8_t climb_hand;
	uint8_t pad_121[0x1];
	uint8_t entry_step;
	uint8_t hud_message_shown;
	int16_t jump_frames;
	uint16_t hud_ring_effect;
	uint8_t scene_path;
	uint8_t ending_step;
	uint16_t edge_object;
	uint16_t stage_rings_shown;
	uint8_t fast_climb;
	uint8_t sequence_bounced;
	union
	{
		int32_t climb_base_z;
		uint16_t climb_base_z_fraction;
		struct
		{
			uint8_t pad_130[0x2];
			int16_t climb_base_z_int;
		};
	};
	uint8_t ending_done;
	uint8_t game_over_done;
	uint8_t unused_start_byte;
	uint8_t stages_reached;
	uint16_t ridden_object;
	uint16_t rings;
	uint16_t stage_rings;
	uint8_t splash_zone;
	uint8_t was_in_splash_zone;
	uint8_t stage_b_path_done;
	int8_t rings_to_health;
	uint8_t pad_142[0x2];
	uint16_t hud_gauge_flags;
	uint16_t hud_gauge_tile;
	uint16_t hud_gauge_palette;
	uint16_t hud_gauge_address;
	uint8_t pad_14C[0x2];
	uint16_t hud_gauge_y;
	uint16_t hud_gauge_x;
	uint8_t pad_152[0x8];
	uint16_t hud_gauge_height;
	uint8_t pad_15C[0xA];
	uint8_t hud_gauge_health;
	uint8_t hud_gauge_frame;
	uint8_t hud_gauge_anim_delay;
	uint8_t pad_169[0x1];
	uint32_t hud_gauge_anim;
	uint8_t hud_gauge_anim_repeats;
	uint8_t hud_gauge_reset;
	uint8_t pad_170[0x4];
	uint16_t hud_portrait_flags;
	uint16_t hud_portrait_tile;
	uint16_t hud_portrait_palette;
	uint8_t pad_17A[0x4];
	uint16_t hud_portrait_y;
	uint16_t hud_portrait_x;
	uint8_t pad_182[0x8];
	uint16_t hud_portrait_height;
	uint8_t pad_18C[0xB];
	uint8_t hud_portrait_frame;
	uint8_t hud_portrait_anim_delay;
	uint8_t pad_199[0x1];
	uint32_t hud_portrait_anim;
	uint8_t hud_portrait_anim_repeats;
	uint8_t pad_19F[0x5];
	uint16_t hud_ring_effect_flags;
	uint8_t pad_1A6[0x2];
	uint16_t hud_ring_effect_palette;
	uint8_t pad_1AA[0x4];
	uint16_t hud_ring_effect_y;
	uint16_t hud_ring_effect_x;
	uint8_t pad_1B2[0x15];
	uint8_t hud_ring_effect_frame;
	uint8_t hud_ring_effect_anim_delay;
	uint8_t hud_ring_effect_anim_timer;
	uint32_t hud_ring_effect_anim;
	uint8_t pad_1CE[0x4];
	uint32_t join_time;
	uint16_t last_scroll;
	int16_t stall_frames;
	uint8_t pad_1DA[0x26];
};
#endif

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
		uint8_t axis;
	};
	int16_t push_y;
	union
	{
		int16_t x_per_rise;
		uint8_t ride;
	};
	int16_t height;
	int16_t top_z;
	uint16_t along_min;
	uint16_t along_length;
	uint16_t rise;
};

struct floor_block_type
{
	uint8_t floor_type;
	uint8_t pad_01[0x1];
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
	uint16_t shadow_offset;
	uint16_t blend_factor;
};

struct restart_point_record
{
	uint16_t position;
	uint8_t pad_02[0x6];
};

struct stage_palette
{
	uint32_t source;
	uint32_t halfword_count;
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

struct event_0f_message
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
	uint16_t last_frame;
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
	uint16_t sprite_scale;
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
	uint16_t last_frame;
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
	uint16_t dy;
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
	uint8_t pad_01[0x4F];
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

struct stage_object_record_2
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
	uint8_t animation_speed;
	int8_t animation_timer;
	uint8_t animation_frame;
	uint8_t kind;
	uint32_t animation;
	uint32_t handler;
	int8_t sprite_offset_x;
	int8_t sprite_offset_y;
	uint16_t hitbox_height;
};

struct sprite_part_list
{
	uint16_t count;
	uint16_t part_0_frame;
	uint8_t pad_04[0x6];
	uint16_t part_1_frame;
	uint8_t pad_0C[0x76];
};

struct sprite_part
{
	uint16_t frame;
	uint16_t flags;
	int8_t dx;
	int8_t dy;
	uint16_t palette;
};

struct frame_animation
{
	uint16_t last_frame;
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

struct clip_entry
{
	uint16_t draw_next;
	uint16_t command;
	uint16_t bottom;
	uint16_t left;
	uint16_t right;
	uint16_t unk_0A;
	uint16_t unk_0C;
	uint16_t unk_0E;
	uint16_t unk_10;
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
	union
	{
		uint32_t counts_long;
		uint8_t coins;
		uint16_t counts;
		struct
		{
			uint8_t pad_00[0x1];
			uint8_t credits;
			uint8_t bonus_coins;
			uint8_t changed;
		};
	};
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
	uint8_t pad_00[0x36];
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
	uint8_t flags;
	uint8_t pad_01[0x1];
	int32_t factor;
	uint16_t direction_table;
};

struct sand_block_part_list
{
	uint16_t count;
	uint8_t pad_02[0x6];
	uint16_t first_palette;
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
	union
	{
		uint32_t rings_long;
		int16_t rings;
		struct
		{
			uint8_t pad_00[0x2];
			union
			{
				uint16_t character_and_stages;
				uint8_t character;
				struct
				{
					uint8_t pad_02[0x1];
					uint8_t stages_reached;
				};
			};
		};
	};
	union
	{
		uint32_t initials;
		uint8_t first_initial;
		struct
		{
			uint8_t pad_04[0x1];
			uint8_t second_initial;
			uint8_t third_initial;
			uint8_t initials_pad;
		};
	};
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

struct palette_set_cycle
{
	uint32_t frames;
	uint32_t dest;
	uint8_t timer;
	uint8_t rows_left;
	uint8_t delay;
	uint8_t rows;
	int8_t frame;
	int8_t frame_count;
	uint8_t pad_0E[0x2];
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
	union
	{
		uint16_t pulse_timers;
		uint8_t on_frames;
		struct
		{
			uint8_t pad_00[0x1];
			uint8_t off_frames;
		};
	};
	uint8_t pending_coins;
	uint8_t chute_multiplier;
};

struct text_cell_position
{
	uint8_t column;
	uint8_t row;
};

struct polygon_span
{
	uint32_t address;
	int16_t length;
};

struct quad_vertex
{
	int16_t x;
	int16_t y;
};

struct picture_colour_slot
{
	uint8_t next;
	uint8_t previous;
	uint8_t colour;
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

struct vblank_copy
{
	uint32_t source;
	uint32_t dest;
	uint16_t halfwords;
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
};

struct queued_string
{
	int16_t x;
	int16_t y;
	uint16_t palette;
	uint16_t scale;
	uint32_t text;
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

struct vram_script_address
{
	uint16_t cell;
};

struct vram_script_cell_run
{
	uint8_t count;
	uint16_t cell;
};

struct vram_script_byte_cells
{
	uint8_t count;
	uint8_t high_byte;
};

struct vram_script_word_cells
{
	uint8_t count;
};

struct vram_script_page_clear
{
	uint16_t cell;
	uint8_t pages;
};

struct video_register_defaults_tail
{
	uint32_t text_backdrop_control;
	uint32_t bitmap_scroll;
	uint32_t bitmap_control;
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

_Static_assert(sizeof(struct object) == 0xA0, "struct object has the size of the game's blocks");
_Static_assert(sizeof(struct player) == 0x200, "struct player has the size of the game's blocks");
_Static_assert(sizeof(struct object_type_record) == 0x8, "struct object_type_record has the size of the program ROM's records");
_Static_assert(sizeof(struct type_spawn_record) == 0xE, "struct type_spawn_record has the size of the program ROM's records");
_Static_assert(sizeof(struct handler_spawn_record) == 0xC, "struct handler_spawn_record has the size of the program ROM's records");
_Static_assert(sizeof(struct object_start_list) == 0x2, "struct object_start_list has the size of the program ROM's records");
_Static_assert(sizeof(struct machine_fireball_spawns) == 0x2, "struct machine_fireball_spawns has the size of the program ROM's records");
_Static_assert(sizeof(struct machine_fireball_spawn) == 0xE, "struct machine_fireball_spawn has the size of the program ROM's records");
_Static_assert(sizeof(struct ring_row) == 0xC, "struct ring_row has the size of the program ROM's records");
_Static_assert(sizeof(struct group_spawn_record) == 0x18, "struct group_spawn_record has the size of the program ROM's records");
_Static_assert(sizeof(struct sprite_buffer_swap) == 0x4, "struct sprite_buffer_swap has the size of the program ROM's records");
_Static_assert(sizeof(struct sine_and_cosine) == 0x202, "struct sine_and_cosine has the size of the program ROM's records");
_Static_assert(sizeof(struct floor_attribute_record) == 0x10, "struct floor_attribute_record has the size of the program ROM's records");
_Static_assert(sizeof(struct floor_block_type) == 0x4, "struct floor_block_type has the size of the program ROM's records");
_Static_assert(sizeof(struct floor_outline_list) == 0x2, "struct floor_outline_list has the size of the program ROM's records");
_Static_assert(sizeof(struct floor_outline) == 0x10, "struct floor_outline has the size of the program ROM's records");
_Static_assert(sizeof(struct floor_outline_corner) == 0x4, "struct floor_outline_corner has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_event) == 0x4, "struct stage_event has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_link_point) == 0x4, "struct stage_link_point has the size of the program ROM's records");
_Static_assert(sizeof(struct layer_blend_list) == 0x1, "struct layer_blend_list has the size of the program ROM's records");
_Static_assert(sizeof(struct layer_blend_record) == 0x6, "struct layer_blend_record has the size of the program ROM's records");
_Static_assert(sizeof(struct restart_point_record) == 0x8, "struct restart_point_record has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_palette) == 0x8, "struct stage_palette has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_name_banner) == 0x4, "struct stage_name_banner has the size of the program ROM's records");
_Static_assert(sizeof(struct scroll_mode_step) == 0x4, "struct scroll_mode_step has the size of the program ROM's records");
_Static_assert(sizeof(struct event_0f_message) == 0xA, "struct event_0f_message has the size of the program ROM's records");
_Static_assert(sizeof(struct message_box_kind) == 0x8, "struct message_box_kind has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_06_lightning_strike) == 0xA, "struct stage_06_lightning_strike has the size of the program ROM's records");
_Static_assert(sizeof(struct event_1a_scroll_step) == 0x6, "struct event_1a_scroll_step has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_03_floor_block_kind) == 0x4, "struct stage_03_floor_block_kind has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_03_floor_block_shape) == 0x4, "struct stage_03_floor_block_shape has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_03_floor_block_animation) == 0x8, "struct stage_03_floor_block_animation has the size of the program ROM's records");
_Static_assert(sizeof(struct rock_debris_piece) == 0xC, "struct rock_debris_piece has the size of the program ROM's records");
_Static_assert(sizeof(struct spiked_roller_kind) == 0x7, "struct spiked_roller_kind has the size of the program ROM's records");
_Static_assert(sizeof(struct spiked_roller_chase_step) == 0xA, "struct spiked_roller_chase_step has the size of the program ROM's records");
_Static_assert(sizeof(struct spiked_roller_layout) == 0x10, "struct spiked_roller_layout has the size of the program ROM's records");
_Static_assert(sizeof(struct spiked_roller_part) == 0xE, "struct spiked_roller_part has the size of the program ROM's records");
_Static_assert(sizeof(struct spiked_roller_event) == 0x8, "struct spiked_roller_event has the size of the program ROM's records");
_Static_assert(sizeof(struct door_roller_spawn) == 0x6, "struct door_roller_spawn has the size of the program ROM's records");
_Static_assert(sizeof(struct door_fragment) == 0xA, "struct door_fragment has the size of the program ROM's records");
_Static_assert(sizeof(struct fireball_emitter_list) == 0x6, "struct fireball_emitter_list has the size of the program ROM's records");
_Static_assert(sizeof(struct fireball_type) == 0x10, "struct fireball_type has the size of the program ROM's records");
_Static_assert(sizeof(struct machine_fire_script_step) == 0xA, "struct machine_fire_script_step has the size of the program ROM's records");
_Static_assert(sizeof(struct cage_bar_animation) == 0x8, "struct cage_bar_animation has the size of the program ROM's records");
_Static_assert(sizeof(struct fire_vent_spawn) == 0xA, "struct fire_vent_spawn has the size of the program ROM's records");
_Static_assert(sizeof(struct icicle_dropper_record) == 0xC, "struct icicle_dropper_record has the size of the program ROM's records");
_Static_assert(sizeof(struct icicle_dropper_step) == 0xC, "struct icicle_dropper_step has the size of the program ROM's records");
_Static_assert(sizeof(struct sink_swirl_effect) == 0xA, "struct sink_swirl_effect has the size of the program ROM's records");
_Static_assert(sizeof(struct object_start_place) == 0x8, "struct object_start_place has the size of the program ROM's records");
_Static_assert(sizeof(struct river_raft_entry) == 0x8, "struct river_raft_entry has the size of the program ROM's records");
_Static_assert(sizeof(struct geyser_front_record) == 0x6, "struct geyser_front_record has the size of the program ROM's records");
_Static_assert(sizeof(struct chase_step_at_scroll) == 0xA, "struct chase_step_at_scroll has the size of the program ROM's records");
_Static_assert(sizeof(struct listed_geyser) == 0xA, "struct listed_geyser has the size of the program ROM's records");
_Static_assert(sizeof(struct stone_block_position) == 0x8, "struct stone_block_position has the size of the program ROM's records");
_Static_assert(sizeof(struct geyser_line_start) == 0x8, "struct geyser_line_start has the size of the program ROM's records");
_Static_assert(sizeof(struct geyser_line_step) == 0x8, "struct geyser_line_step has the size of the program ROM's records");
_Static_assert(sizeof(struct propeller_machine_animation_step) == 0x4, "struct propeller_machine_animation_step has the size of the program ROM's records");
_Static_assert(sizeof(struct rope_bridge_rope_offset) == 0x4, "struct rope_bridge_rope_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct spike_panel_screen_offset) == 0x4, "struct spike_panel_screen_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct spike_panel_part_offset) == 0x6, "struct spike_panel_part_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct flame_machine_offset) == 0x4, "struct flame_machine_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct flame_machine_arm_sway) == 0x2, "struct flame_machine_arm_sway has the size of the program ROM's records");
_Static_assert(sizeof(struct spiked_disc_hold_offset) == 0x4, "struct spiked_disc_hold_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct hitbox_size_pair) == 0x4, "struct hitbox_size_pair has the size of the program ROM's records");
_Static_assert(sizeof(struct hitbox_offset_pair) == 0x2, "struct hitbox_offset_pair has the size of the program ROM's records");
_Static_assert(sizeof(struct crawler_walk_row) == 0x6, "struct crawler_walk_row has the size of the program ROM's records");
_Static_assert(sizeof(struct hitbox_size_and_offset) == 0x6, "struct hitbox_size_and_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct crawler_piece_offset) == 0x4, "struct crawler_piece_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct fence_offset) == 0x4, "struct fence_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct fence_post_box) == 0x4, "struct fence_post_box has the size of the program ROM's records");
_Static_assert(sizeof(struct fence_post_box_offset) == 0x2, "struct fence_post_box_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct sprite_palette_cycle) == 0x2, "struct sprite_palette_cycle has the size of the program ROM's records");
_Static_assert(sizeof(struct hud_step_list) == 0x2, "struct hud_step_list has the size of the program ROM's records");
_Static_assert(sizeof(struct eggman_speech_step) == 0x4, "struct eggman_speech_step has the size of the program ROM's records");
_Static_assert(sizeof(struct how_to_play_button_press) == 0x4, "struct how_to_play_button_press has the size of the program ROM's records");
_Static_assert(sizeof(struct coin_setting_value) == 0x4, "struct coin_setting_value has the size of the program ROM's records");
_Static_assert(sizeof(struct ending_tower_frame) == 0x6, "struct ending_tower_frame has the size of the program ROM's records");
_Static_assert(sizeof(struct ending_explosion_frame) == 0x4, "struct ending_explosion_frame has the size of the program ROM's records");
_Static_assert(sizeof(struct ending_music_cue) == 0x4, "struct ending_music_cue has the size of the program ROM's records");
_Static_assert(sizeof(struct ending_timed_frame) == 0x4, "struct ending_timed_frame has the size of the program ROM's records");
_Static_assert(sizeof(struct ending_timed_palette) == 0x4, "struct ending_timed_palette has the size of the program ROM's records");
_Static_assert(sizeof(struct scenery_kind_record) == 0xC, "struct scenery_kind_record has the size of the program ROM's records");
_Static_assert(sizeof(struct group_leader_hold_record) == 0x8, "struct group_leader_hold_record has the size of the program ROM's records");
_Static_assert(sizeof(struct tornado_start_record) == 0x8, "struct tornado_start_record has the size of the program ROM's records");
_Static_assert(sizeof(struct tornado_path_step) == 0xE, "struct tornado_path_step has the size of the program ROM's records");
_Static_assert(sizeof(struct default_ranking_record) == 0x8, "struct default_ranking_record has the size of the program ROM's records");
_Static_assert(sizeof(struct wall_kind_offsets) == 0x6, "struct wall_kind_offsets has the size of the program ROM's records");
_Static_assert(sizeof(struct wall_kind_parts) == 0xE, "struct wall_kind_parts has the size of the program ROM's records");
_Static_assert(sizeof(struct timed_spawn) == 0x4, "struct timed_spawn has the size of the program ROM's records");
_Static_assert(sizeof(struct crt_test_color_bar_row) == 0x5, "struct crt_test_color_bar_row has the size of the program ROM's records");
_Static_assert(sizeof(struct sound_command_bytes) == 0x2, "struct sound_command_bytes has the size of the program ROM's records");
_Static_assert(sizeof(struct chooser_voice_row) == 0x4, "struct chooser_voice_row has the size of the program ROM's records");
_Static_assert(sizeof(struct map_icon_position) == 0x4, "struct map_icon_position has the size of the program ROM's records");
_Static_assert(sizeof(struct crt_test_line) == 0x8, "struct crt_test_line has the size of the program ROM's records");
_Static_assert(sizeof(struct screen_sign_kind) == 0x6, "struct screen_sign_kind has the size of the program ROM's records");
_Static_assert(sizeof(struct ram_target_damage_step) == 0x4, "struct ram_target_damage_step has the size of the program ROM's records");
_Static_assert(sizeof(struct falling_rock) == 0xE, "struct falling_rock has the size of the program ROM's records");
_Static_assert(sizeof(struct line_direction_step) == 0x4, "struct line_direction_step has the size of the program ROM's records");
_Static_assert(sizeof(struct flood_fill_record) == 0x1A, "struct flood_fill_record has the size of the game's blocks");
_Static_assert(sizeof(struct floor_block) == 0x16, "struct floor_block has the size of the program ROM's records");
_Static_assert(sizeof(struct bridge_load) == 0x50, "struct bridge_load has the size of the game's blocks");
_Static_assert(sizeof(struct stage_object_record) == 0x16, "struct stage_object_record has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_object_record_2) == 0x18, "struct stage_object_record_2 has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_object_template) == 0x1A, "struct stage_object_template has the size of the program ROM's records");
_Static_assert(sizeof(struct sprite_part_list) == 0x82, "struct sprite_part_list has the size of the game's blocks");
_Static_assert(sizeof(struct sprite_part) == 0x8, "struct sprite_part has the size of the game's blocks");
_Static_assert(sizeof(struct frame_animation) == 0x2, "struct frame_animation has the size of the program ROM's records");
_Static_assert(sizeof(struct animation_step) == 0x4, "struct animation_step has the size of the program ROM's records");
_Static_assert(sizeof(struct sign_kind) == 0xC, "struct sign_kind has the size of the program ROM's records");
_Static_assert(sizeof(struct back_zone_record) == 0x6, "struct back_zone_record has the size of the program ROM's records");
_Static_assert(sizeof(struct metal_wall_part_offset) == 0x2, "struct metal_wall_part_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct wall_spawn) == 0xE, "struct wall_spawn has the size of the program ROM's records");
_Static_assert(sizeof(struct object_pair_template) == 0x1A, "struct object_pair_template has the size of the program ROM's records");
_Static_assert(sizeof(struct fireball_shot) == 0xC, "struct fireball_shot has the size of the program ROM's records");
_Static_assert(sizeof(struct tornado_hazard) == 0x4, "struct tornado_hazard has the size of the program ROM's records");
_Static_assert(sizeof(struct sinkhole_growth) == 0x4, "struct sinkhole_growth has the size of the program ROM's records");
_Static_assert(sizeof(struct centipede_path_point) == 0x4, "struct centipede_path_point has the size of the game's blocks");
_Static_assert(sizeof(struct clip_entry) == 0x12, "struct clip_entry has the size of the game's blocks");
_Static_assert(sizeof(struct grate_debris_piece) == 0xA, "struct grate_debris_piece has the size of the program ROM's records");
_Static_assert(sizeof(struct opening_scene_position) == 0x6, "struct opening_scene_position has the size of the program ROM's records");
_Static_assert(sizeof(struct leader_spawn) == 0xB, "struct leader_spawn has the size of the program ROM's records");
_Static_assert(sizeof(struct ice_leader_spawn) == 0xB, "struct ice_leader_spawn has the size of the program ROM's records");
_Static_assert(sizeof(struct credit_block) == 0x4, "struct credit_block has the size of the game's blocks");
_Static_assert(sizeof(struct trackball_motion) == 0x4, "struct trackball_motion has the size of the game's blocks");
_Static_assert(sizeof(struct flagged_step) == 0x4, "struct flagged_step has the size of the program ROM's records");
_Static_assert(sizeof(struct player_palette_list) == 0x8, "struct player_palette_list has the size of the program ROM's records");
_Static_assert(sizeof(struct edge_voice_scroll_range) == 0x4, "struct edge_voice_scroll_range has the size of the program ROM's records");
_Static_assert(sizeof(struct screen_edge_push) == 0x4, "struct screen_edge_push has the size of the program ROM's records");
_Static_assert(sizeof(struct slope_speed_pair) == 0x4, "struct slope_speed_pair has the size of the program ROM's records");
_Static_assert(sizeof(struct floor_type_player_state) == 0x1, "struct floor_type_player_state has the size of the program ROM's records");
_Static_assert(sizeof(struct teeter_record) == 0x2, "struct teeter_record has the size of the program ROM's records");
_Static_assert(sizeof(struct teeter_animation_offsets) == 0x4, "struct teeter_animation_offsets has the size of the program ROM's records");
_Static_assert(sizeof(struct shocked_palette_row) == 0x10, "struct shocked_palette_row has the size of the program ROM's records");
_Static_assert(sizeof(struct edge_hang_animations) == 0x3C, "struct edge_hang_animations has the size of the program ROM's records");
_Static_assert(sizeof(struct player_bounce_record) == 0x6, "struct player_bounce_record has the size of the program ROM's records");
_Static_assert(sizeof(struct knocked_out_entry) == 0x4, "struct knocked_out_entry has the size of the program ROM's records");
_Static_assert(sizeof(struct restart_point) == 0x8, "struct restart_point has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_start_point) == 0x6, "struct stage_start_point has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_goal) == 0xC, "struct stage_goal has the size of the program ROM's records");
_Static_assert(sizeof(struct stage_goal_line_range) == 0x4, "struct stage_goal_line_range has the size of the program ROM's records");
_Static_assert(sizeof(struct player_path_step) == 0x8, "struct player_path_step has the size of the program ROM's records");
_Static_assert(sizeof(struct hud_portrait_sprite) == 0x4, "struct hud_portrait_sprite has the size of the program ROM's records");
_Static_assert(sizeof(struct hud_palette_cycle) == 0x2, "struct hud_palette_cycle has the size of the program ROM's records");
_Static_assert(sizeof(struct floor_slope) == 0x8, "struct floor_slope has the size of the program ROM's records");
_Static_assert(sizeof(struct sand_block_part_list) == 0xA, "struct sand_block_part_list has the size of the program ROM's records");
_Static_assert(sizeof(struct flagged_animation_start) == 0x8, "struct flagged_animation_start has the size of the program ROM's records");
_Static_assert(sizeof(struct debris_path_step) == 0x8, "struct debris_path_step has the size of the program ROM's records");
_Static_assert(sizeof(struct dust_cloud_frame) == 0x4, "struct dust_cloud_frame has the size of the program ROM's records");
_Static_assert(sizeof(struct credit_part) == 0x8, "struct credit_part has the size of the program ROM's records");
_Static_assert(sizeof(struct screen_point) == 0x4, "struct screen_point has the size of the program ROM's records");
_Static_assert(sizeof(struct map_marker_layout) == 0xC, "struct map_marker_layout has the size of the program ROM's records");
_Static_assert(sizeof(struct map_marker_blink) == 0xA, "struct map_marker_blink has the size of the program ROM's records");
_Static_assert(sizeof(struct wipe_window) == 0x6, "struct wipe_window has the size of the program ROM's records");
_Static_assert(sizeof(struct ranking_record) == 0x8, "struct ranking_record has the size of the game's blocks");
_Static_assert(sizeof(struct ranking_row_number) == 0x2, "struct ranking_row_number has the size of the program ROM's records");
_Static_assert(sizeof(struct ring_tally_portrait) == 0x8, "struct ring_tally_portrait has the size of the program ROM's records");
_Static_assert(sizeof(struct ring_tally_result_faces) == 0x4, "struct ring_tally_result_faces has the size of the program ROM's records");
_Static_assert(sizeof(struct geyser_rise_step) == 0x4, "struct geyser_rise_step has the size of the program ROM's records");
_Static_assert(sizeof(struct palette_set_cycle) == 0x10, "struct palette_set_cycle has the size of the game's blocks");
_Static_assert(sizeof(struct palette_cycle) == 0x5, "struct palette_cycle has the size of the game's blocks");
_Static_assert(sizeof(struct coin_counter) == 0x4, "struct coin_counter has the size of the game's blocks");
_Static_assert(sizeof(struct text_cell_position) == 0x2, "struct text_cell_position has the size of the program ROM's records");
_Static_assert(sizeof(struct polygon_span) == 0x6, "struct polygon_span has the size of the game's blocks");
_Static_assert(sizeof(struct quad_vertex) == 0x4, "struct quad_vertex has the size of the game's blocks");
_Static_assert(sizeof(struct picture_colour_slot) == 0x3, "struct picture_colour_slot has the size of the game's blocks");
_Static_assert(sizeof(struct saved_bitmap_rect) == 0x8, "struct saved_bitmap_rect has the size of the game's blocks");
_Static_assert(sizeof(struct demo_header) == 0x10, "struct demo_header has the size of the program ROM's records");
_Static_assert(sizeof(struct vblank_copy) == 0xA, "struct vblank_copy has the size of the game's blocks");
_Static_assert(sizeof(struct sprite_frame_record) == 0x8, "struct sprite_frame_record has the size of the program ROM's records");
_Static_assert(sizeof(struct string_record) == 0x8, "struct string_record has the size of the program ROM's records");
_Static_assert(sizeof(struct queued_string) == 0xC, "struct queued_string has the size of the game's blocks");
_Static_assert(sizeof(struct placed_text) == 0x2, "struct placed_text has the size of the program ROM's records");
_Static_assert(sizeof(struct tilemap_skip) == 0x1, "struct tilemap_skip has the size of the program ROM's records");
_Static_assert(sizeof(struct tilemap_long_skip) == 0x2, "struct tilemap_long_skip has the size of the program ROM's records");
_Static_assert(sizeof(struct vram_script_address) == 0x2, "struct vram_script_address has the size of the program ROM's records");
_Static_assert(sizeof(struct vram_script_cell_run) == 0x3, "struct vram_script_cell_run has the size of the program ROM's records");
_Static_assert(sizeof(struct vram_script_byte_cells) == 0x2, "struct vram_script_byte_cells has the size of the program ROM's records");
_Static_assert(sizeof(struct vram_script_word_cells) == 0x1, "struct vram_script_word_cells has the size of the program ROM's records");
_Static_assert(sizeof(struct vram_script_page_clear) == 0x3, "struct vram_script_page_clear has the size of the program ROM's records");
_Static_assert(sizeof(struct video_register_defaults_tail) == 0xC, "struct video_register_defaults_tail has the size of the program ROM's records");
_Static_assert(sizeof(struct palette_load_list) == 0x2, "struct palette_load_list has the size of the program ROM's records");
_Static_assert(sizeof(struct palette_list_entry) == 0x8, "struct palette_list_entry has the size of the program ROM's records");
_Static_assert(sizeof(struct palette_pens_1_15) == 0x1E, "struct palette_pens_1_15 has the size of the program ROM's records");
_Static_assert(sizeof(struct palette_repeat_source) == 0x4, "struct palette_repeat_source has the size of the program ROM's records");
_Static_assert(sizeof(struct chase_step_with_limit) == 0xC, "struct chase_step_with_limit has the size of the program ROM's records");
_Static_assert(sizeof(struct biting_head_path_entry) == 0xE, "struct biting_head_path_entry has the size of the program ROM's records");
_Static_assert(sizeof(struct bridge_fire_script_entry) == 0xC, "struct bridge_fire_script_entry has the size of the program ROM's records");
_Static_assert(sizeof(struct fire_front_path_start) == 0x8, "struct fire_front_path_start has the size of the program ROM's records");
_Static_assert(sizeof(struct biting_head_path_start) == 0x4, "struct biting_head_path_start has the size of the program ROM's records");
_Static_assert(sizeof(struct rising_saw_path_start) == 0x6, "struct rising_saw_path_start has the size of the program ROM's records");
_Static_assert(sizeof(struct brick_wall_brick) == 0xC, "struct brick_wall_brick has the size of the program ROM's records");
_Static_assert(sizeof(struct brick_look) == 0x2, "struct brick_look has the size of the program ROM's records");
_Static_assert(sizeof(struct brick_dust_puff) == 0x8, "struct brick_dust_puff has the size of the program ROM's records");
_Static_assert(sizeof(struct biting_head_bite_step) == 0x4, "struct biting_head_bite_step has the size of the program ROM's records");
_Static_assert(sizeof(struct grate_step_debris_list) == 0x2, "struct grate_step_debris_list has the size of the program ROM's records");
_Static_assert(sizeof(struct burning_boulder_record) == 0x8, "struct burning_boulder_record has the size of the program ROM's records");
_Static_assert(sizeof(struct burning_boulder_flame_offset) == 0x6, "struct burning_boulder_flame_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct falling_ember_speed) == 0x4, "struct falling_ember_speed has the size of the program ROM's records");
_Static_assert(sizeof(struct scene_carrier_record) == 0x14, "struct scene_carrier_record has the size of the program ROM's records");
_Static_assert(sizeof(struct lava_steam_puff_offset) == 0x4, "struct lava_steam_puff_offset has the size of the program ROM's records");
_Static_assert(sizeof(struct group_slot_trigger_record) == 0x6, "struct group_slot_trigger_record has the size of the program ROM's records");

#define OBJECT(address) ((struct object *)ram(address))
#define PLAYER(address) ((struct player *)ram(address))
#define OBJECT_TYPE_RECORD(address) ((const struct object_type_record *)data_at(address))
#define TYPE_SPAWN_RECORD(address) ((const struct type_spawn_record *)data_at(address))
#define HANDLER_SPAWN_RECORD(address) ((const struct handler_spawn_record *)data_at(address))
#define OBJECT_START_LIST(address) ((const struct object_start_list *)data_at(address))
#define OBJECT_START_HANDLERS(address) ((const uint32_t *)data_at(address))
#define MACHINE_FIREBALL_SPAWNS(address) ((const struct machine_fireball_spawns *)data_at(address))
#define MACHINE_FIREBALL_SPAWN(address) ((const struct machine_fireball_spawn *)data_at(address))
#define ROM_CHIP_CHECKSUMS(address) ((const uint16_t *)data_at(address))
#define RING_ROW(address) ((const struct ring_row *)data_at(address))
#define GROUP_SPAWN_RECORD(address) ((const struct group_spawn_record *)data_at(address))
#define SPRITE_CONTROL_SETTINGS(address) ((const uint8_t *)data_at(address))
#define SPRITE_BUFFER_SWAP(address) ((const struct sprite_buffer_swap *)data_at(address))
#define SINE_AND_COSINE(address) ((const struct sine_and_cosine *)data_at(address))
#define FLOOR_ATTRIBUTE_RECORD(address) ((const struct floor_attribute_record *)data_at(address))
#define FLOOR_BLOCK_TYPE(address) ((const struct floor_block_type *)data_at(address))
#define FLOOR_OUTLINE_LIST(address) ((const struct floor_outline_list *)data_at(address))
#define FLOOR_OUTLINE(address) ((const struct floor_outline *)data_at(address))
#define FLOOR_OUTLINE_CORNER(address) ((const struct floor_outline_corner *)data_at(address))
#define STAGE_EVENT(address) ((const struct stage_event *)data_at(address))
#define STAGE_LINK_POINT(address) ((const struct stage_link_point *)data_at(address))
#define LAYER_BLEND_LIST(address) ((const struct layer_blend_list *)data_at(address))
#define LAYER_BLEND_RECORD(address) ((const struct layer_blend_record *)data_at(address))
#define RESTART_POINT_RECORD(address) ((const struct restart_point_record *)data_at(address))
#define STAGE_PALETTE(address) ((const struct stage_palette *)data_at(address))
#define STAGE_NAME_BANNER(address) ((const struct stage_name_banner *)data_at(address))
#define SECTION_SCROLL_SPEEDS(address) ((const uint8_t *)data_at(address))
#define SECTION_FOLLOW_SPEEDS(address) ((const uint8_t *)data_at(address))
#define SECTION_CAMERA_LIMITS(address) ((const int16_t *)data_at(address))
#define SECTION_DIRECTIONS(address) ((const int16_t *)data_at(address))
#define SECTION_END_POSITIONS(address) ((const uint16_t *)data_at(address))
#define SCROLL_MODE_STEP(address) ((const struct scroll_mode_step *)data_at(address))
#define FAST_SCROLL_STARTS(address) ((const uint16_t *)data_at(address))
#define SCROLL_QUADRANT_SINES(address) ((const int16_t *)data_at(address))
#define STAGE_START_TILE_SETS(address) ((const uint32_t *)data_at(address))
#define BLOCK_TILE_SETS(address) ((const uint8_t *)data_at(address))
#define TILE_SET_VRAM_SCRIPTS(address) ((const uint32_t *)data_at(address))
#define STAGE_SECTION_LIST_OFFSETS(address) ((const uint16_t *)data_at(address))
#define SECTION_VALUES(address) ((const uint16_t *)data_at(address))
#define NBG_LAYER_PRIORITIES(address) ((const uint8_t *)data_at(address))
#define NBG3_BLOCK_PAGES(address) ((const uint8_t *)data_at(address))
#define NBG3_QUADRANTS(address) ((const uint8_t *)data_at(address))
#define BRIDGE_SAG_DEPTHS(address) ((const uint8_t *)data_at(address))
#define TILE_BANK_SELECTS(address) ((const uint8_t *)data_at(address))
#define EVENT_0F_MESSAGE(address) ((const struct event_0f_message *)data_at(address))
#define MESSAGE_BOX_KIND(address) ((const struct message_box_kind *)data_at(address))
#define STAGE_06_LIGHTNING_STRIKE(address) ((const struct stage_06_lightning_strike *)data_at(address))
#define EVENT_1A_SCROLL_STEP(address) ((const struct event_1a_scroll_step *)data_at(address))
#define STAGE_03_FLOOR_BLOCK_KIND(address) ((const struct stage_03_floor_block_kind *)data_at(address))
#define STAGE_03_FLOOR_BLOCK_SHAPE(address) ((const struct stage_03_floor_block_shape *)data_at(address))
#define STAGE_03_FLOOR_BLOCK_ANIMATION(address) ((const struct stage_03_floor_block_animation *)data_at(address))
#define SPIKED_ROLLER_START_FRAMES(address) ((const uint8_t *)data_at(address))
#define ROCK_DEBRIS_PIECE(address) ((const struct rock_debris_piece *)data_at(address))
#define SPIKED_ROLLER_KIND(address) ((const struct spiked_roller_kind *)data_at(address))
#define SPIKED_ROLLER_CHASE_STEP(address) ((const struct spiked_roller_chase_step *)data_at(address))
#define SPIKED_ROLLER_LAYOUT(address) ((const struct spiked_roller_layout *)data_at(address))
#define SPIKED_ROLLER_PART(address) ((const struct spiked_roller_part *)data_at(address))
#define SPIKED_ROLLER_EVENT(address) ((const struct spiked_roller_event *)data_at(address))
#define DOOR_ROLLER_SPAWN(address) ((const struct door_roller_spawn *)data_at(address))
#define DOOR_FRAGMENT(address) ((const struct door_fragment *)data_at(address))
#define FIREBALL_EMITTER_LIST(address) ((const struct fireball_emitter_list *)data_at(address))
#define FIREBALL_TYPE(address) ((const struct fireball_type *)data_at(address))
#define MACHINE_FIRE_SCRIPT_STEP(address) ((const struct machine_fire_script_step *)data_at(address))
#define CAGE_BAR_ANIMATION(address) ((const struct cage_bar_animation *)data_at(address))
#define FIRE_VENT_SPAWN(address) ((const struct fire_vent_spawn *)data_at(address))
#define ICICLE_DROPPER_RECORD(address) ((const struct icicle_dropper_record *)data_at(address))
#define ICICLE_DROPPER_STEP(address) ((const struct icicle_dropper_step *)data_at(address))
#define SINK_SWIRL_EFFECT(address) ((const struct sink_swirl_effect *)data_at(address))
#define OBJECT_START_PLACE(address) ((const struct object_start_place *)data_at(address))
#define RIVER_RAFT_ENTRY(address) ((const struct river_raft_entry *)data_at(address))
#define GEYSER_FRONT_RECORD(address) ((const struct geyser_front_record *)data_at(address))
#define CHASE_STEP_AT_SCROLL(address) ((const struct chase_step_at_scroll *)data_at(address))
#define GEYSER_ROW_DELAY_CHOICE(address) ((const uint8_t *)data_at(address))
#define LISTED_GEYSER(address) ((const struct listed_geyser *)data_at(address))
#define STONE_BLOCK_POSITION(address) ((const struct stone_block_position *)data_at(address))
#define GEYSER_LINE_START(address) ((const struct geyser_line_start *)data_at(address))
#define GEYSER_LINE_STEP(address) ((const struct geyser_line_step *)data_at(address))
#define PROPELLER_MACHINE_ANIMATION_STEP(address) ((const struct propeller_machine_animation_step *)data_at(address))
#define ROPE_BRIDGE_ROPE_OFFSET(address) ((const struct rope_bridge_rope_offset *)data_at(address))
#define SPIKE_PANEL_SCREEN_OFFSET(address) ((const struct spike_panel_screen_offset *)data_at(address))
#define SPIKE_PANEL_PART_OFFSET(address) ((const struct spike_panel_part_offset *)data_at(address))
#define FLAME_MACHINE_OFFSET(address) ((const struct flame_machine_offset *)data_at(address))
#define FLAME_MACHINE_ARM_SWAY(address) ((const struct flame_machine_arm_sway *)data_at(address))
#define SPIKED_DISC_HOLD_OFFSET(address) ((const struct spiked_disc_hold_offset *)data_at(address))
#define HITBOX_SIZE_PAIR(address) ((const struct hitbox_size_pair *)data_at(address))
#define HITBOX_OFFSET_PAIR(address) ((const struct hitbox_offset_pair *)data_at(address))
#define CRAWLER_WALK_ROW(address) ((const struct crawler_walk_row *)data_at(address))
#define HITBOX_SIZE_AND_OFFSET(address) ((const struct hitbox_size_and_offset *)data_at(address))
#define CRAWLER_PIECE_OFFSET(address) ((const struct crawler_piece_offset *)data_at(address))
#define FENCE_OFFSET(address) ((const struct fence_offset *)data_at(address))
#define FENCE_POST_BOX(address) ((const struct fence_post_box *)data_at(address))
#define FENCE_POST_BOX_OFFSET(address) ((const struct fence_post_box_offset *)data_at(address))
#define RANKING_PORTRAIT_FRAME_LIST(address) ((const uint16_t *)data_at(address))
#define CHARACTER_BIT_NUMBERS(address) ((const uint8_t *)data_at(address))
#define SPRITE_PALETTE_CYCLE(address) ((const struct sprite_palette_cycle *)data_at(address))
#define SPRITE_CYCLE_PALETTES(address) ((const uint16_t *)data_at(address))
#define DEMO_TRACKBALL_DELTAS(address) ((const int8_t *)data_at(address))
#define HUD_STEP_LIST(address) ((const struct hud_step_list *)data_at(address))
#define EGGMAN_SPEECH_STEP(address) ((const struct eggman_speech_step *)data_at(address))
#define EGGMAN_SPEECH_ARGUMENTS(address) ((const uint16_t *)data_at(address))
#define HOW_TO_PLAY_BUTTON_PRESS(address) ((const struct how_to_play_button_press *)data_at(address))
#define MAP_EGGMAN_GESTURES(address) ((const int8_t *)data_at(address))
#define COIN_SETTING_VALUE(address) ((const struct coin_setting_value *)data_at(address))
#define ENDING_TOWER_FRAME(address) ((const struct ending_tower_frame *)data_at(address))
#define ENDING_EXPLOSION_FRAME(address) ((const struct ending_explosion_frame *)data_at(address))
#define ENDING_MUSIC_CUE(address) ((const struct ending_music_cue *)data_at(address))
#define ENDING_TIMED_FRAME(address) ((const struct ending_timed_frame *)data_at(address))
#define ENDING_TIMED_PALETTE(address) ((const struct ending_timed_palette *)data_at(address))
#define SCENERY_KIND_RECORD(address) ((const struct scenery_kind_record *)data_at(address))
#define GROUP_LEADER_HOLD_RECORD(address) ((const struct group_leader_hold_record *)data_at(address))
#define TORNADO_START_RECORD(address) ((const struct tornado_start_record *)data_at(address))
#define TORNADO_PATH_STEP(address) ((const struct tornado_path_step *)data_at(address))
#define DEFAULT_RANKING_RECORD(address) ((const struct default_ranking_record *)data_at(address))
#define WALL_KIND_OFFSETS(address) ((const struct wall_kind_offsets *)data_at(address))
#define WALL_KIND_PARTS(address) ((const struct wall_kind_parts *)data_at(address))
#define TITLE_SONIC_LOOP_CODES(address) ((const uint8_t *)data_at(address))
#define TIMED_SPAWN(address) ((const struct timed_spawn *)data_at(address))
#define TITLE_SMOKE_PUFF_SPRITES(address) ((const uint16_t *)data_at(address))
#define INPUT_TEST_BIT_NUMBERS(address) ((const uint8_t *)data_at(address))
#define CRT_TEST_COLOR_BAR_ROW(address) ((const struct crt_test_color_bar_row *)data_at(address))
#define SOUND_COMMAND_BYTES(address) ((const struct sound_command_bytes *)data_at(address))
#define RAM_TEST_PATTERN_BYTES(address) ((const uint8_t *)data_at(address))
#define RAM_TEST_PATTERN_WORDS(address) ((const uint16_t *)data_at(address))
#define CHOOSER_VOICE_ROW(address) ((const struct chooser_voice_row *)data_at(address))
#define MAP_ICON_POSITION(address) ((const struct map_icon_position *)data_at(address))
#define MEMORY_TEST_RESULT_OFFSETS(address) ((const uint16_t *)data_at(address))
#define CRT_TEST_LINE(address) ((const struct crt_test_line *)data_at(address))
#define SCREEN_SIGN_KIND(address) ((const struct screen_sign_kind *)data_at(address))
#define RAM_TARGET_DAMAGE_STEP(address) ((const struct ram_target_damage_step *)data_at(address))
#define FALLING_ROCK(address) ((const struct falling_rock *)data_at(address))
#define LINE_DIRECTION_STEP(address) ((const struct line_direction_step *)data_at(address))
#define FLOOD_FILL_RECORD(address) ((struct flood_fill_record *)ram(address))
#define FLOOR_BLOCK(address) ((const struct floor_block *)data_at(address))
#define BRIDGE_LOAD(address) ((struct bridge_load *)ram(address))
#define STAGE_OBJECT_RECORD(address) ((const struct stage_object_record *)data_at(address))
#define STAGE_OBJECT_RECORD_2(address) ((const struct stage_object_record_2 *)data_at(address))
#define STAGE_OBJECT_TEMPLATE(address) ((const struct stage_object_template *)data_at(address))
#define SPRITE_PART_LIST(address) ((struct sprite_part_list *)ram(address))
#define SPRITE_PART(address) ((struct sprite_part *)ram(address))
#define FRAME_ANIMATION(address) ((const struct frame_animation *)data_at(address))
#define SPRITE_FRAME_NUMBERS(address) ((const uint16_t *)data_at(address))
#define PART_LIST_OFFSETS(address) ((const uint16_t *)data_at(address))
#define ANIMATION_STEP(address) ((const struct animation_step *)data_at(address))
#define SIGN_KIND(address) ((const struct sign_kind *)data_at(address))
#define BACK_ZONE_RECORD(address) ((const struct back_zone_record *)data_at(address))
#define METAL_WALL_PART_OFFSET(address) ((const struct metal_wall_part_offset *)data_at(address))
#define METAL_WALL_PART_SPRITES(address) ((const uint16_t *)data_at(address))
#define WALL_SPAWN(address) ((const struct wall_spawn *)data_at(address))
#define OBJECT_PAIR_TEMPLATE(address) ((const struct object_pair_template *)data_at(address))
#define FIREBALL_SHOT(address) ((const struct fireball_shot *)data_at(address))
#define TORNADO_HAZARD(address) ((const struct tornado_hazard *)data_at(address))
#define SINKHOLE_GROWTH(address) ((const struct sinkhole_growth *)data_at(address))
#define CENTIPEDE_PATH_POINT(address) ((struct centipede_path_point *)ram(address))
#define CLIP_ENTRY(address) ((struct clip_entry *)ram(address))
#define GRATE_DEBRIS_PIECE(address) ((const struct grate_debris_piece *)data_at(address))
#define OPENING_SCENE_POSITION(address) ((const struct opening_scene_position *)data_at(address))
#define LEADER_SPAWN(address) ((const struct leader_spawn *)data_at(address))
#define ICE_LEADER_SPAWN(address) ((const struct ice_leader_spawn *)data_at(address))
#define CREDIT_BLOCK(address) ((struct credit_block *)ram(address))
#define TRACKBALL_MOTION(address) ((struct trackball_motion *)ram(address))
#define FLAGGED_STEP(address) ((const struct flagged_step *)data_at(address))
#define PLAYER_PALETTE_LIST(address) ((const struct player_palette_list *)data_at(address))
#define EDGE_VOICE_SCROLL_RANGE(address) ((const struct edge_voice_scroll_range *)data_at(address))
#define SCREEN_EDGE_PUSH(address) ((const struct screen_edge_push *)data_at(address))
#define SLOPE_SPEED_PAIR(address) ((const struct slope_speed_pair *)data_at(address))
#define PLAYER_FACING_ANIMATION_OFFSETS(address) ((const uint16_t *)data_at(address))
#define FLOOR_TYPE_PLAYER_STATE(address) ((const struct floor_type_player_state *)data_at(address))
#define TEETER_RECORD(address) ((const struct teeter_record *)data_at(address))
#define TEETER_ANIMATION_OFFSETS(address) ((const struct teeter_animation_offsets *)data_at(address))
#define SHOCKED_PALETTE_ROW(address) ((const struct shocked_palette_row *)data_at(address))
#define EDGE_HANG_ANIMATIONS(address) ((const struct edge_hang_animations *)data_at(address))
#define PLAYER_BOUNCE_RECORD(address) ((const struct player_bounce_record *)data_at(address))
#define KNOCKED_OUT_ENTRY(address) ((const struct knocked_out_entry *)data_at(address))
#define STRUGGLE_ANIMATION_POINTERS(address) ((const uint32_t *)data_at(address))
#define RESTART_POINT(address) ((const struct restart_point *)data_at(address))
#define STAGE_START_POINT(address) ((const struct stage_start_point *)data_at(address))
#define STAGE_GOAL(address) ((const struct stage_goal *)data_at(address))
#define STAGE_GOAL_LINE_RANGE(address) ((const struct stage_goal_line_range *)data_at(address))
#define FALL_SPRITE_PRIORITY_SIDES(address) ((const int8_t *)data_at(address))
#define PLAYER_PATH_STEP(address) ((const struct player_path_step *)data_at(address))
#define HUD_PORTRAIT_SPRITE(address) ((const struct hud_portrait_sprite *)data_at(address))
#define HUD_PALETTE_CYCLE(address) ((const struct hud_palette_cycle *)data_at(address))
#define HUD_CYCLE_PALETTES(address) ((const uint16_t *)data_at(address))
#define FLOOR_SLOPE(address) ((const struct floor_slope *)data_at(address))
#define SAND_BLOCK_PART_LIST(address) ((const struct sand_block_part_list *)data_at(address))
#define FLAGGED_ANIMATION_START(address) ((const struct flagged_animation_start *)data_at(address))
#define ENDING_SPRITE_FRAMES(address) ((const uint16_t *)data_at(address))
#define DEBRIS_PATH_STEP(address) ((const struct debris_path_step *)data_at(address))
#define DUST_CLOUD_FRAME(address) ((const struct dust_cloud_frame *)data_at(address))
#define CREDIT_PART(address) ((const struct credit_part *)data_at(address))
#define SCREEN_POINT(address) ((const struct screen_point *)data_at(address))
#define MAP_MARKER_LAYOUT(address) ((const struct map_marker_layout *)data_at(address))
#define MAP_MARKER_BLINK(address) ((const struct map_marker_blink *)data_at(address))
#define WIPE_WINDOW(address) ((const struct wipe_window *)data_at(address))
#define RANKING_RECORD(address) ((struct ranking_record *)ram(address))
#define RANKING_ROW_NUMBER(address) ((const struct ranking_row_number *)data_at(address))
#define RING_TALLY_PORTRAIT(address) ((const struct ring_tally_portrait *)data_at(address))
#define RING_TALLY_RESULT_FACES(address) ((const struct ring_tally_result_faces *)data_at(address))
#define TITLE_WAVE_SINES(address) ((const uint16_t *)data_at(address))
#define GEYSER_RISE_STEP(address) ((const struct geyser_rise_step *)data_at(address))
#define PALETTE_SET_CYCLE(address) ((struct palette_set_cycle *)ram(address))
#define PALETTE_CYCLE(address) ((struct palette_cycle *)ram(address))
#define COIN_COUNTER(address) ((struct coin_counter *)ram(address))
#define START_PROMPT_TEXT_OFFSETS(address) ((const uint16_t *)data_at(address))
#define FRACTION_FONT_ROW_LONGS(address) ((const uint32_t *)data_at(address))
#define TEXT_CELL_POSITION(address) ((const struct text_cell_position *)data_at(address))
#define POLYGON_SPAN(address) ((struct polygon_span *)ram(address))
#define QUAD_VERTEX(address) ((struct quad_vertex *)ram(address))
#define PICTURE_COLOUR_SLOT(address) ((struct picture_colour_slot *)ram(address))
#define SAVED_BITMAP_RECT(address) ((struct saved_bitmap_rect *)ram(address))
#define BOOT_REGISTER_VALUES(address) ((const uint8_t *)data_at(address))
#define DEMO_HEADER(address) ((const struct demo_header *)data_at(address))
#define ROM_CHECK_BYTES(address) ((const uint8_t *)data_at(address))
#define INPUT_TEST_TEXTS(address) ((const uint32_t *)data_at(address))
#define INPUT_TEST_CURSOR_LIMITS(address) ((const int16_t *)data_at(address))
#define TEST_CURSOR_CHARACTERS(address) ((const uint8_t *)data_at(address))
#define VBLANK_COPY(address) ((struct vblank_copy *)ram(address))
#define SPRITE_FRAME_RECORD(address) ((const struct sprite_frame_record *)data_at(address))
#define STRING_RECORD(address) ((const struct string_record *)data_at(address))
#define SPRITE_STRING_CHARS(address) ((const uint8_t *)data_at(address))
#define QUEUED_STRING(address) ((struct queued_string *)ram(address))
#define PLACED_TEXT(address) ((const struct placed_text *)data_at(address))
#define TEXT_LAYER_STRING(address) ((const uint8_t *)data_at(address))
#define FORMATTED_TEXT(address) ((const uint8_t *)data_at(address))
#define TILEMAP_SKIP(address) ((const struct tilemap_skip *)data_at(address))
#define TILEMAP_LONG_SKIP(address) ((const struct tilemap_long_skip *)data_at(address))
#define FONT_ROWS_1BPP(address) ((const uint8_t *)data_at(address))
#define FONT_ROWS_2BPP(address) ((const uint16_t *)data_at(address))
#define VRAM_SCRIPT(address) ((const uint8_t *)data_at(address))
#define VRAM_SCRIPT_ADDRESS(address) ((const struct vram_script_address *)data_at(address))
#define VRAM_SCRIPT_CELL_RUN(address) ((const struct vram_script_cell_run *)data_at(address))
#define VRAM_SCRIPT_BYTE_CELLS(address) ((const struct vram_script_byte_cells *)data_at(address))
#define VRAM_SCRIPT_LOW_BYTES(address) ((const uint8_t *)data_at(address))
#define VRAM_SCRIPT_WORD_CELLS(address) ((const struct vram_script_word_cells *)data_at(address))
#define VRAM_SCRIPT_CELLS(address) ((const uint16_t *)data_at(address))
#define VRAM_SCRIPT_PAGE_CLEAR(address) ((const struct vram_script_page_clear *)data_at(address))
#define VIDEO_REGISTER_DEFAULTS_TAIL(address) ((const struct video_register_defaults_tail *)data_at(address))
#define PALETTE_LOAD_LIST(address) ((const struct palette_load_list *)data_at(address))
#define PALETTE_LIST_ENTRY(address) ((const struct palette_list_entry *)data_at(address))
#define PALETTE_PENS_1_15(address) ((const struct palette_pens_1_15 *)data_at(address))
#define PALETTE_REPEAT_SOURCE(address) ((const struct palette_repeat_source *)data_at(address))
#define PALETTE_REPEAT_COUNTS(address) ((const uint16_t *)data_at(address))
#define CHASE_STEP_WITH_LIMIT(address) ((const struct chase_step_with_limit *)data_at(address))
#define BITING_HEAD_PATH_ENTRY(address) ((const struct biting_head_path_entry *)data_at(address))
#define BRIDGE_FIRE_SCRIPT_ENTRY(address) ((const struct bridge_fire_script_entry *)data_at(address))
#define FIRE_FRONT_PATH_START(address) ((const struct fire_front_path_start *)data_at(address))
#define BITING_HEAD_PATH_START(address) ((const struct biting_head_path_start *)data_at(address))
#define RISING_SAW_PATH_START(address) ((const struct rising_saw_path_start *)data_at(address))
#define BRICK_WALL_BRICK(address) ((const struct brick_wall_brick *)data_at(address))
#define BRICK_LOOK(address) ((const struct brick_look *)data_at(address))
#define BRICK_DUST_PUFF(address) ((const struct brick_dust_puff *)data_at(address))
#define BITING_HEAD_BITE_STEP(address) ((const struct biting_head_bite_step *)data_at(address))
#define GRATE_STEP_DEBRIS_LIST(address) ((const struct grate_step_debris_list *)data_at(address))
#define BURNING_BOULDER_RECORD(address) ((const struct burning_boulder_record *)data_at(address))
#define BURNING_BOULDER_FLAME_OFFSET(address) ((const struct burning_boulder_flame_offset *)data_at(address))
#define FALLING_EMBER_SPEED(address) ((const struct falling_ember_speed *)data_at(address))
#define SCENE_CARRIER_RECORD(address) ((const struct scene_carrier_record *)data_at(address))
#define LAVA_STEAM_PUFF_OFFSET(address) ((const struct lava_steam_puff_offset *)data_at(address))
#define GROUP_SLOT_TRIGGER_RECORD(address) ((const struct group_slot_trigger_record *)data_at(address))

/* the program ROM's tables of records, by name: name[i].field */
extern const void *spike_panel_head_offsets_data;
#define spike_panel_head_offsets ((const struct spike_panel_screen_offset *)(spike_panel_head_offsets_data))
#define spike_panel_part_1_offsets_ADDRESS 0x00F4DAu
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
#define ice_launcher_hitbox_offsets_ADDRESS 0x011E8Fu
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
#define stage_03_floor_block_kinds_ADDRESS 0x082284u
extern const void *stage_03_floor_block_kinds_data;
#define stage_03_floor_block_kinds ((const struct stage_03_floor_block_kind *)(stage_03_floor_block_kinds_data))
extern const void *roller_wall_fragments_data;
#define roller_wall_fragments ((const struct rock_debris_piece *)(roller_wall_fragments_data))
extern const void *door_roller_layout_data;
#define door_roller_layout ((const struct door_roller_spawn *)(door_roller_layout_data))
#define screen_sign_kinds_ADDRESS 0x084FA9u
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
#define floor_slopes_ADDRESS 0x10DF44u
extern const void *floor_slopes_data;
#define floor_slopes ((const struct floor_slope *)(floor_slopes_data))
#define floor_types_ADDRESS 0x10E14Cu
extern const void *floor_types_data;
#define floor_types ((const struct floor_block_type *)(floor_types_data))
#define teetering_animations_ADDRESS 0x1128AEu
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

#pragma pack(push, 1)
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
struct game
{
	union
	{
		uint8_t be_bytes[0x10000];
		struct object objects[128];
		struct
		{
			uint8_t be_pad_0[0x5000];
			struct object_piece pool_2[0xFF];
		};
		struct
		{
			uint8_t be_pad_1[0x7FE0];
			uint16_t object_count;
		};
		struct
		{
			uint8_t be_pad_2[0x7FE2];
			uint32_t first_object_address;
		};
		struct
		{
			uint8_t be_pad_3[0x7FE4];
			uint16_t first_object_link;
		};
		struct
		{
			uint8_t be_pad_4[0x7FE6];
			uint32_t last_object_address;
		};
		struct
		{
			uint8_t be_pad_5[0x7FE8];
			uint16_t last_object_link;
		};
		struct
		{
			uint8_t be_pad_6[0x8000];
			uint32_t type_spawn_cursor[0x1];
		};
		struct
		{
			uint8_t be_pad_7[0x8006];
			uint16_t type_spawn_stage;
		};
		struct
		{
			uint8_t be_pad_8[0x8008];
			uint16_t spawn_count;
		};
		struct
		{
			uint8_t be_pad_9[0x800A];
			uint32_t spawn_first;
		};
		struct
		{
			uint8_t be_pad_10[0x800E];
			uint32_t spawn_last;
		};
		struct
		{
			uint8_t be_pad_11[0x8010];
			uint16_t spawn_last_link;
		};
		struct
		{
			uint8_t be_pad_12[0x8012];
			uint16_t deleted_child;
		};
		struct
		{
			uint8_t be_pad_13[0x8016];
			int16_t nearest_player_distance;
		};
		struct
		{
			uint8_t be_pad_14[0x8018];
			int16_t nearest_player_dx;
		};
		struct
		{
			uint8_t be_pad_15[0x801A];
			int16_t nearest_player_dy;
		};
		struct
		{
			uint8_t be_pad_16[0x801C];
			uint16_t direction_to_player_1;
		};
		struct
		{
			uint8_t be_pad_17[0x801E];
			uint16_t direction_to_player_2;
		};
		struct
		{
			uint8_t be_pad_18[0x8020];
			uint16_t direction_to_player_3;
		};
		struct
		{
			uint8_t be_pad_19[0x8022];
			int16_t distance_to_player_1;
		};
		struct
		{
			uint8_t be_pad_20[0x8024];
			int16_t distance_to_player_2;
		};
		struct
		{
			uint8_t be_pad_21[0x8026];
			int16_t distance_to_player_3;
		};
		struct
		{
			uint8_t be_pad_22[0x8028];
			uint8_t active_player_count;
		};
		struct
		{
			uint8_t be_pad_23[0x8029];
			uint8_t nearest_player;
		};
		struct
		{
			uint8_t be_pad_24[0x802A];
			int16_t nearest_player_z;
		};
		struct
		{
			uint8_t be_pad_25[0x802C];
			int16_t nearest_player_floor_z;
		};
		struct
		{
			uint8_t be_pad_26[0x802E];
			uint16_t direction_to_nearest_player;
		};
		struct
		{
			uint8_t be_pad_27[0x8030];
			uint16_t released_ring_angle;
		};
		struct
		{
			uint8_t be_pad_28[0x8032];
			uint16_t rings_to_release;
		};
		struct
		{
			uint8_t be_pad_29[0x8034];
			uint8_t released_ring_flip;
		};
		struct
		{
			uint8_t be_pad_30[0x8035];
			uint8_t released_rings_random;
		};
		struct
		{
			uint8_t be_pad_31[0x8036];
			uint8_t ranking_done;
		};
		struct
		{
			uint8_t be_pad_32[0x8037];
			uint8_t ranking_title_layout;
		};
		struct
		{
			uint8_t be_pad_33[0x803E];
			uint32_t escape_alarm_stray_flags;
		};
		struct
		{
			uint8_t be_pad_34[0x8076];
			uint8_t electric_fence_state;
		};
		struct
		{
			uint8_t be_pad_35[0x8078];
			uint8_t unused_type_spawn_byte;
		};
		struct
		{
			uint8_t be_pad_36[0x8079];
			uint8_t vines_hold_players;
		};
		struct
		{
			uint8_t be_pad_37[0x807A];
			uint32_t flame_machine_flags;
		};
		struct
		{
			uint8_t be_pad_38[0x807E];
			int8_t flame_machine_flash_step;
		};
		struct
		{
			uint8_t be_pad_39[0x807F];
			uint32_t tornado_object;
		};
		struct
		{
			uint8_t be_pad_40[0x808B];
			uint16_t whirlwind_spin_step;
		};
		struct
		{
			uint8_t be_pad_41[0x808D];
			uint8_t centipede_command;
		};
		struct
		{
			uint8_t be_pad_42[0x808F];
			uint8_t players_choosing_character;
		};
		struct
		{
			uint8_t be_pad_43[0x8090];
			uint32_t players_in_join_chooser;
		};
		struct
		{
			uint8_t be_pad_44[0x8090];
			int16_t character_select_timer;
		};
		struct
		{
			uint8_t be_pad_45[0x8091];
			uint32_t characters_taken;
		};
		struct
		{
			uint8_t be_pad_46[0x8092];
			uint8_t free_character_count;
		};
		struct
		{
			uint8_t be_pad_47[0x8095];
			uint32_t stage_trigger_bits;
		};
		struct
		{
			uint8_t be_pad_48[0x8096];
			uint32_t ranking_entry_players;
		};
		struct
		{
			uint8_t be_pad_49[0x8400];
			struct player players[3];
		};
		struct
		{
			uint8_t be_pad_50[0x8414];
			uint16_t player_1_object;
		};
		struct
		{
			uint8_t be_pad_51[0x84B4];
			uint8_t player_1_mishap_flag;
		};
		struct
		{
			uint8_t be_pad_52[0x84C4];
			uint16_t player_1_speed_scale;
		};
		struct
		{
			uint8_t be_pad_53[0x84EA];
			uint8_t player_1_sequence_step;
		};
		struct
		{
			uint8_t be_pad_54[0x8523];
			uint8_t player_1_hud_message_shown;
		};
		struct
		{
			uint8_t be_pad_55[0x853D];
			uint8_t player_1_stage_rings;
		};
		struct
		{
			uint8_t be_pad_56[0x8614];
			uint16_t player_2_object;
		};
		struct
		{
			uint8_t be_pad_57[0x86B4];
			uint8_t player_2_mishap_flag;
		};
		struct
		{
			uint8_t be_pad_58[0x86C4];
			uint16_t player_2_speed_scale;
		};
		struct
		{
			uint8_t be_pad_59[0x86EA];
			uint8_t player_2_sequence_step;
		};
		struct
		{
			uint8_t be_pad_60[0x8723];
			uint8_t player_2_hud_message_shown;
		};
		struct
		{
			uint8_t be_pad_61[0x873D];
			uint8_t player_2_stage_rings;
		};
		struct
		{
			uint8_t be_pad_62[0x8814];
			uint16_t player_3_object;
		};
		struct
		{
			uint8_t be_pad_63[0x88B4];
			uint8_t player_3_mishap_flag;
		};
		struct
		{
			uint8_t be_pad_64[0x88C4];
			uint16_t player_3_speed_scale;
		};
		struct
		{
			uint8_t be_pad_65[0x88EA];
			uint8_t player_3_sequence_step;
		};
		struct
		{
			uint8_t be_pad_66[0x8923];
			uint8_t player_3_hud_message_shown;
		};
		struct
		{
			uint8_t be_pad_67[0x893D];
			uint8_t player_3_stage_rings;
		};
		struct
		{
			uint8_t be_pad_68[0x9000];
			uint8_t title_scene_built;
		};
		struct
		{
			uint8_t be_pad_69[0x9001];
			int8_t title_sonic_step;
		};
		struct
		{
			uint8_t be_pad_70[0x9002];
			uint32_t screen_sprite_block_address;
		};
		struct
		{
			uint8_t be_pad_71[0x9002];
			int16_t title_step_timer;
		};
		struct
		{
			uint8_t be_pad_72[0x9004];
			uint16_t screen_sprite_block;
		};
		struct
		{
			uint8_t be_pad_73[0x9006];
			int16_t title_timer;
		};
		struct
		{
			uint8_t be_pad_74[0x9008];
			uint16_t unused_title_word;
		};
		struct
		{
			uint8_t be_pad_75[0x900A];
			uint8_t title_done;
		};
		struct
		{
			uint8_t be_pad_76[0x900B];
			uint8_t unused_title_byte_1;
		};
		struct
		{
			uint8_t be_pad_77[0x9015];
			uint8_t unused_title_byte_2;
		};
		struct
		{
			uint8_t be_pad_78[0x9023];
			uint8_t camera_limits_reached;
		};
		struct
		{
			uint8_t be_pad_79[0x9024];
			uint16_t stage_start_section;
		};
		struct
		{
			uint8_t be_pad_80[0x9026];
			uint8_t scroll_skip_value_index;
		};
		struct
		{
			uint8_t be_pad_81[0x9027];
			uint8_t scroll_skip_next_armed;
		};
		struct
		{
			uint8_t be_pad_82[0x9028];
			uint8_t scroll_skip_back_armed;
		};
		struct
		{
			uint8_t be_pad_83[0x9029];
			uint8_t scroll_skip_exit_armed;
		};
		struct
		{
			uint8_t be_pad_84[0x902A];
			uint8_t scroll_skip_call_armed;
		};
		struct
		{
			uint8_t be_pad_85[0x902B];
			uint8_t scroll_skip_open;
		};
		struct
		{
			uint8_t be_pad_86[0x902C];
			int16_t scroll_skip_last_point;
		};
		struct
		{
			uint8_t be_pad_87[0x902E];
			uint8_t nearby_floor_blocks_locked;
		};
		struct
		{
			uint8_t be_pad_88[0x902F];
			int32_t camera_velocity_x;
		};
		struct
		{
			uint8_t be_pad_89[0x9033];
			int32_t camera_velocity_y;
		};
		struct
		{
			uint8_t be_pad_90[0x903B];
			uint32_t loaded_tile_sets;
		};
		struct
		{
			uint8_t be_pad_91[0x903E];
			uint8_t loaded_tile_sets_low;
		};
		struct
		{
			uint8_t be_pad_92[0x903F];
			uint16_t tile_set_slot;
		};
		struct
		{
			uint8_t be_pad_93[0x9041];
			uint16_t push_edge_top;
		};
		struct
		{
			uint8_t be_pad_94[0x9043];
			uint16_t push_edge_bottom;
		};
		struct
		{
			uint8_t be_pad_95[0x9045];
			uint16_t push_edge_right;
		};
		struct
		{
			uint8_t be_pad_96[0x9047];
			uint16_t push_edge_left;
		};
		struct
		{
			uint8_t be_pad_97[0x9049];
			uint8_t push_edge_case;
		};
		struct
		{
			uint8_t be_pad_98[0x904A];
			uint8_t players_pushing_edge;
		};
		struct
		{
			uint8_t be_pad_99[0x904B];
			uint8_t players_facing_scroll;
		};
		struct
		{
			uint8_t be_pad_100[0x904C];
			uint8_t players_in_play_bits;
		};
		struct
		{
			uint8_t be_pad_101[0x904D];
			uint8_t player_at_trailing_edge;
		};
		struct
		{
			uint8_t be_pad_102[0x904E];
			uint8_t player_past_leading_edge;
		};
		struct
		{
			uint8_t be_pad_103[0x904F];
			uint32_t tile_sets_in_progress;
		};
		struct
		{
			uint8_t be_pad_104[0x9055];
			uint8_t map_stage_09_sound_count;
		};
		struct
		{
			uint8_t be_pad_105[0x9056];
			uint8_t input_test_switch_pressed;
		};
		struct
		{
			uint8_t be_pad_106[0x9059];
			uint8_t input_test_switch_released;
		};
		struct
		{
			uint8_t be_pad_107[0x905D];
			uint8_t camera_shake_phase;
		};
		struct
		{
			uint8_t be_pad_108[0x905E];
			uint32_t camera_shake_base_y;
		};
		struct
		{
			uint8_t be_pad_109[0x9062];
			uint16_t camera_shake_step;
		};
		struct
		{
			uint8_t be_pad_110[0x9064];
			uint8_t camera_shake_frame;
		};
		struct
		{
			uint8_t be_pad_111[0x9065];
			uint8_t camera_shake_frame_pad;
		};
		struct
		{
			uint8_t be_pad_112[0x9066];
			uint8_t camera_shake_active;
		};
		struct
		{
			uint8_t be_pad_113[0x9067];
			uint16_t camera_shake_length;
		};
		struct
		{
			uint8_t be_pad_114[0x9069];
			uint16_t camera_shake_wave;
		};
		struct
		{
			uint8_t be_pad_115[0x906B];
			uint8_t stage_03_end_started;
		};
		struct
		{
			uint8_t be_pad_116[0x906B];
			uint8_t trackball_1_quadrants;
		};
		struct
		{
			uint8_t be_pad_117[0x906C];
			uint8_t stage_03_end_step;
		};
		struct
		{
			uint8_t be_pad_118[0x906C];
			uint8_t trackball_2_quadrants;
		};
		struct
		{
			uint8_t be_pad_119[0x906D];
			int8_t stage_03_end_timer;
		};
		struct
		{
			uint8_t be_pad_120[0x906D];
			uint8_t trackball_3_quadrants;
		};
		struct
		{
			uint8_t be_pad_121[0x906E];
			uint16_t stage_03_end_frames;
		};
		struct
		{
			uint8_t be_pad_122[0x9070];
			uint16_t unused_view_word;
		};
		struct
		{
			uint8_t be_pad_123[0x9074];
			int8_t scroll_ended;
		};
		struct
		{
			uint8_t be_pad_124[0x9077];
			uint8_t stage_00_exit_step;
		};
		struct
		{
			uint8_t be_pad_125[0x9078];
			uint8_t stage_00_exit_delay;
		};
		struct
		{
			uint8_t be_pad_126[0x9079];
			int16_t stage_00_exit_timer;
		};
		struct
		{
			uint8_t be_pad_127[0x907B];
			uint16_t stage_00_exit_zoom;
		};
		struct
		{
			uint8_t be_pad_128[0x907D];
			uint32_t follow_base_speed_list;
		};
		struct
		{
			uint8_t be_pad_129[0x9081];
			uint16_t follow_base_speed;
		};
		struct
		{
			uint8_t be_pad_130[0x9083];
			uint8_t sega_logo_step;
		};
		struct
		{
			uint8_t be_pad_131[0x9084];
			int8_t sega_logo_frame;
		};
		struct
		{
			uint8_t be_pad_132[0x9085];
			int16_t sega_logo_scale;
		};
		struct
		{
			uint8_t be_pad_133[0x9086];
			uint16_t sega_logo_timer_word;
		};
		struct
		{
			uint8_t be_pad_134[0x9087];
			int8_t sega_logo_timer;
		};
		struct
		{
			uint8_t be_pad_135[0x9088];
			uint8_t fade_step;
		};
		struct
		{
			uint8_t be_pad_136[0x9089];
			int8_t fade_kind;
		};
		struct
		{
			uint8_t be_pad_137[0x908A];
			uint16_t fade_delay;
		};
		struct
		{
			uint8_t be_pad_138[0x908C];
			uint16_t fade_delta;
		};
		struct
		{
			uint8_t be_pad_139[0x908D];
			uint16_t stage_05_switch_step_word;
		};
		struct
		{
			uint8_t be_pad_140[0x908E];
			int8_t stage_05_switch_step;
		};
		struct
		{
			uint8_t be_pad_141[0x908F];
			uint8_t stage_06_background_step;
		};
		struct
		{
			uint8_t be_pad_142[0x909C];
			uint8_t palette_cycle_set_0_frame;
		};
		struct
		{
			uint8_t be_pad_143[0x90AC];
			uint8_t palette_cycle_set_1_frame;
		};
		struct
		{
			uint8_t be_pad_144[0x90D0];
			uint32_t palette_cycle_set;
		};
		struct
		{
			uint8_t be_pad_145[0x90D4];
			uint8_t window_wipe_closing;
		};
		struct
		{
			uint8_t be_pad_146[0x90D5];
			uint8_t map_screen_step;
		};
		struct
		{
			uint8_t be_pad_147[0x90D6];
			uint16_t window_wipe_left;
		};
		struct
		{
			uint8_t be_pad_148[0x90D8];
			uint16_t window_wipe_right;
		};
		struct
		{
			uint8_t be_pad_149[0x90DA];
			uint16_t window_wipe_top;
		};
		struct
		{
			uint8_t be_pad_150[0x90DC];
			uint16_t window_wipe_bottom;
		};
		struct
		{
			uint8_t be_pad_151[0x90DE];
			uint16_t window_wipe_frames;
		};
		struct
		{
			uint8_t be_pad_152[0x90E0];
			int32_t window_wipe_left_speed;
		};
		struct
		{
			uint8_t be_pad_153[0x90E4];
			int32_t window_wipe_right_speed;
		};
		struct
		{
			uint8_t be_pad_154[0x90E8];
			int32_t window_wipe_top_speed;
		};
		struct
		{
			uint8_t be_pad_155[0x90EC];
			int32_t window_wipe_bottom_speed;
		};
		struct
		{
			uint8_t be_pad_156[0x90F0];
			int32_t window_wipe_left_edge;
		};
		struct
		{
			uint8_t be_pad_157[0x90F2];
			uint16_t window_wipe_left_edge_fraction;
		};
		struct
		{
			uint8_t be_pad_158[0x90F4];
			int32_t window_wipe_right_edge;
		};
		struct
		{
			uint8_t be_pad_159[0x90F6];
			uint16_t window_wipe_right_edge_fraction;
		};
		struct
		{
			uint8_t be_pad_160[0x90F8];
			int32_t window_wipe_top_edge;
		};
		struct
		{
			uint8_t be_pad_161[0x90FA];
			uint16_t window_wipe_top_edge_fraction;
		};
		struct
		{
			uint8_t be_pad_162[0x90FC];
			int32_t window_wipe_bottom_edge;
		};
		struct
		{
			uint8_t be_pad_163[0x90FE];
			uint16_t window_wipe_bottom_edge_fraction;
		};
		struct
		{
			uint8_t be_pad_164[0x9100];
			uint16_t map_stage_icon;
		};
		struct
		{
			uint8_t be_pad_165[0x9400];
			uint8_t bridge_0_load;
		};
		struct
		{
			uint8_t be_pad_166[0x9401];
			uint8_t bridge_0_load_first;
		};
		struct
		{
			uint8_t be_pad_167[0x9402];
			uint8_t bridge_0_load_last;
		};
		struct
		{
			uint8_t be_pad_168[0x9450];
			uint16_t bridge_0_sag;
		};
		struct
		{
			uint8_t be_pad_169[0x9500];
			uint8_t bridge_1_load;
		};
		struct
		{
			uint8_t be_pad_170[0x9501];
			uint8_t bridge_1_load_first;
		};
		struct
		{
			uint8_t be_pad_171[0x9502];
			uint8_t bridge_1_load_last;
		};
		struct
		{
			uint8_t be_pad_172[0x9550];
			uint16_t bridge_1_sag;
		};
		struct
		{
			uint8_t be_pad_173[0x9600];
			int16_t wall_editor_arrow_count;
		};
		struct
		{
			uint8_t be_pad_174[0x9F00];
			uint16_t group_slots[0x40];
		};
		struct
		{
			uint8_t be_pad_175[0x9F80];
			uint16_t nearby_floor_block_count;
		};
		struct
		{
			uint8_t be_pad_176[0x9F82];
			uint16_t nearby_floor_blocks;
		};
		struct
		{
			uint8_t be_pad_177[0x9FC2];
			uint16_t banner_sprite_flags;
		};
		struct
		{
			uint8_t be_pad_178[0x9FC4];
			uint16_t banner_sprite_frame;
		};
		struct
		{
			uint8_t be_pad_179[0x9FC6];
			uint16_t banner_sprite_palette;
		};
		struct
		{
			uint8_t be_pad_180[0x9FCC];
			uint16_t banner_sprite_y;
		};
		struct
		{
			uint8_t be_pad_181[0x9FCE];
			uint16_t banner_sprite_x;
		};
		struct
		{
			uint8_t be_pad_182[0xB500];
			uint8_t recent_literals[0x1300];
		};
		struct
		{
			uint8_t be_pad_183[0xB500];
			uint32_t bitmap_draw_buffer;
		};
		struct
		{
			uint8_t be_pad_184[0xC800];
			int16_t string_count;
		};
		struct
		{
			uint8_t be_pad_185[0xC802];
			uint16_t string_queue;
		};
		struct
		{
			uint8_t be_pad_186[0xCA00];
			uint8_t palette_cycle_0;
		};
		struct
		{
			uint8_t be_pad_187[0xCA01];
			uint8_t palette_cycle_0_frames;
		};
		struct
		{
			uint8_t be_pad_188[0xCA05];
			uint8_t palette_cycle_1;
		};
		struct
		{
			uint8_t be_pad_189[0xCA06];
			uint8_t palette_cycle_1_frames;
		};
		struct
		{
			uint8_t be_pad_190[0xCA13];
			uint16_t circle_wipe_left;
		};
		struct
		{
			uint8_t be_pad_191[0xCA15];
			uint16_t circle_wipe_right;
		};
		struct
		{
			uint8_t be_pad_192[0xCA17];
			uint16_t circle_wipe_line;
		};
		struct
		{
			uint8_t be_pad_193[0xCA19];
			uint8_t unused_circle_wipe_byte;
		};
		struct
		{
			uint8_t be_pad_194[0xCA1A];
			int16_t circle_wipe_radius;
		};
		struct
		{
			uint8_t be_pad_195[0xCA1B];
			uint8_t circle_wipe_radius_low;
		};
		struct
		{
			uint8_t be_pad_196[0xCA1C];
			uint8_t test_screen;
		};
		struct
		{
			uint8_t be_pad_197[0xCA1D];
			uint8_t test_screen_ready;
		};
		struct
		{
			uint8_t be_pad_198[0xCA1E];
			uint8_t test_cursor;
		};
		struct
		{
			uint8_t be_pad_199[0xCA1F];
			uint32_t test_cursor_positions;
		};
		struct
		{
			uint8_t be_pad_200[0xCA23];
			uint8_t test_cursor_column;
		};
		struct
		{
			uint8_t be_pad_201[0xCA24];
			uint8_t test_cursor_row;
		};
		struct
		{
			uint8_t be_pad_202[0xCA25];
			int8_t test_cursor_blink;
		};
		struct
		{
			uint8_t be_pad_203[0xCA26];
			uint8_t test_menu_item;
		};
		struct
		{
			uint8_t be_pad_204[0xCA27];
			uint8_t test_continue_mode;
		};
		struct
		{
			uint8_t be_pad_205[0xCA28];
			uint8_t sound_test_number;
		};
		struct
		{
			uint8_t be_pad_206[0xCA29];
			uint16_t crt_test_x;
		};
		struct
		{
			uint8_t be_pad_207[0xCA2B];
			uint16_t crt_test_y;
		};
		struct
		{
			uint8_t be_pad_208[0xCA2D];
			uint8_t crt_test_color;
		};
		struct
		{
			uint8_t be_pad_209[0xCA36];
			uint16_t debug_sprite_x;
		};
		struct
		{
			uint8_t be_pad_210[0xCA38];
			uint16_t debug_sprite_y;
		};
		struct
		{
			uint8_t be_pad_211[0xCA3A];
			uint8_t debug_sprite_spawned;
		};
		struct
		{
			uint8_t be_pad_212[0xCA3C];
			uint8_t coin_manual_page;
		};
		struct
		{
			uint8_t be_pad_213[0xCA40];
			uint8_t title_ray_mighty_started;
		};
		struct
		{
			uint8_t be_pad_214[0xCA41];
			uint8_t title_ray_mighty_frame;
		};
		struct
		{
			uint8_t be_pad_215[0xCA42];
			uint8_t title_ray_mighty_delay;
		};
		struct
		{
			uint8_t be_pad_216[0xCA43];
			uint8_t title_ray_mighty_wait;
		};
		struct
		{
			uint8_t be_pad_217[0xCA44];
			uint8_t ending_first_scene_done;
		};
		struct
		{
			uint8_t be_pad_218[0xCA45];
			uint8_t ending_scene_step;
		};
		struct
		{
			uint8_t be_pad_219[0xCA46];
			uint8_t test_settings_changed;
		};
		struct
		{
			uint8_t be_pad_220[0xCA47];
			uint8_t ring_tally_counted;
		};
		struct
		{
			uint8_t be_pad_221[0xCA49];
			uint16_t ring_tally_percent;
		};
		struct
		{
			uint8_t be_pad_222[0xCA4B];
			uint8_t ring_tally_panels_counting;
		};
		struct
		{
			uint8_t be_pad_223[0xCA4D];
			uint8_t fade_speed;
		};
		struct
		{
			uint8_t be_pad_224[0xCA4E];
			uint8_t stage_results_done;
		};
		struct
		{
			uint8_t be_pad_225[0xCA4F];
			uint8_t backup_clear_timer;
		};
		struct
		{
			uint8_t be_pad_226[0xCA50];
			uint32_t memory_test_errors;
		};
		struct
		{
			uint8_t be_pad_227[0xCA52];
			uint8_t show_eeprom_write_count;
		};
		struct
		{
			uint8_t be_pad_228[0xCA53];
			uint8_t back_edge_frames;
		};
		struct
		{
			uint8_t be_pad_229[0xCCDA];
			uint16_t flood_fill_direction_and_y;
		};
		struct
		{
			uint8_t be_pad_230[0xCCDA];
			uint8_t flood_fill_y;
		};
		struct
		{
			uint8_t be_pad_231[0xCCDB];
			uint8_t flood_fill_direction;
		};
		struct
		{
			uint8_t be_pad_232[0xCCDC];
			uint16_t flood_fill_right_x;
		};
		struct
		{
			uint8_t be_pad_233[0xCCDE];
			uint32_t flood_fill_right_address;
		};
		struct
		{
			uint8_t be_pad_234[0xCCE2];
			uint16_t flood_fill_left_x;
		};
		struct
		{
			uint8_t be_pad_235[0xCCE4];
			uint32_t flood_fill_left_address;
		};
		struct
		{
			uint8_t be_pad_236[0xCCE8];
			uint16_t flood_fill_parent_right_x;
		};
		struct
		{
			uint8_t be_pad_237[0xCCEA];
			uint32_t flood_fill_parent_right_address;
		};
		struct
		{
			uint8_t be_pad_238[0xCCEE];
			uint16_t flood_fill_parent_left_x;
		};
		struct
		{
			uint8_t be_pad_239[0xCCF0];
			uint32_t flood_fill_parent_left_address;
		};
		struct
		{
			uint8_t be_pad_240[0xCCF4];
			uint16_t flood_fill_push_parent_right_x;
		};
		struct
		{
			uint8_t be_pad_241[0xCCF6];
			uint32_t flood_fill_push_parent_right_address;
		};
		struct
		{
			uint8_t be_pad_242[0xCCFA];
			uint16_t flood_fill_push_parent_left_x;
		};
		struct
		{
			uint8_t be_pad_243[0xCCFC];
			uint32_t flood_fill_push_parent_left_address;
		};
		struct
		{
			uint8_t be_pad_244[0xCE00];
			uint16_t ranking;
		};
		struct
		{
			uint8_t be_pad_245[0xD0EA];
			uint16_t centipede_path;
		};
		struct
		{
			uint8_t be_pad_246[0xDA43];
			uint8_t wall_editor_side_text;
		};
		struct
		{
			uint8_t be_pad_247[0xE400];
			uint16_t tile_block_row;
		};
		struct
		{
			uint8_t be_pad_248[0xE402];
			uint16_t tile_block_column;
		};
		struct
		{
			uint8_t be_pad_249[0xE404];
			int16_t view_x;
		};
		struct
		{
			uint8_t be_pad_250[0xE406];
			int16_t view_y;
		};
		struct
		{
			uint8_t be_pad_251[0xE408];
			uint32_t wanted_tile_sets;
		};
		struct
		{
			uint8_t be_pad_252[0xE40C];
			int32_t camera_x;
		};
		struct
		{
			uint8_t be_pad_253[0xE410];
			int32_t camera_y;
		};
		struct
		{
			uint8_t be_pad_254[0xE414];
			int32_t section_direction_x;
		};
		struct
		{
			uint8_t be_pad_255[0xE418];
			int32_t section_direction_y;
		};
		struct
		{
			uint8_t be_pad_256[0xE41C];
			uint32_t section_direction_x_list;
		};
		struct
		{
			uint8_t be_pad_257[0xE420];
			uint32_t section_direction_y_list;
		};
		struct
		{
			uint8_t be_pad_258[0xE424];
			int16_t section_limit_x;
		};
		struct
		{
			uint8_t be_pad_259[0xE426];
			uint32_t section_limit_x_list;
		};
		struct
		{
			uint8_t be_pad_260[0xE42A];
			int16_t unused_scroll_offset;
		};
		struct
		{
			uint8_t be_pad_261[0xE42C];
			uint16_t scroll_end;
		};
		struct
		{
			uint8_t be_pad_262[0xE42E];
			uint8_t unused_scroll_flag;
		};
		struct
		{
			uint8_t be_pad_263[0xE42F];
			uint16_t scroll_speed;
		};
		struct
		{
			uint8_t be_pad_264[0xE430];
			int8_t scroll_speed_low;
		};
		struct
		{
			uint8_t be_pad_265[0xE431];
			uint32_t section_speed_list;
		};
		struct
		{
			uint8_t be_pad_266[0xE435];
			uint16_t scroll_position;
		};
		struct
		{
			uint8_t be_pad_267[0xE437];
			int16_t section_limit_y;
		};
		struct
		{
			uint8_t be_pad_268[0xE439];
			uint32_t section_limit_y_list;
		};
		struct
		{
			uint8_t be_pad_269[0xE43D];
			uint16_t view_offset_x;
		};
		struct
		{
			uint8_t be_pad_270[0xE43F];
			uint16_t view_offset_y;
		};
		struct
		{
			uint8_t be_pad_271[0xE441];
			uint16_t camera_y_pixels;
		};
		struct
		{
			uint8_t be_pad_272[0xE443];
			uint16_t camera_x_pixels;
		};
		struct
		{
			uint8_t be_pad_273[0xE445];
			uint16_t scroll_mode_timer;
		};
		struct
		{
			uint8_t be_pad_274[0xE447];
			uint32_t scroll_mode_script;
		};
		struct
		{
			uint8_t be_pad_275[0xE44B];
			uint16_t scroll_mode;
		};
		struct
		{
			uint8_t be_pad_276[0xE44C];
			uint8_t scroll_mode_low;
		};
		struct
		{
			uint8_t be_pad_277[0xE44D];
			uint16_t scroll_mode_duration;
		};
		struct
		{
			uint8_t be_pad_278[0xE44F];
			uint8_t scroll_ramp_speed;
		};
		struct
		{
			uint8_t be_pad_279[0xE450];
			uint8_t scroll_ramp_speed_pad;
		};
		struct
		{
			uint8_t be_pad_280[0xE456];
			uint16_t nbg3_block_column;
		};
		struct
		{
			uint8_t be_pad_281[0xE458];
			uint16_t nbg3_block_row;
		};
		struct
		{
			uint8_t be_pad_282[0xE45A];
			uint16_t camera_origin_x;
		};
		struct
		{
			uint8_t be_pad_283[0xE45C];
			uint16_t camera_origin_y;
		};
		struct
		{
			uint8_t be_pad_284[0xE45E];
			uint32_t section_end_list;
		};
		struct
		{
			uint8_t be_pad_285[0xE486];
			uint16_t row_scroll_wave_step;
		};
		struct
		{
			uint8_t be_pad_286[0xE488];
			uint32_t section_unused_cursor;
		};
		struct
		{
			uint8_t be_pad_287[0xE48C];
			uint16_t stage_block_map_width;
		};
		struct
		{
			uint8_t be_pad_288[0xE48E];
			uint16_t nbg3_block_map_width;
		};
		struct
		{
			uint8_t be_pad_289[0xE500];
			uint32_t scratch_0;
		};
		struct
		{
			uint8_t be_pad_290[0xE500];
			uint32_t contact_saved_x;
		};
		struct
		{
			uint8_t be_pad_291[0xE500];
			uint32_t roller_part_x;
		};
		struct
		{
			uint8_t be_pad_292[0xE500];
			int32_t push_motion_x;
		};
		struct
		{
			uint8_t be_pad_293[0xE500];
			uint16_t ring_row_template;
		};
		struct
		{
			uint8_t be_pad_294[0xE502];
			int16_t ring_row_rings_left;
		};
		struct
		{
			uint8_t be_pad_295[0xE504];
			uint32_t contact_saved_y;
		};
		struct
		{
			uint8_t be_pad_296[0xE504];
			uint32_t roller_step_x;
		};
		struct
		{
			uint8_t be_pad_297[0xE504];
			int32_t push_motion_y;
		};
		struct
		{
			uint8_t be_pad_298[0xE504];
			uint16_t scratch_2;
		};
		struct
		{
			uint8_t be_pad_299[0xE504];
			uint16_t ring_row_y;
		};
		struct
		{
			uint8_t be_pad_300[0xE506];
			uint16_t scratch_1;
		};
		struct
		{
			uint8_t be_pad_301[0xE506];
			uint16_t ring_row_x;
		};
		struct
		{
			uint8_t be_pad_302[0xE508];
			uint32_t scratch_3;
		};
		struct
		{
			uint8_t be_pad_303[0xE508];
			uint32_t roller_part_y;
		};
		struct
		{
			uint8_t be_pad_304[0xE508];
			uint16_t ring_row_dy;
		};
		struct
		{
			uint8_t be_pad_305[0xE50A];
			uint16_t ring_row_dx;
		};
		struct
		{
			uint8_t be_pad_306[0xE50C];
			uint32_t roller_step_y;
		};
		struct
		{
			uint8_t be_pad_307[0xE50E];
			uint16_t scratch_4;
		};
		struct
		{
			uint8_t be_pad_308[0xE50E];
			uint16_t ring_row_next_80;
		};
		struct
		{
			uint8_t be_pad_309[0xE510];
			uint32_t camera_ground_speed;
		};
		struct
		{
			uint8_t be_pad_310[0xE510];
			uint16_t camera_ground_speed_int;
		};
		struct
		{
			uint8_t be_pad_311[0xE514];
			uint16_t camera_map_direction;
		};
		struct
		{
			uint8_t be_pad_312[0xE516];
			uint32_t camera_ground_speed_vx;
		};
		struct
		{
			uint8_t be_pad_313[0xE51A];
			uint32_t camera_ground_speed_vy;
		};
		struct
		{
			uint8_t be_pad_314[0xE51E];
			uint16_t camera_ground_direction;
		};
		struct
		{
			uint8_t be_pad_315[0xE520];
			uint16_t stage_link_from_block;
		};
		struct
		{
			uint8_t be_pad_316[0xE522];
			int32_t stage_link_from_x;
		};
		struct
		{
			uint8_t be_pad_317[0xE526];
			int32_t stage_link_from_y;
		};
		struct
		{
			uint8_t be_pad_318[0xE52A];
			uint16_t stage_link_from_height;
		};
		struct
		{
			uint8_t be_pad_319[0xE52C];
			uint16_t stage_link_to_block;
		};
		struct
		{
			uint8_t be_pad_320[0xE52E];
			int32_t stage_link_to_x;
		};
		struct
		{
			uint8_t be_pad_321[0xE532];
			int32_t stage_link_to_y;
		};
		struct
		{
			uint8_t be_pad_322[0xE536];
			uint16_t stage_link_to_height;
		};
		struct
		{
			uint8_t be_pad_323[0xE538];
			uint8_t next_stage_slot_request;
		};
		struct
		{
			uint8_t be_pad_324[0xE539];
			int8_t group_depth_step;
		};
		struct
		{
			uint8_t be_pad_325[0xE542];
			uint16_t bridge_1_plank_count;
		};
		struct
		{
			uint8_t be_pad_326[0xE544];
			uint16_t unused_group_spawn_word;
		};
		struct
		{
			uint8_t be_pad_327[0xE556];
			int16_t chaser_speed;
		};
		struct
		{
			uint8_t be_pad_328[0xE55C];
			uint32_t group_spawn_cursor;
		};
		struct
		{
			uint8_t be_pad_329[0xE562];
			uint16_t group_leaders[0x1];
		};
		struct
		{
			uint8_t be_pad_330[0xE564];
			uint16_t group_leader_1;
		};
		struct
		{
			uint8_t be_pad_331[0xE566];
			uint16_t current_icicle_dropper;
		};
		struct
		{
			uint8_t be_pad_332[0xE56A];
			uint32_t camera_slope_speed_vx;
		};
		struct
		{
			uint8_t be_pad_333[0xE56E];
			uint32_t camera_slope_speed_vy;
		};
		struct
		{
			uint8_t be_pad_334[0xE572];
			uint32_t camera_slope_speed;
		};
		struct
		{
			uint8_t be_pad_335[0xE572];
			uint16_t camera_slope_speed_int;
		};
		struct
		{
			uint8_t be_pad_336[0xE576];
			uint16_t camera_slope_direction;
		};
		struct
		{
			uint8_t be_pad_337[0xE57A];
			uint16_t unused_camera_speed_word;
		};
		struct
		{
			uint8_t be_pad_338[0xE590];
			uint8_t player_status[0x1];
		};
		struct
		{
			uint8_t be_pad_339[0xE591];
			uint8_t player_2_status;
		};
		struct
		{
			uint8_t be_pad_340[0xE592];
			uint8_t player_3_status;
		};
		struct
		{
			uint8_t be_pad_341[0xE593];
			uint8_t player_status_spare;
		};
		struct
		{
			uint8_t be_pad_342[0xE594];
			uint16_t saved_scroll_mode;
		};
		struct
		{
			uint8_t be_pad_343[0xE596];
			uint8_t player_dropping_in;
		};
		struct
		{
			uint8_t be_pad_344[0xE597];
			uint8_t player_dropping_in_before;
		};
		struct
		{
			uint8_t be_pad_345[0xE598];
			uint8_t skip_player_summary;
		};
		struct
		{
			uint8_t be_pad_346[0xE599];
			uint8_t no_player_in_play;
		};
		struct
		{
			uint8_t be_pad_347[0xE59A];
			uint8_t grey_screen_active;
		};
		struct
		{
			uint8_t be_pad_348[0xE59B];
			uint8_t grey_screen_ended;
		};
		struct
		{
			uint8_t be_pad_349[0xE5A0];
			uint16_t camera_scroll_direction;
		};
		struct
		{
			uint8_t be_pad_350[0xE5A2];
			uint8_t all_players_path_request;
		};
		struct
		{
			uint8_t be_pad_351[0xE5A3];
			uint8_t player_mishap;
		};
		struct
		{
			uint8_t be_pad_352[0xE5A4];
			uint16_t bridge_0_last_plank;
		};
		struct
		{
			uint8_t be_pad_353[0xE5A6];
			uint16_t bridge_1_last_plank;
		};
		struct
		{
			uint8_t be_pad_354[0xE5A8];
			uint8_t group_takes_slot;
		};
		struct
		{
			uint8_t be_pad_355[0xE5A9];
			uint16_t group_slot_index;
		};
		struct
		{
			uint8_t be_pad_356[0xE5AA];
			uint16_t current_game_mode_word;
		};
		struct
		{
			uint8_t be_pad_357[0xE5AB];
			uint8_t current_game_mode;
		};
		struct
		{
			uint8_t be_pad_358[0xE5AC];
			uint16_t stage_00_geyser;
		};
		struct
		{
			uint8_t be_pad_359[0xE5AE];
			int16_t game_mode_timer;
		};
		struct
		{
			uint8_t be_pad_360[0xE5AE];
			uint8_t continue_count;
		};
		struct
		{
			uint8_t be_pad_361[0xE5AF];
			int8_t continue_second_frames;
		};
		struct
		{
			uint8_t be_pad_362[0xE5B0];
			uint8_t saved_game_mode;
		};
		struct
		{
			uint8_t be_pad_363[0xE5B1];
			uint8_t unused_summary_byte;
		};
		struct
		{
			uint8_t be_pad_364[0xE5B2];
			uint32_t event_0f_message_cursor;
		};
		struct
		{
			uint8_t be_pad_365[0xE5BA];
			uint32_t unused_stage_05_event_long;
		};
		struct
		{
			uint8_t be_pad_366[0xE5BE];
			uint16_t opening_machine_object;
		};
		struct
		{
			uint8_t be_pad_367[0xE5C0];
			uint32_t stage_06_lightning_cursor;
		};
		struct
		{
			uint8_t be_pad_368[0xE5C4];
			uint16_t cleared_stages;
		};
		struct
		{
			uint8_t be_pad_369[0xE5C6];
			uint16_t stage_06_shake;
		};
		struct
		{
			uint8_t be_pad_370[0xE5C6];
			uint8_t stage_06_shake_pixels;
		};
		struct
		{
			uint8_t be_pad_371[0xE5C8];
			int8_t stage_06_shake_sign;
		};
		struct
		{
			uint8_t be_pad_372[0xE5C9];
			uint8_t cage_bar_hit;
		};
		struct
		{
			uint8_t be_pad_373[0xE5CA];
			uint16_t spiked_press_object;
		};
		struct
		{
			uint8_t be_pad_374[0xE5CC];
			uint16_t propped_board_object;
		};
		struct
		{
			uint8_t be_pad_375[0xE5CE];
			uint32_t demo_input;
		};
		struct
		{
			uint8_t be_pad_376[0xE5D2];
			uint8_t unused_title_byte_3;
		};
		struct
		{
			uint8_t be_pad_377[0xE5D3];
			uint8_t current_screen;
		};
		struct
		{
			uint8_t be_pad_378[0xE5D4];
			uint16_t chaser_object;
		};
		struct
		{
			uint8_t be_pad_379[0xE5D6];
			uint16_t rising_fire_object;
		};
		struct
		{
			uint8_t be_pad_380[0xE5D8];
			uint32_t fire_vent_cursor;
		};
		struct
		{
			uint8_t be_pad_381[0xE5DC];
			uint16_t lava_columns[0x2];
		};
		struct
		{
			uint8_t be_pad_382[0xE5E0];
			uint8_t players_finished[0x3];
		};
		struct
		{
			uint8_t be_pad_383[0xE5E3];
			uint8_t goal_unlocked;
		};
		struct
		{
			uint8_t be_pad_384[0xE5E4];
			uint16_t goal_scroll_position;
		};
		struct
		{
			uint8_t be_pad_385[0xE5E6];
			uint16_t goal_direction;
		};
		struct
		{
			uint8_t be_pad_386[0xE5E8];
			int16_t goal_line;
		};
		struct
		{
			uint8_t be_pad_387[0xE5EA];
			uint8_t unused_stage_byte;
		};
		struct
		{
			uint8_t be_pad_388[0xE5EB];
			uint8_t roller_ram_count;
		};
		struct
		{
			uint8_t be_pad_389[0xE5EC];
			uint8_t machine_wrecked;
		};
		struct
		{
			uint8_t be_pad_390[0xE5ED];
			uint8_t map_screen_active;
		};
		struct
		{
			uint8_t be_pad_391[0xE5EE];
			uint8_t stage_03_floor_block_falls[0x1];
		};
		struct
		{
			uint8_t be_pad_392[0xE5EF];
			uint8_t stage_03_floor_block_falls_1;
		};
		struct
		{
			uint8_t be_pad_393[0xE5F0];
			uint16_t zone_list;
		};
		struct
		{
			uint8_t be_pad_394[0xE5F2];
			uint8_t per_player_view_mode;
		};
		struct
		{
			uint8_t be_pad_395[0xE5F3];
			uint8_t roller_ram_hit;
		};
		struct
		{
			uint8_t be_pad_396[0xE5F4];
			uint8_t sign_stop_flag;
		};
		struct
		{
			uint8_t be_pad_397[0xE5F5];
			uint16_t moving_floor_object;
		};
		struct
		{
			uint8_t be_pad_398[0xE5F6];
			uint16_t players_pulled_word;
		};
		struct
		{
			uint8_t be_pad_399[0xE5F7];
			uint8_t players_pulled;
		};
		struct
		{
			uint8_t be_pad_400[0xE5F8];
			uint16_t camera_slope_factor;
		};
		struct
		{
			uint8_t be_pad_401[0xE5FA];
			uint32_t scroll_drift_block;
		};
		struct
		{
			uint8_t be_pad_402[0xE5FE];
			uint32_t scroll_drift_vx;
		};
		struct
		{
			uint8_t be_pad_403[0xE602];
			uint32_t scroll_drift_vy;
		};
		struct
		{
			uint8_t be_pad_404[0xE606];
			uint32_t scroll_drift_speed;
		};
		struct
		{
			uint8_t be_pad_405[0xE60A];
			uint16_t scroll_drift_direction;
		};
		struct
		{
			uint8_t be_pad_406[0xE60C];
			uint8_t handle_rod_drop_players;
		};
		struct
		{
			uint8_t be_pad_407[0xE60D];
			uint8_t stage_exit_started;
		};
		struct
		{
			uint8_t be_pad_408[0xE60E];
			uint16_t biting_head;
		};
		struct
		{
			uint8_t be_pad_409[0xE612];
			uint8_t unused_player_flags[0x4];
		};
		struct
		{
			uint8_t be_pad_410[0xE616];
			uint8_t scroll_resume_request;
		};
		struct
		{
			uint8_t be_pad_411[0xE617];
			uint8_t demo_prompt_shown;
		};
		struct
		{
			uint8_t be_pad_412[0xE618];
			uint8_t joining_closed;
		};
		struct
		{
			uint8_t be_pad_413[0xE619];
			uint8_t event_0d_active;
		};
		struct
		{
			uint8_t be_pad_414[0xE61A];
			uint8_t players_frozen;
		};
		struct
		{
			uint8_t be_pad_415[0xE61B];
			uint8_t banner_break;
		};
		struct
		{
			uint8_t be_pad_416[0xE61C];
			uint8_t stage_name_shown;
		};
		struct
		{
			uint8_t be_pad_417[0xE61D];
			uint8_t cleared_shown;
		};
		struct
		{
			uint8_t be_pad_418[0xE61E];
			uint16_t stage_clear_timer;
		};
		struct
		{
			uint8_t be_pad_419[0xE620];
			int32_t bridge_swing_angle;
		};
		struct
		{
			uint8_t be_pad_420[0xE624];
			int32_t bridge_swing_speed;
		};
		struct
		{
			uint8_t be_pad_421[0xE624];
			int16_t bridge_swing_speed_int;
		};
		struct
		{
			uint8_t be_pad_422[0xE628];
			uint16_t bridge_head_angle;
		};
		struct
		{
			uint8_t be_pad_423[0xE62C];
			uint8_t rope_bridge_collapsing;
		};
		struct
		{
			uint8_t be_pad_424[0xE62D];
			uint8_t barred_gate_closing;
		};
		struct
		{
			uint8_t be_pad_425[0xE62E];
			uint16_t scene_object;
		};
		struct
		{
			uint8_t be_pad_426[0xE632];
			uint16_t rising_saws[0x1];
		};
		struct
		{
			uint8_t be_pad_427[0xE634];
			uint16_t rising_saw_1;
		};
		struct
		{
			uint8_t be_pad_428[0xE636];
			uint16_t rising_saw_2;
		};
		struct
		{
			uint8_t be_pad_429[0xE638];
			uint16_t lead_burning_boulder;
		};
		struct
		{
			uint8_t be_pad_430[0xE63A];
			uint8_t seesaw_launched;
		};
		struct
		{
			uint8_t be_pad_431[0xE63B];
			uint8_t burning_boulder_released;
		};
		struct
		{
			uint8_t be_pad_432[0xE63C];
			uint16_t event_1a_scroll_mode;
		};
		struct
		{
			uint8_t be_pad_433[0xE63E];
			uint16_t event_1a_scroll_speed;
		};
		struct
		{
			uint8_t be_pad_434[0xE640];
			uint16_t player_carriers[0x3];
		};
		struct
		{
			uint8_t be_pad_435[0xE646];
			int8_t intro_character;
		};
		struct
		{
			uint8_t be_pad_436[0xE647];
			uint8_t event_1c_riding;
		};
		struct
		{
			uint8_t be_pad_437[0xE648];
			uint8_t metal_platform_lifted;
		};
		struct
		{
			uint8_t be_pad_438[0xE649];
			uint8_t event_1c_ride_phase;
		};
		struct
		{
			uint8_t be_pad_439[0xE64A];
			int16_t goal_line_min;
		};
		struct
		{
			uint8_t be_pad_440[0xE64C];
			int16_t goal_line_max;
		};
		struct
		{
			uint8_t be_pad_441[0xE64E];
			uint8_t biting_head_done;
		};
		struct
		{
			uint8_t be_pad_442[0xE64F];
			uint8_t ending_finished;
		};
		struct
		{
			uint8_t be_pad_443[0xE650];
			uint8_t event_12_fast_scroll;
		};
		struct
		{
			uint8_t be_pad_444[0xE651];
			uint8_t icicle_dropper_ready;
		};
		struct
		{
			uint8_t be_pad_445[0xE652];
			uint8_t group_leader_0_held;
		};
		struct
		{
			uint8_t be_pad_446[0xE653];
			uint8_t sand_block_leader_active;
		};
		struct
		{
			uint8_t be_pad_447[0xE654];
			uint8_t group_leaders_1_3_held;
		};
		struct
		{
			uint8_t be_pad_448[0xE655];
			uint8_t chaser_stopped;
		};
		struct
		{
			uint8_t be_pad_449[0xE656];
			uint8_t sliding_door_opened;
		};
		struct
		{
			uint8_t be_pad_450[0xE657];
			int8_t escape_countdown_frames;
		};
		struct
		{
			uint8_t be_pad_451[0xE658];
			uint8_t escape_seconds;
		};
		struct
		{
			uint8_t be_pad_452[0xE659];
			uint8_t escape_started;
		};
		struct
		{
			uint8_t be_pad_453[0xE65A];
			uint16_t escape_tens_digit;
		};
		struct
		{
			uint8_t be_pad_454[0xE65C];
			uint16_t escape_units_digit;
		};
		struct
		{
			uint8_t be_pad_455[0xE65E];
			uint16_t you_failed_fade_red;
		};
		struct
		{
			uint8_t be_pad_456[0xE660];
			uint16_t you_failed_fade_green;
		};
		struct
		{
			uint8_t be_pad_457[0xE662];
			uint16_t you_failed_fade_blue;
		};
		struct
		{
			uint8_t be_pad_458[0xE664];
			uint8_t you_failed_done;
		};
		struct
		{
			uint8_t be_pad_459[0xE665];
			uint8_t unused_escape_byte;
		};
		struct
		{
			uint8_t be_pad_460[0xE666];
			uint16_t escape_alarm_timer;
		};
		struct
		{
			uint8_t be_pad_461[0xE668];
			uint8_t stage_b_sound_done;
		};
		struct
		{
			uint8_t be_pad_462[0xE669];
			uint8_t health_setting;
		};
		struct
		{
			uint8_t be_pad_463[0xE66A];
			uint8_t starting_health;
		};
		struct
		{
			uint8_t be_pad_464[0xE66B];
			int8_t players_in_play;
		};
		struct
		{
			uint8_t be_pad_465[0xE66C];
			uint8_t geyser_front_start;
		};
		struct
		{
			uint8_t be_pad_466[0xE66D];
			uint8_t escape_countdown_running;
		};
		struct
		{
			uint8_t be_pad_467[0xE66E];
			uint8_t caged_character;
		};
		struct
		{
			uint8_t be_pad_468[0xE66F];
			uint8_t machine_fire_done;
		};
		struct
		{
			uint8_t be_pad_469[0xE670];
			uint16_t roller_back_zone_index;
		};
		struct
		{
			uint8_t be_pad_470[0xE672];
			int16_t burning_boulder_release_timer;
		};
		struct
		{
			uint8_t be_pad_471[0xE900];
			int16_t free_object_stack;
		};
		struct
		{
			uint8_t be_pad_472[0xEA10];
			int16_t free_object_stack_2[0x1B8];
		};
		struct
		{
			uint8_t be_pad_473[0xED80];
			uint8_t sound_queue_read;
		};
		struct
		{
			uint8_t be_pad_474[0xED81];
			uint8_t sound_queue_write;
		};
		struct
		{
			uint8_t be_pad_475[0xED82];
			uint8_t sound_queue[0x7E];
		};
		struct
		{
			uint8_t be_pad_476[0xEE00];
			uint16_t vblank_copy_count;
		};
		struct
		{
			uint8_t be_pad_477[0xEE02];
			uint32_t vblank_copies;
		};
		struct
		{
			uint8_t be_pad_478[0xF000];
			int8_t frames_to_wait;
		};
		struct
		{
			uint8_t be_pad_479[0xF001];
			uint8_t frames_per_wait;
		};
		struct
		{
			uint8_t be_pad_480[0xF002];
			uint8_t debug_pause;
		};
		struct
		{
			uint8_t be_pad_481[0xF003];
			uint8_t unused_frame_byte;
		};
		struct
		{
			uint8_t be_pad_482[0xF004];
			uint8_t test_mode;
		};
		struct
		{
			uint8_t be_pad_483[0xF005];
			uint8_t vblank_copies_pending;
		};
		struct
		{
			uint8_t be_pad_484[0xF006];
			uint16_t system_mode_and_step;
		};
		struct
		{
			uint8_t be_pad_485[0xF006];
			uint8_t system_mode;
		};
		struct
		{
			uint8_t be_pad_486[0xF007];
			uint8_t system_mode_step;
		};
		struct
		{
			uint8_t be_pad_487[0xF008];
			uint8_t sprite_list_ready;
		};
		struct
		{
			uint8_t be_pad_488[0xF009];
			uint8_t screen_mode;
		};
		struct
		{
			uint8_t be_pad_489[0xF00A];
			uint8_t game_in_progress;
		};
		struct
		{
			uint8_t be_pad_490[0xF00B];
			uint8_t unused_system_byte;
		};
		struct
		{
			uint8_t be_pad_491[0xF010];
			uint16_t service_inputs;
		};
		struct
		{
			uint8_t be_pad_492[0xF012];
			uint16_t service_inputs_previous;
		};
		struct
		{
			uint8_t be_pad_493[0xF014];
			uint16_t service_inputs_pressed;
		};
		struct
		{
			uint8_t be_pad_494[0xF016];
			uint16_t service_inputs_released;
		};
		struct
		{
			uint8_t be_pad_495[0xF018];
			uint32_t input_ports;
		};
		struct
		{
			uint8_t be_pad_496[0xF01C];
			uint32_t input_ports_active;
		};
		struct
		{
			uint8_t be_pad_497[0xF020];
			uint32_t inputs_pressed;
		};
		struct
		{
			uint8_t be_pad_498[0xF024];
			uint32_t inputs_released;
		};
		struct
		{
			uint8_t be_pad_499[0xF030];
			uint32_t timer_0_ticks;
		};
		struct
		{
			uint8_t be_pad_500[0xF034];
			uint32_t timer_1_ticks;
		};
		struct
		{
			uint8_t be_pad_501[0xF038];
			uint32_t frame_counter_long;
		};
		struct
		{
			uint8_t be_pad_502[0xF03A];
			uint8_t display_off_frames;
		};
		struct
		{
			uint8_t be_pad_503[0xF03B];
			uint8_t frame_counter;
		};
		struct
		{
			uint8_t be_pad_504[0xF03E];
			uint32_t credit_text_position;
		};
		struct
		{
			uint8_t be_pad_505[0xF042];
			uint16_t vblank_counter;
		};
		struct
		{
			uint8_t be_pad_506[0xF044];
			int16_t attract_timer;
		};
		struct
		{
			uint8_t be_pad_507[0xF046];
			uint8_t power_time_save_divider;
		};
		struct
		{
			uint8_t be_pad_508[0xF048];
			uint16_t power_on_frames_top;
		};
		struct
		{
			uint8_t be_pad_509[0xF048];
			uint32_t power_on_frames_high;
		};
		struct
		{
			uint8_t be_pad_510[0xF04A];
			uint32_t power_on_time;
		};
		struct
		{
			uint8_t be_pad_511[0xF04C];
			uint16_t power_on_frames;
		};
		struct
		{
			uint8_t be_pad_512[0xF050];
			uint32_t game_frames;
		};
		struct
		{
			uint8_t be_pad_513[0xF060];
			uint8_t attract_step;
		};
		struct
		{
			uint8_t be_pad_514[0xF061];
			uint16_t game_mode_word;
		};
		struct
		{
			uint8_t be_pad_515[0xF061];
			uint8_t game_mode;
		};
		struct
		{
			uint8_t be_pad_516[0xF062];
			int16_t trackball_1_x;
		};
		struct
		{
			uint8_t be_pad_517[0xF064];
			int16_t trackball_1_y;
		};
		struct
		{
			uint8_t be_pad_518[0xF066];
			int16_t trackball_2_x;
		};
		struct
		{
			uint8_t be_pad_519[0xF068];
			int16_t trackball_2_y;
		};
		struct
		{
			uint8_t be_pad_520[0xF06A];
			int16_t trackball_3_x;
		};
		struct
		{
			uint8_t be_pad_521[0xF06C];
			int16_t trackball_3_y;
		};
		struct
		{
			uint8_t be_pad_522[0xF06E];
			uint16_t stage;
		};
		struct
		{
			uint8_t be_pad_523[0xF070];
			uint32_t floor_blocks;
		};
		struct
		{
			uint8_t be_pad_524[0xF07A];
			uint32_t floor_block_bounds;
		};
		struct
		{
			uint8_t be_pad_525[0xF07E];
			uint16_t hitter_list;
		};
		struct
		{
			uint8_t be_pad_526[0xF080];
			uint16_t touchable_list;
		};
		struct
		{
			uint8_t be_pad_527[0xF084];
			uint32_t ring_spawn_cursor;
		};
		struct
		{
			uint8_t be_pad_528[0xF088];
			uint32_t current_restart_point;
		};
		struct
		{
			uint8_t be_pad_529[0xF08C];
			uint32_t group_spawn_cursor_2;
		};
		struct
		{
			uint8_t be_pad_530[0xF090];
			uint16_t rider_list;
		};
		struct
		{
			uint8_t be_pad_531[0xF092];
			uint16_t platform_list;
		};
		struct
		{
			uint8_t be_pad_532[0xF094];
			int16_t group_member_count;
		};
		struct
		{
			uint8_t be_pad_533[0xF096];
			uint16_t group_step_x;
		};
		struct
		{
			uint8_t be_pad_534[0xF098];
			uint16_t group_step_y;
		};
		struct
		{
			uint8_t be_pad_535[0xF09A];
			uint16_t group_member_x;
		};
		struct
		{
			uint8_t be_pad_536[0xF09C];
			uint16_t group_member_y;
		};
		struct
		{
			uint8_t be_pad_537[0xF09E];
			uint32_t group_record;
		};
		struct
		{
			uint8_t be_pad_538[0xF0A4];
			uint16_t unused_group_spawn_word_2;
		};
		struct
		{
			uint8_t be_pad_539[0xF0A6];
			uint16_t unused_group_spawn_word_3;
		};
		struct
		{
			uint8_t be_pad_540[0xF0A8];
			uint8_t group_member_number;
		};
		struct
		{
			uint8_t be_pad_541[0xF0A9];
			uint8_t unused_game_byte;
		};
		struct
		{
			uint8_t be_pad_542[0xF0AE];
			uint16_t wall_list;
		};
		struct
		{
			uint8_t be_pad_543[0xF0B0];
			uint16_t bridge_0_plank_count;
		};
		struct
		{
			uint8_t be_pad_544[0xF0B2];
			uint32_t wall_spawn_cursor;
		};
		struct
		{
			uint8_t be_pad_545[0xF0B6];
			uint16_t trackball_step_sums[0x3];
		};
		struct
		{
			uint8_t be_pad_546[0xF0BC];
			uint32_t stage_init_flags;
		};
		struct
		{
			uint8_t be_pad_547[0xF0DA];
			uint32_t handler_spawn_cursor;
		};
		struct
		{
			uint8_t be_pad_548[0xF0DE];
			uint32_t stage_event_cursor;
		};
		struct
		{
			uint8_t be_pad_549[0xF0E2];
			uint8_t scene_step;
		};
		struct
		{
			uint8_t be_pad_550[0xF0E4];
			int16_t scene_timer;
		};
		struct
		{
			uint8_t be_pad_551[0xF0E6];
			uint16_t stage_00_platform;
		};
		struct
		{
			uint8_t be_pad_552[0xF0E8];
			uint8_t stage_start_kind;
		};
		struct
		{
			uint8_t be_pad_553[0xF0E9];
			uint8_t unused_player_start_byte;
		};
		struct
		{
			uint8_t be_pad_554[0xF0EA];
			uint32_t roller_part_frame_cursor;
		};
		struct
		{
			uint8_t be_pad_555[0xF0EA];
			uint16_t temp_4;
		};
		struct
		{
			uint8_t be_pad_556[0xF0EA];
			uint16_t group_leader;
		};
		struct
		{
			uint8_t be_pad_557[0xF0EC];
			uint16_t temp_3;
		};
		struct
		{
			uint8_t be_pad_558[0xF0EC];
			uint16_t group_direction;
		};
		struct
		{
			uint8_t be_pad_559[0xF0EC];
			uint32_t geyser_delay_cursor;
		};
		struct
		{
			uint8_t be_pad_560[0xF0EE];
			uint32_t player_block_cursor;
		};
		struct
		{
			uint8_t be_pad_561[0xF0EE];
			uint32_t side_step_projected_y;
		};
		struct
		{
			uint8_t be_pad_562[0xF0EE];
			uint32_t step_blocking_floor_block;
		};
		struct
		{
			uint8_t be_pad_563[0xF0EE];
			uint32_t ice_cube_floor_block;
		};
		struct
		{
			uint8_t be_pad_564[0xF0EE];
			uint32_t wall_corner_y;
		};
		struct
		{
			uint8_t be_pad_565[0xF0EE];
			int32_t step_projected_y;
		};
		struct
		{
			uint8_t be_pad_566[0xF0EE];
			uint16_t template_spawn_index;
		};
		struct
		{
			uint8_t be_pad_567[0xF0EF];
			uint8_t temp_2;
		};
		struct
		{
			uint8_t be_pad_568[0xF0EF];
			uint8_t group_bridge_number;
		};
		struct
		{
			uint8_t be_pad_569[0xF0F0];
			uint16_t cage_bar_y;
		};
		struct
		{
			uint8_t be_pad_570[0xF0F0];
			int16_t grate_debris_left;
		};
		struct
		{
			uint8_t be_pad_571[0xF0F0];
			uint16_t geyser_y_int;
		};
		struct
		{
			uint8_t be_pad_572[0xF0F0];
			uint16_t railing_segment_y_int;
		};
		struct
		{
			uint8_t be_pad_573[0xF0F0];
			uint16_t template_spawn_z;
		};
		struct
		{
			uint8_t be_pad_574[0xF0F0];
			uint32_t temp_1;
		};
		struct
		{
			uint8_t be_pad_575[0xF0F0];
			uint32_t slip_piece_speed;
		};
		struct
		{
			uint8_t be_pad_576[0xF0F0];
			uint32_t roller_part_record;
		};
		struct
		{
			uint8_t be_pad_577[0xF0F0];
			uint32_t fireball_lane_timer_cursor;
		};
		struct
		{
			uint8_t be_pad_578[0xF0F0];
			uint32_t bridge_flame_offset_y;
		};
		struct
		{
			uint8_t be_pad_579[0xF0F0];
			uint32_t geyser_y;
		};
		struct
		{
			uint8_t be_pad_580[0xF0F0];
			uint32_t railing_segment_y;
		};
		struct
		{
			uint8_t be_pad_581[0xF0F0];
			uint32_t group_floor_block;
		};
		struct
		{
			uint8_t be_pad_582[0xF0F1];
			uint8_t unused_drift_byte;
		};
		struct
		{
			uint8_t be_pad_583[0xF0F2];
			uint32_t player_handler_list;
		};
		struct
		{
			uint8_t be_pad_584[0xF0F2];
			uint32_t object_handler_list;
		};
		struct
		{
			uint8_t be_pad_585[0xF0F2];
			uint32_t slope_velocity_y;
		};
		struct
		{
			uint8_t be_pad_586[0xF0F2];
			uint32_t unused_drift_divisor;
		};
		struct
		{
			uint8_t be_pad_587[0xF0F2];
			int32_t step_floor_z;
		};
		struct
		{
			uint8_t be_pad_588[0xF0F2];
			uint32_t ride_start_x;
		};
		struct
		{
			uint8_t be_pad_589[0xF0F2];
			uint32_t catapult_pair_template;
		};
		struct
		{
			uint8_t be_pad_590[0xF0F2];
			uint32_t chaser_zone_index;
		};
		struct
		{
			uint8_t be_pad_591[0xF0F2];
			uint32_t roller_zone_index;
		};
		struct
		{
			uint8_t be_pad_592[0xF0F2];
			uint32_t lava_flame_random;
		};
		struct
		{
			uint8_t be_pad_593[0xF0F2];
			uint32_t ice_row_start_x;
		};
		struct
		{
			uint8_t be_pad_594[0xF0F2];
			uint32_t grate_debris_record;
		};
		struct
		{
			uint8_t be_pad_595[0xF0F2];
			uint32_t wall_corner_x;
		};
		struct
		{
			uint8_t be_pad_596[0xF0F2];
			uint32_t demo_patched_inputs;
		};
		struct
		{
			uint8_t be_pad_597[0xF0F2];
			uint32_t side_step_screen_x;
		};
		struct
		{
			uint8_t be_pad_598[0xF0F2];
			int16_t banner_letters_left;
		};
		struct
		{
			uint8_t be_pad_599[0xF0F2];
			uint16_t step_floor_z_int;
		};
		struct
		{
			uint8_t be_pad_600[0xF0F2];
			int16_t board_rings_left;
		};
		struct
		{
			uint8_t be_pad_601[0xF0F2];
			uint16_t cage_bar_x;
		};
		struct
		{
			uint8_t be_pad_602[0xF0F2];
			int16_t trench_flames_left;
		};
		struct
		{
			uint8_t be_pad_603[0xF0F2];
			uint16_t escape_digit_scale;
		};
		struct
		{
			uint8_t be_pad_604[0xF0F2];
			uint16_t template_spawn_y;
		};
		struct
		{
			uint8_t be_pad_605[0xF0F3];
			uint8_t saw_blade_offset_x;
		};
		struct
		{
			uint8_t be_pad_606[0xF0F4];
			uint16_t temp_0;
		};
		struct
		{
			uint8_t be_pad_607[0xF0F4];
			uint16_t banner_letter_offset_x;
		};
		struct
		{
			uint8_t be_pad_608[0xF0F4];
			uint16_t sparkle_offset_x;
		};
		struct
		{
			uint8_t be_pad_609[0xF0F4];
			int16_t slip_pieces_left;
		};
		struct
		{
			uint8_t be_pad_610[0xF0F4];
			uint16_t contact_box_side;
		};
		struct
		{
			uint8_t be_pad_611[0xF0F4];
			uint16_t scatter_fixed;
		};
		struct
		{
			uint8_t be_pad_612[0xF0F4];
			int16_t board_props_left;
		};
		struct
		{
			uint8_t be_pad_613[0xF0F4];
			int16_t door_rollers_left;
		};
		struct
		{
			uint8_t be_pad_614[0xF0F4];
			int16_t cage_bars_left;
		};
		struct
		{
			uint8_t be_pad_615[0xF0F4];
			int16_t flame_chaser_gap;
		};
		struct
		{
			uint8_t be_pad_616[0xF0F4];
			uint16_t scenery_sprite_kind;
		};
		struct
		{
			uint8_t be_pad_617[0xF0F4];
			uint16_t trench_flame_y;
		};
		struct
		{
			uint8_t be_pad_618[0xF0F4];
			int16_t bridge_flames_left;
		};
		struct
		{
			uint8_t be_pad_619[0xF0F4];
			uint16_t icicle_row_offset;
		};
		struct
		{
			uint8_t be_pad_620[0xF0F4];
			uint16_t buried_part_depth;
		};
		struct
		{
			uint8_t be_pad_621[0xF0F4];
			uint16_t tornado_kind;
		};
		struct
		{
			uint8_t be_pad_622[0xF0F4];
			uint16_t biting_head_depth;
		};
		struct
		{
			uint8_t be_pad_623[0xF0F4];
			int16_t saw_shaft_part;
		};
		struct
		{
			uint8_t be_pad_624[0xF0F4];
			int16_t geysers_left;
		};
		struct
		{
			uint8_t be_pad_625[0xF0F4];
			int16_t railing_segments_left;
		};
		struct
		{
			uint8_t be_pad_626[0xF0F4];
			uint16_t wall_sprite_offset_x;
		};
		struct
		{
			uint8_t be_pad_627[0xF0F4];
			uint16_t escape_seconds_bcd;
		};
		struct
		{
			uint8_t be_pad_628[0xF0F4];
			uint16_t template_spawn_x;
		};
		struct
		{
			uint8_t be_pad_629[0xF0F4];
			uint8_t scatter_fixed_jump;
		};
		struct
		{
			uint8_t be_pad_630[0xF0F4];
			uint8_t boulder_flame_number;
		};
		struct
		{
			uint8_t be_pad_631[0xF0F4];
			int8_t grate_rows_to_build;
		};
		struct
		{
			uint8_t be_pad_632[0xF0F5];
			uint8_t saved_sprite_offset_y;
		};
		struct
		{
			uint8_t be_pad_633[0xF0F5];
			int8_t roller_parts_left;
		};
		struct
		{
			uint8_t be_pad_634[0xF0F5];
			int8_t fireball_lane;
		};
		struct
		{
			uint8_t be_pad_635[0xF0F5];
			int8_t boulder_flames_left;
		};
		struct
		{
			uint8_t be_pad_636[0xF0F5];
			int8_t saw_blades_left;
		};
		struct
		{
			uint8_t be_pad_637[0xF0F5];
			int8_t grate_step_number;
		};
		struct
		{
			uint8_t be_pad_638[0xF0F5];
			uint8_t pull_up_done;
		};
		struct
		{
			uint8_t be_pad_639[0xF0F6];
			uint16_t temp_5;
		};
		struct
		{
			uint8_t be_pad_640[0xF0F6];
			uint16_t roller_first_state;
		};
		struct
		{
			uint8_t be_pad_641[0xF0F6];
			uint16_t group_previous_member;
		};
		struct
		{
			uint8_t be_pad_642[0xF0F7];
			uint8_t group_silent;
		};
		struct
		{
			uint8_t be_pad_643[0xF0FC];
			uint32_t random_position;
		};
		struct
		{
			uint8_t be_pad_644[0xF100];
			uint32_t vblank_hook;
		};
		struct
		{
			uint8_t be_pad_645[0xF104];
			uint16_t sprite_jump_init;
		};
		struct
		{
			uint8_t be_pad_646[0xF106];
			uint16_t sprite_buffer_flip;
		};
		struct
		{
			uint8_t be_pad_647[0xF108];
			uint32_t sprite_back_buffer;
		};
		struct
		{
			uint8_t be_pad_648[0xF10A];
			uint16_t sprite_back_buffer_offset;
		};
		struct
		{
			uint8_t be_pad_649[0xF10C];
			uint32_t sprite_list_start;
		};
		struct
		{
			uint8_t be_pad_650[0xF10E];
			uint16_t sprite_list_start_offset;
		};
		struct
		{
			uint8_t be_pad_651[0xF110];
			uint16_t sprite_list_end_command;
		};
		struct
		{
			uint8_t be_pad_652[0xF112];
			uint32_t sprite_frames;
		};
		struct
		{
			uint8_t be_pad_653[0xF1C0];
			uint16_t mixer_text_blend;
		};
		struct
		{
			uint8_t be_pad_654[0xF1C2];
			uint16_t mixer_nbg0_blend;
		};
		struct
		{
			uint8_t be_pad_655[0xF1C4];
			uint16_t mixer_nbg1_blend;
		};
		struct
		{
			uint8_t be_pad_656[0xF1C6];
			uint16_t mixer_nbg2_blend;
		};
		struct
		{
			uint8_t be_pad_657[0xF1C8];
			uint16_t mixer_nbg3_blend;
		};
		struct
		{
			uint8_t be_pad_658[0xF1CA];
			uint16_t mixer_bitmap_blend;
		};
		struct
		{
			uint8_t be_pad_659[0xF1CE];
			uint16_t mixer_offset_select;
		};
		struct
		{
			uint8_t be_pad_660[0xF1D0];
			uint16_t color_offset_red;
		};
		struct
		{
			uint8_t be_pad_661[0xF1D2];
			uint16_t color_offset_green;
		};
		struct
		{
			uint8_t be_pad_662[0xF1D4];
			uint16_t color_offset_blue;
		};
		struct
		{
			uint8_t be_pad_663[0xF1D6];
			uint16_t color_offset_2_red;
		};
		struct
		{
			uint8_t be_pad_664[0xF1D8];
			uint16_t color_offset_2_green;
		};
		struct
		{
			uint8_t be_pad_665[0xF1DA];
			uint16_t color_offset_2_blue;
		};
		struct
		{
			uint8_t be_pad_666[0xF1DC];
			uint32_t mixer_sprite_control;
		};
		struct
		{
			uint8_t be_pad_667[0xF1DE];
			uint16_t mixer_blend;
		};
		struct
		{
			uint8_t be_pad_668[0xF200];
			uint8_t bitmap_8bpp;
		};
		struct
		{
			uint8_t be_pad_669[0xF201];
			uint8_t bitmap_8bpp_pad;
		};
		struct
		{
			uint8_t be_pad_670[0xF202];
			uint32_t bitmap_address;
		};
		struct
		{
			uint8_t be_pad_671[0xF206];
			int16_t bitmap_window_left;
		};
		struct
		{
			uint8_t be_pad_672[0xF208];
			int16_t bitmap_window_top;
		};
		struct
		{
			uint8_t be_pad_673[0xF20A];
			int16_t bitmap_window_right;
		};
		struct
		{
			uint8_t be_pad_674[0xF20C];
			int16_t bitmap_window_bottom;
		};
		struct
		{
			uint8_t be_pad_675[0xF27C];
			uint32_t vblank_start_hook;
		};
		struct
		{
			uint8_t be_pad_676[0xF280];
			uint32_t nbg0_scroll_x;
		};
		struct
		{
			uint8_t be_pad_677[0xF282];
			uint16_t nbg0_scroll_x_int;
		};
		struct
		{
			uint8_t be_pad_678[0xF284];
			uint32_t nbg0_scroll_y;
		};
		struct
		{
			uint8_t be_pad_679[0xF286];
			uint16_t nbg0_scroll_y_int;
		};
		struct
		{
			uint8_t be_pad_680[0xF288];
			uint32_t nbg1_scroll_x;
		};
		struct
		{
			uint8_t be_pad_681[0xF28A];
			uint16_t nbg1_scroll_x_int;
		};
		struct
		{
			uint8_t be_pad_682[0xF28C];
			uint32_t nbg1_scroll_y;
		};
		struct
		{
			uint8_t be_pad_683[0xF28E];
			uint16_t nbg1_scroll_y_int;
		};
		struct
		{
			uint8_t be_pad_684[0xF290];
			uint16_t nbg2_scroll_x_fraction;
		};
		struct
		{
			uint8_t be_pad_685[0xF292];
			uint16_t nbg2_scroll_x;
		};
		struct
		{
			uint8_t be_pad_686[0xF294];
			uint16_t nbg2_scroll_y_fraction;
		};
		struct
		{
			uint8_t be_pad_687[0xF296];
			uint16_t nbg2_scroll_y;
		};
		struct
		{
			uint8_t be_pad_688[0xF29A];
			uint32_t nbg3_scroll_x_long;
		};
		struct
		{
			uint8_t be_pad_689[0xF29A];
			uint16_t nbg3_scroll_x;
		};
		struct
		{
			uint8_t be_pad_690[0xF29E];
			uint16_t nbg3_scroll_y;
		};
		struct
		{
			uint8_t be_pad_691[0xF2A0];
			uint16_t nbg0_center_x;
		};
		struct
		{
			uint8_t be_pad_692[0xF2A2];
			uint16_t nbg0_center_y;
		};
		struct
		{
			uint8_t be_pad_693[0xF2A4];
			uint16_t nbg1_center_x;
		};
		struct
		{
			uint8_t be_pad_694[0xF2A6];
			uint16_t nbg1_center_y;
		};
		struct
		{
			uint8_t be_pad_695[0xF2B0];
			uint32_t nbg0_pages;
		};
		struct
		{
			uint8_t be_pad_696[0xF2B4];
			uint32_t nbg1_pages;
		};
		struct
		{
			uint8_t be_pad_697[0xF2B8];
			uint32_t nbg2_pages;
		};
		struct
		{
			uint8_t be_pad_698[0xF2BC];
			uint32_t nbg3_pages;
		};
		struct
		{
			uint8_t be_pad_699[0xF2C0];
			uint8_t video_layer_opaque_shadow;
		};
		struct
		{
			uint8_t be_pad_700[0xF2C2];
			uint16_t video_registers_latched;
		};
		struct
		{
			uint8_t be_pad_701[0xF300];
			uint16_t vram_script_dictionary[0x1];
		};
		struct
		{
			uint8_t be_pad_702[0xF302];
			uint8_t video_layer_opaque_latched;
		};
		struct
		{
			uint8_t be_pad_703[0xF400];
			uint8_t credit_pool;
		};
		struct
		{
			uint8_t be_pad_704[0xF401];
			uint8_t free_play;
		};
		struct
		{
			uint8_t be_pad_705[0xF402];
			uint8_t credit_coin_cost;
		};
		struct
		{
			uint8_t be_pad_706[0xF403];
			uint8_t credit_pool_coins;
		};
		struct
		{
			uint8_t be_pad_707[0xF404];
			uint16_t shared_coin_counter_word;
		};
		struct
		{
			uint8_t be_pad_708[0xF404];
			uint8_t unused_coin_byte;
		};
		struct
		{
			uint8_t be_pad_709[0xF405];
			uint8_t shared_coin_counter;
		};
		struct
		{
			uint8_t be_pad_710[0xF406];
			uint8_t coin_counter_1_on;
		};
		struct
		{
			uint8_t be_pad_711[0xF407];
			uint8_t coin_counter_1_off;
		};
		struct
		{
			uint8_t be_pad_712[0xF408];
			uint8_t coin_counter_1_pending;
		};
		struct
		{
			uint8_t be_pad_713[0xF409];
			uint8_t chute_1_multiplier[0x1];
		};
		struct
		{
			uint8_t be_pad_714[0xF40A];
			uint8_t coin_counter_2_on;
		};
		struct
		{
			uint8_t be_pad_715[0xF40B];
			uint8_t coin_counter_2_off;
		};
		struct
		{
			uint8_t be_pad_716[0xF40C];
			uint8_t coin_counter_2_pending;
		};
		struct
		{
			uint8_t be_pad_717[0xF40D];
			uint8_t chute_2_multiplier;
		};
		struct
		{
			uint8_t be_pad_718[0xF40E];
			uint8_t bonus_adder;
		};
		struct
		{
			uint8_t be_pad_719[0xF410];
			uint16_t credits_per_start;
		};
		struct
		{
			uint8_t be_pad_720[0xF412];
			uint8_t p1_coins;
		};
		struct
		{
			uint8_t be_pad_721[0xF413];
			uint8_t p1_credits;
		};
		struct
		{
			uint8_t be_pad_722[0xF414];
			uint8_t p1_bonus_coins;
		};
		struct
		{
			uint8_t be_pad_723[0xF415];
			uint8_t p1_credits_changed;
		};
		struct
		{
			uint8_t be_pad_724[0xF416];
			uint8_t p2_coins;
		};
		struct
		{
			uint8_t be_pad_725[0xF417];
			uint8_t p2_credits;
		};
		struct
		{
			uint8_t be_pad_726[0xF418];
			uint8_t p2_bonus_coins;
		};
		struct
		{
			uint8_t be_pad_727[0xF419];
			uint8_t p2_credits_changed;
		};
		struct
		{
			uint8_t be_pad_728[0xF41A];
			uint8_t p3_coins;
		};
		struct
		{
			uint8_t be_pad_729[0xF41B];
			uint8_t p3_credits;
		};
		struct
		{
			uint8_t be_pad_730[0xF41C];
			uint8_t p3_bonus_coins;
		};
		struct
		{
			uint8_t be_pad_731[0xF41D];
			uint8_t p3_credits_changed;
		};
		struct
		{
			uint8_t be_pad_732[0xF41E];
			uint8_t cabinet_config;
		};
		struct
		{
			uint8_t be_pad_733[0xF41F];
			uint8_t service_coin_sounds;
		};
		struct
		{
			uint8_t be_pad_734[0xF420];
			uint8_t coin_sounds;
		};
		struct
		{
			uint8_t be_pad_735[0xF500];
			uint16_t stage_order_copy;
		};
		struct
		{
			uint8_t be_pad_736[0xF600];
			uint32_t eeprom_magic;
		};
		struct
		{
			uint8_t be_pad_737[0xF604];
			uint16_t eeprom_rom_stamp;
		};
		struct
		{
			uint8_t be_pad_738[0xF608];
			uint16_t eeprom_checksum;
		};
		struct
		{
			uint8_t be_pad_739[0xF60A];
			uint32_t eeprom_write_count;
		};
		struct
		{
			uint8_t be_pad_740[0xF60E];
			uint8_t setting_advertise_sound;
		};
		struct
		{
			uint8_t be_pad_741[0xF60F];
			uint8_t setting_coins_per_credit;
		};
		struct
		{
			uint8_t be_pad_742[0xF610];
			uint8_t setting_chute_1_multiplier;
		};
		struct
		{
			uint8_t be_pad_743[0xF611];
			uint8_t setting_chute_2_multiplier;
		};
		struct
		{
			uint8_t be_pad_744[0xF612];
			uint8_t setting_bonus_adder;
		};
		struct
		{
			uint8_t be_pad_745[0xF613];
			uint8_t setting_cabinet_config;
		};
		struct
		{
			uint8_t be_pad_746[0xF614];
			uint8_t setting_credits_to_start;
		};
		struct
		{
			uint8_t be_pad_747[0xF618];
			uint8_t setting_monitor_flip;
		};
		struct
		{
			uint8_t be_pad_748[0xF61A];
			uint8_t setting_coin_chute_type;
		};
		struct
		{
			uint8_t be_pad_749[0xF61B];
			int8_t setting_coin_number;
		};
		struct
		{
			uint8_t be_pad_750[0xF620];
			uint8_t setting_difficulty;
		};
		struct
		{
			uint8_t be_pad_751[0xF622];
			uint8_t setting_initial_vitality;
		};
		struct
		{
			uint8_t be_pad_752[0xF623];
			uint8_t setting_no_start_buttons;
		};
		struct
		{
			uint8_t be_pad_753[0xF624];
			uint8_t setting_moving_seat;
		};
		struct
		{
			uint8_t be_pad_754[0xF625];
			uint8_t setting_cabinet_type;
		};
		struct
		{
			uint8_t be_pad_755[0xF626];
			int8_t setting_coin_number_individual;
		};
		struct
		{
			uint8_t be_pad_756[0xF627];
			uint8_t setting_small_large;
		};
		struct
		{
			uint8_t be_pad_757[0xF640];
			uint8_t eeprom_backup;
		};
		struct
		{
			uint8_t be_pad_758[0xF648];
			uint16_t eeprom_backup_checksum;
		};
		struct
		{
			uint8_t be_pad_759[0xFA00];
			uint16_t sprite_buckets_end;
		};
		struct
		{
			uint8_t be_pad_760[0xFA02];
			uint16_t sprite_buckets[0x101];
		};
	};
};
#else
struct game
{
	struct object objects[128];
	struct object_piece pool_2[0xFF];
	uint8_t pad_207FD0[0x10];
	uint16_t object_count;
	union
	{
		uint32_t first_object_address;
		uint16_t first_object_link;
	};
	union
	{
		uint32_t last_object_address;
		uint16_t last_object_link;
	};
	uint8_t pad_207FEA[0x16];
	uint32_t type_spawn_cursor[0x1];
	uint8_t pad_208004[0x2];
	uint16_t type_spawn_stage;
	uint16_t spawn_count;
	uint32_t spawn_first;
	union
	{
		uint32_t spawn_last;
		uint16_t spawn_last_link;
	};
	uint16_t deleted_child;
	uint8_t pad_208014[0x2];
	int16_t nearest_player_distance;
	int16_t nearest_player_dx;
	int16_t nearest_player_dy;
	uint16_t direction_to_player_1;
	uint16_t direction_to_player_2;
	uint16_t direction_to_player_3;
	int16_t distance_to_player_1;
	int16_t distance_to_player_2;
	int16_t distance_to_player_3;
	uint8_t active_player_count;
	uint8_t nearest_player;
	int16_t nearest_player_z;
	int16_t nearest_player_floor_z;
	uint16_t direction_to_nearest_player;
	uint16_t released_ring_angle;
	uint16_t rings_to_release;
	uint8_t released_ring_flip;
	uint8_t released_rings_random;
	uint8_t ranking_done;
	uint8_t ranking_title_layout;
	uint8_t pad_208038[0x6];
	uint32_t escape_alarm_stray_flags;
	uint8_t pad_208042[0x34];
	uint8_t electric_fence_state;
	uint8_t pad_208077[0x1];
	uint8_t unused_type_spawn_byte;
	uint8_t vines_hold_players;
	uint32_t flame_machine_flags;
	int8_t flame_machine_flash_step;
	uint32_t tornado_object;
	uint8_t pad_208083[0x8];
	uint16_t whirlwind_spin_step;
	uint8_t centipede_command;
	uint8_t pad_20808E[0x1];
	uint8_t players_choosing_character;
	union
	{
		uint32_t characters_taken;
		struct
		{
			uint8_t pad_to_players_in_join_chooser[0x1];
			uint32_t players_in_join_chooser;
		};
		struct
		{
			uint8_t pad_to_free_character_count[0x2];
			uint8_t free_character_count;
			int16_t character_select_timer;
		};
	};
	union
	{
		uint32_t ranking_entry_players;
		struct
		{
			uint8_t pad_to_stage_trigger_bits[0x1];
			uint32_t stage_trigger_bits;
		};
	};
	uint8_t pad_20809A[0x366];
	union
	{
		struct player players[3];
		struct
		{
			uint8_t pad_to_player_1_object[0x14];
			uint16_t player_1_object;
			uint8_t pad_to_player_1_mishap_flag[0x9E];
			uint8_t player_1_mishap_flag;
			uint8_t pad_to_player_1_speed_scale[0xF];
			uint16_t player_1_speed_scale;
			uint8_t pad_to_player_1_sequence_step[0x24];
			uint8_t player_1_sequence_step;
			uint8_t pad_to_player_1_hud_message_shown[0x38];
			uint8_t player_1_hud_message_shown;
			uint8_t pad_to_player_1_stage_rings[0x18];
			uint8_t player_1_stage_rings;
			uint8_t pad_to_player_2_object[0xD7];
			uint16_t player_2_object;
			uint8_t pad_to_player_2_mishap_flag[0x9E];
			uint8_t player_2_mishap_flag;
			uint8_t pad_to_player_2_speed_scale[0xF];
			uint16_t player_2_speed_scale;
			uint8_t pad_to_player_2_sequence_step[0x24];
			uint8_t player_2_sequence_step;
			uint8_t pad_to_player_2_hud_message_shown[0x38];
			uint8_t player_2_hud_message_shown;
			uint8_t pad_to_player_2_stage_rings[0x18];
			uint8_t player_2_stage_rings;
			uint8_t pad_to_player_3_object[0xD7];
			uint16_t player_3_object;
			uint8_t pad_to_player_3_mishap_flag[0x9E];
			uint8_t player_3_mishap_flag;
			uint8_t pad_to_player_3_speed_scale[0xF];
			uint16_t player_3_speed_scale;
			uint8_t pad_to_player_3_sequence_step[0x24];
			uint8_t player_3_sequence_step;
			uint8_t pad_to_player_3_hud_message_shown[0x38];
			uint8_t player_3_hud_message_shown;
			uint8_t pad_to_player_3_stage_rings[0x18];
			uint8_t player_3_stage_rings;
		};
	};
	uint8_t pad_208A00[0x600];
	uint8_t title_scene_built;
	int8_t title_sonic_step;
	union
	{
		uint32_t screen_sprite_block_address;
		struct
		{
			uint16_t screen_sprite_block;
			int16_t title_step_timer;
		};
	};
	int16_t title_timer;
	uint16_t unused_title_word;
	uint8_t title_done;
	uint8_t unused_title_byte_1;
	uint8_t pad_20900C[0x9];
	uint8_t unused_title_byte_2;
	uint8_t pad_209016[0xD];
	uint8_t camera_limits_reached;
	uint16_t stage_start_section;
	uint8_t scroll_skip_value_index;
	uint8_t scroll_skip_next_armed;
	uint8_t scroll_skip_back_armed;
	uint8_t scroll_skip_exit_armed;
	uint8_t scroll_skip_call_armed;
	uint8_t scroll_skip_open;
	int16_t scroll_skip_last_point;
	uint8_t nearby_floor_blocks_locked;
	int32_t camera_velocity_x;
	int32_t camera_velocity_y;
	uint8_t pad_209037[0x4];
	union
	{
		uint32_t loaded_tile_sets;
		uint8_t loaded_tile_sets_low;
	};
	uint16_t tile_set_slot;
	uint16_t push_edge_top;
	uint16_t push_edge_bottom;
	uint16_t push_edge_right;
	uint16_t push_edge_left;
	uint8_t push_edge_case;
	uint8_t players_pushing_edge;
	uint8_t players_facing_scroll;
	uint8_t players_in_play_bits;
	uint8_t player_at_trailing_edge;
	uint8_t player_past_leading_edge;
	uint32_t tile_sets_in_progress;
	uint8_t pad_209053[0x2];
	uint8_t map_stage_09_sound_count;
	uint8_t input_test_switch_pressed;
	uint8_t pad_209057[0x2];
	uint8_t input_test_switch_released;
	uint8_t pad_20905A[0x3];
	uint8_t camera_shake_phase;
	uint32_t camera_shake_base_y;
	uint16_t camera_shake_step;
	uint8_t camera_shake_frame;
	uint8_t camera_shake_frame_pad;
	uint8_t camera_shake_active;
	uint16_t camera_shake_length;
	uint16_t camera_shake_wave;
	union
	{
		uint8_t stage_03_end_started;
		uint8_t trackball_1_quadrants;
	};
	union
	{
		uint8_t stage_03_end_step;
		uint8_t trackball_2_quadrants;
	};
	union
	{
		int8_t stage_03_end_timer;
		uint8_t trackball_3_quadrants;
	};
	uint16_t stage_03_end_frames;
	uint16_t unused_view_word;
	uint8_t pad_209072[0x2];
	int8_t scroll_ended;
	uint8_t pad_209075[0x2];
	uint8_t stage_00_exit_step;
	uint8_t stage_00_exit_delay;
	int16_t stage_00_exit_timer;
	uint16_t stage_00_exit_zoom;
	uint32_t follow_base_speed_list;
	uint16_t follow_base_speed;
	uint8_t sega_logo_step;
	int8_t sega_logo_frame;
	union
	{
		uint16_t sega_logo_timer_word;
		struct
		{
			int8_t sega_logo_timer;
			int16_t sega_logo_scale;
		};
	};
	uint8_t fade_step;
	int8_t fade_kind;
	uint16_t fade_delay;
	union
	{
		uint16_t stage_05_switch_step_word;
		struct
		{
			int8_t stage_05_switch_step;
			uint16_t fade_delta;
		};
	};
	uint8_t stage_06_background_step;
	uint8_t pad_209090[0xC];
	uint8_t palette_cycle_set_0_frame;
	uint8_t pad_20909D[0xF];
	uint8_t palette_cycle_set_1_frame;
	uint8_t pad_2090AD[0x23];
	uint32_t palette_cycle_set;
	uint8_t window_wipe_closing;
	uint8_t map_screen_step;
	uint16_t window_wipe_left;
	uint16_t window_wipe_right;
	uint16_t window_wipe_top;
	uint16_t window_wipe_bottom;
	uint16_t window_wipe_frames;
	int32_t window_wipe_left_speed;
	int32_t window_wipe_right_speed;
	int32_t window_wipe_top_speed;
	int32_t window_wipe_bottom_speed;
	union
	{
		int32_t window_wipe_left_edge;
		uint16_t window_wipe_left_edge_fraction;
	};
	union
	{
		int32_t window_wipe_right_edge;
		uint16_t window_wipe_right_edge_fraction;
	};
	union
	{
		int32_t window_wipe_top_edge;
		uint16_t window_wipe_top_edge_fraction;
	};
	union
	{
		int32_t window_wipe_bottom_edge;
		uint16_t window_wipe_bottom_edge_fraction;
	};
	uint16_t map_stage_icon;
	uint8_t pad_209102[0x2FE];
	uint8_t bridge_0_load;
	uint8_t bridge_0_load_first;
	uint8_t bridge_0_load_last;
	uint8_t pad_209403[0x4D];
	uint16_t bridge_0_sag;
	uint8_t pad_209452[0xAE];
	uint8_t bridge_1_load;
	uint8_t bridge_1_load_first;
	uint8_t bridge_1_load_last;
	uint8_t pad_209503[0x4D];
	uint16_t bridge_1_sag;
	uint8_t pad_209552[0xAE];
	int16_t wall_editor_arrow_count;
	uint8_t pad_209602[0x8FE];
	uint16_t group_slots[0x40];
	uint16_t nearby_floor_block_count;
	uint16_t nearby_floor_blocks;
	uint8_t pad_209F84[0x3E];
	uint16_t banner_sprite_flags;
	uint16_t banner_sprite_frame;
	uint16_t banner_sprite_palette;
	uint8_t pad_209FC8[0x4];
	uint16_t banner_sprite_y;
	uint16_t banner_sprite_x;
	uint8_t pad_209FD0[0x1530];
	union
	{
		uint8_t recent_literals[0x1300];
		uint32_t bitmap_draw_buffer;
	};
	int16_t string_count;
	uint16_t string_queue;
	uint8_t pad_20C804[0x1FC];
	uint8_t palette_cycle_0;
	uint8_t palette_cycle_0_frames;
	uint8_t pad_20CA02[0x3];
	uint8_t palette_cycle_1;
	uint8_t palette_cycle_1_frames;
	uint8_t pad_20CA07[0xC];
	uint16_t circle_wipe_left;
	uint16_t circle_wipe_right;
	uint16_t circle_wipe_line;
	uint8_t unused_circle_wipe_byte;
	union
	{
		int16_t circle_wipe_radius;
		uint8_t circle_wipe_radius_low;
	};
	uint8_t test_screen;
	uint8_t test_screen_ready;
	uint8_t test_cursor;
	uint32_t test_cursor_positions;
	uint8_t test_cursor_column;
	uint8_t test_cursor_row;
	int8_t test_cursor_blink;
	uint8_t test_menu_item;
	uint8_t test_continue_mode;
	uint8_t sound_test_number;
	uint16_t crt_test_x;
	uint16_t crt_test_y;
	uint8_t crt_test_color;
	uint8_t pad_20CA2E[0x8];
	uint16_t debug_sprite_x;
	uint16_t debug_sprite_y;
	uint8_t debug_sprite_spawned;
	uint8_t pad_20CA3B[0x1];
	uint8_t coin_manual_page;
	uint8_t pad_20CA3D[0x3];
	uint8_t title_ray_mighty_started;
	uint8_t title_ray_mighty_frame;
	uint8_t title_ray_mighty_delay;
	uint8_t title_ray_mighty_wait;
	uint8_t ending_first_scene_done;
	uint8_t ending_scene_step;
	uint8_t test_settings_changed;
	uint8_t ring_tally_counted;
	uint8_t pad_20CA48[0x1];
	uint16_t ring_tally_percent;
	uint8_t ring_tally_panels_counting;
	uint8_t pad_20CA4C[0x1];
	uint8_t fade_speed;
	uint8_t stage_results_done;
	uint8_t backup_clear_timer;
	union
	{
		uint32_t memory_test_errors;
		struct
		{
			uint8_t back_edge_frames;
			uint8_t show_eeprom_write_count;
		};
	};
	uint8_t pad_20CA54[0x286];
	union
	{
		uint16_t flood_fill_direction_and_y;
		struct
		{
			uint8_t flood_fill_direction;
			uint8_t flood_fill_y;
		};
	};
	uint16_t flood_fill_right_x;
	uint32_t flood_fill_right_address;
	uint16_t flood_fill_left_x;
	uint32_t flood_fill_left_address;
	uint16_t flood_fill_parent_right_x;
	uint32_t flood_fill_parent_right_address;
	uint16_t flood_fill_parent_left_x;
	uint32_t flood_fill_parent_left_address;
	uint16_t flood_fill_push_parent_right_x;
	uint32_t flood_fill_push_parent_right_address;
	uint16_t flood_fill_push_parent_left_x;
	uint32_t flood_fill_push_parent_left_address;
	uint8_t pad_20CD00[0x100];
	uint16_t ranking;
	uint8_t pad_20CE02[0x2E8];
	uint16_t centipede_path;
	uint8_t pad_20D0EC[0x957];
	uint8_t wall_editor_side_text;
	uint8_t pad_20DA44[0x9BC];
	uint16_t tile_block_row;
	uint16_t tile_block_column;
	int16_t view_x;
	int16_t view_y;
	uint32_t wanted_tile_sets;
	int32_t camera_x;
	int32_t camera_y;
	int32_t section_direction_x;
	int32_t section_direction_y;
	uint32_t section_direction_x_list;
	uint32_t section_direction_y_list;
	int16_t section_limit_x;
	uint32_t section_limit_x_list;
	int16_t unused_scroll_offset;
	uint16_t scroll_end;
	uint8_t unused_scroll_flag;
	union
	{
		uint16_t scroll_speed;
		int8_t scroll_speed_low;
	};
	uint32_t section_speed_list;
	uint16_t scroll_position;
	int16_t section_limit_y;
	uint32_t section_limit_y_list;
	uint16_t view_offset_x;
	uint16_t view_offset_y;
	uint16_t camera_y_pixels;
	uint16_t camera_x_pixels;
	uint16_t scroll_mode_timer;
	uint32_t scroll_mode_script;
	union
	{
		uint16_t scroll_mode;
		uint8_t scroll_mode_low;
	};
	uint16_t scroll_mode_duration;
	uint8_t scroll_ramp_speed;
	uint8_t scroll_ramp_speed_pad;
	uint8_t pad_20E451[0x5];
	uint16_t nbg3_block_column;
	uint16_t nbg3_block_row;
	uint16_t camera_origin_x;
	uint16_t camera_origin_y;
	uint32_t section_end_list;
	uint8_t pad_20E462[0x24];
	uint16_t row_scroll_wave_step;
	uint32_t section_unused_cursor;
	uint16_t stage_block_map_width;
	uint16_t nbg3_block_map_width;
	uint8_t pad_20E490[0x70];
	union
	{
		uint32_t scratch_0;
		uint32_t contact_saved_x;
		uint32_t roller_part_x;
		int32_t push_motion_x;
		struct
		{
			int16_t ring_row_rings_left;
			uint16_t ring_row_template;
		};
	};
	union
	{
		uint32_t contact_saved_y;
		uint32_t roller_step_x;
		int32_t push_motion_y;
		struct
		{
			uint16_t scratch_1;
			uint16_t scratch_2;
		};
		struct
		{
			uint16_t ring_row_x;
			uint16_t ring_row_y;
		};
	};
	union
	{
		uint32_t scratch_3;
		uint32_t roller_part_y;
		struct
		{
			uint16_t ring_row_dx;
			uint16_t ring_row_dy;
		};
	};
	union
	{
		uint32_t roller_step_y;
		uint16_t scratch_4;
		uint16_t ring_row_next_80;
	};
	union
	{
		uint32_t camera_ground_speed;
		struct
		{
			uint8_t pad_to_camera_ground_speed_int[0x2];
			uint16_t camera_ground_speed_int;
		};
	};
	uint16_t camera_map_direction;
	uint32_t camera_ground_speed_vx;
	uint32_t camera_ground_speed_vy;
	uint16_t camera_ground_direction;
	uint16_t stage_link_from_block;
	int32_t stage_link_from_x;
	int32_t stage_link_from_y;
	uint16_t stage_link_from_height;
	uint16_t stage_link_to_block;
	int32_t stage_link_to_x;
	int32_t stage_link_to_y;
	uint16_t stage_link_to_height;
	uint8_t next_stage_slot_request;
	int8_t group_depth_step;
	uint8_t pad_20E53A[0x8];
	uint16_t bridge_1_plank_count;
	uint16_t unused_group_spawn_word;
	uint8_t pad_20E546[0x10];
	int16_t chaser_speed;
	uint8_t pad_20E558[0x4];
	uint32_t group_spawn_cursor;
	uint8_t pad_20E560[0x2];
	uint16_t group_leaders[0x1];
	uint16_t group_leader_1;
	uint16_t current_icicle_dropper;
	uint8_t pad_20E568[0x2];
	uint32_t camera_slope_speed_vx;
	uint32_t camera_slope_speed_vy;
	union
	{
		uint32_t camera_slope_speed;
		struct
		{
			uint8_t pad_to_camera_slope_speed_int[0x2];
			uint16_t camera_slope_speed_int;
		};
	};
	uint16_t camera_slope_direction;
	uint8_t pad_20E578[0x2];
	uint16_t unused_camera_speed_word;
	uint8_t pad_20E57C[0x14];
	uint8_t player_status[0x1];
	uint8_t player_2_status;
	uint8_t player_3_status;
	uint8_t player_status_spare;
	uint16_t saved_scroll_mode;
	uint8_t player_dropping_in;
	uint8_t player_dropping_in_before;
	uint8_t skip_player_summary;
	uint8_t no_player_in_play;
	uint8_t grey_screen_active;
	uint8_t grey_screen_ended;
	uint8_t pad_20E59C[0x4];
	uint16_t camera_scroll_direction;
	uint8_t all_players_path_request;
	uint8_t player_mishap;
	uint16_t bridge_0_last_plank;
	uint16_t bridge_1_last_plank;
	uint8_t group_takes_slot;
	union
	{
		uint16_t current_game_mode_word;
		struct
		{
			uint8_t current_game_mode;
			uint16_t group_slot_index;
		};
	};
	uint16_t stage_00_geyser;
	union
	{
		int16_t game_mode_timer;
		struct
		{
			int8_t continue_second_frames;
			uint8_t continue_count;
		};
	};
	uint8_t saved_game_mode;
	uint8_t unused_summary_byte;
	uint32_t event_0f_message_cursor;
	uint8_t pad_20E5B6[0x4];
	uint32_t unused_stage_05_event_long;
	uint16_t opening_machine_object;
	uint32_t stage_06_lightning_cursor;
	uint16_t cleared_stages;
	union
	{
		uint16_t stage_06_shake;
		struct
		{
			uint8_t pad_to_stage_06_shake_pixels[0x1];
			uint8_t stage_06_shake_pixels;
		};
	};
	int8_t stage_06_shake_sign;
	uint8_t cage_bar_hit;
	uint16_t spiked_press_object;
	uint16_t propped_board_object;
	uint32_t demo_input;
	uint8_t unused_title_byte_3;
	uint8_t current_screen;
	uint16_t chaser_object;
	uint16_t rising_fire_object;
	uint32_t fire_vent_cursor;
	uint16_t lava_columns[0x2];
	uint8_t players_finished[0x3];
	uint8_t goal_unlocked;
	uint16_t goal_scroll_position;
	uint16_t goal_direction;
	int16_t goal_line;
	uint8_t unused_stage_byte;
	uint8_t roller_ram_count;
	uint8_t machine_wrecked;
	uint8_t map_screen_active;
	uint8_t stage_03_floor_block_falls[0x1];
	uint8_t stage_03_floor_block_falls_1;
	uint16_t zone_list;
	uint8_t per_player_view_mode;
	uint8_t roller_ram_hit;
	uint8_t sign_stop_flag;
	union
	{
		uint16_t players_pulled_word;
		struct
		{
			uint8_t players_pulled;
			uint16_t moving_floor_object;
		};
	};
	uint16_t camera_slope_factor;
	uint32_t scroll_drift_block;
	uint32_t scroll_drift_vx;
	uint32_t scroll_drift_vy;
	uint32_t scroll_drift_speed;
	uint16_t scroll_drift_direction;
	uint8_t handle_rod_drop_players;
	uint8_t stage_exit_started;
	uint16_t biting_head;
	uint8_t pad_20E610[0x2];
	uint8_t unused_player_flags[0x4];
	uint8_t scroll_resume_request;
	uint8_t demo_prompt_shown;
	uint8_t joining_closed;
	uint8_t event_0d_active;
	uint8_t players_frozen;
	uint8_t banner_break;
	uint8_t stage_name_shown;
	uint8_t cleared_shown;
	uint16_t stage_clear_timer;
	int32_t bridge_swing_angle;
	union
	{
		int32_t bridge_swing_speed;
		struct
		{
			uint8_t pad_to_bridge_swing_speed_int[0x2];
			int16_t bridge_swing_speed_int;
		};
	};
	uint16_t bridge_head_angle;
	uint8_t pad_20E62A[0x2];
	uint8_t rope_bridge_collapsing;
	uint8_t barred_gate_closing;
	uint16_t scene_object;
	uint8_t pad_20E630[0x2];
	uint16_t rising_saws[0x1];
	uint16_t rising_saw_1;
	uint16_t rising_saw_2;
	uint16_t lead_burning_boulder;
	uint8_t seesaw_launched;
	uint8_t burning_boulder_released;
	uint16_t event_1a_scroll_mode;
	uint16_t event_1a_scroll_speed;
	uint16_t player_carriers[0x3];
	int8_t intro_character;
	uint8_t event_1c_riding;
	uint8_t metal_platform_lifted;
	uint8_t event_1c_ride_phase;
	int16_t goal_line_min;
	int16_t goal_line_max;
	uint8_t biting_head_done;
	uint8_t ending_finished;
	uint8_t event_12_fast_scroll;
	uint8_t icicle_dropper_ready;
	uint8_t group_leader_0_held;
	uint8_t sand_block_leader_active;
	uint8_t group_leaders_1_3_held;
	uint8_t chaser_stopped;
	uint8_t sliding_door_opened;
	int8_t escape_countdown_frames;
	uint8_t escape_seconds;
	uint8_t escape_started;
	uint16_t escape_tens_digit;
	uint16_t escape_units_digit;
	uint16_t you_failed_fade_red;
	uint16_t you_failed_fade_green;
	uint16_t you_failed_fade_blue;
	uint8_t you_failed_done;
	uint8_t unused_escape_byte;
	uint16_t escape_alarm_timer;
	uint8_t stage_b_sound_done;
	uint8_t health_setting;
	uint8_t starting_health;
	int8_t players_in_play;
	uint8_t geyser_front_start;
	uint8_t escape_countdown_running;
	uint8_t caged_character;
	uint8_t machine_fire_done;
	uint16_t roller_back_zone_index;
	int16_t burning_boulder_release_timer;
	uint8_t pad_20E674[0x28C];
	int16_t free_object_stack;
	uint8_t pad_20E902[0x10E];
	int16_t free_object_stack_2[0x1B8];
	uint8_t sound_queue_read;
	uint8_t sound_queue_write;
	uint8_t sound_queue[0x7E];
	uint16_t vblank_copy_count;
	uint32_t vblank_copies;
	uint8_t pad_20EE06[0x1FA];
	int8_t frames_to_wait;
	uint8_t frames_per_wait;
	uint8_t debug_pause;
	uint8_t unused_frame_byte;
	uint8_t test_mode;
	uint8_t vblank_copies_pending;
	union
	{
		uint16_t system_mode_and_step;
		struct
		{
			uint8_t system_mode_step;
			uint8_t system_mode;
		};
	};
	uint8_t sprite_list_ready;
	uint8_t screen_mode;
	uint8_t game_in_progress;
	uint8_t unused_system_byte;
	uint8_t pad_20F00C[0x4];
	uint16_t service_inputs;
	uint16_t service_inputs_previous;
	uint16_t service_inputs_pressed;
	uint16_t service_inputs_released;
	uint32_t input_ports;
	uint32_t input_ports_active;
	uint32_t inputs_pressed;
	uint32_t inputs_released;
	uint8_t pad_20F028[0x8];
	uint32_t timer_0_ticks;
	uint32_t timer_1_ticks;
	union
	{
		uint32_t frame_counter_long;
		struct
		{
			uint8_t frame_counter;
			uint8_t display_off_frames;
		};
	};
	uint8_t pad_20F03C[0x2];
	uint32_t credit_text_position;
	uint16_t vblank_counter;
	int16_t attract_timer;
	uint8_t power_time_save_divider;
	uint8_t pad_20F047[0x1];
	union
	{
		struct
		{
			uint32_t power_on_time;
			uint16_t power_on_frames_top;
		};
		struct
		{
			uint16_t power_on_frames;
			uint32_t power_on_frames_high;
		};
	};
	uint8_t pad_20F04E[0x2];
	uint32_t game_frames;
	uint8_t pad_20F054[0xC];
	uint8_t attract_step;
	union
	{
		uint16_t game_mode_word;
		struct
		{
			uint8_t game_mode;
			int16_t trackball_1_x;
		};
	};
	int16_t trackball_1_y;
	int16_t trackball_2_x;
	int16_t trackball_2_y;
	int16_t trackball_3_x;
	int16_t trackball_3_y;
	uint16_t stage;
	uint32_t floor_blocks;
	uint8_t pad_20F074[0x6];
	uint32_t floor_block_bounds;
	uint16_t hitter_list;
	uint16_t touchable_list;
	uint8_t pad_20F082[0x2];
	uint32_t ring_spawn_cursor;
	uint32_t current_restart_point;
	uint32_t group_spawn_cursor_2;
	uint16_t rider_list;
	uint16_t platform_list;
	int16_t group_member_count;
	uint16_t group_step_x;
	uint16_t group_step_y;
	uint16_t group_member_x;
	uint16_t group_member_y;
	uint32_t group_record;
	uint8_t pad_20F0A2[0x2];
	uint16_t unused_group_spawn_word_2;
	uint16_t unused_group_spawn_word_3;
	uint8_t group_member_number;
	uint8_t unused_game_byte;
	uint8_t pad_20F0AA[0x4];
	uint16_t wall_list;
	uint16_t bridge_0_plank_count;
	uint32_t wall_spawn_cursor;
	uint16_t trackball_step_sums[0x3];
	uint32_t stage_init_flags;
	uint8_t pad_20F0C0[0x1A];
	uint32_t handler_spawn_cursor;
	uint32_t stage_event_cursor;
	uint8_t scene_step;
	uint8_t pad_20F0E3[0x1];
	int16_t scene_timer;
	uint16_t stage_00_platform;
	uint8_t stage_start_kind;
	uint8_t unused_player_start_byte;
	union
	{
		struct
		{
			uint32_t player_handler_list;
			uint32_t player_block_cursor;
			uint32_t roller_part_frame_cursor;
		};
		struct
		{
			uint32_t object_handler_list;
			uint32_t side_step_projected_y;
			uint16_t temp_3;
			uint16_t temp_4;
		};
		struct
		{
			uint32_t slope_velocity_y;
			uint32_t step_blocking_floor_block;
			uint16_t group_direction;
			uint16_t group_leader;
		};
		struct
		{
			uint32_t unused_drift_divisor;
			uint32_t ice_cube_floor_block;
		};
		struct
		{
			int32_t step_floor_z;
			uint32_t wall_corner_y;
		};
		struct
		{
			uint32_t ride_start_x;
			int32_t step_projected_y;
		};
		struct
		{
			uint32_t catapult_pair_template;
			uint16_t cage_bar_y;
			uint32_t geyser_delay_cursor;
		};
		struct
		{
			uint32_t chaser_zone_index;
			int16_t grate_debris_left;
			uint16_t template_spawn_index;
		};
		struct
		{
			uint32_t roller_zone_index;
			uint16_t geyser_y_int;
			uint8_t temp_2;
		};
		struct
		{
			uint32_t lava_flame_random;
			uint16_t railing_segment_y_int;
			uint8_t group_bridge_number;
		};
		struct
		{
			uint32_t ice_row_start_x;
			uint16_t template_spawn_z;
		};
		struct
		{
			uint32_t grate_debris_record;
			uint8_t unused_drift_byte;
		};
		uint32_t wall_corner_x;
		uint32_t demo_patched_inputs;
		uint32_t side_step_screen_x;
		struct
		{
			uint16_t temp_0;
			uint32_t temp_1;
		};
		struct
		{
			uint16_t banner_letter_offset_x;
			uint32_t slip_piece_speed;
		};
		struct
		{
			uint16_t sparkle_offset_x;
			uint32_t roller_part_record;
		};
		struct
		{
			int16_t slip_pieces_left;
			uint32_t fireball_lane_timer_cursor;
		};
		struct
		{
			uint16_t contact_box_side;
			uint32_t bridge_flame_offset_y;
		};
		struct
		{
			uint16_t scatter_fixed;
			uint32_t geyser_y;
		};
		struct
		{
			int16_t board_props_left;
			uint32_t railing_segment_y;
		};
		struct
		{
			int16_t door_rollers_left;
			uint32_t group_floor_block;
		};
		struct
		{
			int16_t cage_bars_left;
			int16_t banner_letters_left;
		};
		struct
		{
			int16_t flame_chaser_gap;
			uint16_t step_floor_z_int;
		};
		struct
		{
			uint16_t scenery_sprite_kind;
			int16_t board_rings_left;
		};
		struct
		{
			uint16_t trench_flame_y;
			uint16_t cage_bar_x;
		};
		struct
		{
			int16_t bridge_flames_left;
			int16_t trench_flames_left;
		};
		struct
		{
			uint16_t icicle_row_offset;
			uint16_t escape_digit_scale;
		};
		struct
		{
			uint16_t buried_part_depth;
			uint16_t template_spawn_y;
		};
		struct
		{
			uint16_t tornado_kind;
			uint8_t saw_blade_offset_x;
		};
		uint16_t biting_head_depth;
		int16_t saw_shaft_part;
		int16_t geysers_left;
		int16_t railing_segments_left;
		uint16_t wall_sprite_offset_x;
		uint16_t escape_seconds_bcd;
		uint16_t template_spawn_x;
		struct
		{
			uint8_t saved_sprite_offset_y;
			uint8_t scatter_fixed_jump;
		};
		struct
		{
			int8_t roller_parts_left;
			uint8_t boulder_flame_number;
		};
		struct
		{
			int8_t fireball_lane;
			int8_t grate_rows_to_build;
		};
		int8_t boulder_flames_left;
		int8_t saw_blades_left;
		int8_t grate_step_number;
		uint8_t pull_up_done;
	};
	union
	{
		uint16_t temp_5;
		uint16_t roller_first_state;
		uint16_t group_previous_member;
		uint8_t group_silent;
	};
	uint8_t pad_20F0F8[0x4];
	uint32_t random_position;
	uint32_t vblank_hook;
	uint16_t sprite_jump_init;
	uint16_t sprite_buffer_flip;
	union
	{
		uint32_t sprite_back_buffer;
		uint16_t sprite_back_buffer_offset;
	};
	union
	{
		uint32_t sprite_list_start;
		uint16_t sprite_list_start_offset;
	};
	uint16_t sprite_list_end_command;
	uint32_t sprite_frames;
	uint8_t pad_20F116[0xAA];
	uint16_t mixer_text_blend;
	uint16_t mixer_nbg0_blend;
	uint16_t mixer_nbg1_blend;
	uint16_t mixer_nbg2_blend;
	uint16_t mixer_nbg3_blend;
	uint16_t mixer_bitmap_blend;
	uint8_t pad_20F1CC[0x2];
	uint16_t mixer_offset_select;
	uint16_t color_offset_red;
	uint16_t color_offset_green;
	uint16_t color_offset_blue;
	uint16_t color_offset_2_red;
	uint16_t color_offset_2_green;
	uint16_t color_offset_2_blue;
	union
	{
		uint32_t mixer_sprite_control;
		struct
		{
			uint8_t pad_to_mixer_blend[0x2];
			uint16_t mixer_blend;
		};
	};
	uint8_t pad_20F1E0[0x20];
	uint8_t bitmap_8bpp;
	uint8_t bitmap_8bpp_pad;
	uint32_t bitmap_address;
	int16_t bitmap_window_left;
	int16_t bitmap_window_top;
	int16_t bitmap_window_right;
	int16_t bitmap_window_bottom;
	uint8_t pad_20F20E[0x6E];
	uint32_t vblank_start_hook;
	union
	{
		uint32_t nbg0_scroll_x;
		struct
		{
			uint8_t pad_to_nbg0_scroll_x_int[0x2];
			uint16_t nbg0_scroll_x_int;
		};
	};
	union
	{
		uint32_t nbg0_scroll_y;
		struct
		{
			uint8_t pad_to_nbg0_scroll_y_int[0x2];
			uint16_t nbg0_scroll_y_int;
		};
	};
	union
	{
		uint32_t nbg1_scroll_x;
		struct
		{
			uint8_t pad_to_nbg1_scroll_x_int[0x2];
			uint16_t nbg1_scroll_x_int;
		};
	};
	union
	{
		uint32_t nbg1_scroll_y;
		struct
		{
			uint8_t pad_to_nbg1_scroll_y_int[0x2];
			uint16_t nbg1_scroll_y_int;
		};
	};
	uint16_t nbg2_scroll_x_fraction;
	uint16_t nbg2_scroll_x;
	uint16_t nbg2_scroll_y_fraction;
	uint16_t nbg2_scroll_y;
	uint8_t pad_20F298[0x2];
	union
	{
		uint32_t nbg3_scroll_x_long;
		uint16_t nbg3_scroll_x;
	};
	uint16_t nbg3_scroll_y;
	uint16_t nbg0_center_x;
	uint16_t nbg0_center_y;
	uint16_t nbg1_center_x;
	uint16_t nbg1_center_y;
	uint8_t pad_20F2A8[0x8];
	uint32_t nbg0_pages;
	uint32_t nbg1_pages;
	uint32_t nbg2_pages;
	uint32_t nbg3_pages;
	uint8_t video_layer_opaque_shadow;
	uint8_t pad_20F2C1[0x1];
	uint16_t video_registers_latched;
	uint8_t pad_20F2C4[0x3C];
	uint16_t vram_script_dictionary[0x1];
	uint8_t video_layer_opaque_latched;
	uint8_t pad_20F303[0xFD];
	uint8_t credit_pool;
	uint8_t free_play;
	uint8_t credit_coin_cost;
	uint8_t credit_pool_coins;
	union
	{
		uint16_t shared_coin_counter_word;
		struct
		{
			uint8_t shared_coin_counter;
			uint8_t unused_coin_byte;
		};
	};
	uint8_t coin_counter_1_on;
	uint8_t coin_counter_1_off;
	uint8_t coin_counter_1_pending;
	uint8_t chute_1_multiplier[0x1];
	uint8_t coin_counter_2_on;
	uint8_t coin_counter_2_off;
	uint8_t coin_counter_2_pending;
	uint8_t chute_2_multiplier;
	uint8_t bonus_adder;
	uint8_t pad_20F40F[0x1];
	uint16_t credits_per_start;
	uint8_t p1_coins;
	uint8_t p1_credits;
	uint8_t p1_bonus_coins;
	uint8_t p1_credits_changed;
	uint8_t p2_coins;
	uint8_t p2_credits;
	uint8_t p2_bonus_coins;
	uint8_t p2_credits_changed;
	uint8_t p3_coins;
	uint8_t p3_credits;
	uint8_t p3_bonus_coins;
	uint8_t p3_credits_changed;
	uint8_t cabinet_config;
	uint8_t service_coin_sounds;
	uint8_t coin_sounds;
	uint8_t pad_20F421[0xDF];
	uint16_t stage_order_copy;
	uint8_t pad_20F502[0xFE];
	uint32_t eeprom_magic;
	uint16_t eeprom_rom_stamp;
	uint8_t pad_20F606[0x2];
	uint16_t eeprom_checksum;
	uint32_t eeprom_write_count;
	uint8_t setting_advertise_sound;
	uint8_t setting_coins_per_credit;
	uint8_t setting_chute_1_multiplier;
	uint8_t setting_chute_2_multiplier;
	uint8_t setting_bonus_adder;
	uint8_t setting_cabinet_config;
	uint8_t setting_credits_to_start;
	uint8_t pad_20F615[0x3];
	uint8_t setting_monitor_flip;
	uint8_t pad_20F619[0x1];
	uint8_t setting_coin_chute_type;
	int8_t setting_coin_number;
	uint8_t pad_20F61C[0x4];
	uint8_t setting_difficulty;
	uint8_t pad_20F621[0x1];
	uint8_t setting_initial_vitality;
	uint8_t setting_no_start_buttons;
	uint8_t setting_moving_seat;
	uint8_t setting_cabinet_type;
	int8_t setting_coin_number_individual;
	uint8_t setting_small_large;
	uint8_t pad_20F628[0x18];
	uint8_t eeprom_backup;
	uint8_t pad_20F641[0x7];
	uint16_t eeprom_backup_checksum;
	uint8_t pad_20F64A[0x3B6];
	uint16_t sprite_buckets_end;
	uint16_t sprite_buckets[0x101];
	uint8_t pad_20FC04[0x3FC];
};
#endif
#pragma pack(pop)
_Static_assert(sizeof(struct game) == 0x10000, "struct game is the work RAM");
_Static_assert(offsetof(struct game, objects) == 0x0, "objects at its place in the work RAM");
_Static_assert(offsetof(struct game, players) == 0x8400, "players at its place in the work RAM");
extern struct game *game;

struct world
{
	uint32_t vblank_hook;
	uint32_t vblank_start_hook;
};
extern struct world *world;
void world_project(void);
void world_unproject(void);
void world_clear(void);

#endif
