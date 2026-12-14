// Sticker Star on the launcher's stage (launcher_kersti.cpp), as Paper Mario 64's partners join the cast and Super
// Paper Mario's Pixls fly in (launcher_pixls.h): with the player's own Sticker Star linked, Kersti floats by the
// cast, her model, textures and hover the linked game's own, posed on a thread of its own from the dump (port/include/
// port/ctr_cgfx.h) and kept for the run; and while it is linked, a few of the game's own stickers stay stuck on the
// proscenium's sides (pressed on with a peel when linked there, peeled off when unlinked). Nothing of the game is written anywhere; without a link, or with
// one that can't be read, neither shows. PORT_STICKER_STAR 0: both do nothing.
#pragma once

#include <imgui.h>

// After the Pixls (launcherPopupFront): the cast's faces (faceMin[i]..faceMax[i]), their height h, the time, whether
// the cast is all up, and the launcher's scale. Kersti by the cast's right end, below the page's cards.
void launcherKerstiDraw(ImDrawList* dl, const ImVec2* faceMin, const ImVec2* faceMax, int faces, float h, float time,
                        bool castUp, float scale);

// Each launcher frame (launcherPopupFront): the stickers on the stage while Sticker Star is linked, behind the pages;
// they never take a press.
void launcherSsPeelFrame(float time, float scale);
