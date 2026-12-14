#ifndef OPENBLOOD_PORT_HITMAN3_GUI__SDL_HUDSTYLESDL_H
#define OPENBLOOD_PORT_HITMAN3_GUI__SDL_HUDSTYLESDL_H

#include "openblood/engine_types.h"
#include "imgui.h"

// The look of the HUD elements the port draws over the game (the Reprisal
// features, the cheat menu, the rating), after Feral's Hitman: Blood Money -
// Reprisal: condensed capitals, black bands ruled in red, yellow values and
// its map icons. Everything is sized from the picture, so it scales with the
// window as the game's own HUD does.

enum {
    HUD_WHITE = 0xf2eee6,
    HUD_MUTED = 0x9e9890,
    HUD_RED = 0xc81822,
    // Targets: a brighter red that holds on the minimap's teal.
    HUD_TARGET = 0xf04040,
    HUD_YELLOW = 0xeeca4c,
    HUD_AMBER = 0xf09a28,
    HUD_BLUE = 0x3c82f0,
    HUD_GREEN = 0x40c878,
    HUD_BLACK = 0x060607
};

// The game's picture in ImGui's coordinates (window points), the bars left
// out; fScale is its height over the PS2's 448 lines.
struct SHudPicture {
    float fX;
    float fY;
    float fWidth;
    float fHeight;
    float fScale;
};

void HudGetPicture(SHudPicture *pPicture);
// Whether the game drew its own HUD in the last frames (ZOSD calls
// PortGameHudDrawn outside cutscenes), 47 is in the scene and the game is not
// paused: when the port's and the mods' HUD additions may show.
bool HudGameHudShown();
// Logical screen pixels (512 x 448, past 0 and 512 in widescreen) to ImGui.
ImVec2 HudLogicalToScreen(const SHudPicture &Picture, float fX, float fY);

ImU32 HudColor(uint32 lRgb, float fAlpha);
ImFont *HudCondensed();
ImFont *HudBody();
// Reprisal's lettering: Barlow Condensed Bold, which HudText and HudTextSize
// draw and measure at nine tenths of its width.
ImFont *HudHeavy();
ImVec2 HudTextSize(ImFont *pFont, float fSize, const char *pszText);
void HudText(ImDrawList *pList, ImFont *pFont, float fSize, const ImVec2 &Position, ImU32 lColor, const char *pszText);

// A black band between two red rules, Reprisal's header.
void HudBand(ImDrawList *pList, const ImVec2 &Min, const ImVec2 &Max, float fRule, float fAlpha);

// Reprisal's map icons, centred on Centre with half-size fSize.
void HudIconPointOfInterest(ImDrawList *pList, const ImVec2 &Centre, float fSize, float fAlpha);
void HudIconExit(ImDrawList *pList, const ImVec2 &Centre, float fSize, float fAlpha);
void HudIconTarget(ImDrawList *pList, const ImVec2 &Centre, float fSize, float fAlpha);
// A person's dot with a wedge pointing the way they face (fAngle in radians,
// clockwise from up on screen).
void HudIconPerson(ImDrawList *pList, const ImVec2 &Centre, float fSize, uint32 lRgb, float fAngle, bool bHollow, float fAlpha);
// 47: a white ring with a pointer.
void HudIconHitman(ImDrawList *pList, const ImVec2 &Centre, float fSize, float fAngle, float fAlpha);
// The status glyphs under the minimap: suspicion (!), trespassing (a barred
// circle) and health (+).
void HudGlyphAlert(ImDrawList *pList, const ImVec2 &Centre, float fSize, ImU32 lColor);
void HudGlyphTrespass(ImDrawList *pList, const ImVec2 &Centre, float fSize, ImU32 lColor);
void HudGlyphHealth(ImDrawList *pList, const ImVec2 &Centre, float fSize, ImU32 lColor);

#endif
