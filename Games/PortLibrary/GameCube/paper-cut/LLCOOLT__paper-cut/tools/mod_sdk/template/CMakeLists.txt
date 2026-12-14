# A Paper Cut native mod (docs/MOD_SDK.md). Build it with the SDK's build
# script (tools/mod_sdk/build.sh or build.ps1), or by hand:
#
#   cmake -S . -B build -DPAPERCUT_SDK=<the mod SDK folder>
#   cmake --build build --config Release --target my_mod_package
#
# which leaves build/my_mod.zip for the mods folder. Rename my_mod (here and
# the mod.json's id) to your mod's.
cmake_minimum_required(VERSION 3.20)
project(my_mod C)

# The SDK: beside this folder when the mod is the SDK's template, else say where.
set(PAPERCUT_SDK "${CMAKE_CURRENT_LIST_DIR}/.." CACHE PATH "The Paper Cut mod SDK (the folder with include/ and cmake/)")
if(DEFINED ENV{PAPERCUT_SDK} AND NOT EXISTS ${PAPERCUT_SDK}/cmake/PaperCutMod.cmake)
    set(PAPERCUT_SDK $ENV{PAPERCUT_SDK})
endif()
include(${PAPERCUT_SDK}/cmake/PaperCutMod.cmake)

papercut_add_mod(my_mod SOURCES src/main.c)
