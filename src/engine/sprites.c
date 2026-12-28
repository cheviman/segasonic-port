/**
 *    Name:        engine/sprites.c
 *    Description: animation and the sprite list: animation steps (frames, flips, moves, offsets, multi-part sprites), part palette cycles, the depth buckets, build_sprite_list and the buffer swap at VBLANK
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    27-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"


/* The current object's animation. Taken by its address, as the part list: an object whose animation was
   never set (0) reads the start of the program's data, as the original does. */
static const struct frame_animation *current_animation(void)
{
	return current_object->animation;
}

/* The part list of the current object. The objects whose parts are written hold a list of their own (hold_part_list). */
static struct sprite_part_list *current_part_list(void)
{
	return part_list_of(current_object);
}

/* Every palette_delay frames (palette_timer) the next palette of palette_list (it starts with the
   last index; it wraps) goes into every part of the object's part_list. */
void cycle_part_palettes(void)
{
	const struct sprite_palette_cycle *cycle = NULL;
	struct sprite_part_list *list = NULL;
	const int8_t timer = current_object->cycle_sprite_palette.palette_timer;
	uint16_t palette = 0, count = 0;
	uint8_t index = 0;
	uint32_t i = 0;

	current_object->cycle_sprite_palette.palette_timer = timer - 1;
	if (timer > 1)
		return;
	current_object->cycle_sprite_palette.palette_timer = current_object->cycle_sprite_palette.palette_delay;
	cycle = current_object->cycle_sprite_palette.palette_list;
	index = current_object->cycle_sprite_palette.palette_index + 1;
	if ((int8_t)index > (int8_t)cycle->last_index)
		index = 0u;
	current_object->cycle_sprite_palette.palette_index = index;
	palette = cycle->palettes[index];
	list = current_part_list();
	count = list->count;
	for (i = 0; i < count; i++)
		list->parts[i].palette = palette;
}

/* Counts animation_timer down; when it runs out it is reloaded from animation_speed. */
static bool animation_timer_ran_out(void)
{
	const int8_t timer = current_object->animation_timer;

	current_object->animation_timer = timer - 1;
	if (timer > 1)
		return false;
	current_object->animation_timer = current_object->animation_speed;
	return true;
}

/* Moves animation_frame on (back with backwards) through an animation whose last step is last_frame,
   wrapping round. progress says whether it went round (wrapped) and whether the new step is the last one
   (at_last_step: 0 going back). Returns the new step. */
static uint8_t advance_animation_frame(int8_t last_frame, bool backwards, struct animation_progress *progress)
{
	const int8_t before = current_object->animation_frame, moved = backwards ? before - 1 : before + 1;
	const int8_t first = backwards ? last_frame : 0, last = backwards ? 0 : last_frame;
	const bool wrapped = backwards ? moved < 0 : moved > last_frame;

	*progress = (struct animation_progress){ .stepped = true, .wrapped = wrapped, .at_last_step = !wrapped && moved == last };
	current_object->animation_frame = wrapped ? first : moved;
	return current_object->animation_frame;
}

/* advance_animation_frame for the current object's animation, backwards while FLAG_BACKWARD is set. */
static uint8_t next_step(int16_t last_frame, struct animation_progress *progress)
{
	return advance_animation_frame(last_frame, (current_object->flags & FLAG_BACKWARD) != 0u, progress);
}

/* The animation timer (animation_timer, reloaded from animation_speed when it runs out), then
   animate_flagged_step. */
struct animation_progress animate_flagged_steps(void)
{
	if (!animation_timer_ran_out())
		return (struct animation_progress){0};
	return animate_flagged_step();
}

/* The next step of an animation whose steps are flips and a frame, always forwards: its flips go into
   sprite_flags and its frame into sprite_frame. */
struct animation_progress animate_flagged_step(void)
{
	const struct frame_animation *animation = current_animation();
	const struct flagged_step *step = NULL;
	struct animation_progress progress = {0};
	uint8_t frame = 0;

	frame = advance_animation_frame(animation->last_frame, false, &progress);
	step = &flagged_steps(animation)[frame];
	current_object->sprite_flags = (current_object->sprite_flags & ~SPRITE_FLIPS) | step->flags;
	current_object->sprite_frame = step->frame;
	return progress;
}

/* Counts animation_timer down; when it runs out it reloads it from animation_speed and moves to the next
   step (animate_step). */
struct animation_progress animate(void)
{
	if (!animation_timer_ran_out())
		return (struct animation_progress){0};
	return animate_step();
}

/* The next step (the one before with FLAG_BACKWARD), wrapping round, and sprite_frame = its frame. */
struct animation_progress animate_step(void)
{
	const struct frame_animation *animation = current_animation();
	struct animation_progress progress = {0};
	const uint8_t frame = next_step(animation->last_frame, &progress);

	current_object->sprite_frame = animation->frames[frame];
	return progress;
}

/* offset, negated when the object is flipped that way (sprite_flags). */
static int16_t flipped(int8_t offset, uint16_t flip)
{
	return (current_object->sprite_flags & flip) != 0u ? -offset : offset;
}

/* animate with steps of frame, dx, dy: on each new step sprite_frame takes the frame and projected_x and
   projected_y_int move by dx, dy (negated by the flips). True on reaching the last step. */
bool animate_and_move(void)
{
	const struct frame_animation *animation = NULL;
	const struct animation_step *step = NULL;
	struct animation_progress progress = {0};

	if (!animation_timer_ran_out())
		return false;
	animation = current_animation();
	step = &moving_steps(animation)[next_step(animation->last_frame, &progress)];
	current_object->sprite_frame = step->frame;
	current_object->projected_x += flipped(step->dx, SPRITE_FLIP_X);
	current_object->projected_y_int += flipped(step->dy, SPRITE_FLIP_Y);
	return progress.at_last_step;
}

/* The same steps of frame, dx, dy, but placing the object at anchor_x, anchor_y plus dx, dy
   (set_step_around_anchor). True on reaching the last step. */
bool animate_around_anchor(void)
{
	const struct frame_animation *animation = NULL;
	uint8_t frame = 0;
	struct animation_progress progress = {0};

	if (!animation_timer_ran_out())
		return false;
	animation = current_animation();
	frame = next_step(animation->last_frame, &progress);
	set_step_around_anchor(frame, moving_steps(animation));
	return progress.at_last_step;
}

/* Puts the current object on step frame of the steps at steps (a frame, dx, dy): sprite_frame = the
   step's frame, projected_x = anchor_x + dx, projected_y_int = anchor_y + dy, dx and dy negated by the
   flips. */
void set_step_around_anchor(uint32_t frame, const struct animation_step *steps)
{
	const struct animation_step *step = &steps[frame];

	current_object->sprite_frame = step->frame;
	current_object->projected_x = flipped(step->dx, SPRITE_FLIP_X) + current_object->anchor_x;
	current_object->projected_y_int = flipped(step->dy, SPRITE_FLIP_Y) + current_object->anchor_y;
}

/* Adds an animation step's dx, dy to screen_x and screen_y, negated by the x and y flips. */
static void add_step_screen_offset(const struct animation_step *step)
{
	current_object->screen_x += flipped(step->dx, SPRITE_FLIP_X);
	current_object->screen_y += flipped(step->dy, SPRITE_FLIP_Y);
}

/* animate with steps of frame, dx, dy whose dx, dy are added to screen_x and screen_y
   (add_step_screen_offset); between steps the current step's offset is added again
   (apply_step_screen_offset). True on reaching the last step. */
bool animate_with_screen_offset(void)
{
	const struct frame_animation *animation = NULL;
	const struct animation_step *step = NULL;
	struct animation_progress progress = {0};

	if (!animation_timer_ran_out())
	{
		apply_step_screen_offset();
		return false;
	}
	animation = current_animation();
	step = &moving_steps(animation)[next_step(animation->last_frame, &progress)];
	current_object->sprite_frame = step->frame;
	add_step_screen_offset(step);
	return progress.at_last_step;
}

/* Adds the current animation step's dx, dy to screen_x and screen_y again, without moving on
   (animate_with_screen_offset between steps). */
void apply_step_screen_offset(void)
{
	const struct frame_animation *animation = current_animation();

	add_step_screen_offset(&moving_steps(animation)[current_object->animation_frame]);
}

/* The animation timer of a sprite whose steps are part lists: when animation_timer runs out it reloads
   from animation_speed and animate_part_list_step moves on. */
void animate_part_list(void)
{
	if (animation_timer_ran_out())
		animate_part_list_step();
}

/* animate_step for multi-part sprites: animation_frame moves on (backwards with FLAG_BACKWARD,
   wrapping) and part_list = the next part list. */
void animate_part_list_step(void)
{
	const struct part_list_animation *animation = current_object->part_animation;
	struct animation_progress progress = {0};
	const uint8_t frame = next_step(animation->last_frame, &progress);

	current_object->part_list = animation->steps[frame].list;
}

/* animate for a multi-part sprite: on each new step (backwards with FLAG_BACKWARD, wrapping) the step's
   frame is written into every part of part_list. True on reaching the last step. */
bool animate_all_parts(void)
{
	const struct frame_animation *animation = NULL;
	struct sprite_part_list *list = NULL;
	uint16_t sprite_frame = 0, count = 0;
	struct animation_progress progress = {0};
	uint32_t i = 0;

	if (!animation_timer_ran_out())
		return false;
	animation = current_animation();
	sprite_frame = animation->frames[next_step(animation->last_frame, &progress)];
	list = current_part_list();
	count = list->count;
	for (i = 0; i < count; i++)
		list->parts[i].frame = sprite_frame;
	return progress.at_last_step;
}

/* The three set-ups: the hook, how many frames each wait takes, then init_sprite_hardware. */
static void set_up_sprites(handler_function vblank_hook, uint8_t frames_per_wait)
{
	game->vblank_hook = vblank_hook;
	game->frames_to_wait = frames_per_wait;
	game->frames_per_wait = frames_per_wait;
	init_sprite_hardware();
}

/* Unused: init_sprites with vblank_hook = cancel_sprite_buffer_swap: the VBLANK only clears
   sprite_list_ready, so the sprite buffers never swap. */
void init_sprites_without_swaps(void)
{
	set_up_sprites(cancel_sprite_buffer_swap, 0u);
}

/* Unused: init_sprites with vblank_hook = swap_sprite_buffers_now, a swap at every VBLANK whether the
   list is ready or not, and one frame a wait. */
void init_sprites_swapping_every_frame(void)
{
	set_up_sprites(swap_sprite_buffers_now, 1u);
}

/* Sets the sprites up: the lists swap at the VBLANK after each one is ready. */
void init_sprites(void)
{
	set_up_sprites(swap_sprite_buffers, 0u);
}

/* The end of init_sprites: the sprites flipped as setting_monitor_flip says, their settings from
   sprite_control_init, the lists' first two entries from sprite_list_header, sprite_back_buffer and
   sprite_list_start after them, end marks in the buffers, clear_sprite_buckets. */
void init_sprite_hardware(void)
{
	video_sprite_place list_start = {0};
	uint32_t i = 0;

	video_sprites_flip(game->setting_monitor_flip);
	video_sprites_set_up(sprite_control_init);
	list_start = video_program_sprites(sprite_list_header, video_sprite_lists(), 16u);
	game->sprite_jump_init = 0xA400u;
	game->sprite_buffer_flip = 0u;
	game->sprite_back_buffer = video_sprite_number(list_start);
	game->sprite_list_start = video_sprite_number(list_start);
	video_sprite_list_end(list_start, VIDEO_SPRITE_END);
	for (i = 1; i < 4u; i++)
		video_sprite_list_end(video_sprite_list(list_start, i), VIDEO_SPRITE_END);
	game->sprite_list_end_command = VIDEO_SPRITE_END;
	clear_sprite_buckets();
}

/* An object's sprite as a record gives it: its flags, then a frame and its palette or, for a sprite of several parts,
   its part list. */
void set_sprite_of_record(struct object *object, const struct record_sprite *sprite)
{
	const uint16_t flags = sprite->flags;
	const bool parts = (flags & VIDEO_SPRITE_KIND) == VIDEO_SPRITE_PARTS || (flags & VIDEO_SPRITE_KIND) == VIDEO_SPRITE_PARTS_UNZOOMED;

	object->sprite_flags = flags;
	if (parts)
		object->part_list = sprite->part_list;
	object->sprite_frame = parts ? 0u : sprite->frame;
	object->sprite_palette = parts ? 0u : sprite->palette;
}

/* Empties the 256 depth buckets. */
void clear_sprite_buckets(void)
{
	uint32_t bucket = 0;

	for (bucket = 0u; bucket < 256u; bucket++)
		game->sprite_buckets[bucket] = NULL;
}

/* The depth of screen line y: y + 16, clamped to 0-254. */
static uint16_t depth_of_line(uint16_t y)
{
	int16_t depth = y + 16;

	if (depth < 0)
		return 0u;
	return depth < 254 ? depth : 254;
}

/* The depth of the floor height floor_z under the current object. */
static uint16_t depth_of_floor(int32_t floor_z)
{
	return depth_of_line(point_to_screen(floor_z, current_object->projected_y));
}

/* Queues the current object for drawing at the depth of its screen_y (queue_sprite_at_depth). */
void queue_sprite(void)
{
	queue_sprite_at_depth(current_object->screen_y);
}

/* Pushes the current object (through draw_next) onto depth bucket 255 - clamp(depth + 16, 0, 254):
   the lower on screen, the later it is drawn. Returns the clamped depth. */
uint16_t queue_sprite_at_depth(uint32_t depth)
{
	const uint16_t clamped = depth_of_line(depth);

	queue_sprite_in_bucket(255u - clamped);
	return clamped;
}

/* Pushes the current object onto bucket sprite_layer (0-255): the HUD and overlays. */
void queue_sprite_in_layer(void)
{
	queue_sprite_in_bucket(current_object->sprite_layer);
}

/* Queues the current object in bucket 0, drawn last, over everything. */
void queue_sprite_on_top(void)
{
	queue_sprite_in_bucket(0u);
}

/* Pushes the current object onto depth bucket bucket (255 is drawn first, under everything; 0 last). */
void queue_sprite_in_bucket(uint32_t bucket)
{
	current_object->draw_next = game->sprite_buckets[bucket & 0xFFu];
	game->sprite_buckets[bucket & 0xFFu] = current_object;
}

/* Queues the current object at the depth of the floor under it, for objects in the air; hands back the
   clamped depth. */
uint16_t queue_sprite_at_floor(void)
{
	uint16_t depth = depth_of_floor(current_object->floor_z);

	queue_sprite_in_bucket(255u - depth);
	return depth;
}

/* queue_sprite_at_floor with previous_floor_z. */
uint16_t queue_sprite_at_previous_floor(void)
{
	uint16_t depth = depth_of_floor(current_object->previous_floor_z);

	queue_sprite_in_bucket(255u - depth);
	return depth;
}

/* Queues the current object at the depth of screen_y - sprite_offset_y, its base before the sprite
   offset. */
uint16_t queue_sprite_at_base(void)
{
	uint16_t depth = depth_of_line(current_object->screen_y - current_object->sprite_offset_y);

	queue_sprite_in_bucket(255u - depth);
	return depth;
}

/* The bucket queue_sprite_at_depth would use for depth: 255 - clamp(depth + 16, 0, 254). Nothing is
   queued. */
uint16_t depth_to_bucket(int16_t depth)
{
	return 255u - depth_of_line(depth);
}

/* Unused: queue_sprite_at_depth with bucket_offset added to the bucket (modulo 256): that many buckets
   further back. */
void queue_sprite_at_depth_offset(int16_t depth, uint8_t bucket_offset)
{
	queue_sprite_in_bucket(255u - depth_of_line(depth) + bucket_offset);
}

/* Unused: the depth and the bucket queue_sprite_at_previous_floor would use. Nothing is queued. */
void get_previous_floor_bucket(uint32_t *floor_depth, uint32_t *bucket)
{
	const uint16_t depth = depth_of_floor(current_object->previous_floor_z);

	*bucket = 255u - depth;
	*floor_depth = depth;
}

/* The VBLANK hook init_sprites sets: once sprite_list_ready (which it clears), the finished list is
   shown and the other buffer is filled next. */
void swap_sprite_buffers(void)
{
	if (game->sprite_list_ready == 0u)
		return;
	game->sprite_list_ready = 0u;
	game->sprite_buffer_flip += 2u;
	swap_sprite_buffers_now();
}

/* sprite_buffer_flip + 2, then the list drawn in and the one shown (video_sprite_list_show)
   from that step's sprite_buffer_swaps. As the hook of
   init_sprites_swapping_every_frame it goes through all four records, else through every other one. */
void swap_sprite_buffers_now(void)
{
	const struct sprite_buffer_swap *swap = NULL;

	game->sprite_buffer_flip += 2u;
	swap = &sprite_buffer_swaps[(game->sprite_buffer_flip >> 1) & 3u];
	game->sprite_back_buffer = video_sprite_number(video_sprite_named(swap->back_buffer_offset));
	video_sprite_list_show(swap->list_jump);
}

/* Unused: sprite_list_ready = 0, so swap_sprite_buffers skips the next swap. init_sprites_without_swaps
   makes it the vblank_hook, and then the buffers never swap. */
void cancel_sprite_buffer_swap(void)
{
	game->sprite_list_ready = 0u;
}

/* value number of the frames' records, counted from the first one's width; past the last record the program has
   nothing but ones */
static uint16_t frame_value(uint32_t number)
{
	return number / 4u < SPRITE_FRAME_COUNT ? (&sprite_frame_records[0].width)[number] : 0xFFFFu;
}

/* value number of them, or past an odd tile the one in the middle of it and the next */
static uint16_t value_across(uint32_t number, uint16_t tile)
{
	return (tile & 1u) != 0u ? frame_value(number) >> 8 | frame_value(number + 1u) << 8 : frame_value(number);
}

/* What the original reads as a frame's record where none starts. In the middle of one, the high half of a value
   and the low half of the next: the icon map_stage_icon has in a stage without one. Past the last, all ones: the
   rods of stage 4's flame machine when it breaks with its back wall all the way out, which has no picture of
   them. The two records asked for last are kept. */
const struct sprite_frame_record *sprite_frame_record_across(uint16_t tile)
{
	static struct sprite_frame_record across[2];
	static uint32_t last;
	struct sprite_frame_record *record = &across[last ^= 1u];
	const uint32_t number = tile / 2u;

	record->width = value_across(number, tile);
	record->height = value_across(number + 1u, tile);
	record->bank_bits = value_across(number + 2u, tile);
	record->address = value_across(number + 3u, tile);
	return record;
}

/* Unused: sprite_scale (a sized frame's graphics address) = the frame record's address plus row times
   its width >> 2 (the width halved first unless the frame has 8 bits a pixel): the frame from row
   row down. */
void load_sized_frame_address_at_row(uint16_t row)
{
	const struct sprite_frame_record *record = sprite_frame_record_by_tile(current_object->sprite_frame);
	const uint16_t row_bytes = (current_object->sprite_flags & SPRITE_8_BITS) != 0u ? record->width : record->width >> 1;

	current_object->sprite_scale = (row_bytes >> 2) * row + record->address;
}

/* Unused: sprite_scale = the address of the frame's record, which sized frames take as their
   graphics address. */
void load_sized_frame_address(void)
{
	current_object->sprite_scale = sprite_frame_record_by_tile(current_object->sprite_frame)->address;
}

/* Unused: sprite_width and sprite_height = the width and height of the frame's record (sprite_frame bytes
   into sprite_frame_records), the size sized frames are drawn at. */
void load_frame_size(void)
{
	const struct sprite_frame_record *record = sprite_frame_record_by_tile(current_object->sprite_frame);

	current_object->sprite_width = record->width;
	current_object->sprite_height = (uint8_t)record->height;
}

/* A size in pixels at scale (0x100: its own), rounded. */
static uint16_t zoomed(uint16_t size, uint32_t scale)
{
	return (size * scale + 0x80u) >> 8;
}

/* The height word of a sprite showing the frame of record drawn this high: the record's high byte, the
   pixels' address bits, over it. */
static uint16_t height_word(const struct sprite_frame_record *record, uint16_t drawn)
{
	return (record->height & 0xFF00u) | drawn;
}

/* The entry of a sprite of the current object showing the frame of record. */
static void add_object_sprite(video_sprite_place *entry, const struct sprite_frame_record *record, uint16_t flags, uint16_t height, uint16_t width, uint16_t pixels)
{
	struct video_sprite sprite = {0};

	sprite.flags = flags;
	sprite.source_width = record->width;
	sprite.source_height = (uint8_t)record->height;
	sprite.height = height;
	sprite.width = width;
	sprite.bank = record->bank_bits;
	sprite.y = current_object->screen_y;
	sprite.x = current_object->screen_x;
	sprite.pixels = pixels;
	sprite.palette = current_object->sprite_palette;
	video_sprite_add(entry, &sprite);
}

/* One entry for each part of the current object's part list, at scale, around its screen point. Its height as build_sprite_list's. False, with nothing drawn, for a list of over 16 parts. */
static bool add_part_sprites(video_sprite_place *entry, uint32_t scale)
{
	const struct sprite_part_list *list = current_part_list();
	const struct sprite_part *part = list->parts;
	struct video_sprite sprite = {0};
	const uint16_t sprite_flags = current_object->sprite_flags;
	const int16_t screen_x = current_object->screen_x, screen_y = current_object->screen_y;
	const int32_t scale_x = (sprite_flags & SPRITE_FLIP_X) != 0u ? -(int32_t)scale : (int32_t)scale;
	const int32_t scale_y = (sprite_flags & SPRITE_FLIP_Y) != 0u ? -(int32_t)scale : (int32_t)scale;
	uint32_t parts_left = list->count;

	if (parts_left > 16u)
		return false;
	stale_depth = DEPTH_IN_FRONT;
	do
	{
		const struct sprite_frame_record *record = sprite_frame_record_by_tile(part->frame);

		sprite.flags = part->flags ^ (sprite_flags & VIDEO_SPRITE_PART_FLAGS);
		sprite.source_width = record->width;
		sprite.source_height = (uint8_t)record->height;
		sprite.height = height_word(record, zoomed((uint8_t)record->height, scale));
		sprite.width = zoomed(record->width, scale);
		sprite.bank = record->bank_bits;
		sprite.y = ((part->dy * scale_y) >> 8) + screen_y;
		sprite.x = ((part->dx * scale_x) >> 8) + screen_x;
		sprite.pixels = record->address;
		sprite.palette = part->palette;
		video_sprite_add(entry, &sprite);
		part++;
	} while (--parts_left != 0u);
	return true;
}

/* A clip entry from the current object's own members. */
static void add_object_clip(video_sprite_place *entry)
{
	struct video_sprite_clip clip = {0};

	clip.control_top = current_object->sprite_flags;
	clip.bottom = current_object->sprite_frame;
	clip.left = current_object->sprite_palette;
	clip.right = current_object->sprite_scale;
	clip.outside_top = current_object->sprite_layer;
	clip.outside_bottom = current_object->screen_y;
	clip.outside_left = current_object->screen_x;
	clip.outside_right = current_object->hitbox_size_x;
	video_sprite_add_clip(entry, &clip);
}

/* The current object's entries, by the sprite kind of its sprite_flags: a scaled or unscaled frame, a
   clip, a jump, a sized frame, or one per part. Its height as build_sprite_list's. False for a part
   list too long to draw. */
static bool add_current_object(video_sprite_place *entry)
{
	const struct sprite_frame_record *record = NULL;
	const uint16_t sprite_flags = current_object->sprite_flags;
	uint32_t scale = 0x100u;

	switch (sprite_flags & VIDEO_SPRITE_KIND)
	{
	case VIDEO_SPRITE_DRAWN:
		record = sprite_frame_record_by_tile(current_object->sprite_frame);
		scale = (uint16_t)current_object->sprite_scale;
		add_object_sprite(entry, record, sprite_flags, height_word(record, zoomed((uint8_t)record->height, scale)), zoomed(record->width, scale), record->address);
		break;
	case VIDEO_SPRITE_UNZOOMED:
		record = sprite_frame_record_by_tile(current_object->sprite_frame);
		add_object_sprite(entry, record, sprite_flags & VIDEO_SPRITE_PLAIN_FLAGS, height_word(record, (uint8_t)record->height), record->width, record->address);
		break;
	case VIDEO_SPRITE_CLIP:
	case VIDEO_SPRITE_CLIP_INSIDE:
		add_object_clip(entry);
		break;
	case VIDEO_SPRITE_ORIGIN:
		video_sprite_add_origin(entry, current_object->screen_x, current_object->screen_y);
		break;
	case VIDEO_SPRITE_SIZED:
		record = sprite_frame_record_by_tile(current_object->sprite_frame);
		add_object_sprite(entry, record, sprite_flags & VIDEO_SPRITE_PLAIN_FLAGS, height_word(record, current_object->sprite_height), current_object->sprite_width, current_object->sprite_scale);
		break;
	case VIDEO_SPRITE_PARTS:
		scale = (uint16_t)current_object->sprite_scale;
		/* fall through: zoomed */
	case VIDEO_SPRITE_PARTS_UNZOOMED:
		return add_part_sprites(entry, scale);
	}
	return true;
}

/* Writes the sprite list from sprite_list_start, emptying the depth buckets from 255 (drawn first) to
   0: each object's entries (add_current_object; over 16 parts: impossible_state_trap). Returns the place
   after the last entry. */
video_sprite_place build_sprite_list(void)
{
	video_sprite_place sprite_entry = video_sprite_place_of(game->sprite_list_start);
	uint32_t bucket = 256u;

	while (bucket-- != 0u)
	{
		for (current_object = game->sprite_buckets[bucket]; current_object != NULL; current_object = current_object->draw_next)
		{
			if (!add_current_object(&sprite_entry))
			{
				impossible_state_trap();
				return sprite_entry;
			}
		}
		game->sprite_buckets[bucket] = NULL;
	}
	return sprite_entry;
}
