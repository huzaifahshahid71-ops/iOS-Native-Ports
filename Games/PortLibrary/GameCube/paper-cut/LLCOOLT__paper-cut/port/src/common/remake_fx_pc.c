/* Remake effects (port/include/port/remake_fx.h): the game's side. Which GameCube effects stand aside for a remake
 * set, their release, and the sets queued in CAMERA_3D once a frame; the particles themselves are
 * port/settings/hd/remake_fx.cpp's. */
#include "port/remake_fx.h"
#include "port/bg_write.h" /* (portLogFlushSoon: the log's lines out at most every 50 ms) */
#include "port/remake_3d.h"
#include "port/remake_look.h"
#include "port/remake_names.h"
#include "port/companion_menu.h"
#include "port/remake_toggle.h"
#include "port/widescreen.h"
#include "../../settings/hd/remake_fx.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/effdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mariost.h"
#include "manager/evtmgr_cmd.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <math.h>

void portTexCopySrcGame(u16 left, u16 top, u16 wd, u16 ht); /* (widescreen_aurora.c) */

int gPortRemakeFxNoDisp;
int gPortRemakeFxStatus = -1;
int gPortRemakeFxKeepGc;
int gPortRemakeFxTypeAs = -1;

/* the effects with remake sets (hidden: the GameCube draws are dropped) */
#define FX_BOUND_MAX 256
typedef struct FxBound {
    EffectEntry* effect;
    int hidden;
    /* where it started, and where its work keeps that place (a byte offset in its userdata; -2 not looked for
     * yet, -1 not kept): effects made off-screen and moved after (the starstone, a burning unit's fire, the
     * stopwatch) take their sets along */
    float at[3];
    int posOff;
    /* portRemakeFxSetPose: the GameCube draws again for now (the remake model can't show this state) */
    int gcDraws;
    /* Tornado Jump's twister (portRemakeFxEntry) */
    int twister;
} FxBound;
static FxBound sBound[FX_BOUND_MAX];
static int sBoundN;

static int fxOn(void) {
    static int env = -1;
    if (env < 0) {
        const char* e = getenv("TTYD_REMAKE_FX");
        env = !(e != NULL && e[0] == '0');
    }
    if (env && portRemakeModelsOn() && !portRemakeLookPart(PORT_RM_EFFECTS)) {
        /* Remake characters swaps characters only: every effect (projectiles, attack effects, the PM64 and SPM
           bosses' too) the GameCube's unless Effects is picked in Custom. Said once a start (the tests' proof) */
        static int said;
        if (!said) {
            said = 1;
            printf("[remakefx] off: Remake characters swaps characters only (Effects not picked)\n");
            portLogFlushSoon();
        }
        return 0;
    }
    return env && portRemakeModelsOn() && portRemakeLookPart(PORT_RM_EFFECTS); /* (Remake characters: Effects) */
}

/* the map's area prefix ("hei" of "hei_00"), "" outside a map */
static const char* fxArea(void) {
    static char area[4];
    const char* m = gp->currentMapName;
    int i;
    for (i = 0; i < 3 && m[i] != '\0' && m[i] != '_'; i++) {
        area[i] = m[i];
    }
    area[i] = '\0';
    return area;
}

/* the map's own name ("las_29"), "" outside a map: the table's rows match its area prefix or the whole room */
static const char* fxRoom(void) {
    return gp->currentMapName;
}

/* the room and the entrance it was entered by ("muj_20@prologue"): a row whose area names one ("room@entrance") is
 * a scene of that room (muj_20's prologue sails Mario's ship where its other scenes sail Cortez's); rows naming the
 * room alone still match it */
static const char* fxScene(void) {
    static char scene[sizeof gp->currentMapName + sizeof gp->beroEnterName + 2];
    size_t n = strnlen(gp->currentMapName, sizeof gp->currentMapName);
    size_t m = strnlen(gp->beroEnterName, sizeof gp->beroEnterName);
    memcpy(scene, gp->currentMapName, n);
    scene[n] = '@';
    memcpy(scene + n + 1, gp->beroEnterName, m);
    scene[n + 1 + m] = '\0';
    return scene;
}

/* where the effect's work keeps its starting place: three floats equal to it in the work's first 0x80 bytes (not
 * looked for at the origin, where a match says little). Looked for as soon as the entry function returns, since a
 * caller may move the effect before the next frame (Sweet Treat makes its stars at y -1000 and places them in the
 * same call: found a frame late, the place had gone and the sets stayed under the stage); again on the next frame
 * when the work wasn't filled yet. -1 when it isn't kept */
static void fxFindPos(FxBound* b, int last) {
    const unsigned char* w = (const unsigned char*)b->effect->userdata;
    float v[3];
    int o;
    if (b->at[0] == 0.0f && b->at[1] == 0.0f && b->at[2] == 0.0f) {
        b->posOff = -1;
        return;
    }
    if (w == NULL) {
        /* (the entry functions call the hook before they make their work: looked for again next frame. Set to -1
         * here, 123 of the 168 hooked effects never followed their moves: Magnus 2.0's drill stayed at y -1000) */
        b->posOff = last ? -1 : -2;
        return;
    }
    for (o = 0; o + 12 <= 0x80; o += 4) {
        memcpy(v, w + o, sizeof v);
        if (v[0] == b->at[0] && v[1] == b->at[1] && v[2] == b->at[2]) {
            static int log = -1;
            if (log < 0) {
                const char* l = getenv("TTYD_REMAKE_FX_LOG");
                log = l != NULL && l[0] == '1';
            }
            if (log && b->posOff == -2 && last) {
                printf("[remakefx] %s follows its work's place (+0x%X), found a frame late\n",
                       b->effect->type != NULL ? b->effect->type : "?", o);
                portLogFlushSoon();
            }
            b->posOff = o;
            return;
        }
    }
    b->posOff = last ? -1 : -2;
}

/* the Stopwatch item's clocks (ItemEvent_Stop_Watch_Core: timestamp_n64 at the stage's centre, 0 0 z): the remake's
 * CMN_BTL_Stopwatch spreads its seven clocks over emitter x -11..15, -109..149 at the room scale, so at the centre
 * the purple one stood over the party (Goombella). Moved to the middle in x of the user's living opponents, the side
 * the item stops (btlevtcmd_GetEnemyBelong), the whole set lands on the targets: the enemies when Mario or a partner
 * uses it, the party when an enemy does (the acting unit, activeUnitId, is the user). Grodus's own stop (at the
 * camera's aim) keeps its place. A guess at the remake's placement (its stop_watch script names no set);
 * $TTYD_REMAKE_FX_STOPWATCH_TARGETS=0: the centre, as before */
static void fxStopwatchAtTargets(float* x) {
    static int on = -1;
    BattleWork* wp = _battleWorkPointer;
    float sum = 0.0f;
    int i, n = 0, target = 1; /* the side the item stops: the enemies, unless an enemy is the user */
    if (on < 0) {
        const char* s = getenv("TTYD_REMAKE_FX_STOPWATCH_TARGETS");
        on = !(s != NULL && s[0] == '0');
    }
    if (!on || wp == NULL) {
        return;
    }
    if (wp->activeUnitId >= 0) {
        BattleUnit* user = BattleGetUnitPtr(wp, wp->activeUnitId);
        if (user != NULL && user->alliance == 1) {
            target = 0;
        }
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = wp->units[i];
        f32 ux, uy, uz;
        if (u == NULL || u->alliance != target || u->currentHp <= 0) {
            continue;
        }
        BtlUnit_GetPos(u, &ux, &uy, &uz);
        sum += ux;
        n++;
    }
    if (n > 0) {
        *x = sum / (float)n;
    }
}

int portRemakeFxEntry(const char* func, int type, float x, float y, float z, float scale, void* effect) {
    EffectEntry* e = (EffectEntry*)effect;
    int r, i, twister;
    const int typeAs = gPortRemakeFxTypeAs;
    gPortRemakeFxTypeAs = -1; /* (the first entry only: not an inner one it makes, as the breath's companion layer) */
    if (gPortCompanionMenu || e == NULL || func == NULL || !fxOn() || gPortRemakeFxKeepGc) {
        return 0;
    }
    if (typeAs >= 0) {
        type = typeAs;
    }
    {
        /* entry functions whose table rows had no hook until the claim sweep (fx writer: the GameCube stopwatch
         * drew its rainbow clock pieces over the stage while the remake's Stopwatch never started);
         * $TTYD_REMAKE_FX_HOOKS2=0 leaves them to the GameCube as before */
        static const char* const kHooks2[] = {"effTimestampN64Entry", "effFireSparkN64Entry", "effSstarN64Entry",
                                              "effWangFlushN64Entry", "effWhirlwindN64Entry", "effSnowfallN64Entry",
                                              "effMarioBalloonEntry"};
        static int hooks2 = -1;
        if (hooks2 < 0) {
            const char* h = getenv("TTYD_REMAKE_FX_HOOKS2");
            hooks2 = !(h != NULL && h[0] == '0');
        }
        if (!hooks2) {
            for (i = 0; i < (int)(sizeof kHooks2 / sizeof kHooks2[0]); i++) {
                if (strcmp(func, kHooks2[i]) == 0) {
                    return 0;
                }
            }
        }
    }
    if (gPortRemakeFxNoDisp) {
        /* made by an effect the remake draws (from its callback: the sheep's dust puffs, a fire's smoke): part of
         * that effect's look, which the remake's set already has. No sets of its own, and its draws drop too
         * ($TTYD_REMAKE_FX_CHILDREN=1 gives it its own row's sets, as before) */
        static int children = -1;
        if (children < 0) {
            const char* c = getenv("TTYD_REMAKE_FX_CHILDREN");
            children = c != NULL && c[0] == '1';
        }
        if (!children) {
            for (i = 0; i < sBoundN; i++) {
                if (sBound[i].effect == e) {
                    portRemakeFxStop(effect);
                    sBound[i].hidden = 1;
                    sBound[i].posOff = -1;
                    return 1;
                }
            }
            if (sBoundN >= FX_BOUND_MAX) {
                return 0;
            }
            sBound[sBoundN].effect = e;
            sBound[sBoundN].hidden = 1;
            sBound[sBoundN].at[0] = x;
            sBound[sBoundN].at[1] = y;
            sBound[sBoundN].at[2] = z;
            sBound[sBoundN].posOff = -1;
            sBound[sBoundN].gcDraws = 0;
            sBound[sBoundN].twister = 0;
            sBoundN++;
            return 1;
        }
    }
    if (gPortRemakeFxStatus >= 0 && strcmp(func, "effStampN64Entry") == 0) {
        /* a status landing: its Condition set (the table's "@status" rows) */
        /* (tests: $TTYD_REMAKE_FX_STATUS_MISS=1 shows the status's _Miss set here instead, a draw only: the miss
         * sets are otherwise seen only when a chance roll fails) */
        static int missTest = -1;
        if (missTest < 0) {
            const char* m = getenv("TTYD_REMAKE_FX_STATUS_MISS");
            missTest = m != NULL && m[0] == '1';
        }
        func = missTest ? "@status_miss" : "@status";
        type = gPortRemakeFxStatus;
    }
    if (e->inBattle && x == 0.0f && y == 0.0f && strcmp(func, "effTimestampN64Entry") == 0) {
        fxStopwatchAtTargets(&x);
    }
    /* Tornado Jump's twister (battle_mario _tatsumaki_effect: two N64 tornadoes at scale 3 that spiral out to 80
     * units from Mario). The remake's tatsumaki_jump starts one MAR_BTL_Tatumaki on Mario, at its own size, with its
     * two funnels already either side of him (emitters at x +-3.5). Drawn per GameCube tornado at x3, the funnels
     * stood 100 units off, three times too big, four of them: a cluster of white rings beside Mario. Now the first
     * tornado's set at scale 1 on Mario's place, kept there (its spiral not followed); the second has no set, its
     * draws drop. $TTYD_REMAKE_FX_TWISTER=0: as before */
    twister = 0;
    if (e->inBattle && type < 100 && strcmp(func, "effKamekiTornadeN64Entry") == 0) {
        static int on = -1;
        if (on < 0) {
            const char* t = getenv("TTYD_REMAKE_FX_TWISTER");
            on = !(t != NULL && t[0] == '0');
        }
        twister = on;
    }
    if (twister) {
        for (i = 0; i < sBoundN; i++) {
            if (sBound[i].twister && sBound[i].effect != e && (sBound[i].effect->flags & EFFECT_FLAG_IN_USE)) {
                portRemakeFxHideGc(effect);
                return 1;
            }
        }
        scale = 1.0f;
        y += 40.0f; /* (the caller starts it 40 under Mario for the N64 funnel's base; the set stands on Mario) */
    }
    r = portRemakeFxSpawn(func, type, (int)e->inBattle, fxScene(), x, y, z, scale, effect);
    if (r == 0) {
        return portRemakeFxHidden(effect); /* (an inner entry function's sets, if any, stand) */
    }
    for (i = 0; i < sBoundN; i++) {
        if (sBound[i].effect == e) { /* bound by an inner entry function: these sets replaced its */
            sBound[i].hidden = r == 1;
            sBound[i].at[0] = x;
            sBound[i].at[1] = y;
            sBound[i].at[2] = z;
            sBound[i].posOff = -2;
            sBound[i].gcDraws = 0;
            sBound[i].twister = twister;
            fxFindPos(&sBound[i], 0);
            if (twister) {
                sBound[i].posOff = -1;
            }
            return r == 1;
        }
    }
    if (sBoundN < FX_BOUND_MAX) {
        sBound[sBoundN].effect = e;
        sBound[sBoundN].hidden = r == 1;
        sBound[sBoundN].at[0] = x;
        sBound[sBoundN].at[1] = y;
        sBound[sBoundN].at[2] = z;
        sBound[sBoundN].posOff = -2;
        sBound[sBoundN].gcDraws = 0;
        sBound[sBoundN].twister = twister;
        fxFindPos(&sBound[sBoundN], 0);
        if (twister) {
            sBound[sBoundN].posOff = -1; /* (on Mario: the spiral isn't followed) */
        }
        sBoundN++;
    } else {
        /* no room to remember it: both draw, and the sets end with their own particles */
        portRemakeFxStop(effect);
        return 0;
    }
    return r == 1;
}

void* portRemakeFxEntryRet(const char* func, int type, float x, float y, float z, float scale, void* effect) {
    portRemakeFxEntry(func, type, x, y, z, scale, effect);
    return effect;
}

void portRemakeFxStatusMiss(int status, float x, float y, float z) {
    /* no GameCube effect stands behind it: each miss gets its own key (a slot in a ring, so a later miss never
     * stops an earlier one still showing) and is never released; its one-time emitters end it */
    static char keys[16];
    static int next;
    if (gPortCompanionMenu || !fxOn() || status < 0) {
        return;
    }
    portRemakeFxSpawn("@status_miss", status, 1, fxRoom(), x, y, z, 1.0f, &keys[next]);
    next = (next + 1) % (int)sizeof keys;
}

int portEvtRemakeFxWarp(struct EventEntry* event, int isFirstCall) {
    /* one beam at a time (one teleporter per room): its key */
    static char key;
    EvtWord* args = event->args;
    (void)isFirstCall;
    portRemakeFxStop(&key);
    if (evtGetValue(event, args[0]) != 0 && !gPortCompanionMenu && fxOn()) {
        portRemakeFxSpawn("@warp", -1, 0, fxRoom(), evtGetFloat(event, args[1]), evtGetFloat(event, args[2]),
                          evtGetFloat(event, args[3]), 1.0f, &key);
    }
    return EVT_RETURN_DONE;
}

/* only for effects with sets (bound) */
static int fxBound(const void* effect) {
    int i;
    for (i = 0; i < sBoundN; i++) {
        if (sBound[i].effect == effect) {
            return 1;
        }
    }
    return 0;
}

void portRemakeFxSetNumber(void* effect, int number) {
    if (fxBound(effect)) {
        portRemakeFxNumber(effect, number);
    }
}

void portRemakeFxSetTurn(void* effect, float yawDeg, int mirrorZ) {
    if (fxBound(effect)) {
        portRemakeFxTurn(effect, yawDeg, mirrorZ);
    }
}

/* fx writer: aimed effects' sets turned their GameCube way ($TTYD_REMAKE_FX_TURN=0: every set as authored, as
 * before; Play as Bowser's breath keeps its own breathTurn) */
static int fxTurnOn(void) {
    static int on = -1;
    if (on < 0) {
        const char* v = getenv("TTYD_REMAKE_FX_TURN");
        on = !(v != NULL && v[0] == '0');
    }
    return on;
}

/* a = a * b (row-major 3x3) */
static void m3MulIn(float* a, const float* b) {
    float r[9];
    int i, j;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            r[i * 3 + j] = a[i * 3] * b[j] + a[i * 3 + 1] * b[3 + j] + a[i * 3 + 2] * b[6 + j];
        }
    }
    memcpy(a, r, sizeof r);
}

void portRemakeFxSetOrient(void* effect, float yawDeg, float pitchDeg, float rollDeg, int mirrorX, int mirrorY,
                           int mirrorZ, int gcAxis) {
    float m[9] = {1, 0, 0, 0, 1, 0, 0, 0, 1};
    float c, s;
    if (!fxTurnOn() || !fxBound(effect)) {
        return;
    }
    /* as PSMTXRotRad turns: 'y' {c 0 s, 0 1 0, -s 0 c}, 'x' {1 0 0, 0 c -s, 0 s c}, 'z' {c -s 0, s c 0, 0 0 1} */
    if (yawDeg != 0.0f) {
        float r[9] = {0};
        c = cosf(yawDeg * 0.017453292f);
        s = sinf(yawDeg * 0.017453292f);
        r[0] = c, r[2] = s, r[4] = 1.0f, r[6] = -s, r[8] = c;
        m3MulIn(m, r);
    }
    if (pitchDeg != 0.0f) {
        float r[9] = {0};
        c = cosf(pitchDeg * 0.017453292f);
        s = sinf(pitchDeg * 0.017453292f);
        r[0] = 1.0f, r[4] = c, r[5] = -s, r[7] = s, r[8] = c;
        m3MulIn(m, r);
    }
    if (rollDeg != 0.0f) {
        float r[9] = {0};
        c = cosf(rollDeg * 0.017453292f);
        s = sinf(rollDeg * 0.017453292f);
        r[0] = c, r[1] = -s, r[3] = s, r[4] = c, r[8] = 1.0f;
        m3MulIn(m, r);
    }
    {
        const float sc[3] = {mirrorX ? -1.0f : 1.0f, mirrorY ? -1.0f : 1.0f, mirrorZ ? -1.0f : 1.0f};
        int i;
        for (i = 0; i < 9; i++) {
            m[i] *= sc[i % 3]; /* (the mirror first: m * diag) */
        }
    }
    portRemakeFxTurnTo(effect, m, gcAxis);
}

void portRemakeFxSetAim(void* effect, float dx, float dy, float dz) {
    float h, len, m[9], c, s, cp, sp;
    int left;
    if (!fxTurnOn() || !fxBound(effect)) {
        return;
    }
    len = sqrtf(dx * dx + dy * dy + dz * dz);
    if (len < 1e-4f) {
        return;
    }
    /* toward -x: mirrored in x and aimed at the mirrored direction, so the set's camera side stays toward the
     * camera (a half turn would put it behind) */
    left = dx < 0.0f;
    if (left) {
        dx = -dx;
    }
    h = sqrtf(dx * dx + dz * dz);
    /* yaw (PSMTXRotRad 'y': +x to (c, 0, -s)) then pitch about z: +x to (cos p, sin p, 0) */
    c = h > 1e-4f ? dx / h : 1.0f;
    s = h > 1e-4f ? -dz / h : 0.0f;
    cp = h / len;
    sp = dy / len;
    /* Ry * Rz: {c 0 s, 0 1 0, -s 0 c} * {cp -sp 0, sp cp 0, 0 0 1} */
    m[0] = c * cp, m[1] = -c * sp, m[2] = s;
    m[3] = sp, m[4] = cp, m[5] = 0.0f;
    m[6] = -s * cp, m[7] = s * sp, m[8] = c;
    if (left) {
        m[0] = -m[0], m[1] = -m[1], m[2] = -m[2]; /* (Mx * m: the x row negated) */
    }
    portRemakeFxTurnTo(effect, m, 1);
}

void portRemakeFxHideGc(void* effect) {
    int i;
    if (effect == NULL || !fxOn()) {
        return;
    }
    for (i = 0; i < sBoundN; i++) {
        if (sBound[i].effect == effect) {
            portRemakeFxStop(effect);
            sBound[i].hidden = 1;
            sBound[i].posOff = -1;
            return;
        }
    }
    if (sBoundN >= FX_BOUND_MAX) {
        return;
    }
    sBound[sBoundN].effect = (EffectEntry*)effect;
    sBound[sBoundN].hidden = 1;
    sBound[sBoundN].at[0] = sBound[sBoundN].at[1] = sBound[sBoundN].at[2] = 0.0f;
    sBound[sBoundN].posOff = -1;
    sBound[sBoundN].gcDraws = 0;
    sBound[sBoundN].twister = 0;
    sBoundN++;
}

void portRemakeFxSetPos(void* effect, float x, float y, float z) {
    if (fxBound(effect)) {
        portRemakeFxMove(effect, x, y, z);
    }
}

void portRemakeFxSetPlace(void* effect, int nth, float x, float y, float z) {
    if (fxBound(effect)) {
        portRemakeFxPlace(effect, nth, x, y, z);
    }
}

void portRemakeFxSetPose(void* effect, float x, float y, float z, float yawDeg, int alpha, int showModel,
                         int inWorld) {
    int i;
    for (i = 0; i < sBoundN; i++) {
        if (sBound[i].effect == effect) {
            sBound[i].gcDraws = !showModel || !inWorld;
            /* (the pose places it now: the work's copy of the starting place isn't followed, so a prop placed off
             * the effect's own point, a falling prop's piece, stays where the pose put it) */
            sBound[i].posOff = -1;
            portRemakeFxMove(effect, x, y, z);
            portRemakeFxPose(effect, yawDeg, (float)alpha / 255.0f, showModel, inWorld);
            /* (from the effect's own callback, before its draws: they follow this frame's answer) */
            gPortRemakeFxNoDisp = portRemakeFxHidden(effect);
            return;
        }
    }
}

void portRemakeFxSetPropAnim(void* effect, const char* anim, const char* then, int pin) {
    if (fxBound(effect)) {
        portRemakeFxPropAnim(effect, anim, then, pin);
    }
}

void portRemakeFxSetBackdrop(void* effect, int camId, int alpha) {
    int i;
    for (i = 0; i < sBoundN; i++) {
        if (sBound[i].effect == effect) {
            sBound[i].gcDraws = 0;
            sBound[i].posOff = -1; /* (it stays at the depth it started at) */
            portRemakeFxBackdrop(effect, camId, (float)alpha / 255.0f);
            gPortRemakeFxNoDisp = portRemakeFxHidden(effect);
            return;
        }
    }
}

void portRemakeFxRelease(void* effect) {
    int i;
    for (i = 0; i < sBoundN; i++) {
        if (sBound[i].effect == effect) {
            portRemakeFxStop(effect);
            sBound[i] = sBound[--sBoundN];
            return;
        }
    }
}

int portRemakeFxHidden(const void* effect) {
    int i;
    if (portRemakeLookHeld()) {
        return 0; /* (the live toggle's GameCube look: the game's effect draws; its remake set runs on, undrawn) */
    }
    for (i = 0; i < sBoundN; i++) {
        if (sBound[i].effect == effect) {
            return sBound[i].hidden && !sBound[i].gcDraws;
        }
    }
    return 0;
}

static void fxDisp(CameraId camId, void* param) {
    CameraEntry* cam = camGetPtr(camId);
    if (cam != NULL) {
        /* (x by the widescreen scale: the view as it shows, wider than the game's 4:3 projection; the backdrop
         * sized from it no longer ends short of a wide frame's sides) */
        const float ws = portWidescreenScaleX();
        portRemakeFxProj(cam->projection[0][0] * (ws < 0.0f ? -ws : ws > 0.0f ? ws : 1.0f), cam->projection[1][1]);
        portRemakeFxDraw((unsigned)(size_t)param, cam->view);
    }
}

/* frames run (portRemakeFxFrame), for the screen copy's once a frame */
static unsigned sFxFrame;

/* the picture drawn so far, for the remake's distortion emitters (heat shimmer, shock rings): copied from the EFB at
 * the frame's first one (full size, RGBA8), with the frustum that takes a view-space place to its spot in the copy
 * (s, t in 0..1 after the divide), as envdrv's heat haze does over its own rect. 0: no copy (outside a map's camera) */
int portRemakeFxScreen(void* texObj, float (*frustum)[4]) {
    static unsigned copied = ~0u;
    static void* buf;
    static u16 bw, bh;
    static GXTexObj obj;
    static Mtx fr;
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    if (cam == NULL || gp->fbWidth == 0 || gp->efbHeight == 0) {
        return 0;
    }
    if (copied != sFxFrame) {
        const u16 w = gp->fbWidth, h = gp->efbHeight;
        const f32 t = tanf(6.2831855f * (cam->fovY / 2.0f) / 360.0f);
        if (buf == NULL || bw != w || bh != h) {
            free(buf);
            buf = malloc(GXGetTexBufferSize(w, h, GX_TF_RGBA8, GX_FALSE, 0));
            bw = w;
            bh = h;
            if (buf == NULL) {
                return 0;
            }
        }
        portTexCopySrcGame(0, 0, w, h);
        GXSetTexCopyDst(w, h, GX_TF_RGBA8, GX_FALSE);
        GXCopyTex(buf, GX_FALSE);
        GXPixModeSync();
        GXTexModeSync();
        GXInitTexObj(&obj, buf, w, h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        if (portWidescreenScaleX() < 0.0f) { /* mirrored: so is the copy, its left the picture's right */
            C_MTXLightFrustum(fr, h / 2.0f - h, h / 2.0f, w / 2.0f, -(w / 2.0f), h / 2.0f / t, 0.5f, 0.5f, 0.5f,
                              0.5f);
        } else {
            C_MTXLightFrustum(fr, h / 2.0f - h, h / 2.0f, -(w / 2.0f), w / 2.0f, h / 2.0f / t, 0.5f, 0.5f, 0.5f,
                              0.5f);
        }
        copied = sFxFrame;
    }
    memcpy(texObj, &obj, sizeof obj);
    memcpy(frustum, fr, sizeof fr);
    return 1;
}

/* The room's ambient effects (remake_fx.cpp's ambientStep): the records of the remake's room effect file carry no
 * story gate of their own, so these are ours:
 * HOLD records never run by themselves (a GameCube effect may still claim one and so light it, on its own story);
 * DARK records stop while the story stands at the world's darkness at the end (Petalburg, Petal Meadows, Boggly Woods
 * and Rogueport). Matched by the GameCube room's name (a prefix; "" any room) and the set's (a prefix; a key is made
 * the player's name first); every gate that matches must pass. FROM records run
 * from story `story` on, AT records only at it, NOT_AT records at every other step. $TTYD_REMAKE_FX_AMBIENT=2 draws
 * every record. */
enum { AMB_HOLD, AMB_DARK, AMB_FROM, AMB_AT, AMB_NOT_AT };
typedef struct AmbGate {
    const char* map;
    const char* set;
    int kind;
    int story;
} AmbGate;
static const AmbGate kAmbGates[] = {
    /* event sets: the Glitz Pit's arrival balloons and rockets (tou_00, tou_20), its match spotlights (tou_03), the
       Fahr Outpost cannon's searchlights (bom_01) */
    {"", "Eff_EVT_", AMB_HOLD},
    {"tou_03", "#h5402039e7d4869f9", AMB_HOLD}, /* the crowd's flashes in a match */
    /* the Shadow Queen's candles: lit from STG8_END (the GameCube's own events light them in its cutscenes) */
    {"las_29", "#h9490e5fefe4d2c46", AMB_FROM, STORY_STG8_END_AFTER_THE_BATTLE},
    /* its ring flames on the candlesticks: the GameCube's own flames hi1..hi66 sit on the same candles and follow
       the script; drawn too, every candle had a second, blue flame beside it. las_30 has no GameCube flames: its ring
       flames stay */
    {"las_29", "#hf93ae8e43baeb383", AMB_HOLD},
    {"gor_02", "#h8bca6138433bb8d2", AMB_HOLD},   /* Merlon's ball while he powers a partner up */
    {"gor_02", "#h938b5f45a54d89ca", AMB_HOLD},    /* his power-up smoke */
    {"tik_11", "#h00d1ac931ee5ff1e", AMB_HOLD},    /* the same in the sewers' Merlon room */
    /* the X-Naut alarm (evt_emergency at STG7_25, as remake_3d_rooms_aji.inc's kLinkAjiAlarm): aji_08's red pair
       then, the plain pair at every other step */
    {"aji_08", "#h3c355e60eb1780a8", AMB_AT, STORY_STG7_25_THE_LAST_MAIL},
    {"aji_08", "#hf648c51540b91de0", AMB_AT, STORY_STG7_25_THE_LAST_MAIL},
    {"aji_08", "#h2de287f41b3ed03c", AMB_NOT_AT, STORY_STG7_25_THE_LAST_MAIL},
    {"aji_08", "#h3616dc7a9b762464", AMB_NOT_AT, STORY_STG7_25_THE_LAST_MAIL},
    {"nok_", "Eff_nok_ENV_", AMB_DARK},
    {"hei_01", "Eff_nok_ENV_Butterfly", AMB_DARK},
    {"hei_", "#h8f0960af54cb02d4", AMB_DARK},
    {"pik_", "#ha64d190c595f9d1a", AMB_DARK},
    {"pik_", "#h9dc7a82155a08966", AMB_DARK},
    {"mri_00", "Eff_mri_ENV_", AMB_DARK},
    {"gor_0", "#hcf53aede900eda01", AMB_DARK}, /* (the epilogue keeps them) */
};

int portRemakeFxAmbientGate(const char* name, const char* set) {
    const char* map = gp->currentMapName;
    size_t i;
    (void)name;
    for (i = 0; i < sizeof kAmbGates / sizeof kAmbGates[0]; i++) {
        const AmbGate* g = &kAmbGates[i];
        const char* gs = rtNameOf(g->set); /* (a key: the player's name, still a prefix) */
        if (strncmp(map, g->map, strlen(g->map)) != 0 || strncmp(set, gs, strlen(gs)) != 0) {
            continue;
        }
        const s32 story = swStoryPeek();
        if (g->kind == AMB_HOLD || (g->kind == AMB_DARK && story >= STORY_STG8_15_GRODUS &&
                                    story <= STORY_STG8_16_SHADOW_QUEEN) ||
            (g->kind == AMB_FROM && story < g->story) || (g->kind == AMB_AT && story != g->story) ||
            (g->kind == AMB_NOT_AT && story == g->story)) {
            return 0;
        }
    }
    return 1;
}

void portRemakeFxFrame(void) {
    unsigned ids[256];
    float centres[256 * 3];
    int i, n;
    /* effects that ended without effDelete (their entry cleared by hand) */
    for (i = 0; i < sBoundN;) {
        if (!(sBound[i].effect->flags & EFFECT_FLAG_IN_USE)) {
            portRemakeFxStop(sBound[i].effect);
            sBound[i] = sBound[--sBoundN];
        } else {
            i++;
        }
    }
    /* the effects that moved: their work's copy of the starting place (fxFindPos), followed */
    for (i = 0; i < sBoundN; i++) {
        FxBound* b = &sBound[i];
        const unsigned char* w = (const unsigned char*)b->effect->userdata;
        float v[3];
        static int follow = -1;
        if (follow < 0) {
            const char* e = getenv("TTYD_REMAKE_FX_FOLLOW");
            follow = !(e != NULL && e[0] == '0');
        }
        if (w == NULL || b->posOff == -1 || !follow) {
            continue;
        }
        if (b->posOff == -2) {
            fxFindPos(b, 1);
            continue;
        }
        memcpy(v, w + b->posOff, sizeof v);
        portRemakeFxMove(b->effect, v[0], v[1], v[2]);
    }
    sFxFrame++;
    {
        /* the room's own effects (remake_fx.cpp's ambientStep): with the remake effects, in a field room */
        static int ambient = -1;
        if (ambient < 0) {
            const char* e = getenv("TTYD_REMAKE_FX_AMBIENT");
            ambient = !(e != NULL && e[0] == '0');
        }
        portRemakeFxAmbient(ambient && fxOn());
    }
    /* (a room's own effects as well: las_29 places 132) */
    n = portRemakeFxTick(fxArea(), gp->inBattle != 0, ids, centres, 256);
    for (i = 0; i < n && !portRemakeLookHeld(); i++) { /* (none drawn under the live toggle's GameCube look) */
        Vec c;
        c.x = centres[i * 3];
        c.y = centres[i * 3 + 1];
        c.z = centres[i * 3 + 2];
        /* (in its effect's camera: the item-get backdrop's is 5, over the world) */
        dispEntry((CameraId)portRemakeFxCamOf(ids[i]), dispCalcZ(&c), 2, fxDisp, (void*)(size_t)ids[i]);
    }
}
