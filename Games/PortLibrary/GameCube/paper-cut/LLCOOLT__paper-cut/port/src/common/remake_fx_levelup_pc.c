/* Remake menus and windows: the LEVEL UP! banner in the remake's own motion (port/include/port/remake_fx_levelup.h):
 * the port's half of src/effect/eff_levelup.c. Paper Cut keeps none of the remake's numbers: the slide and the swell
 * are the layout's word bone in its one animation, read at run time; where its In ends and its Out starts is
 * read off the same curve (the last frame it waits off the screen, the last it stands at rest). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "port/remake_fx_levelup.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/remake_names.h"

#define L_TRANS rtNameOf("ui/battle/#h6104ace1f05c4d27.bfres.zst")
#define A_IO rtNameOf("#h35c8a2e6e9004ad4")
#define B_WORD rtNameOf("#h27b5a1d09af3697b")
#define K_2D (480.0f / 1080.0f) /* (2D units a remake unit: the screen's height against the remake's) */
#define GAME_OUT 31             /* (the game's pieces slide out over 31 frames) */

static int sLive; /* (the banner is in the remake's motion: its draw logs once) */

static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

int portRemakeFxLevelup(int inFrames, int outFrames, float* dx, float* s) {
    static const PortRemakeLayout* sFor;
    static int sStart, sRest, sEnd, sLogged;
    const PortRemakeLayout* l;
    float tx = 0.0f, sx = 1.0f, f;
    if (gcLook("TTYD_REMAKE_GC_LEVELUP") || !portRemakeUiChosen() || (l = portRemakeLayout(L_TRANS)) == NULL ||
        (sEnd = portRemakeLayoutAnimFrames(l, A_IO)) <= 0) {
        return 0;
    }
    if (sFor != l) {
        /* where the slide in starts (the last frame still at the first's place) and where the slide out starts (the
         * last frame at rest, 0 across) */
        float t0 = 0.0f, t;
        int i;
        portRemakeLayoutAnim(l, A_IO, B_WORD, 7, 0.0f, &t0);
        sStart = 0;
        sRest = sEnd;
        for (i = 0; i <= sEnd; i++) {
            t = t0;
            portRemakeLayoutAnim(l, A_IO, B_WORD, 7, (float)i, &t);
            if (fabsf(t - t0) < 0.5f) {
                sStart = i;
            }
            if (fabsf(t) < 0.5f) {
                sRest = i;
            }
        }
        sFor = l;
    }
    if (!sLogged) {
        printf("[remake fx] levelup: the banner in the remake's motion (in from %d, out from %d, of %d)\n", sStart,
               sRest, sEnd);
        fflush(stdout);
        sLogged = 1;
    }
    if (outFrames < 0) {
        f = (float)(sStart + inFrames);
        if (f > (float)sRest) {
            f = (float)sRest;
        }
    } else {
        f = (float)sRest + (float)(sEnd - sRest) * (float)(outFrames < GAME_OUT ? outFrames : GAME_OUT) / GAME_OUT;
    }
    portRemakeLayoutAnim(l, A_IO, B_WORD, 7, f, &tx);
    portRemakeLayoutAnim(l, A_IO, B_WORD, 0, f, &sx);
    *dx = tx * K_2D;
    *s = sx < 0.0f ? 0.0f : sx;
    sLive = 1;
    return 1;
}

void portRemakeFxLevelupDrawn(void) {
    static int sDrawnLogged;
    if (sLive && !sDrawnLogged) {
        printf("[remake fx] levelup: drawn\n");
        fflush(stdout);
        sDrawnLogged = 1;
    }
}
