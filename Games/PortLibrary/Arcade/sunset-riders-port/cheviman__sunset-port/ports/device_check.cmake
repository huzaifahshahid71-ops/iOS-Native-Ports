# Name:        device_check.cmake
# Description: the devices' branches on a computer (ports/PLAN.md D): the window ports built with every device macro
#              but the platforms' own and with the touch screen's controls, to compile and run them with no device;
#              included by CMakeLists.txt after the console's targets
# Version:     0.1.0
# Created:     10-12-2026
# Modified:    10-12-2026
# Author:      Sebastian Toyos

if(NOT SSRIDERS_DEVICE_CHECK OR NOT TARGET ssriders_console)
	return()
endif()

set(SSRIDERS_DEVICE_CHECK_DEFINITIONS SSRIDERS_HANDHELD SSRIDERS_TOUCH SSRIDERS_SYSTEM_EXIT SSRIDERS_SCREEN_WIDE
	SSRIDERS_DEVICE_CONTROLS)
# (the console's menus read them too: PUBLIC, for the window over the library)
target_compile_definitions(ssriders_console_game PUBLIC ${SSRIDERS_DEVICE_CHECK_DEFINITIONS})
target_compile_definitions(ssriders PRIVATE SSRIDERS_HANDHELD SSRIDERS_TOUCH)
foreach(target IN ITEMS ssriders ssriders_console)
	target_sources(${target} PRIVATE ${CMAKE_SOURCE_DIR}/ports/sdl/touch.c)
endforeach()
