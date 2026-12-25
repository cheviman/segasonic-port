/**
 *    Name:        scenes/ring_tally.c
 *    Description: the ring tally after a stage (game mode 0x1D): the total and the players' panels
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* a player whose object has one of these flags gets no panel */
#define TALLY_PLAYER_OUT (FLAG_OUT_OF_PLAY | FLAG_WAITING)

/* a panel's step */
enum tally_panel_phase
{
	PANEL_COUNT,
	PANEL_BONUS,
	PANEL_BONUS_SHOW,
	PANEL_NO_BONUS,
	PANEL_NO_BONUS_SHOW,
	PANEL_BONUS_UNUSED    /* handled as PANEL_BONUS; nothing sets it */
};

/* a digit's sprite when it shows nothing */
#define NO_DIGIT_FRAME      0x9E40
#define NO_HUNDRED_FRAME    0x9DF0

/* The results start: ring_tally_percent = the players' stage rings * 100 /
   stage_ring_counts[stage]; at stage_ring_bonus_percents[stage] or more the players with the most rings
   get the bonus (pick_ring_bonus_players). A panel per player in the game, the percentage, the ticker
   and the end sound. */
void start_ring_tally(void)
{
	static const handler_function panel_updates[3] =
	{
		ring_tally_player_1_update,
		ring_tally_player_2_update,
		ring_tally_player_3_update,
	};
	struct object *bodies[3];
	struct object *made = NULL;
	uint16_t rings[3];
	uint32_t stage_rings = stage_ring_counts[game->stage];
	uint32_t percent = 0;    /* 16.16 */
	int i;

	game->stage_results_done = 0;
	game->ring_tally_panels_counting = 0;
	game->ring_tally_counted = 0;
	for (i = 0; i < 3; i++)
		bodies[i] = game->players[i].object;
	rings[0] = (uint8_t)game->players[0].stage_rings;
	rings[1] = (uint8_t)game->players[1].stage_rings;
	rings[2] = (uint8_t)game->players[2].stage_rings;
	/* rounded on bit 11 */
	percent = divide_s32((uint32_t)(rings[0] + rings[1] + rings[2]) << 16, stage_rings) * 100;
	if ((percent & 0x800) != 0)
		percent += 0x100;
	game->ring_tally_percent = percent >> 16;
	for (i = 0; i < 3; i++)
		rings[i] |= 0x100;
	pick_ring_bonus_players(rings);
	if (game->free_object_count == 0)
		return;
	if ((int16_t)game->ring_tally_percent < stage_ring_bonus_percents[game->stage])
	{
		for (i = 0; i < 3; i++)
			rings[i] &= 0xFF;
	}
	for (i = 0; i < 3; i++)
	{
		struct player *player = &game->players[i];

		if ((bodies[i]->flags & TALLY_PLAYER_OUT) != 0)
			continue;
		made = object_or_held(allocate_object_outside_loop(), made);
		made->handler = panel_updates[i];
		made->ring_tally_player.started = 0;
		/* the panel's ring_total and tally_gets_bonus */
		made->ring_tally_player.ring_total = (uint8_t)player->stage_rings;
		made->tally_gets_bonus = rings[i] >> 8;
		made->step = i + 1;
		made->ring_tally_player.character = bodies[i]->kind;
		game->ring_tally_panels_counting++;
		made->ring_tally_player.player = player;
	}
	made = object_or_held(allocate_object_outside_loop(), made);
	made->handler = ring_tally_percent_update;
	made->ring_tally_percent.started = 0;
	made->ring_tally_percent.percent = game->ring_tally_percent;
	made = object_or_held(allocate_object_outside_loop(), made);
	made->handler = ring_tally_ticker_update;
	made->flags_low_byte = 0;
	made = object_or_held(allocate_object_outside_loop(), made);
	made->handler = ring_tally_end_sound_wait;
}

/* The three ring counts come with the bonus bit; it stays only on the players with the most rings (ties
   included). A bug kept: the counts compare as signed bytes, so 128 rings or more count as fewer. */
void pick_ring_bonus_players(uint16_t rings[3])
{
	int8_t most = (int8_t)rings[0];
	int i;

	for (i = 1; i < 3; i++)
	{
		if ((int8_t)rings[i] > most)
			most = (int8_t)rings[i];
	}
	for (i = 0; i < 3; i++)
	{
		if ((int8_t)rings[i] != most)
			rings[i] &= 0xFF;
	}
}

/* a digit of the percentage, at screen x column */
static void place_percent_digit(struct object *digit, int column)
{
	digit->sprite_palette = 0x8BF0;
	digit->sprite_scale = 0x100;
	digit->screen_y = 49;
	digit->screen_x = column;
	digit->sprite_layer = 0;
	digit->sprite_flags = 0;
}

/* The percentage's first frame: "TOTAL RINGS", the sprite behind the digits and the three digits. */
static void build_percent_view(void)
{
	struct object *piece = NULL;    /* with no piece free, the last one is used again */

	current_object->ring_tally_percent.started = 1;
	current_object->sprite_frame = 0x9E38;
	current_object->sprite_palette = 0x8C00;
	current_object->sprite_scale = 0x100;
	current_object->screen_y = 16;
	current_object->screen_x = 160;
	current_object->sprite_layer = 0;
	current_object->sprite_flags = 0;
	piece = allocate_piece();
	current_object->ring_tally_percent.background = piece;
	piece->sprite_frame = 0x9DE0;
	piece->sprite_palette = 0x8BA0;
	piece->sprite_scale = 0x100;
	piece->screen_y = 48;
	piece->screen_x = 160;
	piece->sprite_layer = 1;
	piece->sprite_flags = 0;
	piece = object_or_held(allocate_piece(), piece);
	current_object->ring_tally_percent.ones_digit = piece;
	place_percent_digit(piece, 158);
	piece = object_or_held(allocate_piece(), piece);
	current_object->ring_tally_percent.tens_digit = piece;
	place_percent_digit(piece, 142);
	piece = object_or_held(allocate_piece(), piece);
	current_object->ring_tally_percent.hundreds_digit = piece;
	place_percent_digit(piece, 126);
	current_object->ring_tally_percent.roll_delay = 1;
	current_object->ring_tally_percent.blink_delay = 2;
	current_object->ring_tally_percent.blink_index = 0;
	current_object->ring_tally_percent.results_timer = 300;
}

/* The percentage: the digits roll at random every frame until ring_tally_counted, then show the
   percentage (update_ring_tally_percent). Removed when stage_results_done. */
void ring_tally_percent_update(void)
{
	if (current_object->ring_tally_percent.started == 0)
	{
		build_percent_view();
		return;
	}
	if (game->stage_results_done != 0)
	{
		delete_current_object();
		return;
	}
	queue_sprite_in_layer();
	current_object = object_cursor->ring_tally_percent.background;
	queue_sprite_in_layer();
	if (game->ring_tally_counted != 0)
	{
		uint8_t shown_percent = (uint8_t)object_cursor->ring_tally_percent.percent;

		update_ring_tally_percent();
		ring_tally_percent_set_digits(shown_percent);
		return;
	}
	object_cursor->ring_tally_percent.roll_delay--;
	if (object_cursor->ring_tally_percent.roll_delay != 0)
	{
		ring_tally_percent_draw_digits();
		return;
	}
	object_cursor->ring_tally_percent.roll_delay = 1;
	ring_tally_percent_set_digits(next_random());
}

/* Sets the three digit sprites (percent_digit_sprites) to shown_percent in decimal (the hundreds 0 or
   1), then draws them. */
void ring_tally_percent_set_digits(uint8_t shown_percent)
{
	const uint32_t digits = to_bcd(shown_percent) & 0x1FF;

	current_object = object_cursor->ring_tally_percent.ones_digit;
	current_object->sprite_frame = percent_digit_sprites[digits & 0xF];
	current_object = object_cursor->ring_tally_percent.tens_digit;
	current_object->sprite_frame = percent_digit_sprites[(digits >> 4) & 0xF];
	current_object = object_cursor->ring_tally_percent.hundreds_digit;
	current_object->sprite_frame = percent_digit_sprites[digits >> 8];
	ring_tally_percent_draw_digits();
}

/* Queues the percentage's ones and tens digits in their layers, the hundreds only when it shows a 1. */
void ring_tally_percent_draw_digits(void)
{
	current_object = object_cursor->ring_tally_percent.ones_digit;
	queue_sprite_in_layer();
	current_object = object_cursor->ring_tally_percent.tens_digit;
	queue_sprite_in_layer();
	current_object = object_cursor->ring_tally_percent.hundreds_digit;
	if (current_object->sprite_frame == NO_HUNDRED_FRAME)
		queue_sprite_in_layer();
}

/* After results_timer (300 frames) stage_results_done; while the percentage is at or above the stage's
   bonus percentage, the sprite behind the digits cycles ring_tally_blink_palettes every 2 frames. */
void update_ring_tally_percent(void)
{
	if (--object_cursor->ring_tally_percent.results_timer == 0)
		game->stage_results_done = 1;
	if (stage_ring_bonus_percents[game->stage] > (int16_t)object_cursor->ring_tally_percent.percent)
		return;
	object_cursor->ring_tally_percent.blink_delay--;
	if (object_cursor->ring_tally_percent.blink_delay != 0)
		return;
	object_cursor->ring_tally_percent.blink_delay = 2;
	object_cursor->ring_tally_percent.blink_index++;
	object_cursor->ring_tally_percent.blink_index &= 3;
	current_object = object_cursor->ring_tally_percent.background;
	current_object->sprite_palette = ring_tally_blink_palettes[object_cursor->ring_tally_percent.blink_index] | 0x8000;
}

/* Waits for ring_tally_counted; then the game over voice if ring_tally_percent is under the stage's bonus
   percentage, and it is removed. */
void ring_tally_end_sound_wait(void)
{
	if (game->ring_tally_counted == 0)
		return;
	if ((int16_t)game->ring_tally_percent < stage_ring_bonus_percents[game->stage])
		queue_sound(SOUND_GAME_OVER_VOICE);
	delete_current_object();
}

/* The counting sound: every 6 frames until ring_tally_counted, then removed. */
void ring_tally_ticker_update(void)
{
	if (current_object->flags_low_byte == 0)
	{
		current_object->flags_low_byte = 1;
		current_object->timer = 0;
	}
	if (game->ring_tally_counted != 0)
	{
		delete_current_object();
		return;
	}
	current_object->timer++;
	if (current_object->timer >= 6)
	{
		current_object->timer = 0;
		queue_sound(SOUND_TALLY_TICK);
	}
}

/* a panel's first frame, after it is built: the count starts */
static void start_panel_count(void)
{
	current_object->ring_tally_player.step_delay = 4;
	object_cursor->ring_tally_player.palette_delay = 2;
	current_object->ring_tally_player.step = 0;
	current_object->ring_tally_player.rings_counted = 0;
	current_object->ring_tally_player.started = 1;
}

/* a panel just built, moved from the left to the column center */
static void move_panel(int center)
{
	struct object *piece;

	object_cursor->screen_x = center;
	piece = current_object->ring_tally_player.bonus_label;
	piece->screen_x = center;
	piece = current_object->ring_tally_player.backdrop;
	piece->screen_x = center;
	piece = current_object->ring_tally_player.ring_icon;
	piece->screen_x = center;
	piece = current_object->ring_tally_player.units_digit;
	piece->screen_x = center + 22;
	piece = current_object->ring_tally_player.tens_digit;
	piece->screen_x = center + 13;
	piece = current_object->ring_tally_player.hundreds_digit;
	piece->screen_x = center + 4;
}

/* Player 1's panel: the first frame builds it at the left (build_ring_tally_panel) and starts the count;
   then update_ring_tally_panel. */
void ring_tally_player_1_update(void)
{
	if (current_object->ring_tally_player.started != 0)
	{
		update_ring_tally_panel();
		return;
	}
	build_ring_tally_panel(current_object->ring_tally_player.character);
	start_panel_count();
}

/* Player 2's panel: built in the middle (screen x 160), or in player 3's place on the right
   (ring_tally_player_3_update) when cabinet_config bit 0 is clear; then update_ring_tally_panel. */
void ring_tally_player_2_update(void)
{
	if (current_object->ring_tally_player.started != 0)
	{
		update_ring_tally_panel();
		return;
	}
	if ((game->cabinet_config & 1) == 0)
	{
		ring_tally_player_3_update();
		return;
	}
	build_ring_tally_panel(current_object->ring_tally_player.character);
	move_panel(160);
	start_panel_count();
}

/* Player 3's panel: built on the right (screen x 256); then update_ring_tally_panel. */
void ring_tally_player_3_update(void)
{
	if (current_object->ring_tally_player.started != 0)
	{
		update_ring_tally_panel();
		return;
	}
	build_ring_tally_panel(current_object->ring_tally_player.character);
	move_panel(256);
	start_panel_count();
}

/* one sprite of a panel */
static void place_panel_piece(struct object *piece, uint16_t frame, uint16_t palette, int column, int line, uint8_t layer)
{
	piece->sprite_frame = frame;
	piece->sprite_palette = palette | 0x8000;
	piece->screen_x = column;
	piece->screen_y = line;
	piece->sprite_layer = layer;
	piece->sprite_flags = 0;
	piece->sprite_scale = 0x100;
}

/* A player's panel: the portrait of character (ring_tally_portraits, with its result faces), and
   its pieces: the bonus label (without the bonus another frame), the backdrop, the ring icon and three
   digits. */
void build_ring_tally_panel(uint32_t character)
{
	const struct ring_tally_portrait *portrait = ring_tally_portrait_at(character);
	struct object *piece = NULL;    /* with no piece free, the last one is used again */

	current_object->sprite_palette = portrait->sprite_palette | 0x8000;
	current_object->sprite_frame = portrait->sprite_frame;
	current_object->sprite_flags = 0;
	current_object->sprite_scale = 0x100;
	current_object->screen_y = 160;
	current_object->screen_x = 64;
	current_object->sprite_layer = 0;
	current_object->ring_tally_player.result_frames = (const void *)(&portrait->no_bonus_frame);
	piece = allocate_piece();
	current_object->ring_tally_player.bonus_label = piece;
	place_panel_piece(piece, current_object->tally_gets_bonus == 0 ? 0x9EF8 : 0x9EF0, 0xC40, 64, 89, 0);
	piece = object_or_held(allocate_piece(), piece);
	current_object->ring_tally_player.backdrop = piece;
	place_panel_piece(piece, 0x9DD8, 0xC50, 64, 160, 1);
	piece = object_or_held(allocate_piece(), piece);
	current_object->ring_tally_player.ring_icon = piece;
	place_panel_piece(piece, 0x9E90, 0xC20, 64, 112, 0);
	piece = object_or_held(allocate_piece(), piece);
	current_object->ring_tally_player.units_digit = piece;
	place_panel_piece(piece, NO_DIGIT_FRAME, 0xC10, 86, 117, 0);
	piece = object_or_held(allocate_piece(), piece);
	current_object->ring_tally_player.tens_digit = piece;
	place_panel_piece(piece, NO_DIGIT_FRAME, 0xC10, 77, 117, 0);
	piece = object_or_held(allocate_piece(), piece);
	current_object->ring_tally_player.hundreds_digit = piece;
	place_panel_piece(piece, NO_DIGIT_FRAME, 0xC10, 68, 117, 0);
}

/* Queues the panel's digits, the leading zeros hidden. */
static void queue_panel_digits(void)
{
	current_object = object_cursor->ring_tally_player.units_digit;
	queue_sprite_in_layer();
	current_object = object_cursor->ring_tally_player.hundreds_digit;
	if (current_object->sprite_frame != NO_DIGIT_FRAME)
	{
		queue_sprite_in_layer();
		current_object = object_cursor->ring_tally_player.tens_digit;
		queue_sprite_in_layer();
		return;
	}
	current_object = object_cursor->ring_tally_player.tens_digit;
	if (current_object->sprite_frame != NO_DIGIT_FRAME)
		queue_sprite_in_layer();
}

/* The panel by step: counting up; the bonus (give_result_bonus, the character's sound and the bonus sound), then
   the bonus result with the backdrop cycling; or, without the bonus, its sound and the other result
   face. Removed when stage_results_done. */
void update_ring_tally_panel(void)
{
	if (game->stage_results_done != 0)
	{
		delete_current_object();
		return;
	}
	switch (current_object->ring_tally_player.step)
	{
	case PANEL_COUNT:
		update_ring_tally_panel_count_up();
		return;
	case PANEL_BONUS:
	case PANEL_BONUS_UNUSED:
		give_result_bonus(object_cursor->ring_tally_player.player);
		queue_sound(ring_tally_character_sounds[object_cursor->ring_tally_player.character]);
		queue_sound(SOUND_TALLY_BONUS);
		object_cursor->ring_tally_player.step++;
		update_ring_tally_panel_count_up();
		return;
	case PANEL_BONUS_SHOW:
		object_cursor->sprite_frame = object_cursor->ring_tally_player.result_frames->bonus_frame;
		queue_sprite_in_layer();
		current_object = object_cursor->ring_tally_player.bonus_label;
		queue_sprite_in_layer();
		cycle_ring_tally_backdrop_palette();
		current_object = object_cursor->ring_tally_player.backdrop;
		queue_sprite_in_layer();
		current_object = object_cursor->ring_tally_player.ring_icon;
		queue_sprite_in_layer();
		queue_panel_digits();
		return;
	case PANEL_NO_BONUS:
		queue_sound(SOUND_TALLY_NO_BONUS);
		object_cursor->ring_tally_player.step++;
		/* fall through */
	case PANEL_NO_BONUS_SHOW:
		object_cursor->sprite_frame = object_cursor->ring_tally_player.result_frames->no_bonus_frame;
		queue_sprite_in_layer();
		current_object = object_cursor->ring_tally_player.bonus_label;
		queue_sprite_in_layer();
		current_object = object_cursor->ring_tally_player.ring_icon;
		queue_sprite_in_layer();
		queue_panel_digits();
		return;
	}
}

/* the panel's digit sprites to the rings counted so far */
static void show_rings_counted(void)
{
	const uint32_t digits = to_bcd((uint8_t)object_cursor->ring_tally_player.rings_counted);

	current_object = object_cursor->ring_tally_player.units_digit;
	current_object->sprite_frame = ring_tally_digits[digits & 0xF];
	current_object = object_cursor->ring_tally_player.tens_digit;
	current_object->sprite_frame = ring_tally_digits[(digits >> 4) & 0xF];
	current_object = object_cursor->ring_tally_player.hundreds_digit;
	current_object->sprite_frame = ring_tally_digits[(digits >> 8) & 0xF];
}

/* Draws the panel (leading zeros hidden) and every 2 frames shows one more ring up to ring_total
   (rings_counted and ring_total compare as signed bytes); then it counts out of
   ring_tally_panels_counting (the last sets ring_tally_counted) and goes to the bonus step, or past it. */
void update_ring_tally_panel_count_up(void)
{
	queue_sprite_in_layer();
	current_object = object_cursor->ring_tally_player.ring_icon;
	queue_sprite_in_layer();
	queue_panel_digits();
	object_cursor->ring_tally_player.step_delay--;
	if (object_cursor->ring_tally_player.step_delay != 0)
		return;
	if (object_cursor->ring_tally_player.rings_counted >= object_cursor->ring_tally_player.panel_ring_total)
	{
		game->ring_tally_panels_counting--;
		if (game->ring_tally_panels_counting == 0)
			game->ring_tally_counted = 1;
		object_cursor->ring_tally_player.step++;
		if (object_cursor->tally_gets_bonus == 0)
			object_cursor->ring_tally_player.step += PANEL_NO_BONUS - PANEL_BONUS;
	}
	show_rings_counted();
	object_cursor->ring_tally_player.step_delay = 2;
	object_cursor->ring_tally_player.rings_counted++;
}

/* Every 2 frames the panel's backdrop (the concentric squares) takes the next of
   the 7 ring_tally_backdrop_palettes. */
void cycle_ring_tally_backdrop_palette(void)
{
	object_cursor->ring_tally_player.palette_delay--;
	if (object_cursor->ring_tally_player.palette_delay != 0)
		return;
	object_cursor->ring_tally_player.palette_delay = 2;
	object_cursor->ring_tally_player.palette_index++;
	if (object_cursor->ring_tally_player.palette_index > 6)
		object_cursor->ring_tally_player.palette_index = 0;
	current_object = object_cursor->ring_tally_player.backdrop;
	current_object->sprite_palette = ring_tally_backdrop_palettes[(uint8_t)object_cursor->ring_tally_player.palette_index] | 0x8000;
}
