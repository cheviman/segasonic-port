/**
 *    Name:        stage/layers.c
 *    Description: the stage's background: the palettes animated per stage, the palette sets and the backdrop, and the four tilemap layers (pictures, mixing, per-stage scroll)
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* stage_06_background_step */
enum stage_06_background
{
	BACKGROUND_START,
	BACKGROUND_FOREST,
	BACKGROUND_DRIFT,
	BACKGROUND_JAWS,
	BACKGROUND_CLOSE_JAWS,
	BACKGROUND_ISLAND_TOWER,
	BACKGROUND_TOWER_CYCLES,
	BACKGROUND_SHAKE,
	BACKGROUND_START_2,
};

#define LAYER_BLEND_ON 0x80u /* in a tile layer's blend setting */

/* The cloudy horizon and the forest, palette set 1, once its palettes are in. */
static void show_stage_06_forest(void)
{

	if (game->mixer_blend != 0xA4u)
	{
		game->mixer_blend = 0xA4u;
		return;
	}
	load_default_palettes();
	load_palette_set_and_backdrop(1u);
	if (video_colour_at(0x61D0u) != 0x7B0u)
	{
		game->mixer_blend = 0xA4u;
		return;
	}
	game->camera_x = 0;
	game->camera_y = -0x600000;
	update_camera_view();
	game->far_layer_scroll_x = 0u;
	game->far_layer_scroll_y = 0u;
	game->middle_layer_scroll_x = 0u;
	game->middle_layer_scroll_y = 0u;
	game->ground_layer_scroll_x = 0u;
	game->ground_layer_scroll_y = 0xFFA00000u;
	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_TEXT | VIDEO_PLANE_BITMAP);
	run_layer_script(cloudy_horizon_script_data);
	run_layer_script(stage_06_forest_script_data);
	game->far_layer_pages[0] = 0u;
	game->far_layer_pages[1] = 0u;
	game->ground_layer_pages[0] = 0x505u;
	game->ground_layer_pages[1] = 0x505u;
	video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_3 | VIDEO_PLANE_TEXT | VIDEO_OUTSIDE_PLANE_0 | VIDEO_OUTSIDE_PLANE_1);
	game->stage_06_background_step++;
}

/* The upper jaw on the ground layer and the lower one on the far layer, above and below the screen. */
static void show_stage_06_jaws(void)
{

	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_TEXT | VIDEO_PLANE_BITMAP);
	game->mixer_blend &= 0x1F00u;
	run_layer_script(clear_tile_page_00_script_data);
	run_layer_script(stage_06_upper_jaw_script_data);
	run_layer_script(clear_tile_page_0a_script_data);
	run_layer_script(stage_06_lower_jaw_script_data);
	game->ground_layer_pages[0] = 1u;
	game->ground_layer_pages[1] = 0u;
	game->far_layer_pages[0] = 6u;
	game->far_layer_pages[1] = 0u;
	video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_3 | VIDEO_PLANE_TEXT | VIDEO_OUTSIDE_PLANE_0 | VIDEO_OUTSIDE_PLANE_1);
	game->ground_layer_scroll_x_int = 0u;
	game->ground_layer_scroll_y_int = 144u;
	game->far_layer_scroll_x = 0u;
	game->far_layer_scroll_y = -144;
	video_plane_mixing(VIDEO_PLANE_0, mixer_default_ground_layer | VIDEO_MIXING(0xFu, 0u, 0u));
	video_plane_mixing(VIDEO_PLANE_3, mixer_default_far_layer | VIDEO_MIXING(0xFu, 0u, 0u));
	game->stage_06_background_step++;
}

/* Closes the jaws over the screen, 16 pixels a frame each; once shut, the shake and its sound. */
static void close_stage_06_jaws(void)
{
	game->ground_layer_scroll_y_int -= 16u;
	if ((int16_t)game->ground_layer_scroll_y_int <= 0)
		game->ground_layer_scroll_y_int = 0u;
	game->far_layer_scroll_y += 16u;
	if ((int16_t)game->far_layer_scroll_y >= 0)
		game->far_layer_scroll_y = 0u;
	if ((game->ground_layer_scroll_y_int | game->far_layer_scroll_y) != 0u)
		return;
	game->stage_06_background_step = BACKGROUND_SHAKE;
	game->stage_06_shake = 0x800u;
	game->stage_06_shake_sign = 0;
	play_sound(SOUND_CLANK);
}

/* A palette set's cycle from its start: 6 frames of palettes, one every delay + 1 frames, to rows rows
   at colour. */
static void start_palette_set_cycle(struct palette_set_cycle *cycle_set, uint32_t colour, const void *frames, uint8_t delay, uint8_t rows)
{
	cycle_set->dest = video_colour_number(video_colour_of(colour, 0u));
	cycle_set->frames = frames;
	cycle_set->timer = delay;
	cycle_set->delay = delay;
	cycle_set->rows_left = rows;
	cycle_set->rows = rows;
	cycle_set->frame = 0;
	cycle_set->frame_count = 6;
}

/* The cloudy horizon and the island tower, with its two palette cycles ready. */
static void show_stage_06_island_tower(void)
{

	game->mixer_blend &= 0x1F00u;
	game->mixer_blend |= 0xA4u;
	start_palette_set_cycle(&game->palette_set_cycles[0], 0x41Du, stage_06_cycle_palettes_0_data, 2u, 3u);
	start_palette_set_cycle(&game->palette_set_cycles[1], 0x420u, stage_06_cycle_palettes_1_data, 7u, 2u);
	game->camera_x = 0;
	game->camera_y = 0;
	update_camera_view();
	game->far_layer_scroll_x = 0u;
	game->far_layer_scroll_y = 0u;
	game->ground_layer_scroll_x_int = 0u;
	game->ground_layer_scroll_y_int = 0u;
	video_planes_hide(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_TEXT | VIDEO_PLANE_BITMAP);
	run_layer_script(cloudy_horizon_script_data);
	run_layer_script(stage_06_island_tower_script_data);
	game->far_layer_pages[0] = 0x100u;
	game->far_layer_pages[1] = 0x302u;
	game->ground_layer_pages[0] = 0x605u;
	game->ground_layer_pages[1] = 0x807u;
	video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_3 | VIDEO_PLANE_TEXT | VIDEO_OUTSIDE_PLANE_0 | VIDEO_OUTSIDE_PLANE_1);
	video_plane_mixing(VIDEO_PLANE_0, mixer_default_ground_layer);
	video_plane_mixing(VIDEO_PLANE_3, mixer_default_far_layer);
	game->stage_06_background_step++;
}

/* Runs the island tower's two palette cycles to their ends; both start again when two rolls of 0-15 in a
   row come out at 2 or less. */
static void cycle_stage_06_tower_palettes(void)
{
	int rolls = 0;

	if (game->palette_set_cycles[0].frame != 0)
	{
		cycle_palette_set(&game->palette_set_cycles[0]);
		cycle_palette_set(&game->palette_set_cycles[1]);
		return;
	}
	if (game->palette_set_cycles[1].frame != 0)
	{
		cycle_palette_set(&game->palette_set_cycles[1]);
		return;
	}
	for (rolls = 0; rolls < 2; rolls++)
	{
		if ((next_random() & 0xFu) > 2)
			return;
	}
	cycle_palette_set(&game->palette_set_cycles[0]);
	cycle_palette_set(&game->palette_set_cycles[1]);
}

/* The shake after the jaws shut: the ground and far layers up and down on alternate frames, dying away. */
static void shake_stage_06(void)
{
	uint16_t shake_y = 0;
	int16_t previous_shake = 0;

	if (game->stage_06_shake == 0u)
		return;
	previous_shake = game->stage_06_shake;
	game->stage_06_shake = previous_shake - 0x80;
	if (previous_shake < 0x80)
		game->stage_06_shake = 0u;
	shake_y = game->stage_06_shake >> 8;
	game->stage_06_shake_sign = ~game->stage_06_shake_sign;
	if (game->stage_06_shake_sign != 0)
		shake_y = -shake_y;
	game->ground_layer_scroll_y_int = shake_y;
	game->far_layer_scroll_y = shake_y;
}

/* The stage 6 opening's background, by stage_06_background_step: the cloudy horizon and the forest
   drifting sideways; the upper and lower jaws drawn and closed over the screen, then a shake dying away;
   the horizon and the island tower with two palette cycles started at random. */
void update_stage_06_background(void)
{
	switch (game->stage_06_background_step)
	{
	case BACKGROUND_START:
	case BACKGROUND_START_2:
		game->mixer_blend &= 0x1F00u;
		game->mixer_blend |= 0xA4u;
		game->camera_x = 0;
		game->camera_y = 0;
		update_camera_view();
		game->stage_06_background_step++;
		return;
	case BACKGROUND_FOREST:
		show_stage_06_forest();
		return;
	case BACKGROUND_DRIFT:
		game->ground_layer_scroll_x -= 0x2000u;
		game->middle_layer_scroll_x -= 0x1000u;
		game->far_layer_scroll_x = game->middle_layer_scroll_x >> 16;
		game->far_layer_scroll_y_fraction = (int32_t)game->middle_layer_scroll_x < 0 ? 0xFFFFu : 0u;
		return;
	case BACKGROUND_JAWS:
		show_stage_06_jaws();
		return;
	case BACKGROUND_CLOSE_JAWS:
		close_stage_06_jaws();
		return;
	case BACKGROUND_ISLAND_TOWER:
		show_stage_06_island_tower();
		return;
	case BACKGROUND_TOWER_CYCLES:
		cycle_stage_06_tower_palettes();
		return;
	case BACKGROUND_SHAKE:
		shake_stage_06();
		return;
	}
}

/* Runs the stage's palette animation: animate_palette_stage_04, _09, _0a, _0c,
   animate_palette_stage_0d_0e (stages 13 and 14), _0f or _10; the other stages have none. Hands back the
   colour number where it left off, 0 in the stages with none: the frame's copies go there. */
void animate_stage_palette(void)
{
	switch (game->stage)
	{
	case 4:
		animate_palette_stage_04();
		return;
	case 9:
		animate_palette_stage_09();
		return;
	case 10:
		animate_palette_stage_0a();
		return;
	case 12:
		animate_palette_stage_0c();
		return;
	case 13:
	case 14:
		animate_palette_stage_0d_0e();
		return;
	case 15:
		animate_palette_stage_0f();
		return;
	case 16:
		animate_palette_stage_10();
		return;
	}
}

/* One of the two palette cycles of a stage (record 0 or 1): every delay frames the next of frames
   palettes of rows rows, from source to the colour row colour. */
static void animate_palette_cycle(uint32_t record, uint8_t delay, int8_t frames, const struct palette_row *palettes, uint32_t colour,
	uint32_t rows)
{
	struct palette_cycle *cycle = &game->palette_cycle_records[record];

	cycle->delay = delay;
	cycle->frame_count = frames;
	cycle_palette(cycle, palettes, video_colour_of(colour, 0u), rows);
}

/* Stage 16's palette animation: stage_10_cycle_palettes_0, 8 frames of 6 rows every 6, and
   stage_10_cycle_palettes_1, 8 of 1 row every 4. */
void animate_palette_stage_10(void)
{
	animate_palette_cycle(0, 6, 8, stage_10_cycle_palettes_0_data, 0x45Au, 6);
	animate_palette_cycle(1, 4, 8, stage_10_cycle_palettes_1_data, 0x44Au, 1);
}

/* Stage 12's palette animation: stage_0c_cycle_palettes, 8 frames of 1 row every 6. */
void animate_palette_stage_0c(void)
{
	animate_palette_cycle(0, 6, 8, stage_0c_cycle_palettes_data, 0x440u, 1);
}

/* The palette animation of stages 13 and 14: stage_0d_0e_cycle_palettes, 8 frames of 1 row every 6. */
void animate_palette_stage_0d_0e(void)
{
	animate_palette_cycle(0, 6, 8, stage_0d_0e_cycle_palettes_data, 0x446u, 1);
}

/* Stage 15's palette animation: stage_0f_cycle_palettes_0, 6 frames of 3 rows every 12, and
   stage_0f_cycle_palettes_1, 6 of 1 row every 6. */
void animate_palette_stage_0f(void)
{
	animate_palette_cycle(0, 12, 6, stage_0f_cycle_palettes_0_data, 0x449u, 3);
	animate_palette_cycle(1, 6, 6, stage_0f_cycle_palettes_1_data, 0x448u, 1);
}

/* Stage 10's palette animation: stage_0a_cycle_palettes_0, 6 frames of 1 row every 5, and
   stage_0a_cycle_palettes_1, 10 of 9 rows every 5. */
void animate_palette_stage_0a(void)
{
	animate_palette_cycle(0, 5, 6, stage_0a_cycle_palettes_0_data, 0x452u, 1);
	animate_palette_cycle(1, 5, 10, stage_0a_cycle_palettes_1_data, 0x453u, 9);
}

/* Stage 9's palette animation: stage_09_cycle_palettes, 7 frames of 2 rows every 3. */
void animate_palette_stage_09(void)
{
	animate_palette_cycle(0, 3, 7, stage_09_cycle_palettes_data, 0x445u, 2);
}

/* Stage 4's palette animation: stage_04_cycle_palettes, 8 frames every 4, each to 2 rows. */
void animate_palette_stage_04(void)
{
	animate_palette_cycle(0, 4, 8, stage_04_cycle_palettes_data, 0x428u, 2);
}

/* Steps the palette cycle at cycle: every delay frames it queues the next 16-colour frame of palettes
   to the rows at dest, 16 colours apart, back to the first after
   frame_count. */
void cycle_palette(struct palette_cycle *cycle, const struct palette_row *palettes, video_colour_place dest, uint32_t rows)
{
	const struct palette_row *source = palettes + cycle->frame;

	if (cycle->timer <= 0)
	{
		cycle->timer = cycle->delay;
		do
		{
			queue_vblank_copy(source, dest);
			video_colour_step(&dest, 16u);
			rows--;
		} while (rows != 0u);
		cycle->frame++;
		if (cycle->frame_count <= cycle->frame)
			cycle->frame = 0;
	}
	cycle->timer--;
}

/* Steps a palette set's cycle: every delay + 1 frames it
   queues the next 16-colour frame of its palettes to each of its rows, 16 colours apart, back to the
   first after frame_count. */
void cycle_palette_set(struct palette_set_cycle *cycle_set)
{
	const struct palette_row *palettes = cycle_set->frames;
	video_colour_place dest = {0};

	if (cycle_set->timer != 0u)
	{
		cycle_set->timer--;
		if (cycle_set->frame_count <= cycle_set->frame)
			cycle_set->frame = 0;
		return;
	}
	cycle_set->timer = cycle_set->delay;
	cycle_set->rows_left = cycle_set->rows;
	do
	{
		dest = video_colour_place_of(video_colour_number_after(cycle_set->dest, (cycle_set->rows - cycle_set->rows_left) * 16));
		queue_vblank_copy(palettes + cycle_set->frame, dest);
		if (cycle_set->rows_left != 0u)
			cycle_set->rows_left--;
	} while (cycle_set->rows_left != 0u);
	cycle_set->frame++;
	cycle_set->timer--;
	if (cycle_set->frame_count <= cycle_set->frame)
		cycle_set->frame = 0;
}

/* load_palette_set_and_backdrop for the current stage. */
void load_stage_palette_set(void)
{
	load_palette_set_and_backdrop(game->stage);
}

/* Loads palette set set: its tile bank from stage_tile_bank_bits, its palette list from
   stage_palette_sets, the backdrop as one colour, and the backdrop's colour by the current stage, not set:
   0x200 in stages 3 and 7, 0x6212 in 9 and 19, else 0. */
void load_palette_set_and_backdrop(uint32_t set)
{
	const uint8_t *banks = stage_tile_bank_bits_data;

	video_mode_clear(VIDEO_MODE_TILE_BANK);
	video_mode_set(banks[set] << 10);
	game->vblank_copies_pending = 0u;
	game->vblank_copy_count = 0u;
	load_palette_list(data_link(stage_palette_sets[set]));
	video_backdrop_table_set(VIDEO_BACKDROP_BANK(1u));
	switch (game->stage)
	{
	case 0:
	case 1:
	case 2:
	case 4:
	case 5:
	case 6:
	case 8:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
	case 16:
	case 17:
	case 18:
		video_backdrop_colour(0u);
		break;
	case 3:
	case 7:
		video_backdrop_colour(0x200u);
		break;
	case 9:
	case 19:
		video_backdrop_colour(0x6212u);
		break;
	}
}

/* Unused: the backdrop's colour = 0x19AA, a case of load_palette_set_and_backdrop's stage switch that no
   stage uses. */
void set_unused_backdrop_colour(void)
{
	video_backdrop_colour(0x19AAu);
}

/* Prepares a full-screen picture on the ground layer: display off for 3 frames, the other tile bank, the
   tile_bank_1_palette_list palettes, only the ground layer and the text layer on, the ground layer scroll 0 and pages 0. Hands
   back load_palette_list's dest. */
void init_ground_layer_picture_screen(void)
{

	video_display_off();
	game->display_off_frames = 3u;
	video_mode_clear(VIDEO_MODE_TILE_BANK);
	video_mode_set(VIDEO_MODE_TILE_BANK);
	game->vblank_copies_pending = 0u;
	game->vblank_copy_count = 0u;
	load_palette_list(tile_bank_1_palette_list_data);
	video_planes_set_hidden(VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP);
	game->ground_layer_scroll_x_int = 0u;
	game->ground_layer_scroll_y_int = 0u;
	game->ground_layer_pages[0] = 0u;
	game->ground_layer_pages[1] = 0u;
}

/* Unused: init_ground_layer_picture_screen, then winners_dont_use_drugs_script on page 0: the "WINNERS DON'T USE
   DRUGS" screen with the FBI seal. */
void show_winners_dont_use_drugs_screen(void)
{
	init_ground_layer_picture_screen();

	run_layer_script(winners_dont_use_drugs_script_data);
}

/* Unused: init_ground_layer_picture_screen, then recycle_it_script on page 0: the "RECYCLE IT, DON'T TRASH IT!"
   screen with the EPA seal. */
void show_recycle_it_screen(void)
{
	init_ground_layer_picture_screen();

	run_layer_script(recycle_it_script_data);
}

/* init_ground_layer_picture_screen, then the ground layer on page 1 with a repeating pattern of Sonic heads
   (sonic_head_pattern_script) in its own 16 colours (ground_layer_picture_palette): the background of the ranking and PLAYER SELECT screens. */
void show_ground_layer_picture(void)
{
	init_ground_layer_picture_screen();

	game->ground_layer_pages[0] = 0x101u;
	game->ground_layer_pages[1] = 0x101u;
	run_layer_script(sonic_head_pattern_script_data);
	queue_vblank_copy(ground_layer_picture_palette_data, video_colour_of(0x45Fu, 0u));
}

/* The stage's layer mixing: the four tile layers' priorities (stage_layer_priorities), which of them are
   hidden (stage_layer_disables) and their line scrolling (stage_rowscroll_settings). */
void set_stage_layer_mixing(void)
{
	const uint8_t *priorities = record_at(stage_layer_priorities_data, game->stage * 4);
	uint32_t i = 0;

	for (i = 0; i < 4; i++)
		video_plane_mixing(VIDEO_PLANE_0 << i, priorities[i] + VIDEO_MIXING(0u, 0u, 2u));
	video_planes_show(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3);
	video_planes_hide(stage_layer_disables[game->stage]);
	video_line_effects(stage_rowscroll_settings[game->stage]);
}

/* Puts the middle layer on tile pages 15-18 and clears them, then sets the stage's blending: one setting for stages 9
   and 19, one for stage 16, one for the rest. */
void init_middle_layer(void)
{

	game->middle_layer_pages[0] = 0x100Fu;
	game->middle_layer_pages[1] = 0x1211u;
	run_layer_script(clear_tile_page_0f_script_data);
	run_layer_script(clear_tile_page_10_script_data);
	run_layer_script(clear_tile_page_11_script_data);
	run_layer_script(clear_tile_page_12_script_data);
	switch (game->stage)
	{
	case 0:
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
		game->mixer_middle_layer_blend &= ~LAYER_BLEND_ON;
		return;
	case 9:
	case 19:
		game->mixer_ground_layer_blend &= ~0x780u;
		game->mixer_middle_layer_blend &= ~0x780u;
		game->mixer_front_layer_blend &= ~0x780u;
		game->mixer_far_layer_blend &= ~0x780u;
		game->mixer_ground_layer_blend |= 0x100u;
		return;
	case 16:
		game->mixer_ground_layer_blend |= 0x100u;
		game->mixer_blend |= 0xB00u;
		game->mixer_middle_layer_blend &= ~0xF00u;
		game->mixer_middle_layer_blend &= ~LAYER_BLEND_ON;
		return;
	}
	unreachable();
}

/* The middle layer follows the camera in stages 3, 7, 8, 9, 10, 11 and 16; in the other stages it stays put. */
void update_middle_layer_scroll(void)
{
	switch (game->stage)
	{
	case 3:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 16:
		set_middle_layer_scroll_to_camera();
		break;
	}
}

/* The middle layer's scroll = the camera's position in whole pixels (camera_x_pixels, camera_y_pixels). */
void set_middle_layer_scroll_to_camera(void)
{
	game->middle_layer_scroll_x_int = game->camera_x_pixels;
	game->middle_layer_scroll_y_int = game->camera_y_pixels;
}

/* Fills the front layer's two row scroll tables, 256 lines each, with a sine wave two periods long. */
static void fill_row_scroll_waves(void)
{
	uint32_t table = 0, i = 0;
	video_line_place line = {0};

	game->row_scroll_wave_step = 0u;
	for (table = 0; table < 2; table++)
	{
		line = video_line_at(table == 0u ? 0x2Au : 0x28u, 0u);
		for (i = 0; i < 256; i++)
		{
			game->row_scroll_wave_step &= 0x7Fu;
			video_line_value(line, sine_table[game->row_scroll_wave_step * 8] >> 13);
			game->row_scroll_wave_step++;
			video_line_next(&line);
		}
	}
}

/* The front layer blends, amount 0xB00 of mixer_blend. */
static void blend_front_layer(void)
{
	game->mixer_front_layer_blend |= LAYER_BLEND_ON;
	game->mixer_blend &= 0xFFu;
	game->mixer_blend |= 0xB00u;
}

/* Puts the front layer on tile pages 10-13 and clears them, then sets the stage's blending; in stages 1 and 2 it
   also fills the row scroll tables with a wave and blends the front layer, as stage 4 does without the wave. */
void init_front_layer(void)
{

	game->front_layer_pages[0] = 0xB0Au;
	game->front_layer_pages[1] = 0xD0Cu;
	run_layer_script(clear_tile_page_0a_script_data);
	run_layer_script(clear_tile_page_0b_script_data);
	run_layer_script(clear_tile_page_0c_script_data);
	run_layer_script(clear_tile_page_0d_script_data);
	switch (game->stage)
	{
	case 0:
	case 17:
	case 18:
		game->mixer_front_layer_blend &= ~LAYER_BLEND_ON;
		return;
	case 1:
	case 2:
		fill_row_scroll_waves();
		blend_front_layer();
		return;
	case 3:
	case 5:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		game->mixer_front_layer_blend &= ~LAYER_BLEND_ON;
		return;
	case 4:
		blend_front_layer();
		return;
	case 16:
	case 19:
		game->mixer_front_layer_blend &= ~0xF00u;
		return;
	}
	unreachable();
}

/* Scrolls the front layer by stage: with the camera in stages 1, 2, 9, 10, 16 and 19, and in its own way in stages
   3, 7 and 4; elsewhere it stays put. */
void update_front_layer_scroll(void)
{
	switch (game->stage)
	{
	case 1:
	case 2:
	case 9:
	case 10:
	case 16:
	case 19:
		set_front_layer_scroll_to_camera();
		break;
	case 3:
	case 7:
		set_front_layer_scroll_stages_03_07();
		break;
	case 4:
		set_front_layer_scroll_stage_04();
		break;
	}
}

/* The front layer's scroll = the camera's position in whole pixels (camera_x_pixels, camera_y_pixels). */
void set_front_layer_scroll_to_camera(void)
{
	game->front_layer_scroll_x = game->camera_x_pixels;
	game->front_layer_scroll_y = game->camera_y_pixels;
}

/* Stages 3 and 7: the front layer on pages 10-13, scrolled with the camera, 16 further in x and y once
   scroll_position reaches 37209. */
void set_front_layer_scroll_stages_03_07(void)
{
	game->front_layer_pages[0] = 0xB0Au;
	game->front_layer_pages[1] = 0xD0Cu;
	game->front_layer_scroll_x = game->camera_x >> 16;
	game->front_layer_scroll_y = game->camera_y >> 16;
	if (game->scroll_position >= 37209)
	{
		game->front_layer_scroll_x = game->camera_x_pixels + 16;
		game->front_layer_scroll_y = game->camera_y_pixels + 16;
	}
}

/* Stage 4: the front layer on pages 10-13, scrolled with the camera. */
void set_front_layer_scroll_stage_04(void)
{
	game->front_layer_pages[0] = 0xB0Au;
	game->front_layer_pages[1] = 0xD0Cu;
	set_front_layer_scroll_to_camera();
}

/* The far layer on the given pages, at scroll 0. */
static void show_far_layer_pages(uint16_t pages_0, uint16_t pages_1)
{
	game->far_layer_pages[0] = pages_0;
	game->far_layer_pages[1] = pages_1;
	game->far_layer_scroll_x = 0u;
	game->far_layer_scroll_y = 0u;
}

/* Draws the far layer for the stage and sets far_layer_block_map_width (stage_far_layer_widths): the default script with
   set_far_layer_page_5_flags in stages 0-3, 5-7, 17 and 18, the stages' own scripts in 4, 8 (also 19), 10
   and 12-16, cleared pages 5-8 in 9 and 11; then its pages, mostly with the scroll at 0. */
void init_far_layer(void)
{
	const uint32_t stage = game->stage;

	game->far_layer_block_map_width = stage_far_layer_widths[stage];
	switch (stage)
	{
	case 0:
	case 1:
	case 2:
	case 3:
	case 5:
	case 6:
	case 7:
	case 17:
	case 18:
		run_layer_script(default_far_layer_script_data);
		show_far_layer_pages(0x505u, 0x606u);
		set_far_layer_page_5_flags();
		return;
	case 4:
		run_layer_script(stage_04_far_layer_script_data);
		run_layer_script(stage_04_far_layer_fill_script_data);
		show_far_layer_pages(0x505u, 0x606u);
		return;
	case 8:
	case 19:
		run_layer_script(stage_08_far_layer_script_data);
		show_far_layer_pages(0x505u, 0x505u);
		return;
	case 9:
	case 11:
		run_layer_script(clear_tile_page_05_script_data);
		run_layer_script(clear_tile_page_06_script_data);
		run_layer_script(clear_tile_page_07_script_data);
		run_layer_script(clear_tile_page_08_script_data);
		game->far_layer_pages[0] = 0x605u;
		game->far_layer_pages[1] = 0x807u;
		game->video_layer_opaque_shadow = 0u;
		return;
	case 10:
		run_layer_script(stage_0a_far_layer_script_data);
		show_far_layer_pages(0x707u, 0x707u);
		return;
	case 12:
		run_layer_script(stage_0c_far_layer_script_data);
		show_far_layer_pages(0x505u, 0x505u);
		return;
	case 13:
		run_layer_script(stage_0d_far_layer_script_data);
		show_far_layer_pages(0x505u, 0x505u);
		return;
	case 14:
		run_layer_script(stage_0e_far_layer_script_data);
		show_far_layer_pages(0x505u, 0x505u);
		return;
	case 15:
		run_layer_script(stage_0f_far_layer_script_data);
		show_far_layer_pages(0x505u, 0x505u);
		return;
	case 16:
		run_layer_script(stage_10_far_layer_script_data);
		show_far_layer_pages(0x505u, 0x505u);
		return;
	}
}

/* Unused: a case of init_far_layer no stage uses: clears tile pages 10-13 (as init_front_layer does)
   and puts the far layer on them, scroll 0, then set_far_layer_page_5_flags. */
void init_far_layer_cleared_pages(void)
{
	run_layer_script(clear_tile_page_0a_script_data);
	run_layer_script(clear_tile_page_0b_script_data);
	run_layer_script(clear_tile_page_0c_script_data);
	run_layer_script(clear_tile_page_0d_script_data);
	show_far_layer_pages(0xC0Du, 0xA0Bu);
	set_far_layer_page_5_flags();
}

/* Unused: the far layer on pages 5, 5, 6, 6 with scroll 0: the end of init_far_layer's stage 4 case again,
   without its scripts. */
void show_default_far_layer_pages(void)
{
	show_far_layer_pages(0x505u, 0x606u);
}

/* Sets video_layer_opaque_shadow and the other colour 0, and marks every cell of tile page 5 onwards
   (1024 cells). */
void set_far_layer_page_5_flags(void)
{
	video_cell_place dest = {0};
	uint32_t i = 0;

	game->video_layer_opaque_shadow = 0xAu;
	video_colour_other(0u, 0xF70u);
	dest = video_cell_at(5u, 0u, 0u);
	for (i = 0; i < 1024; i++)
	{
		video_tile_word(dest, video_tile_word_at(dest) | VIDEO_TILE_MARK);
		video_cell_right(&dest);
	}
}

/* The far layer's parallax by stage: half the view (y + 128) with select_far_layer_pages in stages 3, 5, 6, 7 and 10,
   and in stage 0 until scroll_ended (then a quarter); three quarters in stages 12 and 14, a quarter in 16,
   the camera itself in 9 and 20; the other stages leave it alone. */
void update_far_layer_scroll(void)
{
	switch (game->stage)
	{
	case 0:
		if (game->scroll_ended != 0)
		{
			game->far_layer_scroll_x = game->view_x >> 2;
			game->far_layer_scroll_y = (game->view_y >> 2) + 128;
			break;
		}
		/* fall through */
	case 3:
	case 5:
	case 6:
	case 7:
	case 10:
		game->far_layer_scroll_x = game->view_x >> 1;
		game->far_layer_scroll_y = (game->view_y >> 1) + 128;
		select_far_layer_pages();
		return;
	case 9:
	case 20:
		game->far_layer_scroll_x = game->camera_x_pixels;
		game->far_layer_scroll_y = game->camera_y_pixels;
		break;
	case 12:
	case 14:
		/* three times the view, wrapped to 16 bits as a signed number before the quarter */
		game->far_layer_scroll_x = (int16_t)(game->view_x * 3) >> 2;
		game->far_layer_scroll_y = (int16_t)(game->view_y * 3) >> 2;
		break;
	case 16:
		game->far_layer_scroll_x = game->view_x >> 2;
		game->far_layer_scroll_y = game->view_y >> 2;
		break;
	}
}

/* Four bytes of a 2 x 2 block of a table with rows of width bytes, the first in the low byte. */
static uint32_t block_of_bytes(const uint8_t *block, int width)
{
	return block[0] | (uint32_t)block[1] << 8 | (uint32_t)block[width] << 16 | (uint32_t)block[width + 1] << 24;
}

/* Sets far_layer_pages from the stage's stage_far_layer_block_maps: the pages of the 2 x 2 blocks at the far layer's scroll
   (get_far_layer_block), each placed by far_layer_quadrant_grid (rows of 3, quadrants 0-3) at the parity of the
   block's column and of its row x (far_layer_block_map_width - 1); the scroll is wrapped to 0x3FF, 0x1FF. */
void select_far_layer_pages(void)
{
	const uint8_t *map = NULL, *grid = NULL;
	uint32_t block_pages = 0, quadrants = 0, pages = 0, i = 0;

	get_far_layer_block();
	game->far_layer_block_row *= game->far_layer_block_map_width;
	map = data_link(stage_far_layer_block_maps[game->stage]);
	map += (int16_t)game->far_layer_block_row + (int16_t)game->far_layer_block_column;
	get_far_layer_block();
	game->far_layer_block_row *= game->far_layer_block_map_width - 1;
	grid = &far_layer_quadrant_grid_data[(game->far_layer_block_row & 1) * 3 + (game->far_layer_block_column & 1)];
	game->far_layer_scroll_x &= 0x3FFu;
	game->far_layer_scroll_y &= 0x1FFu;
	block_pages = block_of_bytes(map, game->far_layer_block_map_width);
	quadrants = block_of_bytes(grid, 3);
	for (i = 0; i < 4; i++)
		pages |= ((block_pages >> (8 * i)) & 0xFFu) << (8 * ((quadrants >> (8 * i)) & 3u));
	game->far_layer_pages[0] = pages;
	game->far_layer_pages[1] = pages >> 16;
}

/* The the far layer block under its scroll: blocks of 512 x 256 pixels, the rows counted from 1024 above. */
void get_far_layer_block(void)
{
	game->far_layer_block_column = (int16_t)game->far_layer_scroll_x >> 9;
	game->far_layer_block_row = (int16_t)(game->far_layer_scroll_y + 1024) >> 8;
}

/* Copies the stage's own palette (stage_palettes) to the colours from 0x5C0 on. */
void load_stage_palette(void)
{
	const struct stage_palette *palette = &stage_palettes[game->stage];

	video_program_colours(data_link(palette->source), video_colour_of(0x5C0u, 0u), palette->palette_colour_count);
}
