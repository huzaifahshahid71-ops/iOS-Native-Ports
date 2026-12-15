cmake_minimum_required(VERSION 3.25)
project(OpenBloodMoney LANGUAGES C CXX)

set(OB_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
get_filename_component(OB_ROOT "${OB_ROOT}" ABSOLUTE)
set(OB_PREFIX_MAP_FLAGS
    "-ffile-prefix-map=${OB_ROOT}=."
    "-ffile-prefix-map=${CMAKE_BINARY_DIR}=build")
set(OB_ICON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/launcher/icons")
set(OB_PORT_JSON_PATH "${CMAKE_CURRENT_SOURCE_DIR}/port.json")
file(READ "${OB_PORT_JSON_PATH}" OB_PORT_JSON)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${OB_PORT_JSON_PATH}" "${OB_ROOT}/tools/config/source-tree.json")

find_package(Python3 REQUIRED COMPONENTS Interpreter)
if(ANDROID OR IOS)
    set(OB_SDL_SOURCE "" CACHE PATH "Pinned SDL3 source directory")
    set(SDL_SHARED ${ANDROID} CACHE BOOL "" FORCE)
    if(IOS)
        set(SDL_STATIC ON CACHE BOOL "" FORCE)
    else()
        set(SDL_STATIC OFF CACHE BOOL "" FORCE)
    endif()
    set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
    set(SDL_TESTS OFF CACHE BOOL "" FORCE)
    add_subdirectory("${OB_SDL_SOURCE}" sdl EXCLUDE_FROM_ALL)
else()
    find_package(SDL3 REQUIRED CONFIG)
endif()
if(TARGET SDL3::SDL3-static AND NOT ANDROID)
    set(OB_SDL_TARGET SDL3::SDL3-static)
else()
    set(OB_SDL_TARGET SDL3::SDL3)
endif()
if(ANDROID)
    set(CMAKE_POSITION_INDEPENDENT_CODE ON)
endif()
if(EMSCRIPTEN)
    add_compile_options(-fwasm-exceptions -sSUPPORT_LONGJMP=wasm)
    add_link_options(-fwasm-exceptions -sSUPPORT_LONGJMP=wasm)
endif()
find_package(ZLIB REQUIRED)
string(JSON OB_ZLIB_VERSION GET "${OB_PORT_JSON}" zlib version)
set(OB_MINIZIP_DIR "${OB_ROOT}/tools/third_party/port/src/zlib-${OB_ZLIB_VERSION}/contrib/minizip")
add_library(openblood_minizip STATIC
    "${OB_MINIZIP_DIR}/ioapi.c" "${OB_MINIZIP_DIR}/unzip.c")
target_include_directories(openblood_minizip SYSTEM PUBLIC "${OB_MINIZIP_DIR}")
target_compile_definitions(openblood_minizip PRIVATE NOUNCRYPT)
target_compile_options(openblood_minizip PRIVATE ${OB_PREFIX_MAP_FLAGS})
if(APPLE)
    target_compile_definitions(openblood_minizip PRIVATE USE_FILE32API)
endif()
target_link_libraries(openblood_minizip PUBLIC ZLIB::ZLIB)

string(JSON OB_IMGUI_VERSION GET "${OB_PORT_JSON}" imgui version)
set(OB_IMGUI_DIR "${OB_ROOT}/tools/third_party/port/imgui-${OB_IMGUI_VERSION}" CACHE PATH "Dear ImGui source directory")
if(NOT EXISTS "${OB_IMGUI_DIR}/imgui.cpp")
    message(FATAL_ERROR "Dear ImGui ${OB_IMGUI_VERSION} is not installed at ${OB_IMGUI_DIR}; run make port-setup")
endif()

add_library(openblood_imgui STATIC
    "${OB_IMGUI_DIR}/imgui.cpp"
    "${OB_IMGUI_DIR}/imgui_demo.cpp"
    "${OB_IMGUI_DIR}/imgui_draw.cpp"
    "${OB_IMGUI_DIR}/imgui_tables.cpp"
    "${OB_IMGUI_DIR}/imgui_widgets.cpp"
    "${OB_IMGUI_DIR}/backends/imgui_impl_sdl3.cpp"
    "${OB_IMGUI_DIR}/backends/imgui_impl_sdlgpu3.cpp")
target_include_directories(openblood_imgui SYSTEM PUBLIC "${OB_IMGUI_DIR}" "${OB_IMGUI_DIR}/backends")
target_link_libraries(openblood_imgui PUBLIC ${OB_SDL_TARGET})
target_compile_options(openblood_imgui PRIVATE -w -std=gnu++14 ${OB_PREFIX_MAP_FLAGS})

string(JSON OB_LUA_VERSION GET "${OB_PORT_JSON}" lua version)
set(OB_LUA_DIR "${OB_ROOT}/tools/third_party/port/lua-${OB_LUA_VERSION}/src" CACHE PATH "Lua source directory")
if(NOT EXISTS "${OB_LUA_DIR}/lua.h")
    message(FATAL_ERROR "Lua ${OB_LUA_VERSION} is not installed at ${OB_LUA_DIR}; run make port-setup")
endif()
file(GLOB OB_LUA_SOURCES "${OB_LUA_DIR}/*.c")
list(FILTER OB_LUA_SOURCES EXCLUDE REGEX "/(lua|luac)\\.c$")
add_library(openblood_lua STATIC ${OB_LUA_SOURCES})
target_include_directories(openblood_lua SYSTEM PUBLIC "${OB_LUA_DIR}")
target_compile_options(openblood_lua PRIVATE -w -O2 ${OB_PREFIX_MAP_FLAGS})
if(IOS)
    target_compile_definitions(openblood_lua PRIVATE LUA_USE_IOS)
endif()

# ARM's ASTC encoder: converts the textures once for GPUs that read ASTC but
# not the PC version's DXT (most phones), into a cache (texturecachesdl.cpp).
# It picks its SIMD from the compiler's target: NEON on arm64, SSE2 on x86-64.
string(JSON OB_ASTCENC_VERSION GET "${OB_PORT_JSON}" astcenc version)
set(OB_ASTCENC_DIR "${OB_ROOT}/tools/third_party/port/astc-encoder-${OB_ASTCENC_VERSION}/Source" CACHE PATH "astcenc source directory")
if(NOT EXISTS "${OB_ASTCENC_DIR}/astcenc.h")
    message(FATAL_ERROR "astc-encoder ${OB_ASTCENC_VERSION} is not installed at ${OB_ASTCENC_DIR}; run make port-setup")
endif()
file(GLOB OB_ASTCENC_SOURCES "${OB_ASTCENC_DIR}/astcenc_*.cpp")
# The port's C interface to it: astcenc.h needs the C++ standard library,
# which the platform code is built without.
add_library(openblood_astcenc STATIC ${OB_ASTCENC_SOURCES} astcwrap/astcwrap.cpp)
target_include_directories(openblood_astcenc SYSTEM PUBLIC "${OB_ASTCENC_DIR}")
target_compile_options(openblood_astcenc PRIVATE -w -O2 -std=c++14 ${OB_PREFIX_MAP_FLAGS})

function(ob_json_list output key)
    string(JSON count LENGTH "${OB_PORT_JSON}" ${key})
    set(items)
    if(count GREATER 0)
        math(EXPR last "${count} - 1")
        foreach(index RANGE ${last})
            string(JSON item GET "${OB_PORT_JSON}" ${key} ${index})
            list(APPEND items "${item}")
        endforeach()
    endif()
    set(${output} "${items}" PARENT_SCOPE)
endfunction()

ob_json_list(OB_DEFINES defines)
ob_json_list(OB_FLAGS flags)
ob_json_list(OB_C_FLAGS c_flags)
ob_json_list(OB_CXX_FLAGS cxx_flags)

execute_process(
    COMMAND "${Python3_EXECUTABLE}" "${OB_ROOT}/tools/port/port_units.py" --engine
    OUTPUT_VARIABLE OB_PORT_ENGINE_SOURCES
    OUTPUT_STRIP_TRAILING_WHITESPACE
    COMMAND_ERROR_IS_FATAL ANY)
string(REPLACE "\n" ";" OB_PORT_ENGINE_SOURCES "${OB_PORT_ENGINE_SOURCES}")
list(TRANSFORM OB_PORT_ENGINE_SOURCES PREPEND "${OB_ROOT}/")

function(ob_game_flags target)
    target_include_directories(${target} PRIVATE "${OB_ROOT}/src")
    target_compile_definitions(${target} PRIVATE ${OB_DEFINES})
    target_compile_options(${target} PRIVATE ${OB_FLAGS} ${OB_PREFIX_MAP_FLAGS} -w
        "$<$<PLATFORM_ID:Windows>:SHELL:-include ${CMAKE_CURRENT_SOURCE_DIR}/engine/system/_sdl/mingwmemicmp.h>")
    foreach(flag ${OB_C_FLAGS})
        target_compile_options(${target} PRIVATE "$<$<COMPILE_LANGUAGE:C>:${flag}>")
    endforeach()
    foreach(flag ${OB_CXX_FLAGS})
        target_compile_options(${target} PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:${flag}>")
    endforeach()
endfunction()

# The game units, in link order: the order of their static initializers, which the
# game depends on (the first action block that binds a name owns it). Game
# functions the port replaces are weak definitions here (OBM_FN,
# docs/development/port/overrides.md), so the port's own definitions take their place.
execute_process(
    COMMAND "${Python3_EXECUTABLE}" "${OB_ROOT}/tools/port/port_units.py"
    OUTPUT_VARIABLE OB_GAME_UNITS
    OUTPUT_STRIP_TRAILING_WHITESPACE
    COMMAND_ERROR_IS_FATAL ANY)
string(REPLACE "\n" ";" OB_GAME_UNITS "${OB_GAME_UNITS}")
list(TRANSFORM OB_GAME_UNITS PREPEND "${OB_ROOT}/")

add_library(openblood_game OBJECT EXCLUDE_FROM_ALL ${OB_GAME_UNITS})
ob_game_flags(openblood_game)

add_library(openblood_port_engine OBJECT ${OB_PORT_ENGINE_SOURCES})
ob_game_flags(openblood_port_engine)

if(NOT ANDROID AND NOT IOS AND NOT EMSCRIPTEN)
enable_testing()
add_executable(openblood_native_asm_test "${OB_ROOT}/tools/port/tests/native_asm_test.cpp"
    "${OB_ROOT}/src/engine/drawing/old/_ps2/BoneMatFixPS2.cpp"
    "${OB_ROOT}/src/engine/drawing/old/_ps2/BoneParentMatPS2.cpp"
    "${OB_ROOT}/src/engine/drawing/old/_ps2/calclightdot3.cpp"
    "${OB_ROOT}/src/engine/drawing/old/_ps2/zolddrawps2.cpp"
    "${OB_ROOT}/src/engine/zstdlib/Vec3.cpp")
ob_game_flags(openblood_native_asm_test)
target_link_libraries(openblood_native_asm_test PRIVATE openblood_port_engine m)
add_test(NAME openblood_native_asm_test COMMAND openblood_native_asm_test)

add_executable(openblood_visibility_test "${OB_ROOT}/tools/port/tests/visibility_test.cpp"
    "${OB_ROOT}/src/engine/drawing/old/_ps2/spherechecks.cpp"
    "${OB_ROOT}/src/engine/drawing/old/_ps2/zoldviewps2.cpp")
ob_game_flags(openblood_visibility_test)
target_link_libraries(openblood_visibility_test PRIVATE openblood_port_engine m)
add_test(NAME openblood_visibility_test COMMAND openblood_visibility_test)

# A host test of the port's own code: tools/port/tests/SOURCE with the port
# units it needs (SOURCES), built with the port's flags and run with ARGS.
function(ob_port_host_test name source)
    cmake_parse_arguments(PARSE_ARGV 2 TEST "" "" "SOURCES;LIBS;ARGS")
    add_executable(${name} "${OB_ROOT}/tools/port/tests/${source}" ${TEST_SOURCES})
    target_include_directories(${name} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_include_directories(${name} SYSTEM PRIVATE "${OB_ROOT}/src")
    target_compile_definitions(${name} PRIVATE ${OB_DEFINES})
    target_compile_options(${name} PRIVATE ${OB_FLAGS} -Wall -Werror=return-type)
    foreach(flag ${OB_CXX_FLAGS})
        target_compile_options(${name} PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:${flag}>")
    endforeach()
    target_compile_options(${name} PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:-std=gnu++14>")
    target_link_libraries(${name} PRIVATE ${OB_SDL_TARGET} ${TEST_LIBS})
    add_test(NAME ${name} COMMAND ${name} ${TEST_ARGS})
endfunction()

# The mod system's parsers (JSON, zip packages, glTF meshes) and activation
# rules, against hostile inputs. No GPU device, game data or user files.
ob_port_host_test(openblood_mod_parsers_test mod_parsers_test.cpp
    SOURCES
        engine/mods/_sdl/modjson.cpp
        engine/mods/_sdl/modzip.cpp
        engine/mods/_sdl/modglbparse.cpp
        engine/mods/_sdl/modmanager.cpp
        engine/system/_sdl/disc.cpp
        engine/system/_sdl/settingssdl.cpp
        engine/system/_sdl/pczip.cpp
        engine/system/_sdl/userfiles.cpp
    LIBS openblood_minizip ZLIB::ZLIB m
    ARGS "${CMAKE_CURRENT_BINARY_DIR}/mod_parsers_test")

add_test(NAME openblood_blender_addon_test
    COMMAND "${Python3_EXECUTABLE}" -m unittest tools.port.tests.blender_addon_test.CoordsAndPackagingTest
    WORKING_DIRECTORY "${OB_ROOT}")

# The Reprisal HUD style's rules (port/builtin_mods/hud_style), with a Lua 5.4
# interpreter when one is installed.
find_program(OB_LUA54_INTERPRETER NAMES lua5.4 lua54 lua5.5 lua55)
if(OB_LUA54_INTERPRETER)
    add_test(NAME openblood_hud_style_rules_test
        COMMAND "${OB_LUA54_INTERPRETER}" tools/port/tests/hud_style_rules_test.lua
        WORKING_DIRECTORY "${OB_ROOT}")
    # The Instinct mod's switch and fade (port/builtin_mods/instinct).
    add_test(NAME openblood_instinct_state_test
        COMMAND "${OB_LUA54_INTERPRETER}" tools/port/tests/instinct_state_test.lua
        WORKING_DIRECTORY "${OB_ROOT}")
    add_test(NAME openblood_freelancer_test
        COMMAND "${OB_LUA54_INTERPRETER}" tools/port/tests/freelancer_test.lua
        WORKING_DIRECTORY "${OB_ROOT}")
    # The Randomiser's codes and contracts (port/builtin_mods/randomiser).
    add_test(NAME openblood_randomiser_test
        COMMAND "${OB_LUA54_INTERPRETER}" tools/port/tests/randomiser_test.lua
        WORKING_DIRECTORY "${OB_ROOT}")
endif()

ob_port_host_test(openblood_save_settings_test save_settings_test.cpp
    SOURCES
        hitman3/gui/_sdl/savesdl.cpp
        hitman3/gui/_sdl/saveimportsdl.cpp
        engine/mods/_sdl/modjson.cpp
        engine/system/_sdl/disc.cpp
        engine/system/_sdl/settingssdl.cpp
        engine/system/_sdl/pczip.cpp
        engine/system/_sdl/userfiles.cpp
    LIBS openblood_minizip ZLIB::ZLIB m
    ARGS "${CMAKE_CURRENT_BINARY_DIR}/save_settings_test")

ob_port_host_test(openblood_touch_controls_test touch_controls_test.cpp
    SOURCES
        engine/system/_sdl/touchcontrolscore.cpp
        engine/mods/_sdl/modjson.cpp
        engine/system/_sdl/disc.cpp
        engine/system/_sdl/settingssdl.cpp
        engine/system/_sdl/pczip.cpp
        engine/system/_sdl/userfiles.cpp
    LIBS openblood_minizip ZLIB::ZLIB m)

ob_port_host_test(openblood_touch_icons_test touch_icons_test.cpp LIBS openblood_imgui m)

# The modern controller layout's translator (sysinputsdl.h), header only.
ob_port_host_test(openblood_modern_pad_test modern_pad_test.cpp)

# Reprisal's third-person camera and aim assist arithmetic (reprisalcamerasdl.h), header only.
ob_port_host_test(openblood_reprisal_camera_test reprisal_camera_test.cpp LIBS m)

# Reprisal's gameplay rules (reprisalrulessdl.h): fibre wire, last stand, hot-swap, ammunition warnings.
ob_port_host_test(openblood_reprisal_rules_test reprisal_rules_test.cpp LIBS m)

endif()

# Each level's scene scripts, src/scripts/LEVEL, built into the executable
# (docs/development/port/native-scripts.md). The flags pin what the C means where ee-gcc and
# the EE define it and clang leaves it open. Every level carries its own version
# of the shared scripts under the same names, so tools/port/script_level_objects.py
# prefixes each level's symbols and gathers its data into the level's own sections.
set(OB_SCRIPT_LEVELS HIDEOUT M00 M01 M02 M03 M04 M05 M06 M08 M09 M10 M11 M12 M13)
set(OB_SHARED_SCRIPTS_PATH "${OB_ROOT}/src/scripts/shared-scripts.json")
file(READ "${OB_SHARED_SCRIPTS_PATH}" OB_SHARED_SCRIPTS_JSON)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${OB_SHARED_SCRIPTS_PATH}")
set(OB_SCRIPT_C_FLAGS -std=gnu99 -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks
    -ftrivial-auto-var-init=zero -ffp-contract=off -fsigned-char -fno-common -w ${OB_PREFIX_MAP_FLAGS})
set(OB_SCRIPT_OBJECTS)
foreach(level ${OB_SCRIPT_LEVELS})
    file(GLOB OB_LEVEL_SOURCES CONFIGURE_DEPENDS "${OB_ROOT}/src/scripts/${level}/*.c")
    string(JSON ob_shared_count LENGTH "${OB_SHARED_SCRIPTS_JSON}" ${level})
    if(ob_shared_count GREATER 0)
        math(EXPR ob_shared_last "${ob_shared_count} - 1")
        foreach(ob_shared_index RANGE ${ob_shared_last})
            string(JSON ob_shared_stem GET "${OB_SHARED_SCRIPTS_JSON}" ${level} ${ob_shared_index})
            list(APPEND OB_LEVEL_SOURCES "${OB_ROOT}/src/scripts/Alllevels/${ob_shared_stem}.c")
        endforeach()
    endif()
    list(APPEND OB_LEVEL_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/engine/zstdlib/_sdl/scriptlibrarysdl.c")
    add_library(openblood_scripts_${level} OBJECT EXCLUDE_FROM_ALL ${OB_LEVEL_SOURCES})
    target_include_directories(openblood_scripts_${level} PRIVATE
        "${OB_ROOT}/port/scriptsdk/include" "${OB_ROOT}/src/scripts/${level}" "${OB_ROOT}/src/scripts" "${CMAKE_CURRENT_SOURCE_DIR}")
    target_compile_definitions(openblood_scripts_${level} PRIVATE OPENBLOOD_ORIGINAL_SCRIPT_IMAGE)
    target_compile_options(openblood_scripts_${level} PRIVATE ${OB_SCRIPT_C_FLAGS})
    set(ob_level_directory "${CMAKE_CURRENT_BINARY_DIR}/script-objects/${level}")
    set(ob_level_objects)
    foreach(ob_source ${OB_LEVEL_SOURCES})
        get_filename_component(ob_source_name "${ob_source}" NAME)
        list(APPEND ob_level_objects "${ob_level_directory}/${ob_source_name}${CMAKE_C_OUTPUT_EXTENSION}")
    endforeach()
    add_custom_command(
        OUTPUT ${ob_level_objects}
        COMMAND "${Python3_EXECUTABLE}" "${OB_ROOT}/tools/port/script_level_objects.py"
            ${level} "${ob_level_directory}" "$<TARGET_OBJECTS:openblood_scripts_${level}>"
        DEPENDS openblood_scripts_${level} "$<TARGET_OBJECTS:openblood_scripts_${level}>"
            "${OB_ROOT}/tools/port/script_level_objects.py"
        COMMENT "Preparing the ${level} scripts for the executable"
        COMMAND_EXPAND_LISTS
        VERBATIM)
    set_source_files_properties(${ob_level_objects} PROPERTIES EXTERNAL_OBJECT TRUE GENERATED TRUE)
    list(APPEND OB_SCRIPT_OBJECTS ${ob_level_objects})
endforeach()

file(GLOB_RECURSE OB_PLATFORM_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/engine/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/hitman3/*.cpp")
list(FILTER OB_PLATFORM_SOURCES INCLUDE REGEX "/_sdl/")

string(JSON OB_DXC_VERSION GET "${OB_PORT_JSON}" dxc version)
string(JSON OB_SPIRV_CROSS_VERSION GET "${OB_PORT_JSON}" spirv_cross version)
set(OB_DXC "${OB_ROOT}/tools/third_party/port/dxc-${OB_DXC_VERSION}/bin/dxc" CACHE FILEPATH "DXC shader compiler")
set(OB_SPIRV_CROSS "${OB_ROOT}/tools/third_party/port/spirv-cross-${OB_SPIRV_CROSS_VERSION}/bin/spirv-cross" CACHE FILEPATH "SPIRV-Cross")
file(GLOB OB_SHADER_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/shaders/*.hlsl")
set(OB_SHADER_MANIFEST "${CMAKE_CURRENT_SOURCE_DIR}/shaders/shaders.json")
set(OB_SHADER_OUTPUT "${CMAKE_CURRENT_SOURCE_DIR}/shaders/generated/shaderssdl_generated.cpp")
if(EXISTS "${OB_DXC}" AND EXISTS "${OB_SPIRV_CROSS}")
    add_custom_command(
        OUTPUT "${OB_SHADER_OUTPUT}"
        COMMAND "${Python3_EXECUTABLE}" "${OB_ROOT}/tools/port/build_shaders.py"
            --dxc "${OB_DXC}" --spirv-cross "${OB_SPIRV_CROSS}" --manifest "${OB_SHADER_MANIFEST}"
            --work "${CMAKE_CURRENT_BINARY_DIR}/shaders" --output "${OB_SHADER_OUTPUT}"
        DEPENDS ${OB_SHADER_SOURCES} "${OB_SHADER_MANIFEST}" "${OB_ROOT}/tools/port/build_shaders.py"
        VERBATIM)
endif()
list(APPEND OB_PLATFORM_SOURCES "${OB_SHADER_OUTPUT}")
if(EMSCRIPTEN)
    string(JSON OB_NAGA_VERSION GET "${OB_PORT_JSON}" naga version)
    set(OB_NAGA "${OB_ROOT}/tools/third_party/port/naga-${OB_NAGA_VERSION}/bin/naga" CACHE FILEPATH "naga shader translator")
    set(OB_WGSL_OUTPUT "${CMAKE_CURRENT_SOURCE_DIR}/shaders/generated/shaderswgsl_generated.cpp")
    if(EXISTS "${OB_DXC}" AND EXISTS "${OB_NAGA}")
        add_custom_command(
            OUTPUT "${OB_WGSL_OUTPUT}"
            COMMAND "${Python3_EXECUTABLE}" "${OB_ROOT}/tools/port/build_shaders.py" --wgsl
                --dxc "${OB_DXC}" --naga "${OB_NAGA}" --manifest "${OB_SHADER_MANIFEST}"
                --work "${CMAKE_CURRENT_BINARY_DIR}/shaders" --wgsl-output "${OB_WGSL_OUTPUT}"
            DEPENDS ${OB_SHADER_SOURCES} "${OB_SHADER_MANIFEST}" "${OB_ROOT}/tools/port/build_shaders.py"
            VERBATIM)
    endif()
    list(APPEND OB_PLATFORM_SOURCES "${OB_WGSL_OUTPUT}")
endif()
if(IOS)
    enable_language(OBJC)
    list(APPEND OB_PLATFORM_SOURCES mobile/sharedsaves.m mobile/filepicker.m mobile/haptics.m)
    set_source_files_properties(mobile/sharedsaves.m mobile/filepicker.m mobile/haptics.m PROPERTIES COMPILE_OPTIONS -fobjc-arc)
endif()

set(OB_LAUNCHER_ASSETS
    launcher/assets/Barlow-Medium.ttf
    launcher/assets/BarlowCondensed-SemiBold.ttf
    launcher/assets/BarlowCondensed-Bold.ttf
    launcher/assets/Barlow-OFL.txt
    launcher/assets/Inter-Medium.ttf
    launcher/assets/Inter-Bold.ttf
    launcher/assets/InterDisplay-Black.ttf
    launcher/assets/Inter-OFL.txt)
list(TRANSFORM OB_LAUNCHER_ASSETS PREPEND "${CMAKE_CURRENT_SOURCE_DIR}/")
set(OB_LAUNCHER_HEADER "${CMAKE_CURRENT_BINARY_DIR}/launcher_assets.h")
add_custom_command(
    OUTPUT "${OB_LAUNCHER_HEADER}"
    COMMAND "${Python3_EXECUTABLE}" "${OB_ROOT}/tools/port/embed_launcher_assets.py"
        "${OB_LAUNCHER_HEADER}" ${OB_LAUNCHER_ASSETS}
    DEPENDS ${OB_LAUNCHER_ASSETS} "${OB_ROOT}/tools/port/embed_launcher_assets.py"
    VERBATIM)
add_library(openblood_platform OBJECT ${OB_PLATFORM_SOURCES} "${OB_LAUNCHER_HEADER}")
set_property(SOURCE hitman3/hitman3/_sdl/launchersdl.cpp APPEND PROPERTY INCLUDE_DIRECTORIES "${CMAKE_CURRENT_BINARY_DIR}")
if(NOT ANDROID AND NOT IOS)
    set(OB_WINDOW_ICON "${OB_ICON_DIR}/OpenBloodMoneyWindow.png")
    set(OB_ICON_HEADER "${CMAKE_CURRENT_BINARY_DIR}/app_icon.h")
    add_custom_command(
        OUTPUT "${OB_ICON_HEADER}"
        COMMAND "${Python3_EXECUTABLE}" "${OB_ROOT}/tools/port/embed_launcher_assets.py"
            "${OB_ICON_HEADER}" "${OB_WINDOW_ICON}"
        DEPENDS "${OB_WINDOW_ICON}" "${OB_ROOT}/tools/port/embed_launcher_assets.py"
        VERBATIM)
    target_sources(openblood_platform PRIVATE "${OB_ICON_HEADER}")
    set_property(SOURCE engine/drawing/old/_sdl/gpusdl.cpp APPEND PROPERTY INCLUDE_DIRECTORIES "${CMAKE_CURRENT_BINARY_DIR}")
endif()
target_include_directories(openblood_platform PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_include_directories(openblood_platform SYSTEM PRIVATE "${OB_ROOT}/src")
target_compile_definitions(openblood_platform PRIVATE ${OB_DEFINES} OPENBLOOD_DEV_BUILTIN_MODS=1)
target_compile_options(openblood_platform PRIVATE ${OB_FLAGS} ${OB_PREFIX_MAP_FLAGS} -Wall -Wno-unused-private-field -Werror=return-type)
foreach(flag ${OB_CXX_FLAGS})
    target_compile_options(openblood_platform PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:${flag}>")
endforeach()
# The debug overlay includes Dear ImGui, which needs C++11. The game units keep
# the original gnu++98; only the port's own platform sources move forward.
target_compile_options(openblood_platform PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:-std=gnu++14;-fno-sized-deallocation>")

# The PS2 movie streams (.pss) are MPEG-2 program streams; the platform movie
# player decodes them with FFmpeg when it is installed. Without it the player
# compiles to the old stub and cutscenes are skipped.
option(OB_WITH_FFMPEG "Play the .pss movies with FFmpeg when it is installed" ON)
option(OB_REQUIRE_FFMPEG "Fail if FFmpeg is unavailable" OFF)
set(OB_FFMPEG_ROOT "" CACHE PATH "Target-specific FFmpeg installation")
if(OB_WITH_FFMPEG AND OB_FFMPEG_ROOT)
    find_path(FFMPEG_INCLUDE_DIR libavformat/avformat.h PATHS "${OB_FFMPEG_ROOT}/include"
        NO_DEFAULT_PATH NO_CMAKE_FIND_ROOT_PATH)
    foreach(library AVFORMAT AVCODEC AVUTIL SWSCALE)
        string(TOLOWER "${library}" library_name)
        find_library(${library}_LIBRARY "${library_name}" PATHS "${OB_FFMPEG_ROOT}/lib"
            NO_DEFAULT_PATH NO_CMAKE_FIND_ROOT_PATH)
    endforeach()
elseif(OB_WITH_FFMPEG)
    find_path(FFMPEG_INCLUDE_DIR libavformat/avformat.h
        HINTS /opt/homebrew/include /usr/local/include)
    find_library(AVFORMAT_LIBRARY avformat HINTS /opt/homebrew/lib /usr/local/lib)
    find_library(AVCODEC_LIBRARY avcodec HINTS /opt/homebrew/lib /usr/local/lib)
    find_library(AVUTIL_LIBRARY avutil HINTS /opt/homebrew/lib /usr/local/lib)
    find_library(SWSCALE_LIBRARY swscale HINTS /opt/homebrew/lib /usr/local/lib)
endif()
if(OB_WITH_FFMPEG AND FFMPEG_INCLUDE_DIR AND AVFORMAT_LIBRARY AND AVCODEC_LIBRARY AND AVUTIL_LIBRARY AND SWSCALE_LIBRARY)
    find_package(Threads REQUIRED)
    set(OB_FFMPEG_LIBRARIES "${AVFORMAT_LIBRARY}" "${AVCODEC_LIBRARY}" "${SWSCALE_LIBRARY}" "${AVUTIL_LIBRARY}"
        Threads::Threads $<$<PLATFORM_ID:Windows>:bcrypt>)
    target_include_directories(openblood_platform SYSTEM PRIVATE "${FFMPEG_INCLUDE_DIR}")
    target_compile_definitions(openblood_platform PRIVATE OPENBLOOD_HAVE_FFMPEG=1)
    target_link_libraries(openblood_platform PRIVATE ${OB_FFMPEG_LIBRARIES})
elseif(OB_REQUIRE_FFMPEG)
    message(FATAL_ERROR "Target FFmpeg libraries were not found")
else()
    set(OB_FFMPEG_LIBRARIES)
    message(WARNING "Built without FFmpeg: .pss movie cutscenes will not play")
endif()
target_link_libraries(openblood_platform PRIVATE ${OB_SDL_TARGET} openblood_imgui openblood_lua openblood_astcenc openblood_minizip)

string(JSON OB_DEFAULT_VERSION GET "${OB_PORT_JSON}" version)
set(OB_VERSION "${OB_DEFAULT_VERSION}" CACHE STRING "Build version")
set(OB_VERSION_SHORT "0.0.0")
set(OB_VERSION_BUNDLE "1")
set(OB_VERSION_RC "0,0,0,0")
string(STRIP "${OB_VERSION}" OB_VERSION_CLEAN)
if(OB_VERSION_CLEAN STREQUAL "")
    set(OB_VERSION_CLEAN "${OB_DEFAULT_VERSION}")
endif()
string(REGEX REPLACE "^v([0-9])" "\\1" OB_VERSION_STRING "${OB_VERSION_CLEAN}")
if(OB_VERSION_STRING STREQUAL "")
    set(OB_VERSION_STRING "${OB_DEFAULT_VERSION}")
endif()
if(OB_VERSION_STRING MATCHES "^[0-9]")
    set(OB_VERSION_DISPLAY "v${OB_VERSION_STRING}")
else()
    set(OB_VERSION_DISPLAY "${OB_VERSION_STRING}")
endif()
target_compile_definitions(openblood_platform PRIVATE "OPENBLOOD_VERSION=\"${OB_VERSION_DISPLAY}\"")
string(REPLACE "\\" "\\\\" OB_VERSION_RC_STRING "${OB_VERSION_STRING}")
string(REPLACE "\"" "\\\"" OB_VERSION_RC_STRING "${OB_VERSION_RC_STRING}")
if(OB_VERSION_CLEAN MATCHES "^v?([0-9]+)(\\.([0-9]+))?(\\.([0-9]+))?(\\.([0-9]+))?([-+].*)?$")
    set(OB_VERSION_MAJOR "${CMAKE_MATCH_1}")
    set(OB_VERSION_MINOR "${CMAKE_MATCH_3}")
    set(OB_VERSION_PATCH "${CMAKE_MATCH_5}")
    set(OB_VERSION_TWEAK "${CMAKE_MATCH_7}")
    if(OB_VERSION_MINOR STREQUAL "")
        set(OB_VERSION_MINOR 0)
    endif()
    if(OB_VERSION_PATCH STREQUAL "")
        set(OB_VERSION_PATCH 0)
    endif()
    if(OB_VERSION_TWEAK STREQUAL "")
        set(OB_VERSION_TWEAK 0)
    endif()
    set(OB_VERSION_SHORT "${OB_VERSION_MAJOR}.${OB_VERSION_MINOR}.${OB_VERSION_PATCH}")
    set(OB_VERSION_RC "${OB_VERSION_MAJOR},${OB_VERSION_MINOR},${OB_VERSION_PATCH},${OB_VERSION_TWEAK}")
    math(EXPR OB_VERSION_CODE "${OB_VERSION_MAJOR} * 10000 + ${OB_VERSION_MINOR} * 100 + ${OB_VERSION_PATCH}")
    if(OB_VERSION_CODE GREATER 0)
        set(OB_VERSION_BUNDLE "${OB_VERSION_CODE}")
    endif()
endif()

set(OB_LINK_OBJECTS
    $<TARGET_OBJECTS:openblood_platform>
    $<TARGET_OBJECTS:openblood_port_engine>
    $<TARGET_OBJECTS:openblood_game>
    ${OB_SCRIPT_OBJECTS})
if(ANDROID)
    add_library(openbloodmoney SHARED EXCLUDE_FROM_ALL ${OB_LINK_OBJECTS})
    # Keep the port's strong overrides in this library and avoid interposing on SDL.
    target_link_options(openbloodmoney PRIVATE -Wl,-Bsymbolic)
elseif(EMSCRIPTEN)
    add_executable(openbloodmoney EXCLUDE_FROM_ALL ${OB_LINK_OBJECTS})
    set_target_properties(openbloodmoney PROPERTIES SUFFIX ".html")
    set(OB_WEB_SHELL "${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html")
    set(OB_WEB_LIBRARY "${CMAKE_CURRENT_SOURCE_DIR}/web/library.js")
    find_library(OB_DAWN_LIBRARY obm_dawn REQUIRED)
    target_link_libraries(openbloodmoney PRIVATE "${OB_DAWN_LIBRARY}")
    target_link_options(openbloodmoney PRIVATE
        -sJSPI=1
        -sALLOW_MEMORY_GROWTH=1
        -sINITIAL_MEMORY=268435456
        -sMAXIMUM_MEMORY=4294967296
        -sSTACK_SIZE=8388608
        -sFORCE_FILESYSTEM=1
        -sEXIT_RUNTIME=0
        -sENVIRONMENT=web
        -sEXPORTED_RUNTIME_METHODS=FS,callMain
        -lidbfs.js
        -Wl,--wrap=SDL_IOFromFile
        "--js-library=${OB_WEB_LIBRARY}"
        "--shell-file=${OB_WEB_SHELL}"
        "--preload-file=${CMAKE_CURRENT_SOURCE_DIR}/builtin_mods@/builtin_mods"
        "--preload-file=${CMAKE_CURRENT_SOURCE_DIR}/bundled_mods@/bundled_mods")
    set_property(TARGET openbloodmoney APPEND PROPERTY LINK_DEPENDS "${OB_WEB_SHELL}" "${OB_WEB_LIBRARY}")
elseif(IOS)
    add_executable(openbloodmoney MACOSX_BUNDLE EXCLUDE_FROM_ALL ${OB_LINK_OBJECTS})
    set_target_properties(openbloodmoney PROPERTIES
        OUTPUT_NAME OpenBloodMoney
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/mobile/Info.plist"
        MACOSX_BUNDLE_GUI_IDENTIFIER org.openbloodmoney.openbloodmoney
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${OB_VERSION_SHORT}"
        MACOSX_BUNDLE_BUNDLE_VERSION "${OB_VERSION_BUNDLE}")
    add_custom_command(TARGET openbloodmoney POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/builtin_mods" "$<TARGET_BUNDLE_DIR:openbloodmoney>/builtin_mods"
        COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/bundled_mods" "$<TARGET_BUNDLE_DIR:openbloodmoney>/bundled_mods"
        VERBATIM)
else()
    add_executable(openbloodmoney EXCLUDE_FROM_ALL ${OB_LINK_OBJECTS})
endif()
target_link_libraries(openbloodmoney PRIVATE ${OB_SDL_TARGET} openblood_imgui openblood_lua openblood_astcenc openblood_minizip ZLIB::ZLIB m ${OB_FFMPEG_LIBRARIES})
if(IOS)
    target_link_libraries(openbloodmoney PRIVATE "-framework UniformTypeIdentifiers")
    target_link_options(openbloodmoney PRIVATE -Wl,-no_adhoc_codesign)
endif()
if(WIN32)
    # A GUI program, so a desktop launch opens no terminal; --console attaches
    # one (engine/debug/_sdl/logcapturesdl.cpp) and redirected output still works.
    # zig cc ignores -mwindows (WIN32_EXECUTABLE), so the linker is told directly.
    target_link_options(openbloodmoney PRIVATE -Wl,--subsystem,windows)
    enable_language(RC)
    configure_file(launcher/icons/OpenBloodMoney.rc.in OpenBloodMoney.rc @ONLY)
    set_source_files_properties("${CMAKE_CURRENT_BINARY_DIR}/OpenBloodMoney.rc" PROPERTIES
        OBJECT_DEPENDS "${OB_ICON_DIR}/OpenBloodMoney.ico")
    target_sources(openbloodmoney PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/OpenBloodMoney.rc")
    target_link_libraries(openbloodmoney PRIVATE ws2_32 dbghelp)
endif()
if(APPLE AND NOT IOS)
    target_link_options(openbloodmoney PRIVATE "-Wl,-unexported_symbols_list,${CMAKE_CURRENT_SOURCE_DIR}/openbloodmoney.exp")
    set_property(TARGET openbloodmoney APPEND PROPERTY LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/openbloodmoney.exp")
elseif(UNIX AND NOT APPLE AND NOT EMSCRIPTEN)
    target_link_options(openbloodmoney PRIVATE "-Wl,--version-script=${CMAKE_CURRENT_SOURCE_DIR}/openbloodmoney.map")
    set_property(TARGET openbloodmoney APPEND PROPERTY LINK_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/openbloodmoney.map")
endif()
