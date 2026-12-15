/* The Pit of 1000 (port/include/port/pit1000.h, docs/PIT_OF_1000.md): an endless-style Pit down to floor 1000.
 *
 * Each floor is a map of the run's own (portModsAddHostMap, as the modes' maps): the Pit's rooms (jon_p0-jon_p6, the
 * files of jon_00-jon_06: the Pit's REL and its battle table) and one map per story area (tik_p0 reads tik_02...:
 * the area's REL and its battle table). The map's only script starts the floor's battle with a hidden stand-in NPC,
 * as the other modes do.
 *
 *   floors 1-99      the Pit of 100 Trials' own sets, deeper by tens, on its rooms (the player's difficulty)
 *   past floor 100   a set drawn from every area's ordinary fights (and the Pit's), scaled by the depth
 *                    (pit1000_rules_aurora.c); Paper Mario 64's foes by the modes' mix (pm64_media_aurora.c)
 *   every 10th       a rest (HP and FP full, the pick of one of three: rogue_draft_aurora.c), then the run kept
 *   every 50th       a boss (the story's, deeper ones deeper; Bonetail on 100 and 1000; Boss Rush 2.0's remixes
 *                    through portPit1000RemixBoss), then the pick and the run kept
 *   every 100th      a new rule joins, shown on a card before the floor's boss (pit1000_rules_aurora.c)
 *
 * Mario plays as the file has him (level, badges, items, partners, gear) on a lent copy of its pouch: the story file
 * is never saved during a run and has its own pouch back when the run is left or over, so a run can be continued on
 * any file and nothing it earns or spends reaches the story. The floors come from the run's seed (PortSeedRand,
 * never the game's random numbers), floor by floor. Not online; in a replay only as a leaderboard's run. */
#include "pit1000_internal.h"
#include "rogue_internal.h" /* (the pick of one of three, as the roguelike's) */
#include "port/hud.h"
#include "port/achievements.h"
#include "port/boards.h"
#include "port/date_seed.h"
#include "port/hook_list.h"
#include "port/results.h"
#include "port/mod_host.h"
#include "port/mode_lending.h"
#include "port/modes.h"
#include "port/mods.h"
#include "port/platform.h"
#include "port/playbill.h"
#include "port/playmodes.h"
#include "port/pm64.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "battle/battle_unit.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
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

/* --- the maps --- */

typedef struct PitMap {
    const char* map;   /* the run's (its area's three letters first) */
    const char* files; /* the room whose ground it reads */
    const char* text;  /* the room whose text a boss speaks from, or NULL */
} PitMap;

/* the Pit's rooms: 0-2 its floors (1-49, 50-79, 80-99), 3-5 its rest floors, 6 Bonetail's */
static const PitMap kPit[7] = {
    {"jon_p0", "jon_00", NULL}, {"jon_p1", "jon_01", NULL}, {"jon_p2", "jon_02", NULL}, {"jon_p3", "jon_03", NULL},
    {"jon_p4", "jon_04", NULL}, {"jon_p5", "jon_05", NULL}, {"jon_p6", "jon_06", NULL},
};

/* A span of an area's battle table (btlsetup_<area>_tbl) */
typedef struct Span {
    short first, last;
} Span;

/* The story's areas past floor 100: a map reading one of the area's rooms (its REL and battle table), the depth its
   sets stand for (0..9, the Pit's deepest 9) and its ordinary fights: no bosses, scripted or tutorial fights, test
   entries, Iron Clefts or the fake Mario (decomp: rels/<area>/src/data/battle/battle_database_<area>.c). The Pit's
   own sets are one area among them. */
typedef struct PitArea {
    PitMap where;
    int chapter;
    Span spans[3];
} PitArea;

#define PIT_AREA_JON 0
static const PitArea kAreas[] = {
    {{"jon_p0", "jon_00", NULL}, -1, {{1, 50}}}, /* (the Pit's: its room and chapter by the set) */
    {{"tik_p0", "tik_02", NULL}, 2, {{5, 28}}},
    {{"hei_p0", "hei_10", NULL}, 1, {{4, 18}, {20, 26}}},
    {{"gon_p0", "gon_11", NULL}, 1, {{3, 19}}},
    {{"win_p0", "win_00", NULL}, 2, {{1, 3}, {5, 7}}},
    {{"mri_p0", "mri_20", "mri_01"}, 2, {{4, 19}}},
    {{"tou_p0", "tou_03", NULL}, 3, {{1, 9}, {11, 15}, {17, 21}}},
    {{"jin_p0", "jin_04", NULL}, 4, {{7, 24}}},
    {{"gra_p0", "gra_00", NULL}, 4, {{4, 12}}},
    {{"dou_p0", "dou_00", NULL}, 5, {{3, 26}}},
    {{"muj_p0", "muj_12", NULL}, 5, {{6, 14}}},
    {{"eki_p0", "eki_02", NULL}, 6, {{3, 18}}},
    {{"bom_p0", "bom_03", NULL}, 6, {{1, 6}}},
    {{"moo_p0", "moo_01", NULL}, 7, {{1, 15}}},
    {{"aji_p0", "aji_00", "aji_14"}, 7, {{6, 22}}},
    {{"las_p0", "las_26", NULL}, 8, {{7, 7}, {9, 12}, {18, 59}}},
};
#define AREAS ((int)(sizeof(kAreas) / sizeof(kAreas[0])))

/* The bosses (each area's btlsetup_<area>_tbl entry, as the boss rush fights them) and the depth each stands for */
typedef struct PitBoss {
    const char* map;
    int battle;
    int chapter;
    const char* name; /* the log's */
} PitBoss;
static const PitBoss kBosses[] = {
    {"tik_p0", 3, 0, "Blooper"},
    {"hei_p0", 19, 1, "Gold Fuzzy"},
    {"gon_p0", 20, 1, "Hooktail"},
    {"win_p0", 4, 2, "the Shadow Sirens"},
    {"mri_p0", 20, 2, "Magnus von Grapple"},
    {"tou_p0", 23, 3, "Macho Grubba"},
    {"jin_p0", 5, 4, "Doopliss"},
    {"muj_p0", 4, 5, "Cortez"},
    {"rsh_p0", 1, 6, "Smorg"},
    {"aji_p0", 5, 7, "Magnus von Grapple 2.0"},
    {"las_p0", 14, 8, "Gloomtail"},
    {"jon_p6", 51, 9, "Bonetail"}, /* (btlsetup_jon_tbl's last: after the ten sets of five) */
};
#define BOSSES ((int)(sizeof(kBosses) / sizeof(kBosses[0])))
#define BONETAIL (BOSSES - 1)
static const PitMap kSmorg = {"rsh_p0", "rsh_06_a", NULL}; /* (an area with no fights of its own past 100) */

/* Boss Rush 2.0's remixed bosses' maps (portPit1000AddBossMap) */
#define EXTRA_MAPS 16
static const char* sExtraMaps[EXTRA_MAPS];
static int sExtraCount;

/* --- the plan: each floor from the seed and the floor alone --- */

typedef struct PitFloor {
    int kind;        /* PIT1000_* */
    const char* map; /* the run's map */
    int battle;      /* the battle table's entry (a rest: -1) */
    int chapter;     /* the depth its enemies stand for (0..9) */
    const char* name;
} PitFloor;

static int pitRoom(int set) {
    return set < 5 ? 0 : set < 8 ? 1 : 2;
}

/* a boss for boss floor f (a multiple of 50) */
static void planBoss(PortSeedRand* r, unsigned seed, int f, PitFloor* p) {
    const PitBoss* b = &kBosses[BONETAIL];
    p->kind = PIT1000_BOSS;
    if (f != 100 && f != PIT1000_FLOORS &&
        portPit1000RemixBoss(f, seed, &p->map, &p->battle, &p->name, &p->chapter) && p->map != NULL) {
        return; /* (Boss Rush 2.0's remix: its own map and battle) */
    }
    if (f != 100 && f != PIT1000_FLOORS) {
        /* the depth the floor stands for: 50 the first chapters', then a chapter deeper each 100 floors, a chapter
           either side of it */
        const int c = f < 100 ? 1 : (1 + (f - 100) / 100 > 8 ? 8 : 1 + (f - 100) / 100);
        int n = 0, i, k;
        for (i = 0; i < BONETAIL; i++) {
            n += kBosses[i].chapter >= c - 1 && kBosses[i].chapter <= c + 1;
        }
        k = (int)portSeedRandNext(r, (unsigned)n);
        for (i = 0; i < BONETAIL; i++) {
            if (kBosses[i].chapter >= c - 1 && kBosses[i].chapter <= c + 1 && k-- == 0) {
                b = &kBosses[i];
                break;
            }
        }
    }
    p->map = b->map;
    p->battle = b->battle;
    p->chapter = b->chapter;
    p->name = b->name;
}

static void plan(unsigned seed, int f, PitFloor* p) {
    PortSeedRand r;
    portSeedRandInit(&r, seed ^ ((unsigned)f * 0x9E3779B1u));
    memset(p, 0, sizeof(*p));
    if (f % 50 == 0) {
        planBoss(&r, seed, f, p);
        return;
    }
    if (f % 10 == 0) {
        p->kind = PIT1000_REST;
        p->map = kPit[f < 50 ? 3 : f < 80 ? 4 : 5].map;
        p->battle = -1;
        p->chapter = (f - 1) / 10 > 9 ? 9 : (f - 1) / 10;
        p->name = "rest";
        return;
    }
    p->kind = PIT1000_BATTLE;
    if (f < 100) {
        /* the Pit of 100 Trials' own: set s on floors 10s+1 to 10s+9 */
        const int s = (f - 1) / 10;
        p->map = kPit[pitRoom(s)].map;
        p->battle = 1 + 5 * s + (int)portSeedRandNext(&r, 5);
        p->chapter = s;
        p->name = "pit";
        return;
    }
    {
        /* past the Pit's ceiling: an area by chance, then one of its fights */
        const PitArea* a = &kAreas[portSeedRandNext(&r, (unsigned)AREAS)];
        int total = 0, k, i;
        for (i = 0; i < 3 && a->spans[i].last > 0; i++) {
            total += a->spans[i].last - a->spans[i].first + 1;
        }
        k = (int)portSeedRandNext(&r, (unsigned)total);
        for (i = 0; i < 3 && a->spans[i].last > 0; i++) {
            const int n = a->spans[i].last - a->spans[i].first + 1;
            if (k < n) {
                p->battle = a->spans[i].first + k;
                break;
            }
            k -= n;
        }
        if (a == &kAreas[PIT_AREA_JON]) {
            const int s = (p->battle - 1) / 5;
            p->map = kPit[pitRoom(s)].map;
            p->chapter = s;
        } else {
            p->map = a->where.map;
            p->chapter = a->chapter;
        }
        p->name = a->where.files;
    }
}

/* --- the run --- */

static int sActive; /* __atomic */
static int sFloor, sStart, sDeepest, sBoard;
static PitFloor sCur;
static unsigned sSeed;
static Uint64 sStartedAt;
static unsigned long long sMsBefore;
static PouchData sSavedPouch;
static int sPouchSaved, sSavedParty;
static unsigned char sFileWorn[8];
static char sReturnMap[16];
static Vec sReturnPos;
static int sReturnAsked;
static char sCause[48];
static int sStartAsked, sContinueAsked, sStopAsked, sBoardAsked; /* __atomic (the settings page's thread) */
static int sResultCount, sResult, sResultFloor;
static unsigned long long sResultMs;
static char sResultCause[48];
static int sKept;      /* __atomic: a run is kept in pit1000_run.bin */
static int sKeptFloor; /* __atomic: its next floor */
static int sLostOver;  /* __atomic: the run was lost and its Game Over is still up (no retry offered from inside it) */
static int sCardFloor; /* the floor whose card was shown (a floor fled and fought again shows none) */
static int sTestStart; /* tests: $TTYD_PIT1000_TEST's floor */
static unsigned sTestSeed;
static int sTestLeaveOn;
static int* sSetSeed;

int portPit1000Active(void) {
    return __atomic_load_n(&sActive, __ATOMIC_SEQ_CST);
}

int portPit1000Floor(void) {
    return portPit1000Active() ? sFloor : 0;
}

int portPit1000FloorKind(void) {
    return portPit1000Active() ? sCur.kind : PIT1000_BATTLE;
}

unsigned portPit1000Seed(void) {
    return sSeed;
}

unsigned long long portPit1000Elapsed(void) {
    return portPit1000Active() ? sMsBefore + (portRunClockMs() - sStartedAt) : 0;
}

void portPit1000Scale(int* hpPercent, int* attackPercent) {
    pit1000ScaleFor(sFloor, sCur.chapter, hpPercent, attackPercent);
}

int portPit1000Result(int* result, int* floor, unsigned long long* ms) {
    *result = sResult;
    *floor = sResultFloor;
    *ms = sResultMs;
    return sResultCount;
}

const char* portPit1000ResultCause(void) {
    return sResultCause;
}

int portPit1000NoRetry(void) {
    /* (the run is over once its Game Over begins, but the retry point is still one from inside it: none offered
       until that Game Over ends) */
    return portPit1000Active() || __atomic_load_n(&sLostOver, __ATOMIC_SEQ_CST);
}

int portPit1000CanContinue(void) {
    return !portPit1000Active() && __atomic_load_n(&sKept, __ATOMIC_SEQ_CST) > 0;
}

int portPit1000KeptFloor(void) {
    return portPit1000CanContinue() ? __atomic_load_n(&sKeptFloor, __ATOMIC_SEQ_CST) : 0;
}

__attribute__((weak)) int portPit1000RemixBoss(int floor, unsigned seed, const char** map, int* battle,
                                               const char** name, int* chapter) {
    (void)floor;
    (void)seed;
    (void)map;
    (void)battle;
    (void)name;
    (void)chapter;
    return 0;
}

static int runMap(const char* map) {
    int i;
    for (i = 0; i < 7; i++) {
        if (strcmp(map, kPit[i].map) == 0) {
            return 1;
        }
    }
    for (i = 0; i < AREAS; i++) {
        if (strcmp(map, kAreas[i].where.map) == 0) {
            return 1;
        }
    }
    for (i = 0; i < sExtraCount; i++) {
        if (strcmp(map, sExtraMaps[i]) == 0) {
            return 1;
        }
    }
    return strcmp(map, kSmorg.map) == 0;
}

int portPit1000Lending(void) {
    int s = 0;
    if (portPit1000Active()) {
        s |= PORT_LEND_POUCH | PORT_LEND_MAP | PORT_LEND_SETTINGS;
    }
    if (sPouchSaved) {
        s |= PORT_LEND_POUCH;
    }
    if (sReturnAsked && gp != NULL && strcmp(gp->currentMapName, sReturnMap) == 0) {
        s |= PORT_LEND_MAP; /* (back in the room, not yet in his spot) */
    }
    return s;
}

static const char* kindName(int kind) {
    return kind == PIT1000_BOSS ? "boss" : kind == PIT1000_REST ? "rest" : "battle";
}

static void goToFloor(int floor) {
    int hp = 0, attack = 0;
    sFloor = floor;
    if (floor > sDeepest) {
        sDeepest = floor;
    }
    if (sStart <= 1) {
        portAchievementCounterMax("pit1000_floor", floor); /* (Deeper Still: a run from the first floor) */
    }
    plan(sSeed, floor, &sCur);
    pit1000RulesApply(floor, sCur.chapter);
    pit1000ScaleFor(floor, sCur.chapter, &hp, &attack);
    printf("[pit1000] floor %d: %s (%s, battle %d, chapter %d, HP %d%%, attack %d%%, %d rules)\n", floor,
           kindName(sCur.kind), sCur.name, sCur.battle, sCur.chapter, hp > 0 ? hp : 100, attack > 0 ? attack : 100,
           portPit1000RulesAt(floor));
    fflush(stdout);
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sCur.map, NULL);
}

static void keepRun(int next) {
    Pit1000Save* s;
    if (sBoard) {
        return; /* (a leaderboard's run is one sitting: never kept to continue) */
    }
    s = (Pit1000Save*)calloc(1, sizeof(Pit1000Save)); /* (a whole pouch: not on the game's stack) */
    if (s == NULL) {
        return;
    }
    s->magic = PIT1000_SAVE_MAGIC;
    s->version = PIT1000_SAVE_VERSION;
    s->size = sizeof(Pit1000Save);
    s->seed = sSeed;
    s->start = sStart;
    s->next = next;
    s->deepest = sDeepest > next ? sDeepest : next;
    s->ms = portPit1000Elapsed();
    portPm64WornGet(s->worn);
    s->pouch = *pouchGetPtr();
    if (!pit1000SaveWrite(s)) {
        printf("[pit1000] the run couldn't be kept\n");
    } else {
        __atomic_store_n(&sKeptFloor, next, __ATOMIC_SEQ_CST);
        __atomic_store_n(&sKept, 1, __ATOMIC_SEQ_CST);
        printf("[pit1000] run kept: next floor %d\n", next);
    }
    fflush(stdout);
    free(s);
}

/* the file's pouch, partner out and Paper Mario 64 partners kept; the run plays on a copy */
static void lend(void) {
    sSavedPouch = *pouchGetPtr();
    sPouchSaved = 1;
    sSavedParty = marioGetParty(); /* (the partner, 1-7, 0 none; marioGetPartyId is a party slot) */
    portPm64WornGet(sFileWorn);
    portPm64JoinHold(1); /* (a partner the run's pick brings isn't a join of the story's) */
}

static void begin(void) {
    snprintf(sReturnMap, sizeof(sReturnMap), "%s", gp->currentMapName);
    sReturnPos = marioGetPtr()->position;
    sReturnAsked = 0;
    sCause[0] = '\0';
    sCardFloor = 0;
    portRunStatsBegin(); /* the run's battle numbers, for its results screen (port/include/port/results.h) */
    sStartedAt = portRunClockMs();
    __atomic_store_n(&sActive, 1, __ATOMIC_SEQ_CST);
}

static unsigned newSeed(void) {
    const unsigned x = portDateSeedOf((unsigned)SDL_GetTicksNS() ^ portDateSeed());
    return 1u + x % 99999u;
}

/* a run kept to continue, given up for a new one: its history line */
static void giveUpKept(void) {
    Pit1000Save* s = (Pit1000Save*)calloc(1, sizeof(Pit1000Save));
    if (s != NULL && pit1000SaveRead(s)) {
        PortPit1000Run r;
        memset(&r, 0, sizeof(r));
        r.day = portLocalDay(); /* (the player's date, for the history: rogue_aurora.c's endRun) */
        r.seed = s->seed;
        r.start = s->start;
        r.reached = s->deepest;
        r.result = PIT1000_LEFT;
        r.level = s->pouch.level;
        r.ms = s->ms;
        pit1000HistoryWrite(&r);
        pit1000SaveRemove();
        __atomic_store_n(&sKept, 0, __ATOMIC_SEQ_CST);
        printf("[pit1000] the kept run (floor %d) given up for a new one\n", s->next);
        fflush(stdout);
    }
    free(s);
}

static void startNow(int board) {
    const int asked = sSetSeed != NULL ? *sSetSeed : 0;
    sBoard = board;
    sSeed = board ? PIT1000_BOARD_SEED : asked != 0 ? (unsigned)asked : newSeed();
    sStart = 1;
    if (sTestStart > 0) { /* tests: $TTYD_PIT1000_TEST */
        sSeed = sTestSeed;
        sStart = sTestStart;
        sTestStart = 0;
    }
    if (!board) {
        giveUpKept();
    }
    sMsBefore = 0;
    sDeepest = 0;
    lend();
    begin();
    printf("[pit1000] run from %s: seed %u, floor %d%s (level %d, HP %d, FP %d, BP %d)\n", sReturnMap, sSeed, sStart,
           board ? ", for the board" : "", pouchGetPtr()->level, pouchGetPtr()->maximumHP, pouchGetPtr()->maximumFP,
           pouchGetPtr()->maximumBP);
    fflush(stdout);
    keepRun(sStart);
    goToFloor(sStart);
}

static void continueNow(void) {
    Pit1000Save* s = (Pit1000Save*)calloc(1, sizeof(Pit1000Save));
    int i;
    if (s == NULL || !pit1000SaveRead(s)) {
        free(s);
        return;
    }
    sBoard = 0;
    sSeed = s->seed;
    sStart = s->start;
    sDeepest = s->deepest;
    sMsBefore = s->ms;
    lend();
    *pouchGetPtr() = s->pouch;
    portPm64WornSet(s->worn);
    if (marioGetParty() <= 0 || marioGetParty() > 7 || !partyChkJoin((PartyId)marioGetParty())) {
        marioPartyKill();
        for (i = 1; i <= 7; i++) {
            if (partyChkJoin((PartyId)i)) {
                marioPartyEntry((PartyId)i); /* (the run's first partner out) */
                break;
            }
        }
    }
    begin();
    printf("[pit1000] run continued from %s: seed %u, floor %d (deepest %d, level %d)\n", sReturnMap, sSeed, s->next,
           sDeepest, pouchGetPtr()->level);
    fflush(stdout);
    goToFloor(s->next);
    free(s);
}

static void restore(int goHome) {
    pit1000RulesClear();
    pit1000CardClose();
    rogueDraftClose();
    if (sPouchSaved) {
        *pouchGetPtr() = sSavedPouch;
        portStatusWinSnap(); /* (the file's pouch shown as it is, never counted down from the mode's and blinked) */
        sPouchSaved = 0;
        portPm64WornSet(sFileWorn);
        printf("[pit1000] the file's pouch back: level %d, HP %d/%d\n", pouchGetPtr()->level,
               pouchGetPtr()->currentHP, pouchGetPtr()->maximumHP);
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

/* the results screen (port/include/port/results.h): Retry a new run, Next (left and kept) continues it */
static int resultsAct(unsigned action) {
    const char* why = NULL;
    if (action == PORT_RESULTS_RETRY) {
        if (!(sBoard ? portPit1000StartBoard(&why) : portPit1000Start(&why))) {
            printf("[pit1000] retry refused: %s\n", why != NULL ? why : "?");
            fflush(stdout);
        }
        return 1;
    }
    if (action == PORT_RESULTS_NEXT) {
        if (!portPit1000Continue(&why)) {
            printf("[pit1000] continue refused: %s\n", why != NULL ? why : "?");
            fflush(stdout);
        }
        return 1;
    }
    return 0;
}

static void results(int result, int over) {
    char text[64];
    const int reached = sDeepest > sResultFloor ? sDeepest : sResultFloor;
    portResultsBegin(sBoard ? "pit1000.board" : "pit1000", "Pit of 1000",
                     result == PIT1000_WON ? PORT_RESULTS_WON : result == PIT1000_LOST ? PORT_RESULTS_LOST : PORT_RESULTS_LEFT,
                     sStart > 1 ? PORT_RESULTS_NO_RECORDS : 0);
    portResultsSubtitleInts("Floor %d", sResultFloor, 0);
    portResultsTime(sResultMs, result == PIT1000_WON ? PORT_RESULTS_AUTO : 0);
    portResultsStatInt("Deepest floor", reached, PORT_RESULTS_HIGHER);
    portResultsStatInt("Level", pouchGetPtr()->level, PORT_RESULTS_PLAIN);
    portResultsBattleStats(NULL);
    if (result == PIT1000_LOST) {
        snprintf(text, sizeof(text), portTr("Floor %d"), sResultFloor);
        portResultsFell(text, sResultCause[0] != '\0' ? sResultCause : NULL);
    }
    snprintf(text, sizeof(text), "%u", sSeed);
    portResultsCode("Seed", text);
    portResultsActions(PORT_RESULTS_RETRY | (!over ? PORT_RESULTS_NEXT : 0u) | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE,
                       resultsAct);
    if (!over) {
        portResultsNextLabel("Continue");
    }
    portResultsRetryLabel("New run");
    portResultsShow(PORT_RESULTS_IN_FIELD);
}

/* The run over (won, lost), or left (Leave, a warp, the title): left keeps the run from its last save; a board's run
   is never kept, so it ends there */
static void endRun(int result, int goHome) {
    int over = result != PIT1000_LEFT || sBoard;
    if (!portPit1000Active()) {
        return;
    }
    snprintf(sResultCause, sizeof(sResultCause), "%s", result == PIT1000_LOST ? sCause : "");
    sResult = result;
    sResultFloor = sFloor < 1 ? 1 : sFloor;
    sResultMs = portPit1000Elapsed();
    printf("[pit1000] run %s on floor %d, %llu ms, level %d%s%s\n",
           result == PIT1000_WON ? "won" : result == PIT1000_LOST ? "lost" : over ? "over (left)" : "left, kept",
           sResultFloor, sResultMs, pouchGetPtr()->level, sResultCause[0] ? ", by " : "", sResultCause);
    fflush(stdout);
    if (over) {
        PortPit1000Run r;
        memset(&r, 0, sizeof(r));
        r.day = portLocalDay(); /* (the player's date, for the history: rogue_aurora.c's endRun) */
        r.seed = sSeed;
        r.start = sStart;
        r.reached = sDeepest > sResultFloor ? sDeepest : sResultFloor;
        r.result = result;
        r.level = pouchGetPtr()->level;
        r.ms = sResultMs;
        snprintf(r.cause, sizeof(r.cause), "%s", sResultCause);
        pit1000HistoryWrite(&r);
        /* the Playbill (port/playbill.h): a run over is the Pit's run; from the first floor, its depth the Pit's
           goals and ranks (25 floors a rank, as the Pit of 100 Trials), and floor 200 its Superstar */
        portModePlayed(PB_PIT);
        if (sStart <= 1 && result == PIT1000_WON) {
            portAchievementCounterMax("pit1000_won", 1); /* (A Thousand Trials) */
        }
        if (sStart <= 1) {
            if (r.reached >= 50) {
                portModeGoal(PB_PIT, "floor50");
            }
            if (r.reached >= 100) {
                portModeGoal(PB_PIT, "floor100");
            }
            if (r.reached >= 25) {
                portModeRank(PB_PIT, r.reached >= 200 ? 5 : r.reached >= 100 ? 4 : r.reached / 25);
            }
        }
        if (!sBoard) {
            pit1000SaveRemove();
            __atomic_store_n(&sKept, 0, __ATOMIC_SEQ_CST);
        }
    }
    sResultCount++;
    results(result, over); /* (shown once the field is back) */
    if (result == PIT1000_LOST) {
        __atomic_store_n(&sLostOver, 1, __ATOMIC_SEQ_CST);
    }
    __atomic_store_n(&sActive, 0, __ATOMIC_SEQ_CST);
    restore(goHome);
    if (goHome && gp != NULL) {
        sReturnAsked = 1;
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
    }
}

/* --- the floors' script --- */

USER_FUNC(evt_pit1000_card);
USER_FUNC(evt_pit1000_floor);
USER_FUNC(evt_pit1000_foe);
USER_FUNC(evt_pit1000_battle_end);
USER_FUNC(evt_pit1000_wait_pick);
USER_FUNC(evt_pit1000_next);

static EVT_BEGIN(pit1000_floor_evt)
    WAIT_FRAMES(20)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_pit1000_card)
    CALL(evt_mario_key_onoff, 1)
    CALL(evt_pit1000_floor, LW(0), LW(1))
    IF_INT_EQUAL(LW(0), -1)
        RETURN
    END_IF
    IF_INT_EQUAL(LW(0), 0)
        CALL(evt_npc_entry, STRING("pit1000_foe"), STRING("c_kuribo"))
        CALL(evt_npc_flag_onoff, 1, STRING("pit1000_foe"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
        CALL(evt_npc_set_position, STRING("pit1000_foe"), 0, -1000, 0)
        CALL(evt_npc_set_battle_info, STRING("pit1000_foe"), LW(1))
        CALL(evt_pit1000_foe)
        CALL(evt_npc_battle_start, STRING("pit1000_foe"))
        CALL(evt_npc_wait_battle_end)
        CALL(evt_npc_get_battle_result, LW(2))
        CALL(evt_pit1000_battle_end, LW(2), LW(3))
        IF_INT_EQUAL(LW(3), 0)
            RETURN
        END_IF
        IF_INT_EQUAL(LW(3), 2)
            CALL(evt_pit1000_next)
            RETURN
        END_IF
    END_IF
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_pit1000_wait_pick)
    CALL(evt_mario_key_onoff, 1)
    CALL(evt_pit1000_next)
    RETURN
EVT_END()

static EVT_BEGIN(pit1000_floor_init)
    CALL(evt_snd_bgmon, PSND_FADE_OUT, STRING("BGM_STG0_100DN1"))
    SPAWN_EVENT(pit1000_floor_evt)
    RETURN
EVT_END()

static int onFloorMap(void) {
    return portPit1000Active() && sFloor >= 1 && sCur.map != NULL && gp != NULL &&
           strcmp(gp->currentMapName, sCur.map) == 0;
}

/* a floor that brings a rule: its card first, waited on (the field's controls off) */
USER_FUNC(evt_pit1000_card) {
    (void)event;
    if (isFirstCall) {
        if (onFloorMap() && sCardFloor != sFloor && !__atomic_load_n(&sStopAsked, __ATOMIC_SEQ_CST) &&
            pit1000CardOpen(sFloor)) {
            sCardFloor = sFloor;
        }
    }
    return portPit1000Active() && pit1000CardUp() ? EVT_RETURN_BLOCK : EVT_RETURN_DONE;
}

/* out: -1 not a run's floor (or left); 0 a battle (and its entry); 1 a rest (healed, the pick up) */
USER_FUNC(evt_pit1000_floor) {
    (void)isFirstCall;
    if (!onFloorMap() || __atomic_load_n(&sStopAsked, __ATOMIC_SEQ_CST)) {
        evtSetValue(event, event->args[0], -1);
        return EVT_RETURN_DONE;
    }
    if (sTestLeaveOn > 0 && sFloor == sTestLeaveOn) {
        printf("[pit1000] test: leaving on floor %d\n", sFloor);
        fflush(stdout);
        __atomic_store_n(&sStopAsked, 1, __ATOMIC_SEQ_CST);
        evtSetValue(event, event->args[0], -1);
        return EVT_RETURN_DONE;
    }
    if (sCur.kind == PIT1000_REST) {
        PouchData* p = pouchGetPtr();
        int i;
        p->currentHP = p->maximumHP;
        p->currentFP = p->maximumFP;
        for (i = 1; i <= 7; i++) {
            p->partyData[i].currentHP = p->partyData[i].maximumHP;
        }
        printf("[pit1000] floor %d: a rest, HP %d and FP %d\n", sFloor, p->currentHP, p->currentFP);
        fflush(stdout);
        rogueDraftOpen(sSeed ^ 0x1000u, sFloor, PIT1000_FLOORS, ROGUE_NORMAL, 0);
        evtSetValue(event, event->args[0], 1);
        return EVT_RETURN_DONE;
    }
    evtSetValue(event, event->args[0], 0);
    evtSetValue(event, event->args[1], sCur.battle);
    return EVT_RETURN_DONE;
}

/* the battle's first enemy, kept as what ended the run if it is lost; the rules' starting statuses armed */
USER_FUNC(evt_pit1000_foe) {
    NpcEntry* npc = npcNameToPtr_NoAssert("pit1000_foe");
    const BattleGroupSetup* g = npc != NULL ? npc->battleInfo.groupSetup : NULL;
    int i;
    (void)event;
    (void)isFirstCall;
    sCause[0] = '\0';
    for (i = 0; g != NULL && i < g->numEnemies; i++) {
        const BattleUnitSetup* u = &g->enemyData[i];
        if (u->unitKindParams != NULL && u->alliance == 1 && u->unitKindParams->name != NULL) {
            portTextFromGame(msgSearch(u->unitKindParams->name), sCause, sizeof(sCause));
            break;
        }
    }
    pit1000RulesArm();
    printf("[pit1000] floor %d: battle %d, %s\n", sFloor, sCur.battle, sCause[0] ? sCause : "?");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* in: the battle's result (1 won, 3 lost, 4 fled); out: 0 stop, 1 the pick follows, 2 on to the next floor */
USER_FUNC(evt_pit1000_battle_end) {
    const s32 result = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    evtSetValue(event, event->args[1], 0);
    if (!portPit1000Active() || __atomic_load_n(&sStopAsked, __ATOMIC_SEQ_CST)) {
        return EVT_RETURN_DONE; /* (a Leave: the frame ends the run in the field) */
    }
    printf("[pit1000] floor %d: battle over (%d)\n", sFloor, (int)result);
    fflush(stdout);
    if (result == 4) {
        goToFloor(sFloor); /* fled: the floor again */
    } else if (result == 3) {
        if (!seqCheckSeq() && seqGetSeq() == SEQ_GAME) {
            endRun(PIT1000_LOST, 1); /* (a fight that may be lost: no Game Over, but the run is over) */
        } /* (else the Game Over on its way: the frame ends the run there) */
    } else if (sFloor >= PIT1000_FLOORS) {
        endRun(PIT1000_WON, 1);
    } else if (sCur.kind == PIT1000_BOSS) {
        /* a boss beaten: HP and FP full, and the pick of one of three, as a rest */
        PouchData* p = pouchGetPtr();
        p->currentHP = p->maximumHP;
        p->currentFP = p->maximumFP;
        rogueDraftOpen(sSeed ^ 0x1000u, sFloor, PIT1000_FLOORS, ROGUE_NORMAL, 0);
        evtSetValue(event, event->args[1], 1);
    } else {
        evtSetValue(event, event->args[1], 2);
    }
    return EVT_RETURN_DONE;
}

/* waits for the pick, then keeps the run (every 10th floor: the rests and bosses) */
USER_FUNC(evt_pit1000_wait_pick) {
    RoguePick p;
    (void)event;
    (void)isFirstCall;
    if (portPit1000Active() && rogueDraftUp()) {
        return EVT_RETURN_BLOCK;
    }
    if (rogueDraftTaken(&p)) {
        printf("[pit1000] floor %d: picked %d:%d\n", sFloor, p.kind, p.id);
        fflush(stdout);
    }
    if (portPit1000Active() && sFloor % 10 == 0 && sFloor < PIT1000_FLOORS) {
        keepRun(sFloor + 1);
    }
    return EVT_RETURN_DONE;
}

USER_FUNC(evt_pit1000_next) {
    (void)event;
    (void)isFirstCall;
    if (portPit1000Active() && !__atomic_load_n(&sStopAsked, __ATOMIC_SEQ_CST)) {
        if (sFloor >= PIT1000_FLOORS) {
            endRun(PIT1000_WON, 1);
        } else {
            goToFloor(sFloor + 1);
        }
    }
    return EVT_RETURN_DONE;
}

/* --- starts and stops (the page's thread: done on the game's frame) --- */

static int boardArmed(void) {
    const int st = portBoardRunState();
    return portBoardRunBoard() == PORT_BOARD_PIT1000 && (st == PORT_BOARD_RUN_ARMED || st == PORT_BOARD_RUN_RUNNING);
}

static const char* refusal(void) {
    const char* why;
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle) {
        return "Start it in the field, with a file loaded.";
    }
    if ((portReplayActive() && !boardArmed()) || portStateSyncOn()) {
        return "Not during online play or a replay.";
    }
    if (portPit1000Active()) {
        return "A run is under way.";
    }
    if (!portPitCoopUnlocked()) {
        return "The Pit of 100 Trials opens once this file has found it (or after chapter 2).";
    }
    if ((why = portModeStartRefusal()) != NULL) {
        return why;
    }
    return NULL;
}

int portPit1000Start(const char** why) {
    if ((*why = refusal()) != NULL) {
        return 0;
    }
    __atomic_store_n(&sStartAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

int portPit1000StartBoard(const char** why) {
    if ((*why = refusal()) != NULL) {
        return 0;
    }
    __atomic_store_n(&sBoardAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

int portPit1000Continue(const char** why) {
    if ((*why = refusal()) != NULL) {
        return 0;
    }
    if (!portPit1000CanContinue()) {
        *why = "No run is kept to continue.";
        return 0;
    }
    __atomic_store_n(&sContinueAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

void portPit1000Stop(void) {
    if (portPit1000Active()) {
        __atomic_store_n(&sStopAsked, 1, __ATOMIC_SEQ_CST);
    }
}

void portPit1000AddBossMap(const char* map, const char* files, const char* text) {
    if (map == NULL || sExtraCount >= EXTRA_MAPS) {
        return;
    }
    sExtraMaps[sExtraCount++] = map;
    portModsAddHostMap(map, pit1000_floor_init, files);
    if (text != NULL) {
        portModsSetHostMapText(map, text);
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
            party->position = sReturnPos; /* (a step to Mario's left, not inside him: rogue_aurora.c) */
            party->position.x -= 30.0f;
            party->position.z -= 10.0f;
        }
    }
    printf("[pit1000] back at %.0f %.0f %.0f in %s\n", sReturnPos.x, sReturnPos.y, sReturnPos.z, sReturnMap);
    fflush(stdout);
}

/* tests:
 *   $TTYD_PIT1000_TEST=<seed>,<floor>  a run from that floor, once Mario has been free 700 frames
 *   $TTYD_PIT1000_LEAVE_ON=<floor>     each time that floor begins, the run is left (kept)
 *   $TTYD_PIT1000_CONTINUE=<n>         n free frames after the first leave, the kept run continued (once)
 *   $TTYD_PIT1000_EXIT=<n>             exit n frames after the run's last end (the second with a continue) */
static void testFrame(void) {
    static int sRead, sFree, sAsked, sExitIn = -1, sEndsSeen, sContinueAfter, sContinued, sExitAfter;
    static const char* sTest;
    if (!sRead) {
        const char* e;
        sRead = 1;
        sTest = getenv("TTYD_PIT1000_TEST");
        if (sTest != NULL && *sTest) {
            unsigned seed = 1;
            int floor = 1;
            sscanf(sTest, "%u,%d", &seed, &floor);
            sTestSeed = seed != 0 ? seed : 1;
            sTestStart = floor < 1 ? 1 : floor > PIT1000_FLOORS ? PIT1000_FLOORS : floor;
        } else {
            sTest = NULL;
        }
        e = getenv("TTYD_PIT1000_LEAVE_ON");
        sTestLeaveOn = e != NULL && *e ? atoi(e) : 0;
        e = getenv("TTYD_PIT1000_CONTINUE");
        sContinueAfter = e != NULL && *e ? atoi(e) : 0;
        e = getenv("TTYD_PIT1000_EXIT");
        sExitAfter = e != NULL && *e ? atoi(e) : 0;
    }
    if (sTest != NULL && !sAsked) {
        sFree = fieldFree() && marioChkKey() ? sFree + 1 : 0;
        if (sFree >= 700) {
            const char* why = NULL;
            sAsked = 1;
            sFree = 0;
            if (!portPit1000Start(&why)) {
                printf("[pit1000] test start refused: %s\n", why);
                fflush(stdout);
            }
        }
    }
    if (sContinueAfter > 0 && !sContinued && sResultCount >= 1 && !portPit1000Active()) {
        sFree = fieldFree() && marioChkKey() && !sReturnAsked ? sFree + 1 : 0;
        if (sFree >= sContinueAfter) {
            const char* why = NULL;
            sContinued = 1;
            if (!portPit1000Continue(&why)) {
                printf("[pit1000] test continue refused: %s\n", why);
                fflush(stdout);
            }
        }
    }
    if (sExitAfter > 0 && sResultCount > sEndsSeen) {
        sEndsSeen = sResultCount;
        if (sResultCount >= (sContinueAfter > 0 ? 2 : 1)) {
            sExitIn = sExitAfter;
        }
    }
    if (sExitIn >= 0 && sExitIn-- == 0) {
        printf("[pit1000] test done\n");
        fflush(stdout);
        portTestExit(0);
    }
}

static void frameHook(void) {
    const SequenceType seq = seqGetSeq();
    static int sFilesRead;
    if (!sFilesRead) {
        /* the history and the run kept, read once on the game's first frame (the user folder known by then) */
        Pit1000Save* s = (Pit1000Save*)calloc(1, sizeof(Pit1000Save));
        sFilesRead = 1;
        (void)portPit1000HistoryCount();
        if (s != NULL && pit1000SaveRead(s)) {
            __atomic_store_n(&sKeptFloor, s->next, __ATOMIC_SEQ_CST);
            __atomic_store_n(&sKept, 1, __ATOMIC_SEQ_CST);
        }
        free(s);
    }
    testFrame();
    returnToSpot();
    if (seq != SEQ_GAME_OVER) {
        __atomic_store_n(&sLostOver, 0, __ATOMIC_SEQ_CST); /* (the lost run's Game Over is over) */
    }
    if (!portPit1000Active()) {
        __atomic_store_n(&sStopAsked, 0, __ATOMIC_SEQ_CST);
        if (fieldFree()) {
            if (__atomic_exchange_n(&sBoardAsked, 0, __ATOMIC_SEQ_CST)) {
                __atomic_store_n(&sStartAsked, 0, __ATOMIC_SEQ_CST);
                __atomic_store_n(&sContinueAsked, 0, __ATOMIC_SEQ_CST);
                if (refusal() == NULL) {
                    startNow(1);
                }
            } else if (__atomic_exchange_n(&sStartAsked, 0, __ATOMIC_SEQ_CST)) {
                __atomic_store_n(&sContinueAsked, 0, __ATOMIC_SEQ_CST);
                if (refusal() == NULL) {
                    startNow(0);
                }
            } else if (__atomic_exchange_n(&sContinueAsked, 0, __ATOMIC_SEQ_CST) && refusal() == NULL &&
                       portPit1000CanContinue()) {
                continueNow();
            }
        }
        return;
    }
    if (seq == SEQ_GAME_OVER) {
        /* the Game Over ends the run (no Retry on Game Over during one: portPit1000NoRetry); the file's pouch back,
           as the game then loads the file or goes to the title */
        endRun(PIT1000_LOST, 0);
        return;
    }
    if (seq == SEQ_TITLE) {
        endRun(PIT1000_LEFT, 0); /* (kept from its last save, to continue) */
        return;
    }
    if (seq != SEQ_GAME || gp == NULL || gp->inBattle || seqCheckSeq()) {
        return;
    }
    if (__atomic_exchange_n(&sStopAsked, 0, __ATOMIC_SEQ_CST)) {
        endRun(PIT1000_LEFT, 1);
        return;
    }
    if (!runMap(gp->currentMapName)) {
        endRun(PIT1000_LEFT, 0); /* (out of the run some other way: a warp) */
        return;
    }
    rogueDraftFrame();
    pit1000CardFrame();
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portPit1000Init(void) {
    int i;
    for (i = 0; i < 7; i++) {
        portModsAddHostMap(kPit[i].map, pit1000_floor_init, kPit[i].files);
    }
    for (i = 1; i < AREAS; i++) { /* (0: the Pit's, its rooms above) */
        portModsAddHostMap(kAreas[i].where.map, pit1000_floor_init, kAreas[i].where.files);
        if (kAreas[i].where.text != NULL) {
            portModsSetHostMapText(kAreas[i].where.map, kAreas[i].where.text);
        }
    }
    portModsAddHostMap(kSmorg.map, pit1000_floor_init, kSmorg.files);
    sSetSeed = portSettingsDeclare("pit1000_seed", 0, 0, 99999);
    pit1000SaveInit();
    pit1000RulesInit();
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
