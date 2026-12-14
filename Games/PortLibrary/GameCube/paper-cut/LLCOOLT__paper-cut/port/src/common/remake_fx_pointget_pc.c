/* Remake menus and windows: the Star Points banner in the remake's own motion (port/include/port/remake_fx_pointget.h):
 * the port's half of src/effect/eff_pointget.c. Paper Cut keeps none of the remake's numbers: the slide is the
 * layout's word bone in its animations, read at run time. */
#include <stdio.h>
#include <stdlib.h>

#include "port/remake_fx_pointget.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/remake_names.h"

#define L_RESULT "ui/battle/Result_Layout.bfres.zst"
#define K_2D (480.0f / 1080.0f) /* (2D units a remake unit: the screen's height against the remake's) */

static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

int portRemakeFxPointGet(int state, int timer, float* x) {
    static int sLogged;
    const PortRemakeLayout* l;
    const char* anim = state == 0 ? rtNameOf("#h910d06d721a34869") : state == 2 ? rtNameOf("#hc706cdd740c6c85b") : NULL;
    int frames;
    float tx = 0.0f;
    if (gcLook("TTYD_REMAKE_GC_POINTGET") || !portRemakeUiChosen() || (l = portRemakeLayout(L_RESULT)) == NULL ||
        portRemakeLayoutAnimFrames(l, rtNameOf("#h910d06d721a34869")) <= 0 ||
        portRemakeLayoutAnimFrames(l, rtNameOf("#hc706cdd740c6c85b")) <= 0) {
        return 0;
    }
    if (!sLogged) {
        printf("[remake fx] pointget: the banner in the remake's motion\n");
        fflush(stdout);
        sLogged = 1;
    }
    if (anim != NULL) {
        frames = portRemakeLayoutAnimFrames(l, anim);
        portRemakeLayoutAnim(l, anim, rtNameOf("#h096cd76181a06265"), 7, (float)(timer < frames ? timer : frames), &tx);
    }
    *x = tx * K_2D;
    return 1;
}
