# PS3HostTest: ps3recomp's host harness (runtime/host/host_posix.c) as an iOS
# app. No game: it builds NV4097 command buffers by hand and runs them through
# cellGcm -> RSX -> the Metal backend on the device's screen, then checks the
# presented pixel (exit status 0 = OK; the log says which check failed).
#
#   cmake -S ios/hosttest -B <build> -G Ninja -DCMAKE_SYSTEM_NAME=iOS \
#         -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=17.0 \
#         -DCMAKE_PREFIX_PATH=<ios-prefix> -DCMAKE_FIND_ROOT_PATH=<ios-prefix> \
#         -DPS3RECOMP_DIR=<toolkit> -DPS3RECOMP_IOS_SDL2_SHIM=<repo>/ios/sdl2shim
#
# Scene: Documents/args.txt (e.g. --rtt, --mrt, --frames=0 to run forever);
# the built-in arguments are --shader --frames=900.
cmake_minimum_required(VERSION 3.20)
project(PS3HostTest VERSION 0.1.0 LANGUAGES C CXX OBJC OBJCXX)

set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 20)

if(NOT CMAKE_SYSTEM_NAME STREQUAL "iOS")
    message(FATAL_ERROR "PS3HostTest is the iOS build of the host harness (CMAKE_SYSTEM_NAME=iOS)")
endif()
if(NOT PS3RECOMP_DIR)
    get_filename_component(PS3RECOMP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../ps3recomp-fork" ABSOLUTE)
endif()
set(IOS_APP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../app")

add_subdirectory("${PS3RECOMP_DIR}" "${CMAKE_BINARY_DIR}/ps3recomp_sdk" EXCLUDE_FROM_ALL)

add_executable(PS3HostTest MACOSX_BUNDLE
    "${PS3RECOMP_DIR}/runtime/host/host_posix.c"
    "${PS3RECOMP_DIR}/runtime/host/host_stubs.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/host_ios_stubs.c"
    "${IOS_APP_DIR}/ps3ios_shell.m"
    "${IOS_APP_DIR}/ps3ios_touch.m")
set_source_files_properties("${PS3RECOMP_DIR}/runtime/host/host_posix.c"
    PROPERTIES COMPILE_DEFINITIONS "main=ps3_ios_entry"
               COMPILE_OPTIONS "-include;${IOS_APP_DIR}/ps3ios_entry.h")
set_source_files_properties("${IOS_APP_DIR}/ps3ios_shell.m" "${IOS_APP_DIR}/ps3ios_touch.m"
    PROPERTIES COMPILE_OPTIONS "-fobjc-arc")
target_include_directories(PS3HostTest PRIVATE
    "${PS3RECOMP_DIR}/libs/video" "${PS3RECOMP_DIR}/include")
target_link_libraries(PS3HostTest PRIVATE ps3recomp_runtime m)
set_target_properties(PS3HostTest PROPERTIES LINKER_LANGUAGE CXX)

set(PS3IOS_ARGS_XML "<string>--shader</string><string>--frames=900</string>")
set(PS3IOS_ENV_XML "")
set_target_properties(PS3HostTest PROPERTIES
    MACOSX_BUNDLE_INFO_PLIST "${IOS_APP_DIR}/Info.plist.in"
    MACOSX_BUNDLE_GUI_IDENTIFIER "com.devz.ps3hosttest"
    MACOSX_BUNDLE_BUNDLE_NAME "PS3 Host Test"
    MACOSX_BUNDLE_EXECUTABLE_NAME "PS3HostTest"
    MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
    MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
    XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED "NO")
