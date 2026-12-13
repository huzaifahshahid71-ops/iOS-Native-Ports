cmake_minimum_required(VERSION 3.25)

# The device toolchain can probe the compiler without linking an app.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
project(prototype2_ios_cpu LANGUAGES CXX)

if (NOT CMAKE_SYSTEM_NAME STREQUAL "iOS"
    OR NOT CMAKE_OSX_SYSROOT MATCHES "(^iphoneos$|/iPhoneOS[^/]*\\.sdk/?$)"
    OR NOT CMAKE_OSX_ARCHITECTURES STREQUAL "arm64")
  message(FATAL_ERROR "Configure with the iphoneos SDK and arm64 architecture")
endif ()

set(REXGLUE_SDK "" CACHE PATH "ReXGlue 0.13.1 SDK root")
set(PROTOTYPE2_GENERATED_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../local/generated/default"
    CACHE PATH "Directory containing generated Prototype 2 C++")

if (NOT EXISTS "${REXGLUE_SDK}/include/rex/ppc/context.h")
  message(FATAL_ERROR "Set REXGLUE_SDK to the extracted ReXGlue 0.13.1 SDK")
endif ()
if (NOT EXISTS "${PROTOTYPE2_GENERATED_DIR}/sources.cmake")
  message(FATAL_ERROR "Run rexglue codegen before configuring this target")
endif ()

include("${PROTOTYPE2_GENERATED_DIR}/sources.cmake")
if (NOT GENERATED_PREFIX STREQUAL "prototype2" OR NOT GENERATED_SOURCES)
  message(FATAL_ERROR "Expected the source list from the Prototype 2 manifest")
endif ()

# Keep the generated exports available to the eventual iOS host linker.
add_library(prototype2_ios_cpu OBJECT ${GENERATED_SOURCES})
set_target_properties(prototype2_ios_cpu PROPERTIES
  CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
target_include_directories(prototype2_ios_cpu PRIVATE
  "${REXGLUE_SDK}/include" "${PROTOTYPE2_GENERATED_DIR}")
# Match the mac-arm64 SDK's generated memory addressing ABI.
target_compile_definitions(prototype2_ios_cpu PRIVATE REX_PHYSICAL_OFFSET_IN_CODE=1)
include("${REXGLUE_SDK}/lib/cmake/rexglue/rexglue_recomp_options.cmake")
rexglue_recomp_options(recomp_options recomp_optimized)
target_compile_options(prototype2_ios_cpu PRIVATE
  ${recomp_options} -fno-char8_t -fno-strict-aliasing)
target_precompile_headers(prototype2_ios_cpu PRIVATE
  "${PROTOTYPE2_GENERATED_DIR}/prototype2_pch.h")
