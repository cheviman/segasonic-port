/**
 *    Name:        engine/contacts.c
 *    Description: contacts between objects and players: the zones, the hitter, touchable, rider, platform and wall lists, and the checks that pair them
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"


/* Whether point's x, y is inside the box of box. */
static bool point_in_box(const struct object *box, const struct object *point)
{
	const int16_t left = box->x_int + box->hitbox_offset_x;
	const int16_t top = box->y_int + box->hitbox_offset_y;

	return point->x_int >= left && point->x_int <= (int16_t)(left + box->hitbox_size_x)
		&& point->y_int >= top && point->y_int <= (int16_t)(top + box->hitbox_size_y);
}

/* Whether the two overlap in height: each from its z up by its hitbox_height. */
static bool heights_meet(const struct object *other, const struct object *hitter)
{
	return hitter->z_int >= (int16_t)(other->z_int - other->hitbox_height)
		&& (int16_t)(hitter->z_int - hitter->hitbox_height) <= other->z_int;
}

/* Matches each hitter of hitter_list with the first object of zone_list whose box holds its x and y and
   whose height overlaps its own: both marked in a zone, each the other's zone partner. Empties
   zone_list (check_hits empties hitter_list). */
void check_zones(void)
{
	struct object *hitter = NULL, *zone = NULL;

	for (hitter = game->hitter_list; hitter != NULL; hitter = hitter->hit_list_next)
	{
		for (zone = game->zone_list; zone != NULL; zone = zone->hit_list_next)
		{
			if (!point_in_box(zone, hitter) || !heights_meet(zone, hitter))
				continue;
			zone->flags |= FLAG_IN_ZONE;
			hitter->flags |= FLAG_IN_ZONE;
			hitter->zone_partner = zone;
			zone->zone_partner = hitter;
			break;
		}
	}
	game->zone_list = NULL;
}

/* Puts current_object at the head of zone_list (linked by hit_list_next) and clears its in-zone flag,
   which check_zones sets when a hitter is inside its box. */
void add_to_zone_list(void)
{
	current_object->hit_list_next = game->zone_list;
	game->zone_list = current_object;
	current_object->flags &= ~FLAG_IN_ZONE;
}

/* The two circles on a slope: the difference between their centres is skewed by how far up the slope
   it is. */
static void skew_by_slope(const struct object *hitter, int16_t *dx, int16_t *dy)
{
	const struct floor_slope *slope = &floor_slopes[hitter->floor_slope];
	const int32_t along = (slope->flags & SLOPE_ALONG_X) != 0u ? *dx : *dy;
	const uint32_t length = along < 0 ? -along : along;
	const uint32_t factor = slope->factor < 0 ? 0u - slope->factor : (uint32_t)slope->factor;
	const int16_t skew = (((length * factor) >> 8) * COS_45) >> 16;

	/* by the quadrant one centre is in from the other */
	if (*dx >= 0 || (*dy < 0 && *dy <= *dx))
	{
		*dx += skew;
		*dy -= skew;
	}
	else
	{
		*dx -= skew;
		*dy += skew;
	}
}

/* Both round: whether their centres are no further apart than their radii (hitbox_size_x) together.
   distance ends as the square of that, in 16 bits, or the x difference when they are too far. */
static bool circles_touch(const struct object *other, const struct object *hitter, int16_t *distance)
{
	const uint16_t reach = hitter->hitbox_size_x + other->hitbox_size_x;
	const uint16_t diameter = reach * 2u + 1u;
	const int16_t centre_x = hitter->x_int + hitter->hitbox_centre_x;
	const int16_t centre_y = hitter->y_int + hitter->hitbox_centre_y;
	int16_t dy = 0;

	*distance = other->x_int + other->hitbox_centre_x - centre_x;
	if (diameter <= (uint16_t)(*distance + reach))
		return false;
	dy = other->y_int + other->hitbox_centre_y - centre_y;
	if (diameter <= (uint16_t)(dy + reach))
		return false;
	if (hitter->floor_slope != 0u)
		skew_by_slope(hitter, distance, &dy);
	*distance = (uint32_t)*distance * (uint32_t)*distance + (uint32_t)dy * (uint32_t)dy;
	return (int16_t)((uint32_t)reach * reach) >= *distance;
}

/* One axis of a box, from near for length, against a circle at centre: whether it reaches it. near is
   left at the box's far edge. */
static bool side_reaches_circle(int16_t *near, uint16_t length, int16_t centre, uint16_t radius)
{
	if (centre < *near && (int16_t)(centre + radius) < *near)
		return false;
	*near += length;
	return !(*near < centre && *near < (int16_t)(centre - radius));
}

/* A box hitter against a round object (radius hitbox_size_x, for x and for y). */
static bool box_reaches_circle(const struct object *other, const struct object *hitter, int16_t *distance)
{
	*distance = hitter->x_int + hitter->hitbox_offset_x;
	if (!side_reaches_circle(distance, hitter->hitbox_size_x, other->x_int, other->hitbox_size_x))
		return false;
	*distance = hitter->y_int + hitter->hitbox_offset_y;
	return side_reaches_circle(distance, hitter->hitbox_size_y, other->y_int, other->hitbox_size_x);
}

/* One axis of two boxes: whether they overlap. */
static bool sides_meet(int16_t near, uint16_t length, int16_t other_near, uint16_t other_length)
{
	return (int16_t)(near + length) >= other_near && (int16_t)(other_near + other_length) >= near;
}

/* Do the hitboxes of two objects meet, in x and in y? The hitter's side last looked at goes to distance. */
static bool boxes_meet(const struct object *other, const struct object *hitter, int16_t *distance)
{
	*distance = hitter->x_int + hitter->hitbox_offset_x;
	if (!sides_meet(*distance, hitter->hitbox_size_x, other->x_int + other->hitbox_offset_x, other->hitbox_size_x))
		return false;
	*distance = hitter->y_int + hitter->hitbox_offset_y;
	return sides_meet(*distance, hitter->hitbox_size_y, other->y_int + other->hitbox_offset_y, other->hitbox_size_y);
}

/* A player, whose kind is its character: below the contact kinds. */
static bool is_character(const struct object *object)
{
	return (int8_t)object->kind <= CHARACTER_MIGHTY;
}

/* Whether hitter and other overlap in x and y, each round or a box. */
static bool shapes_overlap(const struct object *other, const struct object *hitter, int16_t *distance)
{
	const bool other_round = (other->flags & FLAG_BOX) == 0u;

	if ((hitter->flags & FLAG_BOX) == 0u)
		return other_round ? circles_touch(other, hitter, distance) : point_in_box(other, hitter);
	return other_round ? box_reaches_circle(other, hitter, distance) : boxes_meet(other, hitter, distance);
}

/* Whether hitter and other overlap in x and y and then in height. Two players never do. */
static bool objects_touch(const struct object *other, const struct object *hitter, int16_t *distance)
{
	if (is_character(other) && is_character(hitter))
		return false;
	return shapes_overlap(other, hitter, distance) && heights_meet(other, hitter);
}

/* Tests hitter against the list from other on: the first object it touches is marked hit, as hitter is,
   and both get the pair's touch_distance and each other as touched_by. */
static void check_hit(struct object *other, struct object *hitter, int16_t *distance)
{
	while (!objects_touch(other, hitter, distance))
	{
		if (other->hit_list_next == NULL)
			return;
		other = other->hit_list_next;
	}
	other->flags |= FLAG_TOUCHED;
	hitter->flags |= FLAG_TOUCHED;
	hitter->touch_distance = *distance;
	other->touch_distance = *distance;
	hitter->touched_by = other;
	other->touched_by = hitter;
}

/* Tests each hitter against the hitters after it, and then, unless it has hit one, against the touchable
   list; empties both lists. A round hitter inside a box measures no distance of its own: it keeps the
   last pair's as touch_distance, or -1 before any (the original's bug). */
void check_hits(void)
{
	struct object *object = NULL;
	int16_t touch_distance = -1;

	for (object = game->hitter_list; object != NULL; object = object->hit_list_next)
	{
		if (object->hit_list_next != NULL)
		{
			check_hit(object->hit_list_next, object, &touch_distance);
			if ((object->flags & FLAG_TOUCHED) != 0u)
				continue;
		}
		if (game->touchable_list != NULL)
			check_hit(game->touchable_list, object, &touch_distance);
	}
	game->hitter_list = NULL;
	game->touchable_list = NULL;
}

/* Puts current_object at the head of hitter_list (linked by hit_list_next) and clears its hit and
   in-zone flags for this frame's check_hits and check_zones. */
void add_to_hitter_list(void)
{
	current_object->hit_list_next = game->hitter_list;
	game->hitter_list = current_object;
	current_object->flags &= ~(FLAG_TOUCHED | FLAG_IN_ZONE);
}

/* Puts current_object at the head of touchable_list (linked by hit_list_next), which check_hits tests
   the hitters against, and clears its hit and attacked flags. */
void add_to_touchable_list(void)
{
	current_object->hit_list_next = game->touchable_list;
	game->touchable_list = current_object;
	current_object->flags &= ~(FLAG_TOUCHED | FLAG_ATTACKING);
}

/* Puts current_object at the head of rider_list (linked by platform_list_next) and clears its
   on-platform and in-wall flags for check_platforms and check_walls. */
void add_to_rider_list(void)
{
	current_object->platform_list_next = game->rider_list;
	game->rider_list = current_object;
	current_object->flags &= ~(FLAG_ON_PLATFORM | FLAG_IN_WALL);
}

/* Puts current_object at the head of platform_list (linked by platform_list_next) and clears its
   on-platform flag, which check_platforms sets when a rider stands on it. */
void add_to_platform_list(void)
{
	current_object->platform_list_next = game->platform_list;
	game->platform_list = current_object;
	current_object->flags &= ~FLAG_ON_PLATFORM;
}

/* A bridge's load list with only its two ends. */
static void empty_bridge_load(struct bridge_load *load, uint16_t plank_count)
{
	load->count = 2u;
	load->entries[0] = 0u;
	load->entries[1] = plank_count;
}

/* How far a load sinks plank, by its distance from the nearer end of a bridge of plank_count (bridge_sag_curve); a
   plank past the ends or the middle of a bridge longer than the curve, which the game has none of, does not sink. */
static uint8_t sag_under(uint8_t plank, uint16_t plank_count)
{
	const uint8_t *depths = bridge_sag_curve;
	const uint16_t distance = (int16_t)(plank_count >> 1) < plank ? plank_count - plank : plank;

	return distance < 33u ? depths[distance] : 0u;
}

/* Fills a bridge's sag table from its load list (the ends 0 and plank_count and the loaded planks): with
   only the ends the table is cleared; else the planks are sorted and the table gets straight lines
   between consecutive ones, each sagging bridge_sag_curve[distance to the nearer end] << 8. */
static void compute_bridge_sag(struct bridge_load *load, uint16_t *sags, uint16_t plank_count)
{
	uint8_t *planks = load->entries;
	uint8_t segments = load->count - 1u;
	uint32_t i = 0, j = 0;

	if (load->count == 2u)
	{
		for (i = 0; i < ((plank_count >> 1) + 1u) * 2u; i++)
			sags[i] = 0u;
		return;
	}
	for (i = 0; i + 1u < load->count; i++)
	{
		for (j = i + 1u; j < load->count; j++)
		{
			if ((int8_t)planks[j] < (int8_t)planks[i])
			{
				const uint8_t swapped = planks[i];

				planks[i] = planks[j];
				planks[j] = swapped;
			}
		}
	}
	for (i = 0; segments != 0u; i++, segments--)
	{
		uint16_t sag = sag_under(planks[i], plank_count) << 8;
		const uint16_t rise = (sag_under(planks[i + 1u], plank_count) << 8) - sag;
		uint32_t span = (uint16_t)(planks[i + 1u] - planks[i]);
		/* two loads on one plank: no division, the original's */
		const uint16_t step = span != 0u ? (int16_t)rise / (int16_t)span : rise;

		do
		{
			*sags++ = sag;
			sag += step;
			span--;
		} while (span != 0u);
	}
}

/* Matches each rider with the first platform whose box (no offsets) holds its x and y: the rider on the
   platform, each pointing at the other. A rider not above floor_z loads the platform, the first one
   adding its member_number to a bridge's load list (by spawn_arg_2_high). Then each bridge's sag; both
   lists emptied. */
void check_platforms(void)
{
	struct object *rider = NULL, *platform = NULL;

	empty_bridge_load(&game->bridge_0_load_list, game->bridge_0_plank_count);
	empty_bridge_load(&game->bridge_1_load_list, game->bridge_1_plank_count);
	if (game->platform_list != NULL)
	{
		for (rider = game->rider_list; rider != NULL; rider = rider->platform_list_next)
		{
			for (platform = game->platform_list; platform != NULL; platform = platform->platform_list_next)
			{
				struct bridge_load *load = NULL;

				if (rider->x_int < platform->x_int || (int16_t)(platform->x_int + platform->hitbox_size_x) < rider->x_int)
					continue;
				if (rider->y_int < platform->y_int || (int16_t)(platform->y_int + platform->hitbox_size_y) < rider->y_int)
					continue;
				rider->flags |= FLAG_ON_PLATFORM;
				rider->platform = platform;
				platform->platform = rider;
				if (rider->z_int < platform->floor_z_int || (platform->flags & FLAG_ON_PLATFORM) != 0u)
					break;
				platform->flags |= FLAG_ON_PLATFORM;
				load = platform->bridge != 0u ? &game->bridge_1_load_list : &game->bridge_0_load_list;
				load->entries[load->count++] = platform->member_number;
				break;
			}
		}
		if (game->bridge_0_plank_count != 0u)
			compute_bridge_sag(&game->bridge_0_load_list, game->bridge_0_sags, game->bridge_0_plank_count);
		if (game->bridge_1_plank_count != 0u)
			compute_bridge_sag(&game->bridge_1_load_list, game->bridge_1_sags, game->bridge_1_plank_count);
	}
	game->rider_list = NULL;
	game->platform_list = NULL;
}

/* Puts current_object, a wall, at the head of wall_list (linked by platform_list_next) and clears its
   in-wall flag, which check_walls sets when a rider is inside it. */
void add_to_wall_list(void)
{
	current_object->platform_list_next = game->wall_list;
	game->wall_list = current_object;
	current_object->flags &= ~FLAG_IN_WALL;
}

/* Matches each rider of rider_list with the first wall of wall_list whose box holds its x and y and
   whose height (hitbox_height up from its z) holds the rider's z: both marked, each the other's wall.
   Empties wall_list. */
void check_walls(void)
{
	struct object *wall = NULL, *rider = NULL;

	for (rider = game->rider_list; rider != NULL; rider = rider->platform_list_next)
	{
		for (wall = game->wall_list; wall != NULL; wall = wall->platform_list_next)
		{
			if (!point_in_box(wall, rider) || (uint16_t)(wall->z_int - rider->z_int) >= wall->hitbox_height)
				continue;
			rider->flags |= FLAG_IN_WALL;
			wall->flags |= FLAG_IN_WALL;
			rider->wall = wall;
			wall->wall = rider;
			break;
		}
	}
	game->wall_list = NULL;
}
