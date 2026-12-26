/**
 *    Name:        sequences.c
 *    Description: the sequence players stepped at every tick (their events into the MIDI queue, the playlist commands) and the V60's sound commands (songs and sequences started on players, volume fades)
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): its sound program in C.
 */
#include "sound.h"

/* a player's flags, its sound's priority in the low four bits */
#define PLAYER_ON         0x80u
#define PLAYER_CHAINED    0x40u    /* the next event follows at once */
#define PLAYER_PLAYLIST   0x20u    /* its song's end goes on with the playlist */
#define PLAYER_REPORTS    0x10u    /* its end clears player_end_flag: nothing sets it */
#define PLAYER_PRIORITY   0x0Fu

/* a sound's flags, over its priority */
#define SOUND_IS_EFFECT   0x80u
#define EFFECT_BY_CHANNEL 0x40u    /* an effect's player is its first event's channel's, and not player 2 */
#define SOUND_HAS_EVENTS  0x60u    /* music of one sequence (0x20 or 0x40), and not a playlist */

#define EFFECT_PLAYER         2u
#define CHANNEL_PLAYERS       3u    /* the players of the channels from here on: */
#define FIRST_EFFECT_CHANNEL  0xAu

#define QUEUE_FULL        0x40u    /* messages waiting: the players wait too */

/* what a song or a playlist has besides notes and songs */
#define META_EVENT        0xFFu
#define META_END          0x2Fu
#define META_51           0x51u
#define CONTROL_VOLUME    0x10u

/* A byte at the MIDI queue's end. */
static void queue_midi_byte(uint8_t byte)
{
	sound->midi_queue[sound->midi_queue_write] = byte;
	sound->midi_queue_write++;
}

/* A whole control change into the queue. */
static void queue_control_change(uint8_t status, uint8_t controller, uint8_t value)
{
	queue_midi_byte(status);
	queue_midi_byte(controller);
	queue_midi_byte(value);
	sound->midi_queue_count++;
}

/* The sequencer's work on each timer tick: tick_countdown runs 4 to 1; when it wraps, players 1-7 that
   are playing are stepped (fade_player_volume on player 1 first), and when it reaches 2 the music player
   0 is (fade_music_volume first while music_fade_speed is set). Nothing while midi_queue_count is 0x40
   or more. */
void sequence_tick(void)
{
	struct sequence_player *const players = sound->sequence_players;
	uint32_t i = 0;

	sound->tick_countdown--;
	if (sound->tick_countdown == 0u)
	{
		sound->tick_countdown = 4u;
		if (sound->midi_queue_count >= QUEUE_FULL)
			return;
		fade_player_volume(&players[1]);
		for (i = 1; i < SEQUENCE_PLAYERS; i++)
			step_player_if_playing(&players[i]);
	}
	else if (sound->tick_countdown == 2u && sound->midi_queue_count < QUEUE_FULL)
	{
		if (players[0].fade_speed != 0u)
			fade_music_volume();
		step_player_if_playing(&players[0]);
	}
}

/* What a playlist has in place of a song, 0xF0 to 0xFF by its low four bits: a jump to another place of a playlist, the
   song there taken; 1 and 2, song 0x90 + (playlist_song_choice_1 or _2 & 7); 0xE clears the player, 0xF all eight.
   Hands back the song, 0 to stop, and moves *playlist on past it. */
uint8_t playlist_command(struct sequence_player *player, const struct playlist_step *command, const struct playlist_step **playlist)
{
	uint32_t i = 0;

	switch (command->song & 0xFu)
	{
	case 0x1:
		return (sound->playlist_song_choice_1 & 7u) | 0x90u;
	case 0x2:
		return (sound->playlist_song_choice_2 & 7u) | 0x90u;
	case 0xE:
		clear_player(player);
		return 0u;
	case 0xF:
		for (i = 0; i < SEQUENCE_PLAYERS; i++)
			clear_player(&sound->sequence_players[i]);
		return 0u;
	default:
		*playlist = command->jump + 1;
		return command->jump->song;
	}
}

/* Runs step_player for a player that is playing. */
void step_player_if_playing(struct sequence_player *player)
{
	if ((player->flags & PLAYER_ON) != 0u)
		step_player(player);
}

/* A byte of data into the queue, the message's last. Its bit 7 is not the data's: chain_next_event. */
static void queue_last_byte(struct sequence_player *player, uint8_t data_byte)
{
	if ((data_byte & 0x80u) != 0u)
		data_byte = chain_next_event(player, data_byte);
	queue_midi_byte(data_byte);
	sound->midi_queue_count++;
}

/* A meta event, from its type on: only 0x51 leaves something, meta_51_value (its last byte as a sign and a magnitude).
   Hands back the byte after it. */
static const uint8_t *skip_meta_event(struct sequence_player *player, const uint8_t *event)
{
	const uint8_t length = event[1];

	if (event[0] == META_51)
	{
		player->meta_51_value = (event[2] & 0x80u) != 0u ? (uint8_t)-event[2] | 0x80u : event[2];
		return event + 3;
	}
	return event + 2 + (length != 0u ? length : 256u);
}

/* A system exclusive message, from the byte after its status on. The original's bug: it is counted as queued, with
   nothing in the queue. Hands back the byte after it. */
static const uint8_t *skip_exclusive(uint8_t status, const uint8_t *event)
{
	sound->midi_queue_count++;
	if (status == 0xF7u)
		return event + (event[0] != 0u ? event[0] : 256u);
	while (*event++ != 0xF7u)
	{
	}
	return event;
}

/* A MIDI message into the queue, from its first data byte on: a note off gets the velocity 0x7F, and the music's volume
   (controller 0x10) goes through fade_volume. Hands back the byte after it. */
static const uint8_t *queue_message(struct sequence_player *player, uint8_t status, const uint8_t *event)
{
	uint8_t value = 0;

	queue_midi_byte(status);
	switch (status & 0xF0u)
	{
	case 0x80:
		queue_last_byte(player, event[0]);
		queue_midi_byte(0x7Fu);
		return event + 1;
	case 0xC0:
	case 0xD0:
		queue_last_byte(player, event[0]);
		return event + 1;
	case 0xB0:
		value = event[1];
		if (event[0] == CONTROL_VOLUME)
		{
			if (player->fade_speed == 0u)
				player->fade_volume = value & 0x7Fu;
			else
				value = player->fade_volume;
		}
		queue_midi_byte(event[0]);
		queue_last_byte(player, value);
		return event + 2;
	default:
		queue_midi_byte(event[0]);
		queue_last_byte(player, event[1]);
		return event + 2;
	}
}

/* The player's events up to one with a delta time after it, into the MIDI queue. False when the song ended: FF 2F, or a
   status it does not know (F1-F6, F8-FE). */
static bool play_events(struct sequence_player *player)
{
	const uint8_t *event = player->position;
	uint8_t status = 0;

	for (;;)
	{
		player->flags &= (uint8_t)~PLAYER_CHAINED;
		if ((*event & 0x80u) != 0u)
			player->running_status = *event++;
		status = player->running_status;
		if (status == META_EVENT)
		{
			if (*event == META_END)
				return false;
			event = skip_meta_event(player, event);
		}
		else if (status == 0xF0u || status == 0xF7u)
			event = skip_exclusive(status, event);
		else if (status > 0xF0u)
			return false;
		else
			event = queue_message(player, status, event);
		if ((player->flags & PLAYER_CHAINED) != 0u)
			continue;
		player->delta_time = *event++;
		if (player->delta_time != 0u)
			break;
	}
	if ((player->delta_time & 0x80u) != 0u)
		player->delta_time = (player->delta_time & 0x7Fu) << 7 | *event++;
	player->position = event;
	return true;
}

/* The next song of the player's playlist started, by its commands too (playlist_command); false when it has none, or
   stops. */
static bool start_next_song(struct sequence_player *player)
{
	const struct playlist_step *step = player->playlist, *playlist = NULL;
	uint8_t song = 0;

	if ((player->flags & PLAYER_PLAYLIST) == 0u)
		return false;
	song = step->song;
	playlist = step + 1;
	if (song >= 0xF0u)
		song = playlist_command(player, step, &playlist);
	if (song == 0u)
		return false;
	player->playlist = playlist;
	start_song(player, song);
	return true;
}

/* Counts delta_time down; at 0 the player's events go into the MIDI queue up to the next that has to wait
   (play_events), and at the song's end the playlist's next song's, or the player stops. */
void step_player(struct sequence_player *player)
{
	player->delta_time--;
	if (player->delta_time != 0u)
		return;
	while (!play_events(player))
	{
		if (!start_next_song(player))
		{
			if ((player->flags & PLAYER_REPORTS) != 0u)
				clear_player_end_flag();
			player->flags = 0u;
			return;
		}
	}
}

/* Hands back data_byte without bit 7, which marks it as chained: the player's flag is set so
   step_player reads the next event at once, with no delta time between them. */
uint8_t chain_next_event(struct sequence_player *player, uint8_t data_byte)
{
	player->flags |= PLAYER_CHAINED;
	return data_byte & 0x7Fu;
}

/* Clears player_end_flag; step_player calls it when a player with PLAYER_REPORTS stops. Nothing in the
   sound program sets that bit or reads player_end_flag. */
void clear_player_end_flag(void)
{
	sound->player_end_flag = 0u;
}

/* Takes the game's sound command: once a group is asked for, finds the number in its list (sound_groups) and starts it.
   An effect goes on player 2, or on that of its channel (3-7), if its priority is not below the playing sound's; music
   on player 0: a sequence, or a playlist. */
void poll_sound_command(void)
{
	const uint8_t group = sound_request_group() & 0x7Fu;
	const bool is_asked = sound_request_group() != 0u;
	const struct sound_header *header = NULL;
	struct sequence_player *player = NULL;
	uint8_t number = 0;

	if (!is_asked)
		return;
	sound_request_taken();
	number = sound_request_number();
	if (group >= SOUND_GROUPS || number > sound_groups[group].last_number)
		return;
	header = &sound_groups[group].sounds[number];
	if ((header->flags & SOUND_IS_EFFECT) != 0u)
	{
		player = &sound->sequence_players[EFFECT_PLAYER];
		if ((header->flags & EFFECT_BY_CHANNEL) != 0u)
			player = select_channel_player(header);
		if ((header->flags & PLAYER_PRIORITY) < (player->flags & PLAYER_PRIORITY))
			return;
		clear_player(player);
		player->flags = header->flags & PLAYER_PRIORITY;
		start_sequence(header->events, player);
		return;
	}
	player = &sound->sequence_players[0];
	if ((header->flags & SOUND_HAS_EVENTS) != 0u)
	{
		start_sequence(header->events, player);
		return;
	}
	clear_player(player);
	player->flags = PLAYER_PLAYLIST;
	player->playlist = header->playlist + 1;
	start_song(player, header->playlist->song);
}

/* Starts song song_number on player. */
void start_song(struct sequence_player *player, uint8_t song_number)
{
	start_sequence(songs[song_number], player);
}

/* Starts a sequence of events on player: delta_time 1 (the first event at the next step) and the player on. The
   original's bug: delta_time's high byte stays, so on a player that was waiting long it starts late. */
void start_sequence(const uint8_t *events, struct sequence_player *player)
{
	player->position = events;
	player->delta_time = (player->delta_time & 0xFF00u) + 1u;
	player->flags |= PLAYER_ON;
}

/* The player of an effect's first event's channel: 0xA to 0xE have players 3 to 7. */
struct sequence_player *select_channel_player(const struct sound_header *header)
{
	return &sound->sequence_players[CHANNEL_PLAYERS + (header->events[0] & 0xFu) - FIRST_EFFECT_CHANNEL];
}

/* Zeroes a player, which stops it. */
void clear_player(struct sequence_player *player)
{
	*player = (struct sequence_player){0};
}

/* The music player's fade: each time its fade_wait runs down (reloaded from fade_speed) its
   fade_volume drops by one and goes out as controller 0x10 on channel 0xE (BE 10 v); at 0 it stops the
   player and sends BE 50 7E and BE 79 00. Nothing in the sound program sets the music's fade_speed. */
void fade_music_volume(void)
{
	struct sequence_player *const player = &sound->sequence_players[0];

	if (player->fade_wait != 0u)
	{
		player->fade_wait--;
		return;
	}
	player->fade_volume--;
	if (player->fade_volume == 0u)
	{
		player->flags &= (uint8_t)~PLAYER_ON;
		player->fade_speed = 0u;
		queue_control_change(0xBEu, 0x50u, 0x7Eu);
		queue_control_change(0xBEu, 0x79u, 0u);
		return;
	}
	queue_control_change(0xBEu, CONTROL_VOLUME, player->fade_volume);
	player->fade_wait = player->fade_speed;
}

/* A player's fade: each time fade_wait runs down (reloaded from fade_speed)
   fade_channel_volume drops by one and goes out as controller 7 on channel 0xA (BA 07 v); at 0 it stops
   the player and sends BA 7B 00 (all notes off). Only while fade_speed is set, which nothing in the
   sound program does. */
void fade_player_volume(struct sequence_player *player)
{
	if (player->fade_speed == 0u)
		return;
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
		queue_control_change(0xBAu, 0x7Bu, 0u);
		return;
	}
	queue_control_change(0xBAu, 7u, player->fade_channel_volume);
	player->fade_wait = player->fade_speed;
}
