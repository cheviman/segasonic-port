/**
 *    Name:        engine/geometry.c
 *    Description: between the map and the screen: projecting objects, the floor under a point, unprojecting a screen point; square roots, angles and BCD
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

#define OWN_VIEW_SCROLL 42480u   /* the scroll position from which each player has its own view */
#define NO_FLOOR_HEIGHT 2047     /* floor_z_int from this up is no floor */

/* Where the current object's x, y lies around the box of other (bits: before it, low, or past
   it, high), 0 inside. */
uint16_t side_of_box(const struct object *other)
{
	const int16_t left = other->x_int + other->hitbox_offset_x;
	const int16_t top = other->y_int + other->hitbox_offset_y;
	uint16_t sides = 0;

	if (left >= current_object->x_int)
		sides |= BOX_SIDE_LOW_X;
	else if ((int16_t)(left + other->hitbox_size_x) <= current_object->x_int)
		sides |= BOX_SIDE_HIGH_X;
	if (top >= current_object->y_int)
		sides |= BOX_SIDE_LOW_Y;
	else if ((int16_t)(top + other->hitbox_size_y) <= current_object->y_int)
		sides |= BOX_SIDE_HIGH_Y;
	return sides;
}

/* The current object's speed_x and speed_y: speed (whole pixels) along its direction. Hands back the
   cosine product, -speed_y. */
static int32_t set_speed_along_direction(uint16_t speed)
{
	const int16_t direction = current_object->direction;
	int32_t cos_speed = 0;

	current_object->speed_x = (sine_table[direction] * speed) >> 6;
	cos_speed = (cosine_table[direction] * speed) >> 6;
	current_object->speed_y = -cos_speed;
	return cos_speed;
}

/* speed_x = sine_table[direction] * speed_int >> 6 and speed_y = -(cosine_table[direction] * speed_int
   >> 6): speed (its whole part) along direction. Hands back the cosine product. */
int32_t set_speed_from_direction(void)
{
	return set_speed_along_direction(current_object->speed_int);
}

/* The offset length away along angle: dx = sine_table[angle] * length >> 6, dy = -(cosine_table[angle] *
   length >> 6). */
void polar_to_xy(int16_t angle, uint16_t length, int32_t *dx, int32_t *dy)
{
	*dx = (sine_table[angle] * length) >> 6;
	*dy = -((cosine_table[angle] * length) >> 6);
}

/* set_speed_from_direction with current_player's ground_speed_int as the speed. */
uint16_t set_speed_from_player_speed(void)
{
	return set_speed_along_direction(current_player->ground_speed_int);
}

/* The isometric projection of the map point x, y (16.16): x + y across (whole pixels), y - x down
   (16.16), both times cos 45 degrees. */
static int32_t isometric_x(uint32_t x, uint32_t y)
{
	return (int32_t)(((int32_t)(x + y) >> 8) * COS_45) >> 16;
}

/* How far down the isometric projection of the map point x, y is. */
static uint32_t isometric_y(uint32_t x, uint32_t y)
{
	return ((int32_t)(y - x) >> 9) * COS_45;
}

/* The pixel row of the projected y at height z (both 16.16), before the view. */
static int32_t row_at_height(uint32_t projected_y, uint32_t z)
{
	return (int32_t)(projected_y + z) >> 16;
}

/* A count of whole pixels as 16.16. */
static uint32_t fixed_of(uint16_t pixels)
{
	return (uint32_t)pixels << 16;
}

/* projected_x and projected_y from the current object's x, y. */
static void project_current_object(void)
{
	const int32_t projected_x = isometric_x(current_object->x, current_object->y);
	const uint32_t projected_y = isometric_y(current_object->x, current_object->y);

	current_object->projected_x = projected_x;
	current_object->projected_y = projected_y;
}

/* The current object's isometric screen point: projected_x and projected_y from its x, y, then
   update_screen_position. */
void project_object(void)
{
	project_current_object();
	update_screen_position();
}

/* screen_x = projected_x - view_x + sprite_offset_x and screen_y = (projected_y + z) >> 16 - view_y +
   sprite_offset_y. */
void update_screen_position(void)
{
	current_object->screen_x = current_object->projected_x - game->view_x + current_object->sprite_offset_x;
	current_object->screen_y = row_at_height(current_object->projected_y, current_object->z) - game->view_y + current_object->sprite_offset_y;
}

/* A screen coordinate into the lower 16 bits of a point's coordinate; the upper ones stay. */
static void set_screen_half(uint32_t *coordinate, uint16_t screen)
{
	*coordinate = (*coordinate & 0xFFFF0000u) | screen;
}

/* The screen position of the map point x, y (16.16) at height z: projected as in project_object, less the
   view. The screen x and y replace the lower 16 bits of x and y. */
void project_point(uint32_t z, uint32_t *x, uint32_t *y)
{
	const int32_t projected_x = isometric_x(*x, *y);
	const uint32_t projected_y = isometric_y(*x, *y);

	set_screen_half(x, projected_x - game->view_x);
	set_screen_half(y, row_at_height(projected_y, z) - game->view_y);
}

/* The screen y, at height z, of a point already projected. */
uint16_t point_to_screen(uint32_t z, uint32_t projected_y)
{
	return row_at_height(projected_y, z) - game->view_y;
}

/* project_object for the player's own view: from OWN_VIEW_SCROLL on, screen_y takes current_player's
   own_view_y in place of view_y. */
void project_object_in_own_view(void)
{
	uint16_t view_y = 0;

	project_current_object();
	current_object->screen_x = current_object->projected_x - game->view_x + current_object->sprite_offset_x;
	view_y = game->scroll_position < OWN_VIEW_SCROLL ? game->view_y : current_player->own_view_y;
	current_object->screen_y = row_at_height(current_object->projected_y, current_object->z) - view_y + current_object->sprite_offset_y;
}

/* Whether one of the four points of outline lies in the 576 by 480 area from left, top. */
static bool outline_has_point_in_area(const struct floor_outline *outline, int16_t left, int16_t top)
{
	const struct floor_outline_corner *corners = (const struct floor_outline_corner *)outline;
	uint32_t i = 0;

	for (i = 0; i < 4u; i++)
		if ((uint16_t)(corners[i].x - left) < 576u && (uint16_t)(corners[i].y - top) < 480u)
			return true;
	return false;
}

/* Byte 'at' of a stage's floor blocks as they are stored, the low byte of each value first; below 0, of the
   count before them. */
static uint32_t stored_floor_byte(const void *blocks, int32_t at)
{
	const struct floor_block *block = NULL;
	uint32_t place = 0;

	if (at < 0)
		return (uint8_t)(*(const uint16_t *)blocks >> (8 * (at + 2)));
	block = (const struct floor_block *)(const void *)((const uint8_t *)blocks + 2) + at / (int32_t)sizeof *block;
	place = (uint32_t)at % sizeof *block;
	switch (place / 4u)
	{
	case 0:
		return (uint8_t)((uint32_t)block->x_min >> (8u * place));
	case 1:
		return (uint8_t)((uint32_t)block->x_max >> (8u * (place - 4u)));
	case 2:
		return (uint8_t)((uint32_t)block->y_min >> (8u * (place - 8u)));
	case 3:
		return (uint8_t)((uint32_t)block->y_max >> (8u * (place - 12u)));
	default:
		break;
	}
	if (place < 18u)
		return (uint8_t)((uint16_t)block->height >> (8u * (place - 16u)));
	return (&block->type_index)[place - 18u];
}

/* The value of 'bytes' stored bytes from 'at' on, the low one first. */
static uint32_t stored_floor_value(const void *blocks, int32_t at, int32_t bytes)
{
	uint32_t value = 0;

	while (--bytes >= 0)
		value = value << 8 | stored_floor_byte(blocks, at + bytes);
	return value;
}

/* What the original reads as a floor block where none starts: with floor_block -1 (no floor), a byte
   before the first one; and at the link of the stages next_stage_slot_request joins. The two blocks
   asked for last are kept. */
const struct floor_block *floor_block_across(const void *blocks, int32_t offset)
{
	static struct floor_block across[2];
	static uint32_t last;
	struct floor_block *block = &across[last ^= 1u];

	block->x_min = stored_floor_value(blocks, offset, 4);
	block->x_max = stored_floor_value(blocks, offset + 4, 4);
	block->y_min = stored_floor_value(blocks, offset + 8, 4);
	block->y_max = stored_floor_value(blocks, offset + 12, 4);
	block->height = stored_floor_value(blocks, offset + 16, 2);
	block->type_index = stored_floor_byte(blocks, offset + 18);
	block->slope = stored_floor_byte(blocks, offset + 19);
	block->fall_priorities = stored_floor_byte(blocks, offset + 20);
	block->travel_direction = stored_floor_byte(blocks, offset + 21);
	return block;
}

/* Lists in nearby_floor_blocks (count in nearby_floor_block_count) the floor blocks with one of the four
   points of their floor_block_bounds in the area view_x - 128 .. + 448, view_y - 128 .. + 352 (the
   bounds' extremes are tested first). Nothing while nearby_floor_blocks_locked. */
void find_nearby_floor_blocks(void)
{
	const struct floor_outline_list *bounds_list = NULL;
	const struct floor_outline *outlines = NULL;
	const int16_t left = game->view_x - 128;
	const int16_t right = game->view_x + 448;
	const int16_t top = game->view_y - 128;
	const int16_t bottom = game->view_y + 352;
	uint16_t nearby_count = 0;
	uint32_t i = 0;

	if (game->nearby_floor_blocks_locked != 0u)
		return;
	bounds_list = game->floor_block_bounds;
	outlines = (const struct floor_outline *)(bounds_list + 1);
	for (i = 0; i < bounds_list->count; i++)
	{
		const struct floor_outline *outline = &outlines[i];

		if (outline->left_x > right || left > outline->right_x || outline->top_y > bottom || top > outline->bottom_y)
			continue;
		if (outline_has_point_in_area(outline, left, top))
			game->nearby_floor_blocks[nearby_count++] = i * sizeof(struct floor_block);
	}
	game->nearby_floor_block_count = nearby_count;
}

/* Whether the map point x, y is inside the box of a floor block. */
static bool floor_block_holds(const struct floor_block *block, uint32_t x, uint32_t y)
{
	return block->x_min <= (int32_t)x && (int32_t)x <= block->x_max && block->y_min <= (int32_t)y && (int32_t)y <= block->y_max;
}

/* How far into a sloped block the point x, y is along the slope: from y_min, or from x_min when the
   slope rises along x. */
static uint32_t distance_up_slope(const struct floor_slope *slope, const struct floor_block *block, uint32_t x, uint32_t y)
{
	return (slope->flags & SLOPE_ALONG_X) == 0u ? y - block->y_min : x - block->x_min;
}

/* Keeps the current object's floor in previous_floor_block and previous_floor_z while it is a real one. */
static void keep_previous_floor(void)
{
	if (current_object->floor_block >= 0 && current_object->floor_z_int < NO_FLOOR_HEIGHT)
	{
		current_object->previous_floor_block = current_object->floor_block;
		current_object->previous_floor_z = current_object->floor_z;
	}
}

/* floor_type and floor_attribute from the block's type. */
static void set_floor_type(const struct floor_block *block)
{
	current_object->floor_type = floor_types[block->type_index].floor_type;
	current_object->floor_attribute = floor_types[block->type_index].floor_attribute;
}

/* floor_z = the height of block (whole pixels), floor_slope = its slope; on a slope floor_z adds (y -
   y_min, or x - x_min when the slope rises along x) >> 12, rounded, times the slope's factor >> 4, and
   x and cursor get the factor and the place in the slope's record. */
static void set_floor_z(const struct floor_block *block, uint32_t *x)
{
	const struct floor_slope *slope = NULL;
	uint32_t distance = 0, rise = 0;

	current_object->floor_z_int = block->height;
	current_object->floor_z_fraction = 0u;
	current_object->floor_slope = block->slope;
	if (block->slope == 0u)
		return;
	slope = &floor_slopes[block->slope];
	distance = distance_up_slope(slope, block, current_object->x, current_object->y);
	rise = ((int32_t)distance >> 12) + ((distance >> 11) & 1u);
	rise = (int32_t)(rise * (uint32_t)slope->factor) >> 4;
	current_object->floor_z += rise;
	*x = slope->factor;
}

/* find_floor on a platform: its floor block and its z, on a sloped block the block's height and the
   slope's rise. */
static void set_floor_from_platform(uint32_t *x)
{
	const struct object *platform = NULL;
	const struct floor_block *block = NULL;
	const struct floor_slope *slope = NULL;
	uint32_t distance = 0, height = 0;

	keep_previous_floor();
	platform = current_object->platform;
	current_object->floor_block = platform->floor_block;
	current_object->floor_z = platform->z;
	block = floor_block_at_offset(current_object->floor_block);
	*x = block->type_index;
	set_floor_type(block);
	current_object->floor_slope = block->slope;
	if (block->slope == 0u)
		return;
	slope = &floor_slopes[block->slope];
	distance = distance_up_slope(slope, block, current_object->x, current_object->y);
	height = fixed_of(block->height);
	*x = height;
	current_object->floor_z = (uint32_t)((int32_t)distance >> 16) * slope->factor + height;
}

/* find_floor off a platform: the first nearby_floor_blocks block holding the object's x, y. */
static void set_floor_from_blocks(uint32_t *x, uint32_t *depth)
{
	uint32_t i = 0;
	if (game->nearby_floor_block_count != 0u)
	{
		*x = current_object->x;
		*depth = current_object->y;
		for (i = 0; i < game->nearby_floor_block_count; i++)
		{
			const uint16_t block_offset = game->nearby_floor_blocks[i];
			const struct floor_block *block = floor_block_at_offset(block_offset);
			if (floor_block_holds(block, current_object->x, current_object->y))
			{
				keep_previous_floor();
				current_object->floor_block = block_offset;
				set_floor_type(block);
				*x = block->type_index;
				set_floor_z(block, x);
				return;
			}
		}
	}
	keep_previous_floor();
	current_object->floor_block = -1;
	set_floor_z(no_floor_block_data, x);
}

/* The floor under the current object, from the nearby_floor_blocks block holding its x, y: floor_block,
   floor_type, floor_attribute, then set_floor_z (none: floor_block -1 and no_floor_block's); on a platform
   its block and z. The old real floor goes to previous_floor_block and previous_floor_z.
   The rest is what some callers go on with, each NULL when not wanted and left as it was where the search
   does not reach it:
   x: the block's type, or its slope's factor; the object's x when no block holds it; the block's height on
      a platform over a slope. The climb at a spawn scales by its upper half.
   depth: the object's y, when blocks were searched. The player's states take it as their depth. */
void find_floor_handing_back(uint32_t *x, uint32_t *depth)
{
	uint32_t unwanted_x = 0, unwanted_depth = 0;

	if (x == NULL)
		x = &unwanted_x;
	if (depth == NULL)
		depth = &unwanted_depth;
	if ((current_object->flags & FLAG_ON_PLATFORM) != 0u)
		set_floor_from_platform(x);
	else
		set_floor_from_blocks(x, depth);
}

/* find_floor_handing_back, for the calls that want none of what it hands back. */
void find_floor(void)
{
	find_floor_handing_back(NULL, NULL);
}

/* Unused: find_floor's floor z for any point: hands back the nearby_floor_blocks block whose box holds
   x, y (no_floor_block when none), floor_z = its height << 16 plus, on a slope, (y - y_min, or x - x_min)
   >> 16 times the floor_slopes factor. With no block nearby floor_z is left alone. */
const struct floor_block *get_floor_z_at_point(uint32_t x, uint32_t y, uint32_t *floor_z)
{
	const struct floor_block *block = find_floor_block_at_point(x, y);

	if (game->nearby_floor_block_count != 0u)
	{
		*floor_z = fixed_of(block->height);
		if (block->slope != 0u)
		{
			const struct floor_slope *slope = &floor_slopes[block->slope];

			*floor_z += (distance_up_slope(slope, block, x, y) >> 16) * slope->factor;
		}
	}
	return block;
}

/* Unused: hands back the floor block of nearby_floor_blocks whose box holds the point x, y, or
   no_floor_block when none does (the first block when no block is nearby). */
const struct floor_block *find_floor_block_at_point(uint32_t x, uint32_t y)
{
	uint32_t i = 0;

	if (game->nearby_floor_block_count == 0u)
		return floor_block_at_offset(0);
	for (i = 0; i < game->nearby_floor_block_count; i++)
	{
		const struct floor_block *block = floor_block_at_offset(game->nearby_floor_blocks[i]);

		if (floor_block_holds(block, x, y))
			return block;
	}
	return no_floor_block_data;
}

/* The map x, y under the screen point x, y at height z: adds view_x and view_y, takes z off y, doubles it
   and unprojects (unproject_point), into x and y. */
void screen_point_to_ground(uint32_t z, uint32_t *x, uint32_t *y)
{
	*x = fixed_of(*x + game->view_x);
	*y = (fixed_of(*y + game->view_y) - z) * 2u;
	unproject_point(x, y);
}

/* The inverse of project_object: from a projected x and twice the projected y (16.16), the map x and y,
   (x - y) and (y + x) times cos 45 degrees. */
void unproject_point(uint32_t *x, uint32_t *y)
{
	uint32_t projected_x = *x;
	uint32_t projected_y = *y;

	*x = ((int32_t)(projected_x - projected_y) >> 8) * COS_45;
	*y = ((int32_t)(projected_y + projected_x) >> 8) * COS_45;
}

/* The integer square root of square, found a bit at a time from the top. */
uint16_t square_root(uint32_t square)
{
	uint32_t remainder = 0, root = 0;
	uint32_t i = 0;

	for (i = 0; i < 16u; i++, square <<= 2)
	{
		uint32_t trial = 0;

		remainder = (remainder << 2) | (square >> 30);
		trial = (root << 2) | 1u;
		root <<= 1;
		if (remainder >= trial)
		{
			remainder -= trial;
			root |= 1u;
		}
	}
	return root;
}

/* The angle (0-0x3FF) of the vector dx, dy: the smaller of |dx| and |dy| over the larger (times 256)
   picks a byte of angle_ratios, added to the base angle angle_octants gives for the signs and the larger
   axis (taken from ~entry when the entry is negative). */
uint16_t angle_of_vector(int16_t dy, int16_t dx)
{
	const uint16_t abs_dx = dx < 0 ? -dx : dx;
	const uint16_t abs_dy = dy < 0 ? -dy : dy;
	uint16_t angle = 0;
	uint32_t octant = 0, ratio = 0;
	int16_t base = 0;

	if (dx < 0)
		octant += 1u;
	if (dy < 0)
		octant += 2u;
	if (abs_dy < abs_dx)
		ratio = ((uint32_t)abs_dy << 8) / abs_dx;
	else
	{
		octant += 4u;
		if (abs_dy != 0u)
			ratio = ((uint32_t)abs_dx << 8) / abs_dy;
	}
	angle = angle_ratio_table[ratio];
	base = angle_octants[octant];
	/* a negative entry: the angle goes back from ~entry */
	if (base < 0)
		return (uint16_t)(~base - angle) & 0x3FFu;
	return (uint16_t)(base + angle) & 0x3FFu;
}

/* Unused: hands back the number the 8 BCD digits of bcd stand for, from the top digit down. */
uint32_t convert_from_bcd(uint32_t bcd)
{
	uint32_t number = 0;
	int shift = 0;

	for (shift = 28; shift >= 0; shift -= 4)
		number = number * 10u + ((bcd >> shift) & 0xFu);
	return number;
}

/* number in BCD, the lowest 8 digits of it. */
uint32_t to_bcd(uint32_t number)
{
	uint32_t bcd = 0, shift = 0;

	do
	{
		bcd |= (number % 10u) << shift;
		number /= 10u;
		shift += 4u;
	} while (shift < 32u && number != 0u);
	return bcd;
}

/* Unused: number in BCD, 24 digits: the lowest 8 in bcd[0], the next in bcd[1], the top ones in
   bcd[2]. */
void convert_64_to_bcd(uint64_t number, uint32_t bcd[3])
{
	uint32_t digit = 0;

	bcd[0] = 0u;
	bcd[1] = 0u;
	bcd[2] = 0u;
	for (digit = 0; number != 0u; digit++, number /= 10u)
		bcd[digit / 8u] |= (uint32_t)(number % 10u) << (digit % 8u * 4u);
}
