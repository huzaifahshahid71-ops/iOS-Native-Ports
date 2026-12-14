# SDL3::SDL3 for reG2's find_package(SDL3 CONFIG) on iOS: the flat SDL3.framework that ios-build-deps.sh copies to
# build/ios-deps/<platform>/Frameworks (SDL's own package files assume a versioned macOS framework there).
get_filename_component(_tp_frameworks "${CMAKE_CURRENT_LIST_DIR}/../../build/ios-deps/${TP_IOS_PLATFORM}/Frameworks" ABSOLUTE)
if(NOT EXISTS "${_tp_frameworks}/SDL3.framework/SDL3")
    set(SDL3_FOUND FALSE)
    set(SDL3_NOT_FOUND_MESSAGE "no ${_tp_frameworks}/SDL3.framework: run scripts/ios-build-deps.sh ${TP_IOS_PLATFORM}")
    return()
endif()
if(NOT TARGET SDL3::SDL3)
    add_library(SDL3::SDL3 SHARED IMPORTED)
    set_target_properties(SDL3::SDL3 PROPERTIES
        IMPORTED_LOCATION "${_tp_frameworks}/SDL3.framework/SDL3"
        IMPORTED_SONAME "@rpath/SDL3.framework/SDL3"
        INTERFACE_COMPILE_OPTIONS "-F${_tp_frameworks}"
        INTERFACE_LINK_OPTIONS "-F${_tp_frameworks}")
endif()
set(SDL3_FOUND TRUE)
set(SDL3_VERSION 3.4.18)
