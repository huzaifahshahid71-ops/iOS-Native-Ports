# Name:        zig_aarch64.cmake
# Description: CMake's toolchain for Anbernic's H700 handhelds' stock firmware (aarch64 Linux, glibc 2.35):
#              Zig's C compiler, which builds for any glibc with nothing else installed
# Version:     0.1.0
# Created:     10-12-2026
# Modified:    10-12-2026
# Author:      Sebastian Toyos
#
# Usage: cmake -S . -B build/anbernic -G Ninja -DCMAKE_TOOLCHAIN_FILE=ports/anbernic/zig_aarch64.cmake
#        -DSSRIDERS_ANBERNIC=ON [-DZIG=path/to/zig]
# Zig (ziglang.org) is found as ZIG, on the PATH or unpacked in build/downloads/zig. CMake runs one program for
# each tool, so the toolchain writes small scripts that run Zig's cc, c++, ar and ranlib for the target. As
# tmnt-port's

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR aarch64)
set(SSRIDERS_ZIG_TARGET aarch64-linux-gnu.2.35)    # the stock firmware's Ubuntu 22.04: glibc 2.35

if(NOT ZIG)
	if(CMAKE_HOST_WIN32)
		file(GLOB SSRIDERS_ZIG_UNPACKED ${CMAKE_CURRENT_LIST_DIR}/../../build/downloads/zig/*/zig.exe)
	else()
		file(GLOB SSRIDERS_ZIG_UNPACKED ${CMAKE_CURRENT_LIST_DIR}/../../build/downloads/zig/*/zig)
	endif()
	if(SSRIDERS_ZIG_UNPACKED)
		list(GET SSRIDERS_ZIG_UNPACKED 0 ZIG)
	else()
		find_program(ZIG zig REQUIRED)
	endif()
endif()
set(ZIG ${ZIG} CACHE FILEPATH "Zig, the compiler for the handheld")

set(SSRIDERS_ZIG_TOOLS ${CMAKE_BINARY_DIR}/zig_tools)
file(MAKE_DIRECTORY ${SSRIDERS_ZIG_TOOLS})
foreach(tool cc c++ ar ranlib)
	if(tool STREQUAL "cc" OR tool STREQUAL "c++")
		set(SSRIDERS_ZIG_ARGUMENTS "${tool} -target ${SSRIDERS_ZIG_TARGET}")
	else()
		set(SSRIDERS_ZIG_ARGUMENTS "${tool}")
	endif()
	if(CMAKE_HOST_WIN32)
		set(SSRIDERS_ZIG_SCRIPT ${SSRIDERS_ZIG_TOOLS}/zig-${tool}.cmd)
		file(WRITE ${SSRIDERS_ZIG_SCRIPT} "@\"${ZIG}\" ${SSRIDERS_ZIG_ARGUMENTS} %*\r\n")
	else()
		set(SSRIDERS_ZIG_SCRIPT ${SSRIDERS_ZIG_TOOLS}/zig-${tool})
		file(WRITE ${SSRIDERS_ZIG_SCRIPT} "#!/bin/sh\nexec \"${ZIG}\" ${SSRIDERS_ZIG_ARGUMENTS} \"$@\"\n")
		file(CHMOD ${SSRIDERS_ZIG_SCRIPT} PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE)
	endif()
endforeach()

set(SSRIDERS_ZIG_SUFFIX "")
if(CMAKE_HOST_WIN32)
	set(SSRIDERS_ZIG_SUFFIX ".cmd")
endif()
set(CMAKE_C_COMPILER ${SSRIDERS_ZIG_TOOLS}/zig-cc${SSRIDERS_ZIG_SUFFIX})
set(CMAKE_CXX_COMPILER ${SSRIDERS_ZIG_TOOLS}/zig-c++${SSRIDERS_ZIG_SUFFIX})
set(CMAKE_AR ${SSRIDERS_ZIG_TOOLS}/zig-ar${SSRIDERS_ZIG_SUFFIX} CACHE FILEPATH "" FORCE)
set(CMAKE_RANLIB ${SSRIDERS_ZIG_TOOLS}/zig-ranlib${SSRIDERS_ZIG_SUFFIX} CACHE FILEPATH "" FORCE)
