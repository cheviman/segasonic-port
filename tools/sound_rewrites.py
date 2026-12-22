# license:BSD-3-Clause
# copyright-holders:Sebastian Toyos
"""
Name:        sound_rewrites.py
Description: the lines of the sound program's C said without the board's addresses (tools/core/z80/rewrites.py)
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

Every z80_block and z80_cycles of the lines replaced stays, in its order. struct sound is the C's own
(game_profile.SOUND_OWN_LAYOUT): where the original walks or indexes past what a record holds, the C asks the runtime for
the byte of the original's image (sound/program_data.h).
"""

REWRITES = {}

REWRITES["*"] = [
    # the game's hold and request (sound/requests.h)
    (r"sound->sound_cpu_hold != 0u", "sound_held()"),
    (r"byte = sound->sound_command_group;", "byte = sound_request_group();"),
    (r"sound->sound_command_group = 0u;", "sound_request_taken();"),
    # the vibrato offset cleared a byte at a time: one variable
    (r"(\w+)->vibrato_offset_low = 0u;\n(\s*)\1->vibrato_offset_high = 0u;", r"\1->vibrato_offset = 0u;"),
    # a player's delta time set in its low byte alone
    (r"\b(\w+)->delta_time_low = 1u;",
     r"\1->delta_time = (uint16_t)((\1->delta_time & 0xFF00u) | 1u);    /* the high byte stays */"),
]

REWRITES["sound.h"] = [
    ("void scan_drum_note_voices(uint16_t note_and_velocity, uint16_t part);",
     "void scan_drum_note_voices(uint16_t note_and_velocity, struct midi_part *part);"),
    ("void fm_note_off(uint16_t *p_voice_size, uint16_t *p_saved_channel, uint8_t *p_channel);",
     "void fm_note_off(uint16_t *p_voice_size, struct voice_walk *walk, uint8_t *p_channel);"),
    ("void update_fm_modulation(uint16_t *p_loop_count, uint16_t *p_voice);",
     "uint8_t update_fm_modulation(uint8_t walk_byte);"),
    ("void playlist_command(struct sequence_player *player, uint16_t *p_playlist, uint8_t *p_playlist_byte);",
     "void playlist_command(struct sequence_player *player, const uint8_t **p_playlist, uint8_t *p_playlist_byte);"),
    ("void select_channel_player(struct sequence_player *player, uint16_t *p_header, struct sequence_player **p_player);",
     "void select_channel_player(struct sequence_player *player, const struct sound_header *header, struct sequence_player **p_player);"),
]

# ---- the players and the sound command ----
REWRITES["step_player"] = [
    # delta_time is one variable: the halves the Z80 puts in it go in by shifts
    ("""
delta_time_low = player_address->delta_time_low;
delta_time = (((uint32_t)player_address->delta_time_high << 8) | delta_time_low) - 1u;
delta_time_high = (uint8_t)(delta_time >> 8);
delta_time_low = (uint8_t)delta_time;
player_address->delta_time_high = delta_time_high;
player_address->delta_time_low = delta_time_low;
if ((delta_time_high | delta_time_low) != 0u)
""", """
delta_time = player_address->delta_time - 1u;
player_address->delta_time = delta_time;
if (delta_time != 0u)
"""),
    ("player->delta_time_high = new_delta_high;",
     "player->delta_time = (uint16_t)((player->delta_time & 0xFFu) | new_delta_high << 8);"),
    ("player->delta_time_low = event_byte;",
     "player->delta_time = (uint16_t)((player->delta_time & 0xFF00u) | event_byte);"),
    # the song and the playlist as places in the data (sound/program_data.h)
    ("uint16_t playlist_at = 0, position = 0;",
     "const uint8_t *playlist_at = NULL, *position = NULL;"),
    ("""
port_out(ROM_BANK_HIGH, 0u);
port_out(ROM_BANK_LOW, player->bank);
position = player->position;
""", "position = song_open(player);"),
    ("player->position = position;", "set_song_position(player, position);"),
    ("""
port_out(ROM_BANK_HIGH, sound->rom_bank_high);
port_out(ROM_BANK_LOW, sound->rom_bank_low);
""", "song_close();", 2),
    ("playlist_at = player->playlist;", "playlist_at = playlist_position(player);"),
    ("event_byte = PLAYLIST_BYTES(playlist_at)[0];", "event_byte = *playlist_at;"),
    ("player->playlist = playlist_at;", "set_playlist_position(player, playlist_at);"),
]
REWRITES["*"].append((r"z80_read8\(position\)", "*position"))
REWRITES["playlist_command"] = [
    ("void playlist_command(struct sequence_player *player, uint16_t *p_playlist, uint8_t *p_playlist_byte)",
     "void playlist_command(struct sequence_player *player, const uint8_t **p_playlist, uint8_t *p_playlist_byte)"),
    ("uint16_t playlist = (uint16_t)*p_playlist;", "const uint8_t *playlist = *p_playlist;"),
    ("uint16_t saved_playlist = 0;", "const uint8_t *saved_playlist = NULL;"),
    ("""
playlist = z80_read16(saved_playlist);
next_song = PLAYLIST_BYTES(playlist)[0];
playlist++;
""", "playlist = playlist_target(saved_playlist);\nnext_song = *playlist++;"),
    # playlist_command_table (16 entries): F0 and F3-FD the jump, F1 and F2 a choice, FE, FF
    ("""
handler = playlist_command_table_ADDRESS;
handler = read_table_word(handler, playlist_byte);
z80_block(4);
switch (handler)
{
case 0x0046B4u:
""", """
z80_block(88);
z80_block(4);
switch (playlist_byte)
{
default:
"""),
    ("case 0x0046BCu:", "case 0x1u:"),
    ("case 0x0046C5u:", "case 0x2u:"),
    ("case 0x0046CEu:", "case 0xEu:"),
    ("case 0x0046DFu:", "case 0xFu:"),
    ("fill_block(cleared_player, 0u, 0x31u);", """
*cleared_player = (struct sequence_player){0};
z80_cycles(21 * 0x2F);    /* the original's LDIR over its first 0x31 bytes */
"""),
    ("fill_block(sound->sequence_players, 0u, sizeof sound->sequence_players);", """
for (size_t n = 0; n < sizeof sound->sequence_players / sizeof sound->sequence_players[0]; n++)
	sound->sequence_players[n] = (struct sequence_player){0};
z80_cycles(21 * 0x7FE);    /* the original's LDIR over their 0x800 bytes */
"""),
]
REWRITES["clear_player"] = [
    ("fill_block(player, 0u, 0x31u);", """
*player = (struct sequence_player){0};
z80_cycles(21 * 0x2F);    /* the original's LDIR over its first 0x31 bytes */
"""),
]
REWRITES["poll_sound_command"] = [
    ("command_number = z80_read8(IN_PAGE(command_address, (uint8_t)(command_address - 1u)));",
     "command_number = sound_request_number();"),
    ("uint16_t command_address = 0, header = 0;",
     "const struct sound_header *header = NULL;\nuint16_t command_address = 0;"),
    ("""
address++;
player_in_de = &sound->sequence_players[0];
address = rom_pointer(read_table_word((uint16_t)address_of(address), byte));
z80_block(29);
exchanged_player = player_in_de;
header = address_of(address);
""", """
player_in_de = &sound->sequence_players[0];
header = sound_list_header(address, byte);
z80_block(29);
exchanged_player = player_in_de;
"""),
    ("byte = SOUND_HEADER(header)->flags;", "byte = header->flags;"),
    ("select_channel_player(player, &header, &player);", "select_channel_player(player, header, &player);"),
    ("byte = SOUND_HEADER(header)->flags & 0xFu;", "byte = header->flags & 0xFu;", 2),
    ("player->position = header + 1u;", "set_song_start(player, &header->first_song);", 3),
    ("start_sequence(rom_pointer(header), player);", "start_sequence((const struct song_record *)header, player);"),
    ("""
header++;
byte = SOUND_HEADER(header - 0x1u)->first_song;
""", "byte = header->first_song;"),
    ("player->playlist = header + 1u;",
     "set_playlist_position(player, &header->first_song + 1);    /* the playlist follows its first song */"),
]
REWRITES["start_song"] = [
    ("""
song_header = address_of(address);
song_player = exchanged_player;
start_sequence(rom_pointer(song_header), song_player);
""", """
song_player = exchanged_player;
start_sequence(address, song_player);
"""),
]
REWRITES["start_sequence"] = [("player->position = header->sequence;", "set_song_record(player, header);")]
REWRITES["select_channel_player"] = [
    ("void select_channel_player(struct sequence_player *player, uint16_t *p_header, struct sequence_player **p_player)",
     "void select_channel_player(struct sequence_player *player, const struct sound_header *header, struct sequence_player **p_player)"),
    ("""
uint16_t header = (uint16_t)*p_header;

z80_block(55);
""", "z80_block(55);"),
    ("""
header++;
player += (int8_t)((EFFECT_HEADER(header - 0x1u)->first_status & 0xFu) - 0xAu);
header--;
*p_header = header;
""", "player += (int8_t)((((const struct effect_header *)header)->first_status & 0xFu) - 0xAu);"),
]
# ---- the MIDI messages ----

REWRITES["play_midi_message"] = [
    ("""
sound->kit_pitch_low = kit_note->pitch_low;
sound->kit_pitch_high = kit_note->pitch_high;
""", "sound->kit_pitch = (uint16_t)(kit_note->pitch_low | kit_note->pitch_high << 8);"),
    # CC 1: the walk over the 8 sample voices' and 12 FM voices' MIDI channel
    ("voice_field = address_of(&sound->sample_voices[0].midi_channel);",
     "struct voice_walk walk = { 3u, 0u };    /* the first voice's midi_channel byte; see update_fm_modulation */"),
    ("if (channel == z80_read8(voice_field))", "if (channel == walk_read(&walk, 0u))"),
    ("voice_field = voice_field - 1u - 1u - 1u;", "walk.at -= 3u;    /* the record's flags */"),
    ("if ((z80_read8(voice_field) & 0x7Fu) != 0u)", "if ((walk_read(&walk, 0u) & 0x7Fu) != 0u)"),
    ("voice_field += 3u;", "walk.at += 3u;"),
    ("voice_field += 0x12u;", "walk.at += VOICE_IMAGE_BYTES;"),
    ("""
voices_left_pair = (uint32_t)voices_left << 8;
update_fm_modulation(&voices_left_pair, &voice_field);
voices_left = (uint8_t)(voices_left_pair >> 8);
""", "walk.at += update_fm_modulation(walk_read(&walk, 1u));    /* its code byte */"),
    # CC 50
    ("bend_entry = channel_pitch_bends_ADDRESS;", "voice_field = 0u;    /* the byte of the bends */"),
    ("""
z80_write8(bend_entry, 0u);
bend_entry++;
""", """
/* 16 bytes, the first 8 bends: whole ones, nothing reads them between the two */
sound->channel_pitch_bends[voice_field / 2u] = 0u;
voice_field++;
"""),
    # CC 11 with 0: the voice's bytes 4-9 get the value (0), then on to the next voice; 4 and 6 hold nothing
    ("""
vibrato_voice_at = pointer_to(address_of(vibrato_voice_at) + 4u);
voices_or_bytes_left = 6u;
""", "voices_or_bytes_left = 6u;"),
    ("""
vibrato_voice_at->flags = control_value;
vibrato_voice_at = pointer_to(address_of(vibrato_voice_at) + 1u);
""", ""),
    ("vibrato_voice_at = pointer_to(address_of(vibrato_voice_at) + 8u);", """
vibrato_voice_at->level = control_value;
vibrato_voice_at->vibrato_delay = control_value;
vibrato_voice_at->vibrato_wait = control_value;
vibrato_voice_at->vibrato_range = control_value;
vibrato_voice_at++;    /* 4 + 6 + 8 bytes: one voice */
"""),
    # CC 7B and 80: the walk goes on from the place fm_note_off hands back, by the step it hands back
    ("released_voice_field = FM_VOICE_ADDRESS(0);",
     "struct voice_walk walk = { 8u * VOICE_IMAGE_BYTES, 0u };    /* the first FM voice */"),
    ("if ((z80_read8(released_voice_field) >> 6) & 1u)", "if ((walk_read(&walk, 0u) >> 6) & 1u)"),
    ("released_voice_field += 3u;", "walk.at += 3u;"),
    ("if (channel != z80_read8(released_voice_field))", "if (channel != walk_read(&walk, 0u))"),
    ("released_voice_field = released_voice_field - 1u - 1u - 1u;", "walk.at -= 3u;", 2),
    ("fm_note_off(&voice_size, &released_voice_field, &channel);", "fm_note_off(&voice_size, &walk, &channel);"),
    ("z80_write8(released_voice_field, z80_read8(released_voice_field) & 0xBFu);", "walk_write(&walk, walk_read(&walk, 0u) & 0xBFu);    /* sounding no more */"),
    ("released_voice_field += voice_size;", "walk.at += voice_size;"),
    ("""
sound->channel_controls[control_value] = 0u;
sound->channel_pitch_bends[control_value] = 0u;
""", "clear_channel(control_value);    /* on CC 80 the value, past the 16 channels: the original's */"),
]

# unused (nothing calls it): its part as the pointer it passes on
REWRITES["scan_drum_note_voices"] = [
    ("void scan_drum_note_voices(uint16_t note_and_velocity, uint16_t part)",
     "void scan_drum_note_voices(uint16_t note_and_velocity, struct midi_part *part)"),
    ("allocate_sample_voice((uint8_t)note_and_velocity, pointer_to(part));",
     "allocate_sample_voice((uint8_t)note_and_velocity, part);", 2),
]

REWRITES["allocate_sample_voice"] = [
    ("velocity_then_steal_low = (uint8_t)address_of(&order_entry->allocation_order);",
     "velocity_then_steal_low = (uint8_t)(order_entry - sound->sample_voices);"),
    ("new_voice = pointer_to(0xFFFAu + IN_PAGE(address_of(&order_entry->allocation_order), velocity_then_steal_low));",
     "new_voice = &sound->sample_voices[velocity_then_steal_low];    /* one is always found: no order is past 0xFF */"),
]

# CC 1 for one voice: the walk that calls it goes on as many bytes further as this hands back. An FM voice: none. A
# sample voice: 1, the original's bug (it comes back from 0x0900 with HL one byte on), so every voice after it is read a
# byte later
REWRITES["update_fm_modulation"] = [
    ("""
void update_fm_modulation(uint16_t *p_loop_count, uint16_t *p_voice)
{
uint16_t loop_count = (uint16_t)*p_loop_count;
uint16_t voice = (uint16_t)*p_voice;
uint8_t chip_channel = 0, fm_register = 0, pan_register = 0, register_value = 0, voice_chip_channel = 0;
uint8_t saved_count = 0, saved_voice_chip_channel = 0;

z80_block(26);
voice++;
voice_chip_channel = SAMPLE_VOICE(voice - 0x1u)->number;
if (voice_chip_channel >> 7 == 0u)
{
z80_cycles(6);
loop_count = (loop_count & ~0xFFu) | voice_chip_channel;
}
else
{
z80_block(10);
z80_block(90);
saved_count = loop_count >> 8;
saved_voice_chip_channel = voice_chip_channel;
chip_channel = voice_chip_channel;
sound->fm_channel = chip_channel;
pan_register = (chip_channel & 3u) - 0x4Cu;
register_value = (sound->fm_pan_modulation & 7u) | 0xC0u;
fm_register = pan_register;
write_fm_channel(fm_register, register_value);
z80_block(26);
voice--;
loop_count = ((uint32_t)saved_count << 8) | saved_voice_chip_channel;
}
*p_loop_count = loop_count;
*p_voice = voice;
}
""", """
uint8_t update_fm_modulation(uint8_t walk_byte)
{
	z80_block(26);
	if (walk_byte >> 7 == 0u)
	{
		z80_cycles(6);
		return 1u;
	}
	z80_block(10);
	z80_block(90);
	synth_modulation_by_code(walk_byte, (sound->fm_pan_modulation & 7u) | 0xC0u);
	z80_block(26);
	return 0u;
}
"""),
]

# ---- the note off of an FM program ----
REWRITES["fm_note_off"] = [
    ("void fm_note_off(uint16_t *p_voice_size, uint16_t *p_saved_channel, uint8_t *p_channel)",
     "void fm_note_off(uint16_t *p_voice_size, struct voice_walk *walk, uint8_t *p_channel)"),
    ("saved_channel = IN_PAGE(saved_channel, channel);",
     "walk_to_channel(walk, channel);    /* CC 7B/80's walk: its low byte replaced, as the original's HL */"),
    ("""
channel = (uint8_t)saved_channel;
voice_size = channel;
saved_channel = channel_controls_ADDRESS + voice_size;
if (z80_read8(saved_channel) >> 7 == 0u)
""", """
voice_size = channel;
walk_to_controls(walk, channel);    /* the original's: the walk leaves the voices */
if (sound->channel_controls[voice_size] >> 7 == 0u)
"""),
    ("channel = (uint8_t)saved_channel;", ""),    # (the walk's low byte: the channel)
    ("voice = pointer_to(address_of(voice) + voice_size);", "voice++;"),
    ("*p_saved_channel = saved_channel;", ""),
]

# ---- the sound layer: what the program plays, as events (runtime/include/sound/layer.h) ----
# The bodies of game_profile.SOUND_LAYER_FUNCTIONS and the writes below are runtime/src/sound_layer_chips.c's, with
# their z80_block and z80_cycles; a sample voice is named by its number.

def number_of(voice):
    return f"(uint8_t)({voice} - sound->sample_voices)"

def add(function, *changes):
    REWRITES.setdefault(function, []).extend(changes)

REWRITES["sound.h"].append(('#include "sound/support.h"', """
#include "sound/support.h"
#include "sound/layer.h"
#include "sound/program_data.h"
#include "sound/requests.h"
"""))

add("sound_init",
    ("""
sound->refill_voices_left = 8u;
sound->refill_voice = SAMPLE_VOICE_ADDRESS(0);
""", ""),
    ("init_pcm_chip();", "sound_layer_open();"),
    ("init_pcm_tracks();", "sampled_reset();"))

add("sound_main_loop",
    ("""
if (port_in(FM2_ADDRESS) & 1u)
{
z80_block(61);
port_out(FM2_ADDRESS, 0x27u);
port_out(FM2_DATA, 0x15u);
refill_pcm_voice();
}
""", """
const int ended_voice = sampled_stream();
if (ended_voice >= 0)
	stop_pcm_voice(&sound->sample_voices[ended_voice]);
"""))

add("stop_pcm_voice",
    ("""
register_value = voice->number | 0xC0u;
pcm_register = 7u;
write_pcm_register(pcm_register, register_value);
z80_block(72);
register_value = ((register_value & 7u) * 2u) | 0x80u;
register_value = ((uint32_t)register_value << 1) | (register_value >> 7);
register_value = ((uint32_t)register_value << 1) | (register_value >> 7);
register_value = ((uint32_t)register_value << 1) | (register_value >> 7);
register_value = ((((uint32_t)register_value << 1) | (register_value >> 7)) & 0xF0u) + 0x18u;
pcm_register = 5u;
write_pcm_register(pcm_register, register_value);
z80_block(227);
""", f"sampled_note_off({number_of('voice')});"),
    ("""
voice->wave_page = 0xD0u;
voice->stream_position_low = 0xFFu;
voice->stream_position_high = 7u;
""", ""))

# CC 7 and CC 0x10: a sample voice's level
for voice, part, value in (("channel_voice", "part", "register_value"), ("music_voice", "each_part", "register_value")):
    add("play_midi_message",
        (f"""
register_value = voice_chip_channel | 0xC0u;
pcm_register = 7u;
write_pcm_register(pcm_register, register_value);
z80_block(64);
hl_2 = (uint32_t){voice}->level << 8;
""", f"""
sampled_voice({number_of(voice)});
z80_block(64);
hl_2 = (uint32_t){voice}->level << 8;
"""),
        (f"""
scale = {part}->effective_volume;
hl_2 = multiply_bytes(scale, hl_2);
z80_block(28);
register_value = (uint8_t)(hl_2 >> 8);
pcm_register = 0u;
write_pcm_register(pcm_register, register_value);
""", f"""
scale = {part}->effective_volume;
hl_2 = multiply_bytes(scale, hl_2);
z80_block(28);
sampled_level({number_of(voice)}, (uint8_t)(hl_2 >> 8));
"""))

# a sounding sample voice's new pitch (the three ways of the octave's shifts)
add("retune_voice",
    ("""
register_value |= 0xC0u;
pcm_register = 7u;
write_pcm_register(pcm_register, register_value);
""", f"sampled_voice({number_of('voice')});"),
    ("""
register_value = (uint8_t)(pitch >> 8);
pcm_register = 3u;
write_pcm_register(pcm_register, register_value);
z80_block(28);
register_value = (uint8_t)pitch;
loop_count = 2u;
write_pcm_register((uint8_t)loop_count, register_value);
z80_block(196);
old_pitch = voice->pitch_step;
voice->pitch_step = pitch;
pitch = pitch - old_pitch + voice->stream_position;
voice->stream_position = pitch;
""", f"""
loop_count = 2u;
sampled_retune({number_of('voice')}, pitch);
""", 3))

# a new note on a sample voice
NEW = number_of("new_voice")
add("allocate_sample_voice",
    ("""
keys_on = sound->pcm_channels_on ^ pcm_channel_bits[new_voice->number];
sound->pcm_channels_on = keys_on;
keys_on = ~keys_on;
pcm_register = 8u;
write_pcm_register(pcm_register, keys_on);
z80_block(67);
new_voice->wave_page = 0xD0u;
new_voice->stream_position_low = 0xFFu;
new_voice->stream_position_high = 7u;
""", f"""
sound->pcm_channels_on ^= pcm_channel_bits[new_voice->number];
sampled_cut({NEW}, sound->pcm_channels_on);
"""),
    ("""
register_value = new_voice->number;
sound->pcm_note_channel = register_value;
register_value |= 0xC0u;
pcm_register = 7u;
write_pcm_register(pcm_register, register_value);
z80_block(35);
register_value = ((register_value & 7u) * 2u) | 0x80u;
write_pcm_register(pcm_register, register_value);
z80_block(47);
register_value = ((uint32_t)register_value << 1) | (register_value >> 7);
register_value = ((uint32_t)register_value << 1) | (register_value >> 7);
register_value = ((uint32_t)register_value << 1) | (register_value >> 7);
register_value = (((uint32_t)register_value << 1) | (register_value >> 7)) & 0xF0u;
pcm_register = 5u;
write_pcm_register(pcm_register, register_value);
z80_block(24);
pcm_register = 6u;
write_pcm_register(pcm_register, register_value);
""", f"""
sound->pcm_note_channel = new_voice->number;
sampled_prepare({NEW});
""", 2),
    ("start_pcm_sample(new_voice);",
     f"sampled_load({NEW}, sound->sample_or_patch, sound->pcm_channels_on);", 2),
    ("""
register_value = (uint8_t)(pitch >> 8);
pcm_register = 3u;
write_pcm_register(pcm_register, register_value);
z80_block(28);
register_value = (uint8_t)pitch;
pcm_register = 2u;
write_pcm_register(pcm_register, register_value);
z80_block(91);
new_voice->pitch_step = pitch;
""", f"sampled_pitch({NEW}, pitch);"),
    ("""
register_value = (uint8_t)(level_product >> 8);
pcm_register = 0u;
write_pcm_register(pcm_register, register_value);
z80_block(37);
register_value = sound->note_pan;
pcm_register = 1u;
write_pcm_register(pcm_register, register_value);
z80_block(99);
keys_on = sound->pcm_channels_on | pcm_channel_bits[sound->pcm_note_channel];
sound->pcm_channels_on = keys_on;
keys_on = ~keys_on;
pcm_register = 8u;
write_pcm_register(pcm_register, keys_on);
""", f"""
sampled_level({NEW}, (uint8_t)(level_product >> 8));
z80_block(37);
sampled_pan({NEW}, sound->note_pan);
z80_block(99);
sound->pcm_channels_on |= pcm_channel_bits[sound->pcm_note_channel];
sampled_note_on({NEW}, sound->pcm_channels_on);
"""))

# ---- the synthesizer's events ----
add("sound_init",
    ("init_fm_chips();", "sound_layer_silence();"),
    ("""
z80_block(31);
timer_control = 0x15u;
fm_register = 0x27u;
write_fm1(fm_register, timer_control);
z80_block(31);
timer_control = 0x15u;
fm_register = 0x27u;
write_fm2(fm_register, timer_control);
""", "sound_tick_start();"))

add("sound_reset", ("""
port_out(IRQ_VECTOR0_INPUT, 0u);
port_out(IRQ_VECTOR1_INPUT, 1u);
port_out(IRQ_VECTOR2_INPUT, 2u);
port_out(IRQ_CONTROL, 0u);
port_out(IRQ_ACKNOWLEDGE, 0u);
port_out(IRQ_CONTROL_D8, 0xBu);
port_out(IRQ_MASK, 0u);
""", "sound_tick_connect();"))

add("sound_irq", ("""
port_out(IRQ_ACKNOWLEDGE, 0u);
port_out(FM1_ADDRESS, 0x27u);
port_out(FM1_DATA, 0x15u);
""", "sound_tick_taken();"))

# the reset: the state's members, then the shared RAM's own bytes, with the LDIR's time
add("sound_reset", ("""
fill_block(sound, 0u, 0x1F00u);
sound->new_fm_voice = NULL;
sound->next_fm_voice = NULL;
sound->vibrato_voice = NULL;
""", """
*sound = (struct sound){0};
sound_memory_reset();    /* the RAM shared with the game: 0xE000-0xFEFF cleared */
"""))

# a new note: the frequency, the patch, its levels and the key on, one event
add("play_midi_message",
    ("sound->fm_channel = new_voice_field->number;", ""),
    ("""
register_channel = (sound->fm_channel & 3u) << 8;
register_value = (uint8_t)(fnum >> 8);
fm_register = 0xA4u | (register_channel >> 8);
write_fm_channel(fm_register, register_value);
z80_block(36);
register_value = (uint8_t)fnum;
fm_register = 0xA0u | (register_channel >> 8);
write_fm_channel(fm_register, register_value);
z80_block(17);
load_fm_patch(&channel_in_part, &register_list, &patch_levels);
part_channel = (uint8_t)channel_in_part;
z80_block(7);
operators_left = 4u;
for (;;)
{
z80_block(63);
saved_count = operators_left;
saved_value = part_channel;
register_number = FM_REGISTER_NUMBERS(register_list)[0] + part_channel;
register_list++;
level_register = register_number;
total_level = patch_levels[0];
patch_levels++;
if (total_level >> 7 == 0u)
{
z80_block(21);
total_level += sound->note_level;
}
z80_block(24);
total_level &= 0x7Fu;
fm_register = level_register;
write_fm_channel(fm_register, total_level);
z80_block(18);
part_channel = saved_value;
operators_left = saved_count - 1u;
if (operators_left == 0u)
break;
z80_cycles(5);
}
z80_block(45);
register_value = sound->fm_pan_modulation;
fm_register = (uint8_t)(0xB4u + part_channel);
write_fm_channel(fm_register, register_value);
z80_block(44);
register_value = (sound->fm_channel & 7u) | 0xF0u;
fm_register = 0x28u;
write_fm_global(fm_register, register_value);
""", """
synth_note_on(new_voice_field->number, fnum, sound->sample_or_patch, sound->note_level, sound->fm_pan_modulation);
"""))

# a sounding note's volume
for function in ("apply_fm_music_volume", "apply_fm_channel_volume"):
    add(function,
        ("""
channel_code = (uint8_t)number;
sound->fm_channel = channel_code;
part_channel = channel_code & 3u;
""", ""),
        ("""
z80_block(88);
patch_levels = fm_patches[patch];
z80_block(38);
patch_levels += 21;
operators_left = 4u;
register_list = fm_level_registers;
for (;;)
{
z80_block(63);
saved_operators_left = operators_left;
saved_part_channel = part_channel;
register_number = register_list[0] + part_channel;
register_list++;
level_register = register_number;
operator_level = patch_levels[0];
patch_levels++;
if (operator_level >> 7 == 0u)
{
z80_block(38);
operator_level += sound->note_level;
fm_register = level_register;
write_fm_channel(fm_register, operator_level);
}
z80_block(18);
part_channel = saved_part_channel;
operators_left = saved_operators_left - 1u;
if (operators_left == 0u)
break;
z80_cycles(5);
}
z80_block(20);
""", "synth_level(number, patch, sound->note_level);"))

# a sounding note's new pitch: pitch bend and the vibrato
add("retune_voice",
    ("sound->fm_channel = register_value;", ""),
    ("""
register_channel = (sound->fm_channel & 3u) << 8;
register_value = (uint8_t)(fnum >> 8);
fm_register = 0xA4u | (register_channel >> 8);
write_fm_channel(fm_register, register_value);
z80_block(36);
register_value = (uint8_t)fnum;
fnum_low_register = 0xA0u | (register_channel >> 8);
write_fm_channel(fnum_low_register, register_value);
""", "synth_retune(voice->number, fnum);"))

add("step_fm_vibrato",
    ("sound->fm_channel = voice->number;", ""),
    ("""
frequency = (sound->fm_channel & 3u) << 8;
value = (uint8_t)(fnumber >> 8);
fm_register = 0xA4u | (frequency >> 8);
write_fm_channel(fm_register, value);
z80_block(36);
value = (uint8_t)fnumber;
fm_register = 0xA0u | (frequency >> 8);
write_fm_channel(fm_register, value);
""", "synth_retune(voice->number, fnumber);", 9))

# the note offs
add("stop_fm_voice", ("""
register_value = voice->number;
sound->fm_channel = register_value;
register_value &= 7u;
fm_register = 0x28u;
return write_fm_global(fm_register, register_value);
""", """
synth_note_off(voice->number);
return walk_channel_of(voice->number);
"""))

add("release_held_fm_voice", ("""
key_on_register = 0x28u;
register_value = voice->number;
sound->fm_channel = register_value;
if (((register_value >> 3) & 1u) == 0u)
{
z80_block(17);
register_value &= 7u;
fm_register = key_on_register;
write_fm1(fm_register, register_value);
return;
}
z80_block(17);
register_value &= 7u;
fm_register = key_on_register;
write_fm2(fm_register, register_value);
""", "synth_pedal_off(voice->number);"))

# a note off that goes on to no walk (the original's result nothing reads)
add("note_off", ("fm_note_off(&ignored16, &ignored16_2, &ignored8);",
                 "fm_note_off(&ignored16, NULL, &ignored8);    /* no walk goes on from here */"))

# ---- the program's data by name, not by address (sound/program_data.h) ----
add("play_midi_message",
    ("""
fnum_table_entry = rom_pointer(fm_fnum_tables_ADDRESS + (uint8_t)((voice_note & 0xFu) * 2u));
bend_index = saved_detune;
fnum_entry = fnum_table_entry[0] + bend_index;
carry = (uint16_t)(fnum_entry + bend_index) < fnum_entry;
fnum_entry += bend_index;
fnum = FM_FNUMBERS(fnum_entry)[0];
fnum = (fnum & 0xFFu) | ((uint32_t)(uint8_t)((((voice_note >> 1) | (carry << 7)) & 0x38u) + (fnum >> 8)) << 8);
""", """
fnum = fm_fnumber(voice_note & 0xFu, saved_detune);
fnum = (fnum & 0xFFu) | ((uint32_t)(uint8_t)(((voice_note >> 1) & 0x38u) + (fnum >> 8)) << 8);
"""))

# the two walks over the voices that lose their count and go on past the 20th (the original's bugs), where C has no
# record. Past it nothing can give an event: every record the walk can reach has 0 as its flags byte (cleared RAM
# nothing writes, or a byte of a sequence player no request starts: the sound data's only effects on a player of their
# own are on channel 0xA, player 3, and nothing sets a fade). The reading of the original's bytes and its time are the
# comparison's: retune_past_voices and vibrato_past_voices are calls of the timed C alone (z80/untime.py)
add("play_midi_message",
    ("""
voice = &sound->sample_voices[0];
voices_left = 0x14u;
channel = sound->midi_status & 0xFu;
for (;;)
{
z80_block(29);
""", """
voice = &sound->sample_voices[0];
voices_left = 0x14u;
channel = sound->midi_status & 0xFu;
for (;;)
{
	/* A sample voice's retune whose shifts count an octave hands the count back as 0 (retune_voice), and the
	   original walks on for 255 voices more: past the 20th nothing sounds */
	if (voice == &sound->voices[20])
	{
		retune_past_voices(voices_left, channel, part);
		break;
	}
	z80_block(29);
"""),
    ("""
for (;;)
{
z80_block(49);
if ((sound->midi_status & 0xFu) == vibrato_voice_at->midi_channel)
""", """
for (;;)
{
	/* Controller 0x11 with value 0 counts 6 bytes down in the voices' counter and leaves it 0: the original walks on
	   for 255 voices from the one after the channel's first, past the 20th too: nothing past it sounds */
	if (vibrato_voice_at == &sound->voices[20])
	{
		vibrato_past_voices(voices_or_bytes_left, control_value, false);
		return;
	}
	z80_block(49);
	if ((sound->midi_status & 0xFu) == vibrato_voice_at->midi_channel)
"""),
    ("""
z80_cycles(5);
z80_block(36);
} while ((vibrato_voice_at->flags & 0x40u) == 0u);
""", """
z80_cycles(5);
if (vibrato_voice_at == &sound->voices[20])
{
	vibrato_past_voices(voices_or_bytes_left, control_value, true);
	return;
}
z80_block(36);
} while ((vibrato_voice_at->flags & 0x40u) == 0u);
"""))

# ---- a voice is its number (0-7 sampled, 8-19 synthesizer), not the value the chips take ----
add("init_track_channels",
    ("code_entry = voice_chip_channels;", ""),
    ("""
sample_voice->number = code_entry[0];
code_entry++;
""", "sample_voice->number = (uint8_t)(sample_voice - sound->voices);"))
add("play_midi_message",
    ("if (voice_chip_channel >> 7 == 0u)", "if (voice_chip_channel < 8u)", 2),
    ("if (voice->number >> 7 == 0u)", "if (voice->number < 8u)"))
add("retune_voice", ("if (register_value >> 7 != 0u)", "if (register_value >= 8u)"))
