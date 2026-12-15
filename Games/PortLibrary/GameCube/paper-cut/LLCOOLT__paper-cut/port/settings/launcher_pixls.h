// Super Paper Mario's Pixls on the launcher's stage (launcher_pixls.cpp): with the player's Super Paper Mario
// linked and its Pixls switched on, all twelve fly in together as the stage comes up and settle by the cast (Tippi by
// Mario's face), each its own model from the linked disc playing its own animations (posed on the
// CPU: port/include/port/spm_stage.h). Read off the main thread once the cast is up; none without the link.
#pragma once

#include <imgui.h>

// After the cast is drawn (launcherPopupFront): the faces' rectangles (faceMin[i]..faceMax[i], 0 Mario), the
// faces' height h, the time, whether the cast is all up, and the launcher's scale.
void launcherPixlsDraw(ImDrawList* dl, const ImVec2* faceMin, const ImVec2* faceMax, int faces, float h, float time,
                       bool castUp, float scale);

// The lowest the launcher's page reaches this frame (its cards' bottom, launcher_ui.cpp): the Pixls hover below it,
// where the page doesn't hide them.
void launcherPixlsPageBottom(float y);
// That bottom as last told (0 not told): Kersti keeps below it too (launcher_kersti.h).
float launcherPixlsPageBottomY();
