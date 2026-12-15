/* Remake menus and windows: the bingo banner in the remake's own motion (port/include/port/remake_fx_break.h): the
 * port's half of src/effect/eff_break.c. Paper Cut keeps none of the remake's numbers: the drop is the layout's BINGO
 * bone in its animations against its rest place, read at run time. */
#include <stdio.h>
#include <stdlib.h>

#include "port/remake_fx_break.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/remake_names.h"

#define L_BINGO rtNameOf("ui/battle/#he8a911dbd44909ec.bfres.zst")
#define A_IN rtNameOf("#h5005769f1afebbd8")
#define A_OUT rtNameOf("#he71eb4632f585743")
/* (2D units a remake unit: the screen's height against the remake's; the banner is drawn at the game's 2x, so the
   drop is its share of that) */
#define K_2D (480.0f / 1080.0f)

static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

void portRemakeFxBreakTick(int i, int state, int* mark) {
    /* (state 1 the letter drops in, 4 it goes out) */
    const int phase = state >= 4 ? 2 : state >= 1 ? 1 : 0;
    (void)i;
    if (phase != (*mark >> 16)) {
        *mark = phase << 16;
    } else if ((*mark & 0xFFFF) < 0xFFFF) {
        (*mark)++;
    }
}

int portRemakeFxBreakLetter(int leadMark, float scale, float* offsetY, float* dy) {
    static int sLogged;
    const PortRemakeLayout* l;
    const int phase = leadMark >> 16;
    float f = (float)(leadMark & 0xFFFF), ty = 0.0f, rest = 0.0f;
    const char* anim;
    int frames;
    if (gcLook("TTYD_REMAKE_GC_BINGO") || !portRemakeUiChosen() || (l = portRemakeLayout(L_BINGO)) == NULL ||
        portRemakeLayoutAnimFrames(l, A_IN) <= 0 || !portRemakeLayoutBone(l, "BINGO", &ty, &rest)) {
        return 0;
    }
    if (!sLogged) {
        printf("[remake fx] bingo: the banner in the remake's motion\n");
        fflush(stdout);
        sLogged = 1;
    }
    if (phase == 0) {
        *offsetY = 3.0f; /* (not in yet: its picture out of its box, as the game's start) */
        *dy = 0.0f;
        return 1;
    }
    anim = phase == 1 ? A_IN : A_OUT;
    frames = portRemakeLayoutAnimFrames(l, anim);
    if (f > (float)frames) {
        f = (float)frames;
    }
    ty = rest;
    portRemakeLayoutAnim(l, anim, "BINGO", 8, f, &ty);
    *offsetY = 0.0f;
    /* (the drop in 2D units: the banner's own 2x scale divides it out, the draw scales the letter's place by it) */
    *dy = scale > 0.0f ? (ty - rest) * K_2D / scale : 0.0f;
    if (phase == 2 && (leadMark & 0xFFFF) > frames) {
        *offsetY = 3.0f; /* (gone up off the screen: hidden) */
    }
    return 1;
}
