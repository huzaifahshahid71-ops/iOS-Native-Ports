#ifndef OPENBLOOD_PORT_HITMAN3_GUI__SDL_MENUMOUSESDL_H
#define OPENBLOOD_PORT_HITMAN3_GUI__SDL_MENUMOUSESDL_H

#include "openblood/engine_types.h"

class ZWINDOWS;
union SDL_Event;

// The PC version's mouse-driven menus (Settings().bMenuMouse): while a menu
// is open the cursor is free, pointing at an entry focuses it, the left button
// selects, the right button goes back and the wheel moves up and down.

// True while a menu (or, with pc_mouse, the pause map) is open and the setting
// is on; the mouse is then not captured for gameplay.
bool MenuMouseWanted();

// Once per game frame, before the engine's update. bWheelUp and bWheelDown are
// the wheel notches since the last frame.
void MenuMouseFrame(bool bWheelUp, bool bWheelDown);
// Physical keyboard typing support for the EnterProfileNameMenu virtual keyboard.
bool MenuTextInputActive();
bool MenuTextInputHandleEvent(const SDL_Event &Event);
void MenuTextInputFrame();
// Clears cached ZWINDOWS pointers when a scene unloads or is pushed.
void MenuMouseSceneUnload();

// The free cursor of the menu mouse, for the PC version's mouse in the pause
// map and the weapon details (pc_mouse). The position is in logical screen
// pixels (512 x 448, beyond 0 and 512 in widescreen) and false outside the
// picture or while no menu has the mouse.
bool MenuMousePosition(float *pfX, float *pfY);
// Moves the cursor to a logical position (the PC map centres it).
void MenuMouseWarp(float fX, float fY);
// This frame's wheel notch while the menu mouse is active: 1 up, -1 down, or 0.
int32 MenuMouseWheel();
// Whether the left or middle button is held while the menu mouse is active.
bool MenuMouseLeftHeld();
bool MenuMouseMiddleHeld();
// Counts the menu mouse's frames, so a menu can tell it ran in the last one.
uint32 MenuMouseFrameCount();

// The pause map with the PC version's mouse (pc_mouse, ingamemapoverridesdl.cpp):
// the map's window system while it is open in keyboard and mouse play, else 0,
// and whether the cursor is over the map itself, where the map draws its own
// pan cursor and the buttons go to the map (ZW_LBUTTON, ZW_RBUTTON).
ZWINDOWS *PortMapMouseWindows();
bool PortMapMouseInside();
void PortMapMouseReset();

// OPENBLOOD_TRACE_PCMOUSE=1: log what the PC version's mouse does (pcmouseoverridesdl.cpp).
bool PcMouseTrace();

#endif
