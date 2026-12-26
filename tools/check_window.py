"""
Name:        check_window.py
Description: drives SegaSonic's window, as a player would, and checks what it shows, keeps and uses: PIXELS' kinds at the
             usual sizes, OPTIONS > VIDEO after a restart, and the CPU and GPU in a menu, in play, paused and minimised
Version:     0.1.0
Created:     25-12-2026
Modified:    25-12-2026
Author:      Sebastian Toyos

Usage: python tools/check_window.py BUILD [pictures] [settings] [use] [--against BUILD] [--out FOLDER]
  BUILD      a folder with SegaSonic.exe of a build with -DSEGASONIC_WINDOW_TEST=ON, SDL3.dll, the pictures and
             segasonic.assets; its copy runs in FOLDER (build/window), with files of its own
  --against  another such build (an earlier release's): the same with it, its sharp pictures compared pixel for pixel
             and its CPU and GPU beside this one's

What ports/sdl/window_test.h describes drives the window: a made up controller through TIME ATTACK to a stage of
Eggman's Tower, which WIDE draws to the window's sides. The game runs there frame by frame the same each time, so two
runs' pictures are of the same frame.

- pictures: each kind of PIXELS, WIDE and not, at 1920x1080, 2560x1440, 1280x720 and 1280x800, kept as .bmp to look at.
  Said of each: its light beside sharp's, and the widest wave of it slower than the game's rows (over four of them): a
  band. tools/check_crt.py's flat greys are the finer measure; this one is the picture as the GPU made it.
- settings: every line of VIDEO changed from the menu, the game ended and started again: segasonic.ini has to have them,
  and still have them after.
- use: % of one core and of the GPU, and the frames a second. Read it with the machine idle, or two builds in turn.

Windows only (its counters); it needs numpy, and opens windows for some minutes. Exits 1 if anything is wrong.
"""
import argparse
import ctypes
import os
import re
import shutil
import struct
import subprocess
import sys
import time
from ctypes import wintypes
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parent.parent
ROWS = 224
SIZES = ((1920, 1080), (2560, 1440), (1280, 720), (1280, 800))
KINDS = ("sharp", "smooth", "bilinear", "crt", "crt_soft", "crt_arcade")
MOST_BAND = 3.0          # % of the light, over four rows of the game: at 3 and 4 times its size, where a band cannot be,
                         # a stage's picture alone gives up to 2.5
LEAST_LIGHT = 40.0       # % of sharp's (CRT leaves half of it)
MOST_LIGHT = 105.0
TIMEOUT = 240.0
START = 520              # the frame the title's menu is there from
TO_THE_MENU = "start +60 "
TO_A_STAGE = "dpdown a +60 dpleft dpleft a +200 a +300"
VIDEO_LINES = 7


def script(words):
	"""The window's script (window_test.h) from words: a button (dpdown), a wait in frames (+60), or a line of it (size:1280:720)"""
	frame, lines = START, []
	for word in words.split():
		if word[0] == "+":
			frame += int(word[1:])
		elif ":" in word:
			lines.append((frame, word.replace(":", " ")))
			frame += 1
		else:
			lines += [(frame, "press " + word), (frame + 4, "release " + word)]
			frame += 20
	return "".join(f"{at} {line}\n" for at, line in lines)


def process_seconds(handle):
	times = [wintypes.FILETIME() for _ in range(4)]
	ctypes.windll.kernel32.GetProcessTimes(wintypes.HANDLE(handle), *map(ctypes.byref, times))
	return sum(t.dwHighDateTime << 32 | t.dwLowDateTime for t in times[2:]) / 1e7


def gpu_seconds(pid):
	"""Of each engine the process has now: some go when its window does"""
	asked = ("Get-CimInstance Win32_PerfRawData_GPUPerformanceCounters_GPUEngine -Filter \"Name like 'pid_%d_%%'\""
		" | %% { $_.Name + ' ' + $_.RunningTime }") % pid
	out = subprocess.run(["powershell", "-NoProfile", "-Command", asked], capture_output=True, text=True).stdout
	return {name: int(time) / 1e7 for name, time in (line.rsplit(None, 1) for line in out.splitlines() if line.strip())}


def run(build, folder, words, video=None, keep=False, use=False):
	"""The game of BUILD in FOLDER with the script and [video]'s lines; what it used between one note and the next"""
	folder.mkdir(parents=True, exist_ok=True)
	for file in build.iterdir():
		if file.name in ("SegaSonic.exe", "SDL3.dll", "font.bmp", "input_prompts.bmp", "segasonic.assets"):
			shutil.copy2(file, folder)
	if not keep:
		for name in ("segasonic.eeprom", "controls.ini", "segasonic.times"):
			(folder / name).unlink(missing_ok=True)
		lines = "".join(f"{key} = {value}\n" for key, value in (video or {}).items())
		(folder / "segasonic.ini").write_text(f"[video]\n{lines}\n[sound]\nvolume = 0\n")
	(folder / "script.txt").write_text(script(words))
	log, used, last = folder / "run.log", {}, None
	with open(log, "w") as errors:
		game = subprocess.Popen([folder / "SegaSonic.exe"], cwd=folder, stderr=errors, stdout=errors,
			env=dict(os.environ, SEGASONIC_WINDOW_SCRIPT=str(folder / "script.txt")))
		start, seen = time.time(), 0
		while game.poll() is None:
			time.sleep(0.05)
			if time.time() - start > TIMEOUT:
				game.kill()
				raise SystemExit(f"{folder.name}: no end in {TIMEOUT:.0f} seconds")
			if not use:
				continue
			notes = re.findall(r"window test: [\d.]+ s, frame (\d+): (\S+)", log.read_text(errors="replace"))
			if len(notes) == seen:
				continue
			seen = len(notes)
			now = (time.perf_counter(), process_seconds(game._handle), gpu_seconds(game.pid), int(notes[-1][0]))
			if last and last[1] != "x":
				seconds = now[0] - last[0][0]
				used[last[1]] = (100 * (now[1] - last[0][1]) / seconds, 
					100 * sum(at - last[0][2].get(engine, at) for engine, at in now[2].items()) / seconds,
					(now[3] - last[0][3]) / seconds)
			last = (now, notes[-1][1])
	if game.returncode:
		raise SystemExit(f"{folder.name}: the game ended with {game.returncode} ({log})")
	return used


def picture(path):
	data = path.read_bytes()
	first, = struct.unpack_from("<I", data, 10)
	width, height, _, bits = struct.unpack_from("<iiHH", data, 18)
	bytes_a_row = (width * bits // 8 + 3) & ~3
	rows = np.frombuffer(data, np.uint8, bytes_a_row * abs(height), first).reshape(abs(height), bytes_a_row)
	rows = rows[:, :width * bits // 8].reshape(abs(height), width, bits // 8)[:, :, :3]
	return rows[::-1] if height > 0 else rows


def light(rows):
	return (rows / 255.0) ** 2.2


def without_bars(rows, wide):
	"""The game's own lines: over and under them a window taller than the picture has OPTIONS' faces, no CRT's"""
	height, width = rows.shape[:2]
	lines = min(height, round(width * (9 / 16 if wide else 3 / 4)))
	return rows[(height - lines) // 2:(height + lines) // 2]


def widest_band(rows, reference):
	"""The light of four of the game's rows beside the reference's, at every line: how far it goes from the middle, in %"""
	height = len(rows)
	kernel = 4 * height / ROWS
	edges = np.arange(0, height - kernel, 1.0)
	lit = []    # (of each: the light from every line to four of the game's rows under it)
	for of in (rows, reference):
		total = np.concatenate(([0.0], np.cumsum(light(of).mean((1, 2)))))
		lit.append(np.interp(edges + kernel, np.arange(height + 1), total) - np.interp(edges, np.arange(height + 1), total))
	seen = lit[1] > 0.2 * lit[1].mean()    # (where the picture is black there is no light to share)
	share = lit[0][seen] / lit[1][seen]
	# (the picture's own light, row by row, is not the reference's exactly: what is even over an eighth of it is not a band)
	wide = max(3, height // 8)
	around = np.convolve(np.pad(share, wide // 2, mode="edge"), np.ones(wide) / wide, "valid")[:len(share)]
	return 100 * np.abs(share / around - 1).max()


def check_pictures(build, against, out):
	wrong = 0
	sizes = " ".join(f"size:{w}:{h} +12 capture:{w}x{h}.bmp +10" for w, h in SIZES)
	for wide in ("no", "yes"):
		of = {}
		for kind in KINDS:
			folder = out / f"{kind}_wide_{wide}"
			run(build, folder, f"{TO_THE_MENU}{TO_A_STAGE} {sizes} quit:", {"pixels": kind, "wide": wide})
			of[kind] = [picture(folder / f"{w}x{h}.bmp") for w, h in SIZES]
		if against:
			run(against, out / f"against_wide_{wide}", f"{TO_THE_MENU}{TO_A_STAGE} {sizes} quit:", {"pixels": "sharp", "wide": wide})
		for i, (w, h) in enumerate(SIZES):
			sharp = of["sharp"][i]
			if against:
				before = picture(out / f"against_wide_{wide}" / f"{w}x{h}.bmp")
				if before.shape != sharp.shape:
					print(f"WRONG  sharp, WIDE {wide}, {w}x{h}: {sharp.shape} beside {before.shape}")
					wrong += 1
				else:
					rows = np.flatnonzero((before != sharp).any((1, 2)))
					print(f"       sharp, WIDE {wide}, {w}x{h}: " + ("the same, pixel for pixel" if not len(rows) else
						f"{len(rows)} lines are another of the game's rows: {rows[:8].tolist()}..."))
					wrong += len(rows) > h // 40    # (a line that falls between two rows is either's)
			for kind in KINDS[1:]:
				level = 100 * light(of[kind][i]).mean() / light(sharp).mean()
				band = widest_band(*(without_bars(of[k][i], wide == "yes") for k in (kind, "smooth"))) if kind.startswith("crt") else 0.0
				bad = not LEAST_LIGHT < level < MOST_LIGHT or band > MOST_BAND
				print(f"{'WRONG' if bad else '     '}  {kind}, WIDE {wide}, {w}x{h}: {level:.0f}% of sharp's light"
					+ (f", bands up to {band:.2f}%" if kind.startswith("crt") else ""))
				wrong += bad
	return wrong


def video_settings(folder):
	text = (folder / "segasonic.ini").read_text()
	return dict(re.findall(r"^(\w+)\s*=\s*([^\s;#]+)", text[text.index("[video]"):].split("\n[")[0], re.M))


def check_settings(build, out):
	folder = out / "settings"
	to_video = "start +60 dpdown dpdown dpdown a +60 dpdown dpdown dpdown a +60"
	run(build, folder, "quit:")
	first = video_settings(folder)
	run(build, folder, f"{to_video} " + "dpright +30 dpdown " * VIDEO_LINES + "+30 quit:", keep=True)
	changed = video_settings(folder)
	run(build, folder, "+30 capture:after.bmp +10 quit:", keep=True)
	after = video_settings(folder)
	for key in changed:
		print(f"       {key}: {first.get(key)} -> {changed[key]}, after a restart {after.get(key)}")
	moved = sum(first.get(key) != value for key, value in changed.items())
	if moved < VIDEO_LINES or after != changed:
		print(f"WRONG  settings: {moved} of {VIDEO_LINES} lines changed, " + ("kept" if after == changed else "not kept"))
		return 1
	return 0


def check_use(build, against, out):
	words = (TO_THE_MENU + "note:menu +600 note:x " + TO_A_STAGE + " note:play +600 note:x start +60 "
		"note:paused +600 note:x start +60 minimise: +60 note:minimised +600 note:x restore: +30 quit:")
	for name, of in (("this", build), ("against", against), ("this", build), ("against", against)):
		if of:
			used = run(of, out / f"use_{name}", words, {"pixels": "sharp", "wide": "no"}, use=True)
			for where, (cpu, gpu, frames) in used.items():
				print(f"       {name:>7}, {where:>9}: {cpu:5.1f}% of a core, GPU {gpu:4.1f}%, {frames:4.1f} frames a second")
	return 0


def main():
	parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
	parser.add_argument("build", type=Path)
	parser.add_argument("what", nargs="*", choices=("pictures", "settings", "use", []))
	parser.add_argument("--against", type=Path)
	parser.add_argument("--out", type=Path, default=ROOT / "build" / "window")
	arguments = parser.parse_args()
	what = arguments.what or ("pictures", "settings", "use")
	out, against = arguments.out.resolve(), arguments.against and arguments.against.resolve()
	wrong = 0
	if "pictures" in what:
		wrong += check_pictures(arguments.build.resolve(), against, out)
	if "settings" in what:
		wrong += check_settings(arguments.build.resolve(), out)
	if "use" in what:
		wrong += check_use(arguments.build.resolve(), against, out)
	print(f"{wrong} wrong" if wrong else "nothing wrong")
	sys.exit(1 if wrong else 0)


if __name__ == "__main__":
	main()
