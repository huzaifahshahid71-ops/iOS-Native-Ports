# Name:        anbernic.cmake
# Description: the build for Anbernic's H700 handhelds (the RG40XX H...) on their stock firmware: Sunset Riders Most Wanted Edition and
#              Sunset Riders Arcade, as Roms/PORTS' "Sunset Riders Most Wanted Edition.sh" and "Sunset Riders Arcade.sh" and their folder
#              ssriders/
# Version:     0.1.0
# Created:     10-12-2026
# Modified:    10-12-2026
# Author:      Sebastian Toyos
#
# Included by ports/devices.cmake with SSRIDERS_ANBERNIC (and the toolchain zig_aarch64.cmake: aarch64, glibc 2.35),
# as tmnt-port's. Both games are the computers' builds with their picture whole (SSRIDERS_HANDHELD: the whole screen,
# the game's 4:3 picture; no WIDE nor CONTROLS: the handheld's buttons as a game controller's), the handheld's MENU
# and volume keys (SSRIDERS_HANDHELD_KEYS), and with the firmware's SDL2: the executables are linked against a stand-in
# of its name (sdl2_stub.c) and SDL's headers (SSRIDERS_SDL2_INCLUDE, by default the development package in
# build/downloads/sdl2). The window port is written for SDL 3, which no handheld of these has (their firmware's own SDL
# 2.0.12, drawing through its Mali GPU): SSRIDERS_SDL2_LAYER gives the port SDL 3's names over SDL 2's
# (ports/sdl/sdl2_layer.h), and the build's last step says whether the games ask for any function newer than SDL 2.0.12
# (check_sdl.py). The build is PORTS's files without the assets, in build/bin/anbernic: the handheld makes the pack out
# of the player's ssriders.zip where none comes, and Sunset Riders Anbernic (ports/anbernic/maker), on the player's
# computer, writes PORTS with it from these and the player's ROM set (one assets pack in ssriders/, both games')

target_compile_definitions(ssriders_console_game PUBLIC SSRIDERS_HANDHELD SSRIDERS_HANDHELD_KEYS)

set(SSRIDERS_SDL2_INCLUDE "" CACHE PATH "SDL2's headers (the folder with SDL.h)")
if(NOT SSRIDERS_SDL2_INCLUDE)
	file(GLOB SSRIDERS_SDL2_INCLUDES ${CMAKE_SOURCE_DIR}/build/downloads/sdl2/SDL2-*/include)
	if(SSRIDERS_SDL2_INCLUDES)
		list(GET SSRIDERS_SDL2_INCLUDES 0 SSRIDERS_SDL2_INCLUDE)
	endif()
endif()
if(NOT EXISTS ${SSRIDERS_SDL2_INCLUDE}/SDL.h)
	message(FATAL_ERROR "No SDL.h in SSRIDERS_SDL2_INCLUDE (${SSRIDERS_SDL2_INCLUDE})")
endif()

# the stand-in for libSDL2-2.0.so.0, beside the build's own files (never in the package)
add_library(SDL2_device SHARED ports/anbernic/sdl2_stub.c)
set_target_properties(SDL2_device PROPERTIES OUTPUT_NAME SDL2-2.0 SUFFIX ".so.0" NO_SONAME ON
	LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/sdl2_device)
target_link_options(SDL2_device PRIVATE -Wl,-soname,libSDL2-2.0.so.0)

set(SSRIDERS_ANBERNIC_OUT ${SSRIDERS_BIN_DIR}/anbernic)    # (PORTS's files, beside Sunset Riders Anbernic)

# A game of the handheld: its executable in the folder ssriders ('name', the window port's sources)
function(ssriders_anbernic_game target name program)
	add_executable(${target} ${SSRIDERS_DEVICE_SOURCES})
	target_include_directories(${target} PRIVATE ${SSRIDERS_SDL2_INCLUDE})
	target_link_libraries(${target} PRIVATE ${program} ssriders_rom_set ssriders_7z SDL2_device m)
	target_compile_definitions(${target} PRIVATE SSRIDERS_HANDHELD SSRIDERS_HANDHELD_KEYS SSRIDERS_SDL2_LAYER)
	set_target_properties(${target} PROPERTIES OUTPUT_NAME ${name} RUNTIME_OUTPUT_DIRECTORY
		${SSRIDERS_ANBERNIC_OUT}/ssriders SKIP_BUILD_RPATH ON)    # (no path of this computer's in it: the handheld's
		                                                          #  loader finds its SDL2)
	foreach(config IN ITEMS _DEBUG _RELEASE _RELWITHDEBINFO _MINSIZEREL)
		set_target_properties(${target} PROPERTIES RUNTIME_OUTPUT_DIRECTORY${config} ${SSRIDERS_ANBERNIC_OUT}/ssriders)
	endforeach()
endfunction()

ssriders_anbernic_game(ssriders_anbernic "Sunset Riders Most Wanted Edition" ssriders_console_game)
ssriders_anbernic_game(ssriders_arcade_anbernic "Sunset Riders Arcade" ssriders_game)

# the launchers beside the folder; in it the console version's splash and CONTROLS' pictures. The assets pack is Sunset
# Riders Anbernic's, made from the player's ROM set with the rest of PORTS
add_custom_target(ssriders_anbernic_games ALL
	COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_SOURCE_DIR}/ports/anbernic/Sunset Riders Most Wanted Edition.sh"
		"${CMAKE_SOURCE_DIR}/ports/anbernic/Sunset Riders Arcade.sh" ${SSRIDERS_ANBERNIC_OUT}
	COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SSRIDERS_DEVICE_PICTURES} ${SSRIDERS_ANBERNIC_OUT}/ssriders
	DEPENDS ssriders_anbernic ssriders_arcade_anbernic
	COMMENT "Sunset Riders' PORTS files: build/bin/anbernic"
	VERBATIM)

# The games ask the handheld's SDL for nothing newer than it has (the firmware's 2.0.12): a function of a later SDL 2
# would stop them as they start, on the handheld alone. With the games, where there is a Python to run it
if(Python3_FOUND)
	add_custom_command(TARGET ssriders_anbernic_games POST_BUILD
		COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/ports/anbernic/check_sdl.py --headers ${SSRIDERS_SDL2_INCLUDE}
			--most 2.0.12 $<TARGET_FILE:ssriders_anbernic> $<TARGET_FILE:ssriders_arcade_anbernic>
		COMMENT "The games' SDL functions: none newer than SDL 2.0.12"
		VERBATIM)
endif()
