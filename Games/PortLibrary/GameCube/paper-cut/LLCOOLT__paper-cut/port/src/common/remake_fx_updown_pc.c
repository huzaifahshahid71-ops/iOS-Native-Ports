/* Remake menus and windows: the stat change numbers in the remake's own motion (port/include/port/remake_fx_updown.h):
 * the port's half of src/effect/eff_updown.c. Paper Cut keeps none of the remake's numbers: the unfold and fold are
 * the layout's balloon bone's height in its animations, read at run time. */
#include <stdio.h>
#include <stdlib.h>

#include "port/remake_fx_updown.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/remake_names.h"

#define L_COND rtNameOf("ui/battle/#h606f535ed402799a.bfres.zst")
#define A_IN rtNameOf("#h514019d507db4e84")
#define A_OUT rtNameOf("#hb546f4fc3a87e311")
#define B_BALLOON rtNameOf("#h606f535ed402799a")
#define FADE 16 /* (the game's fading frames: the fold is spread over them) */

static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

int portRemakeFxUpdown(int frame, int timer, float* scaleX, float* scaleY, int* alpha) {
    static int sLogged;
    const PortRemakeLayout* l;
    int in, out;
    float sy = 1.0f;
    if (gcLook("TTYD_REMAKE_GC_UPDOWN") || !portRemakeUiChosen() || (l = portRemakeLayout(L_COND)) == NULL ||
        (in = portRemakeLayoutAnimFrames(l, A_IN)) <= 0 || (out = portRemakeLayoutAnimFrames(l, A_OUT)) <= 0) {
        return 0;
    }
    if (!sLogged) {
        printf("[remake fx] updown: the numbers in the remake's motion\n");
        fflush(stdout);
        sLogged = 1;
    }
    if (timer < FADE) {
        portRemakeLayoutAnim(l, A_OUT, B_BALLOON, 1, (float)(FADE - timer) * (float)out / (float)FADE, &sy);
    } else if (frame <= in) {
        portRemakeLayoutAnim(l, A_IN, B_BALLOON, 1, (float)frame, &sy);
    }
    *scaleX = 1.0f;
    *scaleY = sy < 0.0f ? 0.0f : sy;
    *alpha = 0xFF;
    return 1;
}
