#!/usr/bin/env python3
"""
Name:        data_order.py
Description: the width of every value of the program's data, for a big-endian host's loader, and its check
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

The C reads the program's data in place, so on a big-endian processor each 16- and
32-bit value of the image is turned where it lies (runtime/src/data_order.c). This program says where those values
are, from two descriptions of the data:

- the assets' formats (tools/formats, data_formats.json), which write every byte of the data back: each piece is
  built from its text a second time with every multi-byte value it packs marked, so the marks say its width and
  where it starts, without any offset written by hand;
- the layouts the decompiler writes (tools/data_layouts.inc: game_table_layouts, game_data_structs), which say
  what the C's types are.

A piece that no format describes (16-bit words, the formats' default) takes the layout's widths where there are
some; elsewhere the two are compared and every difference reported.

  python tools/data_order.py                  the report
  python tools/data_order.py --map FILE       the report and the map, as C (no byte of the ROM in it)
  python tools/data_order.py --check          the image to big-endian order and back, read by each description

(--src: another copy of the game's C.)

It reads assets/data (extract_assets.py); nothing of it goes into the repository.
"""
import argparse
import ast
import importlib.abc
import importlib.machinery
import json
import re
import struct
import sys
from bisect import bisect_right
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "core"))


SIZE = 0x180000                  # the data region the pieces make: the two code chips and the data chips
FOLDER = ROOT / "assets" / "data"
WEAK = ("words", "fill", "kept")     # formats that say nothing of a piece's values


# The pieces data_formats.json gives no format (16-bit words by default), and what the C reads them as
# (symbols.txt): a format of tools/formats, or "u16" for halfwords; "layouts" is spiked_roller_layouts' two
# records. What the list leaves out and no layout claims is left as bytes: unused data, padding and the s8 pairs
# of metal_wall_*_offsets.
PIECES = {
    "crumbling_floor_animations": "anim_moving_list", "falling_grate_rattle_steps": "anim_moving",
    "catapult_x_animation": "anim_moving", "catapult_y_animation": "anim_moving_list",
    "rope_bridge_plank_animations": "anim_frames_list", "river_water_frames": "anim_frames",
    "lava_rock_break_animation": "anim_frames",
    "sand_block_parts": "part_lists", "ice_platform_piece_parts": "part_lists",
    "wide_rope_bridge_plank_parts": "part_lists",
    "metal_wall_half_sprites": "sprite_list", "metal_wall_shadow_sprites": "sprite_list",
    "metal_wall_crack_sprites": "sprite_list",
    "control_ball_text": "text_list", "pause_text": "text_list",
    "cabinet_type_2p_text": "text_list", "cabinet_type_3p_text": "text_list",
    "burning_boulder_speed_script": "u16",      # struct chase_step_with_limit, all halfwords
    "biting_head_clip_entry": "u16",            # move_halfwords_backward
    "spiked_roller_layouts": "layouts",
}
PIECE_PREFIXES = {"coin_setting_text_": "text_list", "bonus_adder_": "text_list"}


# Values the formats write as bytes although the C reads them as halfwords (the PC check's reads of 22-12-2026):
# whole pieces of halfwords (name: bytes from the piece's start, None all of it) and places in records
HALF_SPANS = {
    "text_font": 0x1340,            # load_text_font moves 0x9A0 halfwords to the video RAM; the bytes after stay
    "roller_back_zone_limits": None,  # object_steps runs on into it (spawn_roller_back_zone)
    "stage_rowscroll_settings": None, # load_stage_scroll reads it by the stage (video_line_effects)
    "stage_05_06_07_ring_rows": None, # an empty ring_row list: its end mark
}
HALF_RECORDS = {"default_ranking": (8, 2)}   # (record size, place): struct default_ranking_record's
                                             # character_and_stages
HALF_PLACES = {                     # the ends of three tile set scripts: the cells of their last two runs
    "stage_03_end_script_1": (1, 5), "stage_03_end_script_2": (1,), "stage_03_end_script_3": (1, 5),
}
HALF_LONGS = {"eeprom_defaults": (0, 10)}    # longs the C moves and reads by halfwords (the magic, the write count)
NOT_VALUES = {"stage_goal_exit_paths"}       # read as [stage_goals[stage]], from its start on it is stage_goals'
                                             # halfwords: its name says nothing of the bytes there


def list_ends(kind, data):
    """Where the lists of a piece end by a halfword its format does not say: the print_text lists' 0 position
    (print_text_list) and the type spawn lists' FFFF."""
    if kind == "text_list":
        at = 0
        while at + 1 < len(data):
            if data[at] == 0 and data[at + 1] == 0:
                yield at
                at += 2
                continue
            at += 3          # (position, attribute)
            while at < len(data) and data[at]:
                at += 1
            at += 1
    elif kind == "stage_type_spawns" and data[-4:-2] == b"\xff\xff":
        yield len(data) - 4


def halfword_places(name, data, kind):
    """Where a piece has halfwords its format does not say."""
    if kind in ("text_list", "stage_type_spawns"):
        return tuple(list_ends(kind, data))
    if name in HALF_SPANS:
        end = HALF_SPANS[name] or len(data)
        return range(0, min(end, len(data)) - 1, 2)
    if name in HALF_PLACES:
        return HALF_PLACES[name]
    if name in HALF_LONGS:
        return tuple(at + half for at in HALF_LONGS[name] for half in (0, 2))
    if name in HALF_RECORDS:
        size, place = HALF_RECORDS[name]
        return range(place, len(data) - 1, size)
    return ()


def piece_format(name):
    return PIECES.get(name) or next((kind for prefix, kind in PIECE_PREFIXES.items() if name.startswith(prefix)), None)


# ---- the assets' formats, with every value they pack marked ----

MARKING = False


def _mark(out, at, width):
    """XORs into out[at:at + width] a code of the value's width and of each byte's place in it."""
    for index in range(width):
        out[at + index] ^= width << 4 | index


_pack = struct.pack


def marked_pack(fmt, *values):
    out = _pack(fmt, *values)
    if not MARKING or not isinstance(fmt, str) or fmt[:1] != "<":
        return out
    out, at = bytearray(out), 0
    for count, code in re.findall(r"(\d*)([a-zA-Z?])", fmt[1:]):
        repeat = int(count) if count else 1
        if code in "sp":
            at += repeat
            continue
        width = struct.calcsize("<" + code)
        for _ in range(repeat):
            if width > 1:
                _mark(out, at, width)
            at += width
    return bytes(out)


def marked_to_bytes(value, length=1, byteorder="big", **options):
    out = value.to_bytes(length, byteorder, **options)
    if not MARKING or byteorder != "little" or length < 2:
        return out
    out = bytearray(out)
    _mark(out, 0, length)
    return bytes(out)


class _Calls(ast.NodeTransformer):
    """value.to_bytes(...) -> marked_to_bytes(value, ...): a method of int cannot be replaced."""

    def visit_Call(self, node):
        self.generic_visit(node)
        if isinstance(node.func, ast.Attribute) and node.func.attr == "to_bytes":
            return ast.copy_location(ast.Call(ast.Name("marked_to_bytes", ast.Load()),
                                              [node.func.value] + node.args, node.keywords), node)
        return node


class _Loader(importlib.machinery.SourceFileLoader):
    def get_code(self, fullname):     # (never the cached bytecode: it has the calls as they are)
        return self.source_to_code(self.get_data(self.path), self.path)

    def source_to_code(self, data, path, **_):
        tree = ast.fix_missing_locations(_Calls().visit(ast.parse(data, path)))
        return compile(tree, path, "exec", dont_inherit=True)

    def exec_module(self, module):
        module.marked_to_bytes = marked_to_bytes
        super().exec_module(module)


class _Finder(importlib.abc.MetaPathFinder):
    def find_spec(self, name, path=None, target=None):
        if not name.startswith("formats."):
            return None
        spec = importlib.machinery.PathFinder.find_spec(name, path)
        if spec and spec.origin and spec.origin.endswith(".py"):
            spec.loader = _Loader(name, spec.origin)
        return spec


def load_formats():
    struct.pack = marked_pack
    sys.meta_path.insert(0, _Finder())
    import data_formats
    from formats import common

    def marked_record(self, *arguments, pack=common.Rec.pack):
        """A record's fixed halfwords and words (a command's number) are values too."""
        out = pack(self, *arguments)
        if not MARKING or len(out) != self.size:
            return out
        out = bytearray(out)
        for offset, value in self.fixed.items():
            if len(value) in (2, 4) and out[offset:offset + len(value)] == value:
                _mark(out, offset, len(value))
        return bytes(out)

    common.Rec.pack = marked_record
    return data_formats


def read_assets():
    """(image, pieces [(piece, offset, bytes)], marks [(width, index) or None], problems): the data as the assets
    build it, and what its formats say of every byte."""
    global MARKING
    data_formats = load_formats()
    if not (FOLDER / "layout.json").exists():
        raise SystemExit(f"{FOLDER}: no layout.json; run extract_assets.py first")
    original = bytes(SIZE)
    plain = data_formats.build_pieces(FOLDER, SIZE, original)
    MARKING = True
    marked = data_formats.build_pieces(FOLDER, SIZE, original)
    MARKING = False
    for number, (piece, offset, data) in enumerate(plain):
        kind = piece_format(piece["name"])
        if not kind or piece["format"] != "words":
            continue
        other = bytearray(data)
        if kind == "u16":
            for at in range(0, len(data) - 1, 2):
                _mark(other, at, 2)
        elif kind == "layouts":      # struct spiked_roller_layout, its struct spiked_roller_part at + 2
            for group in range(0, len(data) - 15, 16):
                for at, width in ((2, 2), (4, 2), (6, 2), (8, 2), (10, 4)):
                    _mark(other, group + at, width)
        else:
            _, to_text, from_text = data_formats.FORMATS[kind][:3]
            text = to_text(data)
            MARKING = True
            other = from_text(text)
            MARKING = False
            if from_text(text) != data:
                raise SystemExit(f"{piece['name']}: the format {kind} does not give it back")
        plain[number] = (dict(piece, format=kind), offset, data)
        marked[number] = (marked[number][0], offset, bytes(other))
    for number, (piece, offset, data) in enumerate(plain):
        places = halfword_places(piece["name"], data, piece["format"])
        if places:
            other = bytearray(marked[number][2])
            for at in places:
                other[at:at + 2] = data[at:at + 2]
                _mark(other, at, 2)
            marked[number] = (marked[number][0], offset, bytes(other))
            values = {key: value for key, value in piece.items() if key != "fill"}    # (zeros the C reads so)
            plain[number] = (dict(values, format="halfwords" if piece["format"] in WEAK else piece["format"]),
                             offset, data)
    # the tile set lists' end entries, FFFFFFFF, which the C reads as the 32-bit values the others are
    for number, (piece, offset, data) in enumerate(plain):
        if piece["format"] == "tile_set_lists":
            other = bytearray(marked[number][2])
            for at in range(0, len(data) - 3, 4):
                if data[at:at + 4] == b"\xff\xff\xff\xff":
                    _mark(other, at, 4)
            marked[number] = (marked[number][0], offset, bytes(other))
    image = bytearray(SIZE)
    codes = bytearray(SIZE)
    for (piece, offset, data), (_, _, other) in zip(plain, marked):
        image[offset:offset + len(data)] = data
        codes[offset:offset + len(data)] = bytes(a ^ b for a, b in zip(data, other))
    marks, problems = [None] * SIZE, []
    for piece, offset, data in plain:
        at = offset
        while at < offset + len(data):
            width, index = codes[at] >> 4, codes[at] & 0xF
            if not codes[at]:
                marks[at] = (1, at)
                at += 1
            elif width in (2, 4) and index == 0 and at + width <= offset + len(data) \
                    and all(codes[at + part] == (width << 4 | part) for part in range(width)):
                for part in range(width):
                    marks[at + part] = (width, at)
                at += width
            else:
                problems.append(f"{piece['name']}: a mark out of place at {at:06X} ({codes[at]:02X})")
                marks[at] = (1, at)
                at += 1
    return image, plain, marks, problems


# ---- the layouts beside the C ----

FIELD = re.compile(r'\{ "(\w+)", (0x[0-9A-F]+)u, (\d+)u, ([01])u, (-?\d+), (NULL|&data_struct_\w+), '
                   r'(NULL|"[^"]*"), (NULL|&data_struct_\w+), ([01])u \}')
FIELDS = re.compile(r"static const data_field (\w+)\[\] =\n\{\n(.*?)\n\};", re.S)
STRUCT = re.compile(r'const data_struct data_struct_(\w+) = \{ "[^"]*", (0x[0-9A-F]+)u, (\w+), \d+u, (\w+), \d+u \};')
TABLE = re.compile(r'\{ "(\w+)", (0x[0-9A-F]+)u, (\d+)u, ([01])u, (\d+)u, (NULL|&data_struct_\w+), (NULL|"[^"]*") \},')


def _named(text):
    return None if text == "NULL" else text.strip('&"').removeprefix("data_struct_")


def read_layouts(path):
    """({name: (size, [field])}, [table]) of tools/data_layouts.inc."""
    text = path.read_text(encoding="utf-8")
    fields = {}
    for name, body in FIELDS.findall(text):
        found = FIELD.findall(body)
        if len(found) != body.count('{ "'):
            raise SystemExit(f"{path}: {name} has a field this program does not read")
        fields[name] = [dict(name=item[0], offset=int(item[1], 16), width=int(item[2]), count=int(item[4]),
                             member=_named(item[5]), link=_named(item[6]), link_struct=_named(item[7]))
                        for item in found]
    structs = {}
    for name, size, listing, variants in STRUCT.findall(text):
        if variants != "NULL":
            raise SystemExit(f"{path}: {name} has variants, which this program does not walk")
        structs[name] = (int(size, 16), fields.get(listing, []))
    start = text.index("const data_table game_table_layouts[]")
    tables = [dict(name=item[0], address=int(item[1], 16), width=int(item[2]), count=int(item[4]),
                   record=_named(item[5]), link=_named(item[6]))
              for item in TABLE.findall(text, start)]
    if not tables:
        raise SystemExit(f"{path}: no game_table_layouts")
    return structs, tables


class Walk:
    """What the layouts say of every byte: claims[at] = {(width, start): who}."""

    def __init__(self, image, pieces, structs, marks):
        self.image, self.structs, self.marks = image, structs, marks
        self.stands = set()       # bytes where the C's type stands over the format's
        self.differ = set()       # ... and the tables that say so
        self.starts = [offset for _, offset, _ in pieces]
        self.pieces = pieces
        self.claims = defaultdict(dict)
        self.seen = set()
        self.cut = Counter()      # records that do not fit their piece, by who
        self.links = []

    def end_of(self, at):
        """Where the piece that holds 'at' ends, and the piece."""
        piece, offset, data = self.pieces[bisect_right(self.starts, at) - 1]
        return offset + len(data), piece

    def claim(self, at, width, who):
        for part in range(width):
            self.claims[at + part].setdefault((width, at), who)

    def record(self, name, at, end, who, depth=0):
        """One record of struct 'name' at 'at'; returns the bytes its fields took."""
        size, fields = self.structs[name]
        last = size
        for field in fields:
            where = at + field["offset"]
            width = field["width"] or (self.structs[field["member"]][0] if field["member"] else 0)
            if not width:
                continue
            count = field["count"]
            if count < 0:       # a tail: only its first value is sure
                count = 1
            for number in range(count):
                place = where + number * width
                if place + width > end:
                    self.cut[who] += 1
                    break
                if field["width"]:
                    self.claim(place, width, f"{who}.{field['name']}")
                    if width == 4 and field["link_struct"]:
                        self.links.append((int.from_bytes(self.image[place:place + 4], "little"),
                                           field["link_struct"]))
                elif depth < 8:
                    self.record(field["member"], place, end, f"{who}.{field['name']}", depth + 1)
                last = max(last, field["offset"] + (number + 1) * width)
        return last

    def agrees(self, claims, at, size):
        """Whether the claims of at..at + size are what the piece's format says there (or it says nothing)."""
        piece = self.end_of(at)[1]
        if piece["format"] in WEAK or "fill" in piece:
            return True
        return all(set(claims.get(place, {self.marks[place]: 0})) == {self.marks[place]} for place in range(at, at + size))

    def table(self, table, code, scalar):
        """The elements or records of a table the C reads by its name (a table of records, also through its
        _data). The registry gives no count: a scalar is one value, a table of offsets ends where its first
        one leads, and any other goes on while the piece's format says the same. Where the format already
        differs at the first element, the C's type stands, over the whole piece."""
        name, address = table["name"], table["address"]
        if name in NOT_VALUES:
            return
        named = re.search(rf"\b{name}\b(?!_)" if not table["record"] else rf"\b{name}(_data)?\b(?!_)", code)
        if not named:
            return
        end, _ = self.end_of(address)
        width = table["width"]
        if table["record"]:
            size = self.structs[table["record"]][0]
            tail = any(field["count"] < 0 for field in self.structs[table["record"]][1])
            count = table["count"] or (1 if tail or not size else (end - address) // size)
        elif width:
            size = width
            offsets = width == 2 and re.search(rf"\b{name}_(ADDRESS|data)\b", code)
            if offsets:
                end = offset_extent(self.image, address, end)
            count = table["count"] or (1 if name in scalar else (end - address) // width)
        else:
            return
        over = False
        for number in range(count):
            at = address + number * size
            if at + size > end or (table["record"] and self.image[at:at + 2] == b"\xff\xff"):
                break
            alone = Walk(self.image, self.pieces, self.structs, self.marks)
            if table["record"]:
                alone.record(table["record"], at, end, name)
            else:
                alone.claim(at, width, name)
            if not self.agrees(alone.claims, at, size):
                if number and not over:
                    break
                over = True
                self.differ.add(name)
            for place, claims in alone.claims.items():
                self.claims[place].update(claims)
                if over:
                    self.stands.add(place)
            self.links += alone.links
            self.cut.update(alone.cut)

    def follow(self):
        """The structures the links of the layouts lead to, one record each (their lists end by marks the
        layouts do not say)."""
        while self.links:
            address, name = self.links.pop()
            if 0 < address < SIZE and (address, name) not in self.seen:
                self.seen.add((address, name))
                end, piece = self.end_of(address)
                if address + self.structs[name][0] <= end:
                    alone = Walk(self.image, self.pieces, self.structs, self.marks)
                    alone.record(name, address, end, name)
                    if self.agrees(alone.claims, address, self.structs[name][0]):
                        for place, claims in alone.claims.items():
                            self.claims[place].update(claims)
                        self.links += alone.links


# ---- what the C reads by name ----

def read_c(folder):
    """The decompiled C but its tables' registry, comments out."""
    text = "".join(path.read_text(encoding="utf-8") for path in sorted(folder.rglob("*.c"))
                   if path.name != "table.c")
    return re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.S)


def scalars(header):
    """The tables ram.h gives the C as one value."""
    return set(re.findall(r"#define (\w+) \(\*\(const \w+ \*\)\1_data\)", header.read_text(encoding="utf-8")))


def offset_extent(image, address, end):
    """Where a table of offsets from its own start ends: at the first place one of them leads to."""
    at = address
    while at + 2 <= end:
        value = image[at] | image[at + 1] << 8
        if value and address + value < end:
            end = address + value
        at += 2
    return end


# ---- the map ----

def merge(image, pieces, marks, walk):
    """(map {start: width}, state per byte, conflicts): the formats' value where they describe the piece, the
    layouts' where they do not. A word of the formats' default that no layout claims is left as bytes."""
    state = bytearray(SIZE)      # 0 unknown, 1 formats, 2 layouts, 3 both agree, 4 both differ, 5 a fill
    values, conflicts = {}, []
    for piece, offset, data in pieces:
        kind = piece["format"]
        weak = kind in WEAK or "fill" in piece
        for at in range(offset, offset + len(data)):
            if "fill" in piece:
                state[at] = 5
                continue
            if kind == "kept":
                continue
            claims = walk.claims.get(at, {})
            own = None if weak else marks[at]
            if own is None or at in walk.stands:
                state[at] = 2 if claims else 0
                if claims:
                    width, start = next(iter(claims))
                    values[start] = width
                if len(claims) > 1 or (own and claims and own not in claims):
                    state[at] = 4
                    conflicts.append((at, piece["name"], own, claims))
                continue
            if own[0] > 1:
                values[own[1]] = own[0]
            if not claims:
                state[at] = 1
            elif all(claim == own for claim in claims):
                state[at] = 3
            else:
                state[at] = 4
                conflicts.append((at, piece["name"], own, claims))
    # no byte in two values, and none turned where the C's type stands: the C's goes first
    values = {start: width for start, width in values.items() if width > 1
              and not any(start + part in walk.stands and (width, start) not in walk.claims[start + part]
                          for part in range(width))}
    taken = {}
    for start in sorted(values, key=lambda start: (start not in walk.stands, start)):
        if any(start + part in taken for part in range(values[start])):
            del values[start]
            continue
        for part in range(values[start]):
            taken[start + part] = start
    return values, state, conflicts


def runs_of(values):
    """[(offset, width, count)] of the values one after the other."""
    runs = []
    for start in sorted(values):
        width = values[start]
        if runs and runs[-1][1] == width and runs[-1][0] + width * runs[-1][2] == start and runs[-1][2] < 0xFFFF:
            runs[-1][2] += 1
        else:
            runs.append([start, width, 1])
    return runs


def turned(image, values):
    out = bytearray(image)
    for start, width in values.items():
        out[start:start + width] = out[start:start + width][::-1]
    return out


def packed(runs):
    """The runs as bytes: for each, how far its offset is from the end of the one before, then its count twice
    (one more for 32-bit values); both numbers 7 bits a byte, the low ones first, bit 7 on all but the last."""
    out, end = bytearray(), 0
    for offset, width, count in runs:
        for number in (offset - end, count * 2 + (width == 4)):
            while number > 0x7F:
                out.append(number & 0x7F | 0x80)
                number >>= 7
            out.append(number)
        end = offset + width * count
    return bytes(out)


def game_places(values):
    """The values at their places in the game's data, which is as tools/make_pack.py lays it. The pack has only the
    pieces the game can reach: the values of the others are in no place."""
    import make_pack    # (not before load_formats: it brings the formats in, which are read with their marks)
    entries = make_pack.read_entries(make_pack.pack_entries(make_pack.extract_assets.load_manifest()))
    place = make_pack.ProgramData(entries).place
    out = {}
    for start, width in values.items():
        at = place(start)
        if at is None:
            continue
        if place(start + width - 1) != at + width - 1:
            raise SystemExit(f"{start:06X}: a value that is not whole in one piece of the data")
        out[at] = width
    return out


def map_text(runs):
    data = packed(runs)
    lines = ["/**",
             " *    Name:        data_order_map.c",
             " *    Description: where the 16- and 32-bit values of the program's data are (tools/data_order.py, at",
             " *                 build time; positions only, no byte of the ROM)",
             " */",
             '#include "game/data_order.h"',
             "",
             "const uint8_t game_data_map[] =",
             "{"]
    for at in range(0, len(data), 16):
        lines.append("\t" + " ".join(f"0x{byte:02X}," for byte in data[at:at + 16]))
    lines += ["};", "const size_t game_data_map_size = sizeof(game_data_map);", ""]
    return "\n".join(lines)


def ranges(places):
    """[(first, last)] of sorted places one after the other."""
    found = []
    for at in places:
        if found and at == found[-1][1] + 1:
            found[-1][1] = at
        else:
            found.append([at, at])
    return found


def report(pieces, state, conflicts, values, walk, problems, verbose):
    count = Counter()
    unknown = defaultdict(list)
    for piece, offset, data in pieces:
        for at in range(offset, offset + len(data)):
            if piece["format"] == "kept":
                count["code, not in the assets"] += 1
                continue
            count[("unknown", "formats only", "layouts only", "both", "conflict", "fill")[state[at]]] += 1
            if state[at] == 0:
                unknown[piece["name"]].append(at)
    print("bytes of the data region:")
    for name, number in count.most_common():
        print(f"  {name:26} {number:8}")
    widths = Counter(values.values())
    print(f"values turned: {widths[2]} of 16 bits, {widths[4]} of 32 bits, {len(runs_of(values))} runs")
    if problems:
        print(f"marks out of place: {len(problems)}")
        for line in problems[:10]:
            print("  " + line)
    by_table = defaultdict(list)
    for at, piece, own, claims in conflicts:
        who = sorted(set(claims.values()))[0]
        said = "/".join(sorted({str(width) for width, _ in claims}))
        by_table[(piece, who, own[0] if own else None, said)].append(at)
    print(f"conflicts: {len(conflicts)} bytes, {len(by_table)} (piece, table, widths)")
    for (piece, who, own, said), places in sorted(by_table.items(), key=lambda item: -len(item[1])):
        print(f"  {piece:40} format {own} layout {said:4} {who:44} {len(places):6} from {places[0]:06X}")
    if walk.differ:
        print("the C's type stands over the format's: " + ", ".join(sorted(walk.differ)))
    print(f"records cut by their piece's end: {sum(walk.cut.values())} in {len(walk.cut)}")
    print(f"unknown, by piece: {len(unknown)} pieces")
    for name, places in sorted(unknown.items(), key=lambda item: -len(item[1]))[:None if verbose else 25]:
        spans = ranges(places)
        print(f"  {name:40} {len(places):6}  {spans[0][0]:06X}-{spans[0][1]:06X}" +
              (f" and {len(spans) - 1} more" if len(spans) > 1 else ""))


def check(image, pieces, marks, walk, values):
    """The image to big-endian order and back, and every value of each description read in both orders."""
    big = turned(image, values)
    if turned(big, values) != image:
        raise SystemExit("check: the map turned twice is not the image")
    wrong = Counter()
    for piece, offset, data in pieces:
        if piece["format"] in WEAK or "fill" in piece:
            continue
        for at in range(offset, offset + len(data)):
            width, start = marks[at]
            if start == at and at not in walk.stands and int.from_bytes(image[at:at + width], "little") != int.from_bytes(big[at:at + width], "big"):
                wrong[("format " + piece["format"], width)] += 1
    seen = set()
    for claims in walk.claims.values():
        for (width, start), who in claims.items():
            if (width, start) not in seen:
                seen.add((width, start))
                if int.from_bytes(image[start:start + width], "little") != int.from_bytes(big[start:start + width], "big"):
                    wrong[("layout " + who, width)] += 1
    print(f"check: round trip equal; {len(seen)} values of the layouts read, "
          f"{sum(wrong.values())} values read otherwise in big-endian order")
    for (who, width), number in wrong.most_common(40):
        print(f"  {who:60} width {width}  {number}")
    return 1 if wrong else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[2])
    parser.add_argument("--map", type=Path, help="write the map as C")
    parser.add_argument("--src", type=Path, default=ROOT / "src", help="the game's C (tools/decompile.py)")
    parser.add_argument("--check", action="store_true", help="convert to big-endian order and back, and compare")
    parser.add_argument("--verbose", action="store_true", help="every unknown piece")
    parser.add_argument("--bytes", type=Path, help="write one byte a byte of the region: width << 4 | place, 0 unknown")
    options = parser.parse_args()
    image, pieces, marks, problems = read_assets()
    structs, tables = read_layouts(ROOT / "tools" / "data_layouts.inc")
    walk = Walk(image, pieces, structs, marks)
    code, scalar = read_c(options.src), scalars(options.src / "ram.h")
    for table in tables:
        walk.table(table, code, scalar)
    walk.follow()
    values, state, conflicts = merge(image, pieces, marks, walk)
    report(pieces, state, conflicts, values, walk, problems, options.verbose)
    if options.map:
        options.map.parent.mkdir(parents=True, exist_ok=True)
        options.map.write_text(map_text(runs_of(game_places(values))), encoding="ascii")
        print(f"{options.map}: written, {len(packed(runs_of(game_places(values))))} bytes of map")
    if options.bytes:
        out = bytearray(SIZE)
        for at in range(SIZE):
            if state[at]:
                out[at] = 0x10
        for start, width in values.items():
            for part in range(width):
                out[start + part] = width << 4 | part
        options.bytes.write_bytes(out)
    return check(image, pieces, marks, walk, values) if options.check else 0


if __name__ == "__main__":
    sys.exit(main())
