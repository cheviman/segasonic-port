/**
 *    Name:        main.c
 *    Description: runs the game with no screen or sound, with the controls a script drives, and writes a hash of the
 *                 picture and of the sound of every frame
 *    Version:     0.1.0
 *    Created:     11-10-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Usage: sonic_game_headless [--frames N] [--script FILE] [--video-hashes FILE] [--video-dump N ... --video-dir DIR]
 *                               [--sound-hashes FILE] [--sound-events FILE] [--state-hashes FILE] [--state-send]
 *                               [--state-compare DIFFERENCE] [--state-leave-out FILE] [--state-dump FRAME FILE]
 *                               [--wide] [--sound-wav FILE] [--assets FILE] [--extract ROM_SET]
 *    The game's data is its assets pack (game/data.h): --assets, or segasonic.assets beside the executable.
 *    --extract first writes that pack from the player's ROM set (a .zip or a folder), as the first run does
 *    (runtime/src/extract.c). --video-hashes and --video-dump draw every frame (video/picture.h): the hash of each, and
 *    frames as BMP. --sound-hashes runs the sound program too, and hashes its samples of each frame. --sound-events
 *    logs what the sound program does (sound/events_log.h). The --state options are the game's state by its members' names
 *    (state/state_notes.h): a hash of each frame, two programs in step (one sends, the other compares), a frame as text.
 *    --wide draws a port's wider picture (picture_set_wide). SEGASONIC_VIDEO_WORKERS=N in the environment draws the
 *    picture's rows on N threads beside this one, as the ports do: the frames are the same, which the checks show.
 *    --sound-wav writes the run's sound. The console game's headless has its own options too (console_run.h).
 */
#include "script.h"
#include "state/state_notes.h"
#include "state/state_places.h"
#include "game/data.h"
#include "game/extract.h"
#include "game/port.h"
#include "sound/events_log.h"
#include "sound/layer.h"
#include "sound/sampler.h"
#include "sound/schedule.h"
#include "video/native.h"
#include "video/picture.h"
#include "video/port_picture.h"
#ifdef SEGASONIC_CONSOLE
#include "console.h"
#include "console_run.h"
#else
#define CONSOLE_USAGE ""
#endif

#include <inttypes.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define USAGE "Usage: sonic_game_headless [--frames N] [--script FILE]" \
	" [--video-hashes FILE] [--video-dump N ... --video-dir DIR]" \
	" [--sound-hashes FILE] [--sound-events FILE] [--state-hashes FILE] [--state-send] [--state-compare DIFFERENCE] [--state-leave-out FILE] [--state-dump FRAME FILE] [--sprite-census FILE] [--tile-census FILE]" \
	" [--wide] [--sound-wav FILE] [--assets FILE] [--extract ROM_SET]" CONSOLE_USAGE "\n"
#define ASSETS_FILE "segasonic.assets"
#define MAX_VIDEO_DUMPS 64
#define CENSUS_SLOTS (1u << 20)

static jmp_buf finished;
static uint64_t frames_wanted = 600;
/* The frames run, a restart's (the game's frames from 0 again) counted in: the actions', the dumps', the hashes' and
   --frames' */
static uint64_t frames_before_restart, clock_before_restart;
#define FRAMES_RUN (frames_before_restart + game_frames())
#define CLOCK_RUN  (clock_before_restart + game_clock_frame())
static test_script *script;
static FILE *video_hashes;
static uint64_t video_dumps[MAX_VIDEO_DUMPS];
static int video_dump_count;
static const char *video_dir;
static FILE *sound_hashes;
static FILE *sound_wav;
static uint32_t sound_wav_samples;
static FILE *sprite_census;
static uint64_t *census_seen;    /* hashes of the sprite and color sets written, open addressing (0 = free) */

/* --sprite-census: every sprite of the ROM the list draws, with the colors its pens show, once per set of
   colors and way of drawing it: "ADDRESS WORDS ROWS BITS OPAQUE COLOR..." (hex; OPAQUE 1 when it draws the
   end code and goes on past it, else 0; colors RGB555, one a pen) */
static void on_sprite_drawn(uint32_t address, int words, int rows, bool bits8, bool opaque, const uint16_t *pixels)
{
	const int pens = bits8 ? 256 : 16;
	uint16_t colors[256];
	uint64_t hash = 0xcbf29ce484222325ull;
	uint32_t slot;

	for (int pen = 0; pen < pens; pen++)
		colors[pen] = picture_sprite_pixel_color(pixels[pen]);
	hash = (hash ^ address) * 0x100000001b3ull;
	hash = (hash ^ (uint64_t)((uint32_t)words << 16 | (uint32_t)rows << 2 | (opaque ? 2u : 0u) | (bits8 ? 1u : 0u)))
		* 0x100000001b3ull;
	for (int pen = 0; pen < pens; pen++)
		hash = (hash ^ colors[pen]) * 0x100000001b3ull;
	if (hash == 0)
		hash = 1;
	for (slot = (uint32_t)hash & (CENSUS_SLOTS - 1); census_seen[slot] != 0; slot = (slot + 1) & (CENSUS_SLOTS - 1))
		if (census_seen[slot] == hash)
			return;
	census_seen[slot] = hash;
	fprintf(sprite_census, "%06X %d %d %d %d", address, words, rows, bits8 ? 8 : 4, opaque ? 1 : 0);
	for (int pen = 0; pen < pens; pen++)
		fprintf(sprite_census, " %04X", colors[pen]);
	fputc('\n', sprite_census);
}

/* --tile-census: every tile the tilemaps that are on show (every TILE_CENSUS_EVERY frames), with the colors
   its pens show, once per set of colors: "TILE COLOR TILEMAP COLOR..." (hex; colors RGB555, one a pen) */
#define TILE_CENSUS_EVERY 30
static FILE *tile_census;
static uint64_t *tile_census_seen;

static void on_tile_shown(int tilemap, uint32_t tile, uint16_t color)
{
	uint16_t colors[16];
	uint64_t hash = 0xcbf29ce484222325ull;
	uint32_t slot;

	if (game_frames() % TILE_CENSUS_EVERY != 0)
		return;
	for (int pen = 0; pen < 16; pen++)
		colors[pen] = picture_tile_pen_color(tilemap, color, pen);
	hash = (hash ^ tile) * 0x100000001b3ull;
	for (int pen = 0; pen < 16; pen++)
		hash = (hash ^ colors[pen]) * 0x100000001b3ull;
	if (hash == 0)
		hash = 1;
	for (slot = (uint32_t)hash & (CENSUS_SLOTS - 1); tile_census_seen[slot] != 0; slot = (slot + 1) & (CENSUS_SLOTS - 1))
		if (tile_census_seen[slot] == hash)
			return;
	tile_census_seen[slot] = hash;
	fprintf(tile_census, "%04X %03X %d", tile, color, tilemap);
	for (int pen = 0; pen < 16; pen++)
		fprintf(tile_census, " %04X", colors[pen]);
	fputc('\n', tile_census);
}

/* The last frame the video drew, as a 24-bit BMP */
static void write_bmp(const char *path)
{
	int width;
	const uint32_t *pixels = picture_frame(&width);
	const uint32_t row = ((uint32_t)width * 3 + 3) & ~3u;
	const uint32_t size = 54 + row * PICTURE_HEIGHT;
	uint8_t *file = (uint8_t *)calloc(size, 1);
	FILE *output;

	if (!file)
		return;
	for (int byte = 0; byte < 4; byte++)
	{
		file[2 + byte] = (uint8_t)(size >> (8 * byte));
		file[18 + byte] = (uint8_t)((uint32_t)width >> (8 * byte));
		file[22 + byte] = (uint8_t)((uint32_t)PICTURE_HEIGHT >> (8 * byte));
	}
	file[0] = 'B';
	file[1] = 'M';
	file[10] = 54;
	file[14] = 40;
	file[26] = 1;
	file[28] = 24;
	for (int y = 0; y < PICTURE_HEIGHT; y++)
		for (int x = 0; x < width; x++)
		{
			const uint32_t pixel = pixels[y * PICTURE_MAX_WIDTH + x];
			uint8_t *out = &file[54 + (uint32_t)(PICTURE_HEIGHT - 1 - y) * row + (uint32_t)x * 3];

			out[0] = (uint8_t)pixel;
			out[1] = (uint8_t)(pixel >> 8);
			out[2] = (uint8_t)(pixel >> 16);
		}
	output = fopen(path, "wb");
	if (output)
	{
		fwrite(file, 1, size, output);
		fclose(output);
	}
	else
		fprintf(stderr, "%s: cannot write\n", path);
	free(file);
}

static void on_log(const char *message)
{
	fprintf(stderr, "%s\n", message);
}

/* --sound-wav: a WAV's header for 'samples' stereo samples of 16 bits (written again at the end, with the count) */
static void put32(uint8_t *at, uint32_t value)
{
	for (int byte = 0; byte < 4; byte++)
		at[byte] = (uint8_t)(value >> (8 * byte));
}

static void write_wav_header(FILE *output, uint32_t samples)
{
	const uint32_t rate = (uint32_t)SAMPLER_RATE, data = samples * 4u;
	uint8_t header[44];

	memcpy(header, "RIFF", 4);
	put32(header + 4, 36u + data);
	memcpy(header + 8, "WAVEfmt ", 8);
	put32(header + 16, 16u);                     /* (the format's size) */
	put32(header + 20, 1u | 2u << 16);           /* (PCM, two channels) */
	put32(header + 24, rate);
	put32(header + 28, rate * 4u);               /* (bytes a second) */
	put32(header + 32, 4u | 16u << 16);          /* (bytes a sample, bits a channel) */
	memcpy(header + 36, "data", 4);
	put32(header + 40, data);
	fseek(output, 0, SEEK_SET);
	fwrite(header, 1, sizeof(header), output);
	fseek(output, 0, SEEK_END);
}

/* The frame's samples: their hash, and into the WAV */
static uint64_t samples_hash(void)
{
	static int16_t samples[2 * 4096];
	const size_t count = 2 * sound_layer_samples(game_time(), samples, 4096);
	uint64_t hash = 0xcbf29ce484222325ull;

	for (size_t index = 0; index < count; index++)
		hash = (hash ^ (uint16_t)samples[index]) * 0x100000001b3ull;
	if (sound_wav)
	{
		fwrite(samples, sizeof(samples[0]), count, sound_wav);
		sound_wav_samples += (uint32_t)(count / 2);
	}
	return hash;
}

static void on_frame_done(void)
{
	const uint64_t frame = FRAMES_RUN - 1;

	state_notes_frame(frame);
	if (video_hashes)
		fprintf(video_hashes, "%" PRIu64 " %016" PRIx64 "\n", frame, picture_frame_hash());
	if (sound_hashes || sound_wav)
	{
		const uint64_t hash = samples_hash();

		if (sound_hashes)
			fprintf(sound_hashes, "%" PRIu64 " %016" PRIx64 "\n", frame, hash);
	}
	for (int index = 0; index < video_dump_count && video_dir; index++)
		if (video_dumps[index] == frame)
		{
			char path[1024];

			snprintf(path, sizeof(path), "%s/frame_%" PRIu64 ".bmp", video_dir, video_dumps[index]);
			write_bmp(path);
		}
	if (FRAMES_RUN >= frames_wanted)
		longjmp(finished, 1);
#ifdef SEGASONIC_CONSOLE
	if (console_run_frame_done(FRAMES_RUN))
		longjmp(finished, 1);
#endif
}

/* a script's 'mode': the high byte of the screen's mode, as it is seen among the settings' cells too */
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

#ifdef SEGASONIC_CONSOLE
	console_run_controls_before();
#endif
	test_script_apply(script, CLOCK_RUN, &game_controls, &actions);
#ifdef SEGASONIC_CONSOLE
	console_run_controls_after(CLOCK_RUN);
#endif
}

int main(int argc, char **argv)
{
	const char *script_path = NULL;
	const char *video_hashes_path = NULL;
	const char *sound_hashes_path = NULL;
	const char *sound_events_path = NULL;
	const char *sound_wav_path = NULL;
	const char *state_hashes_path = NULL;
	const char *sprite_census_path = NULL;
	const char *tile_census_path = NULL;
	const char *assets_path = NULL;
	const char *extract_source = NULL;
	char beside[1024];
	bool frames_given = false;
	bool wide = false;

	for (int index = 1; index < argc; index++)
	{
#ifdef SEGASONIC_CONSOLE
		const int taken = console_run_option(argc, argv, &index);

		if (taken < 0)
			return 1;
		if (taken > 0)
			continue;
#endif
		if (strcmp(argv[index], "--frames") == 0 && index + 1 < argc)
		{
			frames_wanted = strtoull(argv[++index], NULL, 10);
			frames_given = true;
		}
		else if (strcmp(argv[index], "--script") == 0 && index + 1 < argc)
			script_path = argv[++index];
		else if (strcmp(argv[index], "--video-hashes") == 0 && index + 1 < argc)
			video_hashes_path = argv[++index];
		else if (strcmp(argv[index], "--video-dump") == 0 && index + 1 < argc && video_dump_count < MAX_VIDEO_DUMPS)
			video_dumps[video_dump_count++] = strtoull(argv[++index], NULL, 10);
		else if (strcmp(argv[index], "--video-dir") == 0 && index + 1 < argc)
			video_dir = argv[++index];
		else if (strcmp(argv[index], "--sound-hashes") == 0 && index + 1 < argc)
			sound_hashes_path = argv[++index];
		else if (strcmp(argv[index], "--sound-wav") == 0 && index + 1 < argc)
			sound_wav_path = argv[++index];
		else if (strcmp(argv[index], "--sound-events") == 0 && index + 1 < argc)
			sound_events_path = argv[++index];
		else if (strcmp(argv[index], "--state-hashes") == 0 && index + 1 < argc)
			state_hashes_path = argv[++index];
		else if (strcmp(argv[index], "--state-send") == 0)
			state_notes.send = true;
		else if (strcmp(argv[index], "--state-compare") == 0 && index + 1 < argc)
		{
			state_notes.compare = true;
			state_notes.difference_path = argv[++index];
		}
		else if (strcmp(argv[index], "--state-leave-out") == 0 && index + 1 < argc)
			state_notes.leave_out_path = argv[++index];
		else if (strcmp(argv[index], "--state-dump") == 0 && index + 2 < argc)
		{
			state_notes.dump_frame = strtoull(argv[++index], NULL, 10);
			state_notes.dump_path = argv[++index];
		}
		else if (strcmp(argv[index], "--sprite-census") == 0 && index + 1 < argc)
			sprite_census_path = argv[++index];
		else if (strcmp(argv[index], "--tile-census") == 0 && index + 1 < argc)
			tile_census_path = argv[++index];
		else if (strcmp(argv[index], "--wide") == 0)
			wide = true;
		else if (strcmp(argv[index], "--assets") == 0 && index + 1 < argc)
			assets_path = argv[++index];
		else if (strcmp(argv[index], "--extract") == 0 && index + 1 < argc)
			extract_source = argv[++index];
		else
		{
			fprintf(stderr, USAGE);
			return 1;
		}
	}
	if (!assets_path)
	{
		/* (the executable's folder, as argv[0] gives it) */
		const char *slash = strrchr(argv[0], '/'), *backslash = strrchr(argv[0], '\\');
		const char *last = slash > backslash ? slash : backslash;

		snprintf(beside, sizeof(beside), "%.*s" ASSETS_FILE, last ? (int)(last - argv[0] + 1) : 0, argv[0]);
		assets_path = beside;
	}
	if (extract_source)
	{
		const char *problem = game_data_extract(extract_source, assets_path);

		if (problem)
		{
			fprintf(stderr, "%s: %s\n", extract_source, problem);
			return 1;
		}
	}
	switch (game_data_load(assets_path))
	{
	case GAME_DATA_LOADED:
		break;
	case GAME_DATA_MISSING:
		fprintf(stderr, "%s: no game assets\n", assets_path);
		return 1;
	default:
		fprintf(stderr, "%s: the game assets cannot be read\n", assets_path);
		return 1;
	}
	if (script_path)
	{
		char error[256];

		script = test_script_load(script_path, error, sizeof(error));
		if (!script)
		{
			fprintf(stderr, "%s\n", error);
			return 1;
		}
		if (!frames_given && test_script_frames(script))
			frames_wanted = test_script_frames(script);
	}
	if (video_hashes_path || video_dump_count || sprite_census_path || tile_census_path)
	{
		const char *workers = getenv("SEGASONIC_VIDEO_WORKERS");

		picture_init(game_tiles, GAME_TILES_SIZE, game_sprites, GAME_SPRITES_SIZE);
#ifdef SEGASONIC_CONSOLE
		game_hooks.frame_shown = console_draw_frame;    /* (WIDE's sides of a stage's map too) */
#else
		picture_set_wide(wide);
#endif
		picture_workers_start(workers ? atoi(workers) : 0);
		if (video_hashes_path)
			video_hashes = fopen(video_hashes_path, "w");
	}
	if (sprite_census_path)
	{
		sprite_census = fopen(sprite_census_path, "w");
		census_seen = calloc(CENSUS_SLOTS, sizeof(*census_seen));
		if (!sprite_census || !census_seen)
		{
			fprintf(stderr, "%s: cannot be written\n", sprite_census_path);
			return 1;
		}
		picture_sprite_observer = on_sprite_drawn;
	}
	if (tile_census_path)
	{
		tile_census = fopen(tile_census_path, "w");
		tile_census_seen = calloc(CENSUS_SLOTS, sizeof(*tile_census_seen));
		if (!tile_census || !tile_census_seen)
		{
			fprintf(stderr, "%s: cannot be written\n", tile_census_path);
			return 1;
		}
		picture_tile_observer = on_tile_shown;
	}
#ifdef SEGASONIC_CONSOLE
	if (sound_hashes_path || sound_events_path || sound_wav_path || console_run_wants_sound())
#else
	if (sound_hashes_path || sound_events_path || sound_wav_path)
#endif
	{
		if (sound_events_path)
			sound_log_open(sound_events_path);
		sound_attach();
		if (sound_hashes_path)
			sound_hashes = fopen(sound_hashes_path, "w");
		if (sound_wav_path && (sound_wav = fopen(sound_wav_path, "wb")) != NULL)
			write_wav_header(sound_wav, 0);
	}
	if (state_hashes_path)
		state_notes.hashes = fopen(state_hashes_path, "w");

	game_hooks.controls_update = on_controls_update;
	game_hooks.frame_done = on_frame_done;
	game_hooks.log = on_log;
	game_power_on();
#ifdef SEGASONIC_CONSOLE
	console_run_start(wide);
#endif
	for (;;)
	{
		if (!setjmp(finished))
			game_run();
#ifdef SEGASONIC_CONSOLE
		if (FRAMES_RUN < frames_wanted)
		{
			const uint64_t frames = game_frames(), clock = game_clock_frame();

			if (console_run_restart())
			{
				frames_before_restart += frames;
				clock_before_restart += clock;
				continue;
			}
		}
#endif
		break;
	}
#ifdef SEGASONIC_CONSOLE
	console_run_end();
#endif
	if (sound_wav)
	{
		write_wav_header(sound_wav, sound_wav_samples);
		fclose(sound_wav);
	}

	if (video_hashes)
		fclose(video_hashes);
	if (sound_hashes)
		fclose(sound_hashes);
	if (state_notes.hashes)
		fclose(state_notes.hashes);
	if (sprite_census)
		fclose(sprite_census);
	free(census_seen);
	if (tile_census)
		fclose(tile_census);
	free(tile_census_seen);
	test_script_free(script);
	fprintf(state_notes.send ? stderr : stdout, "frames: %" PRIu64 "\n", FRAMES_RUN);
	return 0;
}
