"""
Name:        numbered_rules.py
Description: the variables the decompiler numbered (x_2, x_3...): a single ignored of each type a function, one
             variable where two never hold a value at the same time, and names for what is left
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

Run over the written C (video_layer_rules.clean_ram), after the parameters are settled. Which variables are live
together comes from result_params' liveness over every function.
"""
import re
from pathlib import Path

from decompiler import result_params as R
from sig_rules import arguments


def die(text):
    raise SystemExit("numbered_rules: " + text)


# names that say which one of several it is: they keep their number
KEEP = re.compile(r"(spawn_arg|free_object_stack|stage|event|puff|player|bridge|allocate_object)_\d+|"
                  r"(cosine|sine)_of_\d+")
DECLARATION = re.compile(r"(?m)^\t((?:static )?(?:const )?(?:struct \w+|\w+)) (\*?\w+ = [^;\n{]+);\n")


def both(names, functions):
    return {function: dict(names) for function in functions.split()}


# what is left after merging: two things at once, named by what each is
RENAMES = {
    "exit_gate_start": {"x_work": "floor_x", "y_work": "floor_y"},
    "tornado_move_step": {"x_work": "floor_x", "y_work": "floor_y"},
    "flame_machine_destroyed": {"spawned_work": "second_spawned"},
    "player_state_continue": {"player_4": "own_player", "text_work": "credit_text"},
    "player_state_hurt": {"at_last_step_work": "unread_last_step"},
    "player_hurt_fly": {"depth_work": "no_depth"},
    "game_mode_game_over": {"box_edge_work": "sound_write_index"},
    "fill_span_at_point": {"right_x_work": "span_right_x"},
    **both({"player_object_2": "linked_object"}, "face_nearest_player find_nearest_player_x vine_scroll_stop_hold"),
    **both({"trackball_y_2": "ball_y"}, "set_speed_from_trackball set_climb_speed_from_trackball "
                                         "player_stuck_on_object_shake player_stuck_shake"),
    **both({"depth_2": "sprite_depth"}, "player_state_stage_exit player_state_held player_animate_skidding"),
    "check_platforms_results": {"load_list_2": "sag_load_list"},
    "find_nearby_floor_blocks_results": {"bounds_cursor_2": "corner_cursor"},
    "add_object_pieces": {"piece_count_2": "wanted_pieces"},
    "delete_current_object": {"object_2": "next_object"},
    "delete_object_results": {"object_2": "previous_object", "object_3": "next_object"},
    "metal_wall_update": {"last_health_or_debris_2": "debris_count"},
    "metal_wall_draw": {"dust_y_2": "dust_depth"},
    "init_sign_from_kind_results": {"sign_2": "placed_sign"},
    "sign_show_while_player_busy": {"player_2": "busy_player"},
    "vine_init": {"object_4": "first_piece"},
    "flame_machine_init": {"object_4": "piece"},
    "fence_post_init": {"object_2": "post_piece"},
    "treadmill_init": {"object_7": "parent_piece"},
    "burning_boulder_start": {"object_2": "last_piece"},
    "extend_lava_flow": {"object_3": "parent_piece"},
    "lava_flow_segment_follow": {"part_list_2": "parent_parts", "part_list_3": "own_parts"},
    "centipede_chase": {"path_cursor_2": "write_cursor"},
    "sand_arch_init": {"object_2": "arch_piece"},
    "tornado_start": {"object_2": "column_piece"},
    "quicksand_start": {"object_3": "parent_piece"},
    "turtle_swim": {"direction_2": "facing_direction"},
    "eel_init": {"object_5": "parent_piece"},
    "river_raft_spawner_update": {"object_3": "parent_piece"},
    "clipped_copy_sprite_start": {"object_3": "parent_piece"},
    "geyser_front_rise_step": {"step_2": "step_x"},
    "rising_saw_init": {"object_2": "saw_piece"},
    "saw_blade_update": {"object_7": "child_link"},
    "player_hud_init": {"player_4": "hud_player"},
    "player_hud_update": {"player_5": "hud_player"},
    "shadow_start": {"object_3": "parent_piece"},
    "shadow_update": {"scaled_player_2": "scaled_player_object", "scene_player_2": "scene_player_object"},
    "draw_attack_effect": {"object_3": "parent_piece"},
    "place_player_at_restart_point": {"record_2": "restart"},
    "start_character_chooser": {"object_2": "chooser_piece"},
    "ending_eggman_fly_in": {"object_19": "puff_before"},
    "start_ring_tally": {"p_stage_rings_3": "p_stage_rings", "object_4": "second_player_object",
                         "object_5": "third_player_object"},
    "init_stage_view": {"list_3": "limit_list", "list_5": "step_list"},
    "advance_scroll": {"list_3": "direction_x_list"},
    "load_camera_start_section": {"list_3": "end_list", "list_4": "speed_list", "list_6": "step_list"},
    "update_scroll_results": {"object_3": "second_player_object", "object_4": "third_player_object",
                              "p_player_block_3": "p_third_player_block"},
    "update_scroll": {"p_player_block_3": "p_third_player_block"},
    "draw_coin_credit_cell": {"attribute_2": "value_attribute"},
    "game_mode_event_14": {"object_2": "summary_object"},
    "apply_stage_layer_blending": {"cursor": "blending_cursor"},  # (bits1 types the first)
    "show_nbg0_picture_results": {"dest_3": "colour_dest"},
    "eeprom_write_word": {"data_2": "data_bit"},
    "check_moving_seat_dip": {"words_left_2": "save_words_left"},
    "clear_bitmap_layer_results": {"is_8bpp_2": "eight_bpp"},
    "draw_dotted_line_8bpp": {"end_x_16": "clipped_end_x", "end_y_16": "clipped_end_y"},
    "fill_rect_unclipped": {"top_2": "top_cursor"},
    "clear_blocks": {"dest_2": "start"},
    "copy_palette_block": {"source_2": "last_source"},
}


def spawned_blocks(body, counts):
    """A spawner's result_object_N lives in a block of its own: they are all result_object."""
    def block(match):
        if len(re.findall(r"\bresult_object\b", match[0])):
            return match[0]
        counts["result_object blocks"] += 1
        return re.sub(rf"\b{match[2]}\b", "result_object", match[0])
    return re.sub(r"(?m)^(\t+)\{\n\t+uint32_t (result_object_\d+) = [^\n]*\n(?:\1\t[^\n]*\n)*?\1\}\n",
                  block, body)


def dead_zeros(body, counts):
    """A numbered variable that is only ever the 0 it was declared with, read into another: that other one is 0."""
    for name, kind in declared(body).items():
        if not re.search(r"_\d+$", name) or re.search(r"spawn_arg|player_\d", name):
            continue
        found = re.findall(rf"(?<![\w.>]){name}(?!\w)", body)
        read = re.search(rf"(?m)^(\t[\w ]+ \w+ = )(\(\w+\))?{name};$", body)
        if len(found) == 2 and read and re.search(rf"(?<![\w.>]){name} = 0\b", body):
            body = body[:read.start()] + f"{read[1]}0u;" + body[read.end():]
            body = undeclare(body, name)
            counts["zeros read once"] += 1
    return body


class Interference(R.Live):
    """The liveness of one function, noting which variables hold a value when another one is written."""
    pairs = None

    def note(self, written, live):
        for other in live:
            if other != written:
                self.pairs.add(frozenset((written, other)))

    def addressed(self, tokens, live):
        taken = [token.text for index, token in enumerate(tokens)
                 if index and tokens[index - 1].text == "&" and R.unary(tokens, index - 1)
                 and token.text in self.function.locals]
        if taken:
            named = {token.text for token in tokens if token.kind == "name" and token.text in self.function.locals}
            for name in taken:
                if not name.startswith("ignored"):
                    self.note(name, set(live) | named)

    def simple(self, tokens, live, statement):
        after = set(live)
        if tokens:
            self.addressed(tokens, after)
            if R.is_declaration(tokens):
                # (the first values: one that is read is live above, where the others are written)
                return super().simple(tokens, live, statement)
            depth = 0
            for index, token in enumerate(tokens):
                depth += token.text in R.OPEN
                depth -= token.text in R.CLOSE
                if depth == 0 and token.text in R.ASSIGN:
                    name = self.variable(tokens[:index])
                    if name is None:    # (a field of a variable that is a struct)
                        words = [each.text for each in tokens[:index]]
                        if words[0] in self.function.locals and len(words) > 1 and words[1] in (".", "["):
                            self.note(words[0], after)
                    else:
                        self.note(name, after)
                    break
            if len(tokens) > 1:
                for name in (tokens[:-1] if tokens[-1].text in ("++", "--") else
                             tokens[1:] if tokens[0].text in ("++", "--") else []):
                    if name.text in self.function.locals:
                        self.note(name.text, after)
        return super().simple(tokens, live, statement)

    def expression(self, tokens, live):
        self.addressed(tokens, live)
        return super().expression(tokens, live)


def declared(body):
    """{name: (type, line match)} of the function's own declarations at its first level."""
    found = {}
    for match in DECLARATION.finditer(body):
        for part in match[2].split(", "):
            name = part.split(" = ")[0]
            found[name.lstrip("*")] = match[1] + (" *" if name.startswith("*") else "")
    return found


def uses(body, name):
    return re.search(rf"(?<![\w.>])(?<!struct ){name}(?!\w)", body)


def undeclare(body, name):
    def line(match):
        parts = [part for part in match[2].split(", ") if part.split(" = ")[0].lstrip("*") != name]
        return f"\t{match[1]} {', '.join(parts)};\n" if parts else ""
    return DECLARATION.sub(line, body)


def rename(body, old, new):
    return re.sub(rf"(?<![\w.>])(?<!struct ){old}(?!\w)", new, body)


def reads_back(program, function, index, seen=()):
    """Whether a routine reads what a result parameter points at: other than to take it as it comes in, to put the
    result back (with the half it keeps) or to hand it to a routine that does not."""
    param = function.params[index]
    name = param.name
    if not param.result:
        return True
    if (function.name, index) in seen:
        return False
    body = function.text[function.text.index("\n{"):]
    for match in re.finditer(rf"(?<![\w.>]){name}(?!\w)", body):
        line = body[body.rfind("\n", 0, match.start()) + 1:body.find("\n", match.end())].strip()
        if re.match(rf"\*{name} = ", line) and len(re.findall(rf"(?<![\w.>]){name}(?!\w)", line)) \
                == len(re.findall(rf"\*{name}(?!\w)", line)):
            continue
        if re.fullmatch(rf"[\w ]+ \*?\w+ = (\(\w+\))?\*{name};", line):
            continue
        # handed on as it is: the innermost call round it
        depth, at = 0, match.start()
        while at > 0 and body[at] not in ";{}" and not (body[at] == "(" and depth == 0):
            depth += (body[at] == ")") - (body[at] == "(")
            at -= 1
        called = re.search(r"(\w+)$", body[:at]) if body[at] == "(" else None
        callee = program.functions.get(called[1]) if called else None
        if callee is None:
            return True
        found, _ = arguments(body, at + 1)
        places = [number for number, argument in enumerate(found) if argument == name]
        if len(places) != 1 or places[0] in program.base[callee.name] \
                or reads_back(program, callee, places[0], (*seen, (function.name, index))):
            return True
    return False


def ignored(program, function, body, kinds, counts):
    """One ignored of each type, where nothing reads them. One a routine does read (its first value, or the place
    while it works) is not ignored: it takes the name of the parameter it goes to."""
    names = sorted((name for name in kinds if re.fullmatch(r"ignored(_\d+)?", name)),
                   key=lambda name: (len(name), name))
    if not names:
        return body
    read = {}    # {name: what the routine calls it}
    for match in re.finditer(r"(?<![\w.>])(\w+)\(", body):
        callee = program.functions.get(match[1])
        found, _ = arguments(body, match.end())
        passed = [(index, argument[1:]) for index, argument in enumerate(found)
                  if re.fullmatch(r"&ignored(_\d+)?", argument)]
        if not passed:
            continue
        if callee is None or len(found) != len(callee.params):
            for _, name in passed:
                read.setdefault(name, "given")
            continue
        live = program.sites.get((function.name, match.start(1), callee.name))
        if live is None:
            wanted = program.inputs(callee.name)
        else:    # (what this call reads of it, not what any call of the routine does)
            wanted = set(program.base[callee.name])
            for index in live[0]:
                wanted |= program.passes[callee.name].get(index, set())
        for index, name in passed:
            if index in wanted:
                read.setdefault(name, re.sub(r"^p_", "", callee.params[index].name))
        if len(passed) > 1:    # (two the routine works on cannot be one)
            for index, name in passed:
                if reads_back(program, callee, index):
                    read.setdefault(name, re.sub(r"^p_", "", callee.params[index].name))
    for name in names:    # (read by the function itself)
        if len(re.findall(rf"(?<![\w.>&]){name}(?!\w)(?! = )", body)) > 1:
            word = "given"
            for match in re.finditer(r"(?<![\w.>])(\w+)\(", body):
                callee = program.functions.get(match[1])
                found, _ = arguments(body, match.end())
                if callee is not None and name in found and len(found) == len(callee.params):
                    word = callee.params[found.index(name)].name
                    break
            read.setdefault(name, word)
    groups = {}    # type: [the names that are one variable]
    for name in names:
        if name in read:
            continue
        if kinds[name] in groups:
            counts["ignored merged"] += 1
        groups.setdefault(kinds[name], []).append(name)
    wanted, taken = {}, set()
    for kind, same in groups.items():
        base = "ignored"
        if kind != "uint32_t" and len(groups) > 1:
            base += "_" + re.sub(r"^(const )?(struct )?(video_)?", "", kind).replace(" *", "").replace("_t", "")
        for name in same:
            wanted[name] = base
    for name, word in read.items():
        new = word if not uses(body, word) and word not in kinds else f"{word}_work"
        while new in taken or uses(body, new):
            new += "_too"
        taken.add(new)
        wanted[name] = new
        counts["ignored that are read"] += 1
    # through names of their own first: a new name can be an old one
    for index, name in enumerate(wanted):
        body = rename(body, name, f"__{index}__")
    done = set()
    for index, (name, new) in enumerate(wanted.items()):
        if new in done:
            body = undeclare(body, f"__{index}__")
        body = rename(body, f"__{index}__", new)
        done.add(new)
    return body


def apply(out_dir):
    paths = [path for path in sorted(out_dir.rglob("*.c"))
             if path.relative_to(out_dir).parts[0] != "sound" and path.name != "table.c"]
    sources = {path: path.read_text(encoding="ascii") for path in paths}
    functions, where = {}, {}
    for path, source in sources.items():
        for match in R.Function.HEADER.finditer(source):
            end = source.index("\n}", match.end()) + 2
            text = source[match.start():end]
            found = R.Function(match["name"], text, R.Function.HEADER.match(text))
            functions[found.name] = found
            where[found.name] = path
    # (a rule's NAME_results is the second of NAME's two, by the name symbols.txt gives it)
    seconds = dict(re.findall(r"(?m)^second (\w+) (\w+)",
                              (Path(__file__).resolve().parent.parent / "symbols.txt").read_text(encoding="utf-8")))
    renames = {}
    for name, wanted in RENAMES.items():
        first = re.sub(r"_results$", "", name)
        if name not in functions and first != name:
            name = seconds.get(first, first)
        renames.setdefault(name, {}).update(wanted)
    program = R.Program(functions)
    program.solve()
    from collections import Counter
    counts, headers, missing = Counter(), {}, []
    for name, function in functions.items():
        body = function.text
        if where[name].name == "coins.c":    # (only read)
            continue
        if not re.search(r"(?<![\w.>])[a-z]\w*_\d+(?!\w)", body):
            continue
        interference = type("Found", (Interference,), {"pairs": set()})
        live = interference(program, function, function.results and program.ends(function, function.results) or
                            ({R.RET} if function.returns != "void" else set()))
        entry = live.run()
        params = {param.name for param in function.params}
        for param in params:
            live.note(param, entry)
        pairs = interference.pairs
        kinds = declared(body)
        groups = {}    # (base, type): the names of one variable each, with what it interferes with
        allocated = set(re.findall(r"allocate_object\w*\([^;]*?&(\w+)", body))
        allocated |= set(re.findall(r"(?<![\w.>])(\w+) = allocate_object\w*\(", body))
        while True:    # (and what is copied from and to them: the same round trip)
            more = {new for new, old in re.findall(r"(?<![\w.>])(\w+) = (\w+);", body) if old in allocated}
            if more <= allocated:
                break
            allocated |= more
        candidates = []
        for local, kind in kinds.items():
            base = re.sub(r"_\d+$", "", local)
            if base == local or base == "ignored" or KEEP.fullmatch(local) or local in allocated:
                continue
            candidates.append((base, int(local[len(base) + 1:]), local, kind))
        for base, _, local, kind in sorted(candidates):
            mine = {other for pair in pairs if local in pair for other in pair if other != local}
            if (base, kind) not in groups:
                found = []
                if kinds.get(base) == kind and base not in allocated:
                    found.append([base, {other for pair in pairs if base in pair for other in pair if other != base},
                                  {base}])
                groups[base, kind] = found
            for target in groups[base, kind]:
                if local not in target[1] and not mine & target[2]:
                    body = undeclare(body, local)
                    body = rename(body, local, target[0])
                    target[1] |= mine
                    target[2].add(local)
                    counts["variables merged"] += 1
                    break
            else:
                if not groups[base, kind] and base not in kinds and base not in params and not uses(body, base):
                    body = rename(body, local, base)
                    groups[base, kind].append([base, mine, {local}])
                    counts["numbers taken off"] += 1
                else:
                    groups[base, kind].append([local, mine, {local}])
        body = re.sub(r"(?m)^\t+(\w+) = \1;\n", "", body)
        body = dead_zeros(spawned_blocks(body, counts), counts)
        body = ignored(program, function, body, declared(body), counts)
        for old, new in renames.get(name, {}).items():
            if not uses(body, old):
                missing.append(f"{name}: no {old}")
                continue
            if uses(body, new):
                die(f"{name}: {new} is taken")
            body = rename(body, old, new)
            headers[name, old] = new
            counts["renamed"] += 1
        if body != function.text:
            path = where[name]
            if function.text not in sources[path]:
                die(f"{name} changed")
            sources[path] = sources[path].replace(function.text, body, 1)
    if missing:
        die("; ".join(missing))
    header = (out_dir / "game.h").read_text(encoding="ascii")
    for (name, old), new in headers.items():
        header = re.sub(rf"(?m)^[a-z][\w ]*?[ *]+{name}\(.*\);$",
                        lambda line: re.sub(rf"(?<=[ *]){old}(?=[,)\[])", new, line[0]), header)
    (out_dir / "game.h").write_text(header, encoding="ascii")
    for (_, old), new in headers.items():    # (a parameter's name is one in the comments too)
        if re.fullmatch(r"p_\w+_\d+", old):
            sources = {path: re.sub(rf"(?<![\w.>]){old}(?!\w)", new, text) for path, text in sources.items()}
    for path, source in sources.items():
        if path.name != "coins.c":
            path.write_text(source, encoding="ascii")
    print("numbered:", dict(counts), "sites", len(program.sites))
