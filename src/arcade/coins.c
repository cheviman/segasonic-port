/**
 *    Name:        arcade/coins.c
 *    Description: coins and credits: the coin inputs and counters, the credits and start prompts drawn outside a game
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* From init_system: the settings into credit_coin_cost, credits_per_start, the chute multipliers,
   bonus_adder (1 is free_play), health_setting and starting_health; coin counters and sounds cleared;
   shared_coin_counter_word 0xFC when both multipliers match. The credit blocks get back their credits
   from saved_credits (no coins, at most 9). */
void apply_settings(void)
{
	uint32_t vitality = 0;
	struct saved_bookkeeping saved;

	game->credit_coin_cost = game->setting_coins_per_credit;
	game->credits_per_start = game->setting_credits_to_start;
	game->health_setting = game->setting_difficulty;
	vitality = game->setting_initial_vitality;
	game->starting_health = starting_health_by_vitality[vitality & 3u];
	game->coin_counters[0].on_frames = 0u;
	game->coin_counters[0].off_frames = 0u;
	game->coin_counters[0].pending_coins = 0u;
	game->coin_counters[0].chute_multiplier = 0u;
	game->coin_counters[0].chute_multiplier = game->setting_chute_1_multiplier;
	game->coin_counters[1].on_frames = 0u;
	game->coin_counters[1].off_frames = 0u;
	game->coin_counters[1].pending_coins = 0u;
	game->coin_counters[1].chute_multiplier = 0u;
	game->coin_counters[1].chute_multiplier = game->setting_chute_2_multiplier;
	game->service_coin_sounds = 0u;
	game->coin_sounds = 0u;
	game->shared_coin_counter = (uint8_t)((game->coin_counters[1].chute_multiplier == game->coin_counters[0].chute_multiplier) * 0xFCu);
	game->bonus_adder = game->setting_bonus_adder;
	game->free_play = 0u;
	if (game->bonus_adder == 1u)
		game->free_play = 1u;
	platform_bookkeeping_load(SAVED_BLOCK, &saved);
	for (uint32_t block = 0; block < 3u; block++)
	{
		const int8_t credits = (int8_t)(saved.saved_credits[block] >> 8);

		game->credit_blocks[block] = (struct credit_block){ .credits = credits > 9 ? 9u : (uint8_t)credits };
	}
}

/* At each VBLANK: clears the blocks' changed flags; unless free_play, plays one pending coin and one
   service sound (0x7F), gives every block in use a credit on a service press (inputs_pressed 0x1001),
   adds the coins of the chutes released (bits 2, 3, 6) to the blocks by cabinet_config (add_coin), with
   the bookkeeping, and pulses the coin counters. */
void update_coins(void)
{
	uint8_t changed_flag = 0, coin_inputs = 0, max_credits = 0, sound_id = 0;
	uint16_t coin_credits_added = 0, service_credits_added = 0;
	uint32_t bookkeeping_chute = 0, chute = 0, counter_bit = 0, credit_blocks_left = 0;
	struct saved_bookkeeping saved;
	struct credit_block *block_cursor = NULL, *coin_credit_block = NULL, *credit_block = NULL;
	struct coin_counter *counter_state = NULL;
	uint32_t coins_released = 0;

	block_cursor = &game->credit_blocks[0];
	changed_flag = 0u;
	credit_blocks_left = 3u;
	do
	{
		block_cursor->changed = changed_flag;
		block_cursor = block_cursor + 1;
		credit_blocks_left--;
	} while (credit_blocks_left != 0u);
	if (game->free_play != 0u)
		return;
	if (game->coin_sounds != 0u)
	{
		sound_id = 0x7Fu;
		queue_sound(sound_id);
		game->coin_sounds--;
	}
	if (game->service_coin_sounds != 0u)
	{
		sound_id = 0x7Fu;
		queue_sound(sound_id);
		game->service_coin_sounds--;
	}
	max_credits = 9u;
	service_credits_added = 0u;
	if ((game->inputs_pressed & 0x1001u) != 0u)
	{
		switch (game->cabinet_config)
		{
		case 0:
		case 1:
			break;
		case 2:
			credit_block = &game->credit_blocks[1];
			service_credits_added = add_service_credit(service_credits_added, credit_block, max_credits);
			break;
		case 3:
		case 4:
			credit_block = &game->credit_blocks[2];
			service_credits_added = add_service_credit(service_credits_added, credit_block, max_credits);
			credit_block = &game->credit_blocks[1];
			service_credits_added = add_service_credit(service_credits_added, credit_block, max_credits);
			break;
		}
		credit_block = &game->credit_blocks[0];
		service_credits_added = add_service_credit(service_credits_added, credit_block, max_credits);
		platform_bookkeeping_load(SAVED_BLOCK, &saved);
		saved.service_credits += service_credits_added;
		platform_bookkeeping_store(SAVED_BLOCK, &saved);
	}
	coin_credits_added = 0u;
	coins_released = game->inputs_released & 0x4Cu;
	coin_inputs = (uint8_t)coins_released;
	if (coins_released == 0u)
	{
		if (game->shared_coin_counter == 0u)
		{
			counter_state = &game->coin_counters[1];
			counter_bit = 1u;
			pulse_coin_counter(counter_bit, counter_state, service_credits_added, coin_credits_added);
		}
		counter_state = &game->coin_counters[0];
		counter_bit = 0u;
		pulse_coin_counter(counter_bit, counter_state, service_credits_added, coin_credits_added);
		return;
	}
	coin_credit_block = &game->credit_blocks[0];
	chute = 0u;
	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		if ((coin_inputs & 8u) != 0u)
		{
			bookkeeping_chute = 1u;
			if (game->shared_coin_counter == 0u)
			{
				platform_lamps_set(0x11u);
				chute = 1u;
			}
			else
				platform_lamps_set(0x11u);
			coin_credits_added = add_coin(chute, bookkeeping_chute, coin_credits_added, coin_credit_block, max_credits);
			chute = 0u;
		}
		break;
	case 2:
		if ((coin_inputs & 8u) != 0u)
		{
			platform_lamps_set(0x11u);
			bookkeeping_chute = 1u;
			coin_credits_added = add_coin(chute, bookkeeping_chute, coin_credits_added, coin_credit_block, max_credits);
		}
		coin_credit_block++;
		break;
	case 3:
		if ((coin_inputs & 0x40u) != 0u)
		{
			platform_lamps_set(0x11u);
			bookkeeping_chute = 2u;
			coin_credits_added = add_coin(chute, bookkeeping_chute, coin_credits_added, coin_credit_block, max_credits);
		}
		coin_credit_block++;
		if ((coin_inputs & 8u) != 0u)
		{
			platform_lamps_set(0x11u);
			bookkeeping_chute = 1u;
			coin_credits_added = add_coin(chute, bookkeeping_chute, coin_credits_added, coin_credit_block, max_credits);
		}
		coin_credit_block++;
		break;
	}
	if ((coin_inputs & 4u) != 0u)
	{
		platform_lamps_set(0x11u);
		bookkeeping_chute = 0u;
		coin_credits_added = add_coin(chute, bookkeeping_chute, coin_credits_added, coin_credit_block, max_credits);
	}
	platform_bookkeeping_load(SAVED_BLOCK, &saved);
	saved.coin_credits += coin_credits_added;
	platform_bookkeeping_store(SAVED_BLOCK, &saved);
	if (game->shared_coin_counter == 0u)
	{
		counter_state = &game->coin_counters[1];
		counter_bit = 1u;
		pulse_coin_counter(counter_bit, counter_state, service_credits_added, coin_credits_added);
	}
	counter_state = &game->coin_counters[0];
	counter_bit = 0u;
	pulse_coin_counter(counter_bit, counter_state, service_credits_added, coin_credits_added);
}

/* Pulses a coin counter (cabinet output counter_bit) from its state at counter_state: on for 6 frames,
   off for 6, once per pending coin. Then saves the credits (save_credits) when service_credits or
   coin_credits were added this frame. */
void pulse_coin_counter(uint32_t counter_bit, struct coin_counter *counter_state, uint16_t service_credits, uint16_t coin_credits)
{
	if (counter_state->on_frames == 0u && counter_state->off_frames == 0u)
	{
		if (counter_state->pending_coins != 0u)
		{
			counter_state->pending_coins--;
			platform_outputs_set(platform_outputs() | 1u << counter_bit);
			counter_state->on_frames = 6u;
			counter_state->off_frames = 6u;
		}
	}
	else if (counter_state->on_frames == 0u)
		counter_state->off_frames--;
	else if (--counter_state->on_frames == 0u)
		platform_outputs_set(platform_outputs() & ~(1u << counter_bit));
	if (service_credits != 0u)
	{
		save_credits();
		return;
	}
	if (coin_credits == 0u)
		return;
	save_credits();
}

/* Gives credit_block a service credit unless it already has max_credits: changed flag, credits + 1,
   service_coin_sounds + 1, and its coins and bonus_coins cleared when it reaches the maximum. Hands back
   service_credits + 1, or unchanged when full. */
uint16_t add_service_credit(uint16_t service_credits, struct credit_block *credit_block, uint8_t max_credits)
{
	if (max_credits <= credit_block->credits)
		return service_credits;
	credit_block->changed = 1u;
	service_credits++;
	credit_block->credits++;
	game->service_coin_sounds++;
	if (max_credits <= credit_block->credits)
	{
		credit_block->bonus_coins = 0u;
		credit_block->coins = 0u;
	}
	return service_credits;
}

/* Counts a coin: one more in the bookkeeping of bookkeeping_chute (0 to 2), a pulse more pending for the coin counter of the chute (0 or 1).
   Unless credit_block has max_credits: changed flag, coin_sounds + 1, and the chute's multiplier
   of coins, plus a bonus coin every bonus_adder, become credits at credit_coin_cost each,
   up to max_credits. Hands back coin_credits plus those. */
uint16_t add_coin(uint32_t chute, uint32_t bookkeeping_chute, uint16_t coin_credits, struct credit_block *credit_block, uint8_t max_credits)
{
	uint8_t chute_multiplier = 0, coin_cost = 0, coin_tally = 0;
	uint32_t coins_per_bonus = 0;
	struct saved_bookkeeping saved;

	platform_bookkeeping_load(SAVED_BLOCK, &saved);
	saved.coin_chutes[bookkeeping_chute]++;
	platform_bookkeeping_store(SAVED_BLOCK, &saved);
	game->coin_counters[chute].pending_coins++;
	if (max_credits <= credit_block->credits)
		return coin_credits;
	credit_block->changed = 1u;
	game->coin_sounds++;
	chute_multiplier = game->coin_counters[chute].chute_multiplier;
	coins_per_bonus = game->bonus_adder;
	if (coins_per_bonus != 0u)
	{
		coin_tally = (uint8_t)(credit_block->bonus_coins + chute_multiplier);
		while (coins_per_bonus <= coin_tally)
		{
			credit_block->coins++;
			coin_tally -= coins_per_bonus;
		}
		credit_block->bonus_coins = coin_tally;
	}
	coin_cost = game->credit_coin_cost;
	coin_tally = (uint8_t)(credit_block->coins + chute_multiplier);
	do
	{
		if (coin_tally < coin_cost)
		{
			credit_block->coins = coin_tally;
			return coin_credits;
		}
		coin_tally -= coin_cost;
		coin_credits++;
		credit_block->credits++;
	} while (credit_block->credits < max_credits);
	credit_block->credits = max_credits;
	credit_block->bonus_coins = 0u;
	credit_block->coins = 0u;
	return coin_credits;
}

/* Copies the coins and credits of the three credit blocks to saved_credits, then
   update_bookkeeping_checksum, then copies them to saved_credits_backup. */
void save_credits(void)
{
	static const enum saved_copy copies[2] = { SAVED_BLOCK, SAVED_BACKUP };

	for (uint32_t copy = 0; copy < 2u; copy++)
	{
		struct saved_bookkeeping saved;

		platform_bookkeeping_load(copies[copy], &saved);
		for (uint32_t block = 0; block < 3u; block++)
			saved.saved_credits[block] = game->credit_blocks[block].coins | game->credit_blocks[block].credits << 8;
		platform_bookkeeping_store(copies[copy], &saved);
		if (copy == 0u)
			update_bookkeeping_checksum();
	}
}

/* Draws the credits outside a game, by cabinet_config: with common chutes (0, 1, 4) block 1's count, the
   big prompt over the demos (blink_demo_prompt) and "2 credits 1 play" when credits_per_start is 2 (not
   in free play); with individual chutes each player's block: its count (draw_credit_count) and start
   prompt (blink_start_prompt). */
void draw_attract_credits(void)
{
	uint32_t credits = game->inputs_pressed, blink_bit = game->inputs_released;
	const uint8_t *message_text = NULL, *ignored = NULL;
	struct credit_block *credit_block = NULL;
	const uint16_t *prompt_texts = NULL;
	video_text_place text_position = { 0 };

	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		credit_block = &game->credit_blocks[0];
		text_position = video_text_named(common_credit_position);
		draw_credit_count(credit_block, &credits, &blink_bit, &message_text, &text_position);
		blink_demo_prompt();
		if (game->credits_per_start == 2u && game->free_play == 0u)
		{
			message_text = two_credits_one_play_text_data;
			message_text = print_text_at(message_text, &text_position);
		}
		break;
	case 2:
		credit_block = &game->credit_blocks[1];
		text_position = video_text_named(credit_position_p3);
		draw_credit_count(credit_block, &credits, &blink_bit, &ignored, &text_position);
		text_position = video_text_named(start_prompt_position_p3);
		prompt_texts = start_prompt_texts_data;
		blink_start_prompt(credit_block, prompt_texts, &blink_bit, &ignored, &text_position);
		credit_block = &game->credit_blocks[0];
		text_position = video_text_named(credit_positions_3p[0]);
		draw_credit_count(credit_block, &credits, &blink_bit, &message_text, &text_position);
		text_position = video_text_named(start_prompt_positions_3p[0]);
		prompt_texts = start_prompt_texts_data;
		blink_start_prompt(credit_block, prompt_texts, &blink_bit, &message_text, &text_position);
		break;
	case 3:
		credit_block = &game->credit_blocks[2];
		text_position = video_text_named(credit_position_p3);
		draw_credit_count(credit_block, &credits, &blink_bit, &message_text, &text_position);
		text_position = video_text_named(start_prompt_position_p3);
		prompt_texts = start_prompt_texts_data;
		blink_start_prompt(credit_block, prompt_texts, &blink_bit, &ignored, &text_position);
		credit_block = &game->credit_blocks[1];
		text_position = video_text_named(credit_position_p2);
		draw_credit_count(credit_block, &credits, &blink_bit, &ignored, &text_position);
		text_position = video_text_named(start_prompt_position_p2);
		prompt_texts = start_prompt_texts_data;
		blink_start_prompt(credit_block, prompt_texts, &blink_bit, &ignored, &text_position);
		credit_block = &game->credit_blocks[0];
		text_position = video_text_named(credit_positions_3p[0]);
		draw_credit_count(credit_block, &credits, &blink_bit, &message_text, &text_position);
		text_position = video_text_named(start_prompt_positions_3p[0]);
		prompt_texts = start_prompt_texts_data;
		blink_start_prompt(credit_block, prompt_texts, &blink_bit, &message_text, &text_position);
		break;
	}
}

/* Unused: the undo of draw_attract_credits by cabinet_config: erase_credit_count and erase_start_prompt
   at the common or per-player positions. It takes the positions as they are, not as text cells' (video_text_named), so its writes
   would miss the text map, and with individual chutes they are not all draw_attract_credits' ones. */
void erase_attract_credits(void)
{
	const uint16_t *prompt_texts = NULL;
	video_text_place text_position = {0};

	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		text_position = video_text_place_of(common_credit_position);
		erase_credit_count(text_position);
		text_position = video_text_place_of(common_start_prompt_position);
		prompt_texts = common_start_prompt_texts_data;
		erase_start_prompt(text_position, prompt_texts);
		return;
	case 2:
		text_position = video_text_place_of(credit_position_p2);
		erase_credit_count(text_position);
		text_position = video_text_place_of(start_prompt_position_p2);
		prompt_texts = start_prompt_texts_data;
		erase_start_prompt(text_position, prompt_texts);
		text_position = video_text_place_of(credit_position_p3);
		erase_credit_count(text_position);
		text_position = video_text_place_of(start_prompt_positions_3p[0]);
		prompt_texts = start_prompt_texts_data;
		erase_start_prompt(text_position, prompt_texts);
		return;
	case 3:
		text_position = video_text_place_of(credit_position_p3);
		erase_credit_count(text_position);
		text_position = video_text_place_of(start_prompt_position_p3);
		prompt_texts = start_prompt_texts_data;
		erase_start_prompt(text_position, prompt_texts);
		text_position = video_text_place_of(credit_position_p2);
		erase_credit_count(text_position);
		text_position = video_text_place_of(start_prompt_position_p2);
		prompt_texts = start_prompt_texts_data;
		erase_start_prompt(text_position, prompt_texts);
		text_position = video_text_place_of(credit_position_p3);
		erase_credit_count(text_position);
		text_position = video_text_place_of(start_prompt_positions_3p[0]);
		prompt_texts = start_prompt_texts_data;
		erase_start_prompt(text_position, prompt_texts);
		return;
	}
}

/* Every 16th frame redraws credit_block's start prompt at text_position: erased (the seats'
   outputs off) while bit 5 - frames_per_wait of frame_counter is set; else "Push start button" with
   free_play or enough credits, "Insert coin" with nothing in, or "Insert more coin" ("2 credits start"
   by turns when 2 are needed). Its cabinet_config test changes nothing. */
void CONSOLE_ORIGINAL(blink_start_prompt)(struct credit_block *credit_block, const uint16_t *prompt_texts, uint32_t *p_blink_bit, const uint8_t **p_text, video_text_place *p_text_position)
{
	uint16_t credits = 0;
	uint32_t prompt_index = 0;

	if ((game->frame_counter & 0xFu) == 0u)
	{
		prompt_index = 0u;
		*p_blink_bit = (uint8_t)(5u - game->frames_per_wait);
		if ((game->frame_counter & (1u << (*p_blink_bit & 31u))) != 0u)
		{
			platform_outputs_set(platform_outputs() & ~0xCu);
			*p_text = record_at(prompt_texts, prompt_texts[prompt_index]);
			erase_text_lines(p_text, p_text_position);
			return;
		}
		if (game->free_play != 0u)
		{
			if ((game->cabinet_config & 1u) == 0u && game->setting_moving_seat == 0u)
				stale_depth = DEPTH_BEHIND;
		}
		else
		{
			credits = credit_block->credits;
			if (game->credits_per_start <= credits)
			{
				if ((game->cabinet_config & 1u) == 0u && game->setting_moving_seat == 0u)
					stale_depth = DEPTH_BEHIND;
				*p_text = record_at(prompt_texts, prompt_texts[prompt_index]);
				print_text_lines(p_text, p_text_position);
				return;
			}
			prompt_index = 1u;
			if (game->credits_per_start == 2u)
			{
				(*p_blink_bit)++;
				if ((game->frame_counter & (1u << (*p_blink_bit & 31u))) != 0u)
					prompt_index = 3u;
			}
			if (credit_block->coins == 0u && credits == 0u)
				prompt_index = 2u;
		}
		*p_text = record_at(prompt_texts, prompt_texts[prompt_index]);
		print_text_lines(p_text, p_text_position);
	}
}

/* Unused: turns the seats' outputs off and erases prompt 1 of prompt_texts ("Insert more coin") at
   text_position (erase_text_lines). */
void erase_start_prompt(video_text_place text_position, const uint16_t *prompt_texts)
{
	const uint8_t *text = NULL;

	platform_outputs_set(platform_outputs() & ~0xCu);
	text = record_at(prompt_texts, prompt_texts[1]);
	erase_text_lines(&text, &text_position);
}

/* Redraws credit_block's count at text_position (draw_credit_count_now) the first time, while its bit of
   stage_init_flags (0xF, 0x12, 0x13 for blocks 1 to 3) is clear, or when the block's changed flag is
   set. */
void draw_credit_count(struct credit_block *credit_block, uint32_t *p_credits, uint32_t *p_coins_per_credit, const uint8_t **p_text, video_text_place *p_text_position)
{
	uint32_t drawn_bit = 0;
	uint32_t old_flags = 0;

	drawn_bit = 0xFu;
	if (credit_block != &game->credit_blocks[0])
	{
		drawn_bit = 0x12u;
		if (credit_block != &game->credit_blocks[1])
			drawn_bit = 0x13u;
	}
	old_flags = game->stage_init_flags;
	game->stage_init_flags = old_flags | (1u << (drawn_bit & 31u));
	if ((old_flags & (1u << (drawn_bit & 31u))) == 0u || credit_block->changed != 0u)
		draw_credit_count_now(credit_block, p_credits, p_coins_per_credit, p_text, p_text_position);
}

/* the text cell 'cells' to the right of place */
static video_text_place text_beside(video_text_place place, int32_t cells)
{
	video_text_move(&place, (uint32_t)cells);
	return place;
}

/* Draws credit_block's count at text_position: "Free play" with
   free_play; else "credit" ("credits" from 2), the count as two BCD digits (one below 10), then the
   coins toward the next credit as a small fraction over credit_coin_cost (draw_fraction), cleared when
   none or when a credit costs 1 coin. */
void CONSOLE_ORIGINAL(draw_credit_count_now)(struct credit_block *credit_block, uint32_t *p_credits, uint32_t *p_coins_per_credit, const uint8_t **p_text, video_text_place *p_text_position)
{
	video_text_place text_position = *p_text_position;
	uint8_t r1 = 0, attribute = 0;
	uint32_t plural_cell = 0;
	uint8_t tens_nibble = 0;

	if (game->free_play != 0u)
	{
		*p_text = free_play_text_data;
		print_text_here(p_text, p_text_position);
		return;
	}
	*p_text = credits_label_text_data;
	plural_cell = print_text_here(p_text, &text_position);
	r1 = credit_block->credits;
	if (r1 >= 2u)
	{
		plural_cell = (plural_cell & ~0xFFu) | 0x73u;
		video_text_word(text_beside(text_position, -2), plural_cell);
	}
	plural_cell = (plural_cell & ~0xFFu) | r1;
	plural_cell = (plural_cell & ~0xFFu) | ((uint8_t)plural_cell / 0xAu);
	r1 = r1 % 0xAu;
	tens_nibble = plural_cell << 4;
	plural_cell = (plural_cell & ~0xFFu) | tens_nibble;
	if (tens_nibble == 0u)
	{
		video_text_word(text_beside(text_position, 1), 0u);
		video_text_left(&text_position);
	}
	plural_cell = plural_cell | r1;
	*p_credits = plural_cell;
	*p_credits = draw_credit_digits(plural_cell, *p_credits, text_position);
	video_text_move(&text_position, 2u);
	*p_coins_per_credit = game->credit_coin_cost;
	if (*p_coins_per_credit != 1u)
	{
		*p_credits = credit_block->coins;
		if (*p_credits != 0u)
		{
			attribute = 0u;
			*p_text_position = text_position;
			draw_fraction(attribute, p_credits, p_coins_per_credit, p_text_position);
			return;
		}
	}
	video_text_words(text_position, 0u, 0u);
	*p_text_position = text_position;
}

/* Unused: hands back the pixel rows of a small fraction: numerator_top_rows and numerator_bottom_rows
   from fraction_digit_font for numerator, 3 rows higher, and denominator_top_rows and
   denominator_bottom_rows for denominator ORed with the slash (fraction_slash_top_rows,
   fraction_slash_bottom_rows). */
void build_fraction_glyph(uint32_t numerator, uint32_t denominator, uint32_t *p_numerator_top_rows, uint32_t *p_numerator_bottom_rows, uint32_t *p_denominator_top_rows, uint32_t *p_denominator_bottom_rows)
{
	const uint32_t *numerator_rows = record_at(fraction_digit_font_data, 3u + numerator * 8u);
	const uint32_t *denominator_rows = record_at(fraction_digit_font_data, denominator * 8u);

	*p_numerator_top_rows = numerator_rows[0];
	*p_numerator_bottom_rows = numerator_rows[1];
	*p_denominator_top_rows = denominator_rows[0] | fraction_slash_top_rows;
	*p_denominator_bottom_rows = denominator_rows[1] | fraction_slash_bottom_rows;
}

/* Unused: blanks the credit line at text_position: erase_text_here over credits_label_text ("credit "),
   then over the record after it, the 4 cells of the count and fraction. Only erase_attract_credits calls
   it. */
void erase_credit_count(video_text_place text_position)
{
	uint16_t cell = 0;
	const uint8_t *text = NULL;

	text = credits_label_text_data;
	cell = 0u;
	erase_text_here(cell, &text, &text_position);
	erase_text_here(cell, &text, &text_position);
}

/* credit_pool into the low byte of a copy's coin credits */
static void save_credit_pool(enum saved_copy copy)
{
	struct saved_bookkeeping saved;

	platform_bookkeeping_load(copy, &saved);
	saved.coin_credits = (uint16_t)((saved.coin_credits & 0xFF00u) | game->credit_pool);
	platform_bookkeeping_store(copy, &saved);
}

/* Unused: unless free_play, adds credits_to_add to credit_pool, at most 9 (credit_pool_coins cleared at
   the cap), and copies it to the bookkeeping's coin credits and its backup copy around
   update_bookkeeping_checksum. Hands back the credits added in its low byte (0 with free play). */
uint32_t add_to_credit_pool(uint32_t credits_to_add)
{
	uint8_t credits_added = 0, excess = 0;
	uint32_t result = 0;
	uint8_t new_total = 0;

	if (game->free_play != 0u)
	{
		credits_to_add &= ~0xFFu;
		return credits_to_add;
	}
	credits_added = (uint8_t)credits_to_add;
	new_total = credits_to_add + game->credit_pool;
	excess = (uint8_t)(new_total - 9u);
	if ((int8_t)new_total >= 9)
	{
		game->credit_pool_coins = 0u;
		credits_added -= excess;
	}
	game->credit_pool += credits_added;
	save_credit_pool(SAVED_BLOCK);
	update_bookkeeping_checksum();
	save_credit_pool(SAVED_BACKUP);
	result = credits_added;
	return result;
}

/* Unused: unless free_play, takes credits_to_take from credit_pool and copies it to
   the bookkeeping's coin credits and its backup copy around update_bookkeeping_checksum. */
void take_from_credit_pool(uint8_t credits_to_take)
{
	if (game->free_play == 0u)
	{
		game->credit_pool -= credits_to_take;
		save_credit_pool(SAVED_BLOCK);
		update_bookkeeping_checksum();
		save_credit_pool(SAVED_BACKUP);
	}
}

/* The place of the current player's text, by the cabinet's number of players */
static video_text_place player_credit_text_place(const uint16_t *positions_2p, const uint16_t *positions_3p)
{
	const uint16_t *positions = (game->cabinet_config & 1u) == 0u ? positions_2p : positions_3p;

	return video_text_named(positions[current_object->player]);
}

/* The credits the current player can use, drawn at once: those of p1_coins, or of the player's own credit block
   when cabinet_config is 2 or 3. */
void draw_player_credits(void)
{
	struct credit_block *credit_block = NULL;
	uint32_t credits = 0, coins_per_credit = 0;
	const uint8_t *credit_text = NULL;
	video_text_place place = {0};

	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		credit_block = &game->credit_blocks[0];
		break;
	case 2:
	case 3:
		credit_block = &game->credit_blocks[current_object->player];
		break;
	}
	place = player_credit_text_place(credit_positions_2p, credit_positions_3p);
	draw_credit_count_now(credit_block, &credits, &coins_per_credit, &credit_text, &place);
}

/* Blinks the start prompt (blink_start_prompt, start_prompt_texts) at the player's prompt position, with
   the credits of p1_coins, or of the player's own credit block when cabinet_config is 2 or 3. */
void CONSOLE_ORIGINAL(draw_player_start_prompt)(void)
{
	struct credit_block *credit_block = NULL;
	uint32_t blink_bit = 0;
	const uint8_t *text = NULL;
	video_text_place prompt_position = {0};

	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		credit_block = &game->credit_blocks[0];
		break;
	case 2:
	case 3:
		credit_block = &game->credit_blocks[current_object->player];
		break;
	default:
		unreachable();
	}
	prompt_position = player_credit_text_place(start_prompt_positions_2p, start_prompt_positions_3p);
	blink_start_prompt(credit_block, start_prompt_texts_data, &blink_bit, &text, &prompt_position);
}

/* Joins the player when it has cost credits (none on free play) and its start button (trackball button
   with setting_no_start_buttons) is newly pressed, from the shared or its own credit block by
   cabinet_config: credits taken, cabinet event written, the seat's output off on 2-player setups,
   credits saved, -1 handed back; else joined. */
uint32_t pay_and_join(uint8_t cost)
{
	uint32_t joined = 0u;
	uint8_t cabinet_event = 0;
	uint32_t bit = 0, start_bit = 0;
	struct credit_block *credit_block = NULL;

	if (game->free_play != 0u)
		cost = 0u;
	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		if (game->credit_blocks[0].credits < cost)
			return joined;
		credit_block = &game->credit_blocks[0];
		switch (current_object->player)
		{
		case 0:
		case 3:
			start_bit = 4u;
			if (game->setting_no_start_buttons != 0u)
				start_bit = 0x10u;
			break;
		case 1:
			start_bit = 5u;
			if (game->setting_no_start_buttons != 0u)
				start_bit = 0x18u;
			break;
		case 2:
			start_bit = 7u;
			if (game->setting_no_start_buttons != 0u)
				start_bit = 0x12u;
			break;
		}
		if ((game->inputs_pressed & (1u << (start_bit & 31u))) == 0u)
			return joined;
		break;
	case 2:
		if (current_object->player != 1u)
		{
			if (current_object->player != 0u || game->credit_blocks[0].credits < cost)
				return joined;
			credit_block = &game->credit_blocks[0];
			bit = 0x10u;
			if (game->setting_no_start_buttons == 0u)
				bit = 4u;
			if ((game->inputs_pressed & (1u << (bit & 31u))) == 0u)
				return joined;
		}
		else
		{
			if (game->credit_blocks[1].credits < cost)
				return joined;
			credit_block = &game->credit_blocks[1];
			bit = 0x18u;
			if (game->setting_no_start_buttons == 0u)
				bit = 5u;
			if ((game->inputs_pressed & (1u << (bit & 31u))) == 0u)
				return joined;
		}
		break;
	case 3:
		if (current_object->player != 2u)
		{
			if (current_object->player != 1u)
			{
				if (current_object->player != 0u || game->credit_blocks[0].credits < cost)
					return joined;
				credit_block = &game->credit_blocks[0];
				bit = 0x10u;
				if (game->setting_no_start_buttons == 0u)
					bit = 4u;
				if ((game->inputs_pressed & (1u << (bit & 31u))) == 0u)
					return joined;
			}
			else
			{
				if (game->credit_blocks[1].credits < cost)
					return joined;
				credit_block = &game->credit_blocks[1];
				bit = 0x18u;
				if (game->setting_no_start_buttons == 0u)
					bit = 5u;
				if ((game->inputs_pressed & (1u << (bit & 31u))) == 0u)
					return joined;
			}
		}
		else
		{
			if (game->credit_blocks[2].credits < cost)
				return joined;
			credit_block = &game->credit_blocks[2];
			bit = 0x12u;
			if (game->setting_no_start_buttons == 0u)
				bit = 7u;
			if ((game->inputs_pressed & (1u << (bit & 31u))) == 0u)
				return joined;
		}
		break;
	}
	credit_block->credits -= cost;
	credit_block->bonus_coins = 0u;
	cabinet_event = 1u;
	if (current_object->player != 0u)
	{
		cabinet_event = 3u;
		if (current_object->player != 1u)
			cabinet_event = 5u;
	}
	platform_lamps_set(cabinet_event);
	if (current_player->state == PLAYER_CONTINUE)
		platform_lamps_set(cabinet_event);
	if ((game->cabinet_config & 1u) != 0u)
	{
		save_credits();
		joined = 0xFFFFFFFFu;
		return joined;
	}
	bit = 2u;
	if (current_object->player != 0u)
		bit = 3u;
	platform_outputs_set(platform_outputs() & ~(1u << bit));
	save_credits();
	joined = 0xFFFFFFFFu;
	return joined;
}
