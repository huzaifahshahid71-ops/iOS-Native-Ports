# cmake -DFROM=<mod folder> -DTO=<package folder> -DZIP=<zip> -DLIB=<library> -DPLATFORM=<lib/ name>
#   -P package_mod.cmake
# (PaperCutMod.cmake's <target>_package): the mod as players get it. Everything
# in the mod's folder but its source and build (CMakeLists.txt, src/, build*/,
# the build scripts, dotfiles), the library in lib/<platform>/, then a zip of
# that with mod.json at its top.
foreach(_v FROM TO ZIP LIB PLATFORM)
    if(NOT DEFINED ${_v})
        message(FATAL_ERROR "package_mod.cmake: -D${_v}= missing")
    endif()
endforeach()

file(REMOVE_RECURSE ${TO})
file(MAKE_DIRECTORY ${TO}/lib/${PLATFORM})
file(GLOB _entries RELATIVE ${FROM} ${FROM}/*)
foreach(_e ${_entries})
    if(_e MATCHES "^(CMakeLists\\.txt|src|lib|build.*|out|package|.*\\.zip|\\..*|CMakeUserPresets\\.json)$")
        continue()
    endif()
    file(COPY ${FROM}/${_e} DESTINATION ${TO})
endforeach()
# a library already in the mod's lib/ for other platforms (built elsewhere) comes along
if(IS_DIRECTORY ${FROM}/lib)
    file(COPY ${FROM}/lib DESTINATION ${TO})
endif()
file(COPY ${LIB} DESTINATION ${TO}/lib/${PLATFORM})

file(GLOB_RECURSE _files RELATIVE ${TO} ${TO}/*)
list(SORT _files)
file(REMOVE ${ZIP})
execute_process(COMMAND ${CMAKE_COMMAND} -E tar cf ${ZIP} --format=zip -- ${_files}
    WORKING_DIRECTORY ${TO} RESULT_VARIABLE _r)
if(NOT _r EQUAL 0)
    message(FATAL_ERROR "package_mod.cmake: the zip failed (${_r})")
endif()
message(STATUS "Packaged ${ZIP}")
