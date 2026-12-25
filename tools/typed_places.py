"""LAST_REWRITES of the game: the places left as numbers, typed, on the functions' last text.

(function, pattern, replacement): a regex on the whole text that holds the function's definition ("game.h": the
prototypes), which must take something."""

import re

# (the overlay entries of the expressions these leave nowhere)
GONE = frozenset((
    "0x20B600u", "0x32u", "angle_or_path_cursor", "angle_or_path_cursor - 0x2u", "bridge_0_load_ADDRESS",
    "bridge_1_load_ADDRESS", "cursor", "cursor - 0x2u", "cursor - 0x4u", "cursor - 0x6u", "load_list", "path_cursor_2",
    "path_cursor_2 - 0x2u", "setting_bonus_adder_ADDRESS", "setting_chute_1_multiplier_ADDRESS",
    "setting_chute_2_multiplier_ADDRESS", "setting_coins_per_credit_ADDRESS", "vram_script_dictionary_ADDRESS"))


def _text(function, old, new):
    return (function, re.escape(old), new.replace("\\", "\\\\"))


def _drop(function, name):
    """the declaration of a local that nothing uses any more"""
    return (function, rf"\t(?:uint32_t) {name} = 0;\n|\b{name} = 0, |, {name} = 0(?=;)", "")


def _bridge():
    f = "check_platforms_giving_loads"
    yield f, (r"load_list = bridge_0_load_ADDRESS;\n(\t+)if \(OBJECT\(object\)->spawn_arg_2_high != 0u\)\n"
              r"\t+load_list = bridge_1_load_ADDRESS;\n\t+BRIDGE_LOAD\(load_list\)->count\+\+;\n"
              r"\t+\*p_load_count = BRIDGE_LOAD\(load_list\)->count;\n"
              r"\t+mem_write8\(load_list \+ \*p_load_count, (OBJECT\(object\)->member_number)\);"), (
        r"load = (struct bridge_load *)&game->bridge_0_load;\n\1if (OBJECT(object)->spawn_arg_2_high != 0u)\n"
        r"\1\tload = (struct bridge_load *)&game->bridge_1_load;\n\1load->count++;\n"
        r"\1*p_load_count = load->count;\n\1((uint8_t *)load)[*p_load_count] = \2;\n\1load_list = address_of(load);")
    yield _text(f, "uint32_t sag_load_list = 0, object = 0;",
                "uint32_t object = 0;\n\tstruct bridge_load *load = NULL, *sag_load_list = NULL;")
    for side in "01":
        yield _text(f, f"sag_load_list = bridge_{side}_load_ADDRESS;",
                    f"sag_load_list = (struct bridge_load *)&game->bridge_{side}_load;")
    yield _text(f, "compute_bridge_sag(pointer_if_any(sag_load_list)", "compute_bridge_sag(sag_load_list")


def _planks():
    results, pick, build = (f"spawn_object_groups_2_{part}" for part in ("giving_count", "pick_bridge", "build_group"))
    for side in "01":
        yield _text(results, f"spawn_object_groups_2_build_group(record, bridge_{side}_plank_count_ADDRESS,",
                    f"spawn_object_groups_2_build_group(record, &game->bridge_{side}_plank_count,")
    yield _text(pick, "uint32_t plank_count_var = 0;", "uint16_t *plank_count_var = NULL;")
    for side in "01":
        yield _text(pick, f"plank_count_var = bridge_{side}_plank_count_ADDRESS;",
                    f"plank_count_var = &game->bridge_{side}_plank_count;")
    yield _text(pick, "mem_write16(plank_count_var, mem_read16(plank_count_var) + 1u);", "*plank_count_var += 1u;")
    yield _text(build, "mem_write16(plank_count_var, mem_read16(plank_count_var) + game->group_member_count);",
                "*plank_count_var += game->group_member_count;")
    for function in (build, "game.h"):
        yield _text(function, "uint32_t record, uint32_t plank_count_var,", "uint32_t record, uint16_t *plank_count_var,")


def _shapes():
    f = "fill_triangle"
    yield _text(f, "uint32_t span_cursor = 0;", "struct polygon_span *span_cursor = NULL;")
    yield _text(f, "span_cursor = bitmap_draw_buffer_ADDRESS;",
                "span_cursor = (struct polygon_span *)&game->bitmap_draw_buffer;")
    yield _text(f, "pointer_if_any(span_cursor)", "span_cursor")


def _palette_lists():
    loader, repeat = "load_palette_list_giving_colour", "repeat_palette_block"
    for function in (loader, "game.h"):    # (the plain version is in the same text)
        yield function, r"\b(load_palette_list(?:_giving_colour)?)\(uint32_t palette_list\b", r"\1(const uint8_t *palette_list"
    yield loader, r"PALETTE_LOAD_LIST\(palette_list\)", "((const struct palette_load_list *)palette_list)"
    yield loader, r"PALETTE_LIST_ENTRY\((palette_list(?: - 0x[0-9A-F]+u)?)\)", r"((const struct palette_list_entry *)(\1))"
    for function in (repeat, "game.h"):
        yield _text(function, "uint32_t *p_palette_list", "const uint8_t **p_palette_list")
    yield _text(repeat, "PALETTE_REPEAT_SOURCE(*p_palette_list)",
                "((const struct palette_repeat_source *)*p_palette_list)")
    callers = (("load_default_palettes", "default_palette_list"), ("map_intro_update", "tile_bank_0_palette_list"),
               ("run_title_screen", "tile_bank_1_palette_list"), ("init_nbg0_picture_screen", "tile_bank_1_palette_list"),
               ("load_credits_palettes", "tile_bank_1_palette_list"))
    for function, table in callers:
        yield function, rf"(load_palette_list(?:_giving_colour)?)\({table}_ADDRESS\)", rf"\1((const uint8_t *){table}_data)"
    yield _text("load_palette_set_and_backdrop_giving_tile_bank", "load_palette_list_giving_colour(palette_set)",
                "load_palette_list_giving_colour(rom_pointer(palette_set))")


def _dictionary():
    yield _text("run_vram_script_giving_cursor", "dictionary_cursor = vram_script_dictionary_ADDRESS;",
                "dictionary_cursor = 0u;")
    yield _text("vram_script_words_to_dictionary", "mem_write16(dictionary_cursor, tile);",
                "((uint16_t *)&game->vram_script_dictionary)[(uint8_t)dictionary_cursor >> 1] = tile;")


def _queued_string():
    f = "draw_queued_strings_giving_cursor"
    yield _text(f, "cursor = cursor * 0xCu + string_queue_ADDRESS;",
                "entry = (const struct queued_string *)&game->string_queue + cursor;\n"
                "\t\tcursor = address_of(entry) + 6u;")
    yield f, r"\t+cursor \+= 2u;\n", ""
    yield f, r"QUEUED_STRING\(cursor(?: - 0x[0-9A-F]+u)?\)->", "entry->"
    yield f, r"(\tuint32_t char_code = 0, [^\n]*\n)", r"\1\tconst struct queued_string *entry = NULL;\n"


def _path():
    f = "centipede_chase"
    yield f, (r"path_cursor = pointer_if_any\(path_write_index - 1u\);\n\t+if \(path_write_index == 0u\)\n"
              r"\t+path_cursor = pointer_to\(0x32u\);\n(\t+)path_cursor = pointer_to\(address_of\(path_cursor\) \* 4u \+ "
              r"centipede_path_ADDRESS\);"), (
        r"path_cursor = (struct centipede_path_point *)&game->centipede_path\n"
        r"\1\t+ (path_write_index == 0u ? 0x32u : path_write_index - 1u);")
    for function, cursor in (("centipede_chase", "write_cursor"), ("centipede_move", "angle_or_path_cursor")):
        yield function, (rf"{cursor} = \(uint8_t\)current_object->centipede\.path_write_index \* 4u \+ "
                         rf"centipede_path_ADDRESS;\n(\t+)CENTIPEDE_PATH_POINT\({cursor}\)->projected_x = "
                         rf"(current_object->projected_x);\n\t+{cursor} \+= 2u;\n\t+"
                         rf"CENTIPEDE_PATH_POINT\({cursor} - 0x2u\)->projected_y = (current_object->projected_y_int);"), (
            r"path_point = (struct centipede_path_point *)&game->centipede_path\n"
            r"\1\t+ (uint8_t)current_object->centipede.path_write_index;\n"
            r"\1path_point->projected_x = \2;\n\1path_point->projected_y = \3;")
    yield _text("centipede_chase", "write_cursor += 2u;\n\t\tcentipede_hop",
                "write_cursor = address_of(path_point + 1);\n\t\tcentipede_hop")
    yield "centipede_move", (r"(current_object->centipede\.path_write_index\+\+;\n\t+)angle_or_path_cursor \+= 2u;"), (
        r"\1angle_or_path_cursor = address_of(path_point + 1);")
    yield _text("centipede_chase", "struct centipede_path_point *path_cursor = NULL;",
                "struct centipede_path_point *path_cursor = NULL, *path_point = NULL;")
    yield "centipede_move", r"(\tuint32_t angle_or_path_cursor = 0, [^\n]*\n)", (
        r"\1\tstruct centipede_path_point *path_point = NULL;\n")


def _state():
    f = "check_stage_clear_giving_count"
    yield _text(f, "uint8_t *finished_flag = NULL;",
                "uint8_t *finished_flag = NULL;\n\tconst uint8_t *player_state = NULL;")
    yield _text(f, "status = player_status_ADDRESS;",
                "player_state = (const uint8_t *)&game->player_status;\n\t\tstatus = address_of(player_state);")
    yield _text(f, "mem_read8(status)", "*player_state")
    yield f, r"(\t+)status\+\+;", r"\1player_state++;\n\1status = address_of(player_state);"
    f = "lava_rock_update"
    yield f, (r"block_or_slot_entry = group_slots_ADDRESS \+ current_object->lava_rock\.group_slot \* 2u;\n(\t+)"
              r"if \(\(int16_t\)mem_read16\(block_or_slot_entry\) < 0\)"), (
        r"group_slot = &game->group_slots[current_object->lava_rock.group_slot];\n"
        r"\1block_or_slot_entry = address_of(group_slot);\n\1if ((int16_t)*group_slot < 0)")
    yield f, r"(\tuint32_t [^\n]*block_or_slot_entry = 0[^\n]*\n)", r"\1\tconst uint16_t *group_slot = NULL;\n"
    f = "test_coin_assignments_draw_main_page"
    for variable, name in (("setting", "coins_per_credit"), ("adder_setting", "bonus_adder"),
                           ("setting", "chute_1_multiplier"), ("setting", "chute_2_multiplier")):
        yield _text(f, f"{variable} = setting_{name}_ADDRESS;\n\tclamp_coin_setting({variable});",
                    f"clamp_coin_setting(&game->setting_{name});")
    for name in ("adder_setting", "setting"):
        yield _drop(f, name)
    for function in ("clamp_coin_setting", "game.h"):
        yield _text(function, "clamp_coin_setting(uint32_t setting)", "clamp_coin_setting(uint8_t *setting)")
    f = "clamp_coin_setting"
    yield _text(f, "mem_read8(setting)", "*setting")
    yield f, r"mem_write8\(setting, ([19])u\);", r"*setting = \1u;"
    f = "queue_vblank_copy_giving_entry"
    yield _text(f, "copy_entry = pointer_to(vblank_copies_ADDRESS + copy_offset * 2u);",
                "copy_entry = (struct vblank_copy *)(void *)((uint8_t *)&game->vblank_copies + copy_offset * 2u);")


def _data():
    yield _text("angle_of_vector_giving_octant", "mem_read8(angle_ratios_ADDRESS + dy)", "(&angle_ratios)[dy]")
    for function, record, table, size in (("place_message_box", "message_box_kind", "message_box_kinds", 8),
                                          ("place_screen_sign", "screen_sign_kind", "screen_sign_kinds", 6)):
        macro = record.upper()
        yield _text(function, f"kind = (uint16_t)kind * {size}u + {table}_ADDRESS;",
                    f"record = (const struct {record} *){table}_data + (uint16_t)kind;")
        yield function, r"\tkind \+= 2u;\n", ""
        yield function, rf"{macro}\(kind(?: - 0x[0-9A-F]+u)?\)->", "record->"
        yield function, r"(\)\n\{\n)", rf"\1\tconst struct {record} *record = NULL;\n\n"
    yield _text("spawn_walls_giving_parts", "WALL_KIND_PARTS(wall_kinds_ADDRESS + 6u + current_object->sprite_frame)",
                "((const struct wall_kind_parts *)((const uint8_t *)wall_kinds_data + 6u + current_object->sprite_frame))")
    f = "ice_launcher_update"
    yield f, (r"offset_record = ice_launcher_hitbox_offsets_ADDRESS \+ frame_index \* 2u;"), (
        "offset_pair = (const struct hitbox_offset_pair *)ice_launcher_hitbox_offsets_data + frame_index;")
    yield _text(f, "HITBOX_OFFSET_PAIR(offset_record)->x", "offset_pair->x")
    yield _text(f, "offset_record++;", "offset_record = address_of(offset_pair) + 1u;")
    yield _text(f, "HITBOX_OFFSET_PAIR(offset_record - 0x1u)->y", "offset_pair->y")
    yield f, r"(\tuint32_t [^\n]*offset_record = 0[^\n]*\n)", r"\1\tconst struct hitbox_offset_pair *offset_pair = NULL;\n"
    f = "load_stage_goal"
    yield _text(f, "goal_record = stage_goals[game->stage] + stage_goals_ADDRESS;",
                "goal = (const uint8_t *)stage_goals_data + stage_goals[game->stage];")
    yield f, r"\tgoal_record \+= 2u;\n|\tgoal_record = PAGE_ADD\(goal_record \+ 2u, 2u\);\n", ""
    yield f, r"STAGE_GOAL\(goal_record(?: - 0x[0-9A-F]+u)?\)", "((const struct stage_goal *)goal)"
    yield f, r"STAGE_GOAL_LINE_RANGE\(goal_record\)", "((const struct stage_goal_line_range *)(goal + 8u))"
    yield _text(f, "uint32_t goal_record = 0;", "const uint8_t *goal = NULL;")
    f = "init_stage_view"
    yield _text(f, "tile_set_cursor += stage_initial_tile_sets_ADDRESS;",
                "tile_sets = (const uint32_t *)(const void *)((const uint8_t *)stage_initial_tile_sets_data\n"
                "\t                                             + tile_set_cursor);")
    yield _text(f, "STAGE_START_TILE_SETS(tile_set_cursor)[0]", "*tile_sets")
    yield _text(f, "tile_set_cursor += 4u;", "tile_sets++;")
    yield f, r"(\tuint32_t [^\n]*tile_set_cursor = 0[^\n]*\n)", r"\1\tconst uint32_t *tile_sets = NULL;\n"
    f = "spawn_object_groups_2_build_group"
    yield _text(f, "member_record += stage_object_records_2_ADDRESS;",
                "record_2 = (const struct stage_object_record_2 *)(const void *)\n"
                "\t\t\t\t((const uint8_t *)stage_object_records_2_data + member_record);")
    yield f, r"\t+member_record \+= [24]u;\n", ""
    yield f, r"STAGE_OBJECT_RECORD_2\(member_record(?: - 0x[0-9A-F]+u)?\)->", "record_2->"
    yield f, r"(\tuint32_t [^\n]*member_record = 0[^\n]*\n)", r"\1\tconst struct stage_object_record_2 *record_2 = NULL;\n"


def _accessors():
    """stores of the state that name a table: by the field's accessor, so only it knows what the field holds"""
    f = "load_stage_map_pointers_giving_offset"
    yield f, (r"bounds_list = stage_floor_block_bounds_ADDRESS \+ (\*p_table_offset|table_offset);\n\t+game->floor_block_bounds = bounds_list;"), (
        r"game_set_floor_block_bounds(game, (const uint8_t *)stage_floor_block_bounds_data + \1);")
    yield _drop(f, "bounds_list")
    f = "ram_target_check_hits"
    yield f, (r"animation = script_record->animation \+ ram_target_damage_script_ADDRESS;\n(\t+)"
              r"current_object->animation = animation;"), (
        r"animation_place = (const uint8_t *)ram_target_damage_script_data + script_record->animation;\n"
        r"\1animation = address_of(animation_place);\n\1object_set_animation(current_object, animation_place);")
    yield f, r"(\tuint32_t animation = 0;\n)", r"\1\tconst uint8_t *animation_place = NULL;\n"
    f = "player_state_over_edge"
    for kind in ("sonic", "ray", "mighty"):
        yield _text(f, f"cursor = {kind}_near_edge_hang_animations_ADDRESS;",
                    f"near_hang_animations = {kind}_near_edge_hang_animations_data;")
    yield f, r"(\t+)(switch \(\(uint16_t\)current_player->ledge_side\))", (
        r"\1cursor = address_of(near_hang_animations);\n\1\2")
    yield _text(f, "current_object->animation = cursor;", "object_set_animation(current_object, near_hang_animations);")
    yield _text(f, "const void *far_hang_animations = NULL;",
                "const void *far_hang_animations = NULL, *near_hang_animations = NULL;")


def _bridge_curve():
    f = "compute_bridge_sag"
    yield _text(f, "clear_dest = bridge_sag_curve_ADDRESS;",
                "sag_depths = (const uint8_t *)bridge_sag_curve_data;\n\t\tclear_dest = address_of(sag_depths);")
    yield f, r"BRIDGE_SAG_DEPTHS\(clear_dest\)", "sag_depths"
    yield f, r"(\tuint32_t clear_dest = 0, [^\n]*\n)", r"\1\tconst uint8_t *sag_depths = NULL;\n"


def _runtime_sources():
    """the platform calls that read the program's data take its pointer (support.h)"""
    for call, table in (("video_program_cells", "text_font"), ("video_program_sprites", "sprite_list_header")):
        yield _text("*", f"{call}({table}_ADDRESS,", f"{call}_from({table}_data,")


def rewrites():
    return tuple(item for group in (_bridge, _planks, _shapes, _palette_lists, _dictionary, _queued_string, _path,
                                    _state, _data, _accessors, _bridge_curve,
                                    _runtime_sources) for item in group())
