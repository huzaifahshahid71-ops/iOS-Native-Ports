/* Paper Cut's people without a fixed spot (port/include/port/world_people.h): placed on a searched spot near their
 * anchor once per visit, talked to in the game's own windows, a step at a time as their feature writes it. */
#include "port/world_people.h"
#include "port/album.h"
#include "port/express_mysteries.h"
#include "port/field_study.h"
#include "port/field_trials.h"
#include "port/heads_up.h"
#include "port/hook_list.h"
#include "port/partners_home.h"
#include "port/pc_guide.h"
#include "port/plaza_toadette.h"
#include "port/world_npc_clear.h"
#include "port/mod_host.h"
#include "port/postgame_extra.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "driver/hitdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "port/registry_full.h"

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

#define PEOPLE 16
#define GRID 25.0f
#define REACH 400.0f
#define PER_FRAME 48 /* the spots looked at a frame */

static PortPerson sPeople[PEOPLE];
static int sCount;

void portPeopleAdd(const PortPerson* p) {
    if (sCount < PEOPLE && p != NULL && p->name != NULL) {
        sPeople[sCount++] = *p;
    } else if (p != NULL && p->name != NULL) {
        portRegistryFull("the world's people", PEOPLE);
    }
}

/* --- the spot ------------------------------------------------------------------------------------------- */

/* the floor's height under (x, z) near y (from 100 over it, 300 down), or 1e9 none */
static float floorAt(float x, float y, float z) {
    HitCheckQuery q;
    memset(&q, 0, sizeof(q));
    q.targetPos = (Vec){x, y + 100.0f, z};
    q.targetDir = (Vec){0.0f, -1.0f, 0.0f};
    q.targetDistance = 300.0f;
    return hitCheckVecFilter(&q, NULL) != NULL ? q.hitPos.y : 1e9f;
}

static int wallAlong(float x, float y, float z, float dx, float dz, float d) {
    HitCheckQuery q;
    memset(&q, 0, sizeof(q));
    q.targetPos = (Vec){x, y + 20.0f, z};
    q.targetDir = (Vec){dx, 0.0f, dz};
    q.targetDistance = d;
    return hitCheckVecFilter(&q, NULL) != NULL;
}

static float nearestNpc(float x, float z, const char* self) {
    NpcWork* w = npcGetWorkPtr();
    float best = 9999.0f;
    int i;
    for (i = 0; w != NULL && i < w->total; i++) {
        const NpcEntry* n = &w->entries[i];
        float d;
        if (!(n->flags & 1) || strcmp(n->description, self) == 0 || n->position.y < -500.0f) {
            continue;
        }
        d = hypotf(n->position.x - x, n->position.z - z);
        best = d < best ? d : best;
    }
    return best;
}

/* the spot (x, z) passes at Mario's height y: out its floor's y and the facing (degrees, away from the wall) */
static int spotOk(const PortPerson* p, float x, float y, float z, float* fy, int* ry) {
    static const float kDir[4][2] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}}; /* the wall: north, east, south, west */
    static const int kFace[4] = {0, 270, 180, 90};
    char what[96];
    float d;
    int k;
    const float f = floorAt(x, y, z);
    if (f > 1e8f || fabsf(f - y) > 12.0f) {
        return 0;
    }
    if (nearestNpc(x, z, p->name) < 70.0f || portWorldSpotBlocks(x, f, z, p->name, what, sizeof(what), &d)) {
        return 0;
    }
    for (k = 0; k < 4; k++) {
        if (wallAlong(x, f, z, kDir[k][0], kDir[k][1], 45.0f) &&
            !wallAlong(x, f, z, -kDir[k][0], -kDir[k][1], 80.0f) &&
            fabsf(floorAt(x - kDir[k][0] * 50.0f, f, z - kDir[k][1] * 50.0f) - f) <= 12.0f) {
            *fy = f;
            *ry = kFace[k];
            return 1;
        }
    }
    return 0;
}

/* --- the talk --------------------------------------------------------------------------------------------- */

static int sTalking = -1, sStep, sMore;

/* a choice's message from English rows ("a|b|c"): translated, the widest row's width */
static void setChoice(const char* tag, const char* rows) {
    static char sChoice[1536];
    char opts[16][96];
    int n = 0, widest = 0, i, at;
    const char* s = rows;
    while (s != NULL && *s != '\0' && n < 16) {
        const char* bar = strchr(s, '|');
        const size_t len = bar != NULL ? (size_t)(bar - s) : strlen(s);
        char en[96];
        snprintf(en, sizeof(en), "%.*s", (int)(len < 95 ? len : 95), s);
        snprintf(opts[n], sizeof(opts[n]), "%s", portPgTr(en));
        n++;
        s = bar != NULL ? bar + 1 : NULL;
    }
    for (i = 0; i < n; i++) {
        const int w = (int)portModsMessageWidth(opts[i]);
        widest = w > widest ? w : widest;
    }
    at = snprintf(sChoice, sizeof(sChoice), "<select 0 %d %d %d>", n - 1, widest + 110 > 440 ? 440 : widest + 110,
                  999); /* (the top 999: placed clear of the question, msgdrv.c portSelectPlace) */
    for (i = 0; i < n && at > 0 && at < (int)sizeof(sChoice); i++) {
        at += snprintf(sChoice + at, sizeof(sChoice) - (size_t)at, "\n%s", opts[i]);
    }
    portModsSetMessage(tag, sChoice);
}

/* in: the answer (-1 none); out: LW 1 a choice follows, LW 2 the speaker, LW 3 another step follows */
USER_FUNC(evt_pp_step) {
    EvtWord* args = event->args;
    static char sText[1024];
    char line[900], rows[640];
    int made = 0, more = 0;
    const PortPerson* p = sTalking >= 0 && sTalking < sCount ? &sPeople[sTalking] : NULL;
    const int answer = evtGetValue(event, args[0]);
    (void)isFirstCall;
    line[0] = rows[0] = '\0';
    if (p != NULL && p->step != NULL) {
        more = p->step(p->id, sStep, sStep == 0 ? -1 : answer, line, (int)sizeof(line), rows, (int)sizeof(rows), &made);
    }
    if (line[0] == '\0') {
        snprintf(line, sizeof(line), "...");
    }
    snprintf(sText, sizeof(sText), "%s%s", portGameLayout(made ? line : portPgTr(line), 30, 3),
             rows[0] != '\0' ? "<o>" : "<k>");
    portModsSetMessage("pc_pp_say", sText);
    if (rows[0] != '\0') {
        setChoice("pc_pp_rows", rows);
    }
    printf("[people] %s: step %d (answer %d)%s%s\n", p != NULL ? p->name : "?", sStep, sStep == 0 ? -1 : answer,
           rows[0] != '\0' ? ", asks: " : "", rows);
    fflush(stdout);
    sStep++;
    sMore = more;
    evtSetValue(event, args[1], rows[0] != '\0');
    evtSetValue(event, args[2], p != NULL ? (EvtWord)p->name : (EvtWord) "");
    evtSetValue(event, args[3], more);
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_pp_end) {
    (void)event;
    (void)isFirstCall;
    sTalking = -1;
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(talk_common)
    SET_VALUE(LW(0), -1)
    LABEL(0)
    CALL(evt_pp_step, LW(0), LW(1), LW(2), LW(3))
    CALL(evt_msg_print, 0, STRING("pc_pp_say"), 0, LW(2))
    IF_INT_EQUAL(LW(1), 1)
        CALL(evt_msg_select, 0, STRING("pc_pp_rows"))
        CALL(evt_msg_continue)
    END_IF
    IF_INT_EQUAL(LW(3), 1)
        GOTO(0)
    END_IF
    CALL(evt_pp_end)
    RETURN
EVT_END()

USER_FUNC(evt_pp_begin) {
    sTalking = evtGetValue(event, event->args[0]);
    sStep = 0;
    (void)isFirstCall;
    return EVT_RETURN_DONE;
}

#define TALK(n)                    \
    static EVT_BEGIN(talk_##n)     \
        CALL(evt_pp_begin, n)      \
        CALL_CHILD(talk_common)    \
        RETURN                     \
    EVT_END()
TALK(0)
TALK(1)
TALK(2)
TALK(3)
TALK(4)
TALK(5)
TALK(6)
TALK(7)
TALK(8)
TALK(9)
TALK(10)
TALK(11)
TALK(12)
TALK(13)
TALK(14)
TALK(15)
static EvtWord* const kTalk[PEOPLE] = {talk_0, talk_1, talk_2,  talk_3,  talk_4,  talk_5,  talk_6,  talk_7,
                                       talk_8, talk_9, talk_10, talk_11, talk_12, talk_13, talk_14, talk_15};

/* --- placing ------------------------------------------------------------------------------------------------ */

static NpcSetupInfo sSetup[PEOPLE][2];

/* LW(0) the name, LW(1) the model, LW(2) the tribe, LW(3)-LW(5) the place, LW(6) the setup, LW(7) the animation,
 * LW(8) the facing */
static EVT_BEGIN(spawn_evt)
    CALL(evt_npc_entry, LW(0), LW(1))
    IF_INT_EQUAL(LW(9), 1)
        CALL(evt_npc_set_tribe, LW(0), LW(2))
    END_IF
    CALL(evt_npc_set_position, LW(0), LW(3), LW(4), LW(5))
    CALL(evt_npc_set_ry, LW(0), LW(8))
    CALL(evt_npc_setup, LW(6))
    CALL(evt_npc_set_anim, LW(0), LW(7))
    RETURN
EVT_END()

static void spawn(int i, float x, float y, float z, int ry) {
    const PortPerson* p = &sPeople[i];
    EventEntry* ev;
    if (npcNameToPtr_NoAssert(p->name) != NULL) {
        return;
    }
    if (p->tribe == NULL || npcGetTribe(p->tribe) == NULL) {
        /* (the game's NPC code reads the tribe without a check: evt_npc_setup, the shadow, the talk's height) */
        printf("[people] %s: no tribe, not placed\n", p->name);
        fflush(stdout);
        return;
    }
    memset(sSetup[i], 0, sizeof(sSetup[i]));
    sSetup[i][0].name = p->name;
    sSetup[i][0].flags = NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_TALK_ANIM;
    sSetup[i][0].talkEvent = kTalk[i];
    ev = evtEntry(spawn_evt, 10, 0);
    if (ev == NULL) {
        return;
    }
    ev->lwData[0] = (EvtWord)p->name;
    ev->lwData[1] = (EvtWord)p->model;
    ev->lwData[2] = (EvtWord)(p->tribe != NULL ? p->tribe : "");
    ev->lwData[3] = (EvtWord)x;
    ev->lwData[4] = (EvtWord)y;
    ev->lwData[5] = (EvtWord)z;
    ev->lwData[6] = (EvtWord)sSetup[i];
    ev->lwData[7] = (EvtWord)p->anim;
    ev->lwData[8] = (EvtWord)ry;
    ev->lwData[9] = p->tribe != NULL;
    printf("[people] %s in %s: placed at (%.0f, %.0f, %.0f) facing %d\n", p->name, p->map, x, y, z, ry);
    fflush(stdout);
}

void portPeopleRemove(const char* name) {
    NpcEntry* n = npcNameToPtr_NoAssert(name);
    if (n != NULL) {
        npcDeleteGroup(n);
        printf("[people] %s taken away\n", name);
        fflush(stdout);
    }
}

int portPeopleHere(const char* name) {
    return npcNameToPtr_NoAssert(name) != NULL;
}

/* this visit: each person's search (the ring of the grid it is at, its step in it) and whether it's done */
static char sMap[16];
static int sDone[PEOPLE], sRing[PEOPLE], sAt[PEOPLE];
static float sY;

/* the spot k of ring r round (ax, az) (a square ring of 8r spots; r 0: the anchor) */
static void ringSpot(const PortPerson* p, int r, int k, float* x, float* z) {
    int side, off;
    if (r == 0) {
        *x = p->ax;
        *z = p->az;
        return;
    }
    side = k / (2 * r);
    off = k % (2 * r) - r;
    switch (side) {
    case 0: *x = p->ax + (float)off * GRID; *z = p->az - (float)r * GRID; break;
    case 1: *x = p->ax + (float)r * GRID; *z = p->az + (float)off * GRID; break;
    case 2: *x = p->ax - (float)off * GRID; *z = p->az + (float)r * GRID; break;
    default: *x = p->ax - (float)r * GRID; *z = p->az - (float)off * GRID; break;
    }
}

/* a hand-picked spot (p->spot): its floor within 12 of ay, nobody within 60, nothing of the story's near */
static int spotFixedOk(const PortPerson* p, float* fy) {
    char what[96];
    float d;
    const float f = floorAt(p->ax, p->ay, p->az);
    if (f > 1e8f || fabsf(f - p->ay) > 12.0f) {
        printf("[people] %s in %s: no floor at its spot (%.0f, %.0f, %.0f)\n", p->name, p->map, p->ax, p->ay, p->az);
        return 0;
    }
    if (nearestNpc(p->ax, p->az, p->name) < 60.0f) {
        printf("[people] %s in %s: someone stands at its spot (%.0f, %.0f)\n", p->name, p->map, p->ax, p->az);
        return 0;
    }
    if (portWorldSpotBlocks(p->ax, f, p->az, p->name, what, sizeof(what), &d)) {
        printf("[people] %s in %s: its spot (%.0f, %.0f) is by %s, %.0f away\n", p->name, p->map, p->ax, p->az, what, d);
        return 0;
    }
    *fy = f;
    return 1;
}

/* look at the next spots of the person's search: 1 placed or over */
static int search(int i) {
    const PortPerson* p = &sPeople[i];
    const int rings = (int)(REACH / GRID);
    int n;
    if (p->spot && sRing[i] == 0 && sAt[i] == 0) {
        float fy;
        if (spotFixedOk(p, &fy)) {
            spawn(i, p->ax, fy, p->az, p->ry);
            return 1;
        }
        fflush(stdout);
        sAt[i] = 1; /* (taken: the search goes on from its first ring, at Mario's height) */
    }
    for (n = 0; n < PER_FRAME; n++) {
        const int per = sRing[i] == 0 ? 1 : 8 * sRing[i];
        float x, z, fy;
        int ry;
        if (sAt[i] >= per) {
            sRing[i]++;
            sAt[i] = 0;
            if (sRing[i] > rings) {
                printf("[people] %s in %s: no free spot within %.0f of (%.0f, %.0f), not placed\n", p->name, p->map,
                       REACH, p->ax, p->az);
                fflush(stdout);
                return 1;
            }
            continue;
        }
        ringSpot(p, sRing[i], sAt[i]++, &x, &z);
        if (spotOk(p, x, sY, z, &fy, &ry)) {
            spawn(i, x, fy, z, ry);
            return 1;
        }
    }
    return 0;
}

static int allowed(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && !seqCheckSeq() && !portReplayActive() &&
           !portStateSyncOn();
}

static int mapMatch(const char* pattern, const char* map) {
    const size_t n = strlen(pattern);
    if (n > 0 && pattern[n - 1] == '*') {
        return strncmp(map, pattern, n - 1) == 0;
    }
    return strcmp(pattern, map) == 0;
}

void portPeopleFrame(void) {
    int i;
    if (!allowed()) {
        return;
    }
    if (strncmp(sMap, gp->currentMapName, sizeof(sMap)) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        memset(sDone, 0, sizeof(sDone));
        memset(sRing, 0, sizeof(sRing));
        memset(sAt, 0, sizeof(sAt));
        sTalking = -1;
    }
    for (i = 0; i < sCount; i++) {
        const PortPerson* p = &sPeople[i];
        if (!mapMatch(p->map, sMap)) {
            continue;
        }
        if (p->wanted == NULL || !p->wanted(p->id)) {
            if (npcNameToPtr_NoAssert(p->name) != NULL && marioChkCtrl() && sTalking != i) {
                portPeopleRemove(p->name); /* (turned off in the room: gone, while Mario is free) */
            }
            sDone[i] = 0;
            sRing[i] = sAt[i] = 0;
            continue;
        }
        if (sDone[i] || npcNameToPtr_NoAssert(p->name) != NULL) {
            sDone[i] = 1;
            continue;
        }
        /* (the room's scenes over: Mario has the controls, the menus shut) */
        if (!marioChkCtrl() || marioStGetSystemLevel() != 0) {
            continue;
        }
        if (sRing[i] == 0 && sAt[i] == 0) {
            sY = marioGetPtr()->position.y;
        }
        sDone[i] = search(i);
        return; /* (one person's search a frame) */
    }
}

/* --- the features' frame ------------------------------------------------------------------------------------ */

static void frameHook(void) {
    portAlbumFrame();
    portGuideFrame();
    portHeadsUpFrame();
    portFieldStudyFrame();
    portPartnersHomeFrame();
    portPeopleFrame();
}

void portWorldPeopleInit(void) {
    static int sInited;
    if (sInited) {
        return;
    }
    sInited = 1;
    portAlbumInit();
    portGuideInit();
    portFieldStudyInit();
    portPartnersHomeInit();
    portFieldTrialsInit(); /* (the trials' coach under Rogueport; port/include/port/field_trials.h) */
    portExpressMysteriesInit(); /* (ballot 2 #5: Excess Express mysteries; port/include/port/express_mysteries.h) */
    portPlazaToadetteInit();    /* (the Ultra Hammer's teacher in the plaza after the story) */
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
