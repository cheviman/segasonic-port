/**
 *    Name:        gl_mixer_check.c
 *    Description: draws the frames of a script on the GPU (ports/sdl/gl_mixer.c) and by the CPU, and compares them pixel by
 *                 pixel; or takes what each of them costs
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: gl_mixer_check --script FILE [--frames N] [--every N] [--renderer NAME] [--assets FILE] [--wide] [--cells]
 *                          [--scramble SEED [--only PARTS]] [--part] [--overlay] [--again N]
 *                          [--expected FILE [--takes-turns N]] [--time cpu|gpu|none] [--dump FOLDER]
 *    Every frame is drawn by both and compared (--every N: one of each N), the GPU's read back from the window's texture.
 *    --scramble draws each frame and sprite list with some of the picture's settings changed at random (put back for the
 *    game right after): the chip has effects the scripts' frames never use, such as the sprites' shadows. --only: of the
 *    list of sprites (l), its settings (s), the frame's settings (f) and the mixer (m), those in PARTS.
 *    --part draws them moved within the texture and from a column on, as a window narrower than the frame does. --wide:
 *    the wider picture; --cells: a port's own cells over the game's (both video/port_picture.h's).
 *    --overlay puts a picture over each frame (gl_mixer_overlay), another each 5 frames. --again starts the picture
 *    again every N frames, as a power-on does.
 *    --expected compares with a list of sonic_game_headless --video-hashes instead, and the CPU draws nothing the GPU does;
 *    with --takes-turns, who draws changes every N frames (the CPU, the GPU, and the GPU's frames asked of the CPU).
 *    --time draws and shows with one of them alone, or neither, and says what the frames took: the time in the calls, the
 *    processor's time of the whole program (every thread's) and, where GL has its queries, the GPU's.
 *    The window is hidden. It ends with 1 when a frame differs or the GPU could not be used.
 */
#include "gl_mixer.h"
#include "gl_functions.h"

#include "script.h"
#include "state/state_notes.h"
#include "state/state_places.h"
#include "game/data.h"
#include "game/port.h"
#include "video/native.h"
#include "video/picture.h"
#include "video/port_picture.h"

#include <inttypes.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#define GL_TIME_ELAPSED            0x88BF
#define GL_QUERY_RESULT            0x8866
#define QUERIES 8

enum timed { TIMED_NOTHING, TIMED_CPU, TIMED_GPU, TIMED_NONE };

static jmp_buf finished;
static uint64_t frames_wanted = 600;
static uint64_t every = 1;
static uint64_t turns;
static bool part;
static bool overlay;
static uint64_t again;
static bool wide;
static enum timed timed;
static test_script *script;
static uint64_t *expected;
static uint64_t expected_count;
static const char *dump_folder;

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;

static uint64_t shown;          /* frames shown, compared, and those that differ */
static uint64_t compared;
static uint64_t differing;
static uint64_t differing_pixels;
static uint64_t cpu_asked;      /* frames the GPU left to the CPU, or asked of it (--takes-turns) */
static uint64_t of_one_colour;  /* compared, but of a single colour: they prove little */
static uint64_t sided;          /* with the wider picture's sides */
static int widest;

static uint64_t in_sprites, in_frame, in_draw, in_show;    /* SDL's performance counter */
static uint64_t in_read, gpu_time, gpu_timed;

static void (GL_API *gen_queries)(GLsizei, GLuint *);
static void (GL_API *begin_query)(GLenum, GLuint);
static void (GL_API *end_query)(GLenum);
static void (GL_API *get_query)(GLuint, GLenum, uint64_t *);
static GLuint queries[QUERIES];
static uint64_t queries_begun;

static uint64_t hash_of(const uint32_t *pixels, int width)
{
	uint64_t hash = 0xcbf29ce484222325ull;

	for (int y = 0; y < PICTURE_HEIGHT; y++)
		for (int x = 0; x < width; x++)
			for (int shift = 0; shift < 24; shift += 8)
				hash = (hash ^ ((pixels[y * PICTURE_MAX_WIDTH + x] >> shift) & 0xff)) * 0x100000001b3ull;
	return hash;
}

/* The CPU's time of all the program's threads (a driver has its own), in ms */
static double processor_time(void)
{
#ifdef _WIN32
	FILETIME created, ended, kernel, user;

	GetProcessTimes(GetCurrentProcess(), &created, &ended, &kernel, &user);
	return ((double)((uint64_t)kernel.dwHighDateTime << 32 | kernel.dwLowDateTime)
		+ (double)((uint64_t)user.dwHighDateTime << 32 | user.dwLowDateTime)) / 1e4;
#else
	return (double)clock() * 1000.0 / CLOCKS_PER_SEC;
#endif
}

static void write_ppm(const char *who, const uint32_t *pixels, int width)
{
	char path[1024];
	FILE *file;

	snprintf(path, sizeof(path), "%s/%06" PRIu64 "_%s.ppm", dump_folder, game_clock_frame(), who);
	file = fopen(path, "wb");
	if (!file)
		return;
	fprintf(file, "P6 %d %d 255\n", width, PICTURE_HEIGHT);
	for (int y = 0; y < PICTURE_HEIGHT; y++)
		for (int x = 0; x < width; x++)
		{
			const uint32_t pixel = pixels[y * PICTURE_MAX_WIDTH + x];

			fputc((int)(pixel >> 16 & 0xff), file);
			fputc((int)(pixel >> 8 & 0xff), file);
			fputc((int)(pixel & 0xff), file);
		}
	fclose(file);
}

/* ---- --scramble ---- */

static uint32_t random_state;    /* 0: the frames are the game's */
static const char *scrambled = "lsfm";

static int pick(int below)
{
	random_state ^= random_state << 13;
	random_state ^= random_state >> 17;
	random_state ^= random_state << 5;
	return (int)((random_state >> 8) % (uint32_t)below);
}

static bool one_in(int count)
{
	return pick(count) == 0;
}

static uint16_t any_word(void)
{
	return (uint16_t)(pick(256) << 8 | pick(256));
}

/* A list of sprites, clips and offsets of any kind, about the screen, or the game's with other flags */
static void scramble_list(void)
{
	union video_list_entry *const list = video_state.list;
	const int count = 1 + pick(120);

	if (one_in(2))
	{
		for (int index = 0; index < VIDEO_LIST_ENTRIES; index++)
			if (list[index].control >> 14 == 0 && one_in(6))
				list[index].control ^= (uint16_t)(1u << pick(14));
		return;
	}
	for (int index = 0; index < count; index++)
	{
		union video_list_entry *const entry = &list[index];

		for (int word = 0; word < 8; word++)
			entry->word[word] = any_word();
		if (one_in(12))    /* (a clip: rows, then columns, and the one to leave alone) */
		{
			entry->word[0] = (uint16_t)(0x4000 | pick(4) << 12 | (pick(200) & 0xfff));
			entry->word[1] = (uint16_t)(60 + pick(200));
			entry->word[2] = (uint16_t)((pick(200) - 60) & 0xfff);
			entry->word[3] = (uint16_t)(150 + pick(350));
			entry->word[4] = (uint16_t)pick(200);
			entry->word[5] = (uint16_t)pick(250);
			entry->word[6] = (uint16_t)pick(300);
			entry->word[7] = (uint16_t)pick(450);
			continue;
		}
		if (one_in(20))    /* (on to the next, with an offset) */
		{
			entry->word[0] = (uint16_t)(0x8000 | pick(2) << 13 | (index + 1));
			entry->word[1] = (uint16_t)((pick(100) - 50) & 0xfff);
			entry->word[2] = (uint16_t)((pick(100) - 50) & 0xfff);
			continue;
		}
		entry->control &= 0x3fff;
		entry->source_size = (uint16_t)((1 + pick(one_in(4) ? 255 : 64)) << 8 | pick(one_in(4) ? 128 : 24));
		entry->height = (uint16_t)((entry->height & 0xf000) | pick(one_in(4) ? 1024 : 100));
		entry->width = (uint16_t)((entry->width & 0x4800) | pick(one_in(4) ? 1024 : 100));
		entry->y = (uint16_t)((pick(300) - 40) & 0xfff);
		entry->x = (uint16_t)((pick(560) - 70) & 0xfff);
	}
	list[count].control = 0xc000;
}

static void scramble_sprites(void)
{
	struct video_sprite_settings *const sprites = &video_state.settings.sprites;

	if (strchr(scrambled, 'l'))
		scramble_list();
	if (!strchr(scrambled, 's'))
		return;
	if (one_in(3))
		sprites->flip = (uint8_t)pick(4);
	if (one_in(6))
		sprites->wide = !sprites->wide;
	if (one_in(2))
		sprites->shadows = !sprites->shadows;
	if (one_in(3))
		sprites->see_through[pick(2)] = (uint8_t)pick(4);
}

static void scramble_plane(struct video_plane *plane, bool zoomed)
{
	plane->scroll_x = any_word();
	plane->scroll_x_fraction = any_word();
	plane->scroll_y = any_word();
	plane->scroll_y_fraction = any_word();
	if (one_in(2))
	{
		plane->center_x = (uint16_t)pick(512);
		plane->center_y = (uint16_t)pick(512);
	}
	if (zoomed && one_in(2))
	{
		plane->zoom_x = (uint16_t)(one_in(4) ? pick(0x1000) : 0x100 + pick(0x300));
		plane->zoom_y = (uint16_t)(one_in(4) ? pick(0x1000) : 0x100 + pick(0x300));
	}
	if (one_in(3))
		for (int page = 0; page < 4; page++)
			plane->pages[page] = (uint8_t)pick(VIDEO_PAGES);
	if (one_in(3))
		plane->flip = !plane->flip;
}

static void scramble_settings(struct video_settings *settings)
{
	bool *const switches[] = { &settings->screen_flip, &settings->planes_flip_horizontally_only, &settings->tile_bank,
		&settings->bitmap_8bpp, &settings->zoom_y_apart, &settings->wide, &settings->backdrop.per_line };

	for (size_t index = 0; index < sizeof(switches) / sizeof(switches[0]); index++)
		if (one_in(6))
			*switches[index] = !*switches[index];
	if (one_in(50))
		settings->display_on = !settings->display_on;
	if (one_in(8))
		settings->external_bank = (uint8_t)pick(4);
	if (one_in(6))
		settings->opaque_planes = (uint8_t)pick(16);
	for (int number = 0; number < VIDEO_PLANES; number++)
		if (one_in(3))
			scramble_plane(&settings->plane[number], number < 2);
	for (int index = 0; index < VIDEO_LAYERS; index++)
		if (one_in(3))
		{
			settings->layer[index].hidden = one_in(4);
			settings->layer[index].disabled = one_in(6);
			settings->layer[index].windowed = one_in(2);
			settings->layer[index].outside = one_in(2);
		}
	for (int number = 0; number < VIDEO_PLANES; number++)
		if (one_in(3))
			settings->plane[number].windows_selected = (uint8_t)pick(16);
	for (int number = 0; number < VIDEO_WINDOWS; number++)
		if (one_in(2))
			for (int edge = 0; edge < 4; edge++)
				settings->window[number].edge[edge] = (uint16_t)pick(one_in(4) ? 512 : 330);
	for (int number = 0; number < 2; number++)
		if (one_in(5))
		{
			settings->lines.row_scroll[number] = one_in(2);
			settings->lines.row_select[number] = one_in(2);
			settings->lines.line_window[number] = one_in(2);
		}
	if (one_in(6))
		settings->lines.table_block = (uint8_t)pick(64);
	if (one_in(8))
	{
		settings->text.font_bank = (uint8_t)pick(8);
		settings->text.page = (uint8_t)pick(32);
	}
	if (one_in(3))
	{
		settings->backdrop.first = (uint16_t)pick(512);
		settings->backdrop.bank = (uint8_t)pick(32);
	}
	if (one_in(3))
	{
		settings->bitmap.scroll_x = (uint16_t)pick(512);
		settings->bitmap.scroll_y = (uint16_t)pick(512);
		settings->bitmap.palette = any_word();
	}
}

static void scramble_mixing(struct video_mixing *mixing)
{
	mixing->priority = (uint8_t)pick(16);
	if (one_in(2))
		mixing->palette_base = (uint8_t)(pick(16) << 4);
	if (one_in(4))
		mixing->shift = (uint8_t)pick(4);
}

static void scramble_mixer(struct video_mixer *mixer)
{
	for (int group = 0; group < 16; group++)
		if (one_in(3))
			scramble_mixing(&mixer->group[group]);
	for (int index = 0; index < 7; index++)
		if (one_in(3))
			scramble_mixing(&mixer->layer[index]);
	for (int index = 0; index < 6; index++)
		if (one_in(3))
		{
			mixer->blend[index].sprite_groups = (uint8_t)pick(64);
			mixer->blend[index].layers = (uint8_t)pick(256);
			mixer->blend[index].offset_flag = one_in(2);
		}
	for (int index = 0; index < 9; index++)
		if (one_in(3))
			mixer->offset_layer[index] = one_in(2);
	if (one_in(4))
		mixer->offset_backdrop_flag = !mixer->offset_backdrop_flag;
	if (one_in(4))
		mixer->offset_by_flag = !mixer->offset_by_flag;
	for (int index = 0; index < 6; index++)
		if (one_in(4))
			mixer->offset[index / 3][index % 3] = (uint8_t)pick(64);
	if (one_in(3))
	{
		mixer->sprites.grouping = (uint8_t)pick(16);
		mixer->sprites.palette_source = (uint8_t)pick(4);
		mixer->sprites.palette_base = (uint8_t)(pick(16) << 4);
	}
	if (one_in(3))
		mixer->sprites.shadows = !mixer->sprites.shadows;
	if (one_in(4))
		mixer->sprites.offset_flag = !mixer->sprites.offset_flag;
	if (one_in(3))
	{
		mixer->blending.on = one_in(2);
		mixer->blending.factor = (uint8_t)pick(8);
	}
}

static void frame_or_scrambled(void)
{
	const struct video_settings settings = video_state.settings;
	const struct video_mixer mixer = video_state.mixer;

	if (random_state)
	{
		if (strchr(scrambled, 'f'))
			scramble_settings(&video_state.settings);
		if (strchr(scrambled, 'm'))
			scramble_mixer(&video_state.mixer);
	}
	gl_mixer_frame();
	video_state.settings = settings;
	video_state.mixer = mixer;
}

static void sprites_or_scrambled(void)
{
	static union video_list_entry list[VIDEO_LIST_ENTRIES];
	const struct video_sprite_settings sprites = video_state.settings.sprites;

	if (!random_state)
	{
		gl_mixer_sprites();
		return;
	}
	memcpy(list, video_state.list, sizeof(list));
	scramble_sprites();
	gl_mixer_sprites();
	memcpy(video_state.list, list, sizeof(list));
	video_state.settings.sprites = sprites;
}

static void on_sprites_due(void)
{
	const uint64_t start = SDL_GetPerformanceCounter();

	if (timed == TIMED_NONE)
		return;
	if (timed == TIMED_CPU)
		picture_sprites();
	else
		sprites_or_scrambled();
	in_sprites += SDL_GetPerformanceCounter() - start;
}

static void read_query(uint64_t number)
{
	uint64_t taken = 0;

	get_query(queries[number % QUERIES], GL_QUERY_RESULT, &taken);
	gpu_time += taken;
	gpu_timed++;
}

/* --time: the frame drawn by one of them, and shown as a window port does */
static void show_timed(void)
{
	SDL_Rect place = { 0, 0, 0, PICTURE_HEIGHT };
	SDL_FRect from;
	uint64_t at[4];
	const bool queried = timed == TIMED_GPU && get_query;

	if (timed == TIMED_NONE)
		return;
	at[0] = SDL_GetPerformanceCounter();
	if (timed == TIMED_CPU)
		picture_draw_frame();
	else
		gl_mixer_frame();
	at[1] = SDL_GetPerformanceCounter();
	place.w = timed == TIMED_CPU ? 0 : gl_mixer_width();
	if (timed == TIMED_CPU)
		picture_frame(&place.w);
	if (queried)
	{
		if (queries_begun >= QUERIES)
			read_query(queries_begun);
		begin_query(GL_TIME_ELAPSED, queries[queries_begun % QUERIES]);
	}
	if (timed == TIMED_CPU || !gl_mixer_draw(renderer, texture, &place, 0))
		SDL_UpdateTexture(texture, &place, timed == TIMED_CPU ? picture_frame(NULL) : gl_mixer_cpu_frame(),
			PICTURE_MAX_WIDTH * (int)sizeof(uint32_t));
	if (queried)
	{
		end_query(GL_TIME_ELAPSED);
		queries_begun++;
	}
	at[2] = SDL_GetPerformanceCounter();
	from.x = from.y = 0.0f;
	from.w = (float)place.w;
	from.h = (float)place.h;
	SDL_RenderTexture(renderer, texture, &from, NULL);
	SDL_RenderPresent(renderer);
	at[3] = SDL_GetPerformanceCounter();
	in_frame += at[1] - at[0];
	in_draw += at[2] - at[1];
	in_show += at[3] - at[2];
}

static void differs(const uint32_t *cpu, const uint32_t *gpu, int first, int width, uint64_t hash)
{
	uint64_t pixels = 0;
	int first_x = -1, first_y = -1;

	for (int y = 0; cpu && y < PICTURE_HEIGHT; y++)
		for (int x = first; x < first + width; x++)
			if (cpu[y * PICTURE_MAX_WIDTH + x] != gpu[y * PICTURE_MAX_WIDTH + x])
			{
				if (pixels++ == 0)
				{
					first_x = x;
					first_y = y;
				}
			}
	if (cpu && pixels == 0)
		return;
	differing++;
	differing_pixels += pixels;
	if (differing > 20)
		return;
	if (cpu)
		printf("frame %" PRIu64 ": %" PRIu64 " pixels differ, the first at column %d row %d: %06X, the GPU's %06X\n",
			game_clock_frame(), pixels, first_x, first_y, (unsigned)cpu[first_y * PICTURE_MAX_WIDTH + first_x],
			(unsigned)gpu[first_y * PICTURE_MAX_WIDTH + first_x]);
	else
		printf("frame %" PRIu64 ": its hash is %016" PRIx64 ", not the expected\n", game_clock_frame(), hash);
	if (dump_folder && cpu)
	{
		write_ppm("cpu", cpu, first + width);
		write_ppm("gpu", gpu, first + width);
	}
}

/* A picture of boxes, a third of them transparent, over the frame drawn by the GPU and over 'cpu', a copy of the CPU's */
static bool put_overlay(const SDL_Rect *place, int first, uint32_t *cpu)
{
	static uint32_t over[PICTURE_MAX_WIDTH * PICTURE_HEIGHT];
	const uint32_t picture = (uint32_t)(shown / 5);

	for (int y = 0; y < PICTURE_HEIGHT; y++)
		for (int x = 0; x < place->w; x++)
		{
			const uint32_t box = ((uint32_t)(x / 9) * 7u + (uint32_t)(y / 5) * 13u + picture) * 2654435761u;
			uint32_t *const to = &cpu[y * PICTURE_MAX_WIDTH + first + x];

			over[y * PICTURE_MAX_WIDTH + x] = (box >> 8) % 3 == 0 ? box & 0xffffff : box | 0xff000000;
			if ((box >> 8) % 3 != 0)
				*to = box & 0xffffff;
		}
	return gl_mixer_overlay(renderer, texture, place, over, PICTURE_MAX_WIDTH);
}

static void on_sprites_due(void);
static void on_frame_shown(void);

/* The picture as at a power-on, with the game where it is */
static void start_again(void)
{
	picture_init(game_tiles, GAME_TILES_SIZE, game_sprites, GAME_SPRITES_SIZE);
	gl_mixer_graphics(game_tiles, GAME_TILES_SIZE, game_sprites, GAME_SPRITES_SIZE);
	picture_set_wide(wide);
	game_hooks.sprites_due = on_sprites_due;
	game_hooks.frame_shown = on_frame_shown;
}

static void on_frame_shown(void)
{
	static uint32_t reference[PICTURE_MAX_WIDTH * PICTURE_HEIGHT];
	static uint32_t read[PICTURE_MAX_WIDTH * PICTURE_HEIGHT];
	const uint32_t *pixels = read;
	const uint64_t number = shown++;
	SDL_Rect place = { 0, 0, 0, PICTURE_HEIGHT };
	int first = 0;
	bool one_colour = true;

	if (timed)
	{
		show_timed();
		return;
	}
	if (turns)
	{
		static const enum gl_mixer_user users[3] = { GL_MIXER_CPU, GL_MIXER_GPU, GL_MIXER_GPU };

		gl_mixer_use(users[number / turns % 3]);
	}
	if (again && number % again == again - 1)
		start_again();
	frame_or_scrambled();
	if (number % every != 0)
		return;
	place.w = gl_mixer_width();
	widest = place.w > widest ? place.w : widest;
	sided += picture_side() != 0;
	if (part)    /* (a window's 300 columns of the frame's middle, or the frame further right and down) */
	{
		if (number & 1)
		{
			first = (place.w - 300) / 2;
			place.w = 300;
		}
		place.x = (int)(number % 7) * 3;
		place.y = (int)(number % 5);
	}
	memset(read, 0, sizeof(read));
	if (!expected)
		memcpy(reference, picture_frame(NULL), sizeof(reference));
	if ((turns && number / turns % 3 == 2) || !gl_mixer_draw(renderer, texture, &place, first))
	{
		cpu_asked++;
		pixels = gl_mixer_cpu_frame();
	}
	else
	{
		const bool over = !overlay || put_overlay(&place, first, reference);
		const uint64_t start = SDL_GetPerformanceCounter();
		const bool back = over && gl_mixer_read(renderer, texture, &place, read + first, PICTURE_MAX_WIDTH);

		in_read += SDL_GetPerformanceCounter() - start;
		if (!back)
		{
			printf("frame %" PRIu64 ": not read back\n", game_clock_frame());
			differing++;
			return;
		}
	}
	compared++;
	for (int x = 0; x < PICTURE_MAX_WIDTH * PICTURE_HEIGHT && one_colour; x++)
		one_colour = x % PICTURE_MAX_WIDTH < first || x % PICTURE_MAX_WIDTH >= first + place.w || pixels[x] == pixels[first];
	of_one_colour += one_colour;
	if (!expected)
		differs(reference, pixels, first, place.w, 0);
	/* (the list has the frame shown before the game ended each of its frames) */
}

static void on_frame_done(void)
{
	const uint64_t frame = game_frames() - 1;

	if (expected && !timed)
	{
		static uint32_t read[PICTURE_MAX_WIDTH * PICTURE_HEIGHT];
		const uint32_t *pixels = read;
		const SDL_Rect place = { 0, 0, gl_mixer_width(), PICTURE_HEIGHT };
		uint64_t hash;

		/* (drawn again now, the picture's state moved on: what the port shows late is the frame that was) */
		if ((turns && (shown - 1) / turns % 3 == 2) || !gl_mixer_draw(renderer, texture, &place, 0))
			pixels = gl_mixer_cpu_frame();
		else
			gl_mixer_read(renderer, texture, &place, read, PICTURE_MAX_WIDTH);
		hash = hash_of(pixels, place.w);
		if (frame < expected_count && hash != expected[frame])
			differs(NULL, pixels, 0, place.w, hash);
	}
	if (game_frames() >= frames_wanted)
		longjmp(finished, 1);
}

static void on_log(const char *message)
{
	fprintf(stderr, "%s\n", message);
}

/* a script's 'mode' and 'saved', as the headless port's (ports/headless/main.c) */
static void script_mode(uint8_t value)
{
	const uint16_t mode = (uint16_t)((video_tile_memory_word(VIDEO_SETTINGS_FIRST_WORD) & 0x00FFu) | value << 8);

	video_state_put_cell(VIDEO_SETTINGS_FIRST_WORD, mode);
	video_state_set_mode(mode, true);
	video_state_set_mode((uint16_t)~mode, false);
}

static void script_saved(uint32_t place, uint8_t value)
{
	uint8_t bytes[GAME_SAVED_BYTES];

	if (place >= sizeof bytes)
		return;
	game_saved_get(bytes);
	bytes[place] = value;
	game_saved_put(bytes, sizeof bytes);
}

static void on_controls_update(void)
{
	static const struct script_actions actions = { state_set, state_made, script_mode, script_saved, NULL };

	test_script_apply(script, game_clock_frame(), &game_controls, &actions);
}

static bool load_expected(const char *path)
{
	FILE *const file = fopen(path, "r");
	uint64_t frame, hash, room = 0;

	if (!file)
		return false;
	while (fscanf(file, "%" SCNu64 " %" SCNx64, &frame, &hash) == 2)
	{
		if (expected_count == room)
		{
			room = room ? 2 * room : 8192;
			expected = realloc(expected, (size_t)room * sizeof(*expected));
			if (!expected)
				exit(2);
		}
		expected[expected_count++] = hash;
	}
	fclose(file);
	return expected_count > 0;
}

/* --cells: cells of the port's own, one in five of all the planes' pages: other tiles, colours and flips */
static void give_cells(void)
{
	static uint16_t words[PICTURE_CELLS];
	static uint8_t marks[PICTURE_CELLS];
	uint32_t number = 1;

	for (uint32_t cell = 0; cell < PICTURE_CELLS; cell++)
	{
		number = number * 1103515245u + 12345u;
		words[cell] = (uint16_t)(number >> 16);
		marks[cell] = (number >> 8) % 5 == 0;
	}
	picture_set_cells(words, marks);
}

static bool open_window(const char *name)
{
	if (!SDL_Init(SDL_INIT_VIDEO))
		return false;
	if (strcmp(name, "opengles2") == 0)
	{
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
	}
	window = SDL_CreateWindow("gl_mixer_check", 960, 720, SDL_WINDOW_HIDDEN | SDL_WINDOW_OPENGL);
	renderer = window ? SDL_CreateRenderer(window, name) : NULL;
	if (!renderer)
		return false;
	SDL_SetRenderVSync(renderer, 0);
	texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 512, 256);
	return texture != NULL;
}

int main(int argc, char **argv)
{
	const char *script_path = NULL, *assets_path = NULL, *expected_path = NULL, *renderer_name = "opengl";
	const struct gl_mixer_counts *const counts = gl_mixer_counts();
	char beside[1024], error[256];
	bool frames_given = false, cells = false;
	const char *folder;
	double processor;

	for (int index = 1; index < argc; index++)
	{
		const char *const value = index + 1 < argc ? argv[index + 1] : NULL;
		bool taken = value != NULL;

		if (strcmp(argv[index], "--wide") == 0)
			wide = !(taken = false);
		else if (strcmp(argv[index], "--cells") == 0)
			cells = !(taken = false);
		else if (strcmp(argv[index], "--overlay") == 0)
			overlay = !(taken = false);
		else if (strcmp(argv[index], "--part") == 0)
			part = !(taken = false);
		else if (strcmp(argv[index], "--script") == 0 && value)
			script_path = value;
		else if (strcmp(argv[index], "--assets") == 0 && value)
			assets_path = value;
		else if (strcmp(argv[index], "--renderer") == 0 && value)
			renderer_name = value;
		else if (strcmp(argv[index], "--expected") == 0 && value)
			expected_path = value;
		else if (strcmp(argv[index], "--dump") == 0 && value)
			dump_folder = value;
		else if (strcmp(argv[index], "--takes-turns") == 0 && value)
			turns = strtoull(value, NULL, 10);
		else if (strcmp(argv[index], "--scramble") == 0 && value)
			random_state = (uint32_t)strtoul(value, NULL, 10) * 2654435761u;    /* (a number apart for each seed) */
		else if (strcmp(argv[index], "--only") == 0 && value)
			scrambled = value;
		else if (strcmp(argv[index], "--again") == 0 && value)
			again = strtoull(value, NULL, 10);
		else if (strcmp(argv[index], "--every") == 0 && value)
			every = strtoull(value, NULL, 10);
		else if (strcmp(argv[index], "--frames") == 0 && value)
		{
			frames_wanted = strtoull(value, NULL, 10);
			frames_given = true;
		}
		else if (strcmp(argv[index], "--time") == 0 && value)
			timed = strcmp(value, "cpu") == 0 ? TIMED_CPU : strcmp(value, "gpu") == 0 ? TIMED_GPU : TIMED_NONE;
		else
		{
			fprintf(stderr, "gl_mixer_check: %s? (the usage is at the top of tests/gl_mixer_check.c)\n", argv[index]);
			return 2;
		}
		index += taken;
	}
	if (every == 0)
		every = 1;
	if (turns && !expected_path)    /* (nobody else would draw them: there would be nothing to compare with) */
	{
		fprintf(stderr, "gl_mixer_check: --takes-turns goes with --expected\n");
		return 2;
	}
	if (!open_window(renderer_name))
	{
		fprintf(stderr, "SDL: %s\n", SDL_GetError());
		return 2;
	}
	if (!assets_path)
	{
		folder = SDL_GetBasePath();
		snprintf(beside, sizeof(beside), "%ssegasonic.assets", folder ? folder : "");
		assets_path = beside;
	}
	if (game_data_load(assets_path) != GAME_DATA_LOADED)
	{
		fprintf(stderr, "%s: no game assets\n", assets_path);
		return 2;
	}
	if (script_path && !(script = test_script_load(script_path, error, sizeof(error))))
	{
		fprintf(stderr, "%s\n", error);
		return 2;
	}
	if (script && !frames_given && test_script_frames(script))
		frames_wanted = test_script_frames(script);
	if (expected_path && !load_expected(expected_path))
	{
		fprintf(stderr, "%s: no list of hashes\n", expected_path);
		return 2;
	}
	picture_init(game_tiles, GAME_TILES_SIZE, game_sprites, GAME_SPRITES_SIZE);
	gl_mixer_graphics(game_tiles, GAME_TILES_SIZE, game_sprites, GAME_SPRITES_SIZE);
	if (!gl_mixer_open(renderer))
		return 1;
	gl_mixer_use(timed || expected ? GL_MIXER_GPU : GL_MIXER_BOTH);
	picture_set_wide(wide);
	if (cells)
		give_cells();
	SDL_FlushRenderer(renderer);
	*(void **)&gen_queries = (void *)SDL_GL_GetProcAddress("glGenQueries");
	*(void **)&begin_query = (void *)SDL_GL_GetProcAddress("glBeginQuery");
	*(void **)&end_query = (void *)SDL_GL_GetProcAddress("glEndQuery");
	*(void **)&get_query = (void *)SDL_GL_GetProcAddress("glGetQueryObjectui64v");
	if (strcmp(renderer_name, "opengl") != 0 || !gen_queries || !begin_query || !end_query)
		get_query = NULL;
	if (get_query)
		gen_queries(QUERIES, queries);

	game_hooks.sprites_due = on_sprites_due;
	game_hooks.frame_shown = on_frame_shown;
	game_hooks.controls_update = on_controls_update;
	game_hooks.frame_done = on_frame_done;
	game_hooks.log = on_log;
	game_power_on();
	processor = processor_time();
	if (!setjmp(finished))
		game_run();
	processor = processor_time() - processor;

	if (timed)
	{
		const double unit = 1000.0 / (double)SDL_GetPerformanceFrequency() / (double)shown;

		for (uint64_t back = queries_begun < QUERIES ? queries_begun : QUERIES; back > 0; back--)
			read_query(queries_begun - back);
		printf("%s frames %" PRIu64 " ms a frame: sprites %.4f frame %.4f draw %.4f show %.4f processor %.4f gpu %.4f\n",
			timed == TIMED_CPU ? "cpu" : timed == TIMED_GPU ? "gpu" : "none", shown, (double)in_sprites * unit,
			(double)in_frame * unit, (double)in_draw * unit, (double)in_show * unit, processor / (double)shown,
			gpu_timed ? (double)gpu_time / 1e6 / (double)gpu_timed : 0.0);
		return 0;
	}
	printf("frames %" PRIu64 " compared %" PRIu64 " differ %" PRIu64 " pixels %" PRIu64 " one_colour %" PRIu64 " sided %" PRIu64 " width %d"
		" | gpu %" PRIu64 " plain %" PRIu64 " blended %" PRIu64 " black %" PRIu64 " | cpu windows %" PRIu64 " failed %" PRIu64
		" asked %" PRIu64 " | layers drawn %" PRIu64 " kept %" PRIu64 "\n", shown, compared, differing, differing_pixels,
		of_one_colour, sided, widest, counts->drawn, counts->plain, counts->blended, counts->black, counts->cpu[GL_MIXER_WINDOWS],
		counts->cpu[GL_MIXER_FAILED], cpu_asked, counts->layers_drawn, counts->layers_kept);
	fprintf(stderr, "reading back: %.3f ms a frame\n",
		(double)in_read * 1000.0 / (double)SDL_GetPerformanceFrequency() / (double)(compared ? compared : 1));
	return differing != 0 || compared == 0;
}
