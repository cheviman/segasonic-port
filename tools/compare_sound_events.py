"""
Name:        compare_sound_events.py
Description: compares the sound layer's events of two builds: the game's and the reference comparison's (timed)
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

license:BSD-3-Clause

Runs both headless games over scenarios of tests/controls with SONIC_SOUND_EVENTS (sound/events_log.h), or reads two
logs written before, and says whether they are the same events in the same order with the same values, and how far
apart in time.

  py tools/compare_sound_events.py --timed BIN_TIMED --game BIN_GAME [NAME ...] [--jobs N]
  py tools/compare_sound_events.py --logs TIMED.txt GAME.txt
BIN_...: the build's sonic_game_headless (the one of -DSONIC_SOUND_TIMED=ON and the default one). The logs stay in
build/sound/events/NAME.timed.txt and NAME.game.txt.

The verdict is on what is heard. A sampled note is (sample, pitch, level, pan) from its note on; a synthesizer one,
(pitch, patch, level, sides) from its note on. Each build's notes of one such value are paired in the order they
occur, without the voice: two samples that end together free their voices in either order, and the next notes go to
other voices. The exit status is 1 when a note has no pair, or two of a pair start more than --apart ms apart. How
much longer one lasts, and the events voice by voice, are information.
"""
import argparse
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CYCLES = 16107950    # a second of the logs' times


def read_log(path):
    """([(frame, tick, time, event and arguments)], (ticks, passes))"""
    events, totals = [], (0, 0)
    with open(path, encoding="ascii") as lines:
        for line in lines:
            words = line.split()
            if words[0] == "#":
                totals = (int(words[2]), int(words[4]))
            else:
                events.append((int(words[0]), int(words[1]), int(words[2]), " ".join(words[3:])))
    return events, totals


def notes_of(events):
    """{what is heard: [[start, end or None]]} of the notes of one log"""
    heard, building, sounding = {}, {}, {}
    for _, _, time, text in events:
        name, *values = text.split()
        if not values:
            continue
        voice = ("synth" if name.startswith("synth") else "sampled", values[0])
        if name == "sampled_load":
            building[voice] = {"sample": values[1]}
        elif name in ("sampled_pitch", "sampled_level", "sampled_pan") and voice in building:
            building[voice][name] = values[1]
        elif name == "sampled_note_on" and voice in building:
            made = building.pop(voice)
            key = ("sample", made["sample"], made.get("sampled_pitch"), made.get("sampled_level"),
                   made.get("sampled_pan"))
            sounding[voice] = [time, None]
            heard.setdefault(key, []).append(sounding[voice])
        elif name == "synth_note_on":
            sounding[voice] = [time, None]
            heard.setdefault(("synth", *values[1:]), []).append(sounding[voice])
        elif name in ("sampled_note_off", "sampled_cut", "sample_end", "synth_note_off", "synth_pedal_off"):
            if voice in sounding:
                sounding.pop(voice)[1] = time
    return heard


def milliseconds(cycles):
    return cycles * 1000 / CYCLES


def spread(values):
    """'median / 99% / max' of the values"""
    ordered = sorted(values) or [0]
    return " / ".join(f"{ordered[index]:.1f}" for index in (len(ordered) // 2, len(ordered) * 99 // 100, -1))


def compare(name, timed_path, game_path, apart):
    """(the report's lines, the same notes are heard)"""
    (timed, timed_totals), (game, game_totals) = read_log(timed_path), read_log(game_path)
    # (the runs end at a frame, and one build's music is a little ahead: the last half second is left out)
    end = min(timed[-1][2] if timed else 0, game[-1][2] if game else 0) - CYCLES // 2
    a, b = notes_of(timed), notes_of(game)
    total, lost, starts, lengths = 0, [], [], []
    for key in set(a) | set(b):
        x = [note for note in a.get(key, []) if note[0] < end]
        y = [note for note in b.get(key, []) if note[0] < end]
        total += max(len(x), len(y))
        if len(x) != len(y):
            lost.append((key, len(x), len(y)))
        for p, q in zip(x, y):
            starts.append(milliseconds(abs(p[0] - q[0])))
            if p[1] is not None and q[1] is not None:
                lengths.append(milliseconds(abs((p[1] - p[0]) - (q[1] - q[0]))))
    unpaired = sum(abs(x - y) for _, x, y in lost)
    late = sum(value > apart for value in starts)
    same = not unpaired and not late
    report = [f"{name}: {total} notes, {unpaired} unpaired, {late} more than {apart:g} ms apart: "
              + ("the same" if same else "DIFFERENT"),
              f"    starts apart, median / 99% / max ms: {spread(starts)}",
              f"    lengths apart, the same: {spread(lengths)}"]
    for key, x, y in sorted(lost, key=str)[:6]:
        report.append(f"    {' '.join(str(part) for part in key)}: {x} timed, {y} game")
    voices_a, voices_b = ([text for *_, text in events if not text.startswith("synth_retune")]
                          for events in (timed, game))
    at = next((index for index, (x, y) in enumerate(zip(voices_a, voices_b)) if x != y), None)
    report.append("    voice by voice: " + ("the same events in the same order" if at is None
                                             else f"the same up to event {at} ({voices_a[at]} / {voices_b[at]})"))
    for label, (ticks, passes) in (("timed", timed_totals), ("game", game_totals)):
        if ticks:
            report.append(f"    {label:5} {ticks} ticks, {passes} passes: {passes / ticks:.2f} a tick")
    return report, same


def run(binary, script, log, scratch):
    log.unlink(missing_ok=True)
    result = subprocess.run([str(binary), "--script", str(script), "--sound-hashes", str(scratch)],
                            env={**os.environ, "SONIC_SOUND_EVENTS": str(log)}, capture_output=True, text=True)
    scratch.unlink(missing_ok=True)
    if result.returncode or not log.exists():
        raise SystemExit(f"{binary} {script.name}: {(result.stderr.strip().splitlines() or ['no events written'])[-1]}")


def main():
    parser = argparse.ArgumentParser(description="Compares the sound layer's events of two builds.")
    parser.add_argument("names", nargs="*", help="scenarios of tests/controls (all of them by default)")
    parser.add_argument("--timed", type=Path, help="the headless game built with SONIC_SOUND_TIMED")
    parser.add_argument("--game", type=Path, help="the headless game as built by default")
    parser.add_argument("--logs", type=Path, nargs=2, metavar=("TIMED", "GAME"), help="two logs already written")
    parser.add_argument("--jobs", type=int, default=8, help="scenarios at once")
    parser.add_argument("--apart", type=float, default=150.0, help="how far apart two notes of a pair may start, ms")
    arguments = parser.parse_args()
    if arguments.logs:
        report, same = compare(arguments.logs[1].stem, *arguments.logs, arguments.apart)
        print("\n".join(report))
        sys.exit(not same)
    if not arguments.timed or not arguments.game:
        parser.error("--timed and --game, or --logs")
    out = ROOT / "build" / "sound" / "events"
    out.mkdir(parents=True, exist_ok=True)
    names = arguments.names or sorted(path.stem for path in (ROOT / "tests" / "controls").glob("*.txt"))

    def one(name):
        logs = []
        for label, binary in (("timed", arguments.timed), ("game", arguments.game)):
            logs.append(out / f"{name}.{label}.txt")
            run(binary.resolve(), ROOT / "tests" / "controls" / f"{name}.txt", logs[-1], out / f"{name}.{label}.hashes")
        return compare(name, *logs, arguments.apart)

    failed = 0
    with ThreadPoolExecutor(max_workers=arguments.jobs) as pool:
        for report, same in pool.map(one, names):
            failed += not same
            print("\n".join(report), flush=True)
    print(f"{len(names) - failed} of {len(names)} scenarios with the same notes")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
