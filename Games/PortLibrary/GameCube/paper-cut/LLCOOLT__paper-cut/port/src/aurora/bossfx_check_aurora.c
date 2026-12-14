/* The boss moves' state checks (port/include/port/bossfx_check.h; tests only, $TTYD_BOSSFX_CHECK=1).
 *
 * One move at a time: the engines say when a move is picked (Begin), its target when they know it, and its phases
 * (the same three moments as the sweep's stills: wind-up, release, hit). Each battle frame (battleMain, after) it
 * samples the boss's animation and visibility, the effects alive that weren't before the move, and anything flying
 * (a Magic1 ball, a breath's puffs, the boss's own thrown part, a PM64 prop or swarm the engine reports). 40 frames
 * after the hit (or at the next pick, or the battle's end) it gives its verdict against the expected table. */
#include "port/bossfx_check.h"

#include "port/boss_tells.h"

#include "port/hook_list.h"
#include "port/mod_host.h"

#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/effdrv.h"
#include "eff/n64/eff_breath_fire_n64.h"
#include "eff/n64/eff_magic1_n64.h"
#include "mario/mariost.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

EffectWork* portEffWork(void);                /* effdrv.c */
int portRemakeFxHidden(const void* effect);   /* remake_fx_pc.c: a remake set draws in its place */

#define TYPES 24
#define SLOTS 512
#define EXPECT_MAX 512
#define DONE_MAX 256
#define SAMPLES 1024

typedef struct Expect {
    char game[8];
    char boss[40];
    int move;
    char flags[8]; /* T: something flies from it to a target; M: it runs at the target itself; K: it keeps its pose */
    char types[96]; /* comma list, "-" none; each "Type" or "Type:minLife" */
} Expect;

static Expect sExpect[EXPECT_MAX];
static int sExpectN = -1;

static struct {
    int on;
    char game[8];
    char boss[40];
    int move;
    const BattleUnit* self;
    const BattleUnit* target;
    unsigned begin, hitAt;
    int phases;
    /* anim */
    int haveKey;
    int key0, lastKey;
    unsigned lastState;
    int left, advanced, pm64;
    /* visible */
    int visFrames, visOk;
    float minH, minW;
    const char* why;
    /* fx */
    unsigned char preUsed[SLOTS];
    const void* slotEff[SLOTS];
    int slotType[SLOTS];
    unsigned slotBorn[SLOTS];
    int nTypes;
    char typeName[TYPES][24];
    int typeLife[TYPES];
    int typeRemake[TYPES];
    /* flight: screen places, by frame */
    int nSamples;
    float sx[SAMPLES], sy[SAMPLES];
    /* the boss's own place (melee) */
    int nSelf;
    float selfX[SAMPLES], selfY[SAMPLES];
    /* the tell: its strike, its touch (read as boss_tells.h reads it), its guard; the camera through the strike */
    int strikeKind;
    unsigned strikeAt, touchAt, guardAt;
    const BattleUnit* guardTarget;
    BossStrike strike;
    int camFrames, camBoth, camBoss, camOver;
} S;

static char sDone[DONE_MAX][56];
static int sDoneN;

int portBossFxCheckOn(void) {
    static int on = -1;
    if (on < 0) {
        const char* v = getenv("TTYD_BOSSFX_CHECK");
        on = v != NULL && v[0] == '1';
    }
    return on;
}

static void loadExpect(void) {
    const char* path = getenv("TTYD_BOSSFX_EXPECT");
    FILE* f;
    char line[256];
    sExpectN = 0;
    if (path == NULL || (f = fopen(path, "r")) == NULL) {
        printf("[bossfx] no expected table (%s)\n", path != NULL ? path : "$TTYD_BOSSFX_EXPECT unset");
        fflush(stdout);
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL && sExpectN < EXPECT_MAX) {
        /* game|boss|move|flags|types */
        char* field[5];
        char* p = line;
        int n = 0;
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }
        line[strcspn(line, "\r\n")] = '\0';
        while (n < 5) {
            field[n++] = p;
            p = strchr(p, '|');
            if (p == NULL) {
                break;
            }
            *p++ = '\0';
        }
        if (n < 5) {
            continue;
        }
        {
            Expect* e = &sExpect[sExpectN++];
            snprintf(e->game, sizeof(e->game), "%s", field[0]);
            snprintf(e->boss, sizeof(e->boss), "%s", field[1]);
            e->move = atoi(field[2]);
            snprintf(e->flags, sizeof(e->flags), "%s", field[3]);
            snprintf(e->types, sizeof(e->types), "%s", field[4]);
        }
    }
    fclose(f);
    printf("[bossfx] expected table: %d moves\n", sExpectN);
    fflush(stdout);
}

static const Expect* expectOf(const char* game, const char* boss, int move) {
    int i;
    if (sExpectN < 0) {
        loadExpect();
    }
    for (i = 0; i < sExpectN; i++) {
        if (sExpect[i].move == move && strcmp(sExpect[i].game, game) == 0 && strcmp(sExpect[i].boss, boss) == 0) {
            return &sExpect[i];
        }
    }
    return NULL;
}

int portBossFxProject(const float p[3], float out[2]) {
    CameraEntry* c = camGetPtr(CAMERA_3D);
    float v[3], cx, cy, cw;
    int i;
    if (c == NULL) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        v[i] = c->view[i][0] * p[0] + c->view[i][1] * p[1] + c->view[i][2] * p[2] + c->view[i][3];
    }
    cx = c->projection[0][0] * v[0] + c->projection[0][1] * v[1] + c->projection[0][2] * v[2] + c->projection[0][3];
    cy = c->projection[1][0] * v[0] + c->projection[1][1] * v[1] + c->projection[1][2] * v[2] + c->projection[1][3];
    cw = c->projection[3][0] * v[0] + c->projection[3][1] * v[1] + c->projection[3][2] * v[2] + c->projection[3][3];
    if (c->projection[3][3] == 1.0f && c->projection[3][2] == 0.0f) {
        cw = 1.0f; /* (an orthographic camera) */
    }
    if (cw <= 0.0001f) {
        return 0;
    }
    out[0] = (cx / cw + 1.0f) * 320.0f;
    out[1] = (1.0f - cy / cw) * 240.0f;
    return 1;
}

static void unitMiddle(const BattleUnit* u, float out[3]) {
    out[0] = u->position.x;
    out[1] = u->position.y + (float)u->height * u->sizeMultiplier * 0.5f;
    out[2] = u->position.z;
}

/* the n-th foe of the boss standing (Mario's side) */
static const BattleUnit* foe(int n) {
    int i;
    for (i = 0; _battleWorkPointer != NULL && i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = BattleGetUnitPtr(_battleWorkPointer, i);
        if (u != NULL && u->alliance == 0 && u->currentHp > 0 && !(u->attributeFlags & UNIT_ATTR_INACTIVE) &&
            n-- == 0) {
            return u;
        }
    }
    return NULL;
}

static int unitAlive(const BattleUnit* u) {
    int i;
    for (i = 0; u != NULL && _battleWorkPointer != NULL && i < BATTLE_UNIT_MAX; i++) {
        if (BattleGetUnitPtr(_battleWorkPointer, i) == u) {
            return 1;
        }
    }
    return 0;
}

static int typeIndex(const char* t) {
    int i;
    for (i = 0; i < S.nTypes; i++) {
        if (strcmp(S.typeName[i], t) == 0) {
            return i;
        }
    }
    if (S.nTypes >= TYPES) {
        return -1;
    }
    snprintf(S.typeName[S.nTypes], sizeof(S.typeName[0]), "%s", t);
    S.typeLife[S.nTypes] = 0;
    S.typeRemake[S.nTypes] = 0;
    return S.nTypes++;
}

static void sample(float out[SAMPLES], float outY[SAMPLES], int* n, const float p[3]) {
    float s[2];
    if (*n < SAMPLES && portBossFxProject(p, s)) {
        out[*n] = s[0];
        outY[*n] = s[1];
        (*n)++;
    }
}

static int doneAlready(void) {
    char key[56];
    int i;
    snprintf(key, sizeof(key), "%s|%s|%d", S.game, S.boss, S.move);
    for (i = 0; i < sDoneN; i++) {
        if (strcmp(sDone[i], key) == 0) {
            return 1;
        }
    }
    if (sDoneN < DONE_MAX) {
        snprintf(sDone[sDoneN++], sizeof(sDone[0]), "%s", key);
    }
    return 0;
}

/* the best travel of the flight's samples towards one foe: shares of the way at its first and farthest */
static void travel(const float* xs, const float* ys, int n, float* from, float* to) {
    float b[3], bs[2];
    int k;
    *from = 1.0f;
    *to = 0.0f;
    if (n < 2 || S.self == NULL || !unitAlive(S.self)) {
        return;
    }
    unitMiddle(S.self, b);
    if (!portBossFxProject(b, bs)) {
        return;
    }
    for (k = 0;; k++) {
        const BattleUnit* t = S.target != NULL && unitAlive(S.target) ? (k == 0 ? S.target : NULL) : foe(k);
        float tp[3], ts[2], dx, dy, len2, first = 1.0f, best = 0.0f;
        int i;
        if (t == NULL) {
            break;
        }
        unitMiddle(t, tp);
        if (!portBossFxProject(tp, ts)) {
            continue;
        }
        dx = ts[0] - bs[0];
        dy = ts[1] - bs[1];
        len2 = dx * dx + dy * dy;
        if (len2 < 1.0f) {
            continue;
        }
        for (i = 0; i < n; i++) {
            const float p = ((xs[i] - bs[0]) * dx + (ys[i] - bs[1]) * dy) / len2;
            if (i == 0 || p < first) {
                first = p;
            }
            if (p > best) {
                best = p;
            }
        }
        if (best - first > *to - *from) {
            *from = first;
            *to = best;
        }
    }
}

/* the tell's line ("[bosstell] ...", bossfx_check.h) */
static void tellVerdict(void) {
    static const char* const kKind[] = {"?", "lunge", "stomp", "landing", "everyone", "throw", "cast"};
    const char* kind = S.strikeKind > 0 && S.strikeKind <= 6 ? kKind[S.strikeKind] : "?";
    if (S.strikeAt == 0 || S.guardAt == 0) {
        if (S.guardAt != 0 || S.strikeAt != 0) {
            printf("[bosstell] %s move %d: %s strike %s, guard %s: not read\n", S.boss, S.move, kind,
                   S.strikeAt ? "seen" : "never marked", S.guardAt ? "judged" : "never judged");
        }
        return; /* (a move with no hit: a buff, a form change) */
    }
    {
        const int g = (int)(S.guardAt - S.strikeAt);
        if (S.touchAt == 0) {
            printf("[bosstell] %s move %d: %s strike at 0, touch not read (%s), guard at %d: unmeasured\n", S.boss,
                   S.move, kind,
                   S.strikeKind == BOSS_STRIKE_AREA    ? "nothing flew and its body never reached the first one"
                   : S.strikeKind == BOSS_STRIKE_THROW ? "nothing flew into its target"
                   : S.strike.seen                     ? "its joints never touched"
                                                       : "no joints",
                   g);
        } else {
            const int c = (int)(S.touchAt - S.strikeAt), d = g - c;
            printf("[bosstell] %s move %d: %s strike at 0, touch at %d, guard at %d (its window %d..%d): off %d "
                   "frames %s\n",
                   S.boss, S.move, kind, c, g, g - 7, g, d, d >= -3 && d <= 3 ? "ok" : "FAIL");
        }
    }
    if (S.camFrames > 0) {
        const int pct = S.camBoth * 100 / S.camFrames;
        printf("[bosstell] %s move %d: camera: the boss and its target in the frame %d%% of the strike (the boss %d%%, "
               "its leap over the top %d%%) %s\n",
               S.boss, S.move, pct, S.camBoss * 100 / S.camFrames, S.camOver * 100 / S.camFrames, pct >= 90 ? "ok" : "FAIL");
    }
    fflush(stdout);
}

static void verdict(void) {
    const Expect* e;
    char anim[96], fx[200], vis[96], seen[256];
    size_t at = 0;
    int i, fxOk = 1;
    if (!S.on) {
        return;
    }
    S.on = 0;
    if (doneAlready()) {
        return;
    }
    e = expectOf(S.game, S.boss, S.move);
    /* anim */
    if (S.haveKey == 0) {
        snprintf(anim, sizeof(anim), "anim FAIL (never drawn)");
    } else if (!S.advanced) {
        snprintf(anim, sizeof(anim), "anim FAIL (frozen on %d)", S.lastKey);
    } else if (!S.left && (e == NULL || strchr(e->flags, 'K') == NULL)) {
        snprintf(anim, sizeof(anim), "anim FAIL (stays in its pose %d)", S.key0);
    } else {
        snprintf(anim, sizeof(anim), "anim ok");
    }
    /* what was seen */
    seen[0] = '\0';
    for (i = 0; i < S.nTypes && at + 40 < sizeof(seen); i++) {
        at += (size_t)snprintf(seen + at, sizeof(seen) - at, "%s%s:%d%s", i ? "," : "", S.typeName[i],
                               S.typeLife[i], S.typeRemake[i] ? "+r" : "");
    }
    /* fx */
    if (e == NULL) {
        snprintf(fx, sizeof(fx), "fx FAIL (no expectation; seen %s)", S.nTypes ? seen : "none");
        fxOk = 0;
    } else {
        char list[96], *tok;
        size_t fa = 0;
        snprintf(list, sizeof(list), "%s", strcmp(e->types, "-") == 0 ? "" : e->types);
        fa = (size_t)snprintf(fx, sizeof(fx), "fx %s", list[0] == 0 ? "none " : "");
        for (tok = strtok(list, ","); tok != NULL; tok = strtok(NULL, ",")) {
            char name[32];
            int minLife = 4, j, found = -1;
            char* c = strchr(tok, ':');
            if (c != NULL) {
                *c = '\0';
                minLife = atoi(c + 1);
            }
            snprintf(name, sizeof(name), "%s", tok);
            for (j = 0; j < S.nTypes; j++) {
                if (strcmp(S.typeName[j], name) == 0) {
                    found = j;
                }
            }
            if (found < 0) {
                fa += (size_t)snprintf(fx + fa, sizeof(fx) - fa, "%s(missing) ", name);
                fxOk = 0;
            } else if (S.typeLife[found] < minLife) {
                fa += (size_t)snprintf(fx + fa, sizeof(fx) - fa, "%s(alive %d < %d) ", name, S.typeLife[found],
                                       minLife);
                fxOk = 0;
            } else {
                fa += (size_t)snprintf(fx + fa, sizeof(fx) - fa, "%s ", name);
            }
            if (fa >= sizeof(fx) - 8) {
                break;
            }
        }
        if (strchr(e->flags, 'T') != NULL || strchr(e->flags, 'M') != NULL) {
            float f0, f1;
            const int melee = strchr(e->flags, 'T') == NULL;
            travel(melee ? S.selfX : S.sx, melee ? S.selfY : S.sy, melee ? S.nSelf : S.nSamples, &f0, &f1);
            if (f0 > 0.35f || f1 < 0.65f) {
                fa += (size_t)snprintf(fx + fa, sizeof(fx) - fa, "travel %.2f..%.2f (%d samples) ", f0, f1,
                                       melee ? S.nSelf : S.nSamples);
                fxOk = 0;
            } else {
                fa += (size_t)snprintf(fx + fa, sizeof(fx) - fa, "travel %.2f..%.2f ", f0, f1);
            }
        }
        if (fa > 0 && fa < sizeof(fx) && fx[fa - 1] == ' ') {
            fx[fa - 1] = '\0';
        }
        if (fxOk) {
            strncat(fx, " ok", sizeof(fx) - strlen(fx) - 1);
        } else {
            strncat(fx, " FAIL", sizeof(fx) - strlen(fx) - 1);
        }
    }
    /* visible */
    if (S.visFrames == 0) {
        snprintf(vis, sizeof(vis), "visible FAIL (not sampled)");
    } else if (S.visOk * 10 < S.visFrames * 9) {
        snprintf(vis, sizeof(vis), "visible FAIL (%d of %d frames: %s)", S.visOk, S.visFrames,
                 S.why != NULL ? S.why : "?");
    } else {
        snprintf(vis, sizeof(vis), "visible ok");
    }
    printf("[bossfx] %s move %d: %s / %s / %s\n", S.boss, S.move, anim, fx, vis);
    tellVerdict();
    {
        float f0, f1, m0, m1;
        travel(S.sx, S.sy, S.nSamples, &f0, &f1);
        travel(S.selfX, S.selfY, S.nSelf, &m0, &m1);
        printf("[bossfx] %s move %d seen: %s anim %d->%d%s%s, fx %s, flight %d samples %.2f..%.2f, body %.2f..%.2f, "
               "smallest %.0fx%.0f px\n",
               S.boss, S.move, S.game, S.key0, S.lastKey, S.left ? " (left its pose)" : "",
               S.advanced ? " (advanced)" : "", S.nTypes ? seen : "none", S.nSamples, f0, f1, m0, m1, S.minW, S.minH);
    }
    fflush(stdout);
}

void portBossFxBegin(const char* game, const char* boss, int move, const BattleUnit* self) {
    const EffectWork* ew = portEffWork();
    int i;
    if (!portBossFxCheckOn()) {
        return;
    }
    verdict();
    memset(&S, 0, sizeof(S));
    snprintf(S.game, sizeof(S.game), "%s", game);
    snprintf(S.boss, sizeof(S.boss), "%s", boss);
    S.move = move;
    S.self = self;
    S.begin = gp->retraceCount;
    S.minH = S.minW = 1e9f;
    for (i = 0; ew != NULL && i < ew->count && i < SLOTS; i++) {
        S.preUsed[i] = (ew->entries[i].flags & EFFECT_FLAG_IN_USE) != 0;
        S.slotEff[i] = ew->entries[i].userdata;
    }
    S.on = 1;
}

void portBossFxTarget(const BattleUnit* target) {
    if (S.on && target != NULL && target->alliance == 0) {
        S.target = target;
    }
}

void portBossFxStrike(const BattleUnit* self, int kind) {
    if (!S.on || self != S.self || S.strikeAt != 0) {
        return;
    }
    S.strikeKind = kind;
    S.strikeAt = gp->retraceCount;
    if (kind == BOSS_STRIKE_CAST) {
        S.touchAt = S.strikeAt; /* (its cast pose is what's seen) */
    }
    portBossTellsTrack(self);
    /* (a move on everyone: its first target, the front one) */
    portBossStrikeBegin(&S.strike, self, S.target != NULL ? S.target : foe(0), kind);
}

void portBossFxSeen(const BattleUnit* self) {
    if (!S.on || self != S.self || S.strikeAt == 0 || S.touchAt != 0 || S.strikeKind != BOSS_STRIKE_AREA) {
        return;
    }
    S.touchAt = gp->retraceCount;
}

void portBossFxGuard(const BattleUnit* self, const BattleUnit* target) {
    if (!S.on || self != S.self || S.guardAt != 0) {
        return;
    }
    S.guardAt = gp->retraceCount;
    S.guardTarget = target;
    if (target != NULL && target->alliance == 0 && S.target == NULL) {
        S.target = target;
    }
}

/* a world point in a unit's box (a little round it) */
static int inBox(const BattleUnit* u, const float p[3]) {
    const float halfW = (float)u->width * u->sizeMultiplier * 0.5f + 10.0f;
    const float top = u->position.y + (float)u->height * u->sizeMultiplier + 10.0f;
    return fabsf(p[0] - u->position.x) <= halfW && p[1] >= u->position.y - 6.0f && p[1] <= top;
}

/* the touch of a throw or an attack on everyone: what flies (its thrown part, a ball of magic, a breath) in a foe's
 * box */
static void tellFlight(const float p[3]) {
    int k;
    if (S.strikeAt == 0 || S.touchAt != 0 || (S.strikeKind != BOSS_STRIKE_THROW && S.strikeKind != BOSS_STRIKE_AREA)) {
        return;
    }
    for (k = 0;; k++) {
        const BattleUnit* t = S.strikeKind == BOSS_STRIKE_THROW && S.target != NULL ? (k == 0 ? S.target : NULL)
                                                                                     : foe(k);
        if (t == NULL) {
            break;
        }
        if (inBox(t, p)) {
            S.touchAt = gp->retraceCount;
            return;
        }
    }
}

/* each frame of the strike to its guard: its touch (a strike of the boss's own body), the camera */
static void tellTick(void) {
    const BattleUnit* u = S.self;
    if (S.strikeAt == 0 || (S.guardAt != 0 && gp->retraceCount > S.guardAt + 30u)) {
        return;
    }
    /* (to its guard and a frame or two after: a touch later than that is its target's own reaction to the hit, its
       knock-back into the boss) */
    if (S.touchAt == 0 && S.strikeKind >= BOSS_STRIKE_LUNGE && S.strikeKind <= BOSS_STRIKE_AREA &&
        gp->retraceCount > S.strikeAt && (S.guardAt == 0 || gp->retraceCount <= S.guardAt + 3u) &&
        portBossStrikeContact(&S.strike, u, S.target != NULL ? S.target : foe(0))) {
        S.touchAt = gp->retraceCount;
    }
    {
        /* ($TTYD_BOSSTELL_TRACE=1: its joints each frame of the strike, as the touch reads them) */
        static int trace = -1;
        if (trace < 0) {
            const char* v = getenv("TTYD_BOSSTELL_TRACE");
            trace = v != NULL && v[0] == '1';
        }
        if (trace) {
            float lo = 0.0f, hi = 0.0f, lead = 0.0f, ahead = 0.0f;
            const int n = portBossJointsNow(u, S.strike.dir, &lo, &hi, &lead);
            extern int gPortBossTellsShapes;
            const float riser = portBossRiser(&S.strike, u, &ahead);
            printf("[bosstell] trace %s move %d frame %d: %d %s, low %.1f high %.1f lead %.1f, reach %.1f..%.1f, "
                   "up %.1f, top +%.1f, at %.1f, target %.1f (%dx%d), riser %.1f at %.1f ahead\n",
                   S.boss, S.move, (int)(gp->retraceCount - S.strikeAt), n, gPortBossTellsShapes ? "points" : "origins",
                   lo, hi, lead, S.strike.leadMin,
                   S.strike.leadMax, S.strike.upMax, S.strike.highMax - S.strike.high0, u->position.x,
                   S.target != NULL ? S.target->position.x : 0.0f, S.target != NULL ? (int)S.target->width : 0,
                   S.target != NULL ? (int)S.target->height : 0, riser, ahead);
        }
    }
    if (S.guardAt == 0 || gp->retraceCount <= S.guardAt) {
        static float j[TELLS_JOINTS][3];
        float sp[2];
        const int n = portBossJoints(u, j, TELLS_JOINTS);
        int i, in = 0, both = 0, over = 0;
        for (i = 0; i < n; i++) {
            /* (above the top counts: the shot stays on the theatre's frame, and a leap that goes higher leaves it
               by its own animation, as Sticker Star's Megasparkle Goomba and Super Paper Mario's O'Chunks do) */
            if (portBossFxProject(j[i], sp) && sp[0] >= 0.0f && sp[0] <= 640.0f && sp[1] <= 480.0f) {
                in++;
                over += sp[1] < 0.0f;
            }
        }
        if (n > 0 && over > 0) {
            S.camOver++;
        }
        if (n > 0 && in * 10 >= n * 8) {
            const BattleUnit* t = S.target != NULL ? S.target : foe(0);
            S.camBoss++;
            both = 1;
            if (t != NULL) {
                float mid[3], top[3];
                unitMiddle(t, mid);
                top[0] = t->position.x, top[2] = t->position.z;
                top[1] = t->position.y + (float)t->height * t->sizeMultiplier;
                both = portBossFxProject(mid, sp) && sp[0] >= 0.0f && sp[0] <= 640.0f && sp[1] >= 0.0f &&
                       sp[1] <= 480.0f && portBossFxProject(top, sp) && sp[1] >= 0.0f;
            }
        }
        if (n > 0) {
            S.camFrames++; /* (frames with its joints read: the others can't tell) */
            S.camBoth += both;
        }
    }
}

void portBossFxPhase(const BattleUnit* self, int phase, int in) {
    if (!S.on || self != S.self || phase < 0 || phase > 2) {
        return;
    }
    S.phases |= 1 << phase;
    if (phase == 2 && S.hitAt == 0) {
        S.hitAt = gp->retraceCount + (unsigned)(in > 0 ? in : 0);
    }
}

static void animSample(int key, unsigned state) {
    if (!S.haveKey) {
        S.haveKey = 1;
        S.key0 = key;
    } else {
        if (key != S.key0) {
            S.left = 1;
        }
        if (key == S.lastKey && state != S.lastState) {
            S.advanced = 1;
        }
    }
    S.lastKey = key;
    S.lastState = state;
}

static void visSample(int ok, float w, float h, const char* why) {
    S.visFrames++;
    if (ok && h >= 24.0f && w >= 8.0f) {
        S.visOk++;
    } else {
        S.why = !ok ? why : h < 24.0f ? "too small" : "edge-on or too thin";
    }
    if (h < S.minH) {
        S.minH = h;
    }
    if (w < S.minW) {
        S.minW = w;
    }
}

void portBossFxPm64Draw(const BattleUnit* u, int row, unsigned state, float height, float turn) {
    float a[3], b[3], c[3], sa[2], sb[2], sc[2];
    const float half = height * 0.5f * fabsf(cosf(turn * 0.017453292f));
    if (!S.on || u != S.self) {
        return;
    }
    S.pm64 = 1;
    animSample(row, state);
    /* (its sprite as tall as it is wide, turned by its paper turn: edge-on at 90) */
    a[0] = u->position.x - half, a[1] = u->position.y, a[2] = u->position.z;
    b[0] = u->position.x + half, b[1] = u->position.y, b[2] = u->position.z;
    c[0] = u->position.x, c[1] = u->position.y + height, c[2] = u->position.z;
    if (portBossFxProject(a, sa) && portBossFxProject(b, sb) && portBossFxProject(c, sc)) {
        const int shown = !(u->attributeFlags & UNIT_ATTR_HIDDEN) && u->parts != NULL && u->parts->dispColor.a > 0;
        visSample(shown, fabsf(sb[0] - sa[0]), fabsf(sa[1] - sc[1]), u->parts == NULL ? "no part" : "alpha 0 or hidden");
    }
}

void portBossFxTraveller(const BattleUnit* self, const float pos[3]) {
    if (S.on && self == S.self && (S.phases & 1)) {
        sample(S.sx, S.sy, &S.nSamples, pos);
    }
}

/* each battle frame: the model's pose (not a PM64 boss: its draw reports), the effects, the flights */
static void tick(void) {
    const EffectWork* ew;
    const BattleUnit* u = S.self;
    int i;
    if (!S.on) {
        return;
    }
    if (_battleWorkPointer == NULL || !unitAlive(u) || u->currentHp <= 0) {
        verdict();
        return;
    }
    if (S.hitAt != 0 && (int)(gp->retraceCount - S.hitAt) > 40) {
        verdict();
        return;
    }
    if (gp->retraceCount - S.begin > 1800u) {
        verdict(); /* (30 s with no hit: a move with none, its verdict as it stands) */
        return;
    }
    if (!S.pm64 && u->parts != NULL) {
        /* the model's own pose: its animation and frame; drawn if nothing hides it, its box on the screen */
        const BattleUnitPart* part = u->parts;
        const AnimationPose* pose = animPoseGetAnimPosePtr(part->poseId);
        const int shown = !(u->attributeFlags & UNIT_ATTR_HIDDEN) && !(part->attributes & PART_ATTR_HIDDEN) &&
                          part->dispColor.a > 0 && pose != NULL && !pose->disableDraw;
        float a[3], b[3], c[3], sa[2], sb[2], sc[2];
        if (pose != NULL) {
            unsigned st;
            float fr = pose->rawFrame;
            memcpy(&st, &fr, sizeof(st));
            animSample(pose->animId, st ^ (unsigned)pose->keyframeIdx * 2654435761u);
        }
        a[0] = u->position.x - (float)u->width * u->sizeMultiplier * 0.5f;
        a[1] = u->position.y;
        a[2] = u->position.z;
        b[0] = u->position.x + (float)u->width * u->sizeMultiplier * 0.5f;
        b[1] = u->position.y;
        b[2] = u->position.z;
        c[0] = u->position.x;
        c[1] = u->position.y + (float)u->height * u->sizeMultiplier;
        c[2] = u->position.z;
        if (portBossFxProject(a, sa) && portBossFxProject(b, sb) && portBossFxProject(c, sc)) {
            visSample(shown, fabsf(sb[0] - sa[0]), fabsf(sa[1] - sc[1]),
                      !shown ? (pose == NULL ? "no pose" : part->dispColor.a == 0 ? "alpha 0" : "hidden") : NULL);
        }
    }
    /* the effects new since the pick, by type: how long each lives; flights' places */
    ew = portEffWork();
    for (i = 0; ew != NULL && i < ew->count && i < SLOTS; i++) {
        const EffectEntry* e = &ew->entries[i];
        if (!(e->flags & EFFECT_FLAG_IN_USE)) {
            S.preUsed[i] = 0;
            S.slotType[i] = 0;
            continue;
        }
        if (S.preUsed[i] && e->userdata == S.slotEff[i]) {
            continue; /* (alive before the move) */
        }
        S.preUsed[i] = 0;
        if (S.slotType[i] == 0 || e->userdata != S.slotEff[i]) {
            const int t = typeIndex(e->type != NULL ? e->type : "?");
            S.slotType[i] = t + 1;
            S.slotEff[i] = e->userdata;
            S.slotBorn[i] = gp->retraceCount;
            if (t >= 0 && portRemakeFxHidden(e)) {
                S.typeRemake[t] = 1;
            }
        }
        if (S.slotType[i] > 0) {
            const int t = S.slotType[i] - 1;
            const int life = (int)(gp->retraceCount - S.slotBorn[i]) + 1;
            if (life > S.typeLife[t]) {
                S.typeLife[t] = life;
            }
        }
        if (e->userdata != NULL && e->type != NULL && (S.phases & 1)) {
            float p[3];
            if (strcmp(e->type, "Magic1N64") == 0) {
                const EffMagic1N64Work* w = (const EffMagic1N64Work*)e->userdata;
                p[0] = w->position.x, p[1] = w->position.y, p[2] = w->position.z;
                sample(S.sx, S.sy, &S.nSamples, p);
                tellFlight(p);
            } else if (strcmp(e->type, "BreathFireN64") == 0) {
                const EffBreathFireN64Work* w = (const EffBreathFireN64Work*)e->userdata;
                p[0] = w->pos.x, p[1] = w->pos.y, p[2] = w->pos.z;
                sample(S.sx, S.sy, &S.nSamples, p);
                tellFlight(p);
            } else if (strcmp(e->type, "GarekiN64") == 0) {
                /* (eff_gareki_n64.c's work: the falling rock's place at 0x0, its state at 0x24, 0 while it falls) */
                const float* f = (const float*)e->userdata;
                if (*(const int*)((const char*)e->userdata + 0x24) == 0) {
                    p[0] = f[0], p[1] = f[1], p[2] = f[2];
                    sample(S.sx, S.sy, &S.nSamples, p);
                    tellFlight(p);
                }
            } else if (strcmp(e->type, "FallLeafN64") == 0) {
                /* (eff_fall_leaf_n64.c's work, 0x30 each: its place at 0x4; the first the origin, each leaf off it) */
                const float* o = (const float*)((const char*)e->userdata + 4);
                int k;
                for (k = 1; k < e->count && k < 5; k++) {
                    const float* f = (const float*)((const char*)e->userdata + 0x30 * k + 4);
                    p[0] = o[0] + f[0], p[1] = o[1] + f[1], p[2] = o[2] + f[2];
                    sample(S.sx, S.sy, &S.nSamples, p);
                    tellFlight(p);
                }
            } else if (strcmp(e->type, "PacknBfireN64") == 0) {
                /* (eff_packn_bfire_n64.c's work: its place at 0x4, flown to its target) */
                const float* f = (const float*)((const char*)e->userdata + 4);
                p[0] = f[0], p[1] = f[1], p[2] = f[2];
                sample(S.sx, S.sy, &S.nSamples, p);
            }
        }
    }
    if (S.phases & 1) {
        /* its own other parts in the air (a thrown thing) and its body (a run at the target) */
        const BattleUnitPart* part;
        float p[3];
        for (part = u->parts != NULL ? u->parts->nextPart : NULL; part != NULL; part = part->nextPart) {
            if (!(part->attributes & PART_ATTR_HIDDEN)) {
                BtlUnit_GetPartsPos((BattleUnitPart*)part, &p[0], &p[1], &p[2]);
                sample(S.sx, S.sy, &S.nSamples, p);
                if (!(part->attributes & PART_ATTR_NOT_TARGETABLE) || (part->attributes & PART_ATTR_WORLD_POSITION)) {
                    tellFlight(p);
                }
            }
        }
        unitMiddle(u, p);
        sample(S.selfX, S.selfY, &S.nSelf, p);
    }
}

static void battleMainPost(void) {
    tick();
    if (S.on) {
        tellTick();
    }
}

/* (a move still open as the game ends: its verdict as it stands) */
static void atExit(void) {
    verdict();
}

void portBossFxCheckRegister(void) {
    static int done;
    if (portBossFxCheckOn() && !done) {
        done = 1;
        loadExpect();
        atexit(atExit);
        portModHostAddHook(1, kSlot_battleMain, (void*)battleMainPost);
    }
}
