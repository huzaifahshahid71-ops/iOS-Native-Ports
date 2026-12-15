# The example native mod, built with the game (CMakeLists.txt's code mods)
# through the mod SDK's papercut_add_mod: <build>/mods/hello-native.<ext>.
# A mod of your own starts from the SDK's template instead (docs/MOD_SDK.md).
include(${CMAKE_SOURCE_DIR}/tools/mod_sdk/cmake/PaperCutMod.cmake)
papercut_add_mod(hello-native SOURCES ${CMAKE_CURRENT_LIST_DIR}/src/hello.c MOD_DIR ${CMAKE_CURRENT_LIST_DIR})
