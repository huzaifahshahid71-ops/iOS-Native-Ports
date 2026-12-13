# Windowed macOS build of the translated game. stage.py copies this file and main.cpp into the
# staging directory, next to the manifest and generated code, and that directory is the source tree.

cmake_minimum_required(VERSION 3.25)
project(bf3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(rexglue 0.13.1 REQUIRED CONFIG)
rexglue_project(bf3 OUTPUT_DIR generated/default)
# Hooks called by (and replacing functions in) the splash and main modules' generated code.
target_sources(bf3_bf_splash PRIVATE src/splash_fixes.cpp)
target_sources(bf3_bf_main PRIVATE src/main_fixes.cpp)
target_include_directories(bf3_bf_splash PRIVATE src)
target_include_directories(bf3_bf_main PRIVATE src)
add_executable(bf3 src/main.cpp src/input_script.cpp)
rexglue_setup_target(bf3)
# input_script.cpp drives a virtual SDL gamepad; SDL3 comes with the SDK.
target_link_libraries(bf3 PRIVATE "${rexglue_DIR}/../../libSDL3.dylib")
