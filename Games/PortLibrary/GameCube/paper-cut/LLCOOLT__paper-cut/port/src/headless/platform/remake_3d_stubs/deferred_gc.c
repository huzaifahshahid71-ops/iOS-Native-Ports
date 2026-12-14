/* headless stubs: port/settings/hd/remake_3d_deferred.inc's kept GameCube parts in the remake room (mapdrv.c), the
   remake item picture (remake_3d.cpp) and GXSetDstAlpha (Aurora's GX): the headless build draws nothing, so none
   of them has anything to do (Begin 0: drawn as before) */
#include <dolphin/gx.h>

#include "port/remake_3d.h"

int portRemakeDeferredGcBegin(void) {
    return 0;
}

void portRemakeDeferredGcPart(void) {
}

void portRemakeDeferredGcEnd(void) {
}

int portRemakeDeferredCharBegin(void) {
    return 0;
}

void portRemakeDeferredCharLight(int materialLightFlag) {
    (void)materialLightFlag;
}

void portRemakeDeferredCharEnd(void) {
}

void portRemake3dItemPicture(const struct PortTexInfo* tex) {
    (void)tex;
}

void GXSetDstAlpha(GXBool enable, u8 alpha) {
    (void)enable;
    (void)alpha;
}
