#ifndef OPENBLOOD_PORT_HITMAN3_HITMAN3__SDL_LAUNCHERMODELSDL_H
#define OPENBLOOD_PORT_HITMAN3_HITMAN3__SDL_LAUNCHERMODELSDL_H

#include "openblood/engine_types.h"
#include <SDL3/SDL.h>

// Renders a 3D rotating model of the Dual Silverballers loaded from the active
// Blood Money PC installation (a folder or ZIP) on the right side of the
// launcher main screen, behind the UI.

void LauncherModelInit(SDL_GPUDevice *pDevice, SDL_GPUTextureFormat SwapchainFormat);
void LauncherModelShutdown();
// Ensures the model for pszGamePath (a PC installation folder or ZIP; 0 or ""
// releases it) is loaded or loading. Pass bSync = true for headless captures.
void LauncherModelEnsureLoaded(const char *pszGamePath, bool bSync);
// A picture of a loadout weapon by its model's group in the weapon library
// (such as "Custom_ShotGun" or "SMG_MP5_01"), from the hideout's scene on a
// clear background: a three-quarter view from a little above, with the
// upgrades in lUpgrades fitted (a mask of 1 << EUpgradeType; custom weapons
// only), turning about the vertical with bTurning. Its width over its height
// goes in *pfAspect and the weapon's length on a scale shared by all the
// weapons in *pfLength: 1 for the longest, (length / longest)^0.6 for the
// others, so short guns stay readable, times the picture's width over the
// weapon's own length. A new picture is drawn by the next
// LauncherModelDrawPictures; until then another of the weapon stands in, or 0
// (also until the model has loaded, or when the data lacks the weapon).
SDL_GPUTexture *LauncherModelWeaponPicture(const char *pszModel, uint64 lUpgrades, bool bTurning, float *pfAspect, float *pfLength);
// Draws the pictures asked for since the last call that are new or turning.
// Call once a frame, with the frame's command buffer, before drawing them.
void LauncherModelDrawPictures(SDL_GPUCommandBuffer *pCommands, float fDeltaSeconds);
// True once the GPU meshes and textures are ready to draw.
bool LauncherModelReady();
// The colour LauncherModelDraw clears to: the launcher's background, White
// Room alabaster until the launcher sets its theme's.
void LauncherModelSetBackground(float r, float g, float b);
// Clears pColorTarget to the background and draws the rotating Dual
// Silverballers with a depth buffer. Call before rendering ImGui with
// SDL_GPU_LOADOP_LOAD.
void LauncherModelDraw(SDL_GPUCommandBuffer *pCommands, SDL_GPUTexture *pColorTarget,
    uint32 lWidth, uint32 lHeight, float fDeltaSeconds, bool bIcon = false);

#endif
