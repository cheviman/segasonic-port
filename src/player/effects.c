/**
 *    Name:        player/effects.c
 *    Description: around the players: the skid dust, the HUD (gauge, portrait, ring count, start prompt, messages), the ride of game mode 0x1C, joining with a character select, the result bonus, the climb zone splash, the intro marker
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Spawns a skid dust cloud (skid_dust_animation, skid_dust_update) at the player's projected position
   and z, with the player's sprite priority bits. */
void spawn_skid_dust(uint32_t dust)
{
	uint16_t priority_bits = 0;
	uint32_t free_count = 0;
	struct object *dust_2 = NULL;

	allocate_object(&free_count, &dust_2);
	if (free_count != 0u)
	{
		dust_2->sprite_flags = 0x1000u;
		dust_2->sprite_palette = 0x8260u;
		dust_2->animation_frame = 0u;
		dust_2->animation_speed = 3u;
		dust_2->animation_timer = 3;
		object_set_animation(dust_2, skid_dust_animation_data);
		dust_2->sprite_frame = object_animation(dust_2)->frames[0];
		dust_2->projected_x = current_object->projected_x;
		dust_2->projected_y = current_object->projected_y;
		dust_2->z = current_object->z;
		dust_2->sprite_offset_x = 0;
		dust_2->sprite_offset_y = 0;
		object_set_handler(dust_2, FUNCTION_skid_dust_update);
		priority_bits = current_object->sprite_palette & 0x6000u;
		dust_2->sprite_palette &= 0x9FFFu;
		dust_2->sprite_palette |= priority_bits;
	}
}

/* Plays the skid dust's animation once, drawn meanwhile, then deletes it. */
void skid_dust_update(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, wrapped = 0;

	animate(&ignored, &wrapped, &ignored_2);
	if (wrapped == 0u)
	{
		update_screen_position(&ignored_3, &ignored);
		queue_sprite(ignored);
		return;
	}
	delete_current_object();
}

/* Fills the player's three HUD sprite records in its block (hud_gauge at +0x142, hud_portrait at +0x172,
   hud_ring_effect at +0x1A2): the health gauge and the character's portrait, placed for 2 or 3 players
   by cabinet_config, and the ring sparkle beside the gauge; resets the HUD blink and stage_rings_shown. */
void player_hud_init(void)
{
	uint32_t player = 0, player_4 = 0, portrait_anim = 0;
	const struct hud_portrait_sprite *portrait_sprite = NULL;
	struct object *object = NULL;
	const struct screen_point *gauge_position = NULL, *portrait_position = NULL;

	current_player->hud_blink_on = 0u;
	current_player->stage_rings_shown = 0xFFFFu;
	current_player->hud_blink_timer = 0x1E;
	player = address_of(current_player) + 0x142u;
	PLAYER(player - 0x142u)->hud_gauge_flags = 0x900Au;
	PLAYER(player - 0x142u)->hud_gauge_tile = 0x89E0u;
	PLAYER(player - 0x142u)->hud_gauge_address = SPRITE_FRAME_RECORD(LINKED(game->sprite_frames, PLAYER(player - 0x142u)->hud_gauge_tile))->address;
	OBJECT(player)->direction_low = current_object->health;
	OBJECT(player)->animate_hud.frame = current_object->player_view.health_pad;
	player_4 = current_object->player;
	gauge_position = &hud_gauge_positions_3p[(int32_t)player_4];
	if ((game->cabinet_config & 1u) == 0u)
		gauge_position = &hud_gauge_positions_2p[(int32_t)player_4];
	PLAYER(player - 0x142u)->hud_gauge_x = gauge_position->x;
	PLAYER(player - 0x142u)->hud_gauge_y = gauge_position->y;
	PLAYER(player - 0x142u)->hud_gauge_palette = 0x88E0u;
	PLAYER(player - 0x142u)->hud_gauge_height = 8u;
	current_player->hud_gauge = player;
	PLAYER(player - 0x142u)->hud_gauge_anim = hud_gauge_hit_palettes_ADDRESS;
	OBJECT(player)->animate_hud.anim_delay = 3u;
	OBJECT(player)->animate_hud.frame = 0u;
	OBJECT(player)->hud_anim_repeats = 0xFFu;
	OBJECT(player)->piece_frame = 0u;
	player = address_of(current_player) + 0x172u;
	PLAYER(player - 0x172u)->hud_portrait_flags = 0x100Au;
	player_4 = current_object->player;
	portrait_position = &hud_portrait_positions_3p[(int32_t)player_4];
	if ((game->cabinet_config & 1u) == 0u)
		portrait_position = &hud_portrait_positions_2p[(int32_t)player_4];
	PLAYER(player - 0x172u)->hud_portrait_x = portrait_position->x;
	PLAYER(player - 0x172u)->hud_portrait_y = portrait_position->y;
	portrait_sprite = &hud_portrait_sprites[current_object->kind];
	PLAYER(player - 0x172u)->hud_portrait_tile = portrait_sprite->frame;
	PLAYER(player - 0x172u)->hud_portrait_palette = portrait_sprite->palette;
	PLAYER(player - 0x172u)->hud_portrait_height = 0xAu;
	current_player->hud_portrait = player;
	OBJECT(player)->animate_hud.anim_delay = 3u;
	OBJECT(player)->animate_hud.frame = 0u;
	OBJECT(player)->hud_anim_repeats = 0xFFu;
	portrait_anim = hud_portrait_hurt_palettes_sonic_ADDRESS;
	if (current_object->kind != 0u)
	{
		portrait_anim = hud_portrait_hurt_palettes_ray_ADDRESS;
		if (current_object->kind != 1u)
			portrait_anim = hud_portrait_hurt_palettes_mighty_ADDRESS;
	}
	PLAYER(player - 0x172u)->hud_portrait_anim = portrait_anim;
	player = address_of(current_player) + 0x1A2u;
	PLAYER(player - 0x1A2u)->hud_ring_effect_flags = 0x1000u;
	PLAYER(player - 0x1A2u)->hud_ring_effect_palette = 0x1B0u;
	PLAYER(player - 0x1A2u)->hud_ring_effect_anim = ring_sparkle_animation_ADDRESS;
	OBJECT(player)->animate_hud.frame = 0xFFu;
	OBJECT(player)->animate_hud.anim_timer = 0u;
	OBJECT(player)->animate_hud.anim_delay = 2u;
	object = player_hud_gauge(current_player);
	PLAYER(player - 0x1A2u)->hud_ring_effect_x = object->screen_x;
	PLAYER(player - 0x1A2u)->hud_ring_effect_x += 0x10u;
	PLAYER(player - 0x1A2u)->hud_ring_effect_y = object->screen_y;
	current_player->hud_ring_effect = player;
	current_player->unused_hud_byte = 0u;
	current_player->unused_hud_word = 0xFFFFu;
}

/* Sets the portrait's frame and palette for the player's character (kind), then player_hud_update. A
   player in play (player_status with bit 7, not 0x82) first gets its HUD message lines erased and, with
   no game in progress, its bit of stage_init_flags (15, 18 or 19) cleared. */
void player_hud_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0, init_bit = 0, player = 0, text = 0;
	video_text_place text_position = {0};
	const struct hud_portrait_sprite *sprite_record = NULL;
	struct object *object = NULL;

	sprite_record = &hud_portrait_sprites[current_object->kind];
	object = player_hud_portrait(current_player);
	object->sprite_frame = sprite_record->frame;
	object->sprite_palette = sprite_record->palette;
	player = current_object->player;
	if ((int8_t)game->player_status[player] >= 0 || game->player_status[player] == 0x82u)
	{
		{
			video_text_place text_at = {0};
			player_hud_update(&ignored, &text_at);
		}
		return;
	}
	text = hud_message_blank_text_ADDRESS;
	player = current_object->player;
	text_position = video_text_named(hud_text_positions_3p[player]);
	if ((game->cabinet_config & 1u) == 0u)
		text_position = video_text_named(hud_text_positions_2p[player]);
	erase_text_lines(&text, &text_position);
	if (game->game_in_progress != 0u)
	{
		{
			video_text_place text_at = {0};
			player_hud_update(&ignored, &text_at);
		}
		return;
	}
	init_bit = 0xFu;
	if (current_object->player != 0u)
	{
		init_bit = 0x12u;
		if (current_object->player != 1u)
			init_bit = 0x13u;
	}
	game->stage_init_flags &= ~shl32(1u, (int)(init_bit));
	{
		video_text_place text_at = {0};
		player_hud_update(&ignored, &text_at);
	}
}

/* Draws the player's HUD. In play: the gauge (2 x health wide), the portrait and the ring sparkle,
   flashing their palettes when health drops, rings come (block flags bit 6) or health is 8 or less, and
   the ring count; waiting (player_status 0x82) the wait message blinks; out of play the start prompt or
   the no-continue text. */
void player_hud_update(uint32_t *p_digit_attribute, video_text_place *p_text_position)
{
	uint32_t digit_attribute = *p_digit_attribute;
	video_text_place text_position = *p_text_position;
	uint32_t ignored = 0, player = 0, player_5 = 0, text = 0, value = 0, wrapped = 0;
	video_text_place message_position = {0};
	const void *portrait_anim_3 = NULL;
	const void *portrait_anim_2 = NULL;
	const void *portrait_anim = NULL;
	struct object *object = NULL;
	uint32_t flags = 0;

	player = current_object->player;
	if (game->player_status[player] == 0x82u)
	{
		text = hud_wait_text_ADDRESS;
		text_position = video_text_place_of(blink_player_hud_message(text, text_position));
		player_hud_gauge(current_player)->piece_frame = -1;
	}
	else if (current_player->state == 0x23u || current_player->state == 0x2Eu || current_player->state == 0x34u || current_player->state == 0x24u || current_player->state == 0x37u)
		player_hud_gauge(current_player)->piece_frame = -1;
	else if (current_player->state == 0x2Bu)
	{
		if (current_player->hud_message_shown == 0u)
			player_hud_gauge(current_player)->piece_frame = -1;
		else
		{
			current_player->hud_message_shown = 0u;
			text = hud_message_blank_text_ADDRESS;
			player = current_object->player;
			text_position = video_text_named(hud_text_positions_3p[player]);
			if ((game->cabinet_config & 1u) == 0u)
				text_position = video_text_named(hud_text_positions_2p[player]);
			erase_text_lines(&text, &text_position);
			player_hud_gauge(current_player)->piece_frame = -1;
		}
	}
	else if (current_player->state != 0x39u || game->game_mode_timer < 0x3C)
	{
		if ((int8_t)game->player_status[player] < 0 || game->player_status[player] == 1u)
		{
			object = player_hud_gauge(current_player);
			current_object = player_hud_portrait(current_player);
			if ((uint8_t)object->piece_frame != 0u)
			{
				object->piece_frame = 0;
				object->direction_low = object_cursor->health;
				object->hud_anim_repeats = 0;
				current_object->hud_anim_repeats = 0;
				object->sprite_palette = object_animate_hud_anim(object)->steps[0];
				portrait_anim = hud_portrait_hurt_palettes_sonic_data;
				if (object_cursor->kind != 0u)
				{
					portrait_anim = hud_portrait_hurt_palettes_ray_data;
					if (object_cursor->kind != 1u)
						portrait_anim = hud_portrait_hurt_palettes_mighty_data;
				}
				object_set_animate_hud_anim(current_object, portrait_anim);
				current_object->sprite_palette = object_animate_hud_anim(current_object)->steps[0];
			}
			flags = current_player->flags;
			current_player->flags = flags & ~0x40u;
			if ((flags & 0x40u) == 0u)
			{
				if (object_cursor->health < (int8_t)object->direction_low)
				{
					object_set_animate_hud_anim(object, hud_gauge_hit_palettes_data);
					object->animate_hud.frame = 0u;
					object->animate_hud.anim_timer = 0;
					object->hud_anim_repeats = 3;
					portrait_anim_2 = hud_portrait_hurt_palettes_sonic_data;
					if (object_cursor->kind != 0u)
					{
						portrait_anim_2 = hud_portrait_hurt_palettes_ray_data;
						if (object_cursor->kind != 1u)
							portrait_anim_2 = hud_portrait_hurt_palettes_mighty_data;
					}
					object_set_animate_hud_anim(current_object, portrait_anim_2);
					current_object->animate_hud.frame = 0u;
					current_object->animate_hud.anim_timer = 0;
					current_object->hud_anim_repeats = 3;
				}
			}
			else
			{
				object_set_animate_hud_anim(object, hud_gauge_ring_palettes_data);
				object->animate_hud.frame = 0u;
				object->animate_hud.anim_timer = 0;
				object->hud_anim_repeats = 1;
				player_hud_ring_effect(current_player)->direction_high = 0u;
			}
			object->direction_low = object_cursor->health;
			if (object_cursor->health <= 8 && object->hud_anim_repeats <= 0)
			{
				object_set_animate_hud_anim(object, hud_gauge_low_health_palettes_data);
				object->animate_hud.frame = 0u;
				object->animate_hud.anim_timer = 0;
				object->hud_anim_repeats = 3;
				portrait_anim_3 = hud_portrait_low_health_palettes_sonic_data;
				if (object_cursor->kind != 0u)
				{
					portrait_anim_3 = hud_portrait_low_health_palettes_ray_data;
					if (object_cursor->kind != 1u)
						portrait_anim_3 = hud_portrait_low_health_palettes_mighty_data;
				}
				object_set_animate_hud_anim(current_object, portrait_anim_3);
				current_object->animate_hud.frame = 0u;
				current_object->animate_hud.anim_timer = 0;
				current_object->hud_anim_repeats = 3;
			}
			if (game->game_in_progress != 0u)
			{
				value = current_player->rings;
				convert_to_bcd(&value, &ignored);
				digit_attribute = 0x800u;
				if (object_cursor->kind != 0u)
				{
					digit_attribute = 0xA00u;
					if (object_cursor->kind != 1u)
						digit_attribute = 0xC00u;
				}
				player_5 = object_cursor->player;
				text_position = video_text_named(hud_ring_count_positions_3p[player_5]);
				if ((game->cabinet_config & 1u) == 0u)
					text_position = video_text_named(hud_ring_count_positions_2p[player_5]);
				draw_hex_4(value, &digit_attribute, &text_position);
			}
			current_object = player_hud_ring_effect(current_player);
			if ((int8_t)current_object->direction_high >= 0)
			{
				animate_hud_tiles(&digit_attribute, &wrapped);
				if ((int8_t)wrapped < 0)
					current_object->direction_high = 0xFFu;
				queue_sprite_on_top();
			}
			current_object = player_hud_portrait(current_player);
			if (current_object->hud_anim_repeats > 0)
			{
				animate_hud_palette(&digit_attribute, &wrapped);
				if (wrapped != 0u)
					current_object->hud_anim_repeats--;
			}
			queue_sprite_on_top();
			current_object = player_hud_gauge(current_player);
			if (current_object->hud_anim_repeats > 0)
			{
				animate_hud_palette(&digit_attribute, &wrapped);
				if (wrapped != 0u)
					current_object->hud_anim_repeats--;
			}
			current_object->sprite_width = (uint8_t)object_cursor->health * 2u;
			if (current_object->sprite_width > 0)
			{
				current_object->sprite_width++;
				queue_sprite_on_top();
			}
			current_object = object_cursor;
		}
		else
		{
			player_hud_gauge(current_player)->piece_frame = -1;
			if (game->current_game_mode == 0x18u)
			{
				if (current_player->hud_message_shown != 0u)
				{
					current_player->hud_message_shown = 0u;
					text = hud_message_blank_text_ADDRESS;
					player = current_object->player;
					text_position = video_text_named(hud_text_positions_3p[player]);
					if ((game->cabinet_config & 1u) == 0u)
						text_position = video_text_named(hud_text_positions_2p[player]);
					erase_text_lines(&text, &text_position);
				}
				player_hud_gauge(current_player)->piece_frame = -1;
			}
			else if (game->joining_closed == 0u)
				text_position = video_text_place_of(draw_player_start_prompt());
			else if (current_player->hud_message_shown == 0u)
			{
				current_player->hud_message_shown = 0xFFu;
				text = hud_message_blank_text_ADDRESS;
				player = current_object->player;
				message_position = video_text_named(hud_text_positions_3p[player]);
				if ((game->cabinet_config & 1u) == 0u)
					message_position = video_text_named(hud_text_positions_2p[player]);
				erase_text_lines(&text, &message_position);
				player = current_object->player;
				text_position = video_text_named(start_prompt_positions_3p[player]);
				if ((game->cabinet_config & 1u) == 0u)
					text_position = video_text_named(start_prompt_positions_2p[player]);
				text = hud_no_continue_text_ADDRESS;
				print_text_lines(&text, &text_position);
			}
		}
	}
	else
		player_hud_gauge(current_player)->piece_frame = -1;
	*p_digit_attribute = digit_attribute;
	*p_text_position = text_position;
}

/* Blinks the start prompt (blink_start_prompt, start_prompt_texts) at the player's
   start_prompt_positions entry, with the credits of p1_coins, or of the player's own credit block when
   cabinet_config is 2 or 3; hands back the text position. */
uint32_t draw_player_start_prompt(void)
{
	uint32_t credit_block = 0, ignored = 0, ignored_2 = 0, player = 0, prompt_texts = 0;
	video_text_place prompt_position = {0};

	switch (game->cabinet_config)
	{
	case 0:
	case 1:
	case 4:
		credit_block = p1_coins_ADDRESS;
		player = current_object->player;
		prompt_position = video_text_named(start_prompt_positions_3p[player]);
		if ((game->cabinet_config & 1u) == 0u)
			prompt_position = video_text_named(start_prompt_positions_2p[player]);
		prompt_texts = start_prompt_texts_ADDRESS;
		blink_start_prompt(pointer_if_any(credit_block), prompt_texts, &ignored, &ignored_2, &prompt_position, &r14);
		return video_text_number(prompt_position);
	case 2:
	case 3:
		player = current_object->player;
		credit_block = p1_coins_ADDRESS + player * 4u;
		prompt_position = video_text_named(start_prompt_positions_3p[player]);
		if ((game->cabinet_config & 1u) == 0u)
			prompt_position = video_text_named(start_prompt_positions_2p[player]);
		prompt_texts = start_prompt_texts_ADDRESS;
		blink_start_prompt(pointer_if_any(credit_block), prompt_texts, &ignored, &ignored_2, &prompt_position, &r14);
		return video_text_number(prompt_position);
	}
	unreachable();
}

/* Every animate_hud.anim_delay frames puts the next palette of the list at animate_hud.anim (its first
   word the last index) into the HUD record's sprite_palette; at the end of the list it starts over and
   wrapped is -1. */
void animate_hud_palette(uint32_t *p_list_index, uint32_t *p_wrapped)
{
	uint32_t list_index = *p_list_index;
	uint8_t last_frame = 0;
	uint32_t palettes = 0;
	uint8_t anim_timer = 0;

	*p_wrapped = 0u;
	anim_timer = current_object->animate_hud.anim_timer;
	current_object->animate_hud.anim_timer = anim_timer - 1u;
	if ((int8_t)anim_timer <= 1)
	{
		current_object->animate_hud.anim_timer = current_object->animate_hud.anim_delay;
		palettes = current_object->animate_hud.anim;
		last_frame = (uint8_t)HUD_PALETTE_CYCLE(palettes)->last_index;
		list_index = current_object->animate_hud.frame;
		list_index = (uint8_t)(list_index + 1u);
		palettes += 2u;
		if ((int8_t)last_frame < (int8_t)list_index)
		{
			*p_wrapped = 0xFFFFFFFFu;
			list_index = 0u;
		}
		current_object->animate_hud.frame = list_index;
		current_object->sprite_palette = HUD_CYCLE_PALETTES(palettes)[(int32_t)list_index];
	}
	*p_list_index = list_index;
}

/* As animate_hud_palette for the sprite's frame: every anim_delay frames puts the next frame of the list
   at animate_hud.anim into sprite_frame; past the last it goes back to index 0 without changing the
   frame, and wrapped is -1. */
void animate_hud_tiles(uint32_t *p_list_index, uint32_t *p_wrapped)
{
	uint32_t list_index = *p_list_index;
	uint8_t last_frame = 0, wrapped = 0;
	uint32_t frame_list = 0;
	uint8_t anim_timer = 0;

	wrapped = 0u;
	anim_timer = current_object->animate_hud.anim_timer;
	current_object->animate_hud.anim_timer = anim_timer - 1u;
	if ((int8_t)anim_timer <= 1)
	{
		current_object->animate_hud.anim_timer = current_object->animate_hud.anim_delay;
		frame_list = current_object->animate_hud.anim;
		last_frame = (uint8_t)FRAME_ANIMATION(frame_list)->last_frame;
		list_index = current_object->animate_hud.frame;
		list_index = (uint8_t)(list_index + 1u);
		frame_list += 2u;
		if ((int8_t)list_index <= (int8_t)last_frame)
			current_object->sprite_frame = SPRITE_FRAME_NUMBERS(frame_list)[(int32_t)list_index];
		else
		{
			wrapped = 0xFFu;
			list_index = 0u;
		}
		current_object->animate_hud.frame = list_index;
	}
	*p_list_index = list_index;
	*p_wrapped = wrapped;
}

/* Every 0x1E frames (hud_blink_timer) toggles hud_blink_on and prints or erases text at the player's HUD
   prompt position (hud_prompt_positions_2p/3p); hands back that position, or text_position in between. */
uint32_t blink_player_hud_message(uint32_t text, video_text_place text_position)
{
	uint32_t player = 0;
	video_text_place prompt_position = {0};
	uint8_t hud_blink_timer = 0;

	hud_blink_timer = current_player->hud_blink_timer;
	current_player->hud_blink_timer = hud_blink_timer - 1u;
	if ((int8_t)hud_blink_timer > 1)
		return video_text_number(text_position);
	current_player->hud_blink_timer = 0x1E;
	current_player->hud_blink_on = ~current_player->hud_blink_on;
	player = current_object->player;
	prompt_position = video_text_named(hud_prompt_positions_3p[player]);
	if ((game->cabinet_config & 1u) == 0u)
		prompt_position = video_text_named(hud_prompt_positions_2p[player]);
	if (current_player->hud_blink_on == 0u)
	{
		erase_text_lines(&text, &prompt_position);
		return video_text_number(prompt_position);
	}
	print_text_lines(&text, &prompt_position);
	return video_text_number(prompt_position);
}

/* Unused: when stage_rings differs from stage_rings_shown, copies it there and draws it as two hex
   digits (draw_hex_2, attribute 0) at the player's hud_stage_rings_positions entry. */
void draw_player_stage_rings(void)
{
	uint8_t stage_rings_shown = 0;
	uint16_t attribute = 0;
	video_text_place text_position = {0};

	if (current_player->stage_rings_shown != current_player->stage_rings)
	{
		current_player->stage_rings_shown = current_player->stage_rings;
		text_position = video_text_named(hud_stage_rings_positions[current_object->player]);
		attribute = 0u;
		stage_rings_shown = (uint8_t)current_player->stage_rings_shown;
		draw_hex_2(stage_rings_shown, attribute, text_position);
	}
}

/* With no ridden_object yet, when the player's x is past 0xAE0 or before 0xA60, spawns the object it
   will ride (ridden_object_start) at that x, y 0xEB2, z 0x530, and keeps it in ridden_object. */
struct object *spawn_player_ride(struct object *object)
{
	uint32_t free_count = 0;

	if (current_player->ridden_object != 0u)
		return object;
	if (current_object->x_int > 0xAE0)
	{
		game->ride_start_x = 0xAE00000u;
		allocate_object(&free_count, &object);
		if (free_count != 0u)
		{
			object->x = game->ride_start_x;
			object->y = 0xEB20000;
			object->z = 0x5300000;
			object_set_handler(object, FUNCTION_ridden_object_start);
			player_set_ridden_object(current_player, object);
		}
		return object;
	}
	if (current_object->x_int >= 0xA60)
		return object;
	game->ride_start_x = 0xA600000u;
	allocate_object(&free_count, &object);
	if (free_count != 0u)
	{
		object->x = game->ride_start_x;
		object->y = 0xEB20000;
		object->z = 0x5300000;
		object_set_handler(object, FUNCTION_ridden_object_start);
		player_set_ridden_object(current_player, object);
	}
	return object;
}

/* The joining player's character select (state 0x34): the first frame starts the chooser
   (start_join_character_chooser) and notes join_time (game_frames, reset when only one player counts as
   playing); each frame runs join_character_chooser_update and is done (substate and is_joining 0) once
   the player's bit leaves players_in_join_chooser. */
void player_select_character(uint32_t player_number)
{
	uint8_t playing_count = 0;
	uint32_t player_bit = 0, players_left = 0, status_cursor = 0;

	if (current_player->substate == 0u)
	{
		current_player->is_joining = 0xFFu;
		current_player->substate = 0xFFu;
		current_player->state = 0x34u;
		status_cursor = player_status_ADDRESS;
		players_left = 3u;
		playing_count = 0u;
		do
		{
			if ((int8_t)mem_read8(status_cursor) < 0 || mem_read8(status_cursor) == 1u || mem_read8(status_cursor) == 4u)
				playing_count++;
			status_cursor++;
			players_left--;
		} while (players_left != 0u);
		if (playing_count == 1u)
			game->game_frames = 0u;
		current_player->join_time = game->game_frames;
		player_number = start_join_character_chooser();
	}
	join_character_chooser_update(player_number);
	player_bit = 0u;
	if (current_object->player != 0u)
	{
		player_bit = 1u;
		if (current_object->player != 1u)
			player_bit = 2u;
	}
	if ((game->players_in_join_chooser & shl32(1u, (int)(player_bit))) == 0u)
	{
		current_player->substate = 0u;
		current_player->is_joining = 0u;
	}
}

/* The ring tally's bonus for the player block player: health + 8 (at most max_health_by_setting for its
   joined_health_setting), rings + 2 x ring_tally_percent, and block flags bit 6, so the HUD flashes for
   rings. */
void give_result_bonus(struct player *player)
{
	uint8_t max_health = 0;
	uint32_t joined_setting = 0;
	struct object *player_object = NULL;

	player_object = player_linked_object(player);
	player_object->health += 8u;
	joined_setting = player->joined_health_setting;
	max_health = (uint8_t)max_health_by_setting[(uint16_t)(joined_setting * 2u)];
	if ((int8_t)max_health < player_object->health)
		player_object->health = max_health;
	player->flags |= 0x40u;
	player->rings += game->ring_tally_percent * 2u;
}

/* Spawns the climb zone splash (climb_zone_effect_animation) at x 0x1CC, z 0x4CC and the player's y; its
   parent is the player block (current_player). It starts in climb_zone_effect_start. */
void spawn_climb_zone_effect(uint32_t object)
{
	uint32_t free_count = 0;
	struct object *object_2 = NULL;

	allocate_object(&free_count, &object_2);
	if (free_count != 0u)
	{
		object_2->sprite_flags = 0x1000u;
		object_2->sprite_palette = 0x9130u;
		object_2->flags = 0u;
		object_2->sprite_offset_x = 0;
		object_2->sprite_offset_y = 0;
		object_set_handler(object_2, FUNCTION_climb_zone_effect_start);
		object_set_animation(object_2, climb_zone_effect_animation_data);
		object_2->animation_frame = 0u;
		object_2->animation_speed = 3u;
		object_2->animation_timer = 0;
		object_2->x = 0x1CC0000;
		object_2->y = current_object->y;
		object_2->z = 0x4CC0000;
		object_set_parent(object_2, player_as_object(current_player));
	}
}

/* Projects the climb zone splash and makes climb_zone_effect_update its handler, running it at once. */
void climb_zone_effect_start(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	project_object(&ignored, &ignored_2);
	object_set_handler(current_object, FUNCTION_climb_zone_effect_update);
	climb_zone_effect_update();
}

/* The climb zone splash: deleted once its player (the block in parent) stops climbing (state 0xA) or
   leaves the splash_zone; else it follows the player's y, animates and is drawn at depth screen_y +
   0x28. */
void climb_zone_effect_update(void)
{
	struct object *ignored_object = NULL;
	uint32_t depth = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	struct player *climbing_player = NULL;

	climbing_player = object_as_player(object_parent(current_object));
	if (climbing_player->state != 0xAu || climbing_player->splash_zone == 0u)
	{
		delete_current_object();
		return;
	}
	current_object->y = player_linked_object(climbing_player)->y;
	animate(&ignored, &ignored_2, &ignored_3);
	project_object(&ignored_4, &ignored);
	depth = (uint16_t)(current_object->screen_y + 0x28u);
	queue_sprite_at_depth(&ignored_object, &depth);
}

/* Spawns the intro marker (frame 0xA0C0, intro_marker_animation), 0x50 above and 8 right of the player
   object, its parent; intro_marker_update runs it. */
void spawn_intro_marker(uint32_t object)
{
	uint32_t free_count = 0;
	struct object *object_2 = NULL;

	allocate_object(&free_count, &object_2);
	if (free_count != 0u)
	{
		object_2->sprite_flags = 0u;
		object_2->sprite_frame = 0xA0C0u;
		object_2->sprite_palette = 0xAB0u;
		object_2->sprite_scale = 0x100u;
		object_2->flags = 0u;
		object_2->sprite_offset_y = -0x50;
		object_2->sprite_offset_x = 8;
		object_set_handler(object_2, FUNCTION_intro_marker_update);
		object_set_animation(object_2, intro_marker_animation_data);
		object_2->animation_frame = 0u;
		object_2->animation_speed = 3u;
		object_2->animation_timer = 0;
		object_set_parent(object_2, current_object);
	}
}

/* Keeps the intro marker above its player (parent): the player's screen position plus its sprite
   offsets, the y one scaled by the player's sprite_scale, which it takes; animates; deleted once
   scene_step reaches 2. */
void intro_marker_update(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	struct object *object = NULL;

	if ((int8_t)game->scene_step >= 2)
	{
		delete_current_object();
		return;
	}
	object = object_parent(current_object);
	current_object->screen_x = object->screen_x;
	current_object->screen_y = object->screen_y;
	current_object->sprite_scale = object->sprite_scale;
	current_object->screen_y += ((uint32_t)current_object->sprite_offset_y * current_object->sprite_scale) >> 8;
	current_object->screen_x += current_object->sprite_offset_x;
	animate(&ignored, &ignored_2, &ignored_3);
	queue_sprite(ignored);
}

/* With setting_moving_seat on, sets the player's bit of io_port_d (2 for player 0, 3 for player 1; never
   player 2) while a game is in progress and it is hurt (states 0xD, 0x20, 0x28, 0x2C, 0x33), and clears
   it otherwise. */
void update_hurt_output(void)
{
	uint8_t outputs = 0, seat_bit = 0;
	uint8_t port_value = 0;

	if (game->setting_moving_seat == 0u || current_object->player == 2u)
		return;
	port_value = io_read8(io_port_d);
	outputs = port_value;
	seat_bit = 4u;
	if (current_object->player != 0u)
		seat_bit = 8u;
	outputs &= ~(uint32_t)seat_bit;
	if (game->game_in_progress != 0u && (current_player->state == 0xDu || current_player->state == 0x20u || current_player->state == 0x28u || current_player->state == 0x2Cu || current_player->state == 0x33u))
		outputs |= seat_bit;
	io_write8(io_port_d, outputs);
}

/* Counts the frames scroll_position has not moved (stall_frames; never in stage 5). After 0x1C20 of them
   the player loses all its health and is hurt (state 0xD). */
void check_player_stalled(void)
{
	if (game->stage == 5u || current_player->last_scroll != game->scroll_position)
	{
		current_player->last_scroll = game->scroll_position;
		current_player->stall_frames = 0;
		return;
	}
	current_player->stall_frames++;
	if (current_player->stall_frames >= 0x1C20)
	{
		current_object->health = 0;
		current_player->state = 0xDu;
		current_player->substate = 0u;
	}
}
