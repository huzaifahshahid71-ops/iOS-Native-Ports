cmake_minimum_required(VERSION 3.20)
project(TTT2IOSCore LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(NX "${CMAKE_CURRENT_SOURCE_DIR}/../upstream-nx" CACHE PATH "Upstream source")
find_package(ZLIB REQUIRED)
add_library(ttt2_rpx STATIC "${NX}/recomp/src/rpx.cpp")
target_include_directories(ttt2_rpx PUBLIC "${NX}/recomp/src" "${NX}/runtime/include")
target_link_libraries(ttt2_rpx PUBLIC ZLIB::ZLIB)
add_library(ttt2_memory STATIC "${NX}/runtime/src/memory.cpp")
target_include_directories(ttt2_memory PUBLIC "${NX}/runtime/include")
set(ADDR "${NX}/third_party/addrlib")
add_library(ttt2_addrlib STATIC "${ADDR}/src/addrinterface.cpp" "${ADDR}/src/core/addrelemlib.cpp" "${ADDR}/src/core/addrlib.cpp" "${ADDR}/src/core/addrobject.cpp" "${ADDR}/src/r600/r600addrlib.cpp")
target_include_directories(ttt2_addrlib SYSTEM PUBLIC "${ADDR}/include")
target_include_directories(ttt2_addrlib PRIVATE "${ADDR}/src")
set(LATTE "${NX}/runtime/src/latte")
add_library(ttt2_latte STATIC "${LATTE}/isa.cpp" "${LATTE}/decode.cpp" "${LATTE}/disassemble.cpp" "${LATTE}/environment.cpp" "${LATTE}/translate.cpp")
target_include_directories(ttt2_latte PUBLIC "${NX}/runtime/src" "${NX}/runtime/include")
target_compile_options(ttt2_latte PRIVATE -O1)
add_library(ttt2_runtime_base STATIC
    "${NX}/runtime/src/loader.cpp"
    "${NX}/runtime/src/dispatch.cpp"
    "${NX}/runtime/src/exports.cpp"
    "${NX}/runtime/src/sysmem.cpp")
target_include_directories(ttt2_runtime_base PUBLIC "${NX}/runtime/include" PRIVATE "${NX}/recomp/src" "${NX}/runtime/src")
target_compile_options(ttt2_runtime_base PRIVATE -Wno-deprecated-declarations)
target_link_libraries(ttt2_runtime_base PUBLIC ttt2_rpx ttt2_memory)

# Cafe OS HLE compilation target; linkage and runtime validation follow.
file(GLOB TTT2_OS_SOURCES CONFIGURE_DEPENDS "${NX}/runtime/src/os/*.cpp")
add_library(ttt2_os STATIC ${TTT2_OS_SOURCES})
target_include_directories(ttt2_os PUBLIC "${NX}/runtime/include" PRIVATE "${NX}/runtime/src" "${NX}/recomp/src")
target_link_libraries(ttt2_os PUBLIC ttt2_runtime_base)

# Portable GX2 command pipeline (null renderer for boot diagnostics only).
file(GLOB TTT2_GX2_SOURCES CONFIGURE_DEPENDS "${NX}/runtime/src/gx2/*.cpp")
file(GLOB TTT2_GPU_SOURCES CONFIGURE_DEPENDS "${NX}/runtime/src/gpu/*.cpp")
add_library(ttt2_gpu STATIC ${TTT2_GX2_SOURCES} ${TTT2_GPU_SOURCES} "${NX}/runtime/src/host/display_settings.cpp")
target_include_directories(ttt2_gpu PUBLIC "${NX}/runtime/include" PRIVATE "${NX}/runtime/src" "${NX}/third_party/Vulkan-Headers/include" "${NX}/third_party/addrlib/include")
target_link_libraries(ttt2_gpu PUBLIC ttt2_os ttt2_addrlib ttt2_latte)
target_sources(ttt2_runtime_base PRIVATE "${NX}/runtime/src/diagnostics.cpp")

# Portable title support and filesystem; Switch-only hot paths omitted.
file(GLOB TTT2_TITLE_SOURCES CONFIGURE_DEPENDS "${NX}/runtime/src/title/*.cpp")
list(FILTER TTT2_TITLE_SOURCES EXCLUDE REGEX "(nx_hot_funcs|video_hevc)[.]cpp$")
add_library(ttt2_title STATIC ${TTT2_TITLE_SOURCES} "${NX}/runtime/src/vfs.cpp" "${NX}/runtime/src/wua.cpp")
target_include_directories(ttt2_title PUBLIC "${NX}/runtime/include" PRIVATE "${NX}/runtime/src" "${NX}/third_party/Vulkan-Headers/include" "${NX}/third_party/ZArchive/include" "${CMAKE_CURRENT_SOURCE_DIR}/../deps/zstd/lib")
target_compile_options(ttt2_title PRIVATE -Wno-deprecated-declarations)
target_link_libraries(ttt2_title PUBLIC ttt2_gpu ZLIB::ZLIB)
