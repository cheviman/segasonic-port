/**
 *    Name:        scenes/ranking.c
 *    Description: the ranking: entering initials at game over, loading and resetting the table, the TOP15 display
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

#define RANKS        15        /* the TOP15 records, the lowest first */
#define ENTRY_PIECES 4         /* of a ranking entry: three letters and the end mark */
#define LETTERS      3         /* the initials of a record */

/* a ranking letter code: 'a'-'z' are 0-25; the last one is the blank */
/* ranking letter codes, and the places of the digits in ranking_letter_sprites */
enum ranking_letter
{
	LETTER_DIGIT_0 = 32,    /* of ranking_letter_sprites: the score's digits */
	LETTER_DIGIT_3 = 35,
	LETTER_BLANK = 43,
	LETTER_COUNT = 44
};

/* a piece of a player's ranking entry: the pieces are objects of the small size */
static struct object *entry_piece(uint8_t player, int number)
{
	return (struct object *)(void *)&game->ranking_entries[player].pieces[number];
}

/* Starts a player's ranking entry at game over: rings below every record give OUT OF RANK! for 120
   frames; else the player's ranking entry (three letters and an end mark) with rank, rings, character,
   stages_reached and 1200 frames of time. Sets the player's
   bit in ranking_entry_players. Returns the rank: 15 for out of rank, 0 for the best. */
void start_ranking_entry(void)
{
	const struct ranking_record *records = game->ranking_records;
	struct object *entry = NULL, *piece = NULL, *previous = NULL;
	uint8_t player = 0;
	uint16_t rank = RANKS;
	int16_t rings = 0;
	int i;

	current_player->game_over_done = 0;
	rings = current_player->rings;
	for (i = 0; i < RANKS && rings >= records[i].rings; i++)
		rank--;
	stale_depth = rank;
	player = object_cursor->player;
	game->ranking_entry_players |= 1u << player;
	entry = &game->ranking_entries[player].entry;
	if (rank == RANKS)
	{
		entry->screen_x = ranking_entry_x[(game->cabinet_config & 1) == 0 ? player + 3 : player];
		entry->ranking_entry.out_of_rank_timer = 120;
		entry->ranking_entry.player_block = current_player;
		entry->ranking_entry.out_of_rank = 1;
		return;
	}
	entry->child = entry_piece(player, 0);
	init_object(entry);
	for (i = 0; i < ENTRY_PIECES; i++)
	{
		piece = entry_piece(player, i);
		piece->child = entry_piece(player, i + 1);
		init_piece(piece);
	}
	piece->child = NULL;
	entry->ranking_entry.player_block = current_player;
	entry->ranking_entry.player_number = player;
	entry->screen_x = ranking_entry_x[(game->cabinet_config & 1) == 0 ? player + 3 : player];
	entry->screen_y = 208;
	entry->ranking_entry.button_bit = ranking_entry_buttons[player];
	entry->ranking_entry.time_left = 1200;
	entry->ranking_entry.rank = rank;
	entry->ranking_entry.character = current_object->kind;
	entry->ranking_entry.rings = current_player->rings;
	entry->ranking_entry.stages_reached = current_player->stages_reached;
	entry->ranking_entry.out_of_rank = 0;
	previous = entry;
	for (i = 0; i < LETTERS; i++)
	{
		piece = previous->child;
		piece->sprite_frame = 0xA238;
		piece->screen_x = previous->screen_x + 13;
		piece->screen_y = previous->screen_y;
		piece->sprite_palette = 0x8AD0;
		piece->letter_fraction = 0x80;
		previous = piece;
	}
	piece = previous->child;
	piece->screen_x = previous->screen_x + 13;
	piece->screen_y = previous->screen_y;
	piece->piece_frame = 0x22;
	piece->sprite_frame = 0xA230;
	piece->sprite_palette = 0x8AD0;
}

/* A player's ranking entry, while the player is in PLAYER_GAME_OVER: OUT OF RANK! blinks for out_of_rank_timer, then
   game_over_done; else the button goes to the next letter (the cursor, up to 3) or on the
   end mark saves (enter_ranking_initials_save_record); enter_ranking_initials_count_down does the rest. */
void enter_ranking_initials(void)
{
	struct object *entry = NULL;
	const uint8_t player = object_cursor->player;

	if ((game->ranking_entry_players & (1u << player)) == 0)
		return;
	current_object = &game->ranking_entries[player].entry;
	if (current_object->ranking_entry.out_of_rank != 0)
	{
		if (current_object->ranking_entry.out_of_rank_timer-- == 0)
		{
			current_object->ranking_entry.player_block->game_over_done = 1;
			game->ranking_entry_players &= ~(1u << object_cursor->player);
			return;
		}
		if ((current_object->ranking_entry.out_of_rank_timer & 3) != 0)
			queue_string_at(current_object->screen_x, 200, 0x8F70, 0x100, out_of_rank_text_data);
		return;
	}
	entry = current_object;
	if ((game->inputs_pressed & (1u << entry->ranking_entry.button_bit)) == 0)
	{
		enter_ranking_initials_count_down(entry);
		return;
	}
	if (entry->ranking_entry.cursor_place == 3)
	{
		enter_ranking_initials_save_record(entry);
		return;
	}
	entry->ranking_entry.cursor_place++;
	if ((int8_t)entry->ranking_entry.cursor_place > 3)
		entry->ranking_entry.cursor_place = 3;
	enter_ranking_initials_count_down(entry);
}

/* the letter code into the entry's initial 'slot' (0-2) */
static void set_ranking_initial(struct object *entry, uint8_t slot, uint8_t letter_code)
{
	if (slot == 0)
		entry->ranking_entry.first_initial = letter_code;
	else if (slot == 1)
		entry->ranking_entry.second_initial = letter_code;
	else if (slot == 2)
		entry->ranking_entry.third_initial = letter_code;
}

/* Trackball x moves the fine cursor; on a new place it goes to the middle of it. */
static void move_ranking_cursor(int16_t movement)
{
	const int16_t position = current_object->ranking_entry.cursor + movement;

	current_object->ranking_entry.cursor = position;
	if (position < 0)
		current_object->ranking_entry.cursor = 0;
	if (current_object->ranking_entry.last_cursor_place != current_object->ranking_entry.cursor_place)
	{
		current_object->ranking_entry.cursor_fraction = 0x80;
		current_object->ranking_entry.last_cursor = current_object->ranking_entry.cursor;
	}
}

/* Trackball y changes the letter of the current piece, the one at slot. */
static void change_ranking_letter(struct object *entry, uint8_t slot, int16_t movement)
{
	const int16_t position = current_object->projected_x + movement;

	current_object->projected_x = position;
	if (position < 0)
	{
		current_object->letter_code = LETTER_BLANK;
		current_object->hud_anim_repeats = 0;
	}
	if (current_object->letter_code > LETTER_BLANK)
		current_object->letter_code = 0;
	if ((uint8_t)current_object->piece_frame != (uint8_t)current_object->letter_code)
		current_object->letter_fraction = 0x80;
	current_object->projected_y_fraction = current_object->projected_x;
	set_ranking_initial(entry, slot, current_object->letter_code);
}

/* The three letters and the end mark after the third, the chosen one blinking. */
static void draw_ranking_entry_pieces(void)
{
	const struct object *last_letter = NULL;
	int i;

	current_object = &game->ranking_entries[object_cursor->player].entry;
	for (i = 0; i < LETTERS; i++)
	{
		current_object = current_object->child;
		if (current_object->piece_value == 0)
			queue_sprite_on_top();
		else
		{
			current_object->piece_value = 0;
			current_object->sprite_frame = ranking_letter_sprites[(uint8_t)current_object->letter_code];
			current_object->direction++;
			if ((current_object->direction & 3) != 0)
				queue_sprite_on_top();
		}
	}
	last_letter = current_object;
	current_object = current_object->child;
	if (current_object->piece_value != 0)
	{
		current_object->piece_value = 0;
		if (current_object->direction-- == 0)
		{
			current_object->direction = 3;
			current_object = object_cursor;
			return;
		}
	}
	current_object->screen_x = last_letter->screen_x + 24;
	current_object->screen_y = last_letter->screen_y;
	queue_sprite_on_top();
	current_object = object_cursor;
}

/* The ranking entry's frame: time_left counts down (at 0 the record is saved), with the seconds and the
   rank drawn above. Trackball x moves a fine cursor between the letters and the end mark, 256 to a
   place. Trackball y changes the chosen letter the same way, 256 to a letter. The chosen piece blinks. */
void enter_ranking_initials_count_down(struct object *entry)
{
	const struct trackball_motion *trackball = NULL;
	int16_t dx = 0, dy = 0;
	uint8_t slot = 0;
	int i;

	if (current_object->ranking_entry.time_left-- == 0)
	{
		enter_ranking_initials_save_record(entry);
		return;
	}
	queue_string_at(current_object->screen_x, current_object->screen_y - 32, 0x8AD0, 0x100,
	                record_at(countdown_second_texts_data, current_object->ranking_entry.time_left / 60 * 3));
	queue_string_at(current_object->screen_x + 32, current_object->screen_y - 32, 0x8AD0, 0x100,
	                record_at(ranking_rank_texts_data, current_object->ranking_entry.rank * 10));
	trackball = &game->trackballs[current_object->ranking_entry.player_number];
	dx = trackball->x;
	dy = trackball->y;
	/* a bug kept: the size of -32768 stays negative */
	if ((int16_t)(dy < 0 ? -dy : dy) < (int16_t)(dx < 0 ? -dx : dx))
		move_ranking_cursor(dx);
	slot = current_object->ranking_entry.cursor_place;
	if ((int8_t)(slot + 1) > 4)
	{
		slot = 3;
		current_object->ranking_entry.cursor_place = slot;
	}
	for (i = 0; i <= slot; i++)
		current_object = current_object->child;
	current_object->piece_value = 1;
	if (slot != 3 && dy != 0)
		change_ranking_letter(entry, slot, dy);
	draw_ranking_entry_pieces();
	stale_depth = DEPTH_BEHIND;
}

/* Ends the entry (game_over_done): if the rings beat the lowest record, the lower records move down one
   and the new one goes in (initials 'sex', 'xxx', 'x x' and 'xx ' become 'tak'), and the ranking
   is saved. Clears the player's bit in ranking_entry_players. */
void enter_ranking_initials_save_record(struct object *entry)
{
	struct ranking_record *records = game->ranking_records;
	int16_t rings = 0;
	uint32_t initials = 0;
	uint16_t above = 0;
	int place = 0;

	entry->ranking_entry.player_block->game_over_done = 1;
	rings = entry->ranking_entry.rings;
	if (rings < records[0].rings)
	{
		current_object = object_cursor;
		game->ranking_entry_players &= ~(1u << object_cursor->player);
		return;
	}
	for (above = RANKS - 1; above != 0; above--)
	{
		if (rings < records[place + 1].rings)
			break;
		records[place] = records[place + 1];
		place++;
	}
	initials = entry->ranking_entry.initials;
	if (initials == INITIALS_SEX || initials == INITIALS_XXX || initials == INITIALS_X_X || initials == INITIALS_XX_)
		entry->ranking_entry.initials = INITIALS_TAK;
	records[place].rings = entry->ranking_entry.rings;
	records[place].character = entry->ranking_entry.character;
	records[place].stages_reached = entry->ranking_entry.stages_reached;
	records[place].first_initial = entry->ranking_entry.first_initial;
	records[place].second_initial = entry->ranking_entry.second_initial;
	records[place].third_initial = entry->ranking_entry.third_initial;
	records[place].initials_pad = entry->ranking_entry.initials_pad;
	ranking_save();
	current_object = object_cursor;
	game->ranking_entry_players &= ~(1u << object_cursor->player);
}

/* Loads the ranking the platform saved, when its checksum holds; else reset_ranking. */
void load_ranking(void)
{
	struct saved_ranking record;

	platform_ranking_load(&record);
	if (platform_ranking_checksum() != platform_ranking_crc(&record))
		reset_ranking();
	else
		ranking_restore(&record);
}

/* Fills ranking with default_ranking's 15 records (their ASCII initials through
   ascii_to_ranking_letter), then has the platform save it with its checksum. */
void reset_ranking(void)
{
	const struct default_ranking_record *defaults = default_ranking_data;
	struct ranking_record *records = game->ranking_records;
	int i;

	for (i = 0; i < RANKS; i++)
	{
		records[i].rings = defaults[i].rings;
		records[i].character = (uint8_t)defaults[i].character_and_stages;
		records[i].stages_reached = defaults[i].character_and_stages >> 8;
		records[i].first_initial = ascii_to_ranking_letter(defaults[i].first_letter);
		records[i].second_initial = ascii_to_ranking_letter(defaults[i].second_letter);
		records[i].third_initial = ascii_to_ranking_letter(defaults[i].third_letter);
		records[i].initials_pad = defaults[i].letters_pad;
	}
	ranking_save();
}

/* Turns an initial of default_ranking into a ranking letter code: 'a'-'z', ' ' and '3'; a bug kept: any other
   character hangs in an endless loop. */
uint8_t ascii_to_ranking_letter(uint8_t letter)
{
	if ((int8_t)letter >= 'a')
		return letter - 'a';
	if (letter == ' ')
		return LETTER_BLANK;
	while (letter != '3')
	{
	}
	return LETTER_DIGIT_3;
}

/* Starts the TOP15 screen: the display object at 160,-420 over the picture of the ground layer. */
void start_ranking_display(void)
{
	struct object *display = allocate_object_or_start_list();

	display->parent = object_cursor;
	display->child = NULL;
	init_object(display);
	show_ground_layer_picture();
	display->screen_x = 160;
	display->screen_y = -420;
	display->handler = build_ranking_display;
}

/* one sprite of a TOP15 row */
static void set_row_sprite(struct object *sprite, int column, uint16_t frame, uint16_t palette)
{
	sprite->screen_x = column;
	sprite->sprite_frame = frame;
	sprite->sprite_palette = palette;
}

/* Builds the TOP15 screen once: for each of the 15 records (lowest first, rows 15 up to 1) a row of 12
   sprites (rank, initials, portrait, name, four score digits, stage) run by ranking_row_update; the five
   title letters (ranking_title_spin_in), ranking_title_layout toggled; then ranking_display_scroll_in. */
void build_ranking_display(void)
{
	struct object *last = NULL;
	struct object *made = NULL;
	static const uint16_t title_frames[4] = { 0xA2A8, 0xA340, 0xA2D0, 0xA360 };
	const struct ranking_record *records = game->ranking_records;
	const struct ranking_row_number *numbers = ranking_row_numbers_data;
	struct object *sprite = NULL;    /* where a spawn fails, the rows go on writing the last sprite */
	int row, i;

	current_object->speed_z = 0x180;
	current_object->handler = ranking_display_scroll_in;
	for (row = 0; row < RANKS; row++)
	{
		const struct ranking_record *record = &records[row];
		uint16_t score = 0;
		uint8_t character = 0;

		game->spawn_count = 12;    /* the row's sprites */
		made = spawn_object_with_pieces(&last);
		sprite = object_or_held(made, sprite);
		set_row_sprite(sprite, 12, ranking_letter_sprites[numbers[row].tens_code], 0x8AD0);
		sprite->ranking_row.row = RANKS - row;
		sprite->handler = ranking_row_update;
		sprite = sprite->child;
		set_row_sprite(sprite, 24, ranking_letter_sprites[numbers[row].units_code], 0x8AD0);
		score = record->rings & 0x7FFF;
		sprite = sprite->child;
		set_row_sprite(sprite, 192, ranking_letter_sprites[score / 1000 + LETTER_DIGIT_0], 0x8AC0);
		sprite = sprite->child;
		set_row_sprite(sprite, 204, ranking_letter_sprites[score % 1000 / 100 + LETTER_DIGIT_0], 0x8AC0);
		sprite = sprite->child;
		set_row_sprite(sprite, 216, ranking_letter_sprites[score % 100 / 10 + LETTER_DIGIT_0], 0x8AC0);
		sprite = sprite->child;
		set_row_sprite(sprite, 228, ranking_letter_sprites[score % 10 + LETTER_DIGIT_0], 0x8AC0);
		character = record->character % 3;
		sprite = sprite->child;
		sprite->sprite_flags |= 0x100;
		sprite->screen_x = 104;
		sprite->sprite_palette = ranking_portrait_palettes[character];
		sprite->character_portrait.character = character;
		sprite = sprite->child;
		set_row_sprite(sprite, 150, ranking_name_sprites[character], 0x8B10);
		sprite = sprite->child;
		set_row_sprite(sprite, 276, ranking_stage_sprites[(uint8_t)(record->stages_reached % 9 - 1)], 0x8AD0);
		sprite = sprite->child;
		set_row_sprite(sprite, 48, ranking_letter_sprites[record->first_initial % LETTER_COUNT], 0x8AD0);
		sprite = sprite->child;
		set_row_sprite(sprite, 60, ranking_letter_sprites[record->second_initial % LETTER_COUNT], 0x8AD0);
		sprite = sprite->child;
		set_row_sprite(sprite, 72, ranking_letter_sprites[record->third_initial % LETTER_COUNT], 0x8AD0);
	}
	game->spawn_count = 5;    /* the title's letters */
	made = spawn_object_with_pieces(&last);
	sprite = object_or_held(made, sprite);
	game->ranking_title_layout = (game->ranking_title_layout + 1) & 1;
	sprite->screen_x = 160;
	sprite->screen_y = 112;
	sprite->sprite_scale = 0x10;
	sprite->sprite_frame = 0xA2B0;
	sprite->sprite_palette = 0x8B20;
	sprite->handler = ranking_title_spin_in;
	for (i = 0; i < 4; i++)
	{
		sprite = sprite->child;
		sprite->sprite_frame = title_frames[i];
		sprite->sprite_palette = 0x8B20;
	}
}

/* The TOP15 letters spin in: scale + 2 up to 0x200, direction + 8 a frame, speed_x/speed_y =
   direction_to_speed(0x2000) of it (their spread); at full scale with direction 768 they pause
   (ranking_title_pause, 28 frames). */
void ranking_title_spin_in(void)
{
	if (current_object->sprite_scale < 0x200)
		current_object->sprite_scale += 2;
	current_object->direction = (current_object->direction + 8) & 0x3FF;
	direction_to_speed(0x2000, current_object->direction, &current_object->speed_x, &current_object->speed_y);
	if (current_object->sprite_scale < 0x200 || current_object->direction != 768)
	{
		draw_ranking_title();
		return;
	}
	current_object->ranking_title.pause_timer = 28;
	current_object->handler = ranking_title_pause;
	ranking_title_pause();
}

/* Holds the TOP15 title for pause_timer (28) frames, then ranking_title_rise. */
void ranking_title_pause(void)
{
	if (current_object->ranking_title.pause_timer-- != 0)
	{
		draw_ranking_title();
		return;
	}
	current_object->handler = ranking_title_rise;
	ranking_title_rise();
}

/* Moves the TOP15 title up 1 pixel a frame to screen y 35, then leaves it to draw_ranking_title. */
void ranking_title_rise(void)
{
	current_object->screen_y--;
	if (current_object->screen_y > 35)
	{
		draw_ranking_title();
		return;
	}
	current_object->screen_y = 35;
	current_object->handler = draw_ranking_title;
	draw_ranking_title();
}

/* the next title letter, at the first one's place and scale */
static void next_title_letter(void)
{
	current_object = current_object->child;
	current_object->sprite_scale = object_cursor->sprite_scale;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
}

/* Draws the five TOP15 letters at the first one's scale: the centre one, two at +-(speed_x, speed_y),
   and the outer two at +-2 speed_x with +-2 speed_y added along x (ranking_title_layout 0) or y (1). */
void draw_ranking_title(void)
{
	queue_sprite();
	next_title_letter();
	current_object->screen_x += object_cursor->speed_x_int;
	current_object->screen_y += object_cursor->speed_y_int;
	queue_sprite();
	next_title_letter();
	current_object->screen_x -= object_cursor->speed_x_int;
	current_object->screen_y -= object_cursor->speed_y_int;
	queue_sprite();
	next_title_letter();
	current_object->screen_x += object_cursor->speed_x_int * 2;
	if (game->ranking_title_layout == 0)
		current_object->screen_x += object_cursor->speed_y_int * 2;
	else
		current_object->screen_y += object_cursor->speed_y_int * 2;
	queue_sprite();
	next_title_letter();
	current_object->screen_x -= object_cursor->speed_x_int * 2;
	if (game->ranking_title_layout == 0)
		current_object->screen_x -= object_cursor->speed_y_int * 2;
	else
		current_object->screen_y -= object_cursor->speed_y_int * 2;
	queue_sprite();
}

/* Brings the TOP15 screen down 1 pixel a frame (screen_y up to 36) while the background drifts; then
   the portraits animate (rows_animate) and ranking_display_hold. */
void ranking_display_scroll_in(void)
{
	current_object->screen_y++;
	if (current_object->screen_y < 36)
	{
		drift_ranking_background();
		return;
	}
	current_object->ranking_display.rows_animate = 1;
	current_object->handler = ranking_display_hold;
	ranking_display_hold();
}

/* Holds the TOP15 screen for 300 frames (hold_timer), the background drifting, then tells the rows to
   remove themselves (rows_remove) and ends with ranking_display_end. */
void ranking_display_hold(void)
{
	current_object->ranking_display.hold_timer++;
	if (current_object->ranking_display.hold_timer <= 300)
	{
		drift_ranking_background();
		return;
	}
	current_object->ranking_display.rows_remove = 1;
	current_object->ranking_display.rows_remove_pad = 0;
	current_object->handler = ranking_display_end;
	drift_ranking_background();
}

/* a step of the drift in the current direction, and the ground layer to where it is */
static void step_ranking_background(void)
{
	int32_t gain_x = 0, gain_y = 0;

	direction_to_speed(0x100, current_object->speed_z_fraction, &gain_x, &gain_y);
	current_object->speed_x += gain_x;
	current_object->speed_y += gain_y;
	game->ground_layer_scroll_x_int = current_object->speed_x_int;
	game->ground_layer_scroll_y_int = current_object->speed_y_int;
}

/* Drifts the TOP15 background: the direction swings between 384 and 640 by 2 a
   frame, speed_x/speed_y gain direction_to_speed(0x100) of it and the ground layer scrolls to their whole parts.
   A second number swings 0-768 as well, but the step always uses 0x100. */
void drift_ranking_background(void)
{
	if (current_object->speed_z_int != 0)
	{
		current_object->speed_z_fraction -= 2;
		if (current_object->speed_z_fraction < 384)
			current_object->speed_z_int = 0;
	}
	else
	{
		current_object->speed_z_fraction += 2;
		if (current_object->speed_z_fraction > 640)
		{
			current_object->speed_z_int = 1;
			current_object->speed_z_fraction -= 2;
		}
	}
	if (current_object->speed_int == 0)
	{
		current_object->speed_fraction += 8;
		if (current_object->speed_fraction > 768)
			current_object->speed_int = 1;
	}
	if (current_object->speed_int != 0)
	{
		const uint16_t speed_fraction = current_object->speed_fraction;

		current_object->speed_fraction = speed_fraction - 8;
		if (speed_fraction < 8)
			current_object->speed = 0;
	}
	step_ranking_background();
}

/* Sets ranking_done and removes the TOP15 display object (delete_object_and_children). */
void ranking_display_end(void)
{
	game->ranking_done = 1;
	delete_object_and_children();
}

/* the row's next sprite, at the row's screen y, on top */
static void queue_next_row_sprite(void)
{
	current_object = current_object->child;
	current_object->screen_y = object_cursor->screen_y;
	queue_sprite_in_bucket(0);
}

/* the portrait's frame at its step (the top row's second set) */
static void set_portrait_frame(void)
{
	const uint16_t *frames = ranking_portrait_frame_list(current_object->character_portrait.character);
	int step = (uint8_t)current_object->piece_frame;

	if (object_cursor->ranking_row.row == 1)
		step += 20;
	current_object->sprite_frame = frames[step];
}

/* A TOP15 row: at the display's screen_y + row * 23, its 12 sprites on top (bucket 0); once
   rows_animate is set the portrait plays its ranking_portrait_frames (the second set of 20 for row 1),
   one every 2 frames; removed with its sprites when rows_remove is set. */
void ranking_row_update(void)
{
	int i;

	current_object = current_object->parent;
	object_cursor->ranking_row.animate = current_object->ranking_display.rows_animate;
	if (current_object->ranking_display.rows_remove != 0)
	{
		delete_object_and_children();
		return;
	}
	object_cursor->screen_y = current_object->screen_y;
	current_object = object_cursor;
	current_object->screen_y += current_object->ranking_row.row * 23;
	queue_sprite_in_bucket(0);
	for (i = 0; i < 5; i++)
		queue_next_row_sprite();
	current_object = current_object->child;
	current_object->screen_y = object_cursor->screen_y;
	if (object_cursor->ranking_row.animate == 0)
		set_portrait_frame();
	else if (current_object->direction-- == 0)
	{
		current_object->direction = 1;
		set_portrait_frame();
		if (current_object->piece_frame < 19)
			current_object->piece_frame++;
	}
	queue_sprite_in_bucket(0);
	for (i = 0; i < 5; i++)
		queue_next_row_sprite();
}
