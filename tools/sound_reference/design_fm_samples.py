"""
Name:        design_fm_samples.py
Description: finds, a patch at a time, the smallest samples (tools/fm_samples.py) within --limit dB of the chip in
             every band (compare_fm_samples.py), and writes them to tools/fm_designs.json for the asset tool
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

license:BSD-3-Clause

A design is one to three samples by pitch: each its highest frequency, the reference note (chip samples a period),
the seconds of its modulators' envelopes and the values a period. When none is within the limit, the closest one (the
cheapest within 0.3 dB of it) is taken. Needs numpy.

  python tools/sound_reference/design_fm_samples.py --assets DIR --logs DIR [--write]
"""
import json
from concurrent.futures import ProcessPoolExecutor

import compare_fm_samples as compare
import fm_chip

HOLDS = (0.03, 0.06, 0.12, 0.25, 0.5, 1.0)
PERIODS = (64, 128, 256, 512)
DESIGNS = compare.HERE.parent / "fm_designs.json"


def frequencies(notes):
    return sorted(fm_chip.frequency(note[0]) for note in compare.chosen(notes, 32))


def size(design):
    """The bytes of a design's samples"""
    rate = 8053975 / 144
    total = 0
    for _, chip_samples, hold, period in design:
        cycle = 2 * chip_samples
        held = (int(hold * rate) + cycle - 1) // cycle * cycle
        total += held // chip_samples * period + 2 * period
    return total


def candidates(notes, count):
    """The designs of 'count' samples: the splits at even parts of the notes, one hold and period for all"""
    found = frequencies(notes)
    designs = []
    edges = [0] + [len(found) * part // count for part in range(1, count)] + [len(found)]
    groups = [found[low:high] for low, high in zip(edges, edges[1:])]
    splits = [(a[-1] * b[0]) ** 0.5 for a, b in zip(groups, groups[1:])] + [100000.0]
    for factor in (0.5, 0.7, 1.0, 1.4, 2.0):
        for hold in HOLDS:
            for period in PERIODS:
                design = [(highest, max(8, round(fm_chip.RATE / (group[len(group) // 2] * factor))), hold, period)
                          for highest, group in zip(splits, groups)]
                if size(design) <= 64 * 1024:
                    designs.append(design)
    return designs


def worst(errors):
    return max((abs(error) for error in errors if error is not None), default=0.0)


def main():
    parser = compare.arguments_of(__doc__.split("\n")[1])
    parser.add_argument("--limit", type=float, default=1.5)
    parser.add_argument("--write", action="store_true", help="write tools/fm_designs.json")
    arguments = parser.parse_args()
    patches, named = compare.read_patches(arguments.assets)
    numbers = [int(number, 16) for number in arguments.patches] or named
    notes = compare.read_notes(arguments.logs)
    chosen, total = {}, 0
    with ProcessPoolExecutor(max_workers=arguments.jobs) as pool:
        found = compare.references(pool, patches, numbers, notes)
        left = list(numbers)
        tried = {number: [] for number in numbers}
        for count in (1, 2, 3):
            tasks = [(number, design) for number in left for design in candidates(notes.get(number), count)]
            results = pool.map(measure_design, [(patches[number], found[number], design) for number, design in tasks],
                               chunksize=1)
            for (number, design), errors in zip(tasks, results):
                tried[number].append((worst(errors), size(design), design, errors))
            for number in list(left):
                within = [entry for entry in tried[number] if entry[0] <= arguments.limit]
                if within:
                    chosen[number] = min(within, key=lambda entry: entry[1])
                    left.remove(number)
            print(f"{len(left)} patches over {arguments.limit} dB with {count} samples", flush=True)
        for number in left:
            best = min(entry[0] for entry in tried[number])
            chosen[number] = min((entry for entry in tried[number] if entry[0] <= best + 0.3), key=lambda e: e[1])
    print("patch samples  bytes  " + " ".join(f"{low:>5}" for low in compare.BANDS[:-1]) + "   notes")
    for number in numbers:
        error, bytes_, design, errors = chosen[number]
        total += bytes_
        print(f"{number:02X}    {len(design)}      {bytes_:6}  {compare.text_of(errors)}   {len(notes.get(number, []))}"
              + ("   OVER" if error > arguments.limit else ""))
    print(f"{total} bytes, {len(left)} patches over {arguments.limit} dB")
    if arguments.write and not arguments.patches:
        table = {f"{number:02X}": [[round(min(h, 100000)), c, hold, period] for h, c, hold, period in chosen[number][2]]
                 for number in numbers}
        DESIGNS.write_text(json.dumps(table, indent=1) + "\n", encoding="ascii", newline="\n")


def measure_design(task):
    patch, notes, design = task
    return compare.decibels(*compare.measure((patch, notes, compare.zones_of(patch, design))))


if __name__ == "__main__":
    main()
