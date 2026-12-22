/**
 *    Name:        system/coins.c
 *    Description: coins and credits: the coin inputs and counters, the credits and start prompts drawn outside a game
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* From init_system: the settings into credit_coin_cost, credits_per_start, the chute multipliers,
   bonus_adder (1 is free_play), health_setting and starting_health; coin counters and sounds cleared;
   shared_coin_counter_word 0xFC when both multipliers match. The credit blocks get back their credits
   from saved_credits (no coins, at most 9). */
void apply_settings(void)
{
	uint16_t credit_cap = 0;
	uint32_t credit_blocks_left = 0, credits = 0, saved_cursor = 0, vitality = 0;
	struct credit_block *block_cursor = NULL;

	game->credit_coin_cost = game->setting_coins_per_credit;
	game->credits_per_start = game->setting_credits_to_start;
	game->health_setting = game->setting_difficulty;
	vitality = game->setting_initial_vitality;
	game->starting_health = starting_health_by_vitality[vitality & 3u];
	game->coin_counter_1_on = 0u;
	game->coin_counter_1_off = 0u;
	game->coin_counter_1_pending = 0u;
	game->chute_1_multiplier[0] = 0u;
	game->chute_1_multiplier[0] = game->setting_chute_1_multiplier;
	game->coin_counter_2_on = 0u;
	game->coin_counter_2_off = 0u;
	game->coin_counter_2_pending = 0u;
	game->chute_2_multiplier = 0u;
	game->chute_2_multiplier = game->setting_chute_2_multiplier;
	game->service_coin_sounds = 0u;
	game->coin_sounds = 0u;
	game->shared_coin_counter_word = (uint8_t)((game->chute_2_multiplier == game->chute_1_multiplier[0]) * 0xFCu);
	game->bonus_adder = game->setting_bonus_adder;
	game->free_play = 0u;
	if (game->bonus_adder == 1u)
		game->free_play = 1u;
	credit_cap = 0x900u;
	saved_cursor = saved_credits;
	block_cursor = pointer_to(p1_coins_ADDRESS);
	credit_blocks_left = 3u;
	do
	{
		credits = mem_read16(saved_cursor);
		credits = credits & ~0xFFu;
		saved_cursor += 2u;
		if ((int16_t)credit_cap < (int16_t)credits)
			credits = credit_cap;
		block_cursor->counts_long = credits;
		block_cursor = block_cursor + 1;
		credit_blocks_left--;
	} while (credit_blocks_left != 0u);
}

/* At each VBLANK: clears the blocks' changed flags; unless free_play, plays one pending coin and one
   service sound (0x7F), gives every block in use a credit on a service press (inputs_pressed 0x1001),
   adds the coins of the chutes released (bits 2, 3, 6) to the blocks by cabinet_config (add_coin), with
   the bookkeeping, and pulses the coin counters. */
void update_coins(void)
{
	uint8_t changed_flag = 0, coin_inputs = 0, max_credits = 0, sound_id = 0;
	uint16_t coin_credits_added = 0, service_credits_added = 0;
	uint32_t bookkeeping_chute = 0, chute_offset = 0, coin_credit_block = 0, counter_bit = 0, counter_state = 0, credit_block = 0, credit_blocks_left = 0, ignored = 0, ignored_2 = 0, pending_offset = 0;
	struct credit_block *block_cursor = NULL;
	uint32_t coins_released = 0;

	block_cursor = pointer_to(p1_coins_ADDRESS);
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
		queue_sound(sound_id, &ignored, &ignored_2);
		game->coin_sounds--;
	}
	if (game->service_coin_sounds != 0u)
	{
		sound_id = 0x7Fu;
		queue_sound(sound_id, &ignored, &ignored_2);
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
			credit_block = p2_coins_ADDRESS;
			service_credits_added = add_service_credit(service_credits_added, pointer_to(credit_block), max_credits);
			break;
		case 3:
		case 4:
			credit_block = p3_coins_ADDRESS;
			service_credits_added = add_service_credit(service_credits_added, pointer_to(credit_block), max_credits);
			credit_block = p2_coins_ADDRESS;
			service_credits_added = add_service_credit(service_credits_added, pointer_to(credit_block), max_credits);
			break;
		}
		credit_block = p1_coins_ADDRESS;
		service_credits_added = add_service_credit(service_credits_added, pointer_to(credit_block), max_credits);
		io_write16(bookkeeping_service_credits, io_read16(bookkeeping_service_credits) + service_credits_added);
	}
	coin_credits_added = 0u;
	coins_released = game->inputs_released & 0x4Cu;
	coin_inputs = (uint8_t)coins_released;
	if (coins_released == 0u)
	{
		if (game->shared_coin_counter == 0u)
		{
			counter_state = coin_counter_2_on_ADDRESS;
			counter_bit = 1u;
			pulse_coin_counter(counter_bit, pointer_to(counter_state), service_credits_added, coin_credits_added);
		}
		counter_state = coin_counter_1_on_ADDRESS;
		counter_bit = 0u;
		pulse_coin_counter(counter_bit, pointer_to(counter_state), service_credits_added, coin_credits_added);
		return;
	}
	coin_credit_block = p1_coins_ADDRESS;
	pending_offset = 0x7408u;
	chute_offset = 0u;
	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		if ((coin_inputs & 8u) != 0u)
		{
			bookkeeping_chute = bookkeeping_coin_chute_2;
			if (game->shared_coin_counter == 0u)
			{
				io_write8(cabinet_events, 0x11u);
				pending_offset = 0x740Cu;
				chute_offset = 4u;
			}
			else
				io_write8(cabinet_events, 0x11u);
			coin_credits_added = add_coin(chute_offset, pending_offset, bookkeeping_chute, coin_credits_added, pointer_to(coin_credit_block), max_credits);
			pending_offset = 0x7408u;
			chute_offset = 0u;
		}
		break;
	case 2:
		if ((coin_inputs & 8u) != 0u)
		{
			io_write8(cabinet_events, 0x11u);
			bookkeeping_chute = bookkeeping_coin_chute_2;
			coin_credits_added = add_coin(chute_offset, pending_offset, bookkeeping_chute, coin_credits_added, pointer_to(coin_credit_block), max_credits);
		}
		coin_credit_block += 4u;
		break;
	case 3:
		if ((coin_inputs & 0x40u) != 0u)
		{
			io_write8(cabinet_events, 0x11u);
			bookkeeping_chute = bookkeeping_coin_chute_3;
			coin_credits_added = add_coin(chute_offset, pending_offset, bookkeeping_chute, coin_credits_added, pointer_to(coin_credit_block), max_credits);
		}
		coin_credit_block += 4u;
		if ((coin_inputs & 8u) != 0u)
		{
			io_write8(cabinet_events, 0x11u);
			bookkeeping_chute = bookkeeping_coin_chute_2;
			coin_credits_added = add_coin(chute_offset, pending_offset, bookkeeping_chute, coin_credits_added, pointer_to(coin_credit_block), max_credits);
		}
		coin_credit_block += 4u;
		break;
	}
	if ((coin_inputs & 4u) != 0u)
	{
		io_write8(cabinet_events, 0x11u);
		bookkeeping_chute = bookkeeping_coin_chute_1;
		coin_credits_added = add_coin(chute_offset, pending_offset, bookkeeping_chute, coin_credits_added, pointer_to(coin_credit_block), max_credits);
	}
	io_write16(bookkeeping_coin_credits, io_read16(bookkeeping_coin_credits) + coin_credits_added);
	if (game->shared_coin_counter == 0u)
	{
		counter_state = coin_counter_2_on_ADDRESS;
		counter_bit = 1u;
		pulse_coin_counter(counter_bit, pointer_to(counter_state), service_credits_added, coin_credits_added);
	}
	counter_state = coin_counter_1_on_ADDRESS;
	counter_bit = 0u;
	pulse_coin_counter(counter_bit, pointer_to(counter_state), service_credits_added, coin_credits_added);
}

/* Pulses a coin counter (io_port_d bit counter_bit) from its state at counter_state: on for 6 frames,
   off for 6, once per pending coin. Then saves the credits (save_credits) when service_credits or
   coin_credits were added this frame. */
void pulse_coin_counter(uint32_t counter_bit, struct coin_counter *counter_state, uint16_t service_credits, uint16_t coin_credits)
{
	uint32_t pulse_timers = 0;
	uint8_t on_frames = 0;
	uint32_t port_word_before_on = 0, port_word_before_off = 0;

	pulse_timers = counter_state->pulse_timers;
	if (pulse_timers == 0u)
	{
		if (counter_state->pending_coins != 0u)
		{
			counter_state->pending_coins--;
			port_word_before_on = io_read32(io_port_d);
			io_write32(io_port_d, port_word_before_on | shl32(1u, (int)(counter_bit)));
			counter_state->pulse_timers = 0x606u;
		}
	}
	else if ((uint8_t)pulse_timers == 0u)
		counter_state->off_frames--;
	else
	{
		on_frames = counter_state->on_frames;
		counter_state->on_frames = on_frames - 1u;
		if (on_frames == 1u)
		{
			port_word_before_off = io_read32(io_port_d);
			io_write32(io_port_d, port_word_before_off & ~shl32(1u, (int)(counter_bit)));
		}
	}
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

/* Counts a coin: bookkeeping_chute + 1, a pulse more pending at pending_offset for the coin counter.
   Unless credit_block has max_credits: changed flag, coin_sounds + 1, and the chute's multiplier
   (chute_offset) of coins, plus a bonus coin every bonus_adder, become credits at credit_coin_cost each,
   up to max_credits. Hands back coin_credits plus those. */
uint16_t add_coin(uint32_t chute_offset, uint32_t pending_offset, uint32_t bookkeeping_chute, uint16_t coin_credits, struct credit_block *credit_block, uint8_t max_credits)
{
	uint8_t chute_multiplier = 0, coin_cost = 0, coin_tally = 0;
	uint32_t coins_per_bonus = 0;

	mem_write16(bookkeeping_chute, mem_read16(bookkeeping_chute) + 1u);
	RAM8(GAME_VARIABLES + pending_offset)++;
	if (max_credits <= credit_block->credits)
		return coin_credits;
	credit_block->changed = 1u;
	game->coin_sounds++;
	chute_multiplier = game->chute_1_multiplier[chute_offset];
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
	uint32_t credit_block = 0, dest = 0;

	dest = saved_credits;
	credit_block = p1_coins_ADDRESS;
	copy_credit_counts(dest, pointer_to(credit_block));
	update_bookkeeping_checksum();
	dest = saved_credits_backup;
	credit_block = p1_coins_ADDRESS;
	r14 = copy_credit_counts(dest, pointer_to(credit_block));
}

/* Copies the counts halfword (coins and credits) of three credit blocks, 4 bytes apart from
   credit_block, to dest. */
uint32_t copy_credit_counts(uint32_t dest, struct credit_block *credit_block)
{
	uint32_t r14 = 0;

	r14 = 3u;
	do
	{
		mem_write16(dest, credit_block->counts);
		credit_block = credit_block + 1;
		r14--;
		dest += 2u;
	} while (r14 != 0u);
	return r14;
}

/* Draws the credits outside a game, by cabinet_config: with common chutes (0, 1, 4) block 1's count, the
   big prompt over the demos (blink_demo_prompt) and "2 credits 1 play" when credits_per_start is 2 (not
   in free play); with individual chutes each player's block: its count (draw_credit_count) and start
   prompt (blink_start_prompt). */
void draw_attract_credits(uint32_t *p_credits, uint32_t *p_blink_bit, uint32_t *p_message_text, uint32_t *p_text_position)
{
	uint32_t credit_block = 0, ignored = 0, prompt_texts = 0, text_position = 0;

	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		credit_block = p1_coins_ADDRESS;
		text_position = 0x310000u | common_credit_position;
		{
			video_text_place text_at = video_text_place_of(text_position);
			draw_credit_count(pointer_to(credit_block), p_credits, p_blink_bit, p_message_text, &text_at);
			text_position = video_text_number(text_at);
		}
		*p_credits = blink_demo_prompt((uint16_t)*p_credits, credit_block);
		if (game->credits_per_start == 2u && game->free_play == 0u)
		{
			*p_message_text = two_credits_one_play_text_ADDRESS;
			{
				video_text_place text_at = video_text_place_of(text_position);
				print_text(p_message_text, &text_at);
				text_position = video_text_number(text_at);
			}
		}
		break;
	case 2:
		credit_block = p2_coins_ADDRESS;
		text_position = 0x310000u | credit_position_p3;
		{
			video_text_place text_at = video_text_place_of(text_position);
			draw_credit_count(pointer_to(credit_block), p_credits, p_blink_bit, &ignored, &text_at);
			text_position = video_text_number(text_at);
		}
		text_position = 0x310000u | start_prompt_position_p3;
		prompt_texts = start_prompt_texts_ADDRESS;
		{
			video_text_place text_at = video_text_place_of(text_position);
			blink_start_prompt(pointer_to(credit_block), prompt_texts, p_blink_bit, &ignored, &text_at, &r14);
			text_position = video_text_number(text_at);
		}
		credit_block = p1_coins_ADDRESS;
		text_position = 0x310000u | credit_positions_3p[0];
		{
			video_text_place text_at = video_text_place_of(text_position);
			draw_credit_count(pointer_to(credit_block), p_credits, p_blink_bit, p_message_text, &text_at);
			text_position = video_text_number(text_at);
		}
		text_position = 0x310000u | start_prompt_positions_3p[0];
		prompt_texts = start_prompt_texts_ADDRESS;
		{
			video_text_place text_at = video_text_place_of(text_position);
			blink_start_prompt(pointer_to(credit_block), prompt_texts, p_blink_bit, p_message_text, &text_at, &r14);
			text_position = video_text_number(text_at);
		}
		break;
	case 3:
		credit_block = p3_coins_ADDRESS;
		text_position = 0x310000u | credit_position_p3;
		{
			video_text_place text_at = video_text_place_of(text_position);
			draw_credit_count(pointer_to(credit_block), p_credits, p_blink_bit, p_message_text, &text_at);
			text_position = video_text_number(text_at);
		}
		text_position = 0x310000u | start_prompt_position_p3;
		prompt_texts = start_prompt_texts_ADDRESS;
		{
			video_text_place text_at = video_text_place_of(text_position);
			blink_start_prompt(pointer_to(credit_block), prompt_texts, p_blink_bit, &ignored, &text_at, &r14);
			text_position = video_text_number(text_at);
		}
		credit_block = p2_coins_ADDRESS;
		text_position = 0x310000u | credit_position_p2;
		{
			video_text_place text_at = video_text_place_of(text_position);
			draw_credit_count(pointer_to(credit_block), p_credits, p_blink_bit, &ignored, &text_at);
			text_position = video_text_number(text_at);
		}
		text_position = 0x310000u | start_prompt_position_p2;
		prompt_texts = start_prompt_texts_ADDRESS;
		{
			video_text_place text_at = video_text_place_of(text_position);
			blink_start_prompt(pointer_to(credit_block), prompt_texts, p_blink_bit, &ignored, &text_at, &r14);
			text_position = video_text_number(text_at);
		}
		credit_block = p1_coins_ADDRESS;
		text_position = 0x310000u | credit_positions_3p[0];
		{
			video_text_place text_at = video_text_place_of(text_position);
			draw_credit_count(pointer_to(credit_block), p_credits, p_blink_bit, p_message_text, &text_at);
			text_position = video_text_number(text_at);
		}
		text_position = 0x310000u | start_prompt_positions_3p[0];
		prompt_texts = start_prompt_texts_ADDRESS;
		{
			video_text_place text_at = video_text_place_of(text_position);
			blink_start_prompt(pointer_to(credit_block), prompt_texts, p_blink_bit, p_message_text, &text_at, &r14);
			text_position = video_text_number(text_at);
		}
		break;
	}
	*p_text_position = text_position;
}

/* Unused: the undo of draw_attract_credits by cabinet_config: erase_credit_count and erase_start_prompt
   at the common or per-player positions. It takes the positions without the 0x310000 base, so its writes
   would miss the text map, and with individual chutes they are not all draw_attract_credits' ones. */
void erase_attract_credits(void)
{
	uint32_t prompt_texts = 0;
	video_text_place text_position = {0};

	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		text_position = video_text_place_of(common_credit_position);
		erase_credit_count(text_position);
		text_position = video_text_place_of(common_start_prompt_position);
		prompt_texts = common_start_prompt_texts_ADDRESS;
		erase_start_prompt(text_position, prompt_texts);
		return;
	case 2:
		text_position = video_text_place_of(credit_position_p2);
		erase_credit_count(text_position);
		text_position = video_text_place_of(start_prompt_position_p2);
		prompt_texts = start_prompt_texts_ADDRESS;
		erase_start_prompt(text_position, prompt_texts);
		text_position = video_text_place_of(credit_position_p3);
		erase_credit_count(text_position);
		text_position = video_text_place_of(start_prompt_positions_3p[0]);
		prompt_texts = start_prompt_texts_ADDRESS;
		erase_start_prompt(text_position, prompt_texts);
		return;
	case 3:
		text_position = video_text_place_of(credit_position_p3);
		erase_credit_count(text_position);
		text_position = video_text_place_of(start_prompt_position_p3);
		prompt_texts = start_prompt_texts_ADDRESS;
		erase_start_prompt(text_position, prompt_texts);
		text_position = video_text_place_of(credit_position_p2);
		erase_credit_count(text_position);
		text_position = video_text_place_of(start_prompt_position_p2);
		prompt_texts = start_prompt_texts_ADDRESS;
		erase_start_prompt(text_position, prompt_texts);
		text_position = video_text_place_of(credit_position_p3);
		erase_credit_count(text_position);
		text_position = video_text_place_of(start_prompt_positions_3p[0]);
		prompt_texts = start_prompt_texts_ADDRESS;
		erase_start_prompt(text_position, prompt_texts);
		return;
	}
}

/* Every 16th frame redraws credit_block's start prompt at text_position: erased (io_port_d bits 2-3
   cleared) while bit 5 - frames_per_wait of frame_counter is set; else "Push start button" with
   free_play or enough credits, "Insert coin" with nothing in, or "Insert more coin" ("2 credits start"
   by turns when 2 are needed). Its cabinet_config test changes nothing. */
void blink_start_prompt(struct credit_block *credit_block, uint32_t prompt_texts, uint32_t *p_blink_bit, uint32_t *p_text, video_text_place *p_text_position, uint32_t *p_r14)
{
	uint16_t credits = 0;
	uint32_t prompt_index = 0;
	uint8_t port_d_bits = 0;

	if ((game->frame_counter & 0xFu) == 0u)
	{
		prompt_index = 0u;
		*p_blink_bit = (uint8_t)(5u - game->frames_per_wait);
		if ((game->frame_counter_long & shl32(1u, (int)(*p_blink_bit))) != 0u)
		{
			port_d_bits = io_read8(io_port_d);
			io_write8(io_port_d, port_d_bits & ~0xCu);
			*p_text = prompt_texts + START_PROMPT_TEXT_OFFSETS(prompt_texts)[(int32_t)prompt_index];
			erase_text_lines(p_text, p_text_position);
			return;
		}
		if (game->free_play != 0u)
		{
			if ((game->cabinet_config & 1u) == 0u && game->setting_moving_seat == 0u)
				*p_r14 = p1_coins_ADDRESS;
		}
		else
		{
			credits = credit_block->credits;
			if (game->credits_per_start <= credits)
			{
				if ((game->cabinet_config & 1u) == 0u && game->setting_moving_seat == 0u)
					*p_r14 = p1_coins_ADDRESS;
				*p_text = prompt_texts + START_PROMPT_TEXT_OFFSETS(prompt_texts)[(int32_t)prompt_index];
				print_text_lines(p_text, p_text_position);
				return;
			}
			prompt_index = 1u;
			if (game->credits_per_start == 2u)
			{
				(*p_blink_bit)++;
				if ((game->frame_counter_long & shl32(1u, (int)(*p_blink_bit))) != 0u)
					prompt_index = 3u;
			}
			if (credit_block->coins == 0u && credits == 0u)
				prompt_index = 2u;
		}
		*p_text = prompt_texts + START_PROMPT_TEXT_OFFSETS(prompt_texts)[(int32_t)prompt_index];
		print_text_lines(p_text, p_text_position);
	}
}

/* Unused: clears io_port_d bits 2-3 and erases prompt 1 of prompt_texts ("Insert more coin") at
   text_position (erase_text_lines). */
void erase_start_prompt(video_text_place text_position, uint32_t prompt_texts)
{
	uint32_t text = 0;
	uint8_t port_d_bits = 0;

	port_d_bits = io_read8(io_port_d);
	io_write8(io_port_d, port_d_bits & ~0xCu);
	text = prompt_texts + START_PROMPT_TEXT_OFFSETS(prompt_texts)[1];
	erase_text_lines(&text, &text_position);
}

/* Redraws credit_block's count at text_position (draw_credit_count_now) the first time, while its bit of
   stage_init_flags (0xF, 0x12, 0x13 for blocks 1 to 3) is clear, or when the block's changed flag is
   set. */
void draw_credit_count(struct credit_block *credit_block, uint32_t *p_credits, uint32_t *p_coins_per_credit, uint32_t *p_text, video_text_place *p_text_position)
{
	uint32_t drawn_bit = 0;
	uint32_t old_flags = 0;

	drawn_bit = 0xFu;
	*p_text = p1_coins_ADDRESS;
	if (address_of(credit_block) != p1_coins_ADDRESS)
	{
		drawn_bit = 0x12u;
		*p_text = p2_coins_ADDRESS;
		if (address_of(credit_block) != p2_coins_ADDRESS)
			drawn_bit = 0x13u;
	}
	old_flags = game->stage_init_flags;
	game->stage_init_flags = old_flags | shl32(1u, (int)(drawn_bit));
	if ((old_flags & shl32(1u, (int)(drawn_bit))) == 0u || credit_block->changed != 0u)
		draw_credit_count_now(credit_block, p_credits, p_coins_per_credit, p_text, p_text_position);
}

/* Draws credit_block's count at text_position (kept in credit_text_position): "Free play" with
   free_play; else "credit" ("credits" from 2), the count as two BCD digits (one below 10), then the
   coins toward the next credit as a small fraction over credit_coin_cost (draw_fraction), cleared when
   none or when a credit costs 1 coin. */
void draw_credit_count_now(struct credit_block *credit_block, uint32_t *p_credits, uint32_t *p_coins_per_credit, uint32_t *p_text, video_text_place *p_text_position)
{
	uint32_t text_position = video_text_number(*p_text_position);
	uint8_t r1 = 0, attribute = 0;
	uint32_t ignored = 0, plural_cell = 0;
	uint8_t tens_nibble = 0;

	game->credit_text_position = text_position;
	if (game->free_play != 0u)
	{
		*p_text = free_play_text_ADDRESS;
		*p_text_position = video_text_place_of(text_position);
		print_text_here(&ignored, p_text, p_text_position);
		return;
	}
	*p_text = credits_label_text_ADDRESS;
	{
		video_text_place text_at = video_text_place_of(text_position);
		print_text_here(&plural_cell, p_text, &text_at);
		text_position = video_text_number(text_at);
	}
	r1 = credit_block->credits;
	if (r1 >= 2u)
	{
		plural_cell = (plural_cell & ~0xFFu) | 0x73u;
		mem_write16(text_position - 4u, plural_cell);
	}
	plural_cell = (plural_cell & ~0xFFu) | r1;
	plural_cell = (plural_cell & ~0xFFu) | ((uint8_t)plural_cell / 0xAu);
	r1 = r1 % 0xAu;
	tens_nibble = plural_cell << 4;
	plural_cell = (plural_cell & ~0xFFu) | tens_nibble;
	if (tens_nibble == 0u)
	{
		mem_write16(text_position + 2u, 0u);
		text_position = LINKED(text_position, (uint16_t)(text_position - 2u));
	}
	plural_cell = plural_cell | r1;
	*p_credits = plural_cell;
	{
		video_text_place text_at = video_text_place_of(text_position);
		draw_credit_digits(plural_cell, p_credits, &text_at);
		text_position = video_text_number(text_at);
	}
	text_position = LINKED(text_position, (uint16_t)(text_position + 4u));
	*p_coins_per_credit = game->credit_coin_cost;
	if (*p_coins_per_credit != 1u)
	{
		*p_credits = credit_block->coins;
		if (*p_credits != 0u)
		{
			attribute = 0u;
			*p_text_position = video_text_place_of(text_position);
			draw_fraction(attribute, p_credits, p_coins_per_credit, p_text_position);
			return;
		}
	}
	mem_write32(text_position, 0u);
	*p_text_position = video_text_place_of(text_position);
}

/* Unused: hands back the pixel rows of a small fraction: numerator_top_rows and numerator_bottom_rows
   from fraction_digit_font for numerator, 3 rows higher, and denominator_top_rows and
   denominator_bottom_rows for denominator ORed with the slash (fraction_slash_top_rows,
   fraction_slash_bottom_rows). */
void build_fraction_glyph(uint32_t numerator, uint32_t denominator, uint32_t *p_numerator_top_rows, uint32_t *p_numerator_bottom_rows, uint32_t *p_denominator_top_rows, uint32_t *p_denominator_bottom_rows)
{
	const uint32_t *denominator_rows = NULL;

	numerator = fraction_digit_font_ADDRESS + 0x3u + numerator * 2u * 4u;
	*p_numerator_top_rows = FRACTION_FONT_ROW_LONGS(numerator)[0];
	*p_numerator_bottom_rows = FRACTION_FONT_ROW_LONGS(numerator)[1];
	denominator_rows = rom_pointer(fraction_digit_font_ADDRESS + denominator * 2u * 4u);
	*p_denominator_top_rows = denominator_rows[0] | fraction_slash_top_rows;
	*p_denominator_bottom_rows = denominator_rows[1] | fraction_slash_bottom_rows;
}

/* Unused: blanks the credit line at text_position: erase_text_here over credits_label_text ("credit "),
   then over the record after it, the 4 cells of the count and fraction. Only erase_attract_credits calls
   it. */
void erase_credit_count(video_text_place text_position)
{
	uint16_t cell = 0;
	uint32_t text = 0;

	text = credits_label_text_ADDRESS;
	cell = 0u;
	erase_text_here(cell, &text, &text_position);
	erase_text_here(cell, &text, &text_position);
}

/* Unused: unless free_play, adds credits_to_add to credit_pool, at most 9 (credit_pool_coins cleared at
   the cap), and copies it to bookkeeping_coin_credits and bookkeeping_backup around
   update_bookkeeping_checksum. Hands back the credits added in its low byte (0 with free play). */
uint32_t add_to_credit_pool(uint32_t credits_to_add)
{
	uint8_t credits_added = 0, excess = 0;
	uint32_t crc = 0, result = 0;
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
	io_write8(bookkeeping_coin_credits, game->credit_pool);
	crc = update_bookkeeping_checksum();
	io_write8(bookkeeping_backup, game->credit_pool);
	result = credits_added;
	return result;
}

/* Unused: unless free_play, takes credits_to_take from credit_pool and copies it to
   bookkeeping_coin_credits and bookkeeping_backup around update_bookkeeping_checksum. */
void take_from_credit_pool(uint8_t credits_to_take)
{
	if (game->free_play == 0u)
	{
		game->credit_pool -= credits_to_take;
		io_write8(bookkeeping_coin_credits, game->credit_pool);
		update_bookkeeping_checksum();
		io_write8(bookkeeping_backup, game->credit_pool);
	}
}
