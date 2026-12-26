/**
 *    Name:        objects/stage_05.c
 *    Description: stage 5's objects: the exit door, the floor patch, the bubbles, the spiked press, the cage
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* Stage list object of stage 5: the exit door, z 0; projected, then exit_door_wait_for_switch. */
void exit_door_start(void)
{
	current_object->sprite_frame = 0x7348u;
	current_object->sprite_palette = 0x91A0u;
	current_object->sprite_flags = 0x1000u | SPRITE_ANCHOR_FEET;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->handler = exit_door_wait_for_switch;
	current_object->z = 0;
	project_object();
}

/* exit_door_show until stage_05_switch_step is 2; then it takes the open door's picture, moved to its
   other place and projected, with exit_door_show from then on. */
void exit_door_wait_for_switch(void)
{
	if (game->stage_05_switch_step != 2)
	{
		exit_door_show();
		return;
	}
	current_object->sprite_frame = 0x71A0u;
	current_object->sprite_palette = 0x9140u;
	current_object->x = 0x1E20000;
	current_object->y = 0x154C0000;
	current_object->handler = exit_door_show;
	project_object();
}

/* Drawn (queue_sprite) until its screen_y reaches 304, then removed. */
void exit_door_show(void)
{
	update_screen_position();
	if (current_object->screen_y < 304)
	{
		queue_sprite();
		return;
	}
	delete_current_object();
}

/* Stage list object of stage 5: a patch of stone floor tiles, z 0; projected, then
   stage_05_floor_patch_show. */
void stage_05_floor_patch_start(void)
{
	current_object->sprite_frame = 0x7050u;
	current_object->sprite_palette = 0xB0E0u;
	current_object->sprite_flags = 0x1008u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->handler = stage_05_floor_patch_show;
	current_object->z = 0;
	project_object();
}

/* Drawn (queue_sprite) while stage is 5, else removed. */
void stage_05_floor_patch_show(void)
{
	update_screen_position();
	if (game->stage == 5u)
	{
		queue_sprite();
		return;
	}
	delete_current_object();
}

/* Stage list object (stages 5, 8, 11, 12): a bubble that swells and pops (bubble_animation, speed 4),
   z from bubble_heights[sprite_frame] (its variant), base_x/base_y its position, its palette by stage;
   projected, then bubble_update. */
void bubble_start(void)
{
	current_object->z_int = bubble_heights[current_object->sprite_frame];
	current_object->z_fraction = 0u;
	current_object->bubble.variant = current_object->sprite_frame;
	current_object->bubble.pop_base_x = current_object->x_int;
	current_object->bubble.pop_base_y = current_object->y_int;
	current_object->sprite_flags = 0x1000u | SPRITE_ANCHOR_FEET;
	if (game->stage == 8u)
		current_object->sprite_palette = 0xD000u;
	else
		current_object->sprite_palette = game->stage == 5u ? 0x9000u : 0x10B0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->handler = bubble_update;
	current_object->animation_frame = 0u;
	current_object->animation = bubble_animation;
	current_object->animation_timer = 0;
	current_object->animation_speed = 4;
	project_object();
}

/* In stages 5, 8, 11 and 12, unless the game is at YOU FAILED: draw_depth = screen_y, then bubble_pop;
   anywhere else removed. */
void bubble_update(void)
{
	if ((game->stage == 12u || game->stage == 8u || game->stage == 11u || game->stage == 5u) && game->current_game_mode != GAME_MODE_YOU_FAILED)
	{
		current_object->bubble.draw_depth = current_object->screen_y;
		bubble_pop();
		return;
	}
	delete_current_object();
}

/* A lava column turned bubble (lava_column_become_bubble): bubble_pop under everything while its y_int
   is greater than its parent's y_int + 176; removed once it is not. */
void bubble_near_parent_update(void)
{
	if ((int16_t)(current_object->parent->y_int + 176) < current_object->y_int)
	{
		current_object->bubble.draw_depth = 0xFFF0u;
		bubble_pop();
		return;
	}
	delete_current_object();
}

/* Removed when map_screen_active is set or it has left the screen; otherwise animated and drawn at its
   draw_depth. Each time its animation wraps (a pop) it takes a new animation speed 1-8: variant 6 at
   random; the others first move to base_x and base_y plus one random offset (-15 to 15) on both, the
   speed from the new x_int's low bits. */
void bubble_pop(void)
{
	if (game->map_screen_active != 0u || check_left_screen())
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	if (animate().wrapped)
	{
		const uint32_t random_value = next_random();

		if (current_object->bubble.variant == 6u)
			current_object->animation_speed = (random_value & 7u) + 1u;
		else
		{
			int16_t jitter = random_value & 0xFu;

			if ((int32_t)random_value < 0)
				jitter = -jitter;
			const uint16_t x = jitter + current_object->bubble.pop_base_x;
			current_object->x_int = x;
			current_object->y_int = jitter + current_object->bubble.pop_base_y;
			project_object();
			current_object->animation_speed = (x & 7u) + 1u;
		}
	}
	queue_sprite_at_depth(current_object->bubble.draw_depth);
}

/* Stage list object of stage 5: the spiked press, on its floor; it becomes spiked_press_object, stops the
   scroll, freezes the players and spawns Eggman's booth (spawn_eggman_booth); then
   spiked_press_update. */
void spiked_press_start(void)
{
	current_object->sprite_flags = 0x1104u;
	current_object->sprite_frame = 0x7070u;
	current_object->sprite_palette = 0x9100u;
	current_object->sprite_offset_x = 56;
	current_object->sprite_offset_y = 0;
	current_object->kind = CONTACT_HEAVY;
	current_object->flags = FLAG_BOX;
	current_object->hitbox_size_x = 224u;
	current_object->hitbox_size_y = 32u;
	current_object->hitbox_offset_x = 0;
	current_object->hitbox_offset_y = -16;
	current_object->hitbox_height = 224u;
	current_object->spiked_press.sound_timer = 0;
	current_object->spiked_press.frame_count = 0;
	current_object->spiked_press.stopped_frames = 0;
	current_object->spiked_press.holding_back = 0u;
	current_object->handler = spiked_press_update;
	current_object->speed_x = 0;
	current_object->speed_y = 0x2000;
	current_object->direction = 0x200u;
	find_floor();
	current_object->z = current_object->floor_z;
	game->spiked_press_object = current_object;
	game->scroll_mode = SCROLL_STOPPED;
	game->players_frozen = 0xFFu;
	spawn_eggman_booth();
}

/* what the caged character calls out, by character */
static const enum sound_id caged_voices[] = { SOUND_SONIC_CAGED, SOUND_RAY_CAGED, SOUND_MIGHTY_CAGED };

/* The caged character is the one the first player in play plays: its cry for help in a message box. With
   no player in play the original reads past the third player's block. */
static void spiked_press_ask_for_help(void)
{
	uint16_t player = 0;

	while (player < 3u && game->player_statuses[player] != STATUS_PLAYING)
		player++;
	game->caged_character = game->players[player].object->kind;
	spawn_message_box(160u, 64u, game->caged_character == CHARACTER_SONIC ? 15u : game->caged_character == CHARACTER_RAY ? 26u : 27u, 120u);
	play_sound(SOUND_VOICE_34);
}

/* Counts the frames of play: at 20 the caged character's message and at 80 their voice, at 200 the
   "BREAK!!" sign and arrow and the players unfrozen, at 360 sign 3. From 200 on it
   creeps along y (a sound every 60 frames), waiting 256 frames when no one is in play or one drops in, to
   y 976, where the scroll goes on at speed 5. */
void spiked_press_update(void)
{
	if (game->current_game_mode == GAME_MODE_PLAY || game->current_game_mode == GAME_MODE_STAGE_05_SWITCH)
		current_object->spiked_press.frame_count++;
	if (current_object->spiked_press.frame_count >= 200 && current_object->spiked_press.holding_back == 0u)
	{
		if (game->no_player_in_play != 0u || game->player_dropping_in != 0u)
		{
			current_object->spiked_press.holding_back = 0xFFu;
			current_object->spiked_press.hold_timer = 0xFFu;
		}
		else
			current_object->y += current_object->speed_y;
	}
	if (current_object->spiked_press.holding_back != 0u)
	{
		if (game->current_game_mode != GAME_MODE_PLAY && game->current_game_mode != GAME_MODE_STAGE_05_SWITCH)
			current_object->spiked_press.hold_timer = 0xFFu;
		if (current_object->spiked_press.hold_timer-- == 0u)
			current_object->spiked_press.holding_back = 0u;
	}
	if (current_object->spiked_press.frame_count == 200)
	{
		spawn_listed_sign((uint16_t)-499, 992u, 1u, (uint16_t)-80);
		spawn_listed_sign((uint16_t)-499, 992u, 2u, (uint16_t)-62);
		game->players_frozen = 0u;
	}
	if (current_object->spiked_press.frame_count == 360)
		spawn_listed_sign((uint16_t)-400, 1152u, 3u, (uint16_t)-80);
	if (current_object->spiked_press.frame_count == 20)
		spiked_press_ask_for_help();
	if (current_object->spiked_press.frame_count == 80)
		play_sound(caged_voices[game->caged_character < CHARACTER_MIGHTY ? game->caged_character : CHARACTER_MIGHTY]);
	if (current_object->y_int >= 976)
	{
		current_object->speed_y = 0;
		current_object->spiked_press.stopped_frames++;
		game->scroll_mode = SCROLL_AT_SPEED;
		game->scroll_speed = 5u;
	}
	if (game->stage != 5u)
	{
		delete_current_object();
		return;
	}
	if (current_object->speed_y_fraction != 0u && current_object->spiked_press.frame_count >= 200 && current_object->spiked_press.holding_back == 0u)
	{
		if (current_object->spiked_press.sound_timer-- <= 1)
		{
			current_object->spiked_press.sound_timer = 60;
			play_sound(SOUND_CRUMBLE);
		}
	}
	current_object->health = 127;
	project_object();
	add_to_touchable_list();
	queue_sprite_at_depth(current_object->screen_y - 80);
}

/* Stage list object of stage 5: once ten objects are free, ten bars 24 apart in x from its position
   (cage_bar_animation, handler cage_bar_start), cage_bar_hit cleared; then removes itself. */
void cage_start(void)
{
	struct object *bar = NULL;

	game->cage_bars_left = 10;
	if (game->free_object_count < game->cage_bars_left)
		return;
	game->cage_bar_x = current_object->x_int;
	game->cage_bar_y = current_object->y_int;
	game->cage_bar_hit = 0u;
	for (; game->cage_bars_left > 0; game->cage_bars_left--)
	{
		bar = object_or_held(allocate_object(), bar);
		bar->sprite_flags = 0x1006u;
		bar->sprite_frame = 0x7058u;
		bar->sprite_palette = 0x90F0u;
		bar->sprite_offset_x = -8;
		bar->sprite_offset_y = 8;
		bar->kind = CONTACT_SOLID_STURDY;
		bar->flags = FLAG_BOX;
		bar->hitbox_size_x = 32u;
		bar->hitbox_size_y = 16u;
		bar->hitbox_offset_x = -16;
		bar->hitbox_offset_y = -12;
		bar->hitbox_height = 224u;
		bar->animation = cage_bar_animation;
		bar->animation_frame = 0u;
		bar->animation_timer = -1;
		bar->health = 5;
		bar->handler = cage_bar_start;
		bar->x_int = game->cage_bar_x;
		bar->x_fraction = 0u;
		bar->y_int = game->cage_bar_y;
		bar->y_fraction = 0u;
		bar->z = 0;
		game->cage_bar_x += 24u;
	}
	delete_current_object();
}

/* Projects the bar, then cage_bar_update from this frame on. */
void cage_bar_start(void)
{
	project_object();
	current_object->handler = cage_bar_update;
	cage_bar_update();
}

/* The broken bar's step of cage_bar_animation */
#define CAGE_BAR_BROKEN 2u

/* A broken bar's animation_frame is 0xFF. */
static bool cage_bar_is_broken(const struct object *bar)
{
	return (int8_t)bar->animation_frame < 0;
}

/* A bar of the stage 5 cage, kept at health 5. Once the spiked press has counted 200 frames, a hit by an
   attacking player bends it (the next frame of cage_bar_animation, cage_bar_hit set, the hit sound) and
   the next breaks it: 8 frames later the broken frame 1 pixel right, no longer touchable. Removed outside
   stage 5 or off screen. */
void cage_bar_update(void)
{
	current_object->health = 5;
	if (game->spiked_press_object->spiked_press.frame_count >= 200 && !cage_bar_is_broken(current_object) && (current_object->flags & FLAG_TOUCHED) != 0u && (current_object->flags & FLAG_ATTACKING) != 0u)
	{
		const struct frame_animation *bend = current_object->animation;

		current_object->animation_frame++;
		if (current_object->animation_frame < bend->last_frame)
		{
			current_object->sprite_frame = bend->frames[current_object->animation_frame];
			current_object->health = 1;
			game->cage_bar_hit = 0xFFu;
		}
		else
		{
			current_object->animation_timer = 8;
			current_object->animation_frame = 0xFFu;
		}
		play_sound(SOUND_HIT);
	}
	if (cage_bar_is_broken(current_object) && current_object->animation_timer >= 0)
	{
		if (current_object->animation_timer-- < 1)
		{
			current_object->sprite_frame = current_object->animation->frames[CAGE_BAR_BROKEN];
			current_object->projected_x++;
		}
	}
	update_screen_position();
	if (game->stage != 5u || check_left_screen())
	{
		delete_current_object();
		return;
	}
	if (!cage_bar_is_broken(current_object))
		add_to_touchable_list();
	queue_sprite_at_depth(current_object->screen_y - 8);
}
