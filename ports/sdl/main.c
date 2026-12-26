/**
 *    Name:        main.c
 *    Description: the game in a window: SDL2 shows its frames, plays its sound, reads the controls and keeps
 *                 the pace, around the same game and board the headless runs check
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    07-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: sonic [--game ROM_SET] [--prepare]
 *    On a computer, --game names the player's ROM set (sonic.zip, or a folder of its files), from which the
 *    game makes its assets pack when there is none or it cannot be read, without the first run's window;
 *    with --prepare too it makes the pack, says how far it is on stdout ("progress 0.5 text") and ends,
 *    with no window: RecompLauncher's setup step (recomplauncher.json). With neither it starts as before.
 *
 *    The executable carries nothing of the game's: it loads the game's assets from segasonic.assets beside
 *    it (game/data.h; the pack of the assets taken out of the player's ROM set), with SDL2 beside it too.
 *    What it writes goes beside it on Windows, elsewhere to the user's folder for the game (saves_folder).
 *    With no pack there the first run makes one from the player's ROM set (first_run.c). On the Nintendo
 *    Switch (SegaSonic.nro, SEGASONIC_HANDHELD) what comes with the game is in the .nro's romfs and what it
 *    writes, the pack too, in /switch/segasonic/ on the SD card; the picture is fixed (fix_settings). On
 *    Android (libmain.so in the APK, SEGASONIC_HANDHELD and SEGASONIC_TOUCH) the pack and the letters come
 *    in the APK's assets, what it writes goes to the app's own folder and the touch screen has its
 *    controls (touch.c), the picture as the screen's shape asks (follow_screen).
 *
 *    The game (src/) and what it runs on (runtime/) run as they are: this file only wraps them (game/port.h). Where
 *    the game calls its hooks, the port does its part: when a frame is shown it draws it and puts it on the
 *    screen; when the game reads the controls the port hands it the keyboard, the mouse and the game
 *    controllers; when the game finishes a frame the port takes the frame's sound, queues it, and waits for the
 *    frame's time (60 a second) to pass. What the cabinet kept (the settings, the bookkeeping and the ranking)
 *    is kept in sonic.eeprom; the window's own settings (mouse, keys, picture, volume) in sonic.ini (settings.c),
 *    which the game reads again whenever it is saved.
 *
 *    Controls (player 1; MAME's keys where it has them):
 *      mouse, or the arrow keys       trackball (the mouse's ball rolls on when the mouse stops;
 *                                     the right button holds it)
 *      left button, Z or space        the button
 *      5, 6, 7                        coins 1-3        1, 2, 3   starts 1-3 (Enter: start 1)
 *      9                              service          F2        test (the operator's menu: 9 moves
 *                                                                  its cursor, F2 picks)
 *      Escape                         quit (the console: pause in a game, which frees the mouse to be the
 *                                     pointer; the menu closes on the title)
 *                                     F11 or Alt+Enter   full screen
 *      F3                             smooth or sharp pixels
 *      F4                             the mouse's ball rolls on, or stops with the mouse
 *      F5, F6                         the mouse slower, faster (the window's title says how fast)
 *      F7, F8                         (the console build) debug: the stage's section before, after
 *    Game controllers, one per player: the left stick is the trackball, A the button, Start the start,
 *    Back a coin.
 */
#include "game/data.h"
#include "game/extract.h"
#include "game/port.h"
#include "first_run.h"
#include "gl_mixer.h"
#include "sound/layer.h"
#include "sound/sampler.h"
#include "sound/schedule.h"
#include "video/picture.h"
#include "video/port_picture.h"

#include "settings.h"
#ifdef SEGASONIC_TOUCH
#include "touch.h"
#endif
#ifdef SEGASONIC_CONSOLE
#include "console.h"
#include "actions.h"
#define FILE_NAME "segasonic"    /* the console build: SegaSonic.exe, segasonic.ini, segasonic.eeprom */
#define WINDOW_TITLE "SegaSonic The Hedgehog"
#else
#define FILE_NAME "sonic"        /* the arcade build: SegaSonic Arcade.exe, sonic.ini, sonic.eeprom */
#define WINDOW_TITLE "SegaSonic Arcade"
#endif
#define ASSETS_FILE "segasonic.assets"    /* the game's assets pack (tools/make_pack.py) */
#define MAPPINGS_FILE "gamecontrollerdb.txt"    /* more game controllers for SDL (SDL_GameControllerDB's) */

#ifdef SEGASONIC_CONSOLE
static bool lan_restart_wanted;     /* game_run was left for a LAN game's start or end (console_lan_reset_wanted) */
static bool menu_restart_wanted;    /* game_run was left for the pause's EXIT: the main menu (restart) */
static bool pause_requested;
static bool pause_shown;            /* the pause is on the screen (run_pause) */
static bool bound_now;              /* CONTROLS took a key or button this frame */
static void run_pause(void);
/* The mouse is player 1's trackball (held by the window, its pointer hidden) only from a click in the
   window, until a pause: who plays with keys or a game controller keeps the pointer. The click that takes
   it is not the button */
static bool mouse_held;
static bool mouse_click_taken;      /* that click, until its buttons are let go */
#endif

#include "port_sdl.h"           /* SDL 3; or its names over a device's own SDL 2 (sdl2_layer.h) */
#ifndef SEGASONIC_SDL2_LAYER
#include <SDL3/SDL_main.h> /* (the program's start as each platform has it: WinMain, Android's activity) */
#endif
#ifdef SEGASONIC_WINDOW_TEST
#include "window_test.h"
#endif
#include "pace.h"
#include "pixels.h"
#ifndef SEGASONIC_HANDHELD
#include "mice.h"
#define SEPARATE_MICE 1    /* (each mouse SDL tells apart is a player's trackball: mice.h) */
#endif

#ifdef __SWITCH__
#include <switch.h>        /* romfsInit: the .nro's own files */
#include <sys/stat.h>
#define SWITCH_FOLDER "sdmc:/switch/segasonic"    /* the game's folder on the SD card */
#endif
#if !defined(_WIN32) && !defined(__SWITCH__)
#include <unistd.h>        /* fsync: the log on the card as it is written; isatty: a terminal's standard error */
#endif
#ifdef SEGASONIC_HANDHELD
static void log_written(void);
#ifdef SEGASONIC_HANDHELD_KEYS
#define HANDHELD_MENU_BUTTON 8    /* the joystick button that leaves the game: the RG40XX H's MENU */
static bool settings_unsaved;    /* the volume keys turned the volume */
static void handheld_event(const SDL_Event *event);
static void save_handheld_settings(void);
#endif
/* What pauses a stage and goes on from the pause: start; a handheld's B (back) does nothing there */
#define PAUSE_ACTIONS (ACTION_BIT(ACTION_START))
#else
#define PAUSE_ACTIONS (ACTION_BIT(ACTION_START) | ACTION_BIT(ACTION_BACK))
#endif

#include <math.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PLAYERS            3
#define GAME_FRAME_RATE    60         /* frames a second (game/port.h) */
#define SOUND_RATE         ((int)(SAMPLER_RATE + 0.5))    /* the game's, 32552 a second: SDL takes it to the device's */
#define QUEUE_FRAMES_MAX   6          /* audio queued beyond this many frames is dropped */
#define ASSETS_FILE        "segasonic.assets"    /* the game's assets pack (tools/make_pack.py) */

static jmp_buf finished;
static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static SDL_AudioStream *audio;    /* the frames' sound on its way to the default device (SDL converts it) */
static SDL_Gamepad *controllers[PLAYERS];
static double mouse_rest[PLAYERS][2];    /* the fractions of a count the mouse has moved and not handed on */
static double hand[PLAYERS][2];          /* counts the mouse has moved this frame */
static bool hand_moved[PLAYERS];
static double ball[PLAYERS][2];          /* counts a frame the ball turns */
#ifdef SEPARATE_MICE
/* The buttons each mouse holds, by SDL's id of it: mice_event takes a mouse's whole state */
static struct
{
	SDL_MouseID id;     /* 0: free */
	unsigned down;      /* as mice.h's: 1 the left, 2 the right, 4 the middle, 8 and 16 the side ones */
} mouse_buttons[MICE_DEVICES];
#endif
static double shown_scale;            /* the window's scale as it was last set */
static int shown_width;               /* ... and its picture's width (picture_width) */
static char saved_path[1024];

/* What the controls say, gathered between frames */
static struct
{
	int roll_x[PLAYERS];
	int roll_y[PLAYERS];
	bool button[PLAYERS];
	bool coin[PLAYERS];
	bool start[PLAYERS];
	bool service;
	bool test;
} controls;

static void controller_added(SDL_JoystickID which);
static void log_joystick(SDL_JoystickID which);
static void log_press(const SDL_Event *event);

/* ---- files ---- */

static uint8_t *load_file(const char *path, size_t *size)
{
	FILE *input = fopen(path, "rb");
	uint8_t *data;
	long length;

	if (!input)
		return NULL;
	fseek(input, 0, SEEK_END);
	length = ftell(input);
	fseek(input, 0, SEEK_SET);
	data = length > 0 ? (uint8_t *)malloc((size_t)length) : NULL;
	if (data && fread(data, 1, (size_t)length, input) != (size_t)length)
	{
		free(data);
		data = NULL;
	}
	fclose(input);
	if (size)
		*size = data ? (size_t)length : 0;
	return data;
}

static void save_saved(void)
{
	uint8_t bytes[GAME_SAVED_BYTES];
	FILE *output;

#ifdef SEGASONIC_CONSOLE
	if (console_lan_playing())
		return;    /* (a LAN game's settings are the host's: never this device's file) */
#endif
	if (!game_saved_changed())
		return;
	output = fopen(saved_path, "wb");
	if (!output)
		return;
	game_saved_get(bytes);
	fwrite(bytes, 1, sizeof(bytes), output);
	fclose(output);
}

/* (a file of 1.5.0's and before has the settings alone, GAME_SAVED_SETTINGS bytes) */
static void load_saved(void)
{
	size_t size;
	uint8_t *data = load_file(saved_path, &size);

	if (data)
		game_saved_put(data, size);
	free(data);
}

/* ---- the picture ---- */

/* The frame in the window, as large as it fits with the game's proportions, its pixels as OPTIONS > VIDEO's PIXELS has
   them (pixels.c) */
#define WIDE_WIDTH        398    /* 16:9 at 224 rows: the video's 416 less 9 at each side */
#define WIDE_16_10_WIDTH  358    /* 16:10 (the Steam Deck's 1280 x 800): the video's 416 less 29 at each side */

/* The window's picture, in the game's pixels: 320, or 16:9 or 16:10 with WIDE */
static int picture_width(void)
{
#ifdef SEGASONIC_CONSOLE
	if (settings.wide == CONSOLE_WIDE_16_10)
		return WIDE_16_10_WIDTH;
	if (settings.wide)
		return WIDE_WIDTH;
#endif
	return 320;
}

#ifdef SEGASONIC_TOUCH
/* A touch screen's picture, as the screen's shape asks (Android's, whose OPTIONS have no VIDEO; and the touch
   controls' check on a computer, whose window is the phone's screen): where the game's own picture, 320
   pixels, goes across it with a fifth of the screen or more left under it (an open Fold's: Sebas), that
   picture at the top, larger than WIDE's, and the touch controls in the room under it; else WIDE, the
   controls over the picture. The screen can change its shape mid-game, a Fold opened or closed: the picture
   is chosen again then, its new width from the next frame */
#define ROOM_UNDER  0.20    /* the room under the game's picture, in the screen's height, that takes the controls */

static int shape_width, shape_height;    /* the screen the picture was last chosen for */

/* The room under the game's 320-pixel picture across a screen of 'width' x 'height', in pixels, where it
   takes the touch controls; else 0 */
static int room_under(int width, int height)
{
	const int picture = SDL_min(height, width * PICTURE_HEIGHT / 320);

	return height - picture >= ROOM_UNDER * height ? height - picture : 0;
}

/* WIDE for a screen of 'width' x 'height': none where the game's picture leaves room under it; else 16:10 where
   the screen is nearer 16:10 than 16:9 (a tablet's), 16:9 where it is as wide or wider (a phone's) */
static int wide_for_screen(int width, int height)
{
	if (width <= 0 || height <= 0 || room_under(width, height) > 0)
		return width <= 0 || height <= 0 ? CONSOLE_WIDE_16_9 : CONSOLE_WIDE_OFF;
	return (double)width / height < (16.0 / 9.0 + 16.0 / 10.0) / 2.0 ? CONSOLE_WIDE_16_10 : CONSOLE_WIDE_16_9;
}

/* The screen's size at a frame, as the renderer has it: the picture chosen again where it changed (the log
   says so) */
static void follow_screen(int width, int height)
{
	if (width <= 0 || height <= 0 || (width == shape_width && height == shape_height))
		return;
	shape_width = width;
	shape_height = height;
	settings.wide = wide_for_screen(width, height);
	console_window_settings.wide = settings.wide;
	fprintf(stderr, "screen %dx%d: %s\n", width, height, settings.wide == CONSOLE_WIDE_16_10 ? "WIDE 16:10"
		: settings.wide ? "WIDE 16:9" : "the game's picture, the controls under it");
}
#endif

#ifndef __SWITCH__    /* (the Switch's window is its screen) */
#define WINDOW_EDGES 64    /* room left on the screen for the window's title bar and borders */

/* The window's scale: settings.window_scale, or the largest whole one under it at which the picture fits
   the screen (a 16:9 picture at a scale that does not fit would be cut down to 4:3 by the system) */
static double window_scale_that_fits(void)
{
	SDL_Rect usable;
	double scale = settings.window_scale;
	const SDL_DisplayID display = window ? SDL_GetDisplayForWindow(window) : 0;

	if (!SDL_GetDisplayUsableBounds(display ? display : SDL_GetPrimaryDisplay(), &usable))
		return scale;
	while (scale > 1.0 && (picture_width() * scale > usable.w - WINDOW_EDGES
		|| PICTURE_HEIGHT * scale > usable.h - WINDOW_EDGES))
		scale -= 1.0;
	return scale;
}
#endif

#ifdef SEGASONIC_CONSOLE
/* ---- where the picture is not: OPTIONS' Sonic heads held still (console_backdrop) ---- */

static SDL_Texture *backdrop;

static void open_backdrop(void)
{
	static uint32_t pixels[CONSOLE_BACKDROP_WIDTH * CONSOLE_BACKDROP_HEIGHT];

	console_backdrop(pixels);
	backdrop = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STATIC,
		CONSOLE_BACKDROP_WIDTH, CONSOLE_BACKDROP_HEIGHT);
	if (!backdrop)
		return;
	SDL_UpdateTexture(backdrop, NULL, pixels, CONSOLE_BACKDROP_WIDTH * (int)sizeof(uint32_t));
	SDL_SetTextureScaleMode(backdrop, SDL_SCALEMODE_NEAREST);
	SDL_SetTextureBlendMode(backdrop, SDL_BLENDMODE_NONE);
}
#endif

/* The screen before the picture goes on it ('shown', 'scale' times the game's pixels): black, or in the
   console build the heads at the picture's scale, their page repeated from the picture's corner over the
   whole screen */
static void clear_screen(const SDL_Rect *shown, double scale, int out_width, int out_height)
{
	SDL_RenderClear(renderer);
#ifdef SEGASONIC_CONSOLE
	if (backdrop && (shown->x > 0 || shown->y > 0 || shown->w < out_width || shown->h < out_height))
	{
		/* (only the bars: over, under, left and right of the picture. A page under the whole of it was drawn for
		   nothing, the GPU's largest work with sharp pixels) */
		const int right = shown->x + shown->w, bottom = shown->y + shown->h;
		const SDL_Rect bars[4] = { { 0, 0, out_width, shown->y }, { 0, bottom, out_width, out_height - bottom },
			{ 0, shown->y, shown->x, shown->h }, { right, shown->y, out_width - right, shown->h } };
		const double page_width = CONSOLE_BACKDROP_WIDTH * scale, page_height = CONSOLE_BACKDROP_HEIGHT * scale;
		const double first_x = shown->x - ceil(shown->x / page_width) * page_width;
		const double first_y = shown->y - ceil(shown->y / page_height) * page_height;

		for (int bar = 0; bar < 4; bar++)
		{
			const SDL_Rect *const at = &bars[bar];

			if (at->w <= 0 || at->h <= 0)
				continue;
			SDL_SetRenderClipRect(renderer, at);
			/* (each page from its edges rounded, so the next one starts where it ends) */
			for (double y = first_y; y < at->y + at->h; y += page_height)
				for (double x = first_x; x < at->x + at->w; x += page_width)
				{
					const SDL_FRect page = { (float)lround(x), (float)lround(y),
						(float)(lround(x + page_width) - lround(x)), (float)(lround(y + page_height) - lround(y)) };

					if (page.x + page.w > at->x && page.y + page.h > at->y)
						SDL_RenderTexture(renderer, backdrop, NULL, &page);
				}
		}
		SDL_SetRenderClipRect(renderer, NULL);
	}
#else
	(void)shown, (void)scale, (void)out_width, (void)out_height;
#endif
}

#ifdef SEGASONIC_CONSOLE
static SDL_Rect picture_shown;    /* where the last frame was on the screen */

/* ---- OPTIONS > VIDEO > FPS: the frames shown a second, at the picture's top right and in the window's title, as
   outrunners-port's and tmnt-port's ---- */

#define FPS_GLYPHS "0123456789 FPS"

/* FPS_GLYPHS' letters, 3 x 5 pixels of the game's: a row each, its high bit the left */
static const uint8_t fps_glyphs[][5] = {
	{ 7, 5, 5, 5, 7 }, { 2, 6, 2, 2, 7 }, { 7, 1, 7, 4, 7 }, { 7, 1, 7, 1, 7 }, { 5, 5, 7, 1, 1 },
	{ 7, 4, 7, 1, 7 }, { 7, 4, 7, 5, 7 }, { 7, 1, 2, 2, 2 }, { 7, 5, 7, 5, 7 }, { 7, 5, 7, 1, 7 },
	{ 0, 0, 0, 0, 0 }, { 7, 4, 6, 4, 4 }, { 6, 5, 6, 4, 4 }, { 3, 4, 2, 1, 6 }
};
static int fps_counted = -1;    /* the last half second's frames a second (-1: none counted yet) */

/* A frame shown: the frames a second, each half second; the window says them in its title */
static void count_fps(void)
{
	static uint64_t start;
	static int frames;
	static bool titled;
	const uint64_t now = SDL_GetPerformanceCounter(), frequency = SDL_GetPerformanceFrequency();

	if (!start)
		start = now;
	if (++frames < 2 || now - start < frequency / 2)
		return;
	fps_counted = (int)lround(frames * (double)frequency / (double)(now - start));
	start = now;
	frames = 0;
	if (settings.fps || titled)
	{
		char title[64];

		snprintf(title, sizeof(title), settings.fps ? WINDOW_TITLE " - %d FPS" : WINDOW_TITLE, fps_counted);
		SDL_SetWindowTitle(window, title);
		titled = settings.fps;
	}
}

/* The frames a second at the top right of the picture 'shown', its letters the game's pixels, with a shadow */
static void draw_fps(const SDL_Rect *shown)
{
	SDL_FRect cells[2][14 * 15];
	int count = 0;
	char text[16];
	const int pixel = SDL_max(1, shown->h / PICTURE_HEIGHT);
	int x;

	if (!settings.fps || fps_counted < 0)
		return;
	snprintf(text, sizeof(text), "%d FPS", SDL_min(fps_counted, 999));
	x = shown->x + shown->w - (4 * (int)strlen(text) + 3) * pixel;
	for (const char *letter = text; *letter; letter++, x += 4 * pixel)
	{
		const uint8_t *rows = fps_glyphs[strchr(FPS_GLYPHS, *letter) - FPS_GLYPHS];

		for (int row = 0; row < 5; row++)
			for (int column = 0; column < 3; column++)
				if (rows[row] & (4 >> column))
				{
					cells[1][count] = (SDL_FRect){ (float)(x + column * pixel), (float)(shown->y + (4 + row) * pixel),
						(float)pixel, (float)pixel };
					cells[0][count] = cells[1][count];
					cells[0][count].x += (float)pixel;
					cells[0][count].y += (float)pixel;
					count++;
				}
	}
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderFillRects(renderer, cells[0], count);
	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
	SDL_RenderFillRects(renderer, cells[1], count);
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
}
#endif

#ifdef SDL_PLATFORM_IOS
/* ---- iOS and iPadOS (ports/ios, as tmnt-port's) ---- */

static bool ios_background;    /* the app gone to the background (app_events): nothing drawn there */

/* The app's Documents folder, which the Files app shows as the app's own (Info.plist's UIFileSharingEnabled and
   LSSupportsOpeningDocumentsInPlace): where the player puts the ROM set, and the folder of what the game keeps and
   of its log. HOME is the app's own container on iOS. The caller frees it (SDL_free) */
static char *ios_documents(void)
{
	const char *home = getenv("HOME");
	const size_t length = (home ? strlen(home) : 0) + sizeof("/Documents/");
	char *folder = SDL_malloc(length);

	if (folder)
		snprintf(folder, length, "%s/Documents/", home ? home : "");
	return folder;
}

/* The width of each of the screen's sides the notch or the Dynamic Island takes in landscape (the window's safe area,
   SDL's: the larger of its left and right), in the renderer's pixels for a screen 'out_width' of them wide: the
   picture stays between them (present), and WIDE is chosen for the width between them (follow_screen). 0 where
   none is known */
static int ios_side_inset(int out_width)
{
	SDL_Rect safe;
	int points = 0, points_high = 0;

	if (!window || !SDL_GetWindowSize(window, &points, &points_high) || points <= 0
		|| !SDL_GetWindowSafeArea(window, &safe))
		return 0;
	return (int)(SDL_max(safe.x, points - (safe.x + safe.w)) * (double)out_width / points + 0.5);
}
#endif

/* Whether the window shows on the screen: not minimised, nor hidden, nor covered whole where the system says so. The game
   goes on; its frames are neither made nor drawn then */
static bool window_seen(void)
{
#ifdef SDL_PLATFORM_IOS
	if (ios_background)
		return false;    /* (the app in the background: iOS refuses its GPU work there) */
#endif
	return !(SDL_GetWindowFlags(window) & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_HIDDEN | SDL_WINDOW_OCCLUDED));
}

#if defined(SEGASONIC_HANDHELD) || defined(SEGASONIC_WINDOW_TEST)
#define WATCH_PIXELS 1
/* ---- a game device whose GPU does not keep 60 frames a second with the player's PIXELS: a lighter kind drawn ---- */

static int pixels_asked = -1, pixels_drawn, pixels_before;    /* the player's kind, the one drawn, and before it */

/* The kind lighter than 'kind' for the GPU, or -1 */
static int lighter_pixels(int kind)
{
	switch (kind)
	{
	case PIXELS_CRT_ARCADE:
		return pixels_has_arcade(renderer) ? PIXELS_CRT : PIXELS_SMOOTH;
	case PIXELS_CRT:
	case PIXELS_CRT_SOFT:
		return PIXELS_SMOOTH;
	case PIXELS_SMOOTH:
		return PIXELS_SHARP;
	default:
		return -1;
	}
}

/* Each game's frame shown: where they come under 60 a second for four seconds a lighter kind is drawn, down to sharp
   pixels, and the player's again if that was not what the machine lacked (pace_watch_frame). OPTIONS and segasonic.ini
   keep the player's, which is drawn first at each start; the log says what was chosen. The GPU's mixer and the CPU's
   can be watched the same way (outrunners-port's watch_pace) */
static void watch_pixels(void)
{
	static pace_watch watch;
	static uint64_t last;
	const uint64_t now = SDL_GetPerformanceCounter(), taken = now - last;

	last = now;
	if (pixels_asked != settings.pixels)
	{
		pixels_asked = pixels_drawn = settings.pixels;
		SDL_zero(watch);
	}
#ifndef SEGASONIC_HANDHELD
	if (!window_test_slow(-1))
		return;    /* (a computer's: only in the check that makes some kinds slow) */
#endif
	switch (pace_watch_frame(&watch, taken, SDL_GetPerformanceFrequency(), lighter_pixels(pixels_drawn) >= 0))
	{
	case PACE_LIGHTER:
		pixels_before = pixels_drawn;
		pixels_drawn = lighter_pixels(pixels_drawn);
		fprintf(stderr, "pixels: under 60 frames a second with kind %d: %d drawn in its place\n", pixels_before,
			pixels_drawn);
		break;
	case PACE_BACK:
		fprintf(stderr, "pixels: kind %d no quicker: %d again\n", pixels_drawn, pixels_before);
		pixels_drawn = pixels_before;
		break;
	default:
		break;
	}
}
#endif

/* The picture on the screen: a game's frame ('game_frame': left out when it is late for the clock's pace, pace_behind),
   or the pause's or a held frame's, always shown. 'pixels' go up to the texture here, whose part 'source' is what is
   shown. NULL: the frame as the game left it, which the GPU draws straight into the texture (gl_mixer.c), or the CPU
   where it cannot */
static void present(const uint32_t *pixels, int width, bool game_frame)
{
	SDL_Rect source = { 0, 0, width, PICTURE_HEIGHT };
	SDL_Rect shown;
	int kind = settings.pixels;
	int out_width = 0, out_height = 0;
	double scale;

	if (!window_seen())
		return;
#ifdef SEGASONIC_CONSOLE
	count_fps();
#endif
#ifdef WATCH_PIXELS
	if (game_frame)
		watch_pixels();
#endif
	if (game_frame && pace_behind())
		return;    /* (not shown: nor drawn, CRT's the GPU's longest work) */
	if (pixels || !gl_mixer_draw(renderer, texture, &source, 0))
		SDL_UpdateTexture(texture, &source, pixels ? pixels : gl_mixer_cpu_frame(),
			PICTURE_MAX_WIDTH * (int)sizeof(uint32_t));
	if (width > picture_width())
	{
		/* a 416-pixel frame in a narrower picture: its middle (16:9: 9 pixels off each side) */
		source.x = (width - picture_width()) / 2;
		source.w = width = picture_width();
	}
	SDL_GetRenderOutputSize(renderer, &out_width, &out_height);
#ifdef SEGASONIC_TOUCH
#ifdef SDL_PLATFORM_IOS
	/* (the picture for the screen between the sides the notch or the Dynamic Island takes) */
	follow_screen(out_width - 2 * ios_side_inset(out_width), out_height);
#else
	follow_screen(out_width, out_height);    /* (a Fold opened or closed: its picture, from the next frame) */
#endif
#endif
	scale = SDL_min((double)out_width / width, (double)out_height / PICTURE_HEIGHT);
#ifdef SDL_PLATFORM_IOS
	{
		/* (the picture between those sides: as wide as fits there) */
		const int room = out_width - 2 * ios_side_inset(out_width);

		if (room > 0)
			scale = SDL_min(scale, (double)room / width);
	}
#endif
#ifdef SEGASONIC_CONSOLE
	if (settings.integer_scale && scale >= 1.0)
		scale = floor(scale);    /* (OPTIONS > VIDEO > INTEGER SCALE: every pixel of the game's the same size) */
#endif
	shown.w = (int)(width * scale);
	shown.h = (int)(PICTURE_HEIGHT * scale);
	shown.x = (out_width - shown.w) / 2;
	shown.y = (out_height - shown.h) / 2;
#ifdef SEGASONIC_TOUCH
	{
		const int room = room_under(out_width, out_height);

		if (room > 0)
			shown.y = 0;    /* (a tall screen: the picture at the top, the touch controls in the room under it) */
		touch_layout(out_width, out_height, room);
	}
#endif
#ifdef WATCH_PIXELS
	if (pixels_asked == settings.pixels)
		kind = pixels_drawn;
#endif
	pixels_prepare(renderer, texture, &source, &shown, kind);
	clear_screen(&shown, scale, out_width, out_height);
	pixels_draw();
#ifdef SEGASONIC_CONSOLE
	draw_fps(&shown);
#endif
#ifdef SEGASONIC_TOUCH
	touch_draw(renderer);    /* (over the picture: the touch screen's controls) */
#endif
#ifdef SEGASONIC_CONSOLE
	picture_shown = shown;    /* (the pause's choices under a finger or the mouse: pause_item_at) */
#endif
#ifdef SEGASONIC_WINDOW_TEST
	window_test_slow(kind);
	window_test_present(renderer);
#endif
	SDL_RenderPresent(renderer);
}

#ifdef SEGASONIC_CONSOLE
/* ---- the CONTROLS screen's keys and buttons: Kenney's Input Prompts Pixel (CC0), 16 x 16 tiles ---- */

typedef struct
{
	int what;      /* an SDL_Scancode or an SDL_GamepadButton */
	uint8_t row, column, tiles;    /* where in the sheet, and how many tiles wide */
} prompt;

static const prompt key_prompts[] = {
	{ SDL_SCANCODE_ESCAPE, 0, 17, 1 }, { SDL_SCANCODE_F1, 0, 18, 1 }, { SDL_SCANCODE_F2, 0, 19, 1 },
	{ SDL_SCANCODE_F3, 0, 20, 1 }, { SDL_SCANCODE_F4, 0, 21, 1 }, { SDL_SCANCODE_F5, 0, 22, 1 },
	{ SDL_SCANCODE_F6, 0, 23, 1 }, { SDL_SCANCODE_F7, 0, 24, 1 }, { SDL_SCANCODE_F8, 0, 25, 1 },
	{ SDL_SCANCODE_F9, 0, 26, 1 }, { SDL_SCANCODE_F10, 0, 27, 1 }, { SDL_SCANCODE_F11, 0, 28, 1 },
	{ SDL_SCANCODE_F12, 0, 29, 1 },
	{ SDL_SCANCODE_1, 1, 17, 1 }, { SDL_SCANCODE_2, 1, 18, 1 }, { SDL_SCANCODE_3, 1, 19, 1 },
	{ SDL_SCANCODE_4, 1, 20, 1 }, { SDL_SCANCODE_5, 1, 21, 1 }, { SDL_SCANCODE_6, 1, 22, 1 },
	{ SDL_SCANCODE_7, 1, 23, 1 }, { SDL_SCANCODE_8, 1, 24, 1 }, { SDL_SCANCODE_9, 1, 25, 1 },
	{ SDL_SCANCODE_0, 1, 26, 1 }, { SDL_SCANCODE_MINUS, 1, 27, 1 }, { SDL_SCANCODE_EQUALS, 1, 29, 1 },
	{ SDL_SCANCODE_BACKSPACE, 1, 32, 2 },
	{ SDL_SCANCODE_Q, 2, 17, 1 }, { SDL_SCANCODE_W, 2, 18, 1 }, { SDL_SCANCODE_E, 2, 19, 1 },
	{ SDL_SCANCODE_R, 2, 20, 1 }, { SDL_SCANCODE_T, 2, 21, 1 }, { SDL_SCANCODE_Y, 2, 22, 1 },
	{ SDL_SCANCODE_U, 2, 23, 1 }, { SDL_SCANCODE_I, 2, 24, 1 }, { SDL_SCANCODE_O, 2, 25, 1 },
	{ SDL_SCANCODE_P, 2, 26, 1 }, { SDL_SCANCODE_LEFTBRACKET, 2, 27, 1 }, { SDL_SCANCODE_RIGHTBRACKET, 2, 28, 1 },
	{ SDL_SCANCODE_BACKSLASH, 2, 31, 1 },
	{ SDL_SCANCODE_A, 3, 18, 1 }, { SDL_SCANCODE_S, 3, 19, 1 }, { SDL_SCANCODE_D, 3, 20, 1 },
	{ SDL_SCANCODE_F, 3, 21, 1 }, { SDL_SCANCODE_G, 3, 22, 1 }, { SDL_SCANCODE_H, 3, 23, 1 },
	{ SDL_SCANCODE_J, 3, 24, 1 }, { SDL_SCANCODE_K, 3, 25, 1 }, { SDL_SCANCODE_L, 3, 26, 1 },
	{ SDL_SCANCODE_APOSTROPHE, 3, 27, 1 }, { SDL_SCANCODE_SEMICOLON, 3, 30, 1 },
	{ SDL_SCANCODE_RETURN, 3, 32, 2 }, { SDL_SCANCODE_KP_ENTER, 3, 32, 2 },
	{ SDL_SCANCODE_Z, 4, 19, 1 }, { SDL_SCANCODE_X, 4, 20, 1 }, { SDL_SCANCODE_C, 4, 21, 1 },
	{ SDL_SCANCODE_V, 4, 22, 1 }, { SDL_SCANCODE_B, 4, 23, 1 }, { SDL_SCANCODE_N, 4, 24, 1 },
	{ SDL_SCANCODE_M, 4, 25, 1 }, { SDL_SCANCODE_COMMA, 4, 26, 1 }, { SDL_SCANCODE_PERIOD, 4, 27, 1 },
	{ SDL_SCANCODE_SLASH, 4, 29, 1 },
	{ SDL_SCANCODE_UP, 4, 30, 1 }, { SDL_SCANCODE_RIGHT, 4, 31, 1 }, { SDL_SCANCODE_DOWN, 4, 32, 1 },
	{ SDL_SCANCODE_LEFT, 4, 33, 1 },
	{ SDL_SCANCODE_LALT, 5, 17, 2 }, { SDL_SCANCODE_RALT, 5, 17, 2 }, { SDL_SCANCODE_TAB, 5, 19, 2 },
	{ SDL_SCANCODE_DELETE, 5, 21, 2 }, { SDL_SCANCODE_END, 5, 23, 2 },
	{ SDL_SCANCODE_LCTRL, 6, 17, 2 }, { SDL_SCANCODE_RCTRL, 6, 17, 2 }, { SDL_SCANCODE_CAPSLOCK, 6, 19, 2 },
	{ SDL_SCANCODE_HOME, 6, 21, 2 }, { SDL_SCANCODE_PAGEUP, 6, 23, 2 }, { SDL_SCANCODE_PAGEDOWN, 6, 25, 2 },
	{ SDL_SCANCODE_SPACE, 6, 32, 2 },
	{ SDL_SCANCODE_LSHIFT, 7, 17, 2 }, { SDL_SCANCODE_RSHIFT, 7, 17, 2 }, { SDL_SCANCODE_INSERT, 7, 19, 2 },
	{ SDL_SCANCODE_PAUSE, 7, 25, 2 },
};

static const prompt button_prompts[] = {
	{ SDL_GAMEPAD_BUTTON_SOUTH, 0, 4, 1 }, { SDL_GAMEPAD_BUTTON_EAST, 0, 5, 1 },
	{ SDL_GAMEPAD_BUTTON_WEST, 0, 6, 1 }, { SDL_GAMEPAD_BUTTON_NORTH, 0, 7, 1 },
	{ SDL_GAMEPAD_BUTTON_DPAD_UP, 1, 1, 1 }, { SDL_GAMEPAD_BUTTON_DPAD_RIGHT, 1, 2, 1 },
	{ SDL_GAMEPAD_BUTTON_DPAD_DOWN, 1, 3, 1 }, { SDL_GAMEPAD_BUTTON_DPAD_LEFT, 1, 4, 1 },
	{ SDL_GAMEPAD_BUTTON_BACK, 18, 4, 1 }, { SDL_GAMEPAD_BUTTON_START, 18, 5, 1 },
	{ SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, 18, 7, 1 }, { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 18, 8, 1 },
};

#define PROMPT_SIZE  16
#define PROMPT_CLEAR 0xFFFF00FFu    /* magenta: the sheet's see-through */

static SDL_Surface *prompt_sheet;    /* input_prompts.bmp beside the executable, as ARGB */
static uint32_t controls_picture[PICTURE_MAX_WIDTH * PICTURE_HEIGHT];

static void load_prompts(const char *base)
{
	char path[1024];
	SDL_Surface *loaded;

	snprintf(path, sizeof(path), "%sinput_prompts.bmp", base);
	loaded = SDL_LoadBMP(path);
	if (!loaded)
		return;    /* (CONTROLS then shows the names alone) */
	prompt_sheet = SDL_ConvertSurface(loaded, SDL_PIXELFORMAT_ARGB8888);
	SDL_DestroySurface(loaded);
}

static const prompt *find_prompt(const prompt *list, size_t count, int what)
{
	for (size_t i = 0; i < count; i++)
		if (list[i].what == what)
			return &list[i];
	return NULL;
}

/* One prompt into the picture, its top left at (x, y) */
static void draw_prompt(const prompt *icon, int x, int y)
{
	const uint32_t *sheet = (const uint32_t *)prompt_sheet->pixels;
	const int pitch = prompt_sheet->pitch / 4;

	for (int row = 0; row < PROMPT_SIZE; row++)
		for (int column = 0; column < PROMPT_SIZE * icon->tiles; column++)
		{
			const uint32_t color = sheet[(icon->row * PROMPT_SIZE + row) * pitch + icon->column * PROMPT_SIZE + column];

			if ((color | 0xFF000000u) == PROMPT_CLEAR || y + row < 0 || y + row >= PICTURE_HEIGHT
				|| x + column >= PICTURE_MAX_WIDTH)
				continue;
			controls_picture[(y + row) * PICTURE_MAX_WIDTH + x + column] = color | 0xFF000000u;
		}
}

/* The frame with each of the shown player's actions' first two keys and first button on its line */
static const uint32_t *with_controls(const uint32_t *pixels)
{
	const action_binding *bindings = action_bindings[console_controls_player()];

	memcpy(controls_picture, pixels, sizeof(controls_picture));
	for (int action = 0; action < ACTIONS; action++)
	{
		const int y = console_controls_row(action) * 8 - 4;
		const prompt *icon, *first = NULL;
		int shown = 0;

		for (int key = 0; key < ACTION_KEYS && shown < 2; key++)
		{
			icon = find_prompt(key_prompts, SDL_arraysize(key_prompts), bindings[action].keys[key]);
			if (!icon || (first && first->row == icon->row && first->column == icon->column))
				continue;    /* (no picture, or the first key's: Enter and the keypad's) */
			draw_prompt(icon, picture_side() + (shown++ ? CONSOLE_CONTROLS_SECOND_X : CONSOLE_CONTROLS_KEYS_X), y);
			first = first ? first : icon;
		}
		if ((icon = find_prompt(button_prompts, SDL_arraysize(button_prompts), bindings[action].buttons[0])) != NULL)
			draw_prompt(icon, picture_side() + CONSOLE_CONTROLS_BUTTON_X, y);
	}
	return controls_picture;
}
#endif

/* The board's frame drawn (the console's draws WIDE's sides of a stage's map too) */
static void draw_frame(void)
{
#ifdef SEGASONIC_CONSOLE
	console_draw_frame();
#else
	gl_mixer_frame();
#endif
}

/* The frame's pixels, for what goes over them: the CPU draws it, whoever draws the others */
static const uint32_t *frame_pixels(int *width)
{
	*width = gl_mixer_width();
	return gl_mixer_cpu_frame();
}

static void on_frame_shown(void)
{
	const uint32_t *pixels = NULL;

	if (!window_seen())
		return;    /* (nobody sees it: the frame is not made either, the video's work a third of the game's) */
	draw_frame();
#ifdef SEGASONIC_CONSOLE
	int width;

	if (prompt_sheet && console_controls_row(0) >= 0)
		pixels = with_controls(frame_pixels(&width));
#endif
	present(pixels, gl_mixer_width(), true);
}

static void toggle_full_screen(void)
{
#ifdef __SWITCH__
	return;    /* (the Switch's window is its screen: a USB keyboard's F11 or Alt+Enter leaves it as it is) */
#endif
	settings.full_screen = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) == 0;
	SDL_SetWindowFullscreen(window, settings.full_screen);
	settings_save();
}

/* Smooth or sharp pixels (present) */
static void toggle_smooth(void)
{
	settings.pixels = settings.pixels == PIXELS_SMOOTH ? PIXELS_SHARP : PIXELS_SMOOTH;
#ifdef SEGASONIC_CONSOLE
	console_window_settings.pixels = settings.pixels;    /* (OPTIONS' line, and what it changes next) */
#endif
	settings_save();
}

/* ---- the controls ---- */

static void show_mouse_speed(void)
{
	char title[96];

	snprintf(title, sizeof(title), WINDOW_TITLE " - mouse %d%% (F5/F6), ball %s (F4)",
		(int)lround(settings.mouse_speed * 100), settings.ball_rolls_on ? "rolls on" : "stops with the mouse");
	SDL_SetWindowTitle(window, title);
}

static void toggle_ball_rolls_on(void)
{
	settings.ball_rolls_on = !settings.ball_rolls_on;
	show_mouse_speed();
	settings_save();
}

/* The mouse's frame on a player's trackball. While the hand moves, the ball turns with it; when the hand stops
   (or is lifted to start again), the ball rolls on and slows down, as the arcade's does. The right button
   (of the window's one mouse) is the hand resting on the ball: the ball only turns as the mouse moves. */
static void roll_ball(int player, bool hand_on_ball)
{
	if (hand_moved[player] || hand_on_ball || !settings.ball_rolls_on)
	{
		ball[player][0] = hand[player][0];
		ball[player][1] = hand[player][1];
	}
	else
	{
		const double speed = hypot(ball[player][0], ball[player][1]);
		const double slower = speed * settings.ball_drag - settings.ball_friction;
		const double keep = slower > 0.0 ? slower / speed : 0.0;

		ball[player][0] *= keep;
		ball[player][1] *= keep;
	}
	for (int axis = 0; axis < 2; axis++)
	{
		int whole;

		mouse_rest[player][axis] += ball[player][axis];
		whole = (int)mouse_rest[player][axis];
		*(axis ? &controls.roll_y[player] : &controls.roll_x[player]) += whole;
		mouse_rest[player][axis] -= whole;
		hand[player][axis] = 0.0;
	}
	hand_moved[player] = false;
}

#ifdef SEPARATE_MICE
/* Whether each mouse is its own trackball: SDL has told a mouse apart, and sonic.ini does not say no. Until
   then the window's mouse events are the mouse (SDL tells the mice apart by the system's raw input, which the
   relative mode turns on on Windows; a remote desktop, say, sends none) */
static bool separate_mice_now(void)
{
	return settings.separate_mice && mice_seen();
}

/* A mouse of its own: an id SDL gives one device (0 is the window's mouse, with no device told apart) */
static bool mouse_of_its_own(SDL_MouseID id)
{
	return id != 0 && id != SDL_TOUCH_MOUSEID && id != SDL_PEN_MOUSEID;
}

/* The buttons of the mouse 'id' (a place for it where there is none yet) */
static unsigned *buttons_of(SDL_MouseID id)
{
	int free_place = -1;

	for (int place = 0; place < MICE_DEVICES; place++)
	{
		if (mouse_buttons[place].id == id)
			return &mouse_buttons[place].down;
		if (free_place < 0 && mouse_buttons[place].id == 0)
			free_place = place;
	}
	if (free_place < 0)
		free_place = 0;    /* (more mice than places: the first place's is forgotten) */
	mouse_buttons[free_place].id = id;
	mouse_buttons[free_place].down = 0;
	return &mouse_buttons[free_place].down;
}

/* Each mouse's movement, buttons and leaving, to mice.c: who is whose, and each player's movement (roll_mice) */
static void mouse_to_mice(const SDL_Event *event)
{
	static const unsigned bits[] = { 0, 1u, 4u, 2u, 8u, 16u };    /* SDL's buttons 1-5: left, middle, right, X1, X2 */

	switch (event->type)
	{
		case SDL_EVENT_MOUSE_MOTION:
			if (mouse_of_its_own(event->motion.which))
				mice_event(event->motion.which, (int)lroundf(event->motion.xrel), (int)lroundf(event->motion.yrel),
					false, *buttons_of(event->motion.which));
			break;
		case SDL_EVENT_MOUSE_BUTTON_DOWN:
		case SDL_EVENT_MOUSE_BUTTON_UP:
			if (mouse_of_its_own(event->button.which) && event->button.button >= 1 && event->button.button <= 5)
			{
				unsigned *down = buttons_of(event->button.which);

				*down = event->button.down ? *down | bits[event->button.button] : *down & ~bits[event->button.button];
				mice_event(event->button.which, 0, 0, true, *down);
			}
			break;
		case SDL_EVENT_MOUSE_REMOVED:
			mice_remove(event->mdevice.which);
			for (int place = 0; place < MICE_DEVICES; place++)
				if (mouse_buttons[place].id == event->mdevice.which)
					mouse_buttons[place].id = 0;
			break;
		default:
			break;
	}
}
#endif

/* The mice's frame: each player's mouse on their trackball, and whether a button of it is held. The window's
   one mouse is player 1's, with its right button holding the ball, where the mice are not told apart. */
static void roll_mice(Uint32 mouse, bool held[PLAYERS])
{
	for (int player = 0; player < PLAYERS; player++)
		held[player] = false;
#ifdef SEPARATE_MICE
	if (separate_mice_now())
	{
		for (int player = 0; player < PLAYERS; player++)
		{
			int dx, dy;
			unsigned down;

			mice_take(player, &dx, &dy, &down);
#ifdef SEGASONIC_CONSOLE
			if (!mouse_held)
				dx = dy = 0, down = 0;    /* (the pointer's, until a click takes the mouse) */
			if (mouse_click_taken)
				down = 0;                 /* (the click that took it is not the button) */
#endif
			/* the board's X counts the other way (MAME reverses it) */
			hand[player][0] -= dx * settings.mouse_speed;
			hand[player][1] += dy * settings.mouse_speed;
			hand_moved[player] |= dx != 0 || dy != 0;
			roll_ball(player, (down & 2u) != 0);    /* (the right button holds the ball, the left is the button) */
			held[player] = (down & 1u) != 0;
		}
		return;
	}
#endif
	roll_ball(0, (mouse & SDL_BUTTON_RMASK) != 0);
	held[0] = (mouse & SDL_BUTTON_LMASK) != 0;
}

static void change_mouse_speed(bool faster)
{
	settings.mouse_speed *= faster ? 1.25 : 0.8;
	if (settings.mouse_speed < 0.05)
		settings.mouse_speed = 0.05;
	if (settings.mouse_speed > 4.0)
		settings.mouse_speed = 4.0;
	show_mouse_speed();
	settings_save();
}

/* the settings the picture shows, as the file has them after it was read again */
#ifdef SEGASONIC_CONSOLE
static char times_path[1024];    /* segasonic.times: TIME ATTACK's best times, written by the game */

static void load_times(void)
{
	FILE *input = fopen(times_path, "r");
	int level = 0;
	unsigned long frames = 0;
	char line[128];

	if (!input)
		return;
	while (fgets(line, sizeof(line), input))
		if (sscanf(line, " level %d = %lu", &level, &frames) == 2 && level >= 0 && level < CONSOLE_LEVELS)
			console_best_times.levels[level] = (uint32_t)frames;
		else if (sscanf(line, " run %d = %lu", &level, &frames) == 2 && level >= 0 && level < CONSOLE_LEVELS)
			console_best_times.run[level] = (uint32_t)frames;
	fclose(input);
}

static void save_times(void)
{
	FILE *output = fopen(times_path, "w");

	console_best_times.changed = false;
	if (!output)
		return;
	fputs("; TIME ATTACK's best times, in the board's frames (60 a second): the game writes this file.\n"
		"; level: each level alone; run: the best whole game, its time at each level's end\n", output);
	for (int level = 0; level < CONSOLE_LEVELS; level++)
		fprintf(output, "level %d = %lu\n", level, (unsigned long)console_best_times.levels[level]);
	for (int level = 0; level < CONSOLE_LEVELS; level++)
		fprintf(output, "run %d = %lu\n", level, (unsigned long)console_best_times.run[level]);
	fclose(output);
}

/* The console's OPTIONS show the window's settings as they are */
static void tell_console_settings(void)
{
	console_window_settings.window_scale = (int)lround(settings.window_scale);
	console_window_settings.full_screen = settings.full_screen;
	console_window_settings.pixels = settings.pixels;
	console_window_settings.crt_arcade = pixels_has_arcade(renderer);
	console_window_settings.wide = settings.wide;
	console_window_settings.vsync = settings.vsync;
	console_window_settings.integer_scale = settings.integer_scale;
	console_window_settings.fps = settings.fps;
	console_window_settings.volume = (int)lround(settings.volume * 5.0);
	console_window_settings.title_music = (int)settings.title_music;
	console_window_settings.continues = (int)settings.continues;
	console_window_settings.stick_roll = (int)lround(settings.stick_roll);
	console_window_settings.stick_dead_zone = (int)lround(settings.stick_dead_zone);
	console_window_settings.key_roll = (int)lround(settings.key_roll);
	console_window_settings.mouse_speed = settings.mouse_speed;
	console_window_settings.ball_rolls_on = settings.ball_rolls_on;
	console_window_settings.ball_drag = settings.ball_drag;
	console_window_settings.ball_friction = settings.ball_friction;
	SDL_strlcpy(console_window_settings.name, settings.name, sizeof(console_window_settings.name));
	console_window_settings.room_code = settings.room_code;
	console_window_settings.changed = false;
}
#endif

#ifdef SEGASONIC_HANDHELD
/* A game device's build (the Switch's, a handheld's, Android's): one screen and the device's own controls, so
   the picture is fixed, the whole screen and smooth pixels, whatever segasonic.ini says; OPTIONS has no
   VIDEO page (console.c) */
static void fix_settings(void)
{
#if defined(SEGASONIC_SCREEN_WIDE) && defined(SEGASONIC_TOUCH)
	{
		/* (a phone's by its screen's shape, room_under, as the screen is now: a Fold's opened or closed; the
		   renderer's once there is one, before it the display's mode) */
		const SDL_DisplayMode *mode = renderer ? NULL : SDL_GetCurrentDisplayMode(SDL_GetPrimaryDisplay());
		int width = 0, height = 0;

		if (renderer)
			SDL_GetRenderOutputSize(renderer, &width, &height);
		else if (mode)
		{
			width = mode->w;
			height = mode->h;
		}
		settings.wide = wide_for_screen(width, height);
	}
#elif defined(SEGASONIC_SCREEN_WIDE)
	settings.wide = CONSOLE_WIDE_16_9;    /* (a 16:9 screen: the Switch's) */
#else
	settings.wide = CONSOLE_WIDE_OFF;     /* (a 4:3 one: the game's own picture, twice its size on a handheld's 640 x 480) */
#endif
	settings.full_screen = true;    /* (its pixels are the player's: OPTIONS > VIDEO, smooth at first, settings.c) */
}
#endif

static void apply_settings(void)
{
	pixels_set_looks(settings.crt_soft_scanlines, settings.crt_soft_mask, settings.crt_soft_vignette,
		settings.crt_arcade_curve, settings.crt_arcade_mask, settings.crt_arcade_glow);
	pace_vsync(window, renderer, audio, settings.vsync);
#ifdef SEGASONIC_HANDHELD
	fix_settings();
#else
	const bool full = (SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) != 0;

	if (full != settings.full_screen)
		SDL_SetWindowFullscreen(window, settings.full_screen);
#ifndef SEGASONIC_TOUCH_TEST    /* (the touch controls' check: the window is a phone's screen, the shape it is given) */
	if (settings.window_scale != shown_scale || picture_width() != shown_width)
	{
		shown_scale = settings.window_scale;
		shown_width = picture_width();
		SDL_SetWindowSize(window, (int)(picture_width() * window_scale_that_fits()),
			(int)(PICTURE_HEIGHT * window_scale_that_fits()));
	}
#endif
#endif
	show_mouse_speed();
#ifdef SEGASONIC_CONSOLE
	console_jingle_program((int)settings.sega_jingle_program, (int)settings.sega_jingle_layer);
	tell_console_settings();
#endif
}

#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS)
/* The app going to the background and coming back: Android or iOS may end it there, so what it keeps is written, and a
   game waits, paused. An event watch: SDL 3 tells these to the watches alone and never queues them (SDL_PollEvent does
   not see them), at once, as iOS may give the app no more time. On iOS nothing is drawn there either (window_seen), an
   app's GPU work being refused */
static bool app_events(void *data, SDL_Event *event)
{
	(void)data;
	if (event->type == SDL_EVENT_WILL_ENTER_BACKGROUND)
	{
#ifdef SDL_PLATFORM_IOS
		ios_background = true;
#endif
		save_saved();
		if (!pause_shown && console_in_game())
			pause_requested = true;    /* (back in the game: it waits, paused) */
	}
#ifdef SDL_PLATFORM_IOS
	else if (event->type == SDL_EVENT_DID_ENTER_FOREGROUND)
		ios_background = false;
#endif
	return true;
}
#endif

static void read_events(void)
{
	SDL_Event event;

	while (SDL_PollEvent(&event))
	{
		log_press(&event);
#ifdef SEPARATE_MICE
		mouse_to_mice(&event);
#endif
#ifdef SEGASONIC_HANDHELD_KEYS
		handheld_event(&event);
#endif
#ifdef SEGASONIC_TOUCH
		touch_event(&event);    /* (the fingers on the touch controls) */
#endif
		switch (event.type)
		{
			case SDL_EVENT_QUIT:
				longjmp(finished, 1);
			case SDL_EVENT_MOUSE_MOTION:
#ifdef SEGASONIC_CONSOLE
				if (!mouse_held)
					break;
#endif
#ifdef SEPARATE_MICE
				if (separate_mice_now())
					break;    /* (each mouse's own movement went to mice.c: roll_mice) */
#endif
				/* the board's X counts the other way (MAME reverses it) */
				hand[0][0] -= event.motion.xrel * settings.mouse_speed;
				hand[0][1] += event.motion.yrel * settings.mouse_speed;
				hand_moved[0] = true;
				break;
			case SDL_EVENT_KEY_DOWN:
				if (event.key.repeat)
					break;
#ifdef SEGASONIC_CONSOLE
				if (console_controls_waiting() >= 0)
				{
					/* CONTROLS waits for a key: this one (Escape leaves the action as it was) */
					if (event.key.key != SDLK_ESCAPE)
						actions_bind_key(console_controls_player(), console_controls_waiting(), event.key.scancode);
					console_controls_bound();
					bound_now = true;
					break;
				}
#endif
#ifndef SEGASONIC_CONSOLE
				if (event.key.key == SDLK_ESCAPE)
					longjmp(finished, 1);    /* (the console's back and pause are actions: actions.c) */
#endif
				if (event.key.key == SDLK_F11
					|| (event.key.key == SDLK_RETURN && (event.key.mod & SDL_KMOD_ALT)))
					toggle_full_screen();
				if (event.key.key == SDLK_F3)
					toggle_smooth();
				if (event.key.key == SDLK_F4)
					toggle_ball_rolls_on();
#ifdef SEGASONIC_CONSOLE
				if ((event.key.key == SDLK_F7 || event.key.key == SDLK_F8) && !console_lan_playing())
					console_debug_section(event.key.key == SDLK_F8 ? 1 : -1);    /* (not in a LAN game) */
#endif
				if (event.key.key == SDLK_F5 || event.key.key == SDLK_F6)
					change_mouse_speed(event.key.key == SDLK_F6);
				break;
#ifdef SEGASONIC_CONSOLE
			case SDL_EVENT_MOUSE_BUTTON_DOWN:
				if (!mouse_held)
				{
					mouse_held = true;
					mouse_click_taken = true;
					SDL_SetWindowRelativeMouseMode(window, true);
				}
				break;
			case SDL_EVENT_MOUSE_BUTTON_UP:
				if (mouse_click_taken && SDL_GetMouseState(NULL, NULL) == 0)
					mouse_click_taken = false;
				break;
			case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
				if (console_controls_waiting() >= 0)
				{
					actions_bind_button(console_controls_player(), console_controls_waiting(),
						(SDL_GamepadButton)event.gbutton.button);
#ifdef SEGASONIC_HANDHELD
					fprintf(stderr, "CONTROLS: player %d, action %d: %s\n", console_controls_player() + 1,
						console_controls_waiting(),
						SDL_GetGamepadStringForButton((SDL_GamepadButton)event.gbutton.button));
					log_written();
#endif
					console_controls_bound();
					bound_now = true;
				}
				break;
#endif
			case SDL_EVENT_JOYSTICK_ADDED:
				log_joystick(event.jdevice.which);
				break;
			case SDL_EVENT_GAMEPAD_ADDED:
				controller_added(event.gdevice.which);
				break;
			case SDL_EVENT_GAMEPAD_REMOVED:
				for (int player = 0; player < PLAYERS; player++)
					if (controllers[player]
						&& SDL_GetJoystickID(SDL_GetGamepadJoystick(controllers[player])) == event.gdevice.which)
					{
						SDL_CloseGamepad(controllers[player]);
						controllers[player] = NULL;
					}
				break;
			default:
				break;
		}
	}
}

#if defined(__ANDROID__) && defined(SEGASONIC_CONSOLE)
#include <jni.h>

/* MULTIPLAYER on Android: Wi-Fi's multicast lock while its network is open (rooms looked for, a room, its game).
   Without it some phones drop the datagrams sent to every device (the rooms' beacons), so that JOIN finds no room
   (outrunners-port's issue 34). WifiManager.createMulticastLock through SDL's activity, not counted, taken once and
   let go once; CHANGE_WIFI_MULTICAST_STATE in the manifest. A phone that refuses it plays on as before */
static jobject multicast_lock;

static bool java_failed(JNIEnv *env)
{
	if (!(*env)->ExceptionCheck(env))
		return false;
	(*env)->ExceptionClear(env);
	return true;
}

static void android_multicast_lock(bool wanted)
{
	JNIEnv *env;
	jobject activity, context = NULL, wifi = NULL, lock = NULL, tag = NULL, service = NULL;
	jclass kind;

	if (wanted == (multicast_lock != NULL) || (env = (JNIEnv *)SDL_GetAndroidJNIEnv()) == NULL)
		return;
	if (!wanted)
	{
		kind = (*env)->GetObjectClass(env, multicast_lock);
		(*env)->CallVoidMethod(env, multicast_lock, (*env)->GetMethodID(env, kind, "release", "()V"));
		java_failed(env);
		(*env)->DeleteLocalRef(env, kind);
		(*env)->DeleteGlobalRef(env, multicast_lock);
		multicast_lock = NULL;
		return;
	}
	if ((activity = (jobject)SDL_GetAndroidActivity()) == NULL)
		return;
	kind = (*env)->GetObjectClass(env, activity);
	context = (*env)->CallObjectMethod(env, activity,
		(*env)->GetMethodID(env, kind, "getApplicationContext", "()Landroid/content/Context;"));
	(*env)->DeleteLocalRef(env, kind);
	if (!java_failed(env) && context)
	{
		kind = (*env)->GetObjectClass(env, context);
		service = (*env)->NewStringUTF(env, "wifi");
		wifi = (*env)->CallObjectMethod(env, context,
			(*env)->GetMethodID(env, kind, "getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;"), service);
		(*env)->DeleteLocalRef(env, kind);
	}
	if (!java_failed(env) && wifi)
	{
		kind = (*env)->GetObjectClass(env, wifi);
		tag = (*env)->NewStringUTF(env, "SegaSonic MULTIPLAYER");
		lock = (*env)->CallObjectMethod(env, wifi, (*env)->GetMethodID(env, kind, "createMulticastLock",
			"(Ljava/lang/String;)Landroid/net/wifi/WifiManager$MulticastLock;"), tag);
		(*env)->DeleteLocalRef(env, kind);
	}
	if (!java_failed(env) && lock)
	{
		kind = (*env)->GetObjectClass(env, lock);
		(*env)->CallVoidMethod(env, lock, (*env)->GetMethodID(env, kind, "setReferenceCounted", "(Z)V"), JNI_FALSE);
		if (!java_failed(env))
			(*env)->CallVoidMethod(env, lock, (*env)->GetMethodID(env, kind, "acquire", "()V"));
		if (!java_failed(env))
			multicast_lock = (*env)->NewGlobalRef(env, lock);
		(*env)->DeleteLocalRef(env, kind);
	}
	if (lock)
		(*env)->DeleteLocalRef(env, lock);
	if (tag)
		(*env)->DeleteLocalRef(env, tag);
	if (wifi)
		(*env)->DeleteLocalRef(env, wifi);
	if (service)
		(*env)->DeleteLocalRef(env, service);
	if (context)
		(*env)->DeleteLocalRef(env, context);
	(*env)->DeleteLocalRef(env, activity);
}
#endif

#ifdef SEGASONIC_CONSOLE
/* ---- MULTIPLAYER's game (console/lan.c: arcade-lan, in lockstep) ---- */

#define LAN_TURN_MOST    127    /* trackball counts a frame in a LAN game's byte: past it, the next frame's */
#define LAN_HELD_SHOWN   20     /* frames held before WAITING FOR shows (a third of a second: arcade-lan's unheard) */

static void wait_for_frame(void);

/* The frame as it stands with WAITING FOR the device's name on top, drawn again and its text layer put back (the
   board's state stays every device's); CONTROLS' picture is free in a LAN game */
static void present_waiting(void)
{
	int width;
	const uint32_t *pixels;

	console_lan_waiting_text(true);
	draw_frame();
	pixels = frame_pixels(&width);
	memcpy(controls_picture, pixels, sizeof(controls_picture));
	console_lan_waiting_text(false);
	present(controls_picture, width, false);
}

/* MULTIPLAYER's game: this device's player (its player 1's keys, mouse, game controller and touch controls) to the
   network, and every slot's back onto the board's players (console_lan_frame), in the room's order; till they have
   come the game holds here: the frame again, WAITING FOR the device's name after a third of a second, the events read
   (BACK leaves the game, as TMNT's: the others play on), the pace kept. A turn of the ball past a byte a frame goes on
   the next frame; START is the board's start where the player's prompt is up (to join, a continue) or out of a
   stage, else nothing (a LAN game has no pause); no coins, service nor test */
static void lan_controls(void)
{
	static int rest_x, rest_y;
	uint8_t own[CONSOLE_LAN_INPUT], slots[CONSOLE_LAN_SLOTS][CONSOLE_LAN_INPUT];
	const int turn_x = controls.roll_x[0] + rest_x, turn_y = controls.roll_y[0] + rest_y;
	const int sent_x = turn_x < -LAN_TURN_MOST ? -LAN_TURN_MOST : (turn_x > LAN_TURN_MOST ? LAN_TURN_MOST : turn_x);
	const int sent_y = turn_y < -LAN_TURN_MOST ? -LAN_TURN_MOST : (turn_y > LAN_TURN_MOST ? LAN_TURN_MOST : turn_y);
	int held = 0;

	rest_x = turn_x - sent_x;
	rest_y = turn_y - sent_y;
	own[0] = (uint8_t)(int8_t)sent_x;
	own[1] = (uint8_t)(int8_t)sent_y;
	own[2] = (uint8_t)((controls.button[0] ? CONSOLE_LAN_BUTTON : 0u) | (controls.start[0] ? CONSOLE_LAN_START : 0u));
	if (actions_player_pressed(0) & ACTION_BIT(ACTION_BACK))
		console_lan_leave_game();
	while (!console_lan_frame(own, slots))
	{
		read_events();
#ifdef SEGASONIC_TOUCH
		actions_touch(touch_held());
#endif
		actions_read(controllers);
		if (actions_player_pressed(0) & ACTION_BIT(ACTION_BACK))
			console_lan_leave_game();
		if (++held >= LAN_HELD_SHOWN && console_lan_waiting())
			present_waiting();
		wait_for_frame();
	}
	if (console_lan_reset_wanted())
		rest_x = rest_y = 0;
	for (int slot = 0; slot < PLAYERS && slot < CONSOLE_LAN_SLOTS; slot++)
	{
		controls.roll_x[slot] = (int8_t)slots[slot][0];
		controls.roll_y[slot] = (int8_t)slots[slot][1];
		controls.button[slot] = (slots[slot][2] & CONSOLE_LAN_BUTTON) != 0;
		controls.start[slot] = (slots[slot][2] & CONSOLE_LAN_START) != 0
			&& (!console_in_game() || console_start_prompted(slot));
		controls.coin[slot] = false;
	}
	controls.service = controls.test = false;    /* (pause_requested stays: the app gone to the background, which leaves the game) */
}
#endif

/* The left stick as the trackball's counts this frame: none within the dead zone about its middle (a stick that
   does not come back to it: issue 5, an Xbox controller's drift), and from the zone's edge out to the whole of
   STICK at the end of its travel, the way it leans kept */
static void stick_lean(SDL_Gamepad *pad, double *x, double *y)
{
	const double lean_x = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTX) / 32767.0;
	const double lean_y = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTY) / 32767.0;
	const double lean = sqrt(lean_x * lean_x + lean_y * lean_y);
	const double dead = settings.stick_dead_zone / 100.0;
	double scale;

	*x = *y = 0.0;
	if (lean <= dead)
		return;
	scale = (lean - dead) / (1.0 - dead) / lean * settings.stick_roll;
	*x = lean_x * scale;
	*y = lean_y * scale;
}

/* the state of every control once a frame, where the board reads them */
static void on_controls_update(void)
{
	const bool *keys = SDL_GetKeyboardState(NULL);
	Uint32 mouse = SDL_GetMouseState(NULL, NULL);
	bool mouse_down[PLAYERS];

	read_events();
#ifdef SEGASONIC_CONSOLE
	if (!mouse_held || mouse_click_taken)
		mouse = 0;    /* (the pointer's, or the click that took the mouse) */
#endif
	roll_mice(mouse, mouse_down);
#ifndef SEGASONIC_CONSOLE
	controls.roll_x[0] += (keys[SDL_SCANCODE_LEFT] - keys[SDL_SCANCODE_RIGHT]) * (int)lround(settings.key_roll);
	controls.roll_y[0] += (keys[SDL_SCANCODE_DOWN] - keys[SDL_SCANCODE_UP]) * (int)lround(settings.key_roll);
	controls.button[0] = keys[SDL_SCANCODE_Z] || keys[SDL_SCANCODE_SPACE];
	controls.button[1] = controls.button[2] = false;
	for (int player = 0; player < PLAYERS; player++)
		controls.button[player] |= mouse_down[player];
#endif
	for (int player = 0; player < PLAYERS; player++)
	{
		controls.coin[player] = keys[SDL_SCANCODE_5 + player] != 0;
		controls.start[player] = keys[SDL_SCANCODE_1 + player] != 0;
	}
#ifdef SEGASONIC_CONSOLE
	/* the console: each player's keys and game controller (controls.ini) roll their trackball and press
	   their button. Start is their start, but in a stage start and back pause it, unless the player's start
	   prompt is up (to join, or a continue's count); back elsewhere goes back (the title's menu, OPTIONS:
	   Escape never closes the console's window) */
#ifdef SEGASONIC_TOUCH
	actions_touch(touch_held());
#endif
	actions_read(controllers);
	if (console_controls_defaults())
		actions_defaults(console_controls_player());
	if (bound_now)
	{
		bound_now = false;
		actions_forget_pressed();    /* (the key the CONTROLS screen took acts no more this frame) */
	}
	for (int player = 0; player < PLAYERS; player++)
	{
		SDL_Gamepad *pad = controllers[player];

		controls.roll_x[player] += (actions_holds(player, pad, ACTION_LEFT) - actions_holds(player, pad, ACTION_RIGHT))
			* (int)lround(settings.key_roll);
		controls.roll_y[player] += (actions_holds(player, pad, ACTION_DOWN) - actions_holds(player, pad, ACTION_UP))
			* (int)lround(settings.key_roll);
		controls.button[player] = actions_holds(player, pad, ACTION_JUMP);
		if (console_lan_playing())
			controls.start[player] |= (actions_player_held(player) & ACTION_BIT(ACTION_START)) != 0;    /* (lan_controls') */
		else if (!console_in_game() || console_start_prompted(player))
			controls.start[player] |= (actions_player_held(player) & ACTION_BIT(ACTION_START)) != 0;
		else if (actions_player_pressed(player) & PAUSE_ACTIONS)
			pause_requested = true;
	}
#ifdef SEGASONIC_TOUCH
	{
		/* the touch screen's stick rolls player 1's trackball as a game controller's left stick, its A jumps */
		int lean_x, lean_y;

		touch_stick(&lean_x, &lean_y);
		controls.roll_x[0] -= (int)lround((double)lean_x / TOUCH_STICK_FULL * settings.stick_roll);
		controls.roll_y[0] += (int)lround((double)lean_y / TOUCH_STICK_FULL * settings.stick_roll);
		controls.button[0] |= (touch_held() & ACTION_BIT(ACTION_JUMP)) != 0;
	}
#endif
	for (int player = 0; player < PLAYERS; player++)
		controls.button[player] |= mouse_down[player];
	if (console_lan_playing())
		console_actions(0, 0);    /* (a LAN game's console reads no device's own: every device's the same) */
	else
	{
		if (!console_in_game() && (actions_pressed() & ACTION_BIT(ACTION_BACK)))
			console_back();
		console_actions(actions_pressed(), actions_held());
	}
	picture_set_wide(console_wide_now());    /* (this frame's sprites and picture) */
#endif
	controls.service = keys[SDL_SCANCODE_9] != 0;
	controls.test = keys[SDL_SCANCODE_F2] != 0;
	for (int player = 0; player < PLAYERS; player++)
	{
		SDL_Gamepad *pad = controllers[player];
		double lean_x, lean_y;

		if (!pad)
			continue;
		stick_lean(pad, &lean_x, &lean_y);
		controls.roll_x[player] -= (int)lround(lean_x);
		controls.roll_y[player] += (int)lround(lean_y);
#ifndef SEGASONIC_CONSOLE
		controls.button[player] |= SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_SOUTH);
		controls.start[player] |= SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_START);
		controls.coin[player] |= SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_BACK);
#endif
	}
#ifdef SEGASONIC_CONSOLE
	if (console_lan_playing())
		lan_controls();    /* (MULTIPLAYER's game: every slot's controls from the network) */
#endif

	/* the game's ports are active low: a cleared bit is a pressed button */
	game_controls.port_a = (uint8_t)(0xff & ~(controls.button[0] ? 0x01 : 0) & ~(controls.button[2] ? 0x04 : 0));
	game_controls.port_b = (uint8_t)(0xff & ~(controls.button[1] ? 0x01 : 0));
	game_controls.port_e = (uint8_t)(0xff
		& ~(controls.service ? 0x01 : 0) & ~(controls.test ? 0x02 : 0)
		& ~(controls.coin[0] ? 0x04 : 0) & ~(controls.coin[1] ? 0x08 : 0) & ~(controls.coin[2] ? 0x40 : 0)
		& ~(controls.start[0] ? 0x10 : 0) & ~(controls.start[1] ? 0x20 : 0) & ~(controls.start[2] ? 0x80 : 0));
	for (int player = 0; player < PLAYERS; player++)
	{
		game_controls.trackball_x[player] = (uint16_t)(game_controls.trackball_x[player] + controls.roll_x[player]);
		game_controls.trackball_y[player] = (uint16_t)(game_controls.trackball_y[player] + controls.roll_y[player]);
		controls.roll_x[player] = controls.roll_y[player] = 0;
	}
}

/* ---- the sound ---- */

/* The frame's sound to the device, at the settings' volume */
static void play_frame(void)
{
	static int16_t samples[4096 * 2];
	const size_t count = 2 * sound_layer_samples(game_time(), samples, 4096);
	const int volume = (int)lround(settings.volume * 256.0);

	if (volume != 256)
		for (size_t index = 0; index < count; index++)
		{
			const int value = samples[index] * volume / 256;

			samples[index] = (int16_t)(value > 32767 ? 32767 : (value < -32768 ? -32768 : value));
		}
	if (audio && SDL_GetAudioStreamQueued(audio) < SOUND_RATE / GAME_FRAME_RATE * 4 * QUEUE_FRAMES_MAX)
		SDL_PutAudioStreamData(audio, samples, (int)(count * sizeof(int16_t)));
	pace_sound(audio, SOUND_RATE / GAME_FRAME_RATE * 4);
}

#ifdef SEGASONIC_CONSOLE
/* ---- the console's pause ---- */

static uint32_t pause_picture[PICTURE_MAX_WIDTH * PICTURE_HEIGHT];

/* The frame as it stands in grey, with "PAUSE" in the game's font in colour on top: the frame is drawn
   again with the word on the text layer, and the pixels that change are the word's */
static void draw_pause_picture(int *width)
{
	const uint32_t *pixels;

	draw_frame();
	pixels = frame_pixels(width);
	memcpy(pause_picture, pixels, sizeof(pause_picture));
	console_pause_text(true);
	draw_frame();
	pixels = frame_pixels(width);
	for (size_t i = 0; i < sizeof(pause_picture) / sizeof(pause_picture[0]); i++)
	{
		const uint32_t color = pause_picture[i];
		uint32_t grey;

		if (pixels[i] != color)
		{
			pause_picture[i] = pixels[i];
			continue;
		}
		grey = ((((color >> 16) & 0xFF) * 77 + ((color >> 8) & 0xFF) * 150 + (color & 0xFF) * 29) >> 8) * 3 / 4;
		pause_picture[i] = 0xFF000000u | (grey << 16) | (grey << 8) | grey;
	}
	console_pause_text(false);
	draw_frame();
}

/* The pause's choice under a finger at (x, y) (SDL's, 0 to 1 across the screen), or -1: a choice's row and
   half a row over and under it, across the picture's middle half */
static int pause_item_at(float x, float y)
{
	int out_width = 0, out_height = 0;
	double column, row;

	SDL_GetRenderOutputSize(renderer, &out_width, &out_height);
	if (picture_shown.w <= 0 || picture_shown.h <= 0)
		return -1;
	column = (x * out_width - picture_shown.x) / picture_shown.w;
	row = (y * out_height - picture_shown.y) / picture_shown.h * PICTURE_HEIGHT / 8.0;
	if (column < 0.25 || column > 0.75)
		return -1;
	for (int item = 0; item < CONSOLE_PAUSE_ITEMS; item++)
		if (fabs(row - (CONSOLE_PAUSE_MENU_ROW + 2.0 * item + 0.5)) <= 1.0)
			return item;
	return -1;
}

/* The actions start or back in a stage: the game stops, its sound too, until one of them is pressed
   again. The mouse is the pointer again (the window's close button, another window), until a click in
   the window takes it back. Its choices, CONTINUE or EXIT (which leaves the game for the main menu: the title's
   EXIT is the one that ends the program), on every platform: up and down and accept, a finger on one, or on a
   computer the mouse over one and a click (Sebas, 27-11-2026; Android's only before) */
static void run_pause(void)
{
	int width;
	SDL_Event event;
	int choice = CONSOLE_PAUSE_CONTINUE, picked = -1;

	pause_requested = false;
	pause_shown = true;
#ifdef SEGASONIC_HANDHELD_KEYS
	save_handheld_settings();
#endif
	mouse_held = false;    /* (a click takes it again) */
	SDL_SetWindowRelativeMouseMode(window, false);
	if (audio)
		SDL_PauseAudioStreamDevice(audio);
	console_pause_choice(choice);
	draw_pause_picture(&width);
	present(pause_picture, width, false);
	while (pause_shown)
	{
		while (SDL_PollEvent(&event))
		{
			if (event.type == SDL_EVENT_QUIT)
				longjmp(finished, 1);
#ifdef SEGASONIC_HANDHELD_KEYS
			handheld_event(&event);
#endif
#ifdef SEGASONIC_TOUCH
			touch_event(&event);
#endif
			if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat && (event.key.key == SDLK_F11
				|| (event.key.key == SDLK_RETURN && (event.key.mod & SDL_KMOD_ALT))))
			{
				toggle_full_screen();
				present(pause_picture, width, false);
			}
			if (event.type >= SDL_EVENT_WINDOW_FIRST && event.type <= SDL_EVENT_WINDOW_LAST)
				present(pause_picture, width, false);
#ifdef SEGASONIC_TOUCH
			if (event.type == SDL_EVENT_FINGER_DOWN || event.type == SDL_EVENT_FINGER_UP
				|| event.type == SDL_EVENT_FINGER_CANCELED)
				present(pause_picture, width, false);    /* (START lit while a finger is on it) */
			if (event.type == SDL_EVENT_FINGER_DOWN && pause_item_at(event.tfinger.x, event.tfinger.y) >= 0)
				picked = pause_item_at(event.tfinger.x, event.tfinger.y);    /* (a choice touched: picked) */
#endif
#ifndef SEGASONIC_HANDHELD
			/* a computer's mouse, the pointer in the pause: over a choice it is chosen, and a click picks it */
			if (event.type == SDL_EVENT_MOUSE_MOTION || event.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
			{
				const bool click = event.type == SDL_EVENT_MOUSE_BUTTON_DOWN;
				const float x = click ? event.button.x : event.motion.x, y = click ? event.button.y : event.motion.y;
				int window_width = 0, window_height = 0, item = -1;

				SDL_GetWindowSize(window, &window_width, &window_height);
				if (window_width > 0 && window_height > 0)
					item = pause_item_at(x / (float)window_width, y / (float)window_height);
				if (item >= 0 && item != choice)
				{
					choice = item;
					console_pause_choice(choice);
					draw_pause_picture(&width);
					present(pause_picture, width, false);
				}
				if (item >= 0 && click && event.button.button == SDL_BUTTON_LEFT)
					picked = item;
			}
#endif
#ifdef __ANDROID__
			if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat && event.key.scancode == SDL_SCANCODE_AC_BACK)
				pause_shown = false;    /* (Android's back goes on, as CONTINUE does: TMNT's) */
#endif
		}
#ifdef SEGASONIC_TOUCH
		actions_touch(touch_held());
#endif
		actions_read(controllers);
		if (actions_pressed() & PAUSE_ACTIONS)
			pause_shown = false;
		/* up and down move to a choice, accept picks it; CONTINUE goes on once the button that picked it is let
		   go (held into the stage, it would jump) */
		if (actions_pressed() & (ACTION_BIT(ACTION_UP) | ACTION_BIT(ACTION_DOWN)))
		{
			choice = (actions_pressed() & ACTION_BIT(ACTION_UP)) ? CONSOLE_PAUSE_CONTINUE : CONSOLE_PAUSE_EXIT;
			console_pause_choice(choice);
			draw_pause_picture(&width);
			present(pause_picture, width, false);
		}
		if (picked < 0 && (actions_pressed() & ACTION_BIT(ACTION_ACCEPT)))
			picked = choice;
		if (picked == CONSOLE_PAUSE_EXIT)
		{
			pause_shown = false;
			menu_restart_wanted = true;    /* (the game left for the main menu: the board reset, main's) */
			longjmp(finished, 1);
		}
		if (picked == CONSOLE_PAUSE_CONTINUE && !(actions_held() & ACTION_BIT(ACTION_ACCEPT)))
			pause_shown = false;
		wait_for_frame();    /* (the frames' pace, as everywhere: never a sleep of its own) */
	}
	if (audio)
	{
		SDL_ClearAudioStream(audio);
		SDL_ResumeAudioStreamDevice(audio);
	}
	pace_restart();    /* (the time paused is not owed) */
}
#endif

/* ---- the frame ---- */

static void wait_for_frame(void)
{
#ifdef SEGASONIC_WINDOW_TEST
	window_test_frame(window);
#endif
	pace_wait();
}

#ifdef SEGASONIC_HANDHELD
/* ---- a game device's log (stderr: segasonic.log): what SDL found, the frames' pace, the buttons' numbers ---- */

/* Handhelds' own buttons as SDL's game controller has them, where SDL does not know them. Anbernic's H700
   consoles show theirs as a joystick, "ANBERNIC-keys" (gpio-keys: bus 0x19, vendor and product 1, version
   0x100), numbered as Anbernic's SDL 2.0.12 numbers them: the RG40XX H's as its controls test found them,
   button by button (the d-pad a hat, the sticks four axes; MENU is guide, button 8) */
static const char *const device_mappings[] = {
	"19000000010000000100000000010000,ANBERNIC-keys,a:b0,b:b1,x:b3,y:b2,leftshoulder:b4,rightshoulder:b10,"
	"lefttrigger:b5,righttrigger:b11,back:b6,start:b7,guide:b8,dpup:h0.1,dpdown:h0.4,dpleft:h0.8,dpright:h0.2,"
	"leftx:a0,lefty:a1,rightx:a2,righty:a3,leftstick:b9,rightstick:b12,platform:Linux,",
};

static uint64_t pace_start, pace_work_ticks, pace_work_most, pace_frame_start;
static int pace_frames;

/* The log on the card as it is written: a handheld is often left with its reset button */
static void log_written(void)
{
	fflush(stderr);
#if !defined(_WIN32) && !defined(__SWITCH__)
	fsync(fileno(stderr));
#endif
}

#ifdef SEGASONIC_HANDHELD_KEYS
/* A handheld's own keys, as its firmware's games have them: MENU leaves the game (the joystick's own button,
   whatever the mapping makes of the rest; the Switch's HOME leaves it there), the volume keys turn the
   game's volume (OPTIONS' VOLUME), a step of ten a press. They come as keys or as joystick buttons the
   mapping has not: the log says which */
static void handheld_event(const SDL_Event *event)
{
	int step = 0;

	if (event->type == SDL_EVENT_JOYSTICK_BUTTON_DOWN && event->jbutton.button == HANDHELD_MENU_BUTTON)
		longjmp(finished, 1);
	if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat)
	{
		fprintf(stderr, "key: %s\n", SDL_GetKeyName(event->key.key));
		step = event->key.key == SDLK_VOLUMEUP ? 1 : (event->key.key == SDLK_VOLUMEDOWN ? -1 : 0);
	}
	if (event->type == SDL_EVENT_JOYSTICK_BUTTON_DOWN && event->jbutton.button > 12)
		fprintf(stderr, "joystick button: %d\n", event->jbutton.button);    /* (one the mapping has not) */
	if (step)
	{
		const long volume = lround(settings.volume * 5.0) + step;

		settings.volume = (volume < 0 ? 0 : (volume > 10 ? 10 : volume)) / 5.0;
		settings_unsaved = true;    /* (written at the pause or at the end: a write to the card holds frames) */
		fprintf(stderr, "volume: %ld\n", lround(settings.volume * 5.0));
	}
}

/* The volume the keys turned, into segasonic.ini, where a moment's wait does not show */
static void save_handheld_settings(void)
{
	if (!settings_unsaved)
		return;
	settings_save();
	settings_unsaved = false;
}
#endif

static void log_device(void)
{
	const int version = SDL_GetVersion();
	int width = 0, height = 0;

	fprintf(stderr, "SDL %d.%d.%d, video %s, audio %s\n", SDL_VERSIONNUM_MAJOR(version), SDL_VERSIONNUM_MINOR(version),
		SDL_VERSIONNUM_MICRO(version), SDL_GetCurrentVideoDriver() ? SDL_GetCurrentVideoDriver() : "none",
		SDL_GetCurrentAudioDriver() ? SDL_GetCurrentAudioDriver() : "none");
	if (renderer)
	{
		SDL_GetRenderOutputSize(renderer, &width, &height);
		fprintf(stderr, "renderer %s, screen %d x %d\n", SDL_GetRendererName(renderer), width, height);
	}
	/* (the joysticks: log_joystick, as SDL finds each one) */
#ifdef SEGASONIC_TOUCH
	{
		int touch_screens = 0;

		SDL_free(SDL_GetTouchDevices(&touch_screens));
		fprintf(stderr, "touch screens: %d\n", touch_screens);
	}
#endif
	log_written();
}


/* Every 5 seconds: the frames a second, and the time a frame takes to make before it waits (the average
   and the most) */
static void log_pace(bool frame_made)
{
	const uint64_t now = SDL_GetPerformanceCounter(), frequency = SDL_GetPerformanceFrequency();

	if (!frame_made)
	{
		pace_frame_start = now;    /* (after the wait: the next frame starts) */
		return;
	}
	if (!pace_start)
		pace_start = now;
	if (pace_frame_start)
	{
		const uint64_t work = now - pace_frame_start;

		pace_work_ticks += work;
		if (work > pace_work_most)
			pace_work_most = work;
	}
	if (++pace_frames == 300)
	{
		fprintf(stderr, "%.1f frames a second; a frame takes %.1f ms, at most %.1f\n",
			pace_frames * (double)frequency / (double)(now - pace_start),
			1000.0 * (double)pace_work_ticks / (double)frequency / pace_frames,
			1000.0 * (double)pace_work_most / (double)frequency);
		fflush(stderr);    /* (not to the card at once: a write to it would hold a frame) */
		pace_start = now;
		pace_frames = 0;
		pace_work_ticks = pace_work_most = 0;
	}
}
#endif

#ifdef SEGASONIC_CONSOLE
/* A LAN game's start or end (console_lan_reset_wanted), or the pause's EXIT (menu_restart_wanted), with the program
   left: the sound board, the board and the program as at power-on, the same on every device (the board's time from 0
   again); this device's EEPROM, written before a game and read again after it (a game's is the host's:
   console_lan_power_on puts it over the board's), the console's state (the pause's EXIT: the title with its menu
   open), and the sound and the controls from nothing; the sound going again, which the pause stopped */
static void restart(bool lan)
{
	save_saved();    /* (before a game: this device's own, read again after it) */
	game_restart();
	load_saved();
	if (lan)
		console_lan_power_on();
	else
		console_menu_power_on();
	if (audio)
	{
		SDL_ClearAudioStream(audio);
		SDL_ResumeAudioStreamDevice(audio);
	}
	SDL_zero(controls);
	SDL_zero(ball);
	SDL_zero(hand);
	SDL_zero(mouse_rest);
	pause_requested = false;
	pace_restart();
	if (lan)
		fprintf(stderr, "MULTIPLAYER: %s\n", console_lan_playing() ? "a game starts" : "the game is over");
	else
		fprintf(stderr, "The pause's EXIT: the main menu\n");
}
#endif

static void on_frame_done(void)
{
#ifdef SEGASONIC_HANDHELD
	log_pace(true);
#endif
	play_frame();
#ifdef SEGASONIC_CONSOLE
	if (console_quit_requested())
		longjmp(finished, 1);
	if (console_window_settings.changed)
	{
		settings.window_scale = console_window_settings.window_scale;
		settings.full_screen = console_window_settings.full_screen;
		settings.pixels = console_window_settings.pixels;
		settings.wide = console_window_settings.wide;
		settings.vsync = console_window_settings.vsync;
		settings.integer_scale = console_window_settings.integer_scale;
		settings.fps = console_window_settings.fps;
		settings.volume = console_window_settings.volume / 5.0;
		settings.title_music = console_window_settings.title_music;
		settings.continues = console_window_settings.continues;
		settings.stick_roll = console_window_settings.stick_roll;
		settings.stick_dead_zone = console_window_settings.stick_dead_zone;
		settings.key_roll = console_window_settings.key_roll;
		settings.mouse_speed = console_window_settings.mouse_speed;
		settings.ball_rolls_on = console_window_settings.ball_rolls_on;
		settings.ball_drag = console_window_settings.ball_drag;
		settings.ball_friction = console_window_settings.ball_friction;
		SDL_strlcpy(settings.name, console_window_settings.name, sizeof(settings.name));
		settings.room_code = console_window_settings.room_code;
		apply_settings();
		settings_save();
	}
	tell_console_settings();    /* (F11, F3 and F4 to F6 change them too) */
#ifdef __ANDROID__
	android_multicast_lock(console_lan_open());
#endif
	if (console_best_times.changed)
		save_times();
	if (pause_requested && console_lan_playing())
	{
		pause_requested = false;
		console_lan_leave_game();    /* (a LAN game has no pause: Android's game gone to the background leaves it) */
	}
	if (pause_requested)
		run_pause();
	if (console_lan_reset_wanted())
	{
		lan_restart_wanted = true;    /* (a LAN game's start or end: the program left, the board reset: main's) */
		longjmp(finished, 1);
	}
#endif
	if (game_frames() % 600 == 0)
		save_saved();
	if (game_frames() % 60 == 0)
		pace_vsync(window, renderer, audio, settings.vsync);    /* (the window on another screen) */
	if (game_frames() % 30 == 0 && settings_reread())
		apply_settings();
	wait_for_frame();
#ifdef SEGASONIC_HANDHELD
	log_pace(false);
#endif
}

static void on_log(const char *message)
{
	(void)message;
}

#ifdef SEGASONIC_CONSOLE
/* The window's icon: the three characters' heads, from the game's assets (console_window_icon) */
static void set_window_icon(void)
{
	static uint32_t icon_pixels[CONSOLE_ICON_SIZE * CONSOLE_ICON_SIZE];
	SDL_Surface *icon = NULL;

	if (console_window_icon(icon_pixels, game_sprites, GAME_SPRITES_SIZE))
		icon = SDL_CreateSurfaceFrom(CONSOLE_ICON_SIZE, CONSOLE_ICON_SIZE, SDL_PIXELFORMAT_ARGB8888, icon_pixels,
			CONSOLE_ICON_SIZE * 4);
	if (icon)
	{
		SDL_SetWindowIcon(window, icon);
		SDL_DestroySurface(icon);
	}
}
#endif

/* A window with what went wrong: the port has no console */
static int fail(const char *what, const char *detail)
{
	char message[1200];

	snprintf(message, sizeof(message), "%s\n%s", what, detail);
	fprintf(stderr, "%s\n", message);
	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, WINDOW_TITLE, message, NULL);
	return 1;
}

/* ---- the game controllers ---- */

#ifdef SEGASONIC_CONTROLLER_DB
/* SDL_GameControllerDB's mappings for this platform (ports/sdl/controllerdb, built in by CMakeLists.txt) */
extern const unsigned char segasonic_controller_db[];
extern const size_t segasonic_controller_db_size;
#endif

/* Text added at the end of a growing one (malloc's: the Anbernic's SDL 2.0.12 is linked by name only) */
static void add_text(char **text, size_t *length, const char *more, size_t count)
{
	char *grown = (char *)realloc(*text, *length + count + 1);

	if (!grown)
		return;
	memcpy(grown + *length, more, count);
	*length += count;
	grown[*length] = '\0';
	*text = grown;
}

#ifndef SEGASONIC_HANDHELD
static char *base_path(void);
static char *saves_folder(void);

/* gamecontrollerdb.txt, where the game keeps what it writes or else beside the executable: the mappings of
   the game controllers SDL does not know, a line each as SDL_GameControllerDB has them; its lines for this
   platform (or for none) at the end of 'text', without carriage returns */
static void add_mappings_file(char **text, size_t *length)
{
	char path[1024];
	char *folders[2];
	const char *platform = SDL_GetPlatform();

	folders[0] = saves_folder();
	folders[1] = base_path();
	for (int folder = 0; folder < 2; folder++)
	{
		FILE *file;
		char line[2048];
		int lines = 0;

		if (!folders[folder])
			continue;
		snprintf(path, sizeof(path), "%s" MAPPINGS_FILE, folders[folder]);
		if ((file = fopen(path, "r")) == NULL)
			continue;
		while (fgets(line, sizeof(line), file))
		{
			char *end = line + strlen(line), *field = strstr(line, "platform:");

			while (end > line && (end[-1] == '\n' || end[-1] == '\r'))
				*--end = '\0';
			if (line[0] == '\0' || line[0] == '#'
				|| (field && (strncmp(field + 9, platform, strlen(platform)) != 0 || field[9 + strlen(platform)] != ',')))
				continue;
			add_text(text, length, line, strlen(line));
			add_text(text, length, "\n", 1);
			lines++;
		}
		fclose(file);
		fprintf(stderr, "game controllers: %s, %d mappings for %s\n", path, lines, platform);
		break;
	}
	SDL_free(folders[0]);
	SDL_free(folders[1]);
}
#endif

/* The game controllers' mappings, a hint before SDL starts (SDL_HINT_GAMECONTROLLERCONFIG, which SDL reads before
   it looks for joysticks: a mapping added after leaves a joystick already plugged in a joystick, which the game
   does not take, as SDL 2.32's SDL_PrivateAddMappingForGUID does). SDL_GameControllerDB's for this platform built
   in (TMNT's players' report: an Nvidia Shield's PS4 and Xbox controllers), a handheld's own buttons, the
   environment's SDL_GAMECONTROLLERCONFIG (Steam's, in the games it starts), and last the player's
   gamecontrollerdb.txt, so that its lines go over the others for the same controller. The hint overrides the
   environment's, which SDL_GetHint takes over a hint of normal priority: the built-in lines and the file left out */
static void add_mappings(void)
{
	char *text = NULL;
	size_t length = 0;
	const char *environment = getenv(SDL_HINT_GAMECONTROLLERCONFIG);    /* (C's: the Anbernic's SDL by name only) */

#ifdef SEGASONIC_CONTROLLER_DB
	add_text(&text, &length, (const char *)segasonic_controller_db, segasonic_controller_db_size);
#endif
#ifdef SEGASONIC_HANDHELD
	for (size_t mapping = 0; mapping < SDL_arraysize(device_mappings); mapping++)
	{
		add_text(&text, &length, device_mappings[mapping], strlen(device_mappings[mapping]));
		add_text(&text, &length, "\n", 1);
	}
#endif
	if (environment && environment[0])
	{
		add_text(&text, &length, environment, strlen(environment));
		add_text(&text, &length, "\n", 1);
		fprintf(stderr, "game controllers: the environment's " SDL_HINT_GAMECONTROLLERCONFIG " too\n");
	}
#ifndef SEGASONIC_HANDHELD
	add_mappings_file(&text, &length);
#endif
	if (text)
		SDL_SetHintWithPriority(SDL_HINT_GAMECONTROLLERCONFIG, text, SDL_HINT_OVERRIDE);
	free(text);
}

/* What SDL finds of each joystick, in the log (TMNT's players' report: on an Nvidia Shield the controllers'
   buttons did what they should not): its name, its GUID, whether it is a game controller and its mapping; and
   the first presses of keys and buttons, to tell a controller's button that comes as a key */
#define INPUT_LOG_PRESSES   48

static void log_joystick(SDL_JoystickID which)
{
	char guid_text[33];
	const SDL_GUID guid = SDL_GetJoystickGUIDForID(which);
	const char *name = SDL_GetJoystickNameForID(which);
	char *mapping;

	SDL_GUIDToString(guid, guid_text, sizeof(guid_text));
	mapping = SDL_GetGamepadMappingForGUID(guid);
	fprintf(stderr, "joystick %d: %s, GUID %s, %s%s\n", (int)which, name ? name : "(no name)", guid_text,
		SDL_IsGamepad(which) ? "a game controller: " : "no game controller (no mapping)",
		SDL_IsGamepad(which) && mapping ? mapping : "");
	SDL_free(mapping);
}

static void log_press(const SDL_Event *event)
{
	static int presses;

	if (presses >= INPUT_LOG_PRESSES)
		return;
	if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat)
		fprintf(stderr, "key %s (scancode %d)\n", SDL_GetKeyName(event->key.key), (int)event->key.scancode);
	else if (event->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
		fprintf(stderr, "game controller %d: %s\n", (int)event->gbutton.which,
			SDL_GetGamepadStringForButton((SDL_GamepadButton)event->gbutton.button));
	else if (event->type == SDL_EVENT_JOYSTICK_BUTTON_DOWN)
		fprintf(stderr, "joystick %d: button %d\n", (int)event->jbutton.which, (int)event->jbutton.button);
	else
		return;
	if (++presses == INPUT_LOG_PRESSES)
		fprintf(stderr, "(no more presses in the log)\n");
}

/* A TV's remote, which SDL takes for a game controller (the Shield's, Android TV's, Fire TV's: "... Remote") */
static bool is_remote(SDL_Gamepad *pad)
{
	const char *name = SDL_GetGamepadName(pad);

	for (const char *at = name ? name : ""; *at; at++)
		if ((at[0] | 0x20) == 'r' && (at[1] | 0x20) == 'e' && (at[2] | 0x20) == 'm' && (at[3] | 0x20) == 'o'
			&& (at[4] | 0x20) == 't' && (at[5] | 0x20) == 'e')
			return true;
	return false;
}

/* A game controller plugged in: the first player without one, but a game controller before a TV's remote (TMNT's
   player's report: the Shield's remote, found first, took player 1 from his Xbox controller) */
static void controller_added(SDL_JoystickID which)
{
	for (int player = 0; player < PLAYERS; player++)
		if (!controllers[player])
		{
			controllers[player] = SDL_OpenGamepad(which);
			if (!controllers[player] || is_remote(controllers[player]))
				return;
			for (int before = 0; before < player; before++)
				if (is_remote(controllers[before]))
				{
					SDL_Gamepad *remote = controllers[before];

					controllers[before] = controllers[player];
					controllers[player] = remote;
					return;
				}
			return;
		}
}

/* The executable's folder as SDL finds it (SDL 3 keeps that text: a copy, which the caller frees with SDL_free) */
static char *base_path(void)
{
	const char *base = SDL_GetBasePath();

	return base ? SDL_strdup(base) : NULL;
}

/* Where the game keeps what it writes (its settings, the EEPROM): beside the executable on Windows, as it
   always was; elsewhere the user's own folder for the game (SDL_GetPrefPath: ~/.local/share/SegaSonic,
   ~/Library/Application Support/SegaSonic), as the executable's may not be written (an .app, /usr/bin).
   The caller frees it (SDL_free) */
static char *saves_folder(void)
{
#ifdef _WIN32
	return base_path();
#elif defined(__SWITCH__)
	mkdir(SWITCH_FOLDER, 0777);
	return SDL_strdup(SWITCH_FOLDER "/");
#elif defined(__ANDROID__)
	return SDL_GetPrefPath("", "SegaSonic");    /* (the app's own folder, its internal storage) */
#elif defined(SDL_PLATFORM_IOS)
	return ios_documents();    /* (the app's Documents, the Files app's: the player can see and keep them) */
#elif defined(SEGASONIC_HANDHELD)
	return base_path();    /* (a handheld's: the game's folder on its card) */
#else
	return SDL_GetPrefPath("", "SegaSonic");
#endif
}

#ifdef __ANDROID__
/* The pack in the APK's assets (a relative path to SDL's files there) as a FILE (funopen's), as the pack
   on a computer is read */
static int read_packed(void *packed, char *buffer, int size)
{
	return (int)SDL_ReadIO((SDL_IOStream *)packed, buffer, (size_t)size);
}

static fpos_t seek_packed(void *packed, fpos_t offset, int whence)
{
	return (fpos_t)SDL_SeekIO((SDL_IOStream *)packed, (Sint64)offset, whence);    /* (RW_SEEK_* are SEEK_*) */
}

static int close_packed(void *packed)
{
	return SDL_CloseIO((SDL_IOStream *)packed) ? 0 : -1;    /* (SDL 3's true where it went well; funopen's 0) */
}
#endif

/* The assets pack: beside the executable, else in the folder of what the game keeps (Android's: in the
   APK) */
static game_data_result load_assets(const char *base, const char *saves, char *path, size_t size)
{
	game_data_result result;
#ifdef __ANDROID__
	SDL_IOStream *packed = SDL_IOFromFile(ASSETS_FILE, "rb");
	FILE *input = packed ? funopen(packed, read_packed, NULL, seek_packed, close_packed) : NULL;

	(void)base;
	(void)saves;
	snprintf(path, size, "assets/" ASSETS_FILE);
	if (!input)
	{
		if (packed)
			SDL_CloseIO(packed);
		return GAME_DATA_MISSING;
	}
	result = game_data_read(input);
	fclose(input);    /* (the asset too: close_packed) */
	return result;
#else

	snprintf(path, size, "%s" ASSETS_FILE, base ? base : "");
	result = game_data_load(path);
	if (result != GAME_DATA_MISSING || !saves)
		return result;
	snprintf(path, size, "%s" ASSETS_FILE, saves);
	return game_data_load(path);
#endif
}

#if !defined(__SWITCH__) && !defined(SEGASONIC_HANDHELD)
/* ---- what a launcher passes (a computer's: RecompLauncher's recomplauncher.json, a script, a shortcut) ---- */

static const char *game_option;    /* --game: the player's ROM set, sonic.zip or a folder of its files */
static bool prepare_option;        /* --prepare: the pack from it, and the end */

static void read_options(int argc, char **argv)
{
	for (int index = 1; index < argc; index++)
	{
		if (strcmp(argv[index], "--game") == 0 && index + 1 < argc)
			game_option = argv[++index];
		else if (strncmp(argv[index], "--game=", 7) == 0)
			game_option = argv[index] + 7;
		else if (strcmp(argv[index], "--prepare") == 0)
			prepare_option = true;
	}
	if (game_option && !game_option[0])
		game_option = NULL;
}

/* --prepare: the assets pack from --game's ROM set, where the game looks for it first (beside the executable
   when one is there, else in the folder of what it keeps, as the first run writes it), with no window. It
   says how far it is on stdout, what failed on stderr, and ends: 0 when the pack is made, 1 with no --game,
   2 when the ROM set is not the one or the pack cannot be written */
static int prepare(void)
{
	char *base = base_path(), *saves = saves_folder();
	char pack[1024];
	const char *problem = NULL;
	FILE *there;

	if (!game_option)
		problem = "no ROM set: --game sonic.zip";
	else
	{
		snprintf(pack, sizeof(pack), "%s" ASSETS_FILE, base ? base : "");
		if ((there = fopen(pack, "rb")) != NULL)
			fclose(there);
		else
			snprintf(pack, sizeof(pack), "%s" ASSETS_FILE, saves ? saves : "");
		printf("progress 0 Reading your ROM set\n");
		fflush(stdout);
		problem = game_data_extract(game_option, pack);
	}
	SDL_free(base);
	SDL_free(saves);
	if (problem)
	{
		fprintf(stderr, "--prepare: %s\n", problem);
		return game_option ? 2 : 1;
	}
	printf("progress 1 The game's graphics and sound are ready\n");
	fflush(stdout);
	return 0;
}
#endif

/* ---- the log ---- */

#define LOG_RUNS 3    /* the log keeps this many runs: segasonic.log, segasonic.1.log, segasonic.2.log */

/* The log into FILE_NAME.log in 'folder' (with its separator), the last runs' moved before it to FILE_NAME.1.log and
   FILE_NAME.2.log, the older ones dropped (tmnt-port's) */
static void log_into(const char *folder)
{
	char path[1100], older[1100];

	for (int run = LOG_RUNS - 1; run > 0; run--)
	{
		snprintf(older, sizeof(older), "%s" FILE_NAME ".%d.log", folder, run);
		if (run > 1)
			snprintf(path, sizeof(path), "%s" FILE_NAME ".%d.log", folder, run - 1);
		else
			snprintf(path, sizeof(path), "%s" FILE_NAME ".log", folder);
		remove(older);
		rename(path, older);
	}
	snprintf(path, sizeof(path), "%s" FILE_NAME ".log", folder);
	if (freopen(path, "w", stderr))
		setvbuf(stderr, NULL, _IONBF, 0);
}

/* The log: on Windows a game started with nowhere for its standard error to go (from Explorer or a launcher, not a
   terminal), and on Linux and macOS one whose standard error is not a terminal (a launcher's, the Finder's), writes it
   to FILE_NAME.log in the folder of what the game keeps, where the player can find it and send it (a RecompLauncher
   player's report, 27-11-2026, came with nothing of the game's: tmnt-port's issue 21 the same); on the Switch, which
   has no console (and SDL no message boxes there), always, in its folder on the SD card; on Android always, in the
   app's folder on the storage; on iOS in the app's Documents; on the Anbernic, where its launcher sends it. Each
   keeps the last runs' too (log_into). What it says is written at the start and when something changes, not a
   frame's worth during a game */
static void open_log(void)
{
#ifdef __SWITCH__
	mkdir(SWITCH_FOLDER, 0777);
	log_into(SWITCH_FOLDER "/");
#elif defined(__ANDROID__)
	/* (Android's standard error goes nowhere: the log in the app's folder on the storage, Android/data/<the
	   app>/files, where the player can read it) */
	if (SDL_GetAndroidExternalStoragePath())
	{
		char folder[1100];

		snprintf(folder, sizeof(folder), "%s/", SDL_GetAndroidExternalStoragePath());
		log_into(folder);
	}
#elif defined(SDL_PLATFORM_IOS)
	{
		/* (an app's standard error reaches no one: the log in its Documents, where the player puts the ROM set and
		   the Files app shows it) */
		char *documents = ios_documents();

		log_into(documents ? documents : "");
		SDL_free(documents);
	}
#elif defined(_WIN32)
	if (_fileno(stderr) < 0)
	{
		char *saves = saves_folder();

		log_into(saves ? saves : "");
		SDL_free(saves);
	}
#elif !defined(SEGASONIC_HANDHELD)
	if (!isatty(fileno(stderr)))
	{
		char *saves = saves_folder();

		log_into(saves ? saves : "");
		SDL_free(saves);
	}
#endif
}

/* The window's renderer: SDL 3's GL one where SMOOTH's and the CRTs' shaders can be (gl_present.c), OpenGL's on Windows
   (SDL's first is Direct3D 11's) and OpenGL ES 3's on the Switch, Android and ARM's Linux (SDL's GLES renderer asks for
   OpenGL ES 2 unless asked for more; where there is no OpenGL ES 3, as on a Raspberry Pi 3, SDL's first); elsewhere, and
   on the Anbernic's SDL 2, SDL's first that works; its software one the last. SDL_RENDER_DRIVER, where it is set,
   chooses. As outrunners-port's; the GPU's mixer asks for the same contexts */
static SDL_Renderer *create_renderer(void)
{
	SDL_Renderer *created = NULL;
#ifndef SEGASONIC_SDL2_LAYER
#if defined(SDL_PLATFORM_WINDOWS)
	const char *preferred = "opengl";
#elif defined(__SWITCH__) || defined(__ANDROID__) || (defined(__linux__) && (defined(__aarch64__) || defined(__arm__)))
	const char *preferred = "opengles2";
#else
	const char *preferred = NULL;
#endif
	const char *const asked = SDL_GetHint(SDL_HINT_RENDER_DRIVER);

	if (asked && *asked)
		preferred = strchr(asked, ',') ? NULL : asked;    /* (a list: SDL's own choosing) */
	if (preferred && strcmp(preferred, "opengles2") == 0)
	{
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
		created = SDL_CreateRenderer(window, preferred);
		if (!created)
			SDL_GL_ResetAttributes();
	}
	else if (preferred)
		created = SDL_CreateRenderer(window, preferred);
	if (!created)
		created = SDL_CreateRenderer(window, NULL);
	if (!created)
		created = SDL_CreateRenderer(window, SDL_SOFTWARE_RENDERER);
#else
	created = SDL_CreateRenderer(window, NULL);    /* (the layer's: the GPU's, else the software one) */
#endif
	return created;
}

int main(int argc, char **argv)
{
	SDL_AudioSpec wanted;
	char settings_path[1024], assets_path[1024];
	char *base, *saves;
	game_data_result assets;

#if !defined(__SWITCH__) && !defined(SEGASONIC_HANDHELD)
	read_options(argc, argv);
	if (prepare_option)
		return prepare();    /* (no SDL_Init: no window, no sound) */
#else
	(void)argc;
	(void)argv;
#endif
#ifdef __SWITCH__
	romfsInit();
#endif
	open_log();    /* (what the game says, its failures among them: the log, where the platform has no console) */
	fprintf(stderr, "SegaSonic: starting\n");
#ifdef __ANDROID__
	SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");    /* (back is the menus' back, actions.c, never the end) */
	SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");          /* (fingers are the touch controls, not the mouse) */
	/* (SDL 3 shows no accelerometer as a joystick: SDL 2 had to be told, SDL_HINT_ACCELEROMETER_AS_JOYSTICK) */
	SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
#endif
#ifdef SDL_PLATFORM_IOS
	SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");          /* (fingers are the touch controls, not the mouse) */
	SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
	SDL_SetHint(SDL_HINT_IOS_HIDE_HOME_INDICATOR, "2");     /* (dimmed, and a first swipe from the bottom only shows it) */
	SDL_SetHint(SDL_HINT_AUDIO_CATEGORY, "playback");       /* (AVAudioSession's playback: heard with the ringer off) */
#endif
#ifdef SEGASONIC_TOUCH_TEST
	SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "1");    /* (a computer's check of the touch controls: the mouse a finger) */
#endif
#ifdef SEGASONIC_WINDOW_TEST
	window_test_hints();
#endif
	add_mappings();
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD))
		return fail("SDL could not start.", SDL_GetError());
	{
		int mappings = 0;

		SDL_free(SDL_GetGamepadMappings(&mappings));
		fprintf(stderr, "game controllers: %d mappings\n", mappings);
	}
#if defined(__ANDROID__) || defined(SDL_PLATFORM_IOS)
	SDL_AddEventWatch(app_events, NULL);
#endif
#ifdef SDL_PLATFORM_IOS
	SDL_DisableScreenSaver();                   /* (no dimming nor locking while a game controller plays) */
#endif
#ifdef __SWITCH__
	base = SDL_strdup("romfs:/");
#else
	base = base_path();
#endif
	saves = saves_folder();
	snprintf(settings_path, sizeof(settings_path), "%s" FILE_NAME ".ini", saves ? saves : "");
	snprintf(saved_path, sizeof(saved_path), "%s" FILE_NAME ".eeprom", saves ? saves : "");
#ifdef SEGASONIC_CONSOLE
	{
		char controls_path[1024];

		snprintf(controls_path, sizeof(controls_path), "%scontrols.ini", saves ? saves : "");
		actions_open(controls_path);
		load_prompts(base ? base : "");    /* (the pictures come with the game, beside it) */
		snprintf(times_path, sizeof(times_path), "%s" FILE_NAME ".times", saves ? saves : "");
		load_times();
	}
#endif
	assets = load_assets(base, saves, assets_path, sizeof(assets_path));
#ifdef SDL_PLATFORM_IOS
	if (assets != GAME_DATA_LOADED)
	{
		/* (no computer makes an iOS app's assets: the first start takes them out of the ROM set the player puts in
		   the app's Documents, sonic.zip or a folder sonic of its files, into segasonic.assets there) */
		char source[1100];
		const char *problem = NULL;

		snprintf(assets_path, sizeof(assets_path), "%s" ASSETS_FILE, saves ? saves : "");
		snprintf(source, sizeof(source), "%ssonic.zip", saves ? saves : "");
		if (!SDL_GetPathInfo(source, NULL))
			snprintf(source, sizeof(source), "%ssonic", saves ? saves : "");
		if (!SDL_GetPathInfo(source, NULL))
			return fail("No ROM set.", "Put sonic.zip (MAME's SegaSonic The Hedgehog, Japan, rev. C) in this game's "
				"folder, in the Files app: On My iPhone (On My iPad) > SegaSonic. From a computer: Finder (or the Apple "
				"Devices app on Windows), the device, Files, SegaSonic. Then start the game again: the first start "
				"takes the game's assets out of it (some seconds).");
		if ((problem = game_data_extract(source, assets_path)) != NULL)
			return fail("The ROM set cannot be used.", problem);
		assets = game_data_load(assets_path);
	}
#endif
	fprintf(stderr, "assets: %s (%d)\n", assets_path, (int)assets);
#if !defined(__SWITCH__) && !defined(SEGASONIC_HANDHELD)
	/* (a game device makes nothing from the ROM set: its assets come with the game, made on a computer, in
	   the Switch's .nsp or beside a handheld's executable) */
	if (game_option && assets != GAME_DATA_LOADED)
	{
		/* (--game: the pack from that ROM set, without the first run's window, over the one that cannot be read
		   or where the first run writes it; if it fails, as with no --game) */
		const char *problem;

		if (assets == GAME_DATA_MISSING)
			snprintf(assets_path, sizeof(assets_path), "%s" ASSETS_FILE, saves ? saves : "");
		if ((problem = game_data_extract(game_option, assets_path)) == NULL)
			assets = game_data_load(assets_path);
		else
			fprintf(stderr, "--game %s: %s\n", game_option, problem);
	}
	if (assets == GAME_DATA_MISSING)
	{
		/* (the first run: the pack from the player's ROM set, where the game keeps what it writes) */
		snprintf(assets_path, sizeof(assets_path), "%s" ASSETS_FILE, saves ? saves : "");
		if (!first_run(base, saves, assets_path))
		{
			fprintf(stderr, "first run: no assets made\n");
			SDL_Quit();
			return 0;
		}
		assets = game_data_load(assets_path);
	}
#endif
	switch (assets)
	{
	case GAME_DATA_LOADED:
		break;
	case GAME_DATA_MISSING:
		return fail("The game's assets are missing.", assets_path);
	default:
		return fail("The game's assets cannot be read.", assets_path);
	}
	settings_open(settings_path);
#ifdef SEGASONIC_HANDHELD
	fix_settings();
#endif
#ifdef SEGASONIC_CONSOLE
	console_jingle_program((int)settings.sega_jingle_program, (int)settings.sega_jingle_layer);
#endif
#ifdef SEGASONIC_CONSOLE
	tell_console_settings();
#endif
	shown_scale = settings.window_scale;
	shown_width = picture_width();
#ifdef __SWITCH__
	/* (the Switch's screen, 1280 x 720; docked, the system shows it at the TV's size. OPENGL: devkitPro's SDL 3 loads
	   EGL only for a window that asks for it, and its Switch window is an EGL surface always: without it
	   SDL_CreateWindow fails, "EGL not initialized", TMNT's issue 27) */
	window = SDL_CreateWindow(WINDOW_TITLE, 1280, 720, SDL_WINDOW_OPENGL);
#elif defined(SDL_PLATFORM_IOS)
	/* (the whole screen at its own pixels (HIGH_PIXEL_DENSITY: the touch controls' size by the screen's density,
	   touch.c, in those pixels), the status bar hidden (BORDERLESS)) */
	window = SDL_CreateWindow(WINDOW_TITLE, 1280, 720, SDL_WINDOW_FULLSCREEN | SDL_WINDOW_BORDERLESS
		| SDL_WINDOW_HIGH_PIXEL_DENSITY);
#else
	window = SDL_CreateWindow(WINDOW_TITLE, (int)(picture_width() * window_scale_that_fits()),
		(int)(PICTURE_HEIGHT * window_scale_that_fits()),
		SDL_WINDOW_RESIZABLE | (settings.full_screen ? SDL_WINDOW_FULLSCREEN : 0));
#endif
	/* SDL_RENDER_DRIVER in the environment still chooses; the log says which one came */
	renderer = window ? create_renderer() : NULL;
	if (renderer)
		fprintf(stderr, "renderer: %s\n", SDL_GetRendererName(renderer));
	texture = renderer ? SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
		PICTURE_MAX_WIDTH, PICTURE_HEIGHT) : NULL;
	if (!texture)
		return fail("The window could not be opened.", SDL_GetError());
	fprintf(stderr, "window: %d x %d\n", picture_width(), PICTURE_HEIGHT);
#ifndef SEGASONIC_SDL2_LAYER
	{
		/* (the log: the screen's refresh, which VSYNC follows and pace_behind keeps the game's pace against) */
		const SDL_DisplayMode *mode = window ? SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window)) : NULL;

		if (mode)
			fprintf(stderr, "screen: %d x %d at %.2f Hz\n", mode->w, mode->h, (double)mode->refresh_rate);
	}
#endif
#ifdef SEGASONIC_TOUCH
	touch_open(renderer, base ? base : "");    /* (its letters come with the game: Android's in the APK) */
#endif
	SDL_free(base);
	SDL_free(saves);
#ifdef SEGASONIC_HANDHELD
	log_device();
#endif
	SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);    /* (SDL 3 makes its textures smooth, */
	SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_NONE);      /* and blends those with alpha: the frames have none) */
	pace_vsync(window, renderer, audio, settings.vsync);    /* (segasonic.ini's VSYNC, on at first) */
#ifdef SEGASONIC_CONSOLE
	console_window_settings.crt_arcade = pixels_has_arcade(renderer);    /* (PIXELS has CRT ARCADE where the GPU does it) */
#endif
#ifndef SEGASONIC_CONSOLE
	SDL_SetWindowRelativeMouseMode(window, true);    /* (the arcade's trackball; the console's waits for a click) */
#endif
	show_mouse_speed();

	SDL_zero(wanted);
	wanted.freq = SOUND_RATE;
	wanted.format = SDL_AUDIO_S16;
	wanted.channels = 2;
	SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, "1024");    /* (the device's buffer, as SDL 2's was asked for) */
	audio = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &wanted, NULL, NULL);
	if (audio)
		SDL_ResumeAudioStreamDevice(audio);    /* (a stream's device starts paused) */
#ifndef SEGASONIC_SDL2_LAYER
	{
		/* (the log: where the sound goes, as the device plays it; SDL converts the game's rate to it. A player's
		   report of the music's speed, 27-11-2026, would have come with it) */
		SDL_AudioSpec device;
		int frames = 0;

		if (audio && SDL_GetAudioDeviceFormat(SDL_GetAudioStreamDevice(audio), &device, &frames))
			fprintf(stderr, "sound: %s, the device at %d Hz, %d channels, %d frames a buffer\n",
				SDL_GetCurrentAudioDriver() ? SDL_GetCurrentAudioDriver() : "?", device.freq, device.channels, frames);
		else
			fprintf(stderr, "sound: none (%s)\n", SDL_GetError());
	}
#endif
	/* the picture, the sound and the game, as the headless runs set them up */
	picture_init(game_tiles, GAME_TILES_SIZE, game_sprites, GAME_SPRITES_SIZE);
	gl_mixer_graphics(game_tiles, GAME_TILES_SIZE, game_sprites, GAME_SPRITES_SIZE);
	{
		/* (video = cpu in the environment's SEGASONIC_VIDEO: the CPU's frames, for a GPU that draws them wrong or slowly) */
		const char *const asked = SDL_getenv("SEGASONIC_VIDEO");

		if ((!asked || SDL_strcasecmp(asked, "cpu") != 0) && gl_mixer_open(renderer))
			gl_mixer_use(GL_MIXER_GPU);
		else
			fprintf(stderr, "video: the CPU's\n");
	}
	/* the picture's rows on the cores beside the game's (runtime/src/picture_workers.c): the Switch's 1 and 2, up to
	   three elsewhere (a handheld's four cores) */
#ifdef __SWITCH__
	picture_workers_start(2);
#else
	picture_workers_start(SDL_min(SDL_GetNumLogicalCPUCores() - 1, 3));
#endif
	fprintf(stderr, "video: %d threads beside the game's\n", picture_workers_count());
	sound_attach();
	game_hooks.controls_update = on_controls_update;
	game_hooks.sprites_due = gl_mixer_sprites;
	game_hooks.frame_shown = on_frame_shown;
	game_hooks.frame_done = on_frame_done;
	game_hooks.log = on_log;
#ifdef SEGASONIC_CONSOLE
	console_draw_picture = gl_mixer_frame;
#endif
	game_power_on();
#ifdef SEGASONIC_CONSOLE
	console_prepare_sprites(game_sprites, GAME_SPRITES_SIZE);    /* (the console's changes: the game's tables are there since its power-on) */
	open_backdrop();    /* (from the game's data and the tiles) */
	set_window_icon();
#endif
	load_saved();
	pace_restart();

	for (;;)
	{
		if (!setjmp(finished))
			game_run();
#ifdef SEGASONIC_CONSOLE
		if (lan_restart_wanted || menu_restart_wanted)
		{
			const bool lan = lan_restart_wanted;

			lan_restart_wanted = menu_restart_wanted = false;
			restart(lan);    /* (a LAN game's start or end, or the pause's EXIT: the program from its start again) */
			continue;
		}
#endif
		break;
	}

	save_saved();
#ifdef SEGASONIC_HANDHELD_KEYS
	save_handheld_settings();
	fflush(stderr);
#endif
	if (audio)
		SDL_DestroyAudioStream(audio);
	SDL_Quit();
#ifdef __SWITCH__
	romfsExit();
#endif
#ifdef __ANDROID__
	exit(0);    /* (the app's process ends with the game: Android would start the next one in it, as this one left it) */
#endif
	return 0;
}
