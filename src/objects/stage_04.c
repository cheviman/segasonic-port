/**
 *    Name:        objects/stage_04.c
 *    Description: stage 4's objects: the vines, the catapults, arrow boards, pebbles, the propped board, boulders, the door wall at the start and the rollers behind it, the fireball emitter and the bouncing fireballs, the electric fence and the flame machine at the end
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* game->flame_machine_flags: a bit named for an arm or a cannon is number 0's, number 1's is the next one up */
#define MACHINE_BUILT 0x2u /* nothing reads it */
#define CANNON_FIRE 0x4u
#define ARM_ACTIVE 0x10u
#define ARM_SWAYING 0x40u
#define ARMS_DROP_DISCS 0x200u
#define ARM_TAKE_DISC 0x400u
#define MACHINE_FLASHING 0x1000u
#define MACHINE_DESTROYED 0x100000u

/* step frame of the current object's animation, placed around its anchor */
static void catapult_show_frame(uint32_t frame)
{
	set_step_around_anchor(frame, (const struct animation_step *)(current_object->animation + 1));
}

/* the current arm's bit of a pair in flame_machine_flags: arm 0's bit given, arm 1's the next one up */
static uint32_t flame_machine_arm_bit(uint32_t arm_0_bit)
{
	return arm_0_bit << current_object->flame_machine_arm.arm_index;
}

/* Sets up a vine: segment_count - 1 pieces, then the bar, a two-part object (vine_bar_update, its part
   the shadow) chained after them, the vine itself being the chain's first link; speed = phase_step *
   65536, base_x = x, depth_offset = segment_count * 8, floor_z = z; then vine_swing. */
void vine_init(void)
{
	struct object *last = NULL;
	struct object *first_piece = NULL, *bar = NULL, *piece = NULL, *last_link = NULL;

	current_object->flags = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->vine_swing.phase = 0x3FF;
	current_object->vine_swing.base_x = current_object->x;
	current_object->speed = current_object->phase_step << 16;
	/* the number of segments and a count of those still to do */
	current_object->vine_swing.segments = current_object->segment_count;
	current_object->vine_swing.segments_left = current_object->vine_swing.segments;
	current_object->vine_swing.depth_offset = current_object->vine_swing.segments * 8;
	game->spawn_count = current_object->vine_swing.segments - 1;
	first_piece = add_pieces_to_current_object();
	if (first_piece == NULL)
		return;
	last = first_piece;
	game->spawn_count = 2u;
	bar = spawn_object_with_pieces(&last);
	if (bar == NULL)
		return;
	first_piece->child = bar;
	bar->parent = first_piece;
	bar->vine_bar.vine = object_cursor;
	bar->hitbox_size_x = 20u;
	bar->hitbox_height = 8u;
	bar->kind = CONTACT_VINE;
	bar->vine_bar.anchor_z = object_cursor->z_int;
	bar->handler = vine_bar_update;
	bar = bar->child;
	bar->sprite_scale = 0x100;
	bar->sprite_frame = 0x5D90u;
	bar->sprite_palette = 0x7A0u;
	bar->sprite_flags = 8u;
	current_object->handler = vine_swing;
	last_link = current_object;
	piece = current_object->child;
	for (current_object->vine_swing.segments_left = current_object->vine_swing.segments; current_object->vine_swing.segments_left != 0u; current_object->vine_swing.segments_left--)
	{
		piece->projected_y = object_cursor->projected_y;
		piece->sprite_flags = 0u;
		piece->sprite_palette = 0x8350u;
		piece->sprite_frame = 0x6E68u;
		last_link->child = piece;
		piece->parent = last_link;
		last_link = piece;
		piece = piece->child;
	}
	last_link->sprite_frame = 0x6E70u;
	last_link->sprite_palette = 0x10E0u;
	current_object->floor_z = current_object->z;
	project_object();
}

/* Swings the vine: its phase grows by speed, the curl = sine_table[phase] *
   curl_scale; each segment steps 24 * the sine and cosine of an angle growing by the curl in x and z,
   leaving the vine's x and z at the tip. holding is 0 only at phase 159-272 without
   vines_hold_players. Deleted 512 pixels left or right of the screen's origin, letting held players go. */
void vine_swing(void)
{
	bool in_front = false;

	current_object->vine_swing.holding = 1u;
	if (game->vines_hold_players == 0u && current_object->vine_swing.phase_int >= 159 && current_object->vine_swing.phase_int <= 272)
		current_object->vine_swing.holding = 0u;
	if (current_object->screen_x >= 512 || current_object->screen_x <= -512)
	{
		delete_object_and_children();
		game->vines_hold_players = 0xFFu;
		return;
	}
	current_object->vine_swing.phase += current_object->speed;
	current_object->vine_swing.phase_int &= 0x3FF;
	current_object->vine_swing.curl = sine_table[current_object->vine_swing.phase_int] * current_object->curl_scale;
	current_object->z = current_object->floor_z;
	update_screen_position();
	/* the segments draw in front of everything while the tip's angle of the frame before points this way */
	in_front = object_cursor->vine_swing.segment_angle_int >= 0x100 && object_cursor->vine_swing.segment_angle_int < 0x300;
	current_object->vine_swing.segment_angle = 0u;
	current_object->x = current_object->vine_swing.base_x;
	object_cursor->vine_swing.segment_angle += object_cursor->vine_swing.curl;
	current_object->vine_swing.segments_left = current_object->vine_swing.segments;
	for (; object_cursor->vine_swing.segments_left != 0u; object_cursor->vine_swing.segments_left--)
	{
		uint32_t angle = 0, point_x = 0, point_y = 0;

		current_object = current_object->child;
		object_cursor->vine_swing.segment_angle += object_cursor->vine_swing.curl;
		object_cursor->vine_swing.segment_angle &= 0x3FFFFFFu;
		angle = object_cursor->vine_swing.segment_angle >> 16;
		object_cursor->x += sine_table[angle] * 24;
		point_x = object_cursor->x;
		object_cursor->z += cosine_table[angle] * 24;
		point_y = object_cursor->y;
		project_point(object_cursor->z, &point_x, &point_y);
		current_object->screen_x = point_x;
		current_object->screen_y = point_y;
		if (in_front)
			queue_sprite_in_bucket(0u);
		else
			queue_sprite_at_depth(object_cursor->screen_y - (object_cursor->x_int - object_cursor->vine_swing.base_x_int) + object_cursor->vine_swing.depth_offset);
	}
}

/* The bar at the vine's tip: the vine's x, y, z and holding, moved to match where vine_swing drew it;
   touchable and in the rider list (players jumping into it are held until holding is 0), its height
   reaching its floor (up to 80). Its shadow while on a platform; "CATCH!!" while
   holding is 1 over a floor. */
void vine_bar_update(void)
{
	uint8_t height = 0;
	int16_t drawn_x = 0, drawn_y = 0;
	const struct object *vine = NULL;

	current_object->vine_bar.holding = current_object->vine_bar.vine->vine_swing.holding;
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u && current_object->floor_z_int < 2048)
	{
		current_object = object_cursor->child;
		current_object->screen_x = object_cursor->screen_x;
		current_object->screen_y = object_cursor->screen_y + object_cursor->floor_z_int - object_cursor->z_int;
		queue_sprite();
		current_object = object_cursor;
	}
	vine = current_object->vine_bar.vine;
	current_object->x = vine->x;
	current_object->y = vine->y;
	current_object->z = vine->z;
	drawn_x = current_object->screen_x;
	drawn_y = current_object->screen_y;
	project_object();
	current_object->projected_x += drawn_x - current_object->screen_x;
	current_object->projected_y_int += drawn_y - current_object->screen_y;
	unproject_object();
	height = (object_cursor->floor_z_int - object_cursor->z_int) & 0x7F;
	if (height > 80)
	{
		object_cursor->hitbox_centre_y = 0;
		object_cursor->hitbox_height = 8u;
	}
	else
	{
		object_cursor->hitbox_centre_y = height;
		object_cursor->hitbox_height = height;
	}
	current_object->health = 127;
	add_to_touchable_list();
	add_to_rider_list();
	current_object = object_cursor;
	if (current_object->floor_z_int < 2048 && current_object->vine_bar.vine->vine_swing.holding == 1u)
		spawn_sign(current_object->x_int, current_object->y_int, 7u, current_object->z_int + 20);
}

/* The invisible scroll stop at the vines: sets vines_hold_players, so held players cannot let go of the
   bars, and starts vine_scroll_stop_wait. */
void vine_scroll_stop_init(void)
{
	game->vines_hold_players = 1u;
	current_object->handler = vine_scroll_stop_wait;
	vine_scroll_stop_wait();
}

/* Stops the scroll once scroll_position reaches spawn_arg_1 and goes on to vine_scroll_stop_hold.
   Before that position it already runs vine_scroll_stop_hold every frame, which can restart the scroll
   and skip the stop. */
void vine_scroll_stop_wait(void)
{
	if ((int16_t)game->scroll_position >= (int16_t)current_object->spawn_arg_1)
	{
		game->scroll_mode = SCROLL_STOPPED;
		game->saved_scroll_mode = SCROLL_STOPPED;
		current_object->handler = vine_scroll_stop_hold;
	}
	vine_scroll_stop_hold();
}

/* Restarts the scroll (scroll_speed 8) and goes on to vine_scroll_stop_end once every player's object is
   out of play, held on a bar or at x_int -288 or more; until then it runs vine_scroll_stop_end's check. */
void vine_scroll_stop_hold(void)
{
	int player = 0;

	for (player = 2; player >= 0; player--)
	{
		const struct object *object = game->players[player].object;

		if ((object->flags & FLAG_OUT_OF_PLAY) == 0u && (object->flags & FLAG_HELD) == 0u && object->x_int < -288)
		{
			vine_scroll_stop_end();
			return;
		}
	}
	game->scroll_mode = SCROLL_AT_SPEED;
	game->saved_scroll_mode = SCROLL_AT_SPEED;
	game->scroll_speed = 8u;
	current_object->handler = vine_scroll_stop_end;
	vine_scroll_stop_end();
}

/* Once scroll_position passes spawn_arg_2: the camera follows the players, held players can let go of the
   vines and the stop object deletes itself. */
void vine_scroll_stop_end(void)
{
	if ((int16_t)current_object->spawn_arg_2 < (int16_t)game->scroll_position)
	{
		game->scroll_mode = SCROLL_FOLLOW_PLAYERS;
		game->saved_scroll_mode = SCROLL_FOLLOW_PLAYERS;
		game->vines_hold_players = 0u;
		delete_object_and_children();
	}
}

/* the box's own parts: its floor piece, the capsule's two pieces and shadow. current_object is left on the
   last one, which is returned */
static struct object *flame_machine_set_box_parts(void)
{
	current_object = current_object->child;
	current_object->sprite_frame = 0x6260u;
	current_object->sprite_flags = 8u;
	current_object = current_object->child;
	current_object->sprite_frame = 0x6B20u;
	current_object->sprite_palette = 0x9240u;
	current_object = current_object->child;
	current_object->sprite_frame = 0x6B18u;
	current_object->sprite_palette = 0x9230u;
	current_object = current_object->child;
	current_object->sprite_frame = 0x6970u;
	current_object->sprite_palette = 0x9FFEu;
	return current_object;
}

/* an arm of two pieces after chain_end, hung from the back wall at (x, y); returns its second piece */
static struct object *flame_machine_add_arm(struct object *chain_end, struct object **last, struct object *back_wall,
	int16_t x, int16_t y, int8_t side, uint8_t arm_index)
{
	struct object *arm = NULL;

	game->spawn_count = 2u;
	arm = object_or_held(spawn_object_with_pieces(last), chain_end);
	copy_position_to(arm);
	chain_end->child = arm;
	arm->parent = back_wall;
	arm->spawn_arg_1 = x;
	arm->spawn_arg_2 = y;
	arm->sprite_palette = 0x9220u;
	arm->flame_machine_arm.side = side;
	arm->flame_machine_arm.arm_index = arm_index;
	arm->handler = flame_machine_arm_update;
	arm = arm->child;
	arm->sprite_palette = 0x9220u;
	return arm;
}

/* a cannon's picture, touch box and handler; spawn_arg_1 is its number */
static void flame_machine_set_cannon(struct object *cannon, uint16_t frame, uint16_t number)
{
	cannon->sprite_frame = frame;
	cannon->sprite_palette = 0x91D0u;
	cannon->spawn_arg_1 = number;
	cannon->flags |= FLAG_BOX;
	cannon->hitbox_size_x = 286u;
	cannon->hitbox_size_y = 48u;
	cannon->hitbox_offset_x = -51;
	cannon->hitbox_offset_y = 104;
	cannon->hitbox_height = 80u;
	cannon->kind = CONTACT_SOLID_STURDY;
	cannon->handler = flame_machine_cannon_update;
}

/* the two cannons after chain_end */
static void flame_machine_add_cannons(struct object *chain_end)
{
	struct object *cannon = chain_end;

	game->spawn_count = 2u;
	spawn_objects(&cannon);
	chain_end->child = cannon;
	copy_position_to(cannon);
	cannon->projected_x += 41;
	cannon->projected_y_int -= 126;
	cannon->sprite_flags = 8u;
	flame_machine_set_cannon(cannon, 0x61C8u, 0u);
	cannon = cannon->child;
	copy_position_to(cannon);
	cannon->projected_x -= 99;
	cannon->projected_y_int += 21;
	cannon->sprite_flags = 0u;
	flame_machine_set_cannon(cannon, 0x61D0u, 1u);
}

/* Builds the machine at the end of stage 4 as one chain from the box (health 40, a minute of time_left,
   flame_machine_update): its floor piece, the capsule's two pieces and shadow, the back wall with two rods,
   two arms (arm_index 0 and 1, side 1 and -1) and two cannons (spawn_arg_1 0 and 1). */
void flame_machine_init(void)
{
	struct object *last = NULL;
	struct object *back_wall = NULL, *chain_end = NULL, *piece = NULL;

	game->flame_machine_flags = 0u;
	current_object->sprite_frame = 0x6258u;
	current_object->sprite_palette = 0x91F0u;
	current_object->sprite_flags = 0u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 278u;
	current_object->hitbox_size_y = 112u;
	current_object->hitbox_offset_x = -127;
	current_object->hitbox_offset_y = 4;
	current_object->hitbox_height = 256u;
	current_object->kind = CONTACT_SOLID_STURDY;
	current_object->health = 40;
	current_object->flame_machine.time_left = 3600u;
	current_object->handler = flame_machine_update;
	chain_end = flame_machine_set_box_parts();
	game->spawn_count = 3u;
	piece = object_or_held(spawn_object_with_pieces(&last), piece);
	chain_end->child = piece;
	copy_position_to(piece);
	piece->sprite_frame = 0x6268u;
	piece->sprite_palette = 0x9200u;
	piece->sprite_flags = 0u;
	piece->handler = flame_machine_back_wall_update;
	back_wall = piece;
	piece = piece->child;
	piece->sprite_palette = 0x91E0u;
	piece->sprite_flags = 5u;
	piece = piece->child;
	piece->sprite_palette = 0x91E0u;
	piece->sprite_flags = 5u;
	piece = flame_machine_add_arm(piece, &last, back_wall, -11, 54, 1, 0u);
	chain_end = flame_machine_add_arm(piece, &last, back_wall, 64, 17, -1, 1u);
	flame_machine_add_cannons(chain_end);
	game->flame_machine_flags |= MACHINE_BUILT;
}

/* The box: time_left counts down while active_player_count is non-zero, and when it runs out the machine
   breaks (flame_machine_destroyed); otherwise flame_machine_draw. */
void flame_machine_update(void)
{
	if (game->active_player_count != 0u && object_cursor->flame_machine.time_left-- == 0u)
	{
		flame_machine_destroyed();
		return;
	}
	flame_machine_draw();
}

/* Draws the box, touchable. A hit (health no longer previous_health) starts the flash, with the hit
   sound: flame_machine_flash_step counts 4 steps, each a flame_machine_hit_palettes palette and sound 30.
   Then its floor piece, the capsule (animated every other frame), its second piece and the shadow; at
   health 0, flame_machine_destroyed. */
void flame_machine_draw(void)
{
	unproject_object();
	queue_sprite();
	add_to_touchable_list();
	if (current_object->flame_machine.previous_health != current_object->health)
	{
		current_object->flame_machine.previous_health = current_object->health;
		game->flame_machine_flags |= MACHINE_FLASHING;
		game->flame_machine_flash_step = 4;
		play_sound(SOUND_HIT);
	}
	if ((game->flame_machine_flags & MACHINE_FLASHING) != 0u && ++current_object->flame_machine.flash_frame_count != 0u)
	{
		if (game->flame_machine_flash_step-- == 0)
			game->flame_machine_flags &= ~MACHINE_FLASHING;
		else
		{
			current_object->sprite_palette = flame_machine_hit_palettes[game->flame_machine_flash_step];
			play_sound(SOUND_CLANK);
		}
	}
	current_object = current_object->child;
	current_object->screen_x = object_cursor->screen_x - 2;
	current_object->screen_y = object_cursor->screen_y - 64;
	current_object->sprite_palette = object_cursor->sprite_palette;
	queue_sprite();
	/* the capsule: its picture, 0-6, moves on every other frame */
	current_object = current_object->child;
	current_object->spark_toggle = (current_object->spark_toggle + 1u) & 1u;
	if (current_object->spark_toggle != 0)
	{
		current_object->spark_frame++;
		if ((int8_t)current_object->spark_frame > 6)
			current_object->spark_frame = 0u;
		current_object->sprite_frame = flame_machine_capsule_sprites[current_object->spark_frame];
	}
	current_object->screen_x = object_cursor->screen_x + 45;
	current_object->screen_y = object_cursor->screen_y + 31;
	queue_sprite_at_depth(object_cursor->screen_y + 2);
	current_object = current_object->child;
	current_object->screen_x = object_cursor->screen_x + 45;
	current_object->screen_y = object_cursor->screen_y + 43;
	queue_sprite_at_depth(object_cursor->screen_y + 1);
	current_object = current_object->child;
	queue_sprite_in_bucket(place_sprite_at_cursor_floor());
	if (object_cursor->health <= 0)
		flame_machine_destroyed();
}

/* The machine breaks: goal_unlocked, MACHINE_DESTROYED, health 0. Every 8th of its destroyed_frames an
   explosion (flame_machine_explosion_start) at a random spot over the box; at 304,
   flame_machine_remove and the wreck (flame_machine_wreck_draw) in its place. */
void flame_machine_destroyed(void)
{
	struct object *explosion = NULL, *wreck = NULL;

	game->goal_unlocked = 0xFFu;
	game->flame_machine_flags |= MACHINE_DESTROYED;
	current_object = object_cursor;
	current_object->health = 0;
	current_object->flame_machine.destroyed_frames++;
	if (current_object->flame_machine.destroyed_frames != 304u)
	{
		uint32_t random_value = 0;

		if ((current_object->flame_machine.destroyed_frames & 7u) != 0u)
			return;
		game->spawn_count = 1u;
		explosion = spawn_object_with_pieces(NULL);
		if (explosion == NULL)
			return;
		copy_position_to(explosion);
		random_value = next_random();
		explosion->sprite_scale += random_value & 0x3FFu;
		explosion->projected_y_int += 19;
		explosion->projected_y_int += random_value & 0x7Fu;
		random_value = next_random();
		explosion->projected_x += random_value & 0x7Fu;
		explosion->projected_x -= 83;
		explosion->handler = flame_machine_explosion_start;
		return;
	}
	current_object->handler = flame_machine_remove;
	game->spawn_count = 3u;
	wreck = spawn_object_with_pieces(NULL);
	wreck->projected_x = 6959;
	wreck->projected_y_int = 335;
	wreck->z = 0;
	wreck->sprite_frame = 0x8360u;
	wreck->sprite_palette = 0x87D0u;
	wreck->handler = flame_machine_wreck_draw;
	wreck = wreck->child;
	wreck->sprite_frame = 0x8370u;
	wreck->sprite_palette = 0x87E0u;
	wreck = wreck->child;
	wreck->sprite_frame = 0x8368u;
	wreck->sprite_palette = 0x87E0u;
	current_object = object_cursor;
}

/* Unused: an empty function between flame_machine_destroyed and flame_machine_remove. */
void flame_machine_update_unused(void)
{

}

/* The broken machine's last frame: electric_fence_state tells the electric fence's posts to delete
   themselves, and the machine is deleted with all its parts. */
void flame_machine_remove(void)
{
	game->electric_fence_state = 0xFFu;
	delete_object_and_children();
}

/* One of the breaking machine's explosions: 8 debris chunks (spawn_debris), then explode_object. */
void flame_machine_explosion_start(void)
{
	current_object->speed = 0x20;
	current_object->direction = 0x80u;
	spawn_debris(8u);
	explode_object();
}

/* The back wall: unless the machine is destroyed or an arm is active, it steps
   flame_machine_back_wall_frames every 3 frames, placed by flame_machine_back_wall_offsets from the box,
   rods by flame_machine_rod_sprites. Frame 5 starts both arms; the cycle's end fires both cannons, gives
   both arms a disc to take and pauses 30 frames. */
void flame_machine_back_wall_update(void)
{
	if ((game->flame_machine_flags & MACHINE_DESTROYED) == 0u)
	{
		move_object_projected();
		if ((game->flame_machine_flags & (ARM_ACTIVE | ARM_ACTIVE << 1)) == 0u)
		{
			if (current_object->flame_machine_back_wall.pause_timer > 0)
				current_object->flame_machine_back_wall.pause_timer--;
			else
			{
				/* frame_phase goes 1, 2, 3 and round again */
				current_object->flame_machine_back_wall.frame_phase = (current_object->flame_machine_back_wall.frame_phase + 1u) & 3u;
				if (current_object->flame_machine_back_wall.frame_phase == 0u)
				{
					uint32_t wall_frame = 0;
					uint16_t rod_sprite = 0;
					const struct flame_machine_offset *offset = NULL;
					const struct object *box = NULL;
					struct object *rod = NULL;

					current_object->flame_machine_back_wall.frame_phase = 1u;
					current_object->flame_machine_back_wall.frame_index++;
					if (current_object->flame_machine_back_wall.frame_index > 9)
					{
						current_object->flame_machine_back_wall.frame_index = 0;
						current_object->flame_machine_back_wall.pause_timer = 30;
						game->flame_machine_flags |= CANNON_FIRE | CANNON_FIRE << 1 | ARM_TAKE_DISC | ARM_TAKE_DISC << 1;
						game->flame_machine_flags &= ~ARMS_DROP_DISCS;
					}
					wall_frame = flame_machine_back_wall_frames[(uint8_t)current_object->flame_machine_back_wall.frame_index];
					current_object->flame_machine_back_wall.frame = wall_frame;
					rod_sprite = flame_machine_rod_sprites[wall_frame];
					rod = current_object->child;
					rod->sprite_frame = rod_sprite;
					rod = rod->child;
					rod->sprite_frame = rod_sprite;
					offset = &flame_machine_back_wall_offsets[wall_frame];
					box = object_cursor->parent;
					object_cursor->projected_x = box->projected_x;
					object_cursor->projected_y = box->projected_y;
					object_cursor->projected_x += offset->dx;
					object_cursor->projected_y_int += offset->dy;
					if (wall_frame == 5u)
						game->flame_machine_flags |= ARM_ACTIVE | ARM_ACTIVE << 1;
				}
			}
		}
	}
	current_object = object_cursor;
	queue_sprite();
	if ((game->flame_machine_flags & MACHINE_DESTROYED) == 0u)
	{
		const struct object *box = NULL;

		if (current_object->flame_machine_back_wall.frame == 5u)
			return;
		current_object = object_cursor->child;
		box = object_cursor->parent;
		current_object->screen_x = box->screen_x + 14;
		current_object->screen_y = box->screen_y + 23;
		current_object = current_object->child;
		current_object->screen_x = box->screen_x + 54;
		current_object->screen_y = box->screen_y + 3;
	}
	/* the two rods, just in front of the wall */
	current_object = object_cursor->child;
	queue_sprite_at_depth(object_cursor->screen_y + 1);
	current_object = current_object->child;
	queue_sprite_at_depth(object_cursor->screen_y + 1);
}

/* Arm arm_index, not run once the machine is destroyed: ARM_TAKE_DISC gives it a disc; while ARM_ACTIVE
   it steps flame_machine_arm_frames every other frame; frame 12 sets ARM_SWAYING and it sways
   (sway_step) until sway_count passes 38, then drops the discs and rests (flame_machine_arm_rest); frame
   13 ends. */
void flame_machine_arm_update(void)
{
	if ((game->flame_machine_flags & MACHINE_DESTROYED) != 0u)
		return;
	unproject_object();
	if ((game->flame_machine_flags & flame_machine_arm_bit(ARM_TAKE_DISC)) != 0u)
		flame_machine_arm_take_disc();
	if ((game->flame_machine_flags & flame_machine_arm_bit(ARM_ACTIVE)) == 0u)
	{
		flame_machine_arm_draw();
		return;
	}
	if ((game->flame_machine_flags & flame_machine_arm_bit(ARM_SWAYING)) == 0u)
	{
		/* reaching out: the next frame of the move every other frame */
		current_object->flame_machine_arm.frame_toggle = (current_object->flame_machine_arm.frame_toggle + 1u) & 1u;
		if (current_object->flame_machine_arm.frame_toggle == 0u)
		{
			uint32_t arm_frame = 0;

			current_object->flame_machine_arm.frame_index++;
			arm_frame = flame_machine_arm_frames[current_object->flame_machine_arm.frame_index];
			if (arm_frame == 13u)
			{
				current_object->flame_machine_arm.frame_index = 0u;
				game->flame_machine_flags &= ~flame_machine_arm_bit(ARM_ACTIVE);
			}
			else
			{
				if (arm_frame == 12u)
					game->flame_machine_flags |= flame_machine_arm_bit(ARM_SWAYING);
				current_object->sprite_frame = flame_machine_arm_sprites[arm_frame];
				current_object = current_object->child;
				current_object->sprite_frame = flame_machine_arm_part_sprites[arm_frame];
				current_object = object_cursor;
			}
		}
		flame_machine_arm_draw();
		return;
	}
	current_object->flame_machine_arm.sway_toggle = (current_object->flame_machine_arm.sway_toggle + 1u) & 1u;
	if (current_object->flame_machine_arm.sway_toggle == 0u)
	{
		current_object->flame_machine_arm.sway_count++;
		if (current_object->flame_machine_arm.sway_count > 38)
		{
			game->flame_machine_flags |= ARMS_DROP_DISCS;
			current_object->flame_machine_arm.rest_timer = 30;
			current_object->handler = flame_machine_arm_rest;
			flame_machine_arm_rest();
			return;
		}
		current_object->flame_machine_arm.sway_step++;
		current_object->flame_machine_arm.sway_step %= 41;
		current_object->flame_machine_arm.sway_count++;
	}
	flame_machine_arm_draw();
}

/* Holds the arm for rest_timer (30) frames, then clears its ARM_SWAYING bit and goes back to
   flame_machine_arm_update. */
void flame_machine_arm_rest(void)
{
	current_object->flame_machine_arm.rest_timer--;
	if (current_object->flame_machine_arm.rest_timer <= 0)
	{
		game->flame_machine_flags &= ~flame_machine_arm_bit(ARM_SWAYING);
		current_object->flame_machine_arm.frame_toggle = 1u;
		current_object->handler = flame_machine_arm_update;
	}
	flame_machine_arm_draw();
}

/* Places the arm at the back wall's projected position plus (spawn_arg_1, spawn_arg_2) and its sway
   offset (flame_machine_arm_sway_offsets[sway_step]) times side; queues it at the depth of the second
   arm's screen_y - 1, and its part at its screen position in bucket arm_index * 4. */
void flame_machine_arm_draw(void)
{
	uint16_t depth = 0;
	const struct flame_machine_arm_sway *sway = NULL;
	struct object *second_arm = NULL;
	int piece = 0;

	current_object = object_cursor->parent;
	object_cursor->projected_x = current_object->projected_x;
	object_cursor->projected_y = current_object->projected_y;
	object_cursor->projected_x += object_cursor->spawn_arg_1;
	object_cursor->projected_y_int += object_cursor->spawn_arg_2;
	current_object = object_cursor;
	sway = &flame_machine_arm_sway_offsets[current_object->flame_machine_arm.sway_step];
	current_object->projected_x += sway->dx * current_object->flame_machine_arm.side;
	current_object->projected_y_int += sway->dy * current_object->flame_machine_arm.side;
	/* the second arm is the fifth piece after the back wall */
	second_arm = current_object->parent;
	for (piece = 0; piece < 5; piece++)
		second_arm = second_arm->child;
	depth = second_arm->screen_y - 1;
	queue_sprite_at_depth(depth);
	current_object = current_object->child;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	queue_sprite_in_bucket(object_cursor->flame_machine_arm.arm_index << 2);
}

/* A cannon (spawn_arg_1 0 or 1): drawn, touchable, flashing with the box
   (flame_machine_cannon_hit_palettes[flame_machine_flash_step]). When its CANNON_FIRE bit is set it
   spawns a flame at flame_machine_flame_offsets[spawn_arg_1] with flame_machine_flame_burn and clears
   the bit. */
void flame_machine_cannon_update(void)
{
	uint32_t cannon = 0;
	const struct flame_machine_offset *offset = NULL;
	struct object *flame = NULL;

	unproject_object();
	queue_sprite();
	current_object->health = 127;
	add_to_touchable_list();
	if (game->flame_machine_flash_step >= 0)
		current_object->sprite_palette = flame_machine_cannon_hit_palettes[game->flame_machine_flash_step];
	if ((game->flame_machine_flags & (CANNON_FIRE << current_object->spawn_arg_1)) == 0u)
		return;
	game->spawn_count = 2u;
	flame = spawn_object_with_pieces(NULL);
	if (flame == NULL)
		return;
	copy_position_to(flame);
	cannon = current_object->spawn_arg_1;
	offset = &flame_machine_flame_offsets[cannon];
	flame->direction = flame_machine_flame_directions[cannon];
	flame->projected_x += offset->dx;
	flame->projected_y_int += offset->dy;
	flame->sprite_frame = 0x6910u;
	flame->sprite_palette = 0x7B0u;
	flame->flags |= FLAG_BOX;
	flame->hitbox_size_x = 48u;
	flame->hitbox_size_y = 248u;
	flame->hitbox_offset_x = -8;
	flame->hitbox_offset_y = -5;
	flame->hitbox_height = 40u;
	flame->kind = CONTACT_FIREBALL;
	flame->sprite_flags = SPRITE_ANCHOR_HANGING;
	flame->handler = flame_machine_flame_burn;
	flame = flame->child;
	flame->sprite_palette = 0x9FFEu;
	flame->sprite_flags = SPRITE_ANCHOR_HANGING;
	game->flame_machine_flags &= ~(CANNON_FIRE << cannon);
}

/* A cannon's flame: every other frame the next of flame_machine_flame_frames (kept in spawn_arg_2;
   sprites from flame_machine_flame_sprites), touchable on those frames from frame 2, deleted at frame
   11. Placed 32 above its z, its shadow on the floor at frames 2-4; explodes when the machine is
   destroyed. */
void flame_machine_flame_burn(void)
{
	object_cursor->z_int -= 32;
	unproject_object();
	current_object->flame_machine_flame.frame_toggle = (current_object->flame_machine_flame.frame_toggle + 1u) & 1u;
	if (current_object->flame_machine_flame.frame_toggle != 0u)
	{
		uint32_t flame_frame = 0;

		current_object->flame_machine_flame.frame_index++;
		flame_frame = flame_machine_flame_frames[current_object->flame_machine_flame.frame_index];
		current_object->spawn_arg_2 = flame_frame;
		current_object->sprite_frame = flame_machine_flame_sprites[flame_frame];
		if (flame_frame == 11u)
		{
			delete_object_and_children();
			return;
		}
		if ((int16_t)current_object->spawn_arg_2 >= 2)
		{
			current_object->health = 127;
			add_to_touchable_list();
		}
	}
	queue_sprite_at_depth(current_object->screen_y + 96);
	if ((int16_t)current_object->spawn_arg_2 >= 2 && (int16_t)current_object->spawn_arg_2 <= 4)
	{
		current_object = current_object->child;
		current_object->sprite_frame = flame_machine_flame_shadow_sprites[object_cursor->spawn_arg_2 - 2];
		queue_sprite_in_bucket(place_sprite_at_cursor_floor());
	}
	object_cursor->z_int += 32;
	if ((game->flame_machine_flags & MACHINE_DESTROYED) != 0u)
	{
		current_object = object_cursor;
		explode_object();
	}
}

/* Hands the arm a spiked disc: a two-part object at the arm (it hurts players; spawn_arg_1 = arm_index)
   with spiked_disc_hold, its part the shadow; clears the arm's ARM_TAKE_DISC bit. */
void flame_machine_arm_take_disc(void)
{
	struct object *disc = NULL;

	game->spawn_count = 2u;
	disc = spawn_object_with_pieces(NULL);
	copy_position_to(disc);
	disc->direction = 0x200u;
	disc->sprite_scale = 0xC0;
	disc->sprite_frame = 0x6278u;
	disc->sprite_palette = 0x1210u;
	disc->sprite_flags = 0u;
	disc->flags |= FLAG_BOX;
	disc->hitbox_size_x = 24u;
	disc->hitbox_size_y = 60u;
	disc->hitbox_offset_x = -49;
	disc->hitbox_offset_y = 3;
	disc->hitbox_height = 40u;
	disc->kind = CONTACT_HURT_IN_PLACE;
	disc->handler = spiked_disc_hold;
	disc->spawn_arg_1 = current_object->flame_machine_arm.arm_index;
	game->flame_machine_flags &= ~flame_machine_arm_bit(ARM_TAKE_DISC);
	disc = disc->child;
	disc->sprite_frame = 0x6988u;
	disc->sprite_palette = 0x9FFEu;
}

/* Holds the disc on its arm (its parent): the arm's position (copy_position_to_cursor) plus
   spiked_disc_hold_offsets[the arm's frame_index] in projected x and z, arm_frame keeping that frame.
   Once the arms drop their discs it goes on to spiked_disc_drop. */
void spiked_disc_hold(void)
{
	uint32_t arm_frame = 0;
	const struct spiked_disc_hold_offset *offset = NULL;

	if ((game->flame_machine_flags & ARMS_DROP_DISCS) != 0u)
		current_object->handler = spiked_disc_drop;
	current_object = object_cursor->parent;
	copy_position_to_cursor();
	arm_frame = current_object->flame_machine_arm.frame_index;
	object_cursor->spiked_disc.arm_frame = arm_frame;
	offset = &spiked_disc_hold_offsets[arm_frame];
	object_cursor->projected_x += offset->dx;
	object_cursor->z_int += offset->dz;
	current_object = object_cursor;
	spiked_disc_draw_held();
}

/* Lets the dropped disc fall to its floor (fall_to_floor), then goes on to spiked_disc_roll; drawn by
   spiked_disc_draw_held. */
void spiked_disc_drop(void)
{
	if (fall_to_floor() == 0)
		current_object->handler = spiked_disc_roll;
	spiked_disc_draw_held();
}

/* Moves the disc (move_object_projected) and queues it in bucket (spawn_arg_1 + 1) * 2, then its shadow
   and spiked_disc_spin. */
void spiked_disc_draw_held(void)
{
	move_object_projected();
	queue_sprite_in_bucket((current_object->spawn_arg_1 + 1) * 2);
	/* bug of the original: the arm frame 8 test reads spin_toggle too, so the shadow is drawn whatever the frame */
	if ((int16_t)(current_object->spiked_disc.arm_frame | current_object->spiked_disc.spin_toggle << 8) >= 8)
	{
		spiked_disc_draw_shadow();
		return;
	}
	spiked_disc_spin();
}

/* Rolls toward the players: moves, falls to its floor and is deleted once off screen; else its speed is
   set along its own angle (direction_to_speed) and it is queued at screen_y + 24, with its shadow, then
   spiked_disc_spin. */
void spiked_disc_roll(void)
{
	move_object_projected();
	fall_to_floor();
	if (delete_if_off_screen())
		return;
	direction_to_speed(0x300u, 0x154u, &current_object->speed_x, &current_object->speed_y);
	queue_sprite_at_depth(current_object->screen_y + 24);
	spiked_disc_draw_shadow();
}

/* Draws the disc's shadow part at its floor (place_sprite_at_cursor_floor), 40 lower, then
   spiked_disc_spin. */
void spiked_disc_draw_shadow(void)
{
	uint8_t bucket = 0;

	current_object = current_object->child;
	bucket = place_sprite_at_cursor_floor();
	current_object->screen_y += 40;
	queue_sprite_in_bucket(bucket);
	current_object = object_cursor;
	spiked_disc_spin();
}

/* Explodes the disc once the machine is destroyed. Else steps its spin through the four
   spiked_disc_sprites and makes it touchable and a rider; spin_toggle, set back to 1 each time, lets
   that happen every frame after the first instead of every other. */
void spiked_disc_spin(void)
{
	if ((game->flame_machine_flags & MACHINE_DESTROYED) != 0u)
	{
		explode_object();
		return;
	}
	current_object->spiked_disc.spin_toggle = (current_object->spiked_disc.spin_toggle + 1u) & 1u;
	if (current_object->spiked_disc.spin_toggle == 0u)
	{
		current_object->spiked_disc.spin_toggle = 1u;
		current_object->spiked_disc.spin_frame = (current_object->spiked_disc.spin_frame + 1u) & 3u;
		current_object->sprite_frame = spiked_disc_sprites[current_object->spiked_disc.spin_frame];
		current_object->health = 127;
		add_to_touchable_list();
		add_to_rider_list();
	}
}

/* Stops the scroll once scroll_position reaches spawn_arg_1, then flame_machine_scroll_stop_hold. No
   stage list spawns this object, so it never runs. */
void flame_machine_scroll_stop_wait(void)
{
	if ((int16_t)game->scroll_position < (int16_t)current_object->spawn_arg_1)
		return;
	game->scroll_mode = SCROLL_STOPPED;
	current_object->handler = flame_machine_scroll_stop_hold;
	flame_machine_scroll_stop_hold();
}

/* Keeps the camera following the players once the machine is destroyed. No stage list spawns this
   object. */
void flame_machine_scroll_stop_hold(void)
{
	if ((game->flame_machine_flags & MACHINE_DESTROYED) != 0u)
		game->scroll_mode = SCROLL_FOLLOW_PLAYERS;
}

/* The handler the object type table gives type 9: an empty function. No stage list spawns the type. */
void unused_object_idle(void)
{

}

/* The machine's wreck: the scorched ground, queued behind everything, and two wrecked pieces in front of
   it; deleted once map_screen_active is set. */
void flame_machine_wreck_draw(void)
{
	if (game->map_screen_active != 0u)
	{
		delete_object_and_children();
		return;
	}
	unproject_object();
	queue_sprite_in_bucket(254u);
	current_object = current_object->child;
	place_sprite_near_cursor(108, -102);
	queue_sprite_in_bucket(253u);
	current_object = current_object->child;
	place_sprite_near_cursor(-33, -39);
	queue_sprite_in_bucket(252u);
}

/* Builds the electric fence (electric_fence_state = 1): this post and extra_posts more, each a new
   two-part object fence_post_offsets[row_direction] from the one before. A post: height 100, box by
   row_direction, fence_post_start; its part the arc (fence_arc_flags, arc_phase). */
void fence_post_init(void)
{
	struct object *last = NULL;
	uint16_t arc_phase = 0;
	uint32_t posts_left = 0, row_direction = 0;

	game->electric_fence_state = 1u;
	posts_left = current_object->extra_posts;
	row_direction = current_object->fence_row_direction;
	arc_phase = current_object->arc_phase;
	for (;; posts_left--)
	{
		const struct object *post = NULL;
		const struct fence_offset *offset = NULL;
		const struct fence_post_box *box = NULL;
		const struct fence_post_box_offset *box_offset = NULL;
		struct object *arc = NULL, *next_post = NULL;

		current_object->sprite_frame = 0x6CA8u;
		current_object->sprite_palette = 0x9060u;
		current_object->flags |= FLAG_BOX;
		current_object->hitbox_height = 100u;
		current_object->kind = CONTACT_FENCE_POST;
		box = &fence_post_boxes[row_direction];
		current_object->hitbox_size_x = box->size_x;
		current_object->hitbox_size_y = box->size_y;
		box_offset = &fence_post_box_offsets[row_direction];
		current_object->hitbox_offset_x = box_offset->x;
		current_object->hitbox_offset_y = box_offset->y;
		current_object->handler = fence_post_start;
		arc = current_object->child;
		arc->direction = arc_phase;
		arc->sprite_frame = 0x6C88u;
		arc->sprite_palette = 0x9030u;
		arc->sprite_flags = fence_arc_flags[row_direction];
		/* bug of the original: the arc's counter is not set, it starts at what the piece held */
		arc->fence_post.fence_arc_count = 0xE0CEu;
		if (posts_left == 0u)
			break;
		post = current_object;
		game->spawn_count = 2u;
		next_post = spawn_object_with_pieces(&last);
		if (next_post == NULL)
			break;
		next_post->screen_x = post->screen_x;
		next_post->screen_y = post->screen_y;
		next_post->projected_x = post->projected_x;
		next_post->projected_y = post->projected_y;
		next_post->z = post->z;
		next_post->floor_z = post->floor_z;
		next_post->spawn_arg_2 = post->spawn_arg_2;
		offset = &fence_post_offsets[row_direction];
		next_post->projected_x += offset->dx;
		next_post->projected_y_int += offset->dy;
		current_object = next_post;
	}
}

/* Joins the rider list, places the post from its projected position (unproject_object) and goes on to
   fence_post_update. */
void fence_post_start(void)
{
	add_to_rider_list();
	unproject_object();
	current_object->handler = fence_post_update;
}

/* While electric_fence_state is 1 it draws the post's arc toward the next post (fence_arc_offsets, the
   next of fence_arc_frames every other frame, fence_arc_count the toggle) and the post; at 0xFF it
   deletes the post; any other value makes it a plain solid post left to fence_post_draw, drawn with its
   arc a last time. */
void fence_post_update(void)
{
	const struct fence_offset *arc_offset = NULL;

	if (game->electric_fence_state != 1u)
	{
		if (game->electric_fence_state == 0xFFu)
		{
			delete_object_and_children();
			return;
		}
		current_object->kind = CONTACT_SOLID;
		current_object->hitbox_size_x = 27u;
		current_object->hitbox_size_y = 25u;
		current_object->hitbox_offset_x = -9;
		current_object->hitbox_offset_y = -19;
		current_object->handler = fence_post_draw;
	}
	current_object = current_object->child;
	arc_offset = &fence_arc_offsets[object_cursor->fence_row_direction];
	place_sprite_near_cursor(arc_offset->dx, arc_offset->dy);
	current_object->fence_post.fence_arc_count = (current_object->fence_post.fence_arc_count + 1u) & 1u;
	if (current_object->fence_post.fence_arc_count == 0u)
	{
		current_object->direction = (current_object->direction + 1u) & 3u;
		current_object->sprite_frame = fence_arc_frames[current_object->direction];
	}
	queue_sprite_at_depth(current_object->screen_y + 8);
	current_object = object_cursor;
	fence_post_draw();
}

/* Places the post from its projected position, lets it fall to its floor and deletes it once off screen;
   else queues it, touchable and in the rider list. */
void fence_post_draw(void)
{
	unproject_object();
	fall_to_floor();
	if (!delete_if_off_screen())
	{
		queue_sprite();
		current_object->health = 127;
		add_to_touchable_list();
		add_to_rider_list();
	}
}

/* catapult.state once it is set up (before, it holds the template's offset); nothing sets the last one */
enum
{
	CATAPULT_READY,
	CATAPULT_SWING_UP,
	CATAPULT_HOLD,
	CATAPULT_SWING_DOWN,
	CATAPULT_WAIT_SCROLL,
	CATAPULT_READY_UNUSED,
};

/* the two catapults' places in object_pair_templates_data */
#define CATAPULT_X_TEMPLATE 0u
#define CATAPULT_Y_TEMPLATE 26u

/* A catapult of stage 4 that throws players along +x: keeps its template's place in catapult.state and
   waits in the rider list for a platform (catapult_wait_for_platform). */
void catapult_x_start(void)
{
	current_object->catapult.state = CATAPULT_X_TEMPLATE;
	current_object->flags = 0u;
	current_object->handler = catapult_wait_for_platform;
	add_to_rider_list();
}

/* A catapult of stage 4 that throws players along +y, higher and with a separate base: keeps its
   template's place in catapult.state and waits in the rider list for a platform
   (catapult_wait_for_platform). */
void catapult_y_start(void)
{
	current_object->catapult.state = CATAPULT_Y_TEMPLATE;
	current_object->flags = 0u;
	current_object->handler = catapult_wait_for_platform;
	add_to_rider_list();
}

/* Stays in the rider list until it stands on a platform, then notes that it rides one and sets itself up
   from the template whose place is in catapult.state (catapult_wait_for_platform_setup). */
void catapult_wait_for_platform(void)
{
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
	{
		const uint32_t template_offset = current_object->catapult.state;

		current_object->catapult.rides_platform = 0xFFu;
		catapult_wait_for_platform_setup(template_offset);
		return;
	}
	add_to_rider_list();
}

/* Unused: sets up catapult_y_start's catapult at once, on the floor. */
void catapult_y_start_on_floor(void)
{
	current_object->catapult.rides_platform = 0u;
	current_object->flags = 0u;
	catapult_wait_for_platform_setup(CATAPULT_Y_TEMPLATE);
}

/* Unused: sets up catapult_x_start's catapult at once, on the floor. */
void catapult_x_start_on_floor(void)
{
	current_object->catapult.rides_platform = 0u;
	current_object->flags = 0u;
	catapult_wait_for_platform_setup(CATAPULT_X_TEMPLATE);
}

/* The catapult's base part and, while it still waits for its launch position, a dummy part that keeps its
   place on the platform. */
static void catapult_add_parts(const struct object_pair_template *pair)
{
	struct object *base = NULL;

	base = allocate_object();
	base->sprite_flags = 0x1000u;
	base->sprite_frame = current_object->sprite_frame;
	base->sprite_palette = 0x9000u;
	base->anchor_x = current_object->anchor_x;
	base->anchor_y = current_object->anchor_y;
	base->x = current_object->x;
	base->y = current_object->y;
	base->z = current_object->z;
	base->hitbox_height = current_object->hitbox_height;
	base->hitbox_size_x = pair->base_hitbox_size_x;
	base->hitbox_size_y = pair->base_hitbox_size_y;
	base->hitbox_offset_x = pair->base_hitbox_offset_x;
	base->hitbox_offset_y = pair->base_hitbox_offset_y;
	base->handler = function_of(pair->base_handler);
	base->animation = data_link(pair->base_animation);
	base->flags = FLAG_BOX;
	base->kind = CONTACT_SOLID;
	base->sprite_offset_x = 0;
	base->sprite_offset_y = 0;
	base->parent = current_object;
	current_object->child = base;
	if (current_object->catapult.state != CATAPULT_READY && game->free_object_count != 0)
	{
		struct object *dummy = allocate_object();

		dummy->handler = catapult_dummy_update;
		dummy->parent = current_object;
		dummy->x = current_object->x;
		dummy->y = current_object->y;
		dummy->flags = 0u;
		if (current_object->catapult.rides_platform != 0u)
		{
			dummy->flags |= FLAG_ON_PLATFORM;
			dummy->platform = current_object->platform;
		}
	}
}

/* Sets the catapult up from object_pair_templates + template_offset (catapult_pair_template): handler,
   animation, launch_kind, anchored on its floor; with a catapult_launch_delays[sprite_frame] delay,
   CATAPULT_WAIT_SCROLL, only solid, until launch_position, else CATAPULT_READY as launch_kind. Adds its
   base part (deleting itself when none is free) and, with a delay, a dummy part. */
void catapult_wait_for_platform_setup(uint32_t template_offset)
{
	uint16_t launch_delay = 0;
	const struct object_pair_template *pair = record_at(object_pair_templates_data, template_offset);

	game->catapult_pair_template = pair;
	current_object->handler = function_of(pair->handler);
	current_object->animation = data_link(pair->animation);
	current_object->sprite_offset_x = pair->sprite_offset_x;
	current_object->sprite_offset_y = pair->sprite_offset_y;
	current_object->catapult.launch_kind = pair->launch_kind;
	current_object->sprite_flags = 0x1000u;
	current_object->hitbox_height = 32u;
	current_object->hitbox_size_x = 16u;
	current_object->hitbox_size_y = 0u;
	current_object->sprite_palette = 0x9000u;
	current_object->animation_frame = 0u;
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
	current_object->anchor_x = current_object->projected_x;
	current_object->anchor_y = current_object->projected_y_int;
	launch_delay = catapult_launch_delays[current_object->sprite_frame];
	current_object->catapult.launch_position = game->scroll_position + launch_delay;
	current_object->kind = CONTACT_SOLID;
	current_object->catapult.state = CATAPULT_WAIT_SCROLL;
	if (launch_delay == 0u)
	{
		current_object->kind = current_object->catapult.launch_kind;
		current_object->catapult.state = CATAPULT_READY;
	}
	catapult_show_frame(0u);
	if (game->free_object_count < 1)
	{
		delete_current_object();
		return;
	}
	catapult_add_parts(pair);
}

/* Deletes the catapult and its base part once it has left the screen. Else runs catapult.state with
   current_player on the base part, takes its platform's z when rides_platform, is touchable and queued
   at screen_y - 20 (+ 20 while it swings or holds). */
void catapult_update(void)
{
	int depth_offset = -20;

	if (check_left_screen())
	{
		delete_object(current_object->child);
		delete_current_object();
		return;
	}
	switch (current_object->catapult.state)
	{
	case CATAPULT_READY:
	case CATAPULT_READY_UNUSED:
		catapult_wait_for_rider();
		break;
	case CATAPULT_SWING_UP:
		catapult_swing_up();
		break;
	case CATAPULT_HOLD:
		catapult_hold_up();
		break;
	case CATAPULT_SWING_DOWN:
		catapult_swing_down();
		break;
	case CATAPULT_WAIT_SCROLL:
		catapult_wait_for_scroll();
		break;
	}
	if (current_object->catapult.rides_platform != 0u)
	{
		current_object->floor_z = object_or_first(current_object->platform)->z;
		current_object->z = current_object->floor_z;
	}
	update_screen_position();
	add_to_touchable_list();
	if (current_object->catapult.state >= CATAPULT_SWING_UP && current_object->catapult.state <= CATAPULT_SWING_DOWN)
		depth_offset = 20;
	queue_sprite_at_depth(current_object->screen_y + depth_offset);
}

/* Shows frame 1 (pressed) while touched, else frame 0; touched near enough to its centre, it throws
   (catapult_launch). */
void catapult_wait_for_rider(void)
{
	current_object->animation_frame = (current_object->flags & FLAG_TOUCHED) != 0u ? 1u : 0u;
	catapult_show_frame(current_object->animation_frame);
	if ((current_object->flags & FLAG_TOUCHED) == 0u || current_object->touch_distance > 529)
		return;
	catapult_launch();
}

/* Throws: CATAPULT_SWING_UP from frame 1 at animation speed 3, forwards, with its sound. A player
   touching it while it swings up is launched (check_player_contacts). */
void catapult_launch(void)
{
	current_object->catapult.state = CATAPULT_SWING_UP;
	current_object->animation_timer = 0;
	current_object->animation_speed = 3;
	current_object->animation_frame = 1u;
	current_object->flags &= ~FLAG_BACKWARD;
	play_sound(SOUND_KNOCKED_OFF);
}

/* Swings the spoon up around its anchor (animate_around_anchor); after the last step, CATAPULT_HOLD with
   animation_speed 50 and animation_timer 3 for catapult_hold_up. */
void catapult_swing_up(void)
{
	if (animate_around_anchor())
	{
		current_object->catapult.state++;
		current_object->animation_timer = 3;
		current_object->animation_speed = 50;
	}
}

/* Holds the spoon up for animation_speed (50) frames, wobbling between frames 4 and 5 every 3 frames, the
   last 30 frames on frame 4; then CATAPULT_SWING_DOWN from frame 4 at speed 4, animating backwards. The 4
   it stores in those last frames goes to current_player, the base part (set by catapult_update), and
   catapult_base_update overwrites it. */
void catapult_hold_up(void)
{
	if (current_object->animation_speed-- <= 1)
	{
		current_object->catapult.state++;
		current_object->flags |= FLAG_BACKWARD;
		current_object->animation_timer = 0;
		current_object->animation_speed = 4;
		current_object->animation_frame = 4u;
	}
	if (current_object->animation_speed <= 30)
	{
		current_object->child->animation_frame = 4u;
		catapult_show_frame(4u);
		return;
	}
	if (current_object->animation_timer-- > 1)
		return;
	current_object->animation_timer = 3;
	current_object->animation_frame = current_object->animation_frame != 4u ? 4u : 5u;
	catapult_show_frame(current_object->animation_frame);
}

/* Swings the spoon back down around its anchor; at frame 1 or below it shows frame 0 and goes back to
   CATAPULT_READY, its kind set back to launch_kind. */
void catapult_swing_down(void)
{
	animate_around_anchor();
	if ((int8_t)current_object->animation_frame <= 1)
	{
		catapult_show_frame(0u);
		current_object->animation_frame = 0u;
		current_object->catapult.state = CATAPULT_READY;
		current_object->kind = current_object->catapult.launch_kind;
	}
}

/* State 4 of a catapult with a launch delay: throws by itself (catapult_launch) once scroll_position
   reaches launch_position. No stage list uses a kind with a delay. */
void catapult_wait_for_scroll(void)
{
	if (game->scroll_position < current_object->catapult.launch_position)
		return;
	catapult_launch();
}

/* The catapult's base part: takes its parent's z (and floor_z) and follows its frame (the parent's
   animation_frame - 1, stepped once by animate_around_anchor); queued when it has a sprite_frame. */
void catapult_base_update(void)
{
	const struct object *catapult = current_object->parent;

	current_object->floor_z = catapult->z;
	current_object->z = current_object->floor_z;
	current_object->animation_frame = catapult->animation_frame - 1;
	current_object->animation_timer = 0;
	animate_around_anchor();
	update_screen_position();
	if (current_object->sprite_frame == 0u)
		return;
	queue_sprite();
}

/* The handler of the dummy part catapult_wait_for_platform_setup adds to a catapult with a launch delay:
   an empty function. */
void catapult_dummy_update(void)
{

}

/* Sets goal_unlocked and deletes itself (near the ends of stages 11 to 15). */
void goal_unlocker_start(void)
{
	game->goal_unlocked = 0xFFu;
	delete_current_object();
}

/* An arrow board of stage 4 (a wooden board with a red arrow), projected from its x and y; then
   arrow_board_wait_for_platform, this frame too. */
void arrow_board_start(void)
{
	current_object->sprite_flags = 0x1002u;
	current_object->sprite_frame = 0x6EB8u;
	current_object->sprite_palette = 0x9190u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->handler = arrow_board_wait_for_platform;
	project_object();
	arrow_board_wait_for_platform();
}

/* Stays in the rider list until it stands on a platform, then arrow_board_ride. */
void arrow_board_wait_for_platform(void)
{
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
		current_object->handler = arrow_board_ride;
	add_to_rider_list();
}

/* Rides its platform (z and floor_z = the platform's z), queued at screen_y - 32 until check_left_screen
   finds it has left the screen, then deleted. Grey while grey_screen_active is set, its own palette
   again once grey_screen_ended is set. */
void arrow_board_ride(void)
{
	if (game->grey_screen_active != 0u)
		current_object->sprite_palette = 0x8400u;
	else if (game->grey_screen_ended != 0u)
		current_object->sprite_palette = 0x9190u;
	current_object->floor_z = object_or_first(current_object->platform)->z;
	current_object->z = current_object->floor_z;
	if (check_left_screen())
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	queue_sprite_at_depth(current_object->screen_y - 32);
}

/* A pebble of stage 4 (a small grey rock) set on its floor and projected; then pebble_update. */
void pebble_start(void)
{
	current_object->sprite_flags = 0x1000u | SPRITE_ANCHOR_FEET;
	current_object->sprite_frame = 0x6C60u;
	current_object->sprite_palette = 0x9020u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->handler = pebble_update;
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
}

/* Queued at screen_y - 16 until check_left_screen finds it has left the screen, then deleted. */
void pebble_update(void)
{
	if (check_left_screen())
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	queue_sprite_at_depth(current_object->screen_y - 16);
}

/* the propped board's flags bits: it has been on screen; it has let its rings go */
#define PROPPED_BOARD_SEEN 0x800u
#define PROPPED_BOARD_SHAKEN 1u

/* The big board propped up in stage 4 (z 560), propped_board_object = it; with two objects free it adds
   the two props (board_prop_start) 32 lower in x and 112 either way in y. */
void propped_board_start(void)
{
	struct object *prop = NULL;

	current_object->sprite_flags = 0x1000u;
	current_object->sprite_frame = 0x6EA8u;
	current_object->sprite_palette = 0x9100u;
	current_object->hitbox_size_x = 16u;
	current_object->hitbox_size_y = 299u;
	current_object->hitbox_height = 224u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = -44;
	current_object->flags = FLAG_BOX;
	current_object->propped_board.shake_strength = 0;
	current_object->propped_board.shake_dx = 0;
	current_object->propped_board.draw_depth = 0u;
	current_object->propped_board.shake_step = 0u;
	current_object->hitbox_offset_x = 0;
	current_object->hitbox_offset_y = -128;
	current_object->speed_z = 0;
	current_object->z = 0x2300000;
	current_object->kind = CONTACT_PROPPED_BOARD;
	current_object->handler = propped_board_update;
	game->propped_board_object = current_object;
	project_object();
	if (game->free_object_count < 2)
		return;
	for (game->board_props_left = 2; game->board_props_left > 0; game->board_props_left--)
	{
		prop = object_or_held(allocate_object(), prop);
		prop->sprite_flags = 0x1006u;
		prop->sprite_frame = 0x6EC0u;
		prop->sprite_palette = 0x91B0u;
		prop->sprite_offset_x = 0;
		prop->sprite_offset_y = 6;
		prop->flags = FLAG_BOX;
		prop->hitbox_size_x = 48u;
		prop->hitbox_size_y = 32u;
		prop->hitbox_height = 80u;
		prop->hitbox_offset_x = -2;
		prop->hitbox_offset_y = -12;
		prop->kind = CONTACT_SOLID_STURDY;
		prop->x = current_object->x;
		prop->x_int -= 32;
		prop->y = current_object->y;
		prop->z = current_object->z;
		prop->y_int += game->board_props_left == 2 ? -112 : 112;
		prop->board_prop.draw_depth = 0u;
		prop->handler = board_prop_start;
	}
}

/* Health 10; deleted once it has been on screen and left it, or below screen y 384. When
   group_leaders[1] (the bridge collapse) reaches its x it falls (speed_z + 0x2000 a frame). Touched, it
   shakes (shake_strength 60, screen_x moved +-shake_strength / 16) and the first time releases its
   rings; touchable, queued at draw_depth. */
void propped_board_update(void)
{
	current_object->health = 10;
	if (current_object->screen_x < -136 || current_object->screen_x >= 456)
	{
		if ((current_object->flags & PROPPED_BOARD_SEEN) != 0u)
		{
			delete_current_object();
			return;
		}
	}
	else
		current_object->flags |= PROPPED_BOARD_SEEN;
	if (current_object->x_int <= object_or_first(game->group_leaders[1])->x_int)
		current_object->speed_z += 0x2000;
	current_object->z += current_object->speed_z;
	update_screen_position();
	if (current_object->speed_z == 0)
		current_object->propped_board.draw_depth = current_object->screen_y - 16;
	if (current_object->screen_y >= 384)
	{
		delete_current_object();
		return;
	}
	if ((current_object->flags & FLAG_TOUCHED) != 0u)
	{
		const bool first_touch = (current_object->flags & PROPPED_BOARD_SHAKEN) == 0u;

		current_object->propped_board.shake_strength_low = 60u;
		current_object->flags |= PROPPED_BOARD_SHAKEN;
		if (first_touch)
			release_board_rings();
	}
	if (current_object->propped_board.shake_strength != 0)
	{
		int16_t shake_dx = current_object->propped_board.shake_strength >> 4;

		current_object->propped_board.shake_step++;
		if ((current_object->propped_board.shake_step & 1u) == 0u)
			shake_dx = -shake_dx;
		current_object->screen_x += shake_dx;
		current_object->propped_board.shake_dx = shake_dx;
		if (current_object->propped_board.shake_strength <= 2)
			current_object->propped_board.shake_strength = 0;
		else
			current_object->propped_board.shake_strength -= 2;
	}
	add_to_touchable_list();
	queue_sprite_at_depth(current_object->propped_board.draw_depth);
}

/* Projects the prop from its x and y and goes on to board_prop_update. */
void board_prop_start(void)
{
	project_object();
	current_object->handler = board_prop_update;
}

/* A prop under the propped board: deleted once it has left the screen; falls with the board (its z moves
   by propped_board_object's speed_z), keeps draw_depth = screen_y - 11 while the board is still, shakes
   with it (shake_dx), is touchable and queued at draw_depth. */
void board_prop_update(void)
{
	const struct object *board = NULL;

	if (check_left_screen())
	{
		delete_current_object();
		return;
	}
	board = game->propped_board_object;
	current_object->z += board->speed_z;
	update_screen_position();
	if (board->speed_z == 0)
		current_object->board_prop.draw_depth = current_object->screen_y - 11;
	current_object->screen_x += board->propped_board.shake_dx;
	add_to_touchable_list();
	queue_sprite_at_depth(current_object->board_prop.draw_depth);
}

/* Scatters the board's rings: scatter_rings_fixed 8 times, from x - 64, y - 64, z - 144 and 32 further in
   y each time; the board's x, y and z are put back after. */
void release_board_rings(void)
{
	const uint32_t saved_x = current_object->x, saved_y = current_object->y, saved_z = current_object->z;

	current_object->y_int -= 64;
	current_object->x_int -= 64;
	current_object->z_int -= 144;
	for (game->board_rings_left = 8; game->board_rings_left > 0; game->board_rings_left--)
	{
		scatter_rings_fixed();
		current_object->y_int += 32;
	}
	current_object->z = saved_z;
	current_object->y = saved_y;
	current_object->x = saved_x;
}

/* a rolling boulder's flags bit: it has been heard coming */
#define BOULDER_HEARD 1u

/* A rolling boulder of stage 4 (boulder_animation, at double size, a heavy contact), speed 3.0,
   wait_timer 120; sets group_leader_0_held, so new group leaders wait, joins the rider list and goes on
   to boulder_wait. */
void boulder_start(void)
{
	current_object->sprite_flags = SPRITE_ANCHOR_FEET;
	current_object->sprite_palette = 0x90F0u;
	current_object->sprite_scale = 0x200;
	current_object->hitbox_size_x = 128u;
	current_object->hitbox_size_y = 192u;
	current_object->hitbox_height = 96u;
	current_object->kind = CONTACT_HEAVY;
	current_object->sprite_offset_x = 32;
	current_object->sprite_offset_y = 16;
	current_object->flags = FLAG_BOX;
	current_object->speed_z = 0;
	current_object->screen_y = 0;
	current_object->hitbox_offset_x = -32;
	current_object->hitbox_offset_y = -96;
	current_object->direction = 0x300u;
	start_animation(boulder_animation_data, 4, 0u);
	current_object->handler = boulder_wait;
	current_object->boulder.wait_timer = 120;
	current_object->speed = 0x30000;
	game->group_leader_0_held = 0xFFu;
	add_to_rider_list();
}

/* Waits in the rider list until scroll_position reaches 15104, or for wait_timer (120) frames once it is
   past 14336, then boulder_roll. */
void boulder_wait(void)
{
	if (game->scroll_position >= 15104u || (game->scroll_position >= 14336u && current_object->boulder.wait_timer-- <= 1))
	{
		current_object->handler = boulder_roll;
		boulder_roll();
		return;
	}
	add_to_rider_list();
}

/* Rolls just ahead of the bridge collapse: x = group_leaders[0]'s x - 48, speed_x from chaser_speed,
   group_leader_0_held cleared; the first time x_int is 384 or less, camera shake and the earthquake
   sound. Where there is no floor block (floor height 2047) its z is 560; touchable, a rider, deleted
   below screen y 384. */
void boulder_roll(void)
{
	current_object->health = 127;
	if ((current_object->flags & BOULDER_HEARD) == 0u && current_object->x_int <= 384)
	{
		current_object->flags |= BOULDER_HEARD;
		game->camera_shake_active = 1u;
		play_sound(SOUND_EARTHQUAKE);
	}
	game->group_leader_0_held = 0u;
	current_object->x = object_or_first(game->group_leaders[0])->x;
	current_object->x_int -= 48;
	current_object->speed_x = -((uint16_t)game->chaser_speed << 12);
	current_object->speed_y = 0;
	find_floor();
	if ((int16_t)current_object->floor_block < 0)
	{
		current_object->speed_z += 0x6000;
		current_object->z += current_object->speed_z;
	}
	else
	{
		current_object->z = current_object->floor_z;
		if (current_object->z_int == 2047)
			current_object->z_int = 560;
	}
	animate();
	project_object();
	if (current_object->screen_y >= 384)
	{
		delete_current_object();
		return;
	}
	add_to_touchable_list();
	add_to_rider_list();
	queue_sprite_at_previous_floor();
}

/* The brick wall with a stone doorway at the start of stage 4, on its floor, with 16 pieces to burst
   into (door_fragments); then door_wall_wait_to_burst. */
void door_wall_start(void)
{
	current_object->sprite_flags = 0x1000u;
	current_object->sprite_palette = 0x9110u;
	current_object->sprite_frame = 0x6EB0u;
	current_object->door_wall.fragment = door_fragments_data;
	current_object->door_wall.pieces_left = 16;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->x = -0xE2E0000;
	current_object->y = 0xF310000;
	current_object->handler = door_wall_wait_to_burst;
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
}

/* Drawn until scene_step reaches 3; then it bursts into pieces_left (16) fragments (rock_debris_fly) at
   random spots up to 63 pixels from its screen position, with random speeds and the animation of each
   door_fragments record, and deletes itself. */
void door_wall_wait_to_burst(void)
{
	if ((int8_t)game->scene_step < 3)
	{
		update_screen_position();
		queue_sprite();
		return;
	}
	while (current_object->door_wall.pieces_left-- >= 1)
	{
		const struct door_fragment *record = NULL;
		struct object *fragment = NULL;
		uint32_t random_value = 0, spread = 0;

		if (game->free_object_count == 0)
			break;
		fragment = allocate_object();
		fragment->screen_x = current_object->screen_x;
		fragment->screen_y = current_object->screen_y;
		random_value = next_random();
		fragment->screen_x += random_value & 0x3Fu;
		fragment->screen_y += (random_value >> 16) & 0x3Fu;
		fragment->rock_debris.speed_x_16 = (random_value & 0xFFu) + 4u;
		spread = (random_value >> 17) & 0xFFu;
		if ((random_value & 0x10000u) != 0u)
			fragment->rock_debris.speed_y_16 = -spread - 16u;
		else
			fragment->rock_debris.speed_y_16 = spread + 4u;
		record = current_object->door_wall.fragment;
		fragment->animation = record_at(rock_debris_animations_data, record->animation);
		current_object->door_wall.fragment = record + 1;
		fragment->sprite_flags = 0u;
		fragment->sprite_palette = 0x8240u;
		fragment->rock_debris.x_16 = fragment->screen_x * 16;
		fragment->rock_debris.y_16 = fragment->screen_y * 16;
		fragment->animation_frame = 0u;
		fragment->animation_speed = 4;
		fragment->animation_timer = 0;
		fragment->flags = 0u;
		fragment->sprite_scale = 0x100;
		fragment->handler = rock_debris_fly;
	}
	delete_current_object();
}

/* door_roller.state; nothing sets the last one */
enum
{
	DOOR_ROLLER_WAIT,
	DOOR_ROLLER_DROP,
	DOOR_ROLLER_ROLL_OUT,
	DOOR_ROLLER_RIDE,
	DOOR_ROLLER_WAIT_UNUSED,
};

/* Called by stage_04_quakes_start: places four spiked rollers behind the door from door_roller_layout (x, y,
   first frame; spiked_roller_animation, speed_z -8.0, roll_out_timer 8) on their floors, with
   door_roller_update; current_object is left on the last one. */
void spawn_door_rollers(void)
{
	for (game->door_rollers_left = 4; game->door_rollers_left > 0; game->door_rollers_left--)
	{
		struct object *roller = allocate_object_outside_loop();
		const struct door_roller_spawn *spawn = NULL;

		if (roller == NULL)
			break;
		current_object = roller;
		spawn = &door_roller_layout[game->door_rollers_left];
		current_object->x_int = spawn->x;
		current_object->x_fraction = 0u;
		current_object->y_int = spawn->y;
		current_object->y_fraction = 0u;
		current_object->animation_frame = spawn->first_frame;
		current_object->sprite_flags = 0x1000u | SPRITE_ANCHOR_FEET;
		current_object->sprite_palette = 0x82F0u;
		current_object->hitbox_size_x = 16u;
		current_object->hitbox_size_y = 16u;
		current_object->hitbox_height = 40u;
		current_object->kind = CONTACT_CRAWLER;
		current_object->handler = door_roller_update;
		current_object->sprite_offset_x = 0;
		current_object->sprite_offset_y = 5;
		current_object->flags = FLAG_BOX;
		current_object->speed_z = -0x80000;
		current_object->door_roller.state = DOOR_ROLLER_WAIT;
		current_object->door_roller.roll_out_timer = 8;
		current_object->door_roller.off_screen = 0u;
		current_object->animation_speed = 4;
		current_object->animation_timer = 0;
		current_object->animation = spiked_roller_animation_data;
		current_object->sprite_frame = spiked_roller_frames[current_object->animation_frame];
		find_floor();
		current_object->z = current_object->floor_z;
	}
}

/* A roller behind the door: runs its state (door_roller.state); deleted once off_screen is set; animated,
   projected and, once the door has burst, queued (queue_sprite_at_base). */
void door_roller_update(void)
{
	switch (current_object->door_roller.state)
	{
	case DOOR_ROLLER_WAIT:
	case DOOR_ROLLER_WAIT_UNUSED:
		door_roller_wait();
		break;
	case DOOR_ROLLER_DROP:
		door_roller_drop();
		break;
	case DOOR_ROLLER_ROLL_OUT:
		door_roller_roll_out();
		break;
	case DOOR_ROLLER_RIDE:
		door_roller_ride();
		break;
	}
	if (current_object->door_roller.off_screen != 0u)
	{
		delete_current_object();
		return;
	}
	animate();
	project_object();
	if (current_object->door_roller.state == DOOR_ROLLER_WAIT)
		return;
	queue_sprite_at_base();
}

/* Waits for scene_step 3 (the door bursts), then DOOR_ROLLER_DROP. */
void door_roller_wait(void)
{
	current_object->health = 127;
	if ((int8_t)game->scene_step >= 3)
		current_object->door_roller.state++;
}

/* Flies out of the doorway (speed_z starts at -8.0) and falls 0x6000 a frame, moving 5 a frame along y,
   animated, in the rider list. On its floor: DOOR_ROLLER_ROLL_OUT and a camera shake, or deleted when
   there is no floor there (z_int 2048 or more). */
void door_roller_drop(void)
{
	current_object->health = 127;
	current_object->speed_z += 0x6000;
	current_object->z += current_object->speed_z;
	current_object->y_int += 5;
	animate();
	find_floor();
	if (current_object->z_int < current_object->floor_z_int)
	{
		add_to_rider_list();
		return;
	}
	current_object->door_roller.state++;
	current_object->z = current_object->floor_z;
	if (current_object->z_int >= 2048)
	{
		delete_current_object();
		return;
	}
	game->camera_shake_active = 1u;
	add_to_rider_list();
}

/* Rolls 1 along y a frame for roll_out_timer (8) frames, then sets the drop flag (bit 22), which drops
   the crumbling floor under it at once, and goes to DOOR_ROLLER_RIDE. */
void door_roller_roll_out(void)
{
	current_object->y_int++;
	if (current_object->door_roller.roll_out_timer-- <= 1)
	{
		current_object->flags |= FLAG_GIVING_WAY;
		current_object->door_roller.state++;
	}
}

/* Rides its platform, the bridge planks (z and floor_z = the platform's z), in the rider list until it
   is at screen y 304 or below; then sets off_screen, so door_roller_update deletes it. */
void door_roller_ride(void)
{
	if (current_object->screen_y < 304)
	{
		current_object->floor_z = object_or_first(current_object->platform)->z;
		current_object->z = current_object->floor_z;
		add_to_rider_list();
		return;
	}
	current_object->door_roller.off_screen = 0xFFu;
}

/* The fireball emitter near the end of stage 4: from the list fireball_emitter_lists gives for its
   sprite_frame it takes its x, y and floor height and keeps the rest, its shots, in shot; then
   fireball_emitter_update. It has no sprite. */
void fireball_emitter_start(void)
{
	const struct fireball_emitter_list *list = record_at(fireball_emitter_lists_data, fireball_emitter_lists[current_object->sprite_frame]);

	current_object->x_int = list->x;
	current_object->x_fraction = 0u;
	current_object->y_int = list->y;
	current_object->y_fraction = 0u;
	current_object->floor_z_int = list->floor_z;
	current_object->floor_z_fraction = 0u;
	current_object->fireball_emitter.shot = (const void *)(list + 1);
	current_object->flags = 0u;
	find_floor();
	current_object->handler = fireball_emitter_update;
}

/* Moves with the camera's ground speed for its floor's slope (compute_camera_slope_speed) while screen_y
   is -64 or more, on its floor. When scroll_position reaches the next shot it spawns a fireball
   (bouncing_fireball_update) at the shot's x and dy with its speeds, fireball_types looks and a shadow;
   deleted after the last shot. */
void fireball_emitter_update(void)
{
	const struct fireball_shot *shot = NULL;
	const struct fireball_type *type = NULL;
	struct object *fireball = NULL;

	project_object();
	if (current_object->screen_y >= -64)
	{
		uint32_t slope_factor = 0, slope_speed = 0;

		if ((current_object->floor_slope | current_object->floor_type) != 0u)
			slope_factor = floor_slope_factors[current_object->floor_slope * 2];
		compute_camera_slope_speed(slope_factor);
		slope_speed = game->camera_slope_speed >> 14;
		current_object->x += (int32_t)(sine_table[game->camera_slope_direction] * slope_speed) >> 7;
		current_object->y -= (int32_t)(cosine_table[game->camera_slope_direction] * slope_speed) >> 7;
	}
	find_floor();
	current_object->z = current_object->floor_z;
	if (game->scroll_position < current_object->fireball_emitter.shot->position)
	{
		add_to_rider_list();
		return;
	}
	if (game->free_object_count <= 0 || game->free_piece_count <= 0)
		return;
	fireball = allocate_object();
	fireball->handler = bouncing_fireball_update;
	fireball->flags = 0u;
	fireball->hitbox_size_y = 0u;
	fireball->kind = CONTACT_FIREBALL;
	fireball->z = current_object->floor_z;
	fireball->y = current_object->y;
	shot = current_object->fireball_emitter.shot;
	fireball->x_int = shot->x;
	fireball->x_fraction = 0u;
	fireball->y_int += shot->dy;
	fireball->speed_y = shot->speed_y * 0x100;
	fireball->speed_x = 0;
	fireball->speed_z = shot->speed_z * 0x100;
	type = record_at(fireball_types_data, shot->type);
	fireball->sprite_flags = type->sprite_flags;
	fireball->sprite_palette = type->sprite_palette;
	fireball->sprite_scale = type->sprite_scale;
	fireball->hitbox_height = type->hitbox_height;
	fireball->hitbox_size_x = type->hitbox_size_x;
	fireball->sprite_offset_x = type->sprite_offset_x;
	fireball->sprite_offset_y = type->sprite_offset_y;
	fireball->hitbox_centre_x = type->hitbox_centre_x;
	fireball->hitbox_centre_y = type->hitbox_centre_y;
	fireball->animation = record_at(blank_fireball_animation_data, type->animation);
	fireball->animation_frame = 0u;
	fireball->animation_timer = 0;
	fireball->animation_speed = 4;
	current_object = fireball;
	create_child_shadow(current_object->hitbox_size_x == 0u ? 0x30u : 0x180u);
	current_object = object_cursor;
	current_object->fireball_emitter.shot = current_object->fireball_emitter.shot + 1;
	if ((int16_t)current_object->fireball_emitter.shot->type < 0)
	{
		delete_current_object();
		return;
	}
	add_to_rider_list();
}

/* A fireball: moves by speed_x and speed_y, falls 0x6000 a frame and bounces off its floor at half speed
   (the hit sound when it goes back up at 2 or more). Deleted with its shadow once it has left the screen;
   else animated, touchable if it has a hitbox_size_x, a rider, queued, its shadow at its floor, blinking
   while on a platform. */
void bouncing_fireball_update(void)
{
	int16_t shadow_dx = 0;

	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	find_floor();
	current_object->speed_z += 0x6000;
	current_object->z += current_object->speed_z;
	if (current_object->floor_z <= current_object->z)
	{
		current_object->speed_z = -current_object->speed_z >> 1;
		current_object->z = current_object->floor_z;
		if (current_object->speed_z_int <= -2)
			play_sound(SOUND_HIT);
	}
	project_object();
	if (check_left_screen())
	{
		if (current_object->child != NULL)
			free_piece(current_object->child);
		delete_current_object();
		return;
	}
	animate();
	if (current_object->hitbox_size_x != 0u)
		add_to_touchable_list();
	current_object->flags &= ~FLAG_WAS_ON_PLATFORM;
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
		current_object->flags |= FLAG_WAS_ON_PLATFORM;
	add_to_rider_list();
	queue_sprite();
	shadow_dx = current_object->hitbox_size_x == 0u ? 0 : 8;
	if (current_object->floor_block < 0 || current_object->child == NULL)
		return;
	current_object = object_cursor->child;
	current_object->screen_x = object_cursor->projected_x - game->view_x + shadow_dx;
	current_object->screen_y = ((int32_t)((uint32_t)object_cursor->projected_y + object_cursor->floor_z) >> 16) - game->view_y - 3;
	current_object->sprite_palette = 0x9FFEu;
	if ((object_cursor->flags & FLAG_WAS_ON_PLATFORM) != 0u)
	{
		/* blinking: drawn every other frame; the frames it is not, current_object is left on the shadow */
		current_object->sprite_palette = 0x87A0u;
		current_object->shadow_blink = ~current_object->shadow_blink;
		if (current_object->shadow_blink != 0u)
			return;
	}
	queue_sprite_at_depth(current_object->screen_y - 16);
	current_object = object_cursor;
}

/* Unused: an empty function after bouncing_fireball_update. */
void bouncing_fireball_update_unused(void)
{

}

/* Unused: knocks the object flying: speed_z -8.0, the direction and speed of the object that touched it
   (touched_by), the direction turned one way or the other by bit 0 of speed_int,
   set_speed_from_direction; then knocked_object_fly. */
void bouncing_fireball_knocked_away(void)
{
	const struct object *toucher = object_or_first(current_object->touched_by);

	current_object->speed_z = -0x80000;
	current_object->direction = toucher->direction;
	current_object->speed = toucher->speed;
	current_object->direction = (current_object->direction + ((current_object->speed_int & 1) != 0 ? -0x80 : 0x80)) & 0x3FF;
	set_speed_from_direction();
	current_object->handler = knocked_object_fly;
	knocked_object_fly();
}

/* Unused: flies with gravity (speed_z + 0x6000 a frame) by speed_x, speed_y and speed_z with no floor
   test, animated and queued until is_off_screen; then frees its child piece and deletes itself. Only
   bouncing_fireball_knocked_away sets it. */
void knocked_object_fly(void)
{
	current_object->speed_z += 0x6000;
	current_object->z += current_object->speed_z;
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	project_object();
	if (!is_off_screen())
	{
		animate();
		queue_sprite();
		return;
	}
	if (current_object->child != NULL)
		free_piece(current_object->child);
	delete_current_object();
}
