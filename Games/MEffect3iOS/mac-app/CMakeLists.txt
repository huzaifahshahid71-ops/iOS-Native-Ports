# Windowed macOS build of the translated game. stage.py copies this file and main.cpp into the
# staging directory, next to the manifest and generated code, and that directory is the source tree.

cmake_minimum_required(VERSION 3.25)
project(masseffect3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(rexglue 0.13.1 REQUIRED CONFIG)
rexglue_project(masseffect3 OUTPUT_DIR generated/default)

add_executable(masseffect3 src/main.cpp src/game_fixes.cpp src/input_script.cpp)
rexglue_setup_target(masseffect3)
# input_script.cpp drives a virtual SDL gamepad; SDL3 comes with the SDK.
target_link_libraries(masseffect3 PRIVATE "${rexglue_DIR}/../../libSDL3.dylib")
