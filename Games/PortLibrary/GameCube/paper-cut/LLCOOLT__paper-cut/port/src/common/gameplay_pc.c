/* Gameplay options (port/include/port/gameplay.h): the original game's
 * behavior unless the Aurora backend's settings change them. */
#include "port/gameplay.h"
#include "port/rules.h"

int gPortSkipIntro;
int gPortTextSpeed = 100;
float gPortRunSpeed = 1.0f;
int gPortIntroFrames; /* frames of the boot logos since the speed was last updated */

void portIntroFrame(void) {
    gPortIntroFrames++;
}

int portTextMs(int ms) {
    const int r = gPortTextSpeed == 100 ? ms : (int)((long long)ms * gPortTextSpeed / 100);
    portRuleTrace("text_speed", gPortTextSpeed != 100, "a text wait of %d ms -> %d (at %d%%)", ms, r, gPortTextSpeed);
    return r;
}
