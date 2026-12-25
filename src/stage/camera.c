/**
 *    Name:        stage/camera.c
 *    Description: the stage view, the scroll and the camera: the view set-up and the tile sets around it, the scroll modes and the screen edges the players push, the camera's speeds, shake and path along the sections, the fades between stages, the start section of the demos and the unused scroll skip panel
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

static void set_velocity_along_section(uint16_t speed);

/* scroll_way: the way the screen scrolls, which gives the edges the players push */
enum scroll_way
{
	PUSH_NONE,
	PUSH_RIGHT,
	PUSH_DOWN_RIGHT,
	PUSH_DOWN,
	PUSH_DOWN_LEFT,
	PUSH_LEFT,
	PUSH_UP_LEFT,
	PUSH_UP,
	PUSH_UP_RIGHT,
	PUSH_NONE_2,
};

/* camera_limits_reached: what stops a frame's move along the section */
#define LIMIT_SECTION_END 0x1u
#define LIMIT_CAMERA_X 0x2u
#define LIMIT_CAMERA_Y 0x4u

#define INPUT_BIT_25 0x2000000u /* an input of the unused debug sprite */


/* When the camera's velocity changed: camera_ground_speed = sqrt(vx * vx + vy * vy) << 13 with vx, vy
   the velocities >> 5 and >> 4, camera_ground_direction the angle of (>> 9, >> 8) turned by 128,
   camera_map_direction the angle of (>> 8, >> 8). */
void compute_camera_ground_speed(void)
{
	uint32_t vx = 0, vy = 0;

	if (game->camera_ground_speed_vx == game->camera_velocity_x && game->camera_ground_speed_vy == game->camera_velocity_y)
		return;
	vx = game->camera_velocity_x >> 5;
	vy = game->camera_velocity_y >> 4;
	game->camera_ground_speed = square_root(vx * vx + vy * vy) << 13;
	game->camera_ground_direction = (angle_of_vector(game->camera_velocity_y >> 8, game->camera_velocity_x >> 9) + 128) & 0x3FF;
	game->camera_map_direction = angle_of_vector(game->camera_velocity_y >> 8, game->camera_velocity_x >> 8);
	game->camera_ground_speed_vx = game->camera_velocity_x;
	game->camera_ground_speed_vy = game->camera_velocity_y;
}

/* The same on a floor slope (slope_factor, 0 flat), recomputed only when the velocity or slope_factor
   changed: camera_slope_speed, camera_slope_direction (turned by 128), camera_scroll_direction (angle of
   the velocities >> 5). On a slope the y velocity is taken >> 5 and divided by 1 + |slope_factor|
   (16.16), not >> 4 as when flat. */
void compute_camera_slope_speed(int32_t slope_factor)
{
	uint32_t vx = 0, vy = 0, angle = 0;

	if ((game->camera_velocity_x != 0 || game->camera_velocity_y != 0 || game->camera_slope_speed == 0u) && game->camera_slope_factor == (uint16_t)slope_factor && game->camera_slope_speed_vx == game->camera_velocity_x && game->camera_slope_speed_vy == game->camera_velocity_y)
		return;
	game->camera_slope_factor = slope_factor;
	if (slope_factor == 0)
	{
		vx = game->camera_velocity_x >> 5;
		vy = game->camera_velocity_y >> 4;
		game->camera_slope_speed = square_root(vx * vx + vy * vy) << 13;
		angle = angle_of_vector(game->camera_velocity_y >> 8, game->camera_velocity_x >> 9);
	}
	else
	{
		const uint32_t magnitude = slope_factor < 0 ? -(uint32_t)slope_factor : slope_factor;

		vy = divide_s32((uint32_t)game->camera_velocity_y << 11, magnitude + 0x10000u);
		game->slope_velocity_y = vy;
		vx = game->camera_velocity_x >> 5;
		game->camera_slope_speed = square_root(vx * vx + vy * vy) << 13;
		angle = angle_of_vector(game->slope_velocity_y, game->camera_velocity_x >> 5);
	}
	game->camera_slope_direction = (angle + 128u) & 0x3FFu;
	game->camera_scroll_direction = angle_of_vector(game->camera_velocity_y >> 5, game->camera_velocity_x >> 5);
	game->camera_slope_speed_vx = game->camera_velocity_x;
	game->camera_slope_speed_vy = game->camera_velocity_y;
}

/* The scroll mode and its duration from step; the script goes on after it. */
static void set_scroll_mode_step(const struct scroll_mode_step *step)
{
	game->scroll_mode = step->mode;
	game->scroll_mode_timer = step->duration;
	game->scroll_mode_duration = game->scroll_mode_timer;
	game->scroll_mode_script = step + 1;
}

/* The stage's list in a table that starts with each stage's offset to it, from the table's start. */
static const void *stage_list(const void *table)
{
	const uint16_t *offsets = table;

	return record_at(table, offsets[game->stage]);
}

/* Turns the blending of every layer and of the sprites on or off. */
static void set_every_layer_blending(bool blended)
{
	if (blended)
	{
		game->mixer_text_blend |= MIXER_LAYER_BLENDED;
		game->mixer_ground_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_middle_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_front_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_far_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_bitmap_blend |= MIXER_LAYER_BLENDED;
		game->mixer_sprite_control |= MIXER_SPRITES_BLENDED;
	}
	else
	{
		game->mixer_text_blend &= ~MIXER_LAYER_BLENDED;
		game->mixer_ground_layer_blend &= ~MIXER_LAYER_BLENDED;
		game->mixer_middle_layer_blend &= ~MIXER_LAYER_BLENDED;
		game->mixer_front_layer_blend &= ~MIXER_LAYER_BLENDED;
		game->mixer_far_layer_blend &= ~MIXER_LAYER_BLENDED;
		game->mixer_bitmap_blend &= ~MIXER_LAYER_BLENDED;
		game->mixer_sprite_control &= ~MIXER_SPRITES_BLENDED;
	}
}

/* The same colour offset for red, blue and green. */
static void set_colour_offsets(uint16_t offset)
{
	game->color_offset_red = offset;
	game->color_offset_blue = offset;
	game->color_offset_green = offset;
}

/* The unused debug sprite and the circle wipe back to their starts, no tile set loaded, the pages of the ground layer,
   the front layer and the first layer. */
static void reset_view_tools(void)
{
	game->debug_sprite_x = 48u;
	game->debug_sprite_y = 48u;
	game->debug_sprite_spawned = 0u;
	game->circle_wipe_left = 130u;
	game->circle_wipe_right = 190u;
	game->circle_wipe_line = 50u;
	game->unused_circle_wipe_value = 0u;
	game->circle_wipe_radius = 10;
	game->loaded_tile_sets = 0u;
	game->ground_layer_pages[0] = 0x100u;
	game->ground_layer_pages[1] = 0x302u;
	game->front_layer_pages[0] = 0xB0Au;
	game->front_layer_pages[1] = 0xD0Cu;
	video_plane_pages(0u, VIDEO_PLANE_PAGES(0u, 1u, 2u, 3u));
}

/* Hides the tile layers, no blending, no zoom. */
static void reset_layer_effects(void)
{
	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
	game->fade_speed = 3u;
	set_every_layer_blending(false);
	video_mode_clear(VIDEO_MODE_PLANE_2_OFF);
	video_mode_clear(VIDEO_MODE_PLANE_3_OFF);
	video_mode_clear(VIDEO_MODE_ZOOM_Y_APART);
	video_plane_zoom_x(0u, 0x200u);
	video_plane_zoom_y(0u, 0x200u);
	video_plane_zoom_x(1u, 0x200u);
	video_plane_zoom_y(1u, 0x200u);
	game->ground_layer_center_x = 0u;
	game->ground_layer_center_y = 0u;
	game->middle_layer_center_x = 0u;
	game->middle_layer_center_y = 0u;
}

/* The four tile sets of the stage's first view (stage_initial_tile_sets), one into each slot of
   loaded_tile_sets. */
static void load_first_tile_sets(void)
{
	const uint32_t *tile_sets = stage_list(stage_initial_tile_sets_data);
	uint32_t loaded = 0, i = 0;

	for (i = 0; i < 4; i++)
	{
		loaded = (game->loaded_tile_sets & ~0xFFu) | (uint8_t)(game->loaded_tile_sets + tile_sets[i]);
		game->loaded_tile_sets = (loaded << 8) | (loaded >> 24);
		load_tile_set(tile_sets[i]);
	}
	game->wanted_tile_sets = game->loaded_tile_sets;
}

/* Every stage but 0, 9 and 16 starts with the layers' blending amounts at 0. */
static void reset_mixer_blend(void)
{
	game->mixer_blend &= 0x1F00u;
	switch (game->stage)
	{
	case 0:
	case 9:
	case 16:
		break;
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
	case 8:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
	case 17:
	case 18:
	case 19:
		game->mixer_blend = 0u;
		break;
	}
}

/* The stages' own scenes, the fade and the scroll as they are before they start. */
static void reset_stage_scenes(void)
{
	game->stage_06_background_step = 0u;
	game->scroll_ended = 0;
	game->fade_step = 0u;
	game->stage_03_end_started = 0u;
	game->stage_03_end_step = 0u;
	game->stage_03_end_frames = 0u;
	game->unused_view_value = 0u;
	game->stage_00_exit_step = 0u;
	game->stage_00_exit_delay = 0u;
	game->stage_00_exit_timer = 0;
	game->stage_00_exit_zoom = 0u;
	set_colour_offsets(0u);
	game->stage_05_switch_step = 0;
	game->map_screen_step = 0u;
}

/* The camera and the view at the stage's origin, with its view offsets and scroll end. */
static void place_camera_at_origin(void)
{
	const uint32_t stage = game->stage;

	game->view_y = 0;
	game->view_x = 0;
	game->camera_x_pixels = 0u;
	game->camera_y_pixels = 0u;
	game->tile_set_slot = 0u;
	game->scroll_position = 0u;
	game->stage_block_map_width = stage_block_map_widths[stage];
	game->camera_origin_x = stage_camera_origins_x[stage];
	game->camera_x = (uint32_t)game->camera_origin_x << 16;
	game->camera_origin_y = stage_camera_origins_y[stage];
	game->camera_y = (uint32_t)game->camera_origin_y << 16;
	game->view_offset_y = stage_view_offsets_y[stage];
	game->view_offset_x = stage_view_offsets_x[stage];
	game->scroll_end = stage_scroll_ends[stage];
}

/* The first section of the stage's tables: speeds, end, limits, scroll mode and direction, and the lists
   going on to the second. */
static void start_first_section(void)
{
	const uint32_t stage = game->stage;
	const uint16_t *ends = NULL;
	const int16_t *limits_x = NULL, *limits_y = NULL;
	const int16_t *directions_x = NULL, *directions_y = NULL;
	const uint8_t *speeds = NULL;

	speeds = stage_list(stage_section_speeds_data);
	game->scroll_speed = speeds[0];
	game->section_speed_list = speeds + 1;
	speeds = stage_list(stage_section_follow_speeds_data);
	game->follow_base_speed = speeds[0];
	game->follow_base_speed_list = speeds + 1;
	ends = stage_list(stage_section_ends_data);
	game->section_end_list = ends + 1;
	/* each list of limits starts with the section's start, which the first section leaves aside */
	limits_x = stage_list(stage_section_limits_x_data);
	game->section_limit_x = limits_x[1];
	game->section_limit_x_list = limits_x + 2;
	limits_y = stage_list(stage_section_limits_y_data);
	game->section_limit_y = limits_y[1];
	game->section_limit_y_list = limits_y + 2;
	set_scroll_mode_step(stage_list(stage_scroll_modes_data));
	game->scroll_ramp_speed = 1u;
	directions_y = stage_list(stage_section_directions_y_data);
	directions_x = stage_list(stage_section_directions_x_data);
	game->section_direction_x = directions_x[0];
	game->section_direction_y = directions_y[0];
	game->section_direction_x_list = directions_x + 1;
	game->section_direction_y_list = directions_y + 1;
}

/* No shake, no time at the back edge, the floor blocks not locked, the scroll skip panel closed. */
static void reset_shake_and_tools(void)
{
	game->camera_shake_phase = 0u;
	game->camera_shake_step = 0u;
	game->camera_shake_length = 0u;
	game->camera_shake_active = 0u;
	game->camera_shake_frame = 0u;
	game->camera_shake_frame_pad = 0u;
	game->back_edge_frames = 0u;
	game->nearby_floor_blocks_locked = 0u;
	game->scroll_skip_open = 0u;
}

/* Sets up a stage's view: the display off 8 frames, default palettes, the first tile sets, the layers
   without zoom or blending, the camera at the stage's origin and the scroll in its first section. */
void init_stage_view(void)
{

	video_display_off();
	game->display_off_frames = 8u;
	load_default_palettes();
	reset_view_tools();
	reset_layer_effects();
	load_first_tile_sets();
	reset_mixer_blend();
	reset_stage_scenes();
	init_front_layer();
	init_middle_layer();
	init_far_layer();
	set_stage_layer_mixing();
	load_stage_palette_set();
	place_camera_at_origin();
	start_first_section();
	game->unused_scroll_flag = 0u;
	game->unused_scroll_offset = -10;
	game->ground_layer_scroll_x_int = game->camera_x >> 16;
	game->ground_layer_scroll_y_int = game->camera_y >> 16;
	game->front_layer_scroll_x = game->ground_layer_scroll_x_int;
	game->middle_layer_scroll_x_int = game->ground_layer_scroll_x_int;
	game->front_layer_scroll_y = game->ground_layer_scroll_y_int;
	game->middle_layer_scroll_y_int = game->ground_layer_scroll_y_int;
	reset_shake_and_tools();
}

/* A stage frame's tile layers: animate_stage_palette, then (until scroll_ended) clamp_camera_pixels,
   the ground layer's scroll and wanted_tile_sets from the 2 x 2 blocks of stage_block_maps around the camera, a set
   a byte; when they differ from loaded_tile_sets reload_changed_tile_set (a reload past its second slot
   keeps its sets), else tile_set_slot 0. */
void update_stage_tile_layers(void)
{
	const uint8_t *block = NULL;
	uint32_t row = 0, column = 0;

	animate_stage_palette();
	if (game->scroll_ended < 0)
		return;
	clamp_camera_pixels();
	set_ground_layer_scroll_from_camera();
	block = stage_list(stage_block_maps_data);
	block += game->tile_block_row + game->tile_block_column;
	game->wanted_tile_sets = 0u;
	for (row = 0; row < 2; row++)
	{
		for (column = 0; column < 2; column++)
			game->wanted_tile_sets += (uint32_t)*block++ << (16 * row + 8 * column);
		block += game->stage_block_map_width - 2;
	}
	if (game->wanted_tile_sets == game->loaded_tile_sets)
	{
		game->tile_set_slot = 0u;
		clamp_camera_pixels();
		return;
	}
	if (game->tile_sets_in_progress != game->wanted_tile_sets && game->tile_set_slot > 1)
		game->wanted_tile_sets = game->tile_sets_in_progress;
	reload_changed_tile_set();
	clamp_camera_pixels();
}

/* Checks one slot of wanted_tile_sets a frame (tile_set_slot, from 0 again when the wanted sets
   changed): a set not among the four of loaded_tile_sets is loaded (load_tile_set). Meanwhile
   tile_sets_in_progress keeps the wanted sets; after the fourth slot loaded_tile_sets takes them and
   tile_set_slot is 0 again. */
void reload_changed_tile_set(void)
{
	uint32_t wanted_tile_set = 0, i = 0;

	if (game->tile_sets_in_progress != game->wanted_tile_sets)
		game->tile_set_slot = 0u;
	wanted_tile_set = (game->wanted_tile_sets >> (8 * game->tile_set_slot)) & 0xFF;
	game->tile_set_slot++;
	for (i = 0; i < 4; i++)
	{
		if (wanted_tile_set == ((game->loaded_tile_sets >> (8 * i)) & 0xFF))
		{
			if (game->tile_set_slot >= 4)
			{
				game->loaded_tile_sets = game->wanted_tile_sets;
				game->tile_set_slot = 0u;
			}
			game->tile_sets_in_progress = game->wanted_tile_sets;
			return;
		}
	}
	load_tile_set(wanted_tile_set);
}

/* Loads tile set tile_set of the stage: every layer script of its list in stage_tile_sets (up to a
   negative entry) through run_layer_script; then tile_sets_in_progress = wanted_tile_sets, which loaded_tile_sets takes
   after the fourth slot (tile_set_slot 0 again). */
void load_tile_set(uint32_t tile_set)
{
	const uint32_t *scripts = get_tile_set_list(tile_set);

	for (; (int32_t)*scripts >= 0; scripts++)
		run_layer_script(data_link(*scripts));
	if (game->tile_set_slot >= 4)
	{
		game->loaded_tile_sets = game->wanted_tile_sets;
		game->tile_set_slot = 0u;
	}
	game->tile_sets_in_progress = game->wanted_tile_sets;
}

/* The list of layer scripts of tile set tile_set: from the stage's table, which has offsets from blank_tile_set_lists for
   stages 0-2, 17 and 18 and links for the others. */
const uint32_t *get_tile_set_list(uint32_t tile_set)
{
	const void *table = data_link(stage_tile_sets[game->stage]);
	const uint16_t *offsets = table;
	const uint32_t *lists = table;

	if (game->stage < 3u || game->stage > 16u)
		return record_at(blank_tile_set_lists_data, offsets[tile_set]);
	return data_link(lists[tile_set]);
}

/* place kept within 0 and last, as a signed number. */
static int16_t clamp_place(int16_t place, int16_t last)
{
	if (place <= 0)
		return 0;
	return place > last ? last : place;
}

/* Keeps the camera within a stage of 8192 x 4096 pixels. */
void clamp_camera_pixels(void)
{
	game->camera_x_pixels = clamp_place(game->camera_x_pixels, 8191);
	game->camera_y_pixels = clamp_place(game->camera_y_pixels, 4095);
}

/* The next step of scroll_mode_script, its speed ramp at 1. */
static void load_next_scroll_mode(void)
{
	set_scroll_mode_step(game->scroll_mode_script);
	game->scroll_ramp_speed = 1u;
}

/* The speed while nobody pushes a leading edge: follow_base_speed. With a player at the trailing edge and
   the section's end within 384, back_edge_frames counts, and from 64 frames on the base speed is 6. */
static uint16_t trailing_edge_speed(void)
{
	if (game->player_at_trailing_edge == 0u || (int16_t)(game->section_end_list[0] - game->scroll_position) > 384)
		return game->follow_base_speed;
	if (game->back_edge_frames >= 64)
		game->follow_base_speed = 6u;
	else
		game->back_edge_frames++;
	return game->follow_base_speed;
}

/* Which of the players in play push a leading edge of the screen: fills players_pushing_edge, and
   player_at_trailing_edge when one is at a trailing edge. */
static void find_pushing_players(struct object *players[3], const int16_t *quadrant)
{
	uint32_t i = 0;

	for (i = 0; i < 3; i++)
	{
		if ((game->players_in_play_bits & (1u << i)) != 0u && is_player_facing_scroll(game->players[i].target_heading, quadrant))
			game->players_facing_scroll |= 1u << i;
	}
	game->player_at_trailing_edge = 0u;
	for (i = 0; i < 3; i++)
	{
		if ((players[i]->flags & FLAG_OUT_OF_PLAY) == 0u && is_player_pushing_edge(players[i]))
			game->players_pushing_edge |= 1u << i;
	}
}

/* Of the players pushing (a bit each), the fastest; the first when there is one alone or none. */
static const struct object *fastest_pushing_player(struct object *players[3], uint32_t pushing)
{
	const struct object *first = players[0], *second = players[1], *third = players[2], *leader = players[0];

	switch (pushing)
	{
	case 1:
		break;
	case 2:
		leader = second;
		break;
	case 3:
		if (first->speed <= second->speed)
			leader = second;
		break;
	case 4:
		leader = third;
		break;
	case 5:
		if (first->speed <= third->speed)
			leader = third;
		break;
	case 6:
		leader = third->speed <= second->speed ? second : third;
		break;
	case 7:
		if (first->speed <= second->speed)
			leader = second;
		if (leader->speed <= third->speed)
			leader = third;
		break;
	}
	return leader;
}

/* SCROLL_FOLLOW_PLAYERS: which players are in play, face the scroll and push a leading edge, and the speed
   that gives. */
static uint16_t follow_players_speed(void)
{
	struct object *players[3] = { NULL, NULL, NULL };
	const int16_t *quadrant = NULL;
	bool found = false;
	int32_t leader_speed = 0;
	uint32_t i = 0;

	for (i = 0; i < 3; i++)
		players[i] = game->players[i].object;
	game->players_pushing_edge = 0u;
	game->players_facing_scroll = 0u;
	game->players_in_play_bits = 0u;
	game->player_past_leading_edge = 0u;
	for (i = 0; i < 3; i++)
	{
		if ((players[i]->flags & (FLAG_WAITING | FLAG_OUT_OF_PLAY)) == 0u)
			game->players_in_play_bits |= 1u << i;
	}
	quadrant = set_screen_push_edges();
	found = is_direction_in_quadrant(&quadrant);
	if (!found)
		return trailing_edge_speed();
	find_pushing_players(players, quadrant);
	if (game->players_pushing_edge == 0u || game->player_at_trailing_edge != 0u)
		return trailing_edge_speed();
	game->players_pushing_edge &= game->players_facing_scroll;
	game->players_pushing_edge &= game->players_in_play_bits;
	if (game->players_pushing_edge == 0u)
		return 5 + game->follow_base_speed;
	leader_speed = fastest_pushing_player(players, game->players_pushing_edge)->speed >> 16;
	if (leader_speed > 1280 || leader_speed < 0)
		return 5 + game->follow_base_speed;
	/* a 64th of the leader's speed on top, and 5 more when a player is well past the edge */
	return game->follow_base_speed + (leader_speed >> 6) + (game->player_past_leading_edge != 0u ? 5 : 0);
}

/* The scroll's frame by scroll_mode (update_scroll_at_end from scroll_end on). speed is what the frames
   that set none move the camera at (the last of a pause or of a ramp, the floor block locks). */
void update_scroll(uint32_t speed)
{
	if (game->scroll_ended < 0 || game->scroll_end <= game->scroll_position)
	{
		update_scroll_at_end(speed);
		return;
	}
	switch (game->scroll_mode)
	{
	case SCROLL_AT_SPEED:
		scroll_at_scroll_speed();
		return;
	case SCROLL_STOPPED:
		game->scroll_speed = 0u;
		speed = 0u;
		break;
	case SCROLL_PAUSED:
		game->scroll_mode_timer--;
		if (game->scroll_mode_timer != 0u)
			speed = 0u;
		else
			load_next_scroll_mode();
		break;
	case SCROLL_SLOWING:
		scroll_slowing_down();
		return;
	case SCROLL_SPEEDING_UP:
		scroll_speeding_up(speed);
		return;
	case SCROLL_LOCK_FLOOR_BLOCKS:
		game->nearby_floor_blocks_locked = 1u;
		load_next_scroll_mode();
		break;
	case SCROLL_UNLOCK_FLOOR_BLOCKS:
		game->nearby_floor_blocks_locked = 0u;
		load_next_scroll_mode();
		break;
	case SCROLL_FOLLOW_PLAYERS:
	case SCROLL_FOLLOW_PLAYERS_2:
		speed = follow_players_speed();
		advance_scroll(speed);
		stale_depth = DEPTH_BEHIND;
		return;
	default:
		return;
	}
	set_camera_velocity(speed);
}

/* A stage frame's scroll and tile layers. */
void scroll_stage(uint32_t speed)
{
	update_scroll(speed);
	update_stage_tile_layers();
}

/* Whether the player object is at a leading screen edge for the way the screen scrolls (the edge lines
   of that way and, on the diagonals, a slanted one); at a trailing edge it sets player_at_trailing_edge
   and hands back false. In stage 3 between scroll_position 34729 and 38641 the way up and right counts
   only the top edge. */
bool is_player_pushing_edge(struct object *object)
{
	switch (game->scroll_way)
	{
	case PUSH_NONE:
	case PUSH_NONE_2:
		return false;
	case PUSH_RIGHT:
		if (is_player_at_left_edge(object))
			break;
		return is_player_at_right_edge(object);
	case PUSH_DOWN_RIGHT:
		if (is_player_at_left_edge(object) || is_player_at_top_edge(object))
			break;
		return is_player_at_bottom_right_edge(object) || is_player_at_right_edge(object) || is_player_at_bottom_edge(object);
	case PUSH_DOWN:
		if (is_player_at_top_edge(object))
			break;
		return is_player_at_bottom_edge(object);
	case PUSH_DOWN_LEFT:
		if (is_player_at_right_edge(object) || is_player_at_top_edge(object))
			break;
		return is_player_at_bottom_left_edge(object) || is_player_at_left_edge(object) || is_player_at_bottom_edge(object);
	case PUSH_LEFT:
		if (is_player_at_right_edge(object))
			break;
		return is_player_at_left_edge(object);
	case PUSH_UP_LEFT:
		if (is_player_at_bottom_edge(object) || is_player_at_right_edge(object))
			break;
		return is_player_at_top_left_edge(object) || is_player_at_left_edge(object) || is_player_at_top_edge(object);
	case PUSH_UP:
		if (is_player_at_bottom_edge(object))
			break;
		return is_player_at_top_edge(object);
	case PUSH_UP_RIGHT:
		if (is_player_at_bottom_edge(object) || is_player_at_left_edge(object))
			break;
		if (game->stage == 3u && game->scroll_position >= 34729 && game->scroll_position <= 38641)
			return is_player_at_top_edge(object);
		return is_player_at_top_right_edge(object) || is_player_at_right_edge(object) || is_player_at_top_edge(object);
	default:
		unreachable();
	}
	game->player_at_trailing_edge = 1u;
	return false;
}

/* Whether object is on or above the line screen_y = screen_x / 2 + 48; past the line 10 further in
   also sets player_past_leading_edge, which it clears first. The second test of each line is the same
   line and never passes on the screen. */
bool is_player_at_top_right_edge(struct object *object)
{
	bool at_edge = false;
	int pass = 0;

	game->player_past_leading_edge = 0u;
	for (pass = 0; pass < 2; pass++)
	{
		const int offset = 48 - 10 * pass;

		if (object->screen_y <= (object->screen_x >> 1) + offset || (int16_t)((object->screen_y - offset) * 2) <= object->screen_x)
		{
			at_edge = true;
			if (pass == 1)
				game->player_past_leading_edge = 1u;
		}
	}
	return at_edge;
}

/* Whether object is on or below the line screen_y = 240 - screen_x / 2. It clears
   player_past_leading_edge, and its second pass takes the line 10 back, so both count from 10 before
   the line. */
bool is_player_at_bottom_right_edge(struct object *object)
{
	bool at_edge = false;
	int pass = 0;

	game->player_past_leading_edge = 0u;
	for (pass = 0; pass < 2; pass++)
	{
		const int offset = 240 - 10 * pass;

		if (object->screen_y >= offset - (object->screen_x >> 1) || (int16_t)((offset - object->screen_y) * 2) <= object->screen_x)
		{
			at_edge = true;
			if (pass == 1)
				game->player_past_leading_edge = 1u;
		}
	}
	return at_edge;
}

/* Whether object is on or above the line screen_y = 192 - screen_x / 2; past the line 10 further in
   also sets player_past_leading_edge, which it clears first. */
bool is_player_at_top_left_edge(struct object *object)
{
	bool at_edge = false;
	int pass = 0;

	game->player_past_leading_edge = 0u;
	for (pass = 0; pass < 2; pass++)
	{
		const int offset = 192 - 10 * pass;

		if (object->screen_y <= offset - (object->screen_x >> 1) || object->screen_x <= (int16_t)((offset - object->screen_y) * 2))
		{
			at_edge = true;
			if (pass == 1)
				game->player_past_leading_edge = 1u;
		}
	}
	return at_edge;
}

/* Whether object is on or below the line screen_y = screen_x / 2 + 96. It clears
   player_past_leading_edge, and its second pass takes the line 10 back, so both count from 10 before
   the line. */
bool is_player_at_bottom_left_edge(struct object *object)
{
	bool at_edge = false;
	int pass = 0;

	game->player_past_leading_edge = 0u;
	for (pass = 0; pass < 2; pass++)
	{
		const int offset = 96 - 10 * pass;

		if (object->screen_y >= (object->screen_x >> 1) + offset || object->screen_x <= (int16_t)((object->screen_y - offset) * 2))
		{
			at_edge = true;
			if (pass == 1)
				game->player_past_leading_edge = 1u;
		}
	}
	return at_edge;
}

/* Whether object's screen_x is at or right of push_edge_right; 10 past it also sets
   player_past_leading_edge. */
bool is_player_at_right_edge(struct object *object)
{
	const int16_t edge = game->push_edge_right;

	if (object->screen_x < edge)
		return false;
	if (edge + 10 <= object->screen_x)
		game->player_past_leading_edge = 1u;
	return true;
}

/* Whether object's screen_x is at or left of push_edge_left; 10 past it also sets
   player_past_leading_edge. */
bool is_player_at_left_edge(struct object *object)
{
	const int16_t edge = game->push_edge_left;

	if (edge < object->screen_x)
		return false;
	if (object->screen_x <= edge - 10)
		game->player_past_leading_edge = 1u;
	return true;
}

/* Whether object's screen_y is at or above push_edge_top; 10 past it also sets
   player_past_leading_edge. */
bool is_player_at_top_edge(struct object *object)
{
	const int16_t edge = game->push_edge_top;

	if (edge < object->screen_y)
		return false;
	if (object->screen_y <= edge - 10)
		game->player_past_leading_edge = 1u;
	return true;
}

/* Whether object's screen_y is at or below push_edge_bottom; 10 past it also sets
   player_past_leading_edge. */
bool is_player_at_bottom_edge(struct object *object)
{
	const int16_t edge = game->push_edge_bottom;

	if (object->screen_y < edge)
		return false;
	if (edge + 10 <= object->screen_y)
		game->player_past_leading_edge = 1u;
	return true;
}

/* From the signs of the section's direction: the quadrant of the scroll, the way the screen scrolls
   (scroll_way) and the screen edges players push in it (push_edge_left, _right, _top, _bottom;
   0xFFFF none). Hands back where the quadrant starts in sine_table. */
const int16_t *set_screen_push_edges(void)
{
	const int16_t direction_x = game->section_direction_x;
	const int16_t direction_y = game->section_direction_y;
	uint32_t quadrant = 0;

	if (direction_y >= 0)
		quadrant = direction_x >= 0 ? 0 : 1;
	else
		quadrant = direction_x < 0 ? 2 : 3;
	game->push_edge_top = 0xFFFFu;
	game->push_edge_bottom = 0xFFFFu;
	game->push_edge_right = 0xFFFFu;
	game->push_edge_left = 0xFFFFu;
	switch (quadrant)
	{
	case 0:
		game->scroll_way = PUSH_RIGHT;
		if (direction_y != 0)
		{
			game->push_edge_bottom = 136u;
			game->push_edge_top = 32u;
			game->scroll_way = PUSH_DOWN_RIGHT;
		}
		game->push_edge_right = 184u;
		game->push_edge_left = 64u;
		break;
	case 1:
		/* x is not 0 here, nor y in the next quadrant */
		game->scroll_way = PUSH_DOWN_LEFT;
		game->push_edge_left = 136u;
		game->push_edge_right = 256u;
		game->push_edge_bottom = 136u;
		game->push_edge_top = 32u;
		break;
	case 2:
		game->scroll_way = PUSH_UP_LEFT;
		game->push_edge_top = 88u;
		game->push_edge_bottom = 192u;
		game->push_edge_left = 136u;
		game->push_edge_right = 256u;
		break;
	case 3:
		game->scroll_way = PUSH_UP;
		if (direction_x != 0)
		{
			game->push_edge_right = 184u;
			game->push_edge_left = 64u;
			game->scroll_way = PUSH_UP_RIGHT;
		}
		game->push_edge_top = 88u;
		game->push_edge_bottom = 192u;
		break;
	}
	return sine_table + quadrant * 256;
}

/* Whether heading, a target_heading, is within a quarter turn either side of the middle of the scroll's
   quadrant (that of sine_entry in sine_table). Angles: 2048 a turn. */
bool is_player_facing_scroll(int16_t heading, const int16_t *sine_entry)
{
	const int16_t index = sine_entry - sine_table;
	int16_t turn = heading * 2;

	if (index < 256)
		return turn >= 256 && turn <= 1280;
	if (index < 512)
		return turn >= 768 && turn <= 1792;
	if (index < 768)
	{
		if (turn < 1280)
			turn += 2048;
		return turn <= 2304;
	}
	if (turn < 1792)
		turn += 2048;
	return turn <= 2816;
}

/* Looks through 256 entries of sine_table from sine_entry for the pair the section's y direction lies
   between: true with sine_entry left there, false after them; a direction straight along an axis
   (0x4000 or -0x4000, the other 0) is found at once. */
bool is_direction_in_quadrant(const int16_t **sine_entry)
{
	const int16_t direction_x = game->section_direction_x;
	const int16_t direction_y = game->section_direction_y;
	uint32_t i = 0;

	if (direction_y != 0)
	{
		if (direction_x == 0 && (direction_y == 0x4000 || direction_y == -0x4000))
			return true;
	}
	else if (direction_x == 0x4000 || direction_x == -0x4000)
		return true;
	for (i = 0; i < 256; i++)
	{
		if (((*sine_entry)[0] < direction_y) != ((*sine_entry)[1] < direction_y))
			return true;
		(*sine_entry)++;
	}
	return false;
}

/* SCROLL_SLOWING: scroll_speed - 1 each time scroll_mode_timer runs out (reloaded from
   scroll_mode_duration), down to 1; advances at scroll_speed. */
void scroll_slowing_down(void)
{
	game->scroll_mode_timer--;
	if (game->scroll_mode_timer == 0u && (int16_t)game->scroll_speed >= 2)
	{
		game->scroll_speed--;
		game->scroll_mode_timer = game->scroll_mode_duration;
	}
	scroll_at_scroll_speed();
}

/* SCROLL_SPEEDING_UP: advances at scroll_ramp_speed, + 1 each time scroll_mode_timer runs out (reloaded
   from scroll_mode_duration); once it has reached scroll_speed, SCROLL_AT_SPEED and scroll_ramp_speed 1,
   and that frame only set_camera_velocity at speed. Hands back the speed it ran at, which the climb at
   the end of stage 3 goes on with. */
uint32_t scroll_speeding_up(uint32_t speed)
{
	game->scroll_mode_timer--;
	if (game->scroll_mode_timer == 0u)
	{
		if ((int8_t)game->scroll_speed <= (int8_t)game->scroll_ramp_speed)
		{
			game->scroll_mode = SCROLL_AT_SPEED;
			game->scroll_ramp_speed = 1u;
			set_camera_velocity(speed);
			return speed;
		}
		game->scroll_ramp_speed++;
		game->scroll_mode_timer = game->scroll_mode_duration;
	}
	speed = game->scroll_ramp_speed;
	advance_scroll_unless_ended(speed);
	return speed;
}

/* SCROLL_AT_SPEED: advance_scroll_unless_ended at scroll_speed. */
void scroll_at_scroll_speed(void)
{
	advance_scroll_unless_ended(game->scroll_speed);
}

/* advance_scroll, unless scroll_ended is set. */
void advance_scroll_unless_ended(uint32_t speed)
{
	if (game->scroll_ended >= 0)
		advance_scroll(speed);
}

/* move_camera_along_path by speed; once scroll_position reaches the section's end the next section
   starts: scroll_speed, follow_base_speed, the x and y limits, the next step of the scroll modes, the
   direction and the end, back_edge_frames 0. Then set_camera_velocity. */
void advance_scroll(uint32_t speed)
{
	const int16_t *limits = NULL;
	const int16_t *directions_x = NULL, *directions_y = NULL;
	const uint8_t *speeds = NULL;

	move_camera_along_path(speed);
	if (game->scroll_position >= game->section_end_list[0])
	{
		game->back_edge_frames = 0u;
		speeds = game->section_speed_list;
		game->scroll_speed = speeds[0];
		game->section_speed_list = speeds + 1;
		speeds = game->follow_base_speed_list;
		game->follow_base_speed = speeds[0];
		game->follow_base_speed_list = speeds + 1;
		limits = game->section_limit_y_list;
		game->section_limit_y = limits[0];
		game->section_limit_y_list = limits + 1;
		limits = game->section_limit_x_list;
		game->section_limit_x = limits[0];
		game->section_limit_x_list = limits + 1;
		set_scroll_mode_step(game->scroll_mode_script);
		directions_x = game->section_direction_x_list;
		directions_y = game->section_direction_y_list;
		game->section_direction_x = directions_x[0];
		game->section_direction_y = directions_y[0];
		game->section_direction_x_list = directions_x + 1;
		game->section_direction_y_list = directions_y + 1;
		game->section_end_list = game->section_end_list + 1;
	}
	set_camera_velocity(speed);
}

/* The camera's velocity: the section's direction times speed's low half; a shake's length and wave 512,
   update_camera_with_shake, then (unless scroll_ended) update_background_scroll. */
void set_camera_velocity(uint32_t speed)
{
	set_velocity_along_section(speed);
	game->camera_shake_length = 512u;
	game->camera_shake_wave = 512u;
	update_camera_with_shake();
	if (game->scroll_ended >= 0)
		update_background_scroll();
}

/* The scrolls of the middle, far and front layers; then follow_base_speed is forced to 16 once scroll_position
   reaches the first position of the stage's stage_fast_scroll_ranges list past the current section's
   start. */
void update_background_scroll(void)
{
	const uint16_t *range = NULL;
	uint16_t section_start = 0;

	update_middle_layer_scroll();
	update_far_layer_scroll();
	update_front_layer_scroll();
	range = stage_list(stage_fast_scroll_ranges_data);
	section_start = game->section_end_list[-1];
	while (*range != 0xFFFFu && *range <= section_start)
		range++;
	if (*range != 0xFFFFu && game->scroll_position >= *range)
		game->follow_base_speed = 16u;
}

/* The ground layer's scroll from the camera's pixels, kept within its pages (x & 0x3FF, y & 0x1FF). */
static void set_ground_layer_scroll_wrapped(void)
{
	game->ground_layer_scroll_x_int = game->camera_x_pixels & 0x3FFu;
	game->ground_layer_scroll_y_int = game->camera_y_pixels & 0x1FFu;
}

/* The camera climbing straight up by speed, with no limit, the ground layer following it. */
static void climb_camera(uint32_t speed)
{
	game->section_limit_y = -1;
	game->section_direction_y = -0x4000;
	game->section_direction_x = 0;
	advance_camera_y(speed);
	update_camera_view();
	set_ground_layer_scroll_wrapped();
}

/* The camera's velocity: the section's direction times speed. */
static void set_velocity_along_section(uint16_t speed)
{
	game->camera_velocity_x = game->section_direction_x * speed;
	game->camera_velocity_y = game->section_direction_y * speed;
}

/* The climb at the end of stage 3's scroll, with the camera's velocity. */
static void climb_at_end(uint32_t speed)
{
	climb_camera(speed);
	set_velocity_along_section(speed);
}

/* stage_03_end_step */
enum stage_03_end
{
	STAGE_03_END_SPEEDING_UP,
	STAGE_03_END_CLIMBING,
	STAGE_03_END_SLOWING,
	STAGE_03_END_STOPPED,
	STAGE_03_END_SPEEDING_UP_2,
};

/* The cells the scripts of stage 3's end write, from the first of page 0 on: kept in the script dictionary.
   Their addresses fall inside a command of the tile sets' scripts (the last run of cells of three of them), so
   that is all they come to; the second one also fills 4 cells with 0x0D. */
static void write_dictionary_cells(const uint8_t *codes, uint32_t count, uint32_t blank_cells)
{
	video_cell_place cell = video_cell_numbered(0);
	uint32_t i = 0;

	for (i = 0; i < count; i++)
	{
		video_tile_word(cell, game->layer_script_words[codes[i]]);
		video_cell_right(&cell);
	}
	for (i = 0; i < blank_cells; i++)
	{
		video_tile_word(cell, 0x0Du);
		video_cell_right(&cell);
	}
}

/* The first frame of stage 3's end: its cells and the ground layer's pages, the climb speeding up. */
static void start_stage_03_end(void)
{
	static const uint8_t first_codes[] = { 3 }, second_codes[] = { 2, 47, 0 };

	write_dictionary_cells(first_codes, 1, 0);
	write_dictionary_cells(second_codes, 3, 4);
	game->ground_layer_pages[0] = 0x202u;
	game->ground_layer_pages[1] = 0x202u;
	game->scroll_mode_timer = 60;
	game->scroll_mode_duration = game->scroll_mode_timer;
	game->scroll_mode = SCROLL_SPEEDING_UP;
	game->scroll_speed = 25u;
	game->stage_03_end_step = STAGE_03_END_SPEEDING_UP;
	game->stage_03_end_timer = 120;
	game->stage_03_end_frames = 0u;
}

/* The climb's last screen: the camera back to the top, its cell and pages, speeding up again. */
static void start_stage_03_last_climb(void)
{
	static const uint8_t codes[] = { 3 };

	game->camera_y = 0x10000;
	write_dictionary_cells(codes, 1, 0);
	game->ground_layer_pages[0] = 0x200u;
	game->ground_layer_pages[1] = 0x202u;
	game->stage_03_end_step++;
	game->scroll_mode_timer = 5;
	game->scroll_mode_duration = game->scroll_mode_timer;
	game->scroll_mode = SCROLL_SPEEDING_UP;
	game->scroll_speed = 25u;
}

/* The scroll is over; only stage 3 goes on, by stage_03_end_step: the camera climbs straight up, sped up
   to run at 37 for 120 frames, then on a last screen it speeds up again, slows to a stop and the players
   are sent off while the end pillar spawns. speed's high half is the caller's, which the changes of its
   low half keep. */
void update_scroll_at_end(uint32_t speed)
{
	game->scroll_ended = -1;
	if (game->stage != 3u)
		return;
	if (game->stage_03_end_started == 0u)
	{
		game->stage_03_end_started++;
		start_stage_03_end();
	}
	switch (game->stage_03_end_step)
	{
	case STAGE_03_END_SPEEDING_UP:
	case STAGE_03_END_SPEEDING_UP_2:
		game->stage_03_end_frames++;
		speed = scroll_speeding_up(speed);
		if (game->scroll_mode == SCROLL_AT_SPEED)
		{
			speed = (speed & 0xFFFF0000u) | 37u;
			game->scroll_speed = 37u;
			game->stage_03_end_step++;
		}
		climb_at_end(speed);
		break;
	case STAGE_03_END_CLIMBING:
		game->stage_03_end_frames++;
		speed = (speed & 0xFFFF0000u) | game->scroll_speed;
		game->stage_03_end_timer--;
		if (game->stage_03_end_timer <= 0)
			start_stage_03_last_climb();
		climb_at_end(speed);
		break;
	case STAGE_03_END_SLOWING:
		game->stage_03_end_frames++;
		scroll_slowing_down();
		if ((int16_t)game->scroll_speed > 1)
			climb_at_end(game->scroll_speed);
		else
		{
			game->scroll_speed = 0u;
			game->stage_03_end_step++;
			game->all_players_path_request = 35u;
			spawn_stage_03_end_pillar();
		}
		break;
	case STAGE_03_END_STOPPED:
		game->camera_velocity_x = 0;
		game->camera_velocity_y = 0;
		break;
	}
}

/* Unused: once per stage view (debug_sprite_spawned), an object with handler debug_sprite_mover_update
   */
void spawn_debug_sprite_mover(void)
{
	struct object *mover = NULL;

	if (game->debug_sprite_spawned != 0u)
		return;
	mover = allocate_object_outside_loop();
	if (mover != NULL)
	{
		mover->handler = debug_sprite_mover_update;
		game->debug_sprite_spawned++;
	}
}

/* Unused: the debug sprite's handler: sprite 0x8DB8 (palette 0x130, layer 50) at debug_sprite_x,
   debug_sprite_y; held 1P jump and 1P start move it right and left, 2P jump and input bit 25 down and
   up, a pixel a frame; the two are shown in hex at text cells (3,22) and (8,22). */
void debug_sprite_mover_update(void)
{
	current_object->screen_x = game->debug_sprite_x;
	current_object->screen_y = game->debug_sprite_y;
	current_object->sprite_layer = 50u;
	current_object->sprite_frame = 0x8DB8u;
	current_object->sprite_palette = 0x130u;
	current_object->sprite_flags = 0u;
	current_object->sprite_scale = 0x100;
	queue_sprite_in_layer();
	if ((game->input_ports_active & INPUT_1P_JUMP) != 0u)
		game->debug_sprite_x++;
	if ((game->input_ports_active & INPUT_1P_START) != 0u)
		game->debug_sprite_x--;
	if ((game->input_ports_active & INPUT_2P_JUMP) != 0u)
		game->debug_sprite_y++;
	if ((game->input_ports_active & INPUT_BIT_25) != 0u)
		game->debug_sprite_y--;
	draw_hex_4(game->debug_sprite_x, 0x200u, video_text_cell(3, 22));
	draw_hex_4(game->debug_sprite_y, 0x200u, video_text_cell(8, 22));
}

/* init_stage_view for every stage but 17 (unused_scroll_flag set first, which init_stage_view clears);
   stage 17 only clears ending_scene_step. */
void start_stage_view(void)
{
	if (game->stage != 17u)
	{
		game->unused_scroll_flag = 1u;
		init_stage_view();
	}
	else
		game->ending_scene_step = 0u;
}

/* stage_05_switch_step; -1 once switched */
enum stage_05_switch
{
	SWITCH_BLEND,
	SWITCH_FADE_OUT,
	SWITCH_BUILD,
	SWITCH_FADE_IN,
	SWITCH_BLEND_2,
};

/* Stage 5's switch to stage 0's view by stage_05_switch_step: every layer blended, a fade to black,
   stage 0's tile layers (coast, horizon, sky, city, tower top) with the camera at 3968,1648 and the other three layers
   scrolled as stage 0's, a fade in from black; then scroll_position 24154, stage 0, blending off and
   stage_05_switch_step -1. */
void run_stage_05_switch(void)
{
	switch (game->stage_05_switch_step)
	{
	case SWITCH_BLEND:
	case SWITCH_BLEND_2:
		set_every_layer_blending(true);
		game->stage_05_switch_step++;
		break;
	case SWITCH_FADE_OUT:
		game->fade_kind = FADE_TO_BLACK;
		update_fade();
		if (game->fade_kind < 0)
		{
			game->stage_05_switch_step++;
			game->fade_step = 0u;
		}
		break;
	case SWITCH_BUILD:
		video_planes_show(VIDEO_OUTSIDE_PLANE_0 | VIDEO_OUTSIDE_PLANE_1);
		video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_TEXT | VIDEO_PLANE_BITMAP);
		run_layer_script(stage_00_coast_script_data);
		run_layer_script(stage_00_horizon_script_data);
		run_layer_script(blue_sky_script_data);
		run_layer_script(aerial_city_script_data);
		run_layer_script(stage_00_tower_top_page_1_script_data);
		run_layer_script(stage_00_tower_top_page_3_script_data);
		run_layer_script(stage_00_tower_top_page_0_script_data);
		run_layer_script(stage_00_tower_top_page_2_script_data);
		game->far_layer_pages[0] = 0x707u;
		game->far_layer_pages[1] = 0x707u;
		game->camera_x = 0xF800000;
		game->camera_y = 0x6700000;
		update_camera_view();
		set_ground_layer_scroll_wrapped();
		game->stage = 0u;
		update_background_scroll();
		game->stage = 5u;
		video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_3 | VIDEO_PLANE_TEXT);
		game->stage_05_switch_step++;
		break;
	case SWITCH_FADE_IN:
		game->fade_kind = FADE_FROM_BLACK;
		update_fade();
		if (game->fade_kind < 0)
		{
			game->stage_05_switch_step = -1;
			game->scroll_position = 24154u;
			game->stage = 0u;
			set_every_layer_blending(false);
			set_far_layer_page_5_flags();
			game->loaded_tile_sets = STAGE_05_SWITCHED_TILE_SETS;
		}
		break;
	}
}

/* The mixer's colour offsets a fade goes between */
enum colour_offset
{
	OFFSET_NONE = 0,
	OFFSET_WHITE = 31,
	OFFSET_BLACK = 32,
	OFFSET_NEARLY_NONE = 63, /* from black: one below none */
};

/* The offsets at the fade's start and the way they go. */
static void start_fade(void)
{
	game->fade_kind &= 3;
	switch (game->fade_kind)
	{
	case FADE_TO_BLACK:
		set_colour_offsets(OFFSET_NEARLY_NONE);
		game->fade_delta = -game->fade_speed;
		break;
	case FADE_FROM_WHITE:
		set_colour_offsets(OFFSET_WHITE);
		game->fade_delta = -game->fade_speed;
		break;
	case FADE_FROM_BLACK:
		set_colour_offsets(OFFSET_BLACK);
		game->fade_delta = game->fade_speed;
		break;
	case FADE_TO_WHITE:
		set_colour_offsets(OFFSET_NONE);
		game->fade_delta = game->fade_speed;
		break;
	}
	game->fade_delay = 1u;
	game->fade_step++;
}

/* The fade's end: the offsets held at it and the next step. */
static void end_fade_at(uint16_t offset)
{
	game->fade_step++;
	set_colour_offsets(offset);
}

/* A step of the offsets, and the fade's end once they reach it. */
static void step_fade(void)
{
	game->color_offset_red += game->fade_delta;
	game->color_offset_blue += game->fade_delta;
	game->color_offset_green += game->fade_delta;
	switch (game->fade_kind)
	{
	case FADE_TO_BLACK:
	case 4:
		if ((int16_t)game->color_offset_red <= OFFSET_BLACK)
			end_fade_at(OFFSET_BLACK);
		break;
	case FADE_FROM_WHITE:
		if ((int16_t)game->color_offset_red <= OFFSET_NONE)
			end_fade_at(OFFSET_NONE);
		break;
	case FADE_FROM_BLACK:
		if ((int16_t)game->color_offset_red >= OFFSET_NEARLY_NONE)
			end_fade_at(OFFSET_NEARLY_NONE);
		break;
	case FADE_TO_WHITE:
		if ((int16_t)game->color_offset_red >= OFFSET_WHITE)
			end_fade_at(OFFSET_WHITE);
		break;
	}
}

/* One step of a fade of the mixer's colour offsets by fade_kind, fade_speed a frame; fade_step 0 sets the
   start, and fade_kind is -1 the frame after the end. */
void update_fade(void)
{
	switch (game->fade_step)
	{
	case FADE_STEP_SET_UP:
	case FADE_STEP_SET_UP_2:
		start_fade();
		return;
	case FADE_STEP_RUN:
		game->fade_delay--;
		if (game->fade_delay != 0u)
			return;
		game->fade_delay = 1u;
		step_fade();
		return;
	case FADE_STEP_END:
		game->fade_kind = -1;
		return;
	}
	unreachable();
}

/* A frame of the climb: the timer, the camera at scroll_speed and the background. */
static void climb_stage_00_exit(void)
{
	game->stage_00_exit_timer++;
	climb_camera(game->scroll_speed);
	update_background_scroll();
}

/* stage_00_exit_step */
enum stage_00_exit
{
	EXIT_TOWER_WALL,
	EXIT_TOWER_BEAMS,
	EXIT_CLIMB,
	EXIT_CLIMB_PAGES_1,
	EXIT_CLIMB_PAGES_2,
	EXIT_CLIMB_SLOWING,
	EXIT_WHITEN,
	EXIT_WHITE,
	EXIT_ZOOM_SET_UP,
	EXIT_ZOOM_IN,
	EXIT_ZOOM_ON,
	EXIT_CLIMB_2,
};

/* the ground and middle layers' zoom = 0x2000000 / stage_00_exit_zoom >> 8. */
static void zoom_stage_00_exit(void)
{
	uint16_t zoom = divide_s32(0x2000000u, game->stage_00_exit_zoom) >> 8;

	video_plane_zoom_x(0u, zoom);
	video_plane_zoom_y(0u, zoom);
	video_plane_zoom_x(1u, zoom);
	video_plane_zoom_y(1u, zoom);
}

/* Whether the ground layer's y scroll is within the 8 pixels from line on. */
static bool is_stage_00_exit_at_line(uint16_t line)
{
	return (uint16_t)(game->ground_layer_scroll_y_int - line) < 8;
}

/* The first part of the climb: the tower wall script as the ground layer's y scroll passes 32, then the beam
   scripts, new pages and blending as it passes 246. The scripts start at dest. */
static void reveal_stage_00_exit_tower(void)
{
	if (game->stage_00_exit_step == EXIT_TOWER_WALL)
	{
		game->scroll_speed = 53u;
		if (is_stage_00_exit_at_line(32))
		{
			run_layer_script(stage_00_exit_tower_wall_script_data);
			run_layer_script(clear_tile_page_03_script_data);
			game->stage_00_exit_step++;
		}
	}
	if (game->stage_00_exit_step < EXIT_CLIMB && is_stage_00_exit_at_line(246))
	{
		game->ground_layer_pages[0] = 0x202u;
		game->ground_layer_pages[1] = 0x202u;
		run_layer_script(stage_00_exit_beam_script_data);
		run_layer_script(stage_00_exit_beam_end_script_data);
		game->mixer_text_blend &= ~MIXER_LAYER_BLENDED;
		game->mixer_ground_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_middle_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_front_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_far_layer_blend |= MIXER_LAYER_BLENDED;
		game->mixer_bitmap_blend &= ~MIXER_LAYER_BLENDED;
		game->mixer_sprite_control |= MIXER_SPRITES_BLENDED;
		set_colour_offsets(0u);
		game->stage_00_exit_step++;
	}
}

/* The fade to white as the camera climbs, a step every 5 frames; once white, the zoom centres and the ground layer
   and the middle layer hidden. */
static void whiten_stage_00_exit(void)
{
	clamp_colour_offsets();
	game->stage_00_exit_delay++;
	if (game->stage_00_exit_delay != 5u)
	{
		climb_stage_00_exit();
		return;
	}
	game->stage_00_exit_delay = 0u;
	game->color_offset_red++;
	game->color_offset_blue++;
	game->color_offset_green++;
	game->scroll_speed--;
	if ((int16_t)game->scroll_speed <= 2)
		game->scroll_speed = 2u;
	if (game->color_offset_red < 0x1F)
	{
		climb_stage_00_exit();
		return;
	}
	game->ground_layer_scroll_y_int = 88u;
	game->ground_layer_scroll_x_int = 184u;
	game->middle_layer_scroll_y_int = 88u;
	game->middle_layer_scroll_x_int = 184u;
	game->ground_layer_center_x = 160u;
	game->ground_layer_center_y = 144u;
	game->middle_layer_center_x = 160u;
	game->middle_layer_center_y = 144u;
	video_planes_hide(VIDEO_PLANE_0);
	video_planes_hide(VIDEO_PLANE_1);
	game->stage_00_exit_step++;
}

/* Sets up the zoom in: the ground and middle layers back on new pages, scripts from dest. */
static void start_stage_00_exit_zoom(void)
{
	video_planes_show(VIDEO_PLANE_0);
	video_planes_show(VIDEO_PLANE_1);
	video_planes_hide(VIDEO_PLANE_3);
	video_mode_set(VIDEO_MODE_PLANE_2_OFF);
	video_mode_set(VIDEO_MODE_PLANE_3_OFF);
	video_mode_set(VIDEO_MODE_ZOOM_Y_APART);
	video_plane_zoom_x(0u, 0x100u);
	video_plane_zoom_y(0u, 0x100u);
	video_plane_zoom_x(1u, 0x100u);
	video_plane_zoom_y(1u, 0x100u);
	run_layer_script(stage_00_exit_zoom_page_0_script_data);
	run_layer_script(stage_00_exit_zoom_page_1_script_data);
	run_layer_script(stage_00_exit_zoom_page_2_script_data);
	video_backdrop_colour(0x1356u);
	game->ground_layer_pages[0] = 0x200u;
	game->ground_layer_pages[1] = 0x202u;
	game->middle_layer_pages[0] = 0x201u;
	game->middle_layer_pages[1] = 0x202u;
	game->stage_00_exit_step++;
	game->stage_00_exit_zoom = 0x200u;
}

/* The zoom in as the colours come back, a step every 3 frames. */
static void zoom_in_stage_00_exit(void)
{
	game->stage_00_exit_zoom--;
	zoom_stage_00_exit();
	clamp_colour_offsets();
	game->stage_00_exit_delay++;
	if (game->stage_00_exit_delay != 3u)
	{
		update_background_scroll();
		return;
	}
	game->stage_00_exit_delay = 0u;
	game->color_offset_red--;
	game->color_offset_blue--;
	game->color_offset_green--;
	if (game->color_offset_red != 0u)
		update_background_scroll();
	else
		game->stage_00_exit_step++;
}

/* Stage 0's exit by stage_00_exit_step: the camera climbs straight up at scroll_speed (53, later down
   to 2), the tower wall and beam scripts running and pages changing with stage_00_exit_timer; a fade to
   white; then the ground and middle layers zoom in on new pages (0x2000000 / stage_00_exit_zoom >> 8) as colours come
   back. The scripts start at dest. */
void update_stage_00_exit_scene(void)
{
	if (game->stage_00_exit_step < EXIT_CLIMB)
		reveal_stage_00_exit_tower();
	switch (game->stage_00_exit_step)
	{
	case EXIT_TOWER_WALL:
	case EXIT_TOWER_BEAMS:
	case EXIT_CLIMB:
	case EXIT_CLIMB_2:
		if (game->stage_00_exit_timer >= 140)
		{
			game->ground_layer_pages[0] = 0x100u;
			game->ground_layer_pages[1] = 0x302u;
			game->stage_00_exit_step++;
		}
		else
			climb_stage_00_exit();
		break;
	case EXIT_CLIMB_PAGES_1:
		if (game->stage_00_exit_timer >= 160)
		{
			game->ground_layer_pages[0] = 0x100u;
			game->ground_layer_pages[1] = 0x303u;
			game->stage_00_exit_step++;
		}
		else
			climb_stage_00_exit();
		break;
	case EXIT_CLIMB_PAGES_2:
		if (game->stage_00_exit_timer >= 175)
		{
			game->ground_layer_pages[0] = 0x303u;
			game->ground_layer_pages[1] = 0x303u;
			game->stage_00_exit_step++;
		}
		else
			climb_stage_00_exit();
		break;
	case EXIT_CLIMB_SLOWING:
		game->scroll_speed--;
		if ((int16_t)game->scroll_speed <= 2)
			game->scroll_speed = 2u;
		if (game->stage_00_exit_timer >= 210)
			game->stage_00_exit_step++;
		else
			climb_stage_00_exit();
		break;
	case EXIT_WHITEN:
		whiten_stage_00_exit();
		break;
	case EXIT_WHITE:
		game->ground_layer_pages[0] = 0x505u;
		game->ground_layer_pages[1] = 0x606u;
		game->video_layer_opaque_shadow = 0xBu;
		game->stage_00_exit_step++;
		break;
	case EXIT_ZOOM_SET_UP:
		start_stage_00_exit_zoom();
		break;
	case EXIT_ZOOM_IN:
		zoom_in_stage_00_exit();
		break;
	case EXIT_ZOOM_ON:
		update_background_scroll();
		if ((int16_t)game->stage_00_exit_zoom < 0x42)
			game->stage_00_exit_zoom = 0x42u;
		game->stage_00_exit_zoom--;
		zoom_stage_00_exit();
		break;
	}
}

/* Masks color_offset_red, _blue and _green to 0-0x1F. */
void clamp_colour_offsets(void)
{
	game->color_offset_red &= 0x1Fu;
	game->color_offset_blue &= 0x1Fu;
	game->color_offset_green &= 0x1Fu;
}

/* update_camera_view, then while camera_shake_active every other frame the view's y moves by sine_table
   at camera_shake_wave + camera_shake_step bytes (up to 8 pixels), the step going up 10 a frame
   until camera_shake_length ends the shake; the ground layer's scroll follows. */
void update_camera_with_shake(void)
{
	uint32_t shaken_y = 0;
	const int16_t *wave = NULL;

	update_camera_view();
	if (game->camera_shake_active == 0u)
		return;
	if (game->camera_shake_phase == 0u || game->camera_shake_phase == 2u)
		game->camera_shake_phase++;
	game->camera_shake_base_y = (uint32_t)game->camera_y_pixels << 16;
	game->camera_shake_frame++;
	wave = record_at(sine_table_data, game->camera_shake_wave + game->camera_shake_step);
	game->camera_shake_step += 10;
	shaken_y = *wave * 32 + game->camera_shake_base_y;
	if ((game->camera_shake_frame & 1u) != 0u)
		shaken_y = game->camera_shake_base_y;
	update_camera_view_y(shaken_y);
	set_ground_layer_scroll_from_camera();
	if ((int16_t)game->camera_shake_length <= (int16_t)game->camera_shake_step)
	{
		game->camera_shake_active = 0u;
		game->camera_shake_frame = 0u;
		game->camera_shake_frame_pad = 0u;
		game->camera_shake_step = 0u;
		game->camera_shake_phase = 0u;
	}
}

/* The ground layer's scroll from the camera's pixels (x & 0x3FF, y & 0x1FF) and the camera's place in the stage's
   block map: tile_block_column = camera_x_pixels / 512, tile_block_row = camera_y_pixels / 256 *
   stage_block_map_width. */
void CONSOLE_ORIGINAL(set_ground_layer_scroll_from_camera)(void)
{
	set_ground_layer_scroll_wrapped();
	game->tile_block_column = game->camera_x_pixels >> 9;
	game->tile_block_row = (game->camera_y_pixels >> 8) * game->stage_block_map_width;
}

/* camera_x_pixels and camera_y_pixels from camera_x/_y's whole parts, view_x/_y from them minus
   view_offset_x/_y. */
void update_camera_view(void)
{
	game->camera_x_pixels = game->camera_x >> 16;
	game->view_x = game->camera_x_pixels - game->view_offset_x;
	update_camera_view_y(game->camera_y);
}

/* camera_y_pixels from y's whole part (16.16) and view_y = it minus view_offset_y. */
void update_camera_view_y(uint32_t y)
{
	game->camera_y_pixels = y >> 16;
	game->view_y = game->camera_y_pixels - game->view_offset_y;
}

/* The end of move_camera_along_path: scroll_position + speed past the section end also stops the scroll,
   then the camera moves the ways camera_limits_reached leaves. */
static void move_camera_by_limits(uint32_t speed)
{
	if (game->section_end_list[0] < (uint16_t)(game->scroll_position + speed))
		game->camera_limits_reached |= LIMIT_SECTION_END;
	switch (game->camera_limits_reached)
	{
	case 0:
		advance_camera_scroll_x_y(speed);
		break;
	case LIMIT_SECTION_END:
		advance_camera_x_y(speed);
		break;
	case LIMIT_CAMERA_X:
		advance_camera_y_scroll(speed);
		break;
	case LIMIT_SECTION_END | LIMIT_CAMERA_X:
		advance_camera_y(speed);
		break;
	case LIMIT_CAMERA_Y:
		advance_camera_x_scroll(speed);
		break;
	case LIMIT_SECTION_END | LIMIT_CAMERA_Y:
		advance_camera_x(speed);
		break;
	case LIMIT_CAMERA_X | LIMIT_CAMERA_Y:
		advance_scroll_position(speed);
		break;
	case LIMIT_SECTION_END | LIMIT_CAMERA_X | LIMIT_CAMERA_Y:
		snap_camera_to_section_end();
		break;
	}
}

/* Whether next, a place from the camera's origin, passes the section's limit, the way its limits run
   (the two before the next one of the list). */
static bool passes_section_limit(const int16_t *next_limits, int16_t limit, int16_t next)
{
	if (next_limits[-2] < next_limits[-1])
		return limit <= next;
	return next <= limit;
}

/* The place from origin that moving place (16.16) by direction * speed reaches. */
static int16_t next_place(int32_t place, int32_t direction, uint32_t speed, uint16_t origin)
{
	return ((int32_t)(direction * speed + place) >> 16) - origin;
}

/* Moves the camera along the section by speed: camera_x/_y by section_direction_x/_y * speed unless that
   passes section_limit_x/_y (from the origin, the way the limits run), scroll_position unless it
   passes the section end; camera_limits_reached keeps which stopped (all three:
   snap_camera_to_section_end). */
void move_camera_along_path(uint32_t speed)
{
	int16_t next = 0;

	game->camera_limits_reached = 0u;
	if (game->section_direction_y == 0)
		game->camera_limits_reached |= LIMIT_CAMERA_Y;
	else
	{
		next = next_place(game->camera_y, game->section_direction_y, speed, game->camera_origin_y);
		if (passes_section_limit(game->section_limit_y_list, game->section_limit_y, next))
			game->camera_limits_reached |= LIMIT_CAMERA_Y;
	}
	if (game->section_direction_x == 0)
		game->camera_limits_reached |= LIMIT_CAMERA_X;
	else
	{
		next = next_place(game->camera_x, game->section_direction_x, speed, game->camera_origin_x);
		if (passes_section_limit(game->section_limit_x_list, game->section_limit_x, next))
			game->camera_limits_reached |= LIMIT_CAMERA_X;
	}
	move_camera_by_limits(speed);
}

/* advance_scroll_position, advance_camera_x and advance_camera_y by speed: the scroll and the camera
   both go on. */
void advance_camera_scroll_x_y(uint32_t speed)
{
	advance_scroll_position(speed);
	advance_camera_x(speed);
	advance_camera_y(speed);
}

/* advance_camera_x and advance_camera_y by speed (scroll_position at the section's end). */
void advance_camera_x_y(uint32_t speed)
{
	advance_camera_x(speed);
	advance_camera_y(speed);
}

/* advance_camera_y and advance_scroll_position by speed (the camera's x at its limit). */
void advance_camera_y_scroll(uint32_t speed)
{
	advance_camera_y(speed);
	advance_scroll_position(speed);
}

/* camera_y += section_direction_y * speed. */
void advance_camera_y(uint32_t speed)
{
	game->camera_y += game->section_direction_y * speed;
}

/* advance_camera_x and advance_scroll_position by speed (the camera's y at its limit). */
void advance_camera_x_scroll(uint32_t speed)
{
	advance_camera_x(speed);
	advance_scroll_position(speed);
}

/* camera_x += section_direction_x * speed. */
void advance_camera_x(uint32_t speed)
{
	game->camera_x += game->section_direction_x * speed;
}

/* scroll_position += speed. */
void advance_scroll_position(uint16_t speed)
{
	game->scroll_position += speed;
}

/* The 16.16 camera place of a section's limit, counted from the stage's origin. */
static uint32_t place_from_origin(int16_t limit, uint16_t origin)
{
	return (uint32_t)(uint16_t)(limit + origin) << 16;
}

/* Puts the camera at the section's x and y limits and scroll_position at the section's end. */
void snap_camera_to_section_end(void)
{
	game->camera_x = place_from_origin(game->section_limit_x_list[-1], game->camera_origin_x);
	game->camera_y = place_from_origin(game->section_limit_y_list[-1], game->camera_origin_y);
	game->scroll_position = game->section_end_list[0];
}

/* Unused: the scroll skip panel's frame. Closed (scroll_skip_open 0), it opens while service and 2P
   start are held: scroll_skip_last_point for the stage, stage_start_section 13, armed flags cleared, the
   panel printed. Open: scroll_skip_draw_values, scroll_skip_next_point, scroll_skip_previous_point,
   scroll_skip_check_call, scroll_skip_check_exit. */
void run_scroll_skip_mode(void)
{
	if (game->scroll_skip_open == 0u)
	{
		if ((game->input_ports_active & (INPUT_SERVICE | INPUT_2P_START)) != (INPUT_SERVICE | INPUT_2P_START))
			return;
		game->scroll_skip_last_point = scroll_skip_last_points[game->stage];
		game->stage_start_section = 13u;
		game->scroll_skip_value_index = 0u;
		game->scroll_skip_next_armed = 0u;
		game->scroll_skip_back_armed = 0u;
		game->scroll_skip_exit_armed = 0u;
		game->scroll_skip_call_armed = 0u;
		game->scroll_skip_open = 1u;
		draw_text_list(scroll_skip_panel_text_data);
	}
	scroll_skip_draw_values();
	scroll_skip_next_point();
	scroll_skip_previous_point();
	scroll_skip_check_call();
	scroll_skip_check_exit();
}

/* Unused: "NEXT:1P JUMP": 1P jump pressed after a release (scroll_skip_next_armed) adds 1 to
   stage_start_section, which is kept at most scroll_skip_last_point; nothing while both jumps are held. */
void scroll_skip_next_point(void)
{
	const uint32_t held_buttons = game->input_ports_active & (INPUT_1P_JUMP | INPUT_2P_JUMP);

	if (held_buttons != (INPUT_1P_JUMP | INPUT_2P_JUMP))
	{
		if ((held_buttons & INPUT_1P_JUMP) == 0u)
			game->scroll_skip_next_armed = 1u;
		else if (game->scroll_skip_next_armed != 0u)
		{
			game->stage_start_section++;
			game->scroll_skip_next_armed = 0u;
		}
	}
	if (game->scroll_skip_last_point < (int16_t)game->stage_start_section)
		game->stage_start_section = game->scroll_skip_last_point;
}

/* Unused: "BACK:2P JUMP": 2P jump pressed after a release (scroll_skip_back_armed) takes 1 off
   stage_start_section, not below 0; nothing while both jumps are held. */
void scroll_skip_previous_point(void)
{
	const uint32_t held_buttons = game->input_ports_active & (INPUT_1P_JUMP | INPUT_2P_JUMP);

	if (held_buttons != (INPUT_1P_JUMP | INPUT_2P_JUMP))
	{
		if ((held_buttons & INPUT_2P_JUMP) == 0u)
			game->scroll_skip_back_armed = 1u;
		else if (game->scroll_skip_back_armed != 0u)
		{
			game->stage_start_section--;
			game->scroll_skip_back_armed = 0u;
		}
	}
	if ((int16_t)game->stage_start_section < 0)
		game->stage_start_section = 0u;
}

/* Unused: "EXIT:2P START": 2P start pressed after a release (scroll_skip_exit_armed) closes the panel
   (scroll_skip_open 0, blanks printed over it); nothing while both starts are held. */
void scroll_skip_check_exit(void)
{
	const uint32_t held_buttons = game->input_ports_active & (INPUT_1P_START | INPUT_2P_START);

	if (held_buttons == (INPUT_1P_START | INPUT_2P_START))
		return;
	if ((held_buttons & INPUT_2P_START) == 0u)
		game->scroll_skip_exit_armed = 1u;
	else if (game->scroll_skip_exit_armed != 0u)
	{
		game->scroll_skip_open = 0u;
		draw_text_list(scroll_skip_blank_text_data);
		game->scroll_skip_exit_armed = 0u;
	}
}

/* Unused: "CALL:1P START": 1P start pressed after a release (scroll_skip_call_armed) moves the camera to
   stage_start_section (move_camera_to_start_section), every frame while it stays held, as the flag is
   not cleared; nothing while both starts are held. */
void scroll_skip_check_call(void)
{
	const uint32_t held_buttons = game->input_ports_active & (INPUT_1P_START | INPUT_2P_START);

	if (held_buttons == (INPUT_1P_START | INPUT_2P_START))
		return;
	if ((held_buttons & INPUT_1P_START) == 0u)
		game->scroll_skip_call_armed = 1u;
	else if (game->scroll_skip_call_armed != 0u)
		move_camera_to_start_section();
}

/* Puts the camera and the scroll at the start of section stage_start_section of the stage's tables, as
   init_stage_view does for the first: the camera at the section's start, its x and y limits and
   direction, scroll_position at its start and its end next, scroll_speed, follow_base_speed and its
   scroll mode. Then update_camera_view. */
void move_camera_to_start_section(void)
{
	const uint32_t section = game->stage_start_section;
	const int16_t *limits_x = NULL, *limits_y = NULL;
	const int16_t *directions_x = NULL, *directions_y = NULL;
	const uint16_t *ends = NULL;
	const uint8_t *speeds = NULL;

	limits_x = (const int16_t *)stage_list(stage_section_limits_x_data) + section;
	limits_y = (const int16_t *)stage_list(stage_section_limits_y_data) + section;
	game->camera_x = place_from_origin(limits_x[0], game->camera_origin_x);
	game->camera_y = place_from_origin(limits_y[0], game->camera_origin_y);
	game->section_limit_x = limits_x[1];
	game->section_limit_y = limits_y[1];
	game->section_limit_x_list = limits_x + 2;
	game->section_limit_y_list = limits_y + 2;
	directions_x = (const int16_t *)stage_list(stage_section_directions_x_data) + section;
	directions_y = (const int16_t *)stage_list(stage_section_directions_y_data) + section;
	game->section_direction_x = directions_x[0];
	game->section_direction_y = directions_y[0];
	game->section_direction_x_list = directions_x + 1;
	game->section_direction_y_list = directions_y + 1;
	ends = (const uint16_t *)stage_list(stage_section_ends_data) + section;
	game->scroll_position = ends[0];
	game->section_end_list = ends + 1;
	speeds = (const uint8_t *)stage_list(stage_section_speeds_data) + section;
	game->scroll_speed = speeds[0];
	game->section_speed_list = speeds + 1;
	speeds = (const uint8_t *)stage_list(stage_section_follow_speeds_data) + section;
	game->follow_base_speed = speeds[0];
	game->follow_base_speed_list = speeds + 1;
	set_scroll_mode_step((const struct scroll_mode_step *)stage_list(stage_scroll_modes_data) + section);
	game->scroll_ramp_speed = 1u;
	game->scroll_ramp_speed_pad = 0u;
	update_camera_view();
}

/* Unused: one value a frame (scroll_skip_value_index 0-2): the stage's entry for stage_start_section in
   scroll_skip_value_lists[index] (x position, y position, scroll total) in hex at text cell (34,18),
   (34,19) or (34,17); after the third, stage_start_section in hex at (24,15) (attribute 0x600). */
void scroll_skip_draw_values(void)
{
	const uint16_t *offsets = data_link(scroll_skip_value_lists[game->scroll_skip_value_index]);
	const uint16_t *values = stage_list(offsets);
	video_text_place text_position = {0};

	switch (game->scroll_skip_value_index)
	{
	case 0:
	case 3:
		text_position = video_text_cell(34, 18);
		break;
	case 1:
		text_position = video_text_cell(34, 19);
		break;
	case 2:
		text_position = video_text_cell(34, 17);
		break;
	}
	draw_hex_4(values[game->stage_start_section], 0x200u, text_position);
	game->scroll_skip_value_index++;
	if (game->scroll_skip_value_index != 3u)
		return;
	game->scroll_skip_value_index = 0u;
	draw_hex_2(game->stage_start_section, 0x600u, video_text_cell(24, 15));
}

/* Unused: clears the lower half of the 8 bpp bitmap layer (rows 112-223, also bitmap_address) and turns
   the bitmap layer on with bitmap_8bpp 1 and a window of 320 x 224. */
void clear_bitmap_lower_half(void)
{
	game->bitmap_address = video_bitmap_pixel(0u, 112u);
	video_pages_fill(0x38u, 0x38u, 0u);
	video_planes_show(VIDEO_PLANE_BITMAP);
	game->bitmap_8bpp = 1u;
	game->bitmap_8bpp_pad = 0u;
	game->bitmap_window_left = 0;
	game->bitmap_window_top = 0;
	game->bitmap_window_right = 319;
	game->bitmap_window_bottom = 223;
}
