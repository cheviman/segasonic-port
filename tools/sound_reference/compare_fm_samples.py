"""
Name:        compare_fm_samples.py
Description: how far the synthesizer's samples (tools/fm_samples.py) are from the chip (fm_chip.py), a patch at a
             time, over the notes the game plays, in dB a band
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

license:BSD-3-Clause

The notes are those of the events logs (sonic_game_headless --sound-events) in --logs: up to 8 a patch, spread over its pitches.
Both sides are brought to 48 kHz by linear interpolation, as the port does, and their energy summed in six bands. A
patch's error in a band is the two sums' ratio; bands 30 dB or more under the patch's whole energy are left out.
Needs numpy (python, not the free-threaded py).

  python tools/sound_reference/compare_fm_samples.py --assets DIR --logs DIR [--design NAME] [PATCH ...]
"""
import argparse
import re
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

import numpy as np

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent))
import fm_chip  # noqa: E402
import fm_samples  # noqa: E402

RATE = 50000000 / 4 / 384
OUTPUT = 48000
BANDS = (20, 150, 400, 1000, 2500, 6000, 14000)    # (under 20 Hz: the offset the chip's truncation leaves)
CLOCK = 16107950


def read_patches(assets):
    text = (assets / "sound" / "data" / "instruments.txt").read_text(encoding="utf-8")
    patches = {}
    section = text.split("======== fm_patches")[1].split("======== ")[0]
    for name, body in re.findall(r"^patch ([0-9A-F]+) +0x[0-9A-F]+\n((?:  .*\n)+)", section, re.M):
        algorithm, feedback = map(int, re.search(r"algorithm (\d+) +feedback (\d+)", body).groups())
        data = bytearray(25)
        data[20] = feedback << 3 | algorithm
        operators = re.findall(r"op\d +DT (\d+) +MUL +(\d+) +TL +(\d+) +(\w+) +KS (\d+) +AR +(\d+) +AM (\d+) +D1R +(\d+)"
                               r" +D2R +(\d+) +SL +(\d+) +RR +(\d+)", body)
        for slot, fields in zip((0, 2, 1, 3), operators):
            dt, mul, tl, kind, ks, ar, am, d1r, d2r, sl, rr = [value if value.isalpha() else int(value)
                                                               for value in fields]
            data[slot] = dt << 4 | mul
            data[4 + slot] = ks << 6 | ar
            data[8 + slot] = am << 7 | d1r
            data[12 + slot] = d2r
            data[16 + slot] = sl << 4 | rr
            data[21 + slot] = tl | (0x80 if kind == "fixed" else 0)
        patches[int(name, 16)] = bytes(data)
    named = sorted({int(number, 16) for number in re.findall(r"fm patch ([0-9A-F]+)", text)})
    return patches, named


def read_notes(logs):
    """{patch: [(pitch word, seconds held, attenuation)]}"""
    notes = {}
    for path in sorted(logs.glob("*.timed.txt")):
        sounding = {}
        with open(path, encoding="ascii") as lines:
            for line in lines:
                words = line.split()
                if words[0] == "#":
                    continue
                if words[3] == "synth_note_on":
                    sounding[words[4]] = (int(words[2]), int(words[5], 16), int(words[6], 16), int(words[7], 16))
                elif words[3] in ("synth_note_off", "synth_pedal_off") and words[4] in sounding:
                    start, pitch, patch, attenuation = sounding.pop(words[4])
                    notes.setdefault(patch, []).append((pitch, (int(words[2]) - start) / CLOCK, attenuation))
    return notes


def chosen(notes, count=8):
    """'count' of a patch's notes, spread over its pitches (each with the weight of the notes it stands for)"""
    if not notes:    # (a patch no log plays: three pitches, a quarter of a second)
        return [(word, 0.25, 16) for word in (3 << 11 | 644, 4 << 11 | 644, 5 << 11 | 644)]
    ordered = sorted(notes, key=lambda note: ((note[0] & 0x7FF) << (note[0] >> 11 & 7), note[1]))
    return [ordered[(2 * index + 1) * len(ordered) // (2 * count)] for index in range(count)]


def follow(envelope, key, held, count):
    """The sampler's voice's envelope: its attenuation (10 bits' steps) at each of 'count' samples"""
    total, attack, decay, sustain, rate, release, scaling = envelope
    shift = key >> (scaling ^ 3)
    rates = [min(value + shift, 63) if value else 0
             for value in (2 * attack, 2 * decay, 2 * rate, 4 * release + 2)]
    voice = fm_samples.Envelope(rates, sustain)
    steps = 8053975 / 144 / 3 / RATE    # the chip's envelope steps a sample
    due = 0.0
    result = np.empty(count)
    for index in range(count):
        if index == held:
            voice.stage = 3
        due += steps
        while due >= 1:
            due -= 1
            voice.step()
        result[index] = voice.level
    return result


def sampled_note(zones, pitch, held, seconds, attenuation):
    """The note as the sampler plays it: 'zones' is [(highest frequency, values a period, sample)]"""
    hertz = fm_chip.frequency(pitch)
    _, period, (data, gain, envelope) = next((zone for zone in zones if hertz <= zone[0]), zones[-1])
    values = np.frombuffer(data, dtype=np.int8).astype(np.float64)
    count = int(seconds * RATE)
    at = np.arange(count) * (hertz * period / RATE)
    length, loop = len(values), 2 * period
    start = length - loop
    at = np.where(at < start, at, start + np.mod(at - start, loop))
    whole = at.astype(int)
    after = np.where(whole + 1 < length, whole + 1, start)
    value = values[whole] + (values[after] - values[whole]) * (at - whole)
    level = follow(envelope, fm_chip.key_code(pitch), int(held * RATE), count)
    total = envelope[0]
    level = level + ((attenuation + total) & 0x7F) * 8
    value = np.floor(value * gain * 2.0 ** (-level / 64) / 256)
    return np.clip(value, -256, 255) * 128 / 6, RATE


def energies(signal, rate):
    count = int(len(signal) * OUTPUT / rate)
    resampled = np.interp(np.arange(count) * (rate / OUTPUT), np.arange(len(signal)), signal)
    power = np.abs(np.fft.rfft(resampled)) ** 2 / OUTPUT    # (no window: a note is silent at both ends or decaying)
    hertz = np.fft.rfftfreq(count, 1 / OUTPUT)
    return np.array([power[(hertz >= low) & (hertz < high)].sum() for low, high in zip(BANDS, BANDS[1:])])


def measure(task):
    """The patch's two sums a band, the chip's and the samples', over its notes"""
    patch, notes, zones = task
    chip, sampled = np.zeros(len(BANDS) - 1), np.zeros(len(BANDS) - 1)
    for pitch, held, attenuation, reference in notes:
        held = min(held, 1.5)
        seconds = held + 0.15
        chip += reference
        sampled += energies(*sampled_note(zones, pitch, held, seconds, attenuation))
    return chip, sampled


def reference_note(task):
    patch, pitch, held, attenuation = task
    held = min(held, 1.5)
    output = fm_chip.render(patch, pitch, attenuation, held, held + 0.15)
    return energies(np.array(output, dtype=np.float64) * 128 / 6, fm_chip.RATE)


def decibels(chip, sampled):
    """[dB or None for a band too weak to matter]"""
    floor = chip.sum() / 1000
    return [None if reference < floor else 10 * np.log10((value + 1e-9) / (reference + 1e-9))
            for reference, value in zip(chip, sampled)]


def zones_of(patch, design):
    """The samples of a design: [(highest frequency, chip samples a period, seconds held, values a period)]"""
    rate = 8053975 / 144
    return [(highest, period, fm_samples.render(patch, chip_samples, int(hold * rate), period))
            for highest, chip_samples, hold, period in design]


def references(pool, patches, numbers, notes):
    """{patch number: [(pitch, held, attenuation, the chip's energies)]}"""
    tasks = [(number, note) for number in numbers for note in chosen(notes.get(number))]
    results = pool.map(reference_note, [(patches[number], *note) for number, note in tasks], chunksize=1)
    found = {}
    for (number, note), energy in zip(tasks, results):
        found.setdefault(number, []).append((*note, energy))
    return found


def text_of(errors):
    return " ".join("    -" if error is None else f"{error:+5.1f}" for error in errors)


def arguments_of(description):
    parser = argparse.ArgumentParser(description=description)
    parser.add_argument("patches", nargs="*", help="patch numbers in hex (those the instruments name by default)")
    parser.add_argument("--assets", type=Path, default=HERE.parents[1] / "assets")
    parser.add_argument("--logs", type=Path, default=HERE.parents[1] / "build" / "sound" / "events")
    parser.add_argument("--jobs", type=int, default=16)
    return parser


def main():
    parser = arguments_of(__doc__.split("\n")[1])
    parser.add_argument("--design", default="100000:220:0.25:128", help="highest Hz:chip samples a period:seconds held,...")
    arguments = parser.parse_args()
    patches, named = read_patches(arguments.assets)
    numbers = [int(number, 16) for number in arguments.patches] or named
    notes = read_notes(arguments.logs)
    design = [tuple(float(value) for value in zone.split(":")) for zone in arguments.design.split(",")]
    design = [(highest, int(chip_samples), hold, int(period)) for highest, chip_samples, hold, period in design]
    print("patch  " + " ".join(f"{low:>5}" for low in BANDS[:-1]) + "   worst  notes")
    with ProcessPoolExecutor(max_workers=arguments.jobs) as pool:
        found = references(pool, patches, numbers, notes)
        tasks = [(patches[number], found[number], zones_of(patches[number], design)) for number in numbers]
        for number, (chip, sampled) in zip(numbers, pool.map(measure, tasks)):
            errors = decibels(chip, sampled)
            worst = max(abs(error) for error in errors if error is not None)
            print(f"{number:02X}     {text_of(errors)}   {worst:5.1f}  {len(notes.get(number, []))}")


if __name__ == "__main__":
    main()
