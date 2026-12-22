/**
 *    Name:        scenes/ring_tally.c
 *    Description: the ring tally after a stage (game mode 0x1D): the total and the players' panels
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Game mode 0x1D's start: ring_tally_percent = the players' stage rings * 100 /
   stage_ring_counts[stage]; at stage_ring_bonus_percents[stage] or more the players with the most rings
   get the bonus (pick_ring_bonus_players). A panel per player in the game, the percentage, the ticker
   and the end sound. */
void start_ring_tally(uint32_t *p_stage_rings_3, uint32_t *p_player_3_out_flags, uint32_t *p_ring_total, struct object **p_p2_object, struct object **p_p3_object, struct object **p_object)
{
	uint16_t bonus_percent = 0;
	uint32_t ignored = 0, percent_fixed = 0, ring_total = 0, stage_index = 0, stage_rings = 0, stage_rings_2 = 0, stage_rings_3 = 0;
	struct object *object_2 = NULL, *object_3 = NULL, *object_4 = NULL, *object_5 = NULL;
	struct player *player = NULL, *player_1 = NULL, *player_3 = NULL;
	uint32_t out_flags = 0;

	game->stage_results_done = 0u;
	game->ring_tally_panels_counting = 0u;
	game->ring_tally_counted = 0u;
	player_1 = &game->players[0];
	object_2 = pointer_if_any(PLAYER_BLOCK(2));
	player_3 = &game->players[2];
	object_3 = object_from_link(game->players[0].object);
	object_4 = object_from_link(game->players[1].object);
	object_5 = object_from_link(game->players[2].object);
	stage_rings = game->player_1_stage_rings;
	stage_rings_2 = game->player_2_stage_rings;
	stage_rings_3 = game->player_3_stage_rings;
	stage_index = game->stage;
	bonus_percent = stage_ring_bonus_percents[stage_index];
	ring_total = stage_ring_counts[stage_index];
	percent_fixed = divide_s32((uint32_t)(uint16_t)(stage_rings + stage_rings_2 + stage_rings_3) << 16, ring_total) * 0x64u;
	if ((percent_fixed & 0x800u) != 0u)
		percent_fixed += 0x100u;
	percent_fixed = percent_fixed >> 16;
	game->ring_tally_percent = percent_fixed;
	stage_rings = stage_rings | 0x100u;
	stage_rings_2 = stage_rings_2 | 0x100u;
	stage_rings_3 = stage_rings_3 | 0x100u;
	player = object_as_player(object_2);
	pick_ring_bonus_players(&stage_rings, &stage_rings_2, &stage_rings_3);
	if ((int16_t)percent_fixed < (int16_t)bonus_percent)
	{
		stage_rings = stage_rings & 0xFFu;
		stage_rings_2 = stage_rings_2 & 0xFFu;
		stage_rings_3 = stage_rings_3 & 0xFFu;
	}
	if ((object_3->flags & 0x10000400u) == 0u)
	{
		ring_total = stage_rings;
		allocate_object_outside_loop(&ignored, &object_2);
		object_set_handler(object_2, FUNCTION_ring_tally_player_1_update);
		object_2->ring_tally_player.started = 0u;
		object_2->hitbox_height = (uint8_t)player_1->stage_rings;
		ring_total = ring_total >> 8;
		object_2->tally_gets_bonus = ring_total;
		object_2->step = 1u;
		object_2->ring_tally_player.character = object_3->kind;
		game->ring_tally_panels_counting++;
		object_2->speed_x = 0x208400;
	}
	if ((object_4->flags & 0x10000400u) == 0u)
	{
		allocate_object_outside_loop(&ignored, &object_2);
		object_set_handler(object_2, FUNCTION_ring_tally_player_2_update);
		object_2->ring_tally_player.started = 0u;
		object_2->hitbox_height = (uint8_t)player->stage_rings;
		object_2->tally_gets_bonus = stage_rings_2 >> 8;
		object_2->step = 2u;
		object_2->ring_tally_player.character = object_4->kind;
		game->ring_tally_panels_counting++;
		object_2->speed_x = 0x208600;
	}
	out_flags = object_5->flags & 0x10000400u;
	*p_player_3_out_flags = out_flags;
	if (out_flags == 0u)
	{
		allocate_object_outside_loop(&ignored, &object_2);
		object_set_handler(object_2, FUNCTION_ring_tally_player_3_update);
		object_2->ring_tally_player.started = 0u;
		object_2->hitbox_height = (uint8_t)player_3->stage_rings;
		stage_rings_3 = stage_rings_3 >> 8;
		object_2->tally_gets_bonus = stage_rings_3;
		object_2->step = 3u;
		object_2->ring_tally_player.character = object_5->kind;
		game->ring_tally_panels_counting++;
		object_2->speed_x = 0x208800;
	}
	allocate_object_outside_loop(&ignored, &object_2);
	object_set_handler(object_2, FUNCTION_ring_tally_percent_update);
	object_2->ring_tally_percent_view.started = 0u;
	object_2->hit_list_next = game->ring_tally_percent;
	allocate_object_outside_loop(&ignored, &object_2);
	object_set_handler(object_2, FUNCTION_ring_tally_ticker_update);
	object_2->ring_tally_ticker.started = 0u;
	allocate_object_outside_loop(&ignored, &object_2);
	object_set_handler(object_2, FUNCTION_ring_tally_end_sound_wait);
	*p_stage_rings_3 = (*p_stage_rings_3 & 0xFFFF0000u) | (stage_rings_3 & 0xFFFFu);
	*p_ring_total = ring_total;
	*p_p2_object = object_4;
	*p_p3_object = object_5;
	*p_object = object_2;
}

/* The three ring counts come with the bonus bit 0x100; it stays only on the players with the most rings
   (ties included). The counts compare as signed bytes, so 0x80 rings or more count as fewer. */
void pick_ring_bonus_players(uint32_t *p_player_1_rings, uint32_t *p_player_2_rings, uint32_t *p_player_3_rings)
{
	uint16_t player_1_rings = (uint16_t)*p_player_1_rings;
	uint16_t player_2_rings = (uint16_t)*p_player_2_rings;
	uint16_t player_3_rings = (uint16_t)*p_player_3_rings;

	if ((uint8_t)player_2_rings == (uint8_t)player_1_rings)
	{
		if ((uint8_t)player_3_rings != (uint8_t)player_1_rings)
		{
			if ((int8_t)player_3_rings < (int8_t)player_1_rings)
				player_3_rings &= 0xFFu;
			else
			{
				player_1_rings &= 0xFFu;
				player_2_rings &= 0xFFu;
			}
		}
	}
	else if ((uint8_t)player_3_rings == (uint8_t)player_2_rings)
	{
		if ((int8_t)player_2_rings < (int8_t)player_1_rings)
		{
			player_2_rings &= 0xFFu;
			player_3_rings &= 0xFFu;
		}
		else
			player_1_rings &= 0xFFu;
	}
	else if ((uint8_t)player_3_rings == (uint8_t)player_1_rings)
	{
		if ((int8_t)player_2_rings < (int8_t)player_1_rings)
			player_2_rings &= 0xFFu;
		else
		{
			player_1_rings &= 0xFFu;
			player_3_rings &= 0xFFu;
		}
	}
	else if ((int8_t)player_2_rings < (int8_t)player_1_rings)
	{
		if ((int8_t)player_3_rings < (int8_t)player_1_rings)
		{
			player_2_rings &= 0xFFu;
			player_3_rings &= 0xFFu;
		}
		else
		{
			player_1_rings &= 0xFFu;
			player_2_rings &= 0xFFu;
		}
	}
	else if ((int8_t)player_3_rings < (int8_t)player_2_rings)
	{
		player_1_rings &= 0xFFu;
		player_3_rings &= 0xFFu;
	}
	else
	{
		player_1_rings &= 0xFFu;
		player_2_rings &= 0xFFu;
	}
	*p_player_1_rings = (*p_player_1_rings & 0xFFFF0000u) | player_1_rings;
	*p_player_2_rings = (*p_player_2_rings & 0xFFFF0000u) | player_2_rings;
	*p_player_3_rings = (*p_player_3_rings & 0xFFFF0000u) | player_3_rings;
}

/* The percentage: the first frame builds "TOTAL RINGS" (0x9E38), the sprite behind the digits (speed_y)
   and the three digits; then the digits roll at random every frame until ring_tally_counted, then show
   the percentage (update_ring_tally_percent). Removed when stage_results_done. */
void ring_tally_percent_update(void)
{
	uint8_t shown_percent = 0;
	uint32_t random_value = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	struct object *object = NULL;

	if (current_object->ring_tally_percent_view.started != 0u)
	{
		if (game->stage_results_done != 0u)
		{
			delete_current_object();
			return;
		}
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->speed_y);
		queue_sprite_in_layer();
		if (game->ring_tally_counted != 0u)
		{
			shown_percent = (uint8_t)object_cursor->hit_list_next;
			update_ring_tally_percent();
			ring_tally_percent_set_digits(shown_percent);
			return;
		}
		object_cursor->ring_tally_percent_view.roll_delay--;
		if (object_cursor->ring_tally_percent_view.roll_delay != 0u)
		{
			ring_tally_percent_draw_digits();
			return;
		}
		object_cursor->ring_tally_percent_view.roll_delay = 1u;
		next_random(&random_value, &ignored_3, &ignored_4);
		ring_tally_percent_set_digits((uint8_t)random_value);
		return;
	}
	current_object->ring_tally_percent_view.started = 1u;
	current_object->sprite_frame = 0x9E38u;
	current_object->sprite_palette = 0xC00u;
	current_object->sprite_palette |= 0x8000u;
	current_object->sprite_scale = 0x100u;
	current_object->screen_y = 0x10;
	current_object->screen_x = 0xA0;
	current_object->sprite_layer = 0u;
	current_object->sprite_flags = 0u;
	allocate_object_2(&ignored, &ignored_2, &object);
	current_object->speed_y = address_of(object);
	object->sprite_frame = 0x9DE0u;
	object->sprite_palette = 0xBA0u;
	object->sprite_palette |= 0x8000u;
	object->sprite_scale = 0x100u;
	object->screen_y = 0x30;
	object->screen_x = 0xA0;
	object->sprite_layer = 1u;
	object->sprite_flags = 0u;
	allocate_object_2(&ignored, &ignored_2, &object);
	current_object->z = address_of(object);
	object->sprite_palette = 0xBF0u;
	object->sprite_palette |= 0x8000u;
	object->sprite_scale = 0x100u;
	object->screen_y = 0x31;
	object->screen_x = 0x9E;
	object->sprite_layer = 0u;
	object->sprite_flags = 0u;
	allocate_object_2(&ignored, &ignored_2, &object);
	current_object->ring_tally_percent_view.tens_digit = address_of(object);
	object->sprite_palette = 0xBF0u;
	object->sprite_palette |= 0x8000u;
	object->sprite_scale = 0x100u;
	object->screen_y = 0x31;
	object->screen_x = 0x8E;
	object->sprite_layer = 0u;
	object->sprite_flags = 0u;
	allocate_object_2(&ignored, &ignored_2, &object);
	current_object->animation = address_of(object);
	object->sprite_palette = 0xBF0u;
	object->sprite_palette |= 0x8000u;
	object->sprite_scale = 0x100u;
	object->screen_y = 0x31;
	object->screen_x = 0x7E;
	object->sprite_layer = 0u;
	object->sprite_flags = 0u;
	current_object->ring_tally_percent_view.roll_delay = 1u;
	current_object->ring_tally_percent_view.blink_delay = 2u;
	current_object->ring_tally_percent_view.blink_index = 0u;
	current_object->ring_tally_percent_view.results_timer = 0x12Cu;
}

/* Sets the three digit sprites (percent_digit_sprites) to shown_percent in BCD (the hundreds 0 or 1),
   then ring_tally_percent_draw_digits. */
void ring_tally_percent_set_digits(uint8_t shown_percent)
{
	uint32_t digit = 0, percent_bcd = 0, percent_digit = 0;

	percent_bcd = shown_percent & 0xFFu;
	convert_to_bcd(&percent_bcd, &digit);
	current_object = pointer_if_any(object_cursor->z);
	percent_bcd &= 0x1FFu;
	percent_digit = (digit & ~0xFFFFu) | percent_bcd;
	percent_digit = percent_digit & ~0xFFF0u;
	current_object->sprite_frame = percent_digit_sprites[percent_digit];
	current_object = pointer_if_any(object_cursor->ring_tally_percent_view.tens_digit);
	percent_digit = (percent_digit & ~0xFFFFu) | percent_bcd;
	percent_digit = percent_digit & ~0xFF0Fu;
	percent_digit = (percent_digit & ~0xFFFFu) | ((uint16_t)percent_digit >> 4);
	current_object->sprite_frame = percent_digit_sprites[percent_digit];
	current_object = pointer_if_any(object_cursor->animation);
	percent_digit = (percent_digit & ~0xFFFFu) | percent_bcd;
	percent_digit = percent_digit & ~0xF0FFu;
	current_object->sprite_frame = percent_digit_sprites[(percent_digit & ~0xFFFFu) | ((uint16_t)percent_digit >> 8)];
	ring_tally_percent_draw_digits();
}

/* Queues the percentage's ones and tens digits in their layers, the hundreds only when it shows a 1
   (frame 0x9DF0). */
void ring_tally_percent_draw_digits(void)
{
	current_object = pointer_if_any(object_cursor->z);
	queue_sprite_in_layer();
	current_object = pointer_if_any(object_cursor->ring_tally_percent_view.tens_digit);
	queue_sprite_in_layer();
	current_object = pointer_if_any(object_cursor->animation);
	if (current_object->sprite_frame == 0x9DF0u)
		queue_sprite_in_layer();
}

/* After results_timer (0x12C frames) stage_results_done; while the percentage is at or above the stage's
   bonus percentage, the sprite behind the digits cycles ring_tally_blink_palettes every 2 frames. */
void update_ring_tally_percent(void)
{
	uint16_t results_timer = 0;

	results_timer = object_cursor->update_ring_tally_percent.results_timer;
	object_cursor->update_ring_tally_percent.results_timer = results_timer - 1u;
	if (results_timer == 1u)
		game->stage_results_done = 1u;
	if ((int16_t)stage_ring_bonus_percents[game->stage] <= (int16_t)object_cursor->hit_list_next)
	{
		object_cursor->update_ring_tally_percent.blink_delay--;
		if (object_cursor->update_ring_tally_percent.blink_delay == 0u)
		{
			object_cursor->update_ring_tally_percent.blink_delay = 2u;
			object_cursor->update_ring_tally_percent.blink_index++;
			object_cursor->update_ring_tally_percent.blink_index &= 3u;
			current_object = pointer_if_any(object_cursor->speed_y);
			current_object->sprite_palette = ring_tally_blink_palettes[object_cursor->update_ring_tally_percent.blink_index];
			current_object->sprite_palette |= 0x8000u;
		}
	}
}

/* Waits for ring_tally_counted; then sound 0x73 if ring_tally_percent is under the stage's bonus
   percentage, and it is removed. */
void ring_tally_end_sound_wait(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (game->ring_tally_counted == 0u)
		return;
	if ((int16_t)game->ring_tally_percent < (int16_t)stage_ring_bonus_percents[game->stage])
	{
		sound_id = 0x73u;
		queue_sound(sound_id, &ignored, &ignored_2);
	}
	delete_current_object();
}

/* The counting sound: 0x83 every 6 frames until ring_tally_counted, then removed. */
void ring_tally_ticker_update(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (current_object->ring_tally_ticker.started == 0u)
	{
		current_object->ring_tally_ticker.started = 1u;
		current_object->timer = 0;
	}
	if (game->ring_tally_counted != 0u)
	{
		delete_current_object();
		return;
	}
	current_object->timer++;
	if (current_object->timer >= 6)
	{
		current_object->timer = 0;
		sound_id = 0x83u;
		queue_sound(sound_id, &ignored, &ignored_2);
	}
}

/* Player 1's panel: the first frame builds it at the left (build_ring_tally_panel) and starts the count;
   then update_ring_tally_panel. */
void ring_tally_player_1_update(void)
{
	uint32_t character = 0;

	if (current_object->ring_tally_player.started != 0u)
	{
		update_ring_tally_panel();
		return;
	}
	character = current_object->ring_tally_player.character;
	build_ring_tally_panel(character);
	current_object->ring_tally_player.step_delay = 4u;
	object_cursor->ring_tally_player.palette_delay = 2u;
	current_object->ring_tally_player.step = 0u;
	current_object->ring_tally_player.rings_counted = 0;
	current_object->ring_tally_player.started = 1u;
}

/* Player 2's panel: built in the middle (screen x 0xA0), or in player 3's place on the right
   (ring_tally_player_3_update) when cabinet_config bit 0 is clear; then update_ring_tally_panel. */
void ring_tally_player_2_update(void)
{
	uint32_t character = 0;

	if (current_object->ring_tally_player.started != 0u)
	{
		update_ring_tally_panel();
		return;
	}
	if ((game->cabinet_config & 1u) == 0u)
	{
		ring_tally_player_3_update();
		return;
	}
	character = current_object->ring_tally_player.character;
	build_ring_tally_panel(character);
	object_cursor->screen_x = 0xA0;
	OBJECT(current_object->ring_tally_player.bonus_label)->screen_x = 0xA0;
	OBJECT(current_object->ring_tally_player.backdrop)->screen_x = 0xA0;
	OBJECT(current_object->ring_tally_player.part_3)->screen_x = 0xA0;
	OBJECT(current_object->ring_tally_player.units_digit)->screen_x = 0xB6;
	OBJECT(current_object->ring_tally_player.tens_digit)->screen_x = 0xAD;
	OBJECT(current_object->ring_tally_player.hundreds_digit)->screen_x = 0xA4;
	current_object->ring_tally_player.step_delay = 4u;
	object_cursor->ring_tally_player.palette_delay = 2u;
	current_object->ring_tally_player.step = 0u;
	current_object->ring_tally_player.rings_counted = 0;
	current_object->ring_tally_player.started = 1u;
}

/* Player 3's panel: built on the right (screen x 0x100); then update_ring_tally_panel. */
void ring_tally_player_3_update(void)
{
	uint32_t character = 0;

	if (current_object->ring_tally_player.started != 0u)
	{
		update_ring_tally_panel();
		return;
	}
	character = current_object->ring_tally_player.character;
	build_ring_tally_panel(character);
	object_cursor->screen_x = 0x100;
	OBJECT(current_object->ring_tally_player.bonus_label)->screen_x = 0x100;
	OBJECT(current_object->ring_tally_player.backdrop)->screen_x = 0x100;
	OBJECT(current_object->ring_tally_player.part_3)->screen_x = 0x100;
	OBJECT(current_object->ring_tally_player.units_digit)->screen_x = 0x116;
	OBJECT(current_object->ring_tally_player.tens_digit)->screen_x = 0x10D;
	OBJECT(current_object->ring_tally_player.hundreds_digit)->screen_x = 0x104;
	current_object->ring_tally_player.step_delay = 4u;
	object_cursor->ring_tally_player.palette_delay = 2u;
	current_object->ring_tally_player.step = 0u;
	current_object->ring_tally_player.rings_counted = 0;
	current_object->ring_tally_player.started = 1u;
}

/* Unused: a lone return left after ring_tally_player_3_update; nothing calls it. */
void ring_tally_player_3_update_spare_return(void)
{
}

/* A player's panel: the portrait of character (ring_tally_portraits, with its result_frames) at 0x40,
   0xA0, and second-pool pieces: the bonus label (0x9EF0, 0x9EF8 without gets_bonus), the backdrop, the
   ring icon and three digits. */
void build_ring_tally_panel(uint32_t character)
{
	uint32_t ignored = 0, ignored_2 = 0;
	struct object *object = NULL;
	const struct ring_tally_portrait *portrait_record = NULL;

	portrait_record = rom_pointer(ring_tally_portraits[character]);
	current_object->sprite_palette = portrait_record->sprite_palette;
	current_object->sprite_palette |= 0x8000u;
	current_object->sprite_frame = portrait_record->sprite_frame;
	current_object->sprite_flags = 0u;
	current_object->sprite_scale = 0x100u;
	current_object->screen_y = 0xA0;
	current_object->screen_x = 0x40;
	current_object->sprite_layer = 0u;
	current_object->build_ring_tally_panel.result_frames = address_of(&portrait_record->no_bonus_frame);
	allocate_object_2(&ignored, &ignored_2, &object);
	current_object->build_ring_tally_panel.bonus_label = address_of(object);
	object->sprite_frame = 0x9EF0u;
	if (current_object->build_ring_tally_panel.gets_bonus == 0u)
		object->sprite_frame = 0x9EF8u;
	object->sprite_palette = 0xC40u;
	object->sprite_palette |= 0x8000u;
	object->screen_x = 0x40;
	object->screen_y = 0x59;
	object->sprite_layer = 0u;
	object->sprite_flags = 0u;
	object->sprite_scale = 0x100u;
	allocate_object_2(&ignored, &ignored_2, &object);
	current_object->build_ring_tally_panel.backdrop = address_of(object);
	object->screen_x = 0x40;
	object->screen_y = 0xA0;
	object->sprite_layer = 1u;
	object->sprite_frame = 0x9DD8u;
	object->sprite_palette = 0xC50u;
	object->sprite_palette |= 0x8000u;
	object->sprite_flags = 0u;
	object->sprite_scale = 0x100u;
	allocate_object_2(&ignored, &ignored_2, &object);
	current_object->build_ring_tally_panel.part_3 = address_of(object);
	object->screen_x = 0x40;
	object->screen_y = 0x70;
	object->sprite_layer = 0u;
	object->sprite_frame = 0x9E90u;
	object->sprite_palette = 0xC20u;
	object->sprite_palette |= 0x8000u;
	object->sprite_flags = 0u;
	object->sprite_scale = 0x100u;
	allocate_object_2(&ignored, &ignored_2, &object);
	current_object->build_ring_tally_panel.units_digit = address_of(object);
	object->screen_x = 0x56;
	object->screen_y = 0x75;
	object->sprite_layer = 0u;
	object->sprite_frame = 0x9E40u;
	object->sprite_palette = 0xC10u;
	object->sprite_palette |= 0x8000u;
	object->sprite_flags = 0u;
	object->sprite_scale = 0x100u;
	allocate_object_2(&ignored, &ignored_2, &object);
	current_object->build_ring_tally_panel.tens_digit = address_of(object);
	object->screen_x = 0x4D;
	object->screen_y = 0x75;
	object->sprite_layer = 0u;
	object->sprite_frame = 0x9E40u;
	object->sprite_palette = 0xC10u;
	object->sprite_palette |= 0x8000u;
	object->sprite_flags = 0u;
	object->sprite_scale = 0x100u;
	allocate_object_2(&ignored, &ignored_2, &object);
	current_object->build_ring_tally_panel.hundreds_digit = address_of(object);
	object->screen_x = 0x44;
	object->screen_y = 0x75;
	object->sprite_layer = 0u;
	object->sprite_frame = 0x9E40u;
	object->sprite_palette = 0xC10u;
	object->sprite_palette |= 0x8000u;
	object->sprite_flags = 0u;
	object->sprite_scale = 0x100u;
}

/* The panel by step: counting up (update_ring_tally_panel_count_up); the bonus (give_result_bonus, the
   character's sound and 0x88), then the bonus result with the backdrop cycling; or, without the bonus,
   sound 0x89 and the other result frame. Removed when stage_results_done. */
void update_ring_tally_panel(void)
{
	uint8_t sound_id = 0;
	uint32_t ignored = 0, ignored_2 = 0, speed_x = 0;

	if (game->stage_results_done != 0u)
	{
		delete_current_object();
		return;
	}
	switch (current_object->update_ring_tally_panel.step)
	{
	case 0:
		update_ring_tally_panel_count_up();
		return;
	case 1:
	case 5:
		speed_x = object_cursor->speed_x;
		give_result_bonus(pointer_if_any(speed_x));
		sound_id = ring_tally_character_sounds[object_cursor->update_ring_tally_panel.character];
		queue_sound(sound_id, &ignored, &ignored_2);
		sound_id = 0x88u;
		queue_sound(sound_id, &ignored, &ignored_2);
		object_cursor->update_ring_tally_panel.step++;
		update_ring_tally_panel_count_up();
		return;
	case 2:
		object_cursor->sprite_frame = object_update_ring_tally_panel_result_frames(object_cursor)->bonus_frame;
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.bonus_label);
		queue_sprite_in_layer();
		cycle_ring_tally_backdrop_palette();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.backdrop);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.part_3);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.units_digit);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.hundreds_digit);
		if (current_object->sprite_frame == 0x9E40u)
		{
			current_object = pointer_if_any(object_cursor->update_ring_tally_panel.tens_digit);
			if (current_object->sprite_frame != 0x9E40u)
				queue_sprite_in_layer();
		}
		else
		{
			queue_sprite_in_layer();
			current_object = pointer_if_any(object_cursor->update_ring_tally_panel.tens_digit);
			queue_sprite_in_layer();
		}
		update_ring_tally_panel_tail();
		return;
	case 3:
		sound_id = 0x89u;
		queue_sound(sound_id, &ignored, &ignored_2);
		object_cursor->update_ring_tally_panel.step++;
		object_cursor->sprite_frame = object_update_ring_tally_panel_result_frames(object_cursor)->no_bonus_frame;
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.bonus_label);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.part_3);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.units_digit);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.hundreds_digit);
		if (current_object->sprite_frame == 0x9E40u)
		{
			current_object = pointer_if_any(object_cursor->update_ring_tally_panel.tens_digit);
			if (current_object->sprite_frame != 0x9E40u)
				queue_sprite_in_layer();
		}
		else
		{
			queue_sprite_in_layer();
			current_object = pointer_if_any(object_cursor->update_ring_tally_panel.tens_digit);
			queue_sprite_in_layer();
		}
		return;
	case 4:
		object_cursor->sprite_frame = object_update_ring_tally_panel_result_frames(object_cursor)->no_bonus_frame;
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.bonus_label);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.part_3);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.units_digit);
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.hundreds_digit);
		if (current_object->sprite_frame == 0x9E40u)
		{
			current_object = pointer_if_any(object_cursor->update_ring_tally_panel.tens_digit);
			if (current_object->sprite_frame != 0x9E40u)
				queue_sprite_in_layer();
		}
		else
		{
			queue_sprite_in_layer();
			current_object = pointer_if_any(object_cursor->update_ring_tally_panel.tens_digit);
			queue_sprite_in_layer();
		}
		return;
	}
}

/* Draws the panel (leading zeros hidden) and every 2 frames shows one more ring up to ring_total
   (rings_counted and ring_total compare as signed bytes); then it counts out of
   ring_tally_panels_counting (the last sets ring_tally_counted) and goes to the bonus step, or past it. */
void update_ring_tally_panel_count_up(void)
{
	uint32_t counted_bcd = 0, ignored = 0;

	queue_sprite_in_layer();
	current_object = pointer_if_any(object_cursor->update_ring_tally_panel.part_3);
	queue_sprite_in_layer();
	current_object = pointer_if_any(object_cursor->update_ring_tally_panel.units_digit);
	queue_sprite_in_layer();
	current_object = pointer_if_any(object_cursor->update_ring_tally_panel.hundreds_digit);
	if (current_object->sprite_frame == 0x9E40u)
	{
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.tens_digit);
		if (current_object->sprite_frame != 0x9E40u)
			queue_sprite_in_layer();
	}
	else
	{
		queue_sprite_in_layer();
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.tens_digit);
		queue_sprite_in_layer();
	}
	object_cursor->update_ring_tally_panel.step_delay--;
	if (object_cursor->update_ring_tally_panel.step_delay != 0u)
		return;
	if (object_cursor->update_ring_tally_panel.rings_counted < object_cursor->update_ring_tally_panel.ring_total)
	{
		counted_bcd = (uint8_t)object_cursor->update_ring_tally_panel.rings_counted;
		convert_to_bcd(&counted_bcd, &ignored);
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.units_digit);
		current_object->sprite_frame = ring_tally_digits[counted_bcd & 0xFu];
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.tens_digit);
		current_object->sprite_frame = ring_tally_digits[(counted_bcd >> 4) & 0xFu];
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.hundreds_digit);
		current_object->sprite_frame = ring_tally_digits[(counted_bcd >> 8) & 0xFu];
		object_cursor->update_ring_tally_panel.step_delay = 2u;
		object_cursor->update_ring_tally_panel.rings_counted++;
		return;
	}
	game->ring_tally_panels_counting--;
	if (game->ring_tally_panels_counting == 0u)
		game->ring_tally_counted = 1u;
	object_cursor->update_ring_tally_panel.step++;
	if (object_cursor->update_ring_tally_panel.gets_bonus != 0u)
	{
		counted_bcd = (uint8_t)object_cursor->update_ring_tally_panel.rings_counted;
		convert_to_bcd(&counted_bcd, &ignored);
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.units_digit);
		current_object->sprite_frame = ring_tally_digits[counted_bcd & 0xFu];
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.tens_digit);
		current_object->sprite_frame = ring_tally_digits[(counted_bcd >> 4) & 0xFu];
		current_object = pointer_if_any(object_cursor->update_ring_tally_panel.hundreds_digit);
		current_object->sprite_frame = ring_tally_digits[(counted_bcd >> 8) & 0xFu];
		object_cursor->update_ring_tally_panel.step_delay = 2u;
		object_cursor->update_ring_tally_panel.rings_counted++;
		return;
	}
	object_cursor->update_ring_tally_panel.step++;
	object_cursor->update_ring_tally_panel.step++;
	counted_bcd = (uint8_t)object_cursor->update_ring_tally_panel.rings_counted;
	convert_to_bcd(&counted_bcd, &ignored);
	current_object = pointer_if_any(object_cursor->update_ring_tally_panel.units_digit);
	current_object->sprite_frame = ring_tally_digits[counted_bcd & 0xFu];
	current_object = pointer_if_any(object_cursor->update_ring_tally_panel.tens_digit);
	current_object->sprite_frame = ring_tally_digits[(counted_bcd >> 4) & 0xFu];
	current_object = pointer_if_any(object_cursor->update_ring_tally_panel.hundreds_digit);
	current_object->sprite_frame = ring_tally_digits[(counted_bcd >> 8) & 0xFu];
	object_cursor->update_ring_tally_panel.step_delay = 2u;
	object_cursor->update_ring_tally_panel.rings_counted++;
}

/* A lone return that update_ring_tally_panel's bonus step calls last; it does nothing. */
void update_ring_tally_panel_tail(void)
{
}

/* Every 2 frames the panel's backdrop (the concentric squares, the piece z points at) takes the next of
   the 7 ring_tally_backdrop_palettes. */
void cycle_ring_tally_backdrop_palette(void)
{
	object_cursor->cycle_ring_tally_backdrop_palette.palette_delay--;
	if (object_cursor->cycle_ring_tally_backdrop_palette.palette_delay != 0u)
		return;
	object_cursor->cycle_ring_tally_backdrop_palette.palette_delay = 2u;
	object_cursor->cycle_ring_tally_backdrop_palette.palette_index++;
	if (object_cursor->cycle_ring_tally_backdrop_palette.palette_index > 6)
		object_cursor->cycle_ring_tally_backdrop_palette.palette_index = 0;
	current_object = pointer_if_any(object_cursor->z);
	current_object->sprite_palette = ring_tally_backdrop_palettes[(uint8_t)object_cursor->cycle_ring_tally_backdrop_palette.palette_index];
	current_object->sprite_palette |= 0x8000u;
}
