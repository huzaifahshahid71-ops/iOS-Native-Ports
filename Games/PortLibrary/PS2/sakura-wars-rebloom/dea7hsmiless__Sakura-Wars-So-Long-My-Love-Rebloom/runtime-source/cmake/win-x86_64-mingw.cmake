set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

get_filename_component(_REPO_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(_LLVM_MINGW_ROOT "${_REPO_ROOT}/third_party/llvm-mingw")

set(CMAKE_C_COMPILER "${_LLVM_MINGW_ROOT}/bin/x86_64-w64-mingw32-clang")
set(CMAKE_CXX_COMPILER "${_LLVM_MINGW_ROOT}/bin/x86_64-w64-mingw32-clang++")
set(CMAKE_RC_COMPILER "${_LLVM_MINGW_ROOT}/bin/x86_64-w64-mingw32-windres")

# Clear host environment flags (such as Conda's Linux ELF-only -Wl,-z,relro / -rpath-link)
set(ENV{CFLAGS} "")
set(ENV{CXXFLAGS} "")
set(ENV{CPPFLAGS} "")
set(ENV{LDFLAGS} "")
set(CMAKE_C_FLAGS_INIT "")
set(CMAKE_EXE_LINKER_FLAGS_INIT "")
set(CMAKE_SHARED_LINKER_FLAGS_INIT "")

# AVX2 is a build flag, not code: the vector-unit thread is about 5% cheaper with it, and the program
# then runs only on a processor that has AVX2. Almost every PC that can play these games has it, but
# an older one would stop at the first AVX2 instruction, so the flag is asked for by probing the
# compiler for the processor this build targets instead of being assumed.
#
#   PS2_AVX2=auto  (default) use it when the compiler's target has it
#   PS2_AVX2=0     leave it out, so the build runs on older processors too
#   PS2_AVX2=1     require it (the old behaviour)
#
# -ffp-contract=off always goes with the flags: without it the compiler may fuse a multiply and an
# add into one FMA, which rounds once instead of twice and changes the vector units' results.
if(NOT DEFINED PS2_AVX2)
    if(DEFINED ENV{PS2_AVX2})
        set(PS2_AVX2 "$ENV{PS2_AVX2}")
    else()
        set(PS2_AVX2 "auto")
    endif()
endif()
set(PS2_AVX2 "${PS2_AVX2}" CACHE STRING "AVX2: auto (when the target has it), 0 (off), 1 (on)")

set(_ps2_avx2_flags "-ffp-contract=off")
if(PS2_AVX2 STREQUAL "1")
    set(_ps2_avx2_flags "-mavx2 -ffp-contract=off")
    message(STATUS "AVX2: on (PS2_AVX2=1): -mavx2 -ffp-contract=off")
elseif(PS2_AVX2 STREQUAL "0")
    message(STATUS "AVX2: off (PS2_AVX2=0): runs on processors without it")
else()
    # Ask the compiler which macros its target has. -march=native is not used: the program must run
    # on other PCs, so only the AVX2 flag is taken, never the whole native feature set.
    include(CheckCXXSourceCompiles)
    set(CMAKE_REQUIRED_QUIET TRUE)
    check_cxx_source_compiles("
#if !defined(__AVX2__)
#error no avx2
#endif
int main() { return 0; }
" PS2_HAVE_AVX2)
    unset(CMAKE_REQUIRED_QUIET)
    if(PS2_HAVE_AVX2)
        set(_ps2_avx2_flags "-mavx2 -ffp-contract=off")
        message(STATUS "AVX2: on (the compiler's target has it): -mavx2 -ffp-contract=off; PS2_AVX2=0 leaves it out")
    else()
        message(STATUS "AVX2: off (the compiler's target has none)")
    endif()
endif()
set(CMAKE_CXX_FLAGS_INIT "${_ps2_avx2_flags}")
set(CMAKE_MODULE_LINKER_FLAGS_INIT "")

set(PS2_WGPU_DIR "${_REPO_ROOT}/third_party/wgpu-native-win" CACHE PATH "wgpu-native Windows release folder" FORCE)

set(CMAKE_FIND_ROOT_PATH
    "${_LLVM_MINGW_ROOT}/x86_64-w64-mingw32"
    "${_REPO_ROOT}/third_party/sdl2"
    "${_REPO_ROOT}/third_party/wgpu-native-win"
)
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

# The single-file pack has no DLL next to it: SDL2 and winpthread are linked in (see PS2_WIN_STATIC in CMakeLists.txt)
set(PS2_WIN_STATIC ON CACHE BOOL "Link ps2run.exe fully static" FORCE)
