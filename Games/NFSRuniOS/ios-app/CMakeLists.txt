cmake_minimum_required(VERSION 3.25)

project(nfsrun_ios LANGUAGES CXX OBJCXX)
add_subdirectory(../ios-cpu ios-cpu)

set(REXGLUE_IOS_SOURCE "" CACHE PATH "Patched ReXGlue 0.13.1 source tree")
set(REXGLUE_IOS_LIB_DIR "${REXGLUE_IOS_SOURCE}/out/ios-arm64"
    CACHE PATH "Directory containing the Release iOS runtime libraries")
set(NFSRUN_BUNDLE_IDENTIFIER "org.nfsrunrecomp.ios"
    CACHE STRING "Bundle identifier for the local NFS The Run build")

set(NFSRUN_APP_ICON_ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/../local/AppIcon.xcassets"
    CACHE PATH "Optional local asset catalog containing AppIcon")
if (IS_DIRECTORY "${NFSRUN_APP_ICON_ASSETS}/AppIcon.appiconset")
  set(nfsrun_icon_info [=[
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

add_executable(nfsrun MACOSX_BUNDLE main.mm game_overlay.mm game_settings.mm guest_hooks.mm
  shader_store_sharing.mm)
set_target_properties(nfsrun PROPERTIES
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
  MACOSX_BUNDLE_GUI_IDENTIFIER "${NFSRUN_BUNDLE_IDENTIFIER}"
  OBJCXX_STANDARD 23 OBJCXX_STANDARD_REQUIRED ON OBJCXX_EXTENSIONS OFF
  XCODE_ATTRIBUTE_CODE_SIGN_ENTITLEMENTS "${CMAKE_CURRENT_SOURCE_DIR}/App.entitlements"
  BUILD_WITH_INSTALL_RPATH ON INSTALL_RPATH "@executable_path/Frameworks")
target_include_directories(nfsrun PRIVATE
  "${REXGLUE_IOS_SOURCE}/include" "${REXGLUE_SDK}/include" "${NFSRUN_GENERATED_DIR}"
  "${CMAKE_CURRENT_SOURCE_DIR}/.."
  "${REXGLUE_IOS_SOURCE}/thirdparty/sdl3/include")
target_compile_definitions(nfsrun PRIVATE REX_PHYSICAL_OFFSET_IN_CODE=1)
target_compile_options(nfsrun PRIVATE -fexperimental-library -fno-char8_t -fobjc-arc)
target_link_libraries(nfsrun PRIVATE nfsrun_ios_cpu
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
    target_link_libraries(nfsrun PRIVATE "${library}")
  endif ()
endforeach ()

add_library(nfsrun_remoteio SHARED remoteio.mm)
set_target_properties(nfsrun_remoteio PROPERTIES
  OUTPUT_NAME rexapu-remoteio
  BUILD_WITH_INSTALL_RPATH ON INSTALL_RPATH "@loader_path"
  OBJCXX_STANDARD 23 OBJCXX_STANDARD_REQUIRED ON OBJCXX_EXTENSIONS OFF)
target_include_directories(nfsrun_remoteio PRIVATE "${REXGLUE_SDK}/include")
target_compile_options(nfsrun_remoteio PRIVATE -fexperimental-library -fno-char8_t -fobjc-arc)
target_link_libraries(nfsrun_remoteio PRIVATE
  "${REXGLUE_IOS_LIB_DIR}/librexbase.dylib" objc
  "-framework Foundation" "-framework AVFoundation" "-framework AudioToolbox")
add_dependencies(nfsrun nfsrun_remoteio)

# The three executables the launcher loads (nfs.splash, nfs.main, engine.buildinfo), each as its own
# library next to the runtime, named as the Mac build names them.
include("${REXGLUE_SDK}/lib/cmake/rexglue/rexglue_recomp_options.cmake")
rexglue_recomp_options(module_options module_optimized)
cmake_path(GET NFSRUN_GENERATED_DIR PARENT_PATH generated_root)
set(module_folders splash main buildinfo)
set(module_libraries nfs_splash nfs_main engine_buildinfo)
foreach (folder library IN ZIP_LISTS module_folders module_libraries)
  set(target "nfsrun_${library}")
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
  if (folder STREQUAL "splash" OR folder STREQUAL "main")
    # Hooks called by (and replacing functions in) this module's generated code.
    target_sources(${target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../game-fixes/${folder}_fixes.cpp")
    target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../game-fixes")
  endif ()
  add_dependencies(nfsrun ${target})
  list(APPEND bundled_libraries "$<TARGET_FILE:${target}>")
endforeach ()

set(NFSRUN_METAL_DRIVER "" CACHE FILEPATH "librexgpu-xenos-metal.dylib built by metal-driver/build-ios.sh")
if (NFSRUN_METAL_DRIVER)
  if (NOT EXISTS "${NFSRUN_METAL_DRIVER}")
    message(FATAL_ERROR "Missing Metal driver ${NFSRUN_METAL_DRIVER}")
  endif ()
  list(APPEND bundled_libraries "${NFSRUN_METAL_DRIVER}")
endif ()
list(APPEND bundled_libraries "$<TARGET_FILE:nfsrun_remoteio>")

set_property(TARGET nfsrun APPEND PROPERTY LINK_DEPENDS "${bundled_libraries}")
add_custom_command(TARGET nfsrun POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_BUNDLE_DIR:nfsrun>/Frameworks"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${bundled_libraries}
          "$<TARGET_BUNDLE_DIR:nfsrun>/Frameworks"
  VERBATIM)

# The shader store recorded while playing (local/shader-store, made with
# tools/merge_shader_store.py), shipped in the app and installed at launch by shader_store_seed.h.
# It holds game microcode, so it stays in the private local folder.
set(NFSRUN_SHADER_STORE "${CMAKE_CURRENT_SOURCE_DIR}/../local/shader-store"
    CACHE PATH "Optional folder of recorded shader store files to ship in the app")
file(GLOB store_files CONFIGURE_DEPENDS "${NFSRUN_SHADER_STORE}/*.xsh" "${NFSRUN_SHADER_STORE}/*.xpso")
if (store_files)
  set_property(TARGET nfsrun APPEND PROPERTY LINK_DEPENDS "${store_files}")
  add_custom_command(TARGET nfsrun POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_BUNDLE_DIR:nfsrun>/shader-store"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${store_files}
            "$<TARGET_BUNDLE_DIR:nfsrun>/shader-store"
    VERBATIM)
endif ()

if (nfsrun_icon_info)
  file(GLOB_RECURSE icon_files CONFIGURE_DEPENDS "${NFSRUN_APP_ICON_ASSETS}/*")
  set_property(TARGET nfsrun APPEND PROPERTY LINK_DEPENDS "${icon_files}")
  add_custom_command(TARGET nfsrun POST_BUILD
    COMMAND xcrun actool --compile "$<TARGET_BUNDLE_DIR:nfsrun>"
            --platform iphoneos --minimum-deployment-target "${CMAKE_OSX_DEPLOYMENT_TARGET}"
            --target-device iphone --target-device ipad --app-icon AppIcon
            --output-partial-info-plist "${CMAKE_CURRENT_BINARY_DIR}/AppIcon-info.plist"
            "${NFSRUN_APP_ICON_ASSETS}"
    VERBATIM)
endif()
