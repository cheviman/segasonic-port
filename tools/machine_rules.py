"""
Name:        machine_rules.py
Description: what is left of the machine in the game's C, as calls of the platform (runtime/include/game/platform.h)
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

A memory.SOURCE_REWRITE: it runs the video layer's rules (video_layer_rules.py) and then its own over each function's
C. Every rule has to take something in each run (check), so a change of the C's form stops the decompilation instead of
leaving the machine in it.

The order of what the game does inside a frame stays: each call stands where the accesses it replaces stood, and the
platform makes the same accesses in the same order (runtime/src/platform_board.c).
"""
import re

import board_rules
import video_layer_rules

# (board_rules.py's, for decompile.py)
DROPPED = board_rules.DROPPED
HEADER = board_rules.HEADER
OVERLAYS_GONE = board_rules.OVERLAYS_GONE

# the power-on of the board: from the vector table's base to the last stack pointer
POWER_ON = re.compile(r"\tload_privileged\(5u, vector_table_ADDRESS\);\n.*?\tload_privileged\(4u, 0x20FE00u\);\n", re.S)

# the loop that waits for the vertical blank, with the frame's end
FRAME_WAIT = re.compile(r"\tpoll_count = 0u;\n(\tgame->sprite_list_ready = 0xFFu;\n)\tdo\n\t\{\n"
                        r"\t\tframe_wait\(frames_to_wait_ADDRESS\);\n.*?\tframe_end\(\);\n\tinputs = 0u - poll_count;\n",
                        re.S)

# (function, pattern over its text, replacement)
TEXT_RULES = (
    ("boot", POWER_ON, "\tplatform_power_on(vblank_start, vblank_end, sound_interrupt, timer_0_elapsed, "
                       "timer_1_elapsed);\n"),
    ("wait_for_frame", FRAME_WAIT, "\\1\tplatform_wait_frame(&game->frames_to_wait);\n\tinputs = 0u;\n"),
    ("init_system", re.compile(r"\tplatform_interrupt_acknowledge\(0u\);\n\tplatform_interrupt_control\(0u\);\n"),
     "\tplatform_interrupts_reset();\n"),
    ("send_sound_command", re.compile(r"\tio_write8\(sound_command_group, ([^;]+)\);\n"
                                      r"(\t+)io_write8\(sound_command, ([^;]+)\);\n"),
     "\tplatform_sound_command(\\1, \\3);\n"),
    # start_window_wipe reads two of its own instructions' halfwords where it means a default
    ("start_window_wipe", re.compile(r"\bwindow_wipe_default_left\b(?=;)"), "WINDOW_WIPE_DEFAULT_LEFT"),
    ("start_window_wipe", re.compile(r"\bwindow_wipe_default_top\b(?=;)"), "WINDOW_WIPE_DEFAULT_TOP"),
    # the fence arc and the ranking entry run no handler: their counter and flag stand where the handler does, members
    # of their own (symbols.txt, fence_arc_count and out_of_rank)
    ("fence_post_init", re.compile(r"(\t+)object->sprite_flags = fence_arc_flags\[row_direction\];\n"),
     "\\g<0>\\1/* (what the original leaves there: the low half of delete_object_and_children's address) */\n"
     "\\1object->fence_post.fence_arc_count = 0xE0CEu;\n"),
    ("fence_post_update", re.compile(r"current_object->test_cursor_2_y\b"),
     "current_object->fence_post.fence_arc_count"),
    # the 0 the C writes over next_handler is noted like any handler: the image takes all 4 bytes of it
    ("init_object_fields_tail", re.compile(r"object->next_handler = 0u;"),
     "object_set_next_handler(object, 0u);"),
    # the boulder is held at its slow speed while this count is not 0. The original starts it from what the block's last
    # object left there (the high half of its spawner's return address, 08DCxx): 8 for the first boulder of each of the
    # stage's pairs, 0 (1 in three of the 98 scenarios) for the second. The game's value is 0
    ("burning_boulder_start", re.compile(r"(\t+)current_object->burning_boulder\.depth_offset = 0x20u;\n"),
     "\\g<0>\\1/* Not held back. The original starts from what the block's last object left there: 8 for the first boulder\n"
     "\\1   of a pair (up to 8 frames at the slow speed), 0 for the second; the tests ask for what is there. */\n"
     "\\1current_object->burning_boulder.slow_timer = "
     "original_leftover16(&current_object->burning_boulder.slow_timer, 0u);\n"),
    # a timed spawn's handler from the table of the list's functions; z keeps the offset, and the frame's image
    # takes the address the original adds into it
    ("timed_spawner_run", re.compile(r"(\t+)(current_object->timed_spawner\.list_index\+\+;\n)"
                                     r"\t+spawned_handler = function_address\(FUNCTION_timed_spawner_run\) \+ "
                                     r"spawn_record->handler_offset;\n"),
     "\\1spawned_handler = timed_spawns_handlers[current_object->timed_spawner.list_index];\n\\1\\2"),
    # a timed spawn of the ending: z keeps the record's offset, and the setter tells the runtime of both
    ("run_timed_spawns_2", re.compile(r"(\t+)current_object->z \+= function_address\(FUNCTION_ending_debris_1_fly\);\n"
                                     r"\t+(object(?:_2)?)->handler = current_object->z;\n"),
     "\\1object_set_handler_from_offset(\\2, timed_spawns_2_handlers[current_object->run_timed_spawns.list_index], "
     "&current_object->z);\n"),
    ("run_timed_spawns_3", re.compile(r"(\t+)current_object->z \+= function_address\(FUNCTION_ending_credits_fade_in\);\n"
                                     r"\t+(object(?:_2)?)->handler = current_object->z;\n"),
     "\\1object_set_handler_from_offset(\\2, timed_spawns_3_handlers[current_object->run_timed_spawns.list_index], "
     "&current_object->z);\n"),
)

# (pattern over any function's text, replacement): each has to take something somewhere
LINE_RULES = (
    # the vertical blank's and the other interrupts' acknowledgement is the platform's, after it calls them
    (re.compile(r"^\t+platform_interrupt_acknowledge\(0x[0-9A-F]+u\);\n", re.M), ""),
    # HALT does nothing here
    (re.compile(r"^\t+halt\(\);\n", re.M), ""),
    (re.compile(r"\binterrupts_off\(\);"), "platform_vblank_hold();"),
    (re.compile(r"\binterrupts_on\(\);"), "platform_vblank_release();"),
    (re.compile(r"\bio_write8\(sound_cpu_hold, "), "platform_sound_hold("),
    (re.compile(r"\bio_read8\(io_port_d\)"), "platform_outputs()"),
    (re.compile(r"\bio_write8\(io_port_d, "), "platform_outputs_set("),
    (re.compile(r"\bio_write8\(io_port_g, "), "platform_bank_outputs_set("),
    (re.compile(r"\bio_write8\(io_direction, 0xC8u\);"), "platform_outputs_enable();"),
    (re.compile(r"\bio_write8\(cabinet_events, "), "platform_lamps_set("),
    # a handler copied out of the program's data (or worked out from it) is stored as the state keeps functions; a
    # number written there is no handler
    (re.compile(r"^(\t+)([^\n=]+?)->handler = (?![0-9]+u?;)([^\n;]+);\n", re.M),
     "\\1object_set_handler(\\2, \\3);\n"),
    (re.compile(r"^(\t+)([^\n=]+?)->next_handler = (?![0-9]+u?;)([^\n;]+);\n", re.M),
     "\\1object_set_next_handler(\\2, \\3);\n"),
)

# the constants of the values above, written before the function that takes them
CONSTANTS = {
    "start_window_wipe": "/* what the original reads where it means a default: the halfwords of two of its own "
                         "instructions */\n#define WINDOW_WIPE_DEFAULT_LEFT 0x211Bu\n"
                         "#define WINDOW_WIPE_DEFAULT_TOP  0x221Bu\n\n",
}

_taken = set()


def drop_unused_locals(text):
    """Takes out of the declarations the locals nothing names any more."""
    body = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    for found in re.finditer(r"^\t((?:const )?u?int(?:8|16|32)_t )([^;\n()]*);\n", text, re.M):
        items = [item.strip() for item in found[2].split(",")]
        kept = [item for item in items
                if len(re.findall(r"\b%s\b" % re.escape(item.lstrip("*").split()[0]), body)) > 1]
        if kept != items:
            line = f"\t{found[1]}{', '.join(kept)};\n" if kept else ""
            text = text.replace(found[0], line, 1)
    return text


def rewrite(function, text):
    text = video_layer_rules.rewrite(function, text)
    before = text
    # coins.c stays as it is
    if function in KEPT:
        return text
    for index, (name, pattern, replacement) in enumerate(TEXT_RULES):
        if name == function:
            text, count = pattern.subn(replacement, text)
            if count:
                _taken.add(("text", index))
    for index, (pattern, replacement) in enumerate(LINE_RULES):
        text, count = pattern.subn(replacement, text)
        if count:
            _taken.add(("line", index))
    if text != before:
        text = drop_unused_locals(text)
        text = CONSTANTS.get(function, "") + text
    return text


# the functions of arcade/coins.c, and the join with credits (player/player.c), whose C stays as it was
KEPT = frozenset("""
    pay_and_join
    apply_settings update_coins pulse_coin_counter add_service_credit add_coin save_credits copy_credit_counts
    draw_attract_credits erase_attract_credits blink_start_prompt erase_start_prompt draw_credit_count
    draw_credit_count_now build_fraction_glyph erase_credit_count add_to_credit_pool take_from_credit_pool
""".split())


def check():
    video_layer_rules.check()
    missing = [f"{name}: {pattern.pattern}" for index, (name, pattern, _) in enumerate(TEXT_RULES)
               if ("text", index) not in _taken]
    missing += [pattern.pattern for index, (pattern, _) in enumerate(LINE_RULES) if ("line", index) not in _taken]
    if missing:
        raise SystemExit("machine_rules.py: a rule took nothing: " + "; ".join(missing))


def late(function, text):
    """board_rules.py's, after decompile.py's own rewrites of the accesses."""
    if function in KEPT:
        return text
    text, unused = board_rules.rewrite(function, text)
    return drop_unused_locals(text) if unused else text


def late_check():
    board_rules.check()


def clean_ram(out_dir):
    video_layer_rules.clean_ram(out_dir)
