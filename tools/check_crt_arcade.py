"""
Name:        check_crt_arcade.py
Description: checks CRT ARCADE as the GPU draws it: its light, its beam and no bands at every height of the picture
Version:     0.1.0
Created:     25-12-2026
Modified:    25-12-2026
Author:      Sebastian Toyos

Usage: python tools/check_crt_arcade.py PROGRAM [--renderer NAME] [--every LINES]
  PROGRAM     arcade_check, built with: cmake --build build/cmake --config Release --target arcade_check
  --renderer  SDL's opengl (at first) or opengles2
  --every     the step between the heights, 448 to 2160 lines (8; the usual screens' are always there)

arcade_check (tools/crt_check/arcade_check.c) links the window port's gl_present.c and reads back what it draws, so
this needs a GPU. outrunners-port's tool. Flat white and four greys at each height, in the picture's middle and, from three lines a game row,
at its side with the glass bent. Exits 1 if anything is over its limit:

The heights a TV or a console's output makes larger (TV) are measured as it shows them, for their bands alone.

- a band, any wave slower than the game's rows: 1% of the mean light, or half a step of the screen's 8 bits on that
  grey where that is more (check_crt.py's limit);
- too dark: from three lines a row, less light than LEAST_LIGHT, of what the same grey gives with no look;
- no beam: from three lines a row, scanlines under 25% on white; from four, white's not wider than a dark grey's.
"""
import argparse
import subprocess
import sys
from collections import namedtuple
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROWS = 224
JOBS = 4
SCREENS = (448, 480, 540, 600, 672, 720, 768, 800, 896, 1080, 1120, 1200, 1440, 2160)
# What MAME 0.261's crt-geom-deluxe leaves of these greys, worked out from its formulas: no darker than that
LEAST_LIGHT = {255: 0.65, 192: 0.62, 128: 0.56, 64: 0.41}
CURVE = "0.25"
TV = ("720:1080", "720:1080:c", "720:2160", "720:2160:c", "1080:2160", "1080:2160:c")

Measure = namedtuple("Measure", "height grey light band band_waves scanlines wide")


def measures(program, renderer, side, heights):
    def run(part):
        done = subprocess.run([program, renderer, CURVE, str(int(side)), *map(str, part)], capture_output=True, text=True)
        if done.returncode:
            sys.exit(f"{program}: {done.returncode}: {done.stderr.strip()}")
        return [Measure(*(float(field) if "." in field else int(field) for field in line.split()))
                for line in done.stdout.splitlines()]

    parts = [heights[at::4 * JOBS] for at in range(min(len(heights), 4 * JOBS))]
    with ThreadPoolExecutor(JOBS) as pool:
        return sorted(one for part in pool.map(run, parts) for one in part)


def band_limit(one):
    return max(1.0, 100.0 * 2.2 * 0.5 / one.grey)


def check(name, found):
    wide = {(one.height, one.grey): one.wide for one in found}
    failures = {
        "bands": [one for one in found if one.band > band_limit(one)],
        "too dark": [one for one in found if one.height >= 3 * ROWS and one.light < LEAST_LIGHT.get(one.grey, 0.0)],
        "no beam": [one for one in found if one.height >= 3 * ROWS and one.grey == 255
                    and (one.scanlines < 25.0 or (one.height >= 4 * ROWS and one.wide <= wide[one.height, 64]))],
    }
    print(name)
    worst = max(found, key=lambda one: one.band / band_limit(one))
    print(f"  the worst band {worst.band:.2f}% (limit {band_limit(worst):.2f}%), {worst.band_waves} down the picture: "
          f"{worst.height} lines, grey {worst.grey}")
    for what, of_it in failures.items():
        if of_it:
            print(f"  {what}: {len({one.height for one in of_it})} heights, the first {of_it[0]}")
    for height in SCREENS:
        of_height = sorted((one for one in found if one.height == height), key=lambda one: one.grey)
        if of_height:
            print(f"  {height:5} lines: light " + " ".join(f"{one.light:.2f}" for one in of_height)
                  + "   wide " + " ".join(f"{one.wide:.2f}" for one in of_height)
                  + f"   white's scanlines {of_height[-1].scanlines:.0f}%")
    return not any(failures.values())


def main():
    options = argparse.ArgumentParser(description="CRT ARCADE's light, beam and bands")
    options.add_argument("program", type=lambda name: Path(name).resolve())
    options.add_argument("--renderer", default="opengl")
    options.add_argument("--every", type=int, default=8)
    asked = options.parse_args()
    heights = sorted({*range(2 * ROWS, 2161, asked.every), *SCREENS})
    print("greys 32, 64, 128, 192 and 255")
    right = check("the middle", measures(asked.program, asked.renderer, False, heights))
    bent = [height for height in heights if height >= 3 * ROWS]
    right = check("the side, the glass bent", measures(asked.program, asked.renderer, True, bent)) and right
    for case in TV:
        of_case = measures(asked.program, asked.renderer, False, [case])
        worst = max(of_case, key=lambda one: one.band / band_limit(one))
        print(f"  a TV's {case}: the worst band {worst.band:.2f}% (limit {band_limit(worst):.2f}%), grey {worst.grey}")
        right = right and worst.band <= band_limit(worst)
    print("passes" if right else "FAILS")
    sys.exit(0 if right else 1)


if __name__ == "__main__":
    main()
