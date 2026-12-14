/* In-world mode NPCs never in the story's way (port/include/port/world_npc_clear.h): the spot check every placed
 * person of ours passes, and the audit of each one standing in a story room (its talk reach against the ways out,
 * the A spots and the game's people), mended at once when it fails. */
#include "port/world_npc_clear.h"
#include "port/mods.h"
#include "data/npc_data.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/casedrv.h"
#include "driver/hitdrv.h"
#include "driver/itemdrv.h"
#include "driver/mobjdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_bero.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int portCaseCount(void); /* driver/casedrv.c: the case table's slots, for caseIdToPtr */
MapObjectWork* portMobjGetWork(void);
ItemWork* portItemGetWork(void);

int portWorldNpcIsOurs(const char* name) {
    return name != NULL && (strncmp(name, "pc_", 3) == 0 || strncmp(name, "pb_", 3) == 0 || strncmp(name, "pg_", 3) == 0);
}

/* --- a talk reach apart from the body (world_npc_clear.h) ------------------------------------------------- */

#define TALK_EXTRA_MAX 8
static struct {
    char name[32];
    float extra;
} sTalkExtra[TALK_EXTRA_MAX];
static int sTalkExtraCount;

void portNpcSetTalkExtra(const char* name, float extra) {
    int i;
    if (name == NULL) {
        return;
    }
    for (i = 0; i < sTalkExtraCount; i++) {
        if (strcmp(sTalkExtra[i].name, name) == 0) {
            sTalkExtra[i].extra = extra;
            return;
        }
    }
    if (sTalkExtraCount < TALK_EXTRA_MAX && extra > 0.0f) {
        snprintf(sTalkExtra[sTalkExtraCount].name, sizeof(sTalkExtra[0].name), "%s", name);
        sTalkExtra[sTalkExtraCount++].extra = extra;
    }
}

float portNpcTalkExtra(const struct NpcEntry* npc) {
    int i;
    if (sTalkExtraCount == 0 || npc == NULL || !portWorldNpcIsOurs(npc->description)) {
        return 0.0f;
    }
    for (i = 0; i < sTalkExtraCount; i++) {
        if (strcmp(sTalkExtra[i].name, npc->description) == 0) {
            return sTalkExtra[i].extra;
        }
    }
    return 0.0f;
}

/* --- the spot check (world_entrances_aurora.c's, playtest1 11-23: two signs stood on gor_01's walk) ---------- */

/* how near a person of ours may stand to each kind of thing (ground distance; things more than 80 above or below
 * don't count) */
#define CLEAR_EXIT 130.0f  /* a way out of the room: the BeroEntry's hit object (roads, doors, pipes) */
#define CLEAR_CASE 90.0f   /* what A or a step works on: house doors, counters, boards, pipes (the case events') */
#define CLEAR_PERSON 70.0f /* anyone standing: the room's people (where they stand now: their spawn spots) */
#define CLEAR_MOBJ 70.0f   /* blocks, save blocks, boxes, springs, signs of the game's */
#define CLEAR_ITEM 50.0f   /* an item lying there */

static int nearer(float d, float limit, float* best) {
    if (d < limit && d < *best) {
        *best = d;
        return 1;
    }
    return 0;
}

/* a case condition that A or a step works on */
static int caseIsSpot(const CaseEntry* c) {
    const int cond = c != NULL ? (c->conditionId & 0xFF) : -1;
    return cond == CASE_COND_FRONT_A || cond == CASE_COND_FRONT || cond == CASE_COND_STAND_ON_A ||
           cond == CASE_COND_PUSH_A || cond == CASE_COND_STAND_ON_STICK_DOWN || cond == CASE_COND_STAND_ON_STICK_UP;
}

int portWorldSpotBlocks(float x, float y, float z, const char* self, char* what, size_t size, float* dist) {
    BeroEntry** bero = bero_get_ptr();
    MapObjectWork* mw = portMobjGetWork();
    ItemWork* iw = portItemGetWork();
    float best = 9999.0f;
    int i, hit = 0;
    Vec p;
    what[0] = '\0';
    for (i = 0; bero != NULL && i < 16 && bero[i] != NULL && bero[i]->hitName != NULL; i++) {
        if (hitNameToPtr(bero[i]->hitName) == NULL) {
            continue;
        }
        hitObjGetPos(bero[i]->hitName, &p);
        if (fabsf(p.y - y) < 80.0f && nearer(hypotf(p.x - x, p.z - z), CLEAR_EXIT, &best)) {
            snprintf(what, size, "the way out %s", bero[i]->hitName);
            hit = 1;
        }
    }
    for (i = 0; i < portCaseCount(); i++) {
        const CaseEntry* c = caseIdToPtr(i);
        if (c == NULL || c->hitObjName[0] == '\0' || strncmp(c->hitObjName, "pc_we_", 6) == 0 || !caseIsSpot(c) ||
            hitNameToPtr(c->hitObjName) == NULL) {
            continue;
        }
        hitObjGetPos(c->hitObjName, &p);
        if (fabsf(p.y - y) < 80.0f && nearer(hypotf(p.x - x, p.z - z), CLEAR_CASE, &best)) {
            snprintf(what, size, "the door or counter %s", c->hitObjName);
            hit = 1;
        }
    }
    {
        NpcWork* w = npcGetWorkPtr();
        for (i = 0; w != NULL && i < w->total; i++) {
            const NpcEntry* n = &w->entries[i];
            if (!(n->flags & 1) || (self != NULL && strcmp(n->description, self) == 0) ||
                strncmp(n->description, "pc_we_", 6) == 0 || fabsf(n->position.y - y) > 80.0f) {
                continue;
            }
            if (nearer(hypotf(n->position.x - x, n->position.z - z), CLEAR_PERSON, &best)) {
                snprintf(what, size, "the person %s", n->description);
                hit = 1;
            }
        }
    }
    for (i = 0; mw != NULL && i < mw->count; i++) {
        const MapObjectEntry* m = &mw->entries[i];
        if (!(m->flags & MOBJ_FLAG_USED) || strncmp(m->name, "pc_we_", 6) == 0 || fabsf(m->position.y - y) > 80.0f) {
            continue;
        }
        if (nearer(hypotf(m->position.x - x, m->position.z - z), CLEAR_MOBJ, &best)) {
            snprintf(what, size, "the block %s", m->name);
            hit = 1;
        }
    }
    for (i = 0; iw != NULL && i < iw->count; i++) {
        const ItemEntry* it = &iw->entries[i];
        if (!(it->flags & ITEM_FLAG_USED) || fabsf(it->position.y - y) > 80.0f) {
            continue;
        }
        if (nearer(hypotf(it->position.x - x, it->position.z - z), CLEAR_ITEM, &best)) {
            snprintf(what, size, "the item %s", it->name);
            hit = 1;
        }
    }
    *dist = best;
    return hit;
}

/* --- the audit: talk reach against the story's things ------------------------------------------------------ */

/* a hit object's box on the ground (its triangles'; else its centre); 0 not in the map */
static int hitBox(const char* name, Vec* lo, Vec* hi) {
    HitEntry* h = name != NULL && name[0] ? hitNameToPtr(name) : NULL;
    int k, n;
    if (h == NULL) {
        return 0;
    }
    *lo = (Vec){1e9f, 1e9f, 1e9f};
    *hi = (Vec){-1e9f, -1e9f, -1e9f};
    for (k = 0; k < h->vectorCount && h->vectors != NULL; k++) {
        const Vec* v[3] = {&h->vectors[k].v0, &h->vectors[k].v1, &h->vectors[k].v2};
        for (n = 0; n < 3; n++) {
            lo->x = fminf(lo->x, v[n]->x), hi->x = fmaxf(hi->x, v[n]->x);
            lo->y = fminf(lo->y, v[n]->y), hi->y = fmaxf(hi->y, v[n]->y);
            lo->z = fminf(lo->z, v[n]->z), hi->z = fmaxf(hi->z, v[n]->z);
        }
    }
    if (lo->x > hi->x) {
        Vec c;
        hitObjGetPos(name, &c);
        *lo = *hi = c;
    }
    return 1;
}

/* the ground distance from (x, z) to the box (0 inside); 1e9 when the box doesn't stand on y's floor (its foot, where
 * Mario stands to use it, more than 40 above or below: a tall ground-floor thing reaching an upper floor's height
 * isn't on that floor) */
static float boxDist(float x, float y, float z, const Vec* lo, const Vec* hi) {
    const float dx = x < lo->x ? lo->x - x : (x > hi->x ? x - hi->x : 0.0f);
    const float dz = z < lo->z ? lo->z - z : (z > hi->z ? z - hi->z : 0.0f);
    (void)hi;
    if (fabsf(y - lo->y) > 40.0f) {
        return 1e9f;
    }
    return sqrtf(dx * dx + dz * dz);
}

/* npcdrv.c's talk reach of n: Mario's centre within it of n's can talk (with its talk extra, ours only) */
static float reachOf(const MarioWork* m, const NpcEntry* n, float width) {
    return 0.5f * (m->wPlayerCollisionBox.x + width) + 10.0f + portNpcTalkExtra(n);
}

/* the story's thing whose A an NPC of ours at n with this width could take, or 0: clear. *gap: how much room is
 * left (negative: the overlap) */
static int overlaps(const MarioWork* m, const NpcEntry* n, float width, char* what, size_t size, float* gap) {
    BeroEntry** bero = bero_get_ptr();
    NpcWork* w = npcGetWorkPtr();
    const float r = reachOf(m, n, width), half = 0.5f * m->wPlayerCollisionBox.x;
    const float x = n->position.x, y = n->position.y, z = n->position.z;
    float best = 1e9f;
    int i, hit = 0;
    Vec lo, hi;
    what[0] = '\0';
    /* a way out: Mario in (or at the edge of) its hit object can talk to the NPC */
    for (i = 0; bero != NULL && i < 16 && bero[i] != NULL && bero[i]->hitName != NULL; i++) {
        float d;
        if (!hitBox(bero[i]->hitName, &lo, &hi) || (d = boxDist(x, y, z, &lo, &hi)) >= 1e8f) {
            continue;
        }
        d -= r + half;
        if (d < best) {
            best = d;
            if (d < 0.0f) {
                snprintf(what, size, "the way out %s", bero[i]->hitName);
                hit = 1;
            }
        }
    }
    /* a door, a counter, a planter...: what A in front works on, Mario before it in the NPC's reach */
    for (i = 0; i < portCaseCount(); i++) {
        const CaseEntry* c = caseIdToPtr(i);
        float d;
        if (c == NULL || c->hitObjName[0] == '\0' || portWorldNpcIsOurs(c->hitObjName) || !caseIsSpot(c) ||
            !hitBox(c->hitObjName, &lo, &hi) || (d = boxDist(x, y, z, &lo, &hi)) >= 1e8f) {
            continue;
        }
        d -= r + half;
        if (d < best) {
            best = d;
            if (d < 0.0f) {
                snprintf(what, size, "the A spot %s", c->hitObjName);
                hit = 1;
            }
        }
    }
    /* the game's people who can be talked to: where both reaches meet, A could go to ours */
    for (i = 0; w != NULL && i < w->total; i++) {
        const NpcEntry* o = &w->entries[i];
        float d;
        if (o == n || !(o->flags & NPC_FLAG_ACTIVE) || (o->flags & NPC_FLAG_ENEMY) || o->talkEvt == NULL ||
            portWorldNpcIsOurs(o->description) || o->position.y < -500.0f || fabsf(o->position.y - y) > 80.0f) {
            continue;
        }
        d = hypotf(o->position.x - x, o->position.z - z) - (r + reachOf(m, o, o->width));
        if (d < best) {
            best = d;
            if (d < 0.0f) {
                snprintf(what, size, "the person %s", o->description);
                hit = 1;
            }
        }
    }
    *gap = best;
    return hit;
}

/* a story room: not a mode's own map on another room's files (the trophy room, the career's locker rooms...) */
static int storyRoom(const char* map) {
#ifdef PORT_MODS
    const char* files = portModsMapFiles(map);
    if (files != NULL && strcmp(files, map) != 0) {
        return 0;
    }
#endif
    (void)map;
    return 1;
}

/* --- the stand check: where each of ours stands, as a player sees the room -----------------------------------
 * (playtest 12-05: Kooper's hand-picked spot in Keelhaul Key's camp, muj_01 20 0 -110, put him at the shop's counter
 * front, right before the clerk as the camera looks: 90 from him on the ground, so the 70 rule above passed, but
 * standing in one line with him toward the camera.) Once each of ours stands (it keeps still: a follower or a
 * walker of ours is no spot), it is checked:
 *   - its floor: one under its feet (within STAND_FLOOR), not a counter top, a wall's foot or the void;
 *   - its body against the game's people, watched for STAND_WATCH frames (a clerk walks his counter, a Bob-omb his
 *     camp; STAND_HOLD frames in a row make a fault, one walking past none): nobody's body within theirs (half widths apart and STAND_ROOM), and nobody hidden behind it or it behind
 *     them as the camera looks (across the camera's line less than their half widths and STAND_ROOM, along it less
 *     than STAND_DEPTH);
 *   - ($TTYD_WORLDNPC_REACH=1, the placement rows: a walk over the room's floor from where Mario came in, a few ms)
 *     that Mario can walk up to it: a spot within its talk reach reached on foot.
 * A failure is logged "[worldnpc] MISPLACED NAME in MAP at x y z: why" (the placement and audit rows fail on it);
 * the room's end of the watch logs "[worldnpc] stand NAME in MAP ...: clear". */
#define STAND_MAX 24
#define STAND_WATCH 1500
#define STAND_SETTLE 30
#define STAND_ROOM 15.0f
#define STAND_DEPTH 120.0f
#define STAND_FLOOR 15.0f
#define STAND_HOLD 300 /* frames in a row it must last: one walking past (muj_01's Bob-omb on his round) is none */
#define WALK_GRID 20.0f
#define WALK_SIDE 200 /* cells a side: 4000 units, Mario in the middle */

typedef struct Stand {
    char name[32];
    Vec at;
    int moved, flagged, settled; /* settled: frames it has kept still (STAND_SETTLE: placed) */
    int badFrames;      /* frames in a row a person has stood against it or in its line */
    float gap;          /* the least room left to the game's people over the watch */
    char nearest[40];
} Stand;

static Stand sStand[STAND_MAX];
static int sStandCount, sStandFrames, sWalked;
static unsigned char sCell[WALK_SIDE][WALK_SIDE];
static float sCellY[WALK_SIDE][WALK_SIDE];
static float sWalkX, sWalkZ; /* the walk's middle */

/* the floor under (x, z) from up over y down to down under it; 1e9 none */
static float floorNear(float x, float y, float z, float up, float down) {
    HitCheckQuery q;
    memset(&q, 0, sizeof(q));
    q.targetPos = (Vec){x, y + up, z};
    q.targetDir = (Vec){0.0f, -1.0f, 0.0f};
    q.targetDistance = up + down;
    return hitCheckVecFilter(&q, NULL) != NULL ? q.hitPos.y : 1e9f;
}

/* a wall between (x, y, z) and d along (dx, dz), at a body's middle */
static int wallBetween(float x, float y, float z, float dx, float dz, float d) {
    HitCheckQuery q;
    memset(&q, 0, sizeof(q));
    q.targetPos = (Vec){x, y + 20.0f, z};
    q.targetDir = (Vec){dx, 0.0f, dz};
    q.targetDistance = d;
    return hitCheckVecFilter(&q, NULL) != NULL;
}

/* the room's floor walked on a grid from where Mario stands (steps up to 18, drops to 40, no wall between), added to
 * what was walked before this visit (the grid's middle: where Mario stood at the first walk) */
static void walkRoom(const MarioWork* m) {
    static int sQueue[WALK_SIDE * WALK_SIDE];
    static const int kStep[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    int head = 0, tail = 0, reached = 0, k, sx, sz;
    const int mid = WALK_SIDE / 2;
    if (!sWalked) {
        memset(sCell, 0, sizeof(sCell));
        sWalkX = m->position.x;
        sWalkZ = m->position.z;
        sWalked = 1;
    }
    sx = mid + (int)floorf((m->position.x - sWalkX) / WALK_GRID + 0.5f);
    sz = mid + (int)floorf((m->position.z - sWalkZ) / WALK_GRID + 0.5f);
    if (sx < 0 || sz < 0 || sx >= WALK_SIDE || sz >= WALK_SIDE || sCell[sz][sx]) {
        return;
    }
    sCell[sz][sx] = 1;
    sCellY[sz][sx] = m->position.y;
    sQueue[tail++] = sz * WALK_SIDE + sx;
    while (head < tail) {
        const int c = sQueue[head++], cx = c % WALK_SIDE, cz = c / WALK_SIDE;
        const float x = sWalkX + (cx - mid) * WALK_GRID, z = sWalkZ + (cz - mid) * WALK_GRID, y = sCellY[cz][cx];
        for (k = 0; k < 4; k++) {
            const int nx = cx + kStep[k][0], nz = cz + kStep[k][1];
            float f;
            if (nx < 0 || nz < 0 || nx >= WALK_SIDE || nz >= WALK_SIDE || sCell[nz][nx]) {
                continue;
            }
            f = floorNear(x + kStep[k][0] * WALK_GRID, y, z + kStep[k][1] * WALK_GRID, 30.0f, 70.0f);
            if (f > 1e8f || f - y > 18.0f || y - f > 40.0f ||
                wallBetween(x, y, z, (float)kStep[k][0], (float)kStep[k][1], WALK_GRID)) {
                continue;
            }
            sCell[nz][nx] = 1;
            sCellY[nz][nx] = f;
            sQueue[tail++] = nz * WALK_SIDE + nx;
            reached++;
        }
    }
    printf("[worldnpc] walk in %s: %d more spots of floor reached on foot from Mario at %.0f %.0f %.0f\n",
           gp->currentMapName, reached + 1, m->position.x, m->position.y, m->position.z);
}

/* Mario can walk to within r of (x, y, z) */
static int walkReaches(float x, float y, float z, float r) {
    const int mid = WALK_SIDE / 2, span = (int)(r / WALK_GRID) + 1;
    const int cx = mid + (int)floorf((x - sWalkX) / WALK_GRID + 0.5f);
    const int cz = mid + (int)floorf((z - sWalkZ) / WALK_GRID + 0.5f);
    int i, j;
    for (j = cz - span; j <= cz + span; j++) {
        for (i = cx - span; i <= cx + span; i++) {
            float dx, dz;
            if (i < 0 || j < 0 || i >= WALK_SIDE || j >= WALK_SIDE || !sCell[j][i] || fabsf(sCellY[j][i] - y) > 25.0f) {
                continue;
            }
            dx = sWalkX + (i - mid) * WALK_GRID - x;
            dz = sWalkZ + (j - mid) * WALK_GRID - z;
            if (dx * dx + dz * dz <= r * r) {
                return 1;
            }
        }
    }
    return 0;
}

/* its body against the game's own for its model (the widest and tallest of npc_data.c's tribes on that model):
 * "[npcsize] NAME in MAP: model M, body W x H (the game's M: TW x TH)", "[npcsize] WIDE ..." when wider (playtest 4:
 * the Glitz Pit clerk's 60 against a Toad's 30); none for a model no tribe of the game's uses */
static void sizeCheck(const NpcEntry* n, const char* map) {
    const AnimationPoseData* d = n->poseId >= 0 ? animPoseGetAnimBaseDataPtr(n->poseId) : NULL;
    const NpcTribeInfo* t;
    float tw = 0.0f, th = 0.0f;
    if (d == NULL) {
        return;
    }
    for (t = npcTribe; t->nameJp != NULL; t++) {
        if (t->modelName != NULL && strcmp(t->modelName, d->fileName) == 0) {
            tw = fmaxf(tw, t->width);
            th = fmaxf(th, t->height);
        }
    }
    if (tw <= 0.0f) {
        printf("[npcsize] %s in %s: model %s, body %.0f x %.0f (no tribe of the game's on it)\n", n->description, map,
               d->fileName, n->width, n->height);
        return;
    }
    printf("[npcsize] %s%s in %s: model %s, body %.0f x %.0f (the game's %s: %.0f x %.0f)\n",
           n->width > tw + 0.5f ? "WIDE " : "", n->description, map, d->fileName, n->width, n->height, d->fileName, tw,
           th);
}

static void misplaced(Stand* s, const char* map, const char* why) {
    s->flagged = 1;
    printf("[worldnpc] MISPLACED %s in %s at %.0f %.0f %.0f: %s\n", s->name, map, s->at.x, s->at.y, s->at.z, why);
}

/* the camera's look along the ground (unit), from its eye to its target; 0 none */
static int cameraLook(float* lx, float* lz) {
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    float dx, dz, d;
    if (cam == NULL) {
        return 0;
    }
    dx = cam->cameraAt.x - cam->cameraPos.x;
    dz = cam->cameraAt.z - cam->cameraPos.z;
    d = sqrtf(dx * dx + dz * dz);
    if (d < 1.0f) {
        return 0;
    }
    *lx = dx / d;
    *lz = dz / d;
    return 1;
}

/* its floor: none within 80 under its feet (off the room's floor), or one over them (in a counter, a wall's foot or
 * a step); one floating a little over the floor (a Boo, a Lakitu) is fine */
static void floorCheck(Stand* s, const char* map, const MarioWork* m) {
    char why[160];
    const float f = floorNear(s->at.x, s->at.y, s->at.z, 30.0f, 80.0f);
    if (f > 1e8f && fabsf(s->at.y - m->position.y) > 60.0f) {
        /* (another storey's room, its floor off while Mario is outside: Don Pianta's office over the parlor, y 155;
           judged on a visit where Mario stands in it) */
        printf("[worldnpc] stand %s in %s at %.0f %.0f %.0f: another storey, not judged from Mario's (%.0f)\n",
               s->name, map, s->at.x, s->at.y, s->at.z, m->position.y);
        s->moved = 1;
    } else if (f > 1e8f) {
        misplaced(s, map, "no floor under its feet (off the room's floor)");
    } else if (f - s->at.y > STAND_FLOOR) {
        snprintf(why, sizeof(why), "its feet at %.0f but a floor over them at %.0f (in a counter, a wall or a step)",
                 s->at.y, f);
        misplaced(s, map, why);
    }
}

static void standFrame(const MarioWork* m, NpcWork* w, const char* map, int reachOn) {
    float lx = 0.0f, lz = 1.0f;
    const int look = cameraLook(&lx, &lz);
    char why[160];
    int i, k;
    /* ours standing now, each taken in once */
    for (i = 0; i < w->total && sStandCount < STAND_MAX; i++) {
        const NpcEntry* n = &w->entries[i];
        Stand* s;
        int seen = 0;
        if (!(n->flags & NPC_FLAG_ACTIVE) || (n->flags & (NPC_FLAG_HIDDEN | NPC_FLAG_NO_DISPLAY)) ||
            !portWorldNpcIsOurs(n->description) || n->position.y < -500.0f) {
            continue;
        }
        for (k = 0; k < sStandCount && !seen; k++) {
            seen = strcmp(sStand[k].name, n->description) == 0;
        }
        if (seen) {
            continue;
        }
        s = &sStand[sStandCount++];
        memset(s, 0, sizeof(*s));
        snprintf(s->name, sizeof(s->name), "%s", n->description);
        s->at = n->position;
        s->gap = 9999.0f;
        snprintf(s->nearest, sizeof(s->nearest), "nobody");
        sizeCheck(n, map);
    }
    /* Mario's walks: from each new place he stands free in (the walks added up, so a way in high on a blimp's
       gangway or a pipe's mouth doesn't leave the room unwalked) */
    if (reachOn && sStandFrames % 60 == 0 && m->wPlayerCollisionBox.x > 0.0f) {
        walkRoom(m);
    }
    for (k = 0; k < sStandCount; k++) {
        Stand* s = &sStand[k];
        const NpcEntry* n = npcNameToPtr_NoAssert(s->name);
        if (n == NULL || s->moved) {
            continue;
        }
        if (hypotf(n->position.x - s->at.x, n->position.z - s->at.z) > 10.0f) {
            if (s->settled < STAND_SETTLE) {
                /* (still being placed: a searched spot's first frames stand it at the room's middle) */
                s->at = n->position;
                s->settled = 0;
                continue;
            }
            s->moved = 1; /* (a follower, a walker of ours: no spot to judge) */
            continue;
        }
        if (s->settled < STAND_SETTLE) {
            if (++s->settled == STAND_SETTLE) {
                floorCheck(s, map, m);
            }
            continue;
        }
        if (s->flagged || sStandFrames >= STAND_WATCH) {
            continue;
        }
        why[0] = '\0';
        for (i = 0; i < w->total && why[0] == '\0'; i++) {
            const NpcEntry* o = &w->entries[i];
            const float dx = o->position.x - s->at.x, dz = o->position.z - s->at.z;
            const float half = 0.5f * (fmaxf(o->width, 20.0f) + fmaxf(n->width, 20.0f));
            float d, across, along, gap;
            if (o == n || !(o->flags & NPC_FLAG_ACTIVE) || (o->flags & (NPC_FLAG_HIDDEN | NPC_FLAG_NO_DISPLAY)) ||
                (o->flags & NPC_FLAG_ENEMY) || portWorldNpcIsOurs(o->description) || o->position.y < -500.0f ||
                fabsf(o->position.y - s->at.y) > 60.0f) {
                continue;
            }
            d = sqrtf(dx * dx + dz * dz);
            across = look ? fabsf(dx * lz - dz * lx) : d;
            along = look ? fabsf(dx * lx + dz * lz) : d;
            gap = d - half;
            if (across < half + STAND_ROOM && along < STAND_DEPTH) {
                gap = fminf(gap, across - half); /* (in one line with it toward the camera) */
            }
            if (gap < s->gap) {
                s->gap = gap;
                snprintf(s->nearest, sizeof(s->nearest), "%s", o->description);
            }
            if (d < half + STAND_ROOM) {
                snprintf(why, sizeof(why), "the person %s's body against it (%.0f apart, bodies %.0f)", o->description,
                         d, half);
            } else if (look && across < half + STAND_ROOM && along < STAND_DEPTH) {
                snprintf(why, sizeof(why), "the person %s %s it as the camera looks (%.0f across, %.0f along)",
                         o->description, (dx * lx + dz * lz) > 0.0f ? "hidden behind" : "standing before", across,
                         along);
            }
        }
        s->badFrames = why[0] != '\0' ? s->badFrames + 1 : 0;
        if (s->badFrames >= STAND_HOLD) {
            misplaced(s, map, why);
        }
    }
    if (++sStandFrames == STAND_WATCH) {
        for (k = 0; k < sStandCount; k++) {
            Stand* s = &sStand[k];
            const NpcEntry* n = npcNameToPtr_NoAssert(s->name);
            if (s->flagged || s->moved || s->settled < STAND_SETTLE || n == NULL) {
                continue;
            }
            /* (the walk's verdict at the watch's end: the walks from every place Mario stood in by then) */
            if (reachOn && !walkReaches(s->at.x, s->at.y, s->at.z, reachOf(m, n, n->width) + 0.5f * WALK_GRID)) {
                misplaced(s, map, "Mario can't walk up to it (behind a fence, a counter, a wall or a drop)");
                continue;
            }
            printf("[worldnpc] stand %s in %s at %.0f %.0f %.0f: clear (nearest person %s, %.0f to spare%s)\n",
                   s->name, map, s->at.x, s->at.y, s->at.z, s->nearest, s->gap > 9998.0f ? 9999.0f : s->gap,
                   reachOn ? ", walked up to" : "");
        }
    }
}

#define AUDIT_MAX 24

void portWorldNpcAuditFrame(void) {
    static int sOn = -1;
    static char sMap[16];
    static char sDone[AUDIT_MAX][32]; /* this visit's NPCs audited */
    static int sDoneCount, sFree;
    MarioWork* m;
    NpcWork* w;
    int i, k;
    if (sOn < 0) {
        const char* e = getenv("TTYD_WORLDNPC_AUDIT");
        sOn = e == NULL || atoi(e) != 0;
    }
    if (!sOn || gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        return;
    }
    if (strncmp(sMap, gp->currentMapName, sizeof(sMap)) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        sDoneCount = 0;
        sFree = 0;
        sStandCount = 0;
        sStandFrames = 0;
        sWalked = 0;
    }
    if (seqCheckSeq() || marioStGetSystemLevel() != 0 || !marioChkCtrl()) {
        sFree = 0;
        return;
    }
    /* (Mario free half a second: the room's scenes over, our people set) */
    if (++sFree < 30 || !storyRoom(sMap) || (m = marioGetPtr()) == NULL || (w = npcGetWorkPtr()) == NULL) {
        return;
    }
    {
        static int sReach = -1;
        if (sReach < 0) {
            const char* e = getenv("TTYD_WORLDNPC_REACH");
            sReach = e != NULL && atoi(e) != 0;
        }
        standFrame(m, w, sMap, sReach);
    }
    for (i = 0; i < w->total && sDoneCount < AUDIT_MAX; i++) {
        NpcEntry* n = &w->entries[i];
        char what[96];
        float gap, width;
        int seen = 0;
        if (!(n->flags & NPC_FLAG_ACTIVE) || (n->flags & NPC_FLAG_ENEMY) || n->talkEvt == NULL ||
            !portWorldNpcIsOurs(n->description) || n->position.y < -500.0f) {
            continue; /* (the hidden stand-ins under the floor, the foes: no talk to take) */
        }
        for (k = 0; k < sDoneCount && !seen; k++) {
            seen = strcmp(sDone[k], n->description) == 0;
        }
        if (seen) {
            continue;
        }
        snprintf(sDone[sDoneCount++], sizeof(sDone[0]), "%s", n->description);
        if (!overlaps(m, n, n->width, what, sizeof(what), &gap)) {
            printf("[worldnpc] %s in %s at %.0f %.0f %.0f: clear (talk reach %.0f, %.0f to spare)\n", n->description,
                   sMap, n->position.x, n->position.y, n->position.z, reachOf(m, n, n->width),
                   gap > 9999.0f ? 9999.0f : gap);
            continue;
        }
        printf("[worldnpc] OVERLAP %s in %s at %.0f %.0f %.0f: its talk reach %.0f meets %s (%.0f over)\n",
               n->description, sMap, n->position.x, n->position.y, n->position.z, reachOf(m, n, n->width), what,
               -gap);
        /* mended at once: the story's thing wins. Its talk extra taken away first (its body stays the game's), then
           its reach shrunk (its width, as npcdrv.c reads it), else its talk taken away in this room */
        if (portNpcTalkExtra(n) > 0.0f) {
            float extra = portNpcTalkExtra(n);
            while (extra > 0.0f) {
                extra = extra > 5.0f ? extra - 5.0f : 0.0f;
                portNpcSetTalkExtra(n->description, extra);
                if (!overlaps(m, n, n->width, what, sizeof(what), &gap)) {
                    break;
                }
            }
            printf("[worldnpc] %s: its talk extra -> %.0f (talk reach %.0f)\n", n->description, extra,
                   reachOf(m, n, n->width));
            if (extra > 0.0f || !overlaps(m, n, n->width, what, sizeof(what), &gap)) {
                continue;
            }
        }
        for (width = n->width - 5.0f; width >= 0.0f; width -= 5.0f) {
            if (!overlaps(m, n, width, what, sizeof(what), &gap)) {
                break;
            }
        }
        if (width >= 0.0f) {
            printf("[worldnpc] %s: its width %.0f -> %.0f (talk reach %.0f)\n", n->description, n->width, width,
                   reachOf(m, n, width));
            n->width = width;
        } else {
            printf("[worldnpc] %s: no reach clears it, not talkable in %s this visit\n", n->description, sMap);
            n->talkEvt = NULL;
        }
    }
    fflush(stdout);
}
