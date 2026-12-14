/* Flip-only secrets (port/include/port/flip_secrets.h). */
#include "port/flip_secrets.h"
#include "port/discover.h"
#include "port/flip3d.h"
#include "port/labs.h"
#include "port/replay.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "port/statesync.h"

#include "data/item_data.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/hitdrv.h"
#include "driver/icondrv.h"
#include "driver/swdrv.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { KIND_COINS, KIND_ITEM, KIND_SCRAP };

/* the rooms, in story order (append only: a room's place is its save flag, PORT_GSWF_FLIP_SECRETS_FIRST + its
   index; at most 31) */
static const struct {
    const char* map;
    int kind;
    int what; /* coins, or the item */
} kRooms[] = {
    {"gor_01", KIND_COINS, 10},          {"gor_02", KIND_SCRAP, 5},           {"gor_03", KIND_ITEM, ITEM_MUSHROOM},
    {"tik_01", KIND_COINS, 10},          {"hei_00", KIND_SCRAP, 5},           {"nok_00", KIND_ITEM, ITEM_HONEY_SYRUP},
    {"hei_01", KIND_COINS, 15},          {"gon_00", KIND_SCRAP, 5},           {"win_00", KIND_ITEM, ITEM_FIRE_FLOWER},
    {"win_01", KIND_COINS, 15},          {"mri_00", KIND_SCRAP, 5},           {"tou_01", KIND_ITEM, ITEM_MUSHROOM},
    {"tou_03", KIND_COINS, 20},          {"usu_00", KIND_SCRAP, 5},           {"gra_00", KIND_ITEM, ITEM_HONEY_SYRUP},
    {"jin_00", KIND_COINS, 20},          {"muj_01", KIND_SCRAP, 5},           {"dou_00", KIND_ITEM, ITEM_FIRE_FLOWER},
    {"eki_00", KIND_COINS, 25},          {"hom_00", KIND_SCRAP, 5},           {"pik_00", KIND_ITEM, ITEM_MUSHROOM},
    {"bom_00", KIND_COINS, 25},          {"moo_00", KIND_SCRAP, 5},           {"aji_00", KIND_ITEM, ITEM_HONEY_SYRUP},
};
#define ROOMS ((int)(sizeof(kRooms) / sizeof(kRooms[0])))
_Static_assert((int)(sizeof(kRooms) / sizeof(kRooms[0])) <= PORT_GSWF_FLIP_SECRETS_LAST - PORT_GSWF_FLIP_SECRETS_FIRST + 1,
               "a save flag a room");

#define CELL 16.0f   /* the floor search's step */
#define REACH 14     /* cells out from Mario each way (224 units: one search, once a room) */
#define SIDE (REACH * 2 + 1)
#define STEP_UP 12.0f /* the most a floor may rise or fall between two cells, as a step */
#define MIN_DEPTH 48.0f /* at least this far down the depth from where Mario flipped */
#define TAKE 26.0f   /* walking this close takes it */

static char sMap[16];   /* the room placed in, and where */
static int sRoom = -1, sPlaced;
static Vec sAt;
static int sFrame;

static int logOn(void) {
    const char* e = getenv("TTYD_FLIP_SECRETS");
    return e != NULL && (strcmp(e, "log") == 0 || strcmp(e, "here") == 0);
}

static int settingOn(void) {
    static int* sKey;
    if (sKey == NULL) {
        sKey = portSettingsDeclare("flip_secrets", 1, 0, 1);
    }
    return portLabOn("flip_secrets") && sKey != NULL && *sKey != 0;
}

int portFlipSecretsCount(void) {
    return ROOMS;
}

/* found on this file: a flag a room in the save (taken with the file's own save, lost with a reload unsaved) */
static int found(int i) {
    return gp != NULL && swGet(PORT_GSWF_FLIP_SECRETS_FIRST + i);
}

unsigned portFlipSecretsMask(void) {
    unsigned m = 0;
    int i;
    for (i = 0; i < ROOMS; i++) {
        m |= (unsigned)found(i) << i;
    }
    return m;
}

int portFlipSecretsFound(void) {
    int i, n = 0;
    for (i = 0; i < ROOMS; i++) {
        n += found(i);
    }
    return n;
}

/* --- where: the floor searched outward from Mario --- */

static BOOL floorFilter(HitCheckQuery* query, HitEntry* entry) {
    (void)query;
    return !(entry->attributes & (HIT_ATTR_PASS_THROUGH | HIT_ATTR_MOBJ)) || (entry->attributes & HIT_ATTR_ALWAYS_SOLID);
}

/* the floor under (x, y + 40, z): 1 with its height, 0 none or one Mario shouldn't stand on */
static int floorAt(float x, float y, float z, float* fy) {
    HitCheckQuery q;
    HitEntry* hit;
    memset(&q, 0, sizeof(q));
    q.targetPos = (Vec){x, y + 40.0f, z};
    q.targetDir = (Vec){0.0f, -1.0f, 0.0f};
    q.targetDistance = 120.0f;
    hit = hitCheckVecFilter(&q, floorFilter);
    if (hit == NULL || (hit->attributes & (HIT_ATTR_DEEP_WATER | HIT_ATTR_DAMAGE_LIQUID | HIT_ATTR_SPIKES |
                                           HIT_ATTR_DAMAGE_RETURN))) {
        return 0;
    }
    *fy = q.hitPos.y;
    return 1;
}

/* a wall between two floor points, at Mario's body height */
static int wallBetween(float ax, float ay, float az, float bx, float bz) {
    HitCheckQuery q;
    const float dx = bx - ax, dz = bz - az, d = hypotf(dx, dz);
    if (d < 1.0f) {
        return 0;
    }
    memset(&q, 0, sizeof(q));
    q.targetPos = (Vec){ax, ay + 20.0f, az};
    q.targetDir = (Vec){dx / d, 0.0f, dz / d};
    q.targetDistance = d + 8.0f;
    return hitCheckVecFilter(&q, floorFilter) != NULL;
}

/* the deepest floor cell Mario can walk to from m (breadth first over cells, no drop or wall between): 1 with it */
static int place(const Vec* m, Vec* out) {
    static float sY[SIDE * SIDE];
    static unsigned char sSeen[SIDE * SIDE];
    static short sQueue[SIDE * SIDE];
    int head = 0, tail = 0, best = -1, k;
    float bestDepth = MIN_DEPTH;
    float fy;
    memset(sSeen, 0, sizeof(sSeen));
    if (!floorAt(m->x, m->y, m->z, &fy)) {
        fy = m->y;
    }
    k = REACH * SIDE + REACH;
    sY[k] = fy;
    sSeen[k] = 1;
    sQueue[tail++] = (short)k;
    while (head < tail) {
        static const int kStep[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        const int c = sQueue[head++], cx = c % SIDE, cz = c / SIDE;
        const float x = m->x + (cx - REACH) * CELL, z = m->z + (cz - REACH) * CELL;
        int s;
        {
            /* the depth (the room's z: the flat view looks down it), then nearer Mario across */
            const float depth = fabsf(z - m->z) - 0.25f * fabsf(x - m->x);
            if (depth > bestDepth) {
                bestDepth = depth;
                best = c;
            }
        }
        for (s = 0; s < 4; s++) {
            const int nx = cx + kStep[s][0], nz = cz + kStep[s][1];
            const int n = nz * SIDE + nx;
            float ny;
            if (nx < 0 || nz < 0 || nx >= SIDE || nz >= SIDE || sSeen[n]) {
                continue;
            }
            {
                const float tx = m->x + (nx - REACH) * CELL, tz = m->z + (nz - REACH) * CELL;
                if (!floorAt(tx, sY[c], tz, &ny) || fabsf(ny - sY[c]) > STEP_UP ||
                    wallBetween(x, sY[c], z, tx, tz)) {
                    continue;
                }
            }
            sSeen[n] = 1;
            sY[n] = ny;
            sQueue[tail++] = (short)n;
        }
    }
    if (best < 0) {
        return 0;
    }
    out->x = m->x + (best % SIDE - REACH) * CELL;
    out->z = m->z + (best / SIDE - REACH) * CELL;
    out->y = sY[best];
    return 1;
}

/* --- drawn while flipped --- */

static int icon(int i) {
    switch (kRooms[i].kind) {
    case KIND_COINS:
        return itemDataTable[ITEM_COIN].icon_id;
    case KIND_ITEM:
        return itemDataTable[kRooms[i].what].icon_id;
    default:
        return itemDataTable[ITEM_PAPER_CURSE].icon_id; /* (a paper scrap: the paper's own picture) */
    }
}

static void disp(CameraId camId, void* param) {
    Vec at = sAt;
    (void)camId;
    (void)param;
    at.y += 18.0f + 4.0f * sinf((float)sFrame * 0.08f);
    iconDispGx(&at, 0, (u16)icon(sRoom), 1.0f);
}

/* --- taken --- */

static void take(int i) {
    const int kind = kRooms[i].kind, what = kRooms[i].what;
    swSet(PORT_GSWF_FLIP_SECRETS_FIRST + i);
    if (kind == KIND_ITEM && pouchGetItem((ItemType)what)) {
        psndSFXOn("SFX_FLOWER_GET1");
    } else {
        pouchAddCoin(kind == KIND_ITEM ? 10 : what); /* (a full bag: coins instead) */
        psndSFXOn("SFX_COIN_GET1");
    }
    if (logOn()) {
        printf("[flip secrets] taken in %s (%d of %d): kind %d\n", kRooms[i].map, portFlipSecretsFound(), ROOMS, kind);
        fflush(stdout);
    }
}

void portFlipSecretsFrame(void) {
    const char* e = getenv("TTYD_FLIP_SECRETS");
    const int here = e != NULL && strcmp(e, "here") == 0;
    MarioWork* m;
    int i;
    sFrame++;
    if (gp == NULL || gp->inBattle || !settingOn() || portStateSyncOn() || portReplayActive()) {
        return;
    }
    {
        static int sTold;
        if (!sTold && portFlip3dReady()) {
            sTold = 1;
            portDiscoverReady("flip_secrets"); /* (Tippi is out) */
        }
    }
    if (strcmp(sMap, gp->currentMapName) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        sRoom = -1;
        sPlaced = 0;
        for (i = 0; i < ROOMS; i++) {
            if (strcmp(kRooms[i].map, sMap) == 0) {
                sRoom = i;
            }
        }
        if (here && sRoom < 0) {
            sRoom = 0;
        }
    }
    if (sRoom < 0 || found(sRoom) || !portFlip3dFlipped() || (m = marioGetPtr()) == NULL) {
        return;
    }
    if (!sPlaced) {
        sPlaced = here ? 1 : place(&m->position, &sAt) ? 1 : -1;
        if (here) {
            sAt = m->position;
            sAt.z += 40.0f;
        }
        if (logOn()) {
            printf("[flip secrets] %s: %s at %.0f %.0f %.0f\n", sMap, sPlaced > 0 ? "placed" : "no floor to place on",
                   sAt.x, sAt.y, sAt.z);
            fflush(stdout);
        }
    }
    if (sPlaced <= 0) {
        return;
    }
    if (hypotf(m->position.x - sAt.x, m->position.z - sAt.z) < TAKE && fabsf(m->position.y - sAt.y) < 40.0f) {
        take(sRoom);
        return;
    }
    dispEntry(CAMERA_3D, 0.0f, 1, disp, NULL);
}
