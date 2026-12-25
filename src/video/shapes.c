/**
 *    Name:        video/shapes.c
 *    Description: shapes on the bitmap layer, mostly unused: triangles, quadrilaterals, circles, flood fill, saved rectangles, and the clipping the lines and rectangles use
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* where a point is outside the drawing window (get_point_outcode), and the edges of a rectangle the clipping
   had to move (clip_rect_to_window) */
#define OUTCODE_LEFT  1u
#define OUTCODE_RIGHT 2u
#define OUTCODE_ABOVE 4u
#define OUTCODE_BELOW 8u

/* The lesser of two numbers. */
static int32_t lesser(int32_t a, int32_t b)
{
	return b < a ? b : a;
}

/* The greater of two numbers. */
static int32_t greater(int32_t a, int32_t b)
{
	return a < b ? b : a;
}

/* A walk down a polygon's two edges, one polygon_span record a row: the next record, and the bitmap address
   and x of the last row's left end */
struct span_walk
{
	struct polygon_span *next;
	video_pixel address;
	int32_t left_x;
};

/* One edge of the walk: its x and what a row adds to it, both 16.16 */
struct polygon_edge
{
	int32_t x;
	int32_t step;
};

/* an edge standing at x */
static struct polygon_edge edge_at(int32_t x)
{
	return (struct polygon_edge){ x * 0x10000, 0 };
}

/* sets the edge's step to bring it to target_x in 'rows' rows */
static void edge_aim(struct polygon_edge *edge, int32_t target_x, uint32_t rows)
{
	edge->step = divide_s32(target_x * 0x10000u - edge->x, rows);
}

/* the edge's x without its fraction; its sign is lost unless keep_sign */
static int32_t edge_whole(const struct polygon_edge *edge, bool keep_sign)
{
	if (keep_sign)
		return edge->x >> 16;
	return (uint32_t)edge->x >> 16;
}

/* One row's span from left_x to right_x: the address moves along with the left end, then a row down */
static void add_span(struct span_walk *walk, int32_t left_x, int32_t right_x)
{
	walk->address -= walk->left_x - left_x;
	walk->next->address = walk->address;
	walk->next->length = right_x - left_x;
	walk->next++;
	walk->left_x = left_x;
	walk->address += VIDEO_BITMAP_ROW;
}

/* rows rows of the two edges: each steps both and adds the span between them. The triangle keeps the sign of
   a negative x, the quadrilateral does not (the original's bug) */
static void walk_rows(struct span_walk *walk, struct polygon_edge *left, struct polygon_edge *right, uint32_t rows, bool keep_sign)
{
	uint32_t row = 0;

	for (row = 0; row < rows; row++)
	{
		left->x += left->step;
		right->x += right->step;
		add_span(walk, edge_whole(left, keep_sign), edge_whole(right, keep_sign));
	}
}

/* count pixels of the 8 bpp bitmap from address with pattern's four: sixteen at a time, then 8, 4, 2 and 1;
   hands back the address after the last */
static video_pixel fill_bytes(video_pixel address, uint32_t count, uint32_t pattern)
{
	uint32_t sixteens = 0, i = 0;

	for (sixteens = count >> 4; sixteens != 0u; sixteens--)
		for (i = 0; i < 4u; i++)
		{
			video_bitmap_write32(address, pattern);
			address += 4u;
		}
	if ((count & 8u) != 0u)
		for (i = 0; i < 2u; i++)
		{
			video_bitmap_write32(address, pattern);
			address += 4u;
		}
	if ((count & 4u) != 0u)
	{
		video_bitmap_write32(address, pattern);
		address += 4u;
	}
	if ((count & 2u) != 0u)
	{
		video_bitmap_write16(address, pattern);
		address += 2u;
	}
	if ((count & 1u) != 0u)
	{
		video_bitmap_write8(address, pattern);
		address++;
	}
	return address;
}

/* Fills the first span_count spans of the draw buffer (bitmap address and length, a negative length skipping
   the row) with color at 8 bpp; a length of n is n + 1 pixels. */
static void fill_span_list(uint32_t span_count, uint8_t color)
{
	const struct polygon_span *span = game_bitmap_draw_area()->spans;
	const uint32_t pattern = color * 0x1010101u;
	video_pixel address = 0;
	int32_t length = 0;

	do
	{
		address = span->address;
		length = span->length;
		span++;
		if (length < 0)
			continue;
		if ((address & 1u) != 0u)
		{
			video_bitmap_write8(address, pattern);
			address++;
			if (length == 0)
				continue;
			length--;
		}
		fill_bytes(address, length + 1, pattern);
	} while (--span_count != 0u);
}

/* The triangle with its top edge from left_x to right_x on row top_y and its apex at bottom_x, height rows
   lower, one span a row. Each row's span starts under the row above's left end while its length is its own
   (the original's bug). */
static void fill_flat_top_triangle(int32_t left_x, int32_t top_y, int32_t right_x, int32_t bottom_x, int32_t height, uint8_t color)
{
	struct polygon_span *span = game_bitmap_draw_area()->spans;
	const uint32_t rows = height + 1;
	video_pixel address = video_pixel_at(game->bitmap_address, left_x, top_y);
	struct polygon_edge left = edge_at(left_x), right = edge_at(right_x);
	int32_t above_left = left_x, row_left = 0;
	uint32_t row = 0;

	edge_aim(&left, bottom_x, rows);
	edge_aim(&right, bottom_x, rows);
	for (row = 0; row < rows; row++, span++)
	{
		row_left = edge_whole(&left, true);
		span->address = address;
		span->length = edge_whole(&right, true) - row_left;
		address = address - (above_left - row_left) + VIDEO_BITMAP_ROW;
		above_left = row_left;
		left.x += left.step;
		right.x += right.step;
	}
	fill_span_list(rows, color);
}

/* The triangle of three corners sorted top to bottom: one row when all share y, a flat top when the top two
   do; else both edges walked a span a row, one of them turning at the middle corner. */
static void fill_triangle_sorted(struct quad_vertex top, struct quad_vertex middle, struct quad_vertex bottom, uint8_t color)
{
	struct span_walk walk;
	struct polygon_edge left = edge_at(top.x), right = edge_at(top.x), middle_side, long_side;
	struct polygon_edge *bent = NULL;
	uint32_t first_rows = 0, rows = 0;
	int32_t left_x = 0, right_x = 0;
	bool middle_on_right = false;

	if (middle.y == top.y)
	{
		if (bottom.y != top.y)
		{
			fill_flat_top_triangle(lesser(top.x, middle.x), top.y, greater(top.x, middle.x), bottom.x, bottom.y - top.y, color);
			return;
		}
		left_x = lesser(lesser(top.x, middle.x), bottom.x);
		right_x = greater(greater(top.x, middle.x), bottom.x);
		fill_span_8bpp(video_pixel_at(game->bitmap_address, left_x, top.y), right_x - left_x, color);
		return;
	}
	rows = bottom.y - top.y + 1;
	first_rows = middle.y - top.y + 1;
	walk = (struct span_walk){ game_bitmap_draw_area()->spans, video_pixel_at(game->bitmap_address, top.x, top.y), top.x };
	middle_side = long_side = left;
	edge_aim(&middle_side, middle.x, first_rows);
	edge_aim(&long_side, bottom.x, rows);
	middle_on_right = long_side.step < middle_side.step;
	left.step = middle_on_right ? long_side.step : middle_side.step;
	right.step = middle_on_right ? middle_side.step : long_side.step;
	walk_rows(&walk, &left, &right, first_rows, true);
	if (rows != first_rows)
	{
		bent = middle_on_right ? &right : &left;
		edge_aim(bent, bottom.x, rows - first_rows);
		walk_rows(&walk, &left, &right, rows - first_rows, true);
	}
	fill_span_list(rows, color);
}

/* Puts two corners in the order of their rows. */
static void sort_by_row(struct quad_vertex *upper, struct quad_vertex *lower)
{
	const struct quad_vertex swapped = *upper;

	if (lower->y < upper->y)
	{
		*upper = *lower;
		*lower = swapped;
	}
}

/* Unused: fills the triangle with the three corners in color at 8 bpp: sorts them by row, then
   fill_triangle_sorted. */
void fill_triangle(const struct quad_vertex corners[3], uint8_t color)
{
	struct quad_vertex top = corners[0], middle = corners[1], bottom = corners[2];

	sort_by_row(&top, &middle);
	sort_by_row(&top, &bottom);
	sort_by_row(&middle, &bottom);
	fill_triangle_sorted(top, middle, bottom, color);
}

/* One corner of fill_quad as it sorts them: by row, then by its number round the quadrilateral. Sorted, the
   four are called top, upper, lower and bottom. */
struct sorted_corner
{
	int32_t x;
	int32_t y;
	uint32_t number;
};

/* Puts two corners in order. */
static void sort_corners(struct sorted_corner *first, struct sorted_corner *second)
{
	const struct sorted_corner swapped = *first;

	if (second->y < first->y || (second->y == first->y && second->number < first->number))
	{
		*first = *second;
		*second = swapped;
	}
}

/* whether corners a and b face each other across the quadrilateral */
static bool corners_across(uint32_t a, uint32_t b)
{
	return ((a - b) & 3u) == 2u;
}

/* The three lower corners on one row: a triangle (the rightmost of them can be lost, the original's bug) */
static void fill_quad_three_below(const struct sorted_corner corner[4], uint8_t color)
{
	const struct sorted_corner top = corner[0], upper = corner[1], lower = corner[2], bottom = corner[3];
	const int32_t left_x = lesser(lesser(upper.x, lower.x), bottom.x);
	const int32_t right_x = greater(bottom.x, lower.x);

	fill_triangle_sorted((struct quad_vertex){ top.x, top.y }, (struct quad_vertex){ left_x, upper.y },
		(struct quad_vertex){ right_x, lower.y }, color);
}

/* A level bottom edge, from lower to bottom, under a top and an upper corner on rows of their own */
static void fill_quad_level_bottom(const struct sorted_corner corner[4], uint8_t color)
{
	const struct sorted_corner top = corner[0], upper = corner[1], lower = corner[2], bottom = corner[3];
	const uint32_t first_rows = upper.y - top.y + 1, rows = lower.y - top.y + 1;
	struct span_walk walk = { game_bitmap_draw_area()->spans, video_pixel_at(game->bitmap_address, top.x, top.y), top.x };
	struct polygon_edge left = edge_at(top.x), right = edge_at(top.x);
	struct polygon_edge *bent = NULL;
	const bool swapped = bottom.x < lower.x;
	const int32_t bottom_left_x = swapped ? bottom.x : lower.x;
	const int32_t bottom_right_x = swapped ? lower.x : bottom.x;
	const uint32_t right_number = swapped ? lower.number : bottom.number;
	int32_t bent_target_x = 0;

	if (corners_across(right_number, top.number))
	{
		edge_aim(&left, bottom_left_x, rows);
		edge_aim(&right, upper.x, first_rows);
		bent = &right;
		bent_target_x = bottom_right_x;
	}
	else
	{
		edge_aim(&left, upper.x, first_rows);
		edge_aim(&right, bottom_right_x, rows);
		bent = &left;
		bent_target_x = bottom_left_x;
	}
	walk_rows(&walk, &left, &right, first_rows, false);
	edge_aim(bent, bent_target_x, rows - first_rows);
	walk_rows(&walk, &left, &right, rows - first_rows, false);
	fill_span_list(rows, color);
}

/* Four corners on rows of their own or a level middle: one side runs straight from top to bottom, the other
   turns at upper and at lower */
static void fill_quad_straight_side(const struct sorted_corner corner[4], uint8_t color)
{
	const struct sorted_corner top = corner[0], upper = corner[1], lower = corner[2], bottom = corner[3];
	const uint32_t first_rows = upper.y - top.y + 1, rows = bottom.y - top.y + 1;
	/* a negative top y lands elsewhere here than in the other cases (the original's bug) */
	struct span_walk walk = { game_bitmap_draw_area()->spans, video_pixel_in(game->bitmap_address, (uint16_t)top.y * VIDEO_BITMAP_ROW, top.x), top.x };
	struct polygon_edge left = edge_at(top.x), right = edge_at(top.x), upper_side, long_side;
	struct polygon_edge *bent = NULL;
	bool bend_on_right = false;

	upper_side = long_side = left;
	edge_aim(&upper_side, upper.x, first_rows);
	edge_aim(&long_side, bottom.x, rows);
	bend_on_right = long_side.step < upper_side.step;
	left.step = bend_on_right ? long_side.step : upper_side.step;
	right.step = bend_on_right ? upper_side.step : long_side.step;
	bent = bend_on_right ? &right : &left;
	walk_rows(&walk, &left, &right, first_rows, false);
	if (lower.y != upper.y)
	{
		edge_aim(bent, lower.x, lower.y - upper.y);
		walk_rows(&walk, &left, &right, lower.y - upper.y, false);
	}
	edge_aim(bent, bottom.x, bottom.y - lower.y);
	walk_rows(&walk, &left, &right, bottom.y - lower.y, false);
	fill_span_list(rows, color);
}

/* top and bottom face each other: each side turns once, at upper and at lower */
static void fill_quad_turning_sides(const struct sorted_corner corner[4], uint8_t color)
{
	const struct sorted_corner top = corner[0], upper = corner[1], lower = corner[2], bottom = corner[3];
	const uint32_t first_rows = upper.y - top.y + 1, rows = bottom.y - top.y + 1;
	struct span_walk walk = { game_bitmap_draw_area()->spans, video_pixel_in(game->bitmap_address, top.y * VIDEO_BITMAP_ROW, top.x), top.x };
	struct polygon_edge left = edge_at(top.x), right = edge_at(top.x), upper_side, lower_side;
	struct polygon_edge *bent = NULL;
	bool upper_on_left = false;

	upper_side = lower_side = left;
	edge_aim(&upper_side, upper.x, first_rows);
	edge_aim(&lower_side, lower.x, lower.y - top.y + 1);
	upper_on_left = upper_side.step <= lower_side.step;
	left.step = upper_on_left ? upper_side.step : lower_side.step;
	right.step = upper_on_left ? lower_side.step : upper_side.step;
	walk_rows(&walk, &left, &right, first_rows, false);
	bent = upper_on_left ? &left : &right;
	edge_aim(bent, bottom.x, bottom.y - upper.y);
	walk_rows(&walk, &left, &right, lower.y - upper.y, false);
	bent = upper_on_left ? &right : &left;
	edge_aim(bent, bottom.x, bottom.y - lower.y);
	walk_rows(&walk, &left, &right, bottom.y - lower.y, false);
	fill_span_list(rows, color);
}

/* A level top edge between top and upper, lower and bottom on rows of their own: the rows' spans are those
   above their step */
static void fill_quad_level_top(const struct sorted_corner corner[4], uint8_t color)
{
	const struct sorted_corner top = corner[0], upper = corner[1], lower = corner[2], bottom = corner[3];
	const bool swapped = upper.x < top.x;
	const int32_t left_x = swapped ? upper.x : top.x;
	const int32_t right_x = swapped ? top.x : upper.x;
	const uint32_t left_number = swapped ? upper.number : top.number;
	struct span_walk walk = { game_bitmap_draw_area()->spans, video_pixel_at(game->bitmap_address, left_x, top.y), left_x };
	struct polygon_edge left = edge_at(left_x), right = edge_at(right_x);
	struct polygon_edge *bent = NULL;
	uint32_t upper_rows = 0, rows = 0;

	if (!corners_across(bottom.number, left_number))
	{
		/* the right side turns at lower; the last row is not drawn (the original's bug) */
		edge_aim(&right, lower.x, lower.y - top.y);
		edge_aim(&left, bottom.x, bottom.y - top.y);
		bent = &right;
		upper_rows = lower.y - top.y;
		rows = bottom.y - top.y;
	}
	else
	{
		edge_aim(&left, lower.x, lower.y - top.y);
		edge_aim(&right, bottom.x, bottom.y - top.y);
		bent = &left;
		upper_rows = lower.y - top.y + 1;
		rows = bottom.y - top.y + 1;
	}
	add_span(&walk, left_x, right_x);
	walk_rows(&walk, &left, &right, upper_rows, false);
	edge_aim(bent, bottom.x, bottom.y - lower.y);
	walk_rows(&walk, &left, &right, bottom.y - lower.y - 1, false);
	fill_span_list(rows, color);
}

/* Level top and bottom edges */
static void fill_quad_level_ends(const struct sorted_corner corner[4], uint8_t color)
{
	const struct sorted_corner top = corner[0], upper = corner[1], lower = corner[2], bottom = corner[3];
	const int32_t left_x = lesser(top.x, upper.x), right_x = greater(top.x, upper.x);
	const uint32_t rows = lower.y - top.y + 1;
	struct span_walk walk = { game_bitmap_draw_area()->spans, video_pixel_at(game->bitmap_address, left_x, top.y), left_x };
	struct polygon_edge left = edge_at(left_x), right = edge_at(right_x);

	edge_aim(&left, lesser(lower.x, bottom.x), lower.y - top.y);
	edge_aim(&right, greater(lower.x, bottom.x), lower.y - top.y);
	add_span(&walk, left_x, right_x);
	walk_rows(&walk, &left, &right, rows - 1u, false);
	fill_span_list(rows, color);
}

/* Three corners on the top row: the triangle of the bottom corner and its two neighbours */
static void fill_quad_three_above(const struct quad_vertex corners[4], uint32_t bottom_number, uint8_t color)
{
	const struct quad_vertex apex = corners[bottom_number];
	const struct quad_vertex next = corners[(bottom_number + 1u) & 3u];
	const struct quad_vertex previous = corners[(bottom_number + 3u) & 3u];

	fill_flat_top_triangle(lesser(previous.x, next.x), previous.y, greater(previous.x, next.x), apex.x, apex.y - previous.y, color);
}

/* All four corners on one row (the leftmost or rightmost can be lost, the original's bug) */
static void fill_quad_one_row(const struct sorted_corner corner[4], uint8_t color)
{
	const struct sorted_corner top = corner[0], upper = corner[1], lower = corner[2], bottom = corner[3];
	const int32_t left_x = lesser(lesser(lesser(top.x, upper.x), lower.x), bottom.x);
	const int32_t right_x = greater(greater(bottom.x, upper.x), lower.x);

	fill_span_8bpp(video_pixel_in(game->bitmap_address, top.y * VIDEO_BITMAP_ROW, left_x), right_x - left_x, color);
}

/* Unused: fills the convex quadrilateral of the four corners (in order round it) with fill_color at 8 bpp:
   which of them share a row picks how its two sides are walked from the top one down. */
void fill_quad(const struct quad_vertex corners[4], uint8_t fill_color)
{
	struct sorted_corner sorted[4];
	const struct sorted_corner *const top = &sorted[0], *const upper = &sorted[1];
	const struct sorted_corner *const lower = &sorted[2], *const bottom = &sorted[3];
	uint32_t i = 0;

	for (i = 0; i < 4u; i++)
		sorted[i] = (struct sorted_corner){ corners[i].x, corners[i].y, i };
	sort_corners(&sorted[0], &sorted[1]);
	sort_corners(&sorted[0], &sorted[2]);
	sort_corners(&sorted[0], &sorted[3]);
	sort_corners(&sorted[1], &sorted[2]);
	sort_corners(&sorted[1], &sorted[3]);
	sort_corners(&sorted[2], &sorted[3]);
	if (upper->y != top->y)
	{
		if (bottom->y == lower->y)
		{
			if (lower->y == upper->y)
				fill_quad_three_below(sorted, fill_color);
			else
				fill_quad_level_bottom(sorted, fill_color);
		}
		else if (corners_across(bottom->number, top->number))
			fill_quad_turning_sides(sorted, fill_color);
		else
			fill_quad_straight_side(sorted, fill_color);
	}
	else if (lower->y != upper->y)
	{
		if (bottom->y != lower->y)
			fill_quad_level_top(sorted, fill_color);
		else
			fill_quad_level_ends(sorted, fill_color);
	}
	else if (bottom->y != lower->y)
		fill_quad_three_above(corners, bottom->number, fill_color);
	else
		fill_quad_one_row(sorted, fill_color);
}

/* Unused: meant to draw a circle of radius |radius| around center_x, center_y in color: 64 points
   (sine_table * radius >> 14 mirrored into eight octants) in the draw buffer joined by draw_line. It
   cannot: two mirrored points are stored far off their places and the line loop steps one coordinate at a
   time, joining (x, y) to (y, next x). */
void draw_circle_polygon(int16_t center_x, int16_t center_y, int16_t radius, uint8_t color)
{
	uint16_t *points = game_bitmap_draw_area()->points;
	const uint32_t length = radius < 0 ? -radius : radius;
	uint32_t line_color = color, unclipped_y = 0, step = 0, i = 0;

	/* eight steps through the first octant of the sine table, each mirrored into the others */
	for (step = 0; step < 8u; step++)
	{
		const struct sine_and_cosine *entry = record_at(sine_table_data, (8u + step * 16u) * 2u);
		const uint16_t along = (entry->cosine * length) >> 14, across = (entry->sine * length) >> 14;
		const uint32_t up = step * 2u, down = 128u - step * 2u;
		uint16_t last = 0;

		points[up] = center_x + along;
		points[down - 2u] = center_x + along;
		points[up + 33u] = center_y + along;
		points[down - 97u] = center_y + along;
		points[up + 64u] = center_x - along;
		points[down - 66u] = center_x - along;
		points[up + 97u] = center_y - along;
		points[down - 33u] = center_y - along;
		points[up + 1u] = center_y + across;
		points[down + 63u] = center_y + across;
		points[up + 96u] = center_x + across;
		points[down - 98u] = center_x + across;
		points[up + 32u] = center_x - across;
		points[down - 34u] = center_x - across;
		/* this one is half a coordinate off: it is split over two neighbouring ones (the original's bug) */
		last = center_y - across;
		points[up + 65u] = (points[up + 65u] & 0xFFu) | (last << 8);
		points[up + 66u] = (points[up + 66u] & 0xFF00u) | (last >> 8);
		points[down - 1u] = last;
	}
	for (i = 0; i < 63u; i++)
		draw_line(points[i + 1u], points[i + 2u], points[i], points[i + 1u], &line_color, &unclipped_y);
	draw_line(points[63], points[64], points[0], points[1], &line_color, &unclipped_y);
}

/* The points draw_circle may draw for a circle around x, y, as its mask of 2 bits a point (the first point's
   at the top): 0 when the circle is wholly outside the drawing window */
static uint16_t circle_points_visible(int16_t x, int16_t y, int32_t radius)
{
	const int16_t right = x + radius, left = x - radius, bottom = y + radius, top = y - radius;
	uint16_t visible = 0xFFFFu;

	if (right < game->bitmap_window_left || game->bitmap_window_right < left
		|| bottom < game->bitmap_window_top || game->bitmap_window_bottom < top)
		return 0u;
	/* leave out the points of the octants that cannot be inside the window, or need no test */
	if (game->bitmap_window_right < right)
		visible &= 0x5FF5u;
	if (left < game->bitmap_window_left)
		visible &= ~0xAA0u;
	if (game->bitmap_window_bottom < bottom)
		visible &= 0x55FFu;
	if (top < game->bitmap_window_top)
		visible &= ~0xAAu;
	if (x < game->bitmap_window_left)
		visible &= ~0x550u;
	if (game->bitmap_window_right < x)
		visible &= 0xAFFAu;
	if (y < game->bitmap_window_top)
		visible &= ~0x55u;
	if (game->bitmap_window_bottom < y)
		visible &= 0xAAFFu;
	return visible;
}

/* Whether one of the circle's points is drawn, by its two bits of the mask: the first draws it, the second
   only when it is inside the drawing window */
static bool circle_point_shown(uint32_t bits, int32_t x, int32_t y)
{
	if ((bits & 2u) != 0u)
		return true;
	return (bits & 1u) != 0u && get_point_outcode(x, y) == 0u;
}

/* A point at 4 bpp: high_color in the byte's high nibble at odd x, low_color in its low one at even x */
static void plot_circle_point_4bpp(int32_t x, int32_t y, uint8_t high_color, uint8_t low_color)
{
	const video_pixel address = video_pixel_at_4bpp(game->bitmap_address, x >> 1, y);

	if ((x & 1) != 0)
		video_bitmap_write8(address, (video_bitmap_read8(address) & 0xFu) | high_color);
	else
		video_bitmap_write8(address, (video_bitmap_read8(address) & 0xF0u) | low_color);
}

/* Unused: a midpoint circle of radius |radius| around x, y in color, eight points a step, none when it is
   wholly outside the drawing window. The mask holds 2 bits a point (plot, or plot if inside), but points 4, 6
   and 7 are plotted out of the order they assume; at 4 bpp odd pixels get color << 3, not << 4. */
void draw_circle(int16_t x, int16_t y, int16_t radius, uint8_t color)
{
	const int32_t size = radius < 0 ? -radius : radius;
	const uint16_t visible = circle_points_visible(x, y, size);
	const uint8_t high_color = color << 3;
	const uint8_t low_color = color & 0xFu;
	int32_t x_offset = size, y_offset = 0, error = size;
	uint32_t i = 0;

	if (visible == 0u)
		return;
	for (y_offset = 0; y_offset <= x_offset; y_offset++)
	{
		const int32_t points[8][2] =
		{
			{ x + x_offset, y + y_offset },
			{ x + y_offset, y + x_offset },
			{ x - y_offset, y + x_offset },
			{ x - x_offset, y + y_offset },
			{ x + x_offset, y - y_offset },
			{ x - y_offset, y - x_offset },
			{ x - x_offset, y - y_offset },
			{ x + y_offset, y - x_offset },
		};
		const int32_t step = 2 * y_offset + 1;
		const bool inward = step > error;
		uint16_t mask = visible;

		for (i = 0; i < 8u; i++, mask <<= 2)
		{
			if (!circle_point_shown(mask >> 14, points[i][0], points[i][1]))
				continue;
			if (game->bitmap_8bpp != 0u)
				video_bitmap_write8(video_pixel_at(game->bitmap_address, points[i][0], points[i][1]), color);
			else
				plot_circle_point_4bpp(points[i][0], points[i][1], high_color, low_color);
		}
		error -= step;
		if (inward)
		{
			x_offset--;
			error += x_offset * 2;
		}
	}
}

/* flood_fill's spans waiting to be worked off are a ring of this many records in the draw buffer (it reaches
   past it into the string queue) */
#define FLOOD_FILL_QUEUE_RECORDS 234u

/* the row a queued span grows towards, as a row step kept in a byte */
#define FLOOD_UP   0xFFu
#define FLOOD_DOWN 0x01u

/* What flood_fill and fill_span_at_point fill, and up to where */
struct flood_fill_area
{
	uint8_t fill_color;
	uint8_t border_color;
	uint32_t fill_pattern;
	int16_t window_left;
	int16_t window_right;
	int16_t window_top;
	int16_t window_bottom;
	struct flood_fill_record *queue_next;    /* where the next span found is queued */
};

/* A run of one row: its two ends, as x and as places on the bitmap */
struct flood_run
{
	int32_t left_x;
	video_pixel left;
	int32_t right_x;
	video_pixel right;
};

/* a pixel the fill does not go over: the fill colour or the border's */
static bool fill_blocked(const struct flood_fill_area *area, uint8_t pixel)
{
	return pixel == area->fill_color || pixel == area->border_color;
}

/* The left end of the run through seed, at x: scans left at 8 bpp, two pixels at a time and the nearer one
   first, to window_left or up to the fill or border colour */
static video_pixel flood_run_left_end(const struct flood_fill_area *area, int32_t x, video_pixel seed)
{
	video_pixel address = seed;
	uint32_t count = 0, steps = 0;
	uint16_t pixels = 0;
	uint8_t pixel = 0;
	bool odd = false, single = false;

	if (x <= area->window_left)
		return seed;
	count = x - area->window_left;
	odd = (count & 1u) != 0u;
	steps = count >> 1;
	single = (seed & 1u) != 0u;
	if (single)
	{
		odd = !odd;
		steps++;
	}
	for (;;)
	{
		if (single)
		{
			address--;
			pixel = video_bitmap_read8(address);
			single = false;
		}
		else
		{
			address -= 2u;
			pixels = video_bitmap_read16(address);
			if (fill_blocked(area, pixels >> 8))
				return address + 2u;
			pixel = pixels;
		}
		if (fill_blocked(area, pixel))
			return address + 1u;
		if (--steps == 0u)
			break;
	}
	if (odd && !fill_blocked(area, video_bitmap_read8(address - 1u)))
		address--;
	return address;
}

/* The right end of the run through seed, at x: scans right from the pixel after it to window_right or up to
   the fill or border colour */
static video_pixel flood_run_right_end(const struct flood_fill_area *area, int32_t x, video_pixel seed)
{
	video_pixel right = seed + 1u;
	uint32_t count = 0, steps = 0;
	uint16_t pixels = 0;
	uint8_t pixel = 0;
	bool odd = false, single = false;

	if (area->window_right <= x)
		return seed;
	count = area->window_right - x;
	odd = (count & 1u) != 0u;
	steps = count >> 1;
	single = (right & 1u) != 0u;
	if (single)
	{
		odd = !odd;
		steps++;
	}
	for (;;)
	{
		if (single)
		{
			pixel = video_bitmap_read8(right);
			right++;
			single = false;
		}
		else
		{
			pixels = video_bitmap_read16(right);
			right += 2u;
			if (fill_blocked(area, pixels))
				return right - 3u;
			pixel = pixels >> 8;
		}
		if (fill_blocked(area, pixel))
			return right - 2u;
		if (--steps == 0u)
			break;
	}
	if (!odd || fill_blocked(area, video_bitmap_read8(right)))
		right--;
	return right;
}

/* Fills the run from left_x to right_x with fill_pattern from fill_start: an odd first byte, then fill_bytes;
   hands back the address of the last byte written. */
static video_pixel flood_fill_span_fill_run(int32_t left_x, uint32_t fill_pattern, video_pixel fill_start, int32_t right_x)
{
	video_pixel address = fill_start;
	int32_t count = right_x - left_x;

	if ((address & 1u) != 0u)
	{
		video_bitmap_write8(address, fill_pattern);
		address++;
		if (count <= 0)
			return address - 1u;
		count--;
	}
	return fill_bytes(address, count + 1, fill_pattern) - 1u;
}

/* Fills the run of pixels through seed, at x, at 8 bpp, and returns it */
static struct flood_run flood_fill_run(const struct flood_fill_area *area, int32_t x, video_pixel seed)
{
	const video_pixel left_end = flood_run_left_end(area, x, seed);
	const video_pixel right_end = flood_run_right_end(area, x, seed);
	struct flood_run run;

	run.left = left_end;
	run.left_x = x - (seed - left_end);
	run.right_x = x + (right_end - seed);
	run.right = flood_fill_span_fill_run(run.left_x, area->fill_pattern, run.left, run.right_x);
	return run;
}

/* The record after one in the flood fill's queue, which goes round. */
static struct flood_fill_record *flood_queue_after(struct flood_fill_record *record)
{
	struct flood_fill_record *const queue = game_bitmap_draw_area()->queue;

	record++;
	return record >= queue + FLOOD_FILL_QUEUE_RECORDS ? queue : record;
}

/* Fills the run through seed, at x, and queues it as a span of row y + direction, with the range of the span
   it was found from */
static struct flood_run flood_fill_push_span(struct flood_fill_area *area, uint8_t direction, uint8_t y, int32_t x, video_pixel seed)
{
	struct flood_fill_record *const record = area->queue_next;
	const struct flood_run run = flood_fill_run(area, x, seed);
	const uint8_t row = y + direction;

	record->direction_and_y = (row << 8) | direction;
	record->right_x = run.right_x;
	record->right_address = run.right;
	record->left_x = run.left_x;
	record->left_address = run.left;
	record->parent_right_x = game->flood_fill_push_parent_right_x;
	record->parent_right_address = game->flood_fill_push_parent_right_address;
	record->parent_left_x = game->flood_fill_push_parent_left_x;
	record->parent_left_address = game->flood_fill_push_parent_left_address;
	area->queue_next = flood_queue_after(record);
	return run;
}

/* Looks for a pixel to fill from *address: count >> 1 pairs (with none, as with a count of 0, it goes on past
   them), then the odd one. True with *address on the first one found. */
static bool find_fillable_in_pairs(const struct flood_fill_area *area, uint32_t count, video_pixel *address)
{
	video_pixel at = *address;
	uint32_t pairs = count >> 1;
	uint16_t pixels = 0;

	do
	{
		pixels = video_bitmap_read16(at);
		at += 2u;
		if (!fill_blocked(area, pixels))
		{
			*address = video_pixel_left(at, 2u);
			return true;
		}
		if (!fill_blocked(area, pixels >> 8))
		{
			*address = video_pixel_left(at, 1u);
			return true;
		}
	} while (--pairs != 0u);
	*address = at;
	return (count & 1u) != 0u && !fill_blocked(area, video_bitmap_read8(at));
}

/* Looks at count pixels of a row from *address, at *x, for one to fill, and moves both to it; false when there
   is none */
static bool find_seed(const struct flood_fill_area *area, int32_t count, int32_t *x, video_pixel *address)
{
	const video_pixel start = *address;

	if ((start & 1u) != 0u)
	{
		if (!fill_blocked(area, video_bitmap_read8(start)))
			return true;
		if (count <= 1)
			return false;
		count--;
		*address = video_pixel_right(start, 1u);
	}
	if ((count >> 1) != 0)
	{
		if (!find_fillable_in_pairs(area, count, address))
			return false;
	}
	else if ((count & 1) == 0 || fill_blocked(area, video_bitmap_read8(*address)))
		return false;
	*x += *address - start;
	return true;
}

/* Queues, as spans towards direction, the runs to fill found in a row from x (at address) up to end_x, until
   one reaches last_x. follow_left: each run after the first is queued with a parent range starting at its x */
static void flood_fill_queue_runs(struct flood_fill_area *area, uint8_t direction, uint8_t y, int32_t x, video_pixel address,
	int32_t end_x, int32_t last_x, bool follow_left)
{
	while (find_seed(area, end_x - x, &x, &address))
	{
		const struct flood_run run = flood_fill_push_span(area, direction, y, x, address);

		if (last_x <= run.right_x)
			return;
		x = run.right_x + 2;
		address = run.right + 2u;
		if (follow_left)
		{
			game->flood_fill_push_parent_left_x = x;
			game->flood_fill_push_parent_left_address = address;
		}
	}
}

/* The current span's range is the parent of the runs found next to it */
static void flood_fill_keep_parent(void)
{
	game->flood_fill_push_parent_right_x = game->flood_fill_right_x;
	game->flood_fill_push_parent_right_address = game->flood_fill_right_address;
	game->flood_fill_push_parent_left_x = game->flood_fill_left_x;
	game->flood_fill_push_parent_left_address = game->flood_fill_left_address;
}

/* The row under or over the whole current span: every run not in the fill or border colour is queued */
static void flood_fill_scan_row(struct flood_fill_area *area, uint8_t direction, uint8_t y)
{
	flood_fill_keep_parent();
	flood_fill_queue_runs(area, direction, y, game->flood_fill_left_x,
		video_pixel_below(game->flood_fill_left_address, (int8_t)direction),
		game->flood_fill_push_parent_right_x + 1, game->flood_fill_push_parent_right_x - 1, true);
}

/* The part of the current span's row right of its parent: from flood_fill_parent_right_x + 2 to
   flood_fill_right_x */
static void flood_fill_skip_parent_right(struct flood_fill_area *area, uint8_t direction, uint8_t y)
{
	const int32_t x = game->flood_fill_parent_right_x + 1;

	if (x >= game->flood_fill_right_x)
		return;
	flood_fill_queue_runs(area, direction, y, x + 1, video_pixel_right(game->flood_fill_parent_right_address, 2u),
		game->flood_fill_right_x + 1, game->flood_fill_right_x - 1, false);
}

/* A queued span's neighbouring row in direction: away from its parent the whole row; back towards it only the
   parts left of flood_fill_parent_left_x and right of flood_fill_parent_right_x + 1 */
static void flood_fill_scan_row_skip_parent(struct flood_fill_area *area, uint8_t direction, uint8_t y)
{
	if (direction == game->flood_fill_direction)
	{
		flood_fill_scan_row(area, direction, y);
		return;
	}
	flood_fill_keep_parent();
	if (game->flood_fill_parent_left_x > game->flood_fill_left_x)
		flood_fill_queue_runs(area, direction, y, game->flood_fill_left_x,
			video_pixel_below(game->flood_fill_left_address, (int8_t)direction),
			game->flood_fill_parent_left_x, game->flood_fill_parent_left_x - 2, false);
	flood_fill_skip_parent_right(area, direction, y);
}

/* takes a queued span as the current one */
static void flood_fill_take_span(const struct flood_fill_record *record)
{
	game->flood_fill_direction = record->direction_and_y & 0xFF;
	game->flood_fill_y = record->direction_and_y >> 8;
	game->flood_fill_right_x = record->right_x;
	game->flood_fill_right_address = record->right_address;
	game->flood_fill_left_x = record->left_x;
	game->flood_fill_left_address = record->left_address;
	game->flood_fill_parent_right_x = record->parent_right_x;
	game->flood_fill_parent_right_address = record->parent_right_address;
	game->flood_fill_parent_left_x = record->parent_left_x;
	game->flood_fill_parent_left_address = record->parent_left_address;
}

/* Unused: scanline flood fill from seed_x, seed_y with fill_color up to border_color in the drawing window
   (none when the seed is outside or either colour): the seed's span, then a ring queue of spans worked off
   a row above and below each. The row is kept in a byte. */
void flood_fill(int16_t seed_x, int16_t seed_y, uint8_t fill_color, uint8_t border_color)
{
	struct flood_fill_record *next = game_bitmap_draw_area()->queue;
	struct flood_fill_area area;
	struct flood_run run;
	video_pixel seed = 0;
	uint8_t y = seed_y;

	if (get_point_outcode(seed_x, seed_y) != 0u)
		return;
	seed = video_pixel_in(game->bitmap_address, seed_y * VIDEO_BITMAP_ROW, seed_x);
	area.fill_color = fill_color;
	area.border_color = border_color;
	if (fill_blocked(&area, video_bitmap_read8(seed)))
		return;
	area.fill_pattern = fill_color * 0x1010101u;
	area.window_left = game->bitmap_window_left;
	area.window_right = game->bitmap_window_right;
	area.window_top = game->bitmap_window_top;
	area.window_bottom = game->bitmap_window_bottom;
	area.queue_next = next;
	run = flood_fill_run(&area, seed_x, seed);
	game->flood_fill_y = y;
	game->flood_fill_left_x = run.left_x;
	game->flood_fill_left_address = run.left;
	game->flood_fill_right_x = run.right_x;
	game->flood_fill_right_address = run.right;
	if (area.window_top < y)
		flood_fill_scan_row(&area, FLOOD_UP, y);
	if (area.window_bottom > y)
		flood_fill_scan_row(&area, FLOOD_DOWN, y);
	while (next != area.queue_next)
	{
		flood_fill_take_span(next);
		next = flood_queue_after(next);
		y = game->flood_fill_y;
		if (area.window_top < y)
			flood_fill_scan_row_skip_parent(&area, FLOOD_UP, y);
		if (area.window_bottom > y)
			flood_fill_scan_row_skip_parent(&area, FLOOD_DOWN, y);
	}
}

/* The left end of fill_span_at_point's run at 4 bpp, from x 0: a byte at a time, the high nibble first, with
   *address moving along. Only a window starting left of 0 gets here. */
static int32_t flood_run_left_4bpp(const struct flood_fill_area *area, video_pixel *address)
{
	int32_t x = 0;
	uint32_t count = 0;
	uint8_t pixels = 0;

	if (game->bitmap_window_left >= 0)
		return 0;
	count = -game->bitmap_window_left;
	for (;;)
	{
		x -= 2;
		(*address)--;
		pixels = video_bitmap_read8(*address);
		if (fill_blocked(area, pixels >> 4))
		{
			(*address)++;
			return x + 2;
		}
		if (count-- == 1u || fill_blocked(area, pixels & 0xFu))
			return x + 1;
		if (--count == 0u)
			return x;
	}
}

/* The right end of the same run, read through cursor: the first byte's high nibble, then low and high by
   turns */
static int32_t flood_run_right_4bpp(const struct flood_fill_area *area, video_pixel cursor)
{
	int32_t x = 2;
	uint32_t count = 0;
	uint8_t pixels = 0;

	if (game->bitmap_window_right <= 0)
		return 0;
	count = game->bitmap_window_right;
	pixels = video_bitmap_read8(cursor++);
	if (fill_blocked(area, pixels >> 4))
		return 1;
	if (--count == 0u)
		return x;
	for (;;)
	{
		x += 2;
		pixels = video_bitmap_read8(cursor++);
		if (fill_blocked(area, pixels & 0xFu))
			return x - 2;
		if (count-- == 1u || fill_blocked(area, pixels >> 4))
			return x - 1;
		if (--count == 0u)
			return x;
	}
}

/* fill_span_at_point's 4 bpp fill of x left_x to right_x from fill_start with fill_color's low nibble: an odd
   first pixel (high nibble), an aligning byte, eights, four, two, an even last pixel (low nibble). With one
   pixel left after the fours (or none after the aligning byte) it still writes the last two: 2 pixels too many
   (the original's bug). */
static void fill_span_at_point_fill_run(uint8_t fill_color, int32_t left_x, video_pixel fill_start, int32_t right_x)
{
	const uint32_t pattern = (fill_color & 0xFu) * 0x11111111u;
	video_pixel address = fill_start;
	int32_t count = right_x - left_x, words = 0;
	uint8_t pixels = 0;

	if ((left_x & 1) != 0)
	{
		pixels = video_bitmap_read8(address) & 0xFu;
		pixels = (pixels << 4) | fill_color;
		video_bitmap_write8(address, (pixels << 4) | (pixels >> 4));
		address++;
		if (count <= 0)
			return;
		count--;
	}
	if ((address & 1u) != 0u)
	{
		if (count == 0)
		{
			video_bitmap_write8(address, (video_bitmap_read8(address) & 0xF0u) | (fill_color & 0xFu));
			return;
		}
		video_bitmap_write8(address, fill_color * 0x11u);
		address++;
		count -= 2;
	}
	count++;
	if (count >= 8)
	{
		for (words = count >> 3; words != 0; words--)
		{
			video_bitmap_write32(address, pattern);
			address += 4u;
		}
		count &= 7;
		if (count == 0)
			return;
	}
	if (count >= 4)
	{
		video_bitmap_write16(address, pattern);
		count &= 3;
		address += 2u;
		if (count == 0)
			return;
	}
	video_bitmap_write8(address, pattern);
	address++;
	if ((count & 1) != 0)
		video_bitmap_write8(address, (video_bitmap_read8(address) & 0xF0u) | (fill_color & 0xFu));
}

/* Unused: fills the one run through point_x, point_y up to border_color (nothing outside the drawing window
   or on fill_color or border_color). At 8 bpp flood_fill_run does it; the 4 bpp nibble scans start from x 0
   instead of point_x and the one to the right reads through right_cursor, which nothing sets: that path
   cannot work as written. */
void fill_span_at_point(int16_t point_x, int16_t point_y, uint8_t fill_color, uint8_t border_color, video_pixel right_cursor)
{
	struct flood_fill_area area;
	video_pixel address = 0;
	int32_t left_x = 0, right_x = 0;
	uint8_t point_pixel = 0;

	if (get_point_outcode(point_x, point_y) != 0u)
		return;
	area.fill_color = fill_color;
	area.border_color = border_color;
	if (game->bitmap_8bpp != 0u)
	{
		address = video_pixel_at(game->bitmap_address, point_x, point_y);
		if (fill_blocked(&area, video_bitmap_read8(address)))
			return;
		area.fill_pattern = fill_color * 0x1010101u;
		area.window_left = game->bitmap_window_left;
		area.window_right = game->bitmap_window_right;
		flood_fill_run(&area, point_x, address);
		return;
	}
	address = video_pixel_at_4bpp(game->bitmap_address, point_x >> 1, point_y);
	point_pixel = video_bitmap_read8(address);
	if ((point_x & 1) != 0)
		point_pixel >>= 4;
	if (fill_blocked(&area, point_pixel & 0xFu))
		return;
	left_x = flood_run_left_4bpp(&area, &address);
	right_x = flood_run_right_4bpp(&area, right_cursor);
	fill_span_at_point_fill_run(fill_color, left_x, address, right_x);
}

/* Puts two numbers in order. */
static void sort_pair(int16_t *low, int16_t *high)
{
	const int16_t swapped = *low;

	if (*high < swapped)
	{
		*low = *high;
		*high = swapped;
	}
}

/* Unused: meant to save the rectangle left, top to right, bottom of the bitmap (corners sorted) into
   buffer: a saved_bitmap_rect header (width in bits, * 8 at 8 bpp, * 4 kept to a byte at 4 bpp, and
   rows), then each row. The original's row copy is an invalid instruction: the game stops
   on the first row. */
void save_bitmap_rect(int16_t left, int16_t top, int16_t right, int16_t bottom, struct saved_bitmap_rect *buffer)
{
	uint32_t width = 0;

	sort_pair(&left, &right);
	sort_pair(&top, &bottom);
	width = right - left + 1;
	if (game->bitmap_8bpp != 0u)
		width *= 8u;
	else
		width = (width & ~0xFFu) | ((width * 4u) & 0xFFu);
	buffer->row_bits = width;
	buffer->rows = bottom - top + 1;
	broken_code(__func__);
}

/* Unused: meant to copy a save_bitmap_rect buffer back onto the bitmap row by row, from its
   saved_bitmap_rect header (row_bits, rows); the original's row copy is an invalid instruction: the
   game stops on the first row. */
void draw_saved_bitmap_rect(struct saved_bitmap_rect *buffer)
{
	(void)buffer;
	broken_code(__func__);
}

/* Returns where point x, y is outside the drawing window (its OUTCODE bits, 0 inside). */
uint32_t get_point_outcode(int16_t x, int16_t y)
{
	uint32_t outcode = 0;

	if (x < game->bitmap_window_left)
		outcode |= OUTCODE_LEFT;
	if (game->bitmap_window_right < x)
		outcode |= OUTCODE_RIGHT;
	if (y < game->bitmap_window_top)
		outcode |= OUTCODE_ABOVE;
	if (game->bitmap_window_bottom < y)
		outcode |= OUTCODE_BELOW;
	return outcode;
}

/* Moves the line's start dx along x: start_x += dx and start_y += (end_y - start_y) * dx / (end_x -
   start_x), start_y kept when the line is vertical; unclipped_y gets start_y before the move. */
static void clip_line_at_x(uint32_t end_x, uint32_t end_y, uint32_t dx, uint32_t *start_x, uint32_t *start_y, uint32_t *unclipped_y)
{
	const uint32_t line_dx = end_x - *start_x;
	const uint32_t dy_scaled = (end_y - *start_y) * dx;

	*unclipped_y = *start_y;
	*start_x += dx;
	if (line_dx != 0u)
		*start_y += divide_s32(dy_scaled, line_dx);
}

/* Moves the line's start dy along y: start_y += dy and start_x += (end_x - start_x) * dy / (end_y -
   start_y), start_x kept when the line is level; unclipped_y gets start_y before the move. */
static void clip_line_at_y(uint32_t end_x, uint32_t end_y, uint32_t dy, uint32_t *start_x, uint32_t *start_y, uint32_t *unclipped_y)
{
	const uint32_t line_dy = end_y - *start_y;
	const uint32_t dx_scaled = (end_x - *start_x) * dy;

	*unclipped_y = *start_y;
	*start_y += dy;
	if (line_dy != 0u)
		*start_x += divide_s32(dx_scaled, line_dy);
}

/* Moves the line's start onto the window edge its outcode names: top or bottom when a corner code also has
   left or right. Nothing when the start is inside, or its code has both left and right. */
static void clip_line_start(uint32_t outcode, uint32_t end_x, uint32_t end_y, uint32_t *start_x, uint32_t *start_y, uint32_t *unclipped_y)
{
	switch (outcode)
	{
	case OUTCODE_LEFT:
		clip_line_at_x(end_x, end_y, game->bitmap_window_left - *start_x, start_x, start_y, unclipped_y);
		break;
	case OUTCODE_RIGHT:
		clip_line_at_x(end_x, end_y, game->bitmap_window_right - *start_x, start_x, start_y, unclipped_y);
		break;
	case OUTCODE_ABOVE:
	case OUTCODE_ABOVE | OUTCODE_LEFT:
	case OUTCODE_ABOVE | OUTCODE_RIGHT:
		clip_line_at_y(end_x, end_y, game->bitmap_window_top - *start_y, start_x, start_y, unclipped_y);
		break;
	case OUTCODE_BELOW:
	case OUTCODE_BELOW | OUTCODE_LEFT:
	case OUTCODE_BELOW | OUTCODE_RIGHT:
		clip_line_at_y(end_x, end_y, game->bitmap_window_bottom - *start_y, start_x, start_y, unclipped_y);
		break;
	}
}

/* Clips a line to the drawing window: moves its start onto the edge outcode names, then swaps the ends and
   does the same with end_outcode, so the line comes back with its ends swapped; unclipped_y gets the last
   moved end's y from before the move, and is left alone when no end moves. */
void clip_line_to_window(uint32_t outcode, uint32_t end_outcode, uint32_t *start_x, uint32_t *start_y, uint32_t *end_x, uint32_t *end_y, uint32_t *unclipped_y)
{
	uint32_t swapped = 0;

	clip_line_start(outcode, *end_x, *end_y, start_x, start_y, unclipped_y);
	swapped = *start_x;
	*start_x = *end_x;
	*end_x = swapped;
	swapped = *start_y;
	*start_y = *end_y;
	*end_y = swapped;
	clip_line_start(end_outcode, *end_x, *end_y, start_x, start_y, unclipped_y);
}

/* Sorts the rectangle left, top, right, bottom and clips it to the drawing window: returns all four
   outcode bits less one for each edge moved, or 0 when it lies wholly outside (the rectangle is then left as
   given). One that sticks out on all four sides also gives 0 (the original's bug). */
uint32_t clip_rect_to_window(uint32_t *rect_left, uint32_t *rect_top, uint32_t *rect_right, uint32_t *rect_bottom)
{
	int16_t left = *rect_left, top = *rect_top, right = *rect_right, bottom = *rect_bottom;
	uint32_t unmoved_edges = OUTCODE_LEFT | OUTCODE_RIGHT | OUTCODE_ABOVE | OUTCODE_BELOW;

	sort_pair(&left, &right);
	sort_pair(&top, &bottom);
	/* left and top are tested unsigned: a rectangle starting at a negative x or y counts as outside (the
	   original's bug) */
	if (game->bitmap_window_right < (uint16_t)left || right < game->bitmap_window_left
		|| game->bitmap_window_bottom < (uint16_t)top || bottom < game->bitmap_window_top)
		return 0u;
	if (left < game->bitmap_window_left)
	{
		left = game->bitmap_window_left;
		unmoved_edges &= ~OUTCODE_LEFT;
	}
	if (game->bitmap_window_right < right)
	{
		right = game->bitmap_window_right;
		unmoved_edges &= ~OUTCODE_RIGHT;
	}
	if (top < game->bitmap_window_top)
	{
		top = game->bitmap_window_top;
		unmoved_edges &= ~OUTCODE_ABOVE;
	}
	if (game->bitmap_window_bottom < bottom)
	{
		bottom = game->bitmap_window_bottom;
		unmoved_edges &= ~OUTCODE_BELOW;
	}
	*rect_left = left;
	*rect_top = top;
	*rect_right = right;
	*rect_bottom = bottom;
	return unmoved_edges;
}
