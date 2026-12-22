/**
 *    Name:        sound_layer_chips.c
 *    Description: the sound layer (sound/layer.h) on the board's chips: each event as the register writes, wave
 *                 copies and cycles of the original
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    For the comparison with the reference: with this layer the sound chips see what the Z80's program writes them, in
 *    its order and at its time (the z80_block() of the code each body comes from). The bodies are the functions of
 *    src/sound that the profile leaves out (game_profile.SOUND_LAYER_FUNCTIONS) and the runs of the others that
 *    tools/sound_rewrites.py turns into events. It reads and writes the program's state where the original does: a
 *    sample voice's place in its sample and in the wave RAM, the sample bank on the ports and the streaming's turn are
 *    the layer's, kept in the bytes of the shared RAM the original keeps them in, which are none of the program's state
 *    (voice_stream, layer_state, fm_channel). It also
 *    sets the board's interrupts up and acknowledges the tick's.
 */
#include "sound.h"
#include "sound/board_ports.h"
#include "sound/events_log.h"

/* The layer's bytes of a sample voice, where the original keeps them: all bytes, the 16-bit ones low byte first */
struct voice_stream
{
	uint8_t sample_bank_high;
	uint8_t sample_bank_low;
	uint8_t wave_page;              /* high byte of the next 256 bytes of wave RAM to fill */
	uint8_t source_page;            /* high byte of the next 256 sample bytes in the bank window */
	uint8_t header_bank_step;       /* header bytes 3-5, kept, never read */
	uint8_t header_address_low;
	uint8_t header_address_high;
	uint8_t pitch_step[2];
	uint8_t stream_position[2];     /* adds the pitch step every turn */
};

/* ... and its own of the program's variables: whose turn the streaming is, and the sample bank on the ports */
struct layer_state
{
	uint8_t refill_voice[2];        /* the original's address of the voice */
	uint8_t refill_voices_left;
	uint8_t pad_03[0x2];
	uint8_t rom_bank_low;
	uint8_t rom_bank_high;
};

_Static_assert(sizeof(struct voice_stream) == VOICE_IMAGE_BYTES - 7u, "the layer's bytes of a voice");
_Static_assert(sizeof(struct layer_state) == 7u, "the layer's bytes of the state");

/* where they are in the RAM: a voice's after its first 7 bytes, the state's at E027, the YM3438 channel being written
   at E01F */
static struct voice_stream *stream_of(const struct voice *voice)
{
	return (struct voice_stream *)&SOUND_RAM8(0xE407u + (size_t)(voice - sound->voices) * VOICE_IMAGE_BYTES);
}

static struct layer_state *layer(void)
{
	return (struct layer_state *)&SOUND_RAM8(0xE027u);
}

#define fm_channel SOUND_RAM8(0xE01Fu)

static uint16_t get16(const uint8_t *bytes)
{
	return (uint16_t)(bytes[0] | bytes[1] << 8);
}

static void put16(uint8_t *bytes, uint16_t value)
{
	bytes[0] = (uint8_t)value;
	bytes[1] = (uint8_t)(value >> 8);
}

static struct voice *refill_voice(void)
{
	const uint16_t offset = (uint16_t)(get16(layer()->refill_voice) - 0xE400u);

	return &sound->voices[(offset / VOICE_IMAGE_BYTES) & 7u];
}

static void set_refill_voice(const struct voice *voice)
{
	put16(layer()->refill_voice, (uint16_t)(0xE400u + (size_t)(voice - sound->voices) * VOICE_IMAGE_BYTES));
}

void song_close(void)
{
	port_out(ROM_BANK_HIGH, layer()->rom_bank_high);
	port_out(ROM_BANK_LOW, layer()->rom_bank_low);
}

/* ---- the sampled voices: the RF5C68 ---- */

static void write_pcm_register(uint8_t pcm_register, uint8_t register_value)
{
	z80_block(45);
	z80_write8((uint16_t)(0xC000u | pcm_register), register_value);
}

/* register 7 with the chip on and the channel's registers in the window */
static void select_channel(uint8_t voice)
{
	write_pcm_register(7u, (uint8_t)(sound->voices[voice].number | 0xC0u));
}

/* 256 bytes from sample_address to wave_address (a page of sample data into the wave RAM's window), both handed back
   moved on by 256 */
static void copy_sample_page(uint16_t *p_wave_address, uint16_t *p_sample_address)
{
	uint16_t wave_address = *p_wave_address;
	uint16_t sample_address = *p_sample_address;

	for (uint32_t repeat = 0; repeat < 255u; repeat++)
	{
		z80_block(16);
		z80_write8(wave_address, z80_read8(sample_address));
		sample_address++;
		wave_address++;
	}
	z80_block(26);
	z80_write8(wave_address, z80_read8(sample_address));
	sample_address++;
	wave_address++;
	*p_wave_address = wave_address;
	*p_sample_address = sample_address;
}

/* every voice's next page of wave RAM and stream position as at a start */
static void rewind_stream(struct voice *voice)
{
	stream_of(voice)->wave_page = 0xD0u;
	put16(stream_of(voice)->stream_position, 0x7FFu);
}

/* The chip's 16 wave banks cleared through the window (register 7 picks the bank, sound off): even banks to 0x80, odd
   ones to 0xFF but 0x2BC-0xABC to 0x80, the silent stretch a stopped voice loops on; each fill also writes the byte
   past the window. Then the register pairs of pcm_register_init */
void sound_layer_open(void)
{
	SOUND_EVENT_NONE();
	uint8_t bank = 0;

	z80_block(14);
	for (uint8_t bank_pairs_left = 8u;;)
	{
		z80_block(35);
		write_pcm_register(7u, bank);
		z80_block(84);
		z80_write8(PCM_WAVE_WINDOW, 0x80u);
		move_block(PCM_WAVE_WINDOW, PCM_WAVE_WINDOW + 1u, 0x1000u, 1u);
		bank++;
		write_pcm_register(7u, bank);
		z80_block(134);
		z80_write8(PCM_WAVE_WINDOW, 0xFFu);
		move_block(PCM_WAVE_WINDOW, PCM_WAVE_WINDOW + 1u, 0x1000u, 1u);
		z80_write8(PCM_SILENT_LOOP, 0x80u);
		move_block(PCM_SILENT_LOOP, PCM_SILENT_LOOP + 1u, 0x800u, 1u);
		bank++;
		if (--bank_pairs_left == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(17);
	const struct register_value_pair *init_entry = pcm_register_init;
	for (uint8_t pairs_left = 0x29u;;)
	{
		z80_block(43);
		const uint8_t init_register = init_entry->register_number;
		const uint8_t value = init_entry->value;
		init_entry++;
		write_pcm_register(init_register, value);
		z80_block(8);
		if (--pairs_left == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(10);
}

void sampled_reset(void)
{
	SOUND_EVENT_NONE();
	layer()->refill_voices_left = 8u;
	set_refill_voice(&sound->voices[0]);
	z80_block(17);
	struct voice *voice = &sound->voices[0];
	for (uint8_t voices_left = 8u;;)
	{
		z80_block(98);
		rewind_stream(voice);
		voice++;
		if (--voices_left == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(10);
}

void sampled_voice(uint8_t voice)
{
	SOUND_EVENT(voice);
	select_channel(voice);
}

void sampled_prepare(uint8_t voice)
{
	SOUND_EVENT(voice);
	const uint8_t channel = sound->voices[voice].number;

	select_channel(voice);
	z80_block(35);
	/* the channel's 8 KB of wave RAM in the window, its loop's and its start's page */
	write_pcm_register(7u, (uint8_t)(((channel & 7u) * 2u) | 0x80u));
	z80_block(47);
	const uint8_t page = (uint8_t)((channel & 7u) << 5);
	write_pcm_register(5u, page);
	z80_block(24);
	write_pcm_register(6u, page);
}

/* Register 8 with only the voices in 'sounding' on, the sample's ROM bank from pcm_sample_headers (kept in the voice,
   set on the bank ports), its first 256 bytes copied to the voice's wave page; the wave page and the source page move
   on (past the bank window, into the next bank). Header bytes 3-5 are kept, never read */
void sampled_load(uint8_t voice_number, uint8_t sample, uint8_t sounding)
{
	SOUND_EVENT(voice_number, sample, sounding);
	struct voice *const voice = &sound->voices[voice_number];

	z80_block(52);
	write_pcm_register(8u, (uint8_t)~sounding);
	z80_block(40);
	z80_block(88);
	const struct pcm_sample_header *const header = pcm_sample_headers[sample];
	z80_block(293);
	struct voice_stream *const stream = stream_of(voice);
	uint8_t bank_high = header->bank_high;
	stream->sample_bank_high = bank_high;
	bank_high &= 7u;
	layer()->rom_bank_high = bank_high;
	port_out(ROM_BANK_HIGH, bank_high);
	const uint8_t bank_low = header->bank_low;
	stream->sample_bank_low = bank_low;
	layer()->rom_bank_low = bank_low;
	port_out(ROM_BANK_LOW, bank_low);
	const uint8_t wave_page = stream->wave_page;
	const uint8_t start_page = header->start_page;
	stream->header_bank_step = header->bank_step;
	stream->header_address_low = header->address_low;
	stream->header_address_high = header->address_high;
	uint16_t sample_address = (uint16_t)(start_page << 8);
	uint16_t wave_address = (uint16_t)(wave_page << 8);
	copy_sample_page(&wave_address, &sample_address);
	z80_block(40);
	stream->wave_page = (uint8_t)(wave_address >> 8);
	if (0xC0u == sample_address >> 8)
	{
		z80_block(30);
		sample_address = ROM_BANK_WINDOW;
		stream->sample_bank_low++;
	}
	z80_block(39);
	stream->source_page = (uint8_t)(sample_address >> 8);
}

/* registers 3 and 2, the channel already selected */
static void write_pitch(uint16_t pitch)
{
	write_pcm_register(3u, (uint8_t)(pitch >> 8));
	z80_block(28);
	write_pcm_register(2u, (uint8_t)pitch);
}

void sampled_pitch(uint8_t voice, uint16_t pitch)
{
	SOUND_EVENT(voice, pitch);
	write_pitch(pitch);
	z80_block(91);
	put16(stream_of(&sound->voices[voice])->pitch_step, pitch);
}

void sampled_retune(uint8_t voice_number, uint16_t pitch)
{
	SOUND_EVENT(voice_number, pitch);
	struct voice *const voice = &sound->voices[voice_number];

	write_pitch(pitch);
	z80_block(196);
	/* the stream takes the change of rate at once */
	struct voice_stream *const stream = stream_of(voice);
	const uint16_t old_pitch = get16(stream->pitch_step);
	put16(stream->pitch_step, pitch);
	put16(stream->stream_position, (uint16_t)(pitch - old_pitch + get16(stream->stream_position)));
}

void sampled_level(uint8_t voice, uint8_t level)
{
	SOUND_EVENT(voice, level);
	(void)voice;    /* the selected channel's */
	write_pcm_register(0u, level);
}

void sampled_pan(uint8_t voice, uint8_t pan)
{
	SOUND_EVENT(voice, pan);
	(void)voice;    /* the selected channel's */
	write_pcm_register(1u, pan);
}

void sampled_note_on(uint8_t voice, uint8_t sounding)
{
	SOUND_EVENT(voice, sounding);
	(void)voice;
	write_pcm_register(8u, (uint8_t)~sounding);
}

void sampled_cut(uint8_t voice, uint8_t sounding)
{
	SOUND_EVENT(voice, sounding);
	write_pcm_register(8u, (uint8_t)~sounding);
	z80_block(67);
	rewind_stream(&sound->voices[voice]);
}

/* the channel's loop to channel * 0x20 + 0x18, in the stretch sound_layer_open leaves silent */
void sampled_note_off(uint8_t voice_number)
{
	SOUND_EVENT(voice_number);
	struct voice *const voice = &sound->voices[voice_number];
	const uint8_t channel = voice->number;

	select_channel(voice_number);
	z80_block(72);
	write_pcm_register(5u, (uint8_t)(((channel & 7u) << 5) + 0x18u));
	z80_block(227);
	rewind_stream(voice);
}

/* A sample page ends at 'address': its last byte FF ends the sample */
static bool sample_ends(uint16_t address)
{
	z80_block(27);
	return z80_read8((uint16_t)(address - 1u)) == 0xFFu;
}

/* The bank window's end, between two pages of one turn: on into the next bank */
static void next_bank(struct voice *voice, uint16_t *p_sample_address)
{
	if (0xC0u == *p_sample_address >> 8)
	{
		z80_block(73);
		*p_sample_address = (uint16_t)((*p_sample_address & 0xFFu) | ROM_BANK_WINDOW);
		const uint8_t bank_low = ++stream_of(voice)->sample_bank_low;
		layer()->rom_bank_low = bank_low;
		port_out(ROM_BANK_LOW, bank_low);
	}
}

static void wrap_wave_page(uint8_t *p_wave_page)
{
	z80_block(21);
	if (0xE0u == *p_wave_page)
	{
		z80_block(7);
		*p_wave_page = 0xD0u;
	}
}

/* the next voice's turn */
static void next_stream(struct voice *voice)
{
	z80_block(53);
	voice++;
	const uint8_t old_voices_left = layer()->refill_voices_left;
	layer()->refill_voices_left = (uint8_t)(old_voices_left - 1u);
	if (old_voices_left != 1u)
	{
		z80_block(30);
		set_refill_voice(voice);
		return;
	}
	z80_cycles(5);
	z80_block(46);
	layer()->refill_voices_left = 8u;
	set_refill_voice(&sound->voices[0]);
}

/* The pages of a sounding voice's turn, two or four: -1, or the voice's number when a page ends the sample */
static int refill_pages(struct voice *voice, uint16_t progress, bool four_pages)
{
	const int ended = (int)(voice - sound->voices);

	struct voice_stream *const stream = stream_of(voice);

	z80_block(252);
	progress = (uint16_t)(progress & ~0x800u);
	put16(stream->stream_position, progress);
	z80_write8(PCM_CONTROL, (uint8_t)((voice->number * 2u) | 0x80u));
	const uint8_t bank_high = stream->sample_bank_high & 7u;
	layer()->rom_bank_high = bank_high;
	port_out(ROM_BANK_HIGH, bank_high);
	const uint8_t bank_low = stream->sample_bank_low;
	layer()->rom_bank_low = bank_low;
	port_out(ROM_BANK_LOW, bank_low);
	uint8_t wave_page = stream->wave_page;
	uint8_t wave_offset = 0u;
	uint16_t sample_address = (uint16_t)(stream->source_page << 8);
	uint16_t wave_address = 0;
	if (four_pages)
	{
		z80_block(17);
		wave_address = (uint16_t)((wave_page << 8) | wave_offset);
		copy_sample_page(&wave_address, &sample_address);
		wave_page = (uint8_t)(wave_address >> 8);
		z80_block(30);
		if (z80_read8((uint16_t)(sample_address - 1u)) == 0xFFu)
			return ended;
		z80_block(27);
		next_bank(voice, &sample_address);
		wrap_wave_page(&wave_page);
		z80_block(17);
		wave_address = (uint16_t)((wave_address & 0xFFu) | (wave_page << 8));
		copy_sample_page(&wave_address, &sample_address);
		wave_page = (uint8_t)(wave_address >> 8);
		wave_offset = (uint8_t)wave_address;
		if (sample_ends(sample_address))
		{
			z80_cycles(5);
			return ended;
		}
		z80_block(27);
		next_bank(voice, &sample_address);
		wrap_wave_page(&wave_page);
	}
	z80_block(17);
	wave_address = (uint16_t)((wave_page << 8) | wave_offset);
	copy_sample_page(&wave_address, &sample_address);
	wave_page = (uint8_t)(wave_address >> 8);
	if (sample_ends(sample_address))
	{
		z80_cycles(5);
		return ended;
	}
	z80_block(27);
	next_bank(voice, &sample_address);
	wrap_wave_page(&wave_page);
	z80_block(17);
	wave_address = (uint16_t)((wave_address & 0xFFu) | (wave_page << 8));
	copy_sample_page(&wave_address, &sample_address);
	wave_page = (uint8_t)(wave_address >> 8);
	if (sample_ends(sample_address))
	{
		z80_cycles(5);
		return ended;
	}
	z80_block(27);
	if (0xC0u == sample_address >> 8)
	{
		z80_block(30);
		sample_address = ROM_BANK_WINDOW;
		stream->sample_bank_low++;
	}
	wrap_wave_page(&wave_page);
	z80_block(38);
	stream->wave_page = wave_page;
	stream->source_page = (uint8_t)(sample_address >> 8);
	next_stream(voice);
	return -1;
}

/* One sample voice's turn (the next of the 8 each time): a sounding one adds its pitch to its stream position, and
   when that passes 0x800 copies 2 pages of its sample into its wave RAM, past 0x1000 4, wrapping the wave pages at
   0xE0 and the bank window at 0xC000 */
static int refill_pcm_voice(void)
{
	z80_block(50);
	struct voice *const voice = refill_voice();
	if (((voice->flags >> 6) & 1u) == 0u)
	{
		next_stream(voice);
		return -1;
	}
	z80_block(105);
	struct voice_stream *const stream = stream_of(voice);
	uint16_t progress = (uint16_t)(get16(stream->stream_position) + get16(stream->pitch_step));
	if ((progress & 0x1000u) == 0u)
	{
		z80_block(25);
		if ((progress & 0x800u) == 0u)
		{
			z80_block(48);
			put16(stream->stream_position, progress);
			next_stream(voice);
			return -1;
		}
		return refill_pages(voice, progress, false);
	}
	z80_block(25);
	progress = (uint16_t)(progress & ~0x1000u);
	return refill_pages(voice, progress, true);
}

/* the second YM3438's timer A gives the streaming its turn: once it has run out, it is rearmed and one voice's pages
   follow */
int sampled_stream(void)
{
	sound_log_pass();
	if ((port_in(FM2_ADDRESS) & 1u) == 0u)
		return -1;
	z80_block(61);
	port_out(FM2_ADDRESS, 0x27u);
	port_out(FM2_DATA, 0x15u);
	const int ended = refill_pcm_voice();
	if (ended >= 0)
		SOUND_EVENT_NAMED("sample_end", (unsigned)ended);
	return ended;
}

/* ---- the synthesizer: the two YM3438 ---- */

/* A register of a part's, its address port and the data port after it, interrupts off between the two writes */
static void write_fm_part(uint8_t address_port, uint8_t data_port, uint8_t fm_register, uint8_t value)
{
	z80_block(73);
	interrupts_off();
	port_out(address_port, fm_register);
	port_out(data_port, value);
	interrupts_on();
}

static void write_fm1(uint8_t fm_register, uint8_t value)
{
	write_fm_part(FM1_ADDRESS, FM1_DATA, fm_register, value);
}

static void write_fm1_part2(uint8_t fm_register, uint8_t value)
{
	write_fm_part(FM1_PART2_ADDRESS, FM1_PART2_DATA, fm_register, value);
}

static void write_fm2(uint8_t fm_register, uint8_t value)
{
	write_fm_part(FM2_ADDRESS, FM2_DATA, fm_register, value);
}

static void write_fm2_part2(uint8_t fm_register, uint8_t value)
{
	write_fm_part(FM2_PART2_ADDRESS, FM2_PART2_DATA, fm_register, value);
}

/* A register of the whole chip (key on and off), on the chip fm_channel's bit 3 picks */
static void write_fm_global(uint8_t fm_register, uint8_t value)
{
	z80_block(39);
	if (((fm_channel >> 3) & 1u) == 0u)
	{
		write_fm1(fm_register, value);
		return;
	}
	z80_block(10);
	write_fm2(fm_register, value);
}

/* A register of fm_channel's channel, on its chip (bit 3) and part (bit 2) */
static void write_fm_channel(uint8_t fm_register, uint8_t value)
{
	z80_block(35);
	const uint8_t channel = fm_channel;
	z80_block(22);
	if (((channel >> 3) & 1u) != 0u)
	{
		if (((channel >> 2) & 1u) != 0u)
			write_fm2_part2(fm_register, value);
		else
			write_fm2(fm_register, value);
	}
	else
	{
		if (((channel >> 2) & 1u) != 0u)
			write_fm1_part2(fm_register, value);
		else
			write_fm1(fm_register, value);
	}
}

/* registers A4 and A0 (the octave and the F-number) of fm_channel's channel */
static void write_frequency(uint16_t pitch)
{
	const uint8_t channel = fm_channel & 3u;

	write_fm_channel((uint8_t)(0xA4u | channel), (uint8_t)(pitch >> 8));
	z80_block(36);
	write_fm_channel((uint8_t)(0xA0u | channel), (uint8_t)pitch);
}

/* Both YM3438: fm_global_init's pairs to part I of each (LFO, timers, every key off, DAC off), the first one's timer A
   to 0x3EF, then fm_operator_init's pairs to all four parts (total level 0x7F, sustain level and release 0xFF, SSG-EG
   0 on every operator) */
void sound_layer_silence(void)
{
	SOUND_EVENT_NONE();
	z80_block(17);
	const struct register_value_pair *init_entry = fm_global_init;
	for (uint8_t pairs_left = 0xBu;;)
	{
		z80_block(43);
		const uint8_t init_register = init_entry->register_number;
		const uint8_t value = init_entry->value;
		init_entry++;
		write_fm1(init_register, value);
		z80_block(67);
		write_fm2(init_register, value);
		z80_block(8);
		if (--pairs_left == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(31);
	write_fm1(0x24u, 0xFBu);
	z80_block(81);
	write_fm1(0x25u, 3u);
	z80_block(17);
	init_entry = fm_operator_init;
	for (uint8_t pairs_left = 0x24u;;)
	{
		z80_block(43);
		const uint8_t init_register = init_entry->register_number;
		const uint8_t value = init_entry->value;
		init_entry++;
		write_fm1(init_register, value);
		z80_block(67);
		write_fm2(init_register, value);
		z80_block(67);
		write_fm1_part2(init_register, value);
		z80_block(67);
		write_fm2_part2(init_register, value);
		z80_block(8);
		if (--pairs_left == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(10);
}

/* timer A started on both chips (register 0x27): the first one's is the tick, the second one's the streaming's turn */
void sound_tick_start(void)
{
	SOUND_EVENT_NONE();
	z80_block(31);
	write_fm1(0x27u, 0x15u);
	z80_block(31);
	write_fm2(0x27u, 0x15u);
}

void sound_tick_connect(void)
{
	SOUND_EVENT_NONE();
	port_out(IRQ_VECTOR0_INPUT, 0u);
	port_out(IRQ_VECTOR1_INPUT, 1u);
	port_out(IRQ_VECTOR2_INPUT, 2u);
	port_out(IRQ_CONTROL, 0u);
	port_out(IRQ_ACKNOWLEDGE, 0u);
	port_out(IRQ_CONTROL_D8, 0xBu);
	port_out(IRQ_MASK, 0u);
}

void sound_tick_taken(void)
{
	sound_log_tick();
	port_out(IRQ_ACKNOWLEDGE, 0u);
	port_out(FM1_ADDRESS, 0x27u);
	port_out(FM1_DATA, 0x15u);
}

/* The patch's 21 registers (their numbers from fm_patch_registers plus the channel within its part) to fm_channel's
   channel; hands back the patch's 4 operator levels, which follow them */
static const uint8_t *load_fm_patch(uint8_t patch)
{
	z80_block(64);
	const uint8_t part_channel = fm_channel & 3u;
	z80_block(88);
	const uint8_t *patch_data = fm_patches[patch];
	z80_block(17);
	const uint8_t *register_list = fm_patch_registers;
	for (uint8_t registers_left = 0x15u;;)
	{
		z80_block(62);
		const uint8_t register_number = (uint8_t)(*register_list++ + part_channel);
		write_fm_channel(register_number, *patch_data++);
		z80_block(18);
		if (--registers_left == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(10);
	return patch_data;
}

/* the frequency, the patch, the four levels, the sides and depths, then every operator keyed on */
void synth_note_on(uint8_t voice, uint16_t pitch, uint8_t patch, uint8_t attenuation, uint8_t sides_and_depth)
{
	SOUND_EVENT(voice, pitch, patch, attenuation, sides_and_depth);
	const uint8_t code = voice_chip_code(voice);

	fm_channel = code;
	write_frequency(pitch);
	z80_block(17);
	const uint8_t *patch_levels = load_fm_patch(patch);
	const uint8_t part_channel = code & 3u;
	const uint8_t *register_list = fm_level_registers;
	z80_block(7);
	for (uint8_t operators_left = 4u;;)
	{
		z80_block(63);
		const uint8_t level_register = (uint8_t)(*register_list++ + part_channel);
		uint8_t total_level = *patch_levels++;
		if (total_level >> 7 == 0u)
		{
			z80_block(21);
			total_level = (uint8_t)(total_level + attenuation);
		}
		z80_block(24);
		write_fm_channel(level_register, total_level & 0x7Fu);
		z80_block(18);
		if (--operators_left == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(45);
	write_fm_channel((uint8_t)(0xB4u + part_channel), sides_and_depth);
	z80_block(44);
	write_fm_global(0x28u, (uint8_t)((code & 7u) | 0xF0u));
}

void synth_retune(uint8_t voice, uint16_t pitch)
{
	SOUND_EVENT(voice, pitch);
	const uint8_t code = voice_chip_code(voice);

	fm_channel = code;
	write_frequency(pitch);
}

/* the operator levels the patch leaves to the attenuation (bit 7 clear) */
void synth_level(uint8_t voice, uint8_t patch, uint8_t attenuation)
{
	SOUND_EVENT(voice, patch, attenuation);
	const uint8_t code = voice_chip_code(voice);

	fm_channel = code;
	z80_block(88);
	const uint8_t *patch_levels = fm_patches[patch];
	z80_block(38);
	patch_levels += 21;
	const uint8_t part_channel = code & 3u;
	const uint8_t *register_list = fm_level_registers;
	for (uint8_t operators_left = 4u;;)
	{
		z80_block(63);
		const uint8_t level_register = (uint8_t)(*register_list++ + part_channel);
		const uint8_t operator_level = *patch_levels++;
		if (operator_level >> 7 == 0u)
		{
			z80_block(38);
			write_fm_channel(level_register, (uint8_t)(operator_level + attenuation));
		}
		z80_block(18);
		if (--operators_left == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(20);
}

void synth_modulation_by_code(uint8_t code, uint8_t sides_and_depth)
{
	SOUND_EVENT(code, sides_and_depth);
	fm_channel = code;
	write_fm_channel((uint8_t)((code & 3u) - 0x4Cu), sides_and_depth);
}

/* register 0x28 with no operator on */
void synth_note_off(uint8_t voice)
{
	SOUND_EVENT(voice);
	const uint8_t code = voice_chip_code(voice);

	fm_channel = code;
	write_fm_global(0x28u, code & 7u);
}

void synth_pedal_off(uint8_t voice)
{
	SOUND_EVENT(voice);
	const uint8_t code = voice_chip_code(voice);

	fm_channel = code;
	z80_block(17);
	if (((code >> 3) & 1u) == 0u)
		write_fm1(0x28u, code & 7u);
	else
		write_fm2(0x28u, code & 7u);
}

/* ---- the walks past the 20th voice (play_midi_message) ---- */

/* retune_voice over the record the walk is at, which is no voice: what it does to the chips and to the record's bytes,
   in its time. Hands back the walk's count: 0 when a sample's shifts took it, the original's bug */
static uint8_t retune_record(uint8_t voices_left, const struct midi_part *part, const struct voice_walk *walk)
{
	z80_block(37);
	const uint8_t chip_channel = walk_read(walk, 1u);
	if (chip_channel >> 7 != 0u)
	{
		z80_block(313);
		const uint8_t note = walk_read(walk, 2u);
		const uint8_t detune = (uint8_t)part->fm_detune;
		uint16_t fnum = (uint16_t)(fm_fnumber(note & 0xFu, (uint16_t)sound->pitch_bend)
			+ (detune | (uint32_t)(uint8_t)(0u - (detune >> 7)) << 8));
		fnum = (uint16_t)((fnum & 0xFFu) | (uint32_t)(uint8_t)(((note & ~0xFu) >> 1) + (fnum >> 8)) << 8);
		fm_channel = chip_channel;    /* (the walk's byte is the code itself) */
		write_frequency(fnum);
		z80_block(20);
		return voices_left;
	}
	z80_block(31);
	write_pcm_register(7u, (uint8_t)(chip_channel | 0xC0u));
	z80_block(177);
	const uint8_t note = walk_read(walk, 2u);
	uint16_t pitch = pcm_pitch_step(note & 0xFu, (uint16_t)sound->pitch_bend);
	const uint8_t octave = note >> 4;
	uint8_t handed_back = 0;
	if (octave == 0u)
	{
		z80_block(28);
		handed_back = voices_left;
	}
	else
	{
		const bool up = octave < 8u;
		uint8_t shifts = up ? octave : (uint8_t)((~octave + 1u) & 0xFu);

		z80_block(33);
		z80_block(up ? 4 : 19);
		for (;;)
		{
			z80_block(24);
			pitch = up ? (uint16_t)(pitch << 1) : (uint16_t)(pitch >> 1);
			if (--shifts == 0u)
				break;
			z80_cycles(5);
		}
		if (!up)
			z80_block(10);
		z80_block(28);
	}
	write_pitch(pitch);
	z80_block(196);
	/* the record's bytes 0E-11, as a sample voice's pitch step and stream position */
	struct voice_walk bytes = { (uint16_t)(walk->at + 0x0Eu), walk->in_variables };
	const uint16_t old_pitch = (uint16_t)(walk_read(&bytes, 0u) | walk_read(&bytes, 1u) << 8);
	const uint16_t position = (uint16_t)(pitch - old_pitch + (walk_read(&bytes, 2u) | walk_read(&bytes, 3u) << 8));
	const uint8_t written[4] = { (uint8_t)pitch, (uint8_t)(pitch >> 8), (uint8_t)position, (uint8_t)(position >> 8) };

	for (unsigned byte = 0; byte < 4u; byte++, bytes.at++)
		walk_write(&bytes, written[byte]);
	return handed_back;
}

void retune_past_voices(uint8_t voices_left, uint8_t channel, const struct midi_part *part)
{
	struct voice_walk walk = { 20u * VOICE_IMAGE_BYTES, 0u };

	for (;;)
	{
		z80_block(29);
		if (channel == walk_read(&walk, 3u))
		{
			z80_block(47);
			if ((walk_read(&walk, 0u) & 0x7Fu) != 0u)
			{
				z80_cycles(7);
				voices_left = retune_record(voices_left, part, &walk);
			}
			z80_block(10);
		}
		z80_block(33);
		walk.at += VOICE_IMAGE_BYTES;
		if (--voices_left == 0u)
			break;
		z80_cycles(5);
	}
}

void vibrato_past_voices(uint8_t voices_left, uint8_t preset, bool flags_first)
{
	struct voice_walk walk = { 20u * VOICE_IMAGE_BYTES, 0u };

	for (bool look_at_flags = flags_first;; look_at_flags = true)
	{
		bool sounding = true;

		if (look_at_flags)
		{
			z80_block(36);
			sounding = (walk_read(&walk, 0u) & 0x40u) != 0u;
		}
		if (sounding)
		{
			z80_block(49);
			if ((sound->midi_status & 0xFu) == walk_read(&walk, 3u))
			{
				z80_block(31);
				z80_block(88);
				const struct vibrato_preset *const data = vibrato_presets[preset];
				z80_block(344);
				const uint8_t bytes[7] = { data->delay, data->wait, data->range, data->depth, data->rise, data->fall,
					(uint8_t)((data->phase & 1u) + data->range) };
				/* bytes 7-0D of the record, then the wait again at 0E */
				struct voice_walk record = { (uint16_t)(walk.at + 7u), walk.in_variables };

				for (unsigned byte = 0; byte < 7u; byte++, record.at++)
					walk_write(&record, bytes[byte]);
				walk_write(&record, data->wait);
			}
		}
		z80_block(33);
		walk.at += VOICE_IMAGE_BYTES;
		if (--voices_left == 0u)
		{
			z80_block(10);
			return;
		}
		z80_cycles(5);
	}
}
