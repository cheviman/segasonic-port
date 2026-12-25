/**
 *    Name:        crt_check.c
 *    Description: measures the bands in CRT's look (tools/check_crt.py builds and runs it)
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    crt_look.inc is the window port's own code, cut out of its pixels.c: crt_looks to the end of make_crt_overlay.
 *    Here it makes its texture for each height, and a flat grey is multiplied by the texture's middle column (no
 *    vignette there), rounded to 8 bits as the GPU does and turned into light, as the eye adds light and not the
 *    texture's numbers. Two things are measured in those lines, each as a contrast, per cent of the mean light:
 *    - bands: the strongest wave slower than the game's rows. Even scanlines have none
 *    - coming and going: the strongest wave slower than the rows in the scanlines' own strength (the light's distance
 *      from its mean, squared): light that is even from afar and still has the scanlines strong here and gone there
 *
 *    Usage: crt_check FIRST LAST: a line for each height, look and case (check_crt.py's FIELDS)
 */
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- what make_crt_overlay asks of SDL: a texture that is memory ---- */

typedef struct SDL_Texture { uint32_t *pixels; int width; } SDL_Texture;
typedef struct SDL_Renderer SDL_Renderer;

#define SDL_PIXELFORMAT_ARGB8888 0
#define SDL_TEXTUREACCESS_STREAMING 0
#define SDL_BLENDMODE_MOD 0
#define SDL_min(a, b) ((a) < (b) ? (a) : (b))
#define SDL_max(a, b) ((a) > (b) ? (a) : (b))
#define SDL_clamp(x, a, b) ((x) < (a) ? (a) : (x) > (b) ? (b) : (x))

static SDL_Renderer *renderer;

static SDL_Texture *SDL_CreateTexture(SDL_Renderer *owner, int format, int access, int width, int height)
{
	SDL_Texture *const made = malloc(sizeof(*made));

	(void)owner, (void)format, (void)access;
	made->pixels = malloc(sizeof(uint32_t) * (size_t)width * (size_t)height);
	made->width = width;
	return made;
}

static void SDL_DestroyTexture(SDL_Texture *old)
{
	free(old->pixels);
	free(old);
}

static bool SDL_LockTexture(SDL_Texture *of, const void *part, void **pixels, int *pitch)
{
	(void)part;
	*pixels = of->pixels;
	*pitch = of->width * (int)sizeof(uint32_t);
	return true;
}

static void SDL_UnlockTexture(SDL_Texture *of) { (void)of; }
static void SDL_SetTextureBlendMode(SDL_Texture *of, int mode) { (void)of, (void)mode; }

#include "crt_look.inc"

/* ---- the measure ---- */

#define ROWS 224                 /* the game's (S32_VIDEO_HEIGHT) */
#define MOST_LINES 2160
#define PI 3.14159265358979323846

/* The columns of a phosphor triad as one of the channels has them: one with all its light, two with the mask's */
typedef struct lines
{
	int count;
	double full[MOST_LINES], masked[MOST_LINES];    /* 0 to 255 */
} lines;

static double to_8_bits(double value)
{
	return floor(SDL_clamp(value, 0.0, 255.0) + 0.5);
}

/* What the screen is sent for a flat 'grey' under the texture of 'height' lines */
static void draw_flat(lines *to, int height, int soft, int grey)
{
	enum { WIDTH = 6, MIDDLE = 3 };    /* (3 is where the vignette's x is 0, and a red column) */

	make_crt_overlay(WIDTH, height, ROWS, soft);
	to->count = height;
	for (int y = 0; y < height; y++)
	{
		const uint32_t pixel = crt_overlay->pixels[y * WIDTH + MIDDLE];

		to->full[y] = to_8_bits(grey * (double)(pixel >> 16 & 0xFF) / 255.0);
		to->masked[y] = to_8_bits(grey * (double)(pixel >> 8 & 0xFF) / 255.0);
	}
}

static double scaled_line(const double *from, int count, double at, bool cubic)
{
	const int whole = (int)floor(at);
	const double t = at - whole;
	double p[4];

	for (int i = 0; i < 4; i++)
		p[i] = from[SDL_clamp(whole - 1 + i, 0, count - 1)];
	if (!cubic)
		return p[1] * (1.0 - t) + p[2] * t;
	return p[1] + 0.5 * t * (p[2] - p[0] + t * (2.0 * p[0] - 5.0 * p[1] + 4.0 * p[2] - p[3]
		+ t * (3.0 * (p[1] - p[2]) + p[3] - p[0])));
}

/* The lines as a TV, or a console's output, makes them 'count' ones: on their numbers, not their light */
static void scale_to(lines *shown, int count, bool cubic)
{
	static lines from;

	from = *shown;
	shown->count = count;
	for (int y = 0; y < count; y++)
	{
		const double at = (y + 0.5) * from.count / count - 0.5;

		shown->full[y] = to_8_bits(scaled_line(from.full, from.count, at, cubic));
		shown->masked[y] = to_8_bits(scaled_line(from.masked, from.count, at, cubic));
	}
}

static double cosine[MOST_LINES], sine[MOST_LINES];    /* one turn in the height being measured */

/* The size of the wave of 'waves' cycles in the picture's height, and, at 0, the mean */
static double wave(const double *of, int count, int waves)
{
	double across = 0.0, up = 0.0;

	for (int y = 0, at = 0; y < count; y++)
	{
		across += of[y] * cosine[at];
		up += of[y] * sine[at];
		at += waves;
		if (at >= count)
			at -= count;
	}
	return (waves && 2 * waves != count ? 2.0 : 1.0) * sqrt(across * across + up * up) / count;
}

static double strongest(const double *of, int count, int *waves)
{
	double most = 0.0;

	*waves = 0;
	for (int i = 1; i < ROWS; i++)
	{
		const double size = wave(of, count, i);

		if (size > most)
			most = size, *waves = i;
	}
	return most;
}

static void measure(const char *name, const lines *shown, int height, int soft, int grey, double gamma)
{
	static double light[MOST_LINES], strength[MOST_LINES];
	const int count = shown->count;
	double mean, bands, coming, scanlines;
	int band_waves, coming_waves;

	for (int y = 0; y < count; y++)
	{
		cosine[y] = cos(2.0 * PI * y / count);
		sine[y] = sin(2.0 * PI * y / count);
		light[y] = (pow(shown->full[y] / 255.0, gamma) + 2.0 * pow(shown->masked[y] / 255.0, gamma)) / 3.0;
	}
	mean = wave(light, count, 0);
	for (int y = 0; y < count; y++)
		strength[y] = (light[y] / mean - 1.0) * (light[y] / mean - 1.0);
	bands = strongest(light, count, &band_waves) / mean;
	coming = sqrt(2.0 * strongest(strength, count, &coming_waves));
	scanlines = wave(light, count, ROWS) / mean;
	printf("%d %d %s %d %.1f %.4f %d %.4f %d %.4f %.5f\n", height, soft, name, grey, gamma, 100.0 * bands, band_waves,
		100.0 * coming, coming_waves, 100.0 * scanlines, mean);
}

int main(int argc, char **argv)
{
	static const int greys[] = { 255, 192, 128, 64, 32 };
	static const double gammas[] = { 2.2, 2.0, 2.4 };
	/* (720 lines are the Switch's, docked: made 1080 by the console and 2160 by the TV, or all by the TV) */
	static const struct { int height; const char *name; int first; bool first_cubic; int second; } screens[] = {
		{ 720, "1080-bilinear", 1080, false, 0 }, { 720, "1080-bicubic", 1080, true, 0 },
		{ 720, "2160-bilinear", 2160, false, 0 }, { 720, "2160-bicubic", 2160, true, 0 },
		{ 720, "1080-bilinear-2160-bicubic", 1080, false, 2160 },
		{ 1080, "2160-bilinear", 2160, false, 0 }, { 1080, "2160-bicubic", 2160, true, 0 }
	};
	static lines shown;

	if (argc != 3)
		return 2;
	for (int height = atoi(argv[1]); height <= atoi(argv[2]); height++)
		for (int soft = 0; soft < 2; soft++)
		{
			for (int grey = 0; grey < 5; grey++)
				for (int gamma = 0; gamma < (greys[grey] == 255 ? 3 : 1); gamma++)
				{
					draw_flat(&shown, height, soft, greys[grey]);
					measure("itself", &shown, height, soft, greys[grey], gammas[gamma]);
				}
			for (int i = 0; i < (int)(sizeof(screens) / sizeof(*screens)); i++)
				for (int grey = 0; screens[i].height == height && grey < 3; grey += 2)
					for (int gamma = 0; gamma < 3; gamma++)
					{
						draw_flat(&shown, height, soft, greys[grey]);
						scale_to(&shown, screens[i].first, screens[i].first_cubic);
						if (screens[i].second)
							scale_to(&shown, screens[i].second, true);
						measure(screens[i].name, &shown, height, soft, greys[grey], gammas[gamma]);
					}
		}
	return 0;
}
