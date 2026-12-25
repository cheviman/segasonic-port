/**
 *    Name:        objects/stage_0a.c
 *    Description: stage A's objects, the sand: the cactus, the centipede, the wall pieces, the shaking blocks, the sand rock, the sand arch, the stepped wall, the tornado and the whirlwinds it throws, quicksand, sinkholes, the collapsing sand blocks
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* marks objects of this file keep in their own flags */
#define FLAG_REMOVE_ME 0x400u
#define CHASER_STARTED 0x80000000u
#define QUICKSAND_UNDRAWN 0x1u

/* A cactus with its small shadow, flipped when spawn_arg_1 is set. */
void cactus_init(void)
{
	current_object->sprite_frame = 0x77D8u;
	current_object->sprite_palette = 0x9070u;
	current_object->handler = cactus_update;
	if (current_object->spawn_arg_1 != 0u)
		current_object->sprite_flags |= SPRITE_FLIP_X;
	current_object = current_object->child;
	current_object->sprite_frame = 0x5D80u;
	current_object->sprite_palette = 0x87A0u;
	current_object->sprite_scale = 0x60;
}

/* The cactus, sorted by the floor under it, and its shadow on the floor. */
static void cactus_draw(void)
{
	uint8_t bucket = 0;

	queue_sprite_at_floor();
	current_object = current_object->child;
	bucket = place_sprite_at_cursor_floor();
	queue_sprite_in_bucket(bucket);
}

/* A frame of a lifted cactus: it circles ever wider and rises ever faster. */
static void cactus_spiral(void)
{
	current_object->cactus.angle -= 16u;
	current_object->cactus.angle &= 0x3FFu;
	current_object->cactus.spiral_speed += 0x18u;
	direction_to_speed(current_object->cactus.spiral_speed, current_object->cactus.angle, &current_object->speed_x, &current_object->speed_y);
	current_object->speed_z -= 0xC00;
	cactus_draw();
}

/* A cactus rests on its floor until the tornado comes near; then it spirals up off the screen. */
void cactus_update(void)
{
	struct object *tornado = NULL;
	struct object no_tornado = {0};

	move_object_projected();
	if (delete_if_off_screen())
		return;
	if (current_object->cactus.lifted != 0u)
	{
		cactus_spiral();
		return;
	}
	tornado = game->tornado_object;
	/* without a tornado the distance is taken to a place far off the stage */
	no_tornado.projected_x = -29984;
	no_tornado.projected_y_int = -1887;
	distance_to_object(tornado != NULL ? tornado : &no_tornado);
	if (game->nearest_player_distance <= 96)
	{
		current_object->cactus.lifted = 1u;
		current_object->sprite_frame = 0x77E0u;
		current_object->speed_z = -0xC001;
		cactus_spiral();
		return;
	}
	fall_to_floor();
	cactus_draw();
}

/* A small whirlwind where the tornado is, each spinning at its own pace. */
void spawn_whirlwind(void)
{
	struct object *whirlwind = NULL;

	game->spawn_count = 1u;
	whirlwind = spawn_object_with_pieces(NULL);
	if (whirlwind != NULL)
	{
		current_object = whirlwind;
		copy_position_to(current_object);
		game->whirlwind_spin_step += 11u;
		game->whirlwind_spin_step &= 0x3Fu;
		current_object->sprite_palette = 0x90F0u;
		current_object->whirlwind.spin_step = game->whirlwind_spin_step;
		current_object->hitbox_size_x = 8u;
		current_object->hitbox_height = 40u;
		current_object->kind = CONTACT_WHIRLWIND;
		current_object->handler = whirlwind_aim;
	}
}

/* The whirlwind heads for the farthest player, then moves. */
void whirlwind_aim(void)
{
	int16_t farthest_distance = 0;

	face_nearest_player(0u);
	game->distance_to_player_1++;
	game->distance_to_player_2++;
	game->distance_to_player_3++;
	farthest_distance = game->distance_to_player_1;
	current_object->direction = game->direction_to_player_1;
	if (farthest_distance < game->distance_to_player_2)
	{
		farthest_distance = game->distance_to_player_2 + 1u;
		current_object->direction = game->direction_to_player_2;
	}
	/* bug kept: with player 3 the farthest it heads for player 2 */
	if (farthest_distance < game->distance_to_player_3)
		current_object->direction = game->direction_to_player_2;
	current_object->speed = (uint16_t)game->nearest_player_distance * 3u;
	current_object->whirlwind.timer = 240;
	current_object->handler = whirlwind_move;
	whirlwind_move();
}

/* Stops the whirlwind and starts it vanishing. */
static void whirlwind_start_vanish(void)
{
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_object->whirlwind.frame_index = 0;
	current_object->handler = whirlwind_vanish;
	whirlwind_vanish();
}

/* The whirlwind circles as it goes, until its time is up or it touches something. */
void whirlwind_move(void)
{
	int32_t forward_x = 0, forward_y = 0;

	if (current_object->whirlwind.timer <= 0)
	{
		whirlwind_start_vanish();
		return;
	}
	current_object->whirlwind.timer--;
	if ((current_object->flags & FLAG_TOUCHED) != 0u)
	{
		whirlwind_start_vanish();
		return;
	}
	move_object_projected();
	if (delete_if_off_screen())
		return;
	current_object->whirlwind.spin_angle = (current_object->whirlwind.spin_angle + current_object->whirlwind.spin_step) & 0x3FFu;
	direction_to_speed(0x100u, current_object->whirlwind.spin_angle, &current_object->speed_x, &current_object->speed_y);
	direction_to_speed(current_object->speed, current_object->direction, &forward_x, &forward_y);
	current_object->speed_x += forward_x;
	current_object->speed_y += forward_y;
	current_object->whirlwind.frame_index = (current_object->whirlwind.frame_index + 1) & 3;
	current_object->sprite_frame = whirlwind_sprites[current_object->whirlwind.frame_index];
	queue_sprite();
	add_to_touchable_list();
}

/* The whirlwind fades out frame by frame, still touchable, then goes. */
void whirlwind_vanish(void)
{
	move_object_projected();
	current_object->whirlwind.timer = (current_object->whirlwind.timer + 1) & 1;
	if (current_object->whirlwind.timer == 0)
	{
		current_object->sprite_frame = whirlwind_vanish_sprites[current_object->whirlwind.frame_index];
		current_object->whirlwind.frame_index++;
		if (current_object->whirlwind.frame_index > 7)
		{
			delete_object_and_children();
			return;
		}
	}
	queue_sprite();
	add_to_touchable_list();
}

/* The points of the head's path the body follows (centipede_path_points), a ring. */
#define CENTIPEDE_PATH_LENGTH 51

/* game->centipede_command, what the head tells its body */
enum { CENTIPEDE_CRAWL = 0, CENTIPEDE_HOLD = 1, CENTIPEDE_GONE = 9 };

/* The centipede: its head, nine body segments and a tail, each with a shadow; every piece waits a little
   longer than the one before to follow. */
void centipede_init(void)
{
	struct object *last = NULL;
	uint16_t number = 0;
	struct object *piece = NULL, *segment_ahead = NULL;

	current_object->hitbox_size_x = 16u;
	current_object->hitbox_height = 50u;
	current_object->kind = CONTACT_HURT_IN_PLACE;
	current_object->sprite_frame = 0x7940u;
	current_object->sprite_palette = 0x9270u;
	current_object = current_object->child;
	current_object->sprite_frame = 0x5D80u;
	current_object->sprite_palette = 0x87A0u;
	for (number = 1u; number <= 10; number++)
	{
		segment_ahead = current_object;
		game->spawn_count = 2u;
		/* a failed spawn goes on with the last shadow (none at first) */
		piece = object_or_held(spawn_object_with_pieces(&last), piece);
		copy_position_to(piece);
		piece->sprite_frame = 0x7980u;
		piece->sprite_palette = 0x9270u;
		piece->handler = centipede_segment_wait;
		piece->centipede.path_index = number * 5u;
		current_object = piece;
		piece = piece->child;
		piece->sprite_frame = 0x5D80u;
		piece->sprite_palette = 0x87A0u;
		piece->sprite_scale = 0xA0;
	}
	current_object->centipede.segment_ahead = segment_ahead;
	current_object->sprite_scale = 0x100;
	current_object->sprite_frame = 0x7A08u;
	current_object->sprite_palette = 0x9270u;
	current_object->handler = centipede_tail_wait;
	current_object = object_cursor;
	current_object->handler = centipede_chase;
	game->centipede_command = CENTIPEDE_CRAWL;
	add_to_rider_list();
}

/* The puff of a piece that has just landed. */
static void centipede_puff_on_landing(void)
{
	if (current_object->centipede.hop_timer == 90)
		spawn_centipede_sand_puff();
}

/* The head turns toward the nearest player, unless it is falling, and moves. */
static void centipede_aim_and_move(void)
{
	game->nearest_player_distance = 0;
	game->centipede_command = CENTIPEDE_CRAWL;
	if (current_object->speed_z <= 0)
	{
		const struct object *last_touchable = game->touchable_list;

		add_to_touchable_list();
		/* bug kept: with nobody to face, it turns by the place in the pool of the object that joined the list before it */
		face_nearest_player(last_touchable == NULL ? 0xFFFFu : (uint16_t)((last_touchable - game->objects) * 160));
		if (game->nearest_player_floor_z >= 2048)
			current_object->anchor_y = 0;
	}
	centipede_move();
}

/* The centipede's head follows the nearest player until scroll_position passes spawn_arg_1. With nobody in
   play it stays on its last path point and holds the body. */
void centipede_chase(void)
{
	const struct centipede_path_point *last_point = NULL;
	struct centipede_path_point *point = NULL;
	uint8_t write_index = 0;

	move_object_projected();
	if (game->scroll_position > current_object->spawn_arg_1)
	{
		current_object->handler = centipede_leave;
		centipede_aim_and_move();
		return;
	}
	if ((int8_t)game->active_player_count > 0)
	{
		centipede_aim_and_move();
		return;
	}
	write_index = current_object->centipede.path_write_index;
	last_point = &game->centipede_path_points[write_index == 0u ? CENTIPEDE_PATH_LENGTH - 1 : write_index - 1];
	current_object->projected_x = last_point->projected_x;
	current_object->projected_y_int = last_point->projected_y;
	point = &game->centipede_path_points[write_index];
	point->projected_x = current_object->projected_x;
	point->projected_y = current_object->projected_y_int;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_object->anchor_y = 640;
	game->centipede_command = CENTIPEDE_HOLD;
	centipede_hop();
	centipede_puff_on_landing();
	draw_centipede_piece();
}

/* The head goes off along spawn_arg_2; once off the screen the body goes too. */
void centipede_leave(void)
{
	move_object_projected();
	if (delete_if_off_screen())
	{
		game->centipede_command = CENTIPEDE_GONE;
		return;
	}
	game->centipede_command = CENTIPEDE_CRAWL;
	current_object->direction = current_object->spawn_arg_2;
	game->nearest_player_distance = 31;
	game->nearest_player_dx = 0;
	centipede_move();
}

/* The head's step: it weaves along its way, faster the further the player, and writes the path the body
   follows unless it holds. */
void centipede_move(void)
{
	uint32_t speed = 0;
	int32_t wobble_x = 0, wobble_y = 0;
	int16_t direction = 0;
	struct centipede_path_point *point = NULL;

	direction = current_object->direction;
	current_object->sprite_frame = centipede_head_frames[(direction / 146 + 1) & 7];
	/* bug kept: bit 16 of twice the distance stays */
	speed = (((uint16_t)game->nearest_player_distance * 2u) & 0x103FFu) + 0x100u;
	direction_to_speed(speed * 2u, current_object->direction, &current_object->speed_x, &current_object->speed_y);
	current_object->centipede.wobble_angle -= 16u;
	current_object->centipede.wobble_angle &= 0x3FFu;
	direction_to_speed(speed, current_object->centipede.wobble_angle, &wobble_x, &wobble_y);
	current_object->speed_x += wobble_x;
	current_object->speed_y += wobble_y;
	if (game->centipede_command != CENTIPEDE_HOLD)
	{
		point = &game->centipede_path_points[current_object->centipede.path_write_index];
		point->projected_x = current_object->projected_x;
		point->projected_y = current_object->projected_y_int;
		current_object->centipede.path_write_index++;
		if (current_object->centipede.path_write_index >= CENTIPEDE_PATH_LENGTH)
			current_object->centipede.path_write_index = 0;
	}
	centipede_hop();
	centipede_puff_on_landing();
	draw_centipede_piece();
}

/* A body segment counts its delay down, hopping in place, then follows. */
void centipede_segment_wait(void)
{
	current_object->centipede.path_index--;
	if (current_object->centipede.path_index <= 0)
	{
		current_object->handler = centipede_segment_follow;
		centipede_segment_follow();
		return;
	}
	centipede_hop();
	centipede_puff_on_landing();
	draw_centipede_piece();
}

/* A body segment takes the next path point unless the body is held, hops and is drawn like the head; goes
   when the head has gone. */
void centipede_segment_follow(void)
{
	move_object_projected();
	if (game->centipede_command == CENTIPEDE_GONE)
	{
		delete_object_and_children();
		return;
	}
	if (game->centipede_command != CENTIPEDE_HOLD)
		centipede_follow_path();
	centipede_hop();
	centipede_puff_on_landing();
	draw_centipede_piece();
}

/* The tail counts its delay down, hopping in place, then follows. */
void centipede_tail_wait(void)
{
	current_object->centipede.path_index--;
	if (current_object->centipede.path_index <= 0)
	{
		current_object->handler = centipede_tail_follow;
		centipede_tail_follow();
		return;
	}
	centipede_hop();
	centipede_puff_on_landing();
	draw_centipede_piece();
}

/* The tail: like a body segment, its sprite turned toward the segment ahead. */
void centipede_tail_follow(void)
{
	int16_t direction = 0;
	struct object *segment_ahead = NULL;

	move_object_projected();
	if (game->centipede_command == CENTIPEDE_GONE)
	{
		delete_object_and_children();
		return;
	}
	if (game->centipede_command != CENTIPEDE_HOLD)
	{
		segment_ahead = current_object->centipede.segment_ahead;
		direction_to_object(segment_ahead);
		direction = current_object->direction;
		current_object->sprite_frame = centipede_tail_frames[(direction / 146 + 5) & 7];
		centipede_follow_path();
	}
	centipede_hop();
	centipede_puff_on_landing();
	draw_centipede_piece();
}

/* Puts the piece on its next point of the head's path. */
void centipede_follow_path(void)
{
	const struct centipede_path_point *point = &game->centipede_path_points[current_object->centipede.path_index];

	current_object->projected_x = point->projected_x;
	current_object->projected_y_int = point->projected_y;
	current_object->centipede.path_index++;
	if (current_object->centipede.path_index >= CENTIPEDE_PATH_LENGTH)
		current_object->centipede.path_index = 0;
}

/* A piece hops: up while hop_timer runs, then down to its floor, and again. */
void centipede_hop(void)
{
	if (current_object->centipede.hop_timer == 0u)
	{
		fall_to_floor();
		current_object->speed_z -= 0x4000;
		if (current_object->z >= 8)
		{
			current_object->speed_z = 0;
			current_object->centipede.hop_timer = 90;
		}
	}
	else
	{
		current_object->centipede.hop_timer--;
		current_object->speed_z -= 0x600;
	}
}

/* Draws a centipede piece sorted by the floor under it, and its shadow just behind. */
void draw_centipede_piece(void)
{
	queue_sprite_at_floor();
	add_to_rider_list();
	current_object = current_object->child;
	place_sprite_at_cursor_floor();
	queue_sprite_at_depth(current_object->screen_y - 10u);
}

/* A puff of sand where a centipede piece lands. */
void spawn_centipede_sand_puff(void)
{
	struct object *puff = NULL;

	game->spawn_count = 1u;
	puff = spawn_object_with_pieces(NULL);
	if (puff == NULL)
		return;
	copy_position_to(puff);
	puff->projected_y_int += 6u;
	puff->sand_puff.lifetime = 45;
	puff->sprite_frame = 0x75A8u;
	puff->sprite_palette = 0x1020u;
	puff->sprite_scale = 0x180;
	puff->handler = sand_puff_start;
}

/* The puff takes its place, then animates from the next frame. */
void sand_puff_start(void)
{
	unproject_object();
	add_to_rider_list();
	current_object->handler = sand_puff_animate;
}

/* The puff runs through its frames for its lifetime, or until it is over a pit. */
void sand_puff_animate(void)
{
	unproject_object();
	if (current_object->floor_z_int >= 2048)
	{
		delete_object_and_children();
		return;
	}
	if (current_object->sand_puff.lifetime-- == 0u)
	{
		delete_object_and_children();
		return;
	}
	current_object->sand_puff.frame_index++;
	if (current_object->sand_puff.frame_index > 2)
		current_object->sand_puff.frame_index = 0;
	current_object->sprite_frame = sand_puff_frames[current_object->sand_puff.frame_index];
	queue_sprite();
	add_to_rider_list();
}

/* A piece of green stone wall. Its box is set but never used: it is only drawn. */
void wall_piece_init(void)
{
	const struct hitbox_size_and_offset *box = NULL;

	current_object->sprite_frame = wall_piece_frames[current_object->spawn_arg_1];
	current_object->sprite_palette = 0x9080u;
	current_object->handler = wall_piece_draw;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_height = 40u;
	box = &wall_piece_boxes[current_object->spawn_arg_1];
	current_object->hitbox_size_x = box->size_x;
	current_object->hitbox_size_y = box->size_y;
	current_object->hitbox_offset_x = box->offset_x;
	current_object->hitbox_offset_y = box->offset_y;
}

/* The wall piece, drawn a little in front near the top of the screen. */
void wall_piece_draw(void)
{
	int16_t depth = 0;

	unproject_object();
	if (delete_if_off_screen())
		return;
	depth = current_object->screen_y;
	if (depth <= 224)
	{
		depth += 20;
		if (depth > 238)
			depth = 238;
	}
	queue_sprite_at_depth(depth);
}

/* A shaking block with one more part: a second block, or its shadow strip. Tried again next frame without a
   free piece. */
void shaking_block_init(void)
{
	const struct hitbox_size_and_offset *box = NULL;
	struct object *part = NULL;

	current_object->sprite_palette = 0x9050u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_height = 40u;
	box = &shaking_block_boxes[current_object->spawn_arg_1];
	current_object->hitbox_size_x = box->size_x;
	current_object->hitbox_size_y = box->size_y;
	current_object->hitbox_offset_x = box->offset_x;
	current_object->hitbox_offset_y = box->offset_y;
	game->spawn_count = 1u;
	part = add_pieces_to_current_object();
	if (part == NULL)
		return;
	if (current_object->spawn_arg_1 != 0u)
	{
		part->sprite_frame = 0x7AA0u;
		part->sprite_palette = 0x9050u;
	}
	else
	{
		part->sprite_frame = 0x7570u;
		part->sprite_palette = 0x1060u;
	}
	current_object->handler = shaking_block_animate;
}

/* The block shakes through its frames: behind everything with its shadow, or in front of everything with
   its second block. */
void shaking_block_animate(void)
{
	uint8_t bucket = 0;

	unproject_object();
	if (delete_if_off_screen())
		return;
	if (current_object->shaking_block.frame_timer-- == 0u)
	{
		current_object->shaking_block.frame_timer = 2;
		current_object->sprite_frame = shaking_block_frames[current_object->shaking_block.frame_index + current_object->spawn_arg_1 * 3u];
		current_object->shaking_block.frame_index++;
		if (current_object->shaking_block.frame_index > 2)
			current_object->shaking_block.frame_index = 0;
	}
	if (current_object->spawn_arg_1 == 0u)
	{
		queue_sprite_in_bucket(255u);
		current_object = current_object->child;
		bucket = place_sprite_at_cursor_floor();
		current_object->screen_x -= 16u;
		current_object->screen_y += 7u;
		queue_sprite_in_bucket(bucket);
	}
	else
	{
		queue_sprite_in_bucket(0u);
		current_object = current_object->child;
		place_sprite_near_cursor(-40, 32);
		queue_sprite_in_bucket(0u);
	}
}

/* A sandstone boulder and its second part, solid. */
void sand_rock_init(void)
{
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = 0x7BA8u;
	current_object->sprite_palette = 0x9010u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 34u;
	current_object->hitbox_size_y = 33u;
	current_object->hitbox_offset_x = -33;
	current_object->hitbox_offset_y = 3;
	current_object->hitbox_height = 32u;
	current_object->kind = CONTACT_SOLID;
	current_object->handler = sand_rock_update;
	current_object = current_object->child;
	current_object->sprite_flags = 0u;
	current_object->sprite_palette = 0x9010u;
}

/* At the first touch the boulder gives out its rings, if it has any, and crumbles. */
void sand_rock_update(void)
{
	unproject_object();
	fall_to_floor();
	if (delete_if_off_screen())
		return;
	if (current_object->sand_rock.crumbling != 0u)
	{
		sand_rock_crumble();
		return;
	}
	if ((current_object->flags & FLAG_TOUCHED) == 0u)
	{
		sand_rock_draw();
		return;
	}
	current_object->sand_rock.crumbling = 1u;
	if (current_object->sand_ring_count == 0u)
	{
		sand_rock_crumble();
		return;
	}
	game->released_ring_flip = 0u;
	game->rings_to_release = current_object->sand_ring_count;
	game->released_ring_angle = current_object->spawn_arg_2;
	drop_rings();
	sand_rock_draw();
}

/* The boulder and its part step through the crumbling frames, one apart, then go. */
void sand_rock_crumble(void)
{
	uint32_t frame = 0;

	current_object->sand_rock.frame_count++;
	if (current_object->sand_rock.frame_count <= 1)
	{
		sand_rock_draw();
		return;
	}
	if (current_object->sand_rock.crumble_frame <= 13)
	{
		frame = current_object->sand_rock.crumble_frame;
		current_object->sprite_frame = sand_rock_crumble_frames[frame];
		current_object->sand_rock.frame_count = 0;
		current_object->sand_rock.crumble_frame++;
		frame++;
		if (frame <= 13u)
			current_object->child->sprite_frame = sand_rock_crumble_frames[frame];
		sand_rock_draw();
		return;
	}
	current_object->sand_rock.frame_count = 0;
	current_object->sand_rock.crumble_frame = 0;
	current_object->sand_rock.crumbling = 0u;
	current_object->sprite_frame = sand_rock_crumble_frames[0];
	delete_object_and_children();
}

/* Draws the boulder; touchable while whole. */
void sand_rock_draw(void)
{
	queue_sprite_at_depth(current_object->screen_y + 20u);
	if (current_object->sand_rock.crumble_frame == 0)
		add_to_touchable_list();
}

/* Unused: draws the boulder's part over it. */
void sand_rock_draw_piece(void)
{
	current_object = object_cursor->child;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	queue_sprite_at_depth(current_object->screen_y + 31u);
}

/* A row of sand balls under the sand: the unseen leader and its balls, each a step further along and later
   in its bobbing than the one before. */
void sand_arch_init(void)
{
	struct object *last = NULL;
	uint16_t ball_phase = 0, phase_spacing = 0;
	uint32_t ball = 0, ball_count = 0;
	struct object *shadow = NULL, *piece = NULL;

	current_object->direction = current_object->arch_row_direction * 64u;
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = 0xA1C0u;
	current_object->sprite_palette = 0x9200u;
	current_object->handler = sand_arch_update;
	current_object = current_object->child;
	current_object->sprite_flags = 0u;
	current_object->sprite_frame = 0xA1C0u;
	current_object->sprite_palette = 0x87A0u;
	shadow = current_object;
	ball_count = (uint8_t)object_cursor->ball_count;
	phase_spacing = divide_s16(object_cursor->spawn_arg_2, (uint16_t)(ball_count + 1u));
	do
	{
		ball++;
		game->spawn_count = 2u;
		/* a failed spawn goes on with the last shadow (none at first) */
		piece = object_or_held(spawn_object_with_pieces(&last), piece);
		shadow->child = piece;
		copy_position_to(piece);
		piece->sprite_flags = 0u;
		piece->sprite_frame = 0xA1C0u;
		piece->sprite_palette = 0x9200u;
		piece->direction = object_cursor->direction;
		piece->hitbox_size_x = 16u;
		piece->hitbox_height = 16u;
		piece->kind = CONTACT_HURT_IN_PLACE;
		piece->handler = sand_arch_ball_init;
		ball_phase = (ball_phase - phase_spacing) & 0x3FFu;
		piece->sand_arch.bob_phase = ball_phase;
		piece->sand_arch.row_position = ball * 6u;
		piece = piece->child;
		piece->sprite_flags = 0u;
		piece->sprite_frame = 0xA1C0u;
		piece->sprite_palette = 0x87A0u;
		shadow = piece;
	} while (ball != ball_count);
}

/* The row's leader: only its shadow is drawn. Goes with its balls once all have fallen. The on-screen
   toggle it keeps in row_position is never read. */
void sand_arch_update(void)
{
	uint8_t bucket = 0;

	unproject_object();
	current_object->sand_arch.row_position = (current_object->sand_arch.row_position + is_on_screen()) & 1u;
	if (current_object->sand_arch.balls_gone < current_object->ball_count)
	{
		current_object = current_object->child;
		bucket = place_sprite_at_cursor_floor();
		queue_sprite_in_bucket(bucket);
		current_object = object_cursor;
		return;
	}
	delete_object_and_children();
}

/* Puts the ball at its place along the row. */
void sand_arch_ball_init(void)
{
	direction_to_speed(0x200u * current_object->sand_arch.row_position, current_object->direction, &current_object->speed_x, &current_object->speed_y);
	move_object_projected();
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	current_object->handler = sand_arch_ball_delay;
	sand_arch_ball_delay();
}

/* The ball waits its turn, unseen. */
void sand_arch_ball_delay(void)
{
	add_to_rider_list();
	current_object->sand_arch.bob_phase += 2u;
	if (current_object->sand_arch.bob_phase <= 1023)
	{
		sand_arch_ball_gone();
		return;
	}
	current_object->sand_arch.bob_phase &= 0x3FFu;
	current_object->handler = sand_arch_ball_move;
}

/* The ball bobs in and out of the sand as it goes, throwing spray at the surface. Over a pit it falls and
   counts itself gone. */
void sand_arch_ball_move(void)
{
	int16_t below_floor = 0;

	move_object_projected();
	add_to_touchable_list();
	add_to_rider_list();
	if (current_object->floor_z_int < 2048)
	{
		sand_arch_ball_bob();
		below_floor = current_object->z_int - current_object->floor_z_int;
		if (below_floor >= 16)
		{
			sand_arch_ball_gone();
			return;
		}
		if (below_floor < -8)
			queue_sprite_at_floor();
	}
	else
	{
		if (current_object->z_int >= 2048)
		{
			current_object = current_object->parent;
			current_object->sand_arch.balls_gone++;
			current_object = object_cursor;
			current_object->handler = sand_arch_ball_gone;
		}
		fall_to_floor();
		queue_sprite_at_floor();
	}
	if ((int16_t)(current_object->floor_z_int - current_object->z_int) <= 16)
	{
		current_object = current_object->child;
		/* the part's direction is the spray's frame timer */
		if (current_object->direction-- == 0u)
		{
			current_object->direction = 2u;
			current_object->sprite_frame = sand_arch_spray_frames[current_object->piece_frame];
			current_object->sprite_palette = 0x9020u;
			current_object->piece_frame = (current_object->piece_frame + 1) & 3;
		}
		place_sprite_near_cursor(0u, 8u);
		current_object->screen_y -= object_cursor->z_int - object_cursor->floor_z_int;
		queue_sprite();
		sand_arch_ball_gone();
		return;
	}
	current_object = current_object->child;
	current_object->sprite_frame = 0xA1C0u;
	current_object->sprite_palette = 0x87A0u;
	place_sprite_near_cursor(0u, (uint16_t)(object_cursor->floor_z_int - object_cursor->z_int));
	queue_sprite_at_depth(current_object->screen_y - 16u);
	current_object->piece_frame = 0;
	sand_arch_ball_gone();
}

/* Does nothing: a ball that fell out of the stage, until its leader removes the row. The other ball code
   ends in it too. */
void sand_arch_ball_gone(void)
{
}

/* The ball bobs up and down. */
void sand_arch_ball_bob(void)
{
	current_object->sand_arch.bob_phase += 12u;
	current_object->sand_arch.bob_phase &= 0x3FFu;
	current_object->speed_z = 0u - sine_table[current_object->sand_arch.bob_phase] * 12u;
}

/* A long green wall of five stepped panels, solid. */
void stepped_wall_init(void)
{
	current_object->sprite_flags = 6u;
	current_object->sprite_frame = 0xB670u;
	current_object->sprite_palette = 0x8D60u | 0x2000u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 29u;
	current_object->hitbox_size_y = 220u;
	current_object->hitbox_offset_x = 115;
	current_object->hitbox_offset_y = -126;
	current_object->hitbox_height = 128u;
	current_object->kind = CONTACT_SOLID_STURDY;
	current_object->handler = stepped_wall_draw;
}

/* The stepped wall, behind everything. */
void stepped_wall_draw(void)
{
	unproject_object();
	if (!delete_if_off_screen())
	{
		queue_sprite_in_bucket(255u);
		add_to_touchable_list();
	}
}

#define TORNADO_COLUMNS 5

/* A tornado's heading is direction >> 8 (enum quarter). A full turn counts as minus y for its records,
   hazards and rear zone, and as plus y where it moves and tests the screen. */

/* The tornado's five columns, spread round it with growing radius. Each keeps its own angle offset,
   radius and how fast the radius changes. */
static void tornado_add_columns(void)
{
	uint16_t angle_offset = 0, radius = 0x4000u;
	uint32_t i = 0;
	struct object *column = NULL, *column_top = NULL;

	for (i = 0; i < TORNADO_COLUMNS; i++)
	{
		column = object_or_held(allocate_object(), column);
		column->sprite_flags = 0x1004u;
		column->sprite_palette = 0x1100u;
		column->handler = tornado_column_circle;
		column->flags = 0u;
		column->sprite_offset_x = 0;
		column->sprite_offset_y = 0;
		column->tornado_column.radius_step = 512u;
		column->tornado_column.radius = radius;
		radius += 0x2000u;
		column->tornado_column.angle_offset = angle_offset;
		angle_offset += 204u;
		column->animation = tornado_column_animation_data;
		column->animation_frame = 0u;
		column->animation_speed = 1;
		column->animation_timer = 0;
		current_object->tornado.columns[i] = column;
		column->parent = current_object;
		column->child = NULL;
		column_top = allocate_piece();
		if (column_top != NULL)
		{
			column_top->sprite_flags = 0x1004u;
			column_top->sprite_palette = 0x1100u;
			column->child = column_top;
		}
	}
}

/* The tornado of the stage list: waits while the sand blocks' leader is out, takes its place, lists and
   script from tornado_records, and adds its zone behind and its columns. */
void tornado_start(void)
{
	const struct tornado_start_record *record = NULL;

	if (game->sand_block_leader_active != 0u && (current_object->sprite_frame != 1u || game->scroll_position < 39936u))
		return;
	record = record_at(tornado_records_data, tornado_records[current_object->sprite_frame]);
	current_object->x_int = record->x;
	current_object->x_fraction = 0u;
	current_object->y_int = record->y;
	current_object->y_fraction = 0u;
	current_object->animation = record_at(tornado_hazard_lists_data, record->hazard_list_offset);
	current_object->part_list = record_at(tornado_whirlwind_lists_data, record->whirlwind_list_offset);
	/* its script follows the start record */
	current_object->tornado.path = (const void *)(record + 1);
	current_object->flags = FLAG_BOX;
	current_object->chaser.holding_back = 0u;
	current_object->kind = CONTACT_TORNADO;
	current_object->chaser.wait_timer = 0;
	current_object->tornado.rotation_angle = 0u;
	current_object->hitbox_height = 112u;
	current_object->tornado.off_screen = 0xFFu;
	current_object->handler = tornado_move;
	game->chaser_object = current_object;
	game->tornado_object = current_object;
	game->group_leader_0_held = 0xFFu;
	if (current_object->sprite_frame == 0u)
	{
		game->players_frozen = 0xFFu;
		spawn_chaser_back_zone(1u);
	}
	else
		spawn_tornado_rear_zone();
	if (game->free_object_count >= TORNADO_COLUMNS)
		tornado_add_columns();
}

/* The tornado starts holding back: it stops at a screen threshold ahead until the hold ends. */
static void tornado_start_hold_back(void)
{
	current_object->chaser.holding_back = 0xFFu;
	current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
	current_object->chaser.base_speed = 0;
	current_object->chaser.hold_start_position = game->scroll_position;
	current_object->chaser.hold_timer = 255;
	current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
	if (current_object->direction < 256 || current_object->direction > 512)
		current_object->chaser.screen_threshold = 400;
	else
		current_object->chaser.screen_threshold = -80;
}

/* The tornado, a chaser: holds back while nobody is in play, one has a mishap or drops in; after its wait
   it loads the next script record once the scroll or its own place reaches it. */
void tornado_move(void)
{
	uint32_t flags = 0;
	bool reached = false;
	const struct tornado_path_step *step = NULL;

	if (game->map_screen_active != 0u)
	{
		tornado_remove_with_columns();
		return;
	}
	flags = current_object->flags;
	current_object->flags = flags | CHASER_STARTED;
	if ((flags & CHASER_STARTED) != 0u)
	{
		if (current_object->chaser.holding_back != 0u)
		{
			tornado_move_step();
			return;
		}
		if (game->no_player_in_play != 0u || game->player_mishap != 0u || game->player_dropping_in != 0u)
		{
			tornado_start_hold_back();
			tornado_move_step();
			return;
		}
	}
	if (game->current_game_mode != GAME_MODE_SCREEN_WIPE)
		current_object->chaser.wait_timer--;
	if (current_object->chaser.wait_timer > 0)
	{
		tornado_move_step();
		return;
	}
	current_object->chaser.wait_timer = 0;
	step = current_object->tornado.path;
	if (step->position <= game->scroll_position)
	{
		tornado_load_record(step);
		return;
	}
	switch (current_object->direction >> 8)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_FULL_TURN:
		reached = step->coordinate >= current_object->y_int;
		break;
	case QUARTER_X_UP:
		reached = current_object->x_int >= step->coordinate;
		break;
	case QUARTER_Y_UP:
		reached = current_object->y_int >= step->coordinate;
		break;
	case QUARTER_X_DOWN:
		reached = step->coordinate >= current_object->x_int;
		break;
	default:
		return;
	}
	if (reached)
		tornado_load_record(step);
	else
		tornado_move_step();
}

/* Loads a script record: threshold, speeds, wait and direction. A negative catch_up_factor ends the script:
   the tornado goes, opening the goal if base_speed is negative too. */
void tornado_load_record(const struct tornado_path_step *step)
{
	uint16_t size_x = 0, size_y = 0;

	if (step->catch_up_factor < 0)
	{
		if (step->base_speed < 0)
			game->goal_unlocked = 0xFFu;
		tornado_remove_with_columns();
		return;
	}
	current_object->chaser.screen_threshold = step->screen_threshold;
	current_object->chaser.catch_up_factor = step->catch_up_factor;
	current_object->chaser.base_speed = step->base_speed;
	current_object->chaser.wait_timer = step->wait;
	current_object->direction = step->direction;
	current_object->tornado.path = step + 1;
	size_x = 128u;
	size_y = 240u;
	switch (current_object->direction >> 8)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_Y_UP:
	case QUARTER_FULL_TURN:
		size_x = 240u;
		size_y = 128u;
		break;
	case QUARTER_X_UP:
		break;
	default:
		if (current_object->chaser.wait_timer == 0)
			game->players_frozen = 0u;
		break;
	}
	current_object->hitbox_size_x = size_x;
	current_object->hitbox_size_y = size_y;
	current_object->hitbox_offset_x = -(size_x >> 1);
	current_object->hitbox_offset_y = -(size_y >> 1);
	if (current_object->tornado.path == tornado_kind_0_end_record_data)
		game->group_leader_0_held = 0u;
	tornado_move_step();
}

/* Removes the tornado and tells its columns to go. */
void tornado_remove_with_columns(void)
{
	uint32_t i = 0;

	for (i = 0; i < TORNADO_COLUMNS; i++)
		current_object->tornado.columns[i]->flags |= FLAG_REMOVE_ME;
	delete_current_object();
}

/* Ends a hold: the threshold and speed from before it. */
static void tornado_end_hold(void)
{
	current_object->chaser.holding_back = 0u;
	current_object->chaser.screen_threshold = current_object->chaser.saved_threshold;
	current_object->chaser.base_speed = current_object->chaser.saved_base_speed;
}

/* A hold ends after enough scroll or time; then the tornado catches up, otherwise it keeps to its speed. */
static void tornado_drive(void)
{
	if (current_object->chaser.holding_back == 0u)
	{
		tornado_choose_speed();
		return;
	}
	if ((int16_t)(game->scroll_position - current_object->chaser.hold_start_position) >= 768)
	{
		tornado_end_hold();
		tornado_catch_up_speed();
		return;
	}
	if (game->player_mishap != 0u || game->player_dropping_in != 0u || game->no_player_in_play != 0u)
		current_object->chaser.hold_timer = 0xFFu;
	if (current_object->chaser.hold_timer-- == 0u)
	{
		tornado_end_hold();
		tornado_catch_up_speed();
		return;
	}
	tornado_choose_speed();
}

/* Once the tornado passes the next point of its hazard list, leaves a hazard at the edge of its floor
   block. */
static void tornado_leave_hazards(void)
{
	uint32_t x = 0, y = 0;
	bool passed = false;
	const struct tornado_hazard *hazard = (const void *)current_object->animation;
	const struct floor_block *block = NULL;

	if (hazard->position > game->scroll_position)
		return;
	switch (current_object->direction >> 8)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_FULL_TURN:
		passed = current_object->y_int <= hazard->coordinate;
		break;
	case QUARTER_X_UP:
		passed = hazard->coordinate <= current_object->x_int;
		break;
	case QUARTER_Y_UP:
		passed = hazard->coordinate <= current_object->y_int;
		break;
	case QUARTER_X_DOWN:
		passed = current_object->x_int <= hazard->coordinate;
		break;
	}
	if (!passed)
		return;
	block = floor_block_at_offset(current_object->floor_block);
	switch (current_object->direction >> 8)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_FULL_TURN:
		x = block->x_min - 0x80000u;
		y = current_object->y;
		break;
	case QUARTER_X_UP:
		x = current_object->x - 0x800000u;
		y = block->y_min - 0x80000u;
		break;
	case QUARTER_Y_UP:
		x = block->x_min - 0x80000u;
		y = current_object->y - 0x800000u;
		break;
	case QUARTER_X_DOWN:
		x = current_object->x;
		y = block->y_min - 0x80000u;
		break;
	}
	spawn_tornado_hazard(x, y, current_object->z);
	current_object->animation = (const void *)(hazard + 1);
}

/* The tornado's step: it stays on its floor, spins, throws whirlwinds, leaves hazards and moves. */
void tornado_move_step(void)
{
	find_floor();
	current_object->z = current_object->floor_z;
	current_object->z_int += 8u;
	current_object->tornado.rotation_angle -= 4u;
	current_object->tornado.rotation_angle &= 0x3FFu;
	project_object();
	add_to_zone_list();
	tornado_throw_whirlwinds();
	tornado_leave_hazards();
	tornado_drive();
}

/* Ends any hold and catches up. */
static void tornado_give_up_hold(void)
{
	if (current_object->chaser.holding_back != 0u)
		tornado_end_hold();
	tornado_catch_up_speed();
}

/* base_speed while the tornado is on its side of screen_threshold; else it catches up. */
void tornado_choose_speed(void)
{
	bool in_range = false;

	if (current_object->screen_y < 0)
	{
		tornado_give_up_hold();
		return;
	}
	switch (current_object->direction >> 8)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_X_DOWN:
		in_range = current_object->screen_x <= current_object->chaser.screen_threshold;
		break;
	case QUARTER_X_UP:
	case QUARTER_Y_UP:
	case QUARTER_FULL_TURN:
		in_range = current_object->chaser.screen_threshold <= current_object->screen_x;
		break;
	default:
		return;
	}
	if (in_range)
		tornado_move_at_speed(current_object->chaser.base_speed);
	else
		tornado_give_up_hold();
}

/* The catching-up speed, from the camera's speed on this slope; at least base_speed. */
void tornado_catch_up_speed(void)
{
	int16_t move_speed = 0;
	uint32_t slope_factor = 0;

	if ((current_object->floor_slope | current_object->floor_type) != 0u)
		slope_factor = floor_slope_factors[current_object->floor_slope * 2u];
	compute_camera_slope_speed(slope_factor);
	/* the product is cut to 16 bits before the shift */
	move_speed = (uint16_t)((uint32_t)game->camera_slope_speed_int * current_object->chaser.catch_up_factor) >> 8;
	if (current_object->chaser.base_speed >= move_speed)
		move_speed = current_object->chaser.base_speed;
	tornado_move_at_speed(move_speed);
}

/* Moves the tornado, four times as fast once every player has finished, and repeats its wind while it is on
   screen. */
void tornado_move_at_speed(uint16_t move_speed)
{
	if (game->players_finished[0] == 0xFFu && game->players_finished[1] == 0xFFu && game->players_finished[2] == 0xFFu && game->goal_unlocked == 0u)
		move_speed <<= 2;
	game->chaser_speed = move_speed;
	if (current_object->chaser.wait_timer <= 0)
	{
		switch (current_object->direction >> 8)
		{
		case QUARTER_Y_DOWN:
			current_object->y -= (uint32_t)game->chaser_speed << 12;
			break;
		case QUARTER_X_UP:
			current_object->x += (uint32_t)game->chaser_speed << 12;
			break;
		case QUARTER_Y_UP:
		case QUARTER_FULL_TURN:
			current_object->y += (uint32_t)game->chaser_speed << 12;
			break;
		case QUARTER_X_DOWN:
			current_object->x -= (uint32_t)game->chaser_speed << 12;
			break;
		}
	}
	switch (current_object->direction >> 8)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_X_DOWN:
		if (current_object->screen_x > 384)
		{
			current_object->tornado.off_screen = 0xFFu;
			return;
		}
		break;
	case QUARTER_X_UP:
	case QUARTER_Y_UP:
	case QUARTER_FULL_TURN:
		if (current_object->screen_x < -64)
		{
			current_object->tornado.off_screen = 0xFFu;
			return;
		}
		break;
	}
	if (current_object->tornado.off_screen != 0u)
	{
		current_object->tornado.off_screen = 0u;
		current_object->tornado.sound_timer = 0u;
	}
	if (game->current_game_mode == GAME_MODE_GAME_OVER)
		return;
	if (current_object->tornado.sound_timer-- != 0u)
		return;
	play_sound(SOUND_WIND);
	current_object->tornado.sound_timer = 40;
}

/* A column of the tornado circles it, its radius swinging in and out, with its top half above. */
void tornado_column_circle(void)
{
	int16_t depth = 0;
	int32_t offset_x = 0, offset_y = 0;
	struct object *tornado = NULL, *top = NULL;

	if ((current_object->flags & FLAG_REMOVE_ME) != 0u)
	{
		delete_current_object();
		return;
	}
	current_object->tornado_column.radius += current_object->tornado_column.radius_step;
	if (current_object->tornado_column.radius < 0x1000)
	{
		current_object->tornado_column.radius_step = (next_random() + 256u) & 0x3FFu;
		current_object->tornado_column.radius = 0x1000;
	}
	else if (current_object->tornado_column.radius > 0x6800)
	{
		current_object->tornado_column.radius_step = -((next_random() + 256u) & 0x3FFu);
		current_object->tornado_column.radius = 0x6800;
	}
	tornado = current_object->parent;
	current_object->x = tornado->x;
	current_object->y = tornado->y;
	/* angle and length in, the offset out */
	polar_to_xy((tornado->tornado.rotation_angle + current_object->tornado_column.angle_offset) & 0x3FFu,
		current_object->tornado_column.radius, &offset_x, &offset_y);
	current_object->x += offset_x;
	current_object->y += offset_y;
	animate();
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
	queue_sprite();
	if (current_object->child == NULL)
		return;
	top = current_object->child;
	top->screen_x = current_object->screen_x;
	top->screen_y = current_object->screen_y;
	top->screen_y -= 224u;
	top->sprite_frame = tornado_column_top_frames[current_object->animation_frame];
	depth = current_object->screen_y;
	current_object = top;
	queue_sprite_at_depth(depth);
}

/* An unseen box the tornado leaves behind, turned with its way. Nothing with no object free. */
void spawn_tornado_hazard(uint32_t x, uint32_t y, uint32_t z)
{
	struct object *hazard = NULL, *tornado = NULL;

	hazard = allocate_object();
	if (hazard == NULL)
		return;
	hazard->x = x;
	hazard->y = y;
	hazard->z = z;
	hazard->sprite_flags = 0x1004u;
	hazard->handler = tornado_hazard_update;
	hazard->flags = FLAG_BOX;
	hazard->hitbox_offset_x = 0;
	hazard->hitbox_offset_y = 0;
	hazard->direction = current_object->direction;
	hazard->kind = CONTACT_SOLID_STURDY;
	hazard->hitbox_height = 80u;
	switch (hazard->direction >> 8)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_Y_UP:
	case QUARTER_FULL_TURN:
		hazard->hitbox_size_x = 240u;
		hazard->hitbox_size_y = 128u;
		break;
	case QUARTER_X_UP:
	case QUARTER_X_DOWN:
		hazard->hitbox_size_x = 128u;
		hazard->hitbox_size_y = 240u;
		break;
	}
	tornado = current_object;
	current_object = hazard;
	project_object();
	current_object = tornado;
}

/* The hazard can be touched while near the screen, else it goes. */
void tornado_hazard_update(void)
{
	if (!is_off_screen_margin(240u, 240u))
	{
		add_to_touchable_list();
		update_screen_position();
		return;
	}
	delete_current_object();
}

/* Throws a whirlwind at each scroll position of its list. */
void tornado_throw_whirlwinds(void)
{
	const uint16_t *position = current_object->part_list;
	struct object *tornado = NULL;

	if (*position <= game->scroll_position)
	{
		tornado = current_object;
		spawn_whirlwind();
		current_object = tornado;
		current_object->part_list = position + 1;
	}
}

/* The zone that follows behind the tornado, when an object is free. */
void spawn_tornado_rear_zone(void)
{
	struct object *zone = allocate_object();

	if (zone != NULL)
	{
		zone->sprite_flags = 0x1004u;
		zone->kind = CONTACT_HEAVY;
		zone->flags = FLAG_SENDS_ITS_WAY | FLAG_BOX;
		zone->hitbox_height = 352u;
		zone->hitbox_offset_x = 0;
		zone->hitbox_offset_y = 0;
		zone->handler = tornado_rear_zone_follow;
	}
}

/* The zone behind the tornado: a long box trailing it, until the scroll reaches its end. */
void tornado_rear_zone_follow(void)
{
	const struct object *tornado = NULL;

	if (game->scroll_position >= 58624u)
	{
		delete_current_object();
		return;
	}
	tornado = object_or_first(game->chaser_object);
	current_object->hitbox_size_x = tornado->hitbox_size_x;
	current_object->hitbox_size_y = tornado->hitbox_size_y;
	current_object->x = tornado->x;
	current_object->y = tornado->y;
	current_object->hitbox_offset_x = tornado->hitbox_offset_x;
	current_object->hitbox_offset_y = tornado->hitbox_offset_y;
	current_object->z = tornado->z;
	current_object->z_int += 96u;
	current_object->direction = tornado->direction;
	switch (current_object->direction >> 8)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_FULL_TURN:
		current_object->hitbox_size_y = 512u;
		current_object->y_int += 64u;
		current_object->hitbox_offset_y = 0;
		break;
	case QUARTER_X_UP:
		current_object->hitbox_size_x = 512u;
		current_object->x_int -= 576u;
		current_object->hitbox_offset_x = 0;
		break;
	case QUARTER_Y_UP:
		current_object->hitbox_size_y = 512u;
		current_object->y_int -= 576u;
		current_object->hitbox_offset_y = 0;
		break;
	case QUARTER_X_DOWN:
		current_object->hitbox_size_x = 512u;
		current_object->x_int += 64u;
		current_object->hitbox_offset_x = 0;
		break;
	}
	add_to_zone_list();
}

/* The parts of object's multi-part sprite; *p_count gets how many. */
static struct sprite_part *object_sprite_parts(const struct object *object, uint16_t *p_count)
{
	struct sprite_part_list *list = (struct sprite_part_list *)(uintptr_t)object->part_list;

	*p_count = list->count;
	return list->parts;
}

/* Gives every part of object's multi-part sprite the same frame. */
static void set_part_frames(const struct object *object, uint16_t frame)
{
	uint16_t i = 0, count = 0;
	struct sprite_part *parts = object_sprite_parts(object, &count);

	for (i = 0; i < count; i++)
		parts[i].frame = frame;
}

/* A patch of quicksand with a second sprite of many parts over it. A non-zero sprite_frame makes it one
   that is never drawn. */
void quicksand_start(void)
{
	struct object *piece = NULL, *parts = NULL;

	current_object->flags = 0u;
	if (current_object->sprite_frame != 0u)
		current_object->flags |= QUICKSAND_UNDRAWN;
	current_object->sprite_flags = 0x1000u;
	current_object->sprite_frame = 0x74E0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = -52;
	current_object->hitbox_size_x = 96u;
	current_object->hitbox_height = 80u;
	current_object->hitbox_size_y = 0u;
	current_object->handler = quicksand_swirl;
	current_object->kind = CONTACT_QUICKSAND;
	current_object->cycle_sprite_palette.palette_index = 0u;
	current_object->cycle_sprite_palette.palette_delay = 4u;
	current_object->cycle_sprite_palette.palette_timer = 0u;
	current_object->cycle_sprite_palette.palette_list = quicksand_palettes_data;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 4;
	current_object->animation_timer = 0;
	current_object->animation = quicksand_animation_data;
	find_floor();
	current_object->z = current_object->floor_z;
	current_object->z_int += 48u;
	project_object();
	current_object->child = NULL;
	if (game->free_piece_count >= 2)
	{
		piece = allocate_piece();
		piece->sprite_flags = 0xD000u;
		current_object->child = piece;
		parts = object_or_held(allocate_piece(), piece);
		piece->part_list = hold_part_list(parts, quicksand_parts_data, 34u);
	}
}

/* The quicksand's two sprites, one over the other. */
static void quicksand_draw(void)
{
	struct object *piece = current_object->child;

	piece->screen_x = current_object->screen_x;
	piece->screen_y = current_object->screen_y;
	current_object = piece;
	queue_sprite_at_depth(current_object->screen_y - 88u);
	current_object = object_cursor;
	queue_sprite_at_depth(current_object->screen_y - 88u);
}

/* The quicksand can be sunk into; it cycles its colours and frames, and goes with its parts once off the
   screen. */
void quicksand_swirl(void)
{
	uint8_t next_step = 0;
	const struct frame_animation *animation = NULL;
	struct object *piece = NULL;

	if (check_left_screen_margin(112u))
	{
		piece = current_object->child;
		free_piece(part_list_holder(piece->part_list));
		free_piece(piece);
		delete_current_object();
		return;
	}
	add_to_touchable_list();
	update_screen_position();
	if ((current_object->flags & QUICKSAND_UNDRAWN) != 0u)
		return;
	cycle_sprite_palette();
	if (current_object->child == NULL)
	{
		current_object = object_cursor;
		queue_sprite_at_depth(current_object->screen_y - 88u);
		return;
	}
	if (current_object->animation_timer-- > 1)
	{
		quicksand_draw();
		return;
	}
	current_object->animation_timer = current_object->animation_speed;
	animation = current_object->animation;
	next_step = current_object->animation_frame + 1u;
	if (animation->last_frame < next_step)
		next_step = 0u;
	current_object->animation_frame = next_step;
	set_part_frames(current_object->child, animation->frames[next_step]);
	quicksand_draw();
}

/* A sinkhole that opens a while after it is set up, flipped when the top bit of sprite_frame is set. */
void sinkhole_start(void)
{
	const struct sinkhole_growth *growth = NULL;
	uint32_t sprite_frame = 0;

	current_object->sprite_flags = 8u;
	sprite_frame = current_object->sprite_frame;
	if ((sprite_frame & 0x8000u) != 0u)
		current_object->sprite_flags |= SPRITE_FLIP_X;
	growth = &sinkhole_growth_records_data[sprite_frame & ~0x8000u];
	current_object->sinkhole.zoom_step = growth->zoom_step;
	current_object->sinkhole.open_position = growth->open_delay;
	current_object->sinkhole.open_position += game->scroll_position;
	current_object->sprite_palette = 0x1020u;
	current_object->sprite_scale = 1;
	current_object->flags = 0u;
	current_object->sinkhole.unscaled_offset_x = (current_object->sprite_flags & SPRITE_FLIP_X) != 0u ? 8 : -8;
	current_object->sinkhole.unscaled_offset_y = -0x30;
	current_object->hitbox_size_x = 1u;
	current_object->sinkhole.unscaled_hitbox_size_x = 0x4Cu;
	current_object->hitbox_height = 64u;
	current_object->hitbox_size_y = 0u;
	current_object->handler = sinkhole_open;
	current_object->kind = CONTACT_SINKHOLE_EDGE;
	current_object->direction = (current_object->sprite_flags & SPRITE_FLIP_X) != 0u ? 768u : 512u;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 4;
	current_object->animation_timer = 0;
	current_object->animation = sinkhole_animation_data;
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
}

/* The sinkhole grows to its full size with its hitbox, and stays. */
void sinkhole_open(void)
{
	if (check_left_screen_margin(104u))
	{
		delete_current_object();
		return;
	}
	if (game->scroll_position < current_object->sinkhole.open_position)
		return;
	if (current_object->sprite_scale < 0x180)
	{
		if (current_object->sprite_scale == 1)
			play_sound(SOUND_EARTHQUAKE);
		current_object->sprite_scale += current_object->sinkhole.zoom_step;
		current_object->sprite_offset_x = (current_object->sinkhole.unscaled_offset_x * current_object->sprite_scale) >> 8;
		current_object->sprite_offset_y = (current_object->sinkhole.unscaled_offset_y * current_object->sprite_scale) >> 8;
		animate();
		current_object->hitbox_size_x = (current_object->sinkhole.unscaled_hitbox_size_x * current_object->sprite_scale) >> 8;
	}
	add_to_touchable_list();
	update_screen_position();
	current_object->draw_depth = current_object->screen_y;
	queue_sprite();
}

/* A triangle of sand on the floor, flipped when the top bit of sprite_frame is set. */
void sand_patch_start(void)
{
	current_object->sprite_flags = 0x1000u;
	if ((current_object->sprite_frame & 0x8000u) != 0u)
		current_object->sprite_flags |= SPRITE_FLIP_X;
	current_object->sprite_frame = 0x7530u;
	current_object->sprite_palette = 0x9020u;
	current_object->handler = sand_patch_draw;
	current_object->flags = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
}

/* The sand patch, until it leaves the screen. */
void sand_patch_draw(void)
{
	if (check_left_screen_margins(56u, 16u))
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	queue_sprite_at_depth(current_object->screen_y - 56u);
}

/* A sinkhole with a rim: this object stays as the zone of its edge and spawns the hole. */
void rimmed_sinkhole_start(void)
{
	uint32_t sprite_frame = 0;
	const struct sinkhole_growth *growth = NULL;
	struct object *hole = NULL, *rim = NULL;

	current_object->sprite_flags = 0x1000u;
	current_object->hitbox_size_x = 112u;
	current_object->hitbox_height = 64u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->hitbox_size_y = 0u;
	current_object->flags_low = 0;
	current_object->kind = CONTACT_SINKHOLE_RIM;
	hole = allocate_object();
	if (hole == NULL)
		return;
	object_cursor->handler = rimmed_sinkhole_edge_zone_update;
	current_object = hole;
	object_cursor->parent = current_object;
	current_object->rimmed_sinkhole.edge_zone = object_cursor;
	current_object->x = object_cursor->x;
	current_object->y = object_cursor->y;
	current_object->sprite_flags = 0u;
	sprite_frame = object_cursor->sprite_frame;
	if ((sprite_frame & 0x8000u) != 0u)
		current_object->sprite_flags |= SPRITE_FLIP_X;
	growth = &sinkhole_growth_records_data[sprite_frame & ~0x8000u];
	current_object->rimmed_sinkhole.zoom_step = growth->zoom_step;
	current_object->rimmed_sinkhole.open_position = growth->open_delay;
	current_object->rimmed_sinkhole.open_position += game->scroll_position;
	current_object->sprite_frame = 0x7518u;
	current_object->sprite_palette = 0x9020u;
	current_object->sprite_scale = 1;
	current_object->flags = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->handler = rimmed_sinkhole_open;
	current_object->hitbox_size_x = 1u;
	current_object->rimmed_sinkhole.unscaled_hitbox_size_x = 0x4Cu;
	current_object->hitbox_height = 64u;
	current_object->hitbox_size_y = 0u;
	current_object->kind = CONTACT_SINKHOLE_EDGE;
	current_object->direction = (current_object->sprite_flags & SPRITE_FLIP_X) != 0u ? 256u : 0u;
	current_object->animation = rimmed_sinkhole_animation_data;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 4;
	current_object->animation_timer = 0;
	find_floor();
	current_object->z = current_object->floor_z;
	object_cursor->z = current_object->floor_z;
	project_object();
	rim = allocate_piece();
	if (rim == NULL)
		return;
	rim->sprite_flags = 0u;
	if ((current_object->sprite_flags & SPRITE_FLIP_X) != 0u)
		rim->sprite_flags |= SPRITE_FLIP_X;
	rim->sprite_frame = 0x7538u;
	rim->sprite_palette = 0xF020u;
	rim->sprite_scale = 1;
	current_object->child = rim;
}

/* The hole, with its rim just behind. */
static void rimmed_sinkhole_draw(void)
{
	int16_t depth = 0;

	add_to_touchable_list();
	update_screen_position();
	depth = current_object->screen_y - 48;
	if (depth <= -15)
		depth = -15;
	current_object->draw_depth = depth;
	queue_sprite_at_depth(depth);
	current_object = current_object->child;
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	queue_sprite_at_depth(object_cursor->draw_depth - 8u);
}

/* The hole and its rim grow to full size. Off screen they go, and tell the edge zone to. */
void rimmed_sinkhole_open(void)
{
	if (check_left_screen_margins(88u, 32u))
	{
		free_piece(current_object->child);
		current_object = current_object->rimmed_sinkhole.edge_zone;
		current_object->flags |= FLAG_REMOVE_ME;
		delete_current_object();
		return;
	}
	if (game->scroll_position < current_object->rimmed_sinkhole.open_position)
		return;
	if (current_object->sprite_scale < 0x100)
	{
		if (current_object->sprite_scale == 1)
			play_sound(SOUND_EARTHQUAKE);
		current_object->sprite_scale += current_object->rimmed_sinkhole.zoom_step;
		current_object->child->sprite_scale = current_object->sprite_scale;
		animate();
		current_object->hitbox_size_x = (current_object->rimmed_sinkhole.unscaled_hitbox_size_x * current_object->sprite_scale) >> 8;
	}
	rimmed_sinkhole_draw();
}

/* The edge zone follows the hole's size and depth until the hole goes. */
void rimmed_sinkhole_edge_zone_update(void)
{
	const struct object *hole = NULL;

	if ((current_object->flags & FLAG_REMOVE_ME) != 0u)
	{
		delete_current_object();
		return;
	}
	hole = current_object->parent;
	current_object->sprite_scale = hole->sprite_scale;
	current_object->draw_depth = hole->draw_depth;
	add_to_touchable_list();
}

/* The unseen leader of the sand blocks, from its stage record. NULL with no object free. */
struct object *spawn_sand_block_leader(const struct leader_spawn *record)
{
	struct object *leader = NULL;

	leader = allocate_object_outside_loop();
	if (leader == NULL)
		return NULL;
	game->group_leaders[record->leader & 3u] = leader;
	leader->x_int = record->x;
	leader->x_fraction = 0u;
	leader->y_int = record->y;
	leader->y_fraction = 0u;
	leader->z_int = record->z;
	leader->z_fraction = 0u;
	leader->floor_z = leader->z;
	leader->direction = record->direction;
	leader->sand_block_leader.path = record_at(group_leader_data_data, record->path);
	leader->handler = sand_block_leader_move;
	leader->flags = 0u;
	leader->sprite_offset_x = 0;
	leader->sprite_offset_y = 0;
	leader->chaser.holding_back = 0u;
	leader->chaser.wait_timer = 1;
	game->sand_block_leader_active = 0xFFu;
	if (game->group_leader_0_held != 0u)
		leader->handler = sand_block_leader_wait;
	return leader;
}

/* The leader waits for the scroll, or for the tornado to let it go. */
void sand_block_leader_wait(void)
{
	if (game->scroll_position >= 20736u || game->group_leader_0_held == 0u)
		current_object->handler = sand_block_leader_move;
}

/* The sand blocks' leader, a chaser on its script; holds back while nobody is in play, one has a mishap or
   drops in. */
void sand_block_leader_move(void)
{
	uint32_t flags = 0;

	flags = current_object->flags;
	current_object->flags = flags | CHASER_STARTED;
	if ((flags & CHASER_STARTED) == 0u)
	{
		sand_block_leader_read_script();
		return;
	}
	if (current_object->chaser.holding_back != 0u)
	{
		sand_block_leader_move_step();
		return;
	}
	if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
	{
		sand_block_leader_read_script();
		return;
	}
	current_object->chaser.holding_back = 0xFFu;
	current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
	current_object->chaser.base_speed = 0;
	current_object->chaser.hold_start_position = game->scroll_position;
	current_object->chaser.hold_timer = 255;
	current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
	current_object->chaser.screen_threshold = (current_object->direction_low & 1u) != 0u ? 352 : -32;
	sand_block_leader_move_step();
}

/* Loads the next step of the script once the scroll reaches it; a negative catch_up_factor ends it. */
void sand_block_leader_read_script(void)
{
	const struct chase_step_at_scroll *step = NULL;

	if (current_object->chaser.wait_timer-- > 1)
	{
		sand_block_leader_move_step();
		return;
	}
	current_object->chaser.wait_timer = 0;
	step = current_object->sand_block_leader.path;
	if (game->scroll_position < step->position)
	{
		sand_block_leader_move_step();
		return;
	}
	if (step->catch_up_factor < 0)
	{
		delete_current_object();
		return;
	}
	current_object->chaser.screen_threshold = step->screen_threshold;
	current_object->chaser.catch_up_factor = step->catch_up_factor;
	current_object->chaser.base_speed = step->base_speed;
	current_object->chaser.wait_timer = step->wait;
	current_object->sand_block_leader.path = step + 1;
	sand_block_leader_move_step();
}

/* Ends a hold: the threshold and speed from before it. */
static void sand_block_leader_end_hold(void)
{
	current_object->chaser.holding_back = 0u;
	current_object->chaser.screen_threshold = current_object->chaser.saved_threshold;
	current_object->chaser.base_speed = current_object->chaser.saved_base_speed;
}

/* The catching-up speed, from the camera's ground speed; at least base_speed. */
static int16_t sand_block_leader_catch_up_speed(void)
{
	int16_t speed = 0;

	compute_camera_ground_speed();
	/* the product is cut to 16 bits before the shift */
	speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * current_object->chaser.catch_up_factor) >> 8;
	if (speed <= current_object->chaser.base_speed)
		speed = current_object->chaser.base_speed;
	return speed;
}

/* base_speed while the leader is on its side of screen_threshold; else its wait and any hold end and it
   catches up. */
static int16_t sand_block_leader_choose_speed(void)
{
	switch (current_object->direction)
	{
	case HEADING_PLUS_Y:
	case HEADING_PLUS_X:
	case HEADING_PLUS_Y_TOO:
		if (current_object->chaser.screen_threshold <= current_object->screen_x)
			return current_object->chaser.base_speed;
		break;
	case HEADING_MINUS_Y:
	case HEADING_MINUS_X:
		if (current_object->chaser.screen_threshold < current_object->screen_x || current_object->screen_y > 224)
			break;
		return current_object->chaser.base_speed;
	default:
		return 0;
	}
	current_object->chaser.wait_timer = 0;
	if (current_object->chaser.holding_back != 0u)
		sand_block_leader_end_hold();
	return sand_block_leader_catch_up_speed();
}

/* The middle of a floor block's side. */
static uint32_t floor_block_middle(int32_t low, int32_t high)
{
	return low + ((high - low) >> 1);
}

/* The leader moves along its way in the middle of its floor block; past the last blocks it is done. */
void sand_block_leader_move_step(void)
{
	int16_t move_speed = 0;
	const struct floor_block *block = NULL;

	find_floor();
	project_object();
	add_to_rider_list();
	if (current_object->chaser.holding_back == 0u)
		move_speed = sand_block_leader_choose_speed();
	else if ((int16_t)(game->scroll_position - current_object->chaser.hold_start_position) >= 768)
	{
		sand_block_leader_end_hold();
		move_speed = sand_block_leader_catch_up_speed();
	}
	else
	{
		if (game->no_player_in_play != 0u)
			current_object->chaser.hold_timer = 255;
		if (current_object->chaser.hold_timer-- == 0u)
		{
			sand_block_leader_end_hold();
			move_speed = sand_block_leader_catch_up_speed();
		}
		else
			move_speed = sand_block_leader_choose_speed();
	}
	game->chaser_speed = move_speed;
	if (current_object->chaser.wait_timer > 0)
	{
		if (current_object->y_int <= 2603)
			game->sand_block_leader_active = 0u;
		return;
	}
	block = floor_block_at_offset(current_object->floor_block);
	switch (current_object->direction)
	{
	case HEADING_PLUS_Y:
	case HEADING_PLUS_Y_TOO:
		current_object->y += (uint32_t)game->chaser_speed << 12;
		current_object->x = floor_block_middle(block->x_min, block->x_max);
		break;
	case HEADING_MINUS_Y:
		current_object->y -= (uint32_t)game->chaser_speed << 12;
		current_object->x = floor_block_middle(block->x_min, block->x_max);
		break;
	case HEADING_PLUS_X:
		current_object->x += (uint32_t)game->chaser_speed << 12;
		current_object->y = floor_block_middle(block->y_min, block->y_max);
		break;
	case HEADING_MINUS_X:
		current_object->x -= (uint32_t)game->chaser_speed << 12;
		current_object->y = floor_block_middle(block->y_min, block->y_max);
		break;
	default:
		return;
	}
	if (current_object->y_int <= 2603)
		game->sand_block_leader_active = 0u;
}

/* sand_block.state */
enum { SAND_BLOCK_START, SAND_BLOCK_WHOLE, SAND_BLOCK_BREAKING, SAND_BLOCK_SHRINKING, SAND_BLOCK_START_AGAIN };

/* Whether the block is near enough the screen to draw. */
static bool sand_block_is_near_screen(void)
{
	return current_object->screen_x >= -320 && current_object->screen_x <= 320;
}

/* The whole sand block, stood on, drawn while near the screen. */
static void sand_block_draw(void)
{
	add_to_platform_list();
	update_screen_position();
	if (!sand_block_is_near_screen())
		return;
	current_object->draw_depth = current_object->screen_y + current_object->group_member.depth_offset - current_object->sprite_offset_y;
	queue_sprite_at_depth(current_object->draw_depth);
}

/* The block breaks open: its cut face with the sand streaming from it, and the clip entries. */
static void sand_block_break(void)
{
	uint16_t i = 0, part_palette = 0, part_count = 0;
	struct object *face = NULL, *face_parts = NULL, *streams = NULL, *clip = NULL, *previous = NULL;
	struct sprite_part *parts = NULL;
	const struct sprite_part_list *part_list = NULL;

	face = allocate_object();
	face->sprite_flags = 0xD002u;
	face->handler = sand_face_update;
	face->flags = 0u;
	face->speed_z = 0;
	face->sand_face.depth_offset = 112;
	face->animation_frame = 0u;
	face->animation_speed = 2;
	face->animation_timer = 0;
	face->animation = sand_face_animation_data;
	face->x = current_object->x;
	face->y = current_object->y;
	face->sprite_offset_x = -6;
	face->sprite_offset_y = 16;
	face->z = current_object->z;
	face->parent = current_object;
	current_object->sand_block.face_object = face;
	face_parts = object_or_held(allocate_piece(), face);
	face->part_list = hold_part_list(face_parts, sand_face_parts_data, 18u);
	part_list = current_object->part_list;
	face_parts->parts.parts[0].palette = part_list->parts[0].palette;
	face_parts->parts.parts[1].palette = part_list->parts[0].palette;
	streams = object_or_held(allocate_object(), face_parts);
	streams->sprite_flags = 0xD002u;
	streams->handler = sand_streams_update;
	streams->flags = 0u;
	/* the streams hold their own part list */
	streams->part_list = hold_part_list(streams, sand_stream_parts_data, 50u);
	/* unused by the streams, but a tornado that starts in their place later keeps them: in the original the part
	   list lies over them */
	streams->sprite_offset_x = 10;
	streams->sprite_offset_y = 16;
	/* every stream part takes the palette of the face's first part */
	part_palette = object_sprite_parts(face, &part_count)->palette;
	parts = object_sprite_parts(streams, &part_count);
	for (i = 0; i < part_count; i++)
		parts[i].palette = part_palette;
	streams->parent = face;
	face->child = streams;
	previous = current_object;
	for (i = 0; i < 2; i++)
	{
		clip = object_or_held(allocate_piece(), previous);
		clip->sprite_flags = 0x5000u;
		clip->sprite_frame = 224u;
		clip->sprite_palette = 0u;
		clip->sprite_scale = 320;
		clip->sprite_layer = 0u;
		clip->screen_y = 0;
		clip->screen_x = 0;
		clip->hitbox_size_x = 0u;
		clip->parent = previous;
		previous->child = clip;
		previous = clip;
	}
	if (current_object->screen_x <= 328 && current_object->screen_y <= 304)
		play_sound(SOUND_SAND_BREAKS);
}

/* The open block shrinks up to the leader, clipped there; then its face falls and it goes. */
static void sand_block_shrink(void)
{
	int16_t length = 0;
	uint32_t point_x = 0, point_y = 0;
	const struct object *leader = NULL;

	update_screen_position();
	leader = current_object->parent;
	length = leader->y_int - current_object->y_int;
	current_object->hitbox_size_y = length;
	if (length > 0)
	{
		point_x = current_object->x + ((uint32_t)current_object->hitbox_size_x << 16);
		point_y = leader->y;
		project_point(current_object->floor_z, &point_x, &point_y);
		current_object->child->sprite_scale = point_x;
		add_to_platform_list();
		if (sand_block_is_near_screen())
		{
			current_object->draw_depth = current_object->screen_y + current_object->group_member.depth_offset - current_object->sprite_offset_y;
			/* the second clip entry, the block, the first clip entry */
			current_object = current_object->child;
			current_object = current_object->child;
			queue_sprite_at_depth(object_cursor->draw_depth);
			current_object = object_cursor;
			queue_sprite_at_depth(object_cursor->draw_depth);
			current_object = current_object->child;
			queue_sprite_at_depth(object_cursor->draw_depth);
		}
		return;
	}
	current_object->sand_block.face_object->flags |= FLAG_REMOVE_ME;
	free_piece(current_object->child);
	current_object = current_object->child;
	free_piece(current_object->child);
	delete_current_object();
}

/* A sand block holds until the leader gets into it; then it breaks open and is eaten. */
void sand_block_update(void)
{
	switch (current_object->member_state)
	{
	case SAND_BLOCK_START:
	case SAND_BLOCK_START_AGAIN:
		project_object();
		current_object->member_state++;
		/* fall through */
	case SAND_BLOCK_WHOLE:
		if (current_object->parent->y_int <= (int16_t)(current_object->y_int + current_object->hitbox_size_y - 16u))
			current_object->member_state++;
		sand_block_draw();
		return;
	case SAND_BLOCK_BREAKING:
		if (game->free_object_count < 2 || game->free_piece_count < 3)
		{
			sand_block_draw();
			return;
		}
		current_object->member_state++;
		sand_block_break();
		/* fall through: the face's first frame */
	case SAND_BLOCK_SHRINKING:
		sand_block_shrink();
		return;
	}
}

/* A frame of the cut face. */
static void sand_face_draw(void)
{
	animate_all_parts();
	project_object();
	queue_sprite_at_depth(current_object->screen_y - current_object->sand_face.depth_offset);
}

/* The moving cut face of a sand block follows the leader; told to go, it falls off the screen and takes its
   sand streams with it. */
void sand_face_update(void)
{
	const struct object *leader = NULL;

	if ((current_object->flags & FLAG_REMOVE_ME) == 0u)
	{
		/* its parent is the block, whose parent is the leader */
		leader = current_object->parent->parent;
		current_object->y = leader->y;
		current_object->z = leader->z;
		sand_face_draw();
		return;
	}
	if (current_object->screen_y >= 336)
	{
		free_piece(part_list_holder(current_object->part_list));
		current_object->child->flags |= FLAG_REMOVE_ME;
		delete_current_object();
		return;
	}
	current_object->sand_face.depth_offset = 56;
	current_object->animation = sand_face_fall_animation_data;
	current_object->speed_z += 0x6000u;
	current_object->z += current_object->speed_z;
	sand_face_draw();
}

/* The sand falling under the cut face, its parts all on the face's frame. */
void sand_streams_update(void)
{
	const struct object *face = NULL;

	if ((current_object->flags & FLAG_REMOVE_ME) != 0u)
	{
		delete_current_object();
		return;
	}
	face = current_object->parent;
	current_object->screen_x = face->screen_x - face->sprite_offset_x;
	current_object->screen_y = face->screen_y - face->sprite_offset_y;
	set_part_frames(current_object, sand_stream_frames[face->animation_frame]);
	queue_sprite_at_depth(face->screen_y - face->sand_face.depth_offset);
}

/* The two swirls of sand where a player starts to sink, each a streak with a puff. None with fewer than four
   objects free. */
void spawn_sink_swirl(void)
{
	uint32_t i = 0;
	struct object *streak = NULL, *puff = NULL;

	if (game->free_object_count < 4)
		return;
	for (i = 0; i < 2; i++)
	{
		streak = object_or_held(allocate_object(), puff);
		streak->sprite_flags = 0x1004u;
		streak->sprite_palette = 0x1210u;
		streak->flags_low = 0;
		streak->sprite_offset_x = 0;
		streak->sprite_offset_y = 0;
		streak->sink_swirl.depth_offset = sink_swirl_effects[i].depth_offset;
		streak->handler = sink_swirl_start;
		streak->animation = data_link(sink_swirl_effects[i].streak_animation);
		streak->animation_frame = 0xFFu;
		streak->animation_speed = 10;
		streak->animation_timer = 0;
		streak->x = current_object->x;
		streak->y = current_object->y;
		streak->z = current_object->z;
		streak->z_int += 8u;
		puff = object_or_held(take_free_object(), streak);
		puff->sprite_flags = 0x1004u;
		puff->sprite_palette = 0x1230u;
		puff->flags_low = 0;
		puff->animation = data_link(sink_swirl_effects[i].puff_animation);
		puff->animation_frame = 0xFFu;
		puff->animation_speed = 4;
		puff->animation_timer = 0;
		streak->child = puff;
	}
}

/* The swirl takes its place and animates. */
void sink_swirl_start(void)
{
	project_object();
	current_object->handler = sink_swirl_animate;
	sink_swirl_animate();
}

/* The streak and its puff play once, then go. */
void sink_swirl_animate(void)
{
	if (animate().at_last_step)
	{
		current_object = current_object->child;
		push_free_object();
		delete_current_object();
		return;
	}
	update_screen_position();
	current_object = current_object->child;
	animate();
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y;
	queue_sprite_at_depth(current_object->screen_y + object_cursor->sink_swirl.depth_offset);
	current_object = object_cursor;
	queue_sprite_at_depth(current_object->screen_y + current_object->sink_swirl.depth_offset);
}
