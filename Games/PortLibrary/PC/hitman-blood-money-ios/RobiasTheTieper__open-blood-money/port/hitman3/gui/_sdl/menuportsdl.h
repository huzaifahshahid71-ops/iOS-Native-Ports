#ifndef OPENBLOOD_PORT_HITMAN3_GUI__SDL_MENUPORTSDL_H
#define OPENBLOOD_PORT_HITMAN3_GUI__SDL_MENUPORTSDL_H

#include "openblood/engine_types.h"

class ZWINDOWS;
class ZLevelLinking;
class ZHM3InventoryMenu;

// The PC version's weapon quick keys (weaponhotkeyssdl.cpp, guioverridesdl.cpp):
// the quick key tapped this frame, 0 (melee) to 6 (coin), or 7. Its cheat menu
// is the built-in cheats mod (port/builtin_mods/cheats), which hears of the
// game's cheat action through the mods' "cheat_menu" event.
int32 PortWeaponCycle();
void PortWeaponQuickKey(int32 lCategory);
void PortAddCoin(ZHM3InventoryMenu *pMenu);

// The boot menu's TVSettings window is skipped (navigatorsoverridesdl.cpp).
bool SkipTVSettings(const char *pszWindowName);
// The keyboard configuration's Default.
void PortResetButtons(ZLevelLinking *pLevelLinking);
// The keyboard configuration took a key from a row (pc_mouse,
// pcmouseoverridesdl.cpp): the profile remembers it for ReassignButtons.
void PortMarkButtonUnbound(ZLevelLinking *pLevelLinking, int32 lRow, int32 iDevice, int32 iControl);
// Takes a device's control from the actions of a row of the keyboard configuration.
void PortUnbindButton(int32 lRow, int32 iDevice, int32 iControl);
// The keyboard configuration's list (ZMenuElements' private GetListDataInterface,
// navigatorsoverridesdl.cpp).
class ZButtonConfigurationList;
ZButtonConfigurationList *PortButtonConfigurationList();
// The menus that show 3D items: the inventory and the weapon and upgrade screens
// (pchudsdl.cpp).
bool PortMenuShows3DItems(const char *pszWindowName);
// The menu mouse: the geom under a position in screen pixels.
REF PortMouseHit(ZWINDOWS *pWindows, const float *v2MousePos);
// The PC version's MouseColiOnHiddenObjects (pc_mouse, pcmouseoverridesdl.cpp):
// whether an element's button is hit through its hidden pieces, and whether
// any element of the loaded menus asks for it.
class IGUIElement;
bool PortElementMouseColiOnHidden(const IGUIElement *pElement);
bool PortAnyMouseColiOnHidden();

// OUT-OF-AMMO HOT-SWAP: starts the wait (OutOfAmmoHotSwapDelay) after which the
// inventory opens, unless one is running (guioverridesdl.cpp).
void PortRequestAmmoInventory();

#endif
