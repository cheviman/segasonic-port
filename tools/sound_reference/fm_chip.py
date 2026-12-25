"""
Name:        fm_chip.py
Description: one channel of the YM3438 as runtime's chip does it, in Python: the reference fm_samples.py's samples
             are measured against (compare_fm_samples.py). Its tables are read from ym3438.c
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

license:BSD-3-Clause

No LFO (vibrato and tremolo are the sampler's own and are not compared), no SSG-EG, no timers.
"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
RATE = 8053975 / 144
QUIET = 0x380


def _source():
    return (ROOT / "tools" / "sound_reference" / "ym3438.c").read_text(encoding="utf-8")


def _table(text, name):
    body = re.search(name + r"\[[^=]*=\s*\{(.*?)\};", text, re.S)[1]
    return [int(value, 0) for value in re.findall(r"0x[0-9a-fA-F]+|\d+", body)]


_TEXT = _source()
SINE = _table(_TEXT, "quarter_sine")
MANTISSA = _table(_TEXT, "volume_mantissa")
STEPS = _table(_TEXT, "envelope_steps")
DETUNE = _table(_TEXT, "detune_steps")
# (which output modulates operators 2-4 (0 none, 1-3 an operator, 5-7 two of them), and the carriers besides 4)
ALGORITHMS = [(1, 2, 3, 0), (0, 5, 3, 0), (0, 2, 6, 0), (1, 0, 7, 0), (1, 0, 3, 2), (1, 1, 1, 6), (1, 0, 0, 6),
              (0, 0, 0, 7)]


def key_code(pitch):
    return (pitch >> 10 & 15) << 1 | (0xFE80 >> (pitch >> 7 & 15) & 1)


def frequency(pitch):
    return (pitch & 0x7FF) * (1 << (pitch >> 11 & 7)) * RATE / 2 ** 20 / 2


def render(patch, pitch, attenuation, held, seconds):
    """The channel's 9-bit output, a value a chip sample, of a note held 'held' seconds, 'seconds' in all"""
    algorithm = patch[20] & 7
    feedback = patch[20] >> 3 & 7
    input2, input3, input4, carriers = ALGORITHMS[algorithm]
    code = key_code(pitch)
    operators = []
    for slot in (0, 2, 1, 3):    # (operators 1-4: the patch's bytes are in the chip's order 1, 3, 2, 4)
        multiple = (patch[slot] & 15) * 2 or 1
        detune = patch[slot] >> 4 & 7
        shift = DETUNE[code * 4 + (detune & 3)]
        step = ((((pitch & 0x7FF) << 1) << (pitch >> 11 & 7)) >> 2) + (-shift if detune & 4 else shift)
        scaling = code >> ((patch[4 + slot] >> 6) ^ 3)
        rates = [min(rate + scaling, 63) if rate else 0
                 for rate in ((patch[4 + slot] & 31) * 2, (patch[8 + slot] & 31) * 2, (patch[12 + slot] & 31) * 2,
                              (patch[16 + slot] & 15) * 4 + 2)]
        level = patch[21 + slot]
        total = level & 0x7F if level & 0x80 else (level + attenuation) & 0x7F
        sustain = patch[16 + slot] >> 4
        sustain |= (sustain + 1) & 0x10
        # [phase step, rates, total level, sustain level, phase, envelope, stage]
        operators.append([((step & 0x1FFFF) * multiple) >> 1, rates, total << 3, sustain << 5, 0,
                          0 if rates[0] >= 62 else 0x3FF, 0])
    count, release_at = int(seconds * RATE), int(held * RATE)
    output = [0] * count
    counter = 0
    last = before = 0
    values = [0] * 8
    for index in range(count):
        counter += 1
        if counter & 3 == 3:
            counter += 1
        clock = counter >> 2 if not counter & 3 else 0
        if index == release_at:
            for operator in operators:
                operator[6] = 3
        for operator in operators:
            if clock:
                envelope, stage = operator[5], operator[6]
                if stage == 0 and envelope == 0:
                    stage = operator[6] = 1
                if stage == 1 and envelope >= operator[3]:
                    stage = operator[6] = 2
                rate = operator[1][stage]
                shift = rate >> 2
                shifted = clock << shift
                if not shifted & 0x7FF:
                    increment = STEPS[rate] >> 4 * (shifted >> max(shift, 11) & 7) & 15
                    if stage == 0:
                        if rate < 62:
                            operator[5] = (envelope + ((~envelope * increment) >> 4)) & 0xFFFF
                    else:
                        operator[5] = min(envelope + increment, 0x3FF)
            operator[4] += operator[0]

        modulation = (last + before) >> (10 - feedback) if feedback else 0
        first = 0
        operator = operators[0]
        if operator[5] <= QUIET:
            point = ((operator[4] >> 10) + modulation) & 0x3FF
            total = SINE[(~point if point & 0x100 else point) & 0xFF] + (min(operator[5] + operator[2], 0x3FF) << 2)
            first = ((MANTISSA[total & 0xFF] | 0x400) << 2) >> (total >> 8)
            if point & 0x200:
                first = -first
        before, last = last, first
        values[1] = first
        for number, source in ((1, input2), (2, input3), (3, input4)):
            operator = operators[number]
            value = 0
            if operator[5] <= QUIET:
                point = ((operator[4] >> 10) + (values[source] >> 1)) & 0x3FF
                total = SINE[(~point if point & 0x100 else point) & 0xFF] + (min(operator[5] + operator[2], 0x3FF) << 2)
                value = ((MANTISSA[total & 0xFF] | 0x400) << 2) >> (total >> 8)
                if point & 0x200:
                    value = -value
            if number == 1:
                values[2] = value
                values[5] = values[1] + value
            elif number == 2:
                values[3] = value
                values[6] = values[1] + value
                values[7] = values[2] + value
        mixed = value >> 5
        for number in range(3):
            if carriers >> number & 1:
                mixed = max(-257, min(256, mixed + (values[number + 1] >> 5)))
        output[index] = mixed
    return output
