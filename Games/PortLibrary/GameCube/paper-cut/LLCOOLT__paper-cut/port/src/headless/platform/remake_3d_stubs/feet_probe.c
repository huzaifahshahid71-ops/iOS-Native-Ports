/* headless stub of port/settings/hd/remake_3d_api/feet_probe.inc (no remake models headless) */
#include "../../../../settings/hd/remake_3d_api/feet_probe.h"

int portRemake3dFeetFloor(float x, float y, float z, float range, float band, PortFeetFloor* out) {
    (void)x;
    (void)y;
    (void)z;
    (void)range;
    (void)band;
    out->found = 0;
    out->above = 0;
    out->y = 0.0f;
    out->mat = "-";
    out->what = "-";
    return 0;
}

int portRemake3dFeetRoomReady(void) {
    return 0;
}

void portRemake3dFeetWorld(int on) {
    (void)on;
}

int portRemake3dFootRule(float* probe, float* step, float* half, float* reach) {
    *probe = 0.0f;
    *step = 0.0f;
    *half = 0.0f;
    *reach = 0.0f;
    return 0;
}

float portRemake3dFeetOffset(float x, float y, float z) {
    (void)x;
    (void)y;
    (void)z;
    return 0.0f;
}
