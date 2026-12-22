/**
 *    Name:        scenes/ranking.c
 *    Description: the ranking: entering initials at game over, loading and resetting the table, the TOP15 display
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Starts a player's ranking entry at game over: rings below every record give OUT OF RANK! for 0x78
   frames (the block's handler field 1); else the player's ranking_entry_blocks block (three letters, an
   end mark) with rank, rings, character, stages_reached, time_left 0x4B0 (handler 0). Sets the player's
   bit in ranking_entry_players. */
uint16_t start_ranking_entry(void)
{
	uint8_t ranking_size = 0;
	uint16_t rings = 0;
	uint32_t entry_x_index = 0, next_block = 0, pieces_left = 0, player = 0, rank = 0, x_index = 0;
	struct object *block = NULL, *object = NULL, *piece = NULL, *piece_copy = NULL, *previous_block = NULL;
	struct ranking_record *record = NULL;

	current_player->game_over_done = 0u;
	rings = current_player->rings;
	rank = 0xFu;
	ranking_size = 0xFu;
	record = pointer_to(ranking_ADDRESS);
	do
	{
		if ((int16_t)rings < record->rings)
			break;
		rank--;
		record = record + 1;
	} while (rank != 0u);
	if ((int8_t)ranking_size <= (int8_t)rank)
	{
		player = object_cursor->player;
		game->ranking_entry_players |= shl32(1u, (int)(player));
		block = pointer_if_any(ranking_entry_blocks[player]);
		x_index = object_cursor->player;
		if ((game->cabinet_config & 1u) == 0u)
			x_index += 3u;
		block->screen_x = ranking_entry_x[x_index];
		block->ranking_entry.out_of_rank_timer = 0x78u;
		block->ranking_entry.player_block = address_of(current_player);
		block->handler = 1u;
		return rank;
	}
	player = object_cursor->player;
	game->ranking_entry_players |= shl32(1u, (int)(player));
	block = pointer_if_any(ranking_entry_blocks[player]);
	next_block = LINKED(address_of(block), (uint16_t)(address_of(block) + 0xA0u));
	block->child = next_block;
	object = block;
	init_object(address_of(object));
	pieces_left = 4u;
	do
	{
		piece = pointer_if_any(next_block);
		next_block = (next_block & ~0xFFFFu) | (uint16_t)(next_block + 0x30u);
		piece->child = next_block;
		piece_copy = piece;
		init_object_2(address_of(piece_copy));
		pieces_left--;
	} while (pieces_left != 0u);
	piece->child = OBJECT_NONE;
	block->ranking_entry.player_block = address_of(current_player);
	block->kind = player;
	entry_x_index = player;
	if ((game->cabinet_config & 1u) == 0u)
		entry_x_index += 3u;
	block->screen_x = ranking_entry_x[entry_x_index];
	block->screen_y = 0xD0;
	block->ranking_entry.trackball = ranking_entry_trackballs[player];
	block->ranking_entry.button_bit = ranking_entry_buttons[player];
	block->ranking_entry.time_left = 0x4B0u;
	block->ranking_entry.rank = rank;
	block->ranking_entry.character = current_object->kind;
	block->ranking_entry.rings = current_player->rings;
	block->ranking_entry.stages_reached = current_player->stages_reached;
	block->handler = 0u;
	previous_block = block;
	block = object_child(block);
	block->sprite_frame = 0xA238u;
	block->screen_x = previous_block->screen_x;
	block->screen_y = previous_block->screen_y;
	block->screen_x += 0xDu;
	block->sprite_palette = 0x8AD0u;
	block->letter_fraction = 0x80u;
	previous_block = block;
	block = object_child(block);
	block->sprite_frame = 0xA238u;
	block->screen_x = previous_block->screen_x;
	block->screen_y = previous_block->screen_y;
	block->screen_x += 0xDu;
	block->sprite_palette = 0x8AD0u;
	block->letter_fraction = 0x80u;
	previous_block = block;
	block = object_child(block);
	block->sprite_frame = 0xA238u;
	block->screen_x = previous_block->screen_x;
	block->screen_y = previous_block->screen_y;
	block->screen_x += 0xDu;
	block->sprite_palette = 0x8AD0u;
	block->letter_fraction = 0x80u;
	previous_block = block;
	block = object_child(block);
	block->screen_x = previous_block->screen_x;
	block->screen_y = previous_block->screen_y;
	block->screen_x += 0xDu;
	block->piece_frame = 0x22;
	block->sprite_frame = 0xA230u;
	block->sprite_palette = 0x8AD0u;
	return rank;
}

/* A player's ranking entry (player state 0x2E): OUT OF RANK! blinks for out_of_rank_timer, then
   game_over_done; else the button goes to the next letter (index spawn_arg_1_high, up to 3) or on the
   end mark saves (enter_ranking_initials_save_record); enter_ranking_initials_count_down does the rest.
   jump_offset is only scratch. */
uint16_t enter_ranking_initials(uint32_t jump_offset, uint16_t record)
{
	struct object *object = NULL;
	uint16_t y = 0;
	uint32_t blink_timer = 0, button_bit = 0, palette = 0, player = 0, scale = 0, screen_x = 0, text = 0;
	uint16_t out_of_rank_timer = 0;

	player = object_cursor->player;
	if ((game->ranking_entry_players & shl32(1u, (int)(player))) == 0u)
		return record;
	current_object = pointer_if_any(ranking_entry_blocks[player]);
	if (current_object->handler != 0u)
	{
		out_of_rank_timer = current_object->ranking_entry.out_of_rank_timer;
		current_object->ranking_entry.out_of_rank_timer = out_of_rank_timer - 1u;
		if (out_of_rank_timer == 0u)
		{
			PLAYER(current_object->ranking_entry.player_block)->game_over_done = 1u;
			game->ranking_entry_players &= ~shl32(1u, (int)(object_cursor->player));
			return record;
		}
		blink_timer = current_object->ranking_entry.out_of_rank_timer;
		if ((blink_timer & 3u) != 0u)
		{
			screen_x = (uint16_t)current_object->screen_x;
			y = 0xC8u;
			palette = 0x8F70u;
			scale = 0x100u;
			text = out_of_rank_text_ADDRESS;
			queue_string_at(screen_x, y, &palette, &scale, &text);
		}
		return record;
	}
	object = current_object;
	button_bit = current_object->ranking_entry.button_bit;
	if ((game->inputs_pressed & shl32(1u, (int)(button_bit))) == 0u)
		return enter_ranking_initials_count_down(button_bit, address_of(object));
	if (current_object->spawn_arg_1_high == 3u)
		return enter_ranking_initials_save_record(address_of(object));
	current_object->spawn_arg_1_high++;
	if ((int8_t)current_object->spawn_arg_1_high <= 3)
		return enter_ranking_initials_count_down(button_bit, address_of(object));
	current_object->spawn_arg_1_high = 3u;
	return enter_ranking_initials_count_down(button_bit, address_of(object));
}

/* The ranking entry's frame: time_left counts down (at 0 the record is saved), with the seconds and the
   rank drawn above; trackball x moves between the letters (spawn_arg_1's high byte), trackball y changes
   the chosen one (codes 0-0x2B, into initials); the letters and the end mark are drawn, the chosen one
   blinking. button_bit is only scratch. */
uint16_t enter_ranking_initials_count_down(uint32_t button_bit, uint32_t record)
{
	uint16_t abs_dx = 0, abs_dy = 0, dx = 0, dy = 0, y = 0;
	uint32_t countdown_x = 0, letters_left = 0, links_left = 0, palette = 0, scale = 0, slot = 0, text = 0, text_x = 0;
	struct object *object = NULL;
	struct trackball_motion *trackball = NULL;
	uint16_t time_left = 0, slot_position = 0, letter_position = 0, direction = 0;

	time_left = current_object->ranking_entry.time_left;
	current_object->ranking_entry.time_left = time_left - 1u;
	if (time_left == 0u)
		return enter_ranking_initials_save_record(record);
	countdown_x = (uint16_t)current_object->screen_x;
	y = (uint16_t)(current_object->screen_y - 0x20u);
	palette = 0x8AD0u;
	scale = 0x100u;
	text = countdown_second_texts_ADDRESS + (int32_t)current_object->ranking_entry.time_left / 0x3C * 3u;
	queue_string_at(countdown_x, y, &palette, &scale, &text);
	text_x = (uint16_t)current_object->screen_x;
	text_x = (uint16_t)(text_x + 0x20u);
	y = (uint16_t)(current_object->screen_y - 0x20u);
	palette = 0x8AD0u;
	scale = 0x100u;
	text = ranking_rank_texts_ADDRESS + current_object->ranking_entry.rank * 0xAu;
	queue_string_at(text_x, y, &palette, &scale, &text);
	trackball = pointer_if_any(current_object->ranking_entry.trackball);
	abs_dx = (uint16_t)trackball->x;
	dx = (uint16_t)abs_dx;
	if ((int16_t)abs_dx < 0)
		abs_dx = (uint16_t)(0u - abs_dx);
	abs_dy = (uint16_t)trackball->y;
	dy = (uint16_t)abs_dy;
	if ((int16_t)abs_dy < 0)
		abs_dy = (uint16_t)(0u - abs_dy);
	if ((int16_t)abs_dy < (int16_t)abs_dx)
	{
		slot_position = current_object->spawn_arg_1 + dx;
		current_object->spawn_arg_1 = slot_position;
		if ((int16_t)slot_position < 0)
			current_object->spawn_arg_1 = 0u;
		if (current_object->spawn_arg_2_high != current_object->spawn_arg_1_high)
		{
			current_object->spawn_arg_1_low = 0x80u;
			current_object->spawn_arg_2 = current_object->spawn_arg_1;
		}
	}
	links_left = current_object->spawn_arg_1_high;
	slot = links_left;
	links_left = (uint8_t)(links_left + 1u);
	if ((int8_t)links_left > 4)
	{
		current_object->spawn_arg_1_high = 3u;
		links_left = 4u;
		slot = 3u;
	}
	do
	{
		current_object = object_child(current_object);
		links_left--;
	} while (links_left != 0u);
	current_object->piece_value = 1u;
	if (slot != 3u && dy != 0u)
	{
		letter_position = current_object->projected_x + dy;
		current_object->projected_x = letter_position;
		if ((int16_t)letter_position < 0)
		{
			current_object->letter_code = 0x2B;
			current_object->hud_anim_repeats = 0;
		}
		if (current_object->letter_code > 0x2B)
			current_object->letter_code = 0;
		if ((uint8_t)current_object->piece_frame != (uint8_t)current_object->letter_code)
			current_object->letter_fraction = 0x80u;
		current_object->projected_y_fraction = current_object->projected_x;
		mem_write8(ranking_initial_fields[slot] + record, current_object->letter_code);
	}
	current_object = pointer_if_any(ranking_entry_blocks[object_cursor->player]);
	letters_left = 3u;
	do
	{
		current_object = object_child(current_object);
		if (current_object->piece_value == 0u)
			queue_sprite_on_top();
		else
		{
			current_object->piece_value = 0u;
			current_object->sprite_frame = ranking_letter_sprites[(uint8_t)current_object->letter_code];
			current_object->direction++;
			if ((current_object->direction & 3u) != 0u)
				queue_sprite_on_top();
		}
		object = current_object;
		letters_left--;
	} while (letters_left != 0u);
	current_object = object_child(current_object);
	if (current_object->piece_value != 0u)
	{
		current_object->piece_value = 0u;
		direction = current_object->direction;
		current_object->direction = direction - 1u;
		if (direction != 0u)
		{
			current_object->screen_x = object->screen_x;
			current_object->screen_y = object->screen_y;
			current_object->screen_x += 0x18u;
			queue_sprite_on_top();
		}
		else
			current_object->direction = 3u;
		current_object = object_cursor;
		return record;
	}
	current_object->screen_x = object->screen_x;
	current_object->screen_y = object->screen_y;
	current_object->screen_x += 0x18u;
	queue_sprite_on_top();
	current_object = object_cursor;
	return record;
}

/* Ends the entry (game_over_done): if the rings beat the lowest record, the lower records move down one
   and the new one goes in (initials 'sex', 'xxx', 'x x' and 'xx ' become 'tak'), ranking is copied to
   saved_ranking and ranking_checksum recomputed. Clears the player's bit in ranking_entry_players. */
uint16_t enter_ranking_initials_save_record(uint32_t record)
{
	uint16_t rings = 0;
	uint32_t copy_dest = 0, count = 0, crc = 0, data = 0, ignored = 0, initials = 0, record_initials = 0, record_rings = 0, records_left = 0;
	struct ranking_record *copy_source = NULL, *dest = NULL, *read_cursor = NULL;

	PLAYER(current_object->ranking_entry.player_block)->game_over_done = 1u;
	rings = (uint16_t)current_object->ranking_entry.rings;
	read_cursor = pointer_to(ranking_ADDRESS);
	if ((int16_t)rings < (int16_t)game->ranking)
	{
		current_object = object_cursor;
		game->ranking_entry_players &= ~shl32(1u, (int)(object_cursor->player));
		return record;
	}
	dest = read_cursor;
	record = 0xEu;
	read_cursor++;
	do
	{
		record_rings = read_cursor->rings_long;
		if ((int16_t)rings < (int16_t)read_cursor->rings)
			break;
		record_initials = read_cursor->initials;
		dest->rings_long = record_rings;
		dest->initials = record_initials;
		record--;
		read_cursor++;
		dest++;
	} while (record != 0u);
	initials = current_object->ranking_entry.initials;
	if (initials == INITIALS_SEX || initials == INITIALS_XXX || initials == INITIALS_X_X || initials == INITIALS_XX_)
		current_object->ranking_entry.initials = INITIALS_TAK;
	dest->rings = current_object->ranking_entry.rings;
	dest->character = current_object->ranking_entry.character;
	dest->stages_reached = current_object->ranking_entry.stages_reached;
	dest->first_initial = current_object->ranking_entry.first_initial;
	dest->second_initial = (uint8_t)(current_object->ranking_entry.initials >> 8u);
	dest->third_initial = (uint8_t)(current_object->ranking_entry.initials >> 16u);
	dest->initials_pad = (uint8_t)(current_object->ranking_entry.initials >> 24u);
	copy_source = pointer_to(ranking_ADDRESS);
	copy_dest = saved_ranking;
	records_left = 0xFu;
	do
	{
		mem_write32(copy_dest, copy_source->rings_long);
		copy_dest += 4u;
		mem_write32(copy_dest, copy_source->initials);
		records_left--;
		copy_source++;
		copy_dest += 4u;
	} while (records_left != 0u);
	data = ranking_ADDRESS;
	count = 0x78u;
	compute_crc16(count, &crc, &data, &ignored);
	io_write16(ranking_checksum, crc);
	current_object = object_cursor;
	game->ranking_entry_players &= ~shl32(1u, (int)(object_cursor->player));
	return record;
}

/* Loads ranking from saved_ranking when compute_crc16 of it (0x78 bytes) matches ranking_checksum, else
   reset_ranking; hands back what copy_ranking_records does. */
uint32_t load_ranking(void)
{
	uint32_t count = 0, count_2 = 0, crc = 0, data = 0, dest = 0, ignored = 0, source = 0;

	data = saved_ranking;
	count_2 = 0x78u;
	compute_crc16(count_2, &crc, &data, &ignored);
	if (io_read16(ranking_checksum) != crc)
		return reset_ranking();
	source = saved_ranking;
	dest = ranking_ADDRESS;
	count = 0xFu;
	return copy_ranking_records(source, dest, count);
}

/* Fills ranking with default_ranking's 15 records (their ASCII initials through
   ascii_to_ranking_letter), then copies it to saved_ranking with ranking_checksum
   (copy_ranking_records). */
uint32_t reset_ranking(void)
{
	uint8_t letter = 0;
	uint32_t count = 0, dest = 0, records_left = 0, source = 0;
	const struct default_ranking_record *read_cursor = NULL;
	struct ranking_record *write_cursor = NULL;
	uint8_t second_letter = 0, third_letter = 0, last_byte = 0;

	read_cursor = default_ranking_data;
	write_cursor = pointer_to(ranking_ADDRESS);
	records_left = 0xFu;
	do
	{
		write_cursor->rings = read_cursor->rings;
		set_bytes16(&write_cursor->character_and_stages, read_cursor->character_and_stages);
		letter = read_cursor->first_letter;
		letter = ascii_to_ranking_letter(letter);
		write_cursor->first_initial = letter;
		second_letter = read_cursor->second_letter;
		letter = second_letter;
		letter = ascii_to_ranking_letter(letter);
		write_cursor->second_initial = letter;
		third_letter = read_cursor->third_letter;
		letter = third_letter;
		letter = ascii_to_ranking_letter(letter);
		write_cursor->third_initial = letter;
		last_byte = read_cursor->letters_pad;
		read_cursor++;
		write_cursor->initials_pad = last_byte;
		records_left--;
		write_cursor++;
	} while (records_left != 0u);
	source = ranking_ADDRESS;
	dest = saved_ranking;
	count = 0xFu;
	return copy_ranking_records(source, dest, count);
}

/* Copies count 8-byte ranking records from source to dest, then ranking_checksum = compute_crc16 of
   ranking (0x78 bytes); hands back compute_crc16's polynomial. */
uint32_t copy_ranking_records(uint32_t source, uint32_t dest, uint32_t count)
{
	uint32_t count_2 = 0, crc = 0, data = 0, polynomial = 0;

	do
	{
		mem_write32(dest, mem_read32(source));
		source += 4u;
		dest += 4u;
		mem_write32(dest, mem_read32(source));
		count--;
		source += 4u;
		dest += 4u;
	} while (count != 0u);
	data = ranking_ADDRESS;
	count_2 = 0x78u;
	compute_crc16(count_2, &crc, &data, &polynomial);
	io_write16(ranking_checksum, crc);
	return polynomial;
}

/* Turns an initial of default_ranking into a ranking letter code: 'a'-'z' to 0-0x19, ' ' to 0x2B, '3' to
   0x23; any other character hangs in an endless loop. Hands back letter with its low byte replaced. */
uint8_t ascii_to_ranking_letter(uint8_t letter)
{

	if ((int8_t)letter >= 0x61)
	{
		letter -= 0x61u;
		return letter;
	}
	if (letter == 0x20u)
	{
		letter = 0x2Bu;
		return letter;
	}
	do
	{
	} while (letter != 0x33u);
	letter = 0x23u;
	return letter;
}

/* Starts the TOP15 screen: the display object (allocate_object_or_start_list, display) at (0xA0, -0x1A4)
   with the NBG0 picture shown (show_nbg0_picture, whose rows and source it hands back); handler
   build_ranking_display. */
void start_ranking_display(uint32_t display, uint32_t *p_rows, uint32_t *p_source)
{
	uint32_t ignored = 0, ignored_2 = 0;
	struct object *object = NULL, *object_2 = NULL;

	object = allocate_object_or_start_list(NULL);
	object_set_parent(object, object_cursor);
	object->child = OBJECT_NONE;
	init_object(address_of(object));
	object_2 = object;
	show_nbg0_picture(&ignored, p_rows, p_source, &ignored_2);
	object_2->screen_x = 0xA0;
	object_2->screen_y = -0x1A4;
	object_set_handler(object_2, FUNCTION_build_ranking_display);
}

/* Builds the TOP15 screen once: for each of the 15 records (lowest first, rows 15 up to 1) a row of 12
   sprites (rank, initials, portrait, name, four score digits, stage) run by ranking_row_update,
   current_player counting the rows; the five title letters (ranking_title_spin_in), ranking_title_layout
   toggled; then ranking_display_scroll_in. */
void build_ranking_display(void)
{
	uint32_t block = 0, character = 0, first_initial = 0, free_count = 0, hundreds_digit = 0, ignored = 0, ignored_2 = 0, label_second_char = 0, remainder = 0, rows_left = 0, second_initial = 0, stages = 0, tens_digit = 0, third_initial = 0, thousands_digit = 0;
	struct object *object = NULL;
	struct ranking_record *record = NULL;
	const struct ranking_row_number *rank_label = NULL;

	record = pointer_to(ranking_ADDRESS);
	current_player = pointer_if_any(0u);
	rows_left = 0xFu;
	current_object->speed_z = 0x180;
	object_set_handler(current_object, FUNCTION_ranking_display_scroll_in);
	do
	{
		game->spawn_count = 0xCu;
		{
			uint32_t result_object = address_of(object);
			spawn_object_with_pieces(FUNCTION_SPAWNED_BY_build_ranking_display, &ignored, &ignored_2, &free_count, &result_object, &block);
			object = pointer_if_any(result_object);
		}
		object->screen_x = 0xC;
		rank_label = rom_pointer(ranking_row_numbers_ADDRESS + ((address_of(current_player) & ~0xFFu) | (uint8_t)(address_of(current_player) * 2u)));
		object->sprite_frame = ranking_letter_sprites[rank_label->tens_code];
		object->sprite_palette = 0x8AD0u;
		object->ranking_row.row = rows_left;
		object_set_handler(object, FUNCTION_ranking_row_update);
		object = object_child(object);
		object->screen_x = 0x18;
		label_second_char = rank_label->units_code;
		object->sprite_frame = ranking_letter_sprites[label_second_char];
		object->sprite_palette = 0x8AD0u;
		remainder = (uint16_t)record->rings;
		remainder = remainder & 0x7FFFu;
		object = object_child(object);
		object->screen_x = 0xC0;
		thousands_digit = (int32_t)remainder / 0x3E8;
		thousands_digit = (thousands_digit & ~0xFFu) | (uint8_t)(thousands_digit + 0x20u);
		object->sprite_frame = ranking_letter_sprites[thousands_digit];
		object->sprite_palette = 0x8AC0u;
		if ((uint8_t)thousands_digit != 0x20u)
			remainder -= ((thousands_digit & ~0xFFu) | (uint8_t)(thousands_digit - 0x20u)) * 0x3E8u;
		object = object_child(object);
		object->screen_x = 0xCC;
		hundreds_digit = (int32_t)(uint16_t)remainder / 0x64;
		hundreds_digit = (hundreds_digit & ~0xFFu) | (uint8_t)(hundreds_digit + 0x20u);
		object->sprite_frame = ranking_letter_sprites[hundreds_digit];
		object->sprite_palette = 0x8AC0u;
		if ((uint8_t)hundreds_digit != 0x20u)
			remainder -= ((hundreds_digit & ~0xFFu) | (uint8_t)(hundreds_digit - 0x20u)) * 0x64u;
		object = object_child(object);
		object->screen_x = 0xD8;
		tens_digit = (int32_t)(uint16_t)remainder / 0xA;
		tens_digit = (tens_digit & ~0xFFu) | (uint8_t)(tens_digit + 0x20u);
		object->sprite_frame = ranking_letter_sprites[tens_digit];
		object->sprite_palette = 0x8AC0u;
		if ((uint8_t)tens_digit != 0x20u)
			remainder -= ((tens_digit & ~0xFFu) | (uint8_t)(tens_digit - 0x20u)) * 0xAu;
		object = object_child(object);
		object->screen_x = 0xE4;
		object->sprite_frame = ranking_letter_sprites[(remainder & ~0xFFu) | (uint8_t)(remainder + 0x20u)];
		object->sprite_palette = 0x8AC0u;
		character = record->character;
		character = character % 3u;
		object = object_child(object);
		object->sprite_flags |= 0x100u;
		object->screen_x = 0x68;
		object->sprite_palette = ranking_portrait_palettes[character];
		object->piece_value = character;
		object = object_child(object);
		object->screen_x = 0x96;
		object->sprite_frame = ranking_name_sprites[character];
		object->sprite_palette = 0x8B10u;
		stages = record->stages_reached;
		stages = stages % 9u;
		object = object_child(object);
		object->screen_x = 0x114;
		object->sprite_frame = ranking_stage_sprites[(uint8_t)(stages - 1u)];
		object->sprite_palette = 0x8AD0u;
		object = object_child(object);
		object->screen_x = 0x30;
		first_initial = record->first_initial;
		object->sprite_frame = ranking_letter_sprites[first_initial % 0x2Cu];
		object->sprite_palette = 0x8AD0u;
		object = object_child(object);
		object->screen_x = 0x3C;
		second_initial = record->second_initial;
		object->sprite_frame = ranking_letter_sprites[second_initial % 0x2Cu];
		object->sprite_palette = 0x8AD0u;
		object = object_child(object);
		object->screen_x = 0x48;
		third_initial = record->third_initial;
		object->sprite_frame = ranking_letter_sprites[third_initial % 0x2Cu];
		object->sprite_palette = 0x8AD0u;
		current_player = pointer_if_any((address_of(current_player) & ~0xFFu) | (uint8_t)(address_of(current_player) + 1u));
		rows_left--;
		record++;
	} while (rows_left != 0u);
	game->spawn_count = 5u;
	{
		uint32_t result_object_13 = address_of(object);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_build_ranking_display_2, &ignored, &ignored_2, &free_count, &result_object_13, &block);
		object = pointer_if_any(result_object_13);
	}
	game->ranking_title_layout++;
	game->ranking_title_layout &= 1u;
	object->screen_x = 0xA0;
	object->screen_y = 0x70;
	object->sprite_scale = 0x10u;
	object->sprite_frame = 0xA2B0u;
	object->sprite_palette = 0x8B20u;
	object_set_handler(object, FUNCTION_ranking_title_spin_in);
	object = object_child(object);
	object->sprite_frame = 0xA2A8u;
	object->sprite_palette = 0x8B20u;
	object = object_child(object);
	object->sprite_frame = 0xA340u;
	object->sprite_palette = 0x8B20u;
	object = object_child(object);
	object->sprite_frame = 0xA2D0u;
	object->sprite_palette = 0x8B20u;
	object = object_child(object);
	object->sprite_frame = 0xA360u;
	object->sprite_palette = 0x8B20u;
}

/* The TOP15 letters spin in: scale + 2 up to 0x200, direction + 8 a frame, speed_x/speed_y =
   direction_to_speed(0x2000) of it (their spread); at full scale with direction 0x300 they pause
   (ranking_title_pause, 0x1C frames). */
void ranking_title_spin_in(void)
{
	uint32_t direction = 0, speed = 0, speed_x = 0, speed_y = 0;

	if ((int16_t)current_object->sprite_scale < 0x200)
		current_object->sprite_scale += 2u;
	current_object->direction += 8u;
	current_object->direction &= 0x3FFu;
	direction = current_object->direction;
	speed = 0x2000u;
	direction_to_speed(speed, &direction, &speed_x, &speed_y);
	current_object->speed_x = speed_x;
	current_object->speed_y = speed_y;
	if ((int16_t)current_object->sprite_scale < 0x200 || current_object->direction != 0x300u)
	{
		draw_ranking_title();
		return;
	}
	current_object->ranking_title.pause_timer = 0x1C;
	object_set_handler(current_object, FUNCTION_ranking_title_pause);
	ranking_title_pause();
}

/* Holds the TOP15 title for pause_timer (0x1C) frames, then ranking_title_rise. */
void ranking_title_pause(void)
{
	uint16_t pause_timer = 0;

	pause_timer = current_object->ranking_title.pause_timer;
	current_object->ranking_title.pause_timer = pause_timer - 1u;
	if (pause_timer != 0u)
	{
		draw_ranking_title();
		return;
	}
	object_set_handler(current_object, FUNCTION_ranking_title_rise);
	ranking_title_rise();
}

/* Moves the TOP15 title up 1 pixel a frame to screen y 0x23, then leaves it to draw_ranking_title. */
void ranking_title_rise(void)
{
	current_object->screen_y--;
	if (current_object->screen_y > 0x23)
	{
		draw_ranking_title();
		return;
	}
	current_object->screen_y = 0x23;
	object_set_handler(current_object, FUNCTION_draw_ranking_title);
	draw_ranking_title();
}

/* Draws the five TOP15 letters at the first one's scale: the centre one, two at +-(speed_x, speed_y),
   and the outer two at +-2 speed_x with +-2 speed_y added along x (ranking_title_layout 0) or y (1). */
void draw_ranking_title(void)
{
	uint16_t depth = 0, layout_offset = 0;

	queue_sprite(0u);
	current_object = object_child(current_object);
	current_object->sprite_scale = object_cursor->sprite_scale;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	current_object->screen_x += object_cursor->speed_x_int;
	current_object->screen_y += object_cursor->speed_y_int;
	queue_sprite(depth);
	current_object = object_child(current_object);
	current_object->sprite_scale = object_cursor->sprite_scale;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	current_object->screen_x -= object_cursor->speed_x_int;
	current_object->screen_y -= object_cursor->speed_y_int;
	queue_sprite(depth);
	current_object = object_child(current_object);
	current_object->sprite_scale = object_cursor->sprite_scale;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	current_object->screen_x += object_cursor->speed_x_int * 2u;
	layout_offset = (uint16_t)(object_cursor->speed_y_int * 2u);
	if (game->ranking_title_layout == 0u)
		current_object->screen_x += layout_offset;
	else
		current_object->screen_y += layout_offset;
	queue_sprite(layout_offset);
	current_object = object_child(current_object);
	current_object->sprite_scale = object_cursor->sprite_scale;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	current_object->screen_x -= object_cursor->speed_x_int * 2u;
	layout_offset = (uint16_t)(object_cursor->speed_y_int * 2u);
	if (game->ranking_title_layout == 0u)
		current_object->screen_x -= layout_offset;
	else
		current_object->screen_y -= layout_offset;
	queue_sprite(layout_offset);
}

/* Brings the TOP15 screen down 1 pixel a frame (screen_y up to 0x24) while the background drifts; then
   the portraits animate (rows_animate) and ranking_display_hold. */
void ranking_display_scroll_in(void)
{
	current_object->screen_y++;
	if (current_object->screen_y < 0x24)
	{
		drift_ranking_background();
		return;
	}
	current_object->ranking_display.rows_animate = 1u;
	object_set_handler(current_object, FUNCTION_ranking_display_hold);
	ranking_display_hold();
}

/* Holds the TOP15 screen for 0x12C frames (hold_timer), the background drifting, then tells the rows to
   remove themselves (rows_remove) and ends with ranking_display_end. */
void ranking_display_hold(void)
{
	current_object->ranking_display.hold_timer++;
	if (current_object->ranking_display.hold_timer <= 0x12C)
	{
		drift_ranking_background();
		return;
	}
	current_object->ranking_display.rows_remove = 1u;
	current_object->ranking_display.rows_remove_pad = 0u;
	object_set_handler(current_object, FUNCTION_ranking_display_end);
	drift_ranking_background();
}

/* Drifts the TOP15 background: the direction (speed_z's low half) swings between 0x180 and 0x280 by 2 a
   frame, speed_x/speed_y gain direction_to_speed(0x100) of it and NBG0 scrolls to their whole parts.
   speed's low half swings 0-0x300 as well, but the step always uses 0x100. */
void drift_ranking_background(void)
{
	uint32_t direction = 0, speed = 0, speed_x = 0, speed_y = 0;
	uint16_t speed_fraction = 0;

	if ((uint16_t)current_object->speed_z_int != 0u)
	{
		current_object->speed_z_fraction -= 2u;
		if ((int16_t)current_object->speed_z_fraction < 0x180)
			current_object->speed_z_int = 0;
	}
	else
	{
		current_object->speed_z_fraction += 2u;
		if ((int16_t)current_object->speed_z_fraction > 0x280)
		{
			current_object->speed_z_int = 1;
			current_object->speed_z_fraction -= 2u;
			if ((int16_t)current_object->speed_z_fraction < 0x180)
				current_object->speed_z_int = 0;
		}
	}
	if ((uint16_t)current_object->speed_int != 0u)
	{
		speed_fraction = current_object->speed_fraction;
		current_object->speed_fraction = speed_fraction - 8u;
		if (speed_fraction < 8u)
			current_object->speed = 0;
		direction = current_object->speed_z_fraction;
		speed = 0x100u;
		direction_to_speed(speed, &direction, &speed_x, &speed_y);
		current_object->speed_x += speed_x;
		current_object->speed_y += speed_y;
		game->nbg0_scroll_x_int = current_object->speed_x_int;
		game->nbg0_scroll_y_int = current_object->speed_y_int;
		return;
	}
	current_object->speed_fraction += 8u;
	if ((int16_t)current_object->speed_fraction <= 0x300)
	{
		direction = current_object->speed_z_fraction;
		speed = 0x100u;
		direction_to_speed(speed, &direction, &speed_x, &speed_y);
		current_object->speed_x += speed_x;
		current_object->speed_y += speed_y;
		game->nbg0_scroll_x_int = current_object->speed_x_int;
		game->nbg0_scroll_y_int = current_object->speed_y_int;
		return;
	}
	current_object->speed_int = 1;
	speed_fraction = current_object->speed_fraction;
	current_object->speed_fraction = speed_fraction - 8u;
	if (speed_fraction < 8u)
		current_object->speed = 0;
	direction = current_object->speed_z_fraction;
	speed = 0x100u;
	direction_to_speed(speed, &direction, &speed_x, &speed_y);
	current_object->speed_x += speed_x;
	current_object->speed_y += speed_y;
	game->nbg0_scroll_x_int = current_object->speed_x_int;
	game->nbg0_scroll_y_int = current_object->speed_y_int;
}

/* Sets ranking_done and removes the TOP15 display object (delete_object_and_children). */
void ranking_display_end(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	game->ranking_done = 1u;
	delete_object_and_children(&ignored, &ignored_2, &ignored_3);
}

/* A TOP15 row: at the display's screen_y + row * 0x17, its 12 sprites on top (bucket 0); once
   rows_animate is set the portrait plays its ranking_portrait_frames (the second set of 0x14 for row 1),
   one every 2 frames; removed with its sprites when rows_remove is set. */
void ranking_row_update(void)
{
	uint8_t bucket = 0;
	uint32_t frame_index = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	const uint16_t *portrait_frames = NULL;
	uint16_t direction = 0;

	current_object = object_parent(current_object);
	object_cursor->ranking_row.animate = current_object->ranking_display.rows_animate;
	if (current_object->ranking_display.rows_remove != 0u)
	{
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		return;
	}
	object_cursor->screen_y = current_object->screen_y;
	current_object = object_cursor;
	current_object->screen_y += current_object->ranking_row.row * 0x17u;
	bucket = 0u;
	queue_sprite_in_bucket(bucket);
	current_object = object_child(current_object);
	current_object->screen_y = object_cursor->screen_y;
	bucket = 0u;
	queue_sprite_in_bucket(bucket);
	current_object = object_child(current_object);
	current_object->screen_y = object_cursor->screen_y;
	bucket = 0u;
	queue_sprite_in_bucket(bucket);
	current_object = object_child(current_object);
	current_object->screen_y = object_cursor->screen_y;
	bucket = 0u;
	queue_sprite_in_bucket(bucket);
	current_object = object_child(current_object);
	current_object->screen_y = object_cursor->screen_y;
	bucket = 0u;
	queue_sprite_in_bucket(bucket);
	current_object = object_child(current_object);
	current_object->screen_y = object_cursor->screen_y;
	bucket = 0u;
	queue_sprite_in_bucket(bucket);
	current_object = object_child(current_object);
	current_object->screen_y = object_cursor->screen_y;
	if (object_cursor->ranking_row.animate == 0u)
	{
		portrait_frames = rom_pointer(ranking_portrait_frames[current_object->piece_value]);
		frame_index = (uint8_t)current_object->piece_frame;
		if (object_cursor->ranking_row.row == 1u)
			frame_index += 0x14u;
		current_object->sprite_frame = portrait_frames[(int32_t)frame_index];
		if (object_cursor->ranking_row.animate != 0u && current_object->piece_frame < 0x13)
			current_object->piece_frame++;
	}
	else
	{
		direction = current_object->direction;
		current_object->direction = direction - 1u;
		if (direction == 0u)
		{
			current_object->direction = 1u;
			portrait_frames = rom_pointer(ranking_portrait_frames[current_object->piece_value]);
			frame_index = (uint8_t)current_object->piece_frame;
			if (object_cursor->ranking_row.row == 1u)
				frame_index += 0x14u;
			current_object->sprite_frame = portrait_frames[(int32_t)frame_index];
			if (object_cursor->ranking_row.animate != 0u && current_object->piece_frame < 0x13)
				current_object->piece_frame++;
		}
	}
	bucket = 0u;
	queue_sprite_in_bucket(bucket);
	current_object = object_child(current_object);
	current_object->screen_y = object_cursor->screen_y;
	bucket = 0u;
	queue_sprite_in_bucket(bucket);
	current_object = object_child(current_object);
	current_object->screen_y = object_cursor->screen_y;
	bucket = 0u;
	queue_sprite_in_bucket(bucket);
	current_object = object_child(current_object);
	current_object->screen_y = object_cursor->screen_y;
	bucket = 0u;
	queue_sprite_in_bucket(bucket);
	current_object = object_child(current_object);
	current_object->screen_y = object_cursor->screen_y;
	bucket = 0u;
	queue_sprite_in_bucket(bucket);
	current_object = object_child(current_object);
	current_object->screen_y = object_cursor->screen_y;
	bucket = 0u;
	queue_sprite_in_bucket(bucket);
}
