/* Paper Cut's own text drawn with the game's font: its size (port/include/port/text_scale.h). Draw-only. */
#include "port/text_scale.h"
#include "port/large_text.h"

static float sPicH;       /* the picture's height in window points (0: unknown, headless) */
static float sPointsPerMm; /* the screen's window points per mm (0: unknown) */

void portUiGameTextPicture(float picH, float pointsPerMm) {
    sPicH = picH > 0.f ? picH : 0.f;
    sPointsPerMm = pointsPerMm > 0.f ? pointsPerMm : 0.f;
}

float portUiGameScale(float base, float most) {
    float s, minPx;
    if (most < base) {
        most = base;
    }
    s = base * portLargeTextScale();
    if (sPicH > 0.f) {
        /* the game's letters are 24 units tall at scale 1; the picture is 480 units high */
        minPx = PORT_UI_TEXT_MIN_PX;
        if (sPointsPerMm > 0.f && PORT_UI_TEXT_MIN_MM * sPointsPerMm > minPx) {
            minPx = PORT_UI_TEXT_MIN_MM * sPointsPerMm;
        }
        {
            const float floor = minPx * 480.f / (24.f * sPicH);
            if (s < floor) {
                s = floor;
            }
        }
    }
    return s < most ? s : most;
}

float portUiGameScaleK(float base, float most) {
    return base > 0.f ? portUiGameScale(base, most) / base : 1.f;
}

float portUiPageGrow(void) {
    return portUiGameScaleK(0.75f, 0.75f * 1.5f);
}
