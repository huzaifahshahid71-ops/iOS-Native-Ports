#ifndef OPENBLOOD_PORT_HITMAN3_GUI__SDL_PCHUDSDL_H
#define OPENBLOOD_PORT_HITMAN3_GUI__SDL_PCHUDSDL_H

class ZCAMERA;

// The PC version's HUD size (pc_hud_size; docs/guide/enhancements.md#pc-hud-size).
// The PC draws ZOSD's HUD in window pixels: its element positions come from the
// window's width and height (ZOSD::InitElementPositions, PC 0x660c00) and a
// texture or font pixel is one window pixel, so at 1024 x 768 the HUD is half the
// size the PS2's 512 x 448 picture gives it. With the setting the port lays the
// HUD out the same way: ZOSD places its elements in a "screen" as many units wide
// and high as the HUD area has window pixels (PortPcHudResolution), and the HUD
// camera's projection is scaled so that one unit is one window pixel
// (PortPcHudCameraScale, applied in ZCameraViewEntrySDL::UpdateMatrices).

// True while the HUD is drawn at the PC's size.
bool PortPcHudSize();
// The size ZOSD places its elements in: the HUD area in window pixels with the
// setting, the game's 512 x 448 without it.
void PortPcHudResolution(float *pfWidth, float *pfHeight);
// A position in the game's logical screen (512 x 448, the main camera's
// viewport, the security camera's overlay) in the HUD's units.
void PortPcHudFromLogical(float *pfX, float *pfY);
// ZOSD::InitElementPositions placed the elements for this size.
void PortPcHudPlaced(float fWidth, float fHeight);
// True when the HUD's size is no longer the one the elements were placed for;
// gives the old size and records the new.
bool PortPcHudPlacedFor(float fWidth, float fHeight, float *pfOldWidth, float *pfOldHeight);
// The HUD camera (ZOSD's OsdCamera), registered by ZOSD every frame.
void PortPcHudSetCamera(const ZCAMERA *pCamera);
// For the HUD camera with the setting on: the HUD area's left edge in logical
// screen pixels and the logical pixels per HUD unit across and down, so its
// projection can be scaled about the screen's top left. False otherwise.
bool PortPcHudCameraScale(const ZCAMERA *pCamera, float *pfLeft, float *pfScaleX, float *pfScaleY);
// For the XML menu cameras (MenuCam, DialogCam, TRCCam, and BackgroundCam
// under a 2D background) with pc_hud_size on: the logical-to-window-pixel
// scale so 2D menus draw at 1:1 PC pixel size centred in the picture instead
// of stretched across the whole window. Skipped while the top window shows 3D
// items (the inventory and the weapon and upgrade screens).
bool PortPcMenuCameraScale(const ZCAMERA *pCamera, float *pfScaleX, float *pfScaleY);
// The scale PortPcMenuCameraScale gives the menus' camera (MenuCam) now, for a
// menu element that places itself in window pixels (the credits). False while
// the menus are drawn at the game's size.
bool PortPcMenuScale(float *pfScaleX, float *pfScaleY);

#endif
