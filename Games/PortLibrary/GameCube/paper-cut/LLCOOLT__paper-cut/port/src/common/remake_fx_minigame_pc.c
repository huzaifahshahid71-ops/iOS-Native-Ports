/* Remake menus and windows: the mini-game banners in the remake's own motion (port/include/port/remake_fx_minigame.h):
 * the port's half of src/effect/eff_minigame.c. Paper Cut keeps none of the remake's numbers: the moves are the
 * layout's bones in its animations, read at run time. */
#include <stdio.h>
#include <stdlib.h>

#include "port/remake_fx_minigame.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/remake_names.h"

#define L_COUNT rtNameOf("ui/shop/#h4333c21adba054a7.bfres.zst")
#define K_2D (480.0f / 1080.0f) /* (2D units a remake unit: the screen's height against the remake's) */
#define LETTER_W 26.0f          /* (the game's letters' pitch) */

static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

/* the word letter i belongs to: 0 a count digit, 1 START, 2 FINISH, 3 the retire banner */
static int wordOf(int type, int i) {
    return type == 0 ? (i < 4 ? 0 : 1) : type == 1 ? 2 : 3;
}

int portRemakeFxMiniGameLead(int type, int i) {
    return type == 0 ? (i < 4 ? i : 4) : 1;
}

/* the game's state where the word starts in and starts out */
static void phases(int word, int* in, int* out) {
    static const int kIn[4] = {1, 21, 11, 51}, kOut[4] = {4, 24, 14, 54};
    *in = kIn[word];
    *out = kOut[word];
}

void portRemakeFxMiniGameTick(int type, int i, int state, int* mark) {
    int in, out, phase;
    phases(wordOf(type, i), &in, &out);
    if (type == 2 && state < 50) {
        phase = 0; /* (the retire letters' first states are 40s before the 50s: the Japanese builds' table) */
    } else {
        phase = state >= out ? 2 : state >= in ? 1 : 0;
    }
    if (phase != (*mark >> 16)) {
        *mark = phase << 16;
    } else if ((*mark & 0xFFFF) < 0xFFFF) {
        (*mark)++;
    }
}

int portRemakeFxMiniGameLetter(int type, int i, int count, int leadMark, float* x, float* y, float* sx, float* sy,
                               float* rotA, float* rotB, int* alpha) {
    static const char* const kBone[4] = {"Count", "Start", "Finish", "Retire"};
    static const char* const kIn[4] = {"#haf6e44da53628567", "#h7230a807234240b2", "#h0cb318b2c109e117", "#h35406b3846c41e2f"};
    static const char* const kOut[4] = {"#had2e01fbcc6a836c", "#h81554e210914c9eb", "#hd4504abe230aa73c", "#h767a7ba05e52b134"};
    static int sLogged[3];
    const PortRemakeLayout* l;
    const int word = wordOf(type, i), phase = leadMark >> 16;
    const char* anim;
    int frames;
    float f = (float)(leadMark & 0xFFFF), vsx = 1.0f, vsy = 1.0f, rz = 0.0f, tx = 0.0f, ty = 0.0f, rest, a = 255.0f;
    if (type < 0 || type > 2 || gcLook("TTYD_REMAKE_GC_MINIGAME") || !portRemakeUiChosen() ||
        (l = portRemakeLayout(L_COUNT)) == NULL || portRemakeLayoutAnimFrames(l, rtNameOf(kIn[word])) <= 0) {
        return 0;
    }
    if (!sLogged[type]) {
        printf("[remake fx] minigame: banner %d in the remake's motion (%s)\n", type, kBone[word]);
        fflush(stdout);
        sLogged[type] = 1;
    }
    /* the word's letters at rest, as the game lays them out */
    rest = word == 0 ? 0.0f
           : word == 1 ? LETTER_W * (float)(i - 3) - LETTER_W * (float)(count - 3) / 2.0f
                       : LETTER_W * (float)(i - 1) - LETTER_W * (float)(count - 1) / 2.0f;
    if (phase == 0) {
        a = 0.0f;
    } else {
        anim = rtNameOf(phase == 1 ? kIn[word] : kOut[word]);
        frames = portRemakeLayoutAnimFrames(l, anim);
        if (frames < 0) {
            frames = 0;
        }
        if (f > (float)frames) {
            f = (float)frames;
        }
        portRemakeLayoutAnim(l, anim, kBone[word], 0, f, &vsx);
        portRemakeLayoutAnim(l, anim, kBone[word], 1, f, &vsy);
        portRemakeLayoutAnim(l, anim, kBone[word], 5, f, &rz);
        portRemakeLayoutAnim(l, anim, kBone[word], 7, f, &tx);
        portRemakeLayoutAnim(l, anim, kBone[word], 8, f, &ty);
        if (phase == 2) {
            /* (FINISH slides off the screen; the count, START and the retire banner grow or drop away: faded with it,
               and gone once it's over) */
            if (word != 2) {
                a = frames > 0 ? 255.0f * (1.0f - f / (float)frames) : 0.0f;
            }
            if ((leadMark & 0xFFFF) > frames) {
                a = 0.0f;
            }
        }
    }
    *x = rest * vsx + tx * K_2D;
    *y = ty * K_2D;
    *sx = vsx;
    *sy = vsy;
    *rotA = rz * 57.29578f;
    *rotB = 0.0f;
    *alpha = (int)(a < 0.0f ? 0.0f : a);
    return 1;
}
