"""
Name:        number_places.py
Description: LAST_REWRITES for numbers that were addresses in locals, results and arguments: pointers, or the
             data's own place where the number is still handed on
Author:      Sebastian Toyos
"""

import re


def _text(function, old, new):
    return (function, re.escape(old), new.replace("\\", "\\\\"))


def _drop(function, name):
    """the declaration of a local that nothing uses any more"""
    return (function, rf"\tuint32_t {name} = 0;\n|\b{name} = 0, |, {name} = 0(?=;)", "")


def _data(table, kind=None):
    """the table's pointer in the C, as a record's or a byte's"""
    if kind:
        return f"(const struct {kind} *)(const void *){table}_data"
    return f"(const uint8_t *){table}_data"


def _event_1a():
    f = "game_mode_event_1A"
    script = _data("event_1a_scroll_script", "event_1a_scroll_step")
    yield _text(f, "object = event_1a_scroll_script_step_1_ADDRESS;", f"object = address_of({script} + 1);")
    yield _text(f, "object = event_1a_scroll_script_ADDRESS + game->scene_step * 3u * 2u;",
                f"step = {script} + game->scene_step;")
    yield f, r"EVENT_1A_SCROLL_STEP\(object\)->", "step->"
    yield f, (r"object \+= 2u;\n(\t+)game->event_1a_scroll_mode = EVENT_1A_SCROLL_STEP\(object - 0x2u\)->mode;\n"
              r"\t+object \+= 2u;\n\t+game->event_1a_scroll_speed = EVENT_1A_SCROLL_STEP\(object - 0x4u\)->speed;\n"
              r"(\t+game->scene_step\+\+;\n\t+)object \+= 2u;"), (
        r"game->event_1a_scroll_mode = step->mode;\n\1game->event_1a_scroll_speed = step->speed;\n\2step++;")
    yield _text(f, "game->scroll_mode = game->event_1a_scroll_mode;",
                "object = address_of(step);\n\tgame->scroll_mode = game->event_1a_scroll_mode;")
    yield f, r"\n\{\n", "\n{\n\tconst struct event_1a_scroll_step *step = NULL;\n"


def _floor():
    f = "find_floor_block_at_point"    # (a floor block's pointer, no_floor_block's where none holds the point)
    yield f, r"block = no_floor_block_ADDRESS;\n(\t+)return block;", (
        r"return (const struct floor_block *)(const void *)no_floor_block_data;")
    yield f, r"return block;", "return rom_pointer(block);"
    yield f, r"uint32_t find_floor_block_at_point\(", "const struct floor_block *find_floor_block_at_point("
    yield "game.h", r"uint32_t find_floor_block_at_point\(", "const struct floor_block *find_floor_block_at_point("
    f = "find_floor_set_floor_z"
    slopes = _data("floor_slopes", "floor_slope")
    yield f, r"cursor = floor_slopes_ADDRESS \+ [^\n]*;", f"slope = {slopes} + slope_index;"
    yield f, r"FLOOR_SLOPE\(cursor\)->", "slope->"
    yield f, (r"\t+cursor \+= 2u;\n(\t+\*p_x = )FLOOR_SLOPE\(cursor - 0x2u\)->"), r"\1slope->"
    yield _text(f, "cursor += 4u;", "cursor = address_of((const uint8_t *)slope + 6);")
    yield f, r"\n\{\n", "\n{\n\tconst struct floor_slope *slope = NULL;\n"
    f = "continue_to_next_stage_slot_giving_table_offset"
    yield f, (r"\t+block = stage_floor_blocks_ADDRESS \+ (stage_floor_blocks\[[^\n]*\]);\n"
              r"(\t+to_block = link_point->to_block;\n\t+)block = block \+ 2u \+ to_block;"), (
        r"\2to_record = (const struct floor_block *)(const void *)" "\n"
        r"\t\t\t((const uint8_t *)stage_floor_blocks_data + \1 + 2u + to_block);" "\n"
        r"\t\tblock = address_of(to_record);")
    yield f, r"FLOOR_BLOCK\(block\)->", "to_record->"
    yield f, r"\n\{\n(?=\tuint32_t block = \*p_block;)", "\n{\n\tconst struct floor_block *to_record = NULL;\n"


def _strings():
    """a queued string's record is a pointer of its own, not the x of a text at x, y"""
    callers = ("queue_string_record_giving_palette", "queue_string_record", "queue_string")
    for f in (*callers, "queue_string_giving_scale"):
        if f != "queue_string_giving_scale":
            name = "x" if f == "queue_string" else "record"
            yield f, rf"(\b{f}\()uint32_t {name},", r"\1const uint8_t *record,"
            yield "game.h", rf"(\bvoid {f}\()uint32_t {name},", r"\1const uint8_t *record,"
    yield _text("queue_string", "queue_string_giving_scale(x, ", "queue_string_giving_scale(record, 0u, ")
    f = "queue_string_giving_scale"
    yield f, r"(\b%s\()uint32_t x," % f, r"\1const uint8_t *record, uint32_t x,"
    yield "game.h", r"(\bvoid %s\()uint32_t x," % f, r"\1const uint8_t *record, uint32_t x,"
    yield _text(f, "text = rom_pointer(x);", "text = record;")
    yield _text("queue_string_at_giving_palette", "queue_string_giving_scale(", "queue_string_giving_scale(NULL, ")
    yield _text("game_mode_game_over", "queue_string_record_giving_palette(game_over_string_ADDRESS,",
                f"queue_string_record_giving_palette({_data('game_over_string')},")
    yield _text("game_mode_you_failed", "queue_string_record(you_failed_string_ADDRESS,",
                f"queue_string_record({_data('you_failed_string')},")


def _objects():
    f = "player_state_teetering"
    yield _text(f, "cursor = teetering_animations_ADDRESS;", "cursor = address_of(teetering_animations_data);")
    yield _text(f, "current_object->animation = address_of(teeter_animation) + 2u;",
                "object_set_animation(current_object, (const uint8_t *)teeter_animation + 2);")
    f = "tornado_start"
    yield f, (r"object = tornado_record->whirlwind_list_offset \+ tornado_whirlwind_lists_ADDRESS;\n(\t+)"
              r"set_halves32\(&current_object->part_list, object\);"), (
        r"whirlwinds = record_at(tornado_whirlwind_lists_data, tornado_record->whirlwind_list_offset);" "\n"
        r"\1object = address_of(whirlwinds);\n\1object_set_part_list(current_object, whirlwinds);")
    yield f, r"\n\{\n", "\n{\n\tconst void *whirlwinds = NULL;\n"
    f = "spawn_object_groups_build_group"
    yield _text(f, "object = GROUP_SPAWN_RECORD(record - 0x14u)->member_template + stage_object_records_ADDRESS;",
                "object = address_of((const uint8_t *)stage_object_records_data\n"
                "\t\t\t\t+ GROUP_SPAWN_RECORD(record - 0x14u)->member_template);")
    f = "spiked_roller_start"
    yield f, r"\t+cursor = record_cursor->layout;\n", ""
    yield f, (r"cursor \+= spiked_roller_layouts_ADDRESS;\n(\t+)(game->roller_step_x = [^\n]*?)"
              r"SPIKED_ROLLER_LAYOUT\(cursor\)->step_x([^\n]*\n)\t+cursor\+\+;\n\t+(game->roller_step_y = [^\n]*?)"
              r"SPIKED_ROLLER_LAYOUT\(cursor - 0x1u\)->step_y([^\n]*\n)\t+cursor\+\+;\n"
              r"\t+game->roller_part_record = cursor;"), (
        r"layout = (const struct spiked_roller_layout *)(const void *)" "\n"
        r"\1\t((const uint8_t *)spiked_roller_layouts_data + record_cursor->layout);" "\n"
        r"\1\2layout->step_x\3\1\4layout->step_y\5"
        r"\1cursor = address_of((const uint8_t *)layout + 2);\n\1game->roller_part_record = cursor;")
    yield f, r"\n\{\n", "\n{\n\tconst struct spiked_roller_layout *layout = NULL;\n"


def rewrites():
    return tuple(item for group in (_event_1a, _floor, _strings, _objects) for item in group())
