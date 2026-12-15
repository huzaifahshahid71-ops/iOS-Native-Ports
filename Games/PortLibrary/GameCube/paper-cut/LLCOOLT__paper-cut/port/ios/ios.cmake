# The iOS app around the ttyd target. Included from CMakeLists.txt when
# CMAKE_SYSTEM_NAME is iOS (toolchain: cmake/toolchains/ios.cmake).
#
# Produces <build>/ttyd-jp.app (or ttyd-us.app, ttyd-eu.app), and with the ttyd_ipa target
# an unsigned <build>/ttyd-jp.ipa for sideloading tools, which sign it with
# the user's Apple ID. No game data and no game artwork go into the bundle.
#
# TTYD_IOS_UNIVERSAL (the released app since 0.7.0): the game is
# ttyd_<jp|us|eu>.framework instead, and the app (<build>/PaperCut.app, target
# ttyd_app) is a small launcher executable (ios_stub.m) that loads the
# version the player plays from its Frameworks folder; this build puts its own
# version's framework there, and tools/port/release.py adds the other two
# builds' frameworks to the US build's app for the one IPA. Its bundle id is
# always the US app's (<prefix>.us), so that install updates in place.

if(TTYD_VERSION STREQUAL "G8ME01")
    set(_ios_suffix us)
elseif(TTYD_VERSION STREQUAL "G8MP01")
    set(_ios_suffix eu)
else()
    set(_ios_suffix jp)
endif()
set(TTYD_IOS_BUNDLE_ID_PREFIX "io.github.ttyd-port" CACHE STRING
    "iOS bundle identifier prefix; .jp, .us or .eu is appended (one app per version)")
if(TTYD_IOS_UNIVERSAL)
    set(TTYD_IOS_BUNDLE_ID "${TTYD_IOS_BUNDLE_ID_PREFIX}.us")
    set(TTYD_IOS_APP_EXE PaperCut)
    set(TTYD_IOS_BUNDLE_TARGET ttyd_app)
else()
    set(TTYD_IOS_BUNDLE_ID "${TTYD_IOS_BUNDLE_ID_PREFIX}.${_ios_suffix}")
    set(TTYD_IOS_APP_EXE ${TTYD_EXE_NAME})
    set(TTYD_IOS_BUNDLE_TARGET ttyd)
endif()
# the name under the icon: Paper Cut, whichever version (the launcher names it)
set(TTYD_IOS_DISPLAY_NAME "Paper Cut" CACHE STRING "The app's name on the Home Screen")
# the release's version: TTYD_PORT_VERSION's leading numbers (0.4.0, or the
# 0.4.0 of 0.4.0-playtest), else 0.4.0
if(TTYD_PORT_VERSION MATCHES "^([0-9]+(\\.[0-9]+)*)")
    set(TTYD_IOS_VERSION "${CMAKE_MATCH_1}")
else()
    set(TTYD_IOS_VERSION "0.4.0")
endif()
# CFBundleVersion, the build of that version: a pre-release's tag number plus 1
# (0.5.0-playtest 1, 0.5.0-rc2 3, at most 9), the release itself 10, so
# AltStore/SideStore offer the release as an update over its pre-releases (the
# same order as the Android versionCode, port/android/app/build.gradle)
if(TTYD_PORT_VERSION MATCHES "^[0-9]+(\\.[0-9]+)*-([0-9A-Za-z.-]+)$")
    set(_ios_tag "${CMAKE_MATCH_2}")
    set(TTYD_IOS_BUILD 1)
    if(_ios_tag MATCHES "([0-9]+)$")
        math(EXPR TTYD_IOS_BUILD "${CMAKE_MATCH_1} + 1")
        if(TTYD_IOS_BUILD GREATER 9)
            set(TTYD_IOS_BUILD 9)
        endif()
    endif()
else()
    set(TTYD_IOS_BUILD 10)
endif()
if(CMAKE_OSX_DEPLOYMENT_TARGET)
    set(TTYD_IOS_DEPLOYMENT_TARGET ${CMAKE_OSX_DEPLOYMENT_TARGET})
else()
    set(TTYD_IOS_DEPLOYMENT_TARGET 14.0)
endif()
if(CMAKE_OSX_SYSROOT MATCHES "[Ss]imulator")
    set(TTYD_IOS_PLATFORM_NAME iPhoneSimulator)
    set(_ios_default_identity "-")
else()
    set(TTYD_IOS_PLATFORM_NAME iPhoneOS)
    set(_ios_default_identity "")
endif()
# Code signing: "-" = ad-hoc (the simulator's default), empty = unsigned (the
# device default: sideloading tools sign the .ipa), or a signing identity
# ("Apple Development: ...") together with TTYD_IOS_PROVISIONING_PROFILE.
set(TTYD_IOS_CODESIGN_IDENTITY "${_ios_default_identity}" CACHE STRING
    "codesign identity for the app: '-' ad-hoc, empty unsigned, or an identity name")
set(TTYD_IOS_PROVISIONING_PROFILE "" CACHE FILEPATH
    "Provisioning profile embedded when signing with an identity (device builds)")

# Objective-C glue (folders, document picker). A library of its own: the
# game's prefix header must not reach Objective-C (its BOOL is not the SDK's).
add_library(ttyd_ios STATIC ${CMAKE_CURRENT_LIST_DIR}/ios_app.m ${CMAKE_CURRENT_LIST_DIR}/ios_work_screen.m)
target_include_directories(ttyd_ios PRIVATE ${CMAKE_SOURCE_DIR}/port/include ${CMAKE_SOURCE_DIR}/extern/aurora/include)
target_compile_options(ttyd_ios PRIVATE -fobjc-arc)
target_link_libraries(ttyd_ios PRIVATE ${AURORA_SDL3_TARGET})
target_link_libraries(ttyd PRIVATE ttyd_ios "-framework Foundation" "-framework UIKit"
    "-framework UniformTypeIdentifiers" "-framework Photos" "-framework CoreText")

if(TTYD_IOS_UNIVERSAL)
    # the game as ttyd_<short>.framework (its entry: ttyd_ios_entry, ios_app.m), and the launcher app around it
    configure_file(${CMAKE_CURRENT_LIST_DIR}/Framework.plist.in ${CMAKE_BINARY_DIR}/ios/Framework.plist @ONLY)
    set_target_properties(ttyd PROPERTIES
        FRAMEWORK TRUE
        OUTPUT_NAME ttyd_${_ios_suffix}
        MACOSX_FRAMEWORK_INFO_PLIST ${CMAKE_BINARY_DIR}/ios/Framework.plist
        MACOSX_FRAMEWORK_IDENTIFIER ${TTYD_IOS_BUNDLE_ID_PREFIX}.game.${_ios_suffix}
        INSTALL_NAME_DIR "@rpath"
        BUILD_WITH_INSTALL_NAME_DIR ON)
    add_executable(ttyd_app ${CMAKE_CURRENT_LIST_DIR}/ios_stub.m)
    target_compile_options(ttyd_app PRIVATE -fobjc-arc)
    target_link_libraries(ttyd_app PRIVATE "-framework Foundation")
    add_dependencies(ttyd_app ttyd)
    set_target_properties(ttyd_app PROPERTIES OUTPUT_NAME ${TTYD_IOS_APP_EXE})
    set(_ios_bundle ttyd_app)
else()
    set(_ios_bundle ttyd)
endif()

# Icons: Paper Cut's logo (port/assets/icon/ios, made by tools/port/make_icons.py
# from shapes, no game art).
set(_ios_icon_dir ${CMAKE_SOURCE_DIR}/port/assets/icon/ios)
set(_ios_icons
    ${_ios_icon_dir}/AppIcon60x60@2x.png
    ${_ios_icon_dir}/AppIcon60x60@3x.png
    ${_ios_icon_dir}/AppIcon76x76@2x~ipad.png
    ${_ios_icon_dir}/AppIcon83.5x83.5@2x~ipad.png)
# The start's data screen (ios_work_screen.m): the logo and the launcher's font, files of the bundle (no disc)
configure_file(${CMAKE_SOURCE_DIR}/port/assets/icon/papercut-256.png ${CMAKE_BINARY_DIR}/ios/start_screen_logo.png COPYONLY)
list(APPEND _ios_icons ${CMAKE_BINARY_DIR}/ios/start_screen_logo.png
    ${CMAKE_SOURCE_DIR}/port/assets/fonts/Fredoka-Bold.ttf ${CMAKE_SOURCE_DIR}/port/assets/fonts/Fredoka-Medium.ttf)
target_sources(${_ios_bundle} PRIVATE ${_ios_icons})
# The bundle is signed after the link (below): a changed icon must relink, or
# the copied resource breaks the existing signature.
set_property(TARGET ${_ios_bundle} APPEND PROPERTY LINK_DEPENDS ${_ios_icons})

# The app's page in the Settings app (the widescreen switch).
set(_ios_settings ${CMAKE_CURRENT_LIST_DIR}/Settings.bundle/Root.plist)
target_sources(${_ios_bundle} PRIVATE ${_ios_settings})
set_source_files_properties(${_ios_settings} PROPERTIES MACOSX_PACKAGE_LOCATION Settings.bundle)
set_property(TARGET ${_ios_bundle} APPEND PROPERTY LINK_DEPENDS ${_ios_settings})

configure_file(${CMAKE_CURRENT_LIST_DIR}/Info.plist.in ${CMAKE_BINARY_DIR}/ios/Info.plist @ONLY)
# iOS bundles are flat: the executable, Info.plist and RESOURCE files sit at
# the bundle's top level.
set_target_properties(${_ios_bundle} PROPERTIES
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_INFO_PLIST ${CMAKE_BINARY_DIR}/ios/Info.plist
    RESOURCE "${_ios_icons}"
    XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER ${TTYD_IOS_BUNDLE_ID})

if(TTYD_IOS_UNIVERSAL)
    # this build's framework into the app's Frameworks folder (after both are built, before the signing)
    add_custom_command(TARGET ttyd_app POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E rm -rf "$<TARGET_BUNDLE_DIR:ttyd_app>/Frameworks/ttyd_${_ios_suffix}.framework"
        COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_BUNDLE_DIR:ttyd_app>/Frameworks"
        COMMAND ${CMAKE_COMMAND} -E copy_directory "$<TARGET_BUNDLE_DIR:ttyd>"
            "$<TARGET_BUNDLE_DIR:ttyd_app>/Frameworks/ttyd_${_ios_suffix}.framework"
        COMMAND ${CMAKE_COMMAND} -E rm -f
            "$<TARGET_BUNDLE_DIR:ttyd_app>/Frameworks/ttyd_${_ios_suffix}.framework/ttyd_${_ios_suffix}.tbd"
        VERBATIM
        COMMENT "Embedding ttyd_${_ios_suffix}.framework")
endif()

if(NOT TTYD_IOS_CODESIGN_IDENTITY STREQUAL "")
    add_custom_command(TARGET ${_ios_bundle} POST_BUILD
        COMMAND sh ${CMAKE_CURRENT_LIST_DIR}/codesign.sh "$<TARGET_BUNDLE_DIR:${_ios_bundle}>"
            "${TTYD_IOS_CODESIGN_IDENTITY}" "${TTYD_IOS_PROVISIONING_PROFILE}"
        VERBATIM
        COMMENT "Signing $<TARGET_BUNDLE_DIR_NAME:${_ios_bundle}>")
endif()

# ttyd_ipa: <build>/<exe>.ipa (Payload/<exe>.app, zipped) for AltStore,
# SideStore, Sideloadly and the like (the universal build's: its own version's
# framework only; release.py makes the one with all three).
set(_ipa_dir ${CMAKE_BINARY_DIR}/ipa)
add_custom_target(ttyd_ipa
    COMMAND ${CMAKE_COMMAND} -E rm -rf ${_ipa_dir}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${_ipa_dir}/Payload
    COMMAND ${CMAKE_COMMAND} -E copy_directory "$<TARGET_BUNDLE_DIR:${_ios_bundle}>"
        "${_ipa_dir}/Payload/$<TARGET_BUNDLE_DIR_NAME:${_ios_bundle}>"
    COMMAND ${CMAKE_COMMAND} -E rm -f ${CMAKE_BINARY_DIR}/${TTYD_EXE_NAME}.ipa
    COMMAND ${CMAKE_COMMAND} -E chdir ${_ipa_dir}
        ${CMAKE_COMMAND} -E tar cf ${CMAKE_BINARY_DIR}/${TTYD_EXE_NAME}.ipa --format=zip Payload
    DEPENDS ${_ios_bundle}
    VERBATIM
    COMMENT "Packaging ${TTYD_EXE_NAME}.ipa")
