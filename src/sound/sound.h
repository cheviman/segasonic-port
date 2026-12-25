/**
 *    Name:        sound.h
 *    Description: the sound program's ports, variables, tables, structures and functions
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#ifndef SONIC_SOUND_H
#define SONIC_SOUND_H

#include "sound/support.h"
#include "sound/layer.h"
#include "sound/program_data.h"
#include "sound/requests.h"

/* data in the program ROM the code reads */
extern const void *pcm_channel_bits_data;
#define pcm_channel_bits ((const uint8_t *)pcm_channel_bits_data)
extern const void *note_codes_data;
#define note_codes ((const uint8_t *)note_codes_data)
extern const void *pitch_bend_steps_data;
#define pitch_bend_steps ((const uint8_t *)pitch_bend_steps_data)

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
	uint8_t unread_06[2];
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
	uint8_t bank;
	const uint8_t *playlist;
	uint8_t position_banked;
};

struct instrument
{
	uint8_t flags;
	uint8_t sample_or_fm_patch;
	uint8_t pad_02[1];
	uint8_t pan;
	int8_t detune;
};

struct drum_note
{
	uint8_t pitch_low;
	uint8_t pitch_high;
	uint8_t pan;
	uint8_t sample;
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

struct pcm_sample_header
{
	uint8_t bank_high;
	uint8_t bank_low;
	uint8_t start_page;
	uint8_t bank_step;
	uint8_t address_low;
	uint8_t address_high;
};

struct register_value_pair
{
	uint8_t register_number;
	uint8_t value;
};

struct sound_list
{
	uint8_t last_number;
};

struct sound_header
{
	uint8_t flags;
	uint8_t first_song;
};

struct song_record
{
	uint8_t flags;
	uint8_t bank;
	uint8_t sequence_low;
	uint8_t sequence_high;
};

struct effect_header
{
	uint8_t flags;
	uint8_t first_status;
};

_Static_assert(sizeof(struct instrument) == 0x5, "struct instrument has the size of the program's data's records");
_Static_assert(sizeof(struct drum_note) == 0x4, "struct drum_note has the size of the program's data's records");
_Static_assert(sizeof(struct vibrato_preset) == 0x7, "struct vibrato_preset has the size of the program's data's records");
_Static_assert(sizeof(struct pcm_sample_header) == 0x6, "struct pcm_sample_header has the size of the program's data's records");
_Static_assert(sizeof(struct register_value_pair) == 0x2, "struct register_value_pair has the size of the program's data's records");
_Static_assert(sizeof(struct sound_list) == 0x1, "struct sound_list has the size of the program's data's records");
_Static_assert(sizeof(struct sound_header) == 0x2, "struct sound_header has the size of the program's data's records");
_Static_assert(sizeof(struct song_record) == 0x4, "struct song_record has the size of the program's data's records");
_Static_assert(sizeof(struct effect_header) == 0x2, "struct effect_header has the size of the program's data's records");

/* the program's data's tables of records, by name: name[i].field */
extern const void *fm_global_init_data;
#define fm_global_init ((const struct register_value_pair *)(fm_global_init_data))
extern const void *fm_operator_init_data;
#define fm_operator_init ((const struct register_value_pair *)(fm_operator_init_data))
extern const void *pcm_register_init_data;
#define pcm_register_init ((const struct register_value_pair *)(pcm_register_init_data))
extern const void *fm_patch_registers_data;
#define fm_patch_registers ((const uint8_t *)(fm_patch_registers_data))
extern const void *fm_level_registers_data;
#define fm_level_registers ((const uint8_t *)(fm_level_registers_data))
extern const void *fm_fnum_tables_data;
#define fm_fnum_tables ((const uint16_t *)(fm_fnum_tables_data))
extern const void *part_templates_data;
#define part_templates ((const uint8_t *const *)part_templates_data)
extern const void *instruments_data;
#define instruments ((const struct instrument *const *)instruments_data)
extern const void *velocity_levels_data;
#define velocity_levels ((const uint8_t *)(velocity_levels_data))
extern const void *pcm_pitch_tables_data;
#define pcm_pitch_tables ((const uint16_t *)(pcm_pitch_tables_data))
extern const void *fm_patches_data;
#define fm_patches ((const uint8_t *const *)fm_patches_data)
extern const void *drum_kits_data;
#define drum_kits ((const struct drum_note *const *)drum_kits_data)
extern const void *vibrato_presets_data;
#define vibrato_presets ((const struct vibrato_preset *const *)vibrato_presets_data)
extern const void *sound_groups_data;
#define sound_groups ((const struct sound_list *const *)sound_groups_data)
extern const void *songs_data;
#define songs ((const struct song_record *const *)songs_data)
extern const void *pcm_sample_headers_data;
#define pcm_sample_headers ((const struct pcm_sample_header *const *)pcm_sample_headers_data)

/* the program's state: its own, no place of the board's */
struct sound
{
	uint8_t midi_in_message_length;
	uint8_t midi_queue_read;
	uint8_t midi_status;
	uint8_t sample_or_patch;
	uint16_t unread_e010;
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
	uint16_t channel_pitch_bends[0x10];
	uint8_t channel_controls[0x10];
	uint8_t channel_vibrato_presets[0x10];
	uint8_t midi_queue[0x100];
	struct midi_part midi_parts[13];
	struct voice voices[20];
	uint8_t playlist_song_choice_1;
	uint8_t playlist_song_choice_2;
	uint8_t player_end_flag;
	uint8_t tick_countdown;
	uint8_t midi_queue_write;
	uint8_t midi_queue_count;
	struct sequence_player sequence_players[8];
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
void play_midi_message(uint8_t message_byte, struct midi_part *part);
void scan_drum_note_voices(uint8_t note, uint8_t velocity, struct midi_part *part);
void allocate_sample_voice(uint8_t velocity, struct midi_part *part);
void note_off(struct midi_part *part);
uint8_t retune_voice(uint8_t walk_count, struct midi_part *part, struct voice *voice);
uint8_t update_fm_modulation(uint8_t walk_byte);
void read_midi_byte(uint8_t *p_word, uint8_t *p_byte);
void receive_midi_byte_spare_return_1(void);
void receive_midi_byte_spare_return_2(void);

/* sequences.c: the sequence players stepped at every tick (their events into the MIDI queue, the playlist commands) and the V60's sound commands (songs and sequences started on players, volume fades) */
void sequence_tick(void);
void playlist_command(struct sequence_player *player, const uint8_t **p_playlist, uint8_t *p_playlist_byte);
void step_player_if_playing(struct sequence_player *player_address);
void step_player(struct sequence_player *player);
uint8_t chain_next_event(struct sequence_player *player, uint8_t data_byte);
void clear_player_end_flag(void);
void poll_sound_command(void);
void start_song(struct sequence_player *player, uint8_t song_number);
void start_sequence(const struct song_record *header, struct sequence_player *player);
void select_channel_player(struct sequence_player *player, const struct sound_header *header, struct sequence_player **p_player);
struct sequence_player *clear_player(struct sequence_player *player);
void fade_music_volume(void);
void fade_player_volume(uint8_t queue_next, struct sequence_player *player);

/* voices.c: the voices: the sample voices (stopping one) and the synthesizer's FM voices (note off, release with the sustain pedal, volumes, patches, the vibrato) */
void stop_pcm_voice(struct voice *voice);
void fm_note_off(uint16_t *p_voice_size, struct voice_walk *walk, uint8_t *p_channel);
uint8_t stop_fm_voice(struct voice *voice);
void release_held_fm_voice(struct voice *voice);
void apply_fm_music_volume(uint8_t number, struct voice *voice, struct midi_part *part);
void apply_fm_channel_volume(uint8_t number, struct voice *voice, struct midi_part *part);
void step_fm_vibrato(struct voice *voice);
uint16_t load_fixed_fm_frequency(void);

#endif
