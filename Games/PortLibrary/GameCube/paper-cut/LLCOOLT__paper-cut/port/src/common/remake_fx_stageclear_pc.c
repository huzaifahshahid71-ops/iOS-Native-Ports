/* Remake menus and windows: the stage clear banner in the remake's own motion (port/include/port/remake_fx_stageclear.h):
 * the port's half of src/effect/eff_stageclear.c. Paper Cut keeps none of the remake's numbers: the unroll is the
 * layout's Anm bone's height in its clear animation and the hang its Pos bone's place, read at run time. */
#include <stdio.h>
#include <stdlib.h>

#include "port/remake_fx_stageclear.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/remake_names.h"

#define L_INTER rtNameOf("ui/cmn/#h469f20e79f006e8a.bfres.zst")
#define A_IN rtNameOf("#h2d7b352a91552bc6")
#define K_2D (480.0f / 1080.0f) /* (2D units a remake unit: the screen's height against the remake's) */

static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

int portRemakeFxStageClear(int t, float bannerScale, float* dy, float* sx, float* sy) {
    static int sLogged;
    const PortRemakeLayout* l;
    int frames;
    float s = 1.0f, ax, ay, px, py, hang;
    if (gcLook("TTYD_REMAKE_GC_STAGECLEAR") || !portRemakeUiChosen() || (l = portRemakeLayout(L_INTER)) == NULL ||
        (frames = portRemakeLayoutAnimFrames(l, A_IN)) <= 0 || !portRemakeLayoutBone(l, "Anm", &ax, &ay) ||
        !portRemakeLayoutBone(l, "Pos", &px, &py)) {
        return 0;
    }
    if (!sLogged) {
        printf("[remake fx] stageclear: the banner in the remake's motion\n");
        fflush(stdout);
        sLogged = 1;
    }
    if (t <= 0) {
        *dy = 0.0f;
        *sx = 0.0f;
        *sy = 0.0f; /* (not in yet) */
        return 1;
    }
    portRemakeLayoutAnim(l, A_IN, "Anm", 1, (float)(t < frames ? t : frames), &s);
    /* (the words hang under the top's anchor by Pos's drop: unrolled by s, they come down from it) */
    hang = (ay - py) * K_2D / (bannerScale > 0.0f ? bannerScale : 1.0f);
    *dy = hang * (1.0f - s);
    *sx = 1.0f;
    *sy = s < 0.0f ? 0.0f : s;
    return 1;
}
