/*
 *    Name:        state_objects.h
 *    Description: the game's state: the objects and the players
 */
/* two members that are the halves of a wider one, the low half first */
#if HOST_BIG_ENDIAN
#define LOW_HIGH(low, high) high; low;
#else
#define LOW_HIGH(low, high) low; high;
#endif
#define WHOLE_AND_HALVES(whole, low, high) union { whole; struct { LOW_HIGH(low, high) }; }

struct object
{
	struct object *draw_next;
	uint16_t sprite_flags;
	union
	{
		const struct sprite_part_list *part_list;
		const uint16_t *whirlwinds;    /* a tornado's: up to the end of the list */
	};
	uint16_t sprite_frame;
	uint16_t sprite_palette;
	int16_t sprite_scale;
	uint16_t sprite_layer;
	int16_t screen_y;
	int16_t screen_x;
	uint16_t hitbox_size_x;
	uint8_t shadow_blink;
	WHOLE_AND_HALVES(uint16_t hitbox_size_y, int8_t hitbox_centre_x, int8_t hitbox_centre_y);
	int16_t anchor_x;
	struct object *zone_partner;
	int16_t anchor_y;
	int16_t sprite_height;
	int16_t sprite_width;
	handler_function handler;    /* what it runs each frame */
	struct object *previous;
	struct object *next;
	/* a sprite's part has no direction: it counts its frames here, and starts by what the last one there left */
	union
	{
		uint32_t arc_angle;
		struct
		{
			LOW_HIGH(
			union
			{
				uint16_t direction;
				uint16_t piece_step_timer;
				struct
				{
					LOW_HIGH(
					union
					{
						uint8_t direction_low;
						uint8_t spark_frame;
						uint8_t hud_health_shown;
					},
					union
					{
						uint8_t arc_angle_low_high;
						int8_t hud_sparkle_state;
						uint8_t animate_hud_frame;
						int8_t spark_toggle;
					})
				};
			},
				uint16_t arc_angle_high)
		};
	};
	struct object *parent;
	struct object *child;
	WHOLE_AND_HALVES(int16_t projected_x, uint8_t letter_fraction, int8_t letter_code);
	/* neither has a sprite's part a place on the map */
	union
	{
		int32_t projected_y;
		struct
		{
			LOW_HIGH(
			union
			{
				int16_t projected_y_fraction;
				struct
				{
					LOW_HIGH(int8_t hud_anim_repeats, union { int8_t piece_frame; int8_t hud_covered; })
				};
			},
			union
			{
				int16_t projected_y_int;
				struct { LOW_HIGH(uint8_t piece_value, uint8_t piece_value_unused) };
			})
		};
	};
	uint8_t flags_low_byte;
	WHOLE_AND_HALVES(uint32_t flags, int16_t flags_low, uint16_t flags_high);
	uint8_t step;
	WHOLE_AND_HALVES(int16_t timer, uint8_t timer_low, uint8_t timer_high);
	WHOLE_AND_HALVES(int32_t bridge_plank_height, uint16_t bridge_plank_height_low, int16_t bridge_plank_height_int);
	uint16_t slip_piece_wait;
	WHOLE_AND_HALVES(int32_t speed_x, uint16_t speed_x_low, int16_t speed_x_int);
	WHOLE_AND_HALVES(int32_t speed_y, uint16_t speed_y_fraction, int16_t speed_y_int);
	WHOLE_AND_HALVES(int32_t speed_z, int16_t speed_z_fraction, int16_t speed_z_int);
	WHOLE_AND_HALVES(int32_t z, uint16_t z_fraction, int16_t z_int);
	int8_t animation_speed;
	int8_t animation_timer;
	uint8_t animation_frame;
	uint8_t kind;
	/* its animation, or what some have in its place */
	union
	{
		const struct frame_animation *animation;
		const struct part_list_animation *part_animation;
		const struct propeller_machine_animation *propeller_animation;
		const struct tornado_hazard *next_hazard;
	};
	WHOLE_AND_HALVES(int32_t x, uint16_t x_fraction, int16_t x_int);
	WHOLE_AND_HALVES(int32_t y, uint16_t y_fraction, int16_t y_int);
	WHOLE_AND_HALVES(int32_t floor_z, uint16_t floor_z_fraction, int16_t floor_z_int);
	int32_t bridge_plank_sag_height;
	WHOLE_AND_HALVES(int32_t previous_floor_z, uint16_t previous_floor_z_low, int16_t previous_floor_z_int);
	int16_t geyser_row_z;
	WHOLE_AND_HALVES(int32_t floor_block, int16_t floor_block_low, int16_t floor_block_high);
	int32_t previous_floor_block;
	union
	{
		uint16_t cycle_count;
		int16_t ending_cycle_count;
	};
	int8_t sprite_offset_x;
	int8_t sprite_offset_y;
	uint16_t hitbox_height;
	uint8_t tally_gets_bonus;
	struct object *hit_list_next;
	struct object *touched_by;
	int16_t touch_distance;
	/* a member of a group has no speed of its own, and what reads the one it never set finds the other */
	union
	{
		int32_t speed;
		struct
		{
			LOW_HIGH(
			union
			{
				int16_t speed_fraction;
				struct
				{
					LOW_HIGH(uint8_t member_state, uint8_t member_number)
				};
			},
				int16_t speed_int)
		};
	};
	union
	{
		uint8_t fireball_lane_timer_0;
		int8_t machine_fire_sound_timer;
	};
	struct object *platform_list_next;
	union
	{
		uint8_t fireball_lane_timer_1;
		uint8_t machine_fire_off_screen;
	};
	uint8_t fireball_lane_timer_2;
	struct object *platform;
	uint8_t floor_slope;
	uint8_t floor_type;
	struct object *wall;
	uint16_t floor_attribute;
	int8_t hitbox_offset_x;
	int8_t hitbox_offset_y;
	int8_t health;
	uint16_t draw_depth;
	union
	{
		uint16_t spawn_arg_1;
		uint16_t turtle_ring_timer;
		uint16_t wave_amplitude;
		struct
		{
			LOW_HIGH(
			union
			{
				uint8_t spawn_arg_1_low;
				uint8_t extra_posts;
				uint8_t crawler_variant;
				uint8_t handle_count;
				uint8_t rock_takes_slot;
				uint8_t push_quadrant;
				uint8_t arch_row_direction;
				uint8_t icicle_landed;
				uint8_t crawler_head_variant;
				uint8_t eel_anchor_facing;
				uint8_t cube_speed_index;
				uint8_t last_health;
				uint8_t sand_ring_count;
				uint8_t snow_mound_ring_count;
				uint8_t eel_init_facing;
				uint8_t column_takes_slot;
			},
			union
			{
				uint8_t on_platform;
				uint8_t drops_players;
				uint8_t post_distance;
				int8_t ball_count;
				uint8_t start_step;
				uint8_t eel_anchor_den_number;
				uint8_t step_duration_index;
				uint8_t random_scatter;
				uint8_t segment_count;
			})
		};
	};
	union
	{
		int32_t row_projected_x;
		struct
		{
			LOW_HIGH(
			union
			{
				uint16_t spawn_arg_2;
				uint16_t turtle_rings_dropped;
				uint16_t end_position;
				int16_t push_crate_ring_count;
				struct
				{
					LOW_HIGH(
					union
					{
						uint8_t spawn_arg_2_low;
						uint8_t phase_step;
						uint8_t fence_row_direction;
						int8_t eel_anchor_piece_count;
						uint8_t eel_head_facing;
						uint8_t flipped;
						uint8_t eel_init_piece_count;
					},
					union
					{
						uint8_t spawn_arg_2_high;
						uint8_t bridge;
						uint8_t curl_scale;
						uint8_t arc_phase;
						uint8_t eel_head_den_number;
						uint8_t wall_ring_count;
						uint8_t wave_step;
						uint8_t eel_segment_den_number;
					})
				};
			},
				uint16_t row_projected_x_high)
		};
	};
	uint8_t player;
	/* what follows is one kind's, and stays all the same for the next object there, which may go by it: a bubble by the
	   palette, a boulder's flames by the other two */
	bool launched_ice;    /* the last object made here was an ice cube off its launcher: a burning boulder starts sooner */
	struct
	{
		uint16_t group_slot;
		uint8_t silent_row;
		int8_t takes_slot;
		uint8_t last_mark;
		int16_t depth_offset;
		uint16_t normal_palette;
		struct object *previous_member;
	} group_member;
	struct
	{
		uint8_t state;
		uint8_t off_screen;
		int16_t flight_timer;
		int16_t target_x;
		int16_t target_y;
		handler_function next_handler;    /* what it is once it has landed */
	} fireball;
	struct
	{
		const struct sprite_palette_cycle *palette_list;
		uint8_t palette_index;
		uint8_t palette_delay;
		uint8_t palette_timer;
	} cycle_sprite_palette;

	/* what several kinds of objects have */
	struct
	{
		WHOLE_AND_HALVES(int32_t projected_x_carry, uint16_t growth_rate_high, int16_t projected_x_carry_int);
	} move_object_projected;
	struct
	{
		int16_t screen_threshold;
		uint16_t catch_up_factor;
		int16_t base_speed;
		int16_t saved_threshold;
		int16_t saved_base_speed;
		uint8_t holding_back;
		uint8_t hold_timer;
		int16_t wait_timer;
		uint16_t hold_start_position;
	} chaser;
	struct
	{
		WHOLE_AND_HALVES(int16_t frame_index_word, int8_t frame_index, int8_t last_frame);
		uint16_t frame_toggle;
	} explosion;

	/* what each kind of object has of its own */
	union
	{
		struct sprite_part_list parts;    /* one taken only to hold another's parts, or its own */
		struct
		{
			struct object *pieces[11];
		} title_pieces;
		struct
		{
			uint8_t anim_delay;
			int8_t anim_timer;
			union
			{
				const struct hud_step_list *anim;
				const struct frame_animation *frames;
			};
		} animate_hud;
		struct
		{
			uint8_t bite_step;
			int8_t bite_timer;
			uint8_t bob_counter;
			int8_t bounce_index;
			const struct biting_head_path_entry *path;
		} biting_head_view;
		struct
		{
			uint16_t draw_depth;
		} board_prop;
		struct
		{
			int16_t wait_timer;
		} boulder;
		struct
		{
			int8_t frame_index;
			uint16_t frame_timer;
		} breakable_panel;
		struct
		{
			uint16_t glow_timer;
			int8_t glow_step;
		} breakable_panel_outline;
		struct
		{
			int16_t wait_timer;
		} brick_dust;
		struct
		{
			union
			{
				uint16_t pop_base_x;
				int16_t lava_column_base_x;
			};
			union
			{
				uint16_t pop_base_y;
				int16_t lava_column_base_y;
			};
			uint16_t draw_depth;
			uint16_t variant;
			uint16_t side;
			int8_t standing;
			int16_t depth_offset;
		} bubble;
		struct
		{
			int8_t frame_index;
			uint16_t frame_timer;
		} bubble_column;
		struct
		{
			WHOLE_AND_HALVES(int32_t fixed_projected_x, uint16_t projected_x_fraction, int16_t projected_x_whole);
		} build_saw_shaft_base;
		struct
		{
			const struct chase_step_with_limit *path;
			uint8_t state;
			uint8_t rumble_timer;
			int16_t start_delay;
			uint16_t draw_depth;
			uint16_t depth_offset;
			int16_t slow_timer;
		} burning_boulder;
		struct
		{
			struct object *boulder;
			uint8_t number;
			int16_t offset_x;
			int16_t offset_y;
			int16_t pause_timer;
		} burning_boulder_flame;
		struct
		{
			uint8_t step;
			uint16_t step_timer;
		} button_box;
		struct
		{
			uint8_t lifted;
			uint16_t angle;
			uint16_t spiral_speed;
		} cactus;
		struct
		{
			uint8_t state;
			uint16_t launch_position;
			uint8_t launch_kind;
			uint8_t rides_platform;
		} catapult;
		struct
		{
			int8_t path_write_index;
			uint16_t wobble_angle;
			int16_t path_index;
			uint16_t hop_timer;
			struct object *segment_ahead;
		} centipede;
		struct
		{
			struct player *player_block;
			uint8_t name_changed;
			int8_t turn_direction;
			uint8_t player_number;
			uint8_t idle_step;
			uint8_t character;
			int16_t step_timer;
			uint16_t turn_timer;
			uint16_t right_count;
			uint16_t left_count;
		} character_chooser;
		struct
		{
			uint8_t character;
		} character_portrait;
		struct
		{
			uint8_t shown_seconds;
		} character_select_countdown;
		struct
		{
			uint16_t end_position;
		} chaser_back_zone;
		struct
		{
			WHOLE_AND_HALVES(uint16_t frame_index_word, int8_t frame_index, uint8_t frame_index_word_high);
			uint16_t frame_timer;
		} checker_pad;
		struct
		{
			struct object *copy_object;
		} clipped_copy_sprite;
		struct
		{
			WHOLE_AND_HALVES(uint32_t angle, uint16_t angle_low, int16_t angle_whole);
			int32_t angle_speed;
			uint8_t swing_count;
			uint16_t roll_frames;
			uint16_t roll_timer;
		} collapsing_bridge_plank;
		struct
		{
			int8_t walk_step;
			uint8_t over_pit;
			uint8_t moving;
			int16_t frame_timer;
			uint16_t step_timer;
			uint16_t triggered;
		} crawler;
		struct
		{
			int8_t frame_index;
			int8_t last_frame;
			uint16_t frame_timer;
			uint16_t lifetime;
		} debris;
		struct
		{
			uint8_t state;
			WHOLE_AND_HALVES(int16_t roll_out_timer, uint8_t roll_out_timer_low, uint8_t off_screen);
		} door_roller;
		struct
		{
			const struct door_fragment *fragment;
			int8_t pieces_left;
		} door_wall;
		struct
		{
			int8_t frame_index;
			int8_t stretch_step;
			union
			{
				uint16_t explode_delay;
				uint16_t wave_angle;
			};
			uint16_t piece_frame_timer;
			uint16_t head_frame_timer;
			uint32_t height_offset;
		} eel;
		struct
		{
			uint8_t pausing;
			int8_t stretch_step;
			uint16_t pause_timer;
		} eel_anchor;
		struct
		{
			int8_t frame_index;
			uint16_t frame_timer;
		} eel_den;
		struct
		{
			uint8_t step;
			int16_t step_timer;
			int16_t slide_y;
		} eggman_booth;
		struct
		{
			uint16_t lines_said;
			int8_t step;
			uint8_t phase;
			uint16_t step_timer;
			uint16_t talk_timer;
		} eggman_scene;
		struct
		{
			uint16_t blink;
		} eggman_scene_shadow;
		struct
		{
			int16_t frame_count;
			const void *script;
		} eggman_speech;
		struct
		{
			uint8_t step;
			uint8_t frame_index;
			uint16_t step_timer;
			uint16_t flicker_phase;
			uint16_t beam_phase;
		} eggman_teleport;
		struct
		{
			uint16_t draw_offset_y;
		} electric_pole;
		struct
		{
			uint8_t travel_direction;
			int16_t spawn_timer;
			uint16_t end_position;
		} ember_emitter;
		struct
		{
			const struct credit_part *next_part;
			const struct dust_cloud_frame *frame;
			const uint16_t *body_frames;
			const uint16_t *leg_frames;
			union
			{
				uint8_t frame_index;
				int8_t animate_ending_frame_index;
			};
			uint8_t list_index;
			uint16_t run_frames;
			struct object *parts[8];
		} ending;
		struct
		{
			uint8_t started;
			struct object *exhaust_flame;
			const struct screen_point *path;
			struct object *puffs[8];
		} ending_eggman_fly_in;
		struct
		{
			uint8_t started;
			int16_t step_timer;
			uint8_t counting_up;
		} escape_alarm_flash;
		struct
		{
			uint8_t state;
			uint8_t travel_direction;
		} falling_ember;
		struct
		{
			int16_t rattle_step;
		} falling_grate;
		struct
		{
			uint16_t fence_arc_count;
		} fence_post;
		struct
		{
			const struct chase_step_with_limit *path;
		} fire_front;
		struct
		{
			int16_t flame_timer;
		} fire_trench;
		struct
		{
			uint8_t burst_state;
			int16_t blast_delay;
		} fire_vent;
		struct
		{
			int16_t place_x;
			int16_t place_y;
		} fire_vent_burst;
		struct
		{
			const struct fireball_shot *shot;
		} fireball_emitter;
		struct
		{
			int8_t frame_index;
			uint16_t frame_phase;
			uint16_t angle;
			int16_t growth_rate;
		} flame_jet;
		struct
		{
			int8_t previous_health;
			uint16_t flash_frame_count;
			uint16_t time_left;
			uint16_t destroyed_frames;
		} flame_machine;
		struct
		{
			int8_t side;
			uint8_t arm_index;
			uint8_t frame_index;
			uint8_t sway_step;
			uint16_t frame_toggle;
			WHOLE_AND_HALVES(int16_t rest_timer, uint8_t sway_toggle, int8_t sway_count);
		} flame_machine_arm;
		struct
		{
			uint8_t frame;
			int8_t frame_index;
			uint16_t frame_phase;
			int16_t pause_timer;
		} flame_machine_back_wall;
		struct
		{
			uint8_t frame_index;
			uint16_t frame_toggle;
		} flame_machine_flame;
		struct
		{
			uint16_t turn_speed;
			uint16_t base_y;
			int8_t hop_timer;
			uint8_t step;
			int32_t drop_height;
		} gauge_ring;
		struct
		{
			uint16_t erupt_delay;
			uint16_t draw_depth;
		} geyser;
		struct
		{
			const struct listed_geyser *next_listed_geyser;
			int16_t sound_timer;
			const struct chase_step_with_limit *path;
			const uint8_t *row_pattern;
			WHOLE_AND_HALVES(int32_t fixed_projected_x, uint16_t projected_x_fraction, uint16_t fixed_projected_x_high);
			int16_t top_height;
		} geyser_front;
		struct
		{
			const struct geyser_line_step *path;
			int16_t speed;
			int16_t travel;
		} geyser_line;
		struct
		{
			int16_t cut_z;
			uint8_t copied_animation_speed;
			int8_t copied_animation_timer;
		} grate_step;
		struct
		{
			WHOLE_AND_HALVES(int32_t fixed_projected_x, uint16_t projected_x_fraction, int16_t projected_x_whole);
		} grate_step_debris_view;
		struct
		{
			int16_t rows_left;
			int32_t row_projected_y;
		} grate_steps;
		struct
		{
			uint8_t leader;
			int16_t coordinate;
			uint16_t end_position;
			uint16_t which_flag;
		} group_leader_hold;
		struct
		{
			const struct chase_step_at_scroll *path;
		} group_leader_move;
		struct
		{
			const struct group_slot_trigger_record *next_trigger;
		} group_slot_trigger;
		struct
		{
			uint16_t screen_y;
			uint8_t swing_side;
			uint16_t angle;
			int16_t angle_speed;
			int16_t swing_accel;
		} handle_rod;
		struct
		{
			union
			{
				uint16_t grip_and_index;
				struct
				{
					LOW_HIGH(
					uint8_t index,
					union
					{
						uint8_t grip;
						uint8_t fallen;
					})
				};
			};
			uint16_t start_angle;
			int16_t rod_angle_speed;
			struct object *rod;
		} handle_rod_handle;
		struct
		{
			const struct how_to_play_button_press *next_press;
		} how_to_play_button_hand;
		struct
		{
			int16_t rest_x;
			uint8_t step;
			int8_t pause_timer;
		} how_to_play_trackball_hand;
		struct
		{
			uint8_t state;
		} ice_block;
		struct
		{
			int16_t blocks_left;
		} ice_block_row;
		struct
		{
			uint8_t state;
			uint8_t shake_timer;
			int16_t shake_duration;
			int16_t shake_offset;
		} ice_floor_block;
		struct
		{
			int8_t step;
			int8_t last_step;
			uint16_t step_timer;
		} ice_launcher;
		struct
		{
			int16_t travel;
			uint16_t end_position;
		} ice_platform_leader;
		struct
		{
			int16_t next_depth;
		} icicle_cracks;
		struct
		{
			const struct icicle_dropper_step *path;
			int16_t travel;
			WHOLE_AND_HALVES(uint16_t record_flags, uint8_t rides_platform, uint8_t last_dropper);
			WHOLE_AND_HALVES(int32_t platform_offset, uint16_t platform_offset_low, int16_t platform_offset_int);
			uint16_t finish_timer;
		} icicle_dropper;
		struct
		{
			uint8_t blink_timer;
			/* its icicle's, as it last saw them: the shadow may outlive it */
			uint8_t rides_platform;
			uint8_t icicle_state;
			int16_t icicle_timer;
		} icicle_shadow;
		struct
		{
			int16_t timer;
			uint8_t state;
			uint16_t line_coordinate;
			WHOLE_AND_HALVES(uint16_t dropper_flags, uint8_t rides_platform, uint8_t counts_goal);
		} icicle_update;
		struct
		{
			struct player *player_block;
			int8_t turn_direction;
			uint8_t player_number;
			uint8_t portrait_changed;
			uint8_t character;
			uint16_t countdown;
			uint16_t right_count;
			uint16_t left_count;
		} join_character_chooser;
		struct
		{
			const struct chase_step_with_limit *path;
			uint16_t unused_word;
			uint8_t sound_timer;
		} lava_flow;
		struct
		{
			int16_t erupt_delay;
			uint16_t rise_limit;
		} lava_rock;
		struct
		{
			uint8_t sprung;
		} lid_trap;
		struct
		{
			int16_t move_frames;
			uint8_t off_screen;
			uint8_t state;
			union
			{
				const struct machine_fire_script_step *path;
				const struct bridge_fire_script_entry *bridge_path;
			};
			WHOLE_AND_HALVES(int32_t fixed_projected_x, uint16_t projected_x_fraction, int16_t projected_x_whole);
			uint8_t sound_timer;
		} machine_fire;
		struct
		{
			uint16_t timer;
			uint8_t pose;
			uint16_t hold_frames;
			const int8_t *gesture_list;
			uint8_t unused_step;
			uint8_t sound_step;
		} map_eggman;
		struct
		{
			uint16_t timer;
			uint8_t frame_step;
		} map_eggman_hands;
		struct
		{
			union
			{
				int16_t timer;
				uint16_t step_timer;
			};
			int16_t base_x;
			int16_t base_y;
			int32_t step_x;
			int32_t step_y;
			int32_t offset_x;
			int32_t offset_y;
			int16_t blink_frames;
			int8_t trail_done;
			uint16_t segment_frames;
			int16_t target_x;
			int16_t target_y;
			const struct screen_point *next_trail_point;
			uint16_t segment_timer;
			uint16_t marker_blink_count;
			int8_t blink_phase;
		} map_screen;
		struct
		{
			uint16_t frames_left;
			int16_t full_width;
		} message_box;
		struct
		{
			uint8_t state;
			int16_t timer;
			uint16_t frame;
		} metal_platform;
		struct
		{
			int8_t frame_index;
			int8_t rise_limit;
			int16_t frame_count;
			uint16_t dust_timer;
		} metal_wall;
		struct
		{
			uint16_t frame;
		} metal_wall_dust_puff;
		struct
		{
			uint8_t sink_step;
			int8_t frame_index;
			uint8_t flash_step;
			uint16_t timer;
			uint16_t flash_timer;
		} mine;
		struct
		{
			int8_t frame_index;
			uint16_t frame_timer;
		} mine_splash;
		struct
		{
			uint8_t scene_step_seen;
			int32_t zoom;
			int32_t zoom_speed;
			int8_t phase;
			uint16_t draw_depth;
		} opening_machine;
		struct
		{
			int16_t depth_offset;
		} player_effect;
		struct
		{
			uint16_t end_position;
		} player_pacer;
		struct
		{
			uint16_t sway_turn;
			const struct player_palette_list *palette_list;
			uint8_t hurt_flash_on;
			uint8_t hurt_flash_period;
			uint8_t hurt_flash_timer;
			struct player *block;
		} player_view;
		struct
		{
			const struct chase_step_with_limit *path;
			uint16_t sound_timer;
		} propeller_machine;
		struct
		{
			WHOLE_AND_HALVES(int16_t shake_strength, uint8_t shake_strength_low, uint8_t shake_strength_high);
			uint8_t shake_step;
			int16_t shake_dx;
			uint16_t draw_depth;
		} propped_board;
		struct
		{
			uint8_t break_frame;
			uint8_t stopped;
			uint16_t frame_count;
			int16_t ring_timer;
		} push_crate;
		struct
		{
			uint16_t last_spawn_position;
		} railing_spawner;
		struct
		{
			int8_t appear_state;
			uint16_t variant;
			int8_t hit_count;
			const struct ram_target_damage_step *damage_script;
		} ram_target;
		struct
		{
			uint8_t rows_animate;
			uint8_t rows_remove;
			int16_t hold_timer;
		} ranking_display;
		struct
		{
			struct player *player_block;
			uint32_t out_of_rank;
			uint16_t rank;
			int16_t rings;
			uint8_t character;
			uint8_t stages_reached;
			union
			{
				uint32_t initials;
				struct
				{
					LOW_HIGH(
					struct
					{
						LOW_HIGH(
						uint8_t first_initial,
						uint8_t second_initial)
					},
					struct
					{
						LOW_HIGH(
						uint8_t third_initial,
						uint8_t initials_end)
					})
				};
			};
			uint8_t player_number;
			uint8_t button_bit;
			uint16_t out_of_rank_timer;
			uint16_t time_left;
			WHOLE_AND_HALVES(uint16_t cursor, uint8_t cursor_fraction, uint8_t cursor_place);
			WHOLE_AND_HALVES(uint16_t last_cursor, uint8_t last_cursor_low, uint8_t last_cursor_place);
		} ranking_entry;
		struct
		{
			uint8_t animate;
			uint16_t row;
		} ranking_row;
		struct
		{
			int16_t pause_timer;
		} ranking_title;
		struct
		{
			uint16_t zoom_step;
			uint16_t open_position;
			struct object *edge_zone;
			uint16_t unscaled_hitbox_size_x;
		} rimmed_sinkhole;
		struct
		{
			uint8_t started;
			uint16_t roll_delay;
			struct object *tens_digit;
			uint16_t results_timer;
			uint8_t blink_index;
			uint16_t blink_delay;
			uint16_t percent;
			struct object *background;
			struct object *ones_digit;
			struct object *hundreds_digit;
		} ring_tally_percent;
		struct
		{
			uint8_t started;
			uint16_t step_delay;
			struct object *bonus_label;
			struct object *backdrop;
			struct object *ring_icon;
			struct object *units_digit;
			struct object *tens_digit;
			struct object *hundreds_digit;
			const struct ring_tally_result_faces *result_frames;
			union
			{
				int8_t rings_counted;
				int8_t palette_index;
			};
			uint8_t step;
			uint16_t palette_delay;
			WHOLE_AND_HALVES(uint16_t ring_total, int8_t panel_ring_total, uint8_t ring_total_high);
			uint8_t character;
			struct player *player;
		} ring_tally_player;
		struct
		{
			const struct chase_step_with_limit *path;
			WHOLE_AND_HALVES(int32_t fixed_projected_x, uint16_t projected_x_fraction, int16_t projected_x_whole);
		} rising_saw;
		struct
		{
			uint8_t unused_state;
		} river_raft_foam;
		struct
		{
			const struct river_raft_entry *entry;
			uint16_t end_position;
			const struct river_raft_entry *list_start;
			int32_t last_raft_y;
			uint32_t last_raft_speed;
		} river_raft_spawner;
		struct
		{
			uint8_t state;
		} river_raft_update;
		struct
		{
			int16_t x_16;
			int16_t y_16;
			uint16_t speed_x_16;
			uint16_t speed_y_16;
		} rock_debris;
		struct
		{
			int8_t break_frame;
			uint8_t breaking;
			int16_t frame_count;
			uint16_t twinkle_delay;
		} rock_wall;
		struct
		{
			int16_t limit;
		} roller_back_zone;
		struct
		{
			uint16_t spawn_scroll_position;
			union
			{
				uint16_t glint_timer;
				uint16_t unused_glint_timer;
				struct
				{
					LOW_HIGH(
					uint8_t carried_glint_timer,
					uint8_t glint_timer_high)
				};
			};
			uint16_t hover_height;
		} row_ring;
		struct
		{
			int8_t balls_gone;
			uint8_t row_position;
			int16_t bob_phase;
		} sand_arch;
		struct
		{
			struct object *face_object;
		} sand_block;
		struct
		{
			const struct chase_step_at_scroll *path;
		} sand_block_leader;
		struct
		{
			int16_t depth_offset;
		} sand_face;
		struct
		{
			uint16_t lifetime;
			int16_t frame_index;
		} sand_puff;
		struct
		{
			int8_t crumble_frame;
			uint8_t crumbling;
			int16_t frame_count;
		} sand_rock;
		struct
		{
			int16_t next_shaft_z;
			uint8_t state;
			int16_t sound_timer;
		} saw_blade;
		struct
		{
			uint8_t state;
		} saw_shaft_base_draw;
		struct
		{
			int16_t next_step_z;
			uint8_t state;
		} saw_shaft_update;
		struct
		{
			int16_t pickup_delay;
			int16_t lifetime;
			uint16_t release_delay;
			int32_t bounce_speed;
		} scattered_ring;
		struct
		{
			uint16_t end_position;
		} scene_anchor;
		struct
		{
			uint16_t end_position;
		} scene_carrier;
		struct
		{
			uint16_t end_position;
			uint16_t radius_x4;
		} scene_object_view;
		struct
		{
			uint16_t unused_stage;
			int16_t depth_offset;
		} scenery_sprite;
		struct
		{
			const struct sprite_palette_cycle *palette_list;
			uint8_t palette_index;
			uint8_t palette_delay;
			uint8_t palette_timer;
		} screen_sign;
		struct
		{
			int8_t flicker_timer;
		} shadow;
		struct
		{
			int8_t frame_index;
			uint16_t frame_timer;
		} shaking_block;
		struct
		{
			uint16_t frames_left;
		} sign;
		struct
		{
			int16_t depth_offset;
		} sink_swirl;
		struct
		{
			uint16_t zoom_step;
			uint16_t open_position;
			int8_t unscaled_offset_x;
			int8_t unscaled_offset_y;
			uint16_t unscaled_hitbox_size_x;
		} sinkhole;
		struct
		{
			uint16_t open_delay;
		} sliding_door;
		struct
		{
			int8_t burst_frame;
			uint8_t bursting;
			int16_t frame_count;
			int16_t part_3_count;
			uint16_t part_3_frame;
		} snow_mound;
		struct
		{
			uint16_t phase_timer;
			int32_t spear_z;
		} spear_trap;
		struct
		{
			int8_t bounce_count;
			uint16_t pause_timer;
		} spike_gate_beam;
		struct
		{
			int8_t frame_index;
			int8_t step;
			int16_t step_timer;
			uint16_t trigger_delay;
		} spike_panel;
		struct
		{
			uint8_t spin_frame;
			uint8_t arm_frame;
			uint16_t spin_toggle;
		} spiked_disc;
		struct
		{
			int16_t sound_timer;
			int16_t frame_count;
			int16_t stopped_frames;
			uint8_t holding_back;
			uint8_t hold_timer;
		} spiked_press;
		struct
		{
			uint16_t event_number;
			uint16_t roller_kind;
			WHOLE_AND_HALVES(uint16_t state_word, uint8_t state, uint8_t holding_back);
			struct object *leader;
			const struct spiked_roller_chase_step *path;
			uint16_t path_direction;
			uint8_t rumble_timer;
			uint8_t rumble_off_screen;
			uint8_t substate;
			uint8_t pause_timer;
			uint8_t removed;
		} spiked_roller;
		struct
		{
			uint16_t segments_left;
			int16_t rise_to_segment;
			uint16_t step_frames;
			const struct geyser_rise_step *speed_step;
		} stage_00_geyser;
		struct
		{
			uint16_t fall_mark;
			int16_t kind;
			uint16_t depth_offset;
		} stage_03_floor_block;
		struct
		{
			uint16_t sparkle_offset;
		} stage_clear_banner;
		struct
		{
			int8_t frame_index;
			uint8_t frame_index_high;
			uint16_t frame_timer;
		} static_triangle;
		struct
		{
			int16_t depth_offset;
		} stone_block;
		struct
		{
			uint16_t draw_depth;
		} stuck_effect;
		struct
		{
			uint8_t list_index;
		} timed_spawner;
		struct
		{
			uint8_t frame_index;
		} title;
		struct
		{
			uint8_t sound_timer;
			uint8_t off_screen;
			const struct tornado_path_step *path;
			uint16_t rotation_angle;
			struct object *columns[5];
		} tornado;
		struct
		{
			uint16_t radius_step;
			int16_t radius;
			int16_t angle_offset;
		} tornado_column;
		struct
		{
			struct player *player_block;
		} trap;
		struct
		{
			uint8_t sound_c_timer;
			uint8_t sound_1e_timer;
			uint32_t reached_top;
		} treadmill_gate_update;
		struct
		{
			uint8_t belt_phase;
		} treadmill_update;
		struct
		{
			uint8_t stroke_step;
			uint16_t stroke_timer;
		} turtle;
		struct
		{
			struct object *vine;
			uint8_t holding;
			int16_t anchor_z;
		} vine_bar;
		struct
		{
			WHOLE_AND_HALVES(int32_t base_x, uint16_t base_x_low, int16_t base_x_int);
			uint16_t segments_left;
			int16_t segments;
			int32_t curl;
			WHOLE_AND_HALVES(int32_t phase, uint16_t phase_low, int16_t phase_int);
			WHOLE_AND_HALVES(uint32_t segment_angle, uint16_t segment_angle_low, int16_t segment_angle_int);
			uint8_t holding;
			int16_t depth_offset;
		} vine_swing;
		struct
		{
			uint8_t depth_from_next;
		} wall_editor;
		struct
		{
			uint8_t frame_step;
			uint16_t frame_timer;
		} wall_pad;
		struct
		{
			uint16_t part_count;
			uint8_t depth_from_next;
			union
			{
				int32_t seen_flags;
				struct
				{
					LOW_HIGH(
					struct
					{
						LOW_HIGH(
						uint8_t edge_flags,
							uint8_t seen_flags_low_high)
					},
						uint16_t seen_flags_high)
				};
			};
			int16_t far_corner_x;
			int16_t far_corner_y;
			uint8_t invisible;
			uint8_t no_second_sprite;
			uint16_t end_position;
		} wall_update;
		struct
		{
			const struct chase_step_at_scroll *path;
			uint16_t sound_timer;
		} waterfall;
		struct
		{
			int8_t frame_index;
			uint16_t spin_angle;
			int16_t timer;
			uint16_t spin_step;
		} whirlwind;
		struct
		{
			uint8_t frame_index;
			uint16_t frame_timer;
		} white_puff;
	};
};

/* a clip window of the sprite list, as an object the lists take */
struct join_chooser_block
{
	struct object chooser;
	struct object pieces;
};
struct ranking_entry_block
{
	struct object entry;
	struct object pieces[4];
};

struct player
{
	uint8_t facing;
	uint8_t substate;
	int16_t state_timer;
	uint8_t control_lock;
	int8_t jump_delay;
	uint8_t standing_started;
	uint8_t is_joining;
	int16_t trackball_x;
	int16_t trackball_y;
	int16_t invulnerable_timer;
	uint16_t heading;
	struct object *object;
	struct object *last_hazard;
	WHOLE_AND_HALVES(int32_t scene_hop_z, uint16_t scene_hop_z_fraction, int16_t scene_hop_z_int);
	int16_t ledge_pullback;
	int16_t ledge_side;
	int32_t slip_distance;
	uint16_t target_heading;
	int16_t climb_remaining;
	uint8_t climb_from_top;
	uint8_t hit_stop;
	WHOLE_AND_HALVES(int32_t step_accumulator, uint16_t step_accumulator_fraction, int16_t step_accumulator_int);
	uint16_t climb_start_x;
	WHOLE_AND_HALVES(int32_t screen_x, uint16_t screen_x_fraction, int16_t screen_x_int);
	int8_t in_game;
	uint8_t unused_hud_byte;
	int32_t skid_slowdown;
	int32_t skid_speed_slowdown;
	uint8_t free_turn_timer;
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
	const struct player_path_step *path_pointer;
	WHOLE_AND_HALVES(int32_t ground_speed, uint16_t ground_speed_fraction, uint16_t ground_speed_int);
	int16_t walk_cycle;
	int32_t walk_pending_x;
	int32_t walk_pending_y;
	int8_t attack_power;
	uint8_t alternate_run_toggle;
	uint8_t joined_health_setting;
	int32_t previous_x;
	int32_t previous_y;
	WHOLE_AND_HALVES(int32_t previous_z, uint16_t previous_z_fraction, int16_t previous_z_int);
	uint16_t screen_edge;
	struct object *hud_portrait;
	struct object *hud_gauge;
	uint16_t heading_snapped;
	int16_t push_x;
	int16_t push_y;
	WHOLE_AND_HALVES(int32_t animation_speed, uint16_t animation_speed_fraction, int16_t animation_speed_int);
	struct object *holder;
	uint8_t grey_screen_request;
	int8_t pushed_out;
	int8_t push_out_delay;
	int32_t push_out_x;
	int32_t push_out_y;
	uint16_t fall_draw_depth;
	uint16_t jump_first_frame;
	uint16_t path_speed;
	uint8_t path;
	uint8_t unused_reset_byte;
	uint8_t mishap_flag;
	uint8_t saved_substate;
	uint16_t facing_angle;
	uint8_t scene_step_seen;
	uint8_t path_request;
	WHOLE_AND_HALVES(int32_t scene_zoom, uint16_t scene_zoom_fraction, uint16_t scene_zoom_int);
	int8_t hud_blink_timer;
	uint8_t hud_blink_on;
	int16_t path_wait;
	uint8_t entry_status;
	int8_t hurt_contact_delay;
	uint16_t speed_scale;
	struct object *last_damaged;
	int16_t floor_8_struggle;
	WHOLE_AND_HALVES(int32_t escape_progress, uint16_t escape_progress_fraction, int16_t escape_progress_int);
	uint16_t draw_depth;
	WHOLE_AND_HALVES(int32_t side_step_accumulator, uint16_t side_step_accumulator_fraction, int16_t side_step_accumulator_int);
	int32_t saved_screen_x;
	int32_t saved_screen_y;
	uint16_t saved_climb_remaining;
	uint8_t goal_step;
	uint8_t zone_sign_spawned;
	uint16_t own_view_y;
	struct object *last_wall;
	int8_t wall_timer;
	uint8_t drift_anim_step;
	int8_t continue_frames;
	int8_t continue_seconds;
	int16_t pull_angle;
	uint16_t pull_start_distance;
	uint8_t sequence_step;
	int8_t ledge_direction;
	uint16_t struggle_speed;
	int16_t sink_depth;
	uint32_t flags;
	uint16_t swirl_turn_rate;
	uint16_t unused_reset_word;
	uint8_t unused_jump_byte;
	uint8_t enter_on_respawn;
	uint16_t object_climb_steps;
	int8_t climb_hand;
	uint8_t entry_step;
	uint8_t hud_message_shown;
	int16_t jump_frames;
	struct object *hud_ring_effect;
	uint8_t scene_path;
	uint8_t ending_step;
	struct object *edge_object;
	uint16_t stage_rings_shown;
	uint8_t fast_climb;
	uint8_t sequence_bounced;
	WHOLE_AND_HALVES(int32_t climb_base_z, uint16_t climb_base_z_fraction, int16_t climb_base_z_int);
	uint8_t ending_done;
	uint8_t game_over_done;
	uint8_t unused_start_byte;
	uint8_t stages_reached;
	struct object *ridden_object;
	uint16_t rings;
	uint16_t stage_rings;
	uint8_t splash_zone;
	uint8_t was_in_splash_zone;
	uint8_t stage_b_path_done;
	int8_t rings_to_health;
	uint32_t join_time;
	uint16_t last_scroll;
	int16_t stall_frames;
	uint8_t state;
	handler_function handler;
	handler_function next_handler;
	struct object hud_gauge_record, hud_portrait_record, hud_ring_effect_record;
	struct object clips[2];
};
