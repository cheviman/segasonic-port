"""
Name:        sound_samples_report.py
Description: which samples and patches each song, effect and voice plays, from the sound program's data (assets), what
             they take, and the same of each events log (sonic_game_headless --sound-events), checked against the data
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

license:BSD-3-Clause

  py tools/sound_samples_report.py [--assets DIR] [--logs DIR]

A file's set: its MIDI messages over the MIDI parts it starts with (templates 1 and 0, CC 20 loads another), each note
on looked up in the part's drum kit or instrument. The sizes are bytes of sample as the game has them; "16k" and "8k"
resample to that rate what plays faster than it (a sample's rate is its fastest note's).
"""
import argparse
import re
import struct
import wave
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUTPUT_RATE = 50000000 / 4 / 384


def section(text, name):
    return re.split(r"^======== ", text.split(f"======== {name} ")[1], flags=re.M)[0]


def read_data(data):
    """(templates' starts, parts in order, {program: (kind, number)}, {kit: {note: (sample, step)}})"""
    text = (data / "instruments.txt").read_text(encoding="utf-8")
    parts, starts = [], {}
    for line in section(text, "part_templates").splitlines():
        if line.startswith("template"):
            starts[int(line.split()[1])] = len(parts)
        elif line.startswith("part"):
            channel = int(re.search(r"midi_channel (\w)", line)[1], 16)
            program = re.search(r"program +(\d+)", line)
            kit = re.search(r"drums +(\d+)", line)
            parts.append({"on": " on " in line, "channel": channel,
                          "program": int(program[1]) if program else 0xF0 + int(kit[1])})
    programs = {int(number): (kind, int(value, 16)) for number, kind, value in
                re.findall(r"^program (\d+) .*\n(fm patch|sample) (\w\w)", section(text, "instruments"), re.M)}
    kits, current = {}, None
    for line in section(text, "drum_kits").splitlines():
        if line.startswith("drums"):
            current = kits.setdefault(int(line.split()[1]), {})
        match = re.match(r"note +(\d+) .*step 0x(\w+) .*sample (\w\w)\s*$", line)
        if match:
            current[int(match[1])] = (int(match[3], 16), int(match[2], 16))
    return starts, parts, programs, kits


def messages(path):
    """[(time, status, data...)] of every track of a MIDI file"""
    data = path.read_bytes()
    found, at = [], 14
    while at + 8 <= len(data):
        end = at + 8 + struct.unpack_from(">I", data, at + 4)[0]
        at += 8
        time, status = 0, 0

        def number():
            nonlocal at
            value = 0
            while True:
                byte = data[at]
                at += 1
                value = value << 7 | byte & 0x7F
                if byte < 0x80:
                    return value
        while at < end:
            time += number()
            if data[at] >= 0x80:
                status = data[at]
                at += 1
            if status == 0xFF:
                at += 1
                length = number()
                at += length
            elif status in (0xF0, 0xF7):
                length = number()
                at += length
            else:
                count = 1 if status >> 4 in (0xC, 0xD) else 2
                found.append((time, status, *data[at:at + count]))
                at += count
    return sorted(found, key=lambda message: message[0])


def played(path, tables):
    """({sample: its fastest step}, {patch})"""
    starts, table, programs, kits = tables
    parts = [dict(part) for part in table[starts[1]:starts[1] + 8] + table[starts[0]:starts[0] + 5]]
    samples, patches = {}, set()
    for _, status, *values in messages(path):
        for index, part in enumerate(parts):
            if not part["on"] or part["channel"] != status & 0xF:
                continue
            if status >> 4 == 0xC:
                part["program"] = values[0]
            elif status >> 4 == 0xB and values[0] == 0x20 and values[1] in starts:
                loaded = table[starts[values[1]]:starts[values[1]] + 8]
                parts[:len(loaded)] = [dict(each) for each in loaded]
            elif status >> 4 == 9 and values[1]:
                if part["program"] >= 0xF0:
                    sample, step = kits.get(part["program"] - 0xF0, {}).get(values[0], (None, 0))
                    if sample is not None:
                        samples[sample] = max(step, samples.get(sample, 0))
                else:
                    kind, number = programs.get(part["program"], (None, 0))
                    if kind == "sample":
                        samples[number] = max(0x800, samples.get(number, 0))    # (its pitch follows the note)
                    elif kind:
                        patches.add(number)
    return samples, patches


def playlists(data):
    """{playlist: its songs' files}, {(group, number): the sound's name}"""
    text = (data / "commands.txt").read_text(encoding="utf-8")
    songs = {}
    records = [match or "stop" for match in re.findall(r"^record flags \S+ +(?:sequence (\w+))?", section(
        text, "song_records"), re.M)]
    for first, last, offset in re.findall(r"^songs? 0x(\w\w)(?:-0x(\w\w))? .*?# song_records(?:\+0x(\w+))?",
                                          section(text, "songs"), re.M):
        for number in range(int(first, 16), int(last or first, 16) + 1):
            index = int(offset or "0", 16) // 4
            songs[number] = records[index] if index < len(records) else "stop"
    lists = {}
    for name in re.findall(r"^======== (\S*playlist\S*) \(.*z80_playlists", text, re.M):
        body = section(text, name)
        numbers = [int(value, 16) for value in re.findall(r"(?:first|^song) 0x(\w\w)", body, re.M)]
        lists[name] = sorted({songs[number] for number in numbers if songs.get(number, "stop") != "stop"})
    names = {}
    for group, body in re.findall(r"^list 0x(\w\w) .*\n((?:  0x.*\n)+)", text, re.M):
        for number, name in re.findall(r"0x(\w\w) +0x\w+ +# (\w+)", body):
            names[(int(group, 16), int(number, 16))] = name
    return lists, names


def read_log(path):
    requests, samples, patches, voices = set(), {}, set(), {}
    for line in path.read_text(encoding="ascii").splitlines():
        words = line.split()
        if words[0] == "#":
            continue
        name, values = words[3], [int(word, 16) for word in words[4:]]
        if name == "request":
            requests.add((values[0], values[1]))
        elif name == "sampled_load":
            voices[values[0]] = values[1]
            samples[values[1]] = max(samples.get(values[1], 0), 0)
        elif name in ("sampled_pitch", "sampled_retune") and values[0] in voices:
            samples[voices[values[0]]] = max(samples[voices[values[0]]], values[1])
        elif name == "synth_note_on":
            patches.add(values[2])
    return requests, samples, patches


class Sizes:
    def __init__(self, sound):
        self.samples = {}
        for path in (sound / "samples").glob("sample_*.wav"):
            with wave.open(str(path)) as read:
                self.samples[int(path.stem[7:], 16)] = read.getnframes()
        self.patches = {}
        for path in (sound / "synth").glob("patch_*.wav"):
            number = int(path.stem[6:8], 16)
            self.patches[number] = self.patches.get(number, 0) + path.stat().st_size - 112

    def row(self, label, samples, patches):
        def at(rate):
            total = 0.0
            for sample, step in samples.items():
                played_at = OUTPUT_RATE * step / 2048
                total += self.samples.get(sample, 0) * (min(1.0, rate / played_at) if rate and played_at else 1.0)
            return total / 1024
        synth = sum(self.patches.get(patch, 0) for patch in patches) / 1024
        return (f"{label:34} {len(samples):4} {len(patches):3}  {at(0):7.0f} {at(16000):7.0f} {at(8000):7.0f} "
                f"{synth:6.0f}")


def merge(sets):
    samples, patches = {}, set()
    for more, others in sets:
        for sample, step in more.items():
            samples[sample] = max(step, samples.get(sample, 0))
        patches |= others
    return samples, patches


def main():
    parser = argparse.ArgumentParser(description="The samples and patches the sounds play, and their sizes.")
    parser.add_argument("--assets", type=Path, default=ROOT / "assets")
    parser.add_argument("--logs", type=Path, default=ROOT / "build" / "sound" / "events")
    parser.add_argument("--suffix", default=".game.txt", help="which logs of --logs")
    arguments = parser.parse_args()
    sound = arguments.assets / "sound"
    tables = read_data(sound / "data")
    sizes = Sizes(sound)
    files = {path.stem: played(path, tables) for folder in ("music", "effects", "voices")
             for path in sorted((sound / "data" / folder).glob("*.mid"))}
    lists, names = playlists(sound / "data")
    head = f"{'':34} {'smp':>4} {'fm':>3}  {'KB':>7} {'KB 16k':>7} {'KB 8k':>7} {'synth':>6}"
    print("Music, by playlist (the data)\n" + head)
    for name, songs in lists.items():
        if songs and not name.startswith(("unplayed", "unlisted")):
            print(sizes.row(name, *merge(files[song] for song in songs if song in files)))
    print("Effects and voices (the data)\n" + head)
    for folder in ("effects", "voices"):
        stems = [path.stem for path in (sound / "data" / folder).glob("*.mid")
                 if not path.stem.startswith(("unplayed", "unlisted", "unsent"))]
        print(sizes.row(f"all {folder} ({len(stems)})", *merge(files[stem] for stem in stems)))
    print(sizes.row("everything", *merge(files.values())))
    print("Each log: what it loaded, and what of it the data of its requests' sounds does not have\n" + head)
    for path in sorted(arguments.logs.glob("*" + arguments.suffix)):
        requests, samples, patches = read_log(path)
        expected = []
        for request in requests:
            name = names.get(request)
            expected += [files[stem] for stem in lists.get(name, [name]) if stem in files]
        known_samples, known_patches = merge(expected)
        missing = (sorted(f"{sample:02X}" for sample in set(samples) - set(known_samples)),
                   sorted(f"patch {patch:02X}" for patch in patches - known_patches))
        print(sizes.row(path.name[:-len(arguments.suffix)], samples, patches)
              + (f"   not in the data: {missing[0] + missing[1]}" if any(missing) else "   all in the data"))


if __name__ == "__main__":
    main()
