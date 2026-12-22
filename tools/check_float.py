"""
Name:        check_float.py
Description: lists the float instructions in a build's objects of the game's C, which has no float: each is one
             MSVC 14.50 put in place of an integer sum (addss over registers nothing loads), and a wrong picture
Version:     0.2.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

license:BSD-3-Clause

usage: check_float.py CMAKE_BUILD_DIR (build/cmake, build/compare). MSVC's Release objects, with the newest dumpbin
installed. It fails where there is one, and where it finds no object to look at.
"""
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

FLOAT = re.compile(r"\b(v?(add|sub|mul|div|sqrt)(ss|sd|ps|pd)|cvt\w+|u?comis[sd])\b")


def dumpbin():
    roots = [Path(os.environ[name]) for name in ("ProgramFiles", "ProgramFiles(x86)") if name in os.environ]
    found = [path for root in roots for path in
             (root / "Microsoft Visual Studio").glob("*/*/VC/Tools/MSVC/*/bin/Hostx64/x64/dumpbin.exe")]
    if not found:
        raise SystemExit("no dumpbin: this check is of MSVC's objects")
    return max(found, key=lambda path: [int(part) for part in path.parts[-5].split(".")])


def main():
    if len(sys.argv) != 2:
        raise SystemExit("usage: check_float.py CMAKE_BUILD_DIR")
    tool = dumpbin()

    def lines(path):
        text = subprocess.run([str(tool), "/disasm:nobytes", str(path)], capture_output=True, text=True,
                              errors="replace").stdout
        return path, [line.strip() for line in text.splitlines() if FLOAT.search(line)]

    objects = sorted(Path(sys.argv[1]).glob("**/sonic_game.dir/Release/*.obj"))
    with ThreadPoolExecutor(max(1, (os.cpu_count() or 2) // 2)) as pool:
        results = list(pool.map(lines, objects))
    total = sum(len(found) for _, found in results)
    for path, found in results:
        if found:
            print(f"{path.name:28} {len(found):4}  {found[0]}")
    print(f"{len(objects)} objects, {total} float instructions")
    if total or not objects:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
