/* The roguelike mode's run (port/include/port/rogue.h, docs/ROGUELIKE.md): R1 the run engine (the run's state and
 * seed, a pouch lent for the run and the file's given back, the run kept in a file of its own), R2 the floors (the
 * Pit of 100 Trials' rooms and enemy sets, the story's bosses, from the seed), R8 the difficulty.
 *
 * Each floor is a map of the run's own (portModsAddHostMap, as the modes' maps): the Pit's rooms (jon_g0-jon_g5,
 * the files of jon_00-jon_05: the Pit's REL and its battle table) and a map per boss in its area (hei_g0 reads
 * hei_10). The map's only script starts the floor's battle with a hidden stand-in NPC, as the other modes do; after a
 * battle won (and on a rest floor) the draft is up (rogue_draft_aurora.c) with the field's controls off, then the
 * next floor's map. Changes play (a lent pouch, battles): online and in a replay only on rogue_net_aurora.c's terms
 * (a run together, a leaderboard's daily run). */
#include "rogue_internal.h"
#include "port/hud.h"
#include "port/date_seed.h"
#include "port/labs.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/mode_leave.h"
#include "port/modes.h"
#include "port/mods.h"
#include "port/pit1000.h"
#include "port/platform.h"
#include "port/pm64.h"
#include "port/replay.h"
#include "port/results.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "battle/battle_unit.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_mario.h"
#include "evt/evt_npc.h"
#include "evt/evt_snd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "pmario_sound.h"
#include "system.h"

#include "port/run_clock.h"
#include <SDL3/SDL_timer.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* gameplus_pc.c: a mode's own enemy scaling, in memory only (0, 0: the player's difficulty) */
void portDifficultyOverride(int hpPercent, int attackPercent);

/* --- the maps --- */

typedef struct RogueMap {
    const char* map;   /* the run's (its area's three letters first) */
    const char* files; /* the room whose ground it reads */
    const char* text;  /* the room whose text the boss speaks from, or NULL */
} RogueMap;

/* the Pit's rooms: 0-2 its floors (1-49, 50-79, 80-99), 3-5 its rest floors, 6 Bonetail's */
static const RogueMap kPit[7] = {
    {"jon_g0", "jon_00", NULL}, {"jon_g1", "jon_01", NULL}, {"jon_g2", "jon_02", NULL}, {"jon_g3", "jon_03", NULL},
    {"jon_g4", "jon_04", NULL}, {"jon_g5", "jon_05", NULL}, {"jon_g6", "jon_06", NULL},
};

/* The bosses (each area's btlsetup_<area>_tbl entry, as the boss rush fights them: modes_aurora.c), by tier */
typedef struct RogueBoss {
    RogueMap where;
    int battle;
    int tier;
    const char* name; /* the log's */
} RogueBoss;
static const RogueBoss kBosses[] = {
    {{"tik_g0", "tik_02", NULL}, 3, 0, "Blooper"},
    {{"hei_g0", "hei_10", NULL}, 19, 0, "Gold Fuzzy"},
    {{"gon_g0", "gon_11", NULL}, 20, 1, "Hooktail"},
    {{"win_g0", "win_00", NULL}, 4, 1, "the Shadow Sirens"},
    {{"mri_g0", "mri_20", "mri_01"}, 20, 2, "Magnus von Grapple"},
    {{"tou_g0", "tou_03", NULL}, 23, 2, "Macho Grubba"},
    {{"jin_g0", "jin_04", NULL}, 5, 2, "Doopliss"},
    {{"muj_g0", "muj_12", NULL}, 4, 3, "Cortez"},
    {{"rsh_g0", "rsh_06_a", NULL}, 1, 3, "Smorg"},
    {{"aji_g0", "aji_00", "aji_14"}, 5, 3, "Magnus von Grapple 2.0"},
    {{"las_g0", "las_26", NULL}, 14, 4, "Gloomtail"},
    {{"jon_g6", "jon_06", NULL}, 51, 4, "Bonetail"}, /* (btlsetup_jon_tbl's last: after the ten sets of five) */
};
#define BOSSES ((int)(sizeof(kBosses) / sizeof(kBosses[0])))

/* --- the plan --- */

typedef struct RogueFloor {
    int kind;        /* ROGUE_BATTLE, _REST, _BOSS */
    const char* map; /* the run's map */
    int battle;      /* the battle table's entry (a rest floor: -1) */
    const char* name;
} RogueFloor;

static RogueFloor sPlan[ROGUE_MAX_FLOORS + 1]; /* 1..floors */
static int sBaseKind[ROGUE_MAX_FLOORS + 1];   /* each floor's kind as planned, before a stop of the tour made it another */

/* the Pit's set (0-9: its floors 10s+1 to 10s+9) for floor f */
static int pitSet(int f, int difficulty) {
    int s;
    if (difficulty == ROGUE_EASY) {
        s = (f - 1) / 4;
        return s > 6 ? 6 : s;
    }
    if (difficulty == ROGUE_HARD) {
        s = (f - 1) / 3 + 1;
        return s > 9 ? 9 : s;
    }
    s = (f - 1) / 3;
    return s > 8 ? 8 : s;
}

static int isBoss(int f, int floors) {
    return f == floors || f % 10 == 0;
}

static void plan(unsigned seed, int floors, int difficulty) {
    PortSeedRand r;
    int f;
    portSeedRandInit(&r, seed);
    memset(sPlan, 0, sizeof(sPlan));
    for (f = 1; f <= floors; f++) {
        RogueFloor* p = &sPlan[f];
        const int s = pitSet(f, difficulty);
        const int room = s < 5 ? 0 : s < 8 ? 1 : 2;
        if (isBoss(f, floors)) {
            /* (encore 5: the bosses a tier up) */
            int tier = f / 10 + (difficulty == ROGUE_HARD) + (rogueEncore() >= 5), n = 0, i, k;
            tier = tier > 4 ? 4 : tier;
            for (i = 0; i < BOSSES; i++) {
                n += kBosses[i].tier == tier;
            }
            k = (int)portSeedRandNext(&r, (unsigned)n);
            for (i = 0; i < BOSSES; i++) {
                if (kBosses[i].tier == tier && k-- == 0) {
                    p->kind = ROGUE_BOSS;
                    p->map = kBosses[i].where.map;
                    p->battle = kBosses[i].battle;
                    p->name = kBosses[i].name;
                    break;
                }
            }
        } else if (f >= 3 && isBoss(f + 1, floors) && (difficulty != ROGUE_HARD || f + 1 == floors) &&
                   !(rogueEncore() >= 10 && f + 1 == floors)) {
            /* a rest before the boss, the tour's Toad inn (Hard: only before the last; encore 10: not before the
               last) */
            p->kind = ROGUE_REST;
            p->map = kPit[3 + room].map;
            p->battle = -1;
            p->name = "rest";
        } else {
            p->kind = ROGUE_BATTLE;
            p->map = kPit[room].map;
            p->battle = 1 + 5 * s + (int)portSeedRandNext(&r, 5);
            p->name = "pit";
        }
    }
    /* R3: chapter areas in place of some battle floors (rogue_chapters_aurora.c, with draws of their own) */
    for (f = 1; f <= floors; f++) {
        /* (tests: a floor $TTYD_ROGUE_FLOORS makes a shop, an event or a battle stays one: the area took it first) */
        const int named = f > 1 && rogueMetaTestNamed(f);
        if (!named && rogueAreaPlan(seed, f, floors, sPlan[f].kind, pitSet(f, difficulty), &sPlan[f].map,
                                    &sPlan[f].battle, &sPlan[f].name)) {
            sPlan[f].kind = ROGUE_AREA;
        }
    }
    for (f = 0; f <= ROGUE_MAX_FLOORS; f++) {
        sBaseKind[f] = sPlan[f].kind;
    }
}

/* --- the run --- */

static int sActive; /* __atomic */
static int sFloor, sFloors, sDifficulty;
static unsigned sSeed;
static Uint64 sStartedAt;
static unsigned long long sMsBefore; /* time played before this sitting (a continued run) */
static RoguePick sPicks[ROGUE_MAX_PICKS];
static int sPickCount;
static PouchData sSavedPouch;
static int sPouchSaved, sSavedParty, sScaled;
static char sReturnMap[16];
static Vec sReturnPos;
static int sReturnAsked;
static char sCauseTag[48], sCause[48]; /* the floor's foe (the first enemy of its battle) */
static int sStartAsked, sContinueAsked, sStopAsked; /* __atomic (the settings page's thread) */
static int sResultCount, sResult, sResultFloor;
static unsigned long long sResultMs;
static char sResultCause[48];
static int sTestHp; /* tests: the run's max HP ($TTYD_ROGUE_TEST's fourth) */
static int sTestFloors;
static unsigned sTestSeed;
static int sTestDifficulty = -1;
static int sOpened; /* the tour map shown this sitting (a new run's start, a run continued) */
static unsigned long long sSplit[ROGUE_MAX_FLOORS + 1]; /* each floor's own time this sitting (the results' splits) */
static unsigned long long sFloorAt;                     /* the run's time when this floor began */
static int sAgain;         /* __atomic: 1 the last run's seed again, 2 a new seed (the curtain call's) */
static unsigned sLastSeed;
static int sLastDifficulty, sLastFloors;
static int sKept; /* __atomic: a run is kept in roguelike_run.bin (read at start, then as it is written) */
static int sLostOver; /* __atomic: the run was lost and its Game Over is still up (no retry offered from inside it) */

static int* sSetDifficulty;
static int* sSetFloors;
static int* sSetSeed;

int portRogueFloorsOf(int choice) {
    static const int kFloors[ROGUE_FLOOR_CHOICES] = {5, 10, 20, 30};
    return kFloors[choice >= 0 && choice < ROGUE_FLOOR_CHOICES ? choice : 1];
}

int portRogueActive(void) {
    return __atomic_load_n(&sActive, __ATOMIC_SEQ_CST);
}

int portRogueFloor(void) {
    return portRogueActive() ? sFloor : 0;
}

int portRogueFloors(void) {
    return sFloors;
}

int portRogueFloorKind(void) {
    return portRogueActive() && sFloor >= 1 && sFloor <= sFloors ? sPlan[sFloor].kind : ROGUE_BATTLE;
}

int portRogueDifficulty(void) {
    return sDifficulty;
}

unsigned portRogueSeed(void) {
    return sSeed;
}

unsigned long long portRogueElapsed(void) {
    return portRogueActive() ? sMsBefore + (portRunClockMs() - sStartedAt) : 0;
}

int portRogueResult(int* result, int* floor, unsigned long long* ms) {
    *result = sResult;
    *floor = sResultFloor;
    *ms = sResultMs;
    return sResultCount;
}

const char* portRogueResultCause(void) {
    return sResultCause;
}

int portRogueNoRetry(void) {
    /* (the run is over once its Game Over begins, but the retry point is still one from inside it: none offered
       until that Game Over ends) */
    return portRogueActive() || __atomic_load_n(&sLostOver, __ATOMIC_SEQ_CST);
}

int portRogueLending(void) {
    int s = 0;
    if (portRogueActive()) {
        s |= PORT_LEND_POUCH | PORT_LEND_MAP | (sScaled ? PORT_LEND_SETTINGS : 0);
    }
    if (sPouchSaved) {
        s |= PORT_LEND_POUCH;
    }
    s |= rogueNetLending(); /* (a co-op guest following the host's run: rogue_net_aurora.c) */
    if (sReturnAsked && gp != NULL && strcmp(gp->currentMapName, sReturnMap) == 0) {
        s |= PORT_LEND_MAP; /* (back in the room, not yet in his spot) */
    }
    return s;
}

static int runMap(const char* map) {
    int i;
    for (i = 0; i < 7; i++) {
        if (strcmp(map, kPit[i].map) == 0) {
            return 1;
        }
    }
    for (i = 0; i < BOSSES; i++) {
        if (strcmp(map, kBosses[i].where.map) == 0) {
            return 1;
        }
    }
    return rogueAreaMap(map); /* (R3: the chapter areas' rooms) */
}

static void goToFloor(int floor) {
    const char* bero = NULL;
    const unsigned long long now = portRogueElapsed();
    if (floor != sFloor && sFloor >= 1 && sFloor <= ROGUE_MAX_FLOORS && sFloorAt > 0) {
        sSplit[sFloor] = now - sFloorAt; /* (the floor before: its own time) */
    }
    if (floor != sFloor || sFloorAt == 0) {
        sFloorAt = now > 0 ? now : 1;
    }
    const char* map = sPlan[floor].kind == ROGUE_AREA ? rogueAreaEnter(floor, &bero) : NULL; /* (R3) */
    sFloor = floor;
    printf("[rogue] floor %d of %d: %s (%s, battle %d)\n", floor, sFloors,
           sPlan[floor].kind == ROGUE_AREA    ? "area"
           : sPlan[floor].kind == ROGUE_BOSS  ? "boss"
           : sPlan[floor].kind == ROGUE_REST ? "rest"
           : sPlan[floor].kind == ROGUE_SHOP ? "shop"
           : sPlan[floor].kind == ROGUE_EVENT ? "event"
           : sPlan[floor].kind == ROGUE_ELITE ? "tough fight"
           : sPlan[floor].kind == ROGUE_TREASURE ? "treasure"
                                             : "battle",
           sPlan[floor].name, sPlan[floor].battle);
    fflush(stdout);
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, map != NULL ? map : sPlan[floor].map, bero);
}

static void keepRun(int next) {
    RogueSave* s = (RogueSave*)calloc(1, sizeof(RogueSave)); /* (a whole pouch: not on the game's stack) */
    if (s == NULL) {
        return;
    }
    s->magic = ROGUE_SAVE_MAGIC;
    s->version = ROGUE_SAVE_VERSION;
    s->size = sizeof(RogueSave);
    s->seed = sSeed;
    s->difficulty = sDifficulty;
    s->floors = sFloors;
    s->next = next;
    s->pickCount = sPickCount;
    memcpy(s->picks, sPicks, sizeof(sPicks));
    s->ms = portRogueElapsed();
    s->pouch = *pouchGetPtr();
    rogueMetaKeep(&s->meta); /* (R5-R7, R12: rogue_meta.h) */
    if (!rogueSaveWrite(s)) {
        printf("[rogue] the run couldn't be kept\n");
        fflush(stdout);
    } else {
        __atomic_store_n(&sKept, 1, __ATOMIC_SEQ_CST);
    }
    free(s);
}

static void scale(void) {
    static const int kPercent[ROGUE_DIFFICULTIES] = {75, 100, 125, 0};
    const int pc = kPercent[sDifficulty];
    sScaled = pc > 0;
    /* (Your own rules: 0, 0, the player's difficulty; encore 2: enemies' HP +10%, encore 9: their attack +10%) */
    portDifficultyOverride(pc > 0 ? pc + (rogueEncore() >= 2 ? 10 : 0) : 0,
                           pc > 0 ? pc + (rogueEncore() >= 9 ? 10 : 0) : 0);
}

/* the file's pouch kept, the run's lent; Mario's partner out kept and put away */
static void lend(void) {
    sSavedPouch = *pouchGetPtr();
    sPouchSaved = 1;
    sSavedParty = marioGetParty(); /* (the partner, 1-7; marioGetPartyId is a party slot) */
    portPm64JoinHold(1); /* (the run's partners aren't joins: no PM64 partner by them) */
    marioPartyKill();
}

static void giveStart(void) {
    static const s16 kStartItems[ROGUE_DIFFICULTIES][4] = {
        {ITEM_MUSHROOM, ITEM_MUSHROOM, ITEM_MUSHROOM, ITEM_HONEY_SYRUP},
        {ITEM_MUSHROOM, 0, 0, 0},
        {0, 0, 0, 0},
        {ITEM_MUSHROOM, 0, 0, 0},
    };
    PouchData* p = pouchGetPtr();
    const int easy = sDifficulty == ROGUE_EASY;
    int i;
    for (i = 1; i <= 7; i++) {
        partyLeft((PartyId)i);
        p->partyData[i].attackLevel = p->partyData[i].HPLevel = p->partyData[i].techLevel = 0;
    }
    p->level = 1;
    p->starPoints = 0;
    p->coins = 0;
    p->rank = 0;
    p->baseMaxHP = (s16)(sTestHp > 0 ? sTestHp : easy ? 15 : 10);
    p->baseMaxFP = (s16)(easy ? 10 : 5);
    p->maximumBP = (s16)(easy ? 6 : 3);
    p->starPowersObtained = 0;
    p->maximumSP = p->currentSP = 0;
    p->starPieceCount = 0;
    p->shineSpriteCount = 0;
    p->merleeCurseUsesRemaining = 0;
    p->turnsUntilMerleeActivation = 0;
    memset(p->heldItems, 0, sizeof(p->heldItems));
    memset(p->badges, 0, sizeof(p->badges));
    memset(p->equippedBadges, 0, sizeof(p->equippedBadges));
    portModeLendGear(1, 1); /* (the plain boots and hammer, with the key items the field recounts them from) */
    for (i = 0; i < 4; i++) {
        if (kStartItems[sDifficulty][i] != 0) {
            pouchGetItem((ItemType)kStartItems[sDifficulty][i]);
        }
    }
    pouchReviseMarioParam();
    pouchRevisePartyParam();
    p->currentHP = p->maximumHP;
    p->currentFP = p->maximumFP;
}

static void begin(void) {
    snprintf(sReturnMap, sizeof(sReturnMap), "%s", gp->currentMapName);
    sReturnPos = marioGetPtr()->position;
    sReturnAsked = 0;
    sCauseTag[0] = sCause[0] = '\0';
    sStartedAt = portRunClockMs();
    sOpened = 0;
    memset(sSplit, 0, sizeof(sSplit));
    sFloorAt = 0;
    sFloor = 0;
    portRunStatsBegin(); /* (the battles' numbers for the results screen) */
    plan(sSeed, sFloors, sDifficulty);
    rogueMetaPlan(sSeed, sFloors, sDifficulty); /* (shops, events, PM64 floors: rogue_meta.h) */
    rogueRoutePlan(sSeed, sFloors, sDifficulty); /* (the tour map: its stops and the route taken so far) */
    scale();
    __atomic_store_n(&sActive, 1, __ATOMIC_SEQ_CST);
}

static unsigned newSeed(void) {
    const unsigned x = portDateSeedOf((unsigned)SDL_GetTicksNS() ^ portDateSeed());
    return 1u + x % 99999u;
}

static void startNow(void) {
    const int asked = sSetSeed != NULL ? *sSetSeed : 0;
    sDifficulty = sSetDifficulty != NULL ? *sSetDifficulty : ROGUE_NORMAL;
    sFloors = portRogueFloorsOf(sSetFloors != NULL ? *sSetFloors : 1);
    sSeed = asked != 0 ? (unsigned)asked : newSeed();
    switch (__atomic_exchange_n(&sAgain, 0, __ATOMIC_SEQ_CST)) { /* (the curtain call's: the last run's settings) */
    case 1:
        sSeed = sLastSeed;
        sDifficulty = sLastDifficulty;
        sFloors = sLastFloors;
        break;
    case 2:
        sSeed = newSeed();
        sDifficulty = sLastDifficulty;
        sFloors = sLastFloors;
        break;
    }
    rogueNetTakeStart(&sSeed, &sDifficulty, &sFloors); /* (the daily run's, a versus start's: rogue_net_aurora.c) */
    if (sTestDifficulty >= 0) { /* tests: $TTYD_ROGUE_TEST */
        sDifficulty = sTestDifficulty;
        sFloors = sTestFloors;
        sSeed = sTestSeed;
    }
    sMsBefore = 0;
    sPickCount = 0;
    lend();
    giveStart();
    rogueMetaStart(sSeed, sFloors, sDifficulty); /* (the unlocks' starts: rogue_meta.h) */
    begin();
    printf("[rogue] run from %s: seed %u, %d floors, difficulty %d (level %d, HP %d, FP %d, BP %d)\n", sReturnMap,
           sSeed, sFloors, sDifficulty, pouchGetPtr()->level, pouchGetPtr()->maximumHP, pouchGetPtr()->maximumFP,
           pouchGetPtr()->maximumBP);
    fflush(stdout);
    keepRun(1);
    goToFloor(1);
}

static void continueNow(void) {
    RogueSave* s = (RogueSave*)calloc(1, sizeof(RogueSave));
    int i;
    if (s == NULL || !rogueSaveRead(s)) {
        free(s);
        return;
    }
    sSeed = s->seed;
    sDifficulty = s->difficulty;
    sFloors = s->floors;
    sPickCount = s->pickCount;
    memcpy(sPicks, s->picks, sizeof(sPicks));
    sMsBefore = s->ms;
    lend();
    *pouchGetPtr() = s->pouch;
    rogueMetaResume(&s->meta); /* (rogue_meta.h) */
    for (i = 1; i <= 7; i++) {
        if (partyChkJoin((PartyId)i)) {
            marioPartyEntry((PartyId)i); /* (the first partner of the run's out) */
            break;
        }
    }
    begin();
    printf("[rogue] run continued from %s: seed %u, floor %d of %d, difficulty %d\n", sReturnMap, sSeed, s->next,
           sFloors, sDifficulty);
    fflush(stdout);
    goToFloor(s->next);
    free(s);
}

static void restore(int goHome) {
    portDifficultyOverride(0, 0);
    sScaled = 0;
    rogueMetaRestore(); /* (rogue_meta.h) */
    if (sPouchSaved) {
        *pouchGetPtr() = sSavedPouch;
        portStatusWinSnap(); /* (the file's pouch shown as it is, never counted down from the mode's and blinked) */
        sPouchSaved = 0;
        printf("[rogue] the file's pouch back: level %d, HP %d/%d\n", pouchGetPtr()->level, pouchGetPtr()->currentHP,
               pouchGetPtr()->maximumHP);
        fflush(stdout);
    }
    portPm64JoinHold(0);
    if (goHome) {
        marioPartyKill();
        if (sSavedParty > 0) {
            marioPartyEntry((PartyId)sSavedParty); /* (the file's partner out again, as before the run) */
        }
    }
}

/* Back to the title during a run: the run kept as it was after its last floor (Continue the run), the file's pouch
   back in memory (the title loads a file anew anyway) */
static void suspendRun(void) {
    printf("[rogue] the title: the run is kept to continue (floor %d of %d)\n", sFloor, sFloors);
    fflush(stdout);
    rogueDraftClose();
    rogueRouteClose();
    __atomic_store_n(&sActive, 0, __ATOMIC_SEQ_CST);
    restore(0);
}

static void endRun(int result, int goHome) {
    PortRogueRun r;
    if (!portRogueActive()) {
        return;
    }
    memset(&r, 0, sizeof(r));
    r.day = portLocalDay(); /* (the player's date, for Your runs: the UTC day read as tomorrow in the evening) */
    r.seed = sSeed;
    r.difficulty = sDifficulty;
    r.floors = sFloors;
    r.reached = sFloor < 1 ? 1 : sFloor;
    r.result = result;
    r.ms = portRogueElapsed();
    if (sFloor >= 1 && sFloor <= ROGUE_MAX_FLOORS && sFloorAt > 0) {
        sSplit[sFloor] = r.ms - sFloorAt; /* (the last floor: its own time) */
    }
    r.level = pouchGetPtr()->level;
    r.picks = sPickCount;
    snprintf(r.cause, sizeof(r.cause), "%s", result == ROGUE_LOST ? sCause : "");
    printf("[rogue] run over: %s on floor %d of %d, %llu ms, level %d, %d picks%s%s\n",
           result == ROGUE_WON ? "won" : result == ROGUE_LOST ? "lost" : "left", r.reached, sFloors, r.ms, r.level,
           sPickCount, r.cause[0] ? ", by " : "", r.cause);
    fflush(stdout);
    rogueHistoryWrite(&r, result == ROGUE_LOST ? sCauseTag : "", sPicks, sPickCount);
    rogueMetaEnded(result, r.reached, sFloors, sDifficulty); /* (the profile's medals: rogue_meta.h) */
    rogueSaveRemove();
    __atomic_store_n(&sKept, 0, __ATOMIC_SEQ_CST);
    rogueDraftClose();
    rogueRouteClose();
    sLastSeed = sSeed;
    sLastDifficulty = sDifficulty;
    sLastFloors = sFloors;
    sResult = result;
    sResultFloor = r.reached;
    sResultMs = r.ms;
    snprintf(sResultCause, sizeof(sResultCause), "%s", r.cause);
    sResultCount++;
    if (result == ROGUE_LOST) {
        __atomic_store_n(&sLostOver, 1, __ATOMIC_SEQ_CST);
    }
    __atomic_store_n(&sActive, 0, __ATOMIC_SEQ_CST);
    restore(goHome);
    if (goHome && gp != NULL) {
        sReturnAsked = 1;
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
    }
    rogueEndAsk(); /* (the results screen, once Mario is back in the field: rogue_end_aurora.c) */
}

/* --- the floors' script --- */

USER_FUNC(evt_rogue_opening);
USER_FUNC(evt_rogue_wait_route);
USER_FUNC(evt_rogue_floor);
USER_FUNC(evt_rogue_foe);
USER_FUNC(evt_rogue_battle_end);
USER_FUNC(evt_rogue_wait_pick);
USER_FUNC(evt_rogue_next);
USER_FUNC(evt_rogue_net_guest); /* (rogue_net_aurora.c) */

static EVT_BEGIN(rogue_floor_evt)
    WAIT_FRAMES(20)
    /* the tour map first when a sitting begins (a new run's first floor, a run continued): to look, then go on */
    CALL(evt_rogue_opening, LW(0))
    IF_INT_EQUAL(LW(0), 1)
        CALL(evt_mario_key_onoff, 0)
        CALL(evt_rogue_wait_route)
        CALL(evt_mario_key_onoff, 1)
    END_IF
    CALL(evt_rogue_floor, LW(0), LW(1))
    IF_INT_EQUAL(LW(0), -1)
        /* an online co-op guest: the host's battle comes as a shared battle's invitation naming its stand-in */
        CALL(evt_rogue_net_guest, LW(9))
        IF_INT_EQUAL(LW(9), 1)
            CALL(evt_npc_entry, STRING("rogue_foe"), STRING("c_kuribo"))
            CALL(evt_npc_flag_onoff, 1, STRING("rogue_foe"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
            CALL(evt_npc_set_position, STRING("rogue_foe"), 0, -1000, 0)
        END_IF
        RETURN
    END_IF
    IF_INT_EQUAL(LW(0), 0)
        CALL(evt_npc_entry, STRING("rogue_foe"), STRING("c_kuribo"))
        CALL(evt_npc_flag_onoff, 1, STRING("rogue_foe"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
        CALL(evt_npc_set_position, STRING("rogue_foe"), 0, -1000, 0)
        CALL(evt_npc_set_battle_info, STRING("rogue_foe"), LW(1))
        CALL(evt_rogue_foe)
        CALL(evt_npc_battle_start, STRING("rogue_foe"))
        CALL(evt_npc_wait_battle_end)
        CALL(evt_npc_get_battle_result, LW(2))
        CALL(evt_rogue_battle_end, LW(2), LW(3))
        IF_INT_EQUAL(LW(3), 0)
            RETURN
        END_IF
    END_IF
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_rogue_wait_pick)
    CALL(evt_mario_key_onoff, 1)
    CALL(evt_rogue_next)
    RETURN
EVT_END()

static EVT_BEGIN(rogue_floor_init)
    CALL(evt_snd_bgmon, PSND_FADE_OUT, STRING("BGM_STG0_100DN1"))
    SPAWN_EVENT(rogue_floor_evt)
    RETURN
EVT_END()


static const char* floorMap(void) {
    return sFloor >= 1 && sFloor <= sFloors && sPlan[sFloor].kind == ROGUE_AREA ? rogueAreaBossMap(sFloor)
           : sFloor >= 1 && sFloor <= sFloors                                     ? sPlan[sFloor].map
                                                                                  : NULL;
}

/* out: 1 when the tour map is up for a sitting's first floor (waited on as a pick) */
USER_FUNC(evt_rogue_opening) {
    const char* map = floorMap();
    (void)isFirstCall;
    evtSetValue(event, event->args[0], 0);
    if (!portRogueActive() || map == NULL || strcmp(gp->currentMapName, map) != 0 || sOpened) {
        return EVT_RETURN_DONE;
    }
    if (sPlan[sFloor].kind == ROGUE_AREA) {
        /* (a sitting begun on an area floor starts in its first room, which has no opening: the floor's map is
           the boss's room, and the map came up there, in front of the boss, waiting for A) */
        sOpened = 1;
        return EVT_RETURN_DONE;
    }
    sOpened = 1;
    rogueRouteOpen(sFloor);
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

/* waits while the tour map is up (a sitting's first look) */
USER_FUNC(evt_rogue_wait_route) {
    (void)event;
    (void)isFirstCall;
    return portRogueActive() && rogueRouteUp() ? EVT_RETURN_BLOCK : EVT_RETURN_DONE;
}

/* out: -1 not a run's floor; 0 a battle (and its entry); 1 a window up (an inn, a chest, a shop, an event) */
USER_FUNC(evt_rogue_floor) {
    /* (R3: an area floor's battle here is its boss's, in the boss's room) */
    const char* map = floorMap();
    (void)isFirstCall;
    if (!portRogueActive() || map == NULL || strcmp(gp->currentMapName, map) != 0) {
        evtSetValue(event, event->args[0], -1);
        return EVT_RETURN_DONE;
    }
    if (rogueMetaFloorOpen(sFloor)) { /* a shop or an event: its window, waited on as the draft (rogue_meta.h) */
        evtSetValue(event, event->args[0], 1);
        return EVT_RETURN_DONE;
    }
    if (sPlan[sFloor].kind == ROGUE_REST) {
        /* a Toad inn: stay the night (HP, FP and the partners full) or train (a pick of partners and upgrades) */
        printf("[rogue] floor %d: a Toad inn\n", sFloor);
        fflush(stdout);
        rogueShopOpen(sSeed, sFloor, ROGUE_EVENT, EVENT_INN);
        evtSetValue(event, event->args[0], 1);
        return EVT_RETURN_DONE;
    }
    if (sPlan[sFloor].kind == ROGUE_TREASURE) {
        /* a treasure chest: a pick of three badges, a tier up */
        printf("[rogue] floor %d: a treasure chest\n", sFloor);
        fflush(stdout);
        rogueDraftMode(DRAFT_BADGES, 1);
        rogueDraftOpen(sSeed, sFloor, sFloors, sDifficulty, 0);
        evtSetValue(event, event->args[0], 1);
        return EVT_RETURN_DONE;
    }
    evtSetValue(event, event->args[0], 0);
    evtSetValue(event, event->args[1], sPlan[sFloor].battle);
    return EVT_RETURN_DONE;
}

/* the battle's first enemy, kept as what ended the run if it is lost (its name in the game's text, as UTF-8) */
USER_FUNC(evt_rogue_foe) {
    NpcEntry* npc = npcNameToPtr_NoAssert("rogue_foe");
    const BattleGroupSetup* g = npc != NULL ? npc->battleInfo.groupSetup : NULL;
    int i;
    (void)event;
    (void)isFirstCall;
    sCauseTag[0] = sCause[0] = '\0';
    rogueMetaBattleArm(npc); /* (a revive held: rogue_meta.h) */
    for (i = 0; g != NULL && i < g->numEnemies; i++) {
        const BattleUnitSetup* u = &g->enemyData[i];
        if (u->unitKindParams != NULL && u->alliance == 1 && u->unitKindParams->name != NULL) {
            snprintf(sCauseTag, sizeof(sCauseTag), "%s", u->unitKindParams->name);
            portTextFromGame(msgSearch(sCauseTag), sCause, sizeof(sCause));
            break;
        }
    }
    printf("[rogue] floor %d: battle %d, %s\n", sFloor, sPlan[sFloor].battle, sCause[0] ? sCause : "?");
    printf("[rogue] floor %d: partner out %d\n", sFloor, (int)marioGetParty()); /* (the battle's partner: 0 none) */
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* in: the battle's result (1 won, 3 lost, 4 fled); out: 1 when the draft follows */
USER_FUNC(evt_rogue_battle_end) {
    const s32 result = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    evtSetValue(event, event->args[1], 0);
    if (!portRogueActive() || __atomic_load_n(&sStopAsked, __ATOMIC_SEQ_CST)) {
        return EVT_RETURN_DONE; /* (a Leave: the frame ends the run in the field) */
    }
    printf("[rogue] floor %d: battle over (%d)\n", sFloor, (int)result);
    fflush(stdout);
    if (result == 1) {
        rogueMetaBattleWon(sFloor, sPlan[sFloor].kind); /* (the run's coins: rogue_meta.h) */
    }
    if (result == 4 || (result == 3 && rogueMetaRevive(sFloor))) {
        goToFloor(sFloor); /* fled (or a revive taken): the floor again */
    } else if (result == 3) {
        if (!seqCheckSeq() && seqGetSeq() == SEQ_GAME) {
            endRun(ROGUE_LOST, 1); /* (a fight that may be lost: no Game Over, but the run is over) */
        } /* (else the Game Over on its way: the frame ends the run there) */
    } else if (sFloor >= sFloors) {
        endRun(ROGUE_WON, 1);
    } else {
        /* (a tough fight's pick a tier up; encore 8: no partner promised in the run's first pick) */
        rogueDraftMode(DRAFT_ANY, sPlan[sFloor].kind == ROGUE_ELITE);
        rogueDraftOpen(sSeed, sFloor, sFloors, sDifficulty, sPickCount == 0 && rogueEncore() < 8);
        evtSetValue(event, event->args[1], 1);
    }
    return EVT_RETURN_DONE;
}

/* waits for the draft's pick (and a window it opens: an inn's training), keeps it, then the tour map's next stop;
   then keeps the run */
USER_FUNC(evt_rogue_wait_pick) {
    RoguePick p;
    (void)event;
    (void)isFirstCall;
    if (rogueDraftTaken(&p) && sPickCount < ROGUE_MAX_PICKS) {
        sPicks[sPickCount++] = p;
    }
    if (portRogueActive() && (rogueDraftUp() || rogueMetaUp() || rogueRouteUp())) {
        return EVT_RETURN_BLOCK;
    }
    if (portRogueActive() && sFloor < sFloors && !rogueRouteChosen(sFloor + 1) &&
        !__atomic_load_n(&sStopAsked, __ATOMIC_SEQ_CST)) {
        rogueRouteOpen(sFloor + 1); /* (the next stop: the map waited on as a pick) */
        return EVT_RETURN_BLOCK;
    }
    if (portRogueActive() && sFloor < sFloors && rogueRouteChosen(sFloor + 1)) {
        keepRun(sFloor + 1);
    }
    return EVT_RETURN_DONE;
}

int portRogueWindowUp(void) {
    /* (the Pit of 1000's rests and bosses offer the same pick of three: pit1000_aurora.c) */
    return (portRogueActive() && (rogueDraftUp() || rogueMetaUp() || rogueRouteUp())) || portRogueEndUp() ||
           (portPit1000Active() && rogueDraftUp());
}

int portRogueWindowKind(void) {
    int kind = 0;
    if (rogueDraftUp() && (portRogueActive() || portPit1000Active())) {
        kind = 1;
    } else if (portRogueActive() && rogueMetaUp()) {
        kind = 2;
    } else if (portRogueActive() && rogueRouteUp()) {
        kind = 3;
    } else if (portRogueEndUp()) {
        kind = 4;
    }
    return kind == 0 ? 0 : kind * 100 + sFloor;
}

int portRogueWindowChoiceAt(int choice, float* gx, float* gy) {
    if (rogueDraftUp() && (portRogueActive() || portPit1000Active())) {
        return rogueDraftChoiceAt(choice, gx, gy);
    }
    if (portRogueActive() && rogueMetaUp()) {
        return rogueShopChoiceAt(choice, gx, gy);
    }
    if (portRogueActive() && rogueRouteUp()) {
        return rogueRouteChoiceAt(choice, gx, gy);
    }
    return 0;
}

USER_FUNC(evt_rogue_next) {
    (void)event;
    (void)isFirstCall;
    if (portRogueActive() && !__atomic_load_n(&sStopAsked, __ATOMIC_SEQ_CST)) {
        if (sFloor >= sFloors) {
            endRun(ROGUE_WON, 1); /* (a rest as the last floor: never planned, but safe) */
        } else {
            goToFloor(sFloor + 1);
        }
    }
    return EVT_RETURN_DONE;
}

/* --- starts and stops (the page's thread: done on the game's frame) --- */

static const char* refusal(void) {
    const char* why;
    if (!portLabOn("rogue")) { /* (a Lab switched off: port/include/port/labs.h) */
        return "Roguelike mode is in Labs: switch it on there first.";
    }
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle) {
        return "Start it in the field, with a file loaded.";
    }
    if ((why = rogueNetRefusal()) != NULL) {
        return why; /* (online: the run together's rules; a replay: only a leaderboard's: rogue_net_aurora.c) */
    }
    if (portRogueActive()) {
        return "A run is under way.";
    }
    if ((why = portModeStartRefusal()) != NULL) {
        return why;
    }
    return NULL;
}

int portRogueStartAgain(int sameSeed, const char** why) {
    if (sLastFloors <= 0) {
        *why = "No run yet.";
        return 0;
    }
    if (!portRogueStart(why)) {
        return 0;
    }
    __atomic_store_n(&sAgain, sameSeed ? 1 : 2, __ATOMIC_SEQ_CST);
    return 1;
}

unsigned long long rogueFloorSplit(int floor) {
    return floor >= 1 && floor <= ROGUE_MAX_FLOORS ? sSplit[floor] : 0;
}

int portRogueRunPicks(void) {
    return sPickCount;
}

int portRogueStart(const char** why) {
    if ((*why = refusal()) != NULL) {
        return 0;
    }
    __atomic_store_n(&sStartAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

int portRogueCanContinue(void) {
    return !portRogueActive() && __atomic_load_n(&sKept, __ATOMIC_SEQ_CST) > 0;
}

int portRogueContinue(const char** why) {
    if ((*why = refusal()) != NULL) {
        return 0;
    }
    if (!portRogueCanContinue()) {
        *why = "No run is kept to continue.";
        return 0;
    }
    __atomic_store_n(&sContinueAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

void portRogueStop(void) {
    if (portRogueActive()) {
        __atomic_store_n(&sStopAsked, 1, __ATOMIC_SEQ_CST);
    }
}

/* --- each frame --- */

static int fieldFree(void) {
    return seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq() &&
           marioStGetSystemLevel() == 0;
}

/* back in the room the run began in: Mario (and his partner) in his spot once he's free */
static void returnToSpot(void) {
    PartyEntry* party;
    int i;
    if (!sReturnAsked || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp == NULL || gp->inBattle) {
        return;
    }
    if (strcmp(gp->currentMapName, sReturnMap) != 0) {
        if (!runMap(gp->currentMapName)) {
            sReturnAsked = 0; /* (somewhere else: a load, a warp) */
        }
        return;
    }
    if (!marioChkCtrl()) {
        return;
    }
    sReturnAsked = 0;
    marioGetPtr()->position = sReturnPos;
    for (i = 0; i < 2; i++) {
        if ((party = partyGetPtr(i == 0 ? partyCtrlNo : 1)) != NULL) {
            /* (a step to Mario's left, a little back: on his very spot Goombella stood hidden inside him, only her
               ponytail showing, lab_rogue_mouse 09_back, r62_adfix14) */
            party->position = sReturnPos;
            party->position.x -= 30.0f;
            party->position.z -= 10.0f;
        }
    }
    printf("[rogue] back at %.0f %.0f %.0f in %s\n", sReturnPos.x, sReturnPos.y, sReturnPos.z, sReturnMap);
    fflush(stdout);
}

/* tests: $TTYD_ROGUE_TEST=<seed>,<floors>,<difficulty>[,<max HP>] once Mario has been free 700 frames;
   $TTYD_ROGUE_EXIT=<n>: exit n frames after the run ends */
static void testFrame(void) {
    static int sRead, sFree, sAsked, sExitIn = -1, sSeenEnd;
    static const char* sTest;
    static int sExitAfter;
    if (!sRead) {
        const char* e = getenv("TTYD_ROGUE_EXIT");
        sRead = 1;
        sTest = getenv("TTYD_ROGUE_TEST");
        sExitAfter = e != NULL && *e ? atoi(e) : 0;
        if (sTest != NULL && *sTest) {
            int floors = 5, difficulty = ROGUE_NORMAL, hp = 0;
            unsigned seed = 1;
            sscanf(sTest, "%u,%d,%d,%d", &seed, &floors, &difficulty, &hp);
            sTestSeed = seed != 0 ? seed : 1;
            sTestFloors = floors < 1 ? 1 : floors > ROGUE_MAX_FLOORS ? ROGUE_MAX_FLOORS : floors;
            sTestDifficulty = difficulty < 0 || difficulty >= ROGUE_DIFFICULTIES ? ROGUE_NORMAL : difficulty;
            sTestHp = hp;
        } else {
            sTest = NULL;
        }
    }
    if (sTest != NULL && !sAsked) {
        sFree = fieldFree() && marioChkKey() ? sFree + 1 : 0;
        if (sFree >= 700) {
            const char* why = NULL;
            sAsked = 1;
            if (!portRogueStart(&why)) {
                printf("[rogue] test start refused: %s\n", why);
                fflush(stdout);
            }
        }
    }
    if (sExitAfter > 0 && sResultCount > sSeenEnd) {
        sSeenEnd = sResultCount;
        sExitIn = sExitAfter;
    }
    if (sExitIn >= 0 && sExitIn-- == 0) {
        printf("[rogue] test done\n");
        fflush(stdout);
        portTestExit(0);
    }
}

static void frameHook(void) {
    const SequenceType seq = seqGetSeq();
    static int sFilesRead;
    if (!sFilesRead) {
        /* the history and the run kept, read once on the game's first frame (the user folder known by then) */
        RogueSave* s = (RogueSave*)calloc(1, sizeof(RogueSave));
        sFilesRead = 1;
        (void)portRogueHistoryCount();
        __atomic_store_n(&sKept, s != NULL && rogueSaveRead(s), __ATOMIC_SEQ_CST);
        free(s);
    }
    testFrame();
    returnToSpot();
    if (seq != SEQ_GAME_OVER) {
        __atomic_store_n(&sLostOver, 0, __ATOMIC_SEQ_CST); /* (the lost run's Game Over is over) */
    }
    if (!portRogueActive()) {
        __atomic_store_n(&sStopAsked, 0, __ATOMIC_SEQ_CST);
        if (fieldFree()) {
            if (__atomic_exchange_n(&sStartAsked, 0, __ATOMIC_SEQ_CST)) {
                __atomic_store_n(&sContinueAsked, 0, __ATOMIC_SEQ_CST);
                if (refusal() == NULL) {
                    startNow();
                }
            } else if (__atomic_exchange_n(&sContinueAsked, 0, __ATOMIC_SEQ_CST) && refusal() == NULL) {
                continueNow();
            }
        }
        return;
    }
    if (seq == SEQ_GAME_OVER) {
        /* the Game Over ends the run (no Retry on Game Over during one: portRogueNoRetry); the file's pouch back,
           as the game then loads the file or goes to the title */
        endRun(ROGUE_LOST, 0);
        return;
    }
    if (seq == SEQ_TITLE) {
        suspendRun();
        return;
    }
    if (seq != SEQ_GAME || gp == NULL || gp->inBattle || seqCheckSeq()) {
        return;
    }
    if (__atomic_exchange_n(&sStopAsked, 0, __ATOMIC_SEQ_CST)) {
        endRun(ROGUE_LEFT, 1);
        return;
    }
    if (!runMap(gp->currentMapName)) {
        endRun(ROGUE_LEFT, 0); /* (out of the run some other way: a warp) */
        return;
    }
    rogueDraftFrame();
    rogueMetaFrame(); /* (a shop's or an event's window: rogue_meta.h) */
    rogueRouteFrame(); /* (the tour map) */
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portRogueInit(void) {
    int i;
    for (i = 0; i < 7; i++) {
        portModsAddHostMap(kPit[i].map, rogue_floor_init, kPit[i].files);
    }
    for (i = 0; i < BOSSES; i++) {
        if (strncmp(kBosses[i].where.map, "jon", 3) != 0) {
            portModsAddHostMap(kBosses[i].where.map, rogue_floor_init, kBosses[i].where.files);
        }
        if (kBosses[i].where.text != NULL) {
            portModsSetHostMapText(kBosses[i].where.map, kBosses[i].where.text);
        }
    }
    rogueAreasInit(); /* (R3) */
    sSetDifficulty = portSettingsDeclare("rogue_difficulty", ROGUE_NORMAL, 0, ROGUE_DIFFICULTIES - 1);
    sSetFloors = portSettingsDeclare("rogue_floors", 1, 0, ROGUE_FLOOR_CHOICES - 1);
    sSetSeed = portSettingsDeclare("rogue_seed", 0, 0, 99999);
    rogueSaveInit();
    rogueNetInit();
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    rogueMetaInit(); /* (R5-R7, R12: rogue_meta.h) */
}

/* --- the later pieces' (rogue_meta.h): a floor's kind, and a floor made a shop or an event on its rest room --- */

int rogueFloorBaseKindAt(int floor) {
    return floor >= 1 && floor <= sFloors ? sBaseKind[floor] : -1;
}

int rogueFloorKindAt(int floor) {
    return floor >= 1 && floor <= sFloors ? sPlan[floor].kind : -1;
}

void rogueFloorSetKind(int floor, int kind) {
    int i;
    if (floor < 1 || floor > sFloors || sPlan[floor].kind != ROGUE_BATTLE || kind == ROGUE_BATTLE) {
        return;
    }
    if (kind == ROGUE_ELITE) {
        rogueFloorMakeElite(floor);
        return;
    }
    for (i = 0; i < 3; i++) {
        if (sPlan[floor].map == kPit[i].map) {
            sPlan[floor].map = kPit[3 + i].map; /* (the Pit's rest room of its depth) */
        }
    }
    sPlan[floor].kind = kind;
    sPlan[floor].battle = -1;
    sPlan[floor].name = kind == ROGUE_SHOP       ? "shop"
                        : kind == ROGUE_REST     ? "inn"
                        : kind == ROGUE_TREASURE ? "treasure"
                                                 : "event";
}

void rogueFloorMakeElite(int floor) {
    PortSeedRand r;
    int s;
    if (floor < 1 || floor > sFloors || sPlan[floor].kind != ROGUE_BATTLE) {
        return;
    }
    portSeedRandInit(&r, sSeed ^ ((unsigned)floor * 0x2545F491u) ^ 0xE1u);
    s = pitSet(floor, sDifficulty) + 2;
    s = s > 9 ? 9 : s;
    sPlan[floor].kind = ROGUE_ELITE;
    sPlan[floor].battle = 1 + 5 * s + (int)portSeedRandNext(&r, 5);
    sPlan[floor].name = "tough";
}
