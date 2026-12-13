# Windowed macOS build of the translated game. stage.py copies this file and main.cpp into the
# staging directory, next to the manifest and generated code, and that directory is the source tree.

cmake_minimum_required(VERSION 3.25)
project(bfh LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(rexglue 0.13.1 REQUIRED CONFIG)
rexglue_project(bfh OUTPUT_DIR generated/default)
add_executable(bfh src/main.cpp src/input_script.cpp)
rexglue_setup_target(bfh)
# input_script.cpp drives a virtual SDL gamepad; SDL3 comes with the SDK.
target_link_libraries(bfh PRIVATE "${rexglue_DIR}/../../libSDL3.dylib")
# Hooks replacing functions in the splash and main modules' generated code (game-fixes/).
target_sources(bfh_BF_Splash PRIVATE src/splash_fixes.cpp)
target_sources(bfh_BF_Main PRIVATE src/main_fixes.cpp)
target_include_directories(bfh_BF_Splash PRIVATE src)
target_include_directories(bfh_BF_Main PRIVATE src)
