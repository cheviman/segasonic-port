/**
 *    Name:        objects/intro.c
 *    Description: the scenes that start a game: stage 6's opening (the rushing ground, the giant machine head) and stage 7's how to play (the panel, the hands on the button and the trackball, the metal wall that rises and breaks)
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* Sets up stage 7's metal wall and its seven pieces (left half, shadow, floor cracks, four dust puffs, the
   last two starting at dust frame 3): a solid box, health 4, and with flipped set a mirrored sprite with
   another box; handler metal_wall_wait. */
void metal_wall_init(void)
{
	current_object->handler = metal_wall_wait;
	current_object->metal_wall.rise_limit = 3;
	current_object->sprite_palette = 0x8310u;
	current_object->hitbox_size_x = 108;
	current_object->hitbox_size_y = 56;
	current_object->hitbox_offset_x = -16;
	current_object->hitbox_offset_y = -48;
	current_object->hitbox_height = 76;
	current_object->kind = CONTACT_SOLID;
	current_object->health = 4;
	current_object->last_health = current_object->health;
	current_object->flags |= FLAG_BOX;
	if (current_object->flipped != 0u)
	{
		current_object->sprite_flags |= SPRITE_FLIP_X;
		current_object->hitbox_size_x = 53;
		current_object->hitbox_size_y = 111;
		current_object->hitbox_offset_x = -13;
		current_object->hitbox_offset_y = -96;
		current_object->hitbox_height = 76;
	}
	current_object = current_object->child;
	current_object->sprite_palette = 0x8310u;
	current_object->sprite_flags = object_cursor->sprite_flags;
	current_object = current_object->child;
	current_object->sprite_palette = 0x89B0u;
	current_object->sprite_flags = object_cursor->sprite_flags;
	current_object = current_object->child;
	current_object->sprite_palette = 0x89C0u;
	current_object->sprite_flags = object_cursor->sprite_flags;
	current_object = current_object->child;
	current_object->sprite_palette = 0x8260u;
	current_object->sprite_flags = object_cursor->sprite_flags;
	current_object = current_object->child;
	current_object->sprite_palette = 0x8260u;
	current_object->sprite_flags = object_cursor->sprite_flags;
	current_object = current_object->child;
	current_object->sprite_palette = 0x8260u;
	current_object->metal_wall_dust_puff.frame = 3u;
	current_object->sprite_flags = object_cursor->sprite_flags;
	current_object = current_object->child;
	current_object->sprite_palette = 0x8260u;
	current_object->metal_wall_dust_puff.frame = 3u;
	current_object->sprite_flags = object_cursor->sprite_flags;
}

/* The metal wall waiting in the floor: measures the nearest player from 16 right of and below its place;
   within 128 it starts the dust (20 frames) and rises (metal_wall_rise), else it runs metal_wall_update as
   it is. */
void metal_wall_wait(void)
{
	current_object->projected_x += 16;
	current_object->projected_y_int += 16;
	face_nearest_player(0u);
	current_object->projected_x -= 16;
	current_object->projected_y_int -= 16;
	if (game->nearest_player_distance > 128)
	{
		metal_wall_update();
		return;
	}
	current_object->metal_wall.dust_timer = 20;
	current_object->handler = metal_wall_rise;
	metal_wall_rise();
}

/* Raises the metal wall out of the floor: frame_index steps through frames 0-4, one every 4 frames, then
   rise_limit = 7 and the handler becomes metal_wall_update. Runs metal_wall_update every frame. */
void metal_wall_rise(void)
{
	if (current_object->metal_wall.frame_count++ > 2)
	{
		current_object->metal_wall.frame_count = 0;
		current_object->metal_wall.frame_index++;
		if (current_object->metal_wall.rise_limit < current_object->metal_wall.frame_index)
		{
			current_object->metal_wall.rise_limit = 7;
			current_object->handler = metal_wall_update;
		}
	}
	metal_wall_update();
}

/* The risen metal wall. When health drops: frame_index from metal_wall_damage_frames, a hop if it lost more
   than 1, debris by the health lost in all and a 2-pixel nudge in x that move_object_projected undoes; at 0
   it scatters ring_count rings and becomes metal_wall_broken. Moves, lands, touchable while health remains;
   drawn. */
void metal_wall_update(void)
{
	if (current_object->health <= 0)
	{
		current_object->health = 0;
		current_object->handler = metal_wall_broken;
		if (current_object->wall_ring_count != 0u)
			scatter_rings_random(current_object->wall_ring_count);
	}
	const uint8_t health = current_object->health;
	const uint8_t last_health = current_object->last_health;
	if (health != last_health)
	{
		current_object->last_health = current_object->health;
		current_object->metal_wall.frame_index = metal_wall_damage_frames[health];
		if ((int8_t)(last_health - health) > 1)
			current_object->z -= 0x16000u;
		current_object->screen_x += 2u;
		const int32_t debris_count = (4 - current_object->spawn_arg_1) * 2;
		if (debris_count > 0)
			spawn_debris(debris_count);
	}
	if (delete_if_off_screen())
		return;
	move_object_projected();
	fall_to_floor();
	if (current_object->health != 0)
		add_to_touchable_list();
	metal_wall_draw();
}

/* The broken metal wall: removed once off screen, else placed on screen
   (update_screen_position_no_offset) and drawn (metal_wall_draw). */
void metal_wall_broken(void)
{
	if (delete_if_off_screen())
		return;
	update_screen_position_no_offset();
	metal_wall_draw();
}

/* Draws the metal wall: its sprite by frame_index (metal_wall_sprites) just behind its floor point (under
   everything once broken); the left half, shadow and floor cracks from metal_wall_part_tables (mirrored
   offsets when flipped); and while dust_timer counts down, every other frame, four dust puffs, two at its
   base and two above them. */
void metal_wall_draw(void)
{
	current_object->sprite_frame = metal_wall_sprites[(uint8_t)current_object->metal_wall.frame_index];
	if (current_object->health == 0)
		queue_sprite_in_bucket(254);
	else
		queue_sprite_at_depth((uint16_t)(current_object->screen_y - 20u));

	/* the floor cracks, the shadow and the left half, each the child of the one before */
	const uint32_t flip_offset = object_cursor->flipped << 4;
	for (int part = 2; part >= 0; part--)
	{
		current_object = current_object->child;
		const int32_t frame_index = object_cursor->metal_wall.frame_index;
		const struct metal_wall_part_offset *offset = record_at(data_link(metal_wall_part_tables[part + 3]), (uint8_t)(frame_index * 2u) + flip_offset);
		current_object->screen_x = object_cursor->screen_x + offset->dx;
		current_object->screen_y = object_cursor->screen_y + offset->dy;
		const uint16_t *sprites = data_link(metal_wall_part_tables[part]);
		current_object->sprite_frame = sprites[(uint8_t)frame_index];
		if (part == 1)
			queue_sprite_in_bucket(254);
		else if (part == 0)
			queue_sprite_in_bucket(255);
		else if (object_cursor->health == 0)
			queue_sprite_in_bucket(254);
		else
			queue_sprite_at_depth((uint16_t)(current_object->screen_y - 32u));
	}

	if (object_cursor->metal_wall.dust_timer == 0u)
		return;
	object_cursor->metal_wall.dust_timer--;
	if ((object_cursor->metal_wall.dust_timer & 1u) == 0u)
		return;
	/* four dust puffs, left and right: two at the base, then two that start higher and sink as they age */
	for (int puff = 0; puff < 4; puff++)
	{
		const bool right = (puff & 1) != 0;

		current_object = current_object->child;
		int16_t dust_frame = current_object->metal_wall_dust_puff.frame + 1u;
		if (dust_frame > 7)
			dust_frame = 0;
		current_object->metal_wall_dust_puff.frame = dust_frame;
		current_object->sprite_frame = metal_wall_dust_sprites[(right ? 8u : 0u) + current_object->metal_wall_dust_puff.frame];
		const uint16_t lift = puff >= 2 ? 32u - (current_object->metal_wall_dust_puff.frame << 2) : 0u;
		current_object->screen_x = object_cursor->screen_x + (right ? 44 : -8);
		current_object->screen_y = object_cursor->screen_y + 6 - lift;
		queue_sprite_at_depth((uint16_t)(current_object->screen_y + lift - 20u));
	}
}

/* Sets up stage 7's how-to-play hand over the button: a multi-part sprite on the screen, with next_press at
   the first pair of how_to_play_button_presses; handler how_to_play_button_hand_update. */
void how_to_play_button_hand_start(void)
{
	current_object->sprite_flags = VIDEO_SPRITE_PARTS_UNZOOMED;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->handler = how_to_play_button_hand_update;
	current_object->part_list = how_to_play_button_hand_parts_data;
	current_object->animation = how_to_play_button_hand_animation_data;
	current_object->animation_frame = 0u;
	current_object->how_to_play_button_hand.next_press = how_to_play_button_presses_data;
	current_object->screen_x = 66;
	current_object->screen_y = 181;
}

/* Stage 7's hand on the button, removed once stage is not 7. When game_mode_timer reaches the time of
   next_press's pair it sets that animation frame and steps it, then moves to the next pair; at 200 it opens
   message box kind 12. */
void CONSOLE_ORIGINAL(how_to_play_button_hand_update)(void)
{
	if (game->stage != 7u)
	{
		delete_current_object();
		return;
	}
	if (game->game_mode_timer == 200)
		spawn_message_box(160, 124, 12, 300);
	const struct how_to_play_button_press *press = current_object->how_to_play_button_hand.next_press;
	if ((uint16_t)game->game_mode_timer == press->press_time)
	{
		current_object->animation_frame = press->frame;
		current_object->how_to_play_button_hand.next_press = press + 1;
		animate_part_list_step();
	}
	queue_sprite_at_depth(238);
}

/* how_to_play_trackball_hand.step */
enum
{
	HAND_RUB = 0,
	HAND_REST = 1,
	HAND_RETURN = 2,
	HAND_RUB_AGAIN = 3
};

/* Sets up stage 7's hand on the trackball (projected_x keeps its x, the hand's rest point), and as its child
   a piece for the ball, 56 left of and 8 above it, which turns every 4 frames. */
void how_to_play_trackball_hand_start(void)
{
	current_object->sprite_flags = VIDEO_SPRITE_UNZOOMED;
	current_object->sprite_frame = 0x71C8u;
	current_object->sprite_palette = 0x8530u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->handler = how_to_play_trackball_hand_update;
	current_object->how_to_play_trackball_hand.step = 0u;
	current_object->screen_x = 251;
	current_object->screen_y = 179;
	current_object->how_to_play_trackball_hand.rest_x = current_object->screen_x;
	current_object->animation = how_to_play_trackball_animation_data;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 4;
	current_object->animation_timer = 0;
	current_object->child = NULL;
	struct object *ball = allocate_piece();
	if (ball != NULL)
	{
		ball->sprite_flags = VIDEO_SPRITE_UNZOOMED;
		ball->sprite_frame = 0x71C0u;
		ball->sprite_palette = 0x8550u;
		ball->screen_x = current_object->screen_x - 56;
		ball->screen_y = current_object->screen_y - 8;
		current_object->child = ball;
	}
}

/* Stage 7's hand on the trackball, removed with the ball once stage is not 7. From game_mode_timer 50 it
   rubs the ball (down-left to 32 left of its rest, 8 frames' rest, back) while the ball turns. At timer 10
   it lights up until 190 and opens message boxes kinds 13 and 11; from 32 the scroll runs at speed 16. */
void CONSOLE_ORIGINAL(how_to_play_trackball_hand_update)(void)
{
	if (game->stage != 7u)
	{
		struct object *ball = current_object->child;

		if (ball != NULL)
			free_piece(ball);
		delete_current_object();
		return;
	}
	if (game->game_mode_timer >= 50)
	{
		switch (current_object->how_to_play_trackball_hand.step)
		{
		case HAND_RUB:
		case HAND_RUB_AGAIN:
			current_object->screen_x -= 10;
			current_object->screen_y += 10;
			if ((int16_t)(current_object->screen_x - current_object->how_to_play_trackball_hand.rest_x) <= -32)
			{
				current_object->how_to_play_trackball_hand.step++;
				current_object->how_to_play_trackball_hand.pause_timer = 8;
			}
			break;
		case HAND_REST:
			if (current_object->how_to_play_trackball_hand.pause_timer-- <= 1)
				current_object->how_to_play_trackball_hand.step++;
			break;
		case HAND_RETURN:
			current_object->screen_x += 4u;
			current_object->screen_y -= 4u;
			if (current_object->how_to_play_trackball_hand.rest_x <= current_object->screen_x)
				current_object->how_to_play_trackball_hand.step = HAND_RUB;
			break;
		}
	}
	if (game->game_mode_timer == 10)
	{
		current_object->sprite_palette = 0x8760u;
		spawn_message_box(64, 48, 13, 480);
		spawn_message_box(160, 124, 11, 180);
	}
	else if (game->game_mode_timer == 190)
		current_object->sprite_palette = 0x8530u;
	if (game->game_mode_timer >= 32)
	{
		game->scroll_mode = SCROLL_AT_SPEED;
		game->scroll_speed = 16;
	}
	queue_sprite_at_depth(238);

	/* the ball: it turns while the hand rubs it, and lights up with the hand */
	current_object = current_object->child;
	if (current_object == NULL)
		return;
	if (game->game_mode_timer >= 50 && object_cursor->animation_timer-- <= 1)
	{
		object_cursor->animation_timer = object_cursor->animation_speed;
		const struct frame_animation *animation = object_cursor->animation;
		uint8_t next_frame = object_cursor->animation_frame + 1u;
		if ((int8_t)animation->last_frame < (int8_t)next_frame)
			next_frame = 0u;
		object_cursor->animation_frame = next_frame;
		current_object->sprite_frame = animation->frames[next_frame];
	}
	current_object->sprite_palette = object_cursor->sprite_palette == 0x8760u ? 0x8750u : 0x8550u;
	queue_sprite_at_depth(237);
}

/* Sets up stage 7's control panel strip at screen 0, 136 and shows it: handler how_to_play_panel_show. */
void how_to_play_panel_start(void)
{
	current_object->sprite_flags = VIDEO_SPRITE_UNZOOMED | SPRITE_ANCHOR_HANGING;
	current_object->sprite_frame = 0x71F0u;
	current_object->sprite_palette = 0x8780u;
	current_object->screen_x = 0;
	current_object->screen_y = 136;
	current_object->handler = how_to_play_panel_show;
	how_to_play_panel_show();
}

/* Stage 7's control panel strip: shown while stage is 7, removed otherwise. */
void how_to_play_panel_show(void)
{
	if (game->stage == 7u)
	{
		queue_sprite_at_depth(236);
		return;
	}
	delete_current_object();
}

/* How far the ground of stage 6's opening is shaken this frame: stage_06_shake, up
   (stage_06_shake_sign negative) or down. */
static int16_t stage_06_shake_offset(void)
{
	const uint16_t offset = game->stage_06_shake >> 8;

	return game->stage_06_shake_sign < 0 ? -offset : offset;
}

/* Sets up stage 6's opening ground rushing toward the viewer: opening_ground_animation, a step every frame,
   at screen 160, 184; handler opening_ground_run. */
void opening_ground_start(void)
{
	current_object->sprite_flags = VIDEO_SPRITE_UNZOOMED;
	current_object->sprite_palette = 0x9120u;
	current_object->flags = 0u;
	current_object->speed_y = 0;
	current_object->handler = opening_ground_run;
	current_object->x = 0xA00000;
	current_object->y = 0xB80000;
	current_object->animation_frame = 0u;
	current_object->animation = opening_ground_animation_data;
	current_object->animation_timer = 0;
	current_object->animation_speed = 1;
}

/* Stage 6's rushing ground: removed once scene_step reaches 2; moves by speed_y, shows at its x/y shaken up
   or down by stage_06_shake, and animates. */
void opening_ground_run(void)
{
	if ((int8_t)game->scene_step >= 2)
	{
		delete_current_object();
		return;
	}
	current_object->y += current_object->speed_y;
	current_object->screen_x = current_object->x_int;
	current_object->screen_y = current_object->y_int;
	current_object->screen_y += stage_06_shake_offset();
	animate();
	queue_sprite_at_depth(32);
}

/* opening_machine.phase */
enum
{
	MACHINE_LEAP_IN = 0,
	MACHINE_APPROACH = 1,
	MACHINE_LUNGE = 2,
	MACHINE_SHOW_MOUTH = 3,
	MACHINE_ENGULF = 4,
	MACHINE_HOLD = 5,
	MACHINE_LEAP_IN_AGAIN = 6
};

/* Sets up stage 6's opening machine: its handler, opening_machine_update (run at once), sets it up for the
   current scene_step. */
void opening_machine_start(void)
{
	current_object->opening_machine.scene_step_seen = 0xFFu;
	current_object->handler = opening_machine_update;
	opening_machine_update();
}

/* The giant head at the start of scene steps 0, 1 and 4: at full size, below the screen, leaping in. */
static void opening_machine_set_up_head(void)
{
	current_object->sprite_flags = VIDEO_SPRITE_PARTS;
	current_object->opening_machine.zoom = 0xC00000;
	current_object->sprite_scale = current_object->opening_machine.zoom >> 16u;
	current_object->opening_machine.zoom_speed = 0x8000;
	current_object->flags = 0u;
	current_object->opening_machine.phase = MACHINE_LEAP_IN;
	current_object->speed_y = -0xC0000;
	current_object->x = 0xA00000;
	current_object->y = 0xF80000;
	current_object->animation_frame = 0u;
	current_object->animation = opening_machine_leap_animation_data;
	current_object->animation_timer = 0;
	current_object->animation_speed = 2;
	game->opening_machine_object = current_object;
}

/* The head's frame: its phase, then drawn, shaken with the ground. */
static void opening_machine_run_head(void)
{
	current_object->opening_machine.draw_depth = current_object->screen_y;
	switch (current_object->opening_machine.phase)
	{
	case MACHINE_LEAP_IN:
	case MACHINE_LEAP_IN_AGAIN:
		opening_machine_leap_in();
		break;
	case MACHINE_APPROACH:
		opening_machine_approach();
		break;
	case MACHINE_LUNGE:
		opening_machine_lunge();
		break;
	case MACHINE_SHOW_MOUTH:
		opening_machine_show_mouth();
		break;
	case MACHINE_ENGULF:
		opening_machine_engulf();
		break;
	case MACHINE_HOLD:
		opening_machine_hold();
		break;
	}
	current_object->screen_x = current_object->x_int;
	current_object->screen_y = current_object->y_int;
	current_object->screen_y += stage_06_shake_offset();
	if (current_object->opening_machine.phase < MACHINE_SHOW_MOUTH)
		animate_part_list();
	queue_sprite_at_depth(current_object->opening_machine.draw_depth);
}

/* The machine far off at the start of scene step 2, with its shadow when a piece is free. */
static void opening_machine_set_up_fly_away(void)
{
	current_object->sprite_flags = VIDEO_SPRITE_PARTS;
	current_object->opening_machine.zoom = 0;
	current_object->flags = 0u;
	current_object->y = -0x600000;
	current_object->animation_frame = 0u;
	current_object->animation = opening_machine_fly_away_animation_data;
	current_object->animation_timer = 0;
	current_object->animation_speed = 2;
	current_object->child = NULL;
	struct object *shadow = allocate_piece();
	if (shadow != NULL)
	{
		shadow->sprite_flags = 0u;
		shadow->sprite_frame = 0x7078u;
		shadow->sprite_palette = 0x87A0u;
		shadow->sprite_width = 0;
		shadow->sprite_height = 24;
		current_object->child = shadow;
	}
}

/* The machine flying away into the distance, smaller every frame, with its shadow. */
static void opening_machine_fly_away(void)
{
	current_object->opening_machine.zoom += 2u;
	current_object->sprite_scale = divide_s32(0x4000u, current_object->opening_machine.zoom + 16u);
	current_object->y += 0x10000u;
	current_object->screen_y = ((current_object->y_int * (uint16_t)current_object->sprite_scale) >> 10) + 184;
	animate_part_list();
	queue_sprite();
	draw_opening_machine_shadow();
}

/* Stage 6's opening machine, set up again on entering scene_step 0, 1, 2 or 4. In steps 0, 1 and 4 it is
   the giant head, whose phase runs (leap in, approach, lunge, mouth, engulf, hold); in steps 2 and 3 it
   flies off into the distance. */
void opening_machine_update(void)
{
	switch (game->scene_step)
	{
	case 0:
	case 1:
	case 4:
		if (current_object->opening_machine.scene_step_seen != game->scene_step)
		{
			current_object->opening_machine.scene_step_seen = game->scene_step;
			opening_machine_set_up_head();
		}
		opening_machine_run_head();
		return;
	case 2:
	case 3:
		if (current_object->opening_machine.scene_step_seen != game->scene_step)
		{
			current_object->opening_machine.scene_step_seen = game->scene_step;
			if (current_object->opening_machine.scene_step_seen == 2u)
				opening_machine_set_up_fly_away();
		}
		opening_machine_fly_away();
		return;
	}
}

/* The opening machine leaps in from below: from scene_timer 60 it moves by speed_y under gravity (drawn
   behind while going up); landing at y 99 it starts the shake, the landed animation and sound 10, and
   moves to the next phase. */
void opening_machine_leap_in(void)
{
	if (current_object->speed_y_int < 0)
		current_object->opening_machine.draw_depth = 16;
	if (game->scene_timer >= 60)
	{
		current_object->speed_y += 0x6000u;
		current_object->y += current_object->speed_y;
		if (current_object->speed_y_int >= 0 && current_object->y_int >= 99)
		{
			current_object->y = 0x630000;
			game->stage_06_shake = 0x800u;
			game->stage_06_shake_sign = 0;
			current_object->animation_frame = 0u;
			current_object->animation = opening_machine_landed_animation_data;
			current_object->animation_timer = 0;
			current_object->animation_speed = 2;
			play_sound(SOUND_BLAST);
			current_object->opening_machine.phase++;
		}
	}
}

/* The landed opening machine comes closer: it grows by zoom_speed a frame while the landing shake dies out,
   flipping up and down every frame; the next phase once scene_timer passes 192. */
void opening_machine_approach(void)
{
	if (game->stage_06_shake != 0u)
	{
		if ((int16_t)game->stage_06_shake < 0x80)
			game->stage_06_shake = 0u;
		else
			game->stage_06_shake -= 0x80u;
		game->stage_06_shake_sign = ~game->stage_06_shake_sign;
	}
	current_object->opening_machine.zoom += current_object->opening_machine.zoom_speed;
	current_object->sprite_scale = current_object->opening_machine.zoom >> 16u;
	if (game->scene_timer > 192)
		current_object->opening_machine.phase++;
}

/* The opening machine lunges at the viewer: it grows faster every frame, moves up once it is big, and goes
   to the next phase when it is bigger still. */
void opening_machine_lunge(void)
{
	current_object->opening_machine.zoom_speed += 0x1000u;
	current_object->opening_machine.zoom += current_object->opening_machine.zoom_speed;
	current_object->sprite_scale = current_object->opening_machine.zoom >> 16u;
	if (current_object->sprite_scale >= 0x1B3)
		current_object->y -= 0xE000u;
	if ((current_object->opening_machine.zoom >> 16u) >= 0x32B)
		current_object->opening_machine.phase++;
}

/* Turns the machine's multi-part sprite into the single sprite of its open jaws, moved down by 30 pixels
   times the zoom, and goes straight on to the next phase, opening_machine_engulf. */
void opening_machine_show_mouth(void)
{
	current_object->opening_machine.phase++;
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = 0x7198u;
	current_object->sprite_palette = 0x8510u;
	current_object->y += ((uint16_t)current_object->sprite_scale * 30u) << 8;
	opening_machine_engulf();
}

/* The machine's open jaws swallow the screen: it grows ever faster; at zoom 1456 the next phase
   (opening_machine_hold) and a black palette. */
void opening_machine_engulf(void)
{
	current_object->opening_machine.zoom_speed += 0x10000u;
	current_object->opening_machine.zoom += current_object->opening_machine.zoom_speed;
	current_object->sprite_scale = current_object->opening_machine.zoom >> 16u;
	if ((current_object->opening_machine.zoom >> 16u) >= 0x5B0)
	{
		current_object->opening_machine.phase++;
		current_object->sprite_palette = 0x87A0u;
	}
	opening_machine_hold();
}

/* The opening machine's last phase: the machine stays as opening_machine_engulf left it, still drawn by
   opening_machine_update. */
void opening_machine_hold(void)
{
}

/* Places the opening machine's shadow, its child, as the machine flies away: the shadow's sprite_width and
   sprite_height hold its x and y offsets, scaled by the machine's sprite_scale; same scale, sorted 16
   behind the machine. */
void draw_opening_machine_shadow(void)
{
	current_object = current_object->child;
	const uint32_t sprite_scale = (uint16_t)object_cursor->sprite_scale;
	current_object->screen_x = ((int32_t)(current_object->sprite_width * sprite_scale) >> 8) + object_cursor->screen_x;
	const uint16_t scaled_dy = (int32_t)(current_object->sprite_height * sprite_scale) >> 8;
	current_object->screen_y = object_cursor->screen_y;
	current_object->screen_y += scaled_dy;
	current_object->sprite_scale = object_cursor->sprite_scale;
	queue_sprite_at_depth((uint16_t)(object_cursor->screen_y - 16u));
}
