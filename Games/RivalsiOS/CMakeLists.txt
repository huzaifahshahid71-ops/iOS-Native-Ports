cmake_minimum_required(VERSION 3.25)
project(nfs_rivals LANGUAGES CXX OBJCXX)

if (NOT APPLE OR NOT CMAKE_OSX_ARCHITECTURES STREQUAL "arm64")
  message(FATAL_ERROR "Build with an Apple ARM64 toolchain")
endif ()

set(REXGLUE_SDK "" CACHE PATH "ReXGlue 0.13.1 mac-arm64 SDK")
set(REXGLUE_RUNTIME "${REXGLUE_SDK}/lib" CACHE PATH "Release runtime for the target OS")
set(RIVALS_GENERATED_DIR "${CMAKE_CURRENT_SOURCE_DIR}/local/generated"
    CACHE PATH "Root of the ReXGlue-generated source tree")
set(SDL3_HEADERS "" CACHE PATH "Directory containing SDL3/SDL_main.h")
set(REXGLUE_IOS_HEADERS "" CACHE PATH "Include directory of the patched iOS SDK")

if (NOT EXISTS "${REXGLUE_SDK}/include/rex/ppc/context.h")
  message(FATAL_ERROR "Set REXGLUE_SDK to the ReXGlue 0.13.1 mac-arm64 SDK")
endif ()

include("${REXGLUE_SDK}/lib/cmake/rexglue/rexglue_recomp_options.cmake")
rexglue_recomp_options(recomp_options recomp_optimized)

set(host_libraries rexapp rexxam rexxbdm rexkernel rexppc rexbase)
set(runtime_modules rexfilesystem rexapu rexapu-sdl3 rexhid rexhid-sdl3
    rexgpu rexui rexui-sdl3 SDL3.0)
if (CMAKE_SYSTEM_NAME STREQUAL "iOS")
  if (NOT EXISTS "${SDL3_HEADERS}/SDL3/SDL_main.h")
    message(FATAL_ERROR "Set SDL3_HEADERS to the SDL3 headers used by the iOS runtime")
  endif ()
  if (NOT EXISTS "${REXGLUE_IOS_HEADERS}/rex/ui/ui_system.h")
    message(FATAL_ERROR "Set REXGLUE_IOS_HEADERS to the patched ReXGlue iOS include directory")
  endif ()
  set(RIVALS_APP_ICON_ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/local/AppIcon.xcassets"
      CACHE PATH "Optional local asset catalog containing AppIcon")
  if (RIVALS_APP_ICON_ASSETS)
    file(GLOB_RECURSE rivals_icon_files CONFIGURE_DEPENDS "${RIVALS_APP_ICON_ASSETS}/*")
  endif ()
  if (RIVALS_APP_ICON_ASSETS AND EXISTS "${RIVALS_APP_ICON_ASSETS}/AppIcon.appiconset/Contents.json")
    set(rivals_icon_info [=[
    <key>CFBundleIcons</key>
    <dict>
        <key>CFBundlePrimaryIcon</key>
        <dict>
            <key>CFBundleIconName</key><string>AppIcon</string>
            <key>CFBundleIconFiles</key><array><string>AppIcon60x60</string></array>
        </dict>
    </dict>
    <key>CFBundleIcons~ipad</key>
    <dict>
        <key>CFBundlePrimaryIcon</key>
        <dict>
            <key>CFBundleIconName</key><string>AppIcon</string>
            <key>CFBundleIconFiles</key>
            <array><string>AppIcon60x60</string><string>AppIcon76x76</string></array>
        </dict>
    </dict>
]=])
  endif ()
  set(bundle_root "$<TARGET_BUNDLE_DIR:nfs_rivals>/Frameworks")
  add_executable(nfs_rivals MACOSX_BUNDLE launch.mm ios/game_overlay.mm ios/game_settings.mm
                 ios/host_state.mm)
  set_target_properties(nfs_rivals PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER "org.nfsrivalsrecomp.ios"
    MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
    INSTALL_RPATH "@executable_path/Frameworks")
  target_include_directories(nfs_rivals PRIVATE "${SDL3_HEADERS}")
  target_include_directories(nfs_rivals BEFORE PRIVATE
    "$<$<COMPILE_LANGUAGE:OBJCXX>:${REXGLUE_IOS_HEADERS}>")
  target_compile_options(nfs_rivals PRIVATE "$<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>")
  target_link_libraries(nfs_rivals PRIVATE "${REXGLUE_RUNTIME}/libSDL3.0.dylib"
    "-framework Foundation" "-framework UIKit" "-framework CoreGraphics")
  if (rivals_icon_info)
    set_property(TARGET nfs_rivals APPEND PROPERTY LINK_DEPENDS "${rivals_icon_files}")
    add_custom_command(TARGET nfs_rivals POST_BUILD
      COMMAND xcrun actool --compile "$<TARGET_BUNDLE_DIR:nfs_rivals>"
              --platform iphoneos --minimum-deployment-target "${CMAKE_OSX_DEPLOYMENT_TARGET}"
              --target-device iphone --target-device ipad --app-icon AppIcon
              --output-partial-info-plist "${CMAKE_CURRENT_BINARY_DIR}/AppIcon-info.plist"
              "${RIVALS_APP_ICON_ASSETS}"
      VERBATIM)
  endif ()
  list(APPEND host_libraries rexgpu-xenos-vulkan)
else ()
  set(bundle_root "$<TARGET_FILE_DIR:nfs_rivals>")
  # The macOS build runs headless by default and in a Vulkan window with RIVALS_WINDOW=1.
  add_executable(nfs_rivals launch.mm)
  set_target_properties(nfs_rivals PROPERTIES INSTALL_RPATH "@executable_path")
  target_link_libraries(nfs_rivals PRIVATE "-framework Foundation")
  list(APPEND runtime_modules rexgpu-xenos-null rexgpu-xenos-vulkan)
  add_custom_command(TARGET nfs_rivals POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:nfs_rivals>/vulkan/lib"
            "$<TARGET_FILE_DIR:nfs_rivals>/vulkan/share/vulkan/icd.d"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${REXGLUE_SDK}/lib/libvulkan.1.dylib"
            "${REXGLUE_SDK}/lib/libMoltenVK.dylib" "$<TARGET_FILE_DIR:nfs_rivals>/vulkan/lib"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${REXGLUE_SDK}/share/vulkan/icd.d/MoltenVK_icd.json"
            "$<TARGET_FILE_DIR:nfs_rivals>/vulkan/share/vulkan/icd.d"
    VERBATIM)
endif ()
set_target_properties(nfs_rivals PROPERTIES
  OBJCXX_STANDARD 23 OBJCXX_STANDARD_REQUIRED ON BUILD_WITH_INSTALL_RPATH ON)

foreach (name IN LISTS host_libraries runtime_modules)
  set(lib "${REXGLUE_RUNTIME}/lib${name}.dylib")
  if (NOT EXISTS "${lib}")
    message(FATAL_ERROR "Missing ${CMAKE_SYSTEM_NAME} runtime library ${lib}")
  endif ()
  list(APPEND bundled_libraries "${lib}")
  if (name IN_LIST host_libraries)
    target_link_libraries(nfs_rivals PRIVATE "${lib}")
  endif ()
endforeach ()

# Optional direct Metal renderer, built by metal-driver/build-ios.sh or build-mac.sh. The launcher
# uses it when it is in the bundle and falls back to Vulkan when it is not.
set(RIVALS_METAL_DRIVER "" CACHE FILEPATH "librexgpu-xenos-metal.dylib for the target OS")
if (RIVALS_METAL_DRIVER)
  if (NOT EXISTS "${RIVALS_METAL_DRIVER}")
    message(FATAL_ERROR "Missing Metal driver ${RIVALS_METAL_DRIVER}")
  endif ()
  list(APPEND bundled_libraries "${RIVALS_METAL_DRIVER}")
endif ()

function(add_recompiled_sources target module)
  set(generated "${RIVALS_GENERATED_DIR}/${module}")
  include("${generated}/sources.cmake")
  target_sources(${target} PRIVATE ${GENERATED_SOURCES})
  set_target_properties(${target} PROPERTIES
    CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF)
  target_include_directories(${target} PRIVATE "${REXGLUE_SDK}/include" "${generated}")
  # Apple ARM64 adds the guest physical page offset in the generated code.
  target_compile_definitions(${target} PRIVATE REX_PHYSICAL_OFFSET_IN_CODE=1)
  target_compile_options(${target} PRIVATE -fexperimental-library -fno-char8_t -fno-strict-aliasing
    "$<$<COMPILE_LANGUAGE:CXX>:${recomp_options}>")
  target_compile_definitions(${target} PRIVATE
    "RIVALS_GENERATED_PCH=\"${generated}/${GENERATED_PREFIX}_pch.h\"")
  target_precompile_headers(${target} PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:${CMAKE_CURRENT_SOURCE_DIR}/recomp_pch.h>")
endfunction ()

add_recompiled_sources(nfs_rivals default)
set(modules race_splash race_main engine_buildinfo)
set(generated_modules splash main buildinfo)
foreach (module generated IN ZIP_LISTS modules generated_modules)
  set(target "nfs_rivals_${module}")
  add_library(${target} SHARED)
  set_target_properties(${target} PROPERTIES
    CXX_VISIBILITY_PRESET hidden BUILD_WITH_INSTALL_RPATH ON INSTALL_RPATH "@loader_path"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/modules")
  add_recompiled_sources(${target} ${generated})
  foreach (name IN ITEMS rexxam rexkernel rexppc rexbase)
    target_link_libraries(${target} PRIVATE "${REXGLUE_RUNTIME}/lib${name}.dylib")
  endforeach ()
  add_dependencies(nfs_rivals ${target})
  list(APPEND bundled_libraries "$<TARGET_FILE:${target}>")
endforeach ()

target_sources(nfs_rivals_race_main PRIVATE race_hooks.cpp)

if (CMAKE_SYSTEM_NAME STREQUAL "iOS")
  # Paced RemoteIO audio driver, loaded by name with --apu.driver=remoteio.
  add_library(nfs_rivals_remoteio SHARED ios/remoteio.mm)
  set_target_properties(nfs_rivals_remoteio PROPERTIES
    OUTPUT_NAME rexapu-remoteio BUILD_WITH_INSTALL_RPATH ON INSTALL_RPATH "@loader_path"
    OBJCXX_STANDARD 23 OBJCXX_STANDARD_REQUIRED ON OBJCXX_EXTENSIONS OFF)
  target_include_directories(nfs_rivals_remoteio PRIVATE "${REXGLUE_SDK}/include")
  target_compile_options(nfs_rivals_remoteio PRIVATE -fexperimental-library -fno-char8_t -fobjc-arc)
  target_link_libraries(nfs_rivals_remoteio PRIVATE
    "${REXGLUE_RUNTIME}/librexbase.dylib" objc
    "-framework Foundation" "-framework AVFoundation" "-framework AudioToolbox")
  add_dependencies(nfs_rivals nfs_rivals_remoteio)
  list(APPEND bundled_libraries "$<TARGET_FILE:nfs_rivals_remoteio>")
endif ()

set_property(TARGET nfs_rivals APPEND PROPERTY LINK_DEPENDS "${bundled_libraries}")
add_custom_command(TARGET nfs_rivals POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E make_directory "${bundle_root}"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${bundled_libraries} "${bundle_root}"
  VERBATIM)
