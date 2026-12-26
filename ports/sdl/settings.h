/**
 *    Name:        settings.h
 *    Description: the window port's settings, kept in sonic.ini beside the executable
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    07-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SONIC_SDL_SETTINGS_H
#define SONIC_SDL_SETTINGS_H

#include <stdbool.h>

typedef struct port_settings
{
	double mouse_speed;       /* trackball counts a pixel of mouse movement */
	bool separate_mice;       /* each mouse is a player's trackball (Windows), the first one player 1's */
	bool ball_rolls_on;       /* the mouse turns a ball that keeps rolling when the mouse stops */
	double ball_drag;         /* a ball rolling on its own keeps this part of its speed a frame ... */
	double ball_friction;     /* ... and loses this many counts a frame more */
	double key_roll;          /* trackball counts a frame for an arrow key held */
	double stick_roll;        /* ... for a controller's stick pushed all the way */
	double stick_dead_zone;   /* the stick's travel, in percent, that rolls nothing (issue 5: a stick's drift) */
	double window_scale;      /* the window, in times the game's picture */
	bool full_screen;
	int pixels;               /* the picture's pixels: PIXELS_* (pixels.h) */
	double crt_soft_scanlines;     /* CRT SOFT's look and CRT ARCADE's tube, each 0 to 100 (pixels_set_looks) */
	double crt_soft_mask;
	double crt_soft_vignette;
	double crt_arcade_curve;
	double crt_arcade_mask;
	double crt_arcade_glow;
	int wide;                 /* the console's wider picture: 0 off, 1 16:9, 2 16:10 (CONSOLE_WIDE_*) */
	bool vsync;               /* each frame shown at the screen's refresh */
	bool integer_scale;       /* the picture a whole number of times its pixels */
	bool fps;                 /* the frames a second shown (the picture's corner, the window's title) */
	double volume;            /* of the game's sound */
	double sega_jingle_program;    /* the console's SEGA logo jingle: the sound driver's program (0-36) */
	double sega_jingle_layer;      /* ... and the layer an octave under it (-1: none) */
	double title_music;            /* the console's title: the sound id of its song */
	double continues;              /* the console's games: their continues (-1: free play) */
	char name[11];                 /* MULTIPLAYER's NAME: this device's player's, as the rooms show it */
	bool room_code;                /* MULTIPLAYER's ROOM CODE: a room hosted asks for a code */
} port_settings;

extern port_settings settings;

/* Reads the file at 'path', or writes it with the settings as they are when there is none */
void settings_open(const char *path);

/* Reads the file again when it was saved since it was last read or written; true when it was */
bool settings_reread(void);

/* Writes the settings into the file, keeping its comments and the order of its lines */
void settings_save(void);

#endif
