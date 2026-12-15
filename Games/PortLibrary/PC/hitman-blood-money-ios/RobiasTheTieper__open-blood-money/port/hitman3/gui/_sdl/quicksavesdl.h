#ifndef OPENBLOOD_PORT_HITMAN3_GUI_SDL_QUICKSAVESDL_H
#define OPENBLOOD_PORT_HITMAN3_GUI_SDL_QUICKSAVESDL_H

#include "openblood/engine_types.h"

// Quick save and quick load (always enabled; bind keys under Settings -> Buttons).
// Called once a frame before the engine's main loop; returns true when a load
// has started, which replaces that frame's update.
bool QuickSaveFrame();
// A quick save or load asked for by a Lua mod (obm.save), done at the start of
// the next frame as the hotkeys are.
void QuickSaveRequest(bool bLoad);
// Gameplay in a mission where the pause menu would allow a save.
bool QuickSaveAllowed();
void QuickSaveRequestSlot(int32 lSlot, bool bLoad, const char *pszName);

#endif
