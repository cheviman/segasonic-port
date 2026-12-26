/**
 *    Name:        sound.h
 *    Description: the sound program's variables, tables, structures and functions
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): its sound program in C.
 */
#ifndef SONIC_SOUND_H
#define SONIC_SOUND_H

#include "sound/layer.h"
#include "sound/requests.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SAMPLED_VOICES     8u      /* the first voices play samples, */
#define FM_VOICES          12u     /* and those after them are the synthesizer's */
#define VOICES             (SAMPLED_VOICES + FM_VOICES)
#define MUSIC_PARTS        8u      /* the first MIDI parts are the music's */
#define MIDI_PARTS         13u
#define MIDI_CHANNELS      16u
#define SEQUENCE_PLAYERS   8u
#define SOUND_GROUPS       4u

#define FM_VOICES_START    (&sound->voices[SAMPLED_VOICES])
#define VOICES_END         (&sound->voices[VOICES])

/* a voice's flags */
#define VOICE_MARKED       0x01u    /* by CC 0x51: nothing reads it */
#define VOICE_HELD         0x02u    /* its note is off, the sustain pedal keeps it */
#define VOICE_DRUM         0x10u
#define VOICE_SOUNDING     0x40u

/* a part's flags */
#define PART_OWN_VOLUME    0x01u    /* music_volume is not for it */
#define PART_ON            0x80u

#define INSTRUMENT_FM      0x02u    /* an instrument's flag: a patch of the synthesizer, and not a sample */

/* a channel's controls: the depth of its vibrato (CC 1), and the sustain pedal down (CC 0x40) */
#define MODULATION_DEPTH   0x07u
#define CHANNEL_PEDAL      0x80u

#define SYNTH_BOTH_SIDES   0xC0u    /* with the depth, what the synthesizer takes: left and right */

/* the sound program's structures */
struct voice
{
	uint8_t flags;
	uint8_t number;
	uint8_t note;
	uint8_t midi_channel;
	uint8_t level;
	uint8_t allocation_order;
	uint8_t vibrato_delay;
	uint8_t vibrato_wait;
	uint8_t vibrato_range;
	uint8_t vibrato_depth;
	uint8_t vibrato_rise;
	uint8_t vibrato_fall;
	uint8_t vibrato_phase;
	uint8_t vibrato_rate;
	uint16_t vibrato_offset;
	uint8_t vibrato_block;
};

struct midi_part
{
	uint8_t flags;
	uint8_t midi_channel;
	uint8_t volume;
	uint8_t program;
	int8_t transpose;
	int8_t fm_detune;
	uint8_t effective_volume;
};

struct sequence_player
{
	uint8_t flags;
	const uint8_t *position;
	uint16_t delta_time;
	uint8_t meta_51_value;
	uint8_t running_status;
	uint8_t fade_volume;
	uint8_t fade_speed;
	uint8_t fade_wait;
	uint8_t fade_channel_volume;
	const struct playlist_step *playlist;
};

struct instrument
{
	uint8_t flags;
	uint8_t sample_or_fm_patch;
	uint8_t pan;
	int8_t detune;
};

struct drum_note
{
	uint16_t pitch;
	uint8_t pan;
	uint8_t sample;
};

/* a drum for each note */
struct drum_kit
{
	struct drum_note notes[128];
};

struct vibrato_preset
{
	uint8_t delay;
	uint8_t wait;
	uint8_t range;
	uint8_t depth;
	uint8_t rise;
	uint8_t fall;
	uint8_t phase;
};

/* a playlist's step: a song, or from 0xF0 on a command (playlist_command) and the step it jumps to */
struct playlist_step
{
	uint8_t song;
	const struct playlist_step *jump;
};

/* a sound the game asks for: the events of a sequence, or a playlist of songs */
struct sound_header
{
	uint8_t flags;
	const uint8_t *events;
	const struct playlist_step *playlist;
};

struct sound_list
{
	uint8_t last_number;
	const struct sound_header *sounds;
};

/* the sound's data: sound_data_attach (runtime/src/sound_data.c) reads the assets into it */
extern const uint8_t *pcm_channel_bits;
extern const uint8_t *note_codes;
extern const uint8_t *velocity_levels;
extern const uint8_t *pitch_bend_steps;
extern const uint16_t *fm_fnumbers;                    /* 16 steps of bend a semitone, from the lowest's place with no bend */
extern const uint16_t *pcm_rates;                      /* the same, a sample's rates */
extern const struct midi_part *const *part_templates;
extern const struct instrument *instruments;
extern const struct drum_kit *drum_kits;
extern const struct vibrato_preset *vibrato_presets;
extern const struct sound_list *sound_groups;
extern const uint8_t *const *songs;                    /* each one's events */

/* the program's state: its own, no place of the board's */
struct sound
{
	uint8_t midi_in_message_length;
	uint8_t midi_queue_read;
	uint8_t midi_status;
	uint8_t sample_or_patch;
	uint16_t unread_start_value;
	uint8_t note_code;
	uint8_t note_level;
	int16_t pitch_bend;
	uint8_t note_pan;
	uint8_t fm_pan_modulation;
	uint8_t music_volume;
	uint16_t kit_pitch;
	uint8_t pcm_voices_used;
	uint8_t pcm_note_channel;
	uint8_t pcm_channels_on;
	uint8_t fm_voices_to_end;
	struct voice *next_fm_voice;
	int8_t sample_detune;
	struct voice *vibrato_voice;
	uint16_t vibrato_center;
	struct voice *new_fm_voice;
	uint16_t channel_pitch_bends[MIDI_CHANNELS];
	uint8_t channel_controls[MIDI_CHANNELS];
	uint8_t channel_vibrato_presets[MIDI_CHANNELS];
	uint8_t midi_queue[0x100];
	struct midi_part midi_parts[MIDI_PARTS];
	struct voice voices[VOICES];
	uint8_t playlist_song_choice_1;
	uint8_t playlist_song_choice_2;
	uint8_t player_end_flag;
	uint8_t tick_countdown;
	uint8_t midi_queue_write;
	uint8_t midi_queue_count;
	struct sequence_player sequence_players[SEQUENCE_PLAYERS];
};
extern struct sound *sound;

/* main.c: the sound program's frame: the reset, the timer interrupt (the players' tick), the main loop and sound_init; the sound layer opened and its tick started; the tracks' and MIDI parts' start values; multiply_bytes */
void sound_reset(void);
void sound_irq(void);
void sound_main_loop(void);
void sound_init(void);
void init_track_channels(void);
void init_midi_parts(void);
uint16_t multiply_bytes(uint8_t factor, uint8_t value);

/* midi.c: the MIDI messages of the queue for each part on their channel: note on and off, pitch bend, control and program changes, picking a sample voice, retuning, FM modulation */
void handle_midi_message(void);
void skip_midi_data(uint8_t first_byte);
void set_effective_volume(struct midi_part *part);
void play_midi_message(uint8_t first_byte, struct midi_part *part);
void scan_drum_note_voices(uint8_t note, uint8_t velocity, struct midi_part *part);
void allocate_sample_voice(uint8_t velocity, struct midi_part *part);
void note_off(struct midi_part *part);
struct voice *find_note_voice(struct voice *first, const struct voice *end);
void retune_voice(const struct midi_part *part, const struct voice *voice);
void update_fm_modulation(const struct voice *voice);
uint8_t read_midi_byte(void);
void receive_midi_byte_spare_return_1(void);
void receive_midi_byte_spare_return_2(void);

/* sequences.c: the sequence players stepped at every tick (their events into the MIDI queue, the playlist commands) and the game's sound commands (songs and sequences started on players, volume fades) */
void sequence_tick(void);
uint8_t playlist_command(struct sequence_player *player, const struct playlist_step *command, const struct playlist_step **playlist);
void step_player_if_playing(struct sequence_player *player);
void step_player(struct sequence_player *player);
uint8_t chain_next_event(struct sequence_player *player, uint8_t data_byte);
void clear_player_end_flag(void);
void poll_sound_command(void);
void start_song(struct sequence_player *player, uint8_t song_number);
void start_sequence(const uint8_t *events, struct sequence_player *player);
struct sequence_player *select_channel_player(const struct sound_header *header);
void clear_player(struct sequence_player *player);
void fade_music_volume(void);
void fade_player_volume(struct sequence_player *player);

/* voices.c: the voices: the sample voices (stopping one) and the synthesizer's FM voices (note off, release with the sustain pedal, volumes, patches, the vibrato) */
uint16_t fm_fnumber(uint8_t semitone, int16_t bend);
uint16_t pcm_pitch_step(uint8_t semitone, int16_t bend);
void stop_pcm_voice(struct voice *voice);
void fm_note_off(void);
void stop_fm_voice(struct voice *voice);
void release_held_fm_voice(struct voice *voice);
uint8_t fm_attenuation(const struct midi_part *part, const struct voice *voice);
void apply_fm_music_volume(const struct voice *voice, const struct midi_part *part);
void apply_fm_channel_volume(const struct voice *voice, const struct midi_part *part);
void step_fm_vibrato(struct voice *voice);
uint16_t load_fixed_fm_frequency(void);

#endif
