# The iOS app: H3Recomp as an app bundle, with SDL3 and the frameworks it
# needs. Included from H3Recomp/CMakeLists.txt when cross-compiling for iOS
# (ios/build.sh sets everything up).

set(H3_IOS_BUNDLE_ID "com.devz.halo3" CACHE STRING "Bundle identifier")
set(H3_IOS_VERSION "0.1.0" CACHE STRING "CFBundleShortVersionString")
set(H3_IOS_BUILD "1" CACHE STRING "CFBundleVersion (bump for every install)")
set(H3_SDL3_DIR "" CACHE PATH "Static SDL3 for iOS (include/SDL3, lib/libSDL3.a)")

if (NOT EXISTS "${H3_SDL3_DIR}/lib/libSDL3.a")
    message(FATAL_ERROR "Set H3_SDL3_DIR to a static iOS SDL3 build")
endif()
add_library(SDL3::SDL3 STATIC IMPORTED)
set_target_properties(SDL3::SDL3 PROPERTIES
    IMPORTED_LOCATION "${H3_SDL3_DIR}/lib/libSDL3.a"
    INTERFACE_INCLUDE_DIRECTORIES "${H3_SDL3_DIR}/include")

target_compile_definitions(H3Recomp PRIVATE H3_IOS=1)
target_sources(H3Recomp PRIVATE ios/ios_app.mm
    # The on-screen gamepad: MC360/MW2's overlay (XeniOS's, BSD license).
    ios/touch/touch_controls_ios.mm ios/touch/touch_layout.cpp ios/touch/touch_input_resolver.cpp)
target_compile_options(H3Recomp PRIVATE "$<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>")

set(H3_IOS_FRAMEWORKS UIKit Foundation CoreFoundation Metal QuartzCore CoreGraphics CoreText ImageIO
    GameController AVFoundation AudioToolbox CoreAudio CoreHaptics CoreMotion CoreBluetooth
    UniformTypeIdentifiers CoreVideo CoreMedia Security UserNotifications)
foreach(framework ${H3_IOS_FRAMEWORKS})
    target_link_libraries(H3Recomp PRIVATE "-framework ${framework}")
endforeach()

# H3_IOS_ICON: a square image for the home screen icon. Game art isn't part of
# the repository, so the icon is opt-in and stays outside it.
set(H3_IOS_ICON "" CACHE FILEPATH "Square image for the app icon (optional, kept outside the repository)")
set(H3_IOS_ICON_PLIST "")
if (H3_IOS_ICON)
    set(icon_dir "${CMAKE_BINARY_DIR}/icon")
    file(MAKE_DIRECTORY "${icon_dir}")
    set(icon_files "")
    foreach(icon AppIcon60x60@2x:120 AppIcon60x60@3x:180 AppIcon76x76@2x~ipad:152 AppIcon83.5x83.5@2x~ipad:167)
        string(REPLACE ":" ";" icon "${icon}")
        list(GET icon 0 icon_name)
        list(GET icon 1 icon_size)
        add_custom_command(OUTPUT "${icon_dir}/${icon_name}.png"
            COMMAND sips -s format png -z ${icon_size} ${icon_size} "${H3_IOS_ICON}" --out "${icon_dir}/${icon_name}.png" >/dev/null
            DEPENDS "${H3_IOS_ICON}")
        list(APPEND icon_files "${icon_dir}/${icon_name}.png")
    endforeach()
    add_custom_target(H3Recomp_icon DEPENDS ${icon_files})
    add_dependencies(H3Recomp H3Recomp_icon)
    add_custom_command(TARGET H3Recomp POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy ${icon_files} "$<TARGET_BUNDLE_DIR:H3Recomp>/")
    set(H3_IOS_ICON_PLIST "<key>CFBundleIcons</key><dict><key>CFBundlePrimaryIcon</key><dict><key>CFBundleIconFiles</key><array><string>AppIcon60x60</string></array></dict></dict><key>CFBundleIcons~ipad</key><dict><key>CFBundlePrimaryIcon</key><dict><key>CFBundleIconFiles</key><array><string>AppIcon60x60</string><string>AppIcon76x76</string><string>AppIcon83.5x83.5</string></array></dict></dict>")
endif()

set_target_properties(H3Recomp PROPERTIES
    MACOSX_BUNDLE TRUE
    OUTPUT_NAME Halo3
    MACOSX_BUNDLE_INFO_PLIST "${PROJECT_SOURCE_DIR}/ios/Info.plist.in"
    MACOSX_BUNDLE_GUI_IDENTIFIER "${H3_IOS_BUNDLE_ID}")
