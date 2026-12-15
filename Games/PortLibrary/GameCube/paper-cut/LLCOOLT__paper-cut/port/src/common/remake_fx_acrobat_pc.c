/* Remake menus and windows: the Stylish! word in the remake's own motion (port/include/port/remake_fx_acrobat.h): the
 * port's half of src/effect/eff_nice.c acrobatMain. Paper Cut keeps none of the remake's numbers: the size is the
 * layout's Acrobat bone in its In and Out animations, read at run time. */
#include <stdio.h>
#include <stdlib.h>

#include "port/remake_fx_acrobat.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/remake_names.h"

#define L_ACRO rtNameOf("ui/battle/#h69d2a55254e4904e.bfres.zst")
#define A_IN rtNameOf("#h9a0991b7be4f3710")
#define A_OUT rtNameOf("#h1f2857386ab86e75")

static int sLive; /* (the word is in the remake's motion: its draw logs once) */

static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

/* the game's time on screen for n letters: the last letter starts 4 frames after the one before, then slides in (30),
 * squashes (8), springs out (30) once all have, holds (16) and stretches away (15 + 15) */
static int gameFrames(int n) {
    return 4 * (n > 1 ? n - 1 : 0) + 30 + 9 + 31 + 17 + 16 + 16;
}

int portRemakeFxAcrobat(int letters, int* timer, float* sx, float* sy) {
    const PortRemakeLayout* l;
    int in, out, len, t;
    float x = 1.0f, y = 1.0f;
    if (gcLook("TTYD_REMAKE_GC_STYLISH") || !portRemakeUiChosen() || (l = portRemakeLayout(L_ACRO)) == NULL ||
        (in = portRemakeLayoutAnimFrames(l, A_IN)) <= 0 || (out = portRemakeLayoutAnimFrames(l, A_OUT)) <= 0) {
        return 0;
    }
    len = gameFrames(letters);
    t = (*timer)++;
    if (t >= len) {
        return 2;
    }
    if (t == 0) {
        printf("[remake fx] stylish: the word in the remake's motion (%d frames in, %d out, of %d)\n", in, out, len);
        fflush(stdout);
    }
    if (t <= in) {
        portRemakeLayoutAnim(l, A_IN, "Acrobat", 0, (float)t, &x);
        portRemakeLayoutAnim(l, A_IN, "Acrobat", 1, (float)t, &y);
    } else if (t >= len - out) {
        portRemakeLayoutAnim(l, A_OUT, "Acrobat", 0, (float)(t - (len - out)), &x);
        portRemakeLayoutAnim(l, A_OUT, "Acrobat", 1, (float)(t - (len - out)), &y);
    }
    *sx = x < 0.0f ? 0.0f : x;
    *sy = y < 0.0f ? 0.0f : y;
    sLive = 1;
    return 1;
}

void portRemakeFxAcrobatDrawn(float sx, float sy) {
    static int sLogged;
    if (!sLive || sLogged || sx < 0.05f || sy < 0.05f) {
        return;
    }
    printf("[remake fx] stylish: drawn (scale %.2f x %.2f)\n", sx, sy);
    fflush(stdout);
    sLogged = 1;
}
