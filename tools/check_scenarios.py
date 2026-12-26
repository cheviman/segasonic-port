"""
Name:        check_scenarios.py
Description: plays the control scripts and compares the game's state, picture and sound, frame by frame, with the reference
Version:     1.0.0
Created:     24-12-2026
Modified:    26-12-2026
Author:      Sebastian Toyos

Usage: python tools/check_scenarios.py [NAME ...] [--jobs N] [--bin DIR] [--runner COMMAND] [--no-state] [--save]
       python tools/check_scenarios.py --original [NAME ...] [--jobs N] [--bin DIR]
  NAME       scripts of tests/controls (file names without .txt); all of them by default
  --jobs N   run N at a time (half the processors by default)
  --bin DIR  the folder of sonic_game_headless (build/bin by default)
  --runner   what runs it, for another processor's build: --runner qemu-ppc
  --no-state the picture and the sound only: the state's numbers are a 64-bit little-endian host's
  --save     write what the game does now as the reference: only after a change of the game that is meant
  --original plays the scripts on the original program too (s32ref: MAME's V60, Z80 and System 32 video; ROM set in rom/)
             and says the frames whose picture is not the original's: there are none (docs/details.md).
             The original takes the same scripts by address, tools/reference/controls

tests/reference.txt has one line a script: its frames, and a SHA-256 of each list of numbers the headless game writes, one
a frame: the state by its members' names (--state-hashes), the picture (--video-hashes) and the sound's samples
(--sound-hashes). It was written by the game that was identical to the original in the 98 scripts, in step with it
(docs/details.md). The lists stay in build/check/NAME.*, and those of --save in build/reference/NAME.*: with them there, a
difference is told by its first frame.
"""
import argparse
import hashlib
import os
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONTROLS = ROOT / "tests" / "controls"
ORIGINAL_CONTROLS = ROOT / "tools" / "reference" / "controls"
REFERENCE = ROOT / "tests" / "reference.txt"
KEPT = ROOT / "build" / "reference"
OUT = ROOT / "build" / "check"
KINDS = ("state", "video", "sound")


def lines_of(path):
    return path.read_bytes().replace(b"\r\n", b"\n") if path.exists() else b""


def program(folder, name):
    found = next((path for path in (folder / f"{name}.exe", folder / name) if path.exists()), None)
    if found is None:
        raise SystemExit(f"{folder}: no {name}; build it first")
    return found


def play(name, options):
    """[frames, state, video, sound] of a script, or what went wrong."""
    folder = KEPT if options.save else OUT
    lists = {kind: folder / f"{name}.{kind}" for kind in KINDS}
    for path in lists.values():
        path.unlink(missing_ok=True)
    command = options.runner.split() + [str(program(options.bin, "sonic_game_headless")), "--script", str(CONTROLS / f"{name}.txt")]
    for kind, path in lists.items():
        if kind != "state" or not options.no_state:
            command += [f"--{kind}-hashes", str(path)]
    result = subprocess.run(command, capture_output=True, text=True, stdin=subprocess.DEVNULL)
    if result.returncode:
        return f"the game ended with {result.returncode}: {result.stderr.strip()[-200:]}"
    written = {kind: lines_of(path) for kind, path in lists.items()}
    return [str(written["video"].count(b"\n"))] + [hashlib.sha256(written[kind]).hexdigest() for kind in KINDS]


def against_original(name, options):
    """[frames, the ones whose picture is not the original's] of a script, or what went wrong."""
    lists = [OUT / f"{name}.{which}.picture" for which in ("game", "original")]
    commands = [[str(program(options.bin, "sonic_game_headless")), "--script", str(CONTROLS / f"{name}.txt")],
                [str(program(options.bin, "s32ref")), "--script", str(ORIGINAL_CONTROLS / f"{name}.txt"),
                 "--rom", str(ROOT / "rom")]]
    for command, path in zip(commands, lists):
        path.unlink(missing_ok=True)
        result = subprocess.run(command + ["--video-hashes", str(path)], capture_output=True, text=True,
                                errors="replace", stdin=subprocess.DEVNULL)
        if result.returncode or not path.exists():
            return f"{Path(command[0]).stem} ended with {result.returncode}: {result.stderr.strip()[-200:]}"
    game, original = (lines_of(path).splitlines() for path in lists)
    apart = [number for number, (a, b) in enumerate(zip(game, original)) if a != b]
    return [len(game), apart if len(game) == len(original) else [*apart, min(len(game), len(original))]]


def check_original(names, options):
    start, frames, apart = time.time(), 0, 0
    with ThreadPoolExecutor(options.jobs) as pool:
        for name, found in zip(names, pool.map(lambda name: against_original(name, options), names)):
            if isinstance(found, str):
                print(f"{name}: {found}")
                apart += 1
                continue
            frames += found[0]
            if found[1]:
                apart += 1
                print(f"{name}: {len(found[1])} of {found[0]} frames are not the original's, from frame {found[1][0]}")
    print(f"{len(names) - apart} of {len(names)} scripts with the original's picture, {frames} frames, "
          f"{time.time() - start:.0f} s")
    return 1 if apart else 0


def first_difference(name, kind):
    """The first frame a list differs in from the one --save kept, if it is there."""
    kept, now = lines_of(KEPT / f"{name}.{kind}").splitlines(), lines_of(OUT / f"{name}.{kind}").splitlines()
    if not kept:
        return kind
    frame = next((number for number, (a, b) in enumerate(zip(kept, now)) if a != b), min(len(kept), len(now)))
    return f"{kind} from frame {frame}"


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[2])
    parser.add_argument("names", nargs="*")
    parser.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    parser.add_argument("--bin", type=Path, default=ROOT / "build" / "bin")
    parser.add_argument("--runner", default="")
    parser.add_argument("--no-state", action="store_true")
    parser.add_argument("--save", action="store_true")
    parser.add_argument("--original", action="store_true")
    options = parser.parse_args()
    options.bin = options.bin.resolve()
    if options.save and options.no_state:
        parser.error("--save writes the state too")
    (KEPT if options.save else OUT).mkdir(parents=True, exist_ok=True)
    reference = {}
    if REFERENCE.exists():
        for line in REFERENCE.read_text(encoding="ascii").splitlines():
            if line and not line.startswith("#"):
                name, *values = line.split()
                reference[name] = values
    names = options.names or sorted(path.stem for path in CONTROLS.glob("*.txt"))
    if options.original:
        return check_original(names, options)
    # the longest first: the last ones to end are then short
    order = sorted(names, key=lambda name: -int(reference.get(name, ["0"])[0]))
    start = time.time()
    with ThreadPoolExecutor(options.jobs) as pool:
        found = dict(zip(order, pool.map(lambda name: play(name, options), order)))
        # a state's number that by chance is a table's address this time is told as a pointer to it: a second run, with
        # the tables elsewhere, tells that from a real difference
        again = [name for name in order if not options.save and not options.no_state and name in reference
                 and not isinstance(found[name], str) and found[name] != reference[name]
                 and [found[name][0], *found[name][2:]] == [reference[name][0], *reference[name][2:]]]
        for name, second in zip(again, pool.map(lambda name: play(name, options), again)):
            print(f"{name}: the state differed; played again, it {'does not' if second == reference[name] else 'does'}")
            found[name] = second
    bad = 0
    for name in names:
        now, saved = found[name], reference.get(name)
        if isinstance(now, str):
            bad += 1
            print(f"{name}: {now}")
        elif options.save:
            reference[name] = now
        elif saved is None:
            bad += 1
            print(f"{name}: not in {REFERENCE.name}")
        else:
            wrong = [first_difference(name, kind) for kind, a, b in zip(KINDS, now[1:], saved[1:])
                     if a != b and not (kind == "state" and options.no_state)]
            if wrong or now[0] != saved[0]:
                bad += 1
                print(f"{name}: {', '.join(wrong) or 'as far as it goes, the same'}; {now[0]} of {saved[0]} frames")
    if options.save and not bad:
        text = ["# script frames state picture sound: tools/check_scenarios.py --save writes it"]
        text += [" ".join([name] + values) for name, values in sorted(reference.items())]
        REFERENCE.write_text("\n".join(text) + "\n", encoding="ascii", newline="\n")
    frames = sum(int(now[0]) for now in found.values() if not isinstance(now, str))
    print(f"{len(names) - bad} of {len(names)} scripts {'written' if options.save else 'identical'}, "
          f"{frames} frames, {time.time() - start:.0f} s")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
