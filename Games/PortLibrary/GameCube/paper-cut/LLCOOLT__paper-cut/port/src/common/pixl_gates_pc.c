/* Pixls v2: each Pixl's own gates (optional content placed per room: port/include/port/pixl.h PixlGate) and the
 * effect models (pixlFxModel). A gate is drawn from the linked disc's model, saved in its Pixl's GSWF range
 * (save_words.h PIXL_GATES: 32 a Pixl, bit b solved, b + 16 its reward taken), solved by its Pixl's ability
 * (pixlGateHit), and, as a barrier, keeps Mario out of its cylinder until solved or while he lacks its kind's state.
 * Gates are only placed while their Pixl is the one out (the follower of that host's place), or a co-op player 3's
 * or 4's companion wears it and can use its ability from there (PixlDef.companionOk), so a room without Pixls is the
 * game's own. */
#include "port/pixl.h"
#include "port/player_menu.h" /* portCoopPixlOf */
#include "port/save_words.h"
#include "port/spm.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <dolphin/mtx.h>
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/itemdrv.h"
#include "driver/swdrv.h"
#include "mario/mario.h"
#include "mario/mario_cam.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

#define GATES_MAX 24
#define FX_MAX 8

_Static_assert(PORT_GSWF_PIXL_GATES_LAST - PORT_GSWF_PIXL_GATES_FIRST + 1 >= 32 * (PIXL_COUNT - 1),
               "Pixl gates' flags: save_words.h");

static int flagOf(int which, int bit) {
    return PORT_GSWF_PIXL_GATES_FIRST + (which - 1) * 32 + bit;
}

int pixlGateSolved(int which, int bit) {
    return which > 0 && which < PIXL_COUNT && bit >= 0 && bit < 32 && swGet(flagOf(which, bit));
}

/* ---------------------------------------------------------------- a disc model as a pose of the game's */

typedef struct {
    int pose1;    /* + 1, 0 none */
    char as[80];  /* the name it was given to the game as */
} Model;

/* file: a linked disc's model (portSpmModelInstall), or "ttyd:<name>", the game's own a/<name> as it is */
static int modelMake(Model* m, const char* file, const char* anim) {
    char why[160];
    int id;
    m->pose1 = 0;
    if (file != NULL && strncmp(file, "ttyd:", 5) == 0) {
        snprintf(m->as, sizeof(m->as), "%s", file + 5);
    } else if (file == NULL || !portSpmModelInstall(file, m->as, sizeof(m->as), why, sizeof(why))) {
        printf("[pixl] model a/%s: not given to the game: %s\n", file != NULL ? file : "-", file != NULL ? why : "-");
        fflush(stdout);
        return 0;
    }
    id = animPoseEntry(m->as, 2);
    if (id < 0) {
        return 0;
    }
    if (anim != NULL) {
        animPoseSetAnim(id, anim, TRUE);
    }
    m->pose1 = id + 1;
    return 1;
}

static int modelValid(const Model* m) {
    AnimationPose* p;
    if (m->pose1 == 0) {
        return 0;
    }
    p = animPoseGetAnimPosePtr(m->pose1 - 1);
    return (p->flags & ANIM_POSE_FLAG_USED) && !strcmp(animPoseGetAnimBaseDataPtr(m->pose1 - 1)->fileName, m->as);
}

static void modelFree(Model* m) {
    if (modelValid(m)) {
        animPoseRelease(m->pose1 - 1);
    }
    m->pose1 = 0;
}

static void modelDraw(const Model* m, float x, float y, float z, float rotY, float scale, float stretchY) {
    Mtx t, r, s, a;
    int xlu;
    if (!modelValid(m)) {
        return;
    }
    /* (a stretched door card stands on its foot: the rig is centred on its middle and drawn twice its file's size,
       64 x 48 about the origin, so its half height is 48 x its height's scale) */
    PSMTXTrans(t, x, y + (stretchY > 0.0f ? 48.0f * scale * stretchY : 0.0f), z);
    PSMTXRotRad(r, 'y', rotY * 3.14159265f / 180.0f);
    PSMTXScale(s, scale, scale * (stretchY > 0.0f ? stretchY : 1.0f), scale);
    PSMTXConcat(t, r, a);
    PSMTXConcat(a, s, a);
    for (xlu = 1; xlu <= 3; xlu++) { /* (a field model's three passes, npcdrv.c) */
        animPoseDrawMtx(m->pose1 - 1, a, xlu, 0.0f, 2.0f);
    }
}

/* ---------------------------------------------------------------- the room's gates */

typedef struct {
    const PixlGate* g;
    int which;
    Model model;
    int solving; /* playing its solvedAnim */
    int hidden;  /* solved and gone */
    int carried; /* hidden for now (pixlGateHide) */
} Placed;

static Placed sPlaced[GATES_MAX];
static int sCount;
static char sRoom[16];
static int sRoomWhich; /* the Pixls whose gates are placed (gatesWanted's three, a byte each) */

static void unplace(void) {
    int i;
    for (i = 0; i < sCount; i++) {
        modelFree(&sPlaced[i].model);
    }
    sCount = 0;
}

static int storyOk(const PixlGate* g) {
    const int s = swByteGet(0);
    return (g->storyMin < 0 || s >= g->storyMin) && (g->storyMax < 0 || s <= g->storyMax);
}

/* A gate whose foot is still the placeholder 0 0 0 (its room's place not surveyed yet: the Pixls' tables keep such
   rows until a placement row gives them one) is never placed: placed, it stood at the room's origin, whatever is
   there (an iPhone showed Dottie's gor_03 door, Super Paper Mario's bare paper-door rig with a developer's "front"
   kanji test picture, floating over Rogueport's drain), and its cylinder was a barrier there. Tests that prove a
   Pixl's ability on such a gate place it all the same with $TTYD_PIXL_GATE_PLACEHOLDERS=1 */
static int placeholder(const PixlGate* g) {
    static int allowed = -1;
    if (allowed < 0) {
        const char* e = getenv("TTYD_PIXL_GATE_PLACEHOLDERS");
        allowed = e != NULL && e[0] == '1';
    }
    return !allowed && g->x == 0.0f && g->y == 0.0f && g->z == 0.0f;
}

static void place(int which) {
    const PixlDef* d = pixlDef(which);
    int i;
    for (i = 0; d != NULL && i < d->gateCount && sCount < GATES_MAX; i++) {
        const PixlGate* g = &d->gates[i];
        Placed* p;
        if (g->map == NULL || strcmp(g->map, sRoom) != 0 || !storyOk(g)) {
            continue;
        }
        if (placeholder(g)) {
            pixlLog(which, "gate %d (%s kind %d) not placed: no place in %s yet (0 0 0)", g->bit,
                    g->model != NULL ? g->model : "-", g->kind, sRoom);
            continue;
        }
        p = &sPlaced[sCount++];
        memset(p, 0, sizeof(*p));
        p->g = g;
        p->which = which;
        p->hidden = pixlGateSolved(which, g->bit) && !g->keepSolved;
        if (g->model != NULL && !p->hidden) {
            modelMake(&p->model, g->model, pixlGateSolved(which, g->bit) ? g->solvedAnim : g->idle);
        }
        pixlLog(which, "gate %d (%s kind %d) placed at %.0f %.0f %.0f%s", g->bit, g->model != NULL ? g->model : "-",
                g->kind, g->x, g->y, g->z, pixlGateSolved(which, g->bit) ? ", solved" : "");
    }
}

static void giveReward(const PixlGate* g, int which, const float xyz[3]) {
    char name[24];
    if (g->reward == 0 || pixlGateSolved(which, g->bit + 16)) {
        return;
    }
    snprintf(name, sizeof(name), "pixl_g%d_%d", which, g->bit);
    if (g->reward == ITEM_STAR_PIECE || g->reward == ITEM_SHINE_SPRITE) {
        /* (the game's fixed totals stay; Dazzle's 100, completion, the randomizer) */
        pixlLog(which, "gate %d reward refused (Star Piece / Shine Sprite): 5 coins instead", g->bit);
        for (int n = 0; n < 5; n++) {
            itemEntry(xyz[0], xyz[1] + 10.0f, xyz[2], NULL, ITEM_COIN, ITEM_ENTRY_BOUNCE, -1, NULL);
        }
        swSet(flagOf(which, g->bit + 16));
        return;
    }
    if (g->reward > 0) {
        itemEntry(xyz[0], xyz[1] + 10.0f, xyz[2], name, g->reward, ITEM_ENTRY_BOUNCE, flagOf(which, g->bit + 16), NULL);
    } else {
        int n;
        for (n = 0; n < -g->reward && n < 20; n++) {
            itemEntry(xyz[0], xyz[1] + 10.0f, xyz[2], NULL, ITEM_COIN, ITEM_ENTRY_BOUNCE, -1, NULL);
        }
        swSet(flagOf(which, g->bit + 16));
    }
    pixlLog(which, "gate %d reward %d", g->bit, g->reward);
}

static void solve(Placed* p) {
    const PixlGate* g = p->g;
    const float at[3] = {g->x, g->y, g->z};
    if (pixlGateSolved(p->which, g->bit)) {
        return;
    }
    swSet(flagOf(p->which, g->bit));
    pixlLog(p->which, "gate %d solved", g->bit);
    if (g->solvedAnim != NULL && modelValid(&p->model)) {
        animPoseSetAnim(p->model.pose1 - 1, g->solvedAnim, TRUE);
        p->solving = 1;
    } else if (!g->keepSolved) {
        modelFree(&p->model);
        p->hidden = 1;
    }
    if (g->kind != PIXL_GATE_GRAB) { /* (a grabbed thing's reward lands where it's thrown: pixlGateReward) */
        giveReward(g, p->which, at);
    }
    if (g->solved != NULL) {
        g->solved(g, p->which);
    }
}

void pixlGateReward(const PixlGate* g, const float xyz[3]) {
    int i;
    for (i = 0; i < sCount; i++) {
        if (sPlaced[i].g == g) {
            solve(&sPlaced[i]);
            giveReward(g, sPlaced[i].which, xyz);
            return;
        }
    }
}

void pixlGateHide(const PixlGate* g, int hidden) {
    int i;
    for (i = 0; i < sCount; i++) {
        if (sPlaced[i].g == g) {
            sPlaced[i].carried = hidden;
        }
    }
}

static float dist2(const PixlGate* g, const float xyz[3]) {
    const float dx = g->x - xyz[0], dz = g->z - xyz[2];
    return dx * dx + dz * dz;
}

static int inHeight(const PixlGate* g, const float xyz[3], float r) {
    const float h = g->h > 0.0f ? g->h : 60.0f;
    return xyz[1] + r >= g->y && xyz[1] - r <= g->y + h;
}

int pixlGateHit(int kind, const float xyz[3], float r) {
    int i, n = 0;
    for (i = 0; i < sCount; i++) {
        Placed* p = &sPlaced[i];
        const float reach = r + p->g->r;
        if (p->g->kind != kind || pixlGateSolved(p->which, p->g->bit) || dist2(p->g, xyz) > reach * reach ||
            !inHeight(p->g, xyz, r)) {
            continue;
        }
        solve(p);
        n++;
    }
    return n;
}

const PixlGate* pixlGateNear(int kind, const float xyz[3], float r) {
    const PixlGate* best = NULL;
    float bd = 0.0f;
    int i;
    for (i = 0; i < sCount; i++) {
        const Placed* p = &sPlaced[i];
        const float d = dist2(p->g, xyz);
        if (p->g->kind == kind && !pixlGateSolved(p->which, p->g->bit) && d <= (r + p->g->r) * (r + p->g->r) &&
            (best == NULL || d < bd)) {
            best = p->g;
            bd = d;
        }
    }
    return best;
}

/* the state that lets Mario through a pass-through kind */
static unsigned passState(int kind) {
    switch (kind) {
        case PIXL_GATE_THIN:
            return PIXL_STATE_THIN;
        case PIXL_GATE_SMALL:
            return PIXL_STATE_SMALL;
        case PIXL_GATE_HAZARD:
            return PIXL_STATE_RIDE;
        case PIXL_GATE_SPEED:
            return PIXL_STATE_FAST;
        default:
            return 0;
    }
}

/* the barriers: Mario pushed back out of an unsolved blocking gate's cylinder; 1 if pushed */
int pixlBarrierPush(void) {
    MarioWork* mario = marioGetPtr();
    int i, pushed = 0;
    if (mario == NULL) {
        return 0;
    }
    for (i = 0; i < sCount; i++) {
        const PixlGate* g = sPlaced[i].g;
        const unsigned pass = passState(g->kind);
        const float at[3] = {mario->position.x, mario->position.y, mario->position.z};
        float d2, d, r;
        if (!g->block || (pass == 0 && pixlGateSolved(sPlaced[i].which, g->bit)) || (pass != 0 && (pixlState() & pass))) {
            continue;
        }
        r = g->r + 12.0f; /* (Mario's own width) */
        d2 = dist2(g, at);
        if (d2 >= r * r || !inHeight(g, at, 0.0f)) {
            continue;
        }
        d = sqrtf(d2);
        if (d < 0.01f) {
            mario->position.x = g->x + r;
        } else {
            mario->position.x = g->x + (at[0] - g->x) * r / d;
            mario->position.z = g->z + (at[2] - g->z) * r / d;
        }
        pushed = 1;
    }
    return pushed;
}

/* ---------------------------------------------------------------- effect models */

typedef struct {
    Model model;
    float xyz[3];
    float scale, rotY;
    int frames; /* drawn so long (until its animation's first loop ends) */
    int keep;   /* until pixlFxModelEnd */
} Fx;

static Fx sFx[FX_MAX];

int pixlFxModel(const char* model, const char* anim, const float xyz[3], float scale, float rotY) {
    int i;
    for (i = 0; i < FX_MAX && modelValid(&sFx[i].model); i++) {
    }
    if (i == FX_MAX || xyz == NULL || !modelMake(&sFx[i].model, model, anim)) {
        return -1;
    }
    memcpy(sFx[i].xyz, xyz, sizeof(sFx[i].xyz));
    sFx[i].scale = scale > 0.0f ? scale : 1.0f;
    sFx[i].rotY = rotY;
    sFx[i].frames = 0;
    sFx[i].keep = 0;
    return i;
}

void pixlFxModelMove(int handle, const float xyz[3]) {
    if (handle >= 0 && handle < FX_MAX && xyz != NULL) {
        memcpy(sFx[handle].xyz, xyz, sizeof(sFx[handle].xyz));
    }
}

void pixlFxModelKeep(int handle) {
    if (handle >= 0 && handle < FX_MAX) {
        sFx[handle].keep = 1;
    }
}

/* A handle that is moved or ended later is its owner's: kept (pixlFxModelKeep) from the call that made it. Barry's
   ring, his arrow, Thoreau's carried block and Fleep's light were not: freed at their animation's first loop end,
   the ring vanished after a moment and a later End freed whatever had taken the slot. Only a kept one ends here. */
void pixlFxModelEnd(int handle) {
    if (handle >= 0 && handle < FX_MAX && sFx[handle].keep) {
        modelFree(&sFx[handle].model);
    }
}

/* ---------------------------------------------------------------- each frame and the draw */

static void disp(CameraId cam, void* param) {
    int i;
    (void)cam;
    /* the room's gates stay in the room: in a battle only the effect models draw (Carrie's hei_01 ? block stood on the
       battle stage) */
    for (i = 0; param == NULL && i < sCount; i++) {
        const PixlGate* g = sPlaced[i].g;
        if (!sPlaced[i].hidden && !sPlaced[i].carried) {
            modelDraw(&sPlaced[i].model, g->x, g->y, g->z, g->rotY, g->scale > 0.0f ? g->scale : 1.0f, g->stretchY);
        }
    }
    for (i = 0; i < FX_MAX; i++) {
        modelDraw(&sFx[i].model, sFx[i].xyz[0], sFx[i].xyz[1], sFx[i].xyz[2], sFx[i].rotY, sFx[i].scale, 0.0f);
    }
}

/* the Pixls whose gates the room shows: the one out with Mario's, and players 3's and 4's companions' that can use
   their ability from there (their gates are theirs to solve); each once, 0 none */
static void gatesWanted(int battle, int out[3]) {
    int k;
    out[0] = battle ? 0 : pixlOut();
    for (k = 1; k < 3; k++) {
        const int w = battle ? 0 : portCoopPixlOf(k + 1);
        const PixlDef* d = pixlDef(w);
        out[k] = d != NULL && d->companionOk && w != out[0] && (k == 1 || w != out[1]) ? w : 0;
    }
}

void pixlGatesFrame(void) {
    const int battle = gp != NULL && gp->inBattle;
    int want[3], which, i, any = 0;
    if (gp == NULL) {
        return;
    }
    gatesWanted(battle, want);
    which = want[0] | want[1] << 8 | want[2] << 16;
    if (!battle && (strncmp(sRoom, gp->currentMapName, sizeof(sRoom)) != 0 || which != sRoomWhich)) {
        snprintf(sRoom, sizeof(sRoom), "%s", gp->currentMapName);
        sRoomWhich = which;
        unplace();
        for (i = 0; i < 3; i++) {
            if (want[i] != 0) {
                place(want[i]);
            }
        }
    }
    for (i = 0; i < sCount; i++) {
        Placed* p = &sPlaced[i];
        if (p->model.pose1 != 0 && !modelValid(&p->model)) {
            p->model.pose1 = 0; /* (the pool was cleared under it: made again) */
            if (!p->hidden && p->g->model != NULL) {
                modelMake(&p->model, p->g->model, pixlGateSolved(p->which, p->g->bit) ? p->g->solvedAnim : p->g->idle);
            }
        }
        if (modelValid(&p->model)) {
            animPoseMain(p->model.pose1 - 1);
            if (p->solving && animPoseGetLoopTimes(p->model.pose1 - 1) >= 1.0f) {
                p->solving = 0;
                if (!p->g->keepSolved) {
                    modelFree(&p->model);
                    p->hidden = 1;
                } else {
                    animPoseGetAnimPosePtr(p->model.pose1 - 1)->localTimeRate = 0.0f;
                }
            }
            any = 1;
        }
    }
    for (i = 0; i < FX_MAX; i++) {
        if (modelValid(&sFx[i].model)) {
            animPoseMain(sFx[i].model.pose1 - 1);
            if (!sFx[i].keep && (++sFx[i].frames > 600 || animPoseGetLoopTimes(sFx[i].model.pose1 - 1) >= 1.0f)) {
                modelFree(&sFx[i].model);
            } else {
                any = 1;
            }
        }
    }
    if (!battle) {
        pixlBarrierPush();
    }
    if (any) {
        MarioWork* mario = marioGetPtr();
        Vec v = {0.0f, 0.0f, 0.0f};
        if (mario != NULL) {
            v = mario->position;
        }
        dispEntry(battle ? CAMERA_3D : (CameraId)marioGetCamId(), dispCalcZ(&v), 1, disp, battle ? (void*)&sCount : NULL);
    }
}
