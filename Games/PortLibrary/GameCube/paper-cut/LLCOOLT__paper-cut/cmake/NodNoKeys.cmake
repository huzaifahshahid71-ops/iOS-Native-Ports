# nod without console keys (docs/RELEASING.md, "Nothing from the disc").
#
# nod, Aurora's disc reader, carries the Wii common keys (RETAIL_COMMON_KEYS and DEBUG_COMMON_KEYS in
# nod/src/disc/wii.rs) to decrypt Wii partitions. Paper Cut never ships, uses or asks for console keys, and the
# game is on a GameCube disc, which isn't encrypted. So the nod that a build takes is a copy of its own, in the
# build folder, never the download or Paper Cut's dependency cache it came from:
#
#  - built from source (Aurora's "vendor" provider: Android, iOS, the web): the copy's two key tables are zeroed
#    here, then port/patches/nod is applied to it, which makes opening an encrypted Wii partition stop with
#    "encrypted Wii discs aren't supported" (and a decrypted Wii image open without the title key);
#  - prebuilt (the "package" provider: Windows, macOS, Linux): the copy's libraries have the keys' bytes zeroed
#    where tools/port/check_no_keys.py finds them (by their SHA-256; the keys themselves are written nowhere).
#    Opening an encrypted Wii partition then fails in nod's own checks rather than with the message above.
#
# Each copy is made once, under a lock (two configures of one folder at once don't race), and made again only
# when what it's made from changes (its source, the patches, this file or the check): a stamp beside it says.
# tools/port/release.py checks every packaged file for the keys whatever the build did (check_no_keys.py).
#
# Script mode (making a patch for port/patches/nod): cmake -DNOD_ZERO_KEYS=<wii.rs> -P cmake/NodNoKeys.cmake

# _ttyd_nod_zero_keys(<wii.rs>): zero both key tables in place; stops if they aren't where they were
function(_ttyd_nod_zero_keys file)
    file(READ "${file}" _text)
    foreach(_table RETAIL_COMMON_KEYS DEBUG_COMMON_KEYS)
        string(FIND "${_text}" "static ${_table}: [KeyBytes; 3] = [" _at)
        if(_at EQUAL -1)
            message(FATAL_ERROR "nod: ${_table} is not where cmake/NodNoKeys.cmake expects it in ${file} "
                "(a new nod version: check its keys and update cmake/NodNoKeys.cmake and port/patches/nod)")
        endif()
        string(SUBSTRING "${_text}" 0 ${_at} _before)
        string(SUBSTRING "${_text}" ${_at} -1 _rest)
        string(FIND "${_rest}" "];" _end) # the table's own closing (each key's row ends "],")
        if(_end EQUAL -1)
            message(FATAL_ERROR "nod: no end to ${_table} in ${file}")
        endif()
        string(SUBSTRING "${_rest}" 0 ${_end} _table_text)
        string(SUBSTRING "${_rest}" ${_end} -1 _after)
        string(REGEX REPLACE "0x[0-9a-fA-F][0-9a-fA-F]" "0x00" _zeroed "${_table_text}")
        # three rows of sixteen, every one zero now
        string(REGEX MATCHALL "0x[0-9a-fA-F][0-9a-fA-F]" _bytes "${_zeroed}")
        list(LENGTH _bytes _count)
        string(REGEX MATCHALL "0x00" _zeros "${_zeroed}")
        list(LENGTH _zeros _zero_count)
        if(NOT _count EQUAL 48 OR NOT _zero_count EQUAL 48)
            message(FATAL_ERROR "nod: ${_table} in ${file} is not three 16-byte keys; update cmake/NodNoKeys.cmake")
        endif()
        set(_text "${_before}${_zeroed}${_after}")
    endforeach()
    file(WRITE "${file}" "${_text}")
endfunction()

if(CMAKE_SCRIPT_MODE_FILE)
    if(NOT NOD_ZERO_KEYS)
        message(FATAL_ERROR "usage: cmake -DNOD_ZERO_KEYS=<nod/src/disc/wii.rs> -P cmake/NodNoKeys.cmake")
    endif()
    _ttyd_nod_zero_keys("${NOD_ZERO_KEYS}")
    return()
endif()

include(FetchContent)
include(${CMAKE_SOURCE_DIR}/extern/aurora/cmake/AuroraDependencyVersions.cmake)
include(${CMAKE_SOURCE_DIR}/extern/aurora/cmake/AuroraTargetPlatform.cmake)

# Which nod Aurora will take: its own "auto" rule (extern/aurora/cmake/AuroraNodProvider.cmake), resolved here
set(_ttyd_nod_provider "${AURORA_NOD_PROVIDER}")
if(_ttyd_nod_provider STREQUAL "" OR _ttyd_nod_provider STREQUAL "auto")
    aurora_get_target_arch(_ttyd_nod_arch)
    if((CMAKE_SYSTEM_NAME STREQUAL "Windows" AND _ttyd_nod_arch STREQUAL "AMD64")
            OR (CMAKE_SYSTEM_NAME STREQUAL "Linux" AND _ttyd_nod_arch STREQUAL "x86_64")
            OR (CMAKE_SYSTEM_NAME STREQUAL "Darwin" AND _ttyd_nod_arch STREQUAL "arm64"))
        set(_ttyd_nod_provider package)
    else()
        find_package(nod QUIET CONFIG)
        if(nod_FOUND)
            set(_ttyd_nod_provider system)
        else()
            set(_ttyd_nod_provider vendor)
        endif()
    endif()
    # (what auto would pick, now explicit, so Aurora takes the one prepared here)
    set(AURORA_NOD_PROVIDER "${_ttyd_nod_provider}" CACHE STRING "" FORCE)
endif()

set(_ttyd_nod_root ${CMAKE_BINARY_DIR}/_deps/nod-nokeys)
file(MAKE_DIRECTORY ${_ttyd_nod_root})
file(GLOB _ttyd_nod_patches ${CMAKE_SOURCE_DIR}/port/patches/nod/*.patch)
list(SORT _ttyd_nod_patches)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${_ttyd_nod_patches}
    ${CMAKE_CURRENT_LIST_FILE} ${CMAKE_SOURCE_DIR}/tools/port/check_no_keys.py)

# _ttyd_nod_stamp(<out> <source dir>): what a copy is made from, as one text
function(_ttyd_nod_stamp out src)
    file(SHA256 ${CMAKE_CURRENT_FUNCTION_LIST_FILE} _h)
    set(_s "source ${src}\nmade-by ${_h}\n")
    file(SHA256 ${CMAKE_SOURCE_DIR}/tools/port/check_no_keys.py _h)
    string(APPEND _s "check ${_h}\n")
    foreach(_p ${_ttyd_nod_patches})
        get_filename_component(_n ${_p} NAME)
        file(SHA256 ${_p} _h)
        string(APPEND _s "patch ${_n} ${_h}\n")
    endforeach()
    set(${out} "${_s}" PARENT_SCOPE)
endfunction()

# _ttyd_nod_copy(<out dir> <source dir> <kind>): the keyless copy of <source dir> at <out dir>, made if its stamp
# differs. kind: source (zero the tables, apply the patches) or package (zero the keys in the libraries).
function(_ttyd_nod_copy dst src kind)
    _ttyd_nod_stamp(_want "${src}")
    file(LOCK ${dst}.lock GUARD FUNCTION TIMEOUT 900 RESULT_VARIABLE _lock)
    if(NOT _lock EQUAL 0)
        message(FATAL_ERROR "nod: could not lock ${dst}.lock: ${_lock}")
    endif()
    if(EXISTS ${dst}/.ttyd-nokeys-stamp)
        file(READ ${dst}/.ttyd-nokeys-stamp _have)
        if(_have STREQUAL _want)
            return()
        endif()
    endif()
    message(STATUS "nod: making a copy without console keys (${kind}) in ${dst}")
    # made beside, then moved into place: an interrupted configure leaves no half-made copy with a stamp
    file(REMOVE_RECURSE ${dst} ${dst}.new)
    file(COPY ${src}/ DESTINATION ${dst}.new PATTERN .git EXCLUDE)
    if(kind STREQUAL "source")
        # LF line endings, as the patches have them (a copy checked out on Windows may have CRLF)
        file(GLOB_RECURSE _rs ${dst}.new/nod/src/*.rs)
        foreach(_f ${_rs})
            file(READ ${_f} _t)
            string(FIND "${_t}" "\r\n" _crlf)
            if(NOT _crlf EQUAL -1)
                string(REPLACE "\r\n" "\n" _t "${_t}")
                file(WRITE ${_f} "${_t}")
            endif()
        endforeach()
        _ttyd_nod_zero_keys(${dst}.new/nod/src/disc/wii.rs)
        find_package(Git REQUIRED)
        foreach(_p ${_ttyd_nod_patches})
            get_filename_component(_n ${_p} NAME)
            # as plain files: git stops looking for a repository at the copy's folder (the build folder is
            # often inside this checkout, whose git would take the patch's paths as its own and patch nothing)
            get_filename_component(_ceiling ${dst} DIRECTORY)
            execute_process(COMMAND ${CMAKE_COMMAND} -E env GIT_CEILING_DIRECTORIES=${_ceiling}
                    ${GIT_EXECUTABLE} apply --whitespace=nowarn ${_p}
                WORKING_DIRECTORY ${dst}.new RESULT_VARIABLE _r ERROR_VARIABLE _e)
            if(NOT _r EQUAL 0)
                message(FATAL_ERROR "port/patches/nod/${_n} does not apply to nod (${src}):\n${_e}")
            endif()
        endforeach()
        file(READ ${dst}.new/nod/src/disc/wii.rs _t)
        string(FIND "${_t}" "encrypted Wii discs aren't supported" _at)
        if(_at EQUAL -1)
            message(FATAL_ERROR "nod: port/patches/nod did not reach ${dst}.new")
        endif()
    else()
        find_package(Python3 REQUIRED COMPONENTS Interpreter)
        file(GLOB_RECURSE _libs LIST_DIRECTORIES false ${dst}.new/*)
        execute_process(COMMAND ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/port/check_no_keys.py --zero ${_libs}
            RESULT_VARIABLE _r OUTPUT_VARIABLE _o ERROR_VARIABLE _e)
        if(NOT _r EQUAL 0)
            message(FATAL_ERROR "nod: zeroing the keys in the prebuilt package failed:\n${_o}${_e}")
        endif()
        string(STRIP "${_o}" _o)
        message(STATUS "nod: ${_o}")
        if(CMAKE_HOST_APPLE)
            # a changed Mach-O library's signature no longer matches it: signed again (ad hoc) to load
            file(GLOB_RECURSE _dylibs ${dst}.new/*.dylib)
            foreach(_d ${_dylibs})
                execute_process(COMMAND codesign --force --sign - ${_d} RESULT_VARIABLE _r)
                if(NOT _r EQUAL 0)
                    message(FATAL_ERROR "nod: codesign ${_d} failed")
                endif()
            endforeach()
        endif()
    endif()
    file(RENAME ${dst}.new ${dst})
    file(WRITE ${dst}/.ttyd-nokeys-stamp "${_want}")
endfunction()

if(_ttyd_nod_provider STREQUAL "vendor")
    # the source: Paper Cut's dependency cache or an earlier download (FETCHCONTENT_SOURCE_DIR_AURORA_NOD), else
    # fetched as Aurora would, under a name of its own
    set(_src "${FETCHCONTENT_SOURCE_DIR_AURORA_NOD}")
    if(_src STREQUAL "" OR _src MATCHES "/_deps/nod-nokeys/")
        set(_src ${_ttyd_nod_root}/upstream-src-${AURORA_NOD_VERSION})
        if(NOT EXISTS ${_src}/nod/src/disc/wii.rs)
            FetchContent_Populate(ttyd_nod_upstream QUIET
                GIT_REPOSITORY "https://github.com/encounter/nod.git"
                GIT_TAG "${AURORA_NOD_VERSION}"
                GIT_SHALLOW TRUE
                SOURCE_DIR ${_src}
                SUBBUILD_DIR ${_ttyd_nod_root}/upstream-subbuild
                BINARY_DIR ${_ttyd_nod_root}/upstream-build)
        endif()
    endif()
    _ttyd_nod_copy(${_ttyd_nod_root}/src-${AURORA_NOD_VERSION} "${_src}" source)
    # a normal variable over the cache's: Aurora's FetchContent takes the copy
    set(FETCHCONTENT_SOURCE_DIR_AURORA_NOD ${_ttyd_nod_root}/src-${AURORA_NOD_VERSION})
elseif(_ttyd_nod_provider STREQUAL "package")
    set(_src "${FETCHCONTENT_SOURCE_DIR_NOD_PREBUILT}")
    if(_src STREQUAL "" OR _src MATCHES "/_deps/nod-nokeys/")
        set(_url "${AURORA_NOD_PACKAGE_URL}")
        if(NOT _url)
            # Aurora's own choice of package (AuroraNodProvider.cmake)
            aurora_get_target_arch(_arch)
            set(_plat "")
            if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
                if(_arch STREQUAL "AMD64")
                    set(_plat windows-x86_64)
                elseif(_arch STREQUAL "ARM64")
                    set(_plat windows-arm64)
                endif()
            elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND _arch MATCHES "^(x86_64|aarch64)$")
                set(_plat linux-${_arch})
            elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
                if(_arch STREQUAL "arm64")
                    set(_plat macos-arm64)
                elseif(_arch STREQUAL "x86_64")
                    set(_plat macos-x86_64)
                endif()
            endif()
            if(NOT _plat)
                message(FATAL_ERROR "nod: no prebuilt package for this platform (AURORA_NOD_PACKAGE_URL)")
            endif()
            set(_url "https://github.com/encounter/nod/releases/download/${AURORA_NOD_VERSION}/libnod-${_plat}.tar.gz")
        endif()
        string(SHA256 _which "${_url}")
        string(SUBSTRING "${_which}" 0 12 _which)
        set(_src ${_ttyd_nod_root}/upstream-pkg-${_which})
        if(NOT EXISTS ${_src}/include/nod.h)
            FetchContent_Populate(ttyd_nod_package_upstream QUIET
                URL "${_url}"
                DOWNLOAD_EXTRACT_TIMESTAMP FALSE
                SOURCE_DIR ${_src}
                SUBBUILD_DIR ${_ttyd_nod_root}/upstream-pkg-subbuild
                BINARY_DIR ${_ttyd_nod_root}/upstream-pkg-build)
        endif()
    endif()
    string(SHA256 _which "${_src}")
    string(SUBSTRING "${_which}" 0 12 _which)
    _ttyd_nod_copy(${_ttyd_nod_root}/pkg-${_which} "${_src}" package)
    set(FETCHCONTENT_SOURCE_DIR_NOD_PREBUILT ${_ttyd_nod_root}/pkg-${_which})
else()
    message(WARNING "nod: AURORA_NOD_PROVIDER=${_ttyd_nod_provider}: the system's nod is used as it is, console keys "
        "and all; tools/port/release.py refuses to package it (tools/port/check_no_keys.py)")
endif()
