# Name:        android.cmake
# Description: the Android build (the NDK's toolchain): Sunset Riders Most Wanted Edition (the console version) and Sunset Riders Arcade,
#              each its libmain.so beside SDL's, both from their source, and the APKs around them: each game's for
#              Sunset Riders APK, and this computer's own
# Version:     0.1.0
# Created:     10-12-2026
# Modified:    10-12-2026
# Author:      Sebastian Toyos
#
# Included by ports/devices.cmake when the toolchain is the NDK's (build/cmake/android.toolchain.cmake, with
# ANDROID_ABI and ANDROID_PLATFORM), as tmnt-port's. Both games are the computers' builds with their picture whole
# (SSRIDERS_HANDHELD), WIDE as the screen's shape asks (SSRIDERS_SCREEN_WIDE), no EXIT in their menus
# (SSRIDERS_SYSTEM_EXIT: Android's home leaves them), the touch screen's controls (SSRIDERS_TOUCH, ports/sdl/touch.c)
# and, the console version, CONTROLS with the buttons alone (SSRIDERS_DEVICE_CONTROLS), each in a libmain.so, which
# SDL's activity starts (its Java, from SDL's source). The APKs are put together without Gradle, by the SDK's own tools:
# javac and d8 (the Java), aapt2 (the manifest, the icon, the assets), aapt (the libraries and the Java in), zipalign
# and apksigner. An APK that carries the assets pack taken out of the player's ROM set on a computer is its player's
# alone and never shared. Of each game, two:
#   build/bin/android/<game>-base.apk    the game without a pack or a signature: Sunset Riders APK (ports/android/apk)
#                                        makes the player's APK of it, on their computer
#   build/bin/android/<Game>-debug.apk   this computer's own, with its pack (build/bin/ssriders.assets), signed with
#                                        the debug key of its Android tools (~/.android/debug.keystore, which keytool
#                                        makes when there is none; the same key each time, so a new APK installs over
#                                        the last one and keeps what the game wrote)
# Each APK has the libraries of two ABIs, and Android installs the one its device runs: this build's (ANDROID_ABI,
# arm64-v8a: the phones, the tablets, the Shield) and 32-bit ARM's (armeabi-v7a: the Chromecast with Google TV, whose
# Android is 32-bit on a 64-bit chip, and older phones), built by a build of its own of the same source (the NDK builds
# one ABI at a time) in build/<this>/abi/armeabi-v7a, with SSRIDERS_ANDROID_LIBRARIES_ONLY: its libraries alone

set(SSRIDERS_ANDROID_DEFINITIONS SSRIDERS_HANDHELD SSRIDERS_SYSTEM_EXIT SSRIDERS_SCREEN_WIDE SSRIDERS_TOUCH)
target_compile_definitions(ssriders_console_game PUBLIC ${SSRIDERS_ANDROID_DEFINITIONS} SSRIDERS_DEVICE_CONTROLS)

# the APKs' version, and its number: major * 10000 + minor * 100 + patch
string(REGEX MATCH "^([0-9]+)\\.([0-9]+)\\.([0-9]+)" SSRIDERS_ANDROID_VERSION "${SSRIDERS_CONSOLE_VERSION}")
math(EXPR SSRIDERS_ANDROID_VERSION_CODE "${CMAKE_MATCH_1} * 10000 + ${CMAKE_MATCH_2} * 100 + ${CMAKE_MATCH_3}")
set(SSRIDERS_ANDROID_TARGET_SDK 35)
set(SSRIDERS_ANDROID_MIN_SDK 24)    # (Android 7: the APK's signature is v2's alone, as Sunset Riders APK signs it)
string(REGEX MATCH "[0-9]+" SSRIDERS_ANDROID_PLATFORM_LEVEL "${ANDROID_PLATFORM}")
if(SSRIDERS_ANDROID_PLATFORM_LEVEL GREATER SSRIDERS_ANDROID_MIN_SDK)
	set(SSRIDERS_ANDROID_MIN_SDK ${SSRIDERS_ANDROID_PLATFORM_LEVEL})
endif()
set(SSRIDERS_ANDROID_ICON "" CACHE FILEPATH
	"The launcher's icon: a square picture of the player's own (JPEG or PNG), instead of the project's")
set(SSRIDERS_ANDROID_KEYSTORE "" CACHE FILEPATH "The key the APKs are signed with (by default the debug one)")
if(NOT SSRIDERS_ANDROID_ICON AND EXISTS ${CMAKE_SOURCE_DIR}/local/icon_android.png)
	set(SSRIDERS_ANDROID_ICON ${CMAKE_SOURCE_DIR}/local/icon_android.png)    # (local/: the player's own pictures,
endif()                                                                      #  never in the repository)

# SDL from its source, the computers' version (CMakeLists.txt's SSRIDERS_SDL_VERSION; FETCHCONTENT_SOURCE_DIR_SDL3
# picks a copy already here): its library, libSDL3.so, and its Java
set(SSRIDERS_SDL_URL
	https://github.com/libsdl-org/SDL/releases/download/release-${SSRIDERS_SDL_VERSION}/${SSRIDERS_SDL_ARCHIVE})
if(EXISTS ${CMAKE_SOURCE_DIR}/build/downloads/sdl3-source/${SSRIDERS_SDL_ARCHIVE})
	set(SSRIDERS_SDL_URL ${CMAKE_SOURCE_DIR}/build/downloads/sdl3-source/${SSRIDERS_SDL_ARCHIVE})
endif()
include(FetchContent)
FetchContent_Declare(SDL3 URL ${SSRIDERS_SDL_URL} URL_HASH SHA256=${SSRIDERS_SDL_SHA256})
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(SDL3)

# A game's libmain.so: 'target', the window port's sources with the touch screen's, on 'program'. (first_run.c: the
# assets out of the player's ssriders.zip in the app's folder, for a release's APK, which carries no pack)
function(ssriders_android_library target program)
	add_library(${target} SHARED ${SSRIDERS_DEVICE_SOURCES} ${CMAKE_SOURCE_DIR}/ports/sdl/letters.c
		${CMAKE_SOURCE_DIR}/ports/sdl/touch.c)
	target_link_libraries(${target} PRIVATE ${program} ssriders_rom_set ssriders_7z ssriders_controller_db SDL3::SDL3 m)
	target_compile_definitions(${target} PRIVATE ${SSRIDERS_ANDROID_DEFINITIONS})
	target_include_directories(${target} PRIVATE ${CMAKE_SOURCE_DIR}/ports/sdl)
	set_target_properties(${target} PROPERTIES OUTPUT_NAME main LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/${target})
endfunction()

# The build of one more ABI's libraries, for the APKs of the build that starts it (below): the games' libraries alone,
# no SDK, no Java, no APK
option(SSRIDERS_ANDROID_LIBRARIES_ONLY "Build the games' libraries alone: one more ABI for another build's APKs" OFF)
if(SSRIDERS_ANDROID_LIBRARIES_ONLY)
	ssriders_android_library(ssriders_android ssriders_console_game)
	ssriders_android_library(ssriders_arcade_android ssriders_game)
	return()
endif()

# The SDK around the NDK (sdk/ndk/<version>), else ANDROID_HOME: the platform's android.jar, the newest build-tools
if(DEFINED ENV{ANDROID_HOME})
	file(TO_CMAKE_PATH "$ENV{ANDROID_HOME}" SSRIDERS_ANDROID_SDK)
else()
	get_filename_component(SSRIDERS_ANDROID_SDK ${ANDROID_NDK}/../.. ABSOLUTE)
endif()
set(SSRIDERS_ANDROID_JAR ${SSRIDERS_ANDROID_SDK}/platforms/android-${SSRIDERS_ANDROID_TARGET_SDK}/android.jar)
if(NOT EXISTS ${SSRIDERS_ANDROID_JAR})
	message(FATAL_ERROR
		"No android.jar of Android ${SSRIDERS_ANDROID_TARGET_SDK} in the SDK (${SSRIDERS_ANDROID_SDK})")
endif()
file(GLOB SSRIDERS_BUILD_TOOLS LIST_DIRECTORIES true ${SSRIDERS_ANDROID_SDK}/build-tools/*)
list(SORT SSRIDERS_BUILD_TOOLS COMPARE NATURAL)
list(POP_BACK SSRIDERS_BUILD_TOOLS SSRIDERS_BUILD_TOOLS_DIR)
foreach(tool IN ITEMS aapt2 aapt zipalign d8 apksigner)
	string(TOUPPER ${tool} name)
	find_program(SSRIDERS_${name} NAMES ${tool} ${tool}.bat HINTS ${SSRIDERS_BUILD_TOOLS_DIR} NO_DEFAULT_PATH REQUIRED)
endforeach()

# Java 17 (JAVA_HOME): javac and jar for SDL's Java, keytool for the debug key; d8 and apksigner run with it
find_package(Java 17 COMPONENTS Development REQUIRED)
get_filename_component(SSRIDERS_JAVA_BIN ${Java_JAVAC_EXECUTABLE} REALPATH)
get_filename_component(SSRIDERS_JAVA_BIN ${SSRIDERS_JAVA_BIN} DIRECTORY)
get_filename_component(SSRIDERS_JAVA_HOME ${SSRIDERS_JAVA_BIN} DIRECTORY)
find_program(SSRIDERS_KEYTOOL keytool HINTS ${SSRIDERS_JAVA_BIN} REQUIRED)
set(SSRIDERS_WITH_JAVA ${CMAKE_COMMAND} -E env JAVA_HOME=${SSRIDERS_JAVA_HOME})

set(SSRIDERS_APK_WORK ${CMAKE_BINARY_DIR}/apk)

# SDL's Java, the activity that starts libmain.so: classes.dex, the same in both games
file(GLOB SSRIDERS_SDL_JAVA ${sdl3_SOURCE_DIR}/android-project/app/src/main/java/org/libsdl/app/*.java)
add_custom_command(OUTPUT ${SSRIDERS_APK_WORK}/dex/classes.dex
	COMMAND ${CMAKE_COMMAND} -E rm -rf ${SSRIDERS_APK_WORK}/classes ${SSRIDERS_APK_WORK}/dex
	COMMAND ${CMAKE_COMMAND} -E make_directory ${SSRIDERS_APK_WORK}/classes ${SSRIDERS_APK_WORK}/dex
	COMMAND ${Java_JAVAC_EXECUTABLE} -source 8 -target 8 -Xlint:-options -nowarn -encoding UTF-8
		-bootclasspath ${SSRIDERS_ANDROID_JAR} -classpath ${SSRIDERS_BUILD_TOOLS_DIR}/core-lambda-stubs.jar
		-d ${SSRIDERS_APK_WORK}/classes ${SSRIDERS_SDL_JAVA}    # (the stubs: the lambdas' LambdaMetafactory)
	COMMAND ${Java_JAR_EXECUTABLE} cf ${SSRIDERS_APK_WORK}/classes.jar -C ${SSRIDERS_APK_WORK}/classes .
	COMMAND ${SSRIDERS_WITH_JAVA} ${SSRIDERS_D8} --release --min-api ${SSRIDERS_ANDROID_MIN_SDK}
		--lib ${SSRIDERS_ANDROID_JAR} --output ${SSRIDERS_APK_WORK}/dex ${SSRIDERS_APK_WORK}/classes.jar
	DEPENDS ${SSRIDERS_SDL_JAVA}
	COMMENT "SDL's Java: classes.dex"
	VERBATIM)

file(GLOB_RECURSE SSRIDERS_ANDROID_RES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/ports/android/res/*)

# The ABIs in the APKs: this build's and SSRIDERS_ANDROID_MORE_ABIS', each of those a build of its own (ExternalProject,
# its libraries alone), always run: its own build tells what changed
set(SSRIDERS_ANDROID_MORE_ABIS armeabi-v7a CACHE STRING
	"The ABIs whose libraries go into the APKs beside this build's")
set(SSRIDERS_MORE_ABIS ${SSRIDERS_ANDROID_MORE_ABIS})
list(REMOVE_ITEM SSRIDERS_MORE_ABIS ${ANDROID_ABI})
set(SSRIDERS_APK_LIBRARIES "")    # (as the APK has them: lib/<ABI>/<library>)
foreach(abi IN LISTS ANDROID_ABI SSRIDERS_MORE_ABIS)
	list(APPEND SSRIDERS_APK_LIBRARIES lib/${abi}/libmain.so lib/${abi}/libSDL3.so)
endforeach()
include(ExternalProject)
foreach(abi IN LISTS SSRIDERS_MORE_ABIS)
	set(dir ${CMAKE_BINARY_DIR}/abi/${abi})
	ExternalProject_Add(ssriders_android_${abi}
		SOURCE_DIR ${CMAKE_SOURCE_DIR}
		BINARY_DIR ${dir}
		CMAKE_GENERATOR ${CMAKE_GENERATOR}
		CMAKE_ARGS -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE} -DANDROID_ABI=${abi} -DANDROID_PLATFORM=${ANDROID_PLATFORM}
			-DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE} -DCMAKE_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}
			-DSSRIDERS_ANDROID_LIBRARIES_ONLY=ON -DSSRIDERS_BIN_DIR=${dir}/bin
			-DSSRIDERS_DECOMPILED_DIR=${SSRIDERS_DECOMPILED_DIR} -DFETCHCONTENT_SOURCE_DIR_SDL3=${sdl3_SOURCE_DIR}
		BUILD_COMMAND ${CMAKE_COMMAND} --build ${dir} --target ssriders_android ssriders_arcade_android
		INSTALL_COMMAND ""
		BUILD_ALWAYS TRUE
		BUILD_BYPRODUCTS ${dir}/ssriders_android/libmain.so ${dir}/ssriders_arcade_android/libmain.so
			${dir}/_deps/sdl3-build/libSDL3.so)
endforeach()

# The key this computer's APKs are signed with: the debug key of its Android tools (made once)
if(SSRIDERS_ANDROID_KEYSTORE)
	set(SSRIDERS_KEYSTORE ${SSRIDERS_ANDROID_KEYSTORE})
elseif(CMAKE_HOST_WIN32)
	file(TO_CMAKE_PATH "$ENV{USERPROFILE}/.android/debug.keystore" SSRIDERS_KEYSTORE)
else()
	set(SSRIDERS_KEYSTORE $ENV{HOME}/.android/debug.keystore)
endif()
get_filename_component(SSRIDERS_KEYSTORE_DIR ${SSRIDERS_KEYSTORE} DIRECTORY)
set(SSRIDERS_KEYSTORE_MADE "")
if(NOT EXISTS ${SSRIDERS_KEYSTORE})    # (one this computer's Android tools made already is kept as it is)
	add_custom_command(OUTPUT ${SSRIDERS_KEYSTORE}
		COMMAND ${CMAKE_COMMAND} -E make_directory ${SSRIDERS_KEYSTORE_DIR}
		COMMAND ${SSRIDERS_KEYTOOL} -genkeypair -keystore ${SSRIDERS_KEYSTORE} -storepass android -alias androiddebugkey
			-keypass android -keyalg RSA -keysize 2048 -validity 10000 -dname "CN=Android Debug,O=Android,C=US"
		COMMENT "The debug key: ${SSRIDERS_KEYSTORE}"
		VERBATIM)
	set(SSRIDERS_KEYSTORE_MADE ${SSRIDERS_KEYSTORE})
endif()

set(SSRIDERS_ANDROID_PACK ${SSRIDERS_BIN_DIR}/ssriders.assets)
if(NOT EXISTS ${SSRIDERS_ANDROID_PACK})
	message(STATUS "No assets pack at ${SSRIDERS_ANDROID_PACK}: this computer's APKs get the games alone")
endif()
set(SSRIDERS_ANDROID_OUTPUTS "")

# An APK's manifest, icon and assets, as aapt2 links them from the folder 'stage' (its res/ and assets/: 'assets', and
# what 'commands' add), then the game's files (in 'files') in and aligned: 'apk'
function(ssriders_apk apk stage manifest files assets commands depends)
	set(asset_commands "")
	foreach(asset IN LISTS assets)
		list(APPEND asset_commands COMMAND ${CMAKE_COMMAND} -E copy ${asset} ${stage}/assets)
	endforeach()
	list(TRANSFORM SSRIDERS_APK_LIBRARIES PREPEND ${files}/ OUTPUT_VARIABLE libraries_in_files)
	add_custom_command(OUTPUT ${apk}
		COMMAND ${CMAKE_COMMAND} -E rm -rf ${stage}
		COMMAND ${CMAKE_COMMAND} -E make_directory ${stage}/assets
		COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/ports/android/res ${stage}/res
		${asset_commands}
		${commands}
		COMMAND ${SSRIDERS_AAPT2} compile --dir ${stage}/res -o ${stage}/res.zip
		COMMAND ${SSRIDERS_AAPT2} link -o ${stage}/linked.apk -I ${SSRIDERS_ANDROID_JAR} --manifest ${manifest}
			--min-sdk-version ${SSRIDERS_ANDROID_MIN_SDK} --target-sdk-version ${SSRIDERS_ANDROID_TARGET_SDK}
			--version-code ${SSRIDERS_ANDROID_VERSION_CODE} --version-name ${SSRIDERS_ANDROID_VERSION}
			-A ${stage}/assets -0 assets ${stage}/res.zip    # (the pack stored: read in place, never unpacked)
		COMMAND ${CMAKE_COMMAND} -E chdir ${files} ${SSRIDERS_AAPT} add ${stage}/linked.apk classes.dex
			${SSRIDERS_APK_LIBRARIES}
		COMMAND ${SSRIDERS_ZIPALIGN} -p -f 4 ${stage}/linked.apk ${apk}
		DEPENDS ${manifest} ${SSRIDERS_ANDROID_RES} ${assets} ${files}/classes.dex ${libraries_in_files} ${depends}
		COMMENT "The APK: ${apk}"
		VERBATIM)
endfunction()

# A game of Android: its libmain.so ('target'), its manifest ('package', 'label'), its assets, its base APK
# (build/bin/android/'base'-base.apk) and this computer's ('debug'-debug.apk)
function(ssriders_android_game target program base debug package label assets)
	ssriders_android_library(${target} ${program})

	set(SSRIDERS_ANDROID_PACKAGE ${package})
	set(SSRIDERS_ANDROID_LABEL ${label})
	set(manifest ${SSRIDERS_APK_WORK}/${base}/AndroidManifest.xml)
	configure_file(${CMAKE_SOURCE_DIR}/ports/android/AndroidManifest.xml.in ${manifest} @ONLY)

	# the game's files in its APKs: the libraries of every ABI (without their symbols: llvm-strip takes any) and the
	# Java, named as the APK has them
	set(files ${SSRIDERS_APK_WORK}/${base}/files)
	set(this_abi ${files}/lib/${ANDROID_ABI})
	set(more_libraries "")
	set(more_depends "")
	foreach(abi IN LISTS SSRIDERS_MORE_ABIS)
		set(dir ${CMAKE_BINARY_DIR}/abi/${abi})
		list(APPEND more_libraries
			COMMAND ${CMAKE_COMMAND} -E make_directory ${files}/lib/${abi}
			COMMAND ${CMAKE_STRIP} --strip-unneeded -o ${files}/lib/${abi}/libmain.so ${dir}/${target}/libmain.so
			COMMAND ${CMAKE_STRIP} --strip-unneeded -o ${files}/lib/${abi}/libSDL3.so ${dir}/_deps/sdl3-build/libSDL3.so)
		list(APPEND more_depends ssriders_android_${abi} ${dir}/${target}/libmain.so ${dir}/_deps/sdl3-build/libSDL3.so)
	endforeach()
	list(TRANSFORM SSRIDERS_APK_LIBRARIES PREPEND ${files}/ OUTPUT_VARIABLE libraries_in_files)
	add_custom_command(OUTPUT ${files}/classes.dex ${libraries_in_files}
		COMMAND ${CMAKE_COMMAND} -E rm -rf ${files}
		COMMAND ${CMAKE_COMMAND} -E make_directory ${this_abi}
		COMMAND ${CMAKE_STRIP} --strip-unneeded -o ${this_abi}/libmain.so $<TARGET_FILE:${target}>
		COMMAND ${CMAKE_STRIP} --strip-unneeded -o ${this_abi}/libSDL3.so $<TARGET_FILE:SDL3::SDL3>
		${more_libraries}
		COMMAND ${CMAKE_COMMAND} -E copy ${SSRIDERS_APK_WORK}/dex/classes.dex ${files}
		DEPENDS ${target} SDL3-shared ${SSRIDERS_APK_WORK}/dex/classes.dex ${more_depends}
		COMMENT "${label}'s libraries (${ANDROID_ABI} ${SSRIDERS_MORE_ABIS}) and Java"
		VERBATIM)

	# its base APK, for Sunset Riders APK (ports/android/apk), which puts the player's assets pack in it (and their
	# icon, ic_launcher_own.xml and the picture in ic_launcher_art's place), and signs it: no pack, no signature
	set(base_apk ${SSRIDERS_BIN_DIR}/android/${base}-base.apk)
	ssriders_apk(${base_apk} ${SSRIDERS_APK_WORK}/${base}/base ${manifest} ${files} "${assets}" "" "")

	# this computer's own: its assets pack, its icon (SSRIDERS_ANDROID_ICON, as Sunset Riders APK puts it) and the
	# debug key
	set(stage ${SSRIDERS_APK_WORK}/${base}/player)
	set(player_assets ${assets})
	if(EXISTS ${SSRIDERS_ANDROID_PACK})
		list(APPEND player_assets ${SSRIDERS_ANDROID_PACK})
	endif()
	set(extra "")
	set(extra_files "")
	if(SSRIDERS_ANDROID_ICON)
		get_filename_component(type ${SSRIDERS_ANDROID_ICON} LAST_EXT)
		string(TOLOWER ${type} type)
		set(mipmap ${stage}/res/mipmap-xxxhdpi)
		list(APPEND extra
			COMMAND ${CMAKE_COMMAND} -E rm -f ${mipmap}/ic_launcher.png ${mipmap}/ic_launcher_art.png
			COMMAND ${CMAKE_COMMAND} -E copy ${SSRIDERS_ANDROID_ICON} ${mipmap}/ic_launcher${type}
			COMMAND ${CMAKE_COMMAND} -E copy ${SSRIDERS_ANDROID_ICON} ${mipmap}/ic_launcher_art${type}
			COMMAND ${CMAKE_COMMAND} -E copy ${stage}/res/mipmap-anydpi-v26/ic_launcher_own.xml
				${stage}/res/mipmap-anydpi-v26/ic_launcher.xml)
		list(APPEND extra_files ${SSRIDERS_ANDROID_ICON})
	endif()
	ssriders_apk(${SSRIDERS_APK_WORK}/${base}/player.apk ${stage} ${manifest} ${files} "${player_assets}" "${extra}"
		"${extra_files}")
	set(debug_apk ${SSRIDERS_BIN_DIR}/android/${debug}-debug.apk)    # (not Sunset Riders APK's own)
	add_custom_command(OUTPUT ${debug_apk}
		COMMAND ${SSRIDERS_WITH_JAVA} ${SSRIDERS_APKSIGNER} sign --ks ${SSRIDERS_KEYSTORE} --ks-pass pass:android
			--ks-key-alias androiddebugkey --key-pass pass:android --out ${debug_apk}
			${SSRIDERS_APK_WORK}/${base}/player.apk
		DEPENDS ${SSRIDERS_APK_WORK}/${base}/player.apk ${SSRIDERS_KEYSTORE_MADE}
		COMMENT "This computer's ${label}, signed: ${debug_apk}"
		VERBATIM)
	set(SSRIDERS_ANDROID_OUTPUTS ${SSRIDERS_ANDROID_OUTPUTS} ${base_apk} ${debug_apk} PARENT_SCOPE)
endfunction()

# (the assets: the touch controls' letters, and the console version's splash and CONTROLS' buttons)
set(SSRIDERS_ANDROID_FONT ${CMAKE_SOURCE_DIR}/ports/sdl/font/font.bmp)
ssriders_android_game(ssriders_android ssriders_console_game ssriders SunsetRiders io.github.cheviman.sunset_riders
	"Sunset Riders Most Wanted Edition" "${SSRIDERS_ANDROID_FONT};${SSRIDERS_DEVICE_PICTURES}")
ssriders_android_game(ssriders_arcade_android ssriders_game ssriders-arcade SunsetRiders-Arcade
	io.github.cheviman.sunset_riders_arcade "Sunset Riders Arcade" "${SSRIDERS_ANDROID_FONT}")
add_custom_target(ssriders_apks ALL DEPENDS ${SSRIDERS_ANDROID_OUTPUTS})
