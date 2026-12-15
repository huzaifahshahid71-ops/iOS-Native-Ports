#ifndef OPENBLOOD_PORT_HITMAN3_HITMAN3__SDL_LAUNCHERARTSDL_H
#define OPENBLOOD_PORT_HITMAN3_HITMAN3__SDL_LAUNCHERARTSDL_H

#include "openblood/engine_types.h"
#include <SDL3/SDL.h>

// The missions' pictures for the Quick Play screen, read from the player's own
// Blood Money PC data in the background (nothing is shipped): each mission's
// loading screen (Scenes/<mission>/Loader_Sequence.ZIP) without its text, that
// is the briefing background with the targets' portraits in colour over it.

enum {
    LAUNCHER_ART_MISSIONS = 16
};

struct SLauncherImage {
    SDL_GPUTexture *pTexture;
    uint32 lWidth;
    uint32 lHeight;
};

void LauncherArtInit(SDL_GPUDevice *pDevice);
void LauncherArtShutdown();
// Loads, or starts loading, the pictures of pszGamePath (a PC installation
// folder or ZIP; 0 or "" releases them). apszFolders[i] is the Scenes folder of
// campaign slot i (such as "M05"), or 0 for none. bSync loads at once, for
// headless captures.
void LauncherArtEnsureLoaded(const char *pszGamePath, const char *const *apszFolders, int32 lCount, bool bSync);
// The 1024x768 picture of campaign slot lSlot, or false while it loads or when
// the data has none.
bool LauncherArtMission(int32 lSlot, SLauncherImage *pImage);

#endif
