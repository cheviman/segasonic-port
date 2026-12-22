# Name:        CMakeLists.txt
# Description: build of the SegaSonic runtime and its development tools
# Version:     0.1.0
# Created:     11-10-2026
# Modified:    21-10-2026
# Author:      Sebastian Toyos
cmake_minimum_required(VERSION 3.20)
project(segasonic C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Every executable lands in build/bin (SONIC_BIN_DIR), whatever the generator or configuration
set(SONIC_BIN_DIR ${CMAKE_SOURCE_DIR}/build/bin CACHE PATH "Where the executables go")
foreach(config IN ITEMS "" _DEBUG _RELEASE _RELWITHDEBINFO _MINSIZEREL)
	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY${config} ${SONIC_BIN_DIR})
endforeach()

# A development aid: everything built with AddressSanitizer
option(SONIC_ASAN "Build with AddressSanitizer" OFF)
if(SONIC_ASAN)
	if(MSVC)
		add_compile_options(/fsanitize=address /Zi)
		add_link_options(/DEBUG /INCREMENTAL:NO)
	else()
		add_compile_options(-fsanitize=address -fno-omit-frame-pointer -g)
		add_link_options(-fsanitize=address)
	endif()
endif()

# A development aid for processors that take a halfword or a word only at an address of its width (the Saturn's
# SH-2): GCC or Clang's UndefinedBehaviorSanitizer reports, once a place, every access the C makes through a type
# at an address that is not a multiple of its alignment (on stderr, "misaligned address")
option(SONIC_ALIGNMENT_CHECK "Build with -fsanitize=alignment (GCC or Clang)" OFF)
if(SONIC_ALIGNMENT_CHECK)
	if(MSVC)
		message(FATAL_ERROR "SONIC_ALIGNMENT_CHECK needs GCC or Clang")
	endif()
	add_compile_options(-fsanitize=alignment -fno-omit-frame-pointer -g)
	add_link_options(-fsanitize=alignment)
endif()

# A check of the C on a processor unlike the PC's (runtime/include/s32/byte_order.h): the compiler calls the
# runtime before every read and write of the decompiled C (src/), which keeps where each byte of the work RAM and
# of the sound board's RAM is in the V60's order, so that the state's hashes are of the memories as the V60 holds
# them on any processor
option(SONIC_BYTE_ORDER_CHECK "Keep where each byte of the RAM is in the V60's order (GCC)" OFF)
set(SONIC_BYTE_ORDER_FLAGS "")
if(SONIC_BYTE_ORDER_CHECK)
	if(NOT CMAKE_C_COMPILER_ID STREQUAL "GNU")
		message(FATAL_ERROR "SONIC_BYTE_ORDER_CHECK needs GCC")
	endif()
	add_compile_definitions(S32_BYTE_ORDER_CHECK)
	# (ThreadSanitizer's calls, one before every read and every write, which runtime/src/byte_order.c has in
	# place of its library, which is not linked; the C's memcpy, memmove and memset, which it does not call for,
	# say so themselves: s32/order_copies.h)
	set(SONIC_BYTE_ORDER_FLAGS -fsanitize=thread --param=tsan-instrument-func-entry-exit=0
		-include ${CMAKE_CURRENT_SOURCE_DIR}/runtime/include/s32/order_copies.h)
endif()

if(MSVC)
	add_compile_options(/W3 /utf-8)
	add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
	# The releases (SEGASONIC_STATIC_SDL2, below) carry the C runtime in the executables too: they need no
	# Visual C++ redistributable on the player's machine
	if(SEGASONIC_STATIC_SDL2)
		set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
		set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)    # (SDL2's targets too)
	endif()
endif()

# System 32 board model: part of the game (sound.c is the Z80's side of the board, video.c draws the frames,
# script.c drives the controls in test runs)
add_library(s32runtime STATIC
	runtime/src/machine.c
	runtime/src/io.c
	runtime/src/script.c
	runtime/src/sound.c
	runtime/src/memory_census.c
)
# The picture without the board's memories (runtime/include/video/native.h): the game's video layer keeps its own
# state and runtime/src/video_draw.c draws from it, in place of runtime/src/video.c. The frames' hashes compare
# (--video-hashes); the state's (--hashes) do not: the board's video memories stay as they started
option(SONIC_VIDEO_NATIVE "The picture from the game's own video state, not the board's memories" ON)
if(NOT SONIC_VIDEO_NATIVE)
	target_sources(s32runtime PRIVATE runtime/src/video.c)
endif()
if(SONIC_BYTE_ORDER_CHECK)
	target_sources(s32runtime PRIVATE runtime/src/byte_order.c)
endif()
target_include_directories(s32runtime PUBLIC runtime/include)
if(UNIX AND NOT APPLE)
	target_link_libraries(s32runtime PUBLIC m)    # (the C library's maths are apart there)
endif()

# The game's data: no executable carries the ROM or anything from it. The game loads its assets pack when
# it starts (runtime/src/game_data.c): tools/make_pack.py writes it beside the executables from assets/,
# which extract_assets.py takes out of the player's ROM set (rom/, its files or its .zip; SONIC_ROM picks
# another); a change to an asset goes into the pack. The reference runs the original code, so it reads
# the ROM set itself when it starts (runtime/src/rom_set.c). The ROM never goes into the repository.
# Without a ROM set (a build for another machine) nothing of the game's is made, only the executables
find_package(Python3 COMPONENTS Interpreter)
set(SONIC_ROM ${CMAKE_SOURCE_DIR}/rom CACHE PATH "The ROM set the assets are taken out of")
set(SONIC_ROM_FILES "")
if(IS_DIRECTORY ${SONIC_ROM})
	file(GLOB SONIC_ROM_FILES ${SONIC_ROM}/*)
elseif(EXISTS ${SONIC_ROM})
	set(SONIC_ROM_FILES ${SONIC_ROM})
endif()
add_library(sonic_data STATIC runtime/src/game_data.c runtime/src/rom_set.c runtime/src/inflate.c
	runtime/src/extract.c runtime/src/pack_layout.c runtime/src/extract_synth.c runtime/src/synth_designs.c)
target_include_directories(sonic_data PUBLIC runtime/include)
if(SONIC_ROM_FILES AND Python3_FOUND)
	file(GLOB_RECURSE SONIC_ASSET_FILES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/assets/*)
	# The formats are SegaSonic's (tools/formats) and the core's (tools/core, the arcade-decomp submodule)
	file(GLOB SONIC_FORMAT_TOOLS CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/tools/formats/*.py
		${CMAKE_SOURCE_DIR}/tools/core/formats/*.py)
	set(SONIC_ASSETS_PACK ${SONIC_BIN_DIR}/segasonic.assets)
	add_custom_command(OUTPUT ${SONIC_ASSETS_PACK}
		COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/extract_assets.py ${SONIC_ROM}
		COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/make_pack.py ${SONIC_ASSETS_PACK}
		DEPENDS ${SONIC_ROM_FILES} ${SONIC_ASSET_FILES} ${SONIC_FORMAT_TOOLS} ${CMAKE_SOURCE_DIR}/assets.json
			${CMAKE_SOURCE_DIR}/tools/fm_samples.py ${CMAKE_SOURCE_DIR}/tools/fm_designs.json
			${CMAKE_SOURCE_DIR}/extract_assets.py ${CMAKE_SOURCE_DIR}/tools/make_pack.py
			${CMAKE_SOURCE_DIR}/tools/sonic_rom.py ${CMAKE_SOURCE_DIR}/tools/core/asset_formats.py
			${CMAKE_SOURCE_DIR}/tools/core/data_formats.py
		COMMENT "Taking the assets out of the ROM set and packing them for the game")
	add_custom_target(sonic_assets ALL DEPENDS ${SONIC_ASSETS_PACK})
	add_dependencies(sonic_data sonic_assets)
else()
	message(STATUS "No ROM set at ${SONIC_ROM} (or no Python): no assets pack; the game needs one beside it")
endif()

# The translation scaffold the decompiler grew from: the V60 runtime plus the C tools/recompile.py writes
# from the user's ROM into build/generated, instruction by instruction (for comparisons only)
option(SEGASONIC_SCAFFOLD "Build the V60 translation scaffold (sonic_headless)" OFF)
file(GLOB SONIC_GENERATED CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/build/generated/*.c)
if(SEGASONIC_SCAFFOLD AND SONIC_GENERATED)
	add_library(sonic_program STATIC runtime/src/v60.c ${SONIC_GENERATED})
	target_include_directories(sonic_program PUBLIC runtime/include build/generated)
	target_link_libraries(sonic_program PUBLIC s32runtime)
	if(MSVC)
		target_compile_options(sonic_program PRIVATE /bigobj)
	endif()

	add_executable(sonic_headless ports/headless/main.c)
	target_compile_definitions(sonic_headless PRIVATE SEGASONIC_SCAFFOLD)
	target_link_libraries(sonic_headless PRIVATE sonic_program sonic_data)
elseif(SEGASONIC_SCAFFOLD)
	message(STATUS "No generated program yet: run tools/recompile.py to build the scaffold")
endif()

# The game: its runtime plus its C, src/ (tools/decompile.py writes it; SONIC_DECOMPILED_DIR picks another
# copy, such as one written with --trace for debugging)
set(SONIC_DECOMPILED_DIR ${CMAKE_SOURCE_DIR}/src CACHE PATH "The game's C (tools/decompile.py)")
file(GLOB_RECURSE SONIC_DECOMPILED CONFIGURE_DEPENDS ${SONIC_DECOMPILED_DIR}/*.c)
# The sound program: the game's C (src/sound) has no timing call and runs at fixed rates; SONIC_SOUND_TIMED builds, for
# the comparison with the reference, the C with them (tools/decompile_sound.py --timed --out build/sound/timed) on the
# Z80's timing model, with the layer that writes the board's sound chips
option(SONIC_SOUND_TIMED "The sound program on the original's time and chips (for the reference comparison)" OFF)
set(SONIC_SOUND_TIMED_DIR ${CMAKE_SOURCE_DIR}/build/sound/timed CACHE PATH "The sound program's C with its time")
if(SONIC_SOUND_TIMED)
	set(SONIC_SOUND_DIR ${SONIC_SOUND_TIMED_DIR})
	list(FILTER SONIC_DECOMPILED EXCLUDE REGEX "/sound/[^/]*[.]c$")
	file(GLOB SONIC_SOUND_C CONFIGURE_DEPENDS ${SONIC_SOUND_DIR}/*.c)
	list(FILTER SONIC_SOUND_C EXCLUDE REGEX "/sound_projection[.]c$")
	list(APPEND SONIC_DECOMPILED ${SONIC_SOUND_C} tools/sound_reference/sound_cpu.c
		tools/sound_reference/sound_layer_chips.c tools/sound_reference/sound_chips.c tools/sound_reference/ym3438.c
		tools/sound_reference/rf5c68.c)
else()
	set(SONIC_SOUND_DIR ${SONIC_DECOMPILED_DIR}/sound)
	list(APPEND SONIC_DECOMPILED runtime/src/sound_schedule.c runtime/src/sound_layer.c runtime/src/sampler.c)
endif()
if(SONIC_DECOMPILED)
	add_library(sonic_game STATIC runtime/src/game.c runtime/src/tables.c runtime/src/platform_board.c runtime/src/sound_data.c
		runtime/src/sound_events_log.c runtime/src/sound_program_data.c runtime/src/sound_projection.c ${SONIC_DECOMPILED})
	# (/O1 for the game's C: with /O2, MSVC 14.50 unrolls init_sprite_hardware's loop with float sums over registers
	# nothing loads in place of the step of its place, and its four writes fall on one register; tools/check_float.py
	# finds any such sum in the objects, as the game's C has no float)
	set(SONIC_GAME_FLAGS ${SONIC_BYTE_ORDER_FLAGS})
	if(MSVC)
		list(APPEND SONIC_GAME_FLAGS $<$<CONFIG:Release>:/O1>)
	endif()
	set_source_files_properties(${SONIC_DECOMPILED} PROPERTIES COMPILE_OPTIONS "${SONIC_GAME_FLAGS}")
	target_include_directories(sonic_game PUBLIC runtime/include ${SONIC_DECOMPILED_DIR} ${SONIC_SOUND_DIR})
	if(SONIC_SOUND_TIMED)
		target_compile_definitions(sonic_game PUBLIC SONIC_SOUND_TIMED)    # (the ports take the chips' samples)
	endif()
	target_link_libraries(sonic_game PUBLIC s32runtime sonic_data)
	if(SONIC_VIDEO_NATIVE)
		target_sources(sonic_game PRIVATE runtime/src/video_layer_native.c runtime/src/video_board.c
			runtime/src/video_lists.c runtime/src/video_draw.c)
		target_compile_definitions(sonic_game PUBLIC SONIC_VIDEO_NATIVE)
	else()
		target_sources(sonic_game PRIVATE runtime/src/video_layer.c)
	endif()
	if(MSVC)
		target_compile_options(sonic_game PRIVATE /bigobj)
	else()
		# variables are typed lvalues over the work RAM bytes (game/support.h)
		target_compile_options(sonic_game PRIVATE -fno-strict-aliasing)
	endif()

	# What the runtime has for the C of a later step of the decompilation (game/support.h), each to be on when
	# tools/game_profile.py makes src/ take it
	option(SONIC_HOST_WORLD "src/ keeps variables in the host's memory (struct world)" ON)
	option(SONIC_CODE_NUMBERS "src/ keeps the state's handlers as functions' numbers" ON)
	option(SONIC_ASSET_TABLES "src/ reads tables of the program's data by name (game_tables)" ON)
	option(SONIC_ASSET_LINK_TABLES "... and some of them hold links (game_link_tables)" OFF)
	foreach(setting IN ITEMS SONIC_HOST_WORLD SONIC_CODE_NUMBERS SONIC_ASSET_TABLES SONIC_ASSET_LINK_TABLES)
		if(${setting})
			target_compile_definitions(sonic_game PUBLIC ${setting}=1)
		endif()
	endforeach()
	if(SONIC_ASSET_TABLES)
		target_link_libraries(sonic_game PUBLIC sonic_data)    # (the pack's pieces)
	endif()

	# The program's data in the host's order (game/data_order.h), which a big-endian host needs: tools/data_order.py
	# writes the map of its values from the assets and the C. SONIC_DATA_ORDER_CHECK builds the map on any host and,
	# with SONIC_BYTE_ORDER_CHECK, says every read of the data at another width than the map's
	option(SONIC_DATA_ORDER_CHECK "Check the data's map against the C's reads (with SONIC_BYTE_ORDER_CHECK)" OFF)
	if(CMAKE_C_BYTE_ORDER STREQUAL "BIG_ENDIAN" OR SONIC_DATA_ORDER_CHECK)
		if(NOT SONIC_ASSET_TABLES OR NOT TARGET sonic_assets)
			message(FATAL_ERROR "The data's map needs SONIC_ASSET_TABLES, a ROM set (SONIC_ROM) and Python")
		endif()
		set(SONIC_DATA_MAP ${CMAKE_BINARY_DIR}/generated/data_order_map.c)
		add_custom_command(OUTPUT ${SONIC_DATA_MAP}
			COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/data_order.py --map ${SONIC_DATA_MAP}
				--src ${SONIC_DECOMPILED_DIR}
			DEPENDS ${SONIC_ASSETS_PACK} ${CMAKE_SOURCE_DIR}/tools/data_order.py ${SONIC_DECOMPILED_DIR}/ram.h
				${SONIC_DECOMPILED}
			COMMENT "Mapping the values of the program's data")
		target_sources(sonic_game PRIVATE runtime/src/data_order.c ${SONIC_DATA_MAP})
		target_compile_definitions(sonic_game PUBLIC SONIC_DATA_ORDER=1)
		add_dependencies(sonic_game sonic_assets)
	endif()

	# a development aid: every mem_read and mem_write of the game's C counted by its line
	# (sonic_game_headless --memory-census FILE; runtime/src/memory_census.c)
	option(SONIC_MEMORY_CENSUS "Count the game's memory accesses by line of C" OFF)
	if(SONIC_MEMORY_CENSUS)
		target_compile_definitions(sonic_game PUBLIC S32_MEMORY_CENSUS)
	endif()

	add_executable(sonic_game_headless ports/headless/main.c)
	target_link_libraries(sonic_game_headless PRIVATE sonic_game sonic_data)

	# The game in a window (ports/sdl2): SDL2 from the system, or on Windows the development package
	# unpacked in build/downloads/sdl2 (SDL2_DIR picks another), a library beside the executable; or, with
	# SEGASONIC_STATIC_SDL2 (the releases), SDL2 built from its own source into the executable
	option(SEGASONIC_STATIC_SDL2 "Build SDL2 from its source into the executables" OFF)
	if(SEGASONIC_STATIC_SDL2)
		include(FetchContent)
		FetchContent_Declare(SDL2 GIT_REPOSITORY https://github.com/libsdl-org/SDL.git GIT_TAG release-2.32.10
			GIT_SHALLOW TRUE)
		set(SDL_SHARED OFF CACHE BOOL "" FORCE)
		set(SDL_STATIC ON CACHE BOOL "" FORCE)
		set(SDL_TEST OFF CACHE BOOL "" FORCE)
		set(SDL_FORCE_STATIC_VCRT ON CACHE BOOL "" FORCE)    # (MSVC: the C runtime inside, as the game's)
		FetchContent_MakeAvailable(SDL2)
		set(SONIC_SDL2 SDL2::SDL2-static)
		set(SDL2_FOUND TRUE)
	else()
		set(SONIC_SDL2_UNPACKED "")
		if(WIN32)    # (the VC package: its libraries are Windows' only, a source tree shared with WSL has it)
			file(GLOB SONIC_SDL2_UNPACKED ${CMAKE_SOURCE_DIR}/build/downloads/sdl2/SDL2-*/cmake)
		endif()
		find_package(SDL2 CONFIG QUIET HINTS ${SONIC_SDL2_UNPACKED})
		set(SONIC_SDL2 SDL2::SDL2)
	endif()
	if(TARGET SDL2::SDL2main)
		list(APPEND SONIC_SDL2 SDL2::SDL2main)
	endif()
	if(SDL2_FOUND)
		# (an .app on macOS: SDL_GetBasePath is its Resources folder)
		add_executable(sonic WIN32 MACOSX_BUNDLE ports/sdl2/main.c ports/sdl2/settings.c ports/sdl2/first_run.c)
		target_link_libraries(sonic PRIVATE sonic_game sonic_data ${SONIC_SDL2})
		set_target_properties(sonic PROPERTIES MACOSX_BUNDLE_BUNDLE_NAME "SegaSonic arcade"
			MACOSX_BUNDLE_GUI_IDENTIFIER io.github.cheviman.segasonic-decomp)
		if(WIN32 AND NOT SEGASONIC_STATIC_SDL2)
			add_custom_command(TARGET sonic POST_BUILD
				COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL2::SDL2> $<TARGET_FILE_DIR:sonic>)
		endif()
		# the first run's letters (Kenney Mini, CC0; tools/make_font.py): beside the executable, or in the
		# .app's Resources on macOS
		if(APPLE)
			target_sources(sonic PRIVATE ports/sdl2/font/font.bmp)
			set_source_files_properties(ports/sdl2/font/font.bmp PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
		else()
			add_custom_command(TARGET sonic POST_BUILD
				COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/ports/sdl2/font/font.bmp
					$<TARGET_FILE_DIR:sonic>)
		endif()
	else()
		message(STATUS "No SDL2: the window port (sonic) is not built")
	endif()
else()
	message(STATUS "No game C in ${SONIC_DECOMPILED_DIR}: run tools/decompile.py")
endif()

# Development tools built on MAME's V60 code; never linked into the game
option(SEGASONIC_REFERENCE_TOOLS "Build the MAME-based reference tools" ON)
if(SEGASONIC_REFERENCE_TOOLS)
	add_executable(oracle
		tools/reference/oracle.cpp
		tools/reference/mame/v60d.cpp
	)
	target_include_directories(oracle PRIVATE tools/reference/stub tools/reference/mame)

	# MAME's Z80 disassembler, the reference tools/z80/disassembler.py is compared with
	add_executable(oracle_z80
		tools/reference/oracle_z80.cpp
		tools/reference/mame/z80/z80dasm.cpp
	)
	target_include_directories(oracle_z80 PRIVATE tools/reference/stub tools/reference/mame/z80)

	# MAME's System 32 video drawing the board model's frames: the frames the game's video has to match
	add_library(s32video_reference STATIC tools/reference/video/s32video.cpp)
	target_include_directories(s32video_reference PUBLIC tools/reference/video PRIVATE runtime/include)
	if(MSVC)
		target_compile_options(s32video_reference PRIVATE /wd4244 /wd4267 /wd4100 /wd4146)
	endif()

	# MAME's Z80 and RF5C68 and ymfm's YM3438 on the board model: the sound the game's has to match. The Z80
	# core's steps are written from z80.lst at build time, as MAME does
	set(SONIC_Z80_STEPS ${CMAKE_BINARY_DIR}/generated/cpu/z80/z80.hxx)
	add_custom_command(OUTPUT ${SONIC_Z80_STEPS}
		COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/generated/cpu/z80
		COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/reference/mame/z80/z80make.py z80
			${CMAKE_SOURCE_DIR}/tools/reference/mame/z80/z80.lst ${SONIC_Z80_STEPS}
		DEPENDS tools/reference/mame/z80/z80make.py tools/reference/mame/z80/z80.lst
		VERBATIM)
	add_library(s32sound_reference STATIC
		tools/reference/sound/s32sound.cpp
		tools/reference/ymfm/ymfm_opn.cpp
		tools/reference/ymfm/ymfm_adpcm.cpp
		tools/reference/ymfm/ymfm_ssg.cpp
		${SONIC_Z80_STEPS}
	)
	target_include_directories(s32sound_reference PUBLIC tools/reference/sound
		PRIVATE tools/reference/ymfm runtime/include ${CMAKE_BINARY_DIR}/generated)
	if(MSVC)
		target_compile_options(s32sound_reference PRIVATE /bigobj /wd4244 /wd4267 /wd4100 /wd4146 /wd4127)
	endif()

	add_executable(s32ref
		tools/reference/s32ref.cpp
		tools/reference/mame/v60.cpp
		tools/reference/mame/v60d.cpp
	)
	target_include_directories(s32ref PRIVATE tools/reference/stub tools/reference/mame)
	target_link_libraries(s32ref PRIVATE s32runtime sonic_data s32video_reference s32sound_reference)
	if(MSVC)
		# MAME's core marks error handlers [[noreturn]] even though they return uint32_t
		target_compile_options(s32ref PRIVATE /wd4646 /wd4244)
	endif()

	# The game's YM3438 and RF5C68 against ymfm's and MAME's, sample for sample, over s32ref's chip write
	# logs and synthetic sequences; the game's C is compiled in directly
	add_executable(chipcheck
		tools/reference/sound/chipcheck.cpp
		tools/sound_reference/ym3438.c
		tools/sound_reference/rf5c68.c
		tools/reference/ymfm/ymfm_opn.cpp
		tools/reference/ymfm/ymfm_adpcm.cpp
		tools/reference/ymfm/ymfm_ssg.cpp
	)
	target_include_directories(chipcheck PRIVATE tools/reference/sound tools/reference/ymfm runtime/include)
	if(MSVC)
		target_compile_options(chipcheck PRIVATE /wd4244 /wd4267 /wd4100 /wd4146 /wd4127)
	endif()
endif()
