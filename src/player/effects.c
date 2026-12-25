/**
 *    Name:        player/effects.c
 *    Description: around the players: the skid dust, the HUD (gauge, portrait, ring count, start prompt, messages), the ride of stage 8, joining with a character select, the result bonus, the climb zone splash, the intro marker
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* One of three by the character's kind: Sonic's, Ray's, else Mighty's. */
static const void *kind_palettes(uint8_t kind, const void *sonic, const void *ray, const void *mighty)
{
	if (kind == CHARACTER_SONIC)
		return sonic;
	return kind == CHARACTER_RAY ? ray : mighty;
}

/* The text place of player 'player' in the 2-player cabinet's positions or the 3-player one's. */
static video_text_place player_text_place(const uint16_t *positions_2p, const uint16_t *positions_3p, uint32_t player)
{
	return video_text_named((game->cabinet_config & 1u) == 0u ? positions_2p[player] : positions_3p[player]);
}

/* Erases the player's HUD message lines. */
static void erase_player_message(void)
{
	const uint8_t *text = hud_message_blank_text_data;
	video_text_place text_position = player_text_place(hud_text_positions_2p, hud_text_positions_3p, current_object->player);

	erase_text_lines(&text, &text_position);
}

/* Spawns a skid dust cloud (skid_dust_animation, skid_dust_update) at the player's projected position
   and z, with the player's sprite priority bits. */
void spawn_skid_dust(void)
{
	struct object *dust = allocate_object();

	if (dust == NULL)
		return;
	dust->sprite_flags = 0x1000u;
	dust->sprite_palette = 0x8260u | (current_object->sprite_palette & 0x6000u);
	dust->animation_frame = 0u;
	dust->animation_speed = 3;
	dust->animation_timer = 3;
	dust->animation = skid_dust_animation_data;
	dust->sprite_frame = dust->animation->frames[0];
	dust->projected_x = current_object->projected_x;
	dust->projected_y = current_object->projected_y;
	dust->z = current_object->z;
	dust->sprite_offset_x = 0;
	dust->sprite_offset_y = 0;
	dust->handler = skid_dust_update;
}

/* Plays the skid dust's animation once, drawn meanwhile, then deletes it. */
void skid_dust_update(void)
{
	if (animate().wrapped)
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	queue_sprite();
}

/* Fills the player's three HUD sprite records (hud_gauge, hud_portrait, hud_ring_effect): the health
   gauge and the character's portrait, placed for 2 or 3 players by cabinet_config, and the ring sparkle
   beside the gauge; resets the HUD blink and stage_rings_shown. */
void player_hud_init(void)
{
	struct object *gauge = &current_player->hud_gauge_record;
	struct object *portrait = &current_player->hud_portrait_record;
	struct object *ring_effect = &current_player->hud_ring_effect_record;
	const bool two_players = (game->cabinet_config & 1u) == 0u;
	const struct hud_portrait_sprite *portrait_sprite = &hud_portrait_sprites[current_object->kind];
	const struct screen_point *position = NULL;

	current_player->hud_blink_on = 0u;
	current_player->stage_rings_shown = 0xFFFFu;
	current_player->hud_blink_timer = 30;

	gauge->sprite_flags = 0x900Au;
	gauge->sprite_frame = 0x89E0u;
	gauge->sprite_scale = sprite_frame_record_by_tile(gauge->sprite_frame)->address;
	gauge->hud_health_shown = current_object->health;
	position = two_players ? &hud_gauge_positions_2p[current_object->player] : &hud_gauge_positions_3p[current_object->player];
	gauge->screen_x = position->x;
	gauge->screen_y = position->y;
	gauge->sprite_palette = 0x88E0u;
	gauge->sprite_height = 8u;
	current_player->hud_gauge = gauge;
	gauge->animate_hud.anim = hud_gauge_hit_palettes_data;
	gauge->animate_hud.anim_delay = 3;
	gauge->animate_hud_frame = 0u;
	gauge->hud_anim_repeats = -1;
	gauge->hud_covered = 0;

	portrait->sprite_flags = 0x100Au;
	position = two_players ? &hud_portrait_positions_2p[current_object->player] : &hud_portrait_positions_3p[current_object->player];
	portrait->screen_x = position->x;
	portrait->screen_y = position->y;
	portrait->sprite_frame = portrait_sprite->frame;
	portrait->sprite_palette = portrait_sprite->palette;
	portrait->sprite_height = 10u;
	current_player->hud_portrait = portrait;
	portrait->animate_hud.anim_delay = 3;
	portrait->animate_hud_frame = 0u;
	portrait->hud_anim_repeats = -1;
	portrait->animate_hud.anim = character_table(hud_portrait_hurt_palettes_sonic_data, hud_portrait_hurt_palettes_ray_data, hud_portrait_hurt_palettes_mighty_data);

	ring_effect->sprite_flags = 0x1000u;
	ring_effect->sprite_palette = 0x1B0u;
	ring_effect->animate_hud.anim = (const void *)ring_sparkle_animation_data;
	ring_effect->animate_hud_frame = 0xFFu;
	ring_effect->animate_hud.anim_timer = 0;
	ring_effect->animate_hud.anim_delay = 2;
	ring_effect->screen_x = gauge->screen_x + 16;
	ring_effect->screen_y = gauge->screen_y;
	current_player->hud_ring_effect = ring_effect;
	current_player->unused_hud_byte = 0u;
	current_player->unused_hud_word = 0xFFFFu;
}

/* Sets the portrait's frame and palette for the player's character (kind), then player_hud_update. A
   player in play (not one waiting) first gets its HUD message lines erased and, with no game in
   progress, its "message erased" bit of stage_init_flags cleared. */
void player_hud_start(void)
{
	const struct hud_portrait_sprite *sprite = &hud_portrait_sprites[current_object->kind];
	struct object *portrait = current_player->hud_portrait;
	const uint8_t status = game->player_statuses[current_object->player];
	uint32_t message_erased = 0;

	portrait->sprite_frame = sprite->frame;
	portrait->sprite_palette = sprite->palette;
	if ((status & STATUS_IN_PLAY) != 0u && status != STATUS_WAITING)
	{
		erase_player_message();
		if (game->game_in_progress == 0u)
		{
			message_erased = current_object->player == 0u ? INIT_MESSAGE_1_ERASED
				: current_object->player == 1u ? INIT_MESSAGE_2_ERASED : INIT_MESSAGE_3_ERASED;
			game->stage_init_flags &= ~message_erased;
		}
	}
	player_hud_update();
}

/* Starts a palette or tile animation of a HUD record from its first step, 'repeats' times over. */
static void start_hud_animation(struct object *record, const void *animation, int8_t repeats)
{
	record->animate_hud.anim = animation;
	record->animate_hud_frame = 0u;
	record->animate_hud.anim_timer = 0;
	record->hud_anim_repeats = repeats;
}

/* One step of current_object's palette animation while it has repeats left. */
static void flash_hud_record(uint16_t *health_limit)
{
	if (current_object->hud_anim_repeats <= 0)
		return;
	if (animate_hud_palette(health_limit))
		current_object->hud_anim_repeats--;
}

/* The ring count under the gauge, in the character's colour. Returns what draw_hex_4 returns (see
   draw_play_hud). */
static uint16_t draw_ring_count(void)
{
	const uint16_t attribute = object_cursor->kind == CHARACTER_SONIC ? 0x800u : object_cursor->kind == CHARACTER_RAY ? 0xA00u : 0xC00u;
	const video_text_place place = player_text_place(hud_ring_count_positions_2p, hud_ring_count_positions_3p, object_cursor->player);

	return draw_hex_4(to_bcd(current_player->rings), attribute, place);
}

/* The HUD of a player in play: the gauge (2 x health wide), the portrait and the ring sparkle, flashing
   their palettes when health drops, rings come (PLAYER_FLAG_GOT_RING) or health is 8 or less, and the
   ring count. Returns what the player's next check_player_contacts takes as health_limit: what the
   drawing and the animations last left. */
static uint16_t draw_play_hud(void)
{
	struct object *gauge = current_player->hud_gauge;
	struct object *portrait = current_player->hud_portrait;
	const bool rings_came = (current_player->flags & PLAYER_FLAG_GOT_RING) != 0u;
	uint16_t health_limit = 0;

	current_object = portrait;
	/* the records start over after something else was shown */
	if (gauge->hud_covered != 0)
	{
		gauge->hud_covered = 0;
		gauge->hud_health_shown = object_cursor->health;
		gauge->hud_anim_repeats = 0;
		portrait->hud_anim_repeats = 0;
		gauge->sprite_palette = gauge->animate_hud.anim->steps[0];
		portrait->animate_hud.anim = kind_palettes(object_cursor->kind, hud_portrait_hurt_palettes_sonic_data, hud_portrait_hurt_palettes_ray_data, hud_portrait_hurt_palettes_mighty_data);
		portrait->sprite_palette = portrait->animate_hud.anim->steps[0];
	}
	current_player->flags &= ~PLAYER_FLAG_GOT_RING;
	if (rings_came)
	{
		start_hud_animation(gauge, hud_gauge_ring_palettes_data, 1);
		current_player->hud_ring_effect->hud_sparkle_state = 0;
	}
	else if (object_cursor->health < (int8_t)gauge->hud_health_shown)
	{
		start_hud_animation(gauge, hud_gauge_hit_palettes_data, 3);
		start_hud_animation(portrait, kind_palettes(object_cursor->kind, hud_portrait_hurt_palettes_sonic_data, hud_portrait_hurt_palettes_ray_data, hud_portrait_hurt_palettes_mighty_data), 3);
	}
	gauge->hud_health_shown = object_cursor->health;
	if (object_cursor->health <= 8 && gauge->hud_anim_repeats <= 0)
	{
		start_hud_animation(gauge, hud_gauge_low_health_palettes_data, 3);
		start_hud_animation(portrait, kind_palettes(object_cursor->kind, hud_portrait_low_health_palettes_sonic_data, hud_portrait_low_health_palettes_ray_data, hud_portrait_low_health_palettes_mighty_data), 3);
	}
	if (game->game_in_progress != 0u)
		health_limit = draw_ring_count();
	current_object = current_player->hud_ring_effect;
	if (current_object->hud_sparkle_state >= 0)
	{
		if (animate_hud_tiles(&health_limit))
			current_object->hud_sparkle_state = -1;
		queue_sprite_on_top();
	}
	current_object = current_player->hud_portrait;
	flash_hud_record(&health_limit);
	queue_sprite_on_top();
	current_object = current_player->hud_gauge;
	flash_hud_record(&health_limit);
	current_object->sprite_width = (uint8_t)object_cursor->health * 2u;
	if (current_object->sprite_width > 0)
	{
		current_object->sprite_width++;
		queue_sprite_on_top();
	}
	current_object = object_cursor;
	return health_limit;
}

/* Out of play: the start prompt while joining is open, else "no continue" printed once; during the
   ending nothing but the message erased. */
static void show_out_of_play_message(void)
{
	const uint8_t *text = hud_no_continue_text_data;
	video_text_place prompt_position = {0};

	if (game->current_game_mode == GAME_MODE_ENDING)
	{
		if (current_player->hud_message_shown != 0u)
		{
			current_player->hud_message_shown = 0u;
			erase_player_message();
		}
	}
	else if (game->joining_closed == 0u)
		draw_player_start_prompt();
	else if (current_player->hud_message_shown == 0u)
	{
		current_player->hud_message_shown = 0xFFu;
		erase_player_message();
		prompt_position = player_text_place(start_prompt_positions_2p, start_prompt_positions_3p, current_object->player);
		print_text_lines(&text, &prompt_position);
	}
}

/* Draws the player's HUD. In play: draw_play_hud; waiting the wait message blinks; out of play
   show_out_of_play_message. The gauge's hud_covered marks that something else was shown. Returns what
   the player's next check_player_contacts takes as health_limit (0 when the HUD was not drawn). */
uint16_t player_hud_update(void)
{
	const uint8_t status = game->player_statuses[current_object->player];
	const uint8_t state = current_player->state;

	if (status == STATUS_WAITING)
		blink_player_hud_message();
	else if (state == PLAYER_CONTINUE || state == PLAYER_GAME_OVER || state == PLAYER_CHOOSING_CHARACTER || state == PLAYER_OUT_OF_GAME || state == PLAYER_NOT_PLAYING)
		;
	else if (state == PLAYER_FINAL_STAGE)
	{
		if (current_player->hud_message_shown != 0u)
		{
			current_player->hud_message_shown = 0u;
			erase_player_message();
		}
	}
	else if (state == PLAYER_YOU_FAILED && game->game_mode_timer >= 60)
		;
	else if ((status & STATUS_IN_PLAY) != 0u || status == STATUS_LAST_HEALTH)
		return draw_play_hud();
	else
	{
		current_player->hud_gauge->hud_covered = -1;
		show_out_of_play_message();
		return 0u;
	}
	current_player->hud_gauge->hud_covered = -1;
	return 0u;
}

/* Every animate_hud.anim_delay frames puts the next palette of the list at animate_hud.anim into the HUD
   record's sprite_palette, starting over at its end. shown_index takes the index it showed; true when it
   started over. */
bool animate_hud_palette(uint16_t *shown_index)
{
	const struct hud_step_list *palettes = NULL;
	uint8_t index = 0;
	bool wrapped = false;

	if (current_object->animate_hud.anim_timer-- > 1)
		return false;
	current_object->animate_hud.anim_timer = current_object->animate_hud.anim_delay;
	palettes = current_object->animate_hud.anim;
	index = current_object->animate_hud_frame + 1u;
	if ((int8_t)palettes->last_index < (int8_t)index)
	{
		wrapped = true;
		index = 0u;
	}
	current_object->animate_hud_frame = index;
	current_object->sprite_palette = palettes->steps[index];
	*shown_index = index;
	return wrapped;
}

/* As animate_hud_palette for the sprite's frame; past the last one it goes back to index 0 without
   changing the frame. */
bool animate_hud_tiles(uint16_t *shown_index)
{
	const struct frame_animation *frames = NULL;
	uint8_t index = 0;
	bool wrapped = false;

	if (current_object->animate_hud.anim_timer-- > 1)
		return false;
	current_object->animate_hud.anim_timer = current_object->animate_hud.anim_delay;
	frames = (const struct frame_animation *)(const void *)current_object->animate_hud.anim;
	index = current_object->animate_hud_frame + 1u;
	if ((int8_t)index <= (int8_t)frames->last_frame)
		current_object->sprite_frame = frames->frames[index];
	else
	{
		wrapped = true;
		index = 0u;
	}
	current_object->animate_hud_frame = index;
	*shown_index = index;
	return wrapped;
}

/* Every 30 frames (hud_blink_timer) toggles hud_blink_on and prints or erases text at the player's HUD
   prompt position (hud_prompt_positions_2p/3p). */
void blink_player_hud_message(void)
{
	const uint8_t *text = hud_wait_text_data;
	video_text_place prompt_position = {0};

	if (current_player->hud_blink_timer-- > 1)
		return;
	current_player->hud_blink_timer = 30;
	current_player->hud_blink_on = ~current_player->hud_blink_on;
	prompt_position = player_text_place(hud_prompt_positions_2p, hud_prompt_positions_3p, current_object->player);
	if (current_player->hud_blink_on == 0u)
		erase_text_lines(&text, &prompt_position);
	else
		print_text_lines(&text, &prompt_position);
}

/* Unused: when stage_rings differs from stage_rings_shown, copies it there and draws it as two hex
   digits (draw_hex_2, attribute 0) at the player's hud_stage_rings_positions entry. */
void draw_player_stage_rings(void)
{
	if (current_player->stage_rings_shown == current_player->stage_rings)
		return;
	current_player->stage_rings_shown = current_player->stage_rings;
	draw_hex_2((uint8_t)current_player->stage_rings_shown, 0u, video_text_named(hud_stage_rings_positions[current_object->player]));
}

/* With no ridden_object yet, when the player's x is past 2784 or before 2656, spawns the object it will
   ride (ridden_object_start) at that x, y 3762, z 1328, and keeps it in ridden_object. */
void spawn_player_ride(void)
{
	struct object *ride = NULL;

	if (current_player->ridden_object != NULL)
		return;
	if (current_object->x_int > 2784)
		game->ride_start_x = 0xAE00000u;
	else if (current_object->x_int < 2656)
		game->ride_start_x = 0xA600000u;
	else
		return;
	ride = allocate_object();
	if (ride == NULL)
		return;
	ride->x = game->ride_start_x;
	ride->y = 0xEB20000;
	ride->z = 0x5300000;
	ride->handler = ridden_object_start;
	current_player->ridden_object = ride;
}

/* The joining player's character select (state PLAYER_CHOOSING_CHARACTER): the first frame starts the
   chooser and notes join_time (game_frames, reset when only one player counts as playing); each frame
   runs join_character_chooser_update, and it is over once the player's bit leaves
   players_in_join_chooser. */
void player_select_character(void)
{
	uint8_t chooser_bit = 0;
	uint8_t playing_count = 0;
	int i = 0;

	if (current_player->substate == 0u)
	{
		current_player->is_joining = 0xFFu;
		current_player->substate = 0xFFu;
		current_player->state = PLAYER_CHOOSING_CHARACTER;
		for (i = 0; i < 3; i++)
		{
			if ((game->player_statuses[i] & STATUS_IN_PLAY) != 0u || game->player_statuses[i] == STATUS_LAST_HEALTH || game->player_statuses[i] == STATUS_JOINING)
				playing_count++;
		}
		if (playing_count == 1u)
			game->game_frames = 0u;
		current_player->join_time = game->game_frames;
		start_join_character_chooser();
	}
	/* its argument is not read */
	join_character_chooser_update();
	chooser_bit = 1u << (current_object->player < 2u ? current_object->player : 2u);
	if ((game->players_in_join_chooser & chooser_bit) == 0u)
	{
		current_player->substate = 0u;
		current_player->is_joining = 0u;
	}
}

/* The ring tally's bonus for one player: health + 8 (at most max_health_by_setting for its
   joined_health_setting), rings + 2 x ring_tally_percent, and PLAYER_FLAG_GOT_RING, so the HUD flashes
   for rings. */
void give_result_bonus(struct player *player)
{
	struct object *avatar = player->object;
	const int8_t max_health = max_health_by_setting[player->joined_health_setting * 2u];

	avatar->health += 8;
	if (avatar->health > max_health)
		avatar->health = max_health;
	player->flags |= PLAYER_FLAG_GOT_RING;
	player->rings += game->ring_tally_percent * 2u;
}

/* Spawns the climb zone splash (climb_zone_effect_animation) at x 460, z 1228 and the player's y; its
   parent is the player's object. It starts in climb_zone_effect_start. */
void spawn_climb_zone_effect(void)
{
	struct object *splash = allocate_object();

	if (splash == NULL)
		return;
	splash->sprite_flags = 0x1000u;
	splash->sprite_palette = 0x9130u;
	splash->flags = 0u;
	splash->sprite_offset_x = 0;
	splash->sprite_offset_y = 0;
	splash->handler = climb_zone_effect_start;
	splash->animation = climb_zone_effect_animation_data;
	splash->animation_frame = 0u;
	splash->animation_speed = 3;
	splash->animation_timer = 0;
	splash->x = 0x1CC0000;
	splash->y = current_object->y;
	splash->z = 0x4CC0000;
	splash->parent = current_object;
}

/* Projects the climb zone splash and makes climb_zone_effect_update its handler, running it at once. */
void climb_zone_effect_start(void)
{
	project_object();
	current_object->handler = climb_zone_effect_update;
	climb_zone_effect_update();
}

/* The climb zone splash: deleted once its player (in parent) stops climbing or leaves the splash_zone;
   else it follows the player's y, animates and is drawn at depth screen_y + 40. */
void climb_zone_effect_update(void)
{
	const struct player *climbing_player = &game->players[current_object->parent->player];

	if (climbing_player->state != PLAYER_CLIMBING || climbing_player->splash_zone == 0u)
	{
		delete_current_object();
		return;
	}
	current_object->y = climbing_player->object->y;
	animate();
	project_object();
	queue_sprite_at_depth((uint16_t)(current_object->screen_y + 40));
}

/* Spawns the intro marker (frame 0xA0C0, intro_marker_animation), 80 above and 8 right of the player
   object, its parent; intro_marker_update runs it. */
void spawn_intro_marker(void)
{
	struct object *marker = allocate_object();

	if (marker == NULL)
		return;
	marker->sprite_flags = 0u;
	marker->sprite_frame = 0xA0C0u;
	marker->sprite_palette = 0xAB0u;
	marker->sprite_scale = 0x100;
	marker->flags = 0u;
	marker->sprite_offset_y = -80;
	marker->sprite_offset_x = 8;
	marker->handler = intro_marker_update;
	marker->animation = intro_marker_animation_data;
	marker->animation_frame = 0u;
	marker->animation_speed = 3;
	marker->animation_timer = 0;
	marker->parent = current_object;
}

/* Keeps the intro marker above its player (parent): the player's screen position plus its sprite
   offsets, the y one scaled by the player's sprite_scale, which it takes; animates; deleted once
   scene_step reaches 2. */
void intro_marker_update(void)
{
	const struct object *avatar = NULL;

	if ((int8_t)game->scene_step >= 2)
	{
		delete_current_object();
		return;
	}
	avatar = current_object->parent;
	current_object->screen_x = avatar->screen_x;
	current_object->screen_y = avatar->screen_y;
	current_object->sprite_scale = avatar->sprite_scale;
	current_object->screen_y += (current_object->sprite_offset_y * (uint16_t)current_object->sprite_scale) >> 8;
	current_object->screen_x += current_object->sprite_offset_x;
	animate();
	queue_sprite();
}

/* With setting_moving_seat on, turns the player's cabinet output on (players 1 and 2 have one) while a
   game is in progress and it is hurt or sinking, and off otherwise. */
void update_hurt_output(void)
{
	const uint8_t state = current_player->state;
	uint8_t outputs = 0, seat_bit = 0;

	if (game->setting_moving_seat == 0u || current_object->player == 2u)
		return;
	seat_bit = current_object->player == 0u ? 4u : 8u;
	outputs = platform_outputs() & ~seat_bit;
	if (game->game_in_progress != 0u && (state == PLAYER_HURT || state == PLAYER_TUMBLING || state == PLAYER_SWEPT_AWAY || state == PLAYER_STUCK_ON_OBJECT || state == PLAYER_SINKING))
		outputs |= seat_bit;
	platform_outputs_set(outputs);
}

/* Counts the frames scroll_position has not moved (stall_frames; never in stage 5). After two minutes of
   them (7200) the player loses all its health and is hurt. */
void check_player_stalled(void)
{
	if (game->stage == 5u || current_player->last_scroll != game->scroll_position)
	{
		current_player->last_scroll = game->scroll_position;
		current_player->stall_frames = 0;
		return;
	}
	current_player->stall_frames++;
	if (current_player->stall_frames >= 7200)
	{
		current_object->health = 0;
		current_player->state = PLAYER_HURT;
		current_player->substate = 0u;
	}
}
