/**
 *    Name:        scenes/character_select.c
 *    Description: choosing a character: the PLAYER SELECT chooser at a new game and the chooser of a player joining
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

#define CHARACTERS      3
#define CHARACTER_POSES 4         /* of each in chooser_portrait_frames; the last one is "chosen" */
#define TAKEN_PALETTE   0x87A0    /* a portrait that cannot be chosen */
#define TURN_FRAMES     24        /* a turn of the chooser to the next character */

/* the character's bit in characters_taken */
static uint32_t character_bit(uint32_t character)
{
	return 1u << character_taken_bits[character];
}

/* Has a player already taken this character? */
static bool character_taken(uint32_t character)
{
	return (game->characters_taken & character_bit(character)) != 0;
}

/* a player's chooser x: the second half of chooser_x_by_player is for the cabinet of two players */
static uint16_t chooser_x_of(uint32_t player)
{
	return chooser_x_by_player[(game->cabinet_config & 1) == 0 ? player + 3 : player];
}

/* the player's trackball movement along x since the last frame */
static int16_t player_trackball_x(uint32_t player)
{
	return game->trackballs[player < 2 ? player : 2].x;
}

/* Unused: clears characters_taken, players_in_join_chooser (and free_character_count) and
   character_select_timer. */
void reset_character_select(void)
{
	game->characters_taken = 0;
	game->players_in_join_chooser = 0;
	game->character_select_timer = 0;
}

/* a side portrait of the chooser, smaller, beside the middle one at x */
static void show_side_portrait(struct object *portrait, uint32_t character, int x)
{
	portrait->sprite_flags |= 0x100;
	portrait->sprite_frame = chooser_portrait_frames[character * CHARACTER_POSES];
	portrait->sprite_palette = chooser_portrait_palettes[character];
	portrait->screen_x = x;
	portrait->screen_y = 136;
	portrait->character_portrait.character = character;
	portrait->sprite_scale = 0xC0;
}

/* The first chooser's screen: the background picture and the PLAYER SELECT heading with its countdown.
   Returns the countdown's object. */
static struct object *open_player_select(struct object **last)
{
	struct object *countdown = NULL, *heading = NULL;

	video_planes_set_hidden(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP);
	video_backdrop_table(0);
	show_ground_layer_picture();
	game->spawn_count = 10;
	countdown = spawn_object_with_pieces(last);
	countdown->screen_x = 280;
	countdown->screen_y = 31;
	countdown->sprite_palette = 0x8AD0;
	countdown->handler = character_select_countdown_update;
	heading = countdown->child;
	heading->screen_x = 144;
	heading->screen_y = 32;
	heading->sprite_frame = 0xB708;
	heading->sprite_palette = 0x8D90;
	heading->piece_value = 1;    /* its palette goes up */
	return countdown;
}

/* Opens a player's chooser at a new game (the first one also opens the screen),
   character_select_timer 600: the first free character from the player's number, the next two smaller at
   its sides, a name, the player label, a panel. right_count and left_count start at its screen x and
   y. */
void start_character_chooser(void)
{
	struct object *last = NULL;
	struct object *made = NULL;
	struct object *piece = NULL;    /* where a spawn fails, the next one goes on writing this */
	uint8_t player = 0, character = 0;
	uint16_t chooser_x = 0;

	count_free_characters();
	game->players_choosing_character++;
	if (game->character_select_timer <= 0)
		piece = open_player_select(&last);
	game->character_select_timer = 600;
	game->spawn_count = 8;
	made = spawn_object_with_pieces(&last);
	piece = object_or_held(made, piece);
	piece->character_chooser.player_block = current_player;
	player = object_cursor->player;
	piece->character_chooser.player_number = player;
	character = player;
	while (character_taken(character))
		character = (character + 1) % CHARACTERS;
	piece->sprite_frame = chooser_portrait_frames[character * CHARACTER_POSES];
	piece->sprite_palette = chooser_portrait_palettes[character];
	chooser_x = chooser_x_of(player);
	piece->screen_x = chooser_x;
	piece->screen_y = 160;
	piece->sprite_flags |= 0x100;
	piece->character_chooser.character = player;
	piece->character_chooser.turn_direction = 1;
	piece->handler = character_chooser_wait;
	piece->character_chooser.right_count = piece->screen_x;
	piece->character_chooser.left_count = piece->screen_y;
	character = (character + 1) % CHARACTERS;
	piece = piece->child;
	show_side_portrait(piece, character, chooser_x - 24);
	character = (character + 1) % CHARACTERS;
	piece = piece->child;
	show_side_portrait(piece, character, chooser_x + 24);
	piece = piece->child;
	piece->sprite_palette = 0x8DB0;
	piece->sprite_frame = character_name_sprites[player];
	piece->screen_x = chooser_x;
	piece->screen_y = 184;
	piece = piece->child;
	piece->sprite_frame = chooser_player_labels[player];
	piece->sprite_palette = 0x8DA0;
	piece->screen_x = chooser_x;
	piece->screen_y = 208;
	piece = piece->child;
	piece->sprite_flags = 8;
	piece->sprite_frame = 0xB740;
	piece->sprite_palette = 0x8DC0;
	piece->screen_x = chooser_x;
	piece->screen_y = 48;
}

/* The chooser's handler: confirms (character_chooser_confirm) on its player's button, with one free
   character left or with character_select_timer below 30. Trackball x adds 8 a frame to right_count or
   left_count; when one of the two reaches the next 256 it turns that way
   (character_chooser_turn), else character_chooser_idle. */
void CONSOLE_ORIGINAL(character_chooser_wait)(void)
{
	uint8_t left_turns = 0, right_turns = 0;
	int16_t movement = 0;
	uint8_t kind = 0;

	if (game->free_character_count == 1 || game->character_select_timer < 30)
	{
		character_chooser_confirm();
		return;
	}
	kind = current_object->character_chooser.player_number;
	if ((game->inputs_pressed & (1u << chooser_button_bits[kind])) != 0)
	{
		character_chooser_confirm();
		return;
	}
	movement = player_trackball_x(kind);
	if (movement == 0)
	{
		character_chooser_idle();
		return;
	}
	if (movement < 0)
	{
		current_object->character_chooser.right_count = 0;
		current_object->character_chooser.left_count += 8;
	}
	else
	{
		current_object->character_chooser.right_count += 8;
		current_object->character_chooser.left_count = 0;
	}
	right_turns = current_object->character_chooser.right_count >> 8;
	left_turns = current_object->character_chooser.left_count >> 8;
	current_object->character_chooser.left_count &= 0xFF;
	current_object->character_chooser.right_count &= 0xFF;
	if (right_turns == left_turns)
	{
		character_chooser_idle();
		return;
	}
	current_object->character_chooser.turn_direction = right_turns - left_turns;
	current_object->character_chooser.step_timer = 0;
	current_object->character_chooser.turn_timer = TURN_FRAMES;
	current_object->handler = character_chooser_turn;
	character_chooser_turn();
}

/* Takes the first free character from the one shown for its player (the parent's kind) and into
   characters_taken; free_character_count and players_choosing_character drop (none left choosing:
   character_select_timer 60). The portrait goes back in place in the chosen pose; a random voice of
   the character (chooser_voice_sounds) and the landing sound. */
void character_chooser_confirm(void)
{
	uint8_t character = 0;

	while (character_taken(current_object->character_chooser.character))
		current_object->character_chooser.character = (current_object->character_chooser.character + 1) % CHARACTERS;
	character = current_object->character_chooser.character;
	current_object->parent->kind = character;
	game->characters_taken |= character_bit(character);
	game->free_character_count--;
	game->players_choosing_character--;
	if ((int8_t)game->players_choosing_character < 1)
		game->character_select_timer = 60;
	current_object->sprite_scale = 0x100;
	current_object->screen_x = chooser_x_of(current_object->character_chooser.player_number);
	current_object->screen_y = 160;
	character = current_object->character_chooser.character;
	current_object->sprite_frame = chooser_portrait_frames[character * CHARACTER_POSES + CHARACTER_POSES - 1];
	current_object->sprite_palette = chooser_portrait_palettes[character];
	current_object->handler = character_chooser_chosen;
	play_sound(chooser_voice_sounds[current_object->character_chooser.character].sounds[next_random() & 3]);
	play_sound(SOUND_LANDING);
	character_chooser_chosen();
}

/* No turn this frame: a taken character turns the chooser on (character_chooser_turn); otherwise the
   portrait steps through chooser_idle_steps every 3 frames and is drawn with the side portraits (taken
   ones dimmed) and the labels. At most 2 deep with character_chooser_turn: idle calls it
   for a taken character, and turn then finds its timer full and does not call back. */
void character_chooser_idle(void)
{
	int i;

	if (character_taken(current_object->character_chooser.character))
	{
		current_object->character_chooser.step_timer = 0;
		current_object->character_chooser.turn_timer = TURN_FRAMES;
		current_object->handler = character_chooser_turn;
		character_chooser_turn();
		return;
	}
	if (current_object->character_chooser.step_timer-- == 0)
	{
		const uint8_t pose = chooser_idle_steps[current_object->character_chooser.idle_step];

		current_object->character_chooser.step_timer = 3;
		current_object->sprite_frame = chooser_portrait_frames[current_object->character_chooser.character * CHARACTER_POSES + pose];
		current_object->character_chooser.idle_step = (current_object->character_chooser.idle_step + 1) & 3;
	}
	queue_sprite();
	for (i = 0; i < 2; i++)
	{
		current_object = current_object->child;
		if (character_taken(current_object->character_portrait.character))
			current_object->sprite_palette = TAKEN_PALETTE;
		queue_sprite();
	}
	draw_character_chooser_labels();
}

/* Draws the chooser's three label parts after the portraits: the name, refreshed to
   character_name_sprites[character] when name_changed is set (then cleared), the player label and the
   panel. */
void draw_character_chooser_labels(void)
{
	current_object = current_object->child;
	if (object_cursor->character_chooser.name_changed != 0)
		current_object->sprite_frame = character_name_sprites[object_cursor->character_chooser.character];
	queue_sprite();
	current_object = current_object->child;
	queue_sprite();
	current_object = current_object->child;
	queue_sprite();
	object_cursor->character_chooser.name_changed = 0;
}

/* a side portrait, back at its place x with the character it shows now, dimmed when that one is taken */
static void reset_side_portrait(int turns_from_middle, int x)
{
	current_object = current_object->child;
	current_object->screen_x = x;
	current_object->screen_y = 136;
	current_object->sprite_scale = 0xC0;
	current_object->character_portrait.character = (object_cursor->character_chooser.character + turns_from_middle) % CHARACTERS;
	current_object->sprite_frame = chooser_portrait_frames[current_object->character_portrait.character * CHARACTER_POSES];
	current_object->sprite_palette = chooser_portrait_palettes[current_object->character_portrait.character];
	if (character_taken(current_object->character_portrait.character))
		current_object->sprite_palette = TAKEN_PALETTE;
}

/* The frame of a turn: the middle portrait slides and shrinks, the side ones slide and scale that way. */
static void slide_chooser_portraits(void)
{
	const int16_t slide = current_object->character_chooser.turn_direction;
	const int16_t shrink = slide * 2;

	current_object->screen_x += slide;
	current_object->screen_y--;
	if (shrink >= 0)
		current_object->sprite_scale -= shrink;
	else
		current_object->sprite_scale += shrink;
	queue_sprite();
	current_object = current_object->child;
	if (slide == 1)
	{
		current_object->screen_x += slide;
		current_object->screen_y += slide;
		current_object->sprite_scale += shrink;
	}
	else
		current_object->screen_x -= shrink;
	queue_sprite();
	current_object = current_object->child;
	if (slide == -1)
	{
		current_object->screen_x += slide;
		current_object->screen_y -= slide;
		current_object->sprite_scale -= shrink;
	}
	else
		current_object->screen_x -= shrink;
	queue_sprite();
}

/* A turn of 24 frames: the middle portrait slides by turn_direction and shrinks while the side ones
   slide and scale toward that side; then the next character that way shows (taken side ones dimmed),
   turning on again while it is taken. Confirms at once with one free character, and keeps
   character_select_timer at 29 or more meanwhile. Calls character_chooser_idle for a free character
   only, which does not call back. */
void character_chooser_turn(void)
{
	for (;;)
	{
		int8_t next_character = 0;
		uint8_t character = 0;

		if (game->free_character_count == 1)
		{
			character_chooser_confirm();
			return;
		}
		if (game->character_select_timer < 30)
			game->character_select_timer = 29;
		if (current_object->character_chooser.turn_timer-- != 0)
			break;
		current_object->screen_x = chooser_x_of(current_object->character_chooser.player_number);
		current_object->screen_y = 160;
		current_object->sprite_scale = 0x100;
		next_character = current_object->character_chooser.character + current_object->character_chooser.turn_direction;
		current_object->character_chooser.character = next_character;
		if (next_character < 0)
			current_object->character_chooser.character = CHARACTERS - 1;
		current_object->character_chooser.character %= CHARACTERS;
		reset_side_portrait(1, object_cursor->screen_x - 24);
		reset_side_portrait(2, object_cursor->screen_x + 24);
		current_object = object_cursor;
		character = current_object->character_chooser.character;
		current_object->sprite_frame = chooser_portrait_frames[character * CHARACTER_POSES];
		current_object->sprite_palette = chooser_portrait_palettes[character];
		if (!character_taken(character))
		{
			current_object->character_chooser.name_changed = 1;
			current_object->handler = character_chooser_wait;
			character_chooser_idle();
			return;
		}
		current_object->sprite_palette = TAKEN_PALETTE;
		current_object->character_chooser.step_timer = 0;
		current_object->character_chooser.turn_timer = TURN_FRAMES;
		current_object->handler = character_chooser_turn;
	}
	slide_chooser_portraits();
	draw_character_chooser_labels();
}

/* After the choice: until character_select_timer runs out (then removed with its parts) draws the chosen
   portrait, the chosen character's name, the player label and the panel; the side portraits are no
   longer drawn. */
void character_chooser_chosen(void)
{
	int i;

	if (game->character_select_timer <= 0)
	{
		delete_object_and_children();
		return;
	}
	queue_sprite();
	for (i = 0; i < 3; i++)
		current_object = current_object->child;
	current_object->sprite_frame = character_name_sprites[object_cursor->character_chooser.character];
	queue_sprite();
	current_object = current_object->child;
	queue_sprite();
	current_object = current_object->child;
	queue_sprite();
}

/* The PLAYER SELECT countdown: counts character_select_timer down, never below 0, its seconds shown as a
   digit (ranking_letter_sprites from 32) growing from a speck to 1.25 times its size; the heading's
   palette bounces through player_select_title_palettes. Removed with the heading once nobody is choosing
   and the timer is out. */
void character_select_countdown_update(void)
{
	int seconds = 0;

	if (game->players_choosing_character == 0 && game->character_select_timer <= 0)
	{
		delete_object_and_children();
		return;
	}
	if (game->character_select_timer-- == 0)
		game->character_select_timer = 1;
	seconds = game->character_select_timer / 60;
	if (current_object->character_select_countdown.shown_seconds != (uint8_t)seconds)
	{
		current_object->character_select_countdown.shown_seconds = seconds;
		current_object->sprite_frame = ranking_letter_sprites[seconds + 32];
		current_object->sprite_scale = 0x10;
	}
	if (current_object->sprite_scale < 0x140)
		current_object->sprite_scale += 8;
	queue_sprite();
	current_object = current_object->child;
	if (current_object->direction-- != 0)
	{
		queue_sprite();
		return;
	}
	current_object->direction = 2;
	current_object->sprite_palette = player_select_title_palettes[(uint8_t)current_object->piece_frame];
	current_object->piece_frame += current_object->piece_value;
	if (current_object->piece_frame > 12)
	{
		current_object->direction_low = 8;    /* stays 8 more frames at each end */
		current_object->piece_frame = 12;
		current_object->piece_value = 0xFF;    /* down */
	}
	if (current_object->piece_frame < 0)
	{
		current_object->direction_low = 8;
		current_object->piece_frame = 0;
		current_object->piece_value = 1;
	}
	queue_sprite();
}

/* A joining player's chooser (player_select_character), when a character is free: a small portrait of the
   first free character from the player object's kind, 540 frames to choose, a name under it; the player's
   bit set in players_in_join_chooser. */
void start_join_character_chooser(void)
{
	struct object *chooser = NULL, *name = NULL;
	uint8_t character = 0, player = 0;
	uint16_t chooser_x = 0;

	count_free_characters();
	if (game->free_character_count == 0)
		return;
	character = object_cursor->kind;
	player = object_cursor->player;
	chooser = &game->join_choosers[player].chooser;
	init_object(chooser);
	while (character_taken(character))
		character = (character + 1) % CHARACTERS;
	chooser->join_character_chooser.player_number = player;
	game->players_in_join_chooser |= 1u << player;
	chooser->join_character_chooser.player_block = current_player;
	chooser_x = chooser_x_of(player);
	chooser->screen_x = chooser_x;
	chooser->screen_y = 204;
	chooser->join_character_chooser.countdown = 540;
	chooser->sprite_flags |= 0x100;
	chooser->sprite_frame = join_chooser_portraits[character];
	chooser->sprite_palette = join_chooser_palettes[character];
	chooser->join_character_chooser.character = character;
	chooser->handler = join_character_chooser_update;
	/* the way the trackball last turned; it shares bytes with the player's link, so it is set after it */
	chooser->join_character_chooser.turn_direction = 1;
	chooser->child = &game->join_choosers[player].pieces;
	name = chooser->child;
	init_piece(name);
	name->screen_x = chooser_x;
	name->screen_y = 221;
	name->sprite_frame = character_name_sprites[character];
	name->sprite_palette = 0x8DB0;
	name->character_portrait.character = character;
}

/* The trackball's movement adds up to the right in right_count and to the left in left_count; a new 256
   of either turns the chooser one character that way. */
static void steer_join_chooser(int16_t movement)
{
	uint8_t right_turns = 0, left_turns = 0;
	int8_t turn = 0, next_character = 0;

	if (movement < 0)
	{
		current_object->join_character_chooser.right_count = 0;
		current_object->join_character_chooser.left_count += 8;
	}
	else
	{
		current_object->join_character_chooser.right_count += 8;
		current_object->join_character_chooser.left_count = 0;
	}
	right_turns = current_object->join_character_chooser.right_count >> 8;
	left_turns = current_object->join_character_chooser.left_count >> 8;
	current_object->join_character_chooser.left_count &= 0xFF;
	current_object->join_character_chooser.right_count &= 0xFF;
	if (right_turns == left_turns)
		return;
	turn = right_turns - left_turns;
	current_object->join_character_chooser.turn_direction = turn;
	current_object->join_character_chooser.portrait_changed = 1;
	next_character = current_object->join_character_chooser.character + turn;
	current_object->join_character_chooser.character = next_character;
	if (next_character >= 0)
		current_object->join_character_chooser.character %= CHARACTERS;
	else
		current_object->join_character_chooser.character = CHARACTERS - 1;
}

/* A joining player's chooser, while its bit in players_in_join_chooser is set: shows the countdown's
   seconds on both sides of the portrait; the trackball steps through the free characters (taken ones
   skipped), and the button, joining_closed or the end of the countdown takes the one shown
   (join_character_chooser_take_character). Drawn on top. */
void CONSOLE_ORIGINAL(join_character_chooser_update)(void)
{
	const struct object *chooser = NULL;
	const uint8_t *text = NULL;
	const uint8_t player = object_cursor->player;
	int16_t movement = 0;
	uint8_t character = 0, kind = 0;

	if ((game->players_in_join_chooser & (1u << player)) == 0)
		return;
	current_object = &game->join_choosers[player].chooser;
	if (current_object->join_character_chooser.countdown-- == 0)
	{
		join_character_chooser_take_character();
		return;
	}
	text = record_at(countdown_second_texts_data, current_object->join_character_chooser.countdown / 60 * 3);
	queue_string_at(current_object->screen_x - 37, current_object->screen_y - 19, 0x8AD0, 0x140, text);
	queue_string_at(current_object->screen_x + 9, current_object->screen_y - 19, 0x8AD0, 0x140, text);
	if (game->joining_closed != 0)
	{
		join_character_chooser_take_character();
		return;
	}
	kind = current_object->join_character_chooser.player_number;
	if ((game->inputs_pressed & (1u << chooser_button_bits[kind])) != 0)
	{
		join_character_chooser_take_character();
		return;
	}
	movement = player_trackball_x(kind);
	if (movement != 0)
		steer_join_chooser(movement);
	while (character_taken(current_object->join_character_chooser.character))
	{
		current_object->join_character_chooser.portrait_changed = 1;
		current_object->join_character_chooser.character += current_object->join_character_chooser.turn_direction;
		if ((int8_t)current_object->join_character_chooser.character < 0)
			current_object->join_character_chooser.character = CHARACTERS - 1;
		current_object->join_character_chooser.character %= CHARACTERS;
	}
	character = current_object->join_character_chooser.character;
	if (current_object->join_character_chooser.portrait_changed != 0)
	{
		current_object->sprite_frame = join_chooser_portraits[character];
		current_object->sprite_palette = join_chooser_palettes[character];
	}
	queue_sprite_on_top();
	current_object->join_character_chooser.portrait_changed = 0;
	chooser = current_object;
	stale_depth = DEPTH_BEHIND;
	current_object = current_object->child;
	if (current_object->character_portrait.character != chooser->join_character_chooser.character)
	{
		current_object->character_portrait.character = chooser->join_character_chooser.character;
		current_object->sprite_frame = character_name_sprites[current_object->character_portrait.character];
	}
	queue_sprite_on_top();
	current_object = object_cursor;
}

/* Ends a join chooser: the first free character from the one shown becomes the kind of the player object
   (object_cursor) and gets its characters_taken bit; the player's bit in players_in_join_chooser is
   cleared. */
void join_character_chooser_take_character(void)
{
	uint8_t character = 0;

	while (character_taken(current_object->join_character_chooser.character))
		current_object->join_character_chooser.character = (current_object->join_character_chooser.character + 1) % CHARACTERS;
	character = current_object->join_character_chooser.character;
	object_cursor->kind = character;
	game->characters_taken |= character_bit(character);
	game->players_in_join_chooser &= ~(1u << current_object->join_character_chooser.player_number);
	current_object = object_cursor;
}

/* free_character_count = how many of the three characters have their characters_taken bit
   (character_taken_bits) clear. */
void count_free_characters(void)
{
	uint8_t free_characters = 0;
	int character;

	for (character = 0; character < CHARACTERS; character++)
	{
		if (!character_taken(character))
			free_characters++;
	}
	game->free_character_count = free_characters;
}
