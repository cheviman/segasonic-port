"""
Name:        game_profile.py
Description: what the shared decompiler core (tools/core) needs to know of SegaSonic: where the game is,
             its ROM set, and its settings
Version:     0.1.0
Created:     25-10-2026
Modified:    25-10-2026
Author:      Sebastian Toyos

The core (arcade-decomp: the decompiler, the V60 and Z80 frontends, the analysis, the checks) is the same
for every game; this module gives it SegaSonic's: the repository's root, the ROM set's module
(sonic_rom: the regions as the board has them), the names the generated files carry, and the decompiler's
settings for the V60 program, which it puts in the core's modules when it is imported: the structures
(the objects, 0xA0 bytes, and the three players' blocks from 0x208400), the registers the whole program
shares and what they hold, the game's variables (from R25, 0x208000), the object handler's slots, and the
sound board's chip for the Z80 program (its RF5C68).
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent / "core"))

import sonic_rom as rom  # noqa: E402
from decompiler import constants
from decompiler import dataflow
from decompiler import emit
from decompiler import memory
from decompiler import pointers
from decompiler import signatures

ROOT = Path(__file__).resolve().parents[1]
GAME = "SegaSonic The Hedgehog (arcade, Sega System 32)"      # in the generated files' headers
ROM_SET_TITLE = "SegaSonic The Hedgehog (sonic, Japan rev. C)"
CPU = "V60"
BINARY = "sonic"                             # its executables: sonic_game_headless, sonic_headless
GUARD = "SONIC"                              # the generated headers' include guards: SONIC_GAME_H...

# the program's structures, registers and variables (decompiler/pointers.py, memory.py, signatures.py)
pointers.STRUCTS = {"object": 0xA0, "player": 0x200}
pointers.VARIABLES = 0x208000
pointers.PLAYERS = (0x208400, 0x200, 3)
pointers.CONTEXT_KINDS = {20: ("object", 0), 22: ("object", 0), 23: ("object", 0), 24: ("object", 0),
                          18: ("player", 0)}
pointers.OBJECT_REGISTERS = (20, 22, 23, 24)
pointers.OWN_REGISTERS = (20, 23)
pointers.WORK_RAM = (0x200000, 0x210000)
memory.WORK_RAM = (0x200000, 0x210000)
memory.VARIABLES = 0x208000
memory.PLAYER_FIELDS = (0x208400, 0x208A00)
memory.BUS_ONLY = [(0x20E5C4, 0x20E5C6)]
memory.CANONICAL = rom.canonical_address
# the game's state, struct game, which the C reaches through game (game->game_frames): the work RAM, its blocks
# (the object pool's 0x80 objects, the three players') and the game's variables at their places
memory.STATE = "game"
memory.STATE_BLOCKS = ((0x200000, "objects", "object", 0x80), (0x208400, "players", "player", 3))
# a place of the state is a C pointer from where it is made to where it is read
memory.TYPED_POINTERS = True
# the halfwords that link objects are read and written as struct object * (object_child(object))
memory.OBJECT_LINKS = True
memory.OBJECT_TYPES = True
# the registers that carry objects, handed back as they were where none is made
memory.OBJECT_LEFTOVERS = (3, 11)
memory.OBJECT_ALLOCATORS = frozenset(("allocate_object_or_start_list",))
# coins, credits and bookkeeping stay as they are: arcade/coins.c, the frame's start by credits and the test mode's
# coin and bookkeeping screens
memory.OBJECT_UNTYPED = frozenset("""
    apply_settings update_coins pulse_coin_counter add_service_credit add_coin save_credits copy_credit_counts
    draw_attract_credits erase_attract_credits blink_start_prompt erase_start_prompt draw_credit_count
    draw_credit_count_now build_fraction_glyph erase_credit_count add_to_credit_pool take_from_credit_pool
    game_frame run_frame_check_p2_start run_frame_start_game
    test_coin_assignments test_coin_assignments_draw_main_page test_coin_assignments_spare_return apply_coin_setting
    draw_coin_setting_number test_coin_assignments_manual_page test_coin_assignments_spare_return_2 clamp_coin_setting
    draw_coin_credit_table draw_coin_credit_cell test_bookkeeping
""".split())
# the results nothing reads out of the C (result_params.py). Coins, credits and bookkeeping keep their text and
# the signatures of what they call; the frame's start by credits (run_frame*) is not frozen: it calls coins.c, whose
# functions are, and the game's modes
memory.OBJECT_STRICT = True
memory.RESULT_PARAMS = True
# (read in engine/objects.c: each returns before the write where the count is 0)
# (build_ending_scene's register holds the video destination its scripts left: no object to go on with)
memory.ALLOCATION_FORMS = False    # (cut half way: the allocations are written by hand over the finished C)
memory.ALLOCATION_LEAVE = r"coin|credit|bookkeeping"
memory.ALLOCATION_SPARE = frozenset({("build_ending_scene", "scene_actor")})
# registers that hold a list or a template's address and then what an allocator hands back: the address goes where it
# is kept, not through the object's variable (with no object to go on with, what is written there is dropped, as the
# original's writes to the program ROM are)
memory.ALLOCATION_BEFORE = (
    ("tornado_start",
     "\tobject = tornado_record->whirlwind_list_offset + tornado_whirlwind_lists_ADDRESS;\n"
     "\tset_halves32(&current_object->part_list, object);\n",
     "\tset_halves32(&current_object->part_list, tornado_record->whirlwind_list_offset + tornado_whirlwind_lists_ADDRESS);\n"),
    ("spawn_object_groups_build_group",
     "\t\t\tobject = GROUP_SPAWN_RECORD(record - 0x14u)->member_template + stage_object_records_ADDRESS;\n"
     "\t\t\tgame->group_record = object;\n",
     "\t\t\tgame->group_record = GROUP_SPAWN_RECORD(record - 0x14u)->member_template + stage_object_records_ADDRESS;\n"))
# game mode 0x12's register holds a player where its loop left it, and the sign after: the sign's own variable
memory.ALLOCATION_TEXTS = (
    ("game_mode_event_12",
     "\t{\n\t\tstruct object *result_object = (void *)object;\n"
     "\t\tspawn_sign_results(x, y, kind, (uint16_t)count, &pressed, &result_object);\n"
     "\t\tobject = (void *)result_object;\n\t}\n"
     "\tgame->event_12_fast_scroll = 0u;\n\tgame->scroll_mode = 7u;\n\tgame->game_mode = 3u;\n"
     "\trun_game_mode((uint16_t)pressed, position, done_count, x, address_of(object), p_speed_value, count);\n",
     "\t{\n\t\t/* (with none free the register keeps the player the loop left) */\n\t\tstruct object *sign = NULL;\n\n"
     "\t\tspawn_sign_results(x, y, kind, (uint16_t)count, &pressed, &sign);\n"
     "\t\tgame->event_12_fast_scroll = 0u;\n\t\tgame->scroll_mode = 7u;\n\t\tgame->game_mode = 3u;\n"
     "\t\trun_game_mode((uint16_t)pressed, position, done_count, x,\n"
     "\t\t              sign != NULL ? address_of(sign) : address_of(object), p_speed_value, count);\n\t}\n"),
    ("check_platforms_results", "\tobject = 0x20F01Eu;\n", "\tobject = rider_list_head_ADDRESS;\n"),
    # places of the current player and of player 1 worked out as numbers: the players themselves
    ("player_hud_init", "PLAYER(player - 0x142u)", "current_player"),
    ("player_hud_init", "PLAYER(player - 0x172u)", "current_player"),
    ("player_hud_init", "PLAYER(player - 0x1A2u)", "current_player"),
    ("update_scroll_results", "uint32_t end_script = 0;", "struct player *first_player = NULL;"),
    ("update_scroll_results", "end_script = PLAYER_BLOCK(1);", "first_player = &game->players[0];"),
    ("update_scroll_results", "PLAYER(end_script)", "first_player"),
    # an allocation that took the spare object hands a number its address, 0: the two that clear an object read it
    # with OBJECT() (a throwaway copy, where the original's writes to the program ROM go), not as NULL
    ("init_object", "init_object_fields(pointer_if_any(object), mode)", "init_object_fields(OBJECT(object), mode)"),
    ("init_object_2", "init_object_fields(pointer_if_any(object), mode)", "init_object_fields(OBJECT(object), mode)"))
memory.ALLOCATION_DEFINES = (
    "/* the head of the riders' list seen as an object: the field of it that links the list is game->rider_list */",
    "#define rider_list_head_ADDRESS 0x20F01Eu")

memory.RESULT_ALLOCATORS = {"allocate_object": (0, 1), "allocate_object_outside_loop": (0, 1),
                            "take_free_object": (0, 1), "allocate_object_2": (0, 2)}
memory.RESULT_FROZEN = (memory.OBJECT_UNTYPED - {"game_frame", "run_frame_check_p2_start", "run_frame_start_game"}) \
    | {"update_bookkeeping_checksum", "load_bookkeeping", "reset_bookkeeping", "compute_bookkeeping_crc",
       "queue_coin_sound"}
# values that come in which reach nothing a function does, but for going back in the same parameter (facts of the
# program, each checked in the C):
memory.RESULT_UNREAD = frozenset((
    # draw_queued_strings starts each string with string_started 0, and its first character drawn sets size, width
    # and the record's height before any use: what the three come in with is used by no character
    ("draw_queued_strings", "p_height"), ("draw_queued_strings", "size"), ("draw_queued_strings", "width"),
    # build_sprite_list sets the height's low half from the frame's record before each use of it, in every sprite
    # kind that draws, and the sprite's height field is 16 bits wide: what comes in only goes back (the high half
    # always, and reaches the test mode's colours through the frame's scale)
    ("build_sprite_list", "p_height"),
    # queue_string_record passes mode 0, and queue_string then takes its text from the record before using it
    ("queue_string_record", "p_text"),
))
# with no tornado cactus_update measures the distance to the data at address 0 of the program, read as an object
# (its projected_x and projected_y_int)
memory.EMPTY_LINKS = {("cactus_update", "distance_to_object"): ".projected_x = -29984, .projected_y_int = -1887"}
# a local a call hands back through a result pointer is a pointer too where the structure is reached through it
memory.CONVERTED_CALL_RESULTS = frozenset((
    "allocate_object", "allocate_object_2", "allocate_object_outside_loop", "take_free_object",
    "spawn_object_with_pieces", "spawn_objects", "add_pieces_to_current_object", "spawn_sign", "place_sign",
    "spawn_eggman_booth", "find_floor"))
memory.NOTES = {
    "variables": ["/* the game's variables in work RAM (the original code reaches them from a base it keeps at",
                  "   GAME_VARIABLES; some code adds offsets it reads from tables) */"],
    "scoped": ["/* work RAM as one family of functions uses it (their scratch variables) */"],
    "tables": ["/* data in the program ROM the code reads */"],
    "hardware": ["/* the board's memory and chips, read and written where they are */"],
}
signatures.CONTEXT = (14, 18, 20, 22, 23, 24, 32)
# R21 is the free objects' stack's address wherever the code reads it (but compute_eeprom_crc, which counts its
# bytes in it), and R26 a fill word whose high half stays 0: neither is a global of the C
memory.REGISTER_ADDRESSES = {21: (0x20E900, {"compute_eeprom_crc": 17})}
memory.REGISTER_ZERO_HIGH = frozenset((26,))
memory.REGISTER_NAMES = {26: "fill_value"}
# two functions count in R18 (current_player) a number of their own: a local, put in the register on the way out
memory.CONTEXT_WALKS = {"crawler_init": (18, 27), "build_ranking_display": (18, 27)}
signatures.INITIAL = {32: 0x20FF00}
signatures.SCRATCH_CONTEXT = {14: 0x0000FFFF}
# R14 is global only for the value one piece of code leaves to another (symbols.txt: carried_depth): what a function
# works out and reads itself is a local, and a value a call takes or hands back goes in C
memory.SCRATCH_OWN_WEBS = True
memory.SCRATCH_THROUGH_PARAMS = True
# R14 is a parameter and a result in the functions that are no global users of it (core 6180863). Where a user of
# the global jumps to one of them (draw_mine_with_bubbles, a "br" at 013D5E), what it hands back goes to the global:
# the next object's handler reads it there (mine_splash_animate queues its spray at r14 + 2)
emit.TAIL_CALL_GLOBALS = True
signatures.CONSTANT = {25: 0x208000}
constants.GLOBALS_BASE = 25
constants.GLOBALS_VALUE = 0x208000
dataflow.HANDLER_SLOTS = (0x1C, 0x9C)

# the sound program's board (z80/emit.py): its banked window and its sound chip; the runtime counts a
# block's cycles alone (z80_block(cycles))
SOUND_BLOCK_FETCHES = False
SOUND_HARDWARE = [(0xA000, 0xC000, "SAMPLE_BANK"), (0xC000, 0xD000, "PCM"), (0xD000, 0xE000, "PCM_RAM")]
SOUND_NOTES = {
    "variables": ["/* the sound program's variables, in the RAM it shares with the V60 (E000-FFFF) */"],
    "scoped": ["/* shared RAM as one family of functions uses it */"],
    "tables": ["/* data in the program ROM the code reads */"],
    "hardware": ["/* the sample bank's window and the RF5C68 (read and written through the bus) */"],
}

# ======== links: no address of the program ROM or of code in the game's C (22-12-2026) ========
# (needs tools/core at 80ce6be: the one that still writes src/projection.c)
# CODE_FIELDS needs struct game (STATE and TYPED_POINTERS above). The order of the two sections is for the reader:
# every line sets a value of its own, and tools/core reads them all after the profile is imported.
# The functions the game keeps in slots are numbers (enum game_function): the objects' handlers and next handlers,
# and the two VBLANK hooks, which live in struct world. Only src/projection.c has their addresses.
memory.HOST = "world"
memory.HOST_VARIABLES = frozenset(("vblank_hook", "vblank_start_hook"))
memory.CODE_FIELDS = frozenset(("object.handler", "object.next_handler", "vblank_hook", "vblank_start_hook"))
memory.CODE_TABLES = True
MEASURES_APART = {
    "arcade/": "the board's own logic, kept as the original and not translated, as in OutRunners: coins and credits, the RAM tests, the test mode",
}
# a code field compared with a function, and return addresses the program keeps (next_handler of what
# spawn_objects and spawn_object_with_pieces make), are numbers too
memory.CODE_COMPARES = True
memory.CODE_RETURNS = True
# the objects' two are read and written through accessors: their bytes keep the original's address, because families
# store other things over them, some only over one half (a spawner's return address keeps its high half)
memory.CODE_ACCESSORS = frozenset(("object.handler", "object.next_handler"))
# the timed spawns' records give a handler as an offset from a function: until their tables are data of the loader's
memory.CODE_OFFSET_FUNCTIONS = frozenset(("run_timed_spawns_2", "run_timed_spawns_3", "timed_spawner_run"))
# the functions that reach the work RAM by its address, past struct world's places (the hooks) and the blocks above:
# the boot's clear and the memory test of the work RAM
memory.HOST_SYNCED = frozenset(("clear_work_ram", "test_work_ram", "test_work_ram_verify"))

# ======== links: the program's data (22-12-2026) ========
# the tables are the loader's, read by name (game_tables) and through typed pointers
memory.LOADED_TABLES = True
memory.ROM_MACRO, memory.ROM_FUNCTION = "DATA", "data_at"
pointers.ROM_FUNCTION = "data_at"
pointers.RECORD_POINTERS = True
pointers.RECORD_OFFSETS = True
memory.UNREAD_ADDRESSES = False
# the loader's descriptions of the data, and a table's address as its pointer where only a pointer is taken
memory.DATA_LAYOUT = True
memory.TABLES_BY_NAME = True

# ---- the video layer (build/p100/video, video2) ----
# the board's video and I/O registers the game writes or reads by name, printed as the calls of video/layer.h and
# game/platform.h (tools/video_layer_rules.py; runtime/src/video_layer.c writes the board)
import video_layer_rules  # noqa: E402
import register_rules  # noqa: E402

import machine_rules  # noqa: E402  (what is left of the machine, as platform calls; runs the video's first)
memory.SOURCE_REWRITE = machine_rules
memory.CODE_STATE = True    # (no address of the program in a handler of the state)
# a member of its own for each handler where the state is laid out natural, and the timed spawns' setter
memory.CODE_STATE_APART = True
memory.CODE_STATE_OFFSET_SETTERS = frozenset(("object.handler",))
# the places of the video as types of their own, over all the functions at once
import video_types  # noqa: E402

memory.SOURCE_TYPES = video_types.rewrite
# ---- end of the video layer ----

# the halfwords and longs of the state and the data in the order of any processor (LOADER.md)
memory.STATE_HOST_ORDER = frozenset({"game", "object", "player"})
# draw_next is one list through objects, clip entries and bare heads: the long over it is joined; the video registers'
# longs and the two words over other values are walked or written by address
memory.STATE_HOST_SPLIT = {
    # (the long views that would turn a list's link: draw_next, hit_list_next, platform_list_next)
    "object": {"credit_part_slot": 32, "part_list": 32, "next_listed_geyser": 32, "event_offset_long": 32},
    "game": {"nbg0_scroll_x": 32, "nbg0_scroll_y": 32, "nbg1_scroll_x": 32, "nbg1_scroll_y": 32,
             "mixer_sprite_control": 32, "game_mode_word": 16,
             "nbg3_scroll_x_long": 32, "nbg0_pages": 32, "nbg1_pages": 32,
                                      "nbg2_pages": 32, "nbg3_pages": 32,
             # the EEPROM's block is moved by halfwords: its longs by halves
             "eeprom_magic": 32, "eeprom_write_count": 32},
}
# (the two reads of longs over halfwords that are now inside the video layer are the runtime's to join:
# video_colour_pairs_from's pairs, video_registers_default's table)
memory.PROGRAM_JOINS = {
    "copy_blocks": ("mem_read32(source)",),    # (no longer called for the video registers)
    "init_stage_view": ("stage_section_unused[stage_number]",),
    **{name: ("bytes:pattern[0]",) for name in ("test_work_ram", "test_work_ram_verify", "test_video_ram",
       "test_sound_ram", "test_sound_ram_verify", "test_sprite_ram")},
    "test_video_ram_verify": ("bytes:pattern[0]", "bytes:pattern[-1]"),
    "test_sprite_ram_verify": ("bytes:pattern[0]", "bytes:pattern[-1]"),
    "compute_crc16_alternate_bytes": ("bytes:ROM_CHECK_BYTES(data)[0]",),
    "compute_crc16": ("mem_read8(*p_data)",),
    "compute_eeprom_crc": ("mem_read8(address_of(current_object))",),
    # (the attract demo's three bits, written by their address into a turned window: by the long's own name)
    # the HUD's blocks are read as objects: written by the object's names, whose places they then share
    "player_hud_init": tuple(
        (f"PLAYER(player - {block}u)->{name} =", f"OBJECT(player)->{view} =") for block, name, view in (
            ("0x142", "hud_gauge_health", "direction_low"), ("0x142", "hud_gauge_frame", "animate_hud.frame"),
            ("0x142", "hud_gauge_anim_delay", "animate_hud.anim_delay"), ("0x142", "hud_gauge_anim_repeats", "hud_anim_repeats"),
            ("0x142", "hud_gauge_reset", "piece_frame"), ("0x172", "hud_portrait_anim_delay", "animate_hud.anim_delay"),
            ("0x172", "hud_portrait_frame", "animate_hud.frame"), ("0x172", "hud_portrait_anim_repeats", "hud_anim_repeats"),
            ("0x1A2", "hud_ring_effect_frame", "animate_hud.frame"), ("0x1A2", "hud_ring_effect_anim_delay", "animate_hud.anim_delay"),
            ("0x1A2", "hud_ring_effect_anim_timer", "animate_hud.anim_timer"))),
    "play_demo_buttons": ((
        "".join(f"\t\tmove_bits_down(demo_cursor, {bit}u, temp_0_ADDRESS, 0x{0x19 + bit:X}u, 1u, &ignored, &ignored_2);\n"
                for bit in range(3)),
        "\t\tgame->demo_patched_inputs = (game->demo_patched_inputs & ~0x0E000000u) | (uint32_t)(mem_read8(demo_cursor) & 7u) << 25;\n"),),
    # (eeprom_defaults is the EEPROM's structure and default_settings its bytes: copied byte by byte)
    # (the header's halfwords as halfwords, the settings' bytes after them as bytes)
    "load_settings": (("move_halfwords(eeprom_magic_ADDRESS, eeprom_defaults_ADDRESS, 0x20u)",
                       "move_halfwords(eeprom_magic_ADDRESS, eeprom_defaults_ADDRESS, 0x7u), "
                       "move_bytes(eeprom_magic_ADDRESS + 0xEu, eeprom_defaults_ADDRESS + 0xEu, 0x32u)"),
                      "move_halfwords(setting_advertise_sound_ADDRESS, default_settings_ADDRESS, 0x19u)"),
    "eeprom_save": ("mem_read16(word_source)", ("game->eeprom_write_count++;", "game->eeprom_write_count += 1u;")),
    # the bookkeeping's longs in the backup RAM, which the rest moves by halfwords and bytes: by halves
    "load_bookkeeping": (("io_read32(bookkeeping_power_on_time)",
                          "mem_read32_halves(bookkeeping_power_on_time)"),),
    "add_play_time": (
        ("io_read32(bookkeeping_play_time)", "mem_read32_halves(bookkeeping_play_time)"),
        ("io_write32(bookkeeping_play_time,", "mem_write32_halves(bookkeeping_play_time,")),
    "record_player_game": (
        ("io_read32(bookkeeping_player_time)", "mem_read32_halves(bookkeeping_player_time)"),
        ("io_write32(bookkeeping_player_time,", "mem_write32_halves(bookkeeping_player_time,"),
        ("mem_read32(bookkeeping_block", "mem_read32_halves(bookkeeping_block"),
        ("mem_write32(bookkeeping_block", "mem_write32_halves(bookkeeping_block")),
    "count_frames_and_check_test_switch": (
        ("io_write32(bookkeeping_power_on_time,", "mem_write32_halves(bookkeeping_power_on_time,"),
        ("io_write32(bookkeeping_backup_power_on_time,", "mem_write32_halves(bookkeeping_backup_power_on_time,")),
    # struct ranking_record's words over bytes, in big-endian order (memory.STATE_RECORD_UNIONS)
    "reset_ranking": (("write_cursor->character_and_stages = read_cursor->character_and_stages;",
                       "set_bytes16(&write_cursor->character_and_stages, read_cursor->character_and_stages);"),),
    "enter_ranking_initials_save_record": (("(int16_t)record_rings)", "(int16_t)read_cursor->rings)"),),
}

# ---- what the C lays over the work RAM by another structure or by address (state_overlays.py compares it) ----
# what build_sprite_list reads of a queued block
_QUEUED = ("draw_next", "sprite_flags", "sprite_frame", "sprite_palette", "sprite_scale", "sprite_height",
           "sprite_width", "screen_y", "screen_x")


def _queued(*offsets):
    return [("link", offset, "object") + _QUEUED for offset in offsets]


# what the HUD reads of its blocks in a player's block, beside what is queued
_HUD = _QUEUED + ("piece_frame", "direction_low", "direction_high", "hud_anim_repeats", "animate_hud.anim",
                  "animate_hud.anim_delay", "animate_hud.anim_timer", "animate_hud.frame")


def _huds(*offsets):
    return [("link", player + offset, "object") + _HUD for offset in offsets for player in (0x8400, 0x8600, 0x8800)]


def _overlays(*entries):
    return {expression: where for expressions, where in entries for expression in expressions}


_PARTS = "program data, or object memory the parts are written into and read from as parts alone"
_SCRATCH = "bitmap_draw_buffer: the draw routines' scratch, each use reads what it wrote"
_COINS = "coins and credits: one byte each way or a record over the counters' own bytes"


def _bytes(offset, count=1):
    return [(offset, count, 1, 1)]


def _words(offset, count=1):
    return [(offset, count, 2, 2)]


# the pool 2 blocks: the first 0x30 bytes of an object each, in memory the state does not declare
memory.STATE_HOST_BLOCKS = (("object", 0x5000, 0x30, 255),)

# the memory with places as named state (tools/core named_state.py): pool 2's blocks as an array of records, the
# depth buckets as the array of heads they are, the links between objects through one typed pair
memory.STATE_PIECE_ARRAYS = (("pool_2", "object_piece", "object", 0x5000, 0x30, 255),)
# (static sprite blocks outside the pools, their addresses from a table: an entry of the ranking is an object and its
# four parts, a joining player's chooser an object and one)
memory.STATE_BLOCK_ARRAYS = (
    ("ranking_entries", "ranking_entry_block", (("entry", "object", 1), ("pieces", "object_piece", 4)),
     0xDB00, 0x160, 3),
    ("join_choosers", "join_chooser_block", (("chooser", "object", 1), ("pieces", "object_piece", 1)),
     0xCE7A, 0xD0, 3),
)
memory.STATE_ADDRESS_BLOCKS = {
    0x9102: (0x2FE, "the map's stage badges, queued as sprites: names below +30 of each"),
    0x9FC0: (0x30, "the banner's and the demo prompt's sprite, its fields the state's banner_sprite_ names"),
    0x9450: (0, "bridge_0_sag, passed in current_player as an address"),
    0x9550: (0, "bridge_1_sag, passed in current_player as an address"),
    0x9600: (0, "the wall editor's count, the address its arrows are counted from"),
    0xE590: (0, "player_status, put in a player_object nothing reads before it is set again"),
    0xF60A: (0, "eeprom_write_count, the address compute_eeprom_crc reads bytes from"),
    0xB500: (0, "bitmap_draw_buffer, walked by address"),
    0xF64A: (0, "into the EEPROM's block, read by address"),
}
memory.STATE_HEAD_ARRAYS = (("sprite_buckets", "sprite_buckets_ADDRESS"),)
memory.OBJECT_LINK_PAIR = True
memory.LINK_TESTS = True
memory.STATE_NATURAL_LAYOUT = True
# the lists whose links are pointers, linked by platform_list_next and by hit_list_next (the objects in them are of
# pool 1)
memory.STATE_LINK_POINTERS = {"game": ("rider_list", "platform_list", "wall_list", "hitter_list", "touchable_list",
                                       "zone_list"),
                              "object": ("platform_list_next", "hit_list_next",
                                         ("next_listed_geyser", "const struct listed_geyser *", 4, 0))}
memory.STATE_LINK_NUMBERS = {"FUNCTION_ring_tally_percent_update": "ring_tally_percent_view.percent"}
# face_movement_direction writes facing before it reads it; drop_rings' random_value is read only after the loop wrote it
memory.DEAD_ARGUMENTS = {"face_movement_direction": "facing", "drop_rings": "random_value"}
memory.STATE_SAME_LAYOUT = ("object", "player")
# (sprite part lists are copied into pool objects, from their start or from +40 (sand_streams_update's, to +72), and
# walked by address: the object's bytes below +72 stay as on the board)
memory.STATE_NATURAL_HOLDS = {"object": ((0x0, 0x72),), "player": ((0x0, 0x72),)}
_STACK_2_LOOP = """	block = 0x205000u;
	pool_blocks_left = 0xFFu;
	game->free_object_stack_2[0] = 0xFF;
	stack_slot = free_object_stack_2_ADDRESS + 0x2u;
	do
	{
		mem_write16(stack_slot, block);
		pool_blocks_left--;
		stack_slot += 2u;
		block += 0x30u;
	} while (pool_blocks_left != 0u);
	*p_block = block;
	*p_stack_slot = stack_slot;"""
memory.STATE_REWRITES = {
    "convert_64_to_bcd": register_rules.BCD_REWRITES,
    "reset_object_pool_2": (
        ("uint32_t block = 0, pool_blocks_left = 0, stack_slot = 0;", "uint32_t piece = 0;"),
        (_STACK_2_LOOP, """	game->free_object_stack_2[0] = 0xFF;
	for (piece = 0u; piece < 0xFFu; piece++)
		game->free_object_stack_2[1u + piece] = link_of_object((const struct object *)&game->pool_2[piece]);
	*p_block = address_of(&game->pool_2[0xFF]);
	*p_stack_slot = address_of(&game->free_object_stack_2[0x100]);""")),
    "clear_sprite_buckets": (("""	uint32_t buckets_left = 0;
	struct object *bucket = NULL;
""", "	uint32_t bucket = 0;\n"), ("""	buckets_left = 0x100u;
	bucket = pointer_to(sprite_buckets_ADDRESS);
	do
	{
		object_set_draw_next(bucket, bucket);
		bucket = pointer_to(address_of(bucket) + 2u);
		buckets_left--;
	} while (buckets_left != 0u);
	return bucket;""", """	for (bucket = 0u; bucket < 0x100u; bucket++)
		game->sprite_buckets[bucket] = link_of_object((const struct object *)&game->sprite_buckets[bucket]);
	return (struct object *)&game->sprite_buckets[0x100];""")),
    "queue_sprite_at_depth": (("struct object *bucket_head = NULL;", "uint16_t bucket = 0;"), ("""	bucket_head = pointer_to(sprite_buckets_ADDRESS + ((uint16_t)(0xFFu - depth) & 0xFFu) * 2u);
	current_object->draw_next = bucket_head->draw_next;
	object_set_draw_next(bucket_head, current_object);
	*p_bucket_head = bucket_head;""", """	bucket = (uint16_t)(0xFFu - depth) & 0xFFu;
	current_object->draw_next = game->sprite_buckets[bucket];
	game->sprite_buckets[bucket] = link_of_object(current_object);
	*p_bucket_head = (struct object *)&game->sprite_buckets[bucket];""")),
    "queue_sprite_in_bucket": (("""	bucket = sprite_buckets_ADDRESS + (bucket & 0xFFu) * 2u;
	current_object->draw_next = mem_read16(bucket);
	mem_write16(bucket, address_of(current_object));""", """	current_object->draw_next = game->sprite_buckets[bucket & 0xFFu];
	game->sprite_buckets[bucket & 0xFFu] = link_of_object(current_object);"""),),
    # (the walk down the heads, one past the last first)
    "build_sprite_list": (
        ("last_object = pointer_to(sprite_buckets_ADDRESS + 0x200u);", "last_object = (struct object *)&game->sprite_buckets[0x100];"),
        ("last_object = pointer_to(address_of(last_object) - 2u);",
         "last_object = (struct object *)((uint16_t *)last_object - 1);")),
    # (the clipped copy starts as the whole object)
    "clipped_copy_sprite_start": (
        ("move_halfwords_backward(address_of(copy_2), address_of(current_object), 0x50u);", "*copy_2 = *current_object;"),),
    # a list walked from its head by name: the original starts at a made-up object whose link field is the head,
    # which holds on the board's layout alone
    "check_zones": (
        ("struct object *hitter = NULL, *object = NULL;\n",
         "struct object *hitter = NULL, *object = NULL;\n\tuint16_t link = 0;\n"),
        ("\thitter = pointer_to(hitter_list_ADDRESS - 0x68u);\n\tobject = pointer_to(hitter_list_ADDRESS - 0x68u);\n", ""),
        ("""while ((int16_t)hitter->hit_list_next >= 0)
	{
		hitter = object_hit_list_next(hitter);""",
         """for (link = game->hitter_list; (int16_t)link >= 0; link = hitter->hit_list_next)
	{
		hitter = object_from_link(link);"""),),
    # (the link before the object tested: handed back to callers that drop it, and nothing is unlinked by it)
    "check_hits": (
        ("\t\t\t\t\t\tprevious = touchable_list_ADDRESS - 0x68u;\n", ""),
        ("\t\t\t\t\tprevious = touchable_list_ADDRESS - 0x68u;\n", "")),
    "check_platforms": (
        ("\trider = pointer_to(0x20F01Eu);\n", ""),
        ("""while ((int16_t)rider->platform_list_next >= 0)
		{
			rider = object_platform_list_next(rider);""",
         """uint16_t link = 0;

		for (link = game->rider_list; (int16_t)link >= 0; link = rider->platform_list_next)
		{
			rider = object_from_link(link);"""),),
    "check_walls": (
        ("struct object *object = NULL, *rider = NULL;\n",
         "struct object *object = NULL, *rider = NULL;\n\tuint16_t link = 0;\n"),
        ("\trider = pointer_to(0x20F01Eu);\n\tobject = pointer_to(0x20F01Eu);\n", ""),
        ("""while ((int16_t)rider->platform_list_next >= 0)
	{
		rider = object_platform_list_next(rider);""",
         """for (link = game->rider_list; (int16_t)link >= 0; link = rider->platform_list_next)
	{
		rider = object_from_link(link);"""),),
    # the static blocks' parts by name
    "start_ranking_entry": (
        ("next_block = LINKED(address_of(block), (uint16_t)(address_of(block) + 0xA0u));",
         "next_block = address_of(&game->ranking_entries[player].pieces[0]);"),
        ("""piece = pointer_to(next_block);
		next_block = (next_block & ~0xFFFFu) | (uint16_t)(next_block + 0x30u);""",
         """piece = (struct object *)&game->ranking_entries[player].pieces[4u - pieces_left];
		next_block = address_of(&game->ranking_entries[player].pieces[5u - pieces_left]);"""),),
    "start_join_character_chooser": (
        ("object_set_child(block, block);\n\tblock->child += 0xA0u;",
         "object_set_child(block, (const struct object *)&game->join_choosers[player].pieces);"),),
    # the players by index: the original counts on from a block before the first one
    "update_grey_screen": (
        ("\tplayer_block = pointer_to(0x208200u);\n", ""),
        ("player_block = player_block + 1;", "player_block = &game->players[3u - count];")),
}

# the structures laid over the work or backup RAM whose own wide names run over narrower ones: what each does with it
memory.STATE_RECORD_UNIONS = {
    "ranking_record": "moved whole as longs; the two places that take a value from one are in PROGRAM_JOINS",
    "credit_block": "coins and credits, left alone: NOT right in big-endian order",
    "coin_counter": "coins, left alone: NOT right in big-endian order",
}

memory.STATE_OVERLAYS = _overlays(
    # the list through draw_next: the clip entries in a player's block
    (("address_of(current_player) + 0xF0u",), [("player", 0xF0)] + _queued(0x84F0, 0x86F0, 0x88F0)),
    # (its flags are pad, never written: a kind that reads no size)
    (("address_of(current_player) + 0x102u",),
     [("link", offset, "object") + tuple(name for name in _QUEUED if name not in ("sprite_height", "sprite_width"))
      for offset in (0x8502, 0x8702, 0x8902)]),
    # pointers to a structure of the state, made from a constant
    (("0x20F01Eu",), "an address only, kept for its page"),
    (("0x209102u",), [(0x9102, 1, 0)]),
    (("0x209FC0u",), _queued(0x9FC0)),
    (("0x20F64Au",), [(0xF64A, 1, 0)]),
    (("wall_editor_arrow_count_ADDRESS",), [(0x9600, 1, 0)]),
    (("0x200000u | (uint16_t)game->free_object_stack[free_count]",
      "0x200000u | (uint16_t)game->free_object_stack[(uint16_t)game->free_object_stack[0]]", "0x200000u",
      "GAME_VARIABLES + player_block_offsets[player_index]",
      "GAME_VARIABLES + vine_scroll_stop_player_blocks[player_index]",
      "GAME_VARIABLES + treadmill_player_blocks[player_index]"), "a structure's own start"),
    (("GAME_VARIABLES",), "the whole of the variables cleared"),
    # accesses by address
    (("GAME_VARIABLES + distance_to_player_offsets[player_index]",), _words(0x8022, 3)),
    (("GAME_VARIABLES + direction_to_player_offsets[player_index]",), _words(0x801C, 3)),
    (("GAME_VARIABLES + chooser_trackball_offsets[kind]",), [(0xF062, 3, 4, 2)]),
    (("GAME_VARIABLES + pending_offset",), _COINS),
    (("bitmap_draw_buffer_ADDRESS", "address_of(last_object)", "address_of(last_object) - 0x2u",
      "address_of(last_object) - 0x4u", "address_of(last_object) - 0x8u", "address_of(last_object) - 0xAu",
      "address_of(last_object) - 0xEu", "address_of(last_object) - 0x10u", "address_of(last_object) - 0x14u",
      "address_of(last_object) - 0x16u", "address_of(object_cursor)", "address_of(object_cursor) - 0x2u",
      "address_of(object_cursor) - 0x4u", "address_of(object_cursor) - 0x8u",
      "address_of(object_cursor) - 0xAu", "address_of(object_cursor) - 0xEu",
      "address_of(object_cursor) - 0x10u", "address_of(object_cursor) - 0x14u",
      "address_of(object_cursor) - 0x16u"), _SCRATCH),
    (("0x209090u", "0x2090A0u"), "the address kept in palette_cycle_set"),
    (("bridge_0_load_ADDRESS",), [(0x9400, 0x50, 1, 1)]),
    (("bridge_1_load_ADDRESS",), [(0x9500, 0x50, 1, 1)]),
    (("load_list", "load_entry", "address_of(slot) + 1u"), [(0x9400, 0x50, 1, 1), (0x9500, 0x50, 1, 1)]),
    (("bridge_0_sag_ADDRESS",), _words(0x9450, 0x28)),
    (("bridge_1_sag_ADDRESS",), _words(0x9550, 0x28)),
    (("bridge_0_plank_count_ADDRESS",), _words(0xF0B0)),
    (("bridge_1_plank_count_ADDRESS",), _words(0xE542)),
    (("bridge_0_last_plank_ADDRESS",), _words(0xE5A4)),
    (("bridge_1_last_plank_ADDRESS",), _words(0xE5A6)),
    (("centipede_path_ADDRESS", "path_cursor_2", "path_cursor_2 - 0x2u", "0x32u",
      "address_of(path_cursor) * 4u + centipede_path_ADDRESS", "angle_or_path_cursor",
      "angle_or_path_cursor - 0x2u"),
     _words(0xD0EA, 0x200)),
    (("nearby_floor_blocks_ADDRESS",), _words(0x9F82, 0x10)),
    (("group_slots_ADDRESS",), _words(0x9F00, 0x40)),
    (("cleared_stages_ADDRESS",), _words(0xE5C4)),
    (("player_status_ADDRESS",), _bytes(0xE590, 3)),
    (("player_2_status_ADDRESS",), _bytes(0xE591)),
    (("players_finished_ADDRESS",), _bytes(0xE5E0, 3)),
    (("setting_advertise_sound_ADDRESS",), _bytes(0xF60E)),
    (("setting_coins_per_credit_ADDRESS",), _bytes(0xF60F)),
    (("setting_chute_1_multiplier_ADDRESS",), _bytes(0xF610)),
    (("setting_chute_2_multiplier_ADDRESS",), _bytes(0xF611)),
    (("setting_bonus_adder_ADDRESS",), _bytes(0xF612)),
    (("stage_order_copy_ADDRESS",), _words(0xF500, 0x11)),
    (("sound_queue_ADDRESS",), _bytes(0xED82, 0x7E)),
    (("sound_queue_write_ADDRESS",), _bytes(0xED81)),
    (("vblank_copies_ADDRESS", "vblank_copies_ADDRESS + copy_offset * 2u"),
     "the queue of copies: its records, written and read as records alone"),
    (("string_queue_ADDRESS", "cursor", "cursor - 0x2u", "cursor - 0x4u", "cursor - 0x6u"), "the queue of strings: records, as records alone"),
    (("palette_cycle_0_ADDRESS",), _bytes(0xCA00, 5)),
    (("palette_cycle_1_ADDRESS",), _bytes(0xCA05, 5)),
    (("part", "part_cursor", "part_cursor - 0x2u", "part_cursor - 0x4u", "part_cursor - 0x5u",
      "part_cursor - 0x6u"), _PARTS),
    (("ranking_ADDRESS",), "the ranking: its records, as records alone"),
    (("trackball_1_x_ADDRESS + current_object->player * 4u", "trackball_1_x_ADDRESS + player_number * 4u", "trackball_1_x_ADDRESS"), [(0xF062, 6, 2, 2)]),
    (("trackball_step_sums_ADDRESS",), _words(0xF0B6, 3)),
    (("inputs_released_ADDRESS",), [(0xF024, 1, 4, 4)]),
    (("mixer_text_blend_ADDRESS",), _words(0xF1C0, 0x10)),
    # (apply_video_registers copies 0x21 halfwords; the last is the opaque layer's byte and its pad, byte for byte
    # into the latched byte and its pad)
    (("nbg0_scroll_x_ADDRESS",), _words(0xF280, 0x20)),
    (("video_registers_latched_ADDRESS",), _words(0xF2C2, 0x20)),
    (("vram_script_dictionary_ADDRESS",), _words(0xF300) + _words(0xF304, 0x7E)),
    (("p1_coins_ADDRESS", "p2_coins_ADDRESS", "p3_coins_ADDRESS", "coin_counter_1_on_ADDRESS",
      "coin_counter_2_on_ADDRESS"), _COINS),
    (("escape_tens_digit_ADDRESS",), _words(0xE65A, 2)),
    (("free_object_stack_2_ADDRESS",), _words(0xEA10, 0x100)),
    (("group_leader_0_held_ADDRESS",), _bytes(0xE652)),
    (("group_leaders_1_3_held_ADDRESS",), _bytes(0xE654)),
    (("wall_editor_side_text_ADDRESS",), _bytes(0xDA43, 0xC)),
    (("eeprom_magic_ADDRESS", "eeprom_backup_ADDRESS"), "the EEPROM's block, copied whole"),
    (("eeprom_write_count_ADDRESS",), [(0xF60A, 1, 4, 4)]),
    (("address_of(current_player) + 1u", "address_of(current_player) + 2u", "address_of(current_player) + 4u",
      "address_of(current_player) + 8u", "address_of(current_player) + 0x10u",
      "address_of(current_player) + code_bits"), "the picture unpacker: current_player walks its buffer, no player"),
    # the HUD's blocks in a player's block, reached through the offsets the player keeps
    (("player_hud_gauge()",), _huds(0x142)),
    (("player_hud_portrait()",), _huds(0x172)),
    (("player_hud_ring_effect()",), _huds(0x1A2)),
    (("test_bookkeeping()",), "the bookkeeping screen (coins and credits, left alone): its accesses into"
     " current_object by address are NOT right in big-endian order"),
)
# ---- end of the byte order ----
# the cursors over the program's data as const pointers (coins and credits left as they are)
memory.DATA_CURSORS = True
import sig_rules  # noqa: E402
memory.SIGNATURE_RULES = sig_rules
import carried_rules  # noqa: E402  (after the signatures: the frame's values as variables, then the numbered names)
import numbered_rules  # noqa: E402
memory.AFTER_SIGNATURES = (carried_rules.run, numbered_rules.apply)
# (carried_rules takes the modes' scale as the pointer result_params leaves)
memory.POINTER_RESULTS = (r"run_game_mode|game_mode_\w+|event_12_stage_frame|attract_\w+|run_system_mode_frame"
                          r"|game_frame|run_frame_\w+")
memory.DATA_CURSORS_KEPT = frozenset({"coins", "coins.c"})
# the text, script and list cursors: many callers hand a register that also carries numbers, so a place put in it
# and handed at once goes through a cursor of its own
memory.DATA_CURSOR_SITES = True
memory.DATA_CURSOR_PLACES = (
    (None, r"\w*_texts\w*\[.*\]"), (None, r"text_entry\[0\]"),    # (tables of the texts' addresses)
    (None, r"TILE_SET_VRAM_SCRIPTS\(\w+\)\[\d+\]"),
    ("attract_title", r"0x644u"),
    ("queue_string_giving_scale", r"x"))    # (mode 0: x is the record)    # (a text in the program's data with no name)
# (move_input_test_cursors hands its text on as the sizes of what it draws)
# (the end of Sonic's walking and running animation sets, 2 bytes before the jump sets: no label of its own)
memory.ROM_PLACES = {0x11230C: ("sonic_attack_jump_animations", -2)}
# (a result only: nothing reads what comes in, so a leftover number there is never made a pointer)
memory.DATA_CURSOR_OUTPUTS = frozenset((name, "p_text") for name in ("queue_string_record", "queue_string_record_giving_palette"))
memory.ROM_RECORD_TABLES = frozenset({"floor_types", "spiked_roller_events"})    # (floor_attribute, event_offset: u16)
memory.DATA_CURSOR_NUMBERS = frozenset({("move_input_test_cursors", "text"), ("erase_text", "text")})
# (their variable is also tested or returned as a number)
memory.DATA_CURSOR_BOUNDS = frozenset({"erase_text", "load_tile_set", "erase_vram_script", "erase_vram_script_bytes"})
# the arrays of the state the C walks by address, as pointers to their elements, at their own width
memory.STATE_CURSORS = {
    "group_slots": ("uint16_t", "game->group_slots"),
    "nearby_floor_blocks": ("uint16_t", "game->nearby_floor_blocks"),
    "free_object_stack": ("uint16_t", "(uint16_t *)game->free_object_stack"),    # (int16_t: its halfwords written)
    # (player_status, player_2_status, player_3_status: three members in a row, walked from the first)
    "player_status": ("uint8_t", "(uint8_t *)game + offsetof(struct game, player_status)"),
    "players_finished": ("uint8_t", "game->players_finished"),
    "group_leader_0_held": ("uint8_t", "&game->group_leader_0_held"),
    "group_leaders_1_3_held": ("uint8_t", "&game->group_leaders_1_3_held"),
    "bridge_0_plank_count": ("uint16_t", "&game->bridge_0_plank_count"),
    "bridge_1_plank_count": ("uint16_t", "&game->bridge_1_plank_count"),
    "bridge_0_last_plank": ("uint16_t", "&game->bridge_0_last_plank"),
    "bridge_1_last_plank": ("uint16_t", "&game->bridge_1_last_plank"),
    "trackball_step_sums": ("uint16_t", "game->trackball_step_sums"),
    "bridge_0_sag": ("uint16_t", "(uint16_t *)&game->bridge_0_sag"),
    "bridge_1_sag": ("uint16_t", "(uint16_t *)&game->bridge_1_sag"),
    "escape_tens_digit": ("uint16_t", "(uint16_t *)&game->escape_tens_digit"),    # (then escape_units_digit)
    "sound_queue": ("uint8_t", "game->sound_queue"),
}
memory.STATE_OBJECTS = {
    name: ("struct palette_cycle", f"(struct palette_cycle *)&game->{name}")
    for name in ("palette_cycle_0", "palette_cycle_1")
}
memory.STATE_RECORDS = {
    "centipede_path": ("struct centipede_path_point", 4, "&game->centipede_path"),
    "string_queue": ("struct queued_string", 0xC, "&game->string_queue"),
}
# (no STATE_COPIES: a block over several members is copied value by value at its address, never by memcpy: the
# natural layout pads and orders each side's members its own way)
import number_places  # noqa: E402
import typed_places  # noqa: E402

memory.TYPED_REWRITES = typed_places.rewrites() + number_places.rewrites()
memory.LAST_GONE = typed_places.GONE
memory.RECORD_POINTER_CASTS = True
memory.ROM_POINTED = True
# (the FD1149 protection watches the write of cleared_stages (20E5C4) and picks the stage: runtime's machine.c,
# level_load_protection)
memory.STATE_WRITERS = {"cleared_stages": ("set_cleared_stages", "game->cleared_stages", """\
/* Sets cleared_stages and, by it, the stage to play (stage_order); no stage set-up is done yet */
static void set_cleared_stages(uint16_t count)
{
	game->cleared_stages = count;
	game->stage = read_unaligned16((const uint8_t *)stage_order_data + count * 2u);    /* (at an odd address) */
	game->stage_init_flags = 0u;
}

""")}
memory.STATE_PLACES = {
    "bridge_0_sag": "&game->bridge_0_sag", "bridge_1_sag": "&game->bridge_1_sag", "ranking": "&game->ranking",
    "vblank_copies": "&game->vblank_copies", "bitmap_draw_buffer": "&game->bitmap_draw_buffer",
    "wall_editor_arrow_count": "&game->wall_editor_arrow_count", "eeprom_write_count": "&game->eeprom_write_count",
    "trackball_1_x": "&game->trackball_1_x", "player_status": "&game->player_status",
}
memory.STATE_PLACES_MOVED = frozenset({"trackball_1_x"})
# ======== links: the places of the data the state's fields hold (22-12-2026) ========
# (the census: build/p100/rom_fields.txt) each field's bytes keep the original's address, as the code fields'; the C
# takes and gives typed pointers through generated pairs in game.h (tools/core field_accessors.py)
# (the walks over the data keep their typed pointers in every way of writing a function)
memory.WALK_NOTES_COPIED = True
# (the coin and bookkeeping screens of the test mode are left as they are)
# (a queued string's address as string_queue keeps it: an entry never written this boot is still drawn when the
# count says so, ranking_initials at 4700, and holds 0 or what the RAM held)
memory.ROM_OR_RAM = (("draw_queued_strings", "text"),)
memory.ROM_ACCESSORS_KEPT = ("test_coin_assignments", "test_coin_assignments_draw_main_page",
                             "test_coin_assignments_manual_page", "test_bookkeeping")
memory.ROM_ACCESSORS = {
    "object.animation": "struct frame_animation",
    "object.animate_sign.palette_list": "void",
    "object.screen_sign.palette_list": "void",
    "object.fire_vent.palette_list": "void",
    "object.eggman_speech.script": "void",
    "object.geyser_front.next_listed_geyser": "void",
    "player.hud_gauge_anim": "void",
    "player.hud_ring_effect_anim": "void",
    "palette_cycle.frames": "void",
    "object.player_view.palette_list": "struct player_palette_list",
    "game.section_end_list": "uint16_t",
    "object.speed_x": "void",
    "player.path_pointer": "struct player_path_step",
    "object.fire_front.path": "struct chase_step_with_limit",
    "game.test_cursor_positions": "struct text_cell_position",
    "object.drop_icicle_row.path": "struct icicle_dropper_step",
    "object.animate_hud.anim": "struct hud_step_list",
    "object.check_player.palette_list": "struct player_palette_list",
    "object.part_list": "void",
    "game.demo_input": "struct demo_header",
    "object.how_to_play_button_hand.next_press": "struct how_to_play_button_press",
    "object.ram_target.damage_script": "struct ram_target_damage_step",
    "object.fireball_emitter.shot": "struct fireball_shot",
    "object.river_raft_spawner.entry": "struct river_raft_entry",
    "object.x": "void",
    "object.y": "void",
    "object.map_eggman.gesture_list": "int8_t",
    "object.update_ring_tally_panel.result_frames": "struct ring_tally_result_faces",
    "game.section_limit_x_list": "int16_t",
    "game.wall_spawn_cursor": "struct wall_spawn",
    "object.rising_saw.path": "struct chase_step_with_limit",
    "game.roller_part_frame_cursor": "uint8_t",
    "object.machine_fire.path": "struct machine_fire_script_step",
    "game.fire_vent_cursor": "struct fire_vent_spawn",
    "object.door_wall.fragment": "struct door_fragment",
    "object.bridge_fire.path": "struct bridge_fire_script_entry",
    "object.lava_flow.path": "struct chase_step_with_limit",
    "object.icicle_dropper.path": "struct icicle_dropper_step",
    "object.propeller_machine.path": "struct chase_step_with_limit",
    "object.z": "void",
    "object.ending_eggman_fly_in.path": "struct screen_point",
    "game.section_limit_y_list": "int16_t",
    "object.floor_z": "void",
    "game.player_handler_list": "void",
    "object.frames": "void",
    "game.floor_block_bounds": "struct floor_outline_list",
    "game.handler_spawn_cursor": "struct handler_spawn_record",
    "game.group_spawn_cursor": "struct group_spawn_record",
    "object.group_leader_move.path": "struct chase_step_at_scroll",
    "game.group_spawn_cursor_2": "struct group_spawn_record",
    "game.ring_spawn_cursor": "struct ring_row",
    "object.scenery_sprite.palette_list": "void",
    "object.biting_head_view.path": "void",
    "object.spiked_roller.path": "struct spiked_roller_chase_step",
    "object.palette_list": "void",
    "game.catapult_pair_template": "void",
    "object.burning_boulder.path": "struct chase_step_with_limit",
    "object.lava_rock.palette_list": "void",
    "object.group_slot_trigger.next_trigger": "struct group_slot_trigger_record",
    "object.tornado.path": "struct tornado_path_step",
    "object.quicksand.palette_list": "void",
    "object.sand_block_leader.path": "struct chase_step_at_scroll",
    "object.geyser_front.path": "struct chase_step_with_limit",
    "object.geyser_front.row_pattern": "uint8_t",
    "object.spawn_listed_geyser.next_listed_geyser": "struct listed_geyser",
    "object.waterfall.path": "struct chase_step_at_scroll",
    "object.geyser_line.path": "struct geyser_line_step",
    "object.player_object_climb.palette_list": "struct player_palette_list",
    "game.scroll_drift_block": "struct floor_block",
    "object.flash_hurt_palette.palette_list": "struct player_palette_list",
    "object.follow_player_path.palette_list": "struct player_palette_list",
    "object.animate_ending.body_frames": "uint16_t",
    "game.event_0f_message_cursor": "struct event_0f_message",
    "game.stage_06_lightning_cursor": "struct stage_06_lightning_strike",
    "game.scroll_mode_script": "struct scroll_mode_step",
    "game.current_restart_point": "struct restart_point",
    "game.floor_blocks": "void",
    "game.stage_event_cursor": "struct stage_event",
}

# the noise report counts the sound program's memory model too (noise_report.SOUND_KINDS)
SOUND_MODEL = True
# ... and its ports, block copies and reads of the state by place (noise_report.SOUND_BOARD_MEASURES)
SOUND_BOARD_MEASURES = True
# the RAM the program shares as its state, one structure the C reaches through sound (z80/emit.py: memory.STATE for the
# sound program; sound_symbols.txt's arrays its blocks)
SOUND_STATE = "sound"
# its pointers moved by a register that holds a record's size (add hl,de; add ix,de), and those of the paged records
SOUND_WALK_HELD = True
SOUND_PAGED_WALKS = True
SOUND_HELD_MOVES = True
# LD (HL),0 then LDIR one byte on, as a fill_block of what it clears
SOUND_FILLS = True
# a register's constant as the address of the reads and writes in the blocks after its own
SOUND_CONSTANTS_ACROSS = True
# (the split bytes that hold the pair's on every way into a block are not put back there)
SOUND_PAIRS_ACROSS_BLOCKS = True
# the program's tables are read by name through pointers the runtime sets (src/sound/tables.c)
SOUND_LOADED_TABLES = True
# the tables of links whose records the C reads through arrays of pointers the runtime makes (sound_cpu.c),
# instruments[program], songs[song], read by name where the program calls read_table_word (z80/links.py); 256 entries each, so
# that any 8-bit index reads the word the Z80 reads there
SOUND_LINK_TABLES = frozenset({"instruments", "drum_kits", "pcm_sample_headers", "songs", "sound_groups", "fm_patches",
                               "part_templates", "vibrato_presets"})
SOUND_TABLE_READERS = {"read_table_word": SOUND_LINK_TABLES}
SOUND_LINK_REACH = dict.fromkeys(SOUND_LINK_TABLES - {"fm_patches"}, 0x100)    # (fm_patches has its 256)
# the pointers to FM voices the C keeps apart from the shared RAM (sound_host, host.c),
# whose address sound_project puts into the RAM's bytes after each run of the program (runtime/src/sound_cpu.c)
SOUND_HOST_LINKS = frozenset({"new_fm_voice", "next_fm_voice", "vibrato_voice"})

# the sequence players as typed pointers, as OutRunners': a player a call hands back (clear_player,
# select_channel_player: sound_symbols.txt's handback lines) stays one and the walk goes on from it, "add a,h; ld h,a"
# moves it as many players, its pushes and its EX DE,HL copies are pointers, a parameter that walks its fields is one
# (SOUND_TYPED_POINTERS) and its position and playlist are one 16-bit access each
SOUND_WALK_HANDED = True
SOUND_PAGE_STEPS = True
SOUND_STATE_SLOTS = frozenset({("step_player", "sequence_player"), ("playlist_command", "sequence_player"),
                               ("play_midi_message", "sample_voice"), ("allocate_sample_voice", "sample_voice"), ("sound_main_loop", "fm_voice")})
SOUND_ENTRY_OFFSETS = True
SOUND_RESULT_HANDBACKS = True
SOUND_ROM_MOVES = True
SOUND_PASSED_RECORDS = frozenset({"fm_voice"})
SOUND_SLOT_WEBS = frozenset({"play_midi_message", "allocate_sample_voice"})
SOUND_SLOT_WEB_BYTES = True
SOUND_TEMPS = frozenset({("poll_sound_command", "sequence_player"), ("start_song", "sequence_player")})
SOUND_TYPED_POINTERS = True
SOUND_PAGE_SLOTS = True
SOUND_PAIR_ACCESSES = frozenset({"sequence_player.position", "sequence_player.playlist"})
# the lines that follow the board's addresses where no rule of the core has a form (z80/rewrites.py)
# general rules of the core's over the sound C (z80/sound_rules.py)
SOUND_DEAD_NAMES = {"fade_player_volume.queue_pointer": "queue_next"}    # (parameters narrowed to a byte: their names)
SOUND_STATE_ARRAYS = {"midi_queue": ("page", 0xE100), "channel_controls": ("bytes", None),
                      "channel_pitch_bends": ("words", None), "fm_voices": ("records", "FM_VOICE_ADDRESS")}
SOUND_DATA_RUNS = {"fm_fnum_tables": "fm_fnumber", "pcm_pitch_tables": "pcm_pitch_step"}
SOUND_DATA_STEPS = {"drum_note": 4}
# ... and over the finished C, the processor's ways out (z80/sound_tidy.py)
# tables of the data the C does not read (the voices are numbered)
SOUND_UNREAD_TABLES = ("voice_chip_channels",)
SOUND_TIDY = True
# which voice a pointer is, by name (runtime/src/sound_program_data.c)
SOUND_DIFFERENCE_NAMES = {"sound->voices": "voice_number", "sound->sample_voices": "voice_number"}
# copies it leaves: their name says what the byte is there
SOUND_KEPT_COPIES = {"play_midi_message": ("controller", "note_number")}
# names that say what each value is, for those the processor's registers had
SOUND_LOCAL_NAMES = {
    "handle_midi_message": {"channel_and_index_high": "channel", "channel_and_index_low": "message_start",
                            "parts_left_and_byte": "status_copy"},
    "play_midi_message": {"bc": "velocity_byte", "byte_copy": "data_byte", "ignored8": "unused_byte",
                          "ignored16": "unused_copy", "carry": "sign_bit", "hl_2": "level_product_word",
                          "saved_detune": "detuned_bend", "voice_chip_channel": "walked_voice", "voice_number": "voice_turn"},
    "scan_drum_note_voices": {"note_and_velocity_high": "note", "note_and_velocity_low": "velocity"},
    "allocate_sample_voice": {"note_velocity": "velocity", "saved_detune": "detuned_bend"},
    "note_off": {"ignored8": "unused_byte", "ignored16": "unused_copy"},
    "retune_voice": {"loop_count": "walk_count", "register_value": "number_read"},
    "read_midi_byte": {"p_byte_copy": "p_word"},
    "apply_fm_music_volume": {"hl": "product"},
    "apply_fm_channel_volume": {"hl": "product"},
    "poll_sound_command": {"player_in_de": "named_player"},
    "step_player": {"player_address": "player", "carry": "low_bit"},
}
# the parameters' types of the functions the C calls that it does not hold (sound/layer.h): a cast to them says nothing
SOUND_CALL_TYPES = {"sampled_voice": ("uint8_t",), "sampled_level": ("uint8_t", "uint8_t"),
                    "sampled_retune": ("uint8_t", "uint16_t"), "sampled_pitch": ("uint8_t", "uint16_t"),
                    "sampled_pan": ("uint8_t", "uint8_t"), "sampled_note_off": ("uint8_t",),
                    "sampled_prepare": ("uint8_t",), "sampled_load": ("uint8_t", "uint8_t", "uint8_t"),
                    "sampled_note_on": ("uint8_t", "uint8_t"), "sampled_cut": ("uint8_t", "uint8_t")}
from sound_rewrites import REWRITES as SOUND_REWRITES  # noqa: E402
# step_player pops the player it pushed, its low byte 0 (PUSH IX; POP DE before start_song)
SOUND_PAGE_POPS = frozenset({"step_player"})
# The functions that are the sound layer's business, the chips' (z80: decompile_sound.layer_functions): their bodies are
# runtime/src/sound_layer_chips.c's, and tools/sound_rewrites.py says their calls as events of sound/layer.h
SOUND_LAYER_FUNCTIONS = frozenset({
    "write_pcm_register", "copy_sample_page", "init_pcm_chip", "init_pcm_tracks", "start_pcm_sample", "refill_pcm_voice",
    "write_fm1", "write_fm1_part2", "write_fm2", "write_fm2_part2", "write_fm_global", "write_fm_channel", "load_fm_patch",
    "init_fm_chips",
    # (poll_sound_command's lookup: sound_list_header, runtime/src/sound_program_data.c)
    "read_table_word",
})
# functions whose whole bodies are the runtime's and that the C goes on calling (runtime/src/sound_program_data.c):
# the step through a song, with the bank's port
SOUND_RUNTIME_FUNCTIONS = frozenset({"next_sequence_byte"})
# drivers nothing calls, which only drive a chip the board does not have: left out of src/sound, each with why
SOUND_UNUSED_DRIVERS = {
    "receive_midi_byte": "a byte from the 8251 USART's port (MIDI in) into midi_queue: nothing calls it",
    "send_midi_byte": "a byte out of the USART: nothing calls it",
    "reset_midi_errors": "the USART's error reset: only the two above call it",
    "init_midi_port": "the USART's set-up: nothing calls it",
    "find_lowest_player": "no driver: it reads three players by a byte's place in them: nothing calls it",
}
# sound.h keeps only what the C uses of the board's ports, addresses and macros (decompile_sound.without_unused)
SOUND_HEADER_USED_ONLY = True
# the state is the C's own (z80/own_layout.py): struct sound's members laid out by the compiler, its links pointers; the
# original's places in the RAM shared with the game are the projection's alone
# the C the repository keeps has no timing call: the program runs at fixed rates (runtime/src/sound_schedule.c); the one
# with them (decompile_sound.py --timed --out build/sound/timed) is the reference comparison's (z80/untime.py)
SOUND_TIME_CALLS = False
SOUND_PROJECTION_FILE = "runtime/src/sound_projection.c"
SOUND_OWN_LAYOUT = {
    # (the original's walks of 20 voices: the 8 sample voices and the 12 FM voices after them)
    "merged": {"voices": ("voice", (("sample_voices", "sample_voice"), ("fm_voices", "fm_voice")))},
    "copied": ("midi_part",),    # (part_templates' records, whole)
    "kept": {"sequence_player": ("position", "playlist")},    # (runtime/src/sound_program_data.c's)
    "counts": {"sound.channel_pitch_bends": 16, "sound.channel_vibrato_presets": 16, "sound.midi_queue": 256},
    "links": {
        "sound.next_fm_voice": ("struct voice *", "voice_address"),
        "sound.vibrato_voice": ("struct voice *", "voice_address"),
        "sound.new_fm_voice": ("struct voice *", "voice_address"),
        "voice.number": ("uint8_t", "voice_code"),
        "sequence_player.position": ("const uint8_t *", "song_address"),
        "sequence_player.playlist": ("const uint8_t *", "playlist_address"),
    },
    # (a position in the banked window, not in the ROM's first 40 KB)
    "extra": {"sequence_player": ("uint8_t position_banked;",)},
    # a voice is its number; the original's byte for it is the image's alone
    "converters": """/* a voice's number as the byte the original has for it: a sampled voice's RF5C68 channel, or the synthesizer's 80-8E
   (bit 3 the chip, bit 2 the part, bits 0-1 the channel) */
uint8_t voice_chip_code(uint8_t number)
{
	if (number < 8u)
		return number;
	const unsigned synth = number - 8u;
	return (uint8_t)(0x80u | synth / 6u << 3 | synth % 6u / 3u << 2 | synth % 3u);
}

uint16_t voice_code(const void *member)
{
	return voice_chip_code(*(const uint8_t *)member);
}

""",
}

# the game C's settings of this file that the sound program's decompile leaves at their defaults (decompile_sound.py)
SOUND_IGNORES = frozenset("""
    memory.CODE_ACCESSORS memory.CODE_COMPARES memory.CODE_FIELDS memory.CODE_OFFSET_FUNCTIONS
    memory.CODE_RETURNS memory.CODE_TABLES memory.CONVERTED_CALL_RESULTS memory.DATA_CURSORS
    memory.RESULT_PARAMS memory.RESULT_FROZEN memory.RESULT_UNREAD memory.SIGNATURE_RULES
    memory.AFTER_SIGNATURES memory.POINTER_RESULTS memory.DATA_CURSORS_KEPT memory.LAST_REWRITES
    memory.FINAL_REWRITES memory.NARROW_RMW memory.NARROW_RMW_BITS memory.DATA_CURSOR_BOUNDS
    memory.DATA_CURSOR_NUMBERS memory.DATA_CURSOR_PLACES memory.ALLOCATION_BEFORE memory.ALLOCATION_DEFINES
    memory.ALLOCATION_FORMS memory.ALLOCATION_LEAVE memory.ALLOCATION_SPARE memory.ALLOCATION_TEXTS
    memory.RESULT_ALLOCATORS
    memory.DATA_CURSOR_SITES memory.DATA_LAYOUT memory.EMPTY_LINKS memory.HOST memory.HOST_SYNCED
    memory.HOST_VARIABLES memory.LOADED_TABLES memory.OBJECT_ALLOCATORS memory.OBJECT_LEFTOVERS
    memory.LINK_TESTS memory.DEAD_ARGUMENTS memory.STATE_LINK_NUMBERS memory.STATE_LINK_POINTERS
    memory.OBJECT_LINKS memory.OBJECT_LINK_PAIR memory.OBJECT_TYPES memory.OBJECT_UNTYPED memory.PROGRAM_JOINS
    memory.STATE_OBJECTS memory.STATE_RECORDS memory.STATE_COPIES memory.ROM_POINTED
    memory.LAST_GONE memory.RECORD_POINTER_CASTS memory.TYPED_REWRITES memory.TREE_PASSES
    memory.OBJECT_STRICT
    memory.STATE_CURSORS memory.STATE_PLACES memory.STATE_PLACES_MOVED memory.STATE_WRITERS
    memory.ROM_RECORD_TABLES memory.ROM_PLACES memory.DATA_CURSOR_OUTPUTS
    memory.ROM_ACCESSORS memory.ROM_ACCESSORS_KEPT memory.ROM_FUNCTION memory.ROM_MACRO memory.ROM_OR_RAM
    memory.SOURCE_REWRITE memory.SOURCE_TYPES memory.STATE memory.STATE_BLOCKS memory.STATE_HEAD_ARRAYS
    memory.STATE_HOST_BLOCKS memory.STATE_HOST_ORDER memory.STATE_HOST_SPLIT memory.STATE_OVERLAYS
    memory.STATE_PIECE_ARRAYS memory.STATE_RECORD_UNIONS memory.STATE_REWRITES memory.TABLES_BY_NAME
    memory.TYPED_POINTERS memory.UNREAD_ADDRESSES memory.WALK_NOTES_COPIED pointers.ROM_FUNCTION
    pointers.RECORD_POINTERS pointers.RECORD_OFFSETS emit.TAIL_CALL_GLOBALS
""".split())

# ---- widths (widths1) ----
# variables take the signedness and width their reads want, casts that change no value go (core c_widths.py).
# The coins and the board's tests keep their text. video/*.c too since casts1: the video rules that match its text
# run before this pass.
memory.C_WIDTHS = {"keep": ("arcade/coins.c", "board_memory_tests.c", "projection.c")}

# ---- out parameters (widths2) ----
memory.C_OUT_PARAMS = {
    "structs": {"check_hit": {"name": "hit_test", "comment": "engine/contacts.c: what check_hit's tests leave."}},
}

# ---- shifts, demanded bits and loops (shifts1) ----
memory.C_DEMAND = {"keep": ("arcade/coins.c", "board_memory_tests.c", "projection.c", "table.c")}
# (nonzero: the counts of loops that the ROM's own lists and constants hold)
memory.C_IDIOMS = {"keep": ("arcade/coins.c", "board_memory_tests.c", "projection.c", "table.c"),
                   "nonzero": (r"SPRITE_PART_LIST\(\w+\)->count", r"VRAM_SCRIPT_\w+\(\*?\w+\)->count",
                               r"PALETTE_LOAD_LIST\(\w+\)->entry_count", r"bounds_list->count",
                               r"(?:roller_wall_fragment|ram_target_debris|lava_steam_puff|falling_rock|stage_00_rock)_count",
                               r"brick_wall_(?:bricks|dust)"),
                   # (each returns its argument where it finds nothing to do, and sets it before any other read)
                   "handed": ("check_zones", "check_walls", "keep_player_on_screen")}
# the layers' page registers are two halfwords (quadrants 0 and 1, 2 and 3), and the sprite control's high half is
# mixer_blend (core c_pairs.py)
memory.C_PAIRS = {"nbg0_pages": "pair", "nbg1_pages": "pair", "nbg2_pages": "pair", "nbg3_pages": "pair",
                  "mixer_sprite_control": "low"}

# ---- values put together piece by piece (parts1) ----
memory.C_RANGES = {"keep": ("arcade/coins.c", "board_memory_tests.c", "projection.c", "table.c")}

# ---- each access at its member's width (bits1) ----
# the word operations by address that change one halfword are done on it (layer_bit is below 16: the assets' check,
# tools/formats/stages.py layer_blending_from_text)
memory.NARROW_RMW = True
memory.NARROW_RMW_BITS = frozenset({"layer_bit_2"})
memory.LAST_REWRITES = (
    # the mixer's blend halfwords, walked and written by a typed pointer
    ("apply_stage_layer_blending", r"\bcursor = 0, ", ""),
    ("apply_stage_layer_blending", r", layer_shadow = 0;", r";\n\tuint16_t *layer_blend = NULL;"),
    ("apply_stage_layer_blending", r"\bcursor = mixer_text_blend_ADDRESS;",
     "layer_blend = &RAM16(mixer_text_blend_ADDRESS);"),
    ("apply_stage_layer_blending", r"mem_write16\(cursor, [^\n]*\n(\t*)cursor \+= 2u;",
     r"*layer_blend &= ~0x1000u;\n\1layer_blend++;"),
    ("apply_stage_layer_blending", r"\blayer_shadow = (GAME_VARIABLES [^\n]*);", r"layer_blend = &RAM16(\1);"),
    ("apply_stage_layer_blending", r"mem_write16\(layer_shadow, mem_read16\(layer_shadow\) ([&|]) ([^\n]*)\);",
     r"*layer_blend \1= \2;"),
    # the ranking: a record moved as a record; saved and read back field by field
    ("enter_ranking_initials_save_record", r"\brecord_initials = 0, record_rings = 0, ", ""),
    ("enter_ranking_initials_save_record", r"\t*record_rings = read_cursor->rings_long;\n", ""),
    ("enter_ranking_initials_save_record",
     r"record_initials = read_cursor->initials;\n\t*dest->rings_long = record_rings;\n\t*dest->initials = record_initials;",
     "*dest = *read_cursor;"),
    ("enter_ranking_initials_save_record",
     r"mem_write32\(copy_dest, copy_source->rings_long\);\n(\t*)copy_dest \+= 4u;\n\t*mem_write32\(copy_dest, copy_source->initials\);",
     r"mem_write16(copy_dest, copy_source->rings);\n\1mem_write8(copy_dest + 2u, copy_source->character);\n"
     r"\1mem_write8(copy_dest + 3u, copy_source->stages_reached);\n\1copy_dest += 4u;\n"
     r"\1mem_write8(copy_dest, copy_source->first_initial);\n\1mem_write8(copy_dest + 1u, copy_source->second_initial);\n"
     r"\1mem_write8(copy_dest + 2u, copy_source->third_initial);\n\1mem_write8(copy_dest + 3u, copy_source->initials_pad);"),
    ("copy_ranking_records",
     r"mem_write32\(dest, mem_read32\(source\)\);\n(\t*)source \+= 4u;\n\t*dest \+= 4u;\n\t*mem_write32\(dest, mem_read32\(source\)\);",
     r"mem_write16(dest, saved_read16(source));\n\1mem_write8(dest + 2u, saved_read8(source + 2u));\n"
     r"\1mem_write8(dest + 3u, saved_read8(source + 3u));\n\1source += 4u;\n\1dest += 4u;\n"
     r"\1mem_write8(dest, saved_read8(source));\n\1mem_write8(dest + 1u, saved_read8(source + 1u));\n"
     r"\1mem_write8(dest + 2u, saved_read8(source + 2u));\n\1mem_write8(dest + 3u, saved_read8(source + 3u));"),
) + tuple(
    # two halfwords cleared, each by its own write (the bridges' sag, the groups' slots)
    (function, r"(\t*)mem_write32\((%s), fill_word\);" % place,
     r"\1mem_write16(\2, 0u);\n\1mem_write16(\2 + 2u, 0u);")
    # (the groups' slots are cleared through their own pointer: tools/typed_places.py's cursors)
    for function, place in (("compute_bridge_sag", "clear_dest"),))

# the longs stepped by halves where only one half takes part: the member of that half (the spiked rollers' events
# offset stays below 0x10000 as it steps)
_ROLLER = r"(\w+)->spiked_roller\."
_ROLLER_LONG = _ROLLER + r"event_offset_long"
memory.FINAL_REWRITES = (
    ("stage/game_modes.c", r"mem_write16\(layer_shadow, mem_read16\(layer_shadow\) \| ([^\n]*)\);", r"*layer_blend |= \1;"),
    ("objects/stage_03.c", r"set_halves32\(&" + _ROLLER_LONG + r", program_halves32\(&\1->spiked_roller\.event_offset_long\) \+ \(8u\)\);",
     r"\1->spiked_roller.event_offset += 8u;"),
    ("objects/stage_03.c", r"set_halves32\(&" + _ROLLER_LONG + r", \(program_halves32\(&\1->spiked_roller\.event_offset_long\) & 0xFFFFu\)"
     r" \| \((\w+) << 16u\)\);", r"\1->spiked_roller.roller_kind = \2;"),
    ("objects/stage_03.c", r"\(program_halves32\(&" + _ROLLER_LONG + r"\) >> 16u\)", r"\1->spiked_roller.roller_kind"),
    ("objects/stage_0a.c", r"\bpart_scale = mem_read32\((program_halves32\(&\w+->part_list\) \+ 8u)\);",
     r"part_scale = mem_read16(\1);"),
) + tuple(    # (into a halfword: the low half of the long is sprite_frame's)
    (name, r"\bpart_list = program_halves32\(&(\w+)->part_list\);", r"part_list = \1->sprite_frame;")
    for name in ("objects/stage_08.c", "objects/stage_0a.c", "objects/stage_10.c"))

# ---- check_hits' radius ends nowhere ----
# The five stage frames that call check_hits_giving_box hand its radius to check_platforms_giving_loads as the sag
# step, which only goes back (compute_bridge_sag sets its own before using it); after that call no frame reads it (in
# the screen wipe it lands in edges_done, of which update_screen_wipe reads only the upper byte, for a 0xFFFF test
# that cannot pass). So the parameters go, from the last reader back. check_hit's radius stays in its struct
_CONTACTS = "engine/contacts.c"
for _name, _old, _new in (
        (_CONTACTS, "uint32_t *p_edge_or_centre_y, uint32_t *p_radius, ", "uint32_t *p_edge_or_centre_y, "),
        ("game.h", "uint32_t *p_edge_or_centre_y, uint32_t *p_radius, ", "uint32_t *p_edge_or_centre_y, "),
        (_CONTACTS, "test.radius = *p_radius;", "test.radius = 0u;"),
        (_CONTACTS, "\t*p_radius = test.radius;\n", ""),
        (_CONTACTS, "radius = 0, centre_offset = 0", "centre_offset = 0"),
        (_CONTACTS, "&edge_or_centre_y, &radius, ", "&edge_or_centre_y, "),
        (_CONTACTS, "uint32_t *p_sag, uint32_t *p_sag_step, ", "uint32_t *p_sag, "),
        ("game.h", "uint32_t *p_sag, uint32_t *p_sag_step, ", "uint32_t *p_sag, "),
        (_CONTACTS, "uint32_t sag_step = *p_sag_step;", "uint32_t sag_step = 0;"),
        (_CONTACTS, "uint16_t sag_step = *p_sag_step;", "uint16_t sag_step = 0;"),
        (_CONTACTS, "\t*p_sag_step = sag_step;\n", ""),
        (_CONTACTS, "span = 0, sag_step = 0, ", "span = 0, "),
        (_CONTACTS, "&sag, &sag_step, &load_count", "&sag, &load_count"),
        (_CONTACTS, "&sag, &sag_step, p_load_count", "&sag, p_load_count")):
    memory.FINAL_REWRITES += ((_name, re.escape(_old), _new.replace("\\", "\\\\")),)
# (the five frames' calls of the two, by name: the routines beside them take the same variables)
memory.FINAL_REWRITES += tuple(
    (name, rf"((?:check_hits_giving_box|check_platforms_giving_loads)\([^\n]*?&carried_scale|"
           rf"(?:check_hits_giving_box|check_platforms_giving_loads)\([^\n]*?p_speed_value), &{radius}, &count, ",
     r"\1, &count, ")
    for name, radius in (("stage/events.c", "stage_number"), ("stage/game_modes.c", r"\w+")))

# ---- signs (casts1) ----
# (the projection's casts are not counted: it takes one for each read of a member that flips)
# (off in p1: cut half way in casts1; its session turns it on)
# memory.C_SIGNS = {"keep": ("arcade/coins.c", "board_memory_tests.c"), "apart": ("projection.c",)}

