/* The developer view and noclip (port/include/port/dev_view.h): the room's collision, triggers, exits and
 * hitboxes drawn as lines over the field (a 3D pass of the game's own drawing, through every wall), and Mario
 * flown through the room. Reads the game, changes nothing but Mario's place while noclip is on. */
#include "port/dev_view.h"
#include "port/labs.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/view.h"
#include "driver/camdrv.h"
#include "driver/casedrv.h"
#include "driver/dispdrv.h"
#include "driver/hitdrv.h"
#include "driver/mapdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_bero.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "system.h"
#include <SDL3/SDL.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define FAR_AWAY 2400.0f   /* collision past this far from Mario isn't drawn (the line budget) */
#define MAX_VERTS 60000    /* one GXBegin's (u16), a multiple of 2 */
#define MAX_LINES 120000   /* a frame's lines at most */
#define NOCLIP_SPEED 6.0f  /* units a frame, at the stick's edge (R: 3 times) */

static int* sOn;
static int* sParts;
static int sNoclip;
static unsigned sLines;       /* the frame's lines drawn so far */
static int sVerts;            /* in the open GXBegin */
static SDL_SpinLock sListLock;
static char sList[4096];

static void declare(void) {
    if (sOn == NULL) {
        sOn = portSettingsDeclare("dev_view", 0, 0, 1);
        sParts = portSettingsDeclare("dev_view_parts", 15, 0, 15);
    }
}

const char* portDevViewRefusal(int noclip) {
    if (!portLabOn("dev_tools")) {
        return "The developer view is in Labs."; /* (its rows hidden too: only a test's call gets this far) */
    }
    if (portStateSyncOn() || portStateSyncLinked() || portStateSyncHostWorld()) {
        return "Not while playing online.";
    }
    if (noclip && portReplayActive()) {
        return "Not in a replay.";
    }
    return NULL;
}

int portNoclipSet(int on) {
    if (on && portDevViewRefusal(1) != NULL) {
        return 0;
    }
    if (on && !sNoclip) {
        portPracticeTaint(); /* (flying past the story's walls: practice) */
    }
    sNoclip = on != 0;
    printf("[devview] noclip %s\n", sNoclip ? "on" : "off");
    fflush(stdout);
    return 1;
}

int portNoclipOn(void) {
    return sNoclip;
}

int portNoclipStep(struct MarioWork* wp) {
    const CameraEntry* cam;
    float fx, fz, d, sx, sy, speed;
    u32 held;
    if (!sNoclip) {
        return 0;
    }
    if (portDevViewRefusal(1) != NULL) {
        sNoclip = 0; /* (a session began, a replay started) */
        return 0;
    }
    if (wp->flags & MARIO_FLAG_CTRL_OFF) {
        return 0; /* a scene moves him: its own way */
    }
    cam = camGetPtr(CAMERA_3D);
    fx = cam->cameraAt.x - cam->cameraPos.x;
    fz = cam->cameraAt.z - cam->cameraPos.z;
    d = sqrtf(fx * fx + fz * fz);
    if (d < 0.001f) {
        fx = 0.0f;
        fz = -1.0f;
    } else {
        fx /= d;
        fz /= d;
    }
    sx = (float)keyGetStickX(0) / 72.0f;
    sy = (float)keyGetStickY(0) / 72.0f;
    sx = sx > 1.0f ? 1.0f : sx < -1.0f ? -1.0f : sx;
    sy = sy > 1.0f ? 1.0f : sy < -1.0f ? -1.0f : sy;
    if (portViewMirrored()) {
        sx = -sx;
    }
    held = keyGetButton(0);
    speed = NOCLIP_SPEED * ((held & PAD_TRIGGER_R) ? 3.0f : 1.0f);
    /* across: the camera's right (-fz, fx); forward: (fx, fz) */
    wp->position.x += (-fz * sx + fx * sy) * speed;
    wp->position.z += (fx * sx + fz * sy) * speed;
    if (held & PAD_BUTTON_A) {
        wp->position.y += speed;
    }
    if (held & PAD_BUTTON_B) {
        wp->position.y -= speed;
    }
    if (sx * sx + sy * sy > 0.04f) {
        /* he faces where he goes, as walking does */
        wp->targetYaw = wp->moveDirection = atan2f(-fz * sx + fx * sy, -(fx * sx + fz * sy)) * (180.0f / 3.14159265f);
    }
    wp->airTimer = 0;
    wp->jumpVelocityY = 0.0f;
    wp->lastGroundPos = wp->position;
    wp->fallStartPos = wp->position;
    return 1;
}

/* --- the drawing --- */

static void lineState(void) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE); /* through every wall */
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0, 0, 0, 0});
    GXSetCullMode(GX_CULL_NONE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
}

/* the vertices left in the GXBegin batch open now (each batch up to MAX_VERTS of the frame's sVerts) */
static int sBatchLeft;

static int lineRoom(void) {
    return sLines < MAX_LINES;
}

static void line(const Vec* a, const Vec* b, u32 rgba) {
    if (sLines >= MAX_LINES) {
        return;
    }
    if (sBatchLeft == 0) {
        return;
    }
    GXPosition3f32(a->x, a->y, a->z);
    GXColor4u8((u8)(rgba >> 24), (u8)(rgba >> 16), (u8)(rgba >> 8), (u8)rgba);
    GXPosition3f32(b->x, b->y, b->z);
    GXColor4u8((u8)(rgba >> 24), (u8)(rgba >> 16), (u8)(rgba >> 8), (u8)rgba);
    sBatchLeft -= 2;
    sLines++;
}

/* GX needs the vertex count up front: the lines are counted first (count pass), then drawn in batches of the
   exact counts (draw pass) */
static int sCounting;
static unsigned sCounted;

static void emit(const Vec* a, const Vec* b, u32 rgba) {
    if (sCounting) {
        sCounted++;
        return;
    }
    if (sBatchLeft == 0 && sVerts > 0) {
        const int n = sVerts > MAX_VERTS ? MAX_VERTS : sVerts;
        GXBegin(GX_LINES, GX_VTXFMT0, (u16)n);
        sBatchLeft = n;
        sVerts -= n;
    }
    line(a, b, rgba);
}

static int isExit(const char* name) {
    int i;
    for (i = 0; i < 16 && BeroINFOARR[i] != NULL; i++) {
        if (BeroINFOARR[i]->hitName != NULL && strcmp(BeroINFOARR[i]->hitName, name) == 0) {
            return 1;
        }
    }
    return 0;
}

static u32 colourOf(HitEntry* hit, int* part) {
    const char* name = hitGetName(hit);
    const s32 attr = hit->attributes;
    if (name != NULL && isExit(name)) {
        *part = PORT_DEV_VIEW_EXITS;
        return 0xFF40FFE0u;
    }
    if (caseCheckHitObj(hit) != NULL) {
        *part = PORT_DEV_VIEW_TRIGGERS;
        return 0x40FF60E0u;
    }
    *part = PORT_DEV_VIEW_COLLISION;
    if (attr & (HIT_ATTR_SPIKES | HIT_ATTR_DAMAGE_LIQUID | HIT_ATTR_DAMAGE_RETURN | HIT_ATTR_DEEP_WATER)) {
        return 0xFF5040C0u;
    }
    if (attr & HIT_ATTR_SHALLOW_WATER) {
        return 0x4090FFB0u;
    }
    if (attr & HIT_ATTR_MOBJ) {
        return 0xFFE040C0u;
    }
    if (attr & HIT_ATTR_PASS_THROUGH) {
        return 0xA0A0A060u;
    }
    return 0x60E0FF80u;
}

static void collision(int parts, const Vec* around) {
    MapWork* wp = mapGetWork();
    MapEntry* entry = wp->entries;
    s32 i, j, k;
    for (i = 0; i < wp->entries->count && i < 2; entry++, i++) {
        HitEntry* hit = entry->hitEntries;
        for (j = 0; hit != NULL && j < entry->hitNumJoints; j++, hit++) {
            int part;
            u32 rgba;
            if (hit->joint == NULL || hit->joint->partCount == 0 || (hit->flags & (HIT_FLAG_OFF | HIT_FLAG_DELETED)) ||
                hit->vectors == NULL) {
                continue;
            }
            rgba = colourOf(hit, &part);
            if (!(parts & part)) {
                continue;
            }
            if (part == PORT_DEV_VIEW_COLLISION) {
                const float dx = hit->centerWorld.x - around->x, dz = hit->centerWorld.z - around->z;
                if (sqrtf(dx * dx + dz * dz) - hit->radius > FAR_AWAY) {
                    continue;
                }
            }
            for (k = 0; k < hit->vectorCount && lineRoom(); k++) {
                const HitVector* v = &hit->vectors[k];
                emit(&v->v0, &v->v1, rgba);
                emit(&v->v1, &v->v2, rgba);
                emit(&v->v2, &v->v0, rgba);
            }
        }
    }
}

/* a standing cylinder: two rings of 12 and 4 uprights */
static void cylinder(const Vec* at, float r, float h, u32 rgba) {
    int i;
    for (i = 0; i < 12; i++) {
        const float a0 = (float)i * (6.2831853f / 12.0f), a1 = (float)(i + 1) * (6.2831853f / 12.0f);
        Vec p0 = {at->x + cosf(a0) * r, at->y, at->z + sinf(a0) * r};
        Vec p1 = {at->x + cosf(a1) * r, at->y, at->z + sinf(a1) * r};
        Vec q0 = p0, q1 = p1;
        q0.y += h;
        q1.y += h;
        emit(&p0, &p1, rgba);
        emit(&q0, &q1, rgba);
        if (i % 3 == 0) {
            emit(&p0, &q0, rgba);
        }
    }
}

static void hitboxes(void) {
    MarioWork* mario = marioGetPtr();
    NpcWork* npcs = npcGetWorkPtr();
    s32 i;
    {
        const float w = mario->wPlayerCollisionBox.z > 1.0f ? mario->wPlayerCollisionBox.z : 20.0f;
        const float h = mario->wPlayerCollisionBox.y > 1.0f ? mario->wPlayerCollisionBox.y : 37.0f;
        cylinder(&mario->position, w * 0.5f, h, 0xFFFFFFE0u);
    }
    for (i = 0; npcs != NULL && npcs->entries != NULL && i < npcs->total; i++) {
        const NpcEntry* npc = &npcs->entries[i];
        if ((npc->flags & (NPC_FLAG_USED | NPC_FLAG_ACTIVE)) != (NPC_FLAG_USED | NPC_FLAG_ACTIVE)) {
            continue;
        }
        cylinder(&npc->position, npc->width * 0.5f, npc->height, (npc->flags & NPC_FLAG_ENEMY) ? 0xFF6060E0u : 0xFFC080E0u);
    }
}

static void drawAll(void) {
    const int parts = *sParts;
    const Vec around = marioGetPtr()->position;
    if (parts & (PORT_DEV_VIEW_COLLISION | PORT_DEV_VIEW_TRIGGERS | PORT_DEV_VIEW_EXITS)) {
        collision(parts, &around);
    }
    if (parts & PORT_DEV_VIEW_HITBOXES) {
        hitboxes();
    }
}

static void devDisp(CameraId camId, void* param) {
    const CameraEntry* cam = camGetPtr(camId);
    (void)param;
    /* count, then draw the same lines in batches of the counts */
    sCounting = 1;
    sCounted = 0;
    sLines = 0;
    drawAll();
    sCounting = 0;
    if (sCounted == 0) {
        return;
    }
    lineState();
    GXLoadPosMtxImm((MtxPtr)cam->view, 0);
    sVerts = (int)(sCounted > MAX_LINES ? MAX_LINES : sCounted) * 2;
    sBatchLeft = 0;
    sLines = 0;
    drawAll();
}

/* the page's list: the room's exits and triggers */
static void listRoom(void) {
    static const char* const kConds[] = {"stand on", "not on",   "under",      "not under", "jump off",
                                         "on + A",   "on + down", "on + up",   "in front",  "front + A",
                                         "push",     "no push",  "push + A",   "hammer",    "hammer 2",
                                         "bomb",     "head",     "function",   "flag",      "local flag"};
    char text[sizeof(sList)];
    size_t n = 0;
    int i;
    text[0] = '\0';
    for (i = 0; i < 16 && BeroINFOARR[i] != NULL; i++) {
        const BeroEntry* b = BeroINFOARR[i];
        n += (size_t)snprintf(text + n, n < sizeof(text) ? sizeof(text) - n : 0, "exit %s -> %s %s\n",
                              b->hitName != NULL ? b->hitName : "-", b->nextMapName != NULL ? b->nextMapName : "-",
                              b->nextBeroName != NULL ? b->nextBeroName : "");
        if (n >= sizeof(text)) {
            break;
        }
    }
    for (i = 0; i < 64 && n < sizeof(text); i++) {
        const CaseEntry* c = caseIdToPtr(i);
        int cond;
        if (c == NULL || !(c->flags & CASE_ENTRY_FLAG_IN_USE) || c->hitObjName[0] == '\0' || isExit(c->hitObjName)) {
            continue;
        }
        cond = c->conditionId & 0xFF;
        n += (size_t)snprintf(text + n, sizeof(text) - n, "trigger %s (%s)\n", c->hitObjName,
                              cond >= 0 && cond < 20 ? kConds[cond] : "?");
    }
    SDL_LockSpinlock(&sListLock);
    memcpy(sList, text, sizeof(sList));
    sList[sizeof(sList) - 1] = '\0';
    SDL_UnlockSpinlock(&sListLock);
}

int portDevViewList(char* out, int size) {
    int lines = 0;
    const char* p;
    SDL_LockSpinlock(&sListLock);
    snprintf(out, (size_t)size, "%s", sList);
    SDL_UnlockSpinlock(&sListLock);
    for (p = out; *p != '\0'; p++) {
        lines += *p == '\n';
    }
    return lines;
}

void portDevViewFrame(void) {
    static unsigned sFrame;
    static int sShown = -1;
    int shown;
    declare();
    shown = *sOn && portDevViewRefusal(0) == NULL;
    if (shown != sShown) { /* (tests: the view switched on or off where a player does it) */
        if (sShown >= 0 || shown) {
            printf("[devview] view %s (parts %d)\n", shown ? "on" : "off", *sParts);
            fflush(stdout);
        }
        sShown = shown;
    }
    if (!*sOn || !portLabOn("dev_tools") || portDevViewRefusal(0) != NULL || gp == NULL || seqGetSeq() != SEQ_GAME ||
        gp->inBattle) {
        if (sNoclip && portDevViewRefusal(1) != NULL) {
            portNoclipSet(0);
        }
        return;
    }
    if (sFrame++ % 15 == 0) {
        listRoom();
    }
    dispEntry(CAMERA_3D, 1.0e7f, 2, devDisp, NULL); /* (translucent, past the rest: drawn last) */
}
