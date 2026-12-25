"""
Name:        check_gl_mixer.py
Description: plays the control scripts and compares the GPU's frames (ports/sdl/gl_mixer.c) with the CPU's, pixel by pixel
Version:     0.1.0
Created:     25-12-2026
Modified:    25-12-2026
Author:      Sebastian Toyos

Usage: python tools/check_gl_mixer.py [NAME ...] [--jobs N] [--bin DIR] [-- OPTIONS OF gl_mixer_check]
  NAME       scripts of tests/controls (file names without .txt); all of them by default
  --jobs N   run N at a time (6 by default: each keeps the GPU waiting for its frames back)
  --bin DIR  the folder of gl_mixer_check (build/bin by default; CMake's SEGASONIC_GL_CHECK builds it)
  the rest   what gl_mixer_check takes: --every N, --renderer opengles2, --wide, --cells, --part...
             (--expected, with no file: the lists of build/check, tools/check_scenarios.py's)
It says each script's frames, those that differ and those the CPU drew, and ends with 1 when any differs.
"""
import argparse
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONTROLS = ROOT / "tests" / "controls"
NUMBERS = re.compile(r"([a-z_]+) (\d+)")


def play(name, options):
    program = next(path for path in (options.bin / "gl_mixer_check.exe", options.bin / "gl_mixer_check") if path.exists())
    rest = list(options.rest)
    if "--expected" in rest:
        rest.insert(rest.index("--expected") + 1, str(ROOT / "build" / "check" / f"{name}.video"))
    command = [str(program), "--script", str(CONTROLS / f"{name}.txt")] + rest
    result = subprocess.run(command, capture_output=True, text=True, stdin=subprocess.DEVNULL)
    lines = result.stdout.splitlines()
    if not lines or not lines[-1].startswith("frames "):
        return name, None, f"ended with {result.returncode}: {result.stderr.strip()[-300:]}"
    return name, {key: int(value) for key, value in NUMBERS.findall(lines[-1])}, "\n".join(lines[:-1])


def main():
    arguments = sys.argv[1:]
    rest = arguments[arguments.index("--") + 1:] if "--" in arguments else []
    arguments = arguments[:arguments.index("--")] if "--" in arguments else arguments
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("names", nargs="*")
    parser.add_argument("--jobs", type=int, default=6)
    parser.add_argument("--bin", type=Path, default=ROOT / "build" / "bin")
    options = parser.parse_args(arguments)
    options.rest = rest
    names = options.names or sorted(path.stem for path in CONTROLS.glob("*.txt"))
    totals, failed, start = {}, [], time.time()
    with ThreadPoolExecutor(options.jobs) as pool:
        for name, counts, said in pool.map(lambda name: play(name, options), names):
            if counts is None:
                failed.append(name)
                print(f"{name}: {said}", flush=True)
                continue
            if counts["differ"]:
                failed.append(name)
            print(f"{name}: " + " ".join(f"{key} {value}" for key, value in counts.items()), flush=True)
            if said:
                print(said, flush=True)
            for key, value in counts.items():
                totals[key] = max(totals.get(key, 0), value) if key == "width" else totals.get(key, 0) + value
    print(f"{len(names)} scripts, {len(failed)} that differ or failed {failed}, {time.time() - start:.0f} s")
    print("all: " + " ".join(f"{key} {value}" for key, value in totals.items()))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
