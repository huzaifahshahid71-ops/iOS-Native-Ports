# Windowed macOS build of the translated game. stage.py copies this file and main.cpp into the
# staging directory, next to the manifest and generated code, and that directory is the source tree.

cmake_minimum_required(VERSION 3.25)
project(bfbc2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(rexglue 0.13.1 REQUIRED CONFIG)
rexglue_project(bfbc2 OUTPUT_DIR generated/default)
add_executable(bfbc2 src/main.cpp src/input_script.cpp)
rexglue_setup_target(bfbc2)
# input_script.cpp drives a virtual SDL gamepad; SDL3 comes with the SDK.
target_link_libraries(bfbc2 PRIVATE "${rexglue_DIR}/../../libSDL3.dylib")
# Hooks replacing functions in the splash and game modules' generated code (game-fixes/).
target_sources(bfbc2_splash PRIVATE src/splash_fixes.cpp)
target_sources(bfbc2_game PRIVATE src/game_fixes.cpp)
target_include_directories(bfbc2_splash PRIVATE src)
target_include_directories(bfbc2_game PRIVATE src)
