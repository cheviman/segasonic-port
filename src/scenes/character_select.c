/**
 *    Name:        scenes/character_select.c
 *    Description: choosing a character: the PLAYER SELECT chooser at a new game and the chooser of a player joining
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Unused: clears characters_taken, players_in_join_chooser, free_character_count and
   character_select_timer (the original's overlapping stores clear the timer twice). */
void reset_character_select(void)
{
	game->characters_taken = 0u;
	game->players_in_join_chooser = 0u;
	game->character_select_timer = 0;
}

/* Opens a player's chooser in game mode 0x1B (the first one also shows the background picture and the
   PLAYER SELECT heading with its countdown), character_select_timer 0x258: the first free character from
   the player's number, the next two smaller at its sides, a name, the player label, a panel. right_count
   and left_count start at its screen x and y. */
void start_character_chooser(uint32_t block)
{
	uint16_t chooser_x = 0;
	uint32_t character = 0, frame_index = 0, free_count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, object = 0, player = 0, x_index = 0;
	struct object *object_2 = NULL;

	count_free_characters(&ignored, &free_count, &object);
	game->players_choosing_character++;
	if (game->character_select_timer <= 0)
	{
		video_planes_set_hidden(VIDEO_PLANE_0 | VIDEO_PLANE_1 | VIDEO_PLANE_2 | VIDEO_PLANE_3 | VIDEO_PLANE_BITMAP);
		video_backdrop_table(0u);
		show_nbg0_picture(&free_count, &ignored_2, &ignored_3, &block);
		game->spawn_count = 2u;
		game->spawn_count = 0xAu;
		{
			uint32_t result_object_2 = address_of(object_2);
			spawn_object_with_pieces(FUNCTION_SPAWNED_BY_start_character_chooser, &ignored, &ignored_4, &free_count, &result_object_2, &block);
			object_2 = pointer_if_any(result_object_2);
		}
		object_2->screen_x = 0x118;
		object_2->screen_y = 0x1F;
		object_2->sprite_palette = 0x8AD0u;
		object_set_handler(object_2, FUNCTION_character_select_countdown_update);
		object = LINKED(address_of(object_2), object_2->child);
		OBJECT(object)->screen_x = 0x90;
		OBJECT(object)->screen_y = 0x20;
		OBJECT(object)->sprite_frame = 0xB708u;
		OBJECT(object)->sprite_palette = 0x8D90u;
		OBJECT(object)->piece_value = 1u;
	}
	game->character_select_timer = 0x258;
	game->spawn_count = 8u;
	{
		uint32_t result_object_3 = address_of(object_2);
		spawn_object_with_pieces(FUNCTION_SPAWNED_BY_start_character_chooser_2, &ignored, &ignored_4, &free_count, &result_object_3, &block);
		object_2 = pointer_if_any(result_object_3);
	}
	object_2->character_chooser.player_block = address_of(current_player);
	player = object_cursor->player;
	object_2->kind = player;
	character = player;
	frame_index = character * 4u;
	while ((game->characters_taken & shl32(1u, (int)(character_taken_bits[(int32_t)character]))) != 0u)
	{
		character = (uint8_t)(character + 1u);
		frame_index = character * 4u;
		if ((int8_t)character <= 2)
			continue;
		character = 0u;
		frame_index &= ~0xFFu;
	}
	object_2->sprite_frame = chooser_portrait_frames[frame_index];
	object_2->sprite_palette = chooser_portrait_palettes[character];
	x_index = player;
	if ((game->cabinet_config & 1u) == 0u)
		x_index += 3u;
	chooser_x = chooser_x_by_player[x_index];
	object_2->screen_x = chooser_x;
	object_2->screen_y = 0xA0;
	object_2->sprite_flags |= 0x100u;
	object_2->character_chooser.character = player;
	object_2->character_chooser.turn_direction = 1;
	object_set_handler(object_2, FUNCTION_character_chooser_wait);
	object_2->character_chooser.right_count = object_2->screen_x;
	object_2->character_chooser.left_count = object_2->screen_y;
	frame_index = (frame_index & ~0xFFu) | (uint8_t)(frame_index + 4u);
	if ((int8_t)frame_index > 8)
		frame_index &= ~0xFFu;
	character = (uint8_t)(character + 1u);
	character = character % 3u;
	object_2 = object_child(object_2);
	object_2->sprite_flags |= 0x100u;
	object_2->sprite_frame = chooser_portrait_frames[frame_index];
	object_2->sprite_palette = chooser_portrait_palettes[character];
	object_2->screen_x = chooser_x;
	object_2->screen_x -= 0x18u;
	object_2->screen_y = 0x88;
	object_2->piece_value = character;
	object_2->sprite_scale = 0xC0u;
	frame_index = (frame_index & ~0xFFu) | (uint8_t)(frame_index + 4u);
	if ((int8_t)frame_index > 8)
		frame_index &= ~0xFFu;
	character = (uint8_t)(character + 1u);
	character = character % 3u;
	object_2 = object_child(object_2);
	object_2->sprite_flags |= 0x100u;
	object_2->sprite_frame = chooser_portrait_frames[frame_index];
	object_2->sprite_palette = chooser_portrait_palettes[character];
	object_2->screen_x = chooser_x;
	object_2->screen_x += 0x18u;
	object_2->screen_y = 0x88;
	object_2->piece_value = character;
	object_2->sprite_scale = 0xC0u;
	object_2 = object_child(object_2);
	object_2->sprite_palette = 0x8DB0u;
	object_2->sprite_frame = character_name_sprites[player];
	object_2->screen_x = chooser_x;
	object_2->screen_y = 0xB8;
	object_2 = object_child(object_2);
	object_2->sprite_frame = chooser_player_labels[player];
	object_2->sprite_palette = 0x8DA0u;
	object_2->screen_x = chooser_x;
	object_2->screen_y = 0xD0;
	object_2 = object_child(object_2);
	object_2->sprite_flags = 8u;
	object_2->sprite_frame = 0xB740u;
	object_2->sprite_palette = 0x8DC0u;
	object_2->screen_x = chooser_x;
	object_2->screen_y = 0x30;
}

/* The chooser's handler: confirms (character_chooser_confirm) on its player's button, with one free
   character left or with character_select_timer below 0x1E. Trackball x adds 8 a frame to right_count or
   left_count; when their high bytes (taken and cleared each frame) differ it turns that way
   (character_chooser_turn), else character_chooser_idle. */
void character_chooser_wait(void)
{
	uint8_t left_turns = 0, right_turns = 0, turn = 0;
	uint16_t trackball_x = 0;
	uint32_t kind = 0;
	uint8_t right_steps = 0;

	if (game->free_character_count == 1u || game->character_select_timer < 0x1E)
	{
		character_chooser_confirm();
		return;
	}
	kind = current_object->kind;
	if ((game->inputs_pressed & shl32(1u, (int)(chooser_button_bits[kind]))) != 0u)
	{
		character_chooser_confirm();
		return;
	}
	trackball_x = RAM16(GAME_VARIABLES + chooser_trackball_offsets[kind]);
	if (trackball_x == 0u)
	{
		character_chooser_idle();
		return;
	}
	if ((int16_t)trackball_x < 0)
	{
		current_object->character_chooser.right_count = 0u;
		current_object->character_chooser.left_count += 8u;
	}
	else
	{
		current_object->character_chooser.right_count += 8u;
		current_object->character_chooser.left_count = 0u;
	}
	right_turns = (uint8_t)(current_object->character_chooser.right_count >> 8u);
	left_turns = (uint8_t)(current_object->character_chooser.left_count >> 8u);
	current_object->character_chooser.left_count &= 0xFFu;
	current_object->character_chooser.right_count &= 0xFFu;
	right_steps = right_turns;
	turn = (uint8_t)(right_steps - left_turns);
	if (right_steps == left_turns)
	{
		character_chooser_idle();
		return;
	}
	current_object->character_chooser.turn_direction = turn;
	current_object->character_chooser.step_timer = 0;
	current_object->character_chooser.turn_timer = 0x18u;
	object_set_handler(current_object, FUNCTION_character_chooser_turn);
	character_chooser_turn();
}

/* Takes the first free character from the one shown into the kind of its player object (the parent) and
   characters_taken; free_character_count and players_choosing_character drop (none left choosing:
   character_select_timer 0x3C). The portrait goes back in place in the chosen pose; a random voice of
   the character (chooser_voice_sounds), sound 0x20. */
void character_chooser_confirm(void)
{
	uint8_t sound_id = 0;
	uint32_t random_value = 0, character = 0, chosen_character = 0, frame_index = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, x_index = 0;

	while ((game->characters_taken & shl32(1u, (int)(character_taken_bits[current_object->character_chooser.character]))) != 0u)
	{
		current_object->character_chooser.character++;
		current_object->character_chooser.character = current_object->character_chooser.character % 3u;
	}
	character = current_object->character_chooser.character;
	object_parent(current_object)->kind = character;
	game->characters_taken |= shl32(1u, (int)(character_taken_bits[(int32_t)character]));
	game->free_character_count--;
	game->players_choosing_character--;
	if ((int8_t)game->players_choosing_character < 1)
		game->character_select_timer = 0x3C;
	current_object->sprite_scale = 0x100u;
	x_index = current_object->kind;
	if ((game->cabinet_config & 1u) == 0u)
		x_index += 3u;
	current_object->screen_x = chooser_x_by_player[x_index];
	current_object->screen_y = 0xA0;
	frame_index = current_object->character_chooser.character;
	chosen_character = frame_index;
	frame_index = (uint8_t)(frame_index * 4u);
	current_object->sprite_frame = chooser_portrait_frames[(uint8_t)(frame_index + 3u)];
	current_object->sprite_palette = chooser_portrait_palettes[chosen_character];
	object_set_handler(current_object, FUNCTION_character_chooser_chosen);
	next_random(&random_value, &ignored, &ignored_2);
	sound_id = chooser_voice_sounds[current_object->character_chooser.character].sounds[random_value & 3u];
	play_sound(sound_id, &ignored_3, &ignored_4);
	sound_id = 0x20u;
	play_sound(sound_id, &ignored_3, &ignored_4);
	character_chooser_chosen();
}

/* No turn this frame: a taken character turns the chooser on (character_chooser_turn); otherwise the
   portrait steps through chooser_idle_steps every 3 frames and is drawn with the side portraits (taken
   ones dimmed, palette 0x87A0) and the labels. */
void character_chooser_idle(void)
{
	uint32_t idle_frame = 0, ignored = 0, piece_value = 0;
	uint16_t step_timer = 0;

	if ((game->characters_taken & shl32(1u, (int)(character_taken_bits[current_object->character_chooser.character]))) != 0u)
	{
		current_object->character_chooser.step_timer = 0;
		current_object->character_chooser.turn_timer = 0x18u;
		object_set_handler(current_object, FUNCTION_character_chooser_turn);
		character_chooser_turn();
		return;
	}
	step_timer = current_object->character_chooser.step_timer;
	current_object->character_chooser.step_timer = step_timer - 1u;
	if (step_timer == 0u)
	{
		current_object->character_chooser.step_timer = 3;
		idle_frame = chooser_idle_steps[current_object->character_chooser.idle_step];
		current_object->sprite_frame = chooser_portrait_frames[(uint8_t)(idle_frame + current_object->character_chooser.character * 4u)];
		current_object->character_chooser.idle_step++;
		current_object->character_chooser.idle_step &= 3u;
	}
	queue_sprite(0u);
	r14 = 2u;
	do
	{
		current_object = object_child(current_object);
		piece_value = current_object->piece_value;
		if ((game->characters_taken & shl32(1u, (int)(character_taken_bits[(int32_t)piece_value]))) != 0u)
		{
			current_object->sprite_palette = chooser_portrait_palettes[piece_value];
			current_object->sprite_palette = 0x87A0u;
		}
		queue_sprite(ignored);
		r14--;
	} while (r14 != 0u);
	draw_character_chooser_labels();
}

/* Draws the chooser's three label parts after the portraits: the name, refreshed to
   character_name_sprites[character] when name_changed is set (then cleared), the player label and the
   panel. */
void draw_character_chooser_labels(void)
{
	uint32_t ignored = 0;

	current_object = object_child(current_object);
	if (object_cursor->draw_character_chooser_labels.name_changed != 0u)
		current_object->sprite_frame = character_name_sprites[object_cursor->draw_character_chooser_labels.character];
	queue_sprite(0u);
	current_object = object_child(current_object);
	queue_sprite(ignored);
	current_object = object_child(current_object);
	queue_sprite(ignored);
	object_cursor->draw_character_chooser_labels.name_changed = 0u;
}

/* A turn of 0x18 frames: the middle portrait slides by turn_direction and shrinks while the side ones
   slide and scale toward that side; then the next character that way shows (taken side ones dimmed),
   turning on again while it is taken. Confirms at once with one free character, and keeps
   character_select_timer at 0x1D or more meanwhile. */
void character_chooser_turn(void)
{
	uint16_t turn_direction = 0, turn_step = 0;
	uint32_t character = 0, ignored = 0, piece_value = 0, x_index = 0;
	uint8_t next_character = 0;
	uint16_t turn_timer = 0, scale_step = 0;

	for (;;)
	{
		if (game->free_character_count == 1u)
		{
			character_chooser_confirm();
			return;
		}
		if (game->character_select_timer < 0x1E)
			game->character_select_timer = 0x1D;
		turn_timer = current_object->character_chooser.turn_timer;
		current_object->character_chooser.turn_timer = turn_timer - 1u;
		if (turn_timer != 0u)
			break;
		x_index = current_object->kind;
		if ((game->cabinet_config & 1u) == 0u)
			x_index += 3u;
		current_object->screen_x = chooser_x_by_player[x_index];
		current_object->screen_y = 0xA0;
		current_object->sprite_scale = 0x100u;
		next_character = current_object->character_chooser.character + current_object->character_chooser.turn_direction;
		current_object->character_chooser.character = next_character;
		if ((int8_t)next_character < 0)
			current_object->character_chooser.character = 2u;
		current_object->character_chooser.character = current_object->character_chooser.character % 3u;
		current_object = object_child(current_object);
		current_object->screen_x = object_cursor->screen_x;
		current_object->screen_x -= 0x18u;
		current_object->screen_y = 0x88;
		current_object->sprite_scale = 0xC0u;
		current_object->piece_value = object_cursor->character_chooser.character;
		current_object->piece_value++;
		current_object->piece_value = current_object->piece_value % 3u;
		piece_value = current_object->piece_value;
		current_object->sprite_frame = chooser_portrait_frames[piece_value * 4u];
		current_object->sprite_palette = chooser_portrait_palettes[piece_value];
		if ((game->characters_taken & shl32(1u, (int)(character_taken_bits[(int32_t)piece_value]))) != 0u)
		{
			current_object->sprite_palette = chooser_portrait_palettes[piece_value];
			current_object->sprite_palette = 0x87A0u;
		}
		current_object = object_child(current_object);
		current_object->screen_x = object_cursor->screen_x;
		current_object->screen_x += 0x18u;
		current_object->screen_y = 0x88;
		current_object->sprite_scale = 0xC0u;
		current_object->piece_value = object_cursor->character_chooser.character;
		current_object->piece_value += 2u;
		current_object->piece_value = current_object->piece_value % 3u;
		piece_value = current_object->piece_value;
		current_object->sprite_frame = chooser_portrait_frames[piece_value * 4u];
		current_object->sprite_palette = chooser_portrait_palettes[piece_value];
		if ((game->characters_taken & shl32(1u, (int)(character_taken_bits[(int32_t)piece_value]))) != 0u)
		{
			current_object->sprite_palette = chooser_portrait_palettes[piece_value];
			current_object->sprite_palette = 0x87A0u;
		}
		current_object = object_cursor;
		character = current_object->character_chooser.character;
		current_object->sprite_frame = chooser_portrait_frames[character * 4u];
		current_object->sprite_palette = chooser_portrait_palettes[character];
		if ((game->characters_taken & shl32(1u, (int)(character_taken_bits[(int32_t)character]))) == 0u)
		{
			current_object->character_chooser.name_changed = 1u;
			object_set_handler(current_object, FUNCTION_character_chooser_wait);
			character_chooser_idle();
			return;
		}
		current_object->sprite_palette = chooser_portrait_palettes[character];
		current_object->sprite_palette = 0x87A0u;
		current_object->character_chooser.step_timer = 0;
		current_object->character_chooser.turn_timer = 0x18u;
		object_set_handler(current_object, FUNCTION_character_chooser_turn);
	}
	turn_direction = (uint16_t)current_object->character_chooser.turn_direction;
	turn_step = (uint16_t)turn_direction;
	current_object->screen_x += turn_step;
	current_object->screen_y--;
	scale_step = turn_direction * 2u;
	r14 = scale_step;
	if ((int16_t)scale_step >= 0)
		current_object->sprite_scale -= r14;
	else
		current_object->sprite_scale += r14;
	queue_sprite(0u);
	current_object = object_child(current_object);
	if ((uint8_t)turn_step == 1u)
	{
		current_object->screen_x += turn_step;
		current_object->screen_y += turn_step;
		current_object->sprite_scale += r14;
	}
	else
		current_object->screen_x -= r14;
	queue_sprite(ignored);
	current_object = object_child(current_object);
	if ((uint8_t)turn_step == 0xFFu)
	{
		current_object->screen_x += turn_step;
		current_object->screen_y -= turn_step;
		current_object->sprite_scale -= r14;
	}
	else
		current_object->screen_x -= r14;
	queue_sprite(ignored);
	draw_character_chooser_labels();
}

/* After the choice: until character_select_timer runs out (then removed with its parts) draws the chosen
   portrait, the chosen character's name, the player label and the panel; the side portraits are no
   longer drawn. */
void character_chooser_chosen(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (game->character_select_timer <= 0)
	{
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		return;
	}
	queue_sprite(0u);
	current_object = object_child(current_object);
	current_object = object_child(current_object);
	current_object = object_child(current_object);
	current_object->sprite_frame = character_name_sprites[object_cursor->character_chooser.character];
	queue_sprite(ignored_4);
	current_object = object_child(current_object);
	queue_sprite(ignored_4);
	current_object = object_child(current_object);
	queue_sprite(ignored_4);
}

/* The PLAYER SELECT countdown: counts character_select_timer down, never below 0, its seconds shown as a
   digit (ranking_letter_sprites 0x20 + n) growing from scale 0x10 to 0x140; the heading's palette
   bounces through player_select_title_palettes. Removed with the heading once nobody is choosing and the
   timer is out. */
void character_select_countdown_update(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, seconds = 0;
	uint16_t time_left = 0, direction = 0;

	if (game->players_choosing_character == 0u && game->character_select_timer <= 0)
	{
		delete_object_and_children(&ignored, &ignored_2, &ignored_3);
		return;
	}
	time_left = game->character_select_timer;
	game->character_select_timer = time_left - 1u;
	if (time_left == 0u)
		game->character_select_timer = 1;
	seconds = (uint16_t)game->character_select_timer;
	seconds = (uint16_t)((int16_t)seconds / 0x3C);
	if (current_object->character_select_countdown.shown_seconds != (uint8_t)seconds)
	{
		current_object->character_select_countdown.shown_seconds = seconds;
		current_object->sprite_frame = ranking_letter_sprites[(uint16_t)(seconds + 0x20u)];
		current_object->sprite_scale = 0x10u;
	}
	if ((int16_t)current_object->sprite_scale < 0x140)
		current_object->sprite_scale += 8u;
	queue_sprite(0u);
	current_object = object_child(current_object);
	direction = current_object->direction;
	current_object->direction = direction - 1u;
	if (direction != 0u)
	{
		queue_sprite(ignored_4);
		return;
	}
	current_object->direction = 2u;
	current_object->sprite_palette = player_select_title_palettes[(uint8_t)current_object->piece_frame];
	current_object->piece_frame += current_object->piece_value;
	if (current_object->piece_frame > 0xC)
	{
		current_object->direction_low = 8u;
		current_object->piece_frame = 0xC;
		current_object->piece_value = 0xFFu;
	}
	if (current_object->piece_frame < 0)
	{
		current_object->direction_low = 8u;
		current_object->piece_frame = 0;
		current_object->piece_value = 1u;
	}
	queue_sprite(ignored_4);
}

/* A joining player's chooser (player_select_character), when a character is free: in the player's block
   of join_chooser_blocks a small portrait of the first free character from the player object's kind,
   countdown 0x21C, handler join_character_chooser_update, a name block after it; the player's bit set in
   players_in_join_chooser. */
uint32_t start_join_character_chooser(void)
{
	uint16_t chooser_x = 0;
	uint32_t character = 0, ignored = 0, ignored_2 = 0, player = 0, x_index = 0;
	struct object *block = NULL, *object = NULL;

	count_free_characters(&x_index, &ignored, &ignored_2);
	if (game->free_character_count == 0u)
		return x_index;
	character = object_cursor->kind;
	player = object_cursor->player;
	block = pointer_if_any(join_chooser_blocks[player]);
	object = block;
	init_object(address_of(object));
	while ((game->characters_taken & shl32(1u, (int)(character_taken_bits[(int32_t)character]))) != 0u)
	{
		character = ((character & ~0xFFu) | (uint8_t)(character + 1u)) % 3u;
	}
	block->kind = player;
	game->players_in_join_chooser |= shl32(1u, (int)(player));
	block->join_character_chooser.player_block = address_of(current_player);
	x_index = player;
	if ((game->cabinet_config & 1u) == 0u)
		x_index += 3u;
	chooser_x = chooser_x_by_player[x_index];
	block->screen_x = chooser_x;
	block->screen_y = 0xCC;
	block->join_character_chooser.countdown = 0x21Cu;
	block->sprite_flags |= 0x100u;
	block->sprite_frame = join_chooser_portraits[character];
	block->sprite_palette = join_chooser_palettes[character];
	block->join_character_chooser.character = character;
	object_set_handler(block, FUNCTION_join_character_chooser_update);
	block->join_character_chooser.player_block = (block->join_character_chooser.player_block & 0xFFFFFFu) | 0x1000000u;
	object_set_child(block, block);
	block->child += 0xA0u;
	block = object_child(block);
	object = block;
	init_object_2(address_of(object));
	block->screen_x = chooser_x;
	block->screen_y = 0xDD;
	block->sprite_frame = character_name_sprites[character];
	block->sprite_palette = 0x8DB0u;
	block->piece_value = character;
	return x_index;
}

/* A joining player's chooser, while its bit in players_in_join_chooser is set: shows the countdown's
   seconds on both sides of the portrait; the trackball steps through the free characters (taken ones
   skipped), and the button, joining_closed or the end of the countdown takes the one shown
   (join_character_chooser_take_character). Drawn on top. */
void join_character_chooser_update(uint32_t text_x)
{
	uint8_t left_steps = 0, right_turns = 0, turn = 0;
	uint16_t trackball_x = 0, y = 0;
	uint32_t character = 0, kind = 0, palette = 0, player = 0, scale = 0, text = 0;
	uint8_t right_steps = 0, next_character = 0;
	uint16_t time_left = 0;

	player = object_cursor->player;
	if ((game->players_in_join_chooser & shl32(1u, (int)(player))) == 0u)
		return;
	current_object = pointer_if_any(join_chooser_blocks[player]);
	time_left = current_object->join_character_chooser.countdown;
	current_object->join_character_chooser.countdown = time_left - 1u;
	if (time_left == 0u)
	{
		join_character_chooser_take_character();
		return;
	}
	text_x = (text_x & ~0xFFFFu) | (uint16_t)current_object->screen_x;
	text_x = (text_x & ~0xFFFFu) | (uint16_t)(text_x - 0x25u);
	y = (uint16_t)(current_object->screen_y - 0x13u);
	palette = 0x8AD0u;
	scale = 0x140u;
	text = countdown_second_texts_ADDRESS + (int32_t)current_object->join_character_chooser.countdown / 0x3C * 3u;
	queue_string_at(text_x, y, &palette, &scale, &text);
	text_x = (text_x & ~0xFFFFu) | (uint16_t)current_object->screen_x;
	text_x = (text_x & ~0xFFFFu) | (uint16_t)(text_x + 9u);
	y = (uint16_t)(current_object->screen_y - 0x13u);
	queue_string_at(text_x, y, &palette, &scale, &text);
	if (game->joining_closed != 0u)
	{
		join_character_chooser_take_character();
		return;
	}
	kind = current_object->kind;
	if ((game->inputs_pressed & shl32(1u, (int)(chooser_button_bits[kind]))) != 0u)
	{
		join_character_chooser_take_character();
		return;
	}
	trackball_x = RAM16(GAME_VARIABLES + chooser_trackball_offsets[kind]);
	if (trackball_x != 0u)
	{
		if ((int16_t)trackball_x < 0)
		{
			current_object->spawn_arg_1 = 0u;
			current_object->spawn_arg_2 += 8u;
		}
		else
		{
			current_object->spawn_arg_1 += 8u;
			current_object->spawn_arg_2 = 0u;
		}
		right_turns = current_object->spawn_arg_1_high;
		left_steps = current_object->spawn_arg_2_high;
		current_object->spawn_arg_2_high = 0u;
		current_object->spawn_arg_1_high = 0u;
		right_steps = right_turns;
		turn = (uint8_t)(right_steps - left_steps);
		if (right_steps != left_steps)
		{
			current_object->join_character_chooser.player_block = (current_object->join_character_chooser.player_block & 0xFFFFFFu) | ((turn & 0xFFu) << 24u);
			current_object->join_character_chooser.portrait_changed = 1u;
			next_character = current_object->join_character_chooser.character + turn;
			current_object->join_character_chooser.character = next_character;
			if ((int8_t)next_character >= 0)
				current_object->join_character_chooser.character = current_object->join_character_chooser.character % 3u;
			else
				current_object->join_character_chooser.character = 2u;
		}
	}
	for (;;)
	{
		character = current_object->join_character_chooser.character;
		if ((game->characters_taken & shl32(1u, (int)(character_taken_bits[(int32_t)character]))) == 0u)
			break;
		current_object->join_character_chooser.portrait_changed = 1u;
		current_object->join_character_chooser.character += (uint8_t)(current_object->join_character_chooser.player_block >> 24u);
		if ((int8_t)current_object->join_character_chooser.character < 0)
			current_object->join_character_chooser.character = 2u;
		current_object->join_character_chooser.character = current_object->join_character_chooser.character % 3u;
	}
	if (current_object->join_character_chooser.portrait_changed != 0u)
	{
		current_object->sprite_frame = join_chooser_portraits[character];
		current_object->sprite_palette = join_chooser_palettes[character];
	}
	queue_sprite_on_top();
	current_object->join_character_chooser.portrait_changed = 0u;
	r14 = address_of(current_object);
	current_object = object_child(current_object);
	if (current_object->piece_value != OBJECT(r14)->join_character_chooser.character)
	{
		current_object->piece_value = OBJECT(r14)->join_character_chooser.character;
		current_object->sprite_frame = character_name_sprites[current_object->piece_value];
	}
	queue_sprite_on_top();
	current_object = object_cursor;
}

/* Ends a join chooser: the first free character from the one shown becomes the kind of the player object
   (object_cursor) and gets its characters_taken bit; the player's bit in players_in_join_chooser is
   cleared. */
void join_character_chooser_take_character(void)
{
	uint32_t character = 0, taken_bit = 0;

	for (;;)
	{
		character = current_object->join_character_chooser.character;
		object_cursor->kind = character;
		taken_bit = character_taken_bits[(int32_t)character];
		if ((game->characters_taken & shl32(1u, (int)(taken_bit))) == 0u)
			break;
		current_object->join_character_chooser.character++;
		current_object->join_character_chooser.character = current_object->join_character_chooser.character % 3u;
	}
	game->characters_taken |= shl32(1u, (int)(taken_bit));
	game->players_in_join_chooser &= ~shl32(1u, (int)(current_object->kind));
	current_object = object_cursor;
}

/* free_character_count = how many of the three characters have their characters_taken bit
   (character_taken_bits) clear. */
void count_free_characters(uint32_t *p_characters_left, uint32_t *p_character, uint32_t *p_taken_bit)
{
	uint8_t free_characters = 0;
	uint32_t characters_left = 0;

	characters_left = 3u;
	free_characters = 0u;
	do
	{
		*p_character = characters_left - 1u;
		*p_taken_bit = character_taken_bits[(int32_t)*p_character];
		if ((game->characters_taken & shl32(1u, (int)(*p_taken_bit))) == 0u)
			free_characters++;
		characters_left--;
	} while (characters_left != 0u);
	game->free_character_count = free_characters;
	*p_characters_left = characters_left;
}
