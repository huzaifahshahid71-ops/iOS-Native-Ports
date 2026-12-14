/* Test-only hooks for playing the story unattended (port/include/port/story_test.h,
 * tools/port/story_sweep.py): a warp to any row of the game's story table,
 * battles played by the versus computer, no damage, the text advanced, and a
 * watch on the story value. Each is off unless its variable is set, and none
 * runs in an online session or a replay: normal play never sees them. */
#include "port/story_test.h"
#include "port/boss_rush2.h"
#include "port/cards_journey.h" /* portCardsJourneyOwnTalk (Aurora only: the kicks) */
#include "port/practice_jump.h"
#include "port/gameplus.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/online_end.h"
#include "port/open_world.h"
#include "port/platform.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/versus.h"
#include "port/postgame.h" /* portTrophyGalleryUp */
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "battle/battle_seq_command.h"
#include "battle/battle_audience.h"
#include "battle/battle_break_slot.h"
#include "driver/casedrv.h"
#include "driver/mobjdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "mario/mario.h"
#include "mario/mario_motion.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "data/item_data.h"
#include "event.h"
#include "party.h"
#include "party/party_yoshi.h"
#include "port/pixl.h" /* pixlFieldRunning */
#include "statuswindow.h"
#include "pmario_sound.h" /* portSfxLive, psndSFXChk: the move sweep's sound watch */

#include <dolphin/vi.h>
#include "driver/hitdrv.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
int portSecondPlayerMessagePad(void); /* second_player_pc.c */
struct BattleWorkPad* portSecondPlayerGuardPad(BattleUnit* unit); /* second_player_pc.c: whose record a guard reads */
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dlfcn.h>
#ifndef RTLD_DEFAULT /* (glibc declares it only with _GNU_SOURCE; its value) */
#define RTLD_DEFAULT ((void*)0)
#endif
#endif

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

MapObjectWork* portMobjGetWork(void);                            /* mobjdrv.c */
EventEntry* mobjRunEvent(MapObjectEntry* entry, EvtWord* eventCode); /* mobjdrv.c */
int portMsgWaiting(int* sel, int* numSel, const char** tag);    /* msgdrv.c */
void portMsgDump(void);                                         /* msgdrv.c */

static int sAutoItems, sMaxTurns = 60, sTurnsExit, sTurnsFailed;
static int sHands; /* $TTYD_HANDS: the battles fought for real (handsCommand, below) */
static int sStoryShots, sStoryShotOf; /* $TTYD_STORY_SHOTS (storyFrame) */
static u32 sStoryShotAt;
/* TTYD_AUTO_BATTLE_ASSIST=<n>: the action-command and guard assist the auto battler plays with (default 2, both
 * automatic; 0: none, a player who never presses for them: the plain fight, tests/port/testpass/pm64_jr_troopa_fair_*) */
static int sAssist = 2;
static int sTurns; /* auto-battle: commands chosen this battle */
static int sQuiet, sMaxQuiet = 3600; /* auto-battle: frames since the last command or battle step, and the cap */
int portNameEntryOpen(void); /* nameent.c */
#ifdef TTYD_BACKEND_AURORA
int portRogueWindowUp(void); /* rogue_aurora.c (port/rogue.h) */
#endif
static u32 sQuietSig;
static int sLectureThink;
/* tests: $TTYD_TEST_BINGO_PARTNER=1: the BINGO's cards turned in the partner's first turn (commandInputPre),
 * then its reels watched (1 waiting for the partner's turn, 2 the cards turned, 3 the reels spin, 4 stopped) */
static int sBingoPartner;
/* TTYD_AUTO_BATTLE_RUN=<n>: from the n-th command of a battle on, the auto battler runs away, as a planned move (no
 * STUCK, no failed run): the fights a player is meant to flee. Without it the same happens by itself when every foe
 * takes no damage (PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS on all its parts: gra_00's fake Mario, unit_faker_mario_gra.c)
 * and the battle allows Run Away (no NPC_BATTLE_NO_ESCAPE) */
static int sRunFrom;
static int sRunLogged;
/* auto-battle: the foes' HP at the last command, and how many commands since any foe lost HP. A fight nothing on
 * Mario's side can hurt (two Bald Clefts, Defence 2, against a Jump and a Headbonk of 1 a hit at story 11: 0
 * damage each) ran to the turn cap, "STUCK" and exit 6, in the online soak; it is a planned Run Away now, as
 * immune foes are (planRun) */
#define NO_HARM_COMMANDS 16
/* ... and sooner once every partner joined has been out with nothing that hurts (portVersusCpuAutoPartnersSpent:
 * storyhands_39b's Cleft and Pale Piranha at win_00, met four times on one walk, 16 commands of hits each: a Game
 * Over) */
#define NO_HARM_SPENT 4
static int sFoeHpLast, sNoHarm;

static int foeHp(const BattleWork* w) {
    int i, hp = 0;
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = w->units[i];
        if (u != NULL && u->alliance == 1 && u->currentHp > 0) {
            hp += u->currentHp;
        }
    }
    return hp;
}

/* a lesson's battle: the menu limited by the lesson's flags (battle.h) */
static int lecture(const BattleWork* wp) {
    return (wp->flags & (BATTLE_FLAG_LECTURE_LOCK_ALL | BATTLE_FLAG_LECTURE_JUMP | BATTLE_FLAG_LECTURE_HAMMER |
                         BATTLE_FLAG_LECTURE_SPECIAL | BATTLE_FLAG_LECTURE_MENU | BATTLE_FLAG_LECTURE_STEP2)) != 0;
}
static int sAutoBattle, sGod, sGodPower = 1, sAutoText, sTextLog, sReadFrames, sWatch, sControlWatch, sUntil = -1, sSettle = 300, sKickAfter = 240;
static int sEventRow = -1;
static int sHoldFrames; /* $TTYD_AUTO_BATTLE_HOLD (commandInputPre) */
static u32 sHoldFrom, sHoldLast;
static int sControl; /* frames Mario has had control and nothing to read */
static char sUntilMap[32];
static int sUntilControl; /* TTYD_STORY_UNTIL_CONTROL: the scene over (Mario's control back a while) is the end too */
static int sArrived;      /* TTYD_EVENT's map reached (or no TTYD_EVENT) */
static const char* sChoice;
#define MAX_KICKS 8
static void* sKick[MAX_KICKS];
static char sKickName[MAX_KICKS][128];
static int sKickCount;

/* never in a session or a replay: the other games, or the recording, would play on without it */
static int blocked(void) {
    /* (the trophy room's gallery view takes the controllers (portTrophyGalleryPad): the auto's A there, Mario
       keyed off as if a message waited, reopened the exhibit just closed and turned its poses, lab_trophy_gallery_look) */
    return portReplayActive() || portTrophyGalleryUp();
}

static int envInt(const char* name, int fallback) {
    const char* v = getenv(name);
    return v != NULL && *v ? atoi(v) : fallback;
}

/* --- symbols: a script by its name in the executable --- */

static void* findSymbol(const char* name) {
    const int deref = name[0] == '*';
    void* p;
#ifdef _WIN32
    p = (void*)GetProcAddress(GetModuleHandleW(NULL), name + deref);
#else
    p = dlsym(RTLD_DEFAULT, name + deref);
#endif
    if (p != NULL && deref) {
        p = *(void* const*)p; /* a static's export: a pointer to it (CMakeLists.txt's ttyd_static_exports) */
    }
    return p;
}

/* --- the running scripts, for a stuck story --- */

static void dumpEvents(void) {
    EventWork* wp = evtGetWork();
    char a[160], b[160];
    s32 i;
    for (i = 0; i < wp->count; i++) {
        EventEntry* e = &wp->entries[i];
        if (!(e->flags & 1)) {
            continue;
        }
        printf("[story]   #%d id %d at %s", (int)i, (int)e->eventId, portSymbolName(e->nextCommand, a, sizeof(a)));
        if (e->opcode == OPCODE_USER_FUNC && e->args != NULL) {
            printf(" -> %s (its message window %d)", portSymbolName((void*)e->args[0], b, sizeof(b)), (int)e->printWindowId);
        }
        /* (why it stands: stopped (flags 0x2), its speed, the command's own wait count) */
        printf(" [flags 0x%x, opcode %d, speed %.2f, wait %d]%s\n", (unsigned)e->flags, (int)e->opcode,
               (double)e->timescale, (int)e->userdata[0], e->waitingOnEvent ? " (waiting on a child)" : "");
    }
    portMsgDump(); /* the windows a script there may wait on */
    fflush(stdout);
}

/* an input script's step that ran out (input_pc.c's FAIL): this game's scripts too, as the story watch's
 * STUCK prints them (a host whose step failed first had none in its log, only its guests did) */
void portStoryTestDumpScripts(const char* why) {
    if (gp == NULL) {
        return;
    }
    printf("[story] %s (story %d, map '%s', sequence %d, frame %u); the running scripts:\n", why,
           (int)swByteGet(GSW_STORY_PROGRESS), gp->currentMapName, (int)seqGetSeq(), (unsigned)VIGetRetraceCount());
    dumpEvents();
}

/* --- TTYD_EVENT: the scenario select's warp (seq_e3.c, case 102) --- */

/* (the table's walk and its story set-up are the Practice tab's jump's too: port/include/port/practice_jump.h) */
static EventData* eventRow(int row, int* stageOut, int* idxOut, int* prevId) {
    return portEventTableRow(row, stageOut, idxOut, prevId);
}

static void eventSetUp(EventData* row, int stage, int idx, int prevId) {
    int i;
    portEventTableSetUp(row, stage, idx, prevId);
    /* the scenario select's file: 20 HP, FP and BP, a few attack items, two badges */
    memset(pouchGetPtr()->heldItems, 0, sizeof(s16) * MAX_HELD_ITEMS);
    memset(pouchGetPtr()->badges, 0, sizeof(s16) * MAX_BADGES);
    memset(pouchGetPtr()->equippedBadges, 0, sizeof(s16) * MAX_BADGES);
    pouchSetMaxHP(20);
    pouchSetHP(20);
    pouchSetMaxFP(20);
    pouchSetFP(20);
    for (i = 0; i < 8; i++) {
        pouchGetPtr()->partyData[i].currentHP = 20;
        pouchGetPtr()->partyData[i].HPLevel = 1;
    }
    for (i = 0; i < 2; i++) {
        pouchGetItem(ITEM_THUNDER_RAGE);
        pouchGetItem(ITEM_SHOOTING_STAR);
        pouchGetItem(ITEM_FIRE_FLOWER);
        pouchGetItem(ITEM_POW_BLOCK);
    }
    pouchGetPtr()->availableBP = 20;
    pouchGetPtr()->maximumBP = 20;
    pouchGetItem(ITEM_POWER_BOUNCE);
    pouchGetItem(ITEM_POWER_SMASH);
    pouchEquipBadgeID(ITEM_POWER_BOUNCE);
    pouchEquipBadgeID(ITEM_POWER_SMASH);
    {
        /* $TTYD_OPEN_SEED: an open-world randomizer file, as trace_pc.c's map warp makes one */
        const char* seed = portOpenTestSeed();
        if (seed != NULL) {
            portOpenStamp(seed, 0x0F, 0);
        }
    }
    pouchReviseMarioParam();
    pouchRevisePartyParam();
    statusWinForceUpdate();
}

/* $TTYD_STORY_ROW with $TTYD_MAP (trace_pc.c's warp): the new game set up as
 * at that row (story, set-up functions, partners), on the warp's own map */
int portStoryTestRowSetUp(int row) {
    int stage, idx, prevId;
    EventData* d = eventRow(row, &stage, &idx, &prevId);
    if (d == NULL || blocked()) {
        printf("[event] FAIL: no row %d in the story table\n", row);
        fflush(stdout);
        return 0;
    }
    eventSetUp(d, stage, idx, prevId);
    printf("[event] row %d (%s, stage %d) set up: story %d\n", row, d->textId, stage, prevId);
    fflush(stdout);
    return 1;
}

static void eventFrame(void) {
    static int state; /* 0 waiting for the title, 1 warped, 2 there */
    static time_t start;
    static char map[32];
    static int limit;
    static unsigned startFrame;
    int stage, idx, prevId;
    EventData* row;
    if (sEventRow < 0 || state == 2 || gp == NULL) {
        return;
    }
    if (start == 0) {
        start = time(NULL);
        startFrame = (unsigned)VIGetRetraceCount();
        limit = envInt("TTYD_WARP_LIMIT", 60);
    }
    row = eventRow(sEventRow, &stage, &idx, &prevId);
    if (row == NULL) {
        printf("[event] FAIL: no row %d in the story table\n", sEventRow);
        fflush(stdout);
        portTestExit(3);
    }
    if (state == 0 && (seqGetSeq() == SEQ_TITLE || seqGetSeq() == SEQ_GAME)) {
        const char* bero = row->beroName != NULL && row->beroName[0] ? row->beroName : NULL;
        eventSetUp(row, stage, idx, prevId);
        snprintf(map, sizeof(map), "%s", row->mapName);
        printf("[event] frame %u: row %d (%s, story %d, stage %d) '%s': story %d, to %s%s%s\n",
               (unsigned)VIGetRetraceCount(), sEventRow, row->textId, (int)row->id, stage,
#if VERSION >= VERSION_US
               row->nameEn,
#else
               row->textId,
#endif
               prevId, map, bero ? " " : "", bero ? bero : "");
        fflush(stdout);
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, row->mapName, bero);
        state = 1;
    } else if (state == 1 && seqGetSeq() == SEQ_GAME && strcmp(gp->currentMapName, map) == 0) {
        printf("[event] frame %u: on %s\n", (unsigned)VIGetRetraceCount(), map);
        fflush(stdout);
        state = 2;
        sArrived = 1;
    }
    if (state < 2 && portWarpLimitOver(start, (unsigned)limit, (unsigned)VIGetRetraceCount() - startFrame)) {
        printf("[event] FAIL: %s not reached in %ds (sequence %d, map '%s')\n", map[0] ? map : "the title", limit,
               (int)seqGetSeq(), gp->currentMapName);
        fflush(stdout);
        portTestExit(3);
    }
}

/* every frame (portTraceFrame, from the VI retrace as $TTYD_MAP's warp): the
 * title runs no field frame, so marioStMain's hook would never see it */
void portStoryTestEventFrame(void) {
    if (blocked()) {
        return;
    }
    eventFrame();
}

/* --- TTYD_STORY_KICK: a script started as the game would start it --- */

static int sKickEvt = -1, sKickNext, sKickRounds;
static u32 sKickWaitSaid; /* (the last "kick waits" line: one each 10 s) */
static NpcEntry* sKickNpc;
static char sKickMap[16]; /* the map the kicked talk began on */

/* a walk: towards a hit object (an exit's zone) or a point ("_" keeps Mario's own x or z) */
static int sWalkFrames = -1, sWalkStuck, sWalkTries, sWalkDetour, sWalkStory, sWalkPast;
static s8 sWalkStickX, sWalkStickY;
static char sWalkTo[64], sWalkMap[16];
static Vec sWalkPrev;

static int walkTarget(Vec* to) {
    MarioWork* m = marioGetPtr();
    if (strchr(sWalkTo, ':') != NULL) {
        char x[24], z[24];
        if (sscanf(sWalkTo, "%23[^:]:%23s", x, z) != 2) {
            return 0;
        }
        to->x = x[0] == '_' ? m->position.x : (f32)atof(x);
        to->y = m->position.y;
        to->z = z[0] == '_' ? m->position.z : (f32)atof(z);
        return 1;
    }
    hitObjGetPos(sWalkTo, to);
    return 1;
}

static void kick(int k) {
    void* code = sKick[k];
    int i;
    EventEntry* e = NULL;
    if (strncmp(sKickName[k], "case:", 5) == 0) {
        /* a hit object's case (a door's, a sign's): triggered as when its condition holds */
        for (i = 0; i < 64; i++) {
            CaseEntry* c = caseIdToPtr(i);
            if (c != NULL && strcmp(c->hitObjName, sKickName[k] + 5) == 0) {
                c->flags |= CASE_ENTRY_FLAG_TRIGGERED;
                printf("[story] frame %u: kick %s: its case\n", (unsigned)VIGetRetraceCount(), sKickName[k]);
                fflush(stdout);
                return;
            }
        }
        printf("[story] frame %u: kick %s: no case on it\n", (unsigned)VIGetRetraceCount(), sKickName[k]);
        fflush(stdout);
        return;
    }
    if (strncmp(sKickName[k], "walk:", 5) == 0) {
        snprintf(sWalkTo, sizeof(sWalkTo), "%s", sKickName[k] + 5);
        snprintf(sWalkMap, sizeof(sWalkMap), "%s", gp->currentMapName);
        sWalkFrames = 0;
        sWalkStuck = sWalkTries = sWalkDetour = 0;
        sWalkPrev = marioGetPtr()->position;
        sWalkStory = swByteGet(GSW_STORY_PROGRESS);
        printf("[story] frame %u: kick %s: walking there\n", (unsigned)VIGetRetraceCount(), sKickName[k]);
        fflush(stdout);
        return;
    }
    for (i = 0; i < 64; i++) {
        CaseEntry* c = caseIdToPtr(i); /* (NULL for a free slot) */
        if (c != NULL && (c->flags & CASE_ENTRY_FLAG_IN_USE) && c->evtCode == code) {
            c->flags |= CASE_ENTRY_FLAG_TRIGGERED; /* caseMain starts it next, as when its condition holds */
            printf("[story] frame %u: kick %s: case '%s'\n", (unsigned)VIGetRetraceCount(), sKickName[k], c->hitObjName);
            fflush(stdout);
            return;
        }
    }
    {
        NpcWork* wp = npcGetWorkPtr();
        for (i = 0; i < wp->total; i++) {
            NpcEntry* npc = &wp->entries[i];
            if ((npc->flags & NPC_FLAG_USED) &&
                (npc->talkEvt == code
#ifdef TTYD_BACKEND_AURORA
                 /* (or its own talk under a card player's offer, Tattle cards' wrapper: Cortez's ferry in muj_00 at
                    story 280 was "no NPC with it here", scenes_skull_muj; the talk itself, as "Just talk" runs it) */
                 || ((void*)npc->talkEvt != NULL && portCardsJourneyOwnTalk(npc) == (void*)code)
#endif
                     )) {
                /* as fbatTalkMode does when A is pressed in front of it */
                evtStopID(npc->regularEvtId);
                marioKeyOff();
                partyKeyOff();
                e = evtEntry(code, 0, 0);
                e->wNpcEventType = 6;
                e->ownerNPC = npc;
                marioChgTalkMotion();
                sKickNpc = npc;
                snprintf(sKickMap, sizeof(sKickMap), "%s", gp->currentMapName);
                printf("[story] frame %u: kick %s: talk to '%s'\n", (unsigned)VIGetRetraceCount(), sKickName[k],
                       npc->description);
                break;
            }
        }
    }
    if (e == NULL) {
        MapObjectWork* wp = portMobjGetWork();
        for (i = 0; i < wp->count; i++) {
            MapObjectEntry* m = &wp->entries[i];
            if ((m->flags & MOBJ_FLAG_USED) && (void*)m->event == code) {
                e = mobjRunEvent(m, (EvtWord*)m->event);
                printf("[story] frame %u: kick %s: map object '%s'\n", (unsigned)VIGetRetraceCount(), sKickName[k],
                       m->name);
                break;
            }
        }
    }
    if (e == NULL && strncmp(sKickName[k], "talk:", 5) == 0) {
        /* an NPC's talk script with no NPC to own it ("me" is nobody): run alone it read a NULL NPC and
         * crashed (gon_03's leader Dull Bones once he had left); wait for the NPC instead */
        printf("[story] frame %u: kick %s: no NPC with it here\n", (unsigned)VIGetRetraceCount(), sKickName[k]);
        fflush(stdout);
        return;
    }
    if (e == NULL) {
        e = evtEntry(code, 0, 0);
        printf("[story] frame %u: kick %s: on its own\n", (unsigned)VIGetRetraceCount(), sKickName[k]);
    }
    fflush(stdout);
    sKickEvt = e != NULL ? e->eventId : -1;
}

/* --- the frame --- */


static void storyFrame(void) {
    static int last = -1, settle = -1, stuckSaid, exiting;
    static u32 lastChange;
    const u32 f = VIGetRetraceCount();
    const int story = swByteGet(GSW_STORY_PROGRESS);
    int sel, num;
    const char* tag = NULL;
    if (exiting) {
        if (!portShotPending()) {
            portTestExit(exiting - 1);
        }
        return;
    }
    if (story != last) {
        if (sWatch > 0 || sUntil >= 0) {
            printf("[story] frame %u: %d -> %d (map '%s', sequence %d)\n", (unsigned)f, last, story,
                   gp->currentMapName, (int)seqGetSeq());
            fflush(stdout);
        }
        if (sStoryShots && last >= 0) {
            /* $TTYD_STORY_SHOTS (Aurora): each step of the story in pictures, as it changes and 2 s on (the
               scene it opens): story_NNN, story_NNN_b */
            char name[32];
            snprintf(name, sizeof(name), "story_%03d", story);
            portShotRequest(name);
            sStoryShotAt = f + 120;
            sStoryShotOf = story;
        }
        last = story;
        lastChange = f;
        stuckSaid = 0;
    }
    if (sStoryShotAt != 0 && (s32)(f - sStoryShotAt) >= 0) {
        char name[32];
        snprintf(name, sizeof(name), "story_%03d_b", sStoryShotOf);
        portShotRequest(name);
        sStoryShotAt = 0;
    }
    if (seqGetSeq() == SEQ_GAME_OVER && sHands && !exiting) {
        /* (the hands: a fight lost is the run's failure, said at once, not a wait that runs out later) */
        printf("[story] FAIL: a Game Over at frame %u, the battles fought for real (story %d, map '%s')\n",
               (unsigned)f, story, gp->currentMapName);
        fflush(stdout);
        portShotRequest("game_over");
        exiting = 7 + 1;
        return;
    }
    if (seqGetSeq() == SEQ_GAME_OVER && sUntil >= 0) {
        printf("[story] FAIL: a Game Over at frame %u (story %d, map '%s')\n", (unsigned)f, story, gp->currentMapName);
        fflush(stdout);
        portShotRequest("story");
        exiting = 7 + 1;
        return;
    }
    if (sWatch > 0 && !stuckSaid && f - lastChange >= (u32)sWatch * 60) {
        printf("[story] STUCK: story %d unchanged for %ds (map '%s', sequence %d, frame %u); the running scripts:\n",
               story, sWatch, gp->currentMapName, (int)seqGetSeq(), (unsigned)f);
        dumpEvents();
        stuckSaid = 1;
        if (sUntil >= 0) {
            portShotRequest("story");
            exiting = 6 + 1;
            return;
        }
    }
    /* TTYD_CONTROL_WATCH (random play, tools/port/monkey.py): in the field, Mario without control that
     * long (no battle, no map change) is a softlock: the scripts that hold him, then exit 6 */
    if (sControlWatch > 0) {
        static u32 lastControl, lastSeen;
        const BOOL gap = f - lastSeen > 2; /* this hook not run meanwhile (a battle, a map change) */
        lastSeen = f;
        if (seqGetSeq() != SEQ_GAME || marioChkKey() || lastControl == 0 || gap) {
            lastControl = f;
        } else if (f - lastControl >= (u32)sControlWatch * 60) {
            printf("[story] NO CONTROL: Mario without control for %ds (story %d, map '%s', frame %u); the running "
                   "scripts:\n",
                   sControlWatch, story, gp->currentMapName, (unsigned)f);
            dumpEvents();
            exiting = 6 + 1;
            return;
        }
    }
    if (sUntil >= 0 && settle < 0 &&
        (story >= sUntil || (sUntilMap[0] && seqGetSeq() == SEQ_GAME && strcmp(gp->currentMapName, sUntilMap) == 0) ||
         (sUntilControl && sArrived && sControl >= sUntilControl))) {
        printf("[story] reached: story %d (map '%s') at frame %u\n", story, gp->currentMapName, (unsigned)f);
        fflush(stdout);
        settle = 0;
    }
    if (settle >= 0 && ++settle >= sSettle) {
        printf("[story] PASS: story %d (map '%s', sequence %d) at frame %u\n", story, gp->currentMapName,
               (int)seqGetSeq(), (unsigned)f);
        fflush(stdout);
        portShotRequest("story");
        exiting = 0 + 1;
        return;
    }
    /* the kicks: once Mario has had control a while and the story hasn't moved */
    /* (not while a battle the script started is up: the field's scripts are out of sight then, and a talk that
       fights and goes on after (a badge's try, b2_badge_try_on) read as ended, its keys never given back) */
    if (sKickEvt >= 0 && seqGetSeq() != SEQ_BATTLE && !evtCheckID(sKickEvt)) {
        if (sKickNpc != NULL && (seqGetSeq() != SEQ_GAME || strcmp(gp->currentMapName, sKickMap) != 0)) {
            sKickNpc = NULL; /* the talk ended in a map change: fbatTalkMode never sees its end (the next map's
                                Mario starts afresh, marioReInit), so no keys given back here either */
        }
        if (sKickNpc != NULL) { /* a talk's end, as fbatTalkMode's */
            if (sKickNpc->flags & NPC_FLAG_USED) {
                evtStartID(sKickNpc->regularEvtId);
            }
            marioKeyOn();
            partyKeyOn();
            marioChgStayMotion();
            sKickNpc = NULL;
        }
        sKickEvt = -1;
    }
    {
        const int key = marioChkKey();
        const int waiting = portMsgWaiting(&sel, &num, &tag);
        if (seqGetSeq() == SEQ_GAME && key && waiting == 0 && sKickEvt < 0 && sWalkFrames < 0) {
            sControl++;
        } else {
            if (sKickCount > 0 && sControl >= 60) {
                /* (a count toward the kick cut short: what cut it) */
                printf("[story] kick count %d cut: seq %d, keys %s, a message %d%s%s, kick event %d, walk %d (map "
                       "'%s', frame %u)\n",
                       sControl, (int)seqGetSeq(), key ? "on" : "off", waiting, tag != NULL ? " " : "",
                       tag != NULL ? tag : "", sKickEvt, sWalkFrames, gp->currentMapName, (unsigned)f);
                fflush(stdout);
            }
            sControl = 0;
            if (sKickCount > 0 && (u32)(f - sKickWaitSaid) >= 600) {
                /* (what holds a kick back, said every 10 s: kicks that never came failed six rows at once, the
                   field idle with control. Not on f % 600: a fast run's frames go by several retraces at a time,
                   and that frame never came) */
                sKickWaitSaid = f;
                printf("[story] kick waits: seq %d, keys %s, a message %s%s%s, kick event %d, walk %d (map '%s', "
                       "frame %u)\n",
                       (int)seqGetSeq(), key ? "on" : "off",
                       waiting == 0 ? "none" : waiting == 2 ? "choice" : waiting == 1 ? "waiting" : "window up",
                       waiting != 0 && tag != NULL ? " " : "", waiting != 0 && tag != NULL ? tag : "", sKickEvt,
                       sWalkFrames, gp->currentMapName, (unsigned)f);
                fflush(stdout);
            }
        }
    }
    static int sKickMax = -1;
    if (sKickMax < 0) {
        /* $TTYD_STORY_KICK_ROUNDS: the kicks' rounds (default 3; 1: the scene once, its aftermath left on screen) */
        const char* r = getenv("TTYD_STORY_KICK_ROUNDS");
        sKickMax = r != NULL && atoi(r) > 0 ? atoi(r) : 3;
    }
    if (sKickCount > 0 && sControl >= sKickAfter && settle < 0 && sKickRounds < sKickMax) {
        sControl = 0;
        kick(sKickNext);
        if (++sKickNext >= sKickCount) {
            sKickNext = 0;
            sKickRounds++;
        }
    }
}

/* an input script's `hp N` under TTYD_GOD: Mario's HP left at N until a battle has come and gone (the refill
 * below took it back before the battle read it: Power Rush's danger, win_danger, win_1hp never met) */
static int sGodHpHeld; /* 1: held; 2: held, a battle seen */

void portStoryTestHoldHp(void) {
    sGodHpHeld = 1;
}

/* $TTYD_FOE_HP=N (tests): every enemy in a battle with less HP raised to N, once, as it comes in, so a long move
 * plays out whole on a weak foe (a Bros. Attack's six stomps on a 2-HP Goomba ended at the first) */
static void foeHpFrame(void) {
    static int sFoeHp = -1;
    /* (each unit once: the slot's unit and its kind when raised; a later "foe_hp 1" (input_pc.c, to end the fight)
       is the script's, not raised again. r71_labsb2's team_attacks look/lang rows: 1 HP raised back to 20 every
       time, so the fight never ended) */
    static const BattleUnit* sDone[BATTLE_UNIT_MAX];
    static int sDoneKind[BATTLE_UNIT_MAX];
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (sFoeHp < 0) {
        const char* v = getenv("TTYD_FOE_HP");
        sFoeHp = v != NULL ? atoi(v) : 0;
    }
    if (sFoeHp <= 0 || wp == NULL || gp == NULL || !gp->inBattle) {
        memset(sDone, 0, sizeof(sDone));
        return;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        if (u != NULL && sDone[i] == u && sDoneKind[i] == (int)u->currentKind) {
            continue;
        }
        if (u != NULL && u->alliance == 1 && u->currentHp > 0 && u->maxHp < sFoeHp) {
            sDone[i] = u;
            sDoneKind[i] = (int)u->currentKind;
            printf("[story] test: kind %d's HP %d raised to %d ($TTYD_FOE_HP)\n", (int)u->currentKind,
                   (int)u->maxHp, sFoeHp);
            fflush(stdout);
            u->maxHp = (s16)sFoeHp;
            u->currentHp = (s16)sFoeHp;
        }
    }
}

static void godFrame(void) {
    PouchData* pouch = pouchGetPtr();
    int i;
    if (sGodHpHeld == 1 && seqGetSeq() == SEQ_BATTLE) {
        sGodHpHeld = 2;
    }
    if (seqGetSeq() != SEQ_GAME) {
        return;
    }
    if (sGodHpHeld == 2) {
        sGodHpHeld = 0;
    }
    if (!sGodHpHeld && pouch->currentHP < pouch->maximumHP) {
        pouchSetHP(pouch->maximumHP);
    }
    if (pouch->currentFP < pouch->maximumFP) {
        pouchSetFP(pouch->maximumFP);
    }
    for (i = 1; i < 8; i++) {
        if (pouch->partyData[i].currentHP < pouch->partyData[i].maximumHP) {
            pouch->partyData[i].currentHP = pouch->partyData[i].maximumHP;
        }
    }
}

/* action commands and guards automatic (the accessibility assist: Settings, "ac_attack_assist" 2);
 * at start and now and then after, over whatever the settings file says */
static void forceAssist(void) {
    int *a, *g;
    if (sAssist < 0) {
        return; /* ($TTYD_AUTO_BATTLE_ASSIST -1: left as the settings are, a test of the assist rows themselves) */
    }
    (void)portGameplus("ac_attack_assist"); /* (its settings declared) */
    a = portSettingsFind("ac_attack_assist");
    g = portSettingsFind("ac_guard_assist");
    if (a != NULL) {
        *a = sAssist;
    }
    if (g != NULL) {
        *g = sAssist;
    }
}

static int sSweep, sSweepPhase; /* (the move sweep, below) */
static void sweepMoveOver(const char* how);
static void sweepSoundWatch(void);
static void sweepMoveLength(void);

/* $TTYD_BATTLE_SHOTS=<n> (Aurora runs: a story run's fights in pictures): each battle numbered from 1,
 * "battle_NN_start" as it is up, "battle_NN_tKK" every n frames while it lasts, "battle_NN_end" 180 frames into
 * its end (the win's poses, the level-up) or as it leaves; a battle that can't be run from (a boss's) also
 * "boss_start" and "boss_end", the marks a review clip of the fight starts and ends at (testpass.py "clip":
 * "@boss_start" .. "@boss_end"); in it "boss_turnNN" as Mario's NNth command menu comes up and "boss_won" as
 * the fight is over, so its review clips are each a readable length: the entry (@boss_start .. @boss_turn01), the
 * first turns (@boss_turn01 .. @boss_turn03), the finish (@boss_won .. @boss_end) */
static int sBattleShots, sShotIn, sShotBattle, sShotTick, sShotBoss, sShotEnd, sShotTurn;

/* Mario's command menu coming up (commandInitPre): a boss fight's "boss_turnNN" */
static void battleShotsTurn(BattleWork* wp) {
    BattleUnit* unit = wp != NULL ? BattleGetUnitPtr(wp, wp->activeUnitId) : NULL;
    char name[24];
    if (!sBattleShots || !sShotIn || !sShotBoss || unit == NULL || unit->currentKind != UNIT_MARIO ||
        sShotTurn >= 99) {
        return;
    }
    snprintf(name, sizeof(name), "boss_turn%02d", ++sShotTurn);
    portShotRequest(name);
}

/* a story boss by its unit's kind, for the fights whose setup lets Mario run (none flagged NPC_BATTLE_NO_ESCAPE) */
static int bossByKind(const BattleWork* wp) {
    static const BattleUnitType kBosses[] = {UNIT_RAWK_HAWK};
    int i;
    size_t k;
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = wp->units[i];
        for (k = 0; u != NULL && u->alliance == 1 && k < sizeof(kBosses) / sizeof(kBosses[0]); k++) {
            if (u->currentKind == kBosses[k]) {
                return 1;
            }
        }
    }
    return 0;
}

static void battleShots(void) {
    BattleWork* wp = _battleWorkPointer;
    const int inBattle = seqGetSeq() == SEQ_BATTLE && wp != NULL;
    char name[48];
    if (inBattle && !sShotIn) {
        sShotIn = 1;
        sShotBattle++;
        sShotTick = 0;
        sShotEnd = 0;
        sShotTurn = 0;
        sShotBoss = wp->fbatInfo != NULL && wp->fbatInfo->setup != NULL &&
                    (wp->fbatInfo->setup->battleFlags & NPC_BATTLE_NO_ESCAPE);
        snprintf(name, sizeof(name), "battle_%02d_start", sShotBattle);
        portShotRequest(name);
        if (sShotBoss) {
            portShotRequest("boss_start");
        }
        printf("[story] battle %d%s (story %d, map '%s'): pictures every %d frames\n", sShotBattle,
               sShotBoss ? " (no running away: a boss)" : "", (int)swByteGet(GSW_STORY_PROGRESS), gp->currentMapName,
               sBattleShots);
        fflush(stdout);
        return;
    }
    if (inBattle && !sShotBoss && sShotTick < 600 && bossByKind(wp)) {
        /* a story boss whose fight's setup has no NPC_BATTLE_NO_ESCAPE (Rawk Hawk: the Glitz Pit's ring keeps
           Mario in): known by its unit once the units are in (its first frames), its marks from then on
           (storyboss_48d_rawk_hawk never armed, fin060r) */
        sShotBoss = 1;
        portShotRequest("boss_start");
        printf("[story] battle %d (no running away: a boss) (by its kind; story %d, map '%s')\n", sShotBattle,
               (int)swByteGet(GSW_STORY_PROGRESS), gp->currentMapName);
        fflush(stdout);
    }
    if (inBattle) {
        if (++sShotTick % sBattleShots == 0) {
            snprintf(name, sizeof(name), "battle_%02d_t%02d", sShotBattle, sShotTick / sBattleShots);
            portShotRequest(name);
        }
        if (wp->seqEndValue != 0 && sShotEnd == 0 && sShotBoss) {
            /* the fight won (or lost): "boss_won", and the turn marks a short fight never reached (the clips
             * that end at them end here) */
            while (sShotTurn < 3) {
                snprintf(name, sizeof(name), "boss_turn%02d", ++sShotTurn);
                portShotRequest(name);
            }
            portShotRequest("boss_won");
        }
        if (wp->seqEndValue != 0 && ++sShotEnd == 180) {
            snprintf(name, sizeof(name), "battle_%02d_end", sShotBattle);
            portShotRequest(name);
            if (sShotBoss) {
                portShotRequest("boss_end");
            }
        }
        return;
    }
    if (sShotIn && seqGetSeq() != SEQ_BATTLE) {
        sShotIn = 0;
        if (sShotEnd < 180) {
            snprintf(name, sizeof(name), "battle_%02d_end", sShotBattle);
            portShotRequest(name);
            if (sShotBoss) {
                portShotRequest("boss_end");
            }
        }
    }
}

static void frameHook(void) {
    if (blocked() || gp == NULL) {
        return;
    }
    if (sBattleShots > 0) {
        battleShots();
    }
    if (sSweep) {
        sweepSoundWatch();
        sweepMoveLength();
    }
    if (seqGetSeq() != SEQ_BATTLE) {
        if (sSweep && sSweepPhase != 0) {
            sweepMoveOver("battle over");
        }
        sTurns = 0;
        sQuiet = 0;
        if (sTurnsFailed && !sTurnsExit) {
            sTurnsExit = 1; /* (ran away from a battle over the cap: the run still fails) */
        }
    } else if (sAutoBattle && _battleWorkPointer != NULL) {
        if (sBingoPartner >= 2 && sBingoPartner < 4) {
            /* ($TTYD_TEST_BINGO_PARTNER: the reels' spin and stop, said once each) */
            const int phase = BattleBreakSlotGetPtr()->phase;
            if (sBingoPartner == 2 && phase == 3) {
                sBingoPartner = 3;
                printf("[story] test: the BINGO's reels spin (active unit %d)\n", (int)_battleWorkPointer->activeUnitId);
                fflush(stdout);
            } else if (sBingoPartner == 3 && phase != 3) {
                sBingoPartner = 4;
                printf("[story] test: the BINGO's reels stopped\n");
                fflush(stdout);
            }
        }
        /* the battle's own progress (a new turn, phase, actor or step of an act) counts as much as our
         * commands: with the whole party asleep (Sleepy Sheep) no command comes for minutes, yet the enemies
         * act; only a battle where nothing at all moves is a hang. Its start and its end count too: a won
         * fight's Star Points, level-up and rank-up are steps of the end sequence with no command at all, and
         * under a short $TTYD_AUTO_BATTLE_FRAMES they were called a hang before the field came back */
        const BattleWork* w = _battleWorkPointer;
        const u32 sig = (u32)w->seqTurnValue * 31u + (u32)w->seqPhaseValue * 17u + (u32)w->seqMoveValue * 13u +
                        (u32)w->seqActValue * 7u + (u32)w->activeUnitId + (u32)w->seqUnknownValue * 41u +
                        (u32)w->seqInitValue * 43u + (u32)w->seqFirstActValue * 47u + (u32)w->seqEndValue * 53u;
        if (sig != sQuietSig) {
            sQuietSig = sig;
            sQuiet = 0;
        }
    }
    if (sAutoBattle && seqGetSeq() == SEQ_BATTLE) {
        /* (online, waiting on the other game's word: its player's turn, however slow that game runs under
           load, isn't a hang here; this game's frames race on meanwhile, and 3600 of them ended the host's game
           mid-fight while the guest, at half its frame rate, chose: pm64x_online_versus. The same before the
           battle is up (no battle work yet): the invitation's answers and the others' loading, waited for by
           the clock (the soak's seed 202). Two minutes of real time waiting on one word is a hang all the
           same: the frames count again then) */
        const unsigned waited = portStateSyncBattleWaitMs();
        if (waited > 0 && waited < 120000 && sQuiet > 0) {
            sQuiet--;
        }
    }
    if (seqGetSeq() == SEQ_BATTLE && sAutoBattle && ++sQuiet == sMaxQuiet) {
        /* a hang inside one move or one enemy turn (an attack's script that never ends) is caught too: no new
         * command for $TTYD_AUTO_BATTLE_FRAMES frames (default 3600, a minute of game time) */
        printf("[story] STUCK: battle with no command or battle step for %d frames (story %d, map '%s'); the running scripts:\n",
               sMaxQuiet, (int)swByteGet(GSW_STORY_PROGRESS), gp->currentMapName);
        dumpEvents();
        if (_battleWorkPointer != NULL) {
            /* where the battle's own sequence stands, and who is left */
            BattleWork* w = _battleWorkPointer;
            int i;
            printf("[story]   battle: seq init %x first %x turn %x phase %x move %x act %x end %x, flags %x;",
                   (unsigned)w->seqInitValue, (unsigned)w->seqFirstActValue, (unsigned)w->seqTurnValue,
                   (unsigned)w->seqPhaseValue, (unsigned)w->seqMoveValue, (unsigned)w->seqActValue,
                   (unsigned)w->seqEndValue, (unsigned)w->flags);
            for (i = 0; i < BATTLE_UNIT_MAX; i++) {
                if (w->units[i] != NULL && w->units[i]->alliance != 2) {
                    printf(" kind %d hp %d", (int)w->units[i]->currentKind, (int)w->units[i]->currentHp);
                }
            }
            printf("\n");
            {
                /* what btlseqAct 0x600000A holds on: the audience's script, the BINGO's spin */
                BattleAudience* au = BattleAudienceBaseGetPtr();
                BreakSlotWork* sl = BattleBreakSlotGetPtr();
                printf("[story]   audience event %s (id %d), bingo phase %d timer %d cards %d evt %s, reels %d %d %d\n",
                       au->event ? "set" : "none", au->event ? (int)au->event->eventId : 0, (int)sl->phase,
                       (int)sl->phaseTimer, (int)sl->reelNo, sl->evt ? "set" : "none", (int)sl->reels[0].state,
                       (int)sl->reels[1].state, (int)sl->reels[2].state);
            }
            portStateSyncBattleDebug();
        }
        fflush(stdout);
        portShotRequest("story");
        sTurnsExit = 1;
    }
    if (sTurnsExit && ++sTurnsExit > 4 && !portShotPending()) {
        _Exit(6);
    }
    if (sAutoBattle && VIGetRetraceCount() % 60 == 0) {
        forceAssist();
    }
    if (sGod) {
        godFrame();
    }
    foeHpFrame();
    storyFrame();
}

/* --- battles --- */

/* --- every partner move once ($TTYD_MOVE_SWEEP with TTYD_AUTO_BATTLE: the partner_moves_all scenarios) ---
 * The partner's turns go down its move list, one row a turn, through the menu itself: the list opened from
 * the act menu, the cursor moved down to the row and A pressed, then A on the targets after a while on them
 * (every display the menu has drawn: the immunity crosses of "battle_immune_cross" too). Mario Defends. Each
 * command first puts back both sides' HP and the FP, so the fight lasts; $TTYD_MOVE_SWEEP_IMMUNE also makes
 * the foes take no status at all (none runs from Spook, is blown away, or eaten), so one battle sees every
 * move. Once the list's end is reached, both of them Run Away, until the partner or the rank changes (the
 * input script's "rank N"). Lines: "[movesweep] <tag> (row i of n, rank r): used", "... back to the menu"
 * (or "battle over") after it, "[movesweep] rank r: all n moves used". */
s32 portBtlcmdWeaponTable(BattleWork* wp, s32 type); /* battle_seq_command.c */
void BattleCommandDisplay_ActMenuEnd(BattleWork* wp);
void BattleCommandDisplay_WeaponSelectMenuEnd(BattleWork* wp);

static int sSweep, sSweepImmune;
static const char* sSweepOnly; /* $TTYD_MOVE_SWEEP_ONLY */
static int sSweepWin; /* $TTYD_MOVE_SWEEP_WIN: the foes keep their damage and the rows go round until the fight is won */
/* $TTYD_MOVE_SWEEP_PARTNER_FIRST: on Mario's first command the act menu's Y swaps the two, so the partner acts first
 * each turn (a showcase: Mario is lit through the partner's move, not dimmed as one who has acted) */
static int sSweepPartnerFirst;
static int sSweepKey = -1;      /* the party member and rank the rows are of (party * 4 + rank) */
static int sSweepIndex;         /* the partner's next row */
static int sSweepCount;         /* the rows its list had */
static int sSweepDone;          /* the list's end reached for this key */
static int sSweepPhase;         /* 0 the act menu, 1 the move list, 2 the targets, 3 the move under way */
static int sSweepWait;
static u32 sSweepPad;           /* buttons pressed on the next pad read (portStoryTestPad) */
static char sSweepName[96];     /* the row being used */
static BattleUnitKind sSweepKinds[BATTLE_UNIT_MAX];
static StatusVulnerability sSweepNoStatus; /* (all 0: no status taken) */

/* the partner in the battle (its party number, by its unit's kind) and its rank */
static int sweepKey(BattleWork* wp, int* rank) {
    s32 party = 0, p, i;
    for (i = 0; i < BATTLE_UNIT_MAX && party == 0; i++) {
        const BattleUnit* u = wp->units[i];
        if (u == NULL || u->alliance != 0 || u->currentKind == UNIT_MARIO) {
            continue;
        }
        for (p = 1; p < 8; p++) {
            if ((s32)BattleTransPartyIdToUnitKind(p) == (s32)u->currentKind) {
                party = p;
                break;
            }
        }
    }
    *rank = party > 0 ? pouchGetPtr()->partyData[party].techLevel : 0;
    return party * 4 + *rank;
}

/* The move's sounds: those playing as A went in on its targets are the battle's own; one the move started that is
 * still playing SWEEP_SND_FRAMES after the move is over is a loop it left on (a looping stand-in started and never
 * stopped: Water Block's water, 0.6.0 playtest), logged "[movesweep] <move>: a sound left playing: <name>". */
#define SWEEP_SND 64
#define SWEEP_SND_FRAMES 300
static s32 sSndBefore[SWEEP_SND];
static int sSndBeforeN;
static struct {
    s32 id;
    const char* name;
    int wait;
    char move[96];
} sSndLeft[SWEEP_SND];
static int sSndLeftN;

static void sweepSoundsBefore(void) {
    const char* names[SWEEP_SND];
    sSndBeforeN = portSfxLive(sSndBefore, names, SWEEP_SND);
}

static void sweepSoundsAfter(void) {
    s32 ids[SWEEP_SND];
    const char* names[SWEEP_SND];
    const int n = portSfxLive(ids, names, SWEEP_SND);
    int i, k;
    for (i = 0; i < n && sSndLeftN < SWEEP_SND; i++) {
        for (k = 0; k < sSndBeforeN && sSndBefore[k] != ids[i]; k++) {
        }
        if (k < sSndBeforeN) {
            continue;
        }
        for (k = 0; k < sSndLeftN && sSndLeft[k].id != ids[i]; k++) {
        }
        if (k < sSndLeftN) {
            continue;
        }
        sSndLeft[sSndLeftN].id = ids[i];
        sSndLeft[sSndLeftN].name = names[i];
        sSndLeft[sSndLeftN].wait = SWEEP_SND_FRAMES;
        snprintf(sSndLeft[sSndLeftN].move, sizeof(sSndLeft[sSndLeftN].move), "%s", sSweepName);
        sSndLeftN++;
    }
    sSndBeforeN = 0;
}

/* each frame: the move's sounds that ended are let go; one still on after its wait is said once */
static void sweepSoundWatch(void) {
    int i = 0;
    while (i < sSndLeftN) {
        if (psndSFXChk(sSndLeft[i].id) == 0 && --sSndLeft[i].wait > 0) {
            i++;
            continue;
        }
        if (sSndLeft[i].wait <= 0) {
            printf("[movesweep] %s: a sound left playing: %s\n", sSndLeft[i].move,
                   sSndLeft[i].name != NULL ? sSndLeft[i].name : "?");
            fflush(stdout);
        }
        sSndLeft[i] = sSndLeft[--sSndLeftN];
    }
}

/* the move under way is over (the menu back, or the battle): the next row */
static unsigned sSweepUsedAt; /* gp->retraceCount as the move was used: its length in game frames */
static int sSweepEvt, sSweepTook; /* the acting unit's attack event (the move's script) once it runs; logged */
static unsigned sSweepEvtAt;
/* each frame of a move: its own length, the acting unit's attack event from its start to its end ("[movesweep]
 * <move>: the move took N frames"; the timing rows, pm64ac_*: the enemies' turn after it is not counted) */
static void sweepMoveLength(void) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* u;
    if (sSweepPhase != 3 || sSweepTook || wp == NULL || seqGetSeq() != SEQ_BATTLE) {
        return;
    }
    if (sSweepEvt == 0) {
        u = BattleGetUnitPtr(wp, wp->activeUnitId);
        if (u != NULL && u->attackEventId != 0 && evtCheckID(u->attackEventId)) {
            sSweepEvt = u->attackEventId;
            sSweepEvtAt = gp->retraceCount;
            /* (the move's span in the clip's frames: the burst's "from frame N" counts the same way) */
            printf("[movesweep] %s: acts from vi %u\n", sSweepName, (unsigned)VIGetRetraceCount());
            fflush(stdout);
        }
    } else if (!evtCheckID(sSweepEvt)) {
        printf("[movesweep] %s: the move took %u frames (to vi %u)\n", sSweepName,
               (unsigned)(gp->retraceCount - sSweepEvtAt), (unsigned)VIGetRetraceCount());
        fflush(stdout);
        sSweepTook = 1;
    }
}
static void sweepMoveOver(const char* how) {
    if (sSweepPhase == 3) {
        printf("[movesweep] %s: %s (%u frames)\n", sSweepName, how, (unsigned)(gp->retraceCount - sSweepUsedAt));
        fflush(stdout);
        sweepSoundsAfter();
        sSweepIndex++;
    }
    sSweepPhase = 0;
    sSweepWait = 0;
}

/* each command's start: both sides whole again, the FP full, the foes without statuses ($TTYD_MOVE_SWEEP_IMMUNE) */
static void sweepCommandInit(BattleWork* wp) {
    PouchData* pouch = pouchGetPtr();
    int i, rank;
    const int key = sweepKey(wp, &rank);
    if (key != sSweepKey) {
        sSweepKey = key;
        sSweepIndex = 0;
        sSweepDone = 0;
        printf("[movesweep] party %d rank %d\n", key / 4, rank);
        fflush(stdout);
    }
    sweepMoveOver("back to the menu");
    if (portStateSyncSharedBattle()) {
        /* (a battle shared online: its HP and FP are every game's, and this game alone put them back. The foes
           were whole again in the sweeping guest's game only: a Goomba gone in the host's still up in it, its
           Run Away aiming at it, online_guest_battle_mash) */
        return;
    }
    pouchSetFP(pouch->maximumFP);
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = wp->units[i];
        if (u == NULL || u->alliance == 2 || u->maxHp <= 0 || (sSweepWin && u->alliance == 1)) {
            continue;
        }
        u->currentHp = u->maxHp;
        if (u->alliance == 1 && sSweepImmune && u->kindParams != NULL && u->kindParams != &sSweepKinds[i]) {
            sSweepKinds[i] = *u->kindParams;
            sSweepKinds[i].statusVulnerability = &sSweepNoStatus;
            u->kindParams = &sSweepKinds[i];
        }
    }
}

static void sweepCommandInput(BattleWork* wp, BattleUnit* unit) {
    BattleCommand* cmd = &wp->commandMenu;
    BattleCursor* cursor = &cmd->cursor[4]; /* (the partner's move list's: _btlcmd_GetCursorPtr) */
    if (unit->currentKind == UNIT_MARIO || sSweepDone) {
        if (cmd->state == 2 && ++sSweepWait >= 20) {
            sSweepWait = 0;
            if (sSweepPartnerFirst && !sSweepDone && unit->currentKind == UNIT_MARIO &&
                BattleCommandCheckChangePositionEnable(wp)) {
                sSweepPad = PAD_BUTTON_Y; /* (the partner to the front: it acts first from now on) */
                return;
            }
            if (sSweepDone) {
                portVersusCpuEscape(wp, unit);
            } else {
                portVersusCpuDefend(wp, unit);
            }
        }
        return;
    }
    switch (sSweepPhase) {
        case 0: /* the act menu: the list opened, or the next row */
            if (cmd->state != 2 || ++sSweepWait < 20) {
                return;
            }
            sSweepWait = 0;
            sSweepCount = portBtlcmdWeaponTable(wp, 6);
            if (sSweepOnly != NULL) {
                /* ($TTYD_MOVE_SWEEP_ONLY=Name,Name: only the rows of those names, as the menu shows them) */
                while (sSweepIndex < sSweepCount) {
                    const char* nm = cmd->weapon[sSweepIndex].name != NULL ? cmd->weapon[sSweepIndex].name : "";
                    const char* at = strstr(sSweepOnly, nm);
                    const size_t len = strlen(nm);
                    if (len > 0 && at != NULL && (at == sSweepOnly || at[-1] == ',') && (at[len] == ',' || at[len] == 0)) {
                        break;
                    }
                    sSweepIndex++;
                }
            }
            if (sSweepIndex >= sSweepCount && sSweepWin) {
                sSweepIndex = 0; /* (round again: the fight goes on until it is won) */
                return;
            }
            if (sSweepIndex >= sSweepCount) {
                printf("[movesweep] rank %d: all %d moves used\n", sSweepKey % 4, sSweepCount);
                fflush(stdout);
                sSweepDone = 1;
                portVersusCpuEscape(wp, unit);
                return;
            }
            snprintf(sSweepName, sizeof(sSweepName), "%s '%s' (row %d of %d, rank %d)",
                     cmd->weapon[sSweepIndex].weapon->name != NULL ? cmd->weapon[sSweepIndex].weapon->name : "?",
                     cmd->weapon[sSweepIndex].name != NULL ? cmd->weapon[sSweepIndex].name : "",
                     sSweepIndex + 1, sSweepCount, sSweepKey % 4);
            if (!cmd->weapon[sSweepIndex].enabled) {
                printf("[movesweep] %s: not usable now (reason %d), passed\n", sSweepName,
                       (int)cmd->weapon[sSweepIndex].disableReason);
                fflush(stdout);
                sSweepIndex++;
                return;
            }
            BattleCommandDisplay_ActMenuEnd(wp);
            cmd->actType = 6;
            cmd->state = 6; /* (the act menu's own step to the move list) */
            sSweepPhase = 1;
            return;
        case 1: /* the list: down to the row, then A */
            if (cmd->state != 7) {
                if (++sSweepWait > 600) {
                    printf("[movesweep] %s: STUCK (the list never opened, menu state %d)\n", sSweepName, (int)cmd->state);
                    fflush(stdout);
                    sSweepPhase = 3;
                    sweepMoveOver("skipped");
                }
                return;
            }
            if (++sSweepWait < 12 || sSweepWait % 4 != 0) {
                return;
            }
            if (cursor->absPos != sSweepIndex) {
                sSweepPad = cursor->absPos < sSweepIndex ? PAD_BUTTON_DOWN : PAD_BUTTON_UP;
                return;
            }
            sSweepPad = PAD_BUTTON_A;
            sSweepPhase = 2;
            sSweepWait = 0;
            return;
        case 2: /* the targets: a while on them, then A */
            ++sSweepWait;
            if (cmd->state == 7 && sSweepWait % 8 == 0) {
                sSweepPad = PAD_BUTTON_A; /* (the first A not taken) */
            }
            if (sSweepWait > 900) {
                printf("[movesweep] %s: STUCK (no targets, menu state %d)\n", sSweepName, (int)cmd->state);
                fflush(stdout);
                sSweepPhase = 3;
                sweepMoveOver("skipped");
                return;
            }
            if ((cmd->state == 10 || cmd->state == 11) && sSweepWait >= 40 && sSweepWait % 4 == 0) {
                printf("[movesweep] %s: used\n", sSweepName);
                fflush(stdout);
                sSweepUsedAt = gp->retraceCount;
                sSweepEvt = 0;
                sSweepTook = 0;
                sweepSoundsBefore();
                sSweepPad = PAD_BUTTON_A;
                sSweepPhase = 3;
            }
            return;
        default: /* A pressed on the targets: the move starts (the next command, or the battle's end, says over) */
            if ((cmd->state == 10 || cmd->state == 11) && ++sSweepWait % 8 == 0) {
                sSweepPad = PAD_BUTTON_A;
            }
            return;
    }
}

/* --- the hands ($TTYD_HANDS=1): battles played through the menus by controller 1's presses ---
 * No god mode and no automatic action commands: what to do is the hard computer's choice (a thinking player's:
 * portVersusCpuPlanAuto, items when Mario or the partner is near a knock-out), and the hands enter it as a player
 * does, a press at a time: the act ring turned to its command and A, the list's cursor down to its row and A, the
 * target picked with the stick and A (Tactics, a change of partner, a Double Dip's count the same way). The
 * action commands and guards are the run's own timed presses ($TTYD_P1_PRESS, a@ac and the stick: input_pc.c),
 * so a missed one costs what it costs a player. The input script's own presses are left out while a battle is
 * up (input_pc.c). A menu that won't take the plan (a refused row twice, or 900 frames) is the only place the
 * computer enters it itself, said as "[hands] ... the computer enters it": a run's log can forbid that line.
 * Lessons, Run Away from foes nothing hurts and the turn cap are the auto-battle's, as with TTYD_AUTO_BATTLE. */
static PortVersusPlan sHandPlan;
int (*gPortHandsPlanHook)(BattleWork* wp, BattleUnit* unit, PortVersusPlan* out);
static int sHandHave, sHandWait, sHandFrames, sHandErrors, sHandMoves, sHandLastState;
static int sHandIdle; /* frames of a command with no plan yet (handsCommand's watch) */
static u32 sHandPad;   /* buttons on the next pad read (portStoryTestPad) */
static s8 sHandStickX, sHandStickY;
/* the pad read the hands last chose on (handsCommand ran): while they choose, controller 1 is theirs alone, so a
 * timed hold still on from the last attack ($TTYD_P1_PRESS's "left+full@acstart..zone", let go only when its
 * command's cue ends) can't turn the act ring under their presses */
static u32 sHandPadReads, sHandOwnRead;
/* $TTYD_HANDS_GUARD (0, the default: no guards but $TTYD_P1_PRESS's own a@ac; 1: A, a Guard; 2: B, a Superguard,
 * where the attack allows one, else A) and $TTYD_HANDS_GUARD_PCT (how many of the hits in a hundred are guarded,
 * default 100: the same ones every run). $TTYD_HANDS_HEAL=<percent> (0, the default: off): Mario or the partner at
 * or under that share of their HP is healed before anything else (handsHealLow). */
static int sHandGuard, sHandGuardPct = 100, sHandHeal;
static unsigned sHandGuardRng = 12345;
static int sHandSac; /* the plan entered is a healing Star Power: its game is the computer's to play (the pad, below) */

/* A guard, as the game judges it (battle_ac.c's BattleActionCommandCheckDefence: B within the Superguard's
 * frames, A within the Guard's, two presses in the last 15 a failure): the hands' press is written into the
 * guarding player's pad record just before the judgement, one press and nothing else in those 15 frames, so the
 * game's own windows (Simplifier and Unsimplifier, the settings' assists, the battle's speed) and its rules (no
 * Superguard at 0 HP or where the attack allows none) decide what it is worth. Written there and not pressed on
 * the controller because only an enemy's jump says its hit's frame beforehand (ac_cue_pc.c); a press that came
 * in time by itself ($TTYD_P1_PRESS's a@ac) is left as it is. */
static int handsGuardPre(s32* r, BattleUnit** unit, BattleWeapon** weapon) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* u = *unit;
    BattleWorkPad* pad;
    int i, a = 0, b = 0, inTime = 0, super;
    (void)r;
    if (!sHands || sHandGuard <= 0 || blocked() || portVersusOn() || wp == NULL || u == NULL || u->alliance != 0) {
        return 0;
    }
    if (u->currentHp <= 0 || BtlUnit_CheckStatus(u, STATUS_SLEEP) || BtlUnit_CheckStatus(u, STATUS_STOP) ||
        BtlUnit_CheckStatus(u, STATUS_FREEZE)) {
        return 0; /* (nobody to press) */
    }
    sHandGuardRng = sHandGuardRng * 1103515245u + 12345u;
    if ((int)((sHandGuardRng >> 16) % 100u) >= sHandGuardPct) {
        printf("[hands] guard: none this hit (TTYD_HANDS_GUARD_PCT %d)\n", sHandGuardPct);
        fflush(stdout);
        return 0;
    }
    pad = (BattleWorkPad*)portSecondPlayerGuardPad(u);
    if (pad == NULL) {
        pad = (BattleWorkPad*)&wp->actionCommands.pad;
    }
    for (i = 0; i < 15; i++) {
        a += (pad->buttonsPressedHistory[i] & PAD_BUTTON_A) != 0;
        b += (pad->buttonsPressedHistory[i] & PAD_BUTTON_B) != 0;
        inTime |= i < 5 && (pad->buttonsPressedHistory[i] & PAD_BUTTON_A) != 0;
    }
    if (a == 1 && b == 0 && inTime) {
        printf("[hands] guard: the timed A stands (unit kind %d)\n", (int)u->currentKind);
        fflush(stdout);
        return 0;
    }
    super = sHandGuard >= 2 && *weapon != NULL && (*weapon)->superguardsAllowed;
    for (i = 0; i < 15; i++) {
        pad->buttonsPressedHistory[i] &= ~(u32)(PAD_BUTTON_A | PAD_BUTTON_B);
    }
    /* (B on the hit's own frame: a Superguard's window is one frame at its narrowest; A the frame before) */
    pad->buttonsPressedHistory[super ? 0 : 1] |= super ? PAD_BUTTON_B : PAD_BUTTON_A;
    printf("[hands] guard: %s (unit kind %d, HP %d/%d)\n", super ? "B on the hit's frame" : "A a frame before the hit",
           (int)u->currentKind, (int)u->currentHp, (int)u->maxHp);
    fflush(stdout);
    return 0;
}

/* $TTYD_HANDS_HEAL: Mario or the partner (not knocked out) at or under that percent of their HP */
static int handsHealLow(BattleWork* wp) {
    BattleUnit* mario = BattleGetMarioPtr(wp);
    BattleUnit* party = mario != NULL ? BattleGetPartnerPtr(wp, mario) : NULL;
    /* (a fight's first two commands: under 60%, as a player heals between fights from the menu; a Glitz Pit match
       after a hard one began at 1 HP of 30, and the next hit lost it: storyhands_48a) */
    const int pct = sHandHeal > 0 && sTurns <= 2 && sHandHeal < 60 ? 60 : sHandHeal;
    if (pct <= 0) {
        return 0;
    }
    return (mario != NULL && mario->currentHp * 100 <= mario->maxHp * pct) ||
                   (party != NULL && party->currentHp > 0 && party->currentHp * 100 <= party->maxHp * pct)
               ? pct
               : 0; /* (the share it heals at, for the computer's own check) */
}

int portStoryTestHands(void) {
    return sHands && !blocked();
}

/* the list cursor of an act type (battle_seq_command.c's _btlcmd_GetCursorPtr) */
static BattleCursor* handsListCursor(BattleCommand* cmd, int type, int mario) {
    switch (type) {
        case 0:
            return &cmd->cursor[2];
        case 1:
            return &cmd->cursor[3];
        case 2:
            return &cmd->cursor[11];
        case 4:
            return &cmd->cursor[7];
        case 5:
            return &cmd->cursor[mario ? 8 : 9];
        case 7:
            return &cmd->cursor[5];
        case 8:
            return &cmd->cursor[6];
        default:
            return &cmd->cursor[4]; /* (6: the partner's moves) */
    }
}

static void handsPress(u32 button, int stickX, int stickY) {
    sHandPad = button;
    sHandStickX = (s8)stickX;
    sHandStickY = (s8)stickY;
}

/* down or up a list towards row want (wraps at the ends, as the lists do); A once there */
static void handsListTo(BattleCursor* cursor, int want, int state) {
    const char* what;
    if (want < 0 || want >= cursor->count) {
        /* (not a row this list has: B back to the ring, never A on whatever row the cursor is on, which picked
         * Run Away in a boss fight: "Can't flee this fight!") */
        handsPress(PAD_BUTTON_B, 0, 0);
        what = "B (not in this list)";
    } else if (cursor->absPos == want || ++sHandMoves > 40) {
        handsPress(PAD_BUTTON_A, 0, 0);
        what = "A";
    } else {
        handsPress(0, 0, cursor->absPos < want ? -100 : 100); /* (the stick: BTL_PAD_STICK_DOWN moves down a row) */
        what = cursor->absPos < want ? "down" : "up";
    }
    printf("[hands] list (menu state %d): at %d, the plan's %d of %d: %s\n", state, (int)cursor->absPos, want,
           (int)cursor->count, what);
    fflush(stdout);
}

static void handsGiveUp(BattleWork* wp, BattleUnit* unit, const char* why) {
    if (gPortHandsPlanHook != NULL) {
        /* (a written plan the menu won't take: said as a failure, and Defend in its place, entered as before) */
        printf("[hands] FAIL: %s: %s; Defend instead\n", sHandPlan.name != NULL ? sHandPlan.name : "?", why);
        fflush(stdout);
        memset(&sHandPlan, 0, sizeof(sHandPlan));
        sHandPlan.type = 5;
        sHandPlan.operation = 6;
        sHandPlan.targetUnit = sHandPlan.targetPart = -1;
        sHandPlan.name = "defend (in place of a refused step)";
        sHandFrames = sHandErrors = sHandMoves = 0;
        if (wp->commandMenu.state != 2) {
            handsPress(PAD_BUTTON_B, 0, 0);
        }
        return;
    }
    printf("[hands] %s: %s; the computer enters it\n", sHandPlan.name != NULL ? sHandPlan.name : "?", why);
    fflush(stdout);
    portVersusCpuDecidePlan(wp, unit);
    sHandHave = 0;
}

static void handsCommand(BattleWork* wp, BattleUnit* unit, int items) {
    BattleCommand* cmd = &wp->commandMenu;
    const int mario = unit->currentKind == UNIT_MARIO;
    int i, want = -1;
    sHandOwnRead = sHandPadReads + 1; /* (this read and the next: controller 1 is the hands') */
    if (!sHandHave) {
        if (cmd->state != 2 ||
            !(gPortHandsPlanHook != NULL ? gPortHandsPlanHook(wp, unit, &sHandPlan)
                                         : portVersusCpuPlanAuto(wp, unit, items, &sHandPlan))) {
            /* (the act ring first, and a moment to think. A command with no plan for 600 frames (85c, las_02: the
               menu up, no plan, no press, 7200 frames) is said, with where the menu is, and the computer enters
               it as without the hands) */
            if (++sHandIdle >= 60 && sHandIdle < 600 && cmd->state != 2 && sHandIdle % 30 == 0) {
                /* (a list left open with no plan for it, as base5's 85c (menu state 7, Koops): B back to the ring,
                   as a player would, where the plan is made) */
                printf("[hands] no plan, menu state %d: B back to the ring\n", (int)cmd->state);
                fflush(stdout);
                handsPress(PAD_BUTTON_B, 0, 0);
            }
            if (sHandIdle == 600) {
                printf("[hands] no plan in 600 frames (menu state %d, unit kind %d, HP %d, FP %d): the computer "
                       "enters it\n", (int)cmd->state, (int)unit->currentKind, (int)unit->currentHp,
                       (int)BtlUnit_GetFp(unit));
                fflush(stdout);
            }
            if (sHandIdle >= 600) {
                sHandOwnRead = 0;
                portVersusCpuCommandAuto(wp, unit, items);
            }
            return;
        }
        sHandIdle = 0;
        sHandHave = 1;
        sHandSac = sHandHeal > 0 && sHandPlan.type == 4; /* (Sweet Treat, Sweet Feast: handsHealLow's) */
        sHandWait = 0;
        sHandFrames = 0;
        sHandErrors = 0;
        sHandMoves = 0;
        sHandLastState = cmd->state;
        printf("[hands] %s: %s\n", mario ? "Mario" : "the partner", sHandPlan.name != NULL ? sHandPlan.name : "?");
        fflush(stdout);
    }
    if (cmd->state != sHandLastState) {
        if (cmd->state == 3 || cmd->state == 8 || cmd->state == 17 || cmd->state == 22) {
            sHandErrors++; /* (a row the menu refused: its message, then back) */
        }
        sHandLastState = cmd->state;
        sHandMoves = 0;
    }
    if (sHandErrors >= 2) {
        handsGiveUp(wp, unit, "the menu refused it twice");
        return;
    }
    if (++sHandFrames > 900) {
        char why[64];
        snprintf(why, sizeof(why), "not taken in 900 frames (menu state %d)", (int)cmd->state);
        handsGiveUp(wp, unit, why);
        return;
    }
    if (++sHandWait < 10) {
        return; /* (a press every 10 frames: each menu slides in before it takes keys) */
    }
    sHandWait = 0;
    switch (cmd->state) {
        case 2: { /* the act ring: right turns it on a command */
            BattleCursor* ring = &cmd->cursor[mario ? 0 : 1];
            for (i = 0; i < ring->count && i < 6; i++) {
                if (cmd->act[i].type == sHandPlan.type) {
                    want = i;
                    break;
                }
            }
            if (want < 0) {
                handsGiveUp(wp, unit, "not on the act ring");
                return;
            }
            if (ring->absPos != want && ++sHandMoves <= 12) {
                handsPress(0, 100, 0);
            } else {
                handsPress(PAD_BUTTON_A, 0, 0);
            }
            /* (a trace of each press on the ring: where it is, where the plan's command is) */
            printf("[hands] ring (%s): at %d, the plan's %d (type %d) of %d: %s\n", mario ? "Mario" : "the partner",
                   (int)ring->absPos, want, (int)sHandPlan.type, (int)ring->count,
                   sHandPad == PAD_BUTTON_A ? "A" : "right");
            fflush(stdout);
            return;
        }
        case 7: { /* a move or item list */
            BattleCursor* list = handsListCursor(cmd, cmd->actType, mario);
            if (sHandPlan.row > 0 && cmd->actType == sHandPlan.type) {
                handsListTo(list, sHandPlan.row - 1, 7); /* (a written plan's row) */
                return;
            }
            for (i = 0; i < list->count && i < 21; i++) {
                if (cmd->weapon[i].weapon == sHandPlan.weapon &&
                    (sHandPlan.type != 2 || cmd->weapon[i].itemId == sHandPlan.itemId)) {
                    want = i;
                    break;
                }
            }
            if (want < 0 && sHandPlan.type == 2) {
                for (i = 0; i < list->count && i < 21; i++) {
                    if (cmd->weapon[i].itemId == sHandPlan.itemId) {
                        want = i;
                        break;
                    }
                }
            }
            if (want < 0 && cmd->actType == sHandPlan.type) {
                handsGiveUp(wp, unit, "not in the list");
                return;
            }
            handsListTo(list, cmd->actType == sHandPlan.type ? want : -1, 7); /* (another act's list: B back) */
            return;
        }
        case 9: /* a move on every target: its targets shown, A */
            handsPress(PAD_BUTTON_A, 0, 0);
            return;
        case 16: /* a Double/Triple Dip's count: one item */
            handsListTo(&cmd->cursor[12], 0, 16);
            return;
        case 11: { /* the targets: right to the planned one, then A */
            BattleWorkWeaponTargets* targets = &wp->weaponTargets;
            if (sHandPlan.targetNth > 0 && targets->numTargets > 1 && sHandMoves <= targets->numTargets &&
                targets->currentTarget != (sHandPlan.targetNth - 1) % targets->numTargets) {
                sHandMoves++;
                handsPress(0, 100, 0); /* (a written plan's target: the menu's Nth) */
                return;
            }
            if (sHandPlan.targetNth == 0 && sHandPlan.targetUnit >= 0 && targets->numTargets > 1 && sHandMoves <= targets->numTargets) {
                const BattleWorkTarget* t = &targets->targets[targets->targetIndices[targets->currentTarget]];
                if (t->unitIdx != sHandPlan.targetUnit ||
                    (sHandPlan.targetPart >= 0 && t->partIdx != sHandPlan.targetPart)) {
                    sHandMoves++;
                    handsPress(0, 100, 0);
                    return;
                }
            }
            handsPress(PAD_BUTTON_A, 0, 0);
            return;
        }
        case 21: { /* Tactics: only its rows (the table keeps an earlier battle's rows past its count) */
            BattleCursor* list = handsListCursor(cmd, 5, mario);
            for (i = 0; sHandPlan.type == 5 && i < list->count && i < 7; i++) {
                if (cmd->operation[i].type == sHandPlan.operation) {
                    want = i;
                    break;
                }
            }
            handsListTo(list, want, 21);
            return;
        }
        case 26: /* the partners */
            for (i = 0; i < cmd->cursor[10].count && i < (int)(sizeof(cmd->party) / sizeof(cmd->party[0])); i++) {
                if (cmd->party[i].kind == sHandPlan.partyKind) {
                    want = i;
                    break;
                }
            }
            handsListTo(&cmd->cursor[10], want, 26);
            return;
        default:
            return; /* (a menu sliding, an error message: the text's A) */
    }
}

static int commandInitPre(BattleWork** wp) {
    if (sHands) {
        sHandHave = 0; /* (a new command: a new plan) */
        sHandIdle = 0;
        sHandPad = 0;
        sHandSac = 0;
    }
    battleShotsTurn(*wp);
    if (sSweep && !blocked()) {
        sweepCommandInit(*wp);
    }
    if (sAutoBattle && !blocked()) {
        portVersusCpuCommandBegins();
        /* a fight that never ends is a clear failure, not a long wait: past $TTYD_AUTO_BATTLE_TURNS
         * commands (Mario's and the partner's, default 60) "[story] STUCK", Run Away, and once the battle
         * is over (or 10 commands more) exit 6 */
        sQuiet = 0;
        if (++sTurns == 1) {
            portVersusCpuAutoReset();
            sRunLogged = 0;
            sNoHarm = 0;
            sFoeHpLast = foeHp(*wp);
            /* the battle's units, so a report names what was fought */
            BattleWork* w = *wp;
            const int foeHp = envInt("TTYD_FOE_HP", 0);
            int i;
            if (foeHp > 0) {
                /* (tests: foes that outlast a first hit, every game's alike before anyone acts) */
                for (i = 0; i < BATTLE_UNIT_MAX; i++) {
                    BattleUnit* u = w->units[i];
                    if (u != NULL && u->alliance == 1) {
                        u->maxHp = u->currentHp = (s16)foeHp;
                    }
                }
            }
            if (sHands && strcmp(gp->currentMapName, "tou_03") == 0) {
                /* (the hands, a Glitz Pit match: HP and FP full, as a player rests and shops in Glitzville between
                   matches; a row's matches one after another emptied the bag in the first, the next began at 1 HP
                   of 30 (storyhands_48a) or with no FP for the Gulp only it allows (46's Bristles: running away
                   forfeits)) */
                PouchData* pouch = pouchGetPtr();
                for (i = 0; i < BATTLE_UNIT_MAX; i++) {
                    BattleUnit* u = w->units[i];
                    if (u != NULL && u->alliance == 0 && u->currentKind != UNIT_SYSTEM && u->maxHp > 0) {
                        u->currentHp = u->maxHp;
                        if (u->currentKind == UNIT_MARIO) {
                            u->currentFp = u->maxFp;
                        }
                    }
                }
                for (i = 1; pouch != NULL && i < 8; i++) {
                    pouch->partyData[i].currentHP = pouch->partyData[i].maximumHP;
                }
                if (pouch != NULL) {
                    pouch->currentHP = pouch->maximumHP;
                    pouch->currentFP = pouch->maximumFP;
                }
                printf("[hands] a Glitz Pit match: HP and FP full (a player's rest between matches)\n");
            }
            printf("[story] battle (story %d, map '%s'):", (int)swByteGet(GSW_STORY_PROGRESS), gp->currentMapName);
            for (i = 0; i < BATTLE_UNIT_MAX; i++) {
                BattleUnit* u = w->units[i];
                if (u != NULL && u->alliance != 2) {
                    printf(" %s%d hp %d/%d%s", u->alliance == 0 ? "ours " : "kind ", (int)u->currentKind,
                           (int)u->currentHp, (int)u->maxHp, i + 1 < BATTLE_UNIT_MAX ? ";" : "");
                }
            }
            printf("\n");
            fflush(stdout);
        }
        if (sTurns > 1) {
            /* (once a command: any foe's HP down, or one gone, is progress) */
            const int hp = foeHp(*wp);
            sNoHarm = hp < sFoeHpLast ? 0 : sNoHarm + 1;
            sFoeHpLast = hp;
        }
        if (sTurns == sMaxTurns + 1) {
            printf("[story] STUCK: battle over %d turns (story %d, map '%s'); running away\n", sMaxTurns,
                   (int)swByteGet(GSW_STORY_PROGRESS), gp->currentMapName);
            dumpEvents();
            fflush(stdout);
            portShotRequest("story");
            sTurnsFailed = 1;
        } else if (sTurns > sMaxTurns + 10 && !sTurnsExit) {
            sTurnsExit = 1;
        }
    }
    return 0;
}

/* Run Away planned for this command (sRunFrom above): 1 TTYD_AUTO_BATTLE_RUN, 2 no foe takes damage, 3 nothing
 * Mario's side has hurts any foe (NO_HARM_COMMANDS commands running, and no foe's HP down meanwhile) */
static int planRun(const BattleWork* wp) {
    int i, foes = 0;
    if (gPortHandsPlanHook != NULL) {
        return 0; /* (a written plan: a battle puzzle's solution decides, never a Run Away) */
    }
    if (wp->fbatInfo != NULL && wp->fbatInfo->setup != NULL &&
        (wp->fbatInfo->setup->battleFlags & NPC_BATTLE_NO_ESCAPE)) {
        return 0; /* (a boss: the turn cap still says when it never ends) */
    }
    if (sRunFrom > 0) {
        return sTurns >= sRunFrom;
    }
    if (sNoHarm >= NO_HARM_COMMANDS && portVersusCpuAutoHarmless() >= NO_HARM_COMMANDS) {
        return 3;
    }
    if (portVersusCpuAutoPartnersSpent() && sNoHarm >= NO_HARM_SPENT && portVersusCpuAutoHarmless() >= NO_HARM_SPENT) {
        return 3; /* (every partner tried with nothing that hurts: no 16 commands more of being hit) */
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = wp->units[i];
        const BattleUnitPart* part;
        if (u == NULL || u->alliance != 1 || u->currentHp <= 0) {
            continue;
        }
        for (part = u->parts; part != NULL; part = part->nextPart) {
            if (!(part->attributes & PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS)) {
                return 0; /* (a part that takes damage: a fight to win) */
            }
        }
        foes++;
    }
    return foes > 0 ? 2 : 0;
}

static int commandInputPre(s32* r, void** work) {
    BattleWork* wp = (BattleWork*)*work;
    BattleUnit* unit;
    int run;
    (void)r;
    if (!sAutoBattle || blocked() || portVersusOn()) {
        return 0;
    }
    if (sHoldFrames > 0) {
        /* $TTYD_AUTO_BATTLE_HOLD=N: each command menu left up N frames before the pick (a still of the menu) */
        const u32 now = VIGetRetraceCount();
        if (now - sHoldLast > 2) {
            sHoldFrom = now; /* (a menu that just opened) */
        }
        sHoldLast = now;
        if (now - sHoldFrom < (u32)sHoldFrames) {
            return 0;
        }
    }
    unit = BattleGetUnitPtr(wp, wp->activeUnitId);
    /* (with $TTYD_MOVE_SWEEP_WIN, Mario is the auto-battle's: the partner's move alone may not win, as Headbonk on Spania) */
    if (sSweep && unit != NULL && unit->alliance == 0 && !lecture(wp) && !(sSweepWin && unit->currentKind == UNIT_MARIO)) {
        sweepCommandInput(wp, unit);
        return 0;
    }
    if (sBingoPartner == 1 && unit != NULL && unit->alliance == 0 && unit->currentKind >= TYPE_PARTNER_MIN &&
        unit->currentKind != UNIT_MARIO && BattleBreakSlotGetPtr()->phase == 0) {
        /* ($TTYD_TEST_BINGO_PARTNER: every card turned as the partner's first command is chosen
         * (BattleBreakSlot_PointInc, as Stylish moves do), so the BINGO spins as its act is over with the
         * partner's the last turn: co-op's route then gave the first controller to the partner's player) */
        int turns;
        for (turns = 0; turns < 3 && pouchGetPtr()->starPowersObtained != 0 && BattleBreakSlotGetPtr()->reelNo < 3;
             turns++) {
            BattleBreakSlot_PointInc();
        }
        sBingoPartner = 2;
        printf("[story] test: the BINGO's cards turned in the partner's turn (%d)\n",
               (int)BattleBreakSlotGetPtr()->reelNo);
        fflush(stdout);
    }
    if (unit != NULL && unit->alliance == 0 && lecture(wp)) {
        /* a lesson (Frankly's, the partners' first fights): "End Lesson" when the menu has it; a step that
         * allows one move: the lesson's own move (versus_cpu_aurora.c's listOptions); everything locked:
         * nothing, the lesson goes on by itself. A move the menu refused was an error message every turn. */
        if ((wp->flags & BATTLE_FLAG_LECTURE_MENU) &&
            !(wp->flags & (BATTLE_FLAG_LECTURE_LOCK_ALL | BATTLE_FLAG_LECTURE_STEP2)) && wp->commandMenu.state == 2) {
            if (++sLectureThink >= 30) {
                sLectureThink = 0;
                portVersusCpuLectureEnd(wp, unit);
            }
        } else if (!(wp->flags & BATTLE_FLAG_LECTURE_LOCK_ALL)) {
            portVersusCpuAutoBoost(sGod ? sGodPower : 1);
            portVersusCpuCommandAuto(wp, unit, 0);
        }
    } else if (unit != NULL && unit->alliance == 0 && sTurns > sMaxTurns) {
        portVersusCpuEscape(wp, unit); /* (over the turn cap: Run Away, then the run fails) */
    } else if (unit != NULL && unit->alliance == 0 && (run = planRun(wp)) != 0) {
        if (!sRunLogged) {
            sRunLogged = 1;
            printf("[story] battle (story %d, map '%s'): running away (%s)\n", (int)swByteGet(GSW_STORY_PROGRESS),
                   gp->currentMapName,
                   run == 1 ? "TTYD_AUTO_BATTLE_RUN" : run == 3 ? "nothing hurts the foes" : "no foe takes damage");
            fflush(stdout);
        }
        portVersusCpuEscape(wp, unit);
    } else if (unit != NULL && unit->alliance == 0) {
        /* attacks only, so a run doesn't hang on the bag it starts with: items with TTYD_AUTO_BATTLE_ITEMS=1,
         * or, with no god mode, when Mario or the partner is close to a knock-out (deterministic: the
         * computer's own random numbers, from the same start each battle) */
        int items = sAutoItems > 0; /* (TTYD_AUTO_BATTLE_ITEMS=-1: never, not even near a knock-out) */
        if (!items && !sGod && sAutoItems == 0) {
            BattleUnit* mario = BattleGetMarioPtr(wp);
            BattleUnit* party = mario != NULL ? BattleGetPartnerPtr(wp, mario) : NULL;
            items = (mario != NULL && mario->currentHp * 4 <= mario->maxHp) ||
                    (party != NULL && party->currentHp > 0 && party->currentHp * 4 <= party->maxHp);
        }
        portVersusCpuAutoBoost(sGod ? sGodPower : 1);
        if (sHands) {
            /* ($TTYD_HANDS_HEAL: someone low: a healing item from the bag, or Sweet Treat / Sweet Feast, first) */
            const int low = handsHealLow(wp);
            portVersusCpuAutoHeal(low);
            handsCommand(wp, unit, items || low); /* (the plan entered press by press, above) */
            portVersusCpuAutoHeal(0);
        } else {
            portVersusCpuCommandAuto(wp, unit, items); /* (once it has chosen, the menu's own last step makes the attack) */
        }
    }
    return 0;
}

static int damagePre(s32* unitId, BattleUnit** target, BattleUnitPart** part, s32* damage, s32* fpDamage, u32* result,
                     u32* pattern, s32* flag) {
    (void)unitId, (void)part, (void)result, (void)pattern, (void)flag;
    if (*target != NULL && getenv("TTYD_SYNC_BATTLE_LOG") != NULL) {
        /* (online tests: each game's hits, to compare with the other's) */
        printf("[story] damage: unit %d hits unit %d (kind %d, HP %d): %d\n", (int)*unitId, (int)(*target)->unitId,
               (int)(*target)->currentKind, (int)(*target)->currentHp, (int)*damage);
        fflush(stdout);
    }
    if (blocked() || *target == NULL || portVersusOn()) {
        return 0;
    }
    if ((*target)->alliance == 0) {
        if (*damage > 0) {
            *damage = 0;
        }
        if (*fpDamage > 0) {
            *fpDamage = 0;
        }
    } else if ((*target)->alliance == 1 && sGodPower > 1 && *damage >= 0 && *unitId >= 0) {
        /* a hit by Mario's side: multiplied, and at least TTYD_GOD_POWER even when the enemy's defence took
         * it to 0 (a Bombshell Bill Blaster's 4: the fight never ended) */
        BattleUnit* attacker = BattleGetUnitPtr(_battleWorkPointer, *unitId);
        const BattleUnitPart* pt = *part;
        /* never through an immunity (a barrier, an invulnerable phase: Grodus while his four Grodus X stand,
         * the Shadow Queen's first form): those must stay as the game has them */
        const int immune = pt != NULL && ((pt->attributes & (PART_ATTR_NO_HP_LOSS | PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS)) ||
                                          (pt->defenseAttr != NULL && pt->defenseAttr->defenseAttrs[0] >= 2) ||
                                          ((*target)->attributeFlags & UNIT_ATTR_HP_LOCKED));
        if (attacker != NULL && attacker->alliance == 0 && !immune) {
            /* (Boss Rush 2.0's remixed boss: scaled within its phases, a held hit kept: port/boss_rush2.h) */
#ifdef TTYD_BACKEND_AURORA
            const int remix = portBossRush2GodHit(*target, *damage, sGodPower);
#else
            const int remix = -1; /* (headless: no Boss Rush 2.0, boss_rush2_aurora.c is Aurora's) */
#endif
            *damage = remix >= 0 ? remix : (*damage > 0 ? *damage : 1) * sGodPower;
        }
    }
    return 0;
}

#ifdef PORT_MODS /* (a hook of the mods' host: Aurora's; headless calls only the hooks above) */
/* god mode: no status from a foe's weapon on Mario's side either (sleep, dizzy, stop, ...), as it takes no damage.
 * A foe's held item (a roll of the game's random numbers, so any change before the fight moves it) put Mario and
 * Goombella to sleep in hei_00's first fight: 4 turns of the foes alone, 7 where it took 3, and the rows' waits
 * ran out (grad_quests_*, grad_e_turn_replay_watch_de) */
static int godStatusPre(s32* result, BattleUnit** attacker, BattleUnit** target, BattleUnitPart** part,
                        BattleWeapon** weapon, u32* flags) {
    (void)part, (void)weapon, (void)flags;
    if (blocked() || portVersusOn() || *target == NULL || (*target)->alliance != 0 || *attacker == NULL ||
        (*attacker)->alliance != 1) {
        return 0;
    }
    *result = 0; /* (no status taken) */
    return 1;
}
#endif

/* --- the pads: the text advance, A now and then in battle --- */

#define CHOICE_PLAYERS (-1000) /* choiceFor: a choice the auto leaves alone */

static int choiceFor(const char* tag, const char* before, int num, int* listed) {
    const char* p = sChoice;
    int fallback = 0, players = 0;
    *listed = 0;
    while (p != NULL && *p) {
        const char* colon = strchr(p, ':');
        const char* comma = strchr(p, ',');
        size_t n;
        if (colon == NULL || (comma != NULL && comma < colon)) {
            break;
        }
        n = (size_t)(colon - p);
        if (n == 1 && p[0] == '*' && colon[1] == 'p') {
            /* ("*:p": every choice the player's own. Read as atoi's 0, it was the auto's Yes 7 frames after the
               choice opened, gone before a row's click or tap reached it: grad_e_moon_cannon_es, _phone) */
            players = 1;
            *listed = 0;
        } else if (n == 1 && p[0] == '*') {
            fallback = atoi(colon + 1);
            players = 0;
            *listed = 1; /* ("*": every choice the auto's) */
        } else if ((tag != NULL && strlen(tag) == n && strncmp(tag, p, n) == 0) ||
                   (before[0] && strlen(before) == n && strncmp(before, p, n) == 0)) {
            const int v = atoi(colon + 1);
            if (colon[1] == 'p') {
                return CHOICE_PLAYERS; /* ("p": the player's own: the input script's presses answer it) */
            }
            *listed = 1;
            return v < 0 ? num + v : v;
        }
        p = comma != NULL ? comma + 1 : NULL;
    }
    if (players) {
        return CHOICE_PLAYERS;
    }
    return fallback < 0 ? num + fallback : fallback;
}

void portStoryTestPad(PADStatus* pads) {
    static u32 n;
    static char before[48]; /* the last message's tag, for the choice that follows it */
    static int idle, read;
    int sel = 0, num = 0, kind;
    const char* tag = NULL;
    if (!(sAutoText || sAutoBattle) || gp == NULL || blocked()) {
        return;
    }
    n++;
    sHandPadReads++;
    if (sHands && sHandOwnRead >= sHandPadReads) {
        /* (the hands choosing: controller 1 is theirs alone, nothing else held on it) */
        pads[0].err = PAD_ERR_NONE;
        pads[0].button = 0;
        pads[0].stickX = pads[0].stickY = pads[0].substickX = pads[0].substickY = 0;
        pads[0].triggerLeft = pads[0].triggerRight = 0;
    }
    if (sHandPad != 0 || sHandStickX != 0 || sHandStickY != 0) {
        /* (the hands' press in the battle menus: one pad read, A or the stick, which the menus read as
         * battle_pad.c's BTL_PAD_STICK_* directions) */
        /* (on the controller the menu reads: with a second player seated, co-op's partner's turn is that
         * player's controller, second_player_pc.c's route; else the first) */
        const int seat = seqGetSeq() == SEQ_BATTLE ? portSecondPlayerMessagePad() : 0;
        const int p = seat > 0 && seat < PAD_MAX_CONTROLLERS ? seat : 0;
        pads[p].err = PAD_ERR_NONE;
        pads[p].button |= (u16)sHandPad;
        pads[p].stickX = sHandStickX;
        pads[p].stickY = sHandStickY;
        if (p != 0 && sHandPad == PAD_BUTTON_A && sHandFrames < 30) {
            printf("[hands] the partner's menu is controller %d's (a second player seated): pressed there\n", p + 1);
            fflush(stdout);
        }
        sHandPad = 0;
        sHandStickX = 0;
        sHandStickY = 0;
        return;
    }
    if (sHandSac && _battleWorkPointer != NULL && BattleGetSeq(_battleWorkPointer, SEQ_ACT) >= 0x600000A) {
        /* the act is over (its audience, BINGO, status messages and end: second_player_pc.c's partnerHasTurn):
         * the Star Power's game too. Held on, the pad stayed the computer's until the next command, and a boss's
         * phase message in between never got its A (the Shadow Queen's stg8_las_144 after an Earth Tremor,
         * storyboss_91: the script's and the auto-text's A both overwritten here) */
        sHandSac = 0;
    }
    if (sHands && sHandSac && seqGetSeq() == SEQ_BATTLE && _battleWorkPointer != NULL &&
        !(_battleWorkPointer->flags & BATTLE_FLAG_COMMAND_INPUT)) {
        /* ($TTYD_HANDS_HEAL's Sweet Treat or Sweet Feast: its game played by the hard computer's stick, as in a
         * versus fight (versus_cpu_aurora.c: pulled left to aim, let go to throw); nothing else on the pad) */
        PortVersusCpuPad sac;
        portVersusCpuSacPad(&sac);
        pads[0].err = PAD_ERR_NONE;
        pads[0].button = (u16)sac.press;
        pads[0].stickX = (s8)sac.stickX;
        pads[0].stickY = (s8)sac.stickY;
        return;
    }
    if (sSweepPad != 0) {
        /* (the move sweep's press in the battle menu; up and down as the stick, which the battle's lists
         * read: battle_pad.c's BTL_PAD_STICK_UP/DOWN) */
        pads[0].err = PAD_ERR_NONE;
        if (sSweepPad & PAD_BUTTON_DOWN) {
            pads[0].stickY = -100;
        } else if (sSweepPad & PAD_BUTTON_UP) {
            pads[0].stickY = 100;
        } else {
            pads[0].button |= (u16)sSweepPad;
        }
        sSweepPad = 0;
        return;
    }
    if (sAutoBattle && gp->inBattle && getenv("TTYD_VERSUS_CPU_SAC") != NULL) {
        /* (a Star Power the auto battle was made to pick: its game played as the versus computer plays it) */
        PortVersusCpuPad sac;
        portVersusCpuSacPad(&sac);
        if (sac.press != 0 || sac.stickX != 0 || sac.stickY != 0) {
            pads[0].err = PAD_ERR_NONE;
            pads[0].button |= (u16)sac.press;
            pads[0].stickX = (s8)sac.stickX;
            pads[0].stickY = (s8)sac.stickY;
            return;
        }
    }
    if (sWalkFrames >= 0) {
        MarioWork* m = marioGetPtr();
        Vec to;
        if (strcmp(gp->currentMapName, sWalkMap) != 0 || swByteGet(GSW_STORY_PROGRESS) != sWalkStory ||
            ++sWalkFrames > 1200 || !walkTarget(&to)) {
            printf("[story] frame %u: walk to %s: %s after %d frames (Mario at %.0f %.0f %.0f)\n",
                   (unsigned)VIGetRetraceCount(), sWalkTo, sWalkFrames > 1200 ? "not reached" : "over", sWalkFrames,
                   m->position.x, m->position.y, m->position.z);
            fflush(stdout);
            sWalkFrames = -1;
        } else if (seqGetSeq() == SEQ_GAME && marioChkKey()) {
            /* as input_pc.c's walk_to: the stick towards it, a jump when stuck, then along the wall */
            const f32 dx = to.x - m->position.x, dz = to.z - m->position.z;
            const f32 len = sqrtf(dx * dx + dz * dz);
            if ((len < 6.0f || sWalkPast > 0) && strchr(sWalkTo, ':') != NULL) {
                /* there: on a little way the same way, so a line to cross is crossed, not only touched */
                if (++sWalkPast > 20) {
                    printf("[story] frame %u: walk to %s: there\n", (unsigned)VIGetRetraceCount(), sWalkTo);
                    fflush(stdout);
                    sWalkFrames = -1;
                    sWalkPast = 0;
                    return;
                }
                pads[0].err = PAD_ERR_NONE;
                pads[0].stickX = sWalkStickX;
                pads[0].stickY = sWalkStickY;
                return;
            }
            pads[0].err = PAD_ERR_NONE;
            if (len > 1.0f) {
                pads[0].stickX = (s8)(dx / len * 100.0f); /* (the camera looks down -z: up is -z) */
                pads[0].stickY = (s8)(-dz / len * 100.0f);
                sWalkStickX = pads[0].stickX;
                sWalkStickY = pads[0].stickY;
            }
            if (sWalkFrames % 20 == 0) {
                const f32 moved = fabsf(m->position.x - sWalkPrev.x) + fabsf(m->position.z - sWalkPrev.z);
                sWalkStuck = moved < 6.0f ? sWalkStuck + 1 : 0;
                sWalkPrev = m->position;
                if (sWalkStuck >= 2 && sWalkDetour <= 0) {
                    sWalkTries++;
                    sWalkDetour = 60 * (1 + sWalkTries / 2);
                    sWalkStuck = 0;
                }
            }
            if (sWalkStuck > 0 && sWalkFrames % 20 < 3) {
                pads[0].button |= PAD_BUTTON_A;
            }
            if (sWalkDetour > 0 && len > 1.0f) {
                const f32 side = sWalkTries % 2 ? 1.0f : -1.0f;
                sWalkDetour--;
                pads[0].stickX = (s8)(-dz / len * 100.0f * side);
                pads[0].stickY = (s8)(-dx / len * 100.0f * side);
            }
            return;
        }
    }
    kind = sAutoText ? portMsgWaiting(&sel, &num, &tag) : 0;
    if ((kind == 1 || kind == 3) && sAutoText < 2 && seqGetSeq() == SEQ_GAME && marioChkKey()) {
        /* a line shown while Mario can still move (Flavio's song in Podley's bar, mac_4_004): it closes
         * itself and waits for no one. A pressed there made Mario talk to whoever he faced, over and
         * over (the sailor Bob-omb's talk each time it ended): no press while Mario has control */
        kind = 0;
    }
    if (kind != 1 && kind != 3) {
        read = 0;
    }
    if (kind == 1 || kind == 3) {
        if (tag != NULL) {
            if (sTextLog && strncmp(before, tag, sizeof(before) - 1) != 0) {
                /* (TTYD_AUTO_TEXT_LOG: each message's tag as it shows, for a row that checks which line came) */
                printf("[story] frame %u: text '%s'\n", (unsigned)VIGetRetraceCount(), tag);
                fflush(stdout);
            }
            snprintf(before, sizeof(before), "%s", tag);
        }
        /* a slow reader (TTYD_AUTO_TEXT_DELAY): each message held that many frames first, so a
         * long scene lasts as long as it does for a player (its scripts' clocks past 53 s) */
        if (++read <= sReadFrames) {
            idle = 0;
            return;
        }
        if (n % 6 == 1) {
            read = 0; /* (after this press, the next page or message is held again) */
        }
        if (n % 6 < 2) {
            pads[0].err = PAD_ERR_NONE;
            pads[0].button |= PAD_BUTTON_A;
            if (seqGetSeq() == SEQ_BATTLE && portSecondPlayerMessagePad() > 0) {
                /* in the partner's turn a message reads its player's controller (second_player_pc.c), and
                 * headless counts a second one with nobody at it: A there too (the full run, win_00:
                 * Vivian's last words, btl_majo3_10, after Goombella's blow waited for ever) */
                const int p = portSecondPlayerMessagePad();
                pads[p].err = PAD_ERR_NONE;
                pads[p].button |= PAD_BUTTON_A;
            }
        }
        if (sAutoBattle && seqGetSeq() == SEQ_BATTLE && _battleWorkPointer != NULL &&
            !(_battleWorkPointer->flags & BATTLE_FLAG_COMMAND_INPUT) && lecture(_battleWorkPointer)) {
            /* (a lesson's ask stays on screen while it waits: its stick and B meanwhile, as below) */
            pads[0].err = PAD_ERR_NONE;
            if (n % 90 < 60) {
                pads[0].stickX = -127;
            } else if (n % 90 >= 75 && n % 90 < 77) {
                pads[0].button |= PAD_BUTTON_B;
            }
        }
        idle = 0;
        return;
    }
    if (kind == 2) {
        int listed = 0;
        const int want = choiceFor(tag, before, num, &listed);
        if (want == CHOICE_PLAYERS) {
            idle = 0;
            return; /* (TTYD_AUTO_CHOICE's "p": a player's choice, made by the scenario's own presses) */
        }
        if (listed) {
            /* a choice TTYD_AUTO_CHOICE names is the auto's alone: the input script's own presses meanwhile
             * (press_until_story's A every 30 frames) picked whatever the cursor was on before the auto's
             * Down got there, 1 run in 6 (the full run's 05: Frankly's second "lesson?", answered yes, then
             * a wait for Start for ever) */
            pads[0].button &= (u16) ~(PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y | PAD_BUTTON_UP |
                                      PAD_BUTTON_DOWN | PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT);
            pads[0].stickX = 0;
            pads[0].stickY = 0;
        }
        if (n % 8 < 2) {
            pads[0].err = PAD_ERR_NONE;
            if (sel != want && want >= 0 && want < num) {
                pads[0].button |= PAD_BUTTON_DOWN;
            } else {
                printf("[story] frame %u: choice '%s' (after '%s'): option %d of %d\n", (unsigned)VIGetRetraceCount(),
                       tag != NULL ? tag : "", before, sel, num);
                fflush(stdout);
                pads[0].button |= PAD_BUTTON_A;
            }
        }
        idle = 0;
        return;
    }
    if (sAutoBattle && seqGetSeq() == SEQ_BATTLE && _battleWorkPointer != NULL &&
        (_battleWorkPointer->flags & BATTLE_FLAG_COMMAND_INPUT) && (_battleWorkPointer->flags & BATTLE_FLAG_LECTURE_LOCK_ALL)) {
        /* a lesson step with every command locked: it talks over the menu (its notices close with A), or
         * waits for X, the audience attack (Frankly's Star Power lesson: "stop the troublemaker"); nothing
         * can be picked, so neither does harm */
        if (n % 40 < 2) {
            pads[0].err = PAD_ERR_NONE;
            pads[0].button |= PAD_BUTTON_A;
        } else if (n % 40 >= 20 && n % 40 < 22) {
            pads[0].err = PAD_ERR_NONE;
            pads[0].button |= PAD_BUTTON_X;
        }
        return;
    }
    if (sAutoBattle && seqGetSeq() == SEQ_BATTLE && _battleWorkPointer != NULL &&
        !(_battleWorkPointer->flags & BATTLE_FLAG_COMMAND_INPUT)) {
        /* only once the battle is ending (the level-up's choice, a screen that waits for A): an A
         * during an attack spoiled its action command (an early press fails even with the assist:
         * one stomp of two, "Stylish"), so fights took several times the turns */
        static int lvups, lvupSeen; /* level-ups so far, and whether this one is counted */
        const s32 end = _battleWorkPointer->seqEndValue;
        if ((end == 0x7000011 || end == 0x7000012 || end == 0x7000013) && getenv("TTYD_AUTO_LVUP_OFF") != NULL) {
            return; /* (the level-up left to the test's own devices: the mouse's or a finger's pick) */
        }
        if (end == 0x7000011 || end == 0x7000012) {
            /* the level-up (battle_seq_end.c): the curtain's "select one to upgrade" waits for the stick (left:
             * BP, right: HP; US and later), then the choice takes left/right and A. A alone waited for ever
             * (tik_15's Hammer Bros, level 20 to 21). The pick goes round HP, FP, BP, so a long run stays
             * balanced and plays the same every time */
            s32 want, at;
            if (!lvupSeen) {
                lvupSeen = 1;
                lvups++;
            }
            want = (lvups - 1) % 3;
            at = ((const s32*)(const void*)_battleWorkPointer->seqEndWork)[4]; /* SeqEndWork.selected (0x10) */
            pads[0].err = PAD_ERR_NONE;
            if (end == 0x7000011) {
                if (n % 20 < 4) {
                    pads[0].stickX = want == 2 ? -127 : 127; /* (a push, then let go: the event wants a trigger) */
                } else if (n % 30 < 2) {
                    pads[0].button |= PAD_BUTTON_A; /* (its messages) */
                }
            } else if (at != want) {
                if (n % 20 < 4) {
                    pads[0].stickX = at < want ? 127 : -127;
                }
            } else if (n % 30 < 2) {
                pads[0].button |= PAD_BUTTON_A;
            }
            return;
        }
        if (end != 0x7000013 && end != 0x7000014) {
            lvupSeen = 0;
        }
        if ((end != 0 || BattleBreakSlotGetPtr()->phase == 3) && n % 30 < 2) {
            /* (also BINGO!'s reels, which spin until A stops each one: the battle waited on them for ever,
             * in Grodus's fight after a Stylish-filled card) */
            pads[0].err = PAD_ERR_NONE;
            pads[0].button |= PAD_BUTTON_A;
            if (portSecondPlayerMessagePad() > 0) {
                /* spun after the partner's act, the reels read its player's controller (second_player_pc.c),
                 * and headless counts a second one with nobody at it: A there too (the full run, mri_06's
                 * Piders: the third reel waited for ever after Flurrie's blow) */
                const int p = portSecondPlayerMessagePad();
                pads[p].err = PAD_ERR_NONE;
                pads[p].button |= PAD_BUTTON_A;
            }
        } else if (lecture(_battleWorkPointer)) {
            /* a lesson's move waits for what the teacher asks, its own action command too (Frankly: "tilt the
             * stick left and hold it", then "let go"): the stick held left a while, let go, then A, over and
             * over */
            pads[0].err = PAD_ERR_NONE;
            if (n % 90 < 60) {
                pads[0].stickX = -127;
            } else if (n % 90 < 62) {
                pads[0].button |= PAD_BUTTON_A;
            } else if (n % 90 >= 75 && n % 90 < 77) {
                pads[0].button |= PAD_BUTTON_B; /* (the Superguard lesson asks for B) */
            }
        }
        return;
    }
    if (sAutoText && seqGetSeq() == SEQ_GAME && portStateSyncCoopGuest()) {
        /* a co-op guest: its own Mario never has keys (the host's world is played), so "no keys" doesn't
           mean something waits for a button here; an idle A would reach the guest's card or Start menu
           (players 2-4's, player_menu_pc.c) and the host's game as its seat's press. Its messages above
           are still read on. */
        idle = 0;
        return;
    }
    if (sAutoText && portOnlineEndUp()) {
        /* a room over for this player (online_end_pc.c's "where now"): Mario's keys are off while it's
           up, but it waits for the player's own choice ($TTYD_SYNC_END_PICK in tests), never an idle A */
        idle = 0;
        return;
    }
#ifdef TTYD_BACKEND_AURORA
    if (sAutoText && portRogueWindowUp()) {
        /* a roguelike run's draft, shop or event: Mario's keys are off while it's up, but it is the player's
           choice (the scenario's presses, or $TTYD_ROGUE_PICK), never an idle A on whatever the cursor is on */
        idle = 0;
        return;
    }
#endif
    if (sAutoText && portInputDanceQuiet()) {
        /* Peach's waltz (aji_17): its prompts read A, B and X, so an idle A is a wrong step whenever one wants
           B or X (the dance came out under 10 of 16 and TEC asked for it again, for ever) */
        idle = 0;
        return;
    }
    /* (nor while a Pixl's field ability runs: its keys are the ability's, and an idle A ended Slim's turn mid-walk) */
    if (sAutoText && seqGetSeq() == SEQ_GAME && (sAutoText >= 2 || !marioChkKey()) && yoshiGetStatus() == 0 &&
        pixlFieldRunning() == 0) {
        /* nothing to read: A now and then for a list to pick from or a screen that waits for a
         * button; with control too only with TTYD_AUTO_TEXT=2 (a chapter's title card waits with
         * Mario's keys on; a jump would spoil an input script's walk), and rarely, after the kicks
         * have had their turn (A in front of someone talks to them). Never on Yoshi's back: Mario's
         * keys are off there, the player steers Yoshi, and that A was Yoshi's flutter at a moment the
         * script never chose (the full run's Dubious Paper: the flutter spent before the script's A) */
        const int every = marioChkKey() ? 600 : 90;
        /* (never on the name-entry grid: each A there types a letter, as into chapter 7's access code) */
        if (++idle % every < 2 && idle > every && !portNameEntryOpen()) {
            pads[0].err = PAD_ERR_NONE;
            pads[0].button |= PAD_BUTTON_A;
        }
        return;
    }
    idle = 0;
}

#ifndef PORT_MODS
/* Builds without code mods (headless): no mods' host, so the hooks are
 * called straight from the game's functions (port/include/port/story_test.h),
 * each only once set up here, as the host would run them. */
static void* sDirect[5]; /* the command menu's start, its input, damage, the frame, the guard's judgement */

static void addDirect(int slot, void* fn) {
    /* (the guard had no place here and fell on the frame's, which frameHook then took back: the hands' guards
       never ran headless) */
    sDirect[slot == kSlot_BattleCommandInit ? 0 : slot == kSlot_BattleCommandInput ? 1
            : slot == kSlot_BattleDamageDirect ? 2 : slot == kSlot_BattleActionCommandCheckDefence ? 4 : 3] = fn;
}
#define portModHostAddHook(kind, slot, fn) addDirect(slot, fn)

void portStoryTestCommandInitPre(void** wp) {
    if (sDirect[0] != NULL) {
        commandInitPre((BattleWork**)wp);
    }
}

void portStoryTestCommandInputPre(void** work) {
    if (sDirect[1] != NULL) {
        s32 r = 0;
        commandInputPre(&r, work);
    }
}

void portStoryTestDamagePre(s32* unitId, void** target, void** part, s32* damage, s32* fpDamage, u32* result,
                            u32* pattern, s32* flag) {
    if (sDirect[2] != NULL) {
        damagePre(unitId, (BattleUnit**)target, (BattleUnitPart**)part, damage, fpDamage, result, pattern, flag);
    }
}

void portStoryTestFramePost(void) {
    if (sDirect[3] != NULL) {
        frameHook();
    }
}

void portStoryTestGuardPre(void** unit, void** weapon) {
    if (sDirect[4] != NULL) {
        s32 r = 0;
        handsGuardPre(&r, (BattleUnit**)unit, (BattleWeapon**)weapon);
    }
}
#endif

void portStoryTestInit(void) {
    const char* v;
    int any;
    sAutoBattle = envInt("TTYD_AUTO_BATTLE", 0);
    sHands = envInt("TTYD_HANDS", 0) && !sAutoBattle;
    sSweep = sAutoBattle && envInt("TTYD_MOVE_SWEEP", 0);
    sSweepImmune = envInt("TTYD_MOVE_SWEEP_IMMUNE", 0);
    sSweepOnly = getenv("TTYD_MOVE_SWEEP_ONLY");
    sSweepWin = getenv("TTYD_MOVE_SWEEP_WIN") != NULL;
    sSweepPartnerFirst = envInt("TTYD_MOVE_SWEEP_PARTNER_FIRST", 0);
    if (sHands) {
        sAutoBattle = 1; /* (the auto-battle's watch: its turn cap, lessons, the battle's end; the choice is entered
                            by the hands: handsCommand) */
    }
    sHandGuard = sHands ? envInt("TTYD_HANDS_GUARD", 0) : 0;
    sHandGuardPct = envInt("TTYD_HANDS_GUARD_PCT", 100);
    sHandHeal = sHands ? envInt("TTYD_HANDS_HEAL", 0) : 0;
    sAutoItems = envInt("TTYD_AUTO_BATTLE_ITEMS", 0);
    sAssist = envInt("TTYD_AUTO_BATTLE_ASSIST", sHands ? 0 : 2); /* (the hands: no assist, their own presses) */
    sMaxTurns = envInt("TTYD_AUTO_BATTLE_TURNS", 60);
    sRunFrom = envInt("TTYD_AUTO_BATTLE_RUN", 0);
    sMaxQuiet = envInt("TTYD_AUTO_BATTLE_FRAMES", 3600);
    sHoldFrames = envInt("TTYD_AUTO_BATTLE_HOLD", 0);
    sGod = envInt("TTYD_GOD", 0);
    sGodPower = envInt("TTYD_GOD_POWER", 1);
    sBingoPartner = envInt("TTYD_TEST_BINGO_PARTNER", 0) ? 1 : 0;
    sAutoText = envInt("TTYD_AUTO_TEXT", 0);
    sTextLog = envInt("TTYD_AUTO_TEXT_LOG", 0);
    sReadFrames = envInt("TTYD_AUTO_TEXT_DELAY", 0);
    sWatch = envInt("TTYD_STORY_WATCH", 0);
    sControlWatch = envInt("TTYD_CONTROL_WATCH", 0);
    sUntil = envInt("TTYD_STORY_UNTIL", -1);
    sSettle = envInt("TTYD_STORY_SETTLE", 300);
    sKickAfter = envInt("TTYD_STORY_KICK_AFTER", 240);
    sEventRow = envInt("TTYD_EVENT", -1);
    sChoice = getenv("TTYD_AUTO_CHOICE");
    sUntilControl = envInt("TTYD_STORY_UNTIL_CONTROL", 0);
    sArrived = sEventRow < 0;
    if ((v = getenv("TTYD_STORY_UNTIL_MAP")) != NULL) {
        snprintf(sUntilMap, sizeof(sUntilMap), "%s", v);
    }
    sBattleShots = envInt("TTYD_BATTLE_SHOTS", 0);
    sStoryShots = envInt("TTYD_STORY_SHOTS", 0);
    any = sAutoBattle || sGod || sAutoText || sBattleShots > 0 || sStoryShots || sWatch > 0 || sControlWatch > 0 || sUntil >= 0 || sEventRow >= 0 || sUntilMap[0] ||
          getenv("TTYD_STORY_KICK") != NULL;
    if (!any) {
        return; /* normal play: no hooks at all */
    }
    if ((v = getenv("TTYD_STORY_KICK")) != NULL) {
        while (*v && sKickCount < MAX_KICKS) {
            const size_t n = strcspn(v, ",");
            snprintf(sKickName[sKickCount], sizeof(sKickName[0]), "%.*s", (int)n, v);
            sKick[sKickCount] = (strncmp(sKickName[sKickCount], "walk:", 5) == 0 || strncmp(sKickName[sKickCount], "case:", 5) == 0)
                                      ? (void*)sKickName[sKickCount]
                                  : findSymbol(sKickName[sKickCount] + (strncmp(sKickName[sKickCount], "talk:", 5) == 0 ? 5 : 0));
            if (sKick[sKickCount] == NULL) {
                printf("[story] kick: no script '%s' in this executable\n", sKickName[sKickCount]);
            } else {
                sKickCount++;
            }
            v += n;
            if (*v == ',') {
                v++;
            }
        }
        fflush(stdout);
    }
    if (sAutoBattle) {
        forceAssist();
        portModHostAddHook(0, kSlot_BattleCommandInit, (void*)commandInitPre);
        portModHostAddHook(0, kSlot_BattleCommandInput, (void*)commandInputPre);
        if (sHandGuard > 0) {
            portModHostAddHook(0, kSlot_BattleActionCommandCheckDefence, (void*)handsGuardPre);
        }
        if (sHandGuard > 0 || sHandHeal > 0) {
            printf("[hands] guard %d (%d%% of the hits), heal at %d%% of the HP\n", sHandGuard, sHandGuardPct, sHandHeal);
        }
    }
    if (sGod) {
        portModHostAddHook(0, kSlot_BattleDamageDirect, (void*)damagePre);
#ifdef PORT_MODS
        portModHostAddHook(0, kSlot_BattleSetStatusDamageFromWeapon, (void*)godStatusPre);
#endif
    }
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    printf("[story] test hooks:%s%s%s%s%s%s%s%s\n", sHands ? " hands" : sAutoBattle ? " auto-battle" : "",
           sSweep ? " move-sweep" : "",
           sGod ? " god" : "",
           sAutoText ? " auto-text" : "", sWatch > 0 ? " watch" : "", sControlWatch > 0 ? " control-watch" : "",
           sEventRow >= 0 ? " event" : "",
           sKickCount ? " kick" : "");
    fflush(stdout);
}

/* --- an input script's "key NAME [FRAMES]" (port/story_test.h): a keyboard key as the window's own event
   (Aurora's: this file is in the headless build too, which has no window) --- */
#ifdef TTYD_BACKEND_AURORA
#include <SDL3/SDL.h>

static unsigned char sTestKeyHeld[SDL_SCANCODE_COUNT];

int portStoryTestKeyHeld(int scancode) {
    return scancode > 0 && scancode < SDL_SCANCODE_COUNT && sTestKeyHeld[scancode];
}

int portStoryTestKey(const char* name, int down) {
    SDL_Event e;
    char spaced[32]; /* ("Left_Shift": a script's words end at a space, SDL's names have them) */
    SDL_Scancode sc;
    size_t i;
    for (i = 0; i + 1 < sizeof(spaced) && name[i] != '\0'; i++) {
        spaced[i] = name[i] == '_' ? ' ' : name[i];
    }
    spaced[i] = '\0';
    sc = SDL_GetScancodeFromName(spaced);
    if (sc == SDL_SCANCODE_UNKNOWN) {
        return 0;
    }
    sTestKeyHeld[sc] = down != 0;
    SDL_zero(e);
    e.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
    e.key.timestamp = SDL_GetTicksNS();
    e.key.scancode = sc;
    e.key.key = SDL_GetKeyFromScancode(sc, SDL_KMOD_NONE, false);
    e.key.down = down != 0;
    {
        /* (the game's window's: Dear ImGui takes a key only for a window of its own) */
        int n = 0;
        SDL_Window** windows = SDL_GetWindows(&n);
        if (windows != NULL && n > 0) {
            e.key.windowID = SDL_GetWindowID(windows[0]);
        }
        SDL_free(windows);
    }
    return SDL_PushEvent(&e) ? 1 : 0;
}
#endif
