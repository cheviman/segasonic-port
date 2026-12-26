"""
Name:        make_pack.py
Description: writes the game's assets pack, what the game loads when it starts: every asset of assets/
             (extract_assets.py takes them out of the player's ROM set), by name, where the board's memory
             has it
Version:     0.1.0
Created:     20-10-2026
Modified:    20-10-2026
Author:      Sebastian Toyos

Usage: python tools/make_pack.py [pack]           write the pack (default build/bin/segasonic.assets)
       python tools/make_pack.py --check [rom]   compare what the pack puts in the board's memory with
                                                  the ROM set (default rom/), the code left out, and the
                                                  first run's layout with the pack's
       python tools/make_pack.py --layout [file] write the pack's pieces without their bytes, as C
                                                  (default runtime/src/pack_layout.c)

The pack holds the assets alone: the program's and the sound program's data pieces (layout.json; the
code is in none, the C replaces it), the tile sheets, every sprite frame, the PCM samples, and the fills
the chips have between them. No byte comes from the ROM set: each is built from the asset's files
(data_formats.build_pieces, asset_formats).

The program's data has no place of the ROM's: its pieces go one after another, and what the game needs to
find in them the pack says by name: the tables (symbols.txt's data and table lines), and in each place
data_links.txt lists, the piece's place it leads to or the function. The loader (runtime/src/game_data.c)
writes there what the C follows.

Format (little endian): "SSAP", u16 version, u16 0, u32 bytes of the program's data, u32 entries, u32 names,
u32 links, u32 functions; each entry: u8 kind (0 bytes, 1 fill, 2 bytes that
go on from the piece before: a block of data_links.txt), u8 region (0 program, 1 tiles, 2 sprites,
3 sound, 4 synth), u16 name length, u32 place, u32 size, the name, then the bytes (kinds 0 and 2) or the fill byte
(kind 1); each name: u32 place, u16 length, the name; each link: u32 place, u32 the place it leads to; each
function: u32 place, u16 length, the function's name.

The layout (--layout) is the same without the bytes, with where each piece is in the ROM set: positions only,
as assets.json, with no byte of the ROM. The game's first run builds the same pack from the player's ROM set
with it (runtime/src/extract.c), as long as the assets are the ROM set's own.
"""
import json
import re
import struct
import sys
from bisect import bisect_right
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
ROOT = TOOLS.parent
sys.path.insert(0, str(TOOLS))
sys.path.insert(0, str(TOOLS / "core"))
sys.path.insert(0, str(ROOT))
import asset_formats  # noqa: E402
import data_formats  # noqa: E402
import extract_assets  # noqa: E402
import fm_samples  # noqa: E402
import sonic_rom  # noqa: E402

MAGIC = b"SSAP"
VERSION = 4
KIND_BYTES, KIND_FILL, KIND_MORE = 0, 1, 2
REGIONS = {"program": 0, "tiles": 1, "sprites": 2, "sound": 3, "synth": 4}
REGION_SIZES = {"program": 0x200000, "tiles": 0x200000, "sprites": 0x1000000, "sound": 0x400000, "synth": 0x80000}
SPRITE_BLANK = 0xFF    # the sprite chips' bytes where no frame is
# the board's mirrors, for --check (runtime/src/game_data.c does the sound's): (region, from, size, to...)
MIRRORS = [
    ("program", 0x000000, 0x020000, (0x020000, 0x040000, 0x060000)),
    ("program", 0x080000, 0x020000, (0x0A0000, 0x0C0000, 0x0E0000)),
    ("program", 0x100000, 0x080000, (0x180000,)),
    ("sound", 0x000000, 0x040000, (0x040000, 0x080000, 0x0C0000)),
]
LINKS = ROOT / "data_links.txt"
SYMBOLS = ROOT / "symbols.txt"
TABLES = ROOT / "src" / "table.c"    # the tables the game asks for by name
RECORDS = ROOT / "src" / "records.c"    # what their records are
UPPER_HALF = 0x100000    # what an 'upper' link is short of
NO_LINK = (0, 0xFFFFFFFF)


def data_entries(asset):
    """The data pieces of a program_data or sound_data asset; the code ('kept') is left out."""
    pieces = data_formats.build_pieces(ROOT / asset["path"], asset["size"], bytes(asset["size"]))
    for piece, offset, data in pieces:
        if piece["format"] != "kept":
            yield KIND_BYTES, piece["name"], asset["offset"] + offset, data


def tile_entries(asset):
    rows, _ = asset_formats.read_png_indexed(ROOT / asset["path"])
    data = asset_formats.tiles_from_sheet(rows, asset["columns"], asset["size"] // asset_formats.TILE_BYTES)
    yield KIND_BYTES, Path(asset["path"]).stem, asset["offset"], data


def sprite_entries(asset):
    """Every frame of every sheet (as asset_formats.build_sprite_rom puts them), over the chips' blank."""
    folder = ROOT / asset["path"]
    yield KIND_FILL, "sprites_blank", asset["offset"], (asset["size"], SPRITE_BLANK)
    for described in sorted(folder.rglob("*.json")):
        sheet = json.loads(described.read_text(encoding="ascii"))
        rows, _ = asset_formats.read_png_indexed(described.with_suffix(".png"))
        mask = (1 << sheet["bits"]) - 1
        for frame in sheet["frames"]:
            x, y = frame["x"], frame["y"]
            pens = [[pen & mask for pen in rows[y + line][x:x + frame["width"]]] for line in range(frame["height"])]
            yield (KIND_BYTES, f"{sheet['sheet']}[{frame['index']}]", int(frame["word"], 16) * 4,
                   asset_formats.pens_to_words(pens, sheet["bits"]))


def sample_entries(asset):
    """Every PCM sample (as extract_assets.build_samples puts them), over the end byte."""
    folder = ROOT / asset["path"]
    pieces = json.loads((folder / "samples.json").read_text(encoding="ascii"))["pieces"]
    yield KIND_FILL, "pcm_end", asset["offset"], (asset["size"], asset_formats.PCM_END)
    for piece in pieces:
        samples, _ = asset_formats.read_wav_unsigned(folder / piece["file"])
        yield KIND_BYTES, Path(piece["file"]).stem, int(piece["offset"], 16), asset_formats.unsigned_to_rf5c68(samples)


def synth_entries(asset):
    """The bank of the synthesizer's samples (tools/fm_samples.py)."""
    yield KIND_BYTES, "synth_bank", asset["offset"], fm_samples.bank(ROOT / asset["path"])


ENTRIES = {
    "program_data": data_entries,
    "sound_data": data_entries,
    "tiles_16x16x4": tile_entries,
    "sprite_frames": sprite_entries,
    "pcm_samples": sample_entries,
    "synth_samples": synth_entries,
}


def pack_entries(manifest):
    """[(kind, region, name, offset, bytes or (size, fill byte))], the fills first."""
    entries = []
    for asset in manifest["assets"]:
        if asset["type"] not in ENTRIES:
            raise SystemExit(f"assets.json: no pack entries for type '{asset['type']}' ({asset['path']})")
        for kind, name, offset, data in ENTRIES[asset["type"]](asset):
            entries.append((kind, asset["region"], name, offset, data))
    entries.sort(key=lambda entry: entry[0] != KIND_FILL)
    return entries


# ---- the program's data by name ----

def asked_names():
    """The names src/table.c asks the pack for, and those the records of src/records.c have their places in."""
    rows = TABLES.read_text(encoding="utf-8").split("game_tables[] =", 1)[1].split("\n};", 1)[0]
    return set(re.findall(r'"(\w+)"', rows)) | set(re.findall(r'\bPLACE\([^"\n]*"(\w+)"', RECORDS.read_text(encoding="utf-8")))


def read_entries(entries):
    """The entries without the program's data nothing reads."""
    return [entry for entry in entries if entry[1] != "program"] + WholeProgram(entries).read()


class ProgramData:
    """The program's pieces as the game has them: entries, each with its place in the game's data, the names
    of the places in them, the links and the functions."""

    whole = False    # every piece there is: a line of data_links.txt has to name one

    def __init__(self, entries):
        self.entries = sorted((entry for entry in entries if entry[1] == "program"), key=lambda entry: entry[3])
        self.starts = [entry[3] for entry in self.entries]
        self.places, at = [], 0
        end = None
        for _, _, _, offset, data in self.entries:
            if offset != end:                          # (code between: the values keep how they are aligned)
                at += (offset - at) % 8
            self.places.append(at)
            at += len(data)
            end = offset + len(data)
        self.size = (at + 7) & ~7
        self.links, self.functions = self._links()
        self.blocks = self._blocks()

    def place(self, address):
        """The place in the game's data of a ROM address (the chips' mirrors folded), or None."""
        address = sonic_rom.canonical_address(address) if 0 <= address <= 0xFFFFFF else None
        if address is None:
            return None
        index = bisect_right(self.starts, address) - 1
        if index < 0 or address - self.starts[index] >= len(self.entries[index][4]):
            return None
        return self.places[index] + address - self.starts[index]

    def _symbols(self, kinds):
        for line in SYMBOLS.read_text(encoding="utf-8").splitlines():
            match = re.match(rf"([0-9A-F]{{6}})\s+({kinds})\s+(\w+)", line)
            if match:
                yield int(match.group(1), 16), match.group(3)

    def names(self):
        """[(place, name)] of the tables the game asks for."""
        asked = asked_names()
        found = ((self.place(address), name) for address, name in self._symbols("data|table") if name in asked)
        return sorted((place, name) for place, name in found if place is not None)

    def read(self):
        """The entries the game can come to: a table it asks for, one a link leads to, or one in a block with them."""
        spans = sorted((place, index) for index, place in enumerate(self.places))
        starts = [place for place, _ in spans]
        piece = lambda place: spans[bisect_right(starts, place) - 1][1]
        leads = {}
        for place, target in self.links:
            leads.setdefault(piece(place), set()).add(piece(target))
        for first, last in self.blocks:
            for index in range(first, last + 1):
                leads.setdefault(index, set()).update(range(first, last + 1))
        reached, left = set(), [piece(place) for place, _ in self.names()]
        while left:
            index = left.pop()
            if index not in reached:
                reached.add(index)
                left += leads.get(index, ())
        return [self.entries[index] for index in sorted(reached)]

    def _lines(self):
        """The lines of data_links.txt: (where, its words)."""
        for number, line in enumerate(LINKS.read_text(encoding="ascii").splitlines(), 1):
            words = line.split("#", 1)[0].split()
            if words:
                yield f"{LINKS.name}:{number}", words

    def _blocks(self):
        """[(first, last)] of the entries the game reads on from one into the next: they stay together."""
        by_name = {entry[2]: index for index, entry in enumerate(self.entries)}
        blocks = []
        for where, words in self._lines():
            if words[0] != "block":
                continue
            if len(words) == 3 and not self.whole and words[1] not in by_name and words[2] not in by_name:
                continue
            if len(words) != 3 or words[1] not in by_name or words[2] not in by_name:
                raise SystemExit(f"{where}: not a block of two pieces")
            first, last = by_name[words[1]], by_name[words[2]]
            if first >= last or (blocks and first <= blocks[-1][1]):
                raise SystemExit(f"{where}: {words[1]} to {words[2]} is out of order")
            for index in range(first, last):
                if self.starts[index] + len(self.entries[index][4]) != self.starts[index + 1]:
                    raise SystemExit(f"{where}: {self.entries[index + 1][2]} does not follow {self.entries[index][2]}")
            blocks.append((first, last))
        return blocks

    def _links(self):
        by_name = {entry[2]: index for index, entry in enumerate(self.entries)}
        code = {}
        for address, name in self._symbols("func"):
            code.setdefault(address, name)
        links, functions = [], []
        for where, words in self._lines():
            if words[0] == "block":
                continue
            if not self.whole and words[1] not in by_name:
                continue
            if words[0] not in ("link", "upper", "function") or words[1] not in by_name:
                raise SystemExit(f"{where}: {words[0]} {words[1]}: not a kind or a piece")
            index = by_name[words[1]]
            data = self.entries[index][4]
            for run in words[2:]:
                first, step, count = ([int(part, 0) for part in run.split(":")] + [4, 1])[:3]
                for offset in range(first, first + step * count, step):
                    value = int.from_bytes(data[offset:offset + 4], "little")
                    place = self.places[index] + offset
                    if value in NO_LINK:
                        continue
                    if words[0] == "function":
                        if value not in code:
                            raise SystemExit(f"{where}: {words[1]}+0x{offset:X} holds {value:06X}, no function")
                        functions.append((place, code[value]))
                        continue
                    target = self.place(value + (UPPER_HALF if words[0] == "upper" else 0))
                    if target is None:
                        raise SystemExit(f"{where}: {words[1]}+0x{offset:X} holds {value:06X}, none of the data")
                    links.append((place, target))
        return sorted(links), sorted(functions)


class WholeProgram(ProgramData):
    whole = True


def regions_from_entries(entries):
    """The board's memory as the game makes it from the pack: zeros, the entries, the mirrors."""
    regions = {name: bytearray(size) for name, size in REGION_SIZES.items()}
    for kind, region, _, offset, data in entries:
        if kind == KIND_FILL:
            size, value = data
            regions[region][offset:offset + size] = bytes([value]) * size
        else:
            regions[region][offset:offset + len(data)] = data
    for region, start, size, targets in MIRRORS:
        for target in targets:
            regions[region][target:target + size] = regions[region][start:start + size]
    return regions


def placed_entries(entries, program):
    """[(kind, region, name, place, data, offset in the ROM set's region)]: the program's after the others."""
    placed = [(*entry, entry[3]) for entry in entries if entry[1] != "program"]
    more = {index for first, last in program.blocks for index in range(first + 1, last + 1)}
    placed += [(KIND_MORE if index in more else kind, region, name, place, data, offset)
               for index, ((kind, region, name, offset, data), place) in enumerate(zip(program.entries, program.places))]
    return placed


def write_pack(path, entries):
    entries = read_entries(entries)
    program = ProgramData(entries)
    placed, names = placed_entries(entries, program), program.names()
    out = bytearray(MAGIC + struct.pack("<HHIIIII", VERSION, 0, program.size, len(placed), len(names),
                                        len(program.links), len(program.functions)))
    for kind, region, name, offset, data, _ in placed:
        encoded = name.encode("ascii")
        size = data[0] if kind == KIND_FILL else len(data)
        if offset + size > REGION_SIZES[region]:
            raise SystemExit(f"{name}: {size} bytes at {offset:06X}, past the {region} region")
        out += struct.pack("<BBHII", kind, REGIONS[region], len(encoded), offset, size) + encoded
        out += bytes([data[1]]) if kind == KIND_FILL else data
    for place, name in names:
        out += struct.pack("<IH", place, len(name)) + name.encode("ascii")
    for place, target in program.links:
        out += struct.pack("<II", place, target)
    for place, name in program.functions:
        out += struct.pack("<IH", place, len(name)) + name.encode("ascii")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(out)
    return len(out)


def layout_text(name, entries):
    """The pieces of the pack, without their bytes, as C for the game's first run."""
    lines = ["/**",
             f" *    Name:        {name}",
             " *    Description: the assets pack's pieces, without their bytes: what the game's first run takes out",
             " *                 of the player's ROM set (game_extract.c)",
             " *    Version:     0.1.0",
             " *    Created:     20-10-2026",
             " *    Modified:    20-10-2026",
             " *    Author:      Sebastian Toyos",
             " *",
             " *    license:BSD-3-Clause",
             " *    Written by tools/make_pack.py --layout from the assets' layouts: positions only (as assets.json),",
             " *    no byte of the ROM; in the pack's order.",
             " */",
             '#include "game/extract.h"',
             "",
             "const pack_piece pack_pieces[] = {"]
    entries = read_entries(entries)
    program = ProgramData(entries)
    placed, names = placed_entries(entries, program), program.names()
    for kind, region, name, offset, data, source in placed:
        size, fill = data if kind == KIND_FILL else (len(data), 0)
        lines.append(f'\t{{ {kind}, {REGIONS[region]}, 0x{fill:02X}, 0x{source:06X}u, 0x{offset:06X}u, 0x{size:X}u, "{name}" }},')
    lines += ["};", "", f"const uint32_t pack_piece_count = {len(placed)}u;",
              f"const uint32_t pack_program_size = 0x{program.size:X}u;", "",
              "/* the program's data by name: the tables, */", "const pack_name pack_names[] = {"]
    lines += [f'\t{{ 0x{place:05X}u, "{name}" }},' for place, name in names]
    lines += ["};", "", f"const uint32_t pack_name_count = {len(names)}u;", "",
              "/* the places that lead to others, */", "const pack_link pack_links[] = {"]
    lines += [f"\t{{ 0x{place:05X}u, 0x{target:05X}u }}," for place, target in program.links]
    lines += ["};", "", f"const uint32_t pack_link_count = {len(program.links)}u;", "",
              "/* and the ones that hold a function */", "const pack_name pack_functions[] = {"]
    lines += [f'\t{{ 0x{place:05X}u, "{name}" }},' for place, name in program.functions]
    lines += ["};", "", f"const uint32_t pack_function_count = {len(program.functions)}u;", ""]
    return "\n".join(lines)


def write_layout(path, entries):
    path.write_text(layout_text(path.name, entries), encoding="ascii")


def code_ranges(manifest):
    """{region: [(start, end)]} of the code the pack leaves out, and its mirrors."""
    ranges = {name: [] for name in REGION_SIZES}
    for asset in manifest["assets"]:
        if asset["type"] not in ("program_data", "sound_data"):
            continue
        layout = json.loads((ROOT / asset["path"] / "layout.json").read_text(encoding="ascii"))
        base = int(layout["base"], 16)
        for piece in layout["pieces"]:
            if piece["format"] == "kept":
                start = asset["offset"] + int(piece["address"], 16) - base
                ranges[asset["region"]].append((start, start + piece["size"]))
    for region, start, size, targets in MIRRORS:
        for low, high in list(ranges[region]):
            if start <= low < start + size:
                ranges[region] += [(target + low - start, target + high - start) for target in targets]
    return ranges


def check(manifest, source):
    """What the pack puts in the board's memory against the ROM set's regions, the code left out."""
    rom = sonic_rom.load_set(source)
    regions = regions_from_entries(pack_entries(manifest))
    code = code_ranges(manifest)
    different = 0
    for name, builder in extract_assets.REGION_BUILDERS.items():
        original = builder(rom)
        outside = bytearray(len(original))
        for low, high in code[name]:
            outside[low:high] = b"\x01" * (high - low)
        count = sum(1 for index, (one, other) in enumerate(zip(regions[name], original))
                    if one != other and not outside[index])
        left_out = sum(outside)
        print(f"  {name:8} {count:9} bytes differ from the ROM set ({left_out} bytes of code left out)")
        different += count
    layout = ROOT / "runtime" / "src" / "pack_layout.c"
    written = layout.read_text(encoding="ascii").replace("\r\n", "\n")
    if written != layout_text(layout.name, pack_entries(manifest)):
        print(f"  {layout.relative_to(ROOT)} is not this pack's layout (the first run would write another pack)")
        different += 1
    return 1 if different else 0


def main():
    arguments = sys.argv[1:]
    manifest = extract_assets.load_manifest()
    if not extract_assets.assets_ready(manifest):
        raise SystemExit("assets/ does not hold this manifest's extraction")
    if arguments and arguments[0] == "--check":
        return check(manifest, Path(arguments[1]) if len(arguments) > 1 else ROOT / "rom")
    if arguments and arguments[0] == "--layout":
        path = Path(arguments[1]) if len(arguments) > 1 else ROOT / "runtime" / "src" / "pack_layout.c"
        entries = pack_entries(manifest)
        write_layout(path, entries)
        (path.parent / "synth_designs.c").write_text(fm_samples.designs_c(ROOT / "tools" / "fm_designs.json"),
                                                     encoding="ascii")
        print(f"  {path}  ({len(entries)} pieces)")
        return 0
    path = Path(arguments[0]) if arguments else ROOT / "build" / "bin" / "segasonic.assets"
    entries = pack_entries(manifest)
    size = write_pack(path, entries)
    print(f"  {path}  ({len(entries)} assets, {size} bytes)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
