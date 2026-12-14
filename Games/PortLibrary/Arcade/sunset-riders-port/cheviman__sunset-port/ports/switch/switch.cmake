# Name:        switch.cmake
# Description: the Nintendo Switch build (devkitPro's toolchain): Sunset Riders Most Wanted Edition (the console version) and Sunset Riders
#              Arcade, each as the pieces of its .nsp (the NSO, main.npdm, the NACP and the icon, and the console's
#              pictures) and as an .nro (with the assets pack where this build has it)
# Version:     0.1.0
# Created:     10-12-2026
# Modified:    10-12-2026
# Author:      Sebastian Toyos
#
# Included by ports/devices.cmake when the toolchain is the Switch's (aarch64-none-elf-cmake), as tmnt-port's. Both
# games are the computers' builds with SDL 3 for the Switch (below: devkitPro's own branch of it): the picture whole
# (SSRIDERS_HANDHELD; SSRIDERS_SCREEN_WIDE: WIDE AUTO, 16:9 on its 1280 x 720), their menus with no EXIT (HOME leaves
# the game, SSRIDERS_SYSTEM_EXIT) and CONTROLS with the Switch's buttons and no keys (SSRIDERS_DEVICE_CONTROLS). A game
# reads the assets pack (ssriders.assets) from its own romfs, which a computer fills with the player's (the .nsp, made
# there with the player's keys by Sunset Riders NSP; or, where this build has the pack beside the executables,
# build/bin/ssriders.assets, the .nro: the player's own, never shared); with none there, from sdmc:/switch/ssriders/,
# where it takes the assets out of the player's ssriders.zip or .7z at its first start (main.c's find_assets). Each
# game its own title, in homebrew's range

set(SSRIDERS_SWITCH_DEFINITIONS SSRIDERS_HANDHELD SSRIDERS_SCREEN_WIDE SSRIDERS_SYSTEM_EXIT)
target_compile_definitions(ssriders_console_game PUBLIC ${SSRIDERS_SWITCH_DEFINITIONS} SSRIDERS_DEVICE_CONTROLS)

# SDL 3 for the Switch (Sebas on tmnt-port, 19-11-2026: "Probar SDL3 en Switch"). SDL's own Switch port is for those
# under Nintendo's NDA, and devkitPro has no package of SDL 3 yet: SDL is built here from devkitPro's own branch of it
# (github.com/devkitPro/SDL, switch-sdl-3.4: SDL 3.4.0 with libnx's video, sound and controllers; not released), the
# commit below by its archive's hash (the one in build/downloads/sdl3-switch-archive where it is there), into the
# games. A package of devkitPro's (switch-sdl3) is taken instead once there is one. As tmnt-port's switch.cmake
find_package(SDL3 CONFIG QUIET)
if(TARGET SDL3::SDL3)
	set(SSRIDERS_SWITCH_SDL SDL3::SDL3)
else()
	set(SSRIDERS_SWITCH_SDL_COMMIT c329016c0e338ab4397ad930f83330c9fe058348)
	set(SSRIDERS_SWITCH_SDL_SHA256 6047e4787f105ab4a0c6293ee3090ce5d1ebad112fcbe2a3e5a8874b0cc6f709)
	set(SSRIDERS_SWITCH_SDL_URL https://github.com/devkitPro/SDL/archive/${SSRIDERS_SWITCH_SDL_COMMIT}.tar.gz)
	if(EXISTS ${CMAKE_SOURCE_DIR}/build/downloads/sdl3-switch-archive/${SSRIDERS_SWITCH_SDL_COMMIT}.tar.gz)
		set(SSRIDERS_SWITCH_SDL_URL
			${CMAKE_SOURCE_DIR}/build/downloads/sdl3-switch-archive/${SSRIDERS_SWITCH_SDL_COMMIT}.tar.gz)
	endif()
	include(FetchContent)
	FetchContent_Declare(SDL3 URL ${SSRIDERS_SWITCH_SDL_URL} URL_HASH SHA256=${SSRIDERS_SWITCH_SDL_SHA256})
	set(SDL_SHARED OFF CACHE BOOL "" FORCE)
	set(SDL_STATIC ON CACHE BOOL "" FORCE)
	set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
	# On Windows devkitPro's CMake is MSYS2's, which writes SDL's precompiled header with a /d/... path in it, and
	# devkitPro's compiler, a Windows program, does not find it. There SDL's sources get SDL_internal.h included first
	# by the compiler's own option instead (the Switch's files of SDL count on it: without it they are empty)
	if(CMAKE_HOST_SYSTEM_NAME MATCHES "MSYS|CYGWIN|MINGW")
		set(CMAKE_DISABLE_PRECOMPILE_HEADERS ON)
	endif()
	FetchContent_MakeAvailable(SDL3)
	if(CMAKE_DISABLE_PRECOMPILE_HEADERS)
		target_compile_options(SDL3-static PRIVATE -include SDL_internal.h)
	endif()
	set(SSRIDERS_SWITCH_SDL SDL3::SDL3-static)
endif()

# devkitPro's tools: the NACP (the title's name, author and version), the NSO, main.npdm and the .nro
set(SSRIDERS_SWITCH_TOOLS $ENV{DEVKITPRO}/tools/bin)
find_program(SSRIDERS_NACPTOOL nacptool HINTS ${SSRIDERS_SWITCH_TOOLS} REQUIRED)
find_program(SSRIDERS_ELF2NSO elf2nso HINTS ${SSRIDERS_SWITCH_TOOLS} REQUIRED)
find_program(SSRIDERS_NPDMTOOL npdmtool HINTS ${SSRIDERS_SWITCH_TOOLS} REQUIRED)
find_program(SSRIDERS_ELF2NRO elf2nro HINTS ${SSRIDERS_SWITCH_TOOLS} REQUIRED)

# The HOME menu's icon, 256 x 256: the port's (ports/switch/icon.jpg, tools/make_icon.py), or this computer's own
# local/icon.jpg (local/ is never in the repository). Sunset Riders NSP takes a player's own instead
set(SSRIDERS_SWITCH_ICON ${CMAKE_SOURCE_DIR}/ports/switch/icon.jpg)
if(EXISTS ${CMAKE_SOURCE_DIR}/local/icon.jpg)
	set(SSRIDERS_SWITCH_ICON ${CMAKE_SOURCE_DIR}/local/icon.jpg)
endif()
set(SSRIDERS_SWITCH_PACK ${SSRIDERS_BIN_DIR}/ssriders.assets)
set(SSRIDERS_SWITCH_OUTPUTS "")

# A game of the Switch: its executable (the window port's own sources), in build/bin/switch/'folder' its .nsp's pieces
# (with 'pictures', read beside the game), which the computer's Sunset Riders NSP puts together with the player's assets
# and keys, and its .nro (the pictures in its romfs; the assets pack with them where this build has it)
function(ssriders_switch_game target name folder title_id program pictures)
	add_executable(${target} ${SSRIDERS_DEVICE_SOURCES})
	target_link_libraries(${target} PRIVATE ${program} ssriders_rom_set ssriders_7z ${SSRIDERS_SWITCH_SDL})
	target_compile_definitions(${target} PRIVATE ${SSRIDERS_SWITCH_DEFINITIONS})
	set_target_properties(${target} PROPERTIES SUFFIX ".elf")

	set(out ${SSRIDERS_BIN_DIR}/switch/${folder})
	set(romfs ${CMAKE_BINARY_DIR}/switch/${folder}_romfs)
	set(SSRIDERS_SWITCH_NAME ${name})
	set(SSRIDERS_SWITCH_TITLE_ID ${title_id})
	configure_file(${CMAKE_SOURCE_DIR}/ports/switch/npdm.json.in ${CMAKE_BINARY_DIR}/switch/${folder}.json @ONLY)

	set(copies "")
	set(romfs_copies COMMAND ${CMAKE_COMMAND} -E make_directory ${romfs})
	foreach(picture IN LISTS pictures)
		list(APPEND copies COMMAND ${CMAKE_COMMAND} -E copy_if_different ${picture} ${out})
		list(APPEND romfs_copies COMMAND ${CMAKE_COMMAND} -E copy_if_different ${picture} ${romfs})
	endforeach()
	add_custom_command(OUTPUT ${out}/main ${out}/main.npdm ${out}/control.nacp ${out}/icon.jpg
		COMMAND ${CMAKE_COMMAND} -E make_directory ${out}
		COMMAND ${SSRIDERS_NACPTOOL} --create ${name} "Sebastian Toyos" ${SSRIDERS_CONSOLE_VERSION} ${out}/control.nacp
			--titleid=${title_id}
		COMMAND ${SSRIDERS_ELF2NSO} $<TARGET_FILE:${target}> ${out}/main
		COMMAND ${SSRIDERS_NPDMTOOL} ${CMAKE_BINARY_DIR}/switch/${folder}.json ${out}/main.npdm
		COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SSRIDERS_SWITCH_ICON} ${out}/icon.jpg
		${copies}
		DEPENDS ${target} ${SSRIDERS_SWITCH_ICON} ${CMAKE_SOURCE_DIR}/ports/switch/npdm.json.in ${pictures}
		COMMENT "${name}: the .nsp's pieces (main, main.npdm, control.nacp, icon.jpg)"
		VERBATIM)
	set(outputs ${out}/main ${out}/main.npdm)
	if(EXISTS ${SSRIDERS_SWITCH_PACK})
		set(nro ${out}/${folder}.nro)
		list(APPEND romfs_copies COMMAND ${CMAKE_COMMAND} -E copy_if_different ${SSRIDERS_SWITCH_PACK} ${romfs})
		set(pack_dependency ${SSRIDERS_SWITCH_PACK})
		set(comment "${name}.nro with the assets pack in its romfs (the player's own: never shared)")
	else()
		# (the release's: the game takes the assets out of ssriders.zip on the SD card; apart from the .nsp's pieces the
		# computers' packages carry)
		set(nro ${SSRIDERS_BIN_DIR}/switch-nro/${name}.nro)
		set(pack_dependency "")
		set(comment "${name}.nro without an assets pack")
		list(PREPEND romfs_copies COMMAND ${CMAKE_COMMAND} -E make_directory ${SSRIDERS_BIN_DIR}/switch-nro)
	endif()
	set(romfs_option "")    # (the arcade's without a pack: nothing of its own to carry)
	if(pictures OR pack_dependency)
		set(romfs_option --romfsdir=${romfs})
	endif()
	add_custom_command(OUTPUT ${nro}
		${romfs_copies}
		COMMAND ${SSRIDERS_ELF2NRO} $<TARGET_FILE:${target}> ${nro} --icon=${SSRIDERS_SWITCH_ICON}
			--nacp=${out}/control.nacp ${romfs_option}
		DEPENDS ${target} ${out}/control.nacp ${SSRIDERS_SWITCH_ICON} ${pictures} ${pack_dependency}
		COMMENT "${comment}"
		VERBATIM)
	list(APPEND outputs ${nro})
	set(SSRIDERS_SWITCH_OUTPUTS ${SSRIDERS_SWITCH_OUTPUTS} ${outputs} PARENT_SCOPE)
endfunction()

ssriders_switch_game(ssriders_switch "Sunset Riders Most Wanted Edition" ssriders 0500535352440000 ssriders_console_game
	"${SSRIDERS_DEVICE_PICTURES}")
ssriders_switch_game(ssriders_arcade_switch "Sunset Riders Arcade" ssriders-arcade 0500535352450000 ssriders_game "")
if(NOT EXISTS ${SSRIDERS_SWITCH_PACK})
	message(STATUS "No assets pack at ${SSRIDERS_SWITCH_PACK}: the .nro without one (build/bin/switch-nro)")
endif()
add_custom_target(ssriders_switch_games ALL DEPENDS ${SSRIDERS_SWITCH_OUTPUTS})
