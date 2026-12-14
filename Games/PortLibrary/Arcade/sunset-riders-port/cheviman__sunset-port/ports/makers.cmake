# Name:        makers.cmake
# Description: the computers' tools that make a device's package on the player's computer, out of the device's build and
#              the player's ROM set: Sunset Riders NSP (the Switch's .nsp, with the player's keys), as tmnt-port's.
#              Included by CMakeLists.txt after the window port: no byte of the ROM goes into them or into a release
# Version:     0.1.0
# Created:     10-12-2026
# Modified:    10-12-2026
# Author:      Sebastian Toyos

if(SSRIDERS_DEVICE OR NOT TARGET ssriders OR NOT TARGET ssriders_7z)
	return()
endif()

# A maker: the pack out of the ROM set as the computer's first run makes it (ports/switch/nsp/rom_pack.c,
# ports/sdl/first_run.c with the game's data), its window's letters (ports/sdl/letters.c, font.bmp beside it), the
# system's folder dialog
function(ssriders_maker target name)
	add_executable(${target} ${ARGN} ports/switch/nsp/rom_pack.c ports/switch/nsp/folder_dialog.c ports/sdl/first_run.c
		ports/sdl/letters.c)
	target_include_directories(${target} PRIVATE ports/switch/nsp ports/sdl)
	target_link_libraries(${target} PRIVATE ssriders_game ssriders_rom_set ssriders_7z ${SSRIDERS_SDL})
	set_target_properties(${target} PROPERTIES OUTPUT_NAME ${name})
	if(APPLE)
		target_link_libraries(${target} PRIVATE "-framework CoreFoundation")    # (first_run.c's app_folder)
	elseif(UNIX)
		target_link_libraries(${target} PRIVATE m)
	elseif(WIN32)
		target_link_libraries(${target} PRIVATE ole32 shell32 uuid)
	endif()
	add_custom_command(TARGET ${target} POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/ports/sdl/font/font.bmp
			$<TARGET_FILE_DIR:${target}>)
	if(WIN32 AND NOT SSRIDERS_STATIC_SDL)
		add_custom_command(TARGET ${target} POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE_DIR:${target}>)
	endif()
endfunction()

# Sunset Riders NSP (ports/switch/nsp, tmnt-port's): the two games' .nsp out of the Switch build's pieces (the folder
# switch beside it), the assets of the player's ROM set and the console's keys
ssriders_maker(ssriders_nsp "Sunset Riders NSP" ports/switch/nsp/main.c ports/switch/nsp/make_nsp.c
	ports/switch/nsp/crypto.c ports/switch/nsp/formats.c ports/switch/nsp/window.c)
target_compile_definitions(ssriders_nsp PRIVATE SSRIDERS_NSP_WINDOW)

# Sunset Riders APK (ports/android/apk, tmnt-port's): the two games' APKs out of the Android builds (android/
# ssriders-base.apk and ssriders-arcade-base.apk beside it) with the assets of the player's ROM set, signed with a key
# of the player's own made once (v2's signature, no Java nor Android SDK on the player's computer)
ssriders_maker(ssriders_apk_maker "Sunset Riders APK" ports/android/apk/main.c ports/android/apk/make_apk.c
	ports/android/apk/zip.c ports/android/apk/sign.c ports/android/apk/key.c ports/android/apk/ecdsa.c
	ports/android/apk/window.c ports/switch/nsp/crypto.c)
target_compile_definitions(ssriders_apk_maker PRIVATE SSRIDERS_APK_WINDOW
	[[FOLDER_TITLE="The folder for Sunset Riders Most Wanted Edition.apk and Sunset Riders Arcade.apk"]])
if(WIN32)
	target_link_libraries(ssriders_apk_maker PRIVATE bcrypt)    # (BCryptGenRandom: the key)
endif()

# Sunset Riders Anbernic (ports/anbernic/maker, tmnt-port's): the folder PORTS for an Anbernic H700 handheld's card out
# of the games' Anbernic build (the folder anbernic beside it) and the assets pack of the player's ROM set
ssriders_maker(ssriders_anbernic_maker "Sunset Riders Anbernic" ports/anbernic/maker/main.c
	ports/anbernic/maker/make_ports.c ports/anbernic/maker/window.c)
target_compile_definitions(ssriders_anbernic_maker PRIVATE SSRIDERS_ANBERNIC_WINDOW
	[[FOLDER_TITLE="The folder for PORTS (the card's Roms)"]])
