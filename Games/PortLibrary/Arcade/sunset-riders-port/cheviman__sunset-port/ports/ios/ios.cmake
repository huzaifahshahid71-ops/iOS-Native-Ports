# Name:        ios.cmake
# Description: the iOS and iPadOS build (Xcode, CMake's Xcode generator): Sunset Riders Most Wanted Edition and Sunset Riders Arcade as
#              apps on SDL 3's UIKit backend, for an iPhone or an iPad (arm64) or the Simulator, and an unsigned .ipa
#              of each
# Version:     0.1.0
# Created:     10-12-2026
# Modified:    10-12-2026
# Author:      Sebastian Toyos
#
# Included by ports/devices.cmake when CMAKE_SYSTEM_NAME is iOS, as tmnt-port's. Both games are Android's builds on
# Apple's phones and tablets: the screen whole (SSRIDERS_HANDHELD: no first run's window, no VSYNC nor window lines),
# no EXIT in the console's menu (SSRIDERS_SYSTEM_EXIT: the home gesture leaves it), the touch screen's controls
# (SSRIDERS_TOUCH, ports/sdl/touch.c), the console's WIDE by the screen's shape (main.c's follow_screen, between the
# sides the notch or the Dynamic Island takes), the game controllers iOS knows (MFi, Xbox, PlayStation, Switch Pro:
# SDL's driver for Apple's GameController, with SDL_GameControllerDB's iOS lines). Each app takes its assets out of the
# player's ssriders.zip in its Documents folder at its first start (main.c's device_assets), which the Files app shows
# as the app's own (Info.plist.in: UIFileSharingEnabled, LSSupportsOpeningDocumentsInPlace). Two apps, two folders:
# each its own copy. SDL from its source, the computers' version (CMakeLists.txt's SSRIDERS_SDL_VERSION), static;
# main.c's SDL_main.h starts UIKit. The icon is the port's (Assets.xcassets, tools/make_icon.py), the launch screen
# black (LaunchScreen.storyboard), both compiled by Xcode. The apps are not signed unless SSRIDERS_IOS_TEAM names a
# development team (a Mac building for its own iPhone): the release's .ipa is unsigned, and the player signs it as it
# is installed (AltStore, SideStore, Sideloadly). Never the App Store: the game is Konami's, and the player brings the
# ROM set.
#
# Usage (macOS, Xcode; for the Simulator, CMAKE_OSX_SYSROOT iphonesimulator, in a build folder of its own):
#   cmake -S . -B build/ios -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_ARCHITECTURES=arm64
#       -DCMAKE_OSX_DEPLOYMENT_TARGET=13.0 -DSSRIDERS_REFERENCE_TOOLS=OFF [-DCMAKE_OSX_SYSROOT=iphonesimulator]
#       [-DSSRIDERS_BIN_DIR=build/bin-ios] [-DSSRIDERS_IOS_TEAM=<team ID>]
#   cmake --build build/ios --config Release --target ssriders_ios_games -- CODE_SIGNING_ALLOWED=NO
# The apps: SSRIDERS_BIN_DIR/ios/Sunset Riders Most Wanted Edition.app and Sunset Riders Arcade.app; for a device, also
# Sunset Riders Most Wanted Edition.ipa and Sunset Riders Arcade.ipa there (each app inside Payload/, zipped).

if(NOT CMAKE_GENERATOR STREQUAL "Xcode")
	message(FATAL_ERROR "The iOS build is the Xcode generator's (-G Xcode): Xcode compiles the apps' launch screen and "
		"icon, and puts the bundles together")
endif()

set(SSRIDERS_IOS_DEFINITIONS SSRIDERS_HANDHELD SSRIDERS_SYSTEM_EXIT SSRIDERS_SCREEN_WIDE SSRIDERS_TOUCH)
target_compile_definitions(ssriders_console_game PUBLIC ${SSRIDERS_IOS_DEFINITIONS} SSRIDERS_DEVICE_CONTROLS)

set(SSRIDERS_IOS_TEAM "" CACHE STRING "The development team that signs the apps (none: unsigned, as the release's)")
set(SSRIDERS_IOS_OUT ${SSRIDERS_BIN_DIR}/ios)
if(CMAKE_OSX_SYSROOT MATCHES "[Ss]imulator")
	set(SSRIDERS_IOS_SIMULATOR ON)
endif()

# SDL from its source, static (FETCHCONTENT_SOURCE_DIR_SDL3 picks a copy already here). No HIDAPI: iOS's game
# controllers come through Apple's GameController framework, and SDL's HIDAPI there talks Bluetooth itself, which
# needs a permission the apps do not ask for
set(SSRIDERS_SDL_URL
	https://github.com/libsdl-org/SDL/releases/download/release-${SSRIDERS_SDL_VERSION}/${SSRIDERS_SDL_ARCHIVE})
if(EXISTS ${CMAKE_SOURCE_DIR}/build/downloads/sdl3-source/${SSRIDERS_SDL_ARCHIVE})
	set(SSRIDERS_SDL_URL ${CMAKE_SOURCE_DIR}/build/downloads/sdl3-source/${SSRIDERS_SDL_ARCHIVE})
endif()
include(FetchContent)
FetchContent_Declare(SDL3 URL ${SSRIDERS_SDL_URL} URL_HASH SHA256=${SSRIDERS_SDL_SHA256})
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_HIDAPI OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(SDL3)

# the apps' resources, which Xcode copies into each bundle (compiling the launch screen and the asset catalog): the
# letters of the touch controls and the menus, the launch screen, the icon; the console version's, its splash and
# CONTROLS' pictures too
set(SSRIDERS_IOS_RESOURCES ${CMAKE_SOURCE_DIR}/ports/sdl/font/font.bmp
	${CMAKE_SOURCE_DIR}/ports/ios/LaunchScreen.storyboard ${CMAKE_SOURCE_DIR}/ports/ios/Assets.xcassets)
set_source_files_properties(${SSRIDERS_IOS_RESOURCES} ${SSRIDERS_DEVICE_PICTURES}
	PROPERTIES MACOSX_PACKAGE_LOCATION Resources)

set(SSRIDERS_IOS_OUTPUTS "")

# A game of iOS: its app ('target', named 'name', its bundle 'identifier'), the window port's sources with the touch
# screen's, and the resources after 'program' besides, on 'program' (ssriders_rom_set and ssriders_7z: the assets out
# of the player's set on the device); for a device, its .ipa beside it
function(ssriders_ios_game target name identifier program)
	add_executable(${target} MACOSX_BUNDLE ${SSRIDERS_DEVICE_SOURCES} ${CMAKE_SOURCE_DIR}/ports/sdl/letters.c
		${CMAKE_SOURCE_DIR}/ports/sdl/touch.c ${SSRIDERS_IOS_RESOURCES} ${ARGN})
	target_include_directories(${target} PRIVATE ${CMAKE_SOURCE_DIR}/ports/sdl)
	target_link_libraries(${target} PRIVATE ${program} ssriders_rom_set ssriders_7z ssriders_controller_db
		SDL3::SDL3-static)
	target_compile_definitions(${target} PRIVATE ${SSRIDERS_IOS_DEFINITIONS})
	set_target_properties(${target} PROPERTIES OUTPUT_NAME ${name}
		MACOSX_BUNDLE_INFO_PLIST ${CMAKE_SOURCE_DIR}/ports/ios/Info.plist.in
		MACOSX_BUNDLE_BUNDLE_NAME ${name} MACOSX_BUNDLE_GUI_IDENTIFIER ${identifier}
		MACOSX_BUNDLE_SHORT_VERSION_STRING ${SSRIDERS_CONSOLE_VERSION}
		MACOSX_BUNDLE_BUNDLE_VERSION ${SSRIDERS_CONSOLE_VERSION}
		XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER ${identifier}
		XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"    # (iPhone and iPad)
		XCODE_ATTRIBUTE_ASSETCATALOG_COMPILER_APPICON_NAME AppIcon)
	foreach(config IN ITEMS "" _DEBUG _RELEASE _RELWITHDEBINFO _MINSIZEREL)
		set_target_properties(${target} PROPERTIES RUNTIME_OUTPUT_DIRECTORY${config} ${SSRIDERS_IOS_OUT})
	endforeach()
	if(SSRIDERS_IOS_TEAM)
		set_target_properties(${target} PROPERTIES XCODE_ATTRIBUTE_DEVELOPMENT_TEAM ${SSRIDERS_IOS_TEAM}
			XCODE_ATTRIBUTE_CODE_SIGN_STYLE Automatic XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "Apple Development")
	else()
		set_target_properties(${target} PROPERTIES XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED NO
			XCODE_ATTRIBUTE_CODE_SIGN_IDENTITY "")
	endif()

	set(outputs "")
	if(NOT SSRIDERS_IOS_SIMULATOR)
		# its .ipa: the app in Payload/, zipped (ditto keeps the bundle's permissions), as a sideloading tool takes it
		set(stage ${CMAKE_BINARY_DIR}/ipa/${target})
		set(ipa "${SSRIDERS_IOS_OUT}/${name}.ipa")
		add_custom_command(OUTPUT "${ipa}"
			COMMAND ${CMAKE_COMMAND} -E rm -rf ${stage} "${ipa}"
			COMMAND ${CMAKE_COMMAND} -E make_directory ${stage}/Payload
			COMMAND ditto $<TARGET_BUNDLE_DIR:${target}> "${stage}/Payload/${name}.app"
			COMMAND ${CMAKE_COMMAND} -E chdir ${stage} ditto -c -k --keepParent Payload "${ipa}"
			DEPENDS ${target}
			COMMENT "${name}.ipa (unsigned: the player's sideloading tool signs it)"
			VERBATIM)
		list(APPEND outputs "${ipa}")
	endif()
	set(SSRIDERS_IOS_OUTPUTS ${SSRIDERS_IOS_OUTPUTS} ${outputs} PARENT_SCOPE)
endfunction()

ssriders_ios_game(ssriders_ios "Sunset Riders Most Wanted Edition" io.github.cheviman.sunset-riders ssriders_console_game
	${SSRIDERS_DEVICE_PICTURES})
ssriders_ios_game(ssriders_arcade_ios "Sunset Riders Arcade" io.github.cheviman.sunset-riders-arcade ssriders_game)
add_custom_target(ssriders_ios_games ALL DEPENDS ${SSRIDERS_IOS_OUTPUTS})
add_dependencies(ssriders_ios_games ssriders_ios ssriders_arcade_ios)
