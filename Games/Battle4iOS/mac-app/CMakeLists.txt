# Windowed macOS build of the translated game. stage.py copies this file and main.cpp into the
# staging directory, next to the manifest and generated code, and that directory is the source tree.

cmake_minimum_required(VERSION 3.25)
project(bf4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(rexglue 0.13.1 REQUIRED CONFIG)
rexglue_project(bf4 OUTPUT_DIR generated/default)
# Mid-function hooks called by the BF.Main module's generated code.
target_sources(bf4_BF_Main PRIVATE src/main_hooks.cpp)

add_executable(bf4 src/main.cpp)
rexglue_setup_target(bf4)
