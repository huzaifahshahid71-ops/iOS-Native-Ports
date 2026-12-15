# Building a Paper Cut native mod with the stable API (docs/MOD_SDK.md).
#
#   include(<sdk>/cmake/PaperCutMod.cmake)
#   papercut_add_mod(my_mod SOURCES src/main.c [MOD_DIR <folder with mod.json>])
#
# makes the library <build>/mods/my_mod.<dll|so|dylib> and a target,
# my_mod_package (and mod_package, every mod's), that puts the mod together
# for players:
# <build>/package/my_mod/ (mod.json, the library in lib/<platform>/, and
# icon.png, options or anything else beside mod.json that the mod ships) and
# <build>/my_mod.zip, ready for Paper Cut's mods folder or the Mods tab.
#
# The mod links against nothing of the game's: everything goes through the
# tables papercut_mod_api.h describes, so one library runs on the JP, US and
# EU games and on later Paper Cut releases.
include_guard(GLOBAL)

set(PAPERCUT_SDK_DIR ${CMAKE_CURRENT_LIST_DIR}/.. CACHE INTERNAL "The Paper Cut mod SDK")

# The folder name Paper Cut looks for in a mod's lib/ (port/mods/mods.cpp, libraryOf).
function(papercut_mod_platform out)
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(arm64|ARM64|aarch64|AARCH64)$" OR CMAKE_OSX_ARCHITECTURES STREQUAL "arm64"
       OR CMAKE_GENERATOR_PLATFORM STREQUAL "ARM64" OR ANDROID_ABI STREQUAL "arm64-v8a")
        set(_arch arm64)
    else()
        set(_arch x64)
    endif()
    if(ANDROID)
        set(_p android-${_arch})
    elseif(CMAKE_SYSTEM_NAME STREQUAL "iOS")
        set(_p ios) # (iOS doesn't load code at run time: docs/MOD_SDK.md, "Phones")
    elseif(APPLE)
        set(_p macos)
    elseif(WIN32)
        set(_p windows-${_arch})
    else()
        set(_p linux-${_arch})
    endif()
    set(${out} ${_p} PARENT_SCOPE)
endfunction()

function(papercut_add_mod target)
    cmake_parse_arguments(PCM "" "MOD_DIR;OUTPUT_DIR" "SOURCES" ${ARGN})
    if(NOT PCM_SOURCES)
        message(FATAL_ERROR "papercut_add_mod(${target}): no SOURCES")
    endif()
    if(NOT PCM_MOD_DIR)
        set(PCM_MOD_DIR ${CMAKE_CURRENT_SOURCE_DIR})
    endif()
    if(NOT PCM_OUTPUT_DIR)
        set(PCM_OUTPUT_DIR ${CMAKE_BINARY_DIR}/mods)
    endif()
    if(NOT EXISTS ${PCM_MOD_DIR}/mod.json)
        message(FATAL_ERROR "papercut_add_mod(${target}): no mod.json in ${PCM_MOD_DIR}")
    endif()
    add_library(${target} MODULE ${PCM_SOURCES})
    target_include_directories(${target} PRIVATE ${PAPERCUT_SDK_DIR}/include)
    # only the entry point is exported (PCMOD_EXPORT); no "lib" prefix
    set_target_properties(${target} PROPERTIES PREFIX "" C_VISIBILITY_PRESET hidden CXX_VISIBILITY_PRESET hidden
        LIBRARY_OUTPUT_DIRECTORY ${PCM_OUTPUT_DIR} RUNTIME_OUTPUT_DIRECTORY ${PCM_OUTPUT_DIR})
    foreach(_cfg Debug Release RelWithDebInfo MinSizeRel)
        string(TOUPPER ${_cfg} _CFG)
        set_target_properties(${target} PROPERTIES LIBRARY_OUTPUT_DIRECTORY_${_CFG} ${PCM_OUTPUT_DIR}
            RUNTIME_OUTPUT_DIRECTORY_${_CFG} ${PCM_OUTPUT_DIR})
    endforeach()
    if(MSVC)
        # the C runtime inside the library: a player needs no runtime installed
        set_property(TARGET ${target} PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    endif()
    if(APPLE AND NOT CMAKE_SYSTEM_NAME STREQUAL "iOS" AND NOT CMAKE_OSX_ARCHITECTURES
       AND NOT TARGET ttyd)
        # one library for Apple silicon and Intel Macs (a mod's own build; inside Paper Cut's, its
        # release joins the two architectures' builds itself: tools/port/release.py)
        set_target_properties(${target} PROPERTIES OSX_ARCHITECTURES "arm64;x86_64")
    endif()

    # the package: <build>/package/<folder>/ and <build>/<folder>.zip
    papercut_mod_platform(_platform)
    set(_folder ${target})
    set(_pkg ${CMAKE_BINARY_DIR}/package/${_folder})
    set(_zip ${CMAKE_BINARY_DIR}/${_folder}.zip)
    add_custom_target(${target}_package
        COMMAND ${CMAKE_COMMAND} -DFROM=${PCM_MOD_DIR} -DTO=${_pkg} -DZIP=${_zip} -DLIB=$<TARGET_FILE:${target}>
            -DPLATFORM=${_platform} -P ${PAPERCUT_SDK_DIR}/cmake/package_mod.cmake
        DEPENDS ${target}
        VERBATIM)
    # mod_package: every mod of this build packaged (the SDK's build scripts build it)
    if(NOT TARGET mod_package)
        add_custom_target(mod_package)
    endif()
    add_dependencies(mod_package ${target}_package)
endfunction()
