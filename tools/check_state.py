"""
Name:        check_state.py
Description: the control scenarios on the state alone: each one's hash of the state frame by frame against a
             reference's, the longest first
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

Usage:
    py tools/check_state.py [NAME...] [--jobs N] [--bin DIR|EXE] [--refs DIR] [--emulator qemu-ppc]

Runs sonic_game_headless (build/bin, or --bin) with every script of tests/controls (or the NAMEs) and compares its
--hashes with REFS/NAME/hashes.txt (build/scenarios, or --refs). Each one that differs says its first frame. With
--emulator the executable is another processor's (run through WSL on Windows, with paths relative to the
repository). Exit code 1 when any differs or does not run.
"""
import argparse
import os
import shlex
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONTROLS = ROOT / "tests" / "controls"
EXECUTABLE = "sonic_game_headless"
TIMEOUT = 900    # seconds a scenario may take (an emulated processor is far slower than the PC)


def relative(path):
    """A path as WSL takes it from the repository's root."""
    return Path(os.path.relpath(path, ROOT)).as_posix()


def run(name, executable, references, folder, emulator):
    """(name, None where the state is the reference's, else what differs)."""
    reference = references / name / "hashes.txt"
    if not reference.is_file():
        return name, f"no reference ({reference})"
    hashes = folder / f"{name}.txt"
    script = CONTROLS / f"{name}.txt"
    if emulator is None:
        command = [str(executable), "--script", str(script), "--hashes", str(hashes)]
    else:
        command = shlex.split(emulator) + [relative(executable), "--script", relative(script),
                                           "--hashes", relative(hashes)]
        if os.name == "nt":
            command = ["wsl", "-e"] + command
    try:
        done = subprocess.run(command, cwd=ROOT, capture_output=True, text=True, errors="replace", timeout=TIMEOUT)
    except (OSError, subprocess.TimeoutExpired) as error:
        return name, f"does not run: {error}"
    expected = reference.read_text().splitlines()
    got = hashes.read_text().splitlines() if hashes.is_file() else []
    difference = None
    for index, (ours, theirs) in enumerate(zip(got, expected)):
        if ours.split() != theirs.split():
            difference = f"differs first at frame {theirs.split()[0] if theirs.split() else index}"
            break
    if difference is None and len(got) != len(expected):
        difference = f"{len(got)} frames of {len(expected)}"
    if done.returncode:
        message = done.stderr.strip().splitlines()
        stopped = f"does not run: exit {done.returncode}" + (f", {message[-1]}" if message else "")
        difference = stopped if difference is None else f"{difference}; {stopped}"
    return name, difference


def main():
    parser = argparse.ArgumentParser(description="The control scenarios on the state alone")
    parser.add_argument("names", nargs="*", help="scenarios (default: all of tests/controls)")
    parser.add_argument("--jobs", type=int, default=min(16, os.cpu_count() or 1))
    parser.add_argument("--bin", type=Path, default=ROOT / "build" / "bin", help="the executable or its folder")
    parser.add_argument("--refs", type=Path, default=ROOT / "build" / "scenarios")
    parser.add_argument("--emulator", help="runs the executable, e.g. qemu-ppc")
    arguments = parser.parse_args()

    executable = arguments.bin.resolve()
    if executable.is_dir():
        executable /= EXECUTABLE + (".exe" if os.name == "nt" and arguments.emulator is None else "")
    if not executable.is_file():
        print(f"no executable at {executable}")
        return 1
    references = arguments.refs.resolve()
    names = arguments.names or [path.stem for path in CONTROLS.glob("*.txt")]
    missing = [name for name in names if not (CONTROLS / f"{name}.txt").is_file()]
    if missing or not names:
        print(f"no scenario: {', '.join(missing) or CONTROLS}")
        return 1

    def length(name):
        reference = references / name / "hashes.txt"
        return reference.stat().st_size if reference.is_file() else 0

    names = sorted(names, key=length, reverse=True)
    # (the hashes go under build/, where a path relative to the repository reaches them from WSL)
    (ROOT / "build").mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="check_state_", dir=ROOT / "build") as folder:
        with ThreadPoolExecutor(max_workers=max(1, arguments.jobs)) as pool:
            results = list(pool.map(lambda name: run(name, executable, references, Path(folder), arguments.emulator),
                                    names))
    different = [(name, what) for name, what in results if what is not None]
    for name, what in different:
        print(f"{name}: {what}")
    print(f"{len(results) - len(different)} of {len(results)} scenarios identical in state")
    return 1 if different else 0


if __name__ == "__main__":
    sys.exit(main())
