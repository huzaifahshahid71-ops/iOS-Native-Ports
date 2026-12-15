# A test mod built with the game (CMakeLists.txt's code mods): see src/main.c.
include(${CMAKE_SOURCE_DIR}/tools/mod_sdk/cmake/PaperCutMod.cmake)
papercut_add_mod(api-future SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/main.c)
