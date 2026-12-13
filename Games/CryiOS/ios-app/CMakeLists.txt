cmake_minimum_required(VERSION 3.25)

project(crysis3_ios LANGUAGES CXX OBJCXX)
add_subdirectory(../ios-cpu ios-cpu)

set(REXGLUE_IOS_SOURCE "" CACHE PATH "Patched ReXGlue 0.13.1 source tree")
set(REXGLUE_IOS_LIB_DIR "${REXGLUE_IOS_SOURCE}/out/ios-arm64"
    CACHE PATH "Directory containing the Release iOS runtime libraries")
set(CRYSIS3_BUNDLE_IDENTIFIER "org.crysis3recomp.ios"
    CACHE STRING "Bundle identifier for the local Crysis 3 build")

set(CRYSIS3_APP_ICON_ASSETS "${CMAKE_CURRENT_SOURCE_DIR}/../local/AppIcon.xcassets"
    CACHE PATH "Optional local asset catalog containing AppIcon")
if (IS_DIRECTORY "${CRYSIS3_APP_ICON_ASSETS}/AppIcon.appiconset")
  set(crysis3_icon_info [=[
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

add_executable(crysis3 MACOSX_BUNDLE main.mm game_overlay.mm game_settings.mm guest_hooks.mm)
set_target_properties(crysis3 PROPERTIES
  MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/Info.plist.in"
  MACOSX_BUNDLE_GUI_IDENTIFIER "${CRYSIS3_BUNDLE_IDENTIFIER}"
  OBJCXX_STANDARD 23 OBJCXX_STANDARD_REQUIRED ON OBJCXX_EXTENSIONS OFF
  XCODE_ATTRIBUTE_CODE_SIGN_ENTITLEMENTS "${CMAKE_CURRENT_SOURCE_DIR}/Crysis3.entitlements"
  BUILD_WITH_INSTALL_RPATH ON INSTALL_RPATH "@executable_path/Frameworks")
target_include_directories(crysis3 PRIVATE
  "${REXGLUE_IOS_SOURCE}/include" "${REXGLUE_SDK}/include" "${CRYSIS3_GENERATED_DIR}"
  "${REXGLUE_IOS_SOURCE}/thirdparty/sdl3/include")
target_compile_definitions(crysis3 PRIVATE REX_PHYSICAL_OFFSET_IN_CODE=1)
target_compile_options(crysis3 PRIVATE -fexperimental-library -fno-char8_t -fobjc-arc)
target_link_libraries(crysis3 PRIVATE crysis3_ios_cpu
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
    target_link_libraries(crysis3 PRIVATE "${library}")
  endif ()
endforeach ()

add_library(crysis3_remoteio SHARED remoteio.mm)
set_target_properties(crysis3_remoteio PROPERTIES
  OUTPUT_NAME rexapu-remoteio
  BUILD_WITH_INSTALL_RPATH ON INSTALL_RPATH "@loader_path"
  OBJCXX_STANDARD 23 OBJCXX_STANDARD_REQUIRED ON OBJCXX_EXTENSIONS OFF)
target_include_directories(crysis3_remoteio PRIVATE "${REXGLUE_SDK}/include")
target_compile_options(crysis3_remoteio PRIVATE -fexperimental-library -fno-char8_t -fobjc-arc)
target_link_libraries(crysis3_remoteio PRIVATE
  "${REXGLUE_IOS_LIB_DIR}/librexbase.dylib" objc
  "-framework Foundation" "-framework AVFoundation" "-framework AudioToolbox")
add_dependencies(crysis3 crysis3_remoteio)
list(APPEND bundled_libraries "$<TARGET_FILE:crysis3_remoteio>")

set(CRYSIS3_METAL_DRIVER "" CACHE FILEPATH "librexgpu-xenos-metal.dylib built by metal-driver/build-ios.sh")
if (CRYSIS3_METAL_DRIVER)
  if (NOT EXISTS "${CRYSIS3_METAL_DRIVER}")
    message(FATAL_ERROR "Missing Metal driver ${CRYSIS3_METAL_DRIVER}")
  endif ()
  list(APPEND bundled_libraries "${CRYSIS3_METAL_DRIVER}")
endif ()

set_property(TARGET crysis3 APPEND PROPERTY LINK_DEPENDS "${bundled_libraries}")
add_custom_command(TARGET crysis3 POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_BUNDLE_DIR:crysis3>/Frameworks"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${bundled_libraries}
          "$<TARGET_BUNDLE_DIR:crysis3>/Frameworks"
  VERBATIM)

if (crysis3_icon_info)
  file(GLOB_RECURSE icon_files CONFIGURE_DEPENDS "${CRYSIS3_APP_ICON_ASSETS}/*")
  set_property(TARGET crysis3 APPEND PROPERTY LINK_DEPENDS "${icon_files}")
  add_custom_command(TARGET crysis3 POST_BUILD
    COMMAND xcrun actool --compile "$<TARGET_BUNDLE_DIR:crysis3>"
            --platform iphoneos --minimum-deployment-target "${CMAKE_OSX_DEPLOYMENT_TARGET}"
            --target-device iphone --target-device ipad --app-icon AppIcon
            --output-partial-info-plist "${CMAKE_CURRENT_BINARY_DIR}/AppIcon-info.plist"
            "${CRYSIS3_APP_ICON_ASSETS}"
    VERBATIM)
endif()
