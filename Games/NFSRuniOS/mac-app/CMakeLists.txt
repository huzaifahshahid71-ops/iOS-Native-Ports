# Windowed macOS build of the translated game. stage.py copies this file and main.cpp into the
# staging directory, next to the manifest and generated code, and that directory is the source tree.

cmake_minimum_required(VERSION 3.25)
project(nfsrun LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(rexglue 0.13.1 REQUIRED CONFIG)
rexglue_project(nfsrun OUTPUT_DIR generated/default)
add_executable(nfsrun src/main.cpp src/input_script.cpp)
rexglue_setup_target(nfsrun)
# input_script.cpp drives a virtual SDL gamepad; SDL3 comes with the SDK.
target_link_libraries(nfsrun PRIVATE "${rexglue_DIR}/../../libSDL3.dylib")
# Hooks replacing functions in the splash and main modules' generated code (game-fixes/).
target_sources(nfsrun_nfs_splash PRIVATE src/splash_fixes.cpp)
target_sources(nfsrun_nfs_main PRIVATE src/main_fixes.cpp)
target_include_directories(nfsrun_nfs_splash PRIVATE src)
target_include_directories(nfsrun_nfs_main PRIVATE src)
