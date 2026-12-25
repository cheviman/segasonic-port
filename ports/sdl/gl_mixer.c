/**
 *    Name:        gl_mixer.c
 *    Description: the picture of each frame drawn on the GPU (gl_mixer.h)
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    OutRunners' port's mixer (its ports/sdl/gl_mixer.c) over this game's native video: shaders of GLSL ES 3.00 (OpenGL
 *    ES 3) and 1.30 (OpenGL 3) that read integer textures and work out each pixel as runtime/src/video_draw.c does, in
 *    integers. Three steps a frame:
 *      - each layer the mixing takes (the planes, the text, the bitmap) into a slice of its own, from a record a row,
 *        the tile memory's words and the tiles' pens; one that is as it was the last time stays as it is
 *      - the sprites of the list shown into one of two buffers, each a rectangle of two triangles whose pixels work out
 *        their pen as draw_sprite_row does (the zoom's steps, the words up to an end code, the clips), in the list's
 *        order (a GPU writes a draw's triangles in order). A shadow, which clears the top bit of what is under it,
 *        writes a second plane instead, and the mixing clears the bit where it is set
 *      - the mixing, into the window's texture through a framebuffer
 *
 *    The game's calls only write down what the frame is (gl_mixer_sprites, gl_mixer_frame: the state may move on before
 *    the port shows it); gl_mixer_draw does the GPU's work. What was written down is enough for video_draw.c to draw
 *    that frame too (gl_mixer_cpu_frame), so the CPU can take over at any frame without losing one.
 *
 *    What a Raspberry Pi 4's GPU pays for, measured there with OutRunners (its issue 86), and is not asked for here:
 *      - to wait: its driver has a texture's upload wait until the GPU is through with every draw that reads it, so what
 *        goes up goes into the next of its texture's TURNS (next_texture), one no draw is reading, and all of a frame's
 *        rows go up before its layers are drawn
 *      - to draw nothing: a layer's rows with nothing in them are not drawn, and a layer with none is taken out of the
 *        lists the mixing goes down
 *      - to choose: a shader with a way for everything is long, and one too long runs half as many pixels at a time
 *        there; the mixing, the layers and the sprites have each programs for what nearly every pixel is, and one with
 *        everything, for the rest
 *
 *    Its textures, all arrays of 2D on units 1 to 12 (SDL's renderer draws with unit 0):
 *      layers     R16UI, 464 x 224 (a frame's 416 columns, and the sprites' 48 more at the left): 0-5 the text, the planes
 *                 and the bitmap; 6 and 7 the sprites' buffers
 *      shadows    R8UI, 464 x 224: the sprites' buffers' pixels a shadow was drawn over last
 *      rows       RG16UI, a frame's rows: the layers empty there, a bit each; the backdrop's colour there
 *      colours    R16UI, 128 x 128: the palette
 *      orders     RGBA16UI, 9 x 16: the sprite groups' lists of layers (the palette base; the sprite groups it blends
 *                 with; blend | offsets << 8 | shift << 10; the layer), and in the ninth the list's layers alone, 3 bits
 *                 each, four a word (the short programs' in an order of their own: put_orders)
 *      cells      R16UI, 256 x 256: the tile memory's words; the second slice, where a port gives cells of its own, the
 *                 planes' cells with them
 *      tiles      R8UI, 2048 x 2048: the tiles' pens, 128 x 128 tiles of 16 x 16 a slice
 *      records    RGBA32UI, a row of each layer's records (put_records)
 *      runs       R16UI, 16 x 224: each layer's rows' runs
 *      sprite_rom R32UI, 2048 x 2048: the sprites' graphics, four banks of 1M words a slice, then for each word how many
 *                 there are from it to the first that ends a row, itself 0 (a byte for 4 bits a pen, one for 8; two words
 *                 a texel): a sprite's pixel reads it once, not every word before its own in the row
 *      sprite_ram R32UI, 256 x 128: the sprite list's memory, where sprites took their graphics from it
 *      sprites    RGBA32UI, 256 x 256: the sprites of a list, 32 a row of 8 texels each
 *      overlay    R32UI, a frame's size: the picture over the frame, its pixels 0xAARRGGBB (alpha 0: transparent)
 */
#include "gl_mixer.h"
#include "gl_functions.h"

#include "video/frame.h"
#include "video/native.h"
#include "video/picture.h"
#include "video/port_picture.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH  PICTURE_MAX_WIDTH
#define HEIGHT PICTURE_HEIGHT

/* The sprites' buffers have room at the left for the wider picture's side, as video_draw.c's: a sprite's columns are the
   original's picture's, whose first is this one */
#define SPRITES_LEFT   PICTURE_WIDE_SIDE
#define SPRITES_WIDTH  (SPRITES_LEFT + WIDTH)

#define ATTRIBUTE_CORNER 0    /* (a corner, -1 to 1, and a sprite's number: the only vertex attribute) */

#define LAYERS          VIDEO_MIX_SPRITES    /* the layers drawn from records: the text, the planes, the bitmap */
#define TILE_WORDS      0x10000
#define TILE_PAGES      128                  /* of 512 words */
#define PAGE_WORDS      512
#define CHARACTERS      4096                 /* the text's, 16 words each */

enum { SLICE_SPRITES = LAYERS, SPRITE_BUFFERS = 2, LAYER_SLICES = SLICE_SPRITES + SPRITE_BUFFERS };
enum { TEXTURE_LAYERS, TEXTURE_SHADOWS, TEXTURE_ROWS, TEXTURE_COLOURS, TEXTURE_ORDERS, TEXTURE_CELLS, TEXTURE_TILES,
	TEXTURE_RECORDS, TEXTURE_RUNS, TEXTURE_SPRITE_ROM, TEXTURE_SPRITE_RAM, TEXTURE_SPRITES, TEXTURE_OVERLAY, TEXTURES };
#define UNIT_OF(texture) (1 + (texture))     /* (OpenGL ES 3 has 16 at the least) */
enum { TURNS = 6 };    /* (OutRunners' two screens and a GPU two frames behind; here room for five) */
enum { ORDER_WIDTH = VIDEO_MIX_LAYERS + 1 };
enum { ROM_SIDE = 2048, ROM_SLICE = ROM_SIDE * ROM_SIDE, SPRITES_ACROSS = 32,
	SPRITE_ROWS = VIDEO_LIST_ENTRIES / SPRITES_ACROSS };
enum { TILES_ACROSS = 128, TILES_SLICE = TILES_ACROSS * TILES_ACROSS, TILES_SIDE = TILES_ACROSS * 16,
	TILES_NAMED = 0x8000 };    /* (a cell's 13 bits of tile and its bank's 2) */

/* A row's record (put_records): x, y and z by kind, w the kind and these */
enum { ROW_TEXT = 1, ROW_PLANE = 2, ROW_BITMAP = 3 };
#define ROW_KIND          15u
#define ROW_FIRST_DRAWN   16u            /* its first run is drawn */
#define ROW_BITS8         32u
#define ROW_WHOLE         0x80000000u    /* one run, over all the row */

/* A sprite's words, eight texels */
enum
{
	SPRITE_X, SPRITE_X_END, SPRITE_Y, SPRITE_Y_END,
	SPRITE_X_ZOOM, SPRITE_Y_ZOOM, SPRITE_ADDRESS, SPRITE_BANK,
	SPRITE_SOURCE_WIDTH, SPRITE_FLAGS, SPRITE_END_PEN, SPRITE_COLOUR,
	SPRITE_TRANSPARENT, SPRITE_INSIDE = SPRITE_TRANSPARENT + 2,    /* (one unused; left, right, top, bottom) */
	SPRITE_OUTSIDE = SPRITE_INSIDE + 4,
	SPRITE_TABLE = SPRITE_OUTSIDE + 4,    /* 16 entries, two a word */
	SPRITE_WORDS = 32
};
#define SPRITE_LEFTWARDS  1u
#define SPRITE_UPWARDS    2u
#define SPRITE_BITS8      4u
#define SPRITE_INDIRECT   8u
#define SPRITE_SHADOW     16u
#define SPRITE_FROM_RAM   32u

/* ---- the shaders ---- */

/* What the shaders multiply that is no power of two. On the Switch (SLOW_PRODUCTS) with floating point: devkitPro's
   Mesa makes a product of whole numbers an instruction (IMUL) that the emulator Eden does not have (OutRunners' issue
   81). Exact: 'a' has 13 bits at the most and goes with 11 of b's at a time, so that no part passes a float's 24, and
   the parts add up in 32 bits as the product does */
#define PRODUCTS \
	"#ifdef SLOW_PRODUCTS\n" \
	"uint times(uint a, uint b)\n" \
	"{\n" \
	"	float f = float(a);\n" \
	"	return uint(f * float(b & 2047u)) + (uint(f * float((b >> 11u) & 2047u)) << 11u)\n" \
	"		+ (uint(f * float(b >> 22u)) << 22u);\n" \
	"}\n" \
	"ivec3 scaled(ivec3 a, int b)\n" \
	"{\n" \
	"	return ivec3(vec3(a) * float(b));\n" \
	"}\n" \
	"#else\n" \
	"uint times(uint a, uint b)\n" \
	"{\n" \
	"	return a * b;\n" \
	"}\n" \
	"ivec3 scaled(ivec3 a, int b)\n" \
	"{\n" \
	"	return a * b;\n" \
	"}\n" \
	"#endif\n"

static const char vertex_source[] =
	"in vec2 corner;\n"
	"void main()\n"
	"{\n"
	"	gl_Position = vec4(corner, 0.0, 1.0);\n"
	"}\n";

/* video_draw.c's top_layer, palette_color and mix_frame, a pixel at a time: 'place' is the frame's rectangle's corner in
   the texture (its first row at the texture's row 'place.y': a framebuffer's rows go up from its first), 'first' the
   frame's column at its left. LAYERS_READ (a short program): no layer blends, and there are no more than those (put_orders) */
static const char mixer_source[] =
	PRODUCTS
	"uniform usampler2DArray layers;\n"
	"uniform usampler2DArray shadows;\n"
	"uniform int sprite_buffer;\n"    /* the buffer shown: its slice of the shadows, 6 more of the layers */
	"uniform int sprites_first;\n"    /* its column at the frame's left, and the frame's column its screen ends at */
	"uniform int sprites_end;\n"
	"uniform usampler2DArray rows;\n"
	"uniform usampler2DArray colours;\n"
	"uniform usampler2DArray orders;\n"
	"uniform ivec2 place;\n"
	"uniform int first;\n"
	"uniform int last_column;\n"
	"uniform ivec2 flips;\n"
	"uniform int group_shift;\n"
	"uniform int group_mask;\n"
	"uniform int shadow_mask;\n"
	"uniform int sprite_bits;\n"
	"uniform int shadow_pen;\n"
	"uniform int blend_factor;\n"
	"uniform ivec3 offsets[3];\n"
	"uniform int swap_red_blue;\n"
	"out vec4 colour;\n"
	"int x;\n"
	"int y;\n"
	"int sprite_pixel;\n"
	"int group;\n"
	"uvec4 entry_at(int k)\n"
	"{\n"
	"	return texelFetch(orders, ivec3(k, group, 0), 0);\n"
	"}\n"
	/* the sprites' pixel here, and its group */
	"void read_sprite()\n"
	"{\n"
	"	int column = flips.x != 0 ? last_column - x : x;\n"
	"	ivec3 at = ivec3(sprites_first + column, flips.y != 0 ? 223 - y : y, 6 + sprite_buffer);\n"
	"	sprite_pixel = int(texelFetch(layers, at, 0).r);\n"
	"	if (texelFetch(shadows, ivec3(at.xy, sprite_buffer), 0).r != 0u)\n"
	"		sprite_pixel &= 0x7fff;\n"
	"	if (column >= sprites_end)\n"
	"		sprite_pixel = 0xffff;\n"
	"	group = (sprite_pixel >> group_shift) & group_mask;\n"
	"}\n"
	"int colour_of(uvec4 entry, int pixel)\n"
	"{\n"
	"	int index = (int(entry.x) + ((pixel >> int((entry.z >> 10u) & 3u)) & 0xfff0) + (pixel & 0x0f)) & 0x3fff;\n"
	"	return int(texelFetch(colours, ivec3(index & 127, index >> 7, 0), 0).r);\n"
	"}\n"
	"ivec3 channels(uvec4 entry, int pixel)\n"
	"{\n"
	"	int value = colour_of(entry, pixel);\n"
	"	return ivec3(value & 31, (value >> 5) & 31, (value >> 10) & 31) + offsets[int((entry.z >> 8u) & 3u)];\n"
	"}\n"
	"void show(ivec3 rgb)\n"
	"{\n"
	"	vec3 shown = vec3(clamp(rgb, 0, 31) * 8) / 255.0;\n"
	"	colour = vec4(swap_red_blue != 0 ? shown.bgr : shown, 1.0);\n"
	"}\n"
	"#ifdef LAYERS_READ\n"
	/* the list's layers without the sprites, down to the LAYERS_READ-th: read all at once, and the first with something
	   here taken; then the sprites, over it when no more layers than 'above' are over them (put_orders: the layers'
	   entries, the backdrop's, the sprites') */
	"void main()\n"
	"{\n"
	"	ivec2 at = ivec2(gl_FragCoord.xy) - place;\n"
	"	x = first + at.x;\n"
	"	y = at.y;\n"
	"	read_sprite();\n"
	"	uvec4 row = texelFetch(rows, ivec3(y, 0, 0), 0);\n"
	"	uvec4 list = entry_at(8);\n"
	"	int order = int(list.x) | int(list.y) << 12;\n"
	"	int above = int(list.z);\n"
	"	int pixel = int(row.g & 0x1fffu);\n"
	"	int number = LAYERS_READ;\n"
	"	int shadow = 0;\n"
	"	for (int k = LAYERS_READ - 1; k >= 0; k--)\n"
	"	{\n"
	/* (three times k as a sum: a product of whole numbers is what the Switch's shaders go without, SLOW_PRODUCTS) */
	"		int index = (order >> (k + k + k)) & 7;\n"
	"		int here = int(texelFetch(layers, ivec3(x, y, index), 0).r) & 0x1fff;\n"
	"		if (((int(row.r) >> index) & 1) != 0)\n"
	"			here = 0;\n"
	"		number = here != 0 ? k : number;\n"
	"		pixel = here != 0 ? here : pixel;\n"
	"	}\n"
	"	int sprite = sprite_pixel & sprite_bits;\n"
	"	bool seen = (sprite_pixel & 0x7fff) != 0x7fff;\n"
	"	bool shades = seen && (sprite & 0x7ffe) == shadow_pen;\n"
	"	if (number >= above)\n"
	"	{\n"
	"		shadow = shades ? 1 : ~sprite_pixel & shadow_mask;\n"
	"		number = seen && !shades ? LAYERS_READ + 1 : number;\n"
	"		pixel = seen && !shades ? sprite : pixel;\n"
	"	}\n"
	"	ivec3 rgb = channels(entry_at(number), pixel);\n"
	"	if (shadow != 0)\n"
	"		rgb = rgb >> 1;\n"
	"	show(rgb);\n"
	"}\n"
	"#else\n"
	"int empty_here;\n"    /* the layers empty in this row, a bit each, and the group's layers, 3 bits each: read once */
	"int order_here;\n"
	"int backdrop;\n"
	/* the first layer down the group's list from 'start' that is not transparent here; the backdrop always is */
	"int top_layer(int start, out int pixel, inout int shadow)\n"
	"{\n"
	"	pixel = 0;\n"
	"	int order = order_here >> (start + start + start);\n"
	"	for (int k = start; k < 8; k++, order >>= 3)\n"
	"	{\n"
	"		int index = order & 7;\n"
	"		if (index == 7)\n"
	"		{\n"
	"			pixel = backdrop;\n"
	"			return k;\n"
	"		}\n"
	"		if (index != 6)\n"
	"		{\n"
	"			if (((empty_here >> index) & 1) != 0)\n"
	"				continue;\n"
	"			pixel = int(texelFetch(layers, ivec3(x, y, index), 0).r) & 0x1fff;\n"
	"			if (pixel != 0)\n"
	"				return k;\n"
	"			continue;\n"
	"		}\n"
	"		pixel = sprite_pixel;\n"
	"		shadow = ~sprite_pixel & shadow_mask;\n"
	"		if ((sprite_pixel & 0x7fff) != 0x7fff)\n"
	"		{\n"
	"			pixel = sprite_pixel & sprite_bits;\n"
	"			if ((pixel & 0x7ffe) != shadow_pen)\n"
	"				return k;\n"
	"			shadow = 1;\n"
	"		}\n"
	"	}\n"
	"	return 7;\n"
	"}\n"
	"void main()\n"
	"{\n"
	"	ivec2 at = ivec2(gl_FragCoord.xy) - place;\n"
	"	x = first + at.x;\n"
	"	y = at.y;\n"
	"	read_sprite();\n"
	"	uvec4 row = texelFetch(rows, ivec3(y, 0, 0), 0);\n"
	"	empty_here = int(row.r);\n"
	"	backdrop = int(row.g & 0x1fffu);\n"
	"	uvec4 list = entry_at(8);\n"
	"	order_here = int(list.x) | int(list.y) << 12;\n"
	"	int shadow = 0;\n"
	"	int pixel;\n"
	"	int k = top_layer(0, pixel, shadow);\n"
	"	uvec4 top = entry_at(k);\n"
	"	ivec3 rgb = channels(top, pixel);\n"
	"	int blend = int(top.z & 255u);\n"
	"	if (blend != 0)\n"
	"	{\n"
	"		int below;\n"
	"		uvec4 second = entry_at(top_layer(k + 1, below, shadow));\n"
	"		if (((blend >> int(second.w)) & 1) != 0 && (second.w != 6u || ((int(top.y) >> group) & 1) != 0))\n"
	"			rgb = (scaled(rgb, 7 - blend_factor) + scaled(channels(second, below), blend_factor + 1)) >> 3;\n"
	"	}\n"
	"	if (shadow != 0)\n"
	"		rgb = rgb >> 1;\n"
	"	show(rgb);\n"
	"}\n"
	"#endif\n";

/* The display off: a black frame */
static const char black_source[] =
	"out vec4 colour;\n"
	"void main()\n"
	"{\n"
	"	colour = vec4(0.0, 0.0, 0.0, 1.0);\n"
	"}\n";

/* video_draw.c's draw_row and its pixel sources (zoomed_pixel, scrolled_pixel, text_pixel, bitmap_pixel, page_pixel), a
   pixel at a time, from the row's record and runs in the layer's slice. 'planes' is the cells' slice the planes read.
   PLAIN: a plane's rows of one run, drawn all along */
static const char layer_source[] =
	PRODUCTS
	"uniform usampler2DArray cells;\n"
	"uniform usampler2DArray tiles;\n"
	"uniform usampler2DArray records;\n"
	"uniform usampler2DArray runs;\n"
	"uniform int slice;\n"
	"uniform int planes;\n"
	"uniform int right;\n"
	"out uvec4 result;\n"
	"uint word_in(int from, uint index)\n"
	"{\n"
	"	return texelFetch(cells, ivec3(int(index & 255u), int((index >> 8u) & 255u), from), 0).r;\n"
	"}\n"
	"uint word_at(uint index)\n"
	"{\n"
	"	return word_in(0, index);\n"
	"}\n"
	/* (the byte at an even place a word's low one) */
	"uint byte_at(uint place)\n"
	"{\n"
	"	uint word = word_at(place >> 1u);\n"
	"	return (place & 1u) != 0u ? word >> 8u : word & 255u;\n"
	"}\n"
	/* a plane's: x the source's column at the screen's first, y its step, 32 bits of it; z the pages of the row's half
	   (left, right << 7), the tiles' bank << 14, the row in the page << 16, the bits under the column's whole << 24 */
	"uint plane_pixel(uvec4 record, uint x)\n"
	"{\n"
	"	uint source = (record.x + times(x, record.y)) >> (record.z >> 24u);\n"
	"	uint page = (record.z >> ((source & 512u) != 0u ? 7u : 0u)) & 127u;\n"
	"	uint y = (record.z >> 16u) & 255u;\n"
	"	uint cell = word_in(planes, page << 9u | (y >> 4u) << 5u | ((source >> 4u) & 31u));\n"
	"	uint tile = ((record.z >> 14u) & 3u) << 13u | (cell & 0x1fffu);\n"
	"	uint column = (cell & 0x4000u) != 0u ? 15u - (source & 15u) : source & 15u;\n"
	"	uint line = (cell & 0x8000u) != 0u ? 15u - (y & 15u) : y & 15u;\n"
	"	uint pen = texelFetch(tiles, ivec3(int((tile & 127u) << 4u | column),\n"
	"		int(((tile >> 7u) & 127u) << 4u | line), int(tile >> 14u)), 0).r;\n"
	"	return pen != 0u ? ((cell >> 4u) & 0x1ffu) << 4u | pen : 0u;\n"
	"}\n"
	"uint text_pixel(uint page, uint font_bank, uint y, uint x)\n"
	"{\n"
	"	uint cell = word_at(page << 11u | (y >> 3u) << 6u | (x >> 3u));\n"
	"	uint character = font_bank << 9u | (cell & 0x1ffu);\n"
	"	uint value = byte_at(character << 5u | (y & 7u) << 2u | (x & 7u) >> 1u);\n"
	"	uint pen = (x & 1u) != 0u ? value & 15u : value >> 4u;\n"
	"	return pen != 0u ? ((cell >> 9u) & 0x7fu) << 4u | pen : 0u;\n"
	"}\n"
	"void main()\n"
	"{\n"
	"	int x = int(gl_FragCoord.x);\n"
	"	int y = int(gl_FragCoord.y);\n"
	"	uvec4 record = texelFetch(records, ivec3(y, 0, slice), 0);\n"
	"	uint pixel = 0u;\n"
	"#ifdef PLAIN\n"
	"	pixel = plane_pixel(record, uint(x));\n"
	"#else\n"
	"	uint kind = record.w & 15u;\n"
	"	if (kind == 1u)\n"
	"	{\n"
	/* the text's: x its page << 4 | its font's bank, y whether it is turned, z the columns it leaves at each side */
	"		int column = x - int(record.z);\n"
	"		if (column >= 0 && x + int(record.z) <= right)\n"
	"			pixel = record.y != 0u ? text_pixel(record.x >> 4u, record.x & 15u, uint(255 - y), uint(511 - column))\n"
	"				: text_pixel(record.x >> 4u, record.x & 15u, uint(y), uint(column));\n"
	"	}\n"
	"	else\n"
	"	{\n"
	/* the last run over the column says whether it is drawn: the runs alternate from the record's first */
	"		bool drawn = (record.w & 16u) != 0u;\n"
	"		bool shown = drawn;\n"
	"		if ((record.w & 0x80000000u) == 0u)\n"
	"		{\n"
	"			int from = int(texelFetch(runs, ivec3(0, y, slice), 0).r);\n"
	"			shown = false;\n"
	"			for (int k = 1; k < 16; k++)\n"
	"			{\n"
	"				int to = int(texelFetch(runs, ivec3(k, y, slice), 0).r);\n"
	"				if (x >= from && x < to)\n"
	"					shown = drawn;\n"
	"				if (to > right)\n"
	"					break;\n"
	"				drawn = !drawn;\n"
	"				from = to;\n"
	"			}\n"
	"		}\n"
	"		if (shown && kind == 2u)\n"
	"			pixel = plane_pixel(record, uint(x));\n"
	"		else if (shown)\n"
	"		{\n"
	/* the bitmap's: x the row's first byte (8 bits a pixel) or word (4), y the scroll, z the colour */
	"			uint column = (uint(x) + record.y) & 511u;\n"
	"			uint value;\n"
	"			if ((record.w & 32u) != 0u)\n"
	"			{\n"
	"				value = byte_at(record.x + column) + record.z;\n"
	"				pixel = (value & 255u) != 0u ? value : 0u;\n"
	"			}\n"
	"			else\n"
	"			{\n"
	"				value = ((word_at(record.x + (column >> 2u)) >> (4u * (column & 3u))) & 15u) + record.z;\n"
	"				pixel = (value & 15u) != 0u ? value : 0u;\n"
	"			}\n"
	"		}\n"
	"	}\n"
	"#endif\n"
	"	result = uvec4(pixel & 0xffffu, 0u, 0u, 0u);\n"
	"}\n";
/* A sprite's rectangle: its corners (x and y from -1 to 1) and its number in the sprites' texture; its words
   (SPRITE_X...) handed to its pixels */
static const char sprite_vertex_source[] =
	"in vec3 corner;\n"
	"uniform usampler2DArray sprites;\n"
	"flat out uvec4 r0, r1, r2, r3, r4, r5, r6, r7;\n"
	"void main()\n"
	"{\n"
	"	int number = int(corner.z);\n"
	"	ivec3 at = ivec3((number & 31) * 8, number >> 5, 0);\n"
	"	r0 = texelFetch(sprites, at, 0);\n"
	"	r1 = texelFetch(sprites, at + ivec3(1, 0, 0), 0);\n"
	"	r2 = texelFetch(sprites, at + ivec3(2, 0, 0), 0);\n"
	"	r3 = texelFetch(sprites, at + ivec3(3, 0, 0), 0);\n"
	"	r4 = texelFetch(sprites, at + ivec3(4, 0, 0), 0);\n"
	"	r5 = texelFetch(sprites, at + ivec3(5, 0, 0), 0);\n"
	"	r6 = texelFetch(sprites, at + ivec3(6, 0, 0), 0);\n"
	"	r7 = texelFetch(sprites, at + ivec3(7, 0, 0), 0);\n"
	"	gl_Position = vec4(corner.xy, 0.0, 1.0);\n"
	"}\n";

/* video_draw.c's draw_sprite_row and put_sprite_pixel, a pixel at a time: the pixel's column and row in the sprite, the
   pen the zoom's steps take there, the words before it read for an end code, then the pen's pixel into the buffer and
   whether it is a shadow. The words: r0 x, x_end, y, y_end; r1 the zooms, the address, the bank; r2 the source's width,
   the flags, the end pen, the colour; r3 the transparent bits, one unused, the inside clip's left and right; r4 its top
   and bottom, the outside one's left and right; r5 its top and bottom, then the table's 16 entries to r7.y, two a word.
   BITS8 and INDIRECT: the ROM's graphics alone, of 8 bits a pen or 4, through the table or not (build_sprites) */
static const char sprite_source[] =
	"#ifdef GL_ES\n"
	"#define OUTPUT(n) layout(location = n) out\n"
	"#else\n"
	"#define OUTPUT(n) out\n"
	"#endif\n"
	PRODUCTS
	"uniform usampler2DArray sprite_rom;\n"
	"uniform usampler2DArray sprite_ram;\n"
	"uniform int ram_slice;\n"
	"uniform int ends_slice;\n"
	"flat in uvec4 r0, r1, r2, r3, r4, r5, r6, r7;\n"
	"OUTPUT(0) uvec4 pixel_out;\n"
	"OUTPUT(1) uvec4 shadow_out;\n"
	"int signed_word(uint value)\n"
	"{\n"
	"	return value >= 0x80000000u ? -int(~value) - 1 : int(value);\n"
	"}\n"
	"uint graphics(bool from_ram, uint bank, uint index)\n"
	"{\n"
	"	if (from_ram)\n"
	"	{\n"
	"		index &= 0x7fffu;\n"
	"		return texelFetch(sprite_ram, ivec3(int(index & 255u), int(index >> 8u), ram_slice), 0).r;\n"
	"	}\n"
	"	uint place = (bank << 20u) | (index & 0xfffffu);\n"
	"	return texelFetch(sprite_rom, ivec3(int(place & 2047u), int((place >> 11u) & 2047u), int(place >> 22u)), 0).r;\n"
	"}\n"
	/* a ROM word's count to the first that ends a row (upload_sprite_rom) */
	"uint words_to_end(uint bank, uint index, bool bits8)\n"
	"{\n"
	"	uint place = (bank << 20u) | (index & 0xfffffu);\n"
	"	uint half_place = place >> 1u;\n"
	"	uint counts = texelFetch(sprite_rom, ivec3(int(half_place & 2047u), int((half_place >> 11u) & 2047u),\n"
	"		ends_slice + int(half_place >> 22u)), 0).r;\n"
	"	return (counts >> ((place & 1u) * 16u + (bits8 ? 8u : 0u))) & 255u;\n"
	"}\n"
	"uint table_entry(uint entry)\n"
	"{\n"
	"	uint word_number = entry >> 1u;\n"
	"	uvec4 words = word_number < 2u ? uvec4(r5.zw, 0u, 0u) : (word_number < 6u ? r6 : uvec4(r7.xy, 0u, 0u));\n"
	"	uint place = word_number < 2u ? word_number : (word_number < 6u ? word_number - 2u : word_number - 6u);\n"
	"	uint word = place == 0u ? words.x : (place == 1u ? words.y : (place == 2u ? words.z : words.w));\n"
	"	return (word >> (16u * (entry & 1u))) & 0xffffu;\n"
	"}\n"
	"void main()\n"
	"{\n"
	"	int x = int(gl_FragCoord.x) - SPRITES_LEFT;\n"
	"	int y = int(gl_FragCoord.y);\n"
	"	uint flags = r2.y;\n"
	"	bool leftwards = (flags & 1u) != 0u;\n"
	"	bool upwards = (flags & 2u) != 0u;\n"
	"#ifdef BITS8\n"
	"	const bool bits8 = BITS8;\n"
	"	const bool indirect = INDIRECT;\n"
	"	const bool from_ram = false;\n"
	"#else\n"
	"	bool bits8 = (flags & 4u) != 0u;\n"
	"	bool indirect = (flags & 8u) != 0u;\n"
	"	bool from_ram = (flags & 32u) != 0u;\n"
	"#endif\n"
	"	int first_x = signed_word(r0.x);\n"
	"	int first_y = signed_word(r0.z);\n"
	"	if (x < signed_word(r3.z) || x > signed_word(r3.w) || y < signed_word(r4.x) || y > signed_word(r4.y))\n"
	"		discard;\n"
	"	if (y >= signed_word(r5.x) && y <= signed_word(r5.y) && x >= signed_word(r4.z) && x <= signed_word(r4.w))\n"
	"		discard;\n"
	"	int column = leftwards ? first_x - x : x - first_x;\n"
	"	int row = upwards ? first_y - y : y - first_y;\n"
	"	int columns = leftwards ? first_x - signed_word(r0.y) : signed_word(r0.y) - first_x;\n"
	"	int rows = upwards ? first_y - signed_word(r0.w) : signed_word(r0.w) - first_y;\n"
	"	if (column < 0 || column >= columns || row < 0 || row >= rows)\n"
	"		discard;\n"
	/* the zooms' steps, 16.16, up to the pixel: column * x_zoom >> 16 in 32 bits */
	"	uint steps_across = times(uint(column), r1.x >> 16u) + (times(uint(column), r1.x & 0xffffu) >> 16u);\n"
	"	uint steps_down = times(uint(row), r1.y >> 16u) + (times(uint(row), r1.y & 0xffffu) >> 16u);\n"
	"	uint address = r1.z + times(r2.x, steps_down);\n"
	"	uint bits = bits8 ? 8u : 4u;\n"
	"	uint pens_shift = bits8 ? 2u : 3u;\n"
	"	uint pen_mask = (1u << bits) - 1u;\n"
	"	uint word_number = steps_across >> pens_shift;\n"
	"	uint last_pen = (1u << pens_shift) - 1u;\n"
	"	uint index = steps_across & last_pen;\n"
	"	uint end_pen = r2.z;\n"
	"	if (end_pen != 0u && word_number != 0u)\n"
	"	{\n"
	"		if (!from_ram)\n"
	"		{\n"
	"			if (words_to_end(r1.w, address, bits8) < word_number)\n"
	"				discard;\n"
	"		}\n"
	"		else\n"
	"			for (uint before = 0u; before < word_number; before++)\n"
	"				if ((graphics(from_ram, r1.w, address + before) & pen_mask) == pen_mask)\n"
	"					discard;\n"
	"	}\n"
	"	uint word = graphics(from_ram, r1.w, address + word_number);\n"
	"	uint pen = (word >> (32u - ((index + 1u) << (bits8 ? 3u : 2u)))) & pen_mask;\n"
	"	if (pen == ((index == 0u || index == last_pen) ? end_pen : 0u))\n"
	"		discard;\n"
	"	uint pixel;\n"
	"	if (!indirect)\n"
	"	{\n"
	"		if (pen == 0u)\n"
	"			discard;\n"
	"		pixel = r2.w | pen;\n"
	"	}\n"
	"	else\n"
	"	{\n"
	"		pixel = bits8 ? table_entry(pen >> 4u) | (pen & 15u) : table_entry(pen);\n"
	"		if ((pixel & r3.x) == r3.x)\n"
	"			discard;\n"
	"	}\n"
	"	pixel_out = uvec4(pixel & 0xffffu, 0u, 0u, 0u);\n"
	"	shadow_out = uvec4((flags & 16u) != 0u ? 1u : 0u, 0u, 0u, 0u);\n"
	"}\n";

/* A shadow over every pixel of its rectangle (sprite_covers): nothing to work out */
static const char cover_source[] =
	"#ifdef GL_ES\n"
	"#define OUTPUT(n) layout(location = n) out\n"
	"#else\n"
	"#define OUTPUT(n) out\n"
	"#endif\n"
	"OUTPUT(0) uvec4 pixel_out;\n"
	"OUTPUT(1) uvec4 shadow_out;\n"
	"void main()\n"
	"{\n"
	"	pixel_out = uvec4(0u);\n"
	"	shadow_out = uvec4(1u, 0u, 0u, 0u);\n"
	"}\n";

/* A picture over the frame: its pixels (0xAARRGGBB, the frame's first row at the texture's row 'place.y', as the
   mixer's) where they are not transparent (alpha 0), the frame left as it is under those that are */
static const char overlay_source[] =
	"uniform usampler2DArray overlay;\n"
	"uniform ivec2 place;\n"
	"uniform int swap_red_blue;\n"
	"out vec4 colour;\n"
	"void main()\n"
	"{\n"
	"	uint pixel = texelFetch(overlay, ivec3(ivec2(gl_FragCoord.xy) - place, 0), 0).r;\n"
	"	if ((pixel >> 24u) == 0u)\n"
	"		discard;\n"
	"	vec3 shown = vec3((uvec3(pixel) >> uvec3(16u, 8u, 0u)) & 255u) / 255.0;\n"
	"	colour = vec4(swap_red_blue != 0 ? shown.bgr : shown, 1.0);\n"
	"}\n";

static const GLfloat rectangle_corners[] = { -1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f };

/* ---- what the game's calls write down ---- */

/* A list of sprites as it went out: what the GPU draws of it, and what video_draw.c does (the list's memory and the
   settings it was drawn with) */
typedef struct sprite_list
{
	union video_list_entry entries[VIDEO_LIST_ENTRIES];
	struct video_sprite_settings settings;
	bool wide;           /* the wider picture was on (video_frame_wide) */
	uint32_t (*sprites)[SPRITE_WORDS];
	uint32_t count;
	uint32_t room;
	bool from_ram;       /* a sprite takes its graphics from 'entries' */
} sprite_list;

/* A frame shows the list before the last one that went out (the other of video_draw.c's two buffers), and another may go
   out before the port shows it: the last three are kept, list 'number' (from 1) in number % LISTS */
enum { LISTS = 3 };

/* What a layer was the last time it was drawn: while it is the same, its pixels are */
typedef struct layer_look
{
	bool drawn;
	uint64_t pages[2][TILE_PAGES / 64];    /* the pages it reads, a bit each */
	uint32_t change;                       /* the last of theirs (page_changed) */
	int right;
	uint32_t records[HEIGHT][4];
	uint16_t runs[HEIGHT][16];
	uint16_t empty[HEIGHT];
} layer_look;

static struct
{
	enum gl_mixer_user user;
	struct gl_mixer_counts counts;

	const uint8_t *tiles;
	uint32_t tile_count;
	const uint8_t *sprite_rom;
	uint32_t sprite_rom_words;
	uint32_t sprite_banks;

	sprite_list lists[LISTS];
	uint32_t last_list;       /* the last one's number, 0 none yet */
	int missed;               /* how many more are needed: those from before gl_mixer_open were not kept */
	uint32_t cpu_list;        /* the last one video_draw.c has drawn */

	/* the last frame (gl_mixer_frame) */
	bool taken;
	bool black;
	bool cpu_drawn;           /* video_draw.c has drawn it */
	uint32_t frame_list;      /* the last list then */
	struct video_frame frame;
	int layers;               /* those in the mixing's lists, a bit each */
	bool own_cells;           /* the planes read the second slice of 'words' */
	bool wide;                /* the picture's state then */
	struct video_settings settings;
	struct video_mixer mixer;
	struct video_sprite_settings sprites_shown;
	uint16_t colours[VIDEO_COLOURS];
	uint32_t colours_change;          /* 'change' as they last changed, and each row of 128 */
	uint32_t colours_changed[128];
	/* the tile memory's words, those of the pages the frame reads as it reads them, the others older; the second slice,
	   where the port gives cells of its own, the planes' with them */
	uint16_t words[2][TILE_WORDS];
	uint64_t pages[2][TILE_PAGES / 64];              /* the pages the frame reads, a bit each */
	uint32_t page_changed[2][TILE_PAGES];            /* 'change' as each last changed */
	uint8_t character_lines[CHARACTERS];             /* the lines of a text character with something in them, a bit each */
	uint32_t change;                                 /* counts the frames */
} taken;

/* ---- what the GPU holds ---- */

/* The mixing's programs: with no layer that blends and no more layers than theirs, and with everything */
enum { MIX_PLAIN_4, MIX_PLAIN_6, MIX_ALL, MIXES };
#define TEXT_OF(number) #number
#define DEFINE_NUMBER(name, number) "#define " name " " TEXT_OF(number) "\n"

typedef struct mixer_program
{
	GLuint number;
	GLint place, first, last_column, flips, group_shift, group_mask, shadow_mask, sprite_bits, shadow_pen, blend_factor,
		offsets, swap, sprite_buffer, sprites_first, sprites_end;
} mixer_program;

/* A program for the layers' rows (LAYER_PLAIN: a plane's of one run; LAYER_ALL: any), and for sprites (the ROM's
   graphics of 4 bits a pen, through the table and not, and of 8 through it; SPRITE_ALL any; SPRITE_COVER a shadow over
   all its rectangle) */
enum { LAYER_PLAIN, LAYER_ALL, LAYER_PROGRAMS };
enum { SPRITE_TABLE_4, SPRITE_DIRECT_4, SPRITE_TABLE_8, SPRITE_ALL, SPRITE_COVER, SPRITE_PROGRAMS };

typedef struct layer_program
{
	GLuint number;
	GLint slice, planes, right;
} layer_program;

typedef struct sprite_program
{
	GLuint number;
	GLint ends_slice;
} sprite_program;

static struct
{
	bool tried;
	bool ready;
	bool swap_red_blue;    /* (SDL's GLES 2 keeps an ARGB texture's bytes as RGBA, its own shader swapping them) */
	mixer_program mixers[MIXES];
	layer_program layers[LAYER_PROGRAMS];
	sprite_program sprites[SPRITE_PROGRAMS];
	GLuint black_program;
	GLuint overlay_program;            /* the pictures over the frame's shader (0: not built) */
	GLint overlay_place, overlay_swap;
	GLuint framebuffer;
	GLuint sprite_framebuffer;
	GLuint checked;                    /* the window's texture the framebuffer was found complete with */
	bool slices_checked;               /* the framebuffers found complete with a layer's slice, a sprites' buffer */
	bool sprites_checked;
	void (GL_API *colour_mask)(GLuint number, GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha);

	GLuint textures[TEXTURES];         /* the one drawn with now */
	GLuint turns[TEXTURES][TURNS];     /* those that go up as frames go by: one after another (next_texture) */
	int turn[TEXTURES];
	const uint8_t *tiles_up;           /* the graphics up */
	const uint8_t *sprite_rom_up;
	int rom_slices;                    /* the sprite ROM's slices of words, before those of its rows' ends */
	uint16_t tile_lines[TILES_NAMED];  /* each tile's lines with something in them, a bit each */
	uint32_t cells_up[TURNS][2][TILE_PAGES];    /* 'change' as each page went up */
	uint32_t colours_up[TURNS];
	uint32_t buffer_lists[SPRITE_BUFFERS];      /* the list in each of the sprites' buffers, 0 before any */
	int buffer_screens[SPRITE_BUFFERS];         /* how wide the sprites' screen was for it: 320 or 416 */
	bool buffers_ready;
	layer_look looks[LAYERS];
	uint16_t rows[HEIGHT][2];          /* the layers empty in each row, a bit each; the backdrop's colour there */
	GLfloat *corners;                  /* the sprites' rectangles, 6 corners of x, y and the sprite's number each */
	size_t corner_room;                /* (COVER_PARTS times 18 a sprite: a shadow in parts, leave_outside_clip) */
} gl;

/* ---- the game's calls ---- */

static void take_sprite(const struct video_sprite_draw *sprite, void *context)
{
	sprite_list *const list = (sprite_list *)context;
	uint32_t *words;

	if (!sprite->visible)
		return;
	if (list->count == list->room)
	{
		const uint32_t room = list->room ? 2 * list->room : 512;
		void *const grown = realloc(list->sprites, (size_t)room * sizeof(*list->sprites));

		if (!grown)
			return;    /* (unreachable in practice: 8192 sprites are 1 MB) */
		list->sprites = grown;
		list->room = room;
	}
	words = list->sprites[list->count++];
	words[SPRITE_X] = (uint32_t)sprite->x;
	words[SPRITE_X_END] = (uint32_t)sprite->x_end;
	words[SPRITE_Y] = (uint32_t)sprite->y;
	words[SPRITE_Y_END] = (uint32_t)sprite->y_end;
	words[SPRITE_X_ZOOM] = (uint32_t)sprite->x_zoom;
	words[SPRITE_Y_ZOOM] = (uint32_t)sprite->y_zoom;
	words[SPRITE_ADDRESS] = sprite->address;
	words[SPRITE_BANK] = sprite->bank;
	words[SPRITE_SOURCE_WIDTH] = (uint32_t)sprite->source_width;
	words[SPRITE_FLAGS] = (sprite->x_delta < 0 ? SPRITE_LEFTWARDS : 0) | (sprite->y_delta < 0 ? SPRITE_UPWARDS : 0)
		| (sprite->bits8 ? SPRITE_BITS8 : 0) | (sprite->indirect ? SPRITE_INDIRECT : 0)
		| (sprite->shadow ? SPRITE_SHADOW : 0) | (sprite->from_ram ? SPRITE_FROM_RAM : 0);
	words[SPRITE_END_PEN] = (uint32_t)sprite->end_pen;
	words[SPRITE_COLOUR] = (uint32_t)sprite->color;
	words[SPRITE_TRANSPARENT] = (uint32_t)sprite->transparent_bits;
	words[SPRITE_TRANSPARENT + 1] = 0;
	words[SPRITE_INSIDE] = (uint32_t)sprite->inside.left;
	words[SPRITE_INSIDE + 1] = (uint32_t)sprite->inside.right;
	words[SPRITE_INSIDE + 2] = (uint32_t)sprite->inside.top;
	words[SPRITE_INSIDE + 3] = (uint32_t)sprite->inside.bottom;
	words[SPRITE_OUTSIDE] = (uint32_t)sprite->outside.left;
	words[SPRITE_OUTSIDE + 1] = (uint32_t)sprite->outside.right;
	words[SPRITE_OUTSIDE + 2] = (uint32_t)sprite->outside.top;
	words[SPRITE_OUTSIDE + 3] = (uint32_t)sprite->outside.bottom;
	for (int entry = 0; entry < 16; entry += 2)
		words[SPRITE_TABLE + entry / 2] = sprite->table[entry] | (uint32_t)sprite->table[entry + 1] << 16;
	words[SPRITE_WORDS - 2] = words[SPRITE_WORDS - 1] = 0;
	list->from_ram = list->from_ram || sprite->from_ram;
}

void gl_mixer_sprites(void)
{
	sprite_list *const list = &taken.lists[(taken.last_list + 1) % LISTS];

	if (!gl.ready)
	{
		picture_sprites();
		taken.missed = 2;
		return;
	}
	/* (whoever draws now, so that the other can from any frame on) */
	taken.last_list++;
	memcpy(list->entries, video_state.list, sizeof(list->entries));
	list->settings = video_state.settings.sprites;
	list->wide = video_frame_wide;
	list->count = 0;
	list->from_ram = false;
	video_state.sprites_shown = video_state.settings.sprites;
	video_sprite_list_draws(taken.sprite_banks, take_sprite, list);
	if (taken.user != GL_MIXER_GPU || taken.missed)
	{
		picture_sprites();
		taken.cpu_list = taken.last_list;
	}
	if (taken.missed)
		taken.missed--;
}

static bool has_page(const uint64_t *pages, uint32_t page)
{
	return (pages[page / 64] >> (page % 64)) & 1u;
}

static void add_page(uint64_t *pages, uint32_t page)
{
	pages[(page % TILE_PAGES) / 64] |= (uint64_t)1 << (page % 64);
}

/* The pages a layer of the frame's reads: the planes' cells in 'pages[1]' where they have a slice of their own */
static void layer_pages(int index, uint64_t pages[2][TILE_PAGES / 64])
{
	const struct video_frame *const frame = &taken.frame;

	if (index == VIDEO_MIX_TEXT)
	{
		for (uint32_t page = 0; page < 4; page++)
			add_page(pages[0], (uint32_t)frame->text_page * 4 + page);
		for (uint32_t page = 0; page < 16; page++)
			add_page(pages[0], (uint32_t)frame->text_font_bank * 16 + page);
	}
	else if (index == VIDEO_MIX_BITMAP)
		for (int y = 0; y < HEIGHT; y++)    /* (256 words a row or 128, each of them within a page) */
			add_page(pages[0], (frame->bitmap.bits8 ? frame->bitmap.row[y] / 2 : frame->bitmap.row[y]) / PAGE_WORDS);
	else
		for (int number = 0; number < 4; number++)
			add_page(pages[taken.own_cells ? 1 : 0], frame->plane[index - VIDEO_MIX_PLANE_0].pages[number]);
}

/* A page's words as they are now, the port's own over them in the planes' slice; the lines of the text's characters in it,
   when it changed */
static void take_page(int slice, uint32_t page, const uint16_t *own_words, const uint8_t *own_marks)
{
	const struct video_cell *const cells = &video_state.page[page].cell[0][0];
	uint16_t *const words = &taken.words[slice][page * PAGE_WORDS];
	uint16_t now[PAGE_WORDS];

	for (int index = 0; index < PAGE_WORDS; index++)
		now[index] = video_cell_word(&cells[index]);
	for (int index = 0; index < PAGE_WORDS && slice == 1; index++)
		if (own_marks[page * PAGE_WORDS + (uint32_t)index])
			now[index] = own_words[page * PAGE_WORDS + (uint32_t)index];
	if (memcmp(now, words, sizeof(now)) == 0 && taken.page_changed[slice][page])
		return;
	memcpy(words, now, sizeof(now));
	taken.page_changed[slice][page] = taken.change;
	if (slice != 0)
		return;
	for (int character = 0; character < PAGE_WORDS / 16; character++)
	{
		uint8_t lines = 0;

		for (int line = 0; line < 8; line++)
			if (now[character * 16 + line * 2] | now[character * 16 + line * 2 + 1])
				lines |= (uint8_t)(1u << line);
		taken.character_lines[page * (PAGE_WORDS / 16) + (uint32_t)character] = lines;
	}
}

/* The pages of the line tables, which only video_draw.c reads (the frame's lists have what they say) */
static void add_line_tables(uint64_t *pages)
{
	const struct video_settings *const settings = &video_state.settings;
	bool used = false;

	for (int number = 0; number < 2; number++)
		used = used || settings->lines.row_scroll[number] || settings->lines.row_select[number]
			|| settings->lines.line_window[number];
	if (used)
		for (uint32_t page = 0; page < 2; page++)
			add_page(pages, (uint32_t)settings->lines.table_block * 2 + page);
}

void gl_mixer_frame(void)
{
	const struct video_mix_layer *layer;
	const uint16_t *own_words;
	const uint8_t *own_marks;
	uint64_t pages[2][TILE_PAGES / 64] = { { 0 } };

	taken.taken = gl.ready && taken.user != GL_MIXER_CPU && !taken.missed;
	taken.cpu_drawn = !taken.taken || taken.user == GL_MIXER_BOTH;
	if (taken.cpu_drawn)
		picture_draw_frame();
	if (!taken.taken)
		return;
	taken.change++;
	taken.frame_list = taken.last_list;
	taken.black = !video_state.settings.display_on;
	taken.settings = video_state.settings;
	taken.mixer = video_state.mixer;
	taken.sprites_shown = video_state.sprites_shown;
	taken.wide = video_frame_wide;
	taken.frame.side = video_frame_wide && !video_state.settings.wide ? PICTURE_WIDE_SIDE : 0;    /* (video_frame_list's) */
	taken.frame.width = (video_state.settings.wide ? 416 : 320) + 2 * taken.frame.side;
	if (taken.user == GL_MIXER_GPU)
		picture_drawn_elsewhere();
	if (taken.black)
		return;
	video_frame_list(&taken.frame);
	picture_cells(&own_words, &own_marks);
	taken.own_cells = own_marks != NULL;
	/* (every group's list has the same layers) */
	taken.layers = 0;
	for (layer = taken.frame.mix.orders[0]; layer->index != VIDEO_MIX_BACKDROP; layer++)
		taken.layers |= 1 << layer->index;
	taken.layers &= (1 << LAYERS) - 1;
	for (int index = 0; index < LAYERS; index++)
		if ((taken.layers >> index) & 1)
			layer_pages(index, pages);
	memcpy(taken.pages, pages, sizeof(pages));
	add_line_tables(taken.pages[0]);
	for (int slice = 0; slice < 2; slice++)
		for (uint32_t page = 0; page < TILE_PAGES; page++)
			if (has_page(taken.pages[slice], page))
				take_page(slice, page, own_words, own_marks);
	for (int row = 0; row < 128; row++)
		if (memcmp(&taken.colours[row * 128], &video_state.colour[row * 128], 256) != 0 || !taken.colours_changed[row])
		{
			memcpy(&taken.colours[row * 128], &video_state.colour[row * 128], 256);
			taken.colours_changed[row] = taken.colours_change = taken.change;
		}
}

int gl_mixer_width(void)
{
	int width;

	picture_frame(&width);
	return width;
}

/* ---- the CPU's turn ---- */

/* video_draw.c's two buffers as they are with list 'number' the last: those it has not drawn, the last two at the most (a
   list starts its buffer again) */
static void cpu_lists_up_to(uint32_t number)
{
	static union video_list_entry list[VIDEO_LIST_ENTRIES];
	const struct video_sprite_settings settings = video_state.settings.sprites, shown = video_state.sprites_shown;
	const bool wide = video_frame_wide;
	uint32_t next = taken.cpu_list + 1;

	if (next > number)
		return;
	if (next + 1 < number)
		next = number - 1;
	memcpy(list, video_state.list, sizeof(list));
	for (; next <= number; next++)
	{
		const sprite_list *const kept = &taken.lists[next % LISTS];

		memcpy(video_state.list, kept->entries, sizeof(kept->entries));
		video_state.settings.sprites = kept->settings;
		video_frame_wide = kept->wide;
		picture_sprites();
	}
	memcpy(video_state.list, list, sizeof(list));
	video_state.settings.sprites = settings;
	video_state.sprites_shown = shown;
	video_frame_wide = wide;
	taken.cpu_list = number;
}

/* The frame's state in the picture's place, or the picture's back: each swapped with the other */
static void swap_state(void)
{
	static struct video_cell cells[TILE_PAGES][PAGE_WORDS];
	static uint16_t colours[VIDEO_COLOURS];
	static struct video_settings settings;
	static struct video_mixer mixer;
	static struct video_sprite_settings shown;
	static const uint16_t *own_words;
	static const uint8_t *own_marks;
	static uint8_t marks[TILE_WORDS];
	static bool wide, swapped;

	if (swapped)
	{
		for (uint32_t page = 0; page < TILE_PAGES; page++)
			if (has_page(taken.pages[0], page))
				memcpy(&video_state.page[page], cells[page], sizeof(cells[page]));
		memcpy(video_state.colour, colours, sizeof(colours));
		video_state.settings = settings;
		video_state.mixer = mixer;
		video_state.sprites_shown = shown;
		video_frame_wide = wide;
		picture_set_cells(own_words, own_marks);
		swapped = false;
		return;
	}
	for (uint32_t page = 0; page < TILE_PAGES; page++)
		if (has_page(taken.pages[0], page))
		{
			struct video_cell *const cell = &video_state.page[page].cell[0][0];

			memcpy(cells[page], cell, sizeof(cells[page]));
			for (uint32_t index = 0; index < PAGE_WORDS; index++)
			{
				const uint16_t word = taken.words[0][page * PAGE_WORDS + index];

				cell[index].tile = word & 0x1fffu;    /* (video_cell_word's other way) */
				cell[index].palette = (word >> 4) & 0x1ffu;
				cell[index].mark = (word >> 13) & 1u;
				cell[index].flip_x = (word >> 14) & 1u;
				cell[index].flip_y = (uint8_t)(word >> 15);
			}
		}
	memcpy(colours, video_state.colour, sizeof(colours));
	settings = video_state.settings;
	mixer = video_state.mixer;
	shown = video_state.sprites_shown;
	memcpy(video_state.colour, taken.colours, sizeof(taken.colours));
	video_state.settings = taken.settings;
	video_state.mixer = taken.mixer;
	video_state.sprites_shown = taken.sprites_shown;
	wide = video_frame_wide;
	video_frame_wide = taken.wide;
	/* (the planes' slice has the port's cells in it already: the planes' pages all from there) */
	picture_cells(&own_words, &own_marks);
	for (uint32_t page = 0; page < TILE_PAGES; page++)
		memset(&marks[page * PAGE_WORDS], has_page(taken.pages[1], page), PAGE_WORDS);
	picture_set_cells(taken.own_cells ? taken.words[1] : NULL, marks);
	swapped = true;
}

const uint32_t *gl_mixer_cpu_frame(void)
{
	if (!taken.cpu_drawn && taken.taken)
	{
		cpu_lists_up_to(taken.frame_list);
		if (taken.black)
			memset(taken.pages, 0, sizeof(taken.pages));    /* (none was taken) */
		swap_state();
		picture_draw_frame();
		swap_state();
		taken.cpu_drawn = true;
	}
	return picture_frame(NULL);
}

void gl_mixer_use(enum gl_mixer_user user)
{
	if (!gl.ready || user == taken.user)
		return;
	if (taken.user == GL_MIXER_GPU)
	{
		gl_mixer_cpu_frame();    /* (the last frame may be asked for yet) */
		cpu_lists_up_to(taken.last_list);
	}
	taken.user = user;
}

const struct gl_mixer_counts *gl_mixer_counts(void)
{
	return &taken.counts;
}

void gl_mixer_graphics(const uint8_t *tiles, size_t tiles_size, const uint8_t *sprites, size_t sprites_size)
{
	taken.tiles = tiles;
	taken.tile_count = (uint32_t)(tiles_size / 128);
	taken.sprite_rom = sprites;
	taken.sprite_rom_words = (uint32_t)(sprites_size / 4);
	taken.sprite_banks = taken.sprite_rom_words >> 20;
	taken.last_list = 0;
	taken.cpu_list = 0;
	taken.missed = 0;
	taken.taken = false;
	gl.buffers_ready = false;
}

/* ---- the GPU's things ---- */

/* The next of a texture's turns, for what goes up now: none of the frames the GPU has yet to draw reads it, so that its
   upload does not wait for them. It holds what went up to it TURNS uploads ago */
static void next_texture(int number)
{
	gl.turn[number] = (gl.turn[number] + 1) % TURNS;
	gl.textures[number] = gl.turns[number][gl.turn[number]];
}

static GLuint compile(GLenum kind, const char *version, const char *defines, const char *source, const char *what)
{
	const GLchar *const parts[3] = { version, defines, source };
	const GLuint shader = glCreateShader(kind);
	GLint compiled = 0;

	glShaderSource(shader, 3, parts, NULL);
	glCompileShader(shader);
	glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
	if (!compiled)
	{
		char log[2048] = "";

		glGetShaderInfoLog(shader, sizeof(log), NULL, log);
		fprintf(stderr, "gl: the %s's %s shader does not build: %s\n", what, kind == GL_VERTEX_SHADER ? "vertex" : "fragment",
			log);
		glDeleteShader(shader);
		return 0;
	}
	return shader;
}

/* OpenGL 3's glBindFragDataLocation (GLSL 1.30 has no layout for a fragment shader's outputs; OpenGL ES 3's
   GLSL has, and no such function) */
static void (GL_API *bind_frag_data_location)(GLuint program, GLuint number, const GLchar *name);

/* What masks one of a framebuffer's attachments (OpenGL 3's glColorMaski; in OpenGL ES 3 an extension's), or NULL */
static void (GL_API *colour_mask_function(bool es))(GLuint, GLboolean, GLboolean, GLboolean, GLboolean)
{
	const char *const extensions = es ? (const char *)glGetString(GL_EXTENSIONS) : NULL;
	const char *name = es ? NULL : "glColorMaski";
	void (GL_API *function)(GLuint, GLboolean, GLboolean, GLboolean, GLboolean) = NULL;

	if (extensions && strstr(extensions, "GL_OES_draw_buffers_indexed"))
		name = "glColorMaskiOES";
	else if (extensions && strstr(extensions, "GL_EXT_draw_buffers_indexed"))
		name = "glColorMaskiEXT";
	if (name)
		*(void **)&function = (void *)SDL_GL_GetProcAddress(name);
	return function;
}

/* A program of 'vertex_text' and 'fragment_text' with 'defines', or 0; the fragment shader's 'outputs' (NULL-ended) numbered
   from 0 on OpenGL */
static GLuint build(const char *version, const char *defines, const char *vertex_text, const char *fragment_text,
	const char *const *outputs, const char *what)
{
	const GLuint vertex = compile(GL_VERTEX_SHADER, version, defines, vertex_text, what);
	const GLuint fragment = vertex ? compile(GL_FRAGMENT_SHADER, version, defines, fragment_text, what) : 0;
	GLuint program;
	GLint linked = 0;

	if (!fragment)
	{
		if (vertex)
			glDeleteShader(vertex);
		return 0;
	}
	program = glCreateProgram();
	glAttachShader(program, vertex);
	glAttachShader(program, fragment);
	glBindAttribLocation(program, ATTRIBUTE_CORNER, "corner");
	for (GLuint number = 0; outputs && outputs[number] && bind_frag_data_location; number++)
		bind_frag_data_location(program, number, outputs[number]);
	glLinkProgram(program);
	glDeleteShader(vertex);
	glDeleteShader(fragment);
	glGetProgramiv(program, GL_LINK_STATUS, &linked);
	if (!linked)
	{
		char log[2048] = "";

		glGetProgramInfoLog(program, sizeof(log), NULL, log);
		fprintf(stderr, "gl: the %s's shader does not link: %s\n", what, log);
		return 0;
	}
	return program;
}

static GLuint make_array(int unit, GLint format, GLenum layout, GLenum type, int width, int height, int depth)
{
	GLuint texture = 0;

	glGenTextures(1, &texture);
	glActiveTexture(GL_TEXTURE0 + (GLenum)unit);
	glBindTexture(GL_TEXTURE_2D_ARRAY, texture);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_BASE_LEVEL, 0);
	glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAX_LEVEL, 0);
	glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, format, width, height, depth, 0, layout, type, NULL);
	return texture;
}

/* A texture that goes up as frames go by: one for each of its turns */
static void make_turns(int texture, GLint format, GLenum layout, GLenum type, int width, int height, int depth)
{
	for (int turn = 0; turn < TURNS; turn++)
		gl.turns[texture][turn] = make_array(UNIT_OF(texture), format, layout, type, width, height, depth);
	gl.textures[texture] = gl.turns[texture][0];
}

static void make_textures(void)
{
	gl.textures[TEXTURE_LAYERS] = make_array(UNIT_OF(TEXTURE_LAYERS), GL_R16UI, GL_RED_INTEGER, GL_UNSIGNED_SHORT,
		SPRITES_WIDTH, HEIGHT, LAYER_SLICES);
	gl.textures[TEXTURE_SHADOWS] = make_array(UNIT_OF(TEXTURE_SHADOWS), GL_R8UI, GL_RED_INTEGER, GL_UNSIGNED_BYTE,
		SPRITES_WIDTH, HEIGHT, SPRITE_BUFFERS);
	make_turns(TEXTURE_ROWS, GL_RG16UI, GL_RG_INTEGER, GL_UNSIGNED_SHORT, HEIGHT, 1, 1);
	make_turns(TEXTURE_COLOURS, GL_R16UI, GL_RED_INTEGER, GL_UNSIGNED_SHORT, 128, 128, 1);
	make_turns(TEXTURE_ORDERS, GL_RGBA16UI, GL_RGBA_INTEGER, GL_UNSIGNED_SHORT, ORDER_WIDTH, 16, 1);
	make_turns(TEXTURE_CELLS, GL_R16UI, GL_RED_INTEGER, GL_UNSIGNED_SHORT, 256, 256, 2);
	make_turns(TEXTURE_RECORDS, GL_RGBA32UI, GL_RGBA_INTEGER, GL_UNSIGNED_INT, HEIGHT, 1, LAYERS);
	make_turns(TEXTURE_RUNS, GL_R16UI, GL_RED_INTEGER, GL_UNSIGNED_SHORT, 16, HEIGHT, LAYERS);
	make_turns(TEXTURE_SPRITE_RAM, GL_R32UI, GL_RED_INTEGER, GL_UNSIGNED_INT, 256, 128, 1);
	make_turns(TEXTURE_SPRITES, GL_RGBA32UI, GL_RGBA_INTEGER, GL_UNSIGNED_INT, SPRITES_ACROSS * 8, SPRITE_ROWS, 1);
}

static void use_unit(GLuint program, const char *name, int texture)
{
	glUniform1i(glGetUniformLocation(program, name), UNIT_OF(texture));
}

/* A mixing's program, its textures' units and its uniforms' places; false when it does not build */
static bool build_mixer(int mix, const char *version)
{
	static const char *const defines[MIXES] = { DEFINE_NUMBER("LAYERS_READ", 4), DEFINE_NUMBER("LAYERS_READ", 6), "" };
	mixer_program *const mixer = &gl.mixers[mix];
	const GLuint number = build(version, defines[mix], vertex_source, mixer_source, NULL, "mixer");

	mixer->number = number;
	if (!number)
		return false;
	mixer->place = glGetUniformLocation(number, "place");
	mixer->first = glGetUniformLocation(number, "first");
	mixer->last_column = glGetUniformLocation(number, "last_column");
	mixer->flips = glGetUniformLocation(number, "flips");
	mixer->group_shift = glGetUniformLocation(number, "group_shift");
	mixer->group_mask = glGetUniformLocation(number, "group_mask");
	mixer->shadow_mask = glGetUniformLocation(number, "shadow_mask");
	mixer->sprite_bits = glGetUniformLocation(number, "sprite_bits");
	mixer->shadow_pen = glGetUniformLocation(number, "shadow_pen");
	mixer->blend_factor = glGetUniformLocation(number, "blend_factor");
	mixer->offsets = glGetUniformLocation(number, "offsets");
	mixer->swap = glGetUniformLocation(number, "swap_red_blue");
	mixer->sprite_buffer = glGetUniformLocation(number, "sprite_buffer");
	mixer->sprites_first = glGetUniformLocation(number, "sprites_first");
	mixer->sprites_end = glGetUniformLocation(number, "sprites_end");
	glUseProgram(number);
	use_unit(number, "layers", TEXTURE_LAYERS);
	use_unit(number, "shadows", TEXTURE_SHADOWS);
	use_unit(number, "rows", TEXTURE_ROWS);
	use_unit(number, "colours", TEXTURE_COLOURS);
	use_unit(number, "orders", TEXTURE_ORDERS);
	return true;
}

static bool build_layers(int index, const char *version)
{
	layer_program *const program = &gl.layers[index];
	const GLuint number = build(version, index == LAYER_PLAIN ? "#define PLAIN\n" : "", vertex_source, layer_source, NULL,
		"layers' drawing");

	program->number = number;
	if (!number)
		return false;
	program->slice = glGetUniformLocation(number, "slice");
	program->planes = glGetUniformLocation(number, "planes");
	program->right = glGetUniformLocation(number, "right");
	glUseProgram(number);
	use_unit(number, "cells", TEXTURE_CELLS);
	use_unit(number, "tiles", TEXTURE_TILES);
	use_unit(number, "records", TEXTURE_RECORDS);
	use_unit(number, "runs", TEXTURE_RUNS);
	return true;
}

static bool build_sprites(int index, const char *version)
{
	static const char *const outputs[] = { "pixel_out", "shadow_out", NULL };
#define LEFT DEFINE_NUMBER("SPRITES_LEFT", 48)    /* (SPRITES_LEFT, checked below) */
	static const char *const defines[SPRITE_PROGRAMS] = { LEFT "#define BITS8 false\n#define INDIRECT true\n",
		LEFT "#define BITS8 false\n#define INDIRECT false\n", LEFT "#define BITS8 true\n#define INDIRECT true\n", LEFT, "" };
#undef LEFT
	sprite_program *const program = &gl.sprites[index];
	const bool cover = index == SPRITE_COVER;
	_Static_assert(SPRITES_LEFT == 48, "the shaders' SPRITES_LEFT");
	const GLuint number = build(version, defines[index], cover ? vertex_source : sprite_vertex_source,
		cover ? cover_source : sprite_source, outputs, "sprites' drawing");

	program->number = number;
	if (!number)
		return false;
	program->ends_slice = glGetUniformLocation(number, "ends_slice");
	glUseProgram(number);
	use_unit(number, "sprite_rom", TEXTURE_SPRITE_ROM);
	use_unit(number, "sprite_ram", TEXTURE_SPRITE_RAM);
	use_unit(number, "sprites", TEXTURE_SPRITES);
	return true;
}

static bool build_programs(const char *version)
{
	if (!build_mixer(MIX_ALL, version) || !build_layers(LAYER_ALL, version) || !build_sprites(SPRITE_ALL, version)
		|| !(gl.black_program = build(version, "", vertex_source, black_source, NULL, "black frame")))
		return false;
	/* (a shorter program that does not build is no loss: the one with everything draws the same) */
	build_mixer(MIX_PLAIN_4, version);
	build_mixer(MIX_PLAIN_6, version);
	if (!build_layers(LAYER_PLAIN, version))
		gl.layers[LAYER_PLAIN] = gl.layers[LAYER_ALL];
	for (int index = 0; index < SPRITE_PROGRAMS; index++)
		if (index != SPRITE_ALL && !build_sprites(index, version))
			gl.sprites[index] = gl.sprites[SPRITE_ALL];
	gl.overlay_program = build(version, "", vertex_source, overlay_source, NULL, "pictures over the frame");
	if (gl.overlay_program)
	{
		gl.overlay_place = glGetUniformLocation(gl.overlay_program, "place");
		gl.overlay_swap = glGetUniformLocation(gl.overlay_program, "swap_red_blue");
		glUseProgram(gl.overlay_program);
		use_unit(gl.overlay_program, "overlay", TEXTURE_OVERLAY);
		gl.textures[TEXTURE_OVERLAY] = make_array(UNIT_OF(TEXTURE_OVERLAY), GL_R32UI, GL_RED_INTEGER, GL_UNSIGNED_INT, WIDTH,
			HEIGHT, 1);
	}
	return true;
}

bool gl_mixer_open(SDL_Renderer *renderer)
{
	static const char es_version[] =
		"#version 300 es\n"
		"precision highp float;\n"
		"precision highp int;\n"
		"precision highp usampler2DArray;\n"
#ifdef __SWITCH__
		"#define SLOW_PRODUCTS\n"
#endif
		;
	const char *const name = SDL_GetRendererName(renderer);
	const bool es = name && strcmp(name, "opengles2") == 0;
#ifdef SEGASONIC_PACE_TEST
	/* (SLOW_PRODUCTS in the environment: the Switch's products, for the check on a computer) */
	const char *const gl_version = SDL_getenv("SLOW_PRODUCTS") ? "#version 130\n#define SLOW_PRODUCTS\n" : "#version 130\n";
#else
	const char *const gl_version = "#version 130\n";
#endif
	const char *const version = es ? es_version : gl_version;
	GLint program = 0, active = 0, most_size = 0, most_slices = 0;
	bool built;

	if (gl.tried)
		return gl.ready;
	gl.tried = true;
	if (!name || (!es && strcmp(name, "opengl") != 0))
	{
		fprintf(stderr, "gl: the frames drawn by the CPU (the renderer %s)\n", name ? name : "none");
		return false;
	}
	if (!gl_load_functions_3())
	{
		fprintf(stderr, "gl: the frames drawn by the CPU (the renderer's GL lacks OpenGL 3's functions)\n");
		return false;
	}
	SDL_FlushRenderer(renderer);    /* (its context the current one) */
	glGetIntegerv(GL_CURRENT_PROGRAM, &program);
	glGetIntegerv(GL_ACTIVE_TEXTURE, &active);
	glGetIntegerv(GL_MAX_TEXTURE_SIZE, &most_size);
	glGetIntegerv(GL_MAX_ARRAY_TEXTURE_LAYERS, &most_slices);
	if (!es)
		*(void **)&bind_frag_data_location = (void *)SDL_GL_GetProcAddress("glBindFragDataLocation");
	built = most_size >= ROM_SIDE && most_slices >= LAYER_SLICES && (es || bind_frag_data_location)
		&& build_programs(version);
	if (built)
	{
		gl.colour_mask = colour_mask_function(es);
		glGenFramebuffers(1, &gl.framebuffer);
		glGenFramebuffers(1, &gl.sprite_framebuffer);
		make_textures();
	}
	glActiveTexture((GLenum)active);
	glUseProgram((GLuint)program);
	if (!built)
	{
		fprintf(stderr, "gl: the frames drawn by the CPU (%s, textures of %d and %d slices at the most)\n",
			(const char *)glGetString(GL_VERSION), most_size, most_slices);
		return false;
	}
	gl.swap_red_blue = es;
	gl.ready = true;
	fprintf(stderr, "gl: the frames can be drawn on the GPU (%s, %s, %s)\n", name, (const char *)glGetString(GL_RENDERER),
		(const char *)glGetString(GL_VERSION));
	return true;
}

/* The state of GL's the mixer changes, as it was */
typedef struct gl_state
{
	GLint program, active, buffer, viewport[4], draw_framebuffer, read_framebuffer;
	GLint unpack_row, unpack_alignment, pack_row, pack_alignment;
	GLboolean scissor, blend;
	GLint enabled, size, type, normalized, stride, attribute_buffer;
	void *pointer;
	uint32_t others;    /* (the other vertex attributes' arrays that were on, 1 to 31: one bit each) */
} gl_state;

static void keep_state(gl_state *state)
{
	glGetIntegerv(GL_CURRENT_PROGRAM, &state->program);
	glGetIntegerv(GL_ACTIVE_TEXTURE, &state->active);
	glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &state->buffer);
	glGetIntegerv(GL_VIEWPORT, state->viewport);
	glGetIntegerv(GL_DRAW_FRAMEBUFFER_BINDING, &state->draw_framebuffer);
	glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &state->read_framebuffer);
	glGetIntegerv(GL_UNPACK_ROW_LENGTH, &state->unpack_row);
	glGetIntegerv(GL_UNPACK_ALIGNMENT, &state->unpack_alignment);
	glGetIntegerv(GL_PACK_ROW_LENGTH, &state->pack_row);
	glGetIntegerv(GL_PACK_ALIGNMENT, &state->pack_alignment);
	state->scissor = glIsEnabled(GL_SCISSOR_TEST);
	state->blend = glIsEnabled(GL_BLEND);
	glGetVertexAttribiv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &state->enabled);
	glGetVertexAttribiv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_SIZE, &state->size);
	glGetVertexAttribiv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_TYPE, &state->type);
	glGetVertexAttribiv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_NORMALIZED, &state->normalized);
	glGetVertexAttribiv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_STRIDE, &state->stride);
	glGetVertexAttribiv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING, &state->attribute_buffer);
	glGetVertexAttribPointerv(ATTRIBUTE_CORNER, GL_VERTEX_ATTRIB_ARRAY_POINTER, &state->pointer);
	/* The renderer's own vertex attributes' arrays go off while this draws (SDL's for OpenGL ES leaves its colour's
	   and its texture's corner's on, in its buffer of a few vertices): this draws only from ATTRIBUTE_CORNER, and a
	   GPU's driver reads every array that is on for every vertex drawn, past that buffer's end with the sprites'
	   thousands (NVIDIA's for OpenGL ES read it on the processor, and the game ended when the memory after it was
	   not there). They are put back as they were. */
	state->others = 0;
	{
		GLint most = 0;

		glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &most);
		for (GLint index = 1; index < most && index < 32; index++)
		{
			GLint on = 0;

			glGetVertexAttribiv((GLuint)index, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &on);
			if (on)
			{
				state->others |= (uint32_t)1 << index;
				glDisableVertexAttribArray((GLuint)index);
			}
		}
	}
}

static void put_state_back(const gl_state *state)
{
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, (GLuint)state->draw_framebuffer);
	glBindFramebuffer(GL_READ_FRAMEBUFFER, (GLuint)state->read_framebuffer);
	glPixelStorei(GL_UNPACK_ROW_LENGTH, state->unpack_row);
	glPixelStorei(GL_UNPACK_ALIGNMENT, state->unpack_alignment);
	glPixelStorei(GL_PACK_ROW_LENGTH, state->pack_row);
	glPixelStorei(GL_PACK_ALIGNMENT, state->pack_alignment);
	glActiveTexture((GLenum)state->active);
	glBindBuffer(GL_ARRAY_BUFFER, (GLuint)state->attribute_buffer);
	glVertexAttribPointer(ATTRIBUTE_CORNER, state->size, (GLenum)state->type, (GLboolean)state->normalized,
		state->stride, state->pointer);
	if (!state->enabled)
		glDisableVertexAttribArray(ATTRIBUTE_CORNER);
	for (GLuint index = 1; index < 32; index++)
		if (state->others & (uint32_t)1 << index)
			glEnableVertexAttribArray(index);
	glBindBuffer(GL_ARRAY_BUFFER, (GLuint)state->buffer);
	if (state->scissor)
		glEnable(GL_SCISSOR_TEST);
	if (state->blend)
		glEnable(GL_BLEND);
	glViewport(state->viewport[0], state->viewport[1], state->viewport[2], state->viewport[3]);
	glUseProgram((GLuint)state->program);
}

/* The window's texture's GL number: a 2D texture (not a rectangle's), or 0 */
#ifdef SEGASONIC_SDL2_LAYER
/* (SDL 2 has no texture's properties: the texture bound by SDL, its number read, and let go) */
static GLuint texture_number(SDL_Texture *texture)
{
	GLint number = 0;

	if (SDL_GL_BindTexture(texture, NULL, NULL) != 0)
		return 0;
	glGetIntegerv(GL_TEXTURE_BINDING_2D, &number);
	SDL_GL_UnbindTexture(texture);
	return (GLuint)number;
}
#else
static GLuint texture_number(SDL_Texture *texture)
{
	const SDL_PropertiesID properties = SDL_GetTextureProperties(texture);
	const bool es = gl.swap_red_blue;
	const Sint64 number = SDL_GetNumberProperty(properties,
		es ? SDL_PROP_TEXTURE_OPENGLES2_TEXTURE_NUMBER : SDL_PROP_TEXTURE_OPENGL_TEXTURE_NUMBER, 0);
	const Sint64 target = SDL_GetNumberProperty(properties,
		es ? SDL_PROP_TEXTURE_OPENGLES2_TEXTURE_TARGET_NUMBER : SDL_PROP_TEXTURE_OPENGL_TEXTURE_TARGET_NUMBER, 0);

	return target == GL_TEXTURE_2D ? (GLuint)number : 0;
}
#endif

/* The mixer's framebuffer drawing into the window's texture */
static bool attach(GLuint number)
{
	glBindFramebuffer(GL_FRAMEBUFFER, gl.framebuffer);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, number, 0);
	if (gl.checked != number)
	{
		const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

		if (status != GL_FRAMEBUFFER_COMPLETE)
		{
			fprintf(stderr, "gl: the mixer cannot draw into the window's texture (0x%04X)\n", status);
			return false;
		}
		gl.checked = number;
	}
	return true;
}

static void upload(int texture, int x, int y, int slice, int width, int height, int depth, GLenum layout, GLenum type,
	const void *pixels)
{
	glActiveTexture(GL_TEXTURE0 + (GLenum)UNIT_OF(texture));
	glBindTexture(GL_TEXTURE_2D_ARRAY, gl.textures[texture]);
	glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, x, y, slice, width, height, depth, layout, type, pixels);
}

static void bind_textures(void)
{
	for (int texture = 0; texture < TEXTURES; texture++)
	{
		glActiveTexture(GL_TEXTURE0 + (GLenum)UNIT_OF(texture));
		glBindTexture(GL_TEXTURE_2D_ARRAY, gl.textures[texture]);
	}
}

/* ---- the graphics ---- */

/* The tiles' pens up, once: TILES_ACROSS x TILES_ACROSS tiles a slice, in rows, for every number a cell can name, those
   past the last tile round to the first: here, not in the layers' shader, where a Raspberry Pi 4's GPU took a third of a
   plane's pixel's work for the division (OutRunners' issue 86) */
static bool upload_tiles(void)
{
	/* (rows of 8 bytes, two pens a byte with the high nibble first, and the byte pairs of each half of the row swapped:
	   video_draw.c's tile_pen) */
	static const uint8_t byte_of_column[16] = { 0, 0, 2, 2, 1, 1, 3, 3, 4, 4, 6, 6, 5, 5, 7, 7 };
	const int slices = TILES_NAMED / TILES_SLICE;
	uint8_t *pens;

	if (taken.tile_count < 1 || !(pens = malloc((size_t)TILES_SIDE * TILES_SIDE)))
		return false;
	if (!gl.textures[TEXTURE_TILES])
		gl.textures[TEXTURE_TILES] = make_array(UNIT_OF(TEXTURE_TILES), GL_R8UI, GL_RED_INTEGER, GL_UNSIGNED_BYTE,
			TILES_SIDE, TILES_SIDE, slices);
	memset(gl.tile_lines, 0, sizeof(gl.tile_lines));
	for (int slice = 0; slice < slices; slice++)
	{
		for (uint32_t index = 0; index < TILES_SLICE; index++)
		{
			const uint32_t number = (uint32_t)slice * TILES_SLICE + index;
			const uint8_t *const tile = &taken.tiles[(size_t)(number % taken.tile_count) * 128];

			for (int row = 0; row < 16; row++)
			{
				uint8_t *const out = &pens[((size_t)(index / TILES_ACROSS) * 16 + (size_t)row) * TILES_SIDE
					+ (index % TILES_ACROSS) * 16];

				for (int column = 0; column < 16; column++)
				{
					const uint8_t value = tile[row * 8 + byte_of_column[column]];

					out[column] = (column & 1) ? (value & 0x0f) : (value >> 4);
					if (out[column])
						gl.tile_lines[number] |= (uint16_t)(1u << row);
				}
			}
		}
		upload(TEXTURE_TILES, 0, 0, slice, TILES_SIDE, TILES_SIDE, 1, GL_RED_INTEGER, GL_UNSIGNED_BYTE, pens);
	}
	free(pens);
	return true;
}

/* A word of the sprites' graphics (high byte first), by its place in them */
static uint32_t rom_word(uint32_t place)
{
	const uint8_t *const at = &taken.sprite_rom[(size_t)(place % taken.sprite_rom_words) * 4];

	return (uint32_t)at[0] << 24 | (uint32_t)at[1] << 16 | (uint32_t)at[2] << 8 | at[3];
}

/* For each of a slice's words (its banks', 1M each), how many there are from it to the first whose last pen is all
   ones, itself 0 and 255 at the most (a sprite's row takes 63), round the bank as the sprites' addresses go: 4 bits
   a pen in the low byte, 8 in the high; two words a texel */
static void count_row_ends(const uint32_t *words, uint32_t *ends)
{
	enum { BANK = 1 << 20, MOST = 255 };

	for (int first = 0; first < ROM_SLICE; first += BANK)
	{
		const uint32_t *const bank = &words[first];
		uint32_t to_4 = MOST, to_8 = MOST;

		/* (from the bank's first words, which follow its last) */
		for (int index = BANK + MOST - 1; index >= 0; index--)
		{
			const uint32_t word = bank[index & (BANK - 1)];

			to_4 = (word & 0x0f) == 0x0f ? 0 : (to_4 < MOST ? to_4 + 1 : MOST);
			to_8 = (word & 0xff) == 0xff ? 0 : (to_8 < MOST ? to_8 + 1 : MOST);
			if (index >= BANK)
				continue;
			if (index & 1)
				ends[(first + index) / 2] = (to_4 | to_8 << 8) << 16;
			else
				ends[(first + index) / 2] |= to_4 | to_8 << 8;
		}
	}
}

/* The sprites' graphics up, once: ROM_SIDE x ROM_SIDE words a slice, four banks of 1M words; then their rows' ends, half
   a slice for each */
static bool upload_sprite_rom(void)
{
	const uint32_t banks = taken.sprite_banks ? taken.sprite_banks : 1;
	const uint32_t words = banks << 20;
	const int rom_slices = (int)((words + ROM_SLICE - 1) / ROM_SLICE);
	const int slices = rom_slices + (rom_slices + 1) / 2;
	uint32_t *slice_words;    /* (a slice's words, then their rows' ends) */

	/* (a sprite's bank and address are words of the graphics as they are only where these are whole banks) */
	if (!taken.sprite_rom || taken.sprite_rom_words != words
		|| !(slice_words = malloc((size_t)ROM_SLICE * 3 / 2 * sizeof(uint32_t))))
		return false;
	if (!gl.textures[TEXTURE_SPRITE_ROM])
		gl.textures[TEXTURE_SPRITE_ROM] = make_array(UNIT_OF(TEXTURE_SPRITE_ROM), GL_R32UI, GL_RED_INTEGER,
			GL_UNSIGNED_INT, ROM_SIDE, ROM_SIDE, slices);
	for (int slice = 0; slice < rom_slices; slice++)
	{
		for (uint32_t index = 0; index < ROM_SLICE; index++)
		{
			const uint32_t place = (uint32_t)slice * ROM_SLICE + index;

			slice_words[index] = place < words ? rom_word(place) : 0;
		}
		upload(TEXTURE_SPRITE_ROM, 0, 0, slice, ROM_SIDE, ROM_SIDE, 1, GL_RED_INTEGER, GL_UNSIGNED_INT, slice_words);
		count_row_ends(slice_words, &slice_words[ROM_SLICE]);
		upload(TEXTURE_SPRITE_ROM, 0, (slice & 1) * (ROM_SIDE / 2), rom_slices + slice / 2, ROM_SIDE, ROM_SIDE / 2, 1,
			GL_RED_INTEGER, GL_UNSIGNED_INT, &slice_words[ROM_SLICE]);
	}
	free(slice_words);
	gl.rom_slices = rom_slices;
	return true;
}

/* Both up, the first time and when the port gives others */
static bool upload_graphics(void)
{
	bool up = true;

	if (gl.tiles_up == taken.tiles && gl.sprite_rom_up == taken.sprite_rom)
		return true;
	while (glGetError() != GL_NO_ERROR)    /* (what came before is not these textures') */
		;
	if (gl.tiles_up != taken.tiles)
	{
		up = upload_tiles();
		memset(gl.looks, 0, sizeof(gl.looks));
	}
	up = up && (gl.sprite_rom_up == taken.sprite_rom || upload_sprite_rom());
	if (!up || glGetError() != GL_NO_ERROR)
	{
		fprintf(stderr, "gl: the game's graphics cannot go up to the GPU\n");
		return false;
	}
	gl.tiles_up = taken.tiles;
	gl.sprite_rom_up = taken.sprite_rom;
	return true;
}

/* ---- the layers ---- */

/* The lines of a page's row of cells a plane's row shows, 'cells' of its columns' cells: a bit for each with something in it.
   A row's records from one row to the next say the same but the line: 'kept' has the last answer */
typedef struct kept_lines
{
	uint32_t first, last, pages, cell_row;
	bool backwards, all;
	uint16_t lines;
	bool known;
} kept_lines;

static uint16_t turned(uint16_t lines)
{
	lines = (uint16_t)((lines >> 8) | (lines << 8));
	lines = (uint16_t)(((lines >> 4) & 0x0f0fu) | ((lines & 0x0f0fu) << 4));
	lines = (uint16_t)(((lines >> 2) & 0x3333u) | ((lines & 0x3333u) << 2));
	return (uint16_t)(((lines >> 1) & 0x5555u) | ((lines & 0x5555u) << 1));
}

/* Whether a row of a plane's has nothing in it: the line it takes of every cell from its first column's to its last's
   (the shader's steps, round the two pages' 64 cells) all transparent */
static bool plane_row_blank(const uint32_t *record, kept_lines *kept)
{
	const uint16_t *const words = taken.words[taken.own_cells ? 1 : 0];
	const uint32_t shift = record[2] >> 24;
	const uint32_t y = (record[2] >> 16) & 255u, bank = (record[2] >> 14) & 3u;
	const int64_t way = (int64_t)(int32_t)record[1] * (taken.frame.width - 1);
	const uint32_t left = record[0];
	const uint32_t right = left + (uint32_t)way;
	const uint32_t first = ((left >> shift) & 1023u) >> 4;
	const uint32_t last = ((right >> shift) & 1023u) >> 4;
	const uint32_t pages = record[2] & 0xffffu;
	const bool all = ((way < 0 ? -way : way) >> shift) >= 1000;    /* (round to its first cell, or nearly) */

	if (!kept->known || kept->first != first || kept->last != last || kept->pages != pages || kept->cell_row != y >> 4
		|| kept->backwards != (way < 0) || kept->all != all)
	{
		const uint32_t step = way < 0 ? 63u : 1u;
		uint32_t cell = first;

		kept->first = first;
		kept->last = last;
		kept->pages = pages;
		kept->cell_row = y >> 4;
		kept->backwards = way < 0;
		kept->all = all;
		kept->lines = 0;
		kept->known = true;
		for (int count = 0; count < 64; count++, cell = (cell + step) & 63u)
		{
			const uint32_t page = (record[2] >> (cell & 32u ? 7 : 0)) & 127u;
			const uint16_t word = words[page << 9 | (y >> 4) << 5 | (cell & 31u)];
			const uint16_t lines = gl.tile_lines[bank << 13 | (word & 0x1fffu)];

			kept->lines |= (word & 0x8000u) ? turned(lines) : lines;
			if (cell == last && !all)
				break;
		}
	}
	return ((kept->lines >> (y & 15u)) & 1u) == 0;
}

/* Whether a row of the text's has nothing in it: each character's line blank ('y' the map's row) */
static bool text_row_blank(uint32_t y, bool turned_round, uint32_t *kept_row, uint8_t *kept)
{
	const int columns = taken.frame.width - 2 * taken.frame.side;
	const int left = turned_round ? 512 - columns : 0;

	if (*kept_row != y >> 3)
	{
		*kept_row = y >> 3;
		*kept = 0;
		for (int cell = left / 8; cell <= (left + columns - 1) / 8; cell++)
			*kept |= taken.character_lines[(uint32_t)taken.frame.text_font_bank << 9
				| (taken.words[0][(uint32_t)taken.frame.text_page << 11 | (y >> 3) << 6 | (uint32_t)cell] & 0x1ffu)];
	}
	return ((*kept >> (y & 7u)) & 1u) == 0;
}

/* Whether the bitmap's row has nothing in it, all its 512 columns */
static bool bitmap_row_blank(int y)
{
	const struct video_bitmap_list *const bitmap = &taken.frame.bitmap;
	const uint16_t *const words = &taken.words[0][(bitmap->bits8 ? bitmap->row[y] / 2 : bitmap->row[y]) & 0xffffu];
	uint32_t any = 0;

	for (int index = 0; index < (bitmap->bits8 ? 256 : 128); index++)
		any |= words[index];
	return any == 0;
}

/* What a row's runs draw (draw_row's walk of them): all of it, nothing, some of its columns, or what the GPU cannot tell */
enum { RUNS_WHOLE, RUNS_NOTHING, RUNS_SOME, RUNS_UNKNOWN };

static int look_at_runs(const uint16_t *runs, bool drawn)
{
	const int width = taken.frame.width;
	int columns = 0, transparent = 0;

	if (runs[1] >= width)
		return drawn ? RUNS_WHOLE : RUNS_NOTHING;
	for (int k = 0; k < 15; k++, drawn = !drawn)
	{
		const int to = runs[k + 1];

		if (!drawn)
			transparent += to - runs[k];
		else if (to > runs[k])
			columns += to - runs[k];
		if (to >= width)
			break;
	}
	/* draw_row takes a row as empty when its transparent pixels add up to its width. Runs that go back (a window's right
	   edge left of its left one) count some twice: they can add up to it with something drawn */
	if (columns == 0)
		return RUNS_NOTHING;
	return transparent + columns > width ? RUNS_UNKNOWN : RUNS_SOME;
}

/* The frame's rows of a layer as its shader reads them: a record each, its runs, and which have nothing in them. False
   where the GPU cannot draw them as video_draw.c does */
static uint32_t records[LAYERS][HEIGHT][4];
static uint16_t runs_up[LAYERS][HEIGHT][16];
static uint16_t empty_rows[LAYERS][HEIGHT];

static bool put_records(int index)
{
	const struct video_frame *const frame = &taken.frame;
	const bool is_plane = index != VIDEO_MIX_TEXT && index != VIDEO_MIX_BITMAP;
	const struct video_plane_list *const plane = &frame->plane[is_plane ? index - VIDEO_MIX_PLANE_0 : 0];
	const struct video_runs *const runs = index == VIDEO_MIX_BITMAP ? &frame->bitmap.runs : &plane->runs;
	kept_lines kept = { 0 };
	uint32_t source_y = plane->zoomed.y_start;
	uint32_t text_row = ~0u;
	uint8_t text_lines = 0;

	for (int y = 0; y < HEIGHT; y++, source_y += plane->zoomed.y_step)
	{
		uint32_t *const record = records[index][y];
		uint16_t *const row_runs = runs_up[index][y];
		int drawn;

		if (index == VIDEO_MIX_TEXT)
		{
			record[0] = (uint32_t)frame->text_page << 4 | frame->text_font_bank;
			record[1] = frame->text_flip;
			record[2] = (uint32_t)taken.frame.side;
			record[3] = ROW_TEXT;
			memset(row_runs, 0, sizeof(runs_up[index][y]));
			empty_rows[index][y] = text_row_blank((uint32_t)(frame->text_flip ? 255 - y : y), frame->text_flip, &text_row,
				&text_lines);
			continue;
		}
		drawn = look_at_runs(runs->lists[runs->list_of_row[y]], runs->first_drawn);
		if (drawn == RUNS_UNKNOWN)
			return false;
		if (drawn == RUNS_SOME)
			memcpy(row_runs, runs->lists[runs->list_of_row[y]], sizeof(runs_up[index][y]));
		else
			memset(row_runs, 0, sizeof(runs_up[index][y]));
		if (index == VIDEO_MIX_BITMAP)
		{
			record[0] = frame->bitmap.row[y];
			record[1] = (uint32_t)frame->bitmap.x_scroll;
			record[2] = (uint32_t)frame->bitmap.color;
			record[3] = ROW_BITMAP | (frame->bitmap.bits8 ? ROW_BITS8 : 0);
		}
		else
		{
			const bool zoomed = index < VIDEO_MIX_PLANE_2;
			const struct video_scrolled_line *const line = &plane->line[y];
			const uint32_t half = zoomed ? (source_y >> 27) & 2u : ((uint32_t)line->source_y >> 7) & 2u;
			const uint32_t source_row = zoomed ? (source_y >> 20) & 0xffu : (uint32_t)line->source_y & 0xffu;

			record[0] = zoomed ? plane->zoomed.x_start : (uint32_t)line->x_start;
			record[1] = zoomed ? plane->zoomed.x_step : (uint32_t)line->x_step;
			record[2] = (plane->pages[half] & 127u) | (plane->pages[half + 1] & 127u) << 7 | (plane->bank & 3u) << 14
				| source_row << 16 | (zoomed ? 20u << 24 : 0);
			record[3] = ROW_PLANE;
		}
		record[3] |= (runs->first_drawn ? ROW_FIRST_DRAWN : 0) | (drawn == RUNS_WHOLE ? ROW_WHOLE : 0);
		empty_rows[index][y] = drawn == RUNS_NOTHING
			|| (index == VIDEO_MIX_BITMAP ? bitmap_row_blank(y) : plane_row_blank(record, &kept));
	}
	return true;
}

/* Whether a layer's pixels would be those it has: the same records, runs and pages' words as when it was drawn; else
   what it is now is kept, for the next time */
static bool same_look(int index)
{
	layer_look *const look = &gl.looks[index];
	uint64_t pages[2][TILE_PAGES / 64] = { { 0 } };
	bool same = look->drawn && look->right == taken.frame.width - 1;

	layer_pages(index, pages);
	same = same && memcmp(look->pages, pages, sizeof(pages)) == 0
		&& memcmp(look->records, records[index], sizeof(records[index])) == 0
		&& memcmp(look->runs, runs_up[index], sizeof(runs_up[index])) == 0
		&& memcmp(look->empty, empty_rows[index], sizeof(empty_rows[index])) == 0;
	for (int slice = 0; slice < 2 && same; slice++)
		for (uint32_t page = 0; page < TILE_PAGES && same; page++)
			same = !has_page(pages[slice], page) || taken.page_changed[slice][page] <= look->change;
	if (same)
		return true;
	memcpy(look->pages, pages, sizeof(pages));
	memcpy(look->records, records[index], sizeof(records[index]));
	memcpy(look->runs, runs_up[index], sizeof(runs_up[index]));
	memcpy(look->empty, empty_rows[index], sizeof(empty_rows[index]));
	look->right = taken.frame.width - 1;
	look->change = taken.change;
	look->drawn = true;
	return false;
}

/* The words of 'pages' up, in a texture none of whose are older: the one drawn with now where it has them, else the next
   with those it lacks */
static void upload_cells(uint64_t pages[2][TILE_PAGES / 64])
{
	bool have = true;
	uint32_t (*up)[TILE_PAGES] = gl.cells_up[gl.turn[TEXTURE_CELLS]];

	for (int slice = 0; slice < 2 && have; slice++)
		for (uint32_t page = 0; page < TILE_PAGES && have; page++)
			have = !has_page(pages[slice], page) || up[slice][page] == taken.page_changed[slice][page];
	if (have)
		return;
	next_texture(TEXTURE_CELLS);
	up = gl.cells_up[gl.turn[TEXTURE_CELLS]];
	for (int slice = 0; slice < 2; slice++)
		for (uint32_t page = 0, to; page < TILE_PAGES; page = to)
		{
			for (to = page; to < TILE_PAGES && has_page(pages[slice], to)
				&& up[slice][to] != taken.page_changed[slice][to]; to++)
				up[slice][to] = taken.page_changed[slice][to];
			if (to == page)
				to++;
			else    /* (a page is two rows of the texture's) */
				upload(TEXTURE_CELLS, 0, (int)page * 2, slice, 256, (int)(to - page) * 2, 1, GL_RED_INTEGER,
					GL_UNSIGNED_SHORT, &taken.words[slice][page * PAGE_WORDS]);
		}
}

/* A rectangle of some rows ('from' to before 'to', all their columns) as two triangles' corners into 'into' */
static GLfloat *put_rows(GLfloat *into, int from, int to)
{
	const GLfloat y0 = 2.0f * (GLfloat)from / HEIGHT - 1.0f, y1 = 2.0f * (GLfloat)to / HEIGHT - 1.0f;
	const GLfloat corners[12] = { -1.0f, y0, 1.0f, y0, -1.0f, y1, 1.0f, y0, 1.0f, y1, -1.0f, y1 };

	memcpy(into, corners, sizeof(corners));
	return into + 12;
}

/* A layer drawn into its slice (its rows up, the textures bound): its rows that are not empty, which the mixing does not
   read, a plane's of one run by their own program */
static bool draw_layer(int index)
{
	static GLfloat corners[LAYER_PROGRAMS][HEIGHT * 12];
	GLfloat *end[LAYER_PROGRAMS] = { corners[LAYER_PLAIN], corners[LAYER_ALL] };

	for (int y = 0, from; y < HEIGHT; y = from)
	{
		int kind = -1;

		for (from = y; from < HEIGHT; from++)
		{
			const uint32_t word = records[index][from][3];
			const int here = empty_rows[index][from] ? -1
				: (word & ROW_KIND) == ROW_PLANE && (word & ROW_WHOLE) ? LAYER_PLAIN : LAYER_ALL;

			if (from == y)
				kind = here;
			else if (here != kind)
				break;
		}
		if (kind >= 0)
			end[kind] = put_rows(end[kind], y, from);
	}
	if (end[LAYER_PLAIN] == corners[LAYER_PLAIN] && end[LAYER_ALL] == corners[LAYER_ALL])
		return true;
	glBindFramebuffer(GL_FRAMEBUFFER, gl.framebuffer);
	glFramebufferTextureLayer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, gl.textures[TEXTURE_LAYERS], 0, index);
	if (!gl.slices_checked)
	{
		const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

		if (status != GL_FRAMEBUFFER_COMPLETE)
		{
			fprintf(stderr, "gl: the layers cannot be drawn into their texture (0x%04X)\n", status);
			return false;
		}
		gl.slices_checked = true;
	}
	/* (the frame's columns, of the slice's 416) */
	glViewport(0, 0, taken.frame.width, HEIGHT);
	for (int number = 0; number < LAYER_PROGRAMS; number++)
	{
		const layer_program *const program = &gl.layers[number];

		if (end[number] == corners[number])
			continue;
		glUseProgram(program->number);
		glUniform1i(program->slice, index);
		glUniform1i(program->planes, taken.own_cells ? 1 : 0);
		glUniform1i(program->right, taken.frame.width - 1);
		glVertexAttribPointer(ATTRIBUTE_CORNER, 2, GL_FLOAT, GL_FALSE, 0, corners[number]);
		glDrawArrays(GL_TRIANGLES, 0, (GLsizei)((end[number] - corners[number]) / 2));
	}
	glVertexAttribPointer(ATTRIBUTE_CORNER, 2, GL_FLOAT, GL_FALSE, 0, rectangle_corners);
	return true;
}

/* The mixing's layers drawn, those that are not as they were (the rows put already) */
static bool draw_layers(void)
{
	uint64_t pages[2][TILE_PAGES / 64] = { { 0 } };
	int stale = 0;
	bool some_runs = false;
	bool drawn = true;

	for (int index = 0; index < LAYERS; index++)
	{
		if (!((taken.layers >> index) & 1))
			continue;
		if (same_look(index))
		{
			taken.counts.layers_kept++;
			continue;
		}
		stale |= 1 << index;
		taken.counts.layers_drawn++;
		layer_pages(index, pages);
		for (int y = 0; y < HEIGHT && !some_runs; y++)
			some_runs = !empty_rows[index][y] && (records[index][y][3] & ROW_KIND) != ROW_TEXT
				&& !(records[index][y][3] & ROW_WHOLE);
	}
	if (!stale)
		return true;
	upload_cells(pages);
	next_texture(TEXTURE_RECORDS);
	if (some_runs)
		next_texture(TEXTURE_RUNS);
	for (int index = 0; index < LAYERS; index++)
		if ((stale >> index) & 1)
		{
			upload(TEXTURE_RECORDS, 0, 0, index, HEIGHT, 1, 1, GL_RGBA_INTEGER, GL_UNSIGNED_INT, records[index]);
			if (some_runs)
				upload(TEXTURE_RUNS, 0, 0, index, 16, HEIGHT, 1, GL_RED_INTEGER, GL_UNSIGNED_SHORT, runs_up[index]);
		}
	bind_textures();
	for (int index = 0; index < LAYERS && drawn; index++)
		if ((stale >> index) & 1)
			drawn = draw_layer(index);
	if (!drawn)
		memset(gl.looks, 0, sizeof(gl.looks));
	return drawn;
}

/* ---- the sprites ---- */

/* A sprites' buffer's two planes (the pixels, the shadows) the sprites' framebuffer's */
static bool attach_sprite_buffer(int buffer)
{
	glBindFramebuffer(GL_FRAMEBUFFER, gl.sprite_framebuffer);
	glFramebufferTextureLayer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, gl.textures[TEXTURE_LAYERS], 0, SLICE_SPRITES + buffer);
	glFramebufferTextureLayer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT1, gl.textures[TEXTURE_SHADOWS], 0, buffer);
	if (!gl.sprites_checked)
	{
		const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

		if (status != GL_FRAMEBUFFER_COMPLETE)
		{
			fprintf(stderr, "gl: the sprites cannot be drawn into their buffers (0x%04X)\n", status);
			return false;
		}
		gl.sprites_checked = true;
	}
	return true;
}

/* A word of 32 bits of the list's memory as sprites' graphics (video_draw.c's sprite_graphics: the low byte of each of
   its words first) */
static uint32_t list_graphics(const sprite_list *list, uint32_t index)
{
	const uint16_t *const words = &list->entries[(index & 0x7fffu) >> 2].word[(index & 3u) * 2];
	const uint32_t first = words[0], second = words[1];

	return (first & 0xffu) << 24 | (first >> 8) << 16 | (second & 0xffu) << 8 | second >> 8;
}

/* A list's sprites up: their words, 32 sprites a row of the texture, and the list's memory where one draws from it */
static void upload_sprites(const sprite_list *list)
{
	const int full_rows = (int)(list->count / SPRITES_ACROSS);
	const int left = (int)(list->count % SPRITES_ACROSS);

	next_texture(TEXTURE_SPRITES);
	if (full_rows)
		upload(TEXTURE_SPRITES, 0, 0, 0, SPRITES_ACROSS * 8, full_rows, 1, GL_RGBA_INTEGER, GL_UNSIGNED_INT, list->sprites);
	if (left)
		upload(TEXTURE_SPRITES, 0, full_rows, 0, left * 8, 1, 1, GL_RGBA_INTEGER, GL_UNSIGNED_INT,
			list->sprites[(size_t)full_rows * SPRITES_ACROSS]);
	if (list->from_ram)
	{
		static uint32_t words[256 * 128];

		for (uint32_t index = 0; index < 256 * 128; index++)
			words[index] = list_graphics(list, index);
		next_texture(TEXTURE_SPRITE_RAM);
		upload(TEXTURE_SPRITE_RAM, 0, 0, 0, 256, 128, 1, GL_RED_INTEGER, GL_UNSIGNED_INT, words);
	}
}

/* A sprite's rectangle as its pixels are drawn (its columns and rows within the inside clip and the buffer), as
   two triangles' corners into 'into'; false when it draws none */
static bool sprite_corners(const uint32_t *sprite, uint32_t number, GLfloat *into)
{
	const bool leftwards = (sprite[SPRITE_FLAGS] & SPRITE_LEFTWARDS) != 0;
	const bool upwards = (sprite[SPRITE_FLAGS] & SPRITE_UPWARDS) != 0;
	const int x = (int)sprite[SPRITE_X], x_end = (int)sprite[SPRITE_X_END];
	const int y = (int)sprite[SPRITE_Y], y_end = (int)sprite[SPRITE_Y_END];
	int left = leftwards ? x_end + 1 : x, right = leftwards ? x : x_end - 1;
	int top = upwards ? y_end + 1 : y, bottom = upwards ? y : y_end - 1;
	const int inside_left = (int)sprite[SPRITE_INSIDE], inside_right = (int)sprite[SPRITE_INSIDE + 1];
	const int inside_top = (int)sprite[SPRITE_INSIDE + 2], inside_bottom = (int)sprite[SPRITE_INSIDE + 3];

	if (left < inside_left)
		left = inside_left;
	if (left < -SPRITES_LEFT)
		left = -SPRITES_LEFT;
	if (right > inside_right)
		right = inside_right;
	if (right > WIDTH - 1)
		right = WIDTH - 1;
	if (top < inside_top)
		top = inside_top;
	if (top < 0)
		top = 0;
	if (bottom > inside_bottom)
		bottom = inside_bottom;
	if (bottom > HEIGHT - 1)
		bottom = HEIGHT - 1;
	if (left > right || top > bottom)
		return false;
	{
		const GLfloat x0 = 2.0f * (GLfloat)(left + SPRITES_LEFT) / SPRITES_WIDTH - 1.0f;
		const GLfloat x1 = 2.0f * (GLfloat)(right + 1 + SPRITES_LEFT) / SPRITES_WIDTH - 1.0f;
		const GLfloat y0 = 2.0f * (GLfloat)top / HEIGHT - 1.0f, y1 = 2.0f * (GLfloat)(bottom + 1) / HEIGHT - 1.0f;
		const GLfloat corners[6][2] = { { x0, y0 }, { x1, y0 }, { x0, y1 }, { x1, y0 }, { x1, y1 }, { x0, y1 } };

		for (int corner = 0; corner < 6; corner++)
		{
			into[corner * 3] = corners[corner][0];
			into[corner * 3 + 1] = corners[corner][1];
			into[corner * 3 + 2] = (GLfloat)number;
		}
	}
	return true;
}

/* Whether a shadow sprite covers its whole rectangle, as a menu's page darkened does: a few words' pens over all of it,
   none of them transparent */
static bool sprite_covers(const uint32_t *sprite, const sprite_list *list)
{
	const uint32_t flags = sprite[SPRITE_FLAGS];
	const int64_t across = (int64_t)(int32_t)sprite[SPRITE_X_END] - (int32_t)sprite[SPRITE_X];
	const int64_t down = (int64_t)(int32_t)sprite[SPRITE_Y_END] - (int32_t)sprite[SPRITE_Y];
	const uint64_t columns = (uint64_t)(across < 0 ? -across : across), rows = (uint64_t)(down < 0 ? -down : down);
	const uint32_t bits = flags & SPRITE_BITS8 ? 8 : 4, last_pen = 32 / bits - 1;
	const uint32_t transparent = sprite[SPRITE_TRANSPARENT];
	uint64_t last;

	if (!(flags & SPRITE_SHADOW) || !(flags & SPRITE_INDIRECT) || columns == 0 || rows == 0
		|| columns > 0xffff || rows > 0xffff)
		return false;
	last = ((columns - 1) * sprite[SPRITE_X_ZOOM]) >> 16;
	/* (a row of the graphics' alone, of four words at the most, and no end code to look for) */
	if (last > 4 * last_pen || (last > last_pen && sprite[SPRITE_END_PEN] != 0)
		|| ((((rows - 1) * sprite[SPRITE_Y_ZOOM]) >> 16) != 0 && sprite[SPRITE_SOURCE_WIDTH] != 0))
		return false;
	for (uint32_t step = 0; step <= last; step++)
	{
		const uint32_t index = step & last_pen;
		const uint32_t address = sprite[SPRITE_ADDRESS] + step / (last_pen + 1);
		const uint32_t word = flags & SPRITE_FROM_RAM ? list_graphics(list, address)
			: rom_word(sprite[SPRITE_BANK] << 20 | (address & 0xfffffu));
		const uint32_t pen = (word >> (32 - (index + 1) * bits)) & ((1u << bits) - 1);
		const uint32_t entry = bits == 8 ? pen >> 4 : pen;
		const uint32_t pixel = ((sprite[SPRITE_TABLE + entry / 2] >> (16 * (entry & 1))) & 0xffffu)
			| (bits == 8 ? pen & 15u : 0);

		if (pen == (index == 0 || index == last_pen ? sprite[SPRITE_END_PEN] : 0) || (pixel & transparent) == transparent)
			return false;
	}
	return true;
}

/* The rectangle at 'corners' (sprite_corners') without the sprite's outside clip, for SPRITE_COVER, which does not look
   at it: up to COVER_PARTS rectangles in its place, as many as it says */
enum { COVER_PARTS = 4 };

static int leave_outside_clip(const uint32_t *sprite, GLfloat *corners)
{
	const int32_t *const outside = (const int32_t *)&sprite[SPRITE_OUTSIDE];    /* left, right, top, bottom */
	const GLfloat x0 = corners[0], y0 = corners[1], x1 = corners[3], y1 = corners[7], number = corners[2];
	GLfloat left = 2.0f * (GLfloat)(outside[0] + SPRITES_LEFT) / SPRITES_WIDTH - 1.0f;
	GLfloat right = 2.0f * (GLfloat)(outside[1] + 1 + SPRITES_LEFT) / SPRITES_WIDTH - 1.0f;
	GLfloat top = 2.0f * (GLfloat)outside[2] / HEIGHT - 1.0f, bottom = 2.0f * (GLfloat)(outside[3] + 1) / HEIGHT - 1.0f;
	int parts = 0;

	if (outside[0] > outside[1] || outside[2] > outside[3] || left >= x1 || right <= x0 || top >= y1 || bottom <= y0)
		return 1;
	left = left < x0 ? x0 : left;
	right = right > x1 ? x1 : right;
	top = top < y0 ? y0 : top;
	bottom = bottom > y1 ? y1 : bottom;
	{
		const GLfloat around[COVER_PARTS][4] = { { x0, y0, x1, top }, { x0, bottom, x1, y1 }, { x0, top, left, bottom },
			{ right, top, x1, bottom } };

		for (int part = 0; part < COVER_PARTS; part++)
		{
			const GLfloat *const at = around[part];
			const GLfloat six[6][2] = { { at[0], at[1] }, { at[2], at[1] }, { at[0], at[3] }, { at[2], at[1] },
				{ at[2], at[3] }, { at[0], at[3] } };

			if (at[0] >= at[2] || at[1] >= at[3])
				continue;
			for (int corner = 0; corner < 6; corner++)
			{
				corners[(parts * 6 + corner) * 3] = six[corner][0];
				corners[(parts * 6 + corner) * 3 + 1] = six[corner][1];
				corners[(parts * 6 + corner) * 3 + 2] = number;
			}
			parts++;
		}
	}
	return parts;
}

/* What the sprites drawn next write: their pixels and their shadow, or as a shadow only this. The pixels are masked
   then, the draw buffers as they were: a GPU that draws by tiles (a Raspberry Pi's, a phone's) keeps its tiles, where
   other draw buffers have it write them all out and read them back (OutRunners' issue 86). Where OpenGL ES cannot mask
   one alone, the draw buffers change */
static void write_pixels(bool written)
{
	const GLenum buffers[2] = { written ? GL_COLOR_ATTACHMENT0 : GL_NONE, GL_COLOR_ATTACHMENT1 };

	if (gl.colour_mask)
		gl.colour_mask(0, written, written, written, written);
	else
		glDrawBuffers(2, buffers);
}

/* The shortest program that draws a sprite of these flags */
static int program_of(uint32_t flags)
{
	switch (flags & (SPRITE_BITS8 | SPRITE_INDIRECT | SPRITE_FROM_RAM))
	{
	case SPRITE_INDIRECT:
		return SPRITE_TABLE_4;
	case 0:
		return SPRITE_DIRECT_4;
	case SPRITE_BITS8 | SPRITE_INDIRECT:
		return SPRITE_TABLE_8;
	default:
		return SPRITE_ALL;
	}
}

static void clear_sprite_buffer(GLuint pixel)
{
	static const GLenum both[2] = { GL_COLOR_ATTACHMENT0, GL_COLOR_ATTACHMENT1 };
	const GLuint fill[4] = { pixel, 0, 0, 0 };
	const GLuint none[4] = { 0, 0, 0, 0 };

	glDrawBuffers(2, both);
	glClearBufferuiv(GL_COLOR, 0, fill);
	glClearBufferuiv(GL_COLOR, 1, none);
}

/* The list the frame shows drawn into its buffer, where it is not there: cleared, then its sprites in their order, a run
   of them of one kind (shadows or not) and one program a draw */
static bool draw_sprites(void)
{
	const uint32_t shown = taken.frame_list ? taken.frame_list - 1 : 0;
	const int buffer = (int)(shown % SPRITE_BUFFERS);
	const sprite_list *const list = &taken.lists[shown % LISTS];
	GLsizei corners = 0;
	GLint run_start = 0;
	int run_program = -1;
	bool run_shadow = false;

	if (!gl.buffers_ready)
	{
		/* (as picture_init leaves them) */
		for (int each = 0; each < SPRITE_BUFFERS; each++)
		{
			if (!attach_sprite_buffer(each))
				return false;
			clear_sprite_buffer(0);
			gl.buffer_lists[each] = 0;
			gl.buffer_screens[each] = 416;
		}
		gl.buffers_ready = true;
	}
	if (gl.buffer_lists[buffer] == shown)
		return true;
	if (list->count * (size_t)(COVER_PARTS * 18) > gl.corner_room)
	{
		GLfloat *const grown = realloc(gl.corners, list->count * (size_t)(COVER_PARTS * 18) * sizeof(GLfloat));

		if (!grown)
			return false;
		gl.corners = grown;
		gl.corner_room = list->count * (size_t)(COVER_PARTS * 18);
	}
	if (list->count)
		upload_sprites(list);
	bind_textures();
	if (!attach_sprite_buffer(buffer))
		return false;
	clear_sprite_buffer(0xffff);
	gl.buffer_lists[buffer] = shown;
	gl.buffer_screens[buffer] = list->settings.wide ? 416 : 320;
	glViewport(0, 0, SPRITES_WIDTH, HEIGHT);
	glVertexAttribPointer(ATTRIBUTE_CORNER, 3, GL_FLOAT, GL_FALSE, 0, gl.corners);
	for (uint32_t sprite = 0; sprite <= list->count; sprite++)
	{
		const uint32_t *const words = sprite < list->count ? list->sprites[sprite] : NULL;
		const bool shadow = words && (words[SPRITE_FLAGS] & SPRITE_SHADOW);
		GLsizei parts = 1;    /* (its rectangles) */
		int program;

		if (words && !sprite_corners(words, sprite, &gl.corners[(size_t)corners * 3]))
			continue;
		program = words ? program_of(words[SPRITE_FLAGS]) : -1;
		if (shadow && sprite_covers(words, list))
		{
			program = SPRITE_COVER;
			parts = leave_outside_clip(words, &gl.corners[(size_t)corners * 3]);
		}
		if (program != run_program || shadow != run_shadow)
		{
			if (corners > run_start)
			{
				write_pixels(!run_shadow);
				glUseProgram(gl.sprites[run_program].number);
				glUniform1i(gl.sprites[run_program].ends_slice, gl.rom_slices);
				glDrawArrays(GL_TRIANGLES, run_start, corners - run_start);
			}
			run_program = program;
			run_shadow = shadow;
			run_start = corners;
		}
		corners += 6 * parts;
	}
	write_pixels(true);    /* (nothing masked: the clears, and what SDL draws) */
	glVertexAttribPointer(ATTRIBUTE_CORNER, 2, GL_FLOAT, GL_FALSE, 0, rectangle_corners);
	return true;
}

/* ---- the mixing ---- */

/* An entry of a list's as the mixing reads it */
static void put_order(uint16_t *entry, const struct video_mix_layer *layer)
{
	entry[0] = layer->palette_base;
	entry[1] = layer->sprite_blend;
	entry[2] = (uint16_t)(layer->blend | (layer->offsets & 3) << 8 | (layer->shift & 3) << 10);
	entry[3] = layer->index;
}

/* The sprite groups' lists of layers up, without the layers with nothing in them ('blank'), down to the backdrop, which
   every pixel stops at; and which program mixes them. The short programs' have the layers but the sprites first (as the
   sprites' number, empty always, where there are fewer), then the backdrop's entry and the sprites'; and in the ninth how
   many layers are over the sprites */
static int put_orders(int blank)
{
	static uint16_t orders[16][ORDER_WIDTH][4], up[16][ORDER_WIDTH][4];
	static bool any_up;
	const struct video_mix_list *const mix = &taken.frame.mix;
	struct video_mix_layer lists[16][8];
	int counts[16];
	int layers = 0;    /* (but the sprites and the backdrop; the same in every group) */
	int program = MIX_PLAIN_4;
	int most;

	for (int group = 0; group <= mix->group_mask; group++)
	{
		int under = 0;

		counts[group] = 0;
		layers = 0;
		for (int k = 0; k < 8; k++)
		{
			const struct video_mix_layer *const layer = &mix->orders[group][k];

			if (layer->index < VIDEO_MIX_SPRITES)
			{
				if ((blank >> layer->index) & 1)
					continue;
				layers++;
			}
			lists[group][counts[group]++] = *layer;
			if (layer->index == VIDEO_MIX_BACKDROP)
				break;
		}
		/* a layer that blends with none of those under it does not (with the sprites under it, it is let look: a
		   shadow it goes past darkens it) */
		for (int k = counts[group] - 1; k >= 0; k--)
		{
			struct video_mix_layer *const layer = &lists[group][k];

			if (!(layer->blend & under) && !(under & 1 << VIDEO_MIX_SPRITES))
				layer->blend = 0;
			if (layer->blend)
				program = MIX_ALL;
			under |= 1 << layer->index;
		}
	}
	if (program != MIX_ALL && layers > 4)
		program = MIX_PLAIN_6;
	if (!gl.mixers[program].number)
		program = MIX_ALL;
	most = program == MIX_PLAIN_4 ? 4 : 6;
	memset(orders, 0, sizeof(orders));
	for (int group = 0; group <= mix->group_mask; group++)
	{
		uint32_t list = 0;
		int number = 0;
		int above = most + 1;    /* (a group under the backdrop has no sprites in its list: none is shown) */

		for (int k = 0; k < counts[group]; k++)
		{
			const struct video_mix_layer *const layer = &lists[group][k];
			int at = k;

			if (program != MIX_ALL)
			{
				if (layer->index == VIDEO_MIX_SPRITES)
					above = number;
				at = layer->index == VIDEO_MIX_SPRITES ? most + 1 : layer->index == VIDEO_MIX_BACKDROP ? most : number++;
			}
			put_order(orders[group][at], layer);
			if (program == MIX_ALL || at < most)
				list |= (uint32_t)layer->index << (3 * at);
		}
		for (; program != MIX_ALL && number < most; number++)
			list |= (uint32_t)VIDEO_MIX_SPRITES << (3 * number);
		orders[group][8][0] = (uint16_t)(list & 0xfff);
		orders[group][8][1] = (uint16_t)(list >> 12);
		orders[group][8][2] = (uint16_t)above;
	}
	if (!any_up || memcmp(up, orders, sizeof(up)) != 0)
	{
		memcpy(up, orders, sizeof(up));
		any_up = true;
		next_texture(TEXTURE_ORDERS);
		upload(TEXTURE_ORDERS, 0, 0, 0, ORDER_WIDTH, 16, 1, GL_RGBA_INTEGER, GL_UNSIGNED_SHORT, orders);
	}
	return program;
}

/* The palette up, where it changed: its rows of 128 from the first to the last that did since that texture's turn */
static void upload_colours(void)
{
	int first = 128, last = -1;

	if (gl.colours_up[gl.turn[TEXTURE_COLOURS]] >= taken.colours_change)
		return;
	next_texture(TEXTURE_COLOURS);
	for (int row = 0; row < 128; row++)
		if (taken.colours_changed[row] > gl.colours_up[gl.turn[TEXTURE_COLOURS]])
		{
			first = first < row ? first : row;
			last = row;
		}
	if (last >= first)
		upload(TEXTURE_COLOURS, 0, first, 0, 128, last - first + 1, 1, GL_RED_INTEGER, GL_UNSIGNED_SHORT,
			&taken.colours[first * 128]);
	gl.colours_up[gl.turn[TEXTURE_COLOURS]] = taken.change;
}

/* The rows' empty layers and the backdrop's colour, up where they changed; the layers with nothing in any row, a bit each */
static int upload_rows(void)
{
	static uint16_t rows[HEIGHT][2];
	int blank = (1 << LAYERS) - 1;

	for (int y = 0; y < HEIGHT; y++)
	{
		uint16_t empty = 1u << VIDEO_MIX_SPRITES;    /* (no layer's: the short programs' lists end in it) */

		for (int index = 0; index < LAYERS; index++)
			if (!((taken.layers >> index) & 1) || empty_rows[index][y])
				empty |= (uint16_t)(1u << index);
		blank &= empty;
		rows[y][0] = empty;
		rows[y][1] = taken.frame.backdrop[y];
	}
	if (memcmp(rows, gl.rows, sizeof(rows)) != 0)    /* (never so the first time: the sprites' bit) */
	{
		memcpy(gl.rows, rows, sizeof(rows));
		next_texture(TEXTURE_ROWS);
		upload(TEXTURE_ROWS, 0, 0, 0, HEIGHT, 1, 1, GL_RG_INTEGER, GL_UNSIGNED_SHORT, rows);
	}
	return blank;
}

/* Whether the GPU draws the frame as video_draw.c does (its layers' rows put, in the CPU's memory) */
static bool put_layers(void)
{
	for (int index = 0; index < LAYERS; index++)
		if (((taken.layers >> index) & 1) && !put_records(index))
			return false;
	return true;
}

/* The frame's layers and sprites drawn and its mixing up: the program that mixes it, or why the CPU has to draw it, as
   -1 less the reason. The graphics go up first: which rows are empty is told by the tiles' lines, made with them */
static int prepare(void)
{
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
	if (!upload_graphics())
		return -1 - GL_MIXER_FAILED;
	if (!put_layers())
		return -1 - GL_MIXER_WINDOWS;
	if (!draw_layers() || !draw_sprites())
		return -1 - GL_MIXER_FAILED;
	upload_colours();
	return put_orders(upload_rows());
}

/* The state the mixer draws with, SDL's kept */
static void begin(gl_state *state)
{
	keep_state(state);
	glDisable(GL_SCISSOR_TEST);
	glDisable(GL_BLEND);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glVertexAttribPointer(ATTRIBUTE_CORNER, 2, GL_FLOAT, GL_FALSE, 0, rectangle_corners);
	glEnableVertexAttribArray(ATTRIBUTE_CORNER);
}

static bool give_up(enum gl_mixer_reason reason)
{
	taken.counts.cpu[reason]++;
	return false;
}

bool gl_mixer_draw(SDL_Renderer *renderer, SDL_Texture *texture, const SDL_Rect *place, int first)
{
	const struct video_mix_list *const mix = &taken.frame.mix;
	const int buffer = (int)((taken.frame_list ? taken.frame_list - 1 : 0) % SPRITE_BUFFERS);
	const mixer_program *mixer;
	int program = 0;
	GLuint number;
	gl_state state;

	if (!gl.ready || !taken.taken || place->w <= 0 || place->h != HEIGHT || first < 0
		|| first + place->w > taken.frame.width)
		return false;
	SDL_FlushRenderer(renderer);
	number = texture_number(texture);
	if (!number)
		return give_up(GL_MIXER_FAILED);
	begin(&state);
	if (!taken.black)
		program = prepare();
	if (program < 0 || !attach(number))
	{
		put_state_back(&state);
		return give_up(program < 0 ? (enum gl_mixer_reason)(-1 - program) : GL_MIXER_FAILED);
	}
	glViewport(place->x, place->y, place->w, place->h);
	if (taken.black)
		glUseProgram(gl.black_program);
	else
	{
		bind_textures();
		mixer = &gl.mixers[program];
		glUseProgram(mixer->number);
		glUniform2i(mixer->place, place->x, place->y);
		glUniform1i(mixer->first, first);
		glUniform1i(mixer->last_column, taken.frame.width - 1);
		glUniform2i(mixer->flips, mix->sprites_flip_x, mix->sprites_flip_y);
		glUniform1i(mixer->group_shift, mix->group_shift);
		glUniform1i(mixer->group_mask, mix->group_mask);
		glUniform1i(mixer->shadow_mask, mix->shadow_mask);
		glUniform1i(mixer->sprite_bits, mix->sprite_bits);
		glUniform1i(mixer->shadow_pen, mix->shadow_pen);
		glUniform1i(mixer->blend_factor, mix->blend_factor);
		glUniform3iv(mixer->offsets, 3, &mix->offsets[0][0]);
		glUniform1i(mixer->sprite_buffer, buffer);
		glUniform1i(mixer->sprites_first, SPRITES_LEFT - taken.frame.side);
		/* (a list that went out for the wider picture, in a frame the game draws 416 wide after all: what is past the
		   sprites' screen was drawn for a side it does not have) */
		glUniform1i(mixer->sprites_end, taken.frame.side ? taken.frame.width : gl.buffer_screens[buffer]);
		glUniform1i(mixer->swap, gl.swap_red_blue);
	}
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
#ifdef SEGASONIC_PACE_TEST
	{
		/* (a slow GPU on a computer, for what watches the frames' pace: the frame mixed SLOW_GPU times more from the
		   frame SLOW_GPU_FROM to the frame SLOW_GPU_TO, the same pixels each time) */
		const char *const asked = SDL_getenv("SLOW_GPU"), *const from = SDL_getenv("SLOW_GPU_FROM");
		const char *const to = SDL_getenv("SLOW_GPU_TO");
		const bool slow = asked && (!from || taken.change >= SDL_strtoul(from, NULL, 10))
			&& (!to || taken.change <= SDL_strtoul(to, NULL, 10));

		for (unsigned long again = slow ? SDL_strtoul(asked, NULL, 10) : 0; again > 0; again--)
			glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	}
#endif
	put_state_back(&state);
	taken.counts.drawn++;
	if (taken.black)
		taken.counts.black++;
	else if (program == MIX_ALL)
		taken.counts.blended++;
	else
		taken.counts.plain++;
	return true;
}

bool gl_mixer_read(SDL_Renderer *renderer, SDL_Texture *texture, const SDL_Rect *place, uint32_t *pixels, int row)
{
	static uint8_t bytes[WIDTH * HEIGHT * 4];
	GLuint number;
	gl_state state;

	if (!gl.ready || place->w <= 0 || place->h <= 0 || place->w > WIDTH || place->h > HEIGHT)
		return false;
	SDL_FlushRenderer(renderer);
	number = texture_number(texture);
	if (!number)
		return false;
	keep_state(&state);
	if (!attach(number))
	{
		put_state_back(&state);
		return false;
	}
	glPixelStorei(GL_PACK_ROW_LENGTH, 0);
	glPixelStorei(GL_PACK_ALIGNMENT, 1);
	glReadPixels(place->x, place->y, place->w, place->h, GL_RGBA, GL_UNSIGNED_BYTE, bytes);
	put_state_back(&state);
	for (int y = 0; y < place->h; y++)
		for (int x = 0; x < place->w; x++)
		{
			const uint8_t *const at = &bytes[((size_t)y * (size_t)place->w + (size_t)x) * 4];
			const uint32_t red = gl.swap_red_blue ? at[2] : at[0];
			const uint32_t blue = gl.swap_red_blue ? at[0] : at[2];

			pixels[(size_t)y * (size_t)row + (size_t)x] = red << 16 | (uint32_t)at[1] << 8 | blue;
		}
	return true;
}

bool gl_mixer_overlay(SDL_Renderer *renderer, SDL_Texture *texture, const SDL_Rect *place, const uint32_t *pixels,
	int row)
{
	static uint32_t up[WIDTH * HEIGHT];    /* (the picture in the texture, 'up_width' pixels a row) */
	static int up_width;
	bool same = place->w == up_width;
	GLuint number;
	gl_state state;

	if (!gl.ready || !gl.overlay_program || place->w <= 0 || place->w > WIDTH || place->h != HEIGHT)
		return false;
	for (int y = 0; y < HEIGHT && same; y++)
		same = memcmp(&up[y * place->w], &pixels[(size_t)y * (size_t)row], (size_t)place->w * sizeof(*up)) == 0;
	SDL_FlushRenderer(renderer);
	number = texture_number(texture);
	if (!number)
		return false;
	begin(&state);
	if (!attach(number))
	{
		put_state_back(&state);
		return false;
	}
	glActiveTexture(GL_TEXTURE0 + (GLenum)UNIT_OF(TEXTURE_OVERLAY));
	glBindTexture(GL_TEXTURE_2D_ARRAY, gl.textures[TEXTURE_OVERLAY]);
	if (!same)
	{
		/* (up again only when it changed: a page of CONTROLS stays the same for many frames) */
		for (int y = 0; y < HEIGHT; y++)
			memcpy(&up[y * place->w], &pixels[(size_t)y * (size_t)row], (size_t)place->w * sizeof(*up));
		up_width = place->w;
		glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
		glTexSubImage3D(GL_TEXTURE_2D_ARRAY, 0, 0, 0, 0, place->w, HEIGHT, 1, GL_RED_INTEGER, GL_UNSIGNED_INT, up);
	}
	glUseProgram(gl.overlay_program);
	glUniform2i(gl.overlay_place, place->x, place->y);
	glUniform1i(gl.overlay_swap, gl.swap_red_blue);
	glViewport(place->x, place->y, place->w, place->h);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	put_state_back(&state);
	return true;
}
