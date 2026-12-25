"""
Name:        fm_samples.py
Description: the synthesizer's patches as looped samples: each rendered once at a reference pitch, its modulators'
             envelopes in the sample, its carriers' followed by the sampler. The asset tool's part (make_pack.py)
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

license:BSD-3-Clause

A patch is the sound program's 25 bytes (fm_patches). The sample has PERIOD values a period of multiple 1 and loops
on its last LOOP values. Integers only, and the same arithmetic as runtime/src/extract_synth.c, which makes the same
bytes on a player's first run.
"""
import json
import math
import struct
from concurrent.futures import ThreadPoolExecutor

PERIOD = 128
LOOP = 2 * PERIOD                  # (multiple 0 is half the frequency)
CHIP_CLOCK = 8053975               # the synthesizer's: a sample of its every 144
# which operators each algorithm sends out, and which modulate each (a bit an operator, 1-4 from bit 0)
CARRIERS = (0x8, 0x8, 0x8, 0x8, 0xA, 0xE, 0xE, 0xF)
MODULATORS = ((0, 1, 2, 4), (0, 0, 3, 4), (0, 0, 2, 5), (0, 1, 0, 6), (0, 1, 0, 4), (0, 1, 1, 1), (0, 1, 0, 0),
              (0, 0, 0, 0))
SINE = [round(-math.log2(math.sin((index + 0.5) * math.pi / 512)) * 256) for index in range(256)]
MANTISSA = [round((2 ** ((255 - index) / 256) - 1) * 1024) for index in range(256)]
REFERENCE_CAP = 256    # the most of the loudest carrier's envelope the sample leaves to the sampler's voice (24 dB)


# how much an envelope moves on each of eight successive steps at a rate (0-63), a nibble each with the first step
# lowest; on attack it is how big a part of the way to 0 it goes, in sixteenths
STEPS = (0x00000000, 0x00000000) + (0x10101010,) * 4 + (0x11101110,) * 2 \
    + (0x10101010, 0x10111010, 0x11101110, 0x11111110) * 10 \
    + (0x11111111, 0x21112111, 0x21212121, 0x22212221, 0x22222222, 0x42224222, 0x42424242, 0x44424442, 0x44444444,
       0x84448444, 0x84848484, 0x88848884) + (0x88888888,) * 4
SILENT = 0x3FF
# the phase step a detune of 0-3 adds (4-7 take it away), by key code
DETUNE = [(0, 0, 1, 2)] * 4 + [(0, 1, 2, 2)] + [(0, 1, 2, 3)] * 3 + [(0, 1, 2, 4)] + [(0, 1, 3, 4)] * 2 \
    + [(0, 1, 3, 5), (0, 2, 4, 5)] + [(0, 2, 4, 6)] * 2 + [(0, 2, 5, 7), (0, 2, 5, 8), (0, 3, 6, 8), (0, 3, 6, 9),
    (0, 3, 7, 10), (0, 4, 8, 11), (0, 4, 8, 12), (0, 4, 9, 13), (0, 5, 10, 14), (0, 5, 11, 16), (0, 6, 12, 17),
    (0, 6, 13, 19), (0, 7, 14, 20)] + [(0, 8, 16, 22)] * 4


class Envelope:
    """An operator's envelope as the chip steps it: an attenuation of 10 bits (0.09375 dB a step)"""

    def __init__(self, rates, sustain_level):
        """rates: attack, decay, sustain, release (0-63, key scaling added); sustain_level: 0-15"""
        self.rates = rates
        self.sustain = (sustain_level | (sustain_level + 1) & 0x10) << 5
        self.level = 0 if rates[0] >= 62 else SILENT
        self.stage = 0
        self.counter = 0

    def step(self):
        """One of the chip's envelope steps (every 3 of its samples)"""
        self.counter += 1
        if self.stage == 0 and not self.level:
            self.stage = 1
        if self.stage == 1 and self.level >= self.sustain:
            self.stage = 2
        rate = self.rates[self.stage]
        shift = rate >> 2
        shifted = self.counter << shift
        if shifted & 0x7FF:
            return
        increment = STEPS[rate] >> 4 * (shifted >> max(shift, 11) & 7) & 15
        if not self.stage:
            if rate < 62:
                self.level += (~self.level * increment) >> 4
        else:
            self.level = min(self.level + increment, SILENT)


def rates_of(patch, slot, code):
    """The operator's four rates at a note of key code 'code'"""
    scaling = code >> ((patch[4 + slot] >> 6) ^ 3)
    return [min(rate + scaling, 63) if rate else 0
            for rate in ((patch[4 + slot] & 31) * 2, (patch[8 + slot] & 31) * 2, (patch[12 + slot] & 31) * 2,
                         (patch[16 + slot] & 15) * 4 + 2)]


class Operator:
    """An operator of the patch at a note of 'chip_samples' samples of the chip a period"""

    def __init__(self, patch, slot, chip_samples):
        self.multiple = (patch[slot] & 15) * 2 or 1
        code = key_code_of_frequency(CHIP_CLOCK // (144 * chip_samples))
        self.envelope = Envelope(rates_of(patch, slot, code), patch[16 + slot] >> 4)
        self.level = (patch[21 + slot] & 0x7F) << 3
        detune = patch[slot] >> 4 & 7
        self.drift = DETUNE[code][detune & 3] * self.multiple * (-1 if detune & 4 else 1)    # (1/2048 of 1024 a cycle)

    def output(self, point, attenuation):
        """14 bits and a sign, more of them below when 'attenuation' is under 0 (louder than the chip's full)"""
        if attenuation > 0x3FF:
            attenuation = 0x3FF
        total = SINE[(~point if point & 0x100 else point) & 0xFF] + (attenuation << 2)
        value = ((MANTISSA[total & 0xFF] | 0x400) << 2)
        value = value >> (total >> 8) if total >= 0 else value << -(total >> 8)
        return -value if point & 0x200 else value


def key_code_of_frequency(hertz):
    """The chip's key code (0-31) of a note of 'hertz': its block and the top bits of its frequency number"""
    number = (hertz << 21) // (CHIP_CLOCK // 144)
    block = 0
    while number > 0x7FF:
        number >>= 1
        block += 1
    return block << 2 | (number >> 10 & 1) << 1 | (0xFE80 >> (number >> 7 & 15) & 1)


def render(patch, chip_samples, hold, period=PERIOD):
    """(the sample's signed bytes, its gain, the loudest carrier: (total level, attack, decay, sustain level,
    sustain rate, release, key scaling)) of the patch at a reference note of 'chip_samples' chip samples a period;
    its modulators' envelopes go on for 'hold' of the chip's samples; 'period' values a period in the sample"""
    algorithm = patch[20] & 7
    feedback = patch[20] >> 3 & 7
    carriers = CARRIERS[algorithm]
    slots = (0, 2, 1, 3)    # (operators 1-4: the patch's bytes are in the chip's order 1, 3, 2, 4)
    operators = [Operator(patch, slot, chip_samples) for slot in slots]
    main = 3
    for number in range(4):
        if carriers >> number & 1 and operators[number].level < operators[main].level:
            main = number
    slot = slots[main]
    envelope = (patch[21 + slot] & 0x7F, patch[4 + slot] & 31, patch[8 + slot] & 31, patch[16 + slot] >> 4,
                patch[12 + slot] & 31, patch[16 + slot] & 15, patch[4 + slot] >> 6)

    # the sample is the chip's output over the loudest carrier's envelope, which the sampler's voice gives it: the
    # other carriers keep their own envelopes against that one, and their levels
    base = operators[main].level
    for number in range(4):
        if carriers >> number & 1:
            operators[number].level -= base

    cycle = 2 * chip_samples
    held = (hold + cycle - 1) // cycle * cycle
    routes = [[source for source in range(number) if MODULATORS[algorithm][number] >> source & 1]
              for number in range(4)]
    values = [0] * (held + 3 * cycle + 1)
    last = before = 0
    outputs = [0, 0, 0, 0]
    reference = 0
    # (a cycle past the hold for the feedback to settle, the loop's cycle, and one sample to lean on)
    for time in range(len(values)):
        if time < held and time % 3 == 2:
            for operator in operators:
                operator.envelope.step()
            reference = min(operators[main].envelope.level, REFERENCE_CAP)
        mixed = 0
        for number in range(4):
            operator = operators[number]
            if number == 0:
                modulation = (last + before) >> (10 - feedback) if feedback else 0
            else:
                modulation = 0
                for source in routes[number]:
                    modulation += outputs[source]
                modulation >>= 1
            # (the detune drifts them apart while the envelopes move; the loop keeps what they reached)
            point = (operator.multiple * 512 * time // chip_samples + operator.drift * min(time, held) // 2048
                     + modulation) & 0x3FF
            if carriers >> number & 1:
                value = operator.output(point, operator.envelope.level + operator.level - reference)
                mixed += value >> 5
            else:
                value = operator.output(point, operator.envelope.level + operator.level)
            # (what an operator modulates and feeds back is its 14 bits, without the reference's gain)
            outputs[number] = max(-8192, min(8191, value))
        before, last = last, outputs[0]
        values[time] = mixed

    # to PERIOD values a period: the loop is the values of the cycle after the settling one
    start = held // chip_samples * period
    taken = []
    for index in range(start + 2 * period):
        at = index * chip_samples
        if index >= start:
            at += cycle * period
        whole, part = at // period, at % period
        taken.append((values[whole] * (period - part) + values[whole + 1] * part) // period)
    peak = max(1, max(abs(value) for value in taken))
    data = bytes((abs(value) * 127 // peak * (1 if value >= 0 else -1)) & 0xFF for value in taken)
    return data, (peak * 256 + 63) // 127, envelope


# ---- the asset (assets/sound/synth) and the game's bank of it ----
# The bank, every number low byte first: 256 words of 4 bytes, where each patch's record is (0: none); then, a patch
# after another in the order of their numbers, its record (total level, attack, decay, sustain level, sustain rate,
# release, key scaling, zones) with 16 bytes a zone (highest frequency, gain (2), period's power of 2, 0, data's
# place, length), and its zones' samples.

INSTRUMENTS = 0x193B        # 37 pointers, then as many records of 5 bytes (sound_symbols.txt: instruments)
PROGRAMS = 37
FM_PATCHES = 0x242E         # 256 pointers to 25 bytes (fm_patches)
PATCH_BYTES = 25
FREQUENCY_UNIT = 8053975 / 144 / 2 ** 21    # Hz of one of a pitch's (low 11 bits) << octave
ENVELOPE_FIELDS = ("total", "attack", "decay", "sustain", "rate", "release", "scaling")


def word(data, at):
    return data[at] | data[at + 1] << 8


def named_patches(sound):
    """{number: its 25 bytes} of the patches the programs name, from the sound program's ROM"""
    records = [word(sound, INSTRUMENTS + 2 * program) for program in range(PROGRAMS)]
    numbers = sorted({sound[record + 1] for record in records if sound[record] & 2})
    return {number: bytes(sound[word(sound, FM_PATCHES + 2 * number):][:PATCH_BYTES]) for number in numbers}


def write_wav(path, data, loop_start):
    """8-bit unsigned mono with its loop ('smpl')"""
    unsigned = bytes((value + 128) & 0xFF for value in data)
    rate = 50000000 // 1536
    smpl = struct.pack("<9I6I", 0, 0, 1000000000 // rate, 60, 0, 0, 0, 1, 0, 0, 0, loop_start, len(data) - 1, 0, 0)
    body = (b"WAVEfmt " + struct.pack("<IHHIIHH", 16, 1, 1, rate, rate, 1, 8)
            + b"data" + struct.pack("<I", len(unsigned)) + unsigned + bytes(len(unsigned) & 1)
            + b"smpl" + struct.pack("<I", len(smpl)) + smpl)
    path.write_bytes(b"RIFF" + struct.pack("<I", len(body)) + body)


def read_wav(path):
    """The signed bytes of a WAV write_wav wrote"""
    data = path.read_bytes()
    at = data.index(b"data")
    length = struct.unpack_from("<I", data, at + 4)[0]
    return bytes((value - 128) & 0xFF for value in data[at + 8:at + 8 + length])


def render_zone(task):
    patch, chip_samples, hold, period = task
    return render(patch, chip_samples, int(hold * (CHIP_CLOCK / 144)), period)


def extract(folder, sound, designs):
    """Writes the asset: a WAV a zone and synth.txt; the number of files. 'designs': tools/fm_designs.json"""
    table = json.loads(designs.read_text(encoding="ascii"))
    patches = named_patches(sound)
    missing = [f"{number:02X}" for number in patches if f"{number:02X}" not in table]
    if missing:
        raise SystemExit(f"{designs.name}: no design for patch {', '.join(missing)} (tools/sound_reference/"
                         "design_fm_samples.py --write)")
    tasks = [(patches[number], zone[1], zone[2], zone[3]) for number in patches for zone in table[f"{number:02X}"]]
    with ThreadPoolExecutor(max_workers=16) as pool:
        rendered = iter(list(pool.map(render_zone, tasks)))
    folder.mkdir(parents=True, exist_ok=True)
    lines = ["# The synthesizer's patches as samples (tools/fm_samples.py renders them from the sound program's patches).",
             "# patch NN: the envelope the sampler's voice follows, the loudest carrier's, in the chip's units",
             "# zone: the highest frequency it plays (Hz), the values of a period in the WAV, the chip's output a WAV",
             "# value of 1 is (in 1/256), the WAV; it loops on its last two periods."]
    files = 1
    for number in patches:
        for index, zone in enumerate(table[f"{number:02X}"]):
            data, gain, envelope = next(rendered)
            if not index:
                lines.append(f"patch {number:02X}  " + "  ".join(f"{name} {value}"
                                                                for name, value in zip(ENVELOPE_FIELDS, envelope)))
            name = f"patch_{number:02X}_{index}.wav"
            write_wav(folder / name, data, len(data) - 2 * zone[3])
            lines.append(f"zone  highest {zone[0]}  period {zone[3]}  gain {gain}  file {name}")
            files += 1
    (folder / "synth.txt").write_text("\n".join(lines) + "\n", encoding="ascii")
    return files


def bank(folder):
    """The game's bank from the asset's files"""
    patches = []
    for line in (folder / "synth.txt").read_text(encoding="ascii").splitlines():
        words = line.split()
        if not words or words[0] == "#":
            continue
        if words[0] == "patch":
            fields = dict(zip(words[2::2], words[3::2]))
            patches.append((int(words[1], 16), [int(fields[name]) for name in ENVELOPE_FIELDS], []))
        else:
            fields = dict(zip(words[1::2], words[2::2]))
            patches[-1][2].append((int(fields["highest"]), int(fields["period"]), int(fields["gain"]),
                                   read_wav(folder / fields["file"])))
    out = bytearray(256 * 4)
    for number, envelope, zones in patches:
        struct.pack_into("<I", out, number * 4, len(out))
        place = len(out) + 8 + 16 * len(zones)
        out += bytes(envelope + [len(zones)])
        for highest, period, gain, data in zones:
            units = int(highest / FREQUENCY_UNIT + 0.5)
            out += struct.pack("<IHBBII", units, gain, period.bit_length() - 1, 0, place, len(data))
            place += len(data)
        for *_, data in zones:
            out += data
    return bytes(out)


def designs_c(designs):
    """runtime/src/synth_designs.c: tools/fm_designs.json for the first run's extraction"""
    table = json.loads(designs.read_text(encoding="ascii"))
    lines = ["/**",
             " *    Name:        synth_designs.c",
             " *    Description: the synthesizer's samples' designs, for the first run (extract_synth.c)",
             " *    Version:     0.1.0",
             " *    Created:     22-12-2026",
             " *    Modified:    22-12-2026",
             " *    Author:      Sebastian Toyos",
             " *",
             " *    license:BSD-3-Clause",
             " *    Written by tools/make_pack.py --layout from tools/fm_designs.json: no byte of the ROM.",
             " */",
             '#include "game/extract.h"',
             "",
             "const synth_design synth_designs[] = {"]
    count = 0
    for name in sorted(table, key=lambda text: int(text, 16)):
        for highest, chip_samples, hold, period in table[name]:
            units = int(highest / FREQUENCY_UNIT + 0.5)
            lines.append(f"\t{{ 0x{name}, {period.bit_length() - 1}, {chip_samples}u, "
                         f"{int(hold * (CHIP_CLOCK / 144))}u, {units}u }},")
            count += 1
    return "\n".join(lines + ["};", "", f"const uint32_t synth_design_count = {count}u;", ""])
