/* Chapter cards in the remake's style (port/include/port/remake_chapter_card.h): the card hung from the top and
 * unrolled down by the remake's interlude layout's motion (its Anm bone's height in the in-animation, its Pos bone's
 * drop below the top's anchor), as remake_fx_stageclear_pc.c hangs END OF CHAPTER. Paper Cut keeps none of the
 * remake's numbers: all of them are read at run time from the player's own copy. */
#include "port/remake_chapter_card.h"
#include "port/labs.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/remake_names.h"
#include "port/settings.h"

#include "driver/camdrv.h"
#include "mario/mariost.h"

#include <dolphin/mtx.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define L_INTER rtNameOf("ui/cmn/#h469f20e79f006e8a.bfres.zst")
#define A_IN rtNameOf("#h2d7b352a91552bc6")
#define REMAKE_H 1080.0f /* (the remake's screen height in its layout's units) */

static int gcLook(void) {
    const char* e = getenv("TTYD_REMAKE_GC_CHAPTER");
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

static int settingOn(void) {
    static int* sKey;
    if (sKey == NULL) {
        sKey = portSettingsDeclare("remake_chapter_cards", 1, 0, 1);
    }
    return portLabOn("remake_chapter_cards") && sKey != NULL && *sKey != 0;
}

int portRemakeChapterCardView(const struct CameraEntry* camera, int started, float (*out)[4]) {
    static u32 sStart;
    static int sRunning, sLogged;
    const PortRemakeLayout* l;
    int frames;
    float s = 1.0f, ax, ay, px, py, halfH, dist, dy, t;
    Mtx hang, squash;
    PSMTXCopy(camera->view, out);
    if (gcLook() || !settingOn() || !portRemakeUiChosen() || gp == NULL || (l = portRemakeLayout(L_INTER)) == NULL ||
        (frames = portRemakeLayoutAnimFrames(l, A_IN)) <= 0 || !portRemakeLayoutBone(l, "Anm", &ax, &ay) ||
        !portRemakeLayoutBone(l, "Pos", &px, &py)) {
        sRunning = 0;
        return 0;
    }
    if (!sLogged) {
        sLogged = 1;
        printf("[remake chapter] the chapter card hung in the remake's motion (%d frames)\n", frames);
        fflush(stdout);
    }
    /* (game frames since the letters began: the draw runs more often than that with frame interpolation) */
    if (!started) {
        sRunning = 0;
        t = 0.0f;
    } else {
        if (!sRunning) {
            sRunning = 1;
            sStart = (u32)gp->retraceCount;
        }
        t = (float)((u32)gp->retraceCount - sStart);
    }
    if (t > 0.0f) {
        portRemakeLayoutAnim(l, A_IN, "Anm", 1, t < (float)frames ? t : (float)frames, &s);
    } else {
        s = 0.0f; /* (behind the curtain: rolled up at the top) */
    }
    if (s < 0.01f) {
        s = 0.01f; /* (never flat: the letters' normals are the view's inverse) */
    }
    /* the screen's half height in the card's units at its plane (the camera's distance to its target) */
    dist = sqrtf((camera->cameraPos.x - camera->cameraAt.x) * (camera->cameraPos.x - camera->cameraAt.x) +
                 (camera->cameraPos.y - camera->cameraAt.y) * (camera->cameraPos.y - camera->cameraAt.y) +
                 (camera->cameraPos.z - camera->cameraAt.z) * (camera->cameraPos.z - camera->cameraAt.z));
    halfH = dist * tanf(camera->fovY * 0.5f * 3.14159265f / 180.0f);
    if (!(halfH > 1.0f)) {
        halfH = 240.0f;
    }
    /* rolled up under the top's anchor by Pos's drop, unrolled down from it by s, as the remake's interlude */
    dy = (ay - py) / REMAKE_H * 2.0f * halfH * (1.0f - s);
    PSMTXScale(squash, 1.0f, s, 1.0f);
    PSMTXTrans(hang, 0.0f, dy, 0.0f);
    PSMTXConcat(hang, squash, hang);
    PSMTXConcat(camera->view, hang, out);
    return 1;
}
