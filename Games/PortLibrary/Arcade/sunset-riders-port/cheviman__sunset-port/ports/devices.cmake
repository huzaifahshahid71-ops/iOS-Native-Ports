# Name:        devices.cmake
# Description: the devices' builds (ports/PLAN.md D: the Switch, Android, iOS, Anbernic's H700): the two games alone,
#              from the assets pack their package carries or their folder's: no tools, no headless runs. Included by
#              CMakeLists.txt after the console's targets
# Version:     0.1.0
# Created:     10-12-2026
# Modified:    10-12-2026
# Author:      Sebastian Toyos

if(NOT SSRIDERS_DEVICE OR NOT TARGET ssriders_console_game)
	return()
endif()

# A ROM set packed by 7-Zip (ports/sdl/rom_set_7z.c), with the LZMA SDK's 7z decoder (ports/sdl/lzma): the games take
# the assets out of the player's set in their folder when no pack comes with them (main.c's find_assets)
file(GLOB SSRIDERS_LZMA CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/ports/sdl/lzma/*.c)
add_library(ssriders_7z STATIC ports/sdl/rom_set_7z.c ${SSRIDERS_LZMA})
target_compile_definitions(ssriders_7z PRIVATE Z7_EXTRACT_ONLY)
target_include_directories(ssriders_7z PUBLIC ports/sdl)
set_target_properties(ssriders_7z PROPERTIES POSITION_INDEPENDENT_CODE ON)

# SDL_GameControllerDB's lines for the phones and tablets, inside the games (the Switch and the Anbernic keep their own
# controls)
if(SSRIDERS_ANDROID OR SSRIDERS_IOS)
	if(SSRIDERS_ANDROID)
		set(SSRIDERS_CONTROLLER_PLATFORM "Android")
	else()
		set(SSRIDERS_CONTROLLER_PLATFORM "iOS")
	endif()
	set(SSRIDERS_CONTROLLER_DB_C ${CMAKE_BINARY_DIR}/controller_db.c)
	add_custom_command(OUTPUT ${SSRIDERS_CONTROLLER_DB_C}
		COMMAND ${CMAKE_COMMAND} -DDB=${CMAKE_SOURCE_DIR}/ports/sdl/controllerdb/gamecontrollerdb.txt
			"-DPLATFORM=${SSRIDERS_CONTROLLER_PLATFORM}" -DOUT=${SSRIDERS_CONTROLLER_DB_C}
			-P ${CMAKE_SOURCE_DIR}/ports/sdl/controllerdb/embed.cmake
		DEPENDS ${CMAKE_SOURCE_DIR}/ports/sdl/controllerdb/gamecontrollerdb.txt
			${CMAKE_SOURCE_DIR}/ports/sdl/controllerdb/embed.cmake
		COMMENT "SDL_GameControllerDB's mappings for ${SSRIDERS_CONTROLLER_PLATFORM}"
		VERBATIM)
	add_library(ssriders_controller_db STATIC ${SSRIDERS_CONTROLLER_DB_C})
	set_target_properties(ssriders_controller_db PROPERTIES POSITION_INDEPENDENT_CODE ON)
	target_compile_definitions(ssriders_controller_db INTERFACE SSRIDERS_CONTROLLER_DB)
endif()

# The window ports' own sources (the games add theirs: the touch screen's), and the pictures the console reads beside
# the executable: its splash, and CONTROLS' keys and buttons
set(SSRIDERS_DEVICE_SOURCES ${CMAKE_SOURCE_DIR}/ports/sdl/main.c ${CMAKE_SOURCE_DIR}/ports/sdl/first_run.c
	${CMAKE_SOURCE_DIR}/ports/sdl/controls.c)
set(SSRIDERS_DEVICE_PICTURES ${CMAKE_SOURCE_DIR}/console/art/chevimanports.bmp
	${CMAKE_SOURCE_DIR}/ports/sdl/prompts/input_prompts.bmp)

if(SSRIDERS_SWITCH)
	include(${CMAKE_SOURCE_DIR}/ports/switch/switch.cmake)
elseif(SSRIDERS_ANDROID)
	include(${CMAKE_SOURCE_DIR}/ports/android/android.cmake)
elseif(SSRIDERS_ANBERNIC)
	include(${CMAKE_SOURCE_DIR}/ports/anbernic/anbernic.cmake)
elseif(SSRIDERS_IOS)
	include(${CMAKE_SOURCE_DIR}/ports/ios/ios.cmake)
endif()
