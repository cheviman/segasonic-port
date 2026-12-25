/**
 *    Name:        pixels.c
 *    Description: the picture's pixels in the window, as OPTIONS > VIDEO's PIXELS has them (pixels.h)
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    SHARP and BILINEAR are the picture straight to the window. SMOOTH ("sharp bilinear") is the picture a whole number
 *    of times its size with sharp pixels, that softened the rest of the way, so only the pixels' edges blend; CRT is that
 *    times the texture of its look, the size the picture is shown at. Where SDL's renderer is a GL one, the GPU's own
 *    shader draws those two in one go, and CRT ARCADE (gl_present.c); elsewhere they take a picture of that size and
 *    the look over it, and CRT ARCADE is CRT. As outrunners-port's, whose window has the same kinds.
 */
#include "pixels.h"

#ifndef SEGASONIC_SDL2_LAYER
#include "gl_present.h"
#endif

#include <math.h>
#include <stdint.h>

static SDL_Renderer *renderer;

/* The picture pixels_draw draws, as pixels_prepare had it */
static SDL_Texture *texture;
static SDL_Rect from, to;
static int kind;

static SDL_Texture *scaled;           /* smooth pixels with no shader: the picture a whole number of times its size */
static int scaled_times, scaled_width, scaled_height;
static SDL_FRect whole;               /* the part of it the picture takes */

/* CRT's and CRT SOFT's look (outrunners-port's issue 82: CRT heavy for some, the lighter one beside it, its three in
   segasonic.ini: crt_soft_scanlines, crt_soft_mask and crt_soft_vignette, each 0 to 100) */
static struct crt_look
{
	double scanline_dark;    /* how much the scanlines' edges darken (their middles keep it all) */
	double mask;             /* the other two channels in a phosphor column */
	double vignette;         /* how much the corners darken */
} crt_looks[2] = { { 0.45, 0.80, 0.18 }, { 0.25, 0.92, 0.10 } };

static SDL_Texture *crt_overlay;
static int crt_width, crt_height, crt_rows, crt_soft;

/* What a line of a picture of 'height' lines keeps of its numbers for its game row's scanline: all in the row's middle,
   less toward its edges. The eye adds up the light of the lines, and few sizes are a whole number of times the game's:
   the lines fall on another place of each row, and whatever the scanline has besides one plain wave a row comes out as
   bands down the picture, darker lines (outrunners-port's issue 89, a sine's half on the numbers) or lighter ones (its
   issue 93, by the line's place among its row's). So the light is that one wave, a cosine by where the line's middle falls between its row's
   edges, and the numbers are what gives that light on a screen: no size has bands (tools/check_crt.py). The wave's
   depth, SCANLINE_DEPTH of 'dark', is the one that takes as much light as the sine did.
   Under three lines a row the lines are too few to draw the wave alike in each row, and it would come and go down the
   picture, more slowly the nearer to two: it is fainter there, none just over two. Two lines a row (640x448: an
   Anbernic) are both as far from the middle, as dark as each other: the first keeps all
   its light and the second gives up what both would. Under two there is no room for a scanline: none */
#define SCREEN_GAMMA 2.2      /* (a screen's light, of its numbers from 0 to 1) */
#define SCANLINE_DEPTH 1.55

static double scanline(int y, int height, int rows, double dark)
{
	const double lines = (double)height / rows;
	double depth, dimmed;

	if (height < 2 * rows)
		return 1.0;
	if (height == 2 * rows)
		return y % 2 ? 1.0 - dark * (2.0 - sqrt(2.0)) : 1.0;
	depth = (1.0 - pow(1.0 - dark, SCANLINE_DEPTH)) * SDL_min(1.0, lines - 2.0);
	dimmed = 0.5 + 0.5 * cos(2.0 * 3.14159265358979 * (y + 0.5) / lines);    /* 1 at the row's edges, 0 in its middle */
	return pow(1.0 - depth * dimmed, 1.0 / SCREEN_GAMMA);
}

/* For each pixel of the shown picture: its game row's scanline, the column's phosphor (red, green, blue in turn), and
   the vignette toward the edges */
static void make_crt_overlay(int width, int height, int rows, int soft)
{
	const struct crt_look *const look = &crt_looks[soft];
	uint32_t *pixels;
	int pitch = 0;

	if (crt_overlay && crt_width == width && crt_height == height && crt_rows == rows && crt_soft == soft)
		return;
	if (crt_overlay)
		SDL_DestroyTexture(crt_overlay);
	crt_overlay = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, width, height);
	crt_width = width;
	crt_height = height;
	crt_rows = rows;
	crt_soft = soft;
	if (!crt_overlay || !SDL_LockTexture(crt_overlay, NULL, (void **)&pixels, &pitch))
		return;
	for (int y = 0; y < height; y++)
	{
		const double scan = scanline(y, height, rows, look->scanline_dark);
		const double dy = (2.0 * y / height - 1.0);

		for (int x = 0; x < width; x++)
		{
			const double dx = (2.0 * x / width - 1.0);
			const double light = scan * (1.0 - look->vignette * (dx * dx * dy * dy));
			const int phosphor = x % 3;
			const int red = (int)(255.0 * light * (phosphor == 0 ? 1.0 : look->mask));
			const int green = (int)(255.0 * light * (phosphor == 1 ? 1.0 : look->mask));
			const int blue = (int)(255.0 * light * (phosphor == 2 ? 1.0 : look->mask));

			pixels[y * (pitch / 4) + x] = 0xFF000000u | (uint32_t)red << 16 | (uint32_t)green << 8 | (uint32_t)blue;
		}
	}
	SDL_UnlockTexture(crt_overlay);
	SDL_SetTextureBlendMode(crt_overlay, SDL_BLENDMODE_MOD);
}

/* CRT ARCADE's tube (gl_present_set_tube), its three in segasonic.ini: crt_arcade_curve, crt_arcade_mask and
   crt_arcade_glow, each 0 to 100. The glass flat at first */
#ifndef SEGASONIC_SDL2_LAYER
static struct
{
	float curve, mask, glow;
} crt_tube = { 0.0f, 0.40f, 0.10f };
#endif

void pixels_set_looks(double soft_scanlines, double soft_mask, double soft_vignette, double arcade_curve,
	double arcade_mask, double arcade_glow)
{
	const struct crt_look soft = { soft_scanlines / 100.0, soft_mask / 100.0, soft_vignette / 100.0 };

	if (soft.scanline_dark != crt_looks[1].scanline_dark || soft.mask != crt_looks[1].mask
		|| soft.vignette != crt_looks[1].vignette)
	{
		crt_looks[1] = soft;
		if (crt_soft)
			crt_width = 0;    /* (its texture made again) */
	}
#ifndef SEGASONIC_SDL2_LAYER
	crt_tube.curve = (float)(arcade_curve / 100.0);
	crt_tube.mask = (float)(arcade_mask / 100.0);
	crt_tube.glow = (float)(arcade_glow / 100.0);
#else
	(void)arcade_curve, (void)arcade_mask, (void)arcade_glow;
#endif
}

bool pixels_has_arcade(SDL_Renderer *of)
{
#ifndef SEGASONIC_SDL2_LAYER
	return of && gl_present_open(of) && gl_present_has_arcade();    /* (no renderer yet: not known) */
#else
	(void)of;
	return false;
#endif
}

static bool is_crt(void)
{
	return kind == PIXELS_CRT || kind == PIXELS_CRT_SOFT || kind == PIXELS_CRT_ARCADE;
}

static bool is_smooth(void)
{
	return kind == PIXELS_SMOOTH || is_crt();
}

/* Whether the GPU's shader draws the picture */
static bool by_shader(void)
{
#ifndef SEGASONIC_SDL2_LAYER
	return is_smooth() && gl_present_open(renderer);
#else
	return false;
#endif
}

/* The picture a whole number of times its size into 'scaled' (its size the texture's, whatever its part shown is) */
static void draw_scaled(void)
{
	const int times = SDL_max(1, SDL_min(to.w / from.w, to.h / from.h));
	SDL_FRect source;
	float width = 0.0f, height = 0.0f;

	SDL_GetTextureSize(texture, &width, &height);
	if (!scaled || scaled_times != times || scaled_width != (int)width || scaled_height != (int)height)
	{
		if (scaled)
			SDL_DestroyTexture(scaled);
		scaled_times = times;
		scaled_width = (int)width;
		scaled_height = (int)height;
		scaled = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, scaled_width * times,
			scaled_height * times);
		if (scaled)
		{
			SDL_SetTextureScaleMode(scaled, SDL_SCALEMODE_LINEAR);
			SDL_SetTextureBlendMode(scaled, SDL_BLENDMODE_NONE);    /* (SDL 3 would blend a target with alpha) */
		}
	}
	if (!scaled)
		return;
	whole = (SDL_FRect){ 0.0f, 0.0f, (float)(from.w * times), (float)(from.h * times) };
	SDL_RectToFRect(&from, &source);
	SDL_SetRenderTarget(renderer, scaled);
	SDL_RenderTexture(renderer, texture, &source, &whole);
	SDL_SetRenderTarget(renderer, NULL);
}

void pixels_prepare(SDL_Renderer *of, SDL_Texture *picture, const SDL_Rect *part, const SDL_Rect *place, int as)
{
	renderer = of;
	texture = picture;
	from = *part;
	to = *place;
	kind = as;
	SDL_SetTextureScaleMode(texture, kind == PIXELS_BILINEAR ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
	if (to.w <= 0 || to.h <= 0)
		return;
	if (is_crt() && !(kind == PIXELS_CRT_ARCADE && pixels_has_arcade(renderer)))
		make_crt_overlay(to.w, to.h, from.h, kind == PIXELS_CRT_SOFT);    /* (once for a size) */
	if (is_smooth() && !by_shader())
		draw_scaled();
}

void pixels_draw(void)
{
	SDL_FRect source, place;

	if (to.w <= 0 || to.h <= 0)
		return;
#ifndef SEGASONIC_SDL2_LAYER
	if (by_shader())
	{
		const bool arcade = kind == PIXELS_CRT_ARCADE && gl_present_has_arcade();

		if (arcade)
			gl_present_set_tube(crt_tube.curve, crt_tube.mask, crt_tube.glow);
		if (gl_present_draw(renderer, texture, &from, &to, false,
			arcade ? GL_PRESENT_ARCADE : is_crt() ? GL_PRESENT_CRT : GL_PRESENT_SMOOTH, crt_overlay))
			return;
	}
#endif
	SDL_RectToFRect(&from, &source);
	SDL_RectToFRect(&to, &place);
	if (is_smooth() && scaled && !by_shader())
		SDL_RenderTexture(renderer, scaled, &whole, &place);
	else
		SDL_RenderTexture(renderer, texture, &source, &place);
	if (is_crt() && crt_overlay)
		SDL_RenderTexture(renderer, crt_overlay, NULL, &place);
}
