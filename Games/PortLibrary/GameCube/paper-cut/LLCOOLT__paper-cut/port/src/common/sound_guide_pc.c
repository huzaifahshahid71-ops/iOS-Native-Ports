/* Find your way by sound (port/include/port/sound_guide.h): the room looked at, the sounds due, the reading of the
 * room. The sounds themselves are port/settings/features/sound_guide.cpp's. Plain C, every build. */
#include "port/sound_guide.h"
#include "port/area_maps.h"
#include "port/discover.h"
#include "port/journal_hint.h"
#include "port/place_names.h"
#include "port/settings.h"
#include "port/speech.h"
#include "port/tr.h"
#include "port/who_speaks.h"
#include "data/item_data.h"
#include "driver/camdrv.h"
#include "driver/hitdrv.h"
#include "driver/itemdrv.h"
#include "driver/mobjdrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_bero.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MapObjectWork* portMobjGetWork(void); /* src/driver/mobjdrv.c */
ItemWork* portItemGetWork(void);      /* src/driver/itemdrv.c */
extern char portBeroInfoMap[0x10];    /* src/event/evt_bero.c: the room BeroINFOARR was filled for */

static int* sMode;  /* 0 off, 1 things nearby, 2 things nearby and the way on */
static int* sVol;   /* 10-100 */
static int* sReach; /* 0 close, 1 around you, 2 the whole room */
static int* sPace;  /* 0 often, 1 now and then, 2 seldom */

static PortSoundGuidePlay sPlay;
static PortSoundGuideSay sSay;

static void declare(void) {
    if (sMode == NULL) {
        sMode = portSettingsDeclare("sound_guide", 0, 0, 2);
        sVol = portSettingsDeclare("sound_guide_volume", 70, 10, 100);
        sReach = portSettingsDeclare("sound_guide_reach", 1, 0, 2);
        sPace = portSettingsDeclare("sound_guide_pace", 1, 0, 2);
    }
}

void portSoundGuideSetOutput(PortSoundGuidePlay play, PortSoundGuideSay say) {
    sPlay = play;
    sSay = say;
}

int portSoundGuideOn(void) {
    declare();
    return *sMode != 0;
}

static int sWhereAsked;

int portSoundGuideAskWhere(void) {
    if (!portSoundGuideOn()) {
        return 0;
    }
    sWhereAsked = 1;
    return 1;
}

/* --- where things are, from Mario, as the picture shows it --- */

typedef struct Thing {
    int sound;        /* PortSoundGuideSound */
    float x, y, z;    /* the world */
    float across, up; /* from Mario: + right across the picture; + up the picture (away from the camera) */
    float rise;       /* + above Mario */
    float dist;       /* on the floor */
    const char* name; /* game encoding, or NULL */
    int kind;         /* a way out's: 0 a road, 1 a door, 2 a pipe */
    int index;        /* a way out's BeroINFOARR index (the others': their table's) */
    int open;         /* a way out's: usable now (exitOpen) */
} Thing;

#define MAX_THINGS 96
static Thing sThings[MAX_THINGS];
static int sThingCount;

/* the camera's right and its back (towards the viewer), on the floor */
static float sRightX = 1.0f, sRightZ = 0.0f, sBackX = 0.0f, sBackZ = 1.0f;

static void cameraAxes(void) {
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    float rl, bl;
    if (cam == NULL) {
        return;
    }
    rl = sqrtf(cam->view[0][0] * cam->view[0][0] + cam->view[0][2] * cam->view[0][2]);
    bl = sqrtf(cam->view[2][0] * cam->view[2][0] + cam->view[2][2] * cam->view[2][2]);
    if (rl > 1e-4f && bl > 1e-4f) {
        sRightX = cam->view[0][0] / rl;
        sRightZ = cam->view[0][2] / rl;
        sBackX = cam->view[2][0] / bl;
        sBackZ = cam->view[2][2] / bl;
    }
}

static void add(int sound, float x, float y, float z, const char* name, int kind, int index) {
    MarioWork* mp = marioGetPtr();
    Thing* t;
    float dx, dz;
    if (sThingCount >= MAX_THINGS || mp == NULL) {
        return;
    }
    t = &sThings[sThingCount++];
    dx = x - mp->position.x;
    dz = z - mp->position.z;
    t->sound = sound;
    t->x = x;
    t->y = y;
    t->z = z;
    t->across = dx * sRightX + dz * sRightZ;
    t->up = -(dx * sBackX + dz * sBackZ);
    t->rise = y - mp->position.y;
    t->dist = sqrtf(dx * dx + dz * dz);
    t->name = name;
    t->kind = kind;
    t->index = index;
    t->open = 1;
}

static int beroTableIsThisRoom(void) {
    return gp != NULL && strncmp(portBeroInfoMap, gp->currentMapName, sizeof(portBeroInfoMap)) == 0;
}

/* a way out usable now, by the room's own exit state: its exit registered (BeroSW 1: the map's scripts switch a
 * locked door, a pipe not usable yet or an exit a story flag closes off with bero_case_switch_off, 0), a real kind
 * (not BERO_TYPE_NONE) and its hit object there with collision on. What this can't see (a wall of a scene, a
 * Koopa in the way) still counts as open. */
static int exitOpen(int i, const BeroEntry* b) {
    HitEntry* h;
    if (i < 0 || i >= 16 || BeroSW[i] != 1 || (b->type & BERO_TYPE_MASK) == BERO_TYPE_NONE) {
        return 0;
    }
    h = hitNameToPtr(b->hitName);
    return h != NULL && !(h->flags & HIT_FLAG_OFF);
}

/* everything in the room now */
static void look(void) {
    int i;
    sThingCount = 0;
    cameraAxes();
    if (beroTableIsThisRoom()) {
        for (i = 0; i < 16 && BeroINFOARR[i] != NULL; i++) {
            const BeroEntry* b = BeroINFOARR[i];
            const int type = b->type & 0xFFF;
            Vec at;
            if (b->hitName == NULL) {
                continue;
            }
            if (b->centerPosition != BERO_POS_AUTO) {
                at.x = (float)b->centerPosition;
                at.y = (float)b->centerPositionY;
                at.z = (float)b->centerPositionZ;
            } else if (hitNameToPtr(b->hitName) != NULL) {
                hitObjGetPos(b->hitName, &at);
            } else {
                continue;
            }
            add(PORT_GUIDE_WAY_OUT, at.x, at.y, at.z, NULL, type == 1 ? 1 : type == 2 ? 2 : 0, i);
            if (sThingCount > 0 && sThings[sThingCount - 1].index == i &&
                sThings[sThingCount - 1].sound == PORT_GUIDE_WAY_OUT) {
                sThings[sThingCount - 1].open = exitOpen(i, b);
            }
        }
    }
    {
        NpcWork* wp = npcGetWorkPtr();
        for (i = 0; wp != NULL && wp->entries != NULL && i < wp->total; i++) {
            NpcEntry* n = &wp->entries[i];
            if ((n->flags & (NPC_FLAG_USED | NPC_FLAG_ACTIVE)) != (NPC_FLAG_USED | NPC_FLAG_ACTIVE) ||
                (n->flags & (NPC_FLAG_HIDDEN | NPC_FLAG_NO_DISPLAY)) || n->poseId < 0) {
                continue;
            }
            if (n->flags & NPC_FLAG_ENEMY) {
                add(PORT_GUIDE_ENEMY, n->position.x, n->position.y, n->position.z, NULL, 0, i);
            } else {
                add(PORT_GUIDE_PERSON, n->position.x, n->position.y, n->position.z, portWhoSpeaksNpcName(n), 0, i);
            }
        }
    }
    {
        MapObjectWork* wp = portMobjGetWork();
        for (i = 0; wp != NULL && wp->entries != NULL && i < wp->count; i++) {
            const MapObjectEntry* m = &wp->entries[i];
            if (!(m->flags & MOBJ_FLAG_USED) || (m->flags & MOBJ_FLAG_INVISIBLE)) {
                continue;
            }
            if (strcmp(m->animName, "MOBJ_SaveBlock") == 0) {
                add(PORT_GUIDE_SAVE, m->position.x, m->position.y, m->position.z, NULL, 0, i);
            } else if (strcmp(m->animName, "MOBJ_RecoveryBlock") == 0 ||
                       strcmp(m->animName, "MOBJ_CoinTakenRecoveryBlock") == 0) {
                add(PORT_GUIDE_HEART, m->position.x, m->position.y, m->position.z, NULL, 0, i);
            }
        }
    }
    {
        ItemWork* wp = portItemGetWork();
        for (i = 0; wp != NULL && wp->entries != NULL && i < wp->count; i++) {
            const ItemEntry* it = &wp->entries[i];
            const char* name = NULL;
            if (!(it->flags & ITEM_FLAG_USED) || it->alpha == 0 ||
                (it->status & (ITEM_STATUS_IN_POUCH | ITEM_STATUS_BLINK_HIDDEN | ITEM_STATUS_PARTY_HOLD |
                               ITEM_STATUS_GET_ENDED))) {
                continue;
            }
            if (it->itemId > 0 && it->itemId < BADGE_MAX && itemDataTable[it->itemId].name != NULL) {
                name = msgSearch(itemDataTable[it->itemId].name);
            }
            add(PORT_GUIDE_ITEM, it->position.x, it->position.y, it->position.z, name, 0, i);
        }
    }
}

/* the nearest thing of a sound within reach, or NULL; *count: how many there are within it (ways out: open ones) */
static const Thing* nearest(int sound, float reach, int* count) {
    const Thing* best = NULL;
    int i, n = 0;
    for (i = 0; i < sThingCount; i++) {
        const Thing* t = &sThings[i];
        if (t->sound != sound || t->dist > reach || !t->open) {
            continue;
        }
        n++;
        if (best == NULL || t->dist < best->dist) {
            best = t;
        }
    }
    if (count != NULL) {
        *count = n;
    }
    return best;
}

/* --- the way on: over the rooms' exits towards the story's next area --- */

static short* sDist; /* per room: exits to a room of the area, -1 none */
static char sDistArea[8];

static int exitTarget(const PortAreaExit* e) {
    if (e->toRoom >= 0) {
        return e->toRoom;
    }
    return e->to != NULL ? portAreaRoomFind(e->to) : -1;
}

static void distancesTo(const char* area) {
    int i, changed, pass;
    if (sDist != NULL && strncmp(sDistArea, area, sizeof(sDistArea) - 1) == 0) {
        return;
    }
    snprintf(sDistArea, sizeof(sDistArea), "%s", area);
    free(sDist);
    sDist = (short*)malloc(sizeof(short) * (size_t)(portAreaRoomCount > 0 ? portAreaRoomCount : 1));
    if (sDist == NULL) {
        return;
    }
    for (i = 0; i < portAreaRoomCount; i++) {
        sDist[i] = (short)(strncmp(portAreaRooms[i].area, area, 3) == 0 ? 0 : -1);
    }
    for (pass = 0, changed = 1; changed && pass < portAreaRoomCount; pass++) {
        changed = 0;
        for (i = 0; i < portAreaExitCount; i++) {
            const PortAreaExit* e = &portAreaExits[i];
            const int to = exitTarget(e);
            if (e->room < 0 || e->room >= portAreaRoomCount || to < 0 || to >= portAreaRoomCount || sDist[to] < 0) {
                continue;
            }
            if (sDist[e->room] < 0 || sDist[to] + 1 < sDist[e->room]) {
                sDist[e->room] = (short)(sDist[to] + 1);
                changed = 1;
            }
        }
    }
}

/* the way out of this room the story's way goes by (sThings' index), or -1; *here: the room is in that area;
 * *blocked: a next area is known but no open way out of this room leads towards it (none pointed at, and Where am
 * I? says so). Only open ways out are ever pointed at (exitOpen): never a locked door, a pipe not usable yet or an
 * exit the story keeps closed. The rooms beyond are taken as the area maps join them; of those the story may still
 * close one, which only this room's own state can't tell: the nearest open way towards the area is the best known */
static int wayOn(int* here, int* blocked) {
    const char* area = NULL;
    const char* step = NULL;
    int i, best = -1, bestDist = 0;
    *here = 0;
    *blocked = 0;
    if (!beroTableIsThisRoom() || !portJournalNextStep(&area, &step) || area == NULL) {
        return -1;
    }
    distancesTo(area);
    if (sDist == NULL) {
        return -1;
    }
    *here = strncmp(gp->currentMapName, area, 3) == 0;
    for (i = 0; i < sThingCount; i++) {
        const Thing* t = &sThings[i];
        const BeroEntry* b;
        int to, d;
        if (t->sound != PORT_GUIDE_WAY_OUT || !t->open) {
            continue;
        }
        b = BeroINFOARR[t->index];
        to = b->nextMapName != NULL ? portAreaRoomFind(b->nextMapName) : -1;
        if (to < 0) {
            continue;
        }
        if (*here) {
            /* in the area: a room of it not seen yet */
            if (strncmp(portAreaRooms[to].area, area, 3) != 0 || portAreaMineVisited(to)) {
                continue;
            }
            d = 0;
        } else if (sDist[to] < 0) {
            continue;
        } else {
            d = sDist[to];
        }
        if (best < 0 || d < bestDist || (d == bestDist && t->dist < sThings[best].dist)) {
            best = i;
            bestDist = d;
        }
    }
    *blocked = best < 0 && !*here;
    return best;
}

/* --- the sounds --- */

static const float kReach[3] = {250.0f, 500.0f, 1500.0f};
static const int kPace[3] = {75, 120, 240}; /* frames between rounds */

typedef struct Due {
    unsigned at;
    int sound;
    float pan, pitch, gain;
} Due;
static Due sDue[8];
static int sDueCount;
static unsigned sFrame;

static void queue(const Thing* t, unsigned at, float reach, float floorGain) {
    Due* d;
    float g, f;
    if (t == NULL || sDueCount >= (int)(sizeof(sDue) / sizeof(sDue[0]))) {
        return;
    }
    d = &sDue[sDueCount++];
    d->at = at;
    d->sound = t->sound;
    f = t->across / (reach * 0.6f);
    d->pan = f < -1.0f ? -1.0f : f > 1.0f ? 1.0f : f;
    f = t->up / reach;
    f = f < -1.0f ? -1.0f : f > 1.0f ? 1.0f : f;
    d->pitch = powf(2.0f, f * 0.3f); /* up to about 4 semitones higher further up the picture, lower nearer */
    g = 1.0f - 0.75f * (t->dist < reach ? t->dist / reach : 1.0f);
    d->gain = (g < floorGain ? floorGain : g) * (float)*sVol / 100.0f;
}

static void playDue(void) {
    int i = 0;
    while (i < sDueCount) {
        if ((int)(sFrame - sDue[i].at) >= 0) {
            if (sPlay != NULL) {
                sPlay(sDue[i].sound, sDue[i].pan, sDue[i].pitch, sDue[i].gain);
            }
            sDue[i] = sDue[--sDueCount];
        } else {
            i++;
        }
    }
}

/* --- the reading --- */

static const char* direction(const Thing* t) {
    static const char* const kDirs[8] = {"to the right", "up and right", "up",   "up and left",
                                         "to the left",  "down and left", "down", "down and right"};
    float a;
    int s;
    if (t->dist < 40.0f) {
        return portTrGame("right here");
    }
    a = atan2f(t->up, t->across); /* 0 right, pi/2 up */
    s = (int)floorf((a + 3.14159265f / 8.0f) / (3.14159265f / 4.0f));
    s = ((s % 8) + 8) % 8;
    return portTrGame(kDirs[s]);
}

/* text += piece (game encoding) */
static void append(char* text, size_t size, const char* piece) {
    const size_t n = strlen(text);
    if (n + 1 < size) {
        snprintf(text + n, size - n, "%s%s", n > 0 ? " " : "", piece);
    }
}

/* the area's name in the game's encoding: the remake's where it renames it, the game's own (the Journal's) */
static void areaName(const char* map, char* out, size_t size) {
    char area[4], tag[24];
    const char* remake;
    const char* name;
    snprintf(area, sizeof(area), "%s", map);
    remake = portPlaceNameRemakeArea(area);
    snprintf(tag, sizeof(tag), "menu_monosiri_%s", area);
    name = remake != NULL ? portTrGame(remake) : msgSearch(tag);
    if (name != NULL && name[0] != '\0' && strcmp(name, tag) != 0) {
        snprintf(out, size, "%s", name);
    } else if ((name = portAreaName(area)) != NULL) {
        portTextForGame(name, out, size); /* (the Journal's, UTF-8) */
    } else {
        snprintf(out, size, "%s", map); /* (none: the room's own name, so something is said) */
    }
}

/* text spoken; shown (NULL: nothing) over the picture as a short notice */
static void sayIt(const char* text, const char* shown, const char* what) {
    char utf8[1024];
    portTextFromGame(text, utf8, sizeof(utf8));
    printf("[soundguide] %s: %s\n", what, utf8);
    fflush(stdout);
    if (sSay != NULL) {
        sSay(text, shown);
    }
}

static void whereAmI(void) {
    char text[1024], piece[256], place[96], shown[400];
    const Thing* t;
    int n, i, ways = 0, closed = 0, here = 0, blocked = 0, way;
    text[0] = '\0';
    look();
    areaName(gp->currentMapName, place, sizeof(place));
    snprintf(piece, sizeof(piece), "%s.", place);
    append(text, sizeof(text), piece);
    /* (shown over the picture: the place and the way on only, a line or two; the rest is spoken, and a
     * seven-line block covered the top of the room) */
    snprintf(shown, sizeof(shown), "%s", piece);
    /* the ways out, each where it is */
    piece[0] = '\0';
    for (i = 0; i < sThingCount; i++) {
        char one[64];
        const char* kKinds[3] = {"a way %s", "a door %s", "a pipe %s"};
        t = &sThings[i];
        if (t->sound != PORT_GUIDE_WAY_OUT) {
            continue;
        }
        if (!t->open) {
            closed++; /* (a locked door, a pipe not usable yet: counted, never pointed at) */
            continue;
        }
        snprintf(one, sizeof(one), portTrGame(kKinds[t->kind]), direction(t));
        snprintf(piece + strlen(piece), sizeof(piece) - strlen(piece), "%s%s", ways > 0 ? ", " : "", one);
        ways++;
    }
    if (ways > 0) {
        char line[300];
        snprintf(line, sizeof(line), portTrGame("Ways out: %s."), piece);
        append(text, sizeof(text), line);
    } else {
        append(text, sizeof(text), portTrGame("No ways out found."));
    }
    if (closed > 0) {
        snprintf(piece, sizeof(piece), portTrGame("%d more closed for now."), closed);
        append(text, sizeof(text), piece);
    }
    if ((t = nearest(PORT_GUIDE_PERSON, 1e9f, &n)) != NULL) {
        const char* who = t->name != NULL ? t->name : portTrGame("someone");
        if (n == 1) {
            snprintf(piece, sizeof(piece), portTrGame("One person: %s, %s."), who, direction(t));
        } else {
            snprintf(piece, sizeof(piece), portTrGame("%d people. The nearest: %s, %s."), n, who, direction(t));
        }
        append(text, sizeof(text), piece);
    }
    if ((t = nearest(PORT_GUIDE_ENEMY, 1e9f, &n)) != NULL) {
        if (n == 1) {
            snprintf(piece, sizeof(piece), portTrGame("One enemy, %s."), direction(t));
        } else {
            snprintf(piece, sizeof(piece), portTrGame("%d enemies. The nearest: %s."), n, direction(t));
        }
        append(text, sizeof(text), piece);
    }
    if ((t = nearest(PORT_GUIDE_SAVE, 1e9f, NULL)) != NULL) {
        snprintf(piece, sizeof(piece), portTrGame("A Save Block, %s."), direction(t));
        append(text, sizeof(text), piece);
    }
    if ((t = nearest(PORT_GUIDE_HEART, 1e9f, NULL)) != NULL) {
        snprintf(piece, sizeof(piece), portTrGame("A Heart Block, %s."), direction(t));
        append(text, sizeof(text), piece);
    }
    if ((t = nearest(PORT_GUIDE_ITEM, 1e9f, &n)) != NULL) {
        const char* what = t->name != NULL ? t->name : portTrGame("something");
        if (n == 1) {
            snprintf(piece, sizeof(piece), portTrGame("One item: %s, %s."), what, direction(t));
        } else {
            snprintf(piece, sizeof(piece), portTrGame("%d items. The nearest: %s, %s."), n, what, direction(t));
        }
        append(text, sizeof(text), piece);
    }
    way = wayOn(&here, &blocked);
    if (way >= 0) {
        char one[64];
        const char* kKinds[3] = {"a way %s", "a door %s", "a pipe %s"};
        snprintf(one, sizeof(one), portTrGame(kKinds[sThings[way].kind]), direction(&sThings[way]));
        snprintf(piece, sizeof(piece), portTrGame("The way on: %s."), one);
        append(text, sizeof(text), piece);
        append(shown, sizeof(shown), piece);
    } else if (here) {
        append(text, sizeof(text), portTrGame("The story goes on in this area."));
        append(shown, sizeof(shown), portTrGame("The story goes on in this area."));
    } else if (blocked) {
        append(text, sizeof(text), portTrGame("No open way on from here yet."));
        append(shown, sizeof(shown), portTrGame("No open way on from here yet."));
    }
    sayIt(text, shown, "where");
}

/* --- each frame --- */

static char sRoom[16];
static char sArea[4];
static int sRoomFrames;
static int sLastWay = -2;

void portSoundGuideFrame(void) {
    static int sTestWhere = -1;
    int field, calm, every, here, blocked, way;
    float reach;
    declare();
    if (sTestWhere < 0) {
        const char* env = getenv("TTYD_SOUND_GUIDE_WHERE");
        sTestWhere = env != NULL ? atoi(env) : 0;
    }
    if (*sMode == 0 || gp == NULL) {
        sWhereAsked = 0;
        sDueCount = 0;
        sRoom[0] = '\0';
        sArea[0] = '\0';
        return;
    }
    field = seqGetSeq() == SEQ_GAME && !gp->inBattle && marioGetPtr() != NULL;
    if (!field) {
        sDueCount = 0;
        if (sWhereAsked) {
            sWhereAsked = 0;
            sayIt(portTrGame("Where am I? works in the field."), portTrGame("Where am I? works in the field."),
                  "where");
        }
        return;
    }
    sFrame++;
    if (strncmp(sRoom, gp->currentMapName, sizeof(sRoom)) != 0) {
        snprintf(sRoom, sizeof(sRoom), "%s", gp->currentMapName);
        sRoomFrames = 0;
        sDueCount = 0;
        sLastWay = -2;
    }
    sRoomFrames++;
    if (sRoomFrames < 30) {
        return; /* (the room's exits and people set up first) */
    }
    if (sRoomFrames == 30) {
        int counts[PORT_GUIDE_SOUND_COUNT] = {0};
        int i;
        look();
        for (i = 0; i < sThingCount; i++) {
            counts[sThings[i].sound] += sThings[i].open;
        }
        printf("[soundguide] room %s: ways %d, people %d, enemies %d, saves %d, hearts %d, items %d\n", sRoom,
               counts[PORT_GUIDE_WAY_OUT], counts[PORT_GUIDE_PERSON], counts[PORT_GUIDE_ENEMY], counts[PORT_GUIDE_SAVE],
               counts[PORT_GUIDE_HEART], counts[PORT_GUIDE_ITEM]);
        fflush(stdout);
        if (strncmp(sArea, sRoom, 3) != 0) { /* a new area: its name */
            char place[96];
            snprintf(sArea, sizeof(sArea), "%s", sRoom);
            areaName(sRoom, place, sizeof(place));
            sayIt(place, NULL, "area");
        }
        portDiscoverReady("sound_guide");
    }
    if (sTestWhere > 0 && sRoomFrames == sTestWhere) {
        sWhereAsked = 1;
    }
    if (sWhereAsked) {
        sWhereAsked = 0;
        whereAmI();
    }
    calm = marioCtrlOffChk() == 0 && marioKeyOffChk() == 0 && !portSpeechWindowUp();
    if (!calm) {
        sDueCount = 0;
        return;
    }
    every = kPace[*sPace >= 0 && *sPace <= 2 ? *sPace : 1];
    reach = kReach[*sReach >= 0 && *sReach <= 2 ? *sReach : 1];
    if (sFrame % (unsigned)every == 0) {
        /* things nearby: the nearest of each kind, one after another */
        static const int kOrder[] = {PORT_GUIDE_WAY_OUT, PORT_GUIDE_PERSON, PORT_GUIDE_ENEMY,
                                     PORT_GUIDE_SAVE,    PORT_GUIDE_HEART,  PORT_GUIDE_ITEM};
        unsigned at = sFrame;
        size_t k;
        look();
        for (k = 0; k < sizeof(kOrder) / sizeof(kOrder[0]); k++) {
            const Thing* t = nearest(kOrder[k], reach, NULL);
            if (t != NULL) {
                queue(t, at, reach, 0.0f);
                at += 10;
            }
        }
    } else if (*sMode == 2 && sFrame % (unsigned)every == (unsigned)every / 2) {
        /* the way on: from its way out, wherever it is in the room (never quieter than a third) */
        look();
        way = wayOn(&here, &blocked);
        if (way != sLastWay) {
            sLastWay = way;
            if (way >= 0) {
                const BeroEntry* b = BeroINFOARR[sThings[way].index];
                printf("[soundguide] way %s to %s\n", b->hitName, b->nextMapName != NULL ? b->nextMapName : "-");
            } else {
                printf("[soundguide] way none%s\n", here ? " (in the area)" : blocked ? " (none open)" : "");
            }
            fflush(stdout);
        }
        if (way >= 0) {
            Thing t = sThings[way];
            t.sound = PORT_GUIDE_WAY_ON;
            queue(&t, sFrame, sThings[way].dist > reach ? sThings[way].dist : reach, 0.35f);
        }
    }
    playDue();
}
