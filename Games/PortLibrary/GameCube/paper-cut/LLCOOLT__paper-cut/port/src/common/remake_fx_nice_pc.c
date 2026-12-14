/* Remake menus and windows: the action command ratings in the remake's own motion (port/include/port/remake_fx_nice.h):
 * the port's half of src/effect/eff_nice.c effNiceMain. Paper Cut keeps none of the remake's numbers: the scale is
 * the layout's IO bone in its In and Out animations, read at run time. */
#include <stdio.h>
#include <stdlib.h>

#include "driver/animdrv.h"
#include "mario/mariost.h"
#include "port/remake_fx_nice.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/remake_names.h"

#define L_JUDGE rtNameOf("ui/battle/#h75df973e2572d01b.bfres.zst")
#define A_IN rtNameOf("#hcdc9b985ec554823")
#define A_OUT rtNameOf("#hf0e53d908a638d10")

/* the frame of the game's pose where its letters stand at rest: where its own fade starts (eff_nice.c's table, by
 * type and language; the Japanese builds' own numbers are its first column) */
static const float kRest[7][6] = {
    {32.0f, 34.0f, 34.0f, 34.0f, 34.0f, 36.0f},
    {32.0f, 34.0f, 39.0f, 34.0f, 34.0f, 41.0f},
    {35.0f, 37.0f, 39.0f, 35.0f, 35.0f, 39.0f},
    {45.0f, 40.0f, 42.0f, 46.0f, 39.0f, 40.0f},
    {48.0f, 40.0f, 80.0f, 40.0f, 58.0f, 58.0f},
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {1000.0f, 37.0f, 46.0f, 42.0f, 39.0f, 62.0f},
};

static int sLive; /* (a rating is in the remake's motion: its draw logs once) */

static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

int portRemakeFxNiceMain(int poseId, int type, int* timer, float* scale) {
    const PortRemakeLayout* l;
    AnimData* data;
    int in, out, lang, t;
    float len, rest, s = 1.0f, alpha = 1.0f;
    if (poseId < 0 || type < 0 || type > 6 || type == 5 || gcLook("TTYD_REMAKE_GC_NICE") || !portRemakeUiChosen()) {
        return 0;
    }
    l = portRemakeLayout(L_JUDGE);
    in = l != NULL ? portRemakeLayoutAnimFrames(l, A_IN) : -1;
    out = l != NULL ? portRemakeLayoutAnimFrames(l, A_OUT) : -1;
    data = animPoseGetAnimDataPtr(poseId);
    if (in <= 0 || out < 0 || data == NULL || data->loopInfo == NULL) {
        return 0;
    }
    len = data->loopInfo[2];
    lang = (int)gp->language;
    lang = lang < 0 || lang > 5 ? 1 : lang;
    rest = kRest[type][lang];
    if (rest > len - 1.0f) {
        rest = len - 1.0f; /* (Lucky in Japanese never fades: its last frame) */
    }
    t = (*timer)++;
    if ((float)t >= len) {
        return 2; /* (the game's time on screen) */
    }
    if (t == 0) {
        printf("[remake fx] nice: rating %d in the remake's motion (%d frames in, %d out, of %.0f)\n", type, in, out,
               len);
        fflush(stdout);
    }
    /* the letters at rest the whole time: the pose's clock pinned to that frame each frame (a time rate of 0 would
     * hold it at frame 0 instead, where the game's letters haven't hopped in yet: animPoseMain multiplies the elapsed
     * time by the rate) */
    animPoseSetLocalTime(poseId, rest);
    sLive = 1;
    if (t <= in) {
        portRemakeLayoutAnim(l, A_IN, "IO", 0, (float)t, &s);
    } else if ((float)t >= len - (float)out) {
        const float f = (float)t - (len - (float)out);
        portRemakeLayoutAnim(l, A_OUT, "IO", 0, f, &s);
        alpha = out > 0 ? 1.0f - f / (float)out : 0.0f;
    }
    *scale = s < 0.0f ? 0.0f : s;
    animPoseSetMaterialFlagOn(poseId, ANIM_MATERIAL_FLAG_EVT_COLOR);
    animPoseSetMaterialEvtColor(poseId, (GXColor){0xFF, 0xFF, 0xFF, (u8)(255.0f * (alpha < 0.0f ? 0.0f : alpha))});
    return 1;
}

void portRemakeFxNiceDrawn(float localFrame, float scale) {
    static int sLogged;
    if (!sLive || sLogged || scale < 0.05f || localFrame < 1.0f) {
        return;
    }
    printf("[remake fx] nice: drawn (frame %.0f, scale %.2f)\n", localFrame, scale);
    fflush(stdout);
    sLogged = 1;
}
