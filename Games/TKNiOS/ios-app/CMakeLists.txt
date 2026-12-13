cmake_minimum_required(VERSION 3.25)

project(tekken6_ios LANGUAGES CXX OBJCXX)
add_subdirectory(../ios-cpu ios-cpu)

set(REXGLUE_IOS_SOURCE "" CACHE PATH "Patched ReXGlue 0.13.1 source tree")
set(REXGLUE_IOS_LIB_DIR "${REXGLUE_IOS_SOURCE}/out/ios-arm64"
    CACHE PATH "Directory containing the Release iOS runtime libraries")
set(TEKKEN6_BUNDLE_IDENTIFIER "org.tekken6recomp.ios"
    CACHE STRING "Bundle identifier for the local Tekken 6 build")

set(TEKKEN6_APP_ICON_ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/../local/AppIcon.xcassets"
    CACHE PATH "Optional local asset catalog containing AppIcon")
if (IS_DIRECTORY "${TEKKEN6_APP_ICON_ASSETS}/AppIcon.appiconset")
  set(tekken6_icon_info [=[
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

add_executable(tekken6 MACOSX_BUNDLE main.mm game_overlay.mm game_settings.mm guest_hooks.mm
               shader_prebuild.mm ../game_fixes.cpp)
set_target_properties(tekken6 PROPERTIES
  CXX_STANDARD 23 CXX_STANDARD_REQUIRED ON CXX_EXTENSIONS OFF
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
  MACOSX_BUNDLE_GUI_IDENTIFIER "${TEKKEN6_BUNDLE_IDENTIFIER}"
  OBJCXX_STANDARD 23 OBJCXX_STANDARD_REQUIRED ON OBJCXX_EXTENSIONS OFF
  XCODE_ATTRIBUTE_CODE_SIGN_ENTITLEMENTS "${CMAKE_CURRENT_SOURCE_DIR}/App.entitlements"
  BUILD_WITH_INSTALL_RPATH ON INSTALL_RPATH "@executable_path/Frameworks")
target_include_directories(tekken6 PRIVATE
  "${REXGLUE_IOS_SOURCE}/include" "${REXGLUE_SDK}/include" "${TEKKEN6_GENERATED_DIR}"
  "${REXGLUE_IOS_SOURCE}/thirdparty/sdl3/include")
target_compile_definitions(tekken6 PRIVATE REX_PHYSICAL_OFFSET_IN_CODE=1)
target_compile_options(tekken6 PRIVATE -fexperimental-library -fno-char8_t -fobjc-arc)
target_link_libraries(tekken6 PRIVATE tekken6_ios_cpu
  "-framework Foundation" "-framework UIKit" "-framework CoreGraphics")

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
    target_link_libraries(tekken6 PRIVATE "${library}")
  endif ()
endforeach ()

add_library(tekken6_remoteio SHARED remoteio.mm)
set_target_properties(tekken6_remoteio PROPERTIES
  OUTPUT_NAME rexapu-remoteio
  BUILD_WITH_INSTALL_RPATH ON INSTALL_RPATH "@loader_path"
  OBJCXX_STANDARD 23 OBJCXX_STANDARD_REQUIRED ON OBJCXX_EXTENSIONS OFF)
target_include_directories(tekken6_remoteio PRIVATE "${REXGLUE_SDK}/include")
target_compile_options(tekken6_remoteio PRIVATE -fexperimental-library -fno-char8_t -fobjc-arc)
target_link_libraries(tekken6_remoteio PRIVATE
  "${REXGLUE_IOS_LIB_DIR}/librexbase.dylib" objc
  "-framework Foundation" "-framework AVFoundation" "-framework AudioToolbox")
add_dependencies(tekken6 tekken6_remoteio)

set(TEKKEN6_METAL_DRIVER "" CACHE FILEPATH "librexgpu-xenos-metal.dylib built by metal-driver/build-ios.sh")
if (TEKKEN6_METAL_DRIVER)
  if (NOT EXISTS "${TEKKEN6_METAL_DRIVER}")
    message(FATAL_ERROR "Missing Metal driver ${TEKKEN6_METAL_DRIVER}")
  endif ()
  list(APPEND bundled_libraries "${TEKKEN6_METAL_DRIVER}")
endif ()
list(APPEND bundled_libraries "$<TARGET_FILE:tekken6_remoteio>")

set_property(TARGET tekken6 APPEND PROPERTY LINK_DEPENDS "${bundled_libraries}")
add_custom_command(TARGET tekken6 POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_BUNDLE_DIR:tekken6>/Frameworks"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${bundled_libraries}
          "$<TARGET_BUNDLE_DIR:tekken6>/Frameworks"
  VERBATIM)

# The game's shader store, recorded by playing the macOS build (its ~/Library/Caches/
# rexgpu-xenos-metal/shaders/shareable/<TITLEID>.xsh and .metal.xpso). It is shader code from the
# game, so it stays in local/. The app copies it into its cache and builds all of it before start.
set(TEKKEN6_SHADER_STORE "${CMAKE_CURRENT_SOURCE_DIR}/../local/shader-store"
    CACHE PATH "Folder with the recorded shader store to bundle")
file(GLOB shader_store_files CONFIGURE_DEPENDS "${TEKKEN6_SHADER_STORE}/*.xsh"
     "${TEKKEN6_SHADER_STORE}/*.xpso")
if (shader_store_files)
  set_property(TARGET tekken6 APPEND PROPERTY LINK_DEPENDS "${shader_store_files}")
  add_custom_command(TARGET tekken6 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_BUNDLE_DIR:tekken6>/ShaderStore"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${shader_store_files}
            "$<TARGET_BUNDLE_DIR:tekken6>/ShaderStore"
    VERBATIM)
endif ()

if (tekken6_icon_info)
  file(GLOB_RECURSE icon_files CONFIGURE_DEPENDS "${TEKKEN6_APP_ICON_ASSETS}/*")
  set_property(TARGET tekken6 APPEND PROPERTY LINK_DEPENDS "${icon_files}")
  add_custom_command(TARGET tekken6 POST_BUILD
    COMMAND xcrun actool --compile "$<TARGET_BUNDLE_DIR:tekken6>"
            --platform iphoneos --minimum-deployment-target "${CMAKE_OSX_DEPLOYMENT_TARGET}"
            --target-device iphone --target-device ipad --app-icon AppIcon
            --output-partial-info-plist "${CMAKE_CURRENT_BINARY_DIR}/AppIcon-info.plist"
            "${TEKKEN6_APP_ICON_ASSETS}"
    VERBATIM)
endif()
