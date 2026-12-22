/**
 *    Name:        program_data.h
 *    Description: what the sound program reads of its data and keeps as the original's bytes, without their addresses
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The program's C holds pointers into its songs, playlists and sounds, and into its own state; these are what moves
 *    them over the data, the walks over the state's original bytes and the values the pointers had there
 *    (runtime/src/sound_program_data.c; the image of the bytes, sound_projection.c).
 */
#ifndef SOUND_PROGRAM_DATA_H
#define SOUND_PROGRAM_DATA_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

struct voice;    /* sound.h's */

struct midi_part;
struct sequence_player;
struct sound_header;
struct sound_list;
struct song_record;

/* A player's place in its song: song_open maps its bank and hands the place back, next_sequence_byte moves it on (into
   the next bank at the window's end), set_song_position keeps it after reading, song_close maps the samples' bank
   again. A sequence written among the program's own data starts with set_song_start, a song of the songs table with
   set_song_record */
const uint8_t *song_open(struct sequence_player *player);
const uint8_t *next_sequence_byte(const uint8_t *cursor, struct sequence_player *player);
void set_song_position(struct sequence_player *player, const uint8_t *position);
void set_song_start(struct sequence_player *player, const uint8_t *sequence);
void set_song_record(struct sequence_player *player, const struct song_record *header);
void song_close(void);    /* (the layer's: the samples' bank is its own) */

/* A player's place in its playlist, and the place a playlist's jump names at 'at' */
const uint8_t *playlist_position(const struct sequence_player *player);
void set_playlist_position(struct sequence_player *player, const uint8_t *position);
const uint8_t *playlist_target(const uint8_t *at);

/* Entry 'number' of a list of sounds */
const struct sound_header *sound_list_header(const struct sound_list *list, uint8_t number);

/* The YM3438's F-number and the RF5C68's rate of a semitone (0-15) at a pitch bend, in the steps of their runs */
uint16_t fm_fnumber(uint8_t semitone, uint16_t bend);
uint16_t pcm_pitch_step(uint8_t semitone, uint16_t bend);

/* The bytes of a voice's record in the original: what the walks step by */
#define VOICE_IMAGE_BYTES 0x12u

/* Where CC 1's and CC 7B/80's walks over the voices are. The original walks bytes, and goes on past a record and out of
   the voices: 'at' counts bytes from the first voice's record, or, once 'in_variables', from the program's first
   variable (the walk that stops or holds a voice goes on from the channels' controls). walk_read is the byte 'ahead'
   of it, walk_write writes the one it is at */
struct voice_walk
{
	uint16_t at;
	uint8_t in_variables;
};

uint8_t walk_read(const struct voice_walk *walk, unsigned ahead);
void walk_write(const struct voice_walk *walk, uint8_t value);
void walk_to_channel(struct voice_walk *walk, uint8_t channel);     /* the walk's low byte replaced by the channel */
void walk_to_controls(struct voice_walk *walk, uint8_t channel);    /* to the channel's controls */

/* CC 7B's and 80's clears of a channel's controls and pitch bend: CC 80 hands its value, which can be past the 16
   channels, and the original clears what is there */
void clear_channel(uint8_t index);

/* The rest of two walks over the voices that go on past the 20th (midi.c, play_midi_message: a pitch bend whose count a
   retune lost, and controller 0x11 with 0), over the original's bytes and in its time. The timed C's alone: nothing
   there can give an event (tools/sound_rewrites.py), so the game's C stops at the 20th (sound_layer_chips.c) */
void retune_past_voices(uint8_t voices_left, uint8_t channel, const struct midi_part *part);
void vibrato_past_voices(uint8_t voices_left, uint8_t preset, bool flags_first);

/* The original's bytes of the state (sound_projection.c, generated): all of them into the RAM shared with the game, or
   one, 'at' counted from the RAM's start */
void sound_project(void);
uint8_t sound_image_read(uint16_t at);
void sound_image_write(uint16_t at, uint8_t value);

/* ... where a member is a pointer: the value it had in the original, of the member's address */
uint16_t voice_address(const void *member);
uint16_t song_address(const void *member);
uint16_t playlist_address(const void *member);

/* ... and a voice's number (0-7 sampled, 8-19 synthesizer) as the byte the original has in its place: the sampled
   voice's RF5C68 channel, or 80-8E (sound_projection.c). walk_channel_of is that byte's low three bits, which the
   original's note off hands back to its walk as a channel */
uint8_t voice_number(const struct voice *voice);    /* which of sound->voices 'voice' is */
uint8_t voice_chip_code(uint8_t number);
uint16_t voice_code(const void *member);
uint8_t walk_channel_of(uint8_t number);

/* The program's reset of the RAM shared with the game, beside its own state's */
void sound_memory_reset(void);

/* The tables set over the program's data (sound_data.c) */
void sound_data_attach(void);

/* What sound_program_data.c does of the original's beside the C: its time and its bank ports. The comparison's runtime
   (sound_cpu.c) does them, the game's (sound_schedule.c) has neither */
void sound_data_block(int cycles);
void sound_data_bank(uint8_t port, uint8_t value);

#endif
