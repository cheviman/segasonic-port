/**
 *    Name:        sequences.c
 *    Description: the sequence players stepped at every tick (their events into the MIDI queue, the playlist commands) and the V60's sound commands (songs and sequences started on players, volume fades)
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* The sequencer's work on each timer tick: tick_countdown runs 4 to 1; when it wraps, players 1-7 that
   are playing are stepped (fade_player_volume on player 1 first), and when it reaches 2 the music player
   0 is (fade_music_volume first while music_fade_speed is set). Nothing while midi_queue_count is 0x40
   or more. */
void sequence_tick(void)
{
	struct sequence_player *player = NULL;
	uint8_t old_countdown = 0;

	old_countdown = sound->tick_countdown;
	sound->tick_countdown = old_countdown - 1u;
	if (old_countdown == 1u)
	{
		sound->tick_countdown = 4u;
		if (sound->midi_queue_count >= 0x40u)
		{
			return;
		}
		player = &sound->sequence_players[1];
		fade_player_volume(sound->midi_queue_write, player);
		step_player_if_playing(player);
		player = &sound->sequence_players[2];
		step_player_if_playing(player);
		player = &sound->sequence_players[3];
		step_player_if_playing(player);
		player = &sound->sequence_players[4];
		step_player_if_playing(player);
		player = &sound->sequence_players[5];
		step_player_if_playing(player);
		player = &sound->sequence_players[6];
		step_player_if_playing(player);
		player = &sound->sequence_players[7];
		step_player_if_playing(player);
		return;
	}
	if (2u != sound->tick_countdown)
	{
		return;
	}
	if (sound->midi_queue_count >= 0x40u)
	{
		return;
	}
	if (sound->sequence_players[0].fade_speed != 0u)
	{
		fade_music_volume();
	}
	player = &sound->sequence_players[0];
	if (sound->sequence_players[0].flags >> 7 != 0u)
	{
		step_player(player);
		return;
	}
}

/* Playlist bytes F0-FF by their low nibble (playlist_command_table): F0, F3-FD jump to the address that
   follows, taking the song there; F1, F2 take song 0x90 + (playlist_song_choice_1/_2 & 7); FE clears the
   player, FF all eight (spare_players for queue page 0xE2, never passed). Hands back playlist and
   playlist_byte (the song, 0 stops). */
void playlist_command(struct sequence_player *player, const uint8_t **p_playlist, uint8_t *p_playlist_byte)
{
	const uint8_t *playlist = *p_playlist;
	uint8_t playlist_byte = (uint8_t)*p_playlist_byte;
	uint8_t next_song = 0;
	const uint8_t *saved_playlist = NULL;

	saved_playlist = playlist;
	playlist_byte &= 0xFu;
	switch (playlist_byte)
	{
	default:
		playlist = playlist_target(saved_playlist);
		next_song = *playlist++;
		break;
	case 0x1u:
		playlist = saved_playlist;
		next_song = (sound->playlist_song_choice_1 & 7u) | 0x90u;
		break;
	case 0x2u:
		playlist = saved_playlist;
		next_song = (sound->playlist_song_choice_2 & 7u) | 0x90u;
		break;
	case 0xEu:
		next_song = 0u;
		*player = (struct sequence_player){0};
		playlist = saved_playlist;
		break;
	case 0xFu:
		next_song = 0u;
		for (size_t n = 0; n < sizeof sound->sequence_players / sizeof sound->sequence_players[0]; n++)
			sound->sequence_players[n] = (struct sequence_player){0};
		playlist = saved_playlist;
		break;
	}
	*p_playlist = playlist;
	*p_playlist_byte = next_song;
}

/* Runs step_player for the player at player_address when its flags bit 7 (playing) is set. */
void step_player_if_playing(struct sequence_player *player_address)
{
	if (player_address->flags >> 7 == 0u)
	{
		return;
	}
	step_player(player_address);
}

/* Counts delta_time down; at 0 copies the player's events (its song, song_open) into the MIDI queue at
   midi_queue_write until one has a delta time after it: note offs get velocity 0x7F, controller 0x10
   goes through fade_volume, sysex is skipped but counted. FF 2F or a status F1-F6/F8-FE ends it:
   playlist (flags bit 5) or stop. */
void step_player(struct sequence_player *player)
{
	uint8_t event_byte = 0, meta_bytes_left = 0, new_delta_high = 0, queued_byte = 0, sysex_bytes_left = 0, volume_value = 0, write_index = 0, low_bit = 0;
	const uint8_t *playlist_at = NULL, *position = NULL;
	uint8_t controller_number = 0;
	uint16_t delta_time = 0;

	delta_time = player->delta_time - 1u;
	player->delta_time = delta_time;
	if (delta_time != 0u)
	{
		return;
	}
	write_index = sound->midi_queue_write;
	for (;;)
	{
		position = song_open(player);
		for (;;)
		{
			player->flags &= 0xBFu;
			event_byte = *position;
			if (event_byte >> 7 == 0u)
			{
				event_byte = player->running_status;
				position--;
			}
			else
			{
				player->running_status = event_byte;
			}
			if (event_byte == 0xFFu)
			{
				position = next_sequence_byte(position, player);
				event_byte = *position;
				if (event_byte == 0x2Fu)
					break;
				if (event_byte == 0x51u)
				{
					position = next_sequence_byte(position, player);
					position = next_sequence_byte(position, player);
					event_byte = *position;
					if (event_byte >> 7)
					{
						event_byte = (0u - event_byte) | 0x80u;
					}
					player->meta_51_value = event_byte;
					position = next_sequence_byte(position, player);
				}
				else
				{
					position = next_sequence_byte(position, player);
					meta_bytes_left = *position;
					do
					{
						position = next_sequence_byte(position, player);
						meta_bytes_left--;
					} while (meta_bytes_left != 0u);
					position = next_sequence_byte(position, player);
				}
			}
			else
			{
				queued_byte = event_byte;
				event_byte &= ~0xFu;
				if (event_byte == 0xF0u)
				{
					event_byte = queued_byte;
					position = next_sequence_byte(position, player);
					if (event_byte == 0xF7u)
					{
						sysex_bytes_left = *position;
						do
						{
							position = next_sequence_byte(position, player);
							sysex_bytes_left--;
						} while (sysex_bytes_left != 0u);
					}
					else
					{
						if (event_byte != 0xF0u)
						{
							break;
						}
						do
						{
							event_byte = *position;
							position = next_sequence_byte(position, player);
						} while (event_byte != 0xF7u);
					}
					sound->midi_queue_count++;
				}
				else
				{
					if (event_byte == 0x80u)
					{
						sound->midi_queue[write_index] = queued_byte;
						write_index++;
						position = next_sequence_byte(position, player);
						event_byte = *position;
						if (event_byte >> 7 != 0u)
						{
							event_byte = chain_next_event(player, event_byte);
						}
						sound->midi_queue[write_index] = event_byte;
						write_index++;
						position = next_sequence_byte(position, player);
						sound->midi_queue[write_index] = 0x7Fu;
						write_index++;
						sound->midi_queue_count++;
					}
					else
					{
						if (event_byte == 0xB0u)
						{
							sound->midi_queue[write_index] = queued_byte;
							write_index++;
							position = next_sequence_byte(position, player);
							event_byte = *position;
							sound->midi_queue[write_index] = event_byte;
							write_index++;
							position = next_sequence_byte(position, player);
							controller_number = event_byte;
							event_byte = *position;
							if (controller_number == 0x10u)
							{
								volume_value = event_byte;
								if (player->fade_speed == 0u)
								{
									event_byte = volume_value;
									player->fade_volume = volume_value & 0x7Fu;
								}
								else
								{
									event_byte = player->fade_volume;
								}
							}
							if (event_byte >> 7 != 0u)
							{
								event_byte = chain_next_event(player, event_byte);
							}
							sound->midi_queue[write_index] = event_byte;
							write_index++;
							position = next_sequence_byte(position, player);
							sound->midi_queue_count++;
						}
						else
						{
							if (event_byte != 0xC0u)
							{
								if (event_byte != 0xD0u)
								{
									sound->midi_queue[write_index] = queued_byte;
									write_index++;
									position = next_sequence_byte(position, player);
									queued_byte = *position;
								}
							}
							sound->midi_queue[write_index] = queued_byte;
							write_index++;
							position = next_sequence_byte(position, player);
							event_byte = *position;
							if (event_byte >> 7 != 0u)
							{
								event_byte = chain_next_event(player, event_byte);
							}
							sound->midi_queue[write_index] = event_byte;
							write_index++;
							position = next_sequence_byte(position, player);
							sound->midi_queue_count++;
						}
					}
				}
			}
			if (((player->flags >> 6) & 1u) != 0u)
				continue;
			event_byte = *position;
			position = next_sequence_byte(position, player);
			if (event_byte == 0u)
				continue;
			if (event_byte >> 7)
			{
				event_byte &= 0x7Fu;
				low_bit = event_byte & 1u;
				new_delta_high = event_byte >> 1;
				event_byte = *position;
				if (low_bit)
				{
					event_byte |= 0x80u;
				}
				position = next_sequence_byte(position, player);
				player->delta_time = (player->delta_time & 0xFFu) | (new_delta_high << 8);
			}
			player->delta_time = event_byte | (player->delta_time & 0xFF00u);
			set_song_position(player, position);
			sound->midi_queue_write = write_index;
			song_close();
			return;
		}
		if ((player->flags >> 5) & 1u)
		{
			playlist_at = playlist_position(player);
			event_byte = *playlist_at;
			playlist_at = next_sequence_byte(playlist_at, player);
			if (event_byte >= 0xF0u)
			{
				playlist_command(player, &playlist_at, &event_byte);
			}
			if (event_byte != 0u)
			{
				set_playlist_position(player, playlist_at);
				start_song(player, event_byte);
				continue;
			}
		}
		if (((player->flags >> 4) & 1u) != 0u)
		{
			clear_player_end_flag();
		}
		player->flags = 0u;
		sound->midi_queue_write = write_index;
		song_close();
		return;
	}
}

/* Hands back data_byte without bit 7, which marks it as chained: the player's flags bit 6 is set so
   step_player reads the next event at once, with no delta time between them. */
uint8_t chain_next_event(struct sequence_player *player, uint8_t data_byte)
{
	data_byte &= 0x7Fu;
	player->flags |= 0x40u;
	return data_byte;
}

/* Clears player_end_flag; step_player calls it when a player with flags bit 4 stops. Nothing in the
   sound program sets that bit or reads player_end_flag. */
void clear_player_end_flag(void)
{
	sound->player_end_flag = 0u;
}

/* Takes the V60's sound command: once sound_command_group is set, clears it and finds sound_command in
   its list (sound_groups). Header flags bit 7 clear: music on player 0 (inline sequence, song header or
   playlist); set: player 2, or with bit 6 players 3-7 by the first event's MIDI channel, if its priority
   is not below the playing sound's. */
void poll_sound_command(void)
{
	uint8_t byte = 0, command_number = 0;
	const struct sound_header *header = NULL;
	struct sequence_player *player = NULL, *named_player = NULL;
	const struct sound_list *address = NULL;

	byte = sound_request_group();
	if (byte == 0u)
	{
		return;
	}
	sound_request_taken();
	command_number = sound_request_number();
	byte &= 0x7Fu;
	address = sound_groups[byte];
	if (address->last_number < command_number)
	{
		return;
	}
	byte = command_number;
	named_player = &sound->sequence_players[0];
	header = sound_list_header(address, byte);
	player = named_player;
	byte = header->flags;
	if (byte >> 7 != 0u)
	{
		if (((byte >> 6) & 1u) != 0u)
		{
			player++;
			player++;
			player++;
			select_channel_player(player, header, &player);
			byte = header->flags & 0xFu;
			if (byte < (player->flags & 0xFu))
			{
				return;
			}
			player = clear_player(player);
			player->flags = byte;
			set_song_start(player, &header->first_song);
			player->delta_time = (player->delta_time & 0xFF00u) | 1u;    /* the high byte stays */
			player->flags |= 0x80u;
			return;
		}
		player++;
		player++;
		byte = header->flags & 0xFu;
		if (byte < (player->flags & 0xFu))
		{
			return;
		}
		player = clear_player(player);
		player->flags = byte;
		set_song_start(player, &header->first_song);
		player->delta_time = (player->delta_time & 0xFF00u) | 1u;    /* the high byte stays */
		player->flags |= 0x80u;
		return;
	}
	if (((byte >> 6) & 1u) != 0u)
	{
		set_song_start(player, &header->first_song);
		player->delta_time = (player->delta_time & 0xFF00u) | 1u;    /* the high byte stays */
		player->flags |= 0x80u;
		return;
	}
	if (((byte >> 5) & 1u) != 0u)
	{
		start_sequence((const struct song_record *)header, player);
		return;
	}
	player = clear_player(player);
	byte = header->first_song;
	player->flags |= 0x20u;
	set_playlist_position(player, &header->first_song + 1);    /* the playlist follows its first song */
	named_player = player;
	start_song(named_player, byte);
}

/* Starts song song_number of the songs table on the player at player (start_sequence). */
void start_song(struct sequence_player *player, uint8_t song_number)
{
	const struct song_record *address = NULL;

	address = songs[song_number];
	start_sequence(address, player);
}

/* Starts the sequence of the song header at header on the player at player: its bank into bank, its
   address into position, delta_time 1 (the first event at the next step) and flags bit 7 (playing). */
void start_sequence(const struct song_record *header, struct sequence_player *player)
{
	player->bank = header->bank;
	set_song_record(player, header);
	player->delta_time = (player->delta_time & 0xFF00u) | 1u;    /* the high byte stays */
	player->flags |= 0x80u;
}

/* Picks the player for a sound by the MIDI channel of its first event (the low nibble of the header's
   second byte): as many players on from the one given as that channel - 0xA, so channels 0xA-0xE take
   players 3-7 from player 3. */
void select_channel_player(struct sequence_player *player, const struct sound_header *header, struct sequence_player **p_player)
{
	player += (int8_t)((((const struct effect_header *)header)->first_status & 0xFu) - 0xAu);
	*p_player = player;
}

/* Zeroes the first 0x31 bytes of the sequence player at player, which stops it, and hands back its
   address. */
struct sequence_player *clear_player(struct sequence_player *player)
{
	*player = (struct sequence_player){0};
	return player;
}

/* The music player's fade: each time music_fade_wait runs down (reloaded from music_fade_speed) its
   fade_volume drops by one and goes out as controller 0x10 on channel 0xE (BE 10 v); at 0 it stops the
   player, clears music_fade_speed and sends BE 50 7E and BE 79 00. Nothing in the sound program sets
   music_fade_speed. */
void fade_music_volume(void)
{
	uint8_t write_index = 0;
	struct sequence_player *player = NULL;

	player = &sound->sequence_players[0];
	if (sound->sequence_players[0].fade_wait != 0u)
	{
		sound->sequence_players[0].fade_wait--;
		return;
	}
	write_index = sound->midi_queue_write;
	player->fade_volume--;
	if (player->fade_volume == 0u)
	{
		player->flags &= 0x7Fu;
		player->fade_speed = 0u;
		sound->midi_queue[write_index] = 0xBEu;
		write_index++;
		sound->midi_queue[write_index] = 0x50u;
		write_index++;
		sound->midi_queue[write_index] = 0x7Eu;
		write_index++;
		sound->midi_queue_count++;
		sound->midi_queue[write_index] = 0xBEu;
		write_index++;
		sound->midi_queue[write_index] = 0x79u;
		write_index++;
		sound->midi_queue[write_index] = 0u;
		sound->midi_queue_count++;
		sound->midi_queue_write = write_index + 1u;
		return;
	}
	sound->midi_queue[write_index] = 0xBEu;
	write_index++;
	sound->midi_queue[write_index] = 0x10u;
	write_index++;
	sound->midi_queue[write_index] = player->fade_volume;
	sound->midi_queue_write = write_index + 1u;
	sound->midi_queue_count++;
	player->fade_wait = player->fade_speed;
}

/* The fade of the sequence player at player: each time fade_wait runs down (reloaded from fade_speed)
   fade_channel_volume drops by one and goes out as controller 7 on channel 0xA (BA 07 v); at 0 it stops
   the player and sends BA 7B 00 (all notes off). Only while fade_speed is set, which nothing in the
   sound program does. */
void fade_player_volume(uint8_t queue_next, struct sequence_player *player)
{
	uint8_t write_index = 0;

	write_index = queue_next;
	if (player->fade_speed == 0u)
	{
		return;
	}
	if (player->fade_wait != 0u)
	{
		player->fade_wait--;
		return;
	}
	player->fade_channel_volume--;
	if (player->fade_channel_volume == 0u)
	{
		player->flags = 0u;
		player->fade_speed = 0u;
		sound->midi_queue[write_index] = 0xBAu;
		write_index++;
		sound->midi_queue[write_index] = 0x7Bu;
		write_index++;
		sound->midi_queue[write_index] = 0u;
		sound->midi_queue_count++;
		sound->midi_queue_write = write_index + 1u;
		return;
	}
	sound->midi_queue[write_index] = 0xBAu;
	write_index++;
	sound->midi_queue[write_index] = 7u;
	write_index++;
	sound->midi_queue[write_index] = player->fade_channel_volume;
	sound->midi_queue_write = write_index + 1u;
	sound->midi_queue_count++;
	player->fade_wait = player->fade_speed;
}
