"""
Name:        check_crt.py
Description: checks that CRT's and CRT SOFT's scanlines are even at every height of the picture, as an eye adds
             them up: no band of lines lighter or darker than the rest
Version:     0.1.0
Created:     25-12-2026
Modified:    25-12-2026
Author:      Sebastian Toyos

Usage: python tools/check_crt.py [REVISION ...] [--from LINES] [--to LINES]
  REVISION  a commit or tag whose ports/sdl/pixels.c is checked; without one, this folder's
  --from, --to  the heights, 448 to 2160 lines

The window port's own code makes the texture (crt_looks to make_crt_overlay, cut out of its pixels.c and built with
tools/crt_check/crt_check.c, which measures: its header says how). Every height, both looks, on flat white and four
greys, and 720 and 1080 lines also as a TV makes 1080 and 2160 of them, bilinear and bicubic; the screen's gamma 2.2,
and on white 2.0 and 2.4 too. Needs CMake (Windows' own on Windows: MSYS's is passed over) and a
C compiler. Exits 1 if anything is over its limit:

- a band, any wave slower than the game's rows: 1% of the mean light, about twice what an eye sees at its best, or half
  a step of the screen's 8 bits on that grey where that is more (32 of 255: 3.4%), which no texture can mend;
- scanlines that come and go: 20% of contrast in a wave of two rows or longer, 10% in one of four or longer;
- no scanlines: at three lines a row or more, and at exactly two, less than 30% of contrast in CRT, 15% in CRT SOFT.

outrunners-port's tool (its issues 89 and 93, the bands its 2.0.5 and 2.0.6 had). A flat grey is the worst case of the
texture, not a picture: look at the game as well (SEGASONIC_WINDOW_TEST).
"""
import argparse
import os
import re
import subprocess
import sys
from collections import namedtuple
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MAIN = "ports/sdl/pixels.c"
WORK = ROOT / "build" / "crt_check"
ROWS = 224
JOBS = 4
LOOKS = ("CRT", "CRT SOFT")
LEAST_SCANLINES = (30.0, 15.0)
SHOWN_HEIGHTS = (448, 480, 540, 600, 672, 720, 768, 800, 896, 1080, 1120, 1200, 1440, 2160)

# A line of crt_check's: the sizes per cent of the mean light, the waves in the picture's height
FIELDS = "height soft case grey gamma band band_waves coming coming_waves scanlines mean"
Measure = namedtuple("Measure", FIELDS)


def look_code(revision):
    """The part of the window port's pixels.c that makes the look, of a revision or of this folder."""
    if revision:
        text = subprocess.run(["git", "show", f"{revision}:{MAIN}"], cwd=ROOT, check=True, capture_output=True)
        text = text.stdout.decode("utf-8").replace("\r\n", "\n")
    else:
        text = (ROOT / MAIN).read_text(encoding="utf-8")
    found = re.search(r"^static struct crt_look\n.*?^static void make_crt_overlay\(.*?^}\n", text, re.M | re.S)
    if not found:
        sys.exit(f"{revision or MAIN}: no crt_looks to make_crt_overlay")
    return found.group(0)


def cmake():
    """The CMake to build with: on Windows the first on the PATH that is Windows' own. MSYS's (devkitPro's, first in Git
    Bash) takes a D:/ path for one inside the current folder; it has no Visual Studio among its generators."""
    if os.name != "nt":
        return "cmake"
    passed = []
    for folder in dict.fromkeys(os.get_exec_path()):
        program = Path(folder) / "cmake.exe"
        if folder and program.is_file():
            done = subprocess.run([program, "-E", "capabilities"], capture_output=True, text=True, errors="replace")
            if "Visual Studio" in done.stdout:
                return program
            passed.append(str(program))
    sys.exit("No CMake for Windows on the PATH"
             + (f" (MSYS's does not take a D:/ path: {', '.join(passed)})" if passed else ""))


def build(revision):
    folder = WORK / re.sub(r"\W", "_", revision or "here")
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "crt_look.inc").write_text(look_code(revision), encoding="utf-8", newline="\n")
    source = (ROOT / "tools" / "crt_check" / "crt_check.c").as_posix()
    (folder / "CMakeLists.txt").write_text(
        "cmake_minimum_required(VERSION 3.16)\nproject(crt_check C)\nset(CMAKE_C_STANDARD 11)\n"
        f'add_executable(crt_check "{source}")\n'
        'target_include_directories(crt_check PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")\n'
        'set_target_properties(crt_check PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<0:>")\n'
        "if(NOT MSVC)\n  target_link_libraries(crt_check PRIVATE m)\nendif()\n", encoding="utf-8")
    program = cmake()
    for command in ([program, "-S", folder, "-B", folder / "build", "-DCMAKE_BUILD_TYPE=Release"],
                    [program, "--build", folder / "build", "--config", "Release"]):
        done = subprocess.run(command, capture_output=True, text=True, errors="replace")
        if done.returncode:
            sys.exit(done.stdout + done.stderr)
    return next(path for path in (folder / "build").glob("crt_check*") if path.suffix in ("", ".exe") and path.is_file())


def measures(program, first, last):
    def run(heights):
        done = subprocess.run([program, str(heights[0]), str(heights[-1])], check=True, capture_output=True, text=True)
        return [Measure(*(field if name == "case" else float(field) if "." in field else int(field)
                          for name, field in zip(Measure._fields, line.split()))) for line in done.stdout.splitlines()]

    heights = range(first, last + 1)
    with ThreadPoolExecutor(JOBS) as pool:    # (small parts, in order: the tall pictures take the longest)
        return [one for part in pool.map(run, [heights[at:at + 24] for at in range(0, len(heights), 24)]) for one in part]


def band_limit(one):
    return max(1.0, 100.0 * one.gamma * 0.5 / one.grey)


def coming_limit(one):
    """Of the scanlines' own contrast, by how many rows its wave is long; none under two rows."""
    if one.case != "itself" or one.grey != 255 or not one.coming_waves or ROWS / one.coming_waves < 2:
        return float("inf")
    return 10.0 if ROWS / one.coming_waves >= 4 else 20.0


def scanlines_missing(one):
    return (one.case == "itself" and one.grey == 255 and one.gamma == 2.2
            and (one.height >= 3 * ROWS or one.height == 2 * ROWS) and one.scanlines < LEAST_SCANLINES[one.soft])


def where(one):
    screen = "" if one.case == "itself" else f" as {one.case}"
    return f"{one.height} lines{screen}, grey {one.grey}, gamma {one.gamma}"


def check(revision, first, last):
    found = measures(build(revision), first, last)
    failed = False
    print(f"{revision or 'this folder'}: {first} to {last} lines")
    for soft, look in enumerate(LOOKS):
        of_look = [one for one in found if one.soft == soft]
        bands = [one for one in of_look if one.band > band_limit(one)]
        coming = [one for one in of_look if one.coming > coming_limit(one)]
        missing = [one for one in of_look if scanlines_missing(one)]
        print(f"  {look}")
        worst = max(of_look, key=lambda one: one.band / band_limit(one))
        print(f"    bands: {len({one.height for one in bands})} heights over the limit; the worst {worst.band:.2f}% "
              f"(limit {band_limit(worst):.2f}%), {worst.band_waves} down the picture: {where(worst)}")
        judged = [one for one in of_look if coming_limit(one) != float("inf")]
        if judged:
            worst = max(judged, key=lambda one: one.coming / coming_limit(one))
            print(f"    scanlines that come and go: {len({one.height for one in coming})} heights over the limit; the "
                  f"worst {worst.coming:.1f}% (limit {coming_limit(worst):.0f}%), {worst.coming_waves} down the picture: "
                  f"{where(worst)}")
        if missing:
            print(f"    no scanlines: {len(missing)} heights, {missing[0].height} lines the first")
        for one in of_look:
            if one.case == "itself" and one.grey == 255 and one.gamma == 2.2 and one.height in SHOWN_HEIGHTS:
                print(f"    {one.height:5} lines: band {one.band:5.2f}% ({one.band_waves:3}), come and go "
                      f"{one.coming:4.1f}% ({one.coming_waves:3}), scanlines {one.scanlines:4.1f}%, light {one.mean:.3f}")
        for case in dict.fromkeys(one.case for one in of_look if one.case != "itself"):
            for height in (720, 1080):
                at = [one for one in of_look if one.case == case and one.height == height]
                if at:
                    worst = max(at, key=lambda one: one.band / band_limit(one))
                    print(f"    {height:5} lines as {case}: band {worst.band:.2f}% ({worst.band_waves})")
        failed = failed or bool(bands or coming or missing)
    print(f"  {'FAILS' if failed else 'passes'}")
    return not failed


def main():
    options = argparse.ArgumentParser(description="CRT's scanlines, even at every height")
    options.add_argument("revisions", nargs="*")
    options.add_argument("--from", dest="first", type=int, default=2 * ROWS)
    options.add_argument("--to", dest="last", type=int, default=2160)
    asked = options.parse_args()
    sys.exit(0 if all([check(revision, asked.first, asked.last) for revision in asked.revisions or [None]]) else 1)


if __name__ == "__main__":
    main()
