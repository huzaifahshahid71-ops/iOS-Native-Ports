# Paper Cut's shared dependency cache: the FetchContent sources and prebuilt packages every
# build folder would otherwise download (and extract) on its first configure.
#
# Kept in the repository as tools/port/deps_cache/papercut-deps.cmake; populate.py --install puts this
# copy (and itself) in the cache folder (~/.papercut-deps, or $PAPERCUT_DEPS).
#
# Loaded as -DCMAKE_PROJECT_TOP_LEVEL_INCLUDES=<this file> (ab.sh, wave_build.sh, tools/port/release.py,
# port/android/app/build.gradle), so it runs inside the first project(), after the toolchain file:
# the target system is known. For every dependency whose cached copy matches the pin in the
# checkout being configured, it sets FETCHCONTENT_SOURCE_DIR_<NAME> to the cached folder; FetchContent
# then neither downloads nor extracts, and builds the dependency in the build folder's own
# _deps/<name>-build as before. A pin the cache doesn't hold (Aurora bumped a version) falls back
# to the normal download for that dependency only.
#
# Nothing writes into the cache during configure or build. Refill: populate.py next to this file, which
# tools/port/release.py runs after each of its configures, so whatever a first release run had to download
# (a target the cache didn't hold yet) is served from here on the next. PAPERCUT_NODEPCACHE=1 in the environment (at configure time) turns it off, also for a build folder
# configured with it before.
include_guard(GLOBAL)

set(_pcd_root "${CMAKE_CURRENT_LIST_DIR}")
set(_pcd_aurora "${CMAKE_SOURCE_DIR}/extern/aurora")

# Target, for the prebuilt packages (sources are the same for every target). Every one release.py builds
# has a name, so each of its builds is served from here once a first run has filled the cache
# (release.py runs populate.py after each configure). On the Mac CMAKE_OSX_ARCHITECTURES decides: the
# universal app's Intel half is configured on an ARM64 host (CMAKE_SYSTEM_PROCESSOR arm64) and took the
# ARM64 packages' name before.
set(_pcd_target "")
set(_pcd_arch "${CMAKE_SYSTEM_PROCESSOR}")
if (APPLE AND NOT "${CMAKE_OSX_ARCHITECTURES}" STREQUAL "")
  list(LENGTH CMAKE_OSX_ARCHITECTURES _pcd_narch)
  if (_pcd_narch EQUAL 1)
    set(_pcd_arch "${CMAKE_OSX_ARCHITECTURES}")
  else ()
    set(_pcd_arch "") # a universal configure: no one package fits
  endif ()
endif ()
if (_pcd_arch MATCHES "^(AMD64|amd64|x86_64|X86_64|x64)$")
  set(_pcd_arch "x86_64")
elseif (_pcd_arch MATCHES "^(aarch64|arm64|ARM64)$")
  set(_pcd_arch "arm64")
else ()
  set(_pcd_arch "")
endif ()
if (CMAKE_SYSTEM_NAME STREQUAL "Android")
  if ("${CMAKE_ANDROID_ARCH_ABI}${ANDROID_ABI}" MATCHES "arm64-v8a")
    set(_pcd_target "android-aarch64")
  endif ()
elseif (_pcd_arch STREQUAL "")
elseif (CMAKE_SYSTEM_NAME STREQUAL "Windows")
  # (windows-amd64: the name the cache has always used for x86-64 Windows)
  if (_pcd_arch STREQUAL "x86_64")
    set(_pcd_target "windows-amd64")
  else ()
    set(_pcd_target "windows-arm64") # release.py's Windows on ARM cross build
  endif ()
elseif (CMAKE_SYSTEM_NAME STREQUAL "Linux")
  # linux-aarch64: PortMaster's cross build and the ARM64 container; linux-x86_64: the x86-64 container
  if (_pcd_arch STREQUAL "x86_64")
    set(_pcd_target "linux-x86_64")
  else ()
    set(_pcd_target "linux-aarch64")
  endif ()
elseif (CMAKE_SYSTEM_NAME STREQUAL "Darwin")
  set(_pcd_target "macos-${_pcd_arch}")
elseif (CMAKE_SYSTEM_NAME STREQUAL "iOS" AND _pcd_arch STREQUAL "arm64")
  set(_pcd_target "ios-arm64")
endif ()

set(_pcd_used "")
set(_pcd_missed "")

# _pcd(<NAME> <cache folder> <file in the checkout> <text the file must contain>)
function(_pcd name dir file needle)
  set(_var "FETCHCONTENT_SOURCE_DIR_${name}")
  set(_val "${${_var}}")
  string(FIND "${_val}" "${_pcd_root}/" _ours)
  if (NOT _val STREQUAL "" AND NOT _ours EQUAL 0)
    return() # set by someone else (gradle's SDL, a -D): left alone
  endif ()
  set(_use FALSE)
  if (NOT "$ENV{PAPERCUT_NODEPCACHE}" STREQUAL "" AND NOT "$ENV{PAPERCUT_NODEPCACHE}" STREQUAL "0")
  elseif (EXISTS "${_pcd_root}/${dir}/.papercut-ok" AND EXISTS "${file}")
    file(READ "${file}" _text)
    string(FIND "${_text}" "${needle}" _at)
    if (NOT _at EQUAL -1)
      set(_use TRUE)
    endif ()
  endif ()
  if (_use)
    set(${_var} "${_pcd_root}/${dir}" CACHE PATH "Paper Cut dependency cache" FORCE)
    set(_pcd_used "${_pcd_used} ${name}" PARENT_SCOPE)
  else ()
    if (NOT _val STREQUAL "")
      set(${_var} "" CACHE PATH "" FORCE) # was ours: back to the download
    endif ()
    if (EXISTS "${file}")
      set(_pcd_missed "${_pcd_missed} ${name}" PARENT_SCOPE)
    endif ()
  endif ()
endfunction()

set(_pcd_ext "${_pcd_aurora}/extern/CMakeLists.txt")
set(_pcd_ver "${_pcd_aurora}/cmake/AuroraDependencyVersions.cmake")
_pcd(ABSEIL-CPP src/abseil-cpp-20240722.0 "${_pcd_ext}" "abseil-cpp/archive/refs/tags/20240722.0.tar.gz")
_pcd(XXHASH src/xxhash-0.8.3 "${_pcd_ext}" "SHA256=aae608dfe8213dfd05d909a57718ef82f30722c392344583d3f39050c7f29a80")
_pcd(FMT src/fmt-12.1.0 "${_pcd_ext}" "SHA256=ea7de4299689e12b6dddd392f9896f08fb0777ac7168897a244a6d6085043fea")
_pcd(PNG src/libpng-1.6.58 "${_pcd_ext}" "SHA256=A9D4DF463D36A6E5F9C29BD6F4967312D17E996C1854F3511F833924EB1993CF")
_pcd(FREETYPE src/freetype-2.14.3 "${_pcd_ext}" "SHA256=e61b31ab26358b946e767ed7eb7f4bb2e507da1cfefeb7a8861ace7fd5c899a1")
_pcd(SQLITE3 src/sqlite-amalgamation-3510300 "${_pcd_ext}" "SHA256=acb1e6f5d832484bf6d32b681e858c38add8b2acdfd42ac5df24b8afb46552b4")
_pcd(ZSTD src/zstd-1.5.7 "${_pcd_ext}" "SHA256=eb33e51f49a15e023950cd7825ca74a4a2b43db8354825ac24fc1b7ee09e6fa3")
_pcd(TRACY src/tracy-0.14.1 "${_pcd_ext}" "SHA256=908f3a2917fa86a247abfcf85dcf04bad1db6986a4d40f94b70512f3e9e98d5b")
_pcd(IMGUI src/imgui-1.91.9b-docking "${_pcd_aurora}/cmake/AuroraDearImguiProvider.cmake"
  "SHA256=466fdef9b18de15f0bb6e288e3d00ffa3d82200ec458ce5e4f724a161d9528a5")
_pcd(GOOGLETEST src/googletest-1.17.0 "${_pcd_aurora}/tests/CMakeLists.txt"
  "SHA256=65fab701d9829d38cb77c14acdc431d2108bfdbf8979e40eb8ae567edf10b27c")
_pcd(MBEDTLS src/mbedtls-3.6.7 "${CMAKE_SOURCE_DIR}/CMakeLists.txt"
  "SHA256=a7e8bcbec0e6f761b4af24f25677626b35f762f68eef79c08677a363212d11f6")
# libjuice (0.5.1's direct connections; sources only, every target)
_pcd(LIBJUICE src/libjuice-1.7.4 "${CMAKE_SOURCE_DIR}/CMakeLists.txt"
  "SHA256=95c088862aa1b88b73d62aa99577135010eb768fcafb252d13aa85a8515ef798")
# libarchive (0.6.0's .rar mods; sources only, every target)
_pcd(LIBARCHIVE src/libarchive-3.8.1 "${CMAKE_SOURCE_DIR}/CMakeLists.txt"
  "SHA256=bde832a5e3344dc723cfe9cc37f8e54bde04565bfe6f136bc1bd31ab352e9fab")
# zlib-ng is stored with Aurora's PatchZlib.cmake applied (FetchContent skips PATCH_COMMAND for a
# given source dir), so it is used only while that patch is the one it was made with. The patch is
# compared by its text, whatever its line endings: a checkout on Windows has it with CRLF, the Mac's
# with LF, and a cache filled on one (populate.py) was refused on the other (the Mac downloaded zlib
# on every configure). populate.py records the LF text's hash; caches filled before it hold the hash
# of the file as it was, CRLF or LF, so all three are taken.
set(_pcd_zlib_ok FALSE)
if (EXISTS "${_pcd_aurora}/cmake/PatchZlib.cmake" AND EXISTS "${_pcd_root}/src/zlib-ng-2.3.3/.patch-sha256")
  file(READ "${_pcd_aurora}/cmake/PatchZlib.cmake" _pcd_zp_text)
  string(REPLACE "\r\n" "\n" _pcd_zp_lf "${_pcd_zp_text}")
  string(REPLACE "\n" "\r\n" _pcd_zp_crlf "${_pcd_zp_lf}")
  string(SHA256 _pcd_zp_lf_sha "${_pcd_zp_lf}")
  string(SHA256 _pcd_zp_crlf_sha "${_pcd_zp_crlf}")
  file(READ "${_pcd_root}/src/zlib-ng-2.3.3/.patch-sha256" _pcd_zp_want)
  string(STRIP "${_pcd_zp_want}" _pcd_zp_want)
  string(TOLOWER "${_pcd_zp_want}" _pcd_zp_want)
  if (_pcd_zp_want STREQUAL _pcd_zp_lf_sha OR _pcd_zp_want STREQUAL _pcd_zp_crlf_sha)
    set(_pcd_zlib_ok TRUE)
  endif ()
endif ()
if (_pcd_zlib_ok)
  _pcd(ZLIB src/zlib-ng-2.3.3 "${_pcd_ext}" "SHA256=f9c65aa9c852eb8255b636fd9f07ce1c406f061ec19a2e7d508b318ca0c907d1")
else ()
  _pcd(ZLIB src/zlib-ng-2.3.3 "${_pcd_ext}" "(zlib patch changed: not cached)")
endif ()

# SDL3 from source (AURORA_SDL3_PROVIDER=vendor: the Mac, iOS, Linux ARM64), stored with
# Aurora's two SDL patches applied, as zlib-ng is: used only while both patch scripts are the ones it was
# made with (populate.py records "<hash>;<hash>" of their LF text). Gradle's SDL for Android is its own
# FETCHCONTENT_SOURCE_DIR_SDL and is left alone (_pcd). Windows (x86-64 and ARM64) takes SDL3's prebuilt package.
if (NOT _pcd_target MATCHES "^(windows|android)")
  set(_pcd_sdl_ok FALSE)
  set(_pcd_sdl_have "")
  foreach (_pcd_p apply-sdl3-android-nintendo-auto-mapping apply-sdl3-android-security-exception)
    if (EXISTS "${_pcd_aurora}/cmake/patches/${_pcd_p}.cmake")
      file(READ "${_pcd_aurora}/cmake/patches/${_pcd_p}.cmake" _pcd_sp_text)
      string(REPLACE "\r\n" "\n" _pcd_sp_text "${_pcd_sp_text}")
      string(SHA256 _pcd_sp_sha "${_pcd_sp_text}")
      list(APPEND _pcd_sdl_have "${_pcd_sp_sha}")
    else ()
      list(APPEND _pcd_sdl_have "missing")
    endif ()
  endforeach ()
  if (EXISTS "${_pcd_root}/src/SDL-release-3.4.10/.patch-sha256")
    file(READ "${_pcd_root}/src/SDL-release-3.4.10/.patch-sha256" _pcd_sdl_want)
    string(STRIP "${_pcd_sdl_want}" _pcd_sdl_want)
    string(TOLOWER "${_pcd_sdl_want}" _pcd_sdl_want)
    if (_pcd_sdl_want STREQUAL "${_pcd_sdl_have}")
      set(_pcd_sdl_ok TRUE)
    endif ()
  endif ()
  if (_pcd_sdl_ok)
    _pcd(SDL src/SDL-release-3.4.10 "${_pcd_ver}" "AURORA_SDL3_REF \"refs/tags/release-3.4.10\"")
  else ()
    _pcd(SDL src/SDL-release-3.4.10 "${_pcd_ver}" "(SDL patches changed: not cached)")
  endif ()
endif ()

if (_pcd_target STREQUAL "android-aarch64")
  _pcd(DAWN_PREBUILT pkg/dawn-v20260807.225922-android-aarch64 "${_pcd_ver}"
    "AURORA_DAWN_VERSION \"v20260807.225922\"")
  # nod is built from source on Android (Rust, through Corrosion)
  _pcd(AURORA_NOD src/nod-v2.0.0-alpha.12 "${_pcd_ver}" "AURORA_NOD_VERSION \"v2.0.0-alpha.12\"")
  if (_pcd_used MATCHES "AURORA_NOD") # Corrosion: the version that nod pins
    _pcd(CORROSION src/corrosion-v0.6.1 "${_pcd_root}/src/nod-v2.0.0-alpha.12/CMakeLists.txt" "GIT_TAG v0.6.1")
  endif ()
  # libadrenotools, with liblinkernsbypass in it (a GPU driver of the player's own: CMakeLists.txt; a checkout
  # from before it has none, and isn't told it is missing)
  file(READ "${CMAKE_SOURCE_DIR}/CMakeLists.txt" _pcd_top)
  string(FIND "${_pcd_top}" "libadrenotools" _pcd_at)
  if (NOT _pcd_at EQUAL -1)
    _pcd(ADRENOTOOLS src/libadrenotools-8fae8ce2 "${CMAKE_SOURCE_DIR}/CMakeLists.txt"
      "GIT_TAG 8fae8ce254dfc1344527e05301e43f37dea2df80")
  endif ()
elseif (NOT _pcd_target STREQUAL "")
  # the prebuilt packages this target's configure fetched (populate.py stores only the ones a build
  # folder's _deps had: SDL3's is Windows' (x86-64 and ARM64), the others build it from source above)
  _pcd(DAWN_PREBUILT pkg/dawn-v20260807.225922-${_pcd_target} "${_pcd_ver}"
    "AURORA_DAWN_VERSION \"v20260807.225922\"")
  if (_pcd_target MATCHES "^windows")
    _pcd(SDL3_PREBUILT pkg/sdl3-3.4.10-${_pcd_target} "${_pcd_ver}" "AURORA_SDL3_VERSION \"3.4.10\"")
  endif ()
  _pcd(NOD_PREBUILT pkg/nod-v2.0.0-alpha.12-${_pcd_target} "${_pcd_ver}" "AURORA_NOD_VERSION \"v2.0.0-alpha.12\"")
endif ()

if (_pcd_used STREQUAL "")
  message(STATUS "papercut-deps: not used")
else ()
  message(STATUS "papercut-deps: from ${_pcd_root}:${_pcd_used}")
endif ()
if (NOT _pcd_missed STREQUAL "")
  message(STATUS "papercut-deps: not in the cache (downloaded if this configure uses them):${_pcd_missed}")
endif ()
