/**
 *    Name:        arcade_check.c
 *    Description: measures CRT ARCADE as the GPU draws it (tools/check_crt_arcade.py builds and runs it)
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Links the window port's own gl_present.c. A flat grey of the game's size is drawn by it into a texture of each
 *    height, the pixels are read back, and each line is the light of its columns (gamma 2.2), as an eye adds it up:
 *    - light: the mean, of what the same grey gives with no look
 *    - band: the strongest wave slower than the game's rows, per cent of the mean
 *    - scanlines: the wave of a turn a row, per cent of the mean
 *    - wide: how much of the lines has half the brightest one's light or more (the beam's width, in rows)
 *    The columns are the picture's middle ones, where the glass does not bend the rows, and with SIDE its left ones,
 *    where it bends them the most (its black corners left out).
 *
 *    A height as 720:2160 is one that a TV makes larger, on the picture's numbers and not its light: bilinear, or
 *    bicubic as 720:2160:c.
 *
 *    Usage: arcade_check RENDERER CURVE SIDE HEIGHT...: a line for each height and grey
 *           arcade_check RENDERER CURVE picture IN.bmp OUT.bmp HEIGHT: a picture of the game's drawn
 */
#include "gl_present.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROWS 224
#define WIDTH 320
#define PI 3.14159265358979323846
#define MASK 0.40f
#define GLOW 0.10f

static SDL_Renderer *renderer;

/* 'texture', the game's picture, as CRT ARCADE shows it at 'height' lines, 4:3; NULL: it was not drawn */
static SDL_Surface *draw(SDL_Texture *texture, const SDL_Rect *from, int height)
{
	const SDL_Rect to = { 0, 0, height * 4 / 3, height };
	SDL_Texture *target = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, to.w, to.h);
	SDL_Surface *read = NULL, *shown = NULL;

	if (target && SDL_SetRenderTarget(renderer, target))
	{
		SDL_RenderClear(renderer);
		/* (a texture's rows are kept the other way up from a window's: 'picture' turns them back) */
		if (gl_present_draw(renderer, texture, from, &to, false, GL_PRESENT_ARCADE, NULL))
			read = SDL_RenderReadPixels(renderer, NULL);
		SDL_SetRenderTarget(renderer, NULL);
	}
	if (read)
		shown = SDL_ConvertSurface(read, SDL_PIXELFORMAT_XRGB8888);
	SDL_DestroySurface(read);
	SDL_DestroyTexture(target);
	return shown;
}

/* 'shown' as a TV makes it 'height' lines */
static SDL_Surface *enlarge(SDL_Surface *shown, int height, bool cubic)
{
	SDL_Surface *large = SDL_CreateSurface(shown->w, height, shown->format);

	for (int y = 0; large && y < height; y++)
	{
		const double at = (y + 0.5) * shown->h / height - 0.5, t = at - floor(at);
		const uint8_t *p[4];
		uint8_t *line = (uint8_t *)large->pixels + y * large->pitch;

		for (int i = 0; i < 4; i++)
			p[i] = (const uint8_t *)shown->pixels + SDL_clamp((int)floor(at) - 1 + i, 0, shown->h - 1) * shown->pitch;
		for (int x = 0; x < shown->w * 4; x++)
		{
			const double a = p[0][x], b = p[1][x], c = p[2][x], d = p[3][x];
			const double value = !cubic ? b * (1.0 - t) + c * t
				: b + 0.5 * t * (c - a + t * (2.0 * a - 5.0 * b + 4.0 * c - d + t * (3.0 * (b - c) + d - a)));

			line[x] = (uint8_t)(SDL_clamp(value, 0.0, 255.0) + 0.5);
		}
	}
	SDL_DestroySurface(shown);
	return large;
}

static double wave(const double *light, int count, double turns)
{
	double across = 0.0, up = 0.0;

	for (int y = 0; y < count; y++)
	{
		across += light[y] * cos(2.0 * PI * turns * (y + 0.5) / count);
		up += light[y] * sin(2.0 * PI * turns * (y + 0.5) / count);
	}
	return 2.0 * sqrt(across * across + up * up) / count;
}

static void measure(const SDL_Surface *shown, int drawn, int grey, bool side, double curve)
{
	/* (at the side, the lines between its black corners, and few enough of the waves to know theirs) */
	const int height = shown->h;
	const int first = side ? height / 10 : 0, count = side ? height - 2 * first : height;
	const int column = side ? shown->w / 50 : shown->w / 2;
	/* (the glass has more rows there: gl_present.c's MOST_CURVE, and its 4 / 3 for the rows) */
	const double most = curve * 0.12 * 4.0 / 3.0, x = 2.0 * column / shown->w - 1.0;
	const double bend = drawn >= 3.0 * ROWS * (1.0 + most) ? 1.0 + most * x * x : 1.0;
	const double rows = ROWS * bend * count / height;
	double *light = calloc((size_t)count, sizeof(double)), mean = 0.0, brightest = 0.0, band = 0.0, scanlines;
	int band_waves = 0, wide = 0;

	for (int y = 0; y < count; y++)
	{
		const uint32_t *line = (const uint32_t *)((const uint8_t *)shown->pixels + (first + y) * shown->pitch);

		for (int x = 0; x < 4; x++)    /* (two of the mask's pairs, or one of two pixels a column) */
			for (int channel = 0; channel < 24; channel += 8)
				light[y] += pow((line[column / 4 * 4 + x] >> channel & 0xFF) / 255.0, 2.2) / 12.0;
		mean += light[y] / count;
		brightest = SDL_max(brightest, light[y]);
	}
	for (int y = 0; y < count; y++)
		wide += light[y] >= 0.5 * brightest;
	scanlines = wave(light, count, rows);
	/* (at the side the lines are no whole number of rows, whose own wave would spill over the slower ones: they fade
	   toward both ends, twice as strong in the middle) */
	for (int y = 0; side && y < count; y++)
		light[y] = (light[y] - mean) * (1.0 - cos(2.0 * PI * (y + 0.5) / count));
	for (int turns = 1; turns < (int)(rows * 0.9); turns++)
	{
		const double size = wave(light, count, turns);

		if (size > band)
			band = size, band_waves = turns;
	}
	printf("%d %d %.4f %.3f %d %.2f %.3f\n", height, grey, mean / pow(grey / 255.0, 2.2), 100.0 * band / mean,
		band_waves, 100.0 * scanlines / mean, (double)wide / count);
	free(light);
}

int main(int argc, char **argv)
{
	static const int greys[] = { 255, 192, 128, 64, 32 };
	const SDL_Rect whole = { 0, 0, WIDTH, ROWS };
	SDL_Window *window;
	SDL_Texture *texture;

	if (argc < 5 || !SDL_Init(SDL_INIT_VIDEO))
		return 2;
	if (strcmp(argv[1], "opengles2") == 0)
	{
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
	}
	window = SDL_CreateWindow("arcade_check", 640, 480, SDL_WINDOW_HIDDEN | SDL_WINDOW_OPENGL);
	renderer = window ? SDL_CreateRenderer(window, argv[1]) : NULL;
	if (!renderer || !gl_present_open(renderer) || !gl_present_has_arcade())
	{
		fprintf(stderr, "no CRT ARCADE with %s: %s\n", argv[1], SDL_GetError());
		return 3;
	}
	gl_present_set_tube((float)atof(argv[2]), MASK, GLOW);
	if (strcmp(argv[3], "picture") == 0 && argc == 7)
	{
		SDL_Surface *in = SDL_LoadBMP(argv[4]), *argb = in ? SDL_ConvertSurface(in, SDL_PIXELFORMAT_ARGB8888) : NULL, *out;

		texture = argb ? SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, argb->w,
			argb->h) : NULL;
		if (!texture || !SDL_UpdateTexture(texture, NULL, argb->pixels, argb->pitch))
			return 4;
		out = draw(texture, &(SDL_Rect){ 0, 0, argb->w, argb->h }, atoi(argv[6]));
		return out && SDL_FlipSurface(out, SDL_FLIP_VERTICAL) && SDL_SaveBMP(out, argv[5]) ? 0 : 5;
	}
	texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, ROWS);
	for (int at = 4; at < argc; at++)
		for (int grey = 0; grey < (int)SDL_arraysize(greys); grey++)
		{
			static uint32_t pixels[WIDTH * ROWS];
			SDL_Surface *shown;
			int height = 0, tv = 0;
			char cubic = ' ';

			sscanf(argv[at], "%d:%d:%c", &height, &tv, &cubic);
			for (int i = 0; i < WIDTH * ROWS; i++)
				pixels[i] = 0xFF000000u | (uint32_t)greys[grey] * 0x010101u;
			SDL_UpdateTexture(texture, NULL, pixels, WIDTH * (int)sizeof(uint32_t));
			shown = draw(texture, &whole, height);
			if (shown && tv)
				shown = enlarge(shown, tv, cubic == 'c');
			if (!shown)
			{
				fprintf(stderr, "%s lines: not drawn: %s\n", argv[at], SDL_GetError());
				return 5;
			}
			measure(shown, height, greys[grey], atoi(argv[3]) != 0, atof(argv[2]));
			SDL_DestroySurface(shown);
		}
	SDL_Quit();
	return 0;
}
