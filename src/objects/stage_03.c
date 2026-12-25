/**
 *    Name:        objects/stage_03.c
 *    Description: stage 3's objects: the spiked panels and the electric poles, the crate pushed to a post, the breakable panel, the spiked roller that chases the players (also in stage E) and the floor that crumbles at the finale, the machine at 8300 with its fire and fireballs, the fire vents, the end pillar
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* in the flags of the roller's leader and of the machine's fire: its script has started */
#define SCRIPT_STARTED 0x80000000u
/* in the flags of a roller or of a part of it: not drawn, not touched */
#define ROLLER_HIDDEN 0x1u
/* in a roller part's player: spiked_roller_update removes it */
#define PART_REMOVED 0xFFu
/* an animation_frame that animate() is no longer called on */
#define ANIMATION_STOPPED 0xFFu

/* The spiked panel and its four parts: two solid ones spike_panel_update moves, an invisible hazard box 141
   wide and 188 deep (spike_panel_hitbox_update) and the plate with the holes (spike_panel_base_draw), which
   is cut off the chain. The head starts at start_step and holds it (spike_panel_hold) for its step time
   spawn_arg_2, after a trigger_delay of 30 frames. */
void spike_panel_init(void)
{
	struct object *first = NULL;

	game->spawn_count = 4u;
	if (!spawn_objects(&first))
		return;
	current_object->spike_panel.step = current_object->start_step;
	current_object->spike_panel.step_timer = current_object->spawn_arg_2;
	current_object->spike_panel.trigger_delay = 30;
	current_object->child = first;
	current_object->sprite_palette = 0x9020u;
	current_object->sprite_flags = 6u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_offset_y = -22;
	current_object->hitbox_height = 60;
	current_object->kind = CONTACT_SOLID_STURDY;
	current_object->handler = spike_panel_hold;
	for (int part = 0; part < 2; part++)
	{
		current_object = current_object->child;
		current_object->z = object_cursor->z;
		current_object->floor_z = object_cursor->floor_z;
		current_object->sprite_palette = 0x9020u;
		current_object->flags |= FLAG_BOX;
		current_object->hitbox_offset_y = -26;
		current_object->hitbox_height = 60;
		current_object->kind = CONTACT_SOLID_STURDY;
		current_object->handler = spike_panel_part_idle;
	}
	current_object->sprite_flags = 6u;
	current_object->projected_x = object_cursor->projected_x;
	current_object->projected_y = object_cursor->projected_y;
	current_object->projected_x -= 123;
	current_object->projected_y_int -= 60;
	current_object = current_object->child;
	current_object->direction = 768;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 141;
	current_object->hitbox_size_y = 188;
	current_object->hitbox_offset_x = 0;
	current_object->hitbox_offset_y = 0;
	current_object->hitbox_height = 60;
	current_object->kind = CONTACT_SPIKE_PANEL;
	current_object->handler = spike_panel_hitbox_update;
	struct object *base = current_object->child;
	current_object->child = NULL;
	copy_position_to(base);
	base->projected_x -= 124;
	base->projected_y_int += 56;
	base->sprite_frame = 0x6B58u;
	base->sprite_palette = 0x11E0u;
	base->handler = spike_panel_base_draw;
}

/* Holds the panel at start_step while no player is within 64 in x (find_nearest_player_x); with one there,
   or from the start when start_step is 0, trigger_delay counts down, then start_step = 0 and
   spike_panel_update takes over. Runs spike_panel_update. */
void spike_panel_hold(void)
{
	if (current_object->start_step != 0u)
		find_nearest_player_x();
	if ((current_object->start_step == 0u || game->nearest_player_distance <= 64)
	    && current_object->spike_panel.trigger_delay-- == 0u)
	{
		current_object->start_step = 0u;
		current_object->handler = spike_panel_update;
		spike_panel_update();
		return;
	}
	current_object->spike_panel.step_timer = 0;
	current_object->spike_panel.step = current_object->start_step;
	spike_panel_update();
}

/* chaser_object coming at the panel (at a direction of 257 to 887) smashes it into debris; true then. */
static bool spike_panel_smashed(void)
{
	face_object(object_or_first(game->chaser_object));
	if ((int16_t)current_object->direction <= 256 || (int16_t)current_object->direction >= 888)
		return false;
	current_object->projected_x -= 144;
	current_object->projected_y_int -= 64;
	spawn_debris(15);
	delete_object_and_children();
	return true;
}

/* The next of the panel's 9 steps when step_timer runs out, unless it is still waiting at its start step. */
static void spike_panel_next_step(void)
{
	current_object->spike_panel.step_timer--;
	if (current_object->spike_panel.step_timer >= 0 || current_object->start_step != 0u)
		return;
	current_object->spike_panel.step++;
	current_object->spike_panel.step_timer = spike_panel_step_durations[(uint8_t)current_object->spike_panel.step];
	if (current_object->spike_panel.step > 8)
	{
		current_object->spike_panel.step = 0;
		current_object->spike_panel.step_timer = current_object->spawn_arg_2;
	}
}

/* The head: placed, boxed and drawn by the step's frame. */
static void spike_panel_draw_head(void)
{
	const uint8_t frame_index = spike_panel_frame_sequence[(uint8_t)current_object->spike_panel.step];

	current_object->spike_panel.frame_index = frame_index;
	const struct spike_panel_screen_offset *screen_offset = &spike_panel_head_offsets[frame_index];
	current_object->screen_x += screen_offset->dx;
	current_object->screen_y += screen_offset->dy;
	current_object->sprite_frame = spike_panel_head_sprites[frame_index];
	if ((int8_t)frame_index >= 5)
	{
		current_object->hitbox_size_x = 101;
		current_object->hitbox_size_y = 48;
		current_object->hitbox_offset_x = -17;
	}
	else
	{
		current_object->hitbox_size_x = 84;
		current_object->hitbox_size_y = 48;
		current_object->hitbox_offset_x = -1;
	}
	queue_sprite_at_depth((uint16_t)(current_object->screen_y - 15u));
	current_object->health = 127;
	add_to_touchable_list();
}

/* The first part, placed from the head by the head's frame. */
static void spike_panel_draw_first_part(void)
{
	current_object->direction = 768;
	current_object->projected_x = object_cursor->projected_x;
	current_object->projected_y = object_cursor->projected_y;
	current_object->z = object_cursor->z;
	const uint8_t frame_index = object_cursor->spike_panel.frame_index;
	const struct spike_panel_part_offset *offset = &spike_panel_part_1_offsets[frame_index];
	current_object->projected_x += offset->dx;
	current_object->projected_y_int += offset->dy;
	current_object->z_int += offset->dz;
	current_object->sprite_flags = spike_panel_part_1_sprite_flags[frame_index];
	current_object->sprite_frame = spike_panel_part_1_sprites[frame_index];
	unproject_object();
	if (object_cursor->spike_panel.frame_index >= 3)
		queue_sprite();
	else if (object_cursor->spike_panel.frame_index != 5)
		queue_sprite_at_previous_floor();
	else
	{
		play_sound(SOUND_BOUNCE);
		queue_sprite_in_bucket(0u);
	}
}

/* The second part, placed on the screen and boxed by the head's frame. */
static void spike_panel_draw_second_part(void)
{
	unproject_object();
	const uint8_t part_2_frame = object_cursor->spike_panel.frame_index;
	const struct spike_panel_screen_offset *screen_offset = &spike_panel_part_2_offsets[part_2_frame];
	current_object->sprite_frame = spike_panel_part_2_sprites[part_2_frame];
	int8_t box_frame = part_2_frame;
	if (part_2_frame != 3u)
	{
		current_object->screen_x += screen_offset->dx;
		current_object->screen_y += screen_offset->dy;
		const uint32_t depth = queue_sprite_at_depth((uint16_t)(current_object->screen_y - 15u));

		/* a bug kept: once drawn, the box goes by where the draw bucket is kept, not by the frame */
		box_frame = (int8_t)((0xFFu - depth) * 2u + 2u);
	}
	if (box_frame >= 5)
	{
		current_object->hitbox_size_x = 89;
		current_object->hitbox_size_y = 42;
		current_object->hitbox_offset_x = -20;
	}
	else
	{
		current_object->hitbox_size_x = 75;
		current_object->hitbox_size_y = 42;
		current_object->hitbox_offset_x = -5;
	}
	current_object->health = 127;
	add_to_touchable_list();
}

/* A panel chaser_object comes at is smashed; else it steps spike_panel_frame_sequence
   (spike_panel_step_durations), and the head and its two parts are placed, boxed and drawn by the frame.
   SOUND_BOUNCE sits where the frame is under 3: it never plays. */
void spike_panel_update(void)
{
	unproject_object();
	if (delete_if_off_screen())
		return;
	if (spike_panel_smashed())
		return;
	spike_panel_next_step();
	spike_panel_draw_head();
	current_object = current_object->child;
	spike_panel_draw_first_part();
	current_object = current_object->child;
	spike_panel_draw_second_part();
}

/* The plate with the holes: drawn behind everything until it is removed off screen. */
void spike_panel_base_draw(void)
{
	unproject_object();
	if (!delete_if_off_screen())
		queue_sprite_in_bucket(255);
}

/* The hazard box, touchable only while the panel's frame is 4 or more: 216 back in projected x from the
   first part, a spike panel up to the panel's step 4 and solid from step 5. */
void spike_panel_hitbox_update(void)
{
	current_object = object_cursor->parent;
	if (current_object->spike_panel.frame_index < 4)
		return;
	object_cursor->kind = current_object->spike_panel.step >= 5 ? 12u : 18u;
	current_object = current_object->child;
	object_cursor->projected_x = current_object->projected_x;
	object_cursor->projected_y = current_object->projected_y;
	object_cursor->z = current_object->z;
	object_cursor->floor_z = current_object->floor_z;
	object_cursor->projected_x -= 216;
	current_object = object_cursor;
	unproject_object();
	current_object->health = 127;
	add_to_touchable_list();
}

/* The handler of the two solid parts: does nothing, as spike_panel_update moves and draws them. */
void spike_panel_part_idle(void)
{
}

/* The electric pole, closed: a box 25 wide and 83 high, health 4 (against attacks), solid,
   electric_pole_wait; its three spark pieces get their palette, the third a frame ahead. */
void electric_pole_init(void)
{
	current_object->sprite_frame = 0x67D8u;
	current_object->sprite_palette = 0x87F0u;
	current_object->hitbox_size_x = 25;
	current_object->hitbox_height = 83;
	current_object->health = 4;
	current_object->kind = CONTACT_SOLID;
	current_object->handler = electric_pole_wait;
	current_object = current_object->child;
	current_object->sprite_palette = 0x83D0u;
	current_object = current_object->child;
	current_object->sprite_frame = 0x6850u;
	current_object->sprite_palette = 0x83D0u;
	current_object = current_object->child;
	current_object->spark_frame = 1u;
	current_object->spark_toggle = 4;
	current_object->sprite_frame = 0x6850u;
	current_object->sprite_palette = 0x83D0u;
}

/* Waits closed (electric_pole_update) until the nearest player (face_nearest_player) is within 112, then
   electric_pole_rise. */
void electric_pole_wait(void)
{
	face_nearest_player(0u);
	if (game->nearest_player_distance > 112)
	{
		electric_pole_update();
		return;
	}
	current_object->handler = electric_pole_rise;
	electric_pole_rise();
}

/* Every other frame the next of electric_pole_rise_frames (through electric_pole_sprites); at step 10 it is
   up: projected_y_int 11 higher (draw_offset_y puts the sprite back) and electric_pole_update takes over.
   Runs electric_pole_update. */
void electric_pole_rise(void)
{
	current_object->explosion.frame_toggle = (current_object->explosion.frame_toggle + 1u) & 1u;
	if (current_object->explosion.frame_toggle == 0u)
	{
		current_object->explosion.frame_index++;
		current_object->sprite_frame = electric_pole_sprites[electric_pole_rise_frames[(uint8_t)current_object->explosion.frame_index]];
		if (current_object->explosion.frame_index >= 10)
		{
			current_object->projected_y_int -= 11;
			current_object->electric_pole.draw_offset_y = 11;
			current_object->handler = electric_pole_update;
		}
	}
	electric_pole_update();
}

/* The pole blows up: explosion_animate at double size, with sound 7. */
static void electric_pole_explode(void)
{
	current_object->sprite_scale = 0x200;
	current_object->projected_y_int += 11;
	current_object->explosion.frame_index = 0;
	current_object->explosion.last_frame = 15;
	current_object->sprite_palette = 0x9000u;
	current_object->handler = explosion_animate;
	current_object->explosion.frame_toggle = 0u;
	play_sound(SOUND_EXPLOSION);
}

/* Explodes when chaser_object comes within 15 in x, or it is touched with health under 4; touched with
   health 4 or more it shocks (CONTACT_ELECTRIC_POLE). Then electric_pole_draw. */
void electric_pole_update(void)
{
	distance_xy_to_object(object_or_first(game->chaser_object));
	if (game->distance_to_player_1 > 15)
	{
		if ((current_object->flags & FLAG_TOUCHED) == 0u)
		{
			electric_pole_draw();
			return;
		}
		if (current_object->health >= 4)
		{
			current_object->kind = CONTACT_ELECTRIC_POLE;
			electric_pole_draw();
			return;
		}
	}
	electric_pole_explode();
}

/* The current spark: every other frame the next of its 7 frames. */
static void electric_pole_spark_step(const uint16_t *sprites)
{
	current_object->spark_toggle = (current_object->spark_toggle + 1u) & 1u;
	if (current_object->spark_toggle != 0u)
		return;
	current_object->spark_frame++;
	if ((int8_t)current_object->spark_frame > 6)
		current_object->spark_frame = 0u;
	current_object->sprite_frame = sprites[current_object->spark_frame];
}

/* Drawn draw_offset_y lower unless removed off screen. Rising (frame index under 10) it shows the charging
   spark and is touchable from frame 2 on; risen, it is touchable and the front spark and two side sparks
   step through their 7 frames every other frame. */
void electric_pole_draw(void)
{
	unproject_object();
	if (delete_if_off_screen())
		return;
	current_object->screen_y += current_object->electric_pole.draw_offset_y;
	queue_sprite();
	if (object_cursor->explosion.frame_index_word < 10)
	{
		current_object = current_object->child;
		if (object_cursor->explosion.frame_index < 2)
			return;
		current_object->sprite_frame = electric_pole_side_spark_sprites[(uint8_t)object_cursor->explosion.frame_index - 2u];
		current_object->screen_x = object_cursor->screen_x;
		current_object->screen_y = object_cursor->screen_y;
		queue_sprite_at_depth((uint16_t)object_cursor->screen_y + 1u);
		current_object = object_cursor;
		add_to_touchable_list();
		return;
	}

	/* the front spark, then the two at its sides */
	current_object = current_object->child;
	electric_pole_spark_step(electric_pole_front_spark_sprites);
	current_object->screen_x = object_cursor->screen_x;
	current_object->screen_y = object_cursor->screen_y - 10;
	queue_sprite_at_depth((uint16_t)(object_cursor->screen_y - 10u) + 11u);
	for (int side = 1; side >= 0; side--)
	{
		current_object = current_object->child;
		electric_pole_spark_step(electric_pole_side_spark_sprites);
		current_object->screen_x = object_cursor->screen_x;
		current_object->screen_x += electric_pole_side_spark_offsets_x[side];
		current_object->screen_y = object_cursor->screen_y - 16;
		queue_sprite_at_depth((uint16_t)(object_cursor->screen_y - 16u) + 17u);
	}
	current_object = object_cursor;
	add_to_touchable_list();
}

/* push_crate.break_frame of the broken crate */
enum
{
	CRATE_BROKEN = 2
};

/* The crate (box hitbox, push_crate_update) and its stop post with a top piece (push_crate_stop_post_update),
   set back from it post_distance * (34, 17) + (17, 29). The crate's child, which was its own piece, now is
   the post. */
void push_crate_init(void)
{
	current_object->sprite_frame = 0x6968u;
	current_object->sprite_palette = 0x9D0u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 64;
	current_object->hitbox_size_y = 75;
	current_object->hitbox_offset_x = -9;
	current_object->hitbox_offset_y = -66;
	current_object->hitbox_height = 32;
	current_object->kind = CONTACT_CRATE;
	current_object->push_crate.frame_count = 300;
	current_object->handler = push_crate_update;
	game->spawn_count = 2u;
	struct object *post = spawn_object_with_pieces(NULL);
	object_cursor->child = post;
	copy_position_to(post);
	const uint16_t post_distance = object_cursor->post_distance;
	post->projected_x -= post_distance * 34u + 17u;
	post->projected_y_int -= post_distance * 17u + 29u;
	post->sprite_frame = 0x73B0u;
	post->sprite_palette = 0x89E0u;
	post->handler = push_crate_stop_post_update;
	struct object *top = post->child;
	top->sprite_frame = 0x73B0u;
	top->sprite_palette = 0x89E0u;
}

/* chaser_object within 3 in y, or a touch by an attacking object, breaks it (push_crate_break). Touched by
   an object whose direction matches push_quadrant, unless stopped: speed along
   push_crate_push_angles[push_quadrant] at the toucher's speed. Then push_crate_move. */
void push_crate_update(void)
{
	const int16_t distance_y = distance_xy_to_object(object_or_first(game->chaser_object)).y;
	if (distance_y <= 3
	    || ((current_object->flags & FLAG_TOUCHED) != 0u && (current_object->touched_by->flags & FLAG_ATTACKING) != 0u))
	{
		current_object->speed_x = 0;
		current_object->speed_y = 0;
		current_object->handler = push_crate_break;
		push_crate_break();
		return;
	}
	if ((current_object->flags & FLAG_TOUCHED) != 0u && current_object->push_crate.stopped == 0u)
	{
		const struct object *toucher = object_or_first(current_object->touched_by);

		if (current_object->push_quadrant == (int16_t)(toucher->direction + 64u) / 64 - 1)
			direction_to_speed((uint32_t)toucher->speed >> 16, push_crate_push_angles[current_object->push_quadrant],
			                   &current_object->speed_x, &current_object->speed_y);
	}
	push_crate_move();
}

/* Every other frame the next of push_crate_break_sprites; at the last every ring the crate still holds is
   released and push_crate_move takes over. Then push_crate_move. */
void push_crate_break(void)
{
	current_object->push_crate.frame_count = (current_object->push_crate.frame_count + 1u) & 1u;
	if (current_object->push_crate.frame_count == 0u)
	{
		const uint8_t break_frame = ++current_object->push_crate.break_frame;

		current_object->sprite_frame = push_crate_break_sprites[break_frame];
		if (break_frame == CRATE_BROKEN)
		{
			current_object->handler = push_crate_move;
			if (current_object->push_crate_ring_count > 0)
			{
				game->rings_to_release = current_object->push_crate_ring_count;
				push_crate_release_rings();
			}
		}
	}
	push_crate_move();
}

/* Moves, removed off screen. Whole: touchable, drawn 13 up, and while it slides in x a ring each time
   ring_timer runs out (every 17 frames) while ring_count lasts. Broken: drawn under everything. */
void push_crate_move(void)
{
	move_object_projected();
	if (delete_if_off_screen())
		return;
	if (current_object->push_crate.break_frame == CRATE_BROKEN)
	{
		queue_sprite_in_bucket(255);
		return;
	}
	current_object->health = 127;
	add_to_touchable_list();
	queue_sprite_at_depth((uint16_t)(current_object->screen_y - 13u));
	if (current_object->speed_x != 0 && --current_object->push_crate.ring_timer < 0
	    && current_object->push_crate_ring_count > 0)
	{
		current_object->push_crate_ring_count--;
		current_object->push_crate.ring_timer = 16;
		game->rings_to_release = 1u;
		push_crate_release_rings();
	}
}

/* The stop post: when its crate (parent) comes within 51 in y, the crate stops for good. Draws the post and
   its top piece 15 higher, sorted 17 in front. */
void push_crate_stop_post_update(void)
{
	unproject_object();
	struct object *crate = current_object->parent;
	distance_xy_to_object(crate);
	if (game->distance_to_player_2 <= 51)
	{
		crate->push_crate.stopped = 1u;
		crate->speed_x = 0;
		crate->speed_y = 0;
	}
	queue_sprite();
	current_object = current_object->child;
	place_sprite_near_cursor(0, -15);
	queue_sprite_at_depth((uint16_t)(current_object->screen_y + 17u));
}

/* Drops rings_to_release rings behind the crate, opposite its push_quadrant, with no flip and no random
   spread. */
void push_crate_release_rings(void)
{
	game->released_ring_angle = push_crate_push_angles[(current_object->push_quadrant + 2u) & 3u];
	game->released_ring_flip = 0u;
	game->released_rings_random = 0u;
	drop_rings();
}

/* The blue stone panel: a box 7 x 64, 100 high, solid, breakable_panel_wait. Its piece is the arch outline
   whose palette draw_breakable_panel cycles. */
void breakable_panel_init(void)
{
	current_object->sprite_frame = 0x9278u;
	current_object->sprite_palette = 0x91F0u;
	current_object->flags |= FLAG_BOX;
	current_object->hitbox_size_x = 7u;
	current_object->hitbox_size_y = 64;
	current_object->hitbox_offset_x = -4;
	current_object->hitbox_offset_y = -40;
	current_object->hitbox_height = 100;
	current_object->kind = CONTACT_SOLID;
	current_object->handler = breakable_panel_wait;
	current_object = current_object->child;
	current_object->sprite_frame = 0x9308u;
	current_object->sprite_palette = 0x9200u;
}

/* Once touched by an attacking object: spawn_arg_2 rings spread at random around angle spawn_arg_1, and
   breakable_panel_break. Until then draw_breakable_panel. */
void breakable_panel_wait(void)
{
	if ((current_object->flags & FLAG_TOUCHED) == 0u || (current_object->touched_by->flags & FLAG_ATTACKING) == 0u)
	{
		draw_breakable_panel();
		return;
	}
	game->released_ring_flip = 0u;
	game->released_rings_random = 1u;
	game->released_ring_angle = current_object->spawn_arg_1;
	game->rings_to_release = current_object->spawn_arg_2;
	drop_rings();
	current_object->handler = breakable_panel_break;
	breakable_panel_break();
}

/* Plays the 17 breakable_panel_break_frames, one every 3 frames, as the panel cracks open to an arched
   doorway; then only draw_breakable_panel. Drawn every frame. */
void breakable_panel_break(void)
{
	if (current_object->breakable_panel.frame_timer-- == 0u)
	{
		current_object->sprite_frame = breakable_panel_break_frames[(uint8_t)current_object->breakable_panel.frame_index];
		current_object->breakable_panel.frame_timer = 2u;
		current_object->breakable_panel.frame_index++;
		if (current_object->breakable_panel.frame_index > 16)
			current_object->handler = draw_breakable_panel;
	}
	draw_breakable_panel();
}

/* Drawn 32 up and touchable, even open; removed off screen. Unbroken, its outline piece is drawn 25 up and
   its palette steps through breakable_panel_glow_steps every 3 frames, pausing midway and at the end. */
void draw_breakable_panel(void)
{
	unproject_object();
	if (delete_if_off_screen())
		return;
	queue_sprite_at_depth((uint16_t)(current_object->screen_y - 32u));
	add_to_touchable_list();
	if (current_object->breakable_panel.frame_index != 0)
		return;

	/* the outline glows: each colour of its steps for its time */
	current_object = current_object->child;
	if (current_object->breakable_panel_outline.glow_timer-- == 0u)
	{
		current_object->sprite_palette = breakable_panel_glow_palettes[breakable_panel_glow_steps[(uint8_t)current_object->breakable_panel_outline.glow_step]];
		current_object->breakable_panel_outline.glow_timer = 2u;
		current_object->breakable_panel_outline.glow_step++;
		if (current_object->breakable_panel_outline.glow_step == 15)
			current_object->breakable_panel_outline.glow_timer = 15;
		if (current_object->breakable_panel_outline.glow_step > 28)
		{
			current_object->breakable_panel_outline.glow_timer = 30;
			current_object->breakable_panel_outline.glow_step = 0;
		}
	}
	place_sprite_near_cursor(0u, 0u);
	queue_sprite_at_depth((uint16_t)(object_cursor->screen_y - 25u));
}

/* A stone floor block of the stage 3 finale: its kind (the spawn's sprite_frame) gives
   its sprite offsets, a depth offset, the animation and which
   stage_03_floor_block_falls mark it waits for. Clears both marks. */
void stage_03_floor_block_start(void)
{
	const uint32_t block_kind = current_object->sprite_frame;
	current_object->stage_03_floor_block.kind = block_kind;
	const struct stage_03_floor_block_kind *kind = &stage_03_floor_block_kinds[block_kind];
	const struct stage_03_floor_block_shape *shape = record_at(stage_03_floor_block_kinds_data, kind->shape);
	current_object->sprite_offset_x = shape->sprite_offset_x;
	current_object->sprite_offset_y = shape->sprite_offset_y;
	current_object->stage_03_floor_block.depth_offset = shape->depth_offset;
	/* its animation follows the shape */
	const struct stage_03_floor_block_animation *animation = (const void *)(shape + 1);
	current_object->animation = (const void *)animation;
	current_object->stage_03_floor_block.fall_mark = kind->fall_flag;
	current_object->sprite_flags = VIDEO_SPRITE_UNZOOMED | SPRITE_ANCHOR_FEET;
	current_object->sprite_palette = 0x9040u;
	current_object->handler = stage_03_floor_block_update;
	current_object->hitbox_size_x = 16;
	current_object->hitbox_size_y = 16;
	current_object->speed_z = 0;
	current_object->flags = FLAG_BOX;
	game->stage_03_floor_block_falls[0] = 0u;
	game->stage_03_floor_block_falls[1] = 0u;
	current_object->sprite_frame = animation->first_frame;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 8;
	current_object->animation_timer = 0;
	current_object->z = 0;
	project_object();
}

/* A floor block of the finale on the screen: drawn, or removed below screen y 344. */
static void stage_03_floor_block_draw(void)
{
	update_screen_position();
	if (current_object->screen_y >= 344)
	{
		delete_current_object();
		return;
	}
	queue_sprite_at_depth((uint16_t)(current_object->screen_y - current_object->stage_03_floor_block.depth_offset - current_object->sprite_offset_y));
}

/* Waits until its stage_03_floor_block_falls mark is set, then falls with gravity, kinds 0 to 3 losing
   their sprite offsets, and plays its crumble animation once. Removed below screen y 344. */
void stage_03_floor_block_update(void)
{
	if (game->stage_03_floor_block_falls[current_object->stage_03_floor_block.fall_mark] != 0u)
	{
		current_object->speed_z += 0x1000u;
		current_object->z += current_object->speed_z;
		if (current_object->stage_03_floor_block.kind < 4)
		{
			current_object->sprite_offset_x = 0;
			current_object->sprite_offset_y = 0;
		}
		if (current_object->animation_speed >= 0 && animate().at_last_step)
			current_object->animation_speed = -1;
	}
	stage_03_floor_block_draw();
}

/* spiked_roller.state (the values spiked_roller_kinds and spiked_roller_events give) */
enum
{
	ROLLER_CHASE = 0,
	ROLLER_FALL_OFF_LEDGE = 1,
	ROLLER_FOLLOW_LEADER = 2,
	ROLLER_DROP_IN = 3,
	ROLLER_RAM = 4,
	ROLLER_REMOVE = 5,
	ROLLER_CRASH_INTO_MACHINE = 6,
	ROLLER_SINK_AND_JUMP = 7,
	ROLLER_FALL = 8,
	ROLLER_BURST_OUT = 9,
	ROLLER_SMASH_WALL = 10,
	ROLLER_WAIT_FOR_TURN = 11,
	ROLLER_WAIT_TO_BURST_OUT = 12,
	ROLLER_SHIFT_BOX = 13,
	ROLLER_WAIT_HIDDEN = 14,
	ROLLER_SPAWN_FIXED_ZONE = 15,
	ROLLER_CHASE_AGAIN = 16
};

/* spiked_roller.substate while ramming, while crashing into the machine, and while sinking */
enum
{
	RAM_CHARGE = 0,
	RAM_PAUSE = 1,
	RAM_BACK_OFF = 2,
	RAM_TURN = 3,
	RAM_CHARGE_AGAIN = 4
};
enum
{
	CRASH_START = 0,
	CRASH_ROLL = 1,
	CRASH_HIT = 2,
	CRASH_SINK = 3,
	CRASH_START_AGAIN = 4
};
enum
{
	SINK_DOWN = 0,
	SINK_JUMP = 1
};

/* spiked_roller.path_direction, the way the roller goes (enum quarter), can also be this: it moves as
   QUARTER_Y_UP and leaves the screen as QUARTER_Y_DOWN. A spiked_roller_events record's test names the way
   the roller must have reached its coordinate. */
#define QUARTER_Y_UP_LEADING_LEFT 4

/* One part of a new roller, linked behind previous_part, with the box and the way of the layout's part
   record and the next animation frame of spiked_roller_part_frames; object_cursor is the leader. */
static void spiked_roller_set_up_part(struct object *previous_part)
{
	current_object->sprite_palette = 0x82F0u;
	current_object->hitbox_height = 240;
	current_object->kind = CONTACT_SOLID_STURDY;
	current_object->handler = spiked_roller_update;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 5;
	current_object->speed_z = 0;
	current_object->spiked_roller.state = ROLLER_FOLLOW_LEADER;
	current_object->spiked_roller.removed = 0u;
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	const struct spiked_roller_part *part = game->roller_part_record;
	current_object->sprite_flags = part->sprite_flags;
	current_object->hitbox_size_x = part->hitbox_size_x;
	current_object->hitbox_size_y = part->hitbox_size_y;
	current_object->spiked_roller.path_direction = part->path_direction;
	current_object->flags = part->flags;
	current_object->hitbox_offset_x = part->hitbox_offset_x;
	current_object->hitbox_offset_y = part->hitbox_offset_y;
	current_object->direction = current_object->spiked_roller.path_direction << 8;
	current_object->spiked_roller.leader = object_cursor;
	current_object->parent = previous_part;
	previous_part->child = current_object;
	current_object->animation_timer = 0;
	current_object->animation = spiked_roller_animation_data;
	current_object->animation_frame = game->roller_part_frame_cursor[0];
	game->roller_part_frame_cursor = game->roller_part_frame_cursor + 1;
	current_object->sprite_frame = spiked_roller_frames[current_object->animation_frame];
}

/* Whether no roller is the chaser. */
static bool no_chaser(void)
{
	return game->chaser_object == NULL;
}

/* Builds a spiked roller of kind sprite_frame (spiked_roller_kinds): its parts side by side (spacing and part
   record from its layout), following the leader, which takes the kind's first state (ROLLER_CHASE freezes
   the players, ROLLER_WAIT_HIDDEN holds it high above), its script, its back zone and chaser_object if no
   roller has it. */
void spiked_roller_start(void)
{
	const uint32_t roller_kind = current_object->sprite_frame;
	current_object->spiked_roller.roller_kind = roller_kind;
	current_object->spiked_roller.event_offset = spiked_roller_events[roller_kind];
	const struct spiked_roller_kind *kind = record_at(spiked_roller_kinds_data, spiked_roller_kinds[roller_kind]);
	game->roller_parts_left = kind->part_count;
	game->roller_first_state = kind->first_state;
	game->roller_back_zone_index = kind->back_zone;
	/* its chase script follows the record */
	current_object->spiked_roller.path = (const void *)(kind + 1);
	const struct spiked_roller_layout *layout = record_at(spiked_roller_layouts_data, kind->layout);
	game->roller_step_x = (uint32_t)layout->step_x << 16;
	game->roller_step_y = (uint32_t)layout->step_y << 16;
	/* every part takes the record that follows the two steps */
	game->roller_part_record = (const void *)layout->pad_02;
	current_object->flags = 0u;
	find_floor();
	current_object->z = current_object->floor_z;
	current_object->chaser.screen_threshold = 0;
	current_object->chaser.catch_up_factor = 0u;
	current_object->chaser.base_speed = 0;
	current_object->chaser.wait_timer = 0;
	current_object->spiked_roller.rumble_timer = 0u;
	current_object->spiked_roller.substate = RAM_CHARGE;
	current_object->spiked_roller.removed = 0u;
	current_object->spiked_roller.holding_back = 0u;
	game->roller_ram_count = 0u;
	game->roller_ram_hit = 0u;
	game->machine_fire_done = 0u;
	current_object->spiked_roller.rumble_off_screen = 0xFFu;
	if (no_chaser())
		game->chaser_object = current_object;
	game->roller_part_x = current_object->x;
	game->roller_part_y = current_object->y;
	game->roller_part_frame_cursor = spiked_roller_part_frames_data;
	struct object *previous_part = current_object;
	for (;;)
	{
		spiked_roller_set_up_part(previous_part);
		previous_part = current_object;
		if (game->roller_parts_left-- <= 1)
			break;
		struct object *next_part = allocate_object();
		if (next_part == NULL)
			return;
		current_object = next_part;
		game->roller_part_x += game->roller_step_x;
		current_object->x = game->roller_part_x;
		game->roller_part_y += game->roller_step_y;
		current_object->y = game->roller_part_y;
		current_object->z = object_cursor->z;
		current_object->spiked_roller.path_direction = object_cursor->spiked_roller.path_direction;
	}
	current_object->child = NULL;
	object_cursor->spiked_roller.state_word = game->roller_first_state;
	spawn_roller_back_zone(game->roller_back_zone_index);
	if (object_cursor->spiked_roller.state == ROLLER_CHASE)
		game->players_frozen = 0xFFu;
	if (object_cursor->spiked_roller.state == ROLLER_WAIT_HIDDEN)
	{
		object_cursor->speed_z = -0x100000;
		object_cursor->z = 0x500000;
		object_cursor->speed_x = 0x8000;
		object_cursor->speed_y = 0;
		object_cursor->flags |= ROLLER_HIDDEN;
	}
}

/* Every roller part's handler: the state's routine; then a part marked PART_REMOVED goes (clearing
   chaser_object if it is it), a hidden one is not drawn, and the rest join the zone list and are drawn (at
   the previous floor while falling off a ledge). */
void spiked_roller_update(void)
{
	switch (current_object->spiked_roller.state)
	{
	case ROLLER_CHASE:
		spiked_roller_chase();
		break;
	case ROLLER_FALL_OFF_LEDGE:
		spiked_roller_fall_off_ledge();
		break;
	case ROLLER_FOLLOW_LEADER:
		spiked_roller_follow_leader();
		break;
	case ROLLER_DROP_IN:
		spiked_roller_drop_in();
		break;
	case ROLLER_RAM:
		spiked_roller_ram();
		break;
	case ROLLER_REMOVE:
		spiked_roller_remove();
		break;
	case ROLLER_CRASH_INTO_MACHINE:
		spiked_roller_crash_into_machine();
		break;
	case ROLLER_SINK_AND_JUMP:
		spiked_roller_sink_and_jump();
		break;
	case ROLLER_FALL:
		spiked_roller_fall();
		break;
	case ROLLER_BURST_OUT:
		spiked_roller_burst_out();
		break;
	case ROLLER_SMASH_WALL:
		spiked_roller_smash_wall();
		break;
	case ROLLER_WAIT_FOR_TURN:
		spiked_roller_wait_for_turn();
		break;
	case ROLLER_WAIT_TO_BURST_OUT:
		spiked_roller_wait_to_burst_out();
		break;
	case ROLLER_SHIFT_BOX:
		spiked_roller_shift_box();
		break;
	case ROLLER_WAIT_HIDDEN:
		spiked_roller_wait_hidden();
		break;
	case ROLLER_SPAWN_FIXED_ZONE:
		spiked_roller_spawn_fixed_zone();
		break;
	case ROLLER_CHASE_AGAIN:
		spiked_roller_chase();
		break;
	}
	if (current_object->spiked_roller.removed != 0u)
	{
		if (game->chaser_object == current_object)
			game->chaser_object = NULL;
		delete_current_object();
		return;
	}
	if ((current_object->flags & ROLLER_HIDDEN) != 0u)
		return;
	add_to_zone_list();
	if (current_object->spiked_roller.state == ROLLER_FALL_OFF_LEDGE)
	{
		queue_sprite_at_previous_floor();
		return;
	}
	queue_sprite_at_base();
}

/* The leader's chase: its first frame, and unless holding back every frame no player is in trouble, reads
   the script; a player in trouble starts holding back (base_speed 0, screen_threshold at the edge ahead).
   Then spiked_roller_chase_move_step. */
void spiked_roller_chase(void)
{
	const uint32_t flags = current_object->flags;
	current_object->flags = flags | SCRIPT_STARTED;
	if ((flags & SCRIPT_STARTED) == 0u)
	{
		spiked_roller_chase_read_script();
		return;
	}
	if (current_object->spiked_roller.holding_back != 0u)
	{
		spiked_roller_chase_move_step();
		return;
	}
	if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
	{
		spiked_roller_chase_read_script();
		return;
	}
	current_object->spiked_roller.holding_back = 0xFFu;
	current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
	current_object->chaser.base_speed = 0;
	current_object->chaser.hold_start_position = game->scroll_position;
	current_object->chaser.hold_timer = 0xFFu;
	current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
	switch (current_object->spiked_roller.path_direction)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_X_DOWN:
	case QUARTER_Y_UP_LEADING_LEFT:
		current_object->chaser.screen_threshold = 352;
		break;
	case QUARTER_X_UP:
	case QUARTER_Y_UP:
		current_object->chaser.screen_threshold = -32;
		break;
	default:
		return;
	}
	spiked_roller_chase_move_step();
}

/* With wait_timer out and scroll_position at the next path record: loads screen_threshold, catch_up_factor,
   base_speed and wait_timer (no wait: it hurts and the players are free); a negative factor ends the path
   (the roller goes once off screen). Then spiked_roller_chase_move_step. */
void spiked_roller_chase_read_script(void)
{
	if (current_object->chaser.wait_timer == 0)
	{
		const struct spiked_roller_chase_step *record = current_object->spiked_roller.path;

		if (game->scroll_position >= record->position)
		{
			if (record->catch_up_factor >= 0)
			{
				current_object->chaser.screen_threshold = record->screen_threshold;
				current_object->chaser.catch_up_factor = record->catch_up_factor;
				current_object->chaser.base_speed = record->base_speed;
				current_object->chaser.wait_timer = record->wait;
				current_object->spiked_roller.path = record + 1;
				if (current_object->chaser.wait_timer == 0)
				{
					current_object->kind = CONTACT_ROLLER;
					game->players_frozen = 0u;
				}
			}
			else
			{
				current_object->chaser.catch_up_factor = 0u;
				current_object->chaser.base_speed = 0;
				if (is_off_screen())
				{
					current_object->spiked_roller.state = ROLLER_REMOVE;
					return;
				}
			}
		}
	}
	spiked_roller_chase_move_step();
}

/* All three players have finished and the goal is still locked. */
static bool stage_03_all_finished(void)
{
	return game->players_finished[0] == 0xFFu && game->players_finished[1] == 0xFFu
	       && game->players_finished[2] == 0xFFu && game->goal_unlocked == 0u;
}

/* The roller stops holding back: its threshold and base speed again. */
static void spiked_roller_stop_holding_back(void)
{
	current_object->spiked_roller.holding_back = 0u;
	current_object->chaser.screen_threshold = current_object->chaser.saved_threshold;
	current_object->chaser.base_speed = current_object->chaser.saved_base_speed;
}

/* The speed that keeps up with the camera: factor / 256 of its ground speed, and at least base_speed. */
static int16_t catch_up_speed(uint16_t factor, int16_t base_speed)
{
	compute_camera_ground_speed();
	const int16_t speed = (uint16_t)((uint32_t)game->camera_ground_speed_int * factor) >> 8;

	return speed <= base_speed ? base_speed : speed;
}

/* base_speed while the roller is past screen_threshold the way it goes (path_direction), else catching up. */
static int16_t spiked_roller_speed(void)
{
	switch (current_object->spiked_roller.path_direction)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_X_DOWN:
		if (current_object->screen_x <= current_object->chaser.screen_threshold)
			return current_object->chaser.base_speed;
		break;
	case QUARTER_X_UP:
	case QUARTER_Y_UP:
	case QUARTER_Y_UP_LEADING_LEFT:
		if (current_object->chaser.screen_threshold <= current_object->screen_x)
			return current_object->chaser.base_speed;
		break;
	default:
		return 0;
	}
	current_object->chaser.wait_timer = 0;
	if (current_object->spiked_roller.holding_back != 0u)
		spiked_roller_stop_holding_back();
	return catch_up_speed(current_object->chaser.catch_up_factor, current_object->chaser.base_speed);
}

/* The roller turns as fast as chaser_speed says. */
static void spiked_roller_set_animation_speed(void)
{
	int16_t speed_level = (uint16_t)game->chaser_speed >> 4;

	if (speed_level > 5)
		speed_level = 5;
	current_object->animation_speed = spiked_roller_animation_speeds[speed_level];
}

/* Keeps to the floor under it (not roller kinds 2 and 5); over a drop of more than 8 it falls off and is no
   longer chaser_object. */
static void spiked_roller_keep_to_floor(void)
{
	if (current_object->spiked_roller.roller_kind == 5u || current_object->spiked_roller.roller_kind == 2u)
		return;
	find_floor();
	const uint16_t z_int = current_object->z_int;
	const uint16_t floor_z_int = current_object->floor_z_int;
	const int16_t height_above_floor = floor_z_int - z_int;
	if (floor_z_int == z_int || height_above_floor <= 8)
		current_object->z = current_object->floor_z;
	else
	{
		current_object->spiked_roller.state = ROLLER_FALL_OFF_LEDGE;
		game->chaser_object = NULL;
	}
}

/* This frame's speed: by the threshold, or while holding back the slower of the two until it has scrolled
   768, its hold_timer runs out or all three players have finished. */
static int16_t spiked_roller_chase_speed(void)
{
	if (current_object->spiked_roller.holding_back == 0u)
		return spiked_roller_speed();
	if ((int16_t)(game->scroll_position - current_object->chaser.hold_start_position) >= 768)
	{
		spiked_roller_stop_holding_back();
		return catch_up_speed(current_object->chaser.catch_up_factor, current_object->chaser.base_speed);
	}
	if (game->no_player_in_play != 0u)
		current_object->chaser.hold_timer = 0xFFu;
	if (current_object->chaser.hold_timer-- == 0u || stage_03_all_finished())
	{
		spiked_roller_stop_holding_back();
		return catch_up_speed(current_object->chaser.catch_up_factor, current_object->chaser.base_speed);
	}
	return spiked_roller_speed();
}

/* Moves along path_direction by chaser_speed (16 is a step of 1 a frame). */
static void spiked_roller_roll(void)
{
	const uint32_t move_step = (uint32_t)game->chaser_speed << 12;

	switch (current_object->spiked_roller.path_direction)
	{
	case QUARTER_Y_DOWN:
		current_object->y -= move_step;
		current_object->speed_y = move_step;
		current_object->speed_x = 0;
		break;
	case QUARTER_X_UP:
		current_object->x += move_step;
		current_object->speed_x = move_step;
		current_object->speed_y = 0;
		break;
	case QUARTER_Y_UP:
	case QUARTER_Y_UP_LEADING_LEFT:
		current_object->y += move_step;
		current_object->speed_y = move_step;
		current_object->speed_x = 0;
		break;
	case QUARTER_X_DOWN:
		current_object->x -= move_step;
		current_object->speed_x = move_step;
		current_object->speed_y = 0;
		break;
	}
}

/* Off screen the way it goes only the script's events are looked at; on screen it rumbles too. */
static void spiked_roller_rumble_and_check(void)
{
	bool off_screen = false;

	switch (current_object->spiked_roller.path_direction)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_X_DOWN:
	case QUARTER_Y_UP_LEADING_LEFT:
		off_screen = current_object->screen_x > 320;
		break;
	case QUARTER_X_UP:
		off_screen = current_object->screen_x < -80;
		break;
	case QUARTER_Y_UP:
		off_screen = current_object->screen_x < 0;
		break;
	default:
		return;
	}
	if (off_screen)
	{
		current_object->spiked_roller.rumble_off_screen = 0xFFu;
		spiked_roller_chase_check_event();
		return;
	}
	spiked_roller_chase_rumble();
}

/* The leader's frame of the chase: it keeps to its floor, takes this frame's speed as chaser_speed and, once
   wait_timer is out, rolls by it unless the screen is grey; then spiked_roller_rumble_and_check. */
void spiked_roller_chase_move_step(void)
{
	spiked_roller_keep_to_floor();
	project_object();
	game->chaser_speed = spiked_roller_chase_speed();
	if (game->current_game_mode != GAME_MODE_SCREEN_WIPE)
		current_object->chaser.wait_timer--;
	if (current_object->chaser.wait_timer <= 0)
	{
		current_object->chaser.wait_timer = 0;
		if (game->grey_screen_active == 0u)
			spiked_roller_roll();
		else
			game->chaser_speed = 0;
	}
	if (game->chaser_speed != 0)
	{
		spiked_roller_set_animation_speed();
		animate();
	}
	spiked_roller_rumble_and_check();
}

/* The rumble's sound, and the frames to the next one by chaser_speed. */
static void spiked_roller_rumble(void)
{
	play_sound(SOUND_RUMBLE);
	uint32_t speed_level = (uint16_t)game->chaser_speed >> 4;
	if (speed_level > 4)
		speed_level = 4;
	current_object->spiked_roller.rumble_timer = spiked_roller_rumble_delays[speed_level];
}

/* The rumble on screen: back from off screen rumble_timer restarts; while it moves it rumbles every
   spiked_roller_rumble_delays frames. Then spiked_roller_chase_check_event. */
void spiked_roller_chase_rumble(void)
{
	if (current_object->spiked_roller.rumble_off_screen != 0u)
	{
		current_object->spiked_roller.rumble_off_screen = 0u;
		current_object->spiked_roller.rumble_timer = 0u;
	}
	if (game->chaser_speed == 0)
		current_object->spiked_roller.rumble_off_screen = 0xFFu;
	else if (current_object->spiked_roller.rumble_timer-- == 0u)
		spiked_roller_rumble();
	spiked_roller_chase_check_event();
}

/* Once scroll_position reaches the next spiked_roller_events record (event_offset), not ramming, and the
   roller has reached the record's coordinate the way its test says, it takes the record's state and moves
   on to the next record. */
void spiked_roller_chase_check_event(void)
{
	const struct spiked_roller_event *event = record_at(spiked_roller_events_data, current_object->spiked_roller.event_offset);

	if (game->scroll_position >= event->position && current_object->spiked_roller.substate == RAM_CHARGE)
	{
		bool passed = false;

		switch (event->test)
		{
		case QUARTER_Y_DOWN:
		case QUARTER_Y_UP_LEADING_LEFT:
			passed = current_object->y_int <= event->coordinate;
			break;
		case QUARTER_X_UP:
			passed = event->coordinate <= current_object->x_int;
			break;
		case QUARTER_Y_UP:
			passed = event->coordinate <= current_object->y_int;
			break;
		case QUARTER_X_DOWN:
			passed = current_object->x_int <= event->coordinate;
			break;
		}
		if (passed)
		{
			current_object->spiked_roller.state = event->state;
			current_object->spiked_roller.event_offset += sizeof *event;
		}
	}
	game->roller_ram_hit = 0u;
}

/* Falling off a ledge: drawn in another priority group, then spiked_roller_fall. */
void spiked_roller_fall_off_ledge(void)
{
	current_object->sprite_palette |= 0x4000u;
	spiked_roller_fall();
}

/* Falls with gravity, spinning fast; removed once below screen y 304. */
void spiked_roller_fall(void)
{
	current_object->speed_z += 0x1000u;
	current_object->z += current_object->speed_z;
	current_object->animation_speed = 1;
	animate();
	if (current_object->screen_y >= 304)
		current_object->spiked_roller.removed = PART_REMOVED;
	project_object();
}

/* The other four parts: the leader's place along the way it goes, its kind, box and floors, its falls, and
   hidden and running backwards as it is; animated at the chase speed. Removed when the leader is. */
void spiked_roller_follow_leader(void)
{
	const struct object *leader = current_object->spiked_roller.leader;

	if (leader->spiked_roller.state == ROLLER_REMOVE)
	{
		current_object->spiked_roller.removed = PART_REMOVED;
		return;
	}
	switch (current_object->spiked_roller.path_direction)
	{
	case QUARTER_Y_DOWN:
	case QUARTER_Y_UP:
	case QUARTER_Y_UP_LEADING_LEFT:
		current_object->y = leader->y;
		current_object->speed_y = leader->speed_y;
		break;
	case QUARTER_X_UP:
	case QUARTER_X_DOWN:
		current_object->x = leader->x;
		current_object->speed_x = leader->speed_x;
		break;
	}
	current_object->kind = leader->kind;
	current_object->hitbox_height = leader->hitbox_height;
	current_object->hitbox_offset_x = leader->hitbox_offset_x;
	current_object->hitbox_offset_y = leader->hitbox_offset_y;
	current_object->z = leader->z;
	current_object->floor_z = leader->floor_z;
	current_object->previous_floor_z = leader->previous_floor_z;
	if (leader->spiked_roller.state == ROLLER_FALL_OFF_LEDGE)
		current_object->spiked_roller.state = ROLLER_FALL_OFF_LEDGE;
	if (leader->spiked_roller.state == ROLLER_FALL)
		current_object->spiked_roller.state = ROLLER_FALL;
	project_object();
	if (game->chaser_speed != 0)
	{
		spiked_roller_set_animation_speed();
		/* backwards as the leader is */
		current_object->flags = (current_object->flags & ~FLAG_BACKWARD) | (leader->flags & FLAG_BACKWARD);
		animate();
	}
	/* hidden as the leader is */
	current_object->flags = (current_object->flags & ~ROLLER_HIDDEN) | (leader->flags & ROLLER_HIDDEN);
}

/* Hidden until scroll_position reaches 39680 or the machine's fire is done; then it drops in. */
void spiked_roller_wait_hidden(void)
{
	current_object->flags |= ROLLER_HIDDEN;
	if (game->scroll_position >= 39680u || game->machine_fire_done != 0u)
	{
		current_object->spiked_roller.state = ROLLER_DROP_IN;
		current_object->flags &= ~ROLLER_HIDDEN;
	}
}

/* Leaps and comes down on the ground (z 0): the screen shakes, SOUND_LANDING, and the chase. */
void spiked_roller_drop_in(void)
{
	current_object->speed_z += 0x8000u;
	current_object->z += current_object->speed_z;
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	current_object->animation_speed = 1;
	animate();
	current_object->floor_z = 0;
	if (current_object->speed_z_int >= 0 && current_object->floor_z_int <= current_object->z_int)
	{
		current_object->z = current_object->floor_z;
		current_object->spiked_roller.state = ROLLER_CHASE;
		game->camera_shake_active = 1u;
		play_sound(SOUND_LANDING);
	}
	project_object();
}

/* The ram: charge, pause, back off and turn by substate, with its own rumble. No script or event sets this
   state, so it never runs. */
void spiked_roller_ram(void)
{
	switch (current_object->spiked_roller.substate)
	{
	case RAM_CHARGE:
	case RAM_CHARGE_AGAIN:
		spiked_roller_ram_charge();
		break;
	case RAM_PAUSE:
		spiked_roller_ram_pause();
		break;
	case RAM_BACK_OFF:
		spiked_roller_ram_back_off();
		break;
	case RAM_TURN:
		spiked_roller_ram_wait();
		break;
	}
	if ((int8_t)current_object->spiked_roller.rumble_timer-- <= 1)
		spiked_roller_rumble();
	project_object();
}

/* The ram is over: back to the chase. */
static void spiked_roller_end_ram(void)
{
	current_object->spiked_roller.substate = RAM_CHARGE;
	game->roller_ram_count = 0u;
	current_object->spiked_roller.state = ROLLER_CHASE;
}

/* Rolls toward smaller y, 4 a frame, until 80 past the coordinate of the event that started the ram: the
   screen shakes, sound 7, next substate. Off screen, or after 4 charges, back to the chase. */
void spiked_roller_ram_charge(void)
{
	current_object->speed_x = 0;
	current_object->speed_y = -0x40000;
	game->chaser_speed = 64;
	current_object->y += current_object->speed_y;
	current_object->animation_speed = 1;
	animate();
	/* the record before the next one is the event that started the ram */
	const struct spiked_roller_event *next_event = record_at(spiked_roller_events_data, current_object->spiked_roller.event_offset);
	if ((int16_t)(next_event[-1].coordinate - 80) < current_object->y_int)
		return;
	current_object->spiked_roller.substate++;
	game->camera_shake_active = 1u;
	game->roller_ram_hit = 0xFFu;
	current_object->spiked_roller.pause_timer = 0u;
	play_sound(SOUND_EXPLOSION);
	if (is_off_screen_margin(80, 80))
	{
		spiked_roller_end_ram();
		current_object->flags &= ~FLAG_SEEN_ON_SCREEN;
		current_object->flags |= FLAG_BACKWARD;
	}
	game->roller_ram_count++;
	if ((int8_t)game->roller_ram_count >= 4)
		spiked_roller_end_ram();
}

/* Stopped for 60 frames; then it backs off with the animation forwards. */
void spiked_roller_ram_pause(void)
{
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	game->chaser_speed = 0;
	game->roller_ram_hit = 0u;
	current_object->spiked_roller.pause_timer++;
	if ((int8_t)current_object->spiked_roller.pause_timer >= 60)
	{
		current_object->spiked_roller.substate++;
		current_object->flags &= ~FLAG_BACKWARD;
	}
}

/* Rolls back toward larger y, 1 a frame, to the coordinate of the event that fired; then it turns with the
   animation backwards. */
void spiked_roller_ram_back_off(void)
{
	current_object->speed_x = 0;
	current_object->speed_y = 0x10000;
	game->chaser_speed = 16;
	current_object->y += current_object->speed_y;
	current_object->animation_speed = 4;
	animate();
	const struct spiked_roller_event *next_event = record_at(spiked_roller_events_data, current_object->spiked_roller.event_offset);
	if (next_event[-1].coordinate <= current_object->y_int)
	{
		current_object->spiked_roller.substate++;
		current_object->spiked_roller.pause_timer = 0u;
		current_object->flags |= FLAG_BACKWARD;
	}
}

/* Spins in place for 60 frames, counted only while a player is in play, then charges again. */
void spiked_roller_ram_wait(void)
{
	current_object->speed_x = 0;
	current_object->speed_y = 0;
	game->chaser_speed = 64;
	current_object->animation_speed = 1;
	animate();
	if (game->no_player_in_play == 0u)
	{
		current_object->spiked_roller.pause_timer++;
		if ((int8_t)current_object->spiked_roller.pause_timer >= 60)
			current_object->spiked_roller.substate = RAM_CHARGE;
	}
}

/* Marks the part for spiked_roller_update to remove. */
void spiked_roller_remove(void)
{
	current_object->spiked_roller.removed = PART_REMOVED;
}

/* Rolls toward smaller y into the machine (at 1 a frame, 5 once scroll_position reaches 34304) with its
   rumble until y 2784: it stops with the screen shaking, sound 6, the machine wrecked and the scroll going
   again; it goes once below screen y 344. */
void spiked_roller_crash_into_machine(void)
{
	switch (current_object->spiked_roller.substate)
	{
	case CRASH_START:
	case CRASH_START_AGAIN:
		current_object->spiked_roller.substate++;
		game->chaser_speed = 16;
		current_object->speed_y = -0x10000;
		current_object->animation_speed = spiked_roller_animation_speeds[1];
		/* fall through */
	case CRASH_ROLL:
		if (game->scroll_position >= 34304u)
		{
			game->chaser_speed = 80;
			current_object->speed_y = -0x50000;
		}
		current_object->y += current_object->speed_y;
		animate();
		if ((int8_t)current_object->spiked_roller.rumble_timer-- <= 1)
			spiked_roller_rumble();
		if (current_object->y_int <= 2784)
			current_object->spiked_roller.substate++;
		project_object();
		return;
	case CRASH_HIT:
		current_object->spiked_roller.substate++;
		game->chaser_speed = 0;
		current_object->speed_y = 0;
		game->camera_shake_active = 1u;
		play_sound(SOUND_CRASH);
		game->machine_wrecked = 0xFFu;
		game->scroll_resume_request = 0xFFu;
		update_screen_position();
		return;
	case CRASH_SINK:
		if (current_object->screen_y >= 344)
		{
			current_object->spiked_roller.state = ROLLER_REMOVE;
			game->chaser_object = NULL;
		}
		update_screen_position();
		return;
	}
}

/* Makes the finale's floor fall (sound 13 the first time) and sinks 64 into it, then jumps out forward and
   lands: the second mark of the floor blocks, the screen shakes, the goal unlocks, the floor crumbles, and it falls. */
void spiked_roller_sink_and_jump(void)
{
	if (current_object->spiked_roller.substate == SINK_JUMP)
	{
		current_object->speed_z += 0x3000u;
		current_object->z += current_object->speed_z;
		current_object->x += current_object->speed_x;
		current_object->animation_speed = 1;
		animate();
		if (current_object->speed_z_int >= 0 && current_object->floor_z_int <= current_object->z_int)
		{
			current_object->spiked_roller.state = ROLLER_FALL;
			current_object->speed_z = 0;
			game->stage_03_floor_block_falls[1] = 0xFFu;
			game->camera_shake_active = 1u;
			game->goal_unlocked = 0xFFu;
			play_sound(SOUND_CRUMBLE);
		}
		project_object();
		return;
	}
	if (game->stage_03_floor_block_falls[0] == 0u)
		play_sound(SOUND_CRUMBLE);
	game->stage_03_floor_block_falls[0] = 0xFFu;
	current_object->speed_z += 0x1000u;
	current_object->z += current_object->speed_z;
	game->chaser_speed = 64;
	current_object->speed_x = 0;
	current_object->animation_speed = 1;
	animate();
	if ((int16_t)(current_object->z_int - current_object->floor_z_int) >= 64)
	{
		current_object->spiked_roller.substate++;
		current_object->speed_z = -0x60000;
		current_object->speed_x = 0x30000;
	}
	project_object();
}

/* Sends piece flying as record says from the screen point screen_x, screen_y (rock_debris_fly), its
   animation the record's in animations. */
static void throw_debris_piece(struct object *piece, const struct rock_debris_piece *record, uint16_t screen_x, uint16_t screen_y, const void *animations)
{
	piece->sprite_flags = record->sprite_flags;
	piece->screen_x = screen_x + record->offset_x;
	piece->screen_y = screen_y + record->offset_y;
	piece->rock_debris.speed_x_16 = record->speed_x;
	piece->rock_debris.speed_y_16 = record->speed_y;
	piece->animation = record_at(animations, record->animation_offset);
	piece->sprite_palette = 0x8240u;
	piece->rock_debris.x_16 = (uint32_t)piece->screen_x << 4;
	piece->rock_debris.y_16 = (uint32_t)piece->screen_y << 4;
	piece->animation_frame = 0u;
	piece->animation_speed = 4;
	piece->animation_timer = 0;
	piece->flags = 0u;
	piece->sprite_scale = 0x100;
	piece->handler = rock_debris_fly;
}

/* Hidden for wait_timer frames, then it bursts out: the chase, it is chaser_object, the scroll goes again,
   sound 7, and pieces of wall (roller_wall_fragments) fly off. */
void spiked_roller_burst_out(void)
{
	current_object->flags |= ROLLER_HIDDEN;
	if (current_object->chaser.wait_timer-- > 1)
		return;
	current_object->spiked_roller.state = ROLLER_CHASE;
	game->chaser_object = current_object;
	current_object->flags &= ~ROLLER_HIDDEN;
	game->scroll_resume_request = 0xFFu;
	project_object();
	play_sound(SOUND_EXPLOSION);
	const uint16_t screen_x = current_object->screen_x;
	const uint16_t screen_y = current_object->screen_y;
	for (uint32_t i = 0; i < roller_wall_fragment_count; i++)
	{
		struct object *fragment = allocate_object();
		if (fragment == NULL)
			break;
		throw_debris_piece(fragment, &roller_wall_fragments[i], screen_x, screen_y, rock_debris_animations_data);
	}
}

/* Stops as a solid wall; in stage 14 the chaser is marked stopped. Removed once off screen. */
void spiked_roller_smash_wall(void)
{
	current_object->kind = CONTACT_SOLID_STURDY;
	game->chaser_speed = 0;
	if (game->stage == 14)
		game->chaser_stopped = 0xFFu;
	if (is_off_screen_margin(104, 112))
		current_object->spiked_roller.state = ROLLER_REMOVE;
	update_screen_position();
}

/* Waits, still and solid, until no roller is chaser_object, then takes its place and chases. */
void spiked_roller_wait_for_turn(void)
{
	current_object->kind = CONTACT_SOLID_STURDY;
	game->chaser_speed = 0;
	if (no_chaser())
	{
		current_object->spiked_roller.state = ROLLER_CHASE;
		game->chaser_object = current_object;
		current_object->hitbox_height = 64;
	}
	project_object();
}

/* Hidden until no roller is chaser_object; then bursts out after 60 frames. */
void spiked_roller_wait_to_burst_out(void)
{
	current_object->flags |= ROLLER_HIDDEN;
	if (no_chaser())
	{
		current_object->spiked_roller.state = ROLLER_BURST_OUT;
		current_object->chaser.wait_timer = 60;
	}
	project_object();
}

/* Moves its box and goes back to the chase. */
void spiked_roller_shift_box(void)
{
	current_object->spiked_roller.state = ROLLER_CHASE;
	current_object->hitbox_offset_y = -38;
	spiked_roller_chase();
}

/* Leaves an invisible solid box, 256 x 243 and 160 high, at a fixed place of the stage
   (roller_fixed_zone_update), then back to the chase. */
void spiked_roller_spawn_fixed_zone(void)
{
	struct object *zone = allocate_object();

	if (zone != NULL)
	{
		zone->sprite_flags = VIDEO_SPRITE_UNZOOMED | SPRITE_ANCHOR_FEET;
		zone->kind = CONTACT_SOLID_STURDY;
		zone->flags = FLAG_BOX;
		zone->hitbox_size_x = 256;
		zone->hitbox_size_y = 243;
		zone->direction = 768;
		zone->hitbox_height = 160;
		zone->sprite_offset_x = 0;
		zone->sprite_offset_y = 0;
		zone->hitbox_offset_x = 0;
		zone->hitbox_offset_y = 0;
		zone->x = -0x8AD0000;
		zone->y = 0x114A0000;
		zone->z = 0x4700000;
		zone->handler = roller_fixed_zone_update;
	}
	current_object->spiked_roller.state = ROLLER_CHASE;
	spiked_roller_chase();
}

/* The box spiked_roller_spawn_fixed_zone leaves: touchable until scroll_position reaches 30208, then
   removed. */
void roller_fixed_zone_update(void)
{
	if (game->scroll_position < 30208u)
	{
		project_object();
		add_to_touchable_list();
		return;
	}
	delete_current_object();
}

/* machine_fire.state */
enum
{
	FIRE_SMALL = 0,
	FIRE_SET_UP = 1,
	FIRE_CLIMB = 2,
	FIRE_START_ADVANCE = 3,
	FIRE_ADVANCE = 4,
	FIRE_END_ADVANCE = 5,
	FIRE_LEAVE = 6,
	FIRE_GONE = 7,
	FIRE_SMALL_AGAIN = 8
};

/* The machinery (machine_animation, a solid box 232 x 32, 80 high, machine_run) on its floor, not yet
   wrecked. Spawns its fire (machine_fire_update, a small flame) and a GO! arrow sign. */
void machine_start(void)
{
	current_object->sprite_flags = VIDEO_SPRITE_UNZOOMED | 6u;
	current_object->sprite_palette = 0x9050u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = FLAG_BOX;
	current_object->hitbox_offset_x = 0;
	current_object->hitbox_offset_y = -16;
	current_object->hitbox_size_x = 232;
	current_object->hitbox_size_y = 32;
	current_object->hitbox_height = 80;
	current_object->kind = CONTACT_SOLID_STURDY;
	game->machine_wrecked = 0u;
	current_object->handler = machine_run;
	current_object->animation = machine_animation_data;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 8;
	current_object->animation_timer = 0;
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
	struct object *fire = allocate_object();
	if (fire != NULL)
	{
		fire->sprite_flags = VIDEO_SPRITE_UNZOOMED | SPRITE_ANCHOR_FEET;
		fire->sprite_palette = 0x9060u;
		fire->flags = 0u;
		fire->sprite_offset_x = 0;
		fire->sprite_offset_y = 0;
		fire->handler = machine_fire_update;
		fire->machine_fire.state = FIRE_SMALL;
		fire->parent = current_object;
		fire->animation = machine_flame_animation_data;
		fire->animation_frame = 0u;
		fire->animation_speed = 2;
		fire->animation_timer = 0;
		fire->projected_x = current_object->projected_x + 44;
		fire->projected_y = current_object->projected_y;
		fire->projected_y_int -= 89;
		fire->z = current_object->z;
		spawn_sign(-2227, 2797, 5, 1086);
	}
}

/* The machine: animated until it is wrecked, then stopped on the smashed frame; touchable, drawn 104 up;
   removed once it has left the screen. */
void machine_run(void)
{
	if (game->machine_wrecked != 0u)
	{
		current_object->animation_frame = ANIMATION_STOPPED;
		current_object->sprite_frame = 0x68E8u;
	}
	if (check_left_screen())
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	if ((int8_t)current_object->animation_frame >= 0)
		animate();
	add_to_touchable_list();
	queue_sprite_at_depth((uint16_t)(current_object->screen_y - 104u));
}

/* The fire's sound, every 60 frames. */
static void machine_fire_hiss(void)
{
	if (current_object->machine_fire_sound_timer-- <= 1)
	{
		current_object->machine_fire_sound_timer = 60;
		play_sound(SOUND_FIRE);
	}
}

/* The fire becomes the box it climbs as (rising_fire_object), with a flame of its own and, when enough
   objects are free, the fireballs around it. */
static void machine_fire_set_up(void)
{
	current_object->machine_fire.state++;
	current_object->x = -0x8B40000;
	current_object->y = 0xA900000;
	current_object->flags = FLAG_BOX;
	current_object->hitbox_size_x = 144;
	current_object->hitbox_size_y = 208;
	current_object->hitbox_height = 112;
	current_object->hitbox_offset_x = -72;
	current_object->hitbox_offset_y = 0;
	current_object->kind = CONTACT_FIRE_BLAST;
	current_object->machine_fire_off_screen = 0xFFu;
	find_floor();
	current_object->z = current_object->floor_z;
	current_object->z += (uint32_t)current_object->hitbox_height << 16;
	game->rising_fire_object = current_object;
	current_object->machine_fire.path = machine_fire_script_data;
	current_object->chaser.holding_back = 0u;
	project_object();
	current_object->machine_fire.fixed_projected_x = (current_object->machine_fire.fixed_projected_x & 0xFFFFu) | ((uint32_t)current_object->projected_x << 16);
	current_object->machine_fire.projected_x_fraction = 0u;

	struct object *flame = allocate_object();
	if (flame == NULL)
		return;
	flame->handler = flame_start;
	flame->x = -0x8B80000;
	flame->y = 0xA500000;
	if (game->free_object_count < (int16_t)machine_fireball_count)
		return;
	game->machine_fireballs_left = ((const struct machine_fireball_spawns *)machine_fireball_count_data)->count;
	const struct machine_fireball_spawn *spawn = record_at(machine_fireball_count_data, sizeof(struct machine_fireball_spawns));
	/* with no object free the last one made is set up again */
	struct object *fireball = flame;
	do
	{
		fireball = object_or_held(allocate_object(), fireball);
		fireball->handler = fireball_start;
		fireball->fireball.state = 0u;
		fireball->x_int = spawn->x;
		fireball->x_fraction = 0u;
		fireball->y_int = spawn->y;
		fireball->y_fraction = 0u;
		fireball->fireball.target_x = spawn->target_x;
		fireball->fireball.target_y = spawn->target_y;
		fireball->z_int = spawn->z;
		fireball->z_fraction = 0u;
		fireball->fireball.next_handler = function_of(spawn->next_handler);
		spawn++;
	} while ((int16_t)game->machine_fireballs_left-- > 1);
}

/* The climb: its first frame, and unless holding back every frame no player is in trouble, reads the
   script; a player in trouble starts holding back (screen_threshold 224). */
static void machine_fire_climb(void)
{
	const uint32_t flags = current_object->flags;

	current_object->flags = flags | SCRIPT_STARTED;
	if ((flags & SCRIPT_STARTED) == 0u)
	{
		machine_fire_read_script();
		return;
	}
	if (current_object->chaser.holding_back == 0u)
	{
		if (game->no_player_in_play == 0u && game->player_mishap == 0u && game->player_dropping_in == 0u)
		{
			machine_fire_read_script();
			return;
		}
		current_object->chaser.holding_back = 0xFFu;
		current_object->chaser.saved_base_speed = current_object->chaser.base_speed;
		current_object->chaser.base_speed = 0;
		current_object->chaser.hold_start_position = game->scroll_position;
		current_object->chaser.hold_timer = 0xFFu;
		current_object->chaser.saved_threshold = current_object->chaser.screen_threshold;
		current_object->chaser.screen_threshold = 224;
	}
	machine_fire_climb_step();
}

/* Counts down the three lanes' timers and throws a fireball in each lane whose timer runs out, which takes
   a new time at random of up to 31 frames. */
static void machine_fire_throw_in_lanes(void)
{
	/* the lanes' timers: three counters of the fire's, the first of them sound_timer */
	game->fireball_lane = 3;
	do
	{
		uint8_t *timer = object_fireball_lane_timer(current_object, 3 - game->fireball_lane);
		const int8_t frames_left = *timer;

		*timer = frames_left - 1;
		if (frames_left <= 1)
		{
			*timer = next_random() & ~0xE0u;
			struct object *fireball = allocate_object();
			if (fireball == NULL)
				break;
			fireball->handler = fireball_start;
			fireball->fireball.state = 0u;
			fireball->x = current_object->x;
			fireball->y = current_object->y;
			fireball->y_int += game->fireball_lane * 56;
			fireball->fireball.target_x = fireball->x_int + *timer;
			fireball->fireball.target_y = fireball->y_int;
			fireball->z = current_object->z;
			fireball->fireball.next_handler = flame_start;
		}
	} while (game->fireball_lane-- > 1);
}

/* The machine's fire: a small flame until the machine is wrecked; then an invisible box that climbs
   (machine_fire_script), advances 128 frames in +x throwing fireballs in three lanes, and marks the fire
   done. */
void machine_fire_update(void)
{
	switch (current_object->machine_fire.state)
	{
	case FIRE_SMALL:
	case FIRE_SMALL_AGAIN:
		if ((int8_t)current_object->parent->animation_frame < 0)
			current_object->machine_fire.state++;
		update_screen_position();
		animate();
		queue_sprite();
		return;
	case FIRE_SET_UP:
		machine_fire_set_up();
		return;
	case FIRE_CLIMB:
		machine_fire_climb();
		return;
	case FIRE_START_ADVANCE:
		current_object->machine_fire.state++;
		current_object->machine_fire_sound_timer = 0;
		current_object->machine_fire_off_screen = 0u;
		current_object->machine_fire.move_frames = 0;
		current_object->z = 0x100000;
		current_object->x = -0x8520000;
		current_object->y = 0xA790000;
		current_object->hitbox_size_x = 88;
		current_object->hitbox_size_y = 418;
		current_object->hitbox_offset_x = -104;
		current_object->hitbox_offset_y = -96;
		current_object->kind = CONTACT_FLAME;
		current_object->direction = 256;
		/* fall through */
	case FIRE_ADVANCE:
		current_object->x += 0x10000;
		current_object->machine_fire.move_frames++;
		if (current_object->machine_fire.move_frames >= 128)
			current_object->machine_fire.state++;
		find_floor();
		machine_fire_throw_in_lanes();
		machine_fire_hiss();
		project_object();
		add_to_touchable_list();
		return;
	case FIRE_END_ADVANCE:
		game->machine_fire_done = 0xFFu;
		current_object->machine_fire.state++;
		/* fall through */
	case FIRE_LEAVE:
		if ((int16_t)(current_object->screen_y - current_object->hitbox_height) > 272 || current_object->screen_x <= -160)
			current_object->machine_fire.state++;
		machine_fire_hiss();
		update_screen_position();
		add_to_touchable_list();
		return;
	case FIRE_GONE:
		delete_current_object();
		return;
	}
}

/* Until the fire's top reaches the height of the next machine_fire_script record, machine_fire_climb_step;
   then it loads the record's screen_threshold, catch_up_factor, base_speed and wait_timer and climbs on, or
   at a negative factor the climb ends. */
void machine_fire_read_script(void)
{
	const struct machine_fire_script_step *step = current_object->machine_fire.path;

	if (step->height < (int16_t)(current_object->z_int - current_object->hitbox_height))
	{
		machine_fire_climb_step();
		return;
	}
	if (step->catch_up_factor < 0)
	{
		current_object->machine_fire.state++;
		machine_fire_hiss();
		update_screen_position();
		add_to_touchable_list();
		return;
	}
	current_object->chaser.screen_threshold = step->screen_threshold;
	current_object->chaser.catch_up_factor = step->catch_up_factor;
	current_object->chaser.base_speed = step->base_speed;
	current_object->chaser.wait_timer = step->wait;
	current_object->machine_fire.path = step + 1;
	machine_fire_climb_step();
}

/* The fire stops holding back: its threshold and base speed again. */
static void machine_fire_stop_holding_back(void)
{
	current_object->chaser.holding_back = 0u;
	current_object->chaser.screen_threshold = current_object->chaser.saved_threshold;
	current_object->chaser.base_speed = current_object->chaser.saved_base_speed;
}

/* base_speed while the fire's top is screen_threshold or higher on the screen, else catching up. */
static int16_t machine_fire_speed(void)
{
	if ((int16_t)(current_object->screen_y - current_object->hitbox_height) <= current_object->chaser.screen_threshold)
		return current_object->chaser.base_speed;
	if (current_object->chaser.holding_back != 0u)
		machine_fire_stop_holding_back();
	return catch_up_speed(current_object->chaser.catch_up_factor, current_object->chaser.base_speed);
}

/* The fire's box follows the flame: x and y from its place on the screen, and it is touchable. */
static void machine_fire_follow_flame(void)
{
	uint32_t point_x = current_object->machine_fire.fixed_projected_x;
	uint32_t point_y = current_object->projected_y * 2u;

	unproject_point(&point_x, &point_y);
	current_object->x = point_x;
	current_object->y = point_y;
	add_to_touchable_list();
}

/* The climb: base_speed while the fire's top is screen_threshold or higher on the screen, else catching up
   with the camera, in the hold-back limits; after wait_timer z climbs by it and projected x, y follow the
   floor's slant. Hisses while on screen. */
void machine_fire_climb_step(void)
{
	int16_t climb_speed = 0;

	if (current_object->chaser.holding_back == 0u)
		climb_speed = machine_fire_speed();
	else if ((int16_t)(game->scroll_position - current_object->chaser.hold_start_position) >= 768)
	{
		machine_fire_stop_holding_back();
		climb_speed = catch_up_speed(current_object->chaser.catch_up_factor, current_object->chaser.base_speed);
	}
	else
	{
		if (game->no_player_in_play != 0u)
			current_object->chaser.hold_timer = 0xFFu;
		if (current_object->chaser.hold_timer-- == 0u)
		{
			machine_fire_stop_holding_back();
			climb_speed = catch_up_speed(current_object->chaser.catch_up_factor, current_object->chaser.base_speed);
		}
		else
			climb_speed = machine_fire_speed();
	}
	current_object->speed_fraction = climb_speed;
	if (current_object->chaser.wait_timer-- <= 1)
	{
		current_object->chaser.wait_timer = 0;
		current_object->z -= (uint32_t)current_object->speed_fraction << 12;
	}
	const struct floor_attribute_record *floor_type = record_at(floor_types_data, current_object->floor_attribute);
	const uint32_t projected_dx = (floor_type->x_per_rise * (uint16_t)current_object->speed_fraction) >> 4;
	current_object->machine_fire.fixed_projected_x += projected_dx;
	current_object->projected_x = current_object->machine_fire.fixed_projected_x >> 16u;
	current_object->projected_y -= (int32_t)projected_dx >> 1;
	update_screen_position();
	if (current_object->screen_y > 352)
	{
		current_object->machine_fire_off_screen = 0xFFu;
		machine_fire_follow_flame();
		return;
	}
	if (current_object->machine_fire_off_screen != 0u)
	{
		current_object->machine_fire_off_screen = 0u;
		current_object->machine_fire_sound_timer = 0;
	}
	if (game->current_game_mode != GAME_MODE_GAME_OVER)
		machine_fire_hiss();
	machine_fire_follow_flame();
}

/* fireball_fly.state */
enum
{
	FIREBALL_FLYING = 0,
	FIREBALL_LANDED = 1
};

/* A fireball flipped in x, then init_fireball_flight. */
void start_fireball_flipped(void)
{
	current_object->sprite_flags = VIDEO_SPRITE_UNZOOMED | SPRITE_FLIP_X | SPRITE_ANCHOR_FEET;
	current_object->sprite_palette = 0x10C0u;
	init_fireball_flight();
}

/* The fireballs machine_fire_update throws, then init_fireball_flight. */
void fireball_start(void)
{
	current_object->sprite_flags = VIDEO_SPRITE_UNZOOMED | SPRITE_ANCHOR_FEET;
	current_object->sprite_palette = 0x9010u;
	init_fireball_flight();
}

/* A flight of 54 frames (36 in stage 12) to target_x, target_y, the arc's base floor_z = z;
   SOUND_EARTHQUAKE, fireball_fly. */
void init_fireball_flight(void)
{
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->animation = fireball_animation_data;
	current_object->animation_frame = 0u;
	current_object->animation_timer = 0;
	current_object->floor_z = current_object->z;
	current_object->fireball.state = FIREBALL_FLYING;
	current_object->animation_speed = 3;
	current_object->fireball.flight_timer = 54;
	if (game->stage == 12)
	{
		current_object->animation_speed = 2;
		current_object->fireball.flight_timer = 36;
	}
	const uint32_t flight_frames = current_object->fireball.flight_timer;
	current_object->speed_x = divide_s32(((uint32_t)current_object->fireball.target_x << 16) - current_object->x, flight_frames);
	current_object->speed_y = divide_s32(((uint32_t)current_object->fireball.target_y << 16) - current_object->y, flight_frames);
	current_object->speed_z = 0;
	current_object->direction = 0u;
	play_sound(SOUND_EARTHQUAKE);
	current_object->handler = fireball_fly;
}

/* While flight_timer runs: moves on an arc 320 high, drawn at its floor. Landed, it plays the rest of its
   animation, then next_handler takes over 40 higher. */
void fireball_fly(void)
{
	if (current_object->fireball.state == FIREBALL_LANDED)
	{
		if (animate_and_move())
		{
			current_object->handler = current_object->fireball.next_handler;
			current_object->fireball.state = FIREBALL_FLYING;
			current_object->z -= 0x280000u;
		}
		update_screen_position();
		queue_sprite();
		return;
	}
	current_object->x += current_object->speed_x;
	current_object->y += current_object->speed_y;
	current_object->arc_angle += game->stage == 12u ? 14u : 9u;
	current_object->z = current_object->floor_z - sine_table[current_object->arc_angle & 0x3FFu] * 320;
	animate_and_move();
	if (current_object->fireball.flight_timer-- <= 1)
	{
		current_object->fireball.state++;
		current_object->z = current_object->floor_z;
	}
	project_object();
	queue_sprite_at_floor();
}

/* A big flame set on its floor; flame_burn. */
void flame_start(void)
{
	current_object->sprite_flags = VIDEO_SPRITE_UNZOOMED;
	current_object->sprite_palette = 0x9010u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->animation = flame_animation_data;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 2;
	current_object->animation_timer = 0;
	current_object->handler = flame_burn;
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
}

/* Animated and drawn 48 in front until it has left the screen, then removed. */
void flame_burn(void)
{
	if (check_left_screen())
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	animate();
	queue_sprite_at_depth((uint16_t)(current_object->screen_y + 48u));
}

/* a rising flame's state */
enum
{
	FLAME_APPEAR = 0,
	FLAME_RISE = 1,
	FLAME_SPAWN_NEXT = 2,
	FLAME_WAIT_OFFSCREEN = 3,
	FLAME_APPEAR_AGAIN = 4
};

/* The flames that rise along the machine's fire: appear, rise, spawn the next or wait to leave the screen by
   state; removed when the fire is gone or off_screen is set. Animated, drawn 32 in front down to screen
   y 264. */
void rising_flame_update(void)
{
	switch (current_object->fireball.state)
	{
	case FLAME_APPEAR:
		rising_flame_init();
		break;
	case FLAME_RISE:
		rising_flame_rise();
		break;
	case FLAME_SPAWN_NEXT:
		rising_flame_spawn_next();
		break;
	case FLAME_WAIT_OFFSCREEN:
		rising_flame_wait_offscreen();
		break;
	case FLAME_APPEAR_AGAIN:
		rising_flame_init();
		break;
	}
	if (game->rising_fire_object->machine_fire.state == FIRE_GONE || current_object->fireball.off_screen != 0u)
	{
		delete_current_object();
		return;
	}
	animate();
	update_screen_position();
	if (current_object->screen_y > 264)
		return;
	queue_sprite_at_depth((uint16_t)(current_object->screen_y + 32u));
}

/* A rising flame (another palette in stage 8), its base floor_z = z; next state. */
void rising_flame_init(void)
{
	current_object->fireball.state++;
	current_object->sprite_flags = VIDEO_SPRITE_UNZOOMED;
	current_object->sprite_palette = 0x9010u;
	if (game->stage == 8u)
		current_object->sprite_palette = 0x9260u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->flags = 0u;
	current_object->animation = flame_animation_data;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 2;
	current_object->animation_timer = 0;
	current_object->fireball.off_screen = 0u;
	current_object->floor_z = current_object->z;
	project_object();
}

/* Rises 1 a frame until 40 above its base; then the next state. */
void rising_flame_rise(void)
{
	current_object->z -= 0x10000u;
	if ((int16_t)(current_object->floor_z_int - current_object->z_int) >= 40)
		current_object->fireball.state++;
}

/* While the fire climbs: once its top is level with this flame or above it, another rising flame at the
   fire's x and top and this flame's y, and the next state. Without the climb, the next state at once. */
void rising_flame_spawn_next(void)
{
	if (game->rising_fire_object->machine_fire.state != FIRE_CLIMB)
	{
		current_object->fireball.state++;
		return;
	}
	const struct object *fire = game->rising_fire_object;
	if (current_object->z_int < (int16_t)(fire->z_int - fire->hitbox_height))
		return;
	struct object *flame = allocate_object();
	if (flame == NULL)
		return;
	flame->handler = rising_flame_update;
	flame->fireball.state = FLAME_APPEAR;
	flame->x = fire->x;
	flame->y = current_object->y;
	flame->z = fire->z;
	flame->z_int -= fire->hitbox_height;
	current_object->fireball.state++;
}

/* off_screen once the flame is at screen y 272 or lower, or at screen x -64 or further left. */
void rising_flame_wait_offscreen(void)
{
	if (current_object->screen_y >= 272 || current_object->screen_x <= -64)
		current_object->fireball.off_screen = 0xFFu;
}

/* A brick pillar sprite fixed at screen 326, 117, shown by stage_03_end_pillar_show; returns it, NULL when
   no object is free. */
void spawn_stage_03_end_pillar(void)
{
	struct object *pillar = allocate_object_outside_loop();

	if (pillar != NULL)
	{
		pillar->sprite_flags = VIDEO_SPRITE_UNZOOMED | SPRITE_ANCHOR_FEET;
		pillar->sprite_frame = 0x6600u;
		pillar->sprite_palette = 0x8740u;
		pillar->sprite_offset_x = 0;
		pillar->sprite_offset_y = 0;
		pillar->flags = 0u;
		pillar->handler = stage_03_end_pillar_show;
		pillar->screen_x = 326;
		pillar->screen_y = 117;
	}
}

/* The pillar is drawn 32 in front until the map screen comes up, then removed. */
void stage_03_end_pillar_show(void)
{
	if (game->map_screen_active != 0u)
	{
		delete_current_object();
		return;
	}
	queue_sprite_at_depth((uint16_t)(current_object->screen_y + 32u));
}

/* Unused: a gate hung 224 above its floor (exit_gate_update), with an IN sign. */
void exit_gate_start(void)
{
	current_object->sprite_flags = VIDEO_SPRITE_UNZOOMED | 5u;
	current_object->sprite_frame = 0x6520u;
	current_object->sprite_palette = 0x86A0u;
	current_object->flags = 0u;
	current_object->sprite_offset_x = 0;
	current_object->sprite_offset_y = 0;
	current_object->z = 0;
	current_object->speed_z = 0;
	current_object->handler = exit_gate_update;
	game->exit_gate_landed = 0u;
	find_floor();
	current_object->z = current_object->floor_z;
	current_object->z_int -= 224;
	project_object();
	spawn_listed_sign(2370, 4320, 8u, current_object->floor_z_int - 80u);
}

/* Unused: removed on the map screen. Once all three players have finished with the goal still locked it
   falls to its floor: exit_gate_landed, SOUND_LANDING. */
void exit_gate_update(void)
{
	if (game->map_screen_active != 0u)
	{
		delete_current_object();
		return;
	}
	if (current_object->z != current_object->floor_z && stage_03_all_finished())
	{
		current_object->speed_z += 0x6000u;
		current_object->z += current_object->speed_z;
		if (current_object->floor_z_int <= current_object->z_int)
		{
			current_object->z = current_object->floor_z;
			game->exit_gate_landed = 0xFFu;
			play_sound(SOUND_LANDING);
		}
	}
	update_screen_position();
	queue_sprite();
}

/* ram_target.appear_state */
enum
{
	TARGET_APPEARING = -1,
	TARGET_UNSEEN = 0,
	TARGET_UP = 1
};

/* Unused: the roller's ram target, a box 48 x 16, 40 high, on its floor, with its animation and damage
   script; ram_target_update. */
void ram_target_start(void)
{
	current_object->sprite_flags = VIDEO_SPRITE_UNZOOMED | SPRITE_FLIP_X | 5u;
	current_object->sprite_frame = 0x6A58u;
	current_object->sprite_palette = 0x91A0u;
	current_object->flags = FLAG_BOX;
	current_object->handler = ram_target_update;
	current_object->sprite_offset_x = 6;
	current_object->sprite_offset_y = 22;
	current_object->hitbox_offset_x = -48;
	current_object->hitbox_offset_y = -32;
	current_object->hitbox_size_x = 48;
	current_object->hitbox_size_y = 16;
	current_object->hitbox_height = 40;
	current_object->kind = CONTACT_RAM_TARGET;
	current_object->direction = 768;
	current_object->ram_target.appear_state = TARGET_UNSEEN;
	current_object->ram_target.hit_count = 0;
	current_object->animation = ram_target_animation_data;
	current_object->animation_frame = 0u;
	current_object->animation_speed = 4;
	current_object->animation_timer = 0;
	current_object->ram_target.damage_script = ram_target_damage_script_data;
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
}

/* Unused: removed once it has left the screen; it starts to appear once screen_x reaches 80; then
   ram_target_draw. It never calls ram_target_check_hits. */
void ram_target_update(void)
{
	current_object->health = 127;
	if (check_left_screen_margin(64))
	{
		delete_current_object();
		return;
	}
	if (current_object->ram_target.appear_state == TARGET_UNSEEN && current_object->screen_x >= 80)
		current_object->ram_target.appear_state = TARGET_APPEARING;
	ram_target_draw();
}

/* Unused: ram_target_update never calls it. On a roller_ram_hit frame hit_count + 1 and the animation
   restarts; at each threshold of damage_script the next animation; at 4 hits ram_target_burst. Then
   ram_target_draw. */
void ram_target_check_hits(void)
{
	if (game->roller_ram_hit != 0u)
	{
		current_object->animation_frame = 0u;
		current_object->ram_target.hit_count++;
		const struct ram_target_damage_step *step = current_object->ram_target.damage_script;
		if (step->hits <= current_object->ram_target.hit_count)
		{
			current_object->animation = record_at(ram_target_damage_script_data, step->animation);
			current_object->ram_target.damage_script = step + 1;
			if (current_object->ram_target.hit_count >= 4)
				ram_target_burst();
		}
	}
	ram_target_draw();
}

/* Unused: once it starts to appear the animation plays once and it is up, solid. Drawn 16 in front of its
   floor, 32 behind before it appears. */
void ram_target_draw(void)
{
	if (current_object->ram_target.appear_state != TARGET_UNSEEN && (int8_t)current_object->animation_frame >= 0 && animate().at_last_step)
	{
		current_object->ram_target.appear_state = TARGET_UP;
		current_object->animation_frame = ANIMATION_STOPPED;
	}
	if (current_object->ram_target.appear_state > 0)
		add_to_zone_list();
	update_screen_position();
	uint16_t depth = current_object->screen_y - current_object->sprite_offset_y + 16u;
	if (current_object->ram_target.appear_state == TARGET_UNSEEN)
		depth -= 48;
	queue_sprite_at_depth(depth);
}

/* Unused: the target bursts into pieces (ram_target_debris), each with its record's sprite flags, offset,
   speeds and animation. */
void ram_target_burst(void)
{
	const uint16_t screen_x = current_object->screen_x;
	const uint16_t screen_y = current_object->screen_y;

	for (uint32_t i = 0; i < ram_target_debris_count; i++)
	{
		struct object *piece = allocate_object_outside_loop();
		if (piece == NULL)
			break;
		throw_debris_piece(piece, &ram_target_debris[i], screen_x, screen_y, ram_target_debris_animations_data);
	}
}

/* Unused: a multi-part sprite, one part list or the other by variant (the spawn's sprite_frame), on its
   floor; ram_target_part_update. */
void ram_target_part_start(void)
{
	current_object->ram_target.variant = current_object->sprite_frame;
	current_object->part_list = current_object->sprite_frame != 0u ? ram_target_part_list_3_data : ram_target_part_list_2_data;
	current_object->sprite_flags = VIDEO_SPRITE_PARTS_UNZOOMED | 6u;
	current_object->flags = 0u;
	current_object->sprite_offset_x = 2;
	current_object->sprite_offset_y = 1;
	current_object->ram_target.hit_count = 0;
	current_object->handler = ram_target_part_update;
	find_floor();
	current_object->z = current_object->floor_z;
	project_object();
}

/* The part drawn 40 up, or removed once it has left the screen. */
static void ram_target_part_show(void)
{
	if (check_left_screen_margin(136))
	{
		delete_current_object();
		return;
	}
	update_screen_position();
	queue_sprite_at_depth((uint16_t)(current_object->screen_y - 40u));
}

/* Unused: on roller_ram_hit frames with chaser_object no more than 96 past its y, hit_count + 1; at 4
   variant 0 becomes a broken sprite and the others are removed. */
void ram_target_part_update(void)
{
	if ((int16_t)(current_object->y_int + 96u) >= object_or_first(game->chaser_object)->y_int && game->roller_ram_hit != 0u)
	{
		current_object->ram_target.hit_count++;
		if (current_object->ram_target.hit_count >= 4)
		{
			if (current_object->ram_target.variant != 0u)
			{
				delete_current_object();
				return;
			}
			current_object->sprite_flags = VIDEO_SPRITE_UNZOOMED | SPRITE_FLIP_X | 9u;
			current_object->sprite_frame = 0x6A88u;
			current_object->sprite_palette = 0x11B0u;
			current_object->sprite_offset_x = 2;
			current_object->sprite_offset_y = -25;
		}
	}
	ram_target_part_show();
}

/* fire_vent.burst_state */
enum
{
	VENT_SHUT = 0,
	VENT_BLASTED = 1,
	VENT_BURST_OVER = 0xFF
};

/* Starts the list of fire vents, then fire_vent_spawner_update from now on. */
void fire_vent_spawner_start(void)
{
	game->fire_vent_cursor = fire_vent_list_data;
	current_object->handler = fire_vent_spawner_update;
	fire_vent_spawner_update();
}

/* When scroll_position reaches the next fire_vent_list record, a vent at its place with its blast_delay
   (box 144 x 72, 40 high, fire_vent_start); a negative delay ends the list and removes the spawner. */
void fire_vent_spawner_update(void)
{
	const struct fire_vent_spawn *record = game->fire_vent_cursor;

	if (game->scroll_position < record->position)
		return;
	if (record->blast_delay < 0)
	{
		delete_current_object();
		return;
	}
	struct object *vent = allocate_object();
	if (vent == NULL)
		return;
	vent->x_int = record->x;
	vent->x_fraction = 0u;
	vent->y_int = record->y;
	vent->y_fraction = 0u;
	vent->z_int = record->z;
	vent->z_fraction = 0u;
	vent->fire_vent.blast_delay = record->blast_delay;
	vent->sprite_flags = VIDEO_SPRITE_UNZOOMED | 6u;
	vent->sprite_frame = 0x6A48u;
	vent->sprite_palette = 0x9110u;
	vent->flags = FLAG_BOX;
	vent->handler = fire_vent_start;
	vent->fire_vent.burst_state = VENT_SHUT;
	vent->cycle_sprite_palette.palette_list = fire_vent_glow_palettes_data;
	vent->cycle_sprite_palette.palette_index = 0u;
	vent->cycle_sprite_palette.palette_delay = 8u;
	vent->cycle_sprite_palette.palette_timer = 0u;
	vent->sprite_offset_x = 0;
	vent->sprite_offset_y = 16;
	vent->kind = CONTACT_FIRE_SPAWNER;
	vent->hitbox_size_x = 144;
	vent->hitbox_size_y = 72;
	vent->hitbox_height = 40;
	vent->hitbox_offset_x = -72;
	vent->hitbox_offset_y = -8;
	game->fire_vent_cursor = record + 1;
}

/* project_object, then fire_vent_update from now on. */
void fire_vent_start(void)
{
	project_object();
	current_object->handler = fire_vent_update;
	fire_vent_update();
}

/* Removed once it has left the screen. The glow cycles, faster in the last 30 frames; blast_delay counts
   down while screen_y is 24 or more and the vent blasts when it runs out. Else fire_vent_draw. */
void fire_vent_update(void)
{
	if (check_left_screen_margin(64))
	{
		delete_current_object();
		return;
	}
	if ((int8_t)current_object->cycle_sprite_palette.palette_index >= 0)
	{
		if (current_object->fire_vent.blast_delay <= 30)
			current_object->cycle_sprite_palette.palette_delay = 2u;
		cycle_sprite_palette();
	}
	if (current_object->fire_vent.blast_delay == 0)
	{
		fire_vent_blast();
		return;
	}
	if (current_object->screen_y >= 24)
	{
		if (current_object->fire_vent.blast_delay == 1)
		{
			fire_vent_blast();
			return;
		}
		if (current_object->fire_vent.blast_delay > 1)
			current_object->fire_vent.blast_delay--;
		else
			current_object->fire_vent.blast_delay = -1;
	}
	fire_vent_draw();
}

/* The vent blasts: a dark grille, the glow stopped, the burst of fire (fire_vent_burst_animate) beside it,
   sound 10. Then fire_vent_draw. */
void fire_vent_blast(void)
{
	current_object->fire_vent.blast_delay = -1;
	current_object->fire_vent.burst_state = VENT_BLASTED;
	current_object->sprite_frame = 0x6A50u;
	current_object->sprite_palette = 0x9120u;
	current_object->cycle_sprite_palette.palette_index = 0xFFu;
	struct object *burst = allocate_object();
	if (burst != NULL)
	{
		burst->sprite_flags = VIDEO_SPRITE_UNZOOMED | 9u;
		burst->sprite_palette = 0x90B0u;
		burst->sprite_offset_x = 0;
		burst->sprite_offset_y = 0;
		burst->flags = 0u;
		burst->handler = fire_vent_burst_animate;
		burst->parent = current_object;
		burst->animation = fire_vent_blast_animation_data;
		burst->animation_frame = 0u;
		burst->animation_speed = 3;
		burst->animation_timer = 0;
		burst->projected_x = current_object->projected_x;
		burst->projected_x += 58;
		burst->fire_vent_burst.place_x = burst->projected_x;
		burst->projected_y = current_object->projected_y;
		burst->projected_y_int -= 49;
		burst->fire_vent_burst.place_y = burst->projected_y_int;
		burst->z = current_object->z;
		play_sound(SOUND_BLAST);
	}
	fire_vent_draw();
}

/* Draws the vent 72 up; touchable once it has blasted, and solid when the burst is over. */
void fire_vent_draw(void)
{
	update_screen_position();
	if (current_object->fire_vent.burst_state != VENT_SHUT)
	{
		if ((int8_t)current_object->fire_vent.burst_state < 0)
		{
			current_object->fire_vent.burst_state = VENT_BLASTED;
			current_object->kind = CONTACT_SOLID_STURDY;
		}
		add_to_touchable_list();
	}
	queue_sprite_at_depth((uint16_t)(current_object->screen_y - 72u));
}

/* The burst of fire: each new frame of fire_vent_blast_animation with its palette, drawn 104 in front. At
   its last step it tells its vent the burst is over and is removed. */
void fire_vent_burst_animate(void)
{
	const bool at_last_step = animate().at_last_step;

	if ((uint8_t)current_object->animation_timer == (uint8_t)current_object->animation_speed)
		current_object->sprite_palette = fire_vent_blast_palettes[current_object->animation_frame];
	if (!at_last_step)
	{
		update_screen_position();
		queue_sprite_at_depth((uint16_t)(current_object->screen_y + 104u));
		return;
	}
	current_object->parent->fire_vent.burst_state = VENT_BURST_OVER;
	delete_current_object();
}
