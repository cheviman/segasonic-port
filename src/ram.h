/**
 *    Name:        ram.h
 *    Description: the game's variables, data tables and structures
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#ifndef SONIC_RAM_H
#define SONIC_RAM_H


/* the tables of the game's data (table.c) */
extern const uint8_t *attract_sequence;
extern const struct video_mixing_table *mixer_defaults;
extern const struct stage_event *const *stage_events;
extern const struct stage_link_point *const *stage_link_points;
extern const uint16_t *stage_order;
extern const uint16_t *stage_select_cleared_values;
extern const uint8_t *stage_start_sounds;
extern const struct layer_blend_list *const *stage_layer_blending;
extern const struct stage_name_banner *const *stage_name_banners;
extern const uint16_t *cleared_banner_x;
extern const uint16_t *cleared_banner_y;
extern const uint8_t *slow_floor_run_steps;
extern const uint16_t *hud_name_positions_3p;
extern const uint16_t *hud_name_positions_2p;
extern const int16_t *sink_depth_limits;
extern const uint8_t *spike_panel_frame_sequence;
extern const uint16_t *spike_panel_step_durations;
extern const uint16_t *spike_panel_head_sprites;
extern const uint16_t *spike_panel_part_1_sprite_flags;
extern const uint16_t *spike_panel_part_1_sprites;
extern const uint16_t *spike_panel_part_2_sprites;
extern const uint8_t *electric_pole_rise_frames;
extern const uint16_t *electric_pole_sprites;
extern const uint16_t *electric_pole_front_spark_sprites;
extern const uint16_t *electric_pole_side_spark_sprites;
extern const int16_t *electric_pole_side_spark_offsets_x;
extern const struct metal_wall_parts *metal_wall_parts;
extern const uint16_t *metal_wall_sprites;
extern const uint16_t *metal_wall_dust_sprites;
extern const uint8_t *metal_wall_damage_frames;
extern const uint16_t *flame_machine_capsule_sprites;
extern const uint16_t *flame_machine_hit_palettes;
extern const uint16_t *flame_machine_rod_sprites;
extern const uint8_t *flame_machine_back_wall_frames;
extern const uint16_t *flame_machine_arm_sprites;
extern const uint16_t *flame_machine_arm_part_sprites;
extern const uint8_t *flame_machine_arm_frames;
extern const uint16_t *flame_machine_cannon_hit_palettes;
extern const uint8_t *flame_machine_flame_frames;
extern const uint16_t *flame_machine_flame_sprites;
extern const uint16_t *flame_machine_flame_shadow_sprites;
extern const uint16_t *flame_machine_flame_directions;
extern const uint16_t *spiked_disc_sprites;
extern const uint16_t *treadmill_belt_sprites;
extern const uint32_t *treadmill_lift_forces;
extern const uint16_t *treadmill_roller_sprites;
extern const uint16_t *treadmill_roller_part_sprites;
extern const uint16_t *flame_jet_nozzle_sprites;
extern const uint16_t *flame_jet_flame_sprites;
extern const uint16_t *push_crate_break_sprites;
extern const uint32_t *push_crate_push_angles;
extern const uint16_t *ice_launcher_sprites;
extern const uint16_t *ice_launcher_frame_durations;
extern const uint16_t *ice_cube_speeds;
extern const uint8_t *ice_launcher_frames;
extern const uint8_t *wall_pad_frames;
extern const uint16_t *wall_pad_sprites;
extern const uint16_t *wall_pad_frame_durations;
extern const uint16_t *whirlwind_sprites;
extern const uint16_t *whirlwind_vanish_sprites;
extern const uint16_t *centipede_head_frames;
extern const uint16_t *sand_puff_frames;
extern const uint16_t *centipede_tail_frames;
extern const uint16_t *crawler_head_frames;
extern const uint16_t *crawler_tail_frames;
extern const uint16_t *crawler_segment_frames;
extern const uint16_t *eggman_booth_frames;
extern const uint8_t *eggman_booth_frame_durations;
extern const uint8_t *eggman_booth_steps;
extern const uint16_t *wall_piece_frames;
extern const uint16_t (*shaking_block_frames)[3];
extern const uint16_t *sand_rock_crumble_frames;
extern const uint16_t *snow_mound_burst_frames;
extern const uint16_t *rock_wall_break_frames;
extern const uint16_t *rock_wall_sparkle_frames;
extern const uint8_t *rock_wall_glint_steps;
extern const uint16_t *rock_wall_glint_frames;
extern const uint8_t *eggman_teleport_steps;
extern const uint16_t *eggman_teleport_frames;
extern const uint16_t *eggman_teleport_durations;
extern const uint16_t *sand_arch_spray_frames;
extern const uint16_t *fence_arc_flags;
extern const uint16_t *fence_arc_frames;
extern const uint16_t *mine_bubble_frames;
extern const uint16_t *mine_bubble_frames_middle;
extern const uint8_t *mine_sink_steps;
extern const uint16_t *mine_frames;
extern const uint16_t *underwater_explosion_frames;
extern const uint8_t *underwater_explosion_durations;
extern const uint8_t *mine_flash_steps;
extern const uint16_t *mine_flash_palettes;
extern const uint16_t *mine_splash_frames;
extern const uint16_t *mine_splash_spray_frames;
extern const uint8_t *eggman_talk_steps;
extern const uint16_t *eggman_press_durations;
extern const uint16_t *eggman_talk_frames;
extern const uint16_t *eggman_press_frames;
extern const uint16_t *eggman_run_frames;
extern const uint8_t *eggman_scene_texts;
extern const uint16_t *eggman_scene_text_durations;
extern const uint16_t *eggman_scene_sounds;
extern const uint8_t *button_box_steps;
extern const uint16_t *button_box_durations;
extern const uint16_t *button_box_frames;
extern const uint8_t *lid_trap_close_steps;
extern const uint16_t *lid_trap_lid_frames;
extern const uint16_t *turtle_swim_frames;
extern const uint8_t *turtle_head_steps;
extern const uint16_t *turtle_head_frames;
extern const uint16_t *turtle_swim_speeds;
extern const uint16_t *eel_head_frames;
extern const uint16_t *eel_head_retract_frames;
extern const uint16_t *eel_head_extend_frames;
extern const uint16_t *eel_part_frames;
extern const uint8_t *eel_part_steps;
extern const uint16_t *eel_inner_part_frames;
extern const uint16_t *breakable_panel_break_frames;
extern const uint8_t *breakable_panel_glow_steps;
extern const uint16_t *breakable_panel_glow_palettes;
extern const uint16_t *white_puff_frames;
extern const uint16_t *checker_pad_frames;
extern const uint16_t *static_triangle_frames;
extern const uint16_t *eel_den_collapse_frames;
extern const uint8_t *stage_block_map_widths;
extern const uint8_t *const *stage_block_maps;
extern const int16_t *const *stage_section_directions_x;
extern const int16_t *const *stage_section_directions_y;
extern const int16_t *const *stage_section_limits_x;
extern const int16_t *const *stage_section_limits_y;
extern const uint16_t *const *stage_section_ends;
extern const uint16_t *stage_scroll_ends;
extern const uint32_t *const *stage_initial_tile_sets;
extern const int16_t *stage_camera_origins_x;
extern const int16_t *stage_camera_origins_y;
extern const uint16_t *stage_view_offsets_x;
extern const uint16_t *stage_view_offsets_y;
extern const struct scroll_mode_step *const *stage_scroll_modes;
extern const uint16_t *const *stage_fast_scroll_ranges;
extern const uint8_t *const *stage_section_speeds;
extern const uint8_t *const *stage_section_follow_speeds;
extern const struct stage_tile_set *const *stage_tile_sets;
extern const struct scroll_skip_values *const *scroll_skip_value_lists;
extern const uint16_t *scroll_skip_last_points;
extern const struct palette_load_list *const *stage_palette_sets;
extern const uint8_t *stage_tile_bank_bits;
extern const uint8_t (*stage_layer_priorities)[4];
extern const uint8_t *stage_layer_disables;
extern const uint16_t *stage_rowscroll_settings;
extern const uint8_t *stage_far_layer_widths;
extern const uint8_t *const *stage_far_layer_block_maps;
extern const uint16_t *ending_road_frames;
extern const struct ring_row *const *stage_template_spawns;
extern const struct stage_object_template *stage_object_templates;
extern const struct handler_spawn_record *const *stage_spawns_by_handler;
extern const struct spiked_roller_kind *const *spiked_roller_kinds;
extern const uint8_t *spiked_roller_part_frames;
extern const uint16_t *catapult_launch_delays;
extern const uint16_t *spiked_roller_frames;
extern const uint8_t *spiked_roller_animation_speeds;
extern const struct spiked_roller_event *const *spiked_roller_events;
extern const uint16_t *roller_wall_fragment_count;
extern const uint8_t *spiked_roller_rumble_delays;
extern const struct fireball_emitter_list *const *fireball_emitter_lists;
extern const struct door_fragment *door_fragments;
extern const struct back_zone_record *object_steps;
extern const uint16_t *floor_sign_sprites;
extern const uint16_t *bubble_heights;
extern const uint16_t *pacer_end_positions;
extern const struct machine_fireball_list *machine_fireballs;
extern const uint16_t *fire_vent_blast_palettes;
extern const struct scenery_kind_record *const *scenery_sprite_kinds;
extern const struct eggman_speech_step *const *eggman_speech_scripts;
extern const uint16_t *ram_target_debris_count;
extern const struct group_leader_hold_record *const *group_leader_hold_records;
extern const uint8_t *burning_boulder_roll_rates;
extern const struct scene_carrier_record *const *scene_carrier_records;
extern const uint16_t *fire_trench_flame_heights;
extern const uint16_t *ember_emitter_end_positions;
extern const uint16_t *lava_steam_puff_count;
extern const struct icicle_dropper_record *const *icicle_dropper_records;
extern const struct ice_floor *ice_floors;
extern const uint16_t *sand_stream_frames;
extern const uint16_t *tornado_column_top_frames;
extern const struct tornado_start_record *const *tornado_records;
extern const struct fire_front_path_start *const *fire_front_paths;
extern const struct biting_head_path_start *const *biting_head_paths;
extern const uint16_t *biting_head_frames;
extern const uint16_t *biting_head_move_frames;
extern const uint16_t *biting_head_bite_steps;
extern const int8_t *biting_head_bounce;
extern const uint16_t *brick_wall_bricks;
extern const uint16_t *brick_wall_dust;
extern const struct rising_saw_path_start *const *rising_saw_paths;
extern const struct grate_step_debris_list *grate_step_debris;
extern const uint8_t *const *geyser_row_patterns;
extern const struct geyser_front_record *const *geyser_fronts;
extern const struct river_raft_spawner_record *const *river_raft_spawners;
extern const uint16_t *river_raft_fall_palettes;
extern const uint16_t *direction_to_player_offsets;
extern const uint16_t *explosion_frames;
extern const uint16_t *debris_frames;
extern const uint16_t *text_frames;
extern const uint16_t *ranking_letter_sprites;
extern const uint16_t *ranking_entry_x;
extern const uint8_t *ranking_entry_buttons;
extern const struct default_ranking_record *default_ranking;
extern const uint16_t *const *ranking_portrait_frames;
extern const uint16_t *ranking_portrait_palettes;
extern const uint16_t *ranking_name_sprites;
extern const uint16_t *ranking_stage_sprites;
extern const uint8_t *chooser_idle_steps;
extern const uint16_t *chooser_portrait_frames;
extern const uint16_t *chooser_portrait_palettes;
extern const uint16_t *chooser_x_by_player;
extern const uint8_t *chooser_button_bits;
extern const uint16_t *chooser_player_labels;
extern const uint16_t *character_name_sprites;
extern const uint16_t *join_chooser_portraits;
extern const uint16_t *join_chooser_palettes;
extern const uint16_t *player_select_title_palettes;
extern const struct wall_spawn *const *wall_spawns;
extern const struct group_spawn_record *const *object_group_spawns;
extern const struct group_spawn_record *const *bridge_spawns;
extern const struct bridge_plank_record *bridge_plank_records;
extern const struct rope_bridge_rope_offset *rope_bridge_rope_offsets;
extern const struct rope_bridge_rope_offset *wide_rope_bridge_rope_offsets;
extern const uint16_t *stage_00_rock_count;
extern const uint16_t *stage_00_geyser_column_sprites;
extern const uint16_t *falling_rock_count;
extern const uint16_t *event_1a_first_scroll_mode;
extern const uint16_t *event_1a_first_scroll_speed;
extern const uint16_t *escape_countdown_digits;
extern const uint8_t *stage_map_markers;
extern const struct map_trail *const *stage_map_trails;
extern const int8_t *map_eggman_gesture_frames;
extern const uint16_t *stage_map_icons;
extern const uint16_t *next_stage_map_icons;
extern const uint8_t *stage_map_sounds_1;
extern const uint8_t *stage_map_sounds_2;
extern const uint8_t *stage_map_sounds_3;
extern const uint8_t *title_sonic_rise_heights;
extern const uint16_t *title_ray_frames;
extern const uint16_t *title_mighty_frames;
extern const uint8_t *stage_ring_bonus_percents;
extern const uint8_t *stage_ring_counts;
extern const uint16_t *ring_tally_blink_palettes;
extern const uint16_t *percent_digit_sprites;
extern const uint8_t *ring_tally_character_sounds;
extern const uint16_t *ring_tally_backdrop_palettes;
extern const uint16_t *ring_tally_digits;
extern const struct ring_tally_portrait *const *ring_tally_portraits;
extern const uint16_t *angle_octants;
extern const struct video_registers_table *video_setting_defaults;
extern const uint32_t *attract_sound_mask;
extern const uint16_t *eeprom_defaults;
extern const uint16_t *const *ram_test_patterns;
extern const uint16_t *rom_checksums;
extern const uint16_t *rom_checksum_ic8;
extern const uint8_t *const *common_start_prompt_texts;
extern const uint8_t *const *start_prompt_texts;
extern const uint16_t *common_start_prompt_position;
extern const uint16_t *start_prompt_positions_3p;
extern const uint16_t *start_prompt_position_p2;
extern const uint16_t *start_prompt_position_p3;
extern const uint16_t *start_prompt_positions_2p;
extern const uint16_t *common_credit_position;
extern const uint16_t *credit_positions_3p;
extern const uint16_t *credit_position_p2;
extern const uint16_t *credit_position_p3;
extern const uint16_t *credit_positions_2p;
extern const struct type_spawn_record *const *stage_spawns_by_type;
extern const int16_t *sine_table;
extern const int16_t *cosine_table;
extern const int16_t *sine_of_300;
extern const int16_t *cosine_of_300;
extern const uint8_t *angle_ratios;
extern const uint32_t *fraction_slash_top_rows;
extern const uint32_t *fraction_slash_bottom_rows;
extern const struct floor_block_list *const *stage_floor_blocks;
extern const struct floor_outline_list *const *stage_floor_block_bounds;
extern const struct player_bounce_record *sonic_bounce_records;
extern const struct player_bounce_record *ray_bounce_records;
extern const struct player_bounce_record *mighty_bounce_records;
extern const struct frame_animation *const *sonic_stuck_struggle_animations;
extern const struct frame_animation *const *ray_stuck_struggle_animations;
extern const struct frame_animation *const *mighty_stuck_struggle_animations;
extern const uint16_t *ledge_recover_headings;
extern const int8_t (*screen_edge_scroll_carry_flags)[4];
extern const struct player_palette_list *const (*player_palette_lists)[3];
extern const uint8_t *floor_block_side_codes;
extern const uint16_t *heading_speed_factors;
extern const struct health_setting *max_health_by_setting;
extern const uint16_t *hud_stage_rings_positions;
extern const uint8_t *platform_run_facings;
extern const int8_t (*fall_sprite_priorities)[4];
extern const int16_t *hop_speeds_by_speed;
extern const uint16_t *hud_prompt_positions_3p;
extern const uint16_t *hud_prompt_positions_2p;
extern const uint16_t *hud_text_positions_3p;
extern const uint16_t *hud_text_positions_2p;
extern const uint8_t *player_state_stops_move;
extern const uint16_t *stage_player_entries;
extern const uint16_t *hud_continue_positions_3p;
extern const uint16_t *hud_continue_positions_2p;
extern const uint16_t *hud_game_over_positions_3p;
extern const uint16_t *hud_game_over_positions_2p;
extern const uint16_t *hud_ring_count_positions_3p;
extern const uint16_t *hud_ring_count_positions_2p;
extern const struct stage_goal *const *stage_goals;
extern const uint16_t *tumble_effect_y_offsets;
extern const int16_t *tumble_effect_depth_offsets;
extern const struct frame_animation *const *sonic_trap_struggle_animations;
extern const struct frame_animation *const *ray_trap_struggle_animations;
extern const struct frame_animation *const *mighty_trap_struggle_animations;
extern const struct stage_restart_list *const *stage_restart_points;
extern const struct player_path_step *const *player_paths;
extern const struct sound_command_bytes *sound_commands;
extern const uint16_t *bookkeeping_defaults;
extern const uint8_t *starting_health_by_vitality;
extern const struct text_cell_position *test_menu_cursor_positions;
extern const struct text_cell_position *game_assignments_cursor_positions;
extern const struct text_cell_position *coin_assignments_cursor_positions;
extern const struct text_cell_position *coin_manual_cursor_positions;
extern const struct text_cell_position *bookkeeping_cursor_positions;
extern const struct text_cell_position *backup_clear_cursor_positions;
extern const uint8_t *test_cursor_arrow;
extern const uint8_t *test_cursor_space;
extern const struct crt_test_line *crt_test_border_lines;
extern const uint8_t *const *cabinet_type_texts;
extern const uint16_t *vitality_setting_numbers;
extern const uint8_t *const *credits_to_start_texts;
extern const uint8_t *const *coins_per_credit_texts;
extern const uint8_t *const *bonus_adder_texts;
extern const uint8_t *const *coin_setting_texts;
extern const uint8_t *const *coin_setting_texts_individual;
extern const uint8_t *individual_coin_setting_numbers;
extern const struct text_cell_position *chute_1_credit_cell_positions;
extern const struct text_cell_position *chute_2_credit_cell_positions;
extern const uint8_t *input_test_bits_3p;
extern const uint8_t *input_test_bits_2p;
extern const uint8_t *input_test_bits_no_start_3p;
extern const uint8_t *input_test_bits_no_start_2p;
extern const uint8_t *const *input_test_on_texts_3p;
extern const uint8_t *const *input_test_on_texts_2p;
extern const uint8_t *const *input_test_on_texts_no_start_3p;
extern const uint8_t *const *input_test_on_texts_no_start_2p;
extern const uint8_t *const *input_test_off_texts_3p;
extern const uint8_t *const *input_test_off_texts_2p;
extern const uint8_t *const *input_test_off_texts_no_start_3p;
extern const uint8_t *const *input_test_off_texts_no_start_2p;
extern const int16_t *input_test_cursor_top_limits;
extern const int16_t *input_test_cursor_bottom_limits;
extern const uint8_t *const *memory_test_good_texts;
extern const uint8_t *const *memory_test_bad_texts;
extern const uint8_t *const *small_large_texts;

/* more of them */
extern const struct palette_row *ground_layer_picture_palette;
extern const uint8_t *title_copyright_text;
extern const struct map_marker_blink *map_marker_blink_sprites;
extern const uint16_t *geyser_row_delays;
extern const uint8_t *wall_editor_far_label;
extern const uint8_t *wall_editor_near_label;
extern const struct palette_row *title_sky_cycle_palettes;
extern const struct palette_row *stage_04_cycle_palettes;
extern const struct palette_row *stage_09_cycle_palettes;
extern const struct palette_row *stage_06_cycle_palettes_0;
extern const struct palette_row *stage_06_cycle_palettes_1;
extern const struct palette_row *stage_0a_cycle_palettes_1;
extern const struct palette_row *stage_0a_cycle_palettes_0;
extern const struct palette_row *stage_0c_cycle_palettes;
extern const struct palette_row *stage_0d_0e_cycle_palettes;
extern const struct palette_row *stage_0f_cycle_palettes_0;
extern const struct palette_row *stage_0f_cycle_palettes_1;
extern const struct palette_row *stage_10_cycle_palettes_0;
extern const struct palette_row *stage_10_cycle_palettes_1;
extern const struct palette_row *ending_eggman_cycle_palettes;
extern const struct object_type_record *object_types;
extern const uint8_t *bookkeeping_chute_3_erase_text;
extern const uint8_t *bookkeeping_text;
extern const uint8_t *chute_1_coin_text;
extern const uint8_t *chute_1_coins_text;
extern const uint8_t *chute_2_coin_text;
extern const uint8_t *chute_2_coins_text;
extern const uint8_t *coin_assignments_common_text;
extern const uint8_t *coin_assignments_text;
extern const uint8_t *coin_chute_2_label_erase_text;
extern const uint8_t *coin_chute_labels_text;
extern const uint8_t *coin_chute_type_common_text;
extern const uint8_t *coin_chute_type_individual_text;
extern const uint8_t *coin_credit_rows_erase_text;
extern const uint8_t *coin_manual_page_common_text;
extern const uint8_t *coin_manual_page_text;
extern const uint8_t *coin_setting_erase_text;
extern const uint8_t *coin_setting_number_erase_text;
extern const uint8_t *coin_setting_number_manual_text;
extern const uint8_t *coin_setting_text_1;
extern const uint8_t *coin_setting_text_1_individual;
extern const uint8_t *coin_setting_text_manual;
extern const uint8_t *coin_setting_text_manual_individual;
extern const uint8_t *credits_label_text;
extern const uint8_t *fraction_digit_font;
extern const uint8_t *free_play_text;
extern const uint8_t *two_credits_one_play_text;
extern const struct sprite_frame_record *sprite_frame_records;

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
#include "state_objects.h"
struct object_type_record
{
	uint32_t part_count;
	handler_function handler;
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

struct object_start
{
	handler_function handler;
};

struct handler_spawn_record
{
	uint16_t position;
	uint16_t x;
	uint16_t y;
	uint16_t handler_arg;
	handler_function handler;
};

struct object_start_list
{
	uint16_t count;
	const struct object_start *starts;
};

struct machine_fireball_spawn
{
	int16_t x;
	int16_t y;
	int16_t target_x;
	int16_t target_y;
	int16_t z;
	handler_function next_handler;
};

struct machine_fireball_list
{
	uint16_t count;
	const struct machine_fireball_spawn *spawns;
};

struct ring_row
{
	uint16_t position;
	uint16_t ring_template;    /* its number in stage_object_templates */
	int16_t ring_count;
	uint16_t x;
	uint16_t y;
	int8_t dx;
	int8_t dy;
};

/* An object's sprite: a frame and its palette or, for flags of a sprite of several parts, its part list */
struct record_sprite
{
	uint16_t flags;
	uint16_t frame;
	uint16_t palette;
	const struct sprite_part_list *part_list;
};

struct stage_object_record
{
	struct record_sprite sprite;
	handler_function handler;
	const struct frame_animation *animation;
	uint16_t hitbox_size_x;
	uint16_t hitbox_size_y;
	int8_t sprite_offset_x;
	int8_t sprite_offset_y;
	int16_t depth_offset;
};

struct bridge_plank_record
{
	struct record_sprite sprite;
	handler_function handler;
	const struct frame_animation *animation;
	const struct frame_animation *odd_member_animation;
	uint16_t hitbox_size_x;
	uint16_t hitbox_size_y;
	int16_t depth_offset;
};

/* A row of a group's members, or of a bridge's planks */
struct group_row_spawn
{
	uint8_t leader;
	uint8_t takes_slot;
	uint32_t floor_block;
	uint16_t member_count;
	uint16_t step_x;
	uint16_t step_y;
	uint16_t direction;
	uint16_t member_x;
	uint16_t member_y;
	const struct stage_object_record *member;    /* a group's */
	uint16_t plank;                              /* a bridge's: a number in bridge_plank_records */
};

struct leader_spawn
{
	uint8_t leader;
	int16_t x;
	int16_t y;
	int16_t z;
	uint16_t direction;
	const struct chase_step_at_scroll *path;
	const struct group_slot_trigger_record *triggers;    /* GROUP_SPAWN_SLOT_TRIGGER's, in place of a path */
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

enum group_spawn_kind
{
	GROUP_SPAWN_ROW = 0,
	GROUP_SPAWN_LEADER = 1,
	GROUP_SPAWN_ROW_STEPPED = 2,
	GROUP_SPAWN_SLOT_TRIGGER = 3,
	GROUP_SPAWN_ICE_LEADER = 4,
	GROUP_SPAWN_SAND_LEADER = 5,
	GROUP_SPAWN_ROW_SILENT = 6,
	GROUP_SPAWN_WATERFALL = 7,
	GROUP_SPAWN_LEADER_TOO = 8
};

/* bridge_spawns' (any other: a group leader) */
enum bridge_spawn_kind
{
	BRIDGE_SPAWN_FREE_BRIDGE = 0,
	BRIDGE_SPAWN_BRIDGE_0 = 2,
	BRIDGE_SPAWN_BRIDGE_1 = 3
};

struct group_spawn_record
{
	uint16_t position;
	uint8_t kind;    /* enum group_spawn_kind or bridge_spawn_kind: which of these it is */
	union
	{
		struct group_row_spawn row;
		struct leader_spawn leader;
		struct ice_leader_spawn ice_leader;
	};
};

struct sprite_buffer_swap
{
	uint16_t back_buffer_offset;
	uint16_t list_jump;
};


struct climb_wall
{
	uint16_t axis;             /* 0: the wall goes along y */
	int16_t x_per_rise;
	int16_t height;
	int16_t top_z;
	uint16_t along_min;
	uint16_t along_length;
	uint16_t rise;
};

struct floor_push
{
	int16_t x;
	int16_t y;
};

struct slippery_floor
{
	struct floor_push push;
	uint16_t ride;    /* 1: it carries the player */
};

struct floor_block_type
{
	uint16_t floor_type;
	uint16_t floor_attribute;    /* a climb wall, a pushing, slippery or liquid floor: its number in their table */
};

/* the corners of a floor block on the map, by the side each is furthest to */
enum
{
	OUTLINE_LEFT,
	OUTLINE_RIGHT,
	OUTLINE_TOP,
	OUTLINE_BOTTOM,
};

struct floor_outline_corner
{
	int16_t x;
	int16_t y;
};

struct floor_outline
{
	struct floor_outline_corner corners[4];    /* OUTLINE_LEFT and on */
};

struct floor_outline_list
{
	uint16_t count;
	const struct floor_outline *outlines;
};

struct stage_event
{
	uint16_t position;
	uint8_t next_game_mode;
};

struct stage_link_point
{
	uint16_t from_block;
	uint16_t to_block;
};


struct layer_blend_record
{
	uint8_t blend_mask;
	uint8_t layer_bit;
	uint16_t layer;    /* from the text plane's */
	uint16_t blend_factor;
};

struct layer_blend_list
{
	uint8_t count;
	const struct layer_blend_record *records;
};

struct stage_palette
{
	const uint16_t *colours;
	uint32_t colour_count;
};

struct layer_script_list_entry
{
	const uint8_t *script;
};

struct stage_tile_set
{
	const struct layer_script_list_entry *scripts;    /* up to one with none */
};

struct stage_name_banner
{
	uint16_t screen_x;
	uint16_t screen_y;
	const struct frame_animation *animation;
};

struct scroll_mode_step
{
	uint16_t mode;
	uint16_t duration;
};

struct scroll_skip_values
{
	const uint16_t *values;    /* a value for each section of the stage */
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
	const struct frame_animation *animation;
};

struct event_1a_scroll_step
{
	uint16_t position;
	uint16_t mode;
	uint16_t speed;
};

struct stage_03_floor_block_kind
{
	const struct stage_03_floor_block_shape *shape;
	uint16_t fall_flag;
};

struct stage_03_floor_block_shape
{
	int8_t sprite_offset_x;
	int8_t sprite_offset_y;
	uint16_t depth_offset;
	const struct frame_animation *animation;
};


struct rock_debris_piece
{
	uint16_t sprite_flags;
	uint16_t offset_x;
	uint16_t offset_y;
	uint16_t speed_x;
	uint16_t speed_y;
	const struct frame_animation *animation;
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

struct spiked_roller_layout
{
	int8_t step_x;
	int8_t step_y;
	struct spiked_roller_part part;    /* every part's */
};

struct spiked_roller_kind
{
	uint8_t part_count;
	const struct spiked_roller_layout *layout;
	uint16_t first_state;
	uint16_t back_zone;
	const struct spiked_roller_chase_step *path;
};

struct spiked_roller_chase_step
{
	uint16_t position;
	int16_t screen_threshold;
	int16_t catch_up_factor;
	int16_t base_speed;
	uint16_t wait;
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
};

struct door_fragment
{
	const struct frame_animation *animation;
};

struct fireball_emitter_list
{
	int16_t x;
	int16_t y;
	int16_t floor_z;
	const struct fireball_shot *shots;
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
	const struct frame_animation *animation;
};

struct machine_fire_script_step
{
	int16_t height;
	int16_t screen_threshold;
	int16_t catch_up_factor;
	int16_t base_speed;
	uint16_t wait;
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
	const struct icicle_dropper_step *path;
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
	const struct frame_animation *streak_animation;
	const struct frame_animation *puff_animation;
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

struct ice_floor
{
	uint32_t floor_block;
};

struct river_raft_spawner_record
{
	int16_t x;
	int16_t y;
	int16_t floor_z;
	uint16_t end_position;
	const struct river_raft_entry *rafts;
};

struct geyser_front_record
{
	int16_t start_z;
	int16_t top_height;
	const struct listed_geyser *geysers;
	const struct chase_step_with_limit *path;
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
	const struct geyser_line_step *path;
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

struct propeller_machine_animation
{
	int16_t last_frame;
	struct propeller_machine_animation_step steps[];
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

/* a speech script step's command */
enum
{
	SPEECH_END = 0,
	SPEECH_BOOTH = 1,
	SPEECH_MESSAGE = 2,
	SPEECH_SOUND = 3,
	SPEECH_END_TOO = 4,
	SPEECH_WAIT = 7
};

struct eggman_speech_step
{
	int16_t delay;
	uint16_t command;
	uint16_t arguments[4];    /* as many as the command takes */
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
	struct record_sprite sprite;
	int16_t depth_offset;
	handler_function handler;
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
	const struct tornado_hazard *hazards;
	const uint16_t *whirlwinds;
	const struct tornado_path_step *path;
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
	uint8_t letters_end;
};

struct wall_kind
{
	int8_t hitbox_offset_x;
	int8_t hitbox_offset_y;
	int8_t sprite_offset_x;
	int8_t sprite_offset_y;
	uint8_t direction;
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
	const struct sprite_palette_cycle *palette_list;
};

struct ram_target_damage_step
{
	int8_t hits;
	const struct frame_animation *animation;
};

struct falling_rock
{
	uint16_t x;
	uint16_t y;
	uint16_t z;
	int16_t speed_x;
	int16_t speed_y;
	const struct frame_animation *animation;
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

struct floor_block_list
{
	uint16_t count;
	const struct floor_block *blocks;
};

struct bridge_load
{
	uint8_t count;
	uint8_t entries[0x4F];    /* the planks of its loads */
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
	const struct frame_animation *animation;
	handler_function handler;
	int8_t sprite_offset_x;
	int8_t sprite_offset_y;
	uint16_t hitbox_height;
};

struct frame_animation
{
	int16_t last_frame;
	uint16_t frames[];
};

struct part_list_step
{
	const struct sprite_part_list *list;
};

struct part_list_animation
{
	int16_t last_frame;
	const struct part_list_step *steps;    /* a list of parts each */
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
	const struct sprite_palette_cycle *palette_list;
	handler_function handler;
};

struct back_zone_record
{
	uint16_t limit;
	handler_function handler;
};

struct metal_wall_part_offset
{
	int8_t dx;
	int8_t dy;
};

struct metal_wall_parts
{
	const uint16_t *sprites[3];
	const struct metal_wall_part_offset *offsets[3];    /* eight frames', then the eight of the wall flipped */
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
	handler_function handler;
	const struct frame_animation *animation;
	int8_t sprite_offset_x;
	int8_t sprite_offset_y;
	uint8_t launch_kind;
	uint16_t base_hitbox_size_x;
	uint16_t base_hitbox_size_y;
	int8_t base_hitbox_offset_x;
	int8_t base_hitbox_offset_y;
	handler_function base_handler;
	const struct frame_animation *base_animation;
};

struct fireball_shot
{
	uint16_t position;
	int16_t x;
	int16_t dy;
	int16_t speed_y;
	int16_t speed_z;
	const struct fireball_type *type;    /* none ends the list */
};

struct tornado_hazard
{
	uint16_t position;
	int16_t coordinate;
};

struct attract_demo
{
	uint16_t stage_number;
	uint16_t start_section;
	const int8_t *inputs;    /* 7 a frame: the buttons, then the trackballs' movements */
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
	const struct frame_animation *animation;
};

struct grate_step_debris_list
{
	int16_t count;
	const struct grate_debris_piece *pieces;
};

struct health_setting
{
	int16_t max_health;
	int16_t unused;    /* 0 in all */
};

struct opening_scene_position
{
	int16_t screen_x;
	int16_t projected_y;
	uint16_t zoom;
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

struct attack_jump_animation
{
	struct flagged_step first;    /* shown once, before the others */
	const struct frame_animation *rest;
};

struct player_palette_list
{
	uint16_t last_index;
	uint16_t normal_palette;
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

struct floor_type_player_state
{
	uint8_t state;
};

struct teeter_record
{
	uint16_t first_frame;
	const struct frame_animation *teeter;
	const struct frame_animation *fall;
};

struct teeter_sides
{
	const struct teeter_record *sides[2];    /* facing the edge, and away from it */
};


struct shocked_palette_row
{
	uint16_t palettes[0x8];
};

struct edge_hang_animations
{
	const struct frame_animation *hang;
	const struct frame_animation *climb_back;
	const struct frame_animation *slip_effect;
	uint16_t hold_frame;
	uint16_t let_go_frame;
	uint16_t slip_piece_frame;                  /* Mighty's */
	const struct frame_animation *slip_pieces;    /* Ray's */
};

struct player_bounce_record
{
	uint16_t direction;
	uint16_t sprite_flags;
	const struct frame_animation *animation;
};

struct knocked_out_entry
{
	uint16_t sprite_flags;
	const struct frame_animation *animation;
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

struct stage_restart_list
{
	struct stage_start_point start;    /* where a game starts the stage */
	const struct restart_point *points;
};

struct stage_goal
{
	uint16_t position;
	uint16_t direction;
	uint16_t line;
	uint8_t exit_path;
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

struct slope_speed_pair
{
	uint16_t speed_factor;
	uint16_t direction;
};

struct floor_slope
{
	uint16_t flags;
	int32_t factor;                                 /* how much it rises a unit */
	const struct slope_speed_pair *directions;    /* a pair for each of the 16 directions */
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

struct map_trail
{
	uint16_t segment_frames;
	const struct screen_point *points;    /* up to a negative x */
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
	uint8_t initials_end;
};

struct ranking_row_number
{
	uint8_t tens_code;
	uint8_t units_code;
};


struct ring_tally_result_faces
{
	uint16_t no_bonus_frame;
	uint16_t bonus_frame;
};

struct ring_tally_portrait
{
	uint16_t sprite_palette;
	uint16_t sprite_frame;
	struct ring_tally_result_faces result;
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

/* What drawing on the bitmap keeps, one use at a time: video/shapes.c, and video/bitmap.c while it unpacks a picture */
union bitmap_work
{
	uint8_t recent_literals[16];             /* unpack_lz_bytes: the last ones, in a ring */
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
	const uint8_t *string;
};


/* How load_palette_list copies an entry's source */
enum palette_copy_mode
{
	PALETTE_WITH_PEN_0      = 0,
	PALETTE_BLOCK           = 2,
	PALETTE_REPEAT          = 4,
	PALETTE_WITH_PEN_0_AS_6 = 6    /* no list has it */
};

struct palette_list_entry
{
	const uint16_t *source;       /* the colours; PALETTE_REPEAT: how many times each palette goes */
	uint32_t count;               /* of them */
	uint16_t palette_offset;
	uint16_t copy_mode;
	const uint16_t *palettes;    /* PALETTE_REPEAT */
};

struct palette_load_list
{
	uint16_t count;
	const struct palette_list_entry *entries;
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
	const struct chase_step_with_limit *path;
};

struct biting_head_path_start
{
	int16_t x;
	int16_t y;
	const struct biting_head_path_entry *path;
};

struct rising_saw_path_start
{
	int16_t x;
	int16_t y;
	int16_t z;
	const struct chase_step_with_limit *path;
};

struct brick_wall_brick
{
	uint16_t sprite_flags;
	uint16_t offset_x;
	uint16_t offset_y;
	uint16_t speed_x;
	uint16_t speed_y;
	const struct brick_look *look;
};

struct brick_look
{
	uint16_t palette;
	const struct frame_animation *animation;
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
};

struct burning_boulder_record
{
	int16_t x;
	int16_t start_delay;
	const struct chase_step_with_limit *path;    /* none: the boulder that follows */
};

struct burning_boulder_flame_offset
{
	int16_t dx;
	int16_t dy;
	const struct frame_animation *animation;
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



/* the program ROM's tables of records, by name: name[i].field */
extern const struct spike_panel_screen_offset *spike_panel_head_offsets;
extern const struct spike_panel_part_offset *spike_panel_part_1_offsets;
extern const struct spike_panel_screen_offset *spike_panel_part_2_offsets;
extern const struct flame_machine_offset *flame_machine_back_wall_offsets;
extern const struct flame_machine_arm_sway *flame_machine_arm_sway_offsets;
extern const struct flame_machine_offset *flame_machine_flame_offsets;
extern const struct spiked_disc_hold_offset *spiked_disc_hold_offsets;
extern const struct hitbox_size_pair *ice_launcher_hitbox_sizes;
extern const struct hitbox_offset_pair *ice_launcher_hitbox_offsets;
extern const struct crawler_walk_row *crawler_walk_steps;
extern const struct hitbox_size_and_offset *crawler_collision_boxes;
extern const struct crawler_piece_offset *crawler_segment_offsets;
extern const struct crawler_piece_offset *crawler_tail_offsets;
extern const struct crawler_piece_offset *crawler_head_offsets;
extern const struct hitbox_size_and_offset *wall_piece_boxes;
extern const struct hitbox_size_and_offset *shaking_block_boxes;
extern const struct fence_offset *fence_post_offsets;
extern const struct fence_post_box *fence_post_boxes;
extern const struct fence_post_box_offset *fence_post_box_offsets;
extern const struct fence_offset *fence_arc_offsets;
extern const struct stage_03_floor_block_kind *stage_03_floor_block_kinds;
extern const struct rock_debris_piece *roller_wall_fragments;
extern const struct door_roller_spawn *door_roller_layout;
extern const struct screen_sign_kind *screen_sign_kinds;
extern const struct rock_debris_piece *ram_target_debris;
extern const struct sink_swirl_effect *sink_swirl_effects;
extern const struct stone_block_position *stone_block_positions;
extern const struct geyser_line_start *geyser_line_starts;
extern const struct object_start_place *scene_anchor_positions;
extern const uint8_t *character_taken_bits;
extern const struct chooser_voice_row *chooser_voice_sounds;
extern const struct sprite_buffer_swap *sprite_buffer_swaps;
extern const struct line_direction_step *line_direction_steps;
extern const struct stage_palette *stage_palettes;
extern const struct floor_slope *floor_slopes;
extern const struct floor_block_type *floor_types;
extern const struct opening_scene_position (*opening_scene_player_positions)[3];
extern const struct climb_wall *climb_walls;
extern const struct floor_push *pushing_floors;
extern const struct slippery_floor *slippery_floors;
extern const struct floor_push *liquid_floors;
extern const struct teeter_sides *teetering_animations;
extern const struct floor_type_player_state *floor_type_player_states;
extern const struct screen_edge_push *screen_edge_push_directions;
extern const struct screen_point *hud_gauge_positions_3p;
extern const struct screen_point *hud_gauge_positions_2p;
extern const struct screen_point *hud_portrait_positions_3p;
extern const struct screen_point *hud_portrait_positions_2p;
extern const struct hud_portrait_sprite *hud_portrait_sprites;
extern const struct shocked_palette_row *shocked_palettes;
extern const struct screen_point *shrink_away_positions;
extern const struct edge_voice_scroll_range *edge_voice_scroll_ranges;
extern const struct coin_setting_value *coin_setting_values;

#include "state_game.h"
extern struct game *game;

#endif
