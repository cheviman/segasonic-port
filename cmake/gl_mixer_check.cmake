# Name:        gl_mixer_check.cmake
# Description: gl_mixer_check: the GPU's frames against the CPU's (tests/gl_mixer_check.c), over the scripts of tests/controls
# Version:     0.1.0
# Created:     25-12-2026
# Modified:    25-12-2026
# Author:      Sebastian Toyos
#
# A development tool: SDL 3 from the system, or on Windows the development package unpacked in build/downloads/sdl3
# (SDL3_DIR picks another). Without it, it is not built.
option(SEGASONIC_GL_CHECK "Build gl_mixer_check, the GPU's frames against the CPU's" OFF)
if(SEGASONIC_GL_CHECK AND TARGET sonic_game)
	set(SONIC_CHECK_SDL "")
	if(WIN32)
		file(GLOB SONIC_CHECK_SDL ${CMAKE_SOURCE_DIR}/build/downloads/sdl3/SDL3-*/cmake)
	endif()
	if(NOT TARGET SDL3::SDL3)    # (SEGASONIC_STATIC_SDL has built its own already)
		find_package(SDL3 CONFIG REQUIRED HINTS ${SONIC_CHECK_SDL})
	endif()
	# (ports/sdl/port_sdl.h is the window port's; alone, SDL 3's own names)
	if(NOT EXISTS ${CMAKE_SOURCE_DIR}/ports/sdl/port_sdl.h)
		file(WRITE ${CMAKE_BINARY_DIR}/generated/gl_mixer_check/port_sdl.h "#include <SDL3/SDL.h>\n")
	endif()
	add_executable(gl_mixer_check tests/gl_mixer_check.c ports/sdl/gl_mixer.c ports/headless/script.c
		ports/headless/state/state_notes.c ports/headless/state/state_places.c ports/headless/state/state_table.c)
	target_include_directories(gl_mixer_check PRIVATE ports/sdl ports/headless
		${CMAKE_BINARY_DIR}/generated/gl_mixer_check)
	target_compile_definitions(gl_mixer_check PRIVATE SEGASONIC_PACE_TEST)
	target_link_libraries(gl_mixer_check PRIVATE sonic_game sonic_data SDL3::SDL3)
	if(WIN32 AND NOT SEGASONIC_STATIC_SDL)
		add_custom_command(TARGET gl_mixer_check POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:gl_mixer_check>)
	endif()
endif()
