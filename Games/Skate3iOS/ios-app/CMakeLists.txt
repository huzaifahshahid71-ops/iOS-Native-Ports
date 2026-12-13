cmake_minimum_required(VERSION 3.25)

project(skate3_ios LANGUAGES CXX OBJCXX)
add_subdirectory(../ios-cpu ios-cpu)

set(REXGLUE_IOS_SOURCE "" CACHE PATH "Patched ReXGlue 0.13.1 source tree")
set(REXGLUE_IOS_LIB_DIR "${REXGLUE_IOS_SOURCE}/out/ios-arm64"
    CACHE PATH "Directory containing the Release iOS runtime libraries")
set(SKATE3_BUNDLE_IDENTIFIER "org.skate3recomp.ios"
    CACHE STRING "Bundle identifier for the local Skate 3 build")

set(SKATE3_APP_ICON_ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/../local/AppIcon.xcassets"
    CACHE PATH "Optional local asset catalog containing AppIcon")
if (IS_DIRECTORY "${SKATE3_APP_ICON_ASSETS}/AppIcon.appiconset")
  set(skate3_icon_info [=[
    <key>CFBundleIcons</key>
    <dict>
        <key>CFBundlePrimaryIcon</key>
        <dict>
            <key>CFBundleIconName</key>
            <string>AppIcon</string>
            <key>CFBundleIconFiles</key>
            <array><string>AppIcon60x60</string></array>
        </dict>
    </dict>
    <key>CFBundleIcons~ipad</key>
    <dict>
        <key>CFBundlePrimaryIcon</key>
        <dict>
            <key>CFBundleIconName</key>
            <string>AppIcon</string>
            <key>CFBundleIconFiles</key>
            <array><string>AppIcon60x60</string><string>AppIcon76x76</string></array>
        </dict>
    </dict>
]=])
endif()

if (NOT EXISTS "${REXGLUE_IOS_SOURCE}/thirdparty/sdl3/include/SDL3/SDL_main.h")
  message(FATAL_ERROR "Set REXGLUE_IOS_SOURCE to the patched ReXGlue checkout with submodules")
endif ()

add_executable(skate3 MACOSX_BUNDLE main.mm game_overlay.mm game_settings.mm guest_hooks.mm
  shader_store_sharing.mm ../game_fixes.cpp)
set_target_properties(skate3 PROPERTIES
  CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
  MACOSX_BUNDLE_GUI_IDENTIFIER "${SKATE3_BUNDLE_IDENTIFIER}"
  OBJCXX_STANDARD 23 OBJCXX_STANDARD_REQUIRED ON OBJCXX_EXTENSIONS OFF
  XCODE_ATTRIBUTE_CODE_SIGN_ENTITLEMENTS "${CMAKE_CURRENT_SOURCE_DIR}/App.entitlements"
  BUILD_WITH_INSTALL_RPATH ON INSTALL_RPATH "@executable_path/Frameworks")
target_include_directories(skate3 PRIVATE
  "${REXGLUE_IOS_SOURCE}/include" "${REXGLUE_SDK}/include" "${SKATE3_GENERATED_DIR}"
  "${CMAKE_CURRENT_SOURCE_DIR}/.."
  "${REXGLUE_IOS_SOURCE}/thirdparty/sdl3/include")
target_compile_definitions(skate3 PRIVATE REX_PHYSICAL_OFFSET_IN_CODE=1)
target_compile_options(skate3 PRIVATE -fexperimental-library -fno-char8_t -fobjc-arc)
target_link_libraries(skate3 PRIVATE skate3_ios_cpu
  "-framework Foundation" "-framework UIKit" "-framework CoreGraphics"
  "-framework UniformTypeIdentifiers")

set(linked_libraries rexbase rexppc rexapp rexkernel rexxam rexxbdm SDL3.0 rexgpu-xenos-vulkan)
set(runtime_modules rexfilesystem rexhid rexapu rexui rexgpu rexapu-sdl3
    rexhid-sdl3 rexui-sdl3)
set(bundled_libraries)
foreach (name IN LISTS linked_libraries runtime_modules)
  set(library "${REXGLUE_IOS_LIB_DIR}/lib${name}.dylib")
  if (NOT EXISTS "${library}")
    message(FATAL_ERROR "Missing iOS runtime library ${library}")
  endif ()
  list(APPEND bundled_libraries "${library}")
  if (name IN_LIST linked_libraries)
    target_link_libraries(skate3 PRIVATE "${library}")
  endif ()
endforeach ()

add_library(skate3_remoteio SHARED remoteio.mm)
set_target_properties(skate3_remoteio PROPERTIES
  OUTPUT_NAME rexapu-remoteio
  BUILD_WITH_INSTALL_RPATH ON INSTALL_RPATH "@loader_path"
  OBJCXX_STANDARD 23 OBJCXX_STANDARD_REQUIRED ON OBJCXX_EXTENSIONS OFF)
target_include_directories(skate3_remoteio PRIVATE "${REXGLUE_SDK}/include")
target_compile_options(skate3_remoteio PRIVATE -fexperimental-library -fno-char8_t -fobjc-arc)
target_link_libraries(skate3_remoteio PRIVATE
  "${REXGLUE_IOS_LIB_DIR}/librexbase.dylib" objc
  "-framework Foundation" "-framework AVFoundation" "-framework AudioToolbox")
add_dependencies(skate3 skate3_remoteio)

# The executable the game loads for its web pages (data/webkit/eawebkit.xex), as its own library next
# to the runtime, named as the Mac build names it.
include("${REXGLUE_SDK}/lib/cmake/rexglue/rexglue_recomp_options.cmake")
rexglue_recomp_options(module_options module_optimized)
cmake_path(GET SKATE3_GENERATED_DIR PARENT_PATH generated_root)
set(module_folders webkit)
set(module_libraries eawebkit)
foreach (folder library IN ZIP_LISTS module_folders module_libraries)
  set(target "skate3_${library}")
  include("${generated_root}/${folder}/sources.cmake")
  add_library(${target} SHARED ${GENERATED_SOURCES})
  set_target_properties(${target} PROPERTIES
    CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF CXX_VISIBILITY_PRESET hidden
    BUILD_WITH_INSTALL_RPATH ON INSTALL_RPATH "@loader_path")
  target_include_directories(${target} PRIVATE
    "${REXGLUE_SDK}/include" "${generated_root}/${folder}")
  target_compile_definitions(${target} PRIVATE REX_PHYSICAL_OFFSET_IN_CODE=1)
  target_compile_options(${target} PRIVATE ${module_options} -fno-char8_t -fno-strict-aliasing)
  target_precompile_headers(${target} PRIVATE
    "${generated_root}/${folder}/${GENERATED_PREFIX}_pch.h")
  foreach (name IN ITEMS rexxam rexkernel rexppc rexbase)
    target_link_libraries(${target} PRIVATE "${REXGLUE_IOS_LIB_DIR}/lib${name}.dylib")
  endforeach ()
  add_dependencies(skate3 ${target})
  list(APPEND bundled_libraries "$<TARGET_FILE:${target}>")
endforeach ()

set(SKATE3_METAL_DRIVER "" CACHE FILEPATH "librexgpu-xenos-metal.dylib built by metal-driver/build-ios.sh")
if (SKATE3_METAL_DRIVER)
  if (NOT EXISTS "${SKATE3_METAL_DRIVER}")
    message(FATAL_ERROR "Missing Metal driver ${SKATE3_METAL_DRIVER}")
  endif ()
  list(APPEND bundled_libraries "${SKATE3_METAL_DRIVER}")
endif ()
list(APPEND bundled_libraries "$<TARGET_FILE:skate3_remoteio>")

set_property(TARGET skate3 APPEND PROPERTY LINK_DEPENDS "${bundled_libraries}")
add_custom_command(TARGET skate3 POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_BUNDLE_DIR:skate3>/Frameworks"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${bundled_libraries}
          "$<TARGET_BUNDLE_DIR:skate3>/Frameworks"
  VERBATIM)

# The shader store recorded while playing (local/shader-store, made with
# tools/merge_shader_store.py), shipped in the app and installed at launch by shader_store_seed.h.
# It holds game microcode, so it stays in the private local folder.
set(SKATE3_SHADER_STORE "${CMAKE_CURRENT_SOURCE_DIR}/../local/shader-store"
    CACHE PATH "Optional folder of recorded shader store files to ship in the app")
file(GLOB store_files CONFIGURE_DEPENDS "${SKATE3_SHADER_STORE}/*.xsh" "${SKATE3_SHADER_STORE}/*.xpso")
if (store_files)
  set_property(TARGET skate3 APPEND PROPERTY LINK_DEPENDS "${store_files}")
  add_custom_command(TARGET skate3 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_BUNDLE_DIR:skate3>/shader-store"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${store_files}
            "$<TARGET_BUNDLE_DIR:skate3>/shader-store"
    VERBATIM)
endif ()

if (skate3_icon_info)
  file(GLOB_RECURSE icon_files CONFIGURE_DEPENDS "${SKATE3_APP_ICON_ASSETS}/*")
  set_property(TARGET skate3 APPEND PROPERTY LINK_DEPENDS "${icon_files}")
  add_custom_command(TARGET skate3 POST_BUILD
    COMMAND xcrun actool --compile "$<TARGET_BUNDLE_DIR:skate3>"
            --platform iphoneos --minimum-deployment-target "${CMAKE_OSX_DEPLOYMENT_TARGET}"
            --target-device iphone --target-device ipad --app-icon AppIcon
            --output-partial-info-plist "${CMAKE_CURRENT_BINARY_DIR}/AppIcon-info.plist"
            "${SKATE3_APP_ICON_ASSETS}"
    VERBATIM)
endif()
