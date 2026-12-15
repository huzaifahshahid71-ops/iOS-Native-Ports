# The iOS bridges: small one-time updates of the old one-version apps, Paper Cut (JP) and (EU) (bundle ids
# <prefix>.jp and <prefix>.eu), which since 0.7.0 are one app (<prefix>.us). Installed over the old app (same bundle
# id, a higher build number), a bridge keeps its Documents and packs the Saves folder into one move file
# (port/include/port/app_data_core.h: every file with its SHA-256), offered through the share sheet (Save to
# Files, AirDrop); the universal app imports it (Settings > Saves > Move from an older Paper Cut). Nothing in the
# old app's folder is changed. No game code: a small UIKit app.
#   cmake -S port/ios/bridge -B build-bridge-jp -G Ninja --toolchain cmake/toolchains/ios.cmake -DBRIDGE_FROM=jp
#         -DTTYD_PORT_VERSION=0.7.0
#   ninja -C build-bridge-jp bridge_ipa
cmake_minimum_required(VERSION 3.25)
project(papercut_bridge C CXX OBJC OBJCXX)
set(CMAKE_CXX_STANDARD 17)
set(ROOT ${CMAKE_CURRENT_LIST_DIR}/../../..)
set(BRIDGE_FROM jp CACHE STRING "jp or eu")
set(TTYD_PORT_VERSION "" CACHE STRING "The release (0.7.0, 0.7.0-playtest-5)")
# the same prefix as the game's apps (port/ios/ios.cmake), so the bridge installs over the old app
set(TTYD_IOS_BUNDLE_ID_PREFIX "io.github.ttyd-port" CACHE STRING "iOS bundle identifier prefix")
string(TOUPPER ${BRIDGE_FROM} BRIDGE_FROM_UP)
set(BRIDGE_BUNDLE_ID ${TTYD_IOS_BUNDLE_ID_PREFIX}.${BRIDGE_FROM})
# the version and build number as the game's (port/ios/ios.cmake): above every one-version app's
if(TTYD_PORT_VERSION MATCHES "^([0-9]+(\\.[0-9]+)*)")
    set(BRIDGE_VERSION "${CMAKE_MATCH_1}")
else()
    set(BRIDGE_VERSION "0.7.0")
endif()
if(TTYD_PORT_VERSION MATCHES "^[0-9]+(\\.[0-9]+)*-([0-9A-Za-z.-]+)$")
    set(_tag "${CMAKE_MATCH_2}")
    set(BRIDGE_BUILD 1)
    if(_tag MATCHES "([0-9]+)$")
        math(EXPR BRIDGE_BUILD "${CMAKE_MATCH_1} + 1")
        if(BRIDGE_BUILD GREATER 9)
            set(BRIDGE_BUILD 9)
        endif()
    endif()
else()
    set(BRIDGE_BUILD 10)
endif()

set(_icons ${ROOT}/port/assets/icon/ios/AppIcon60x60@2x.png ${ROOT}/port/assets/icon/ios/AppIcon60x60@3x.png
    ${ROOT}/port/assets/icon/ios/AppIcon76x76@2x~ipad.png ${ROOT}/port/assets/icon/ios/AppIcon83.5x83.5@2x~ipad.png)
add_executable(bridge MACOSX_BUNDLE bridge.mm ${ROOT}/port/settings/features/app_data_core.cpp ${_icons})
target_include_directories(bridge PRIVATE ${ROOT}/port/include)
target_compile_options(bridge PRIVATE $<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>)
target_link_libraries(bridge PRIVATE "-framework Foundation" "-framework UIKit" z)
configure_file(${CMAKE_CURRENT_LIST_DIR}/Info.plist.in ${CMAKE_BINARY_DIR}/Info.plist @ONLY)
set_target_properties(bridge PROPERTIES
    OUTPUT_NAME PaperCutMove
    MACOSX_BUNDLE_INFO_PLIST ${CMAKE_BINARY_DIR}/Info.plist
    RESOURCE "${_icons}")

set(_ipa ${CMAKE_BINARY_DIR}/ipa)
add_custom_target(bridge_ipa
    COMMAND ${CMAKE_COMMAND} -E rm -rf ${_ipa}
    COMMAND ${CMAKE_COMMAND} -E make_directory ${_ipa}/Payload
    COMMAND ${CMAKE_COMMAND} -E copy_directory "$<TARGET_BUNDLE_DIR:bridge>" "${_ipa}/Payload/$<TARGET_BUNDLE_DIR_NAME:bridge>"
    COMMAND ${CMAKE_COMMAND} -E chdir ${_ipa} ${CMAKE_COMMAND} -E tar cf ${CMAKE_BINARY_DIR}/bridge-${BRIDGE_FROM}.ipa
        --format=zip Payload
    DEPENDS bridge
    VERBATIM)
