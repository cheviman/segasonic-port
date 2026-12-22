/**
 *    Name:        sound_projection.c
 *    Description: the sound program's state, and the original's bytes of it (where each member is in the RAM the original shares with the game)
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

static struct sound program_state;
struct sound *sound = &program_state;

/* a member's bytes: 'count' of them in the original, 'stride' apart from 'place', 'step' apart in the structure from
   'at'; 'address' gives the original's value of a pointer */
struct image_member
{
	uint16_t place;
	uint16_t stride;
	uint16_t count;
	uint8_t width;
	size_t at;
	size_t step;
	uint16_t (*address)(const void *member);
};

/* a voice's number as the byte the original has for it: a sampled voice's RF5C68 channel, or the synthesizer's 80-8E
   (bit 3 the chip, bit 2 the part, bits 0-1 the channel) */
uint8_t voice_chip_code(uint8_t number)
{
	if (number < 8u)
		return number;
	const unsigned synth = number - 8u;
	return (uint8_t)(0x80u | synth / 6u << 3 | synth % 6u / 3u << 2 | synth % 3u);
}

uint16_t voice_code(const void *member)
{
	return voice_chip_code(*(const uint8_t *)member);
}

static const struct image_member image_members[] =
{
	{ 0x0000u, 0x1u, 1u, 1u, offsetof(struct sound, midi_in_message_length), 1, NULL },
	{ 0x0002u, 0x1u, 1u, 1u, offsetof(struct sound, midi_queue_read), 1, NULL },
	{ 0x0008u, 0x1u, 1u, 1u, offsetof(struct sound, midi_status), 1, NULL },
	{ 0x000Du, 0x1u, 1u, 1u, offsetof(struct sound, sample_or_patch), 1, NULL },
	{ 0x0010u, 0x2u, 1u, 2u, offsetof(struct sound, unread_e010), 2, NULL },
	{ 0x0012u, 0x1u, 1u, 1u, offsetof(struct sound, note_code), 1, NULL },
	{ 0x0013u, 0x1u, 1u, 1u, offsetof(struct sound, note_level), 1, NULL },
	{ 0x0014u, 0x2u, 1u, 2u, offsetof(struct sound, pitch_bend), 2, NULL },
	{ 0x0017u, 0x1u, 1u, 1u, offsetof(struct sound, note_pan), 1, NULL },
	{ 0x001Bu, 0x1u, 1u, 1u, offsetof(struct sound, fm_pan_modulation), 1, NULL },
	{ 0x001Cu, 0x1u, 1u, 1u, offsetof(struct sound, music_volume), 1, NULL },
	{ 0x001Du, 0x2u, 1u, 2u, offsetof(struct sound, kit_pitch), 2, NULL },
	{ 0x0020u, 0x1u, 1u, 1u, offsetof(struct sound, pcm_voices_used), 1, NULL },
	{ 0x0025u, 0x1u, 1u, 1u, offsetof(struct sound, pcm_note_channel), 1, NULL },
	{ 0x0026u, 0x1u, 1u, 1u, offsetof(struct sound, pcm_channels_on), 1, NULL },
	{ 0x002Eu, 0x1u, 1u, 1u, offsetof(struct sound, fm_voices_to_end), 1, NULL },
	{ 0x002Fu, 0x2u, 1u, 2u, offsetof(struct sound, next_fm_voice), 2, voice_address },
	{ 0x0031u, 0x1u, 1u, 1u, offsetof(struct sound, sample_detune), 1, NULL },
	{ 0x0032u, 0x2u, 1u, 2u, offsetof(struct sound, vibrato_voice), 2, voice_address },
	{ 0x0034u, 0x2u, 1u, 2u, offsetof(struct sound, vibrato_center), 2, NULL },
	{ 0x0036u, 0x2u, 1u, 2u, offsetof(struct sound, new_fm_voice), 2, voice_address },
	{ 0x0040u, 0x2u, 16u, 2u, offsetof(struct sound, channel_pitch_bends[0]), 2, NULL },
	{ 0x0060u, 0x1u, 16u, 1u, offsetof(struct sound, channel_controls[0]), 1, NULL },
	{ 0x0070u, 0x1u, 16u, 1u, offsetof(struct sound, channel_vibrato_presets[0]), 1, NULL },
	{ 0x0100u, 0x1u, 256u, 1u, offsetof(struct sound, midi_queue[0]), 1, NULL },
	{ 0x0300u, 0x9u, 13u, 1u, offsetof(struct sound, midi_parts[0].flags), sizeof(struct midi_part), NULL },
	{ 0x0301u, 0x9u, 13u, 1u, offsetof(struct sound, midi_parts[0].midi_channel), sizeof(struct midi_part), NULL },
	{ 0x0302u, 0x9u, 13u, 1u, offsetof(struct sound, midi_parts[0].volume), sizeof(struct midi_part), NULL },
	{ 0x0303u, 0x9u, 13u, 1u, offsetof(struct sound, midi_parts[0].program), sizeof(struct midi_part), NULL },
	{ 0x0304u, 0x9u, 13u, 1u, offsetof(struct sound, midi_parts[0].transpose), sizeof(struct midi_part), NULL },
	{ 0x0305u, 0x9u, 13u, 1u, offsetof(struct sound, midi_parts[0].fm_detune), sizeof(struct midi_part), NULL },
	{ 0x0306u, 0x9u, 13u, 1u, offsetof(struct sound, midi_parts[0].unread_06[0]), sizeof(struct midi_part), NULL },
	{ 0x0307u, 0x9u, 13u, 1u, offsetof(struct sound, midi_parts[0].unread_06[1]), sizeof(struct midi_part), NULL },
	{ 0x0308u, 0x9u, 13u, 1u, offsetof(struct sound, midi_parts[0].effective_volume), sizeof(struct midi_part), NULL },
	{ 0x0400u, 0x12u, 8u, 1u, offsetof(struct sound, voices[0].flags), sizeof(struct voice), NULL },
	{ 0x0401u, 0x12u, 8u, 1u, offsetof(struct sound, voices[0].number), sizeof(struct voice), voice_code },
	{ 0x0402u, 0x12u, 8u, 1u, offsetof(struct sound, voices[0].note), sizeof(struct voice), NULL },
	{ 0x0403u, 0x12u, 8u, 1u, offsetof(struct sound, voices[0].midi_channel), sizeof(struct voice), NULL },
	{ 0x0405u, 0x12u, 8u, 1u, offsetof(struct sound, voices[0].level), sizeof(struct voice), NULL },
	{ 0x0406u, 0x12u, 8u, 1u, offsetof(struct sound, voices[0].allocation_order), sizeof(struct voice), NULL },
	{ 0x0490u, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].flags), sizeof(struct voice), NULL },
	{ 0x0491u, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].number), sizeof(struct voice), voice_code },
	{ 0x0492u, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].note), sizeof(struct voice), NULL },
	{ 0x0493u, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].midi_channel), sizeof(struct voice), NULL },
	{ 0x0495u, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].level), sizeof(struct voice), NULL },
	{ 0x0497u, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].vibrato_delay), sizeof(struct voice), NULL },
	{ 0x0498u, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].vibrato_wait), sizeof(struct voice), NULL },
	{ 0x0499u, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].vibrato_range), sizeof(struct voice), NULL },
	{ 0x049Au, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].vibrato_depth), sizeof(struct voice), NULL },
	{ 0x049Bu, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].vibrato_rise), sizeof(struct voice), NULL },
	{ 0x049Cu, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].vibrato_fall), sizeof(struct voice), NULL },
	{ 0x049Du, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].vibrato_phase), sizeof(struct voice), NULL },
	{ 0x049Eu, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].vibrato_rate), sizeof(struct voice), NULL },
	{ 0x049Fu, 0x12u, 12u, 2u, offsetof(struct sound, voices[8].vibrato_offset), sizeof(struct voice), NULL },
	{ 0x04A1u, 0x12u, 12u, 1u, offsetof(struct sound, voices[8].vibrato_block), sizeof(struct voice), NULL },
	{ 0x0709u, 0x1u, 1u, 1u, offsetof(struct sound, playlist_song_choice_1), 1, NULL },
	{ 0x070Au, 0x1u, 1u, 1u, offsetof(struct sound, playlist_song_choice_2), 1, NULL },
	{ 0x070Bu, 0x1u, 1u, 1u, offsetof(struct sound, player_end_flag), 1, NULL },
	{ 0x0740u, 0x1u, 1u, 1u, offsetof(struct sound, tick_countdown), 1, NULL },
	{ 0x0758u, 0x1u, 1u, 1u, offsetof(struct sound, midi_queue_write), 1, NULL },
	{ 0x0759u, 0x1u, 1u, 1u, offsetof(struct sound, midi_queue_count), 1, NULL },
	{ 0x0900u, 0x100u, 8u, 1u, offsetof(struct sound, sequence_players[0].flags), sizeof(struct sequence_player), NULL },
	{ 0x0902u, 0x100u, 8u, 2u, offsetof(struct sound, sequence_players[0].position), sizeof(struct sequence_player), song_address },
	{ 0x0906u, 0x100u, 8u, 2u, offsetof(struct sound, sequence_players[0].delta_time), sizeof(struct sequence_player), NULL },
	{ 0x090Au, 0x100u, 8u, 1u, offsetof(struct sound, sequence_players[0].meta_51_value), sizeof(struct sequence_player), NULL },
	{ 0x0914u, 0x100u, 8u, 1u, offsetof(struct sound, sequence_players[0].running_status), sizeof(struct sequence_player), NULL },
	{ 0x0915u, 0x100u, 8u, 1u, offsetof(struct sound, sequence_players[0].fade_volume), sizeof(struct sequence_player), NULL },
	{ 0x0918u, 0x100u, 8u, 1u, offsetof(struct sound, sequence_players[0].fade_speed), sizeof(struct sequence_player), NULL },
	{ 0x0919u, 0x100u, 8u, 1u, offsetof(struct sound, sequence_players[0].fade_wait), sizeof(struct sequence_player), NULL },
	{ 0x091Au, 0x100u, 8u, 1u, offsetof(struct sound, sequence_players[0].fade_channel_volume), sizeof(struct sequence_player), NULL },
	{ 0x091Bu, 0x100u, 8u, 1u, offsetof(struct sound, sequence_players[0].bank), sizeof(struct sequence_player), NULL },
	{ 0x0920u, 0x100u, 8u, 2u, offsetof(struct sound, sequence_players[0].playlist), sizeof(struct sequence_player), playlist_address },
};

static uint16_t member_value(const struct image_member *member, size_t element)
{
	const uint8_t *const at = (const uint8_t *)sound + member->at + element * member->step;

	if (member->address != NULL)
		return member->address(at);
	return member->width == 2u ? *(const uint16_t *)at : *at;
}

/* Writes the original's bytes of the state into the RAM, low byte first; the bytes of the RAM no member has stay */
void sound_project(void)
{
	for (size_t index = 0; index < sizeof image_members / sizeof image_members[0]; index++)
	{
		const struct image_member *const member = &image_members[index];

		for (size_t element = 0; element < member->count; element++)
		{
			const size_t place = member->place + element * member->stride;
			const uint16_t value = member_value(member, element);

			SOUND_RAM8(place) = (uint8_t)value;
			if (member->width == 2u)
				SOUND_RAM8(place + 1u) = (uint8_t)(value >> 8);
		}
	}
}

/* the member whose bytes 'at' is one of, with the element and the byte of it, or NULL */
static const struct image_member *member_at(uint16_t at, size_t *p_element, unsigned *p_byte)
{
	for (size_t index = 0; index < sizeof image_members / sizeof image_members[0]; index++)
	{
		const struct image_member *const member = &image_members[index];

		if (at < member->place)
			continue;
		const size_t element = (size_t)(at - member->place) / member->stride;
		const unsigned byte = (unsigned)((at - member->place) % member->stride);
		if (element < member->count && byte < member->width)
		{
			*p_element = element;
			*p_byte = byte;
			return member;
		}
	}
	return NULL;
}

/* Byte 'at' of the original's image of the RAM: of a member, or the RAM's own where no member is */
uint8_t sound_image_read(uint16_t at)
{
	size_t element = 0;
	unsigned byte = 0;
	const struct image_member *const member = member_at(at, &element, &byte);

	if (member == NULL)
		return SOUND_RAM8(at);
	return (uint8_t)(member_value(member, element) >> (8u * byte));
}

/* ... and writes it. A pointer's bytes are left: nothing writes one */
void sound_image_write(uint16_t at, uint8_t value)
{
	size_t element = 0;
	unsigned byte = 0;
	const struct image_member *const member = member_at(at, &element, &byte);

	if (member == NULL)
	{
		SOUND_RAM8(at) = value;
		return;
	}
	if (member->address != NULL)
		return;
	uint8_t *const data = (uint8_t *)sound + member->at + element * member->step;
	if (member->width == 2u)
	{
		const unsigned shift = 8u * byte;
		uint16_t *const word = (uint16_t *)data;
		*word = (uint16_t)((*word & ~(0xFFu << shift)) | (unsigned)value << shift);
		return;
	}
	*data = value;
}
