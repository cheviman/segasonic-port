"""
Name:        board_census.py
Description: every place of the game's C (src/ outside src/sound) that reads or writes the board, by function and by
             memory or device; a '<' marks what the game reads back
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

    py tools/board_census.py            the totals by memory and device, then each function
    py tools/board_census.py --src DIR  of another copy of the C

A place is a statement of a function that names a board register (src/ram.h), a constant in the board's memories, one
of their names (VIDEO_RAM...), or reads or writes through a computed address (mem_read/mem_write and the string moves:
"computed", which the work RAM's are too until the state is typed).
"""
import argparse
import collections
import re
from pathlib import Path

ACCESS = re.compile(r"\b(mem_(?:read|write)\d+|io_(?:read|write)\d+|move_halfwords(?:_backward)?|move_string|"
                    r"set_halfwords|set_bytes|copy_table|fill_halfwords)\(")
NAMES = {"VIDEO_RAM": "video memory", "TEXT_LAYER": "text cells", "TEXT_CELL": "text cells",
         "SPRITE_RAM": "sprite memory", "SPRITE_CONTROL": "sprite chip", "PALETTE_RAM": "palette",
         "MIXER_REGISTERS": "mixer", "SOUND_RAM": "shared memory", "IO_PORTS": "I/O chip"}


def region(address):
    top = address >> 20
    if top == 3:
        if address >= 0x31FF00:
            return "video registers"
        return "text cells" if address >= 0x310000 and address < 0x311000 else "video memory"
    if top == 6:
        return "mixer" if address & 0x10000 else "palette"
    if top == 7:
        return "backup memory" if address >= 0x701F00 else "shared memory"
    return {4: "sprite memory", 5: "sprite chip", 0xC: "I/O chip", 0xD: "interrupts, random"}.get(top)


def functions(source):
    for path in sorted(source.rglob("*.c")):
        name = path.relative_to(source).as_posix()
        if name.startswith("sound/"):
            continue
        text = path.read_text(encoding="ascii")
        for found in re.finditer(r"^[A-Za-z][^\n]*?\b(\w+)\)?\([^;\n]*\)\n\{\n(.*?)^\}$", text, re.M | re.S):
            yield f"{name}:{found[1]}", re.sub(r"/\*.*?\*/", "", found[2], flags=re.S)


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--src", type=Path, default=Path(__file__).resolve().parents[1] / "src")
    source = parser.parse_args().src
    registers = {}
    ram = (source / "ram.h").read_text(encoding="ascii")
    for name, address in re.findall(r"#define (\w+) (0x[0-9A-F]{6})u$", ram, re.M):
        if not name.endswith("_ADDRESS") and region(int(address, 16)):
            registers[name] = region(int(address, 16))
    totals, listed = collections.Counter(), []
    for function, body in functions(source):
        counts, read = collections.Counter(), set()
        for line in body.split("\n"):
            found = [(word, registers[word]) for word in re.findall(r"\b\w+\b", line) if word in registers]
            found += [(word, NAMES[word]) for word in re.findall(r"\b\w+\b", line) if word in NAMES]
            found += [(hexa, region(int(hexa, 16))) for hexa in re.findall(r"\b0x([3-7CD][0-9A-F]{5})u\b", line)
                      if region(int(hexa, 16))]
            reads = bool(re.search(r"\b(mem|io)_read\d+\(", line))
            if not found and ACCESS.search(line):
                found = [("", "computed")]
            for memory in {memory for _, memory in found}:
                counts[memory] += 1
                totals[memory] += 1
                if reads:
                    read.add(memory)
        if counts:
            listed.append(f"{function}: " + ", ".join(f"{memory} {count}{'<' if memory in read else ''}"
                                                      for memory, count in sorted(counts.items())))
    for memory, count in totals.most_common():
        print(f"{memory:20}{count:5}")
    print()
    print("\n".join(listed))


if __name__ == "__main__":
    main()
