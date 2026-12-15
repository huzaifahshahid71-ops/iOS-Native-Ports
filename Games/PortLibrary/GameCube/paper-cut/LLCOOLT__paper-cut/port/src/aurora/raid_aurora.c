/* The raid boss (port/include/port/raid.h, docs/RAID.md): the week's boss,
 * one of the game's own, on a small map of the mode's own in its area (as
 * the boss rush's maps are, modes_aurora.c: the area's REL and its battle
 * table, the boss's own stage, audience and music), its battle started from
 * a hidden stand-in NPC. Mario's side is the boss rush's late-game loadout,
 * lent for the fight (badges as they are); losing or fleeing is allowed,
 * and either way Mario is back in the room he left.
 *
 * The fight, through the game's battle hooks (the host's, as code mods use):
 *   - BtlUnit_Entry: the boss's HP set to the raid's (by the party's size);
 *   - BattleCheckDamage, before: its side's attacks as a changed copy of the
 *     weapon (the game's weapon data is never written): stronger, piercing in
 *     the fury, with the status of the attack its phase borrows; and each
 *     Superguard of a hero (Mario, Luigi, the partner) seen for the fury;
 *   - BattleCalculateDamage, after: the damage on the boss as its phase has
 *     it (the shell's 1, the fury's half, a stagger's 1.5x, a duo move's
 *     double in the last stand), and never past its phase's line while the
 *     phase's condition isn't met, so no hit skips a phase; on Mario's side,
 *     the raid's extra attack.
 * Phases go by the boss's HP (75 %, 50 %, 25 %); each is decided where the
 * damage is, on the game's frame, so online games decide alike. */
#include "port/raid.h"
#include "port/hud.h"
#include "port/date_seed.h"
#include "port/duo.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/moderun.h"
#include "port/modes.h"
#include "port/mods.h"
#include "port/party.h"
#include "port/platform.h" /* portLockstep: the game clock is the session's (online, replays) */
#include "port/players.h"
#include "port/pm64.h"
#include "port/achievements.h"
#include "port/brothers.h"
#include "port/battlex.h"
#include "port/labs.h"
#include "port/hub.h"
#include "port/results.h"
#include "port/ui_kit.h"
#include "port/playbill.h"
#include "port/tr.h"
#include "port/statesync.h"
#include "port/tattles_plus.h"
#include "port/versus.h"
#include "battle/battle.h"
#include "battle/battle_ac.h"
#include "battle/battle_audience.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_unit.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_npc.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "system.h"
#include <dolphin/os.h>

#include <stdio.h>
#include <stdlib.h>

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture */
#include <stdlib.h>
#include <string.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK


/* --- the bosses and what their phases borrow ------------------------------------- */

/* An attack a phase can borrow: the status another boss's attack gives (a
 * chance and turns like its own), or its strength, or its piercing. */
typedef struct RaidBorrow {
    const char* name;
    int status; /* StatusEffectType, or -1 */
    int chance, turns, strength;
    int attack; /* added to each hit */
    int pierce; /* pierces defence */
} RaidBorrow;

static const RaidBorrow kBorrows[] = {
    {"Hooktail's flame", STATUS_BURN, 50, 2, 1, 0, 0},
    {"Gloomtail's poison breath", STATUS_POISON, 60, 3, 1, 0, 0},
    {"Bonetail's sleepy breath", STATUS_SLEEP, 35, 2, 0, 0, 0},
    {"Macho Grubba's Power Lift", -1, 0, 0, 0, 2, 0},
    {"Smorg's miasma", STATUS_DIZZY, 40, 2, 0, 0, 0},
    {"Magnus 2.0's lasers", -1, 0, 0, 0, 0, 1},
    {"Beldam's Ice Blast", STATUS_FREEZE, 30, 1, 0, 0, 0},
    {"Doopliss's tricks", STATUS_CONFUSE, 40, 2, 0, 0, 0},
    {"Sir Grodus's staff", STATUS_STOP, 25, 1, 0, 0, 0},
    {"the Shadow Queen's curse", STATUS_TINY, 50, 3, 1, 0, 0},
};
#define BORROWS ((int)(sizeof(kBorrows) / sizeof(kBorrows[0])))

/* A raid boss: its map (the area's prefix, so its REL; "_r0" is the raid's),
 * the room whose files the map reads, the area battle table's entry (the
 * boss rush's and the story's), the boss's unit kind, its raid HP for two
 * players, its own borrow (never borrowed from itself). */
typedef struct RaidBoss {
    const char* map;
    const char* files;
    s32 battle;
    int unit;
    int hp;
    int self;
    const char* name;
    int soloHp; /* Raid 2.0: its HP for one player (sized for the lent loadout: about 12-14 turns) */
} RaidBoss;

static const RaidBoss kBosses[] = {
    {"jon_r0", "jon_06", 51, UNIT_BONETAIL, 260, 2, "Bonetail", 150},
    {"gon_r0", "gon_11", 20, UNIT_HOOKTAIL, 160, 0, "Hooktail", 100},
    {"aji_r0", "aji_00", 5, UNIT_MAGNUS2_0, 220, 5, "Magnus von Grapple 2.0", 130},
    {"las_r0", "las_26", 14, UNIT_GLOOMTAIL, 240, 1, "Gloomtail", 140},
    {"tou_r0", "tou_03", 23, UNIT_MACHO_GRUBBA, 180, 3, "Macho Grubba", 110},
    {"rsh_r0", "rsh_06_a", 1, UNIT_SMORG, 200, 4, "Smorg", 120},
};
#define BOSSES ((int)(sizeof(kBosses) / sizeof(kBosses[0])))

/* each phase's extra attack on Mario's side, and the shell's hits without duo moves */
static const int kPhaseAttack[PORT_RAID_PHASES] = {1, 2, 3, 2};
#define SHELL_HITS 10

int portRaidBossCount(void) {
    return BOSSES;
}

const char* portRaidBossName(int boss) {
    return boss >= 0 && boss < BOSSES ? kBosses[boss].name : "";
}

int portRaidBorrowCount(void) {
    return BORROWS;
}

const char* portRaidBorrowName(int borrow) {
    return borrow >= 0 && borrow < BORROWS ? kBorrows[borrow].name : "";
}

/* --- the week ----------------------------------------------------------------------- */

/* days since 1970-01-01 (UTC): the lockstep clock's (date_seed.h), read without moving it (a game
 * clock read moves it 1 us: the page and the menu's rows ask too) */
static unsigned dayNow(void) {
    return portDateDay();
}

int portRaidWeek(void) {
    return (int)((dayNow() + 3u) / 7u); /* 1970-01-01 was a Thursday: weeks from Monday */
}

void portRaidWeekText(int week, char* out, int size) {
    const int monday = week * 7 - 3;
    if (size <= 0) {
        return;
    }
    if (monday < 0) {
        snprintf(out, (size_t)size, "-");
        return;
    }
    {
        char iso[16];
        portDateText((unsigned)monday, iso, sizeof(iso));
        portDateShown(iso, out, (size_t)size); /* (shown: the language's date order) */
    }
}

/* The boss goes round the list week by week; the two borrows are drawn from the week's seed. */
int portRaidOfWeek(int week, int* borrowA, int* borrowB) {
    const int boss = (int)((unsigned)week % (unsigned)BOSSES);
    PortSeedRand r;
    int a, b;
    portSeedRandInit(&r, (unsigned)week * 7u + 0x5241u);
    do {
        a = (int)portSeedRandNext(&r, BORROWS);
    } while (a == kBosses[boss].self);
    do {
        b = (int)portSeedRandNext(&r, BORROWS);
    } while (b == kBosses[boss].self || b == a);
    if (borrowA != NULL) {
        *borrowA = a;
    }
    if (borrowB != NULL) {
        *borrowB = b;
    }
    return boss;
}

int portRaidHp(int boss, int players) {
    if (boss < 0 || boss >= BOSSES) {
        return 0;
    }
    players = players < 2 ? 2 : players > 4 ? 4 : players;
    return kBosses[boss].hp * (4 + players - 2) / 4; /* 2 players 100 %, 3 125 %, 4 150 % */
}

/* --- Raid 2.0, "Showdown" (the Lab raid_v2) ------------------------------------------- */

#define V2_PAR 14              /* turns for a rave review (three stars) */
#define V2_RESTLESS_FROM 18    /* the final curtain: from this turn each boss hit gets +1 a turn more */
#define V2_RESTLESS_MAX 5
#define V2_APPLAUSE_SOLO 8     /* the applause meter's size for one player, +3 for each more */
#define V2_APPLAUSE_PER 3
#define V2_LIFE_SHROOMS 2      /* the crowd throws Life Shrooms up to this many in the pouch */

int portRaidV2On(void) {
    return portLabOn("raid_v2");
}

/* HP grows less than the party: more heroes also means more openings (Monster Hunter's curves) */
int portRaidHpV2(int boss, int players) {
    static const int kPct[4] = {100, 135, 165, 190};
    const char* tune = getenv("TTYD_RAID_HP_PCT"); /* tests and tuning: a share of it */
    int hp;
    if (boss < 0 || boss >= BOSSES) {
        return 0;
    }
    players = players < 1 ? 1 : players > 4 ? 4 : players;
    hp = kBosses[boss].soloHp * kPct[players - 1] / 100;
    if (tune != NULL && atoi(tune) > 0) {
        hp = hp * atoi(tune) / 100;
    }
    return hp < 1 ? 1 : hp > 999 ? 999 : hp;
}

int portRaidParV2(void) {
    return V2_PAR;
}

int portRaidStarsV2(int turns, int par) {
    return turns <= par ? 3 : turns <= par + 6 ? 2 : 1;
}

/* the cues an act draws from (the week's seed and the turn pick one) */
static const int kCuesAct1[] = {PORT_RAID_CUE_HEAVY, PORT_RAID_CUE_BORROW_A, PORT_RAID_CUE_HEAVY,
                                PORT_RAID_CUE_WINDED};
static const int kCuesAct2[] = {PORT_RAID_CUE_BORROW_A, PORT_RAID_CUE_PIERCE, PORT_RAID_CUE_HEAVY,
                                PORT_RAID_CUE_WINDED, PORT_RAID_CUE_BORROW_A};
static const int kCuesAct3[] = {PORT_RAID_CUE_BORROW_A, PORT_RAID_CUE_BORROW_B, PORT_RAID_CUE_COMBO,
                                PORT_RAID_CUE_PIERCE, PORT_RAID_CUE_HEAVY};

static int rollCue(int week, int act, int turn) {
    const int* pool = act <= 1 ? kCuesAct1 : act == 2 ? kCuesAct2 : kCuesAct3;
    const int n = act <= 1 ? (int)(sizeof(kCuesAct1) / sizeof(int))
                  : act == 2 ? (int)(sizeof(kCuesAct2) / sizeof(int))
                             : (int)(sizeof(kCuesAct3) / sizeof(int));
    PortSeedRand r;
    if (turn <= 1) {
        return PORT_RAID_CUE_HEAVY; /* (the first turn: the plainest cue, so the box teaches itself) */
    }
    portSeedRandInit(&r, (unsigned)week * 131u + (unsigned)turn * 17u + (unsigned)act * 7919u + 0x5332u);
    return pool[portSeedRandNext(&r, (unsigned)n)];
}

/* --- the run ------------------------------------------------------------------------ */

static PortRaidStatus sSt;
static PortRaidResult sLast;
/* the raid's fight asked for already: the boss's room after the battle (the shared one's end brings a guest back
   through it) starts no second one and holds no black for it. Armed again, the black waited out its 600 frames on
   the guest's way home: 10 s of black after a won online raid (test infra #9b, raid2_online_lobby's guest) */
static int sFightAsked;

static int sAsk;            /* a start asked for in the game's frame */
static int sAskThread;      /* __atomic: from the settings page */
static char sReturnMap[16];
static Vec sReturnPos;      /* where Mario stood as the raid began */
static int sReturnPosAsked; /* put back there once he is free in sReturnMap again */
static PouchData sSavedPouch;
static int sPouchSaved;
static int sBattleOn;       /* this battle is the raid's */
static int sBossUnit = -1;  /* the boss's unit id */
static unsigned long long sGuarded; /* phase 3: the units (ids) that Superguarded */
static int sGuardTotal;     /* phase 3: Superguards from anyone */
static int sStaggered;      /* phase 3: everyone Superguarded */
static int sShellBroken;    /* phase 2 */
static unsigned sFights;    /* the raid's battles begun here (unitSetupPre): a guest's join seen by it */
static unsigned sFights0;   /* sFights when this raid began (begin) */
static unsigned sHostAway;  /* a guest: frames the host's game has been in the field outside the boss's room */
static int sHostSeen;       /* a guest: the host's game seen in the boss's room (this raid) */
static int sFromHost;       /* this raid is a host's, joined as its guest */
/* Raid 2.0 */
static int sCueTurn;        /* the turn the cue was drawn for */
static int sStyleBase[3];   /* battlex's Stylish, Superguard and guard counts already put on the meter */
static int sDuoCounted;     /* this duo move's hit already applauded */
static int sOvationTurn;    /* the turn the last standing ovation came (-10: none) */
static int sRestlessSaid;   /* the crowd's booing once, as the final curtain nears */
static unsigned sActFrames[PORT_RAID_ACTS + 1]; /* the fight's frames as each act began (the results' splits) */

int portRaidActive(void) {
    return sSt.active;
}

const PortRaidStatus* portRaidStatus(void) {
    return &sSt;
}

const PortRaidResult* portRaidLast(void) {
    return &sLast;
}

static int otherModeRuns(void) {
    const PortModeStatus* m = portModeStatus();
    return (m->mode != PORT_MODE_NONE && !m->finished) || portVersusOn();
}

static int playersNow(void) {
    const char* solo = getenv("TTYD_RAID_SOLO"); /* tests: one player may start it */
    int n = portCoopPlayers();
    if (portStateSyncLinked() && portStateSyncPlayersNow() > n) {
        n = portStateSyncPlayersNow(); /* (each player in their own game: one shared boss fight) */
    }
    if (n < 2 && portBrothersOn()) {
        n = 2; /* Brothers mode's Luigi is a second hero, played as the mode has him */
    }
    if (portRaidV2On()) {
        return n < 1 ? 1 : n; /* Raid 2.0: one player is a raid of its own (its solo HP and meter) */
    }
    return solo != NULL && n < 2 ? 2 : n;
}

/* why a raid can't start now, or NULL (no side effects: the settings page asks it on its button) */
const char* portRaidRefusal(void) {
    const char* refusal;
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        return "Start it in the field, with a file loaded.";
    }
    if (sSt.active || sAsk) {
        return "A raid is already on.";
    }
    if (portStateSyncPartyRole() == 2) {
        return "The host starts a raid: their game's is everyone's.";
    }
    if (otherModeRuns()) {
        return "Another mode is running: finish it first.";
    }
    if ((refusal = portModeStartRefusal()) != NULL) { /* (any mode lending, indoors, the story's stretches) */
        return refusal;
    }
    /* (Raid 2.0 has a real solo: playersNow() counts one player as one, so its floor is one; before, every
       Play here with the Lab on was refused here, raid2_solo_touch / mm_raid_touch r67_mpfix10) */
    if (playersNow() < (portRaidV2On() ? 1 : 2)) {
        return "A raid needs two players or more: online, a second controller, or Brothers mode's Luigi.";
    }
    return NULL;
}

static int sPastWeek = -1; /* portRaidStartBoss: the week whose boss the next start plays (-1: this week's) */

int portRaidStart(const char** why) {
    if ((*why = portRaidRefusal()) != NULL) {
        return 0;
    }
    sPastWeek = -1;
    sAsk = 1;
    return 1;
}

/* (the reachability sweep, 11-20: one boss a week, so "Every Boss in Turn" and the Raid rank's six bosses took six
   weeks of play and missed a week for good; any boss again from the Raid page, offline) */
int portRaidStartBoss(int boss, const char** why) {
    const int now = portRaidWeek();
    int week;
    if (boss < 0 || boss >= BOSSES) {
        *why = "Not now.";
        return 0;
    }
    if (portStateSyncLinked()) {
        *why = "Online, a raid is this week's boss.";
        return 0;
    }
    if ((*why = portRaidRefusal()) != NULL) {
        return 0;
    }
    for (week = now; week > now - BOSSES && portRaidOfWeek(week, NULL, NULL) != boss; week--) {
    }
    sPastWeek = week;
    sAsk = 1;
    printf("[raid] a past boss asked for: %s (week %d)\n", kBosses[boss].name, week);
    fflush(stdout);
    return 1;
}

static const char* sAskRefusal; /* __atomic: the page's ask refused, and why */

void portRaidAsk(void) {
    __atomic_store_n(&sAskRefusal, (const char*)NULL, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sAskThread, 1, __ATOMIC_SEQ_CST);
}

const char* portRaidAskRefusal(void) {
    return __atomic_load_n(&sAskRefusal, __ATOMIC_SEQ_CST);
}

/* the boss rush's late-game loadout (modes_aurora.c), lent */
static void lendLoadout(void) {
    static const s16 kItems[8] = {ITEM_ULTRA_SHROOM, ITEM_ULTRA_SHROOM, ITEM_ULTRA_SHROOM, ITEM_LIFE_SHROOM,
                                  ITEM_JAMMIN_JELLY, ITEM_JAMMIN_JELLY, ITEM_MAPLE_SYRUP,  ITEM_THUNDER_RAGE};
    PouchData* p = pouchGetPtr();
    s32 i;
    sSavedPouch = *p;
    sPouchSaved = 1;
    portPm64JoinHold(1); /* (the lent partners aren't joins: no PM64 partner by them, Watt's mark stays) */
    for (i = 1; i <= 7; i++) {
        partyJoin((PartyId)i);
        p->partyData[i].attackLevel = 2;
        p->partyData[i].HPLevel = 2;
        p->partyData[i].techLevel = 2;
    }
    p->level = 30;
    p->baseMaxHP = p->maximumHP = p->currentHP = 60;
    p->baseMaxFP = p->maximumFP = p->currentFP = 50;
    p->maximumBP = 51;
    p->availableBP = p->maximumBP;
    portModeLendGear(3, 3); /* (the late game's Ultra Boots and Hammer: they were the Super ones) */
    p->starPowersObtained = 0xFF;
    p->maximumSP = p->currentSP = 800;
    memset(p->heldItems, 0, sizeof(p->heldItems));
    for (i = 0; i < 8; i++) {
        pouchGetItem((ItemType)kItems[i]);
    }
    portModeLendRevise(1);
    printf("[raid] loadout lent: level %d, HP %d, FP %d, BP %d, boots %d, hammer %d\n", p->level, p->maximumHP,
           p->maximumFP, p->maximumBP, (int)pouchGetJumpLv(), (int)pouchGetHammerLv());
    fflush(stdout);
}

static void giveBack(void) {
    if (sPouchSaved) {
        *pouchGetPtr() = sSavedPouch;
        sPouchSaved = 0;
        portPm64JoinHold(0);
        portStatusWinSnap(); /* (the bar counted the loadout's down to the file's on screen, blinking) */
    }
}

/* week, players: the host's (a guest under sync), or -1: this game's own */
static void begin(int week, int players) {
    memset(&sSt, 0, sizeof(sSt));
    sSt.active = 1;
    sFightAsked = 0;
    sFromHost = 0;
    if (week < 0 && getenv("TTYD_RAID_TEST") != NULL && getenv("TTYD_RAID_WEEK") != NULL) {
        week = atoi(getenv("TTYD_RAID_WEEK")); /* tests: that week's raid (its boss: the week % the bosses) */
    }
    if (week < 0 && sPastWeek >= 0 && !portStateSyncLinked()) {
        week = sPastWeek; /* (a past boss from the Raid page, portRaidStartBoss) */
    }
    sPastWeek = -1;
    sSt.week = week >= 0 ? week : portRaidWeek();
    sSt.boss = portRaidOfWeek(sSt.week, &sSt.borrowA, &sSt.borrowB);
    sSt.players = players > 0 ? players : playersNow();
    if (sSt.players < 1) {
        sSt.players = 1;
    } else if (sSt.players > 4) {
        sSt.players = 4;
    }
    portStateSyncRaidSend(sSt.week, sSt.players); /* (the host: the guests' games start it too) */
    sSt.phase = 1;
    sSt.shellNeeded = SHELL_HITS;
    /* (latched here: the Lab switched mid-raid changes nothing; online, the host's set is everyone's) */
    sSt.v2 = portRaidV2On();
    sSt.par = sSt.v2 ? V2_PAR : 0;
    sSt.applauseNeed = V2_APPLAUSE_SOLO + V2_APPLAUSE_PER * (sSt.players - 1);
    sHostAway = 0;
    sHostSeen = 0;
    sFights0 = sFights;
    snprintf(sReturnMap, sizeof(sReturnMap), "%s", gp->currentMapName);
    sReturnPos = marioGetPtr()->position;
    sReturnPosAsked = 0;
    lendLoadout();
    if (sSt.v2) {
        portRunStatsBegin(); /* (the shared results screen's battle numbers: this raid's fight) */
    }
    printf("[raid] week %d: %s (%s, %s), %d players%s\n", sSt.week, kBosses[sSt.boss].name,
           kBorrows[sSt.borrowA].name, kBorrows[sSt.borrowB].name, sSt.players, sSt.v2 ? ", Showdown (2.0)" : "");
    fflush(stdout);
    /* (black from here: the boss's room is only the way into the fight, and it showed, its status bar sliding
       in, for the 20 frames before the fight's script took the hold. Faded in over the room, then the map
       change: asked at once, the room cut to black in one frame) */
    portModeFadeToMap(kBosses[sSt.boss].map);
}

/* Showdown's end on the shared results screen (port/include/port/results.h): the boss, its time (a best kept per
 * boss and party size), each act's split, the critics' review, turns against par, the ovations, the battle's
 * numbers, what it paid; Raid again (the host's, or alone), Modes, Leave. Each game shows its own (online too). */
static int resultsAct(unsigned action);

static void showResultsV2(int how) {
    static const char* const kReview[4] = {"The show must go on", "Mixed reviews", "Good reviews", "Rave reviews"};
    static const char* const kAct[PORT_RAID_ACTS] = {"Act I", "Act II", "Act III"};
    char key[32];
    int a;
    unsigned retry;
    snprintf(key, sizeof(key), "raid.%d.%dp", sSt.boss, sSt.players);
    portResultsBegin(key, "Raid boss", how == 1 ? PORT_RESULTS_WON : PORT_RESULTS_LOST, 0);
    portResultsSubtitle(kBosses[sSt.boss].name);
    portResultsTime((unsigned long long)sSt.frames * 1000ull / 60ull, how == 1 ? PORT_RESULTS_AUTO : 0);
    for (a = 1; a <= PORT_RAID_ACTS && a <= sSt.phase; a++) {
        const unsigned end = a < sSt.phase ? sActFrames[a + 1] : sSt.frames;
        portResultsSplit(kAct[a - 1], (unsigned long long)(end - sActFrames[a]) * 1000ull / 60ull,
                         a < sSt.phase || how == 1);
    }
    portResultsStat("Reviews", kReview[sLast.stars < 0 ? 0 : sLast.stars > 3 ? 3 : sLast.stars]);
    portResultsStatInt("Turns", sSt.turns, PORT_RESULTS_LOWER);
    portResultsStatInt("Par", sSt.par, PORT_RESULTS_PLAIN);
    portResultsStatInt("Standing ovations", sSt.ovations, PORT_RESULTS_HIGHER);
    portResultsBattleStats(NULL);
    if (sLast.coins > 0) {
        portResultsRewardMade(-1, portUiGameFormat("%d coins", sLast.coins));
    }
    if (sLast.starPiece) {
        portResultsReward(-1, "A Star Piece");
    }
    /* Raid again: alone or a lobby's host (a guest's comes from its host) */
    retry = portStateSyncPartyRole() == 2 ? 0u : PORT_RESULTS_RETRY;
    portResultsActions(retry | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, resultsAct);
    portResultsRetryLabel("Raid again");
    portResultsShow(PORT_RESULTS_IN_FIELD);
}

/* The Playbill (port/include/port/playbill.h; nothing while its Lab is off): this device's own pay, so every game
 * calls it at its own raid's end (host and guests alike: each game's finish runs from its own fight's end, never
 * sent). Goals: played, won, four raids won. Ranks: a first win, two wins, four wins, a win in par (Showdown's
 * three stars), every boss of the rotation beaten (raid_kinds, counted just before). A one-off for each boss
 * beaten: once per key, so each boss pays once ever (one beaten before the Playbill too). The trophy shelf's
 * Raid trophy follows the raid achievements (raid_wins, raid_kinds), bumped here as before. */
static void playbill(int how) {
    const int wins = portAchievementCounter("raid_wins");
    portModePlayed(PB_RAID);
    portModeGoal(PB_RAID, "played");
    if (how != 1) {
        return;
    }
    portModeGoal(PB_RAID, "won");
    if (wins >= 4) {
        portModeGoal(PB_RAID, "four"); /* (playbill_goals.inc: "Four raids won") */
    }
    portModeReward(PB_RAID, PB_REWARD_BONUS, 10, kBosses[sSt.boss].name);
    if (wins >= 1) {
        portModeRank(PB_RAID, 1);
    }
    if (wins >= 2) {
        portModeRank(PB_RAID, 2);
    }
    if (wins >= 4) {
        portModeRank(PB_RAID, 3);
    }
    if (sSt.v2 && sLast.stars >= 3) {
        portModeRank(PB_RAID, 4);
    }
    if (portAchievementCounter("raid_kinds") >= BOSSES) {
        portModeRank(PB_RAID, 5);
    }
}

/* the raid over: 1 won, 2 lost, fled or stopped */
static void finish(int how) {
    if (!sSt.active) {
        return;
    }
    portModeFadeToMapCancel(); /* (over before its room: no map change) */
    giveBack();
    sLast.result = how;
    sLast.week = sSt.week;
    sLast.boss = sSt.boss;
    sLast.players = sSt.players;
    sLast.turns = sSt.turns;
    sLast.phase = sSt.phase;
    sLast.frames = sSt.frames;
    sLast.serial++;
    memset(sLast.names, 0, sizeof(sLast.names));
    if (portStateSyncLinked()) {
        /* each in their own game: the players playing with this one now, by player number (a
           watcher's game sends a name too, but plays no part: theirs is left out) */
        int p, k = 0;
        for (p = 1; p <= SS_PLAYERS && k < PORT_RAID_NAMES; p++) {
            const SsPeer* who = ssPeerOf(p);
            const char* name = portStateSyncPlayerName(p);
            if (name[0] != '\0' && (p == ssNetMe() || (who->valid && !who->watch))) {
                snprintf(sLast.names[k], sizeof(sLast.names[k]), "%s", name);
                k++;
            }
        }
    }
    sLast.v2 = sSt.v2;
    sLast.par = sSt.par;
    sLast.ovations = sSt.ovations;
    sLast.stylish = sSt.stylish;
    sLast.superguards = sSt.superguards;
    sLast.stars = 0;
    sLast.coins = 0;
    sLast.starPiece = 0;
    if (how == 1 && sSt.v2) {
        /* the critics' stars by turns; coins by stars, and the week's first win a Star Piece (after the lent
           pouch went back: they stay) */
        static const int kCoins[4] = {0, 30, 60, 100};
        sLast.stars = portRaidStarsV2(sSt.turns, sSt.par);
        sLast.coins = kCoins[sLast.stars];
        pouchAddCoin(sLast.coins);
        if (portAchievementCounter("raid_v2_week") < sSt.week + 1) {
            portAchievementCounterMax("raid_v2_week", sSt.week + 1);
            pouchGetItem(ITEM_STAR_PIECE);
            sLast.starPiece = 1;
        }
        if (sLast.stars >= 3) {
            portAchievementCounterAdd("raid_v2_raves", 1);
        }
        if (sSt.players == 1) {
            portAchievementCounterAdd("raid_v2_solo", 1);
        }
        printf("[raid] reviews: %d star(s) in %d turns (par %d), %d ovation(s), %d coins%s\n", sLast.stars,
               sSt.turns, sSt.par, sSt.ovations, sLast.coins, sLast.starPiece ? ", a Star Piece" : "");
    }
    if (sSt.v2) {
        showResultsV2(how);
    }
    if (how == 1) {
        if (!sSt.v2) {
            pouchAddCoin(50); /* (after the lent pouch went back: the coins stay) */
        }
        /* the achievements' counters: draw-only, kept beside the memory cards */
        portAchievementCounterAdd("raid_wins", 1);
        {
            const int bosses = portAchievementCounter("raid_bosses") | (1 << sSt.boss); /* (bits) */
            int k, kinds = 0;
            for (k = 0; k < BOSSES; k++) {
                kinds += (bosses >> k) & 1;
            }
            portAchievementCounterMax("raid_bosses", bosses);
            portAchievementCounterMax("raid_kinds", kinds);
        }
        if (sSt.players >= 4) {
            portAchievementCounterMax("raid_full", 1);
        }
    }
    playbill(how);
    printf("[raid] %s: week %d, %s, %u frames, %d turns\n", how == 1 ? "won" : "over", sSt.week,
           kBosses[sSt.boss].name, sSt.frames, sSt.turns);
    fflush(stdout);
    memset(&sSt, 0, sizeof(sSt));
    sBattleOn = 0;
    sBossUnit = -1;
}

/* --- the fight's script ------------------------------------------------------------- */

USER_FUNC(evt_raid_battle);
USER_FUNC(evt_raid_rules);
USER_FUNC(evt_raid_battle_end);
USER_FUNC(evt_raid_wait_others);
USER_FUNC(evt_raid_join_host);

static EVT_BEGIN(raid_fight_evt)
    WAIT_FRAMES(20)
    CALL(evt_raid_battle, LW(0))
    IF_INT_EQUAL(LW(0), -1)
        RETURN
    END_IF
    CALL(evt_npc_entry, STRING("raid_foe"), STRING("c_kuribo"))
    CALL(evt_npc_flag_onoff, 1, STRING("raid_foe"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
    CALL(evt_npc_set_position, STRING("raid_foe"), 0, -1000, 0)
    CALL(evt_npc_set_battle_info, STRING("raid_foe"), LW(0))
    CALL(evt_raid_rules)
    CALL(evt_raid_wait_others)
    CALL(evt_raid_join_host, LW(1))
    IF_INT_EQUAL(LW(1), 0)
        CALL(evt_npc_battle_start, STRING("raid_foe"))
        CALL(evt_npc_wait_battle_end)
    END_IF
    CALL(evt_npc_get_battle_result, LW(0))
    CALL(evt_raid_battle_end, LW(0))
    RETURN
EVT_END()

static EVT_BEGIN(raid_map_init)
    SPAWN_EVENT(raid_fight_evt)
    RETURN
EVT_END()

/* out: the battle table's entry, or -1 (no raid, or not its map) */
USER_FUNC(evt_raid_battle) {
    s32 battle = -1;
    (void)isFirstCall;
    if (sSt.active && !sFightAsked && strcmp(gp->currentMapName, kBosses[sSt.boss].map) == 0) {
        sFightAsked = 1;
        battle = kBosses[sSt.boss].battle;
        /* (the boss's room is only the way into the fight: black over it, its status bar sliding in, until the
           battle's curtain) */
        portModeHoldBlackToBattle();
    }
    evtSetValue(event, event->args[0], battle);
    return EVT_RETURN_DONE;
}

/* losing is allowed (no Game Over: Mario keeps 1 HP, and the loadout goes back anyway) */
USER_FUNC(evt_raid_rules) {
    NpcEntry* npc = npcNameToPtr_NoAssert("raid_foe");
    (void)event;
    (void)isFirstCall;
    if (npc != NULL) {
        npc->battleInfo.battleFlags |= NPC_BATTLE_LOSS_OK;
        npc->battleInfo.battleFlags &= ~NPC_BATTLE_NO_ESCAPE; /* fleeing ends the raid */
    }
    return EVT_RETURN_DONE;
}

/* Under sync (each player in their own game), the boss fight is one shared battle: the host's game
 * starts it once every other player's game has come to the boss's room (or 15 s on), and invites
 * them (statesync_battle_pc.c); a guest's game doesn't start its own but joins the host's. */
#define RAID_WAIT_FRAMES (15 * 60)
#define RAID_JOIN_FRAMES (25 * 60)

/* the host: the others' games here, or long enough */
USER_FUNC(evt_raid_wait_others) {
    static int sFrames;
    (void)event;
    if (isFirstCall) {
        sFrames = 0;
    }
    if (portStateSyncPartyRole() != 1 || portStateSyncOthersAway() == 0) {
        return EVT_RETURN_DONE;
    }
    if (++sFrames >= RAID_WAIT_FRAMES) {
        printf("[raid] %d player(s) not in the boss's room after 15 s: starting without them\n",
               portStateSyncOthersAway());
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    return EVT_RETURN_BLOCK;
}

/* a guest: out 1 when the host's fight was joined and is over (its result is this game's), 0 when
   this game fights alone (not a guest, or no invitation came) */
USER_FUNC(evt_raid_join_host) {
    static int sFrames, sJoined;
    if (isFirstCall) {
        sFrames = 0;
        sJoined = 0;
    }
    if (!sSt.active) {
        /* (the raid ended here meanwhile, frameHook's host-gone check: no fight of this game's own) */
        evtSetValue(event, event->args[0], 1);
        return EVT_RETURN_DONE;
    }
    if (portStateSyncPartyRole() != 2 && sFromHost) {
        /* (a host's raid with no link to the host now: never a fight of this game's own. A relink's blip of a
           frame or two goes on waiting; a host gone for good ends this raid, hostRaidOver, and above) */
        return EVT_RETURN_BLOCK;
    }
    if (portStateSyncPartyRole() != 2) {
        evtSetValue(event, event->args[0], sJoined);
        return EVT_RETURN_DONE;
    }
    /* (the host's fight joined: statesync_battle_pc.c's takeInvite starts the battle sequence in its own
       frame and the field's scripts don't run in a battle, so this script may never see it under way; the
       raid's battle begun here is the sign, sFights. Counted from the raid's start, not this script's first
       call: a guest that arrives with the host's invitation kept takes it within a frame or two of coming
       in, before the script's opening wait is over, so the fight was already behind it here and the script
       waited 25 s for one that never came, its raid ended only by hostRaidOver: mp_party_raid2) */
    if (gp->inBattle || seqGetSeq() == SEQ_BATTLE || sFights != sFights0) {
        sJoined = 1;
    }
    if (gp->inBattle || seqGetSeq() == SEQ_BATTLE) {
        return EVT_RETURN_BLOCK;
    }
    if (sJoined) {
        if (seqGetSeq() != SEQ_GAME || seqCheckSeq()) {
            return EVT_RETURN_BLOCK; /* (on the way back to the field) */
        }
        evtSetValue(event, event->args[0], 1);
        return EVT_RETURN_DONE;
    }
    if (++sFrames >= RAID_JOIN_FRAMES) {
        printf("[raid] no invitation to the host's fight after 25 s: fighting alone\n");
        fflush(stdout);
        evtSetValue(event, event->args[0], 0);
        return EVT_RETURN_DONE;
    }
    return EVT_RETURN_BLOCK;
}

/* in: the result (1 won, 3 lost, 4 fled) */
USER_FUNC(evt_raid_battle_end) {
    const s32 result = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (sSt.active) {
        finish(result == 1 ? 1 : 2);
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
        sReturnPosAsked = sReturnMap[0] != '\0';
    }
    return EVT_RETURN_DONE;
}

/* --- the fight ------------------------------------------------------------------------ */

static BattleUnit* bossUnit(void) {
    BattleWork* wp = _battleWorkPointer;
    if (!sBattleOn || wp == NULL || sBossUnit < 0 || sBossUnit >= BATTLE_UNIT_MAX) {
        return NULL;
    }
    return wp->units[sBossUnit];
}

static int phasesNow(void) {
    return sSt.v2 ? PORT_RAID_ACTS : PORT_RAID_PHASES;
}

static int lineOf(int phase, int maxHp) {
    const int n = phasesNow();
    return phase >= n ? 0 : maxHp * (n - phase) / n;
}

static int isHero(const BattleUnit* u) {
    return u != NULL && u->alliance == 0 && u->currentHp > 0 &&
           (u->currentKind == UNIT_MARIO || (u->currentKind >= UNIT_GOOMBELLA && u->currentKind <= UNIT_MS_MOWZ));
}

/* the heroes standing (Mario, Luigi, the partner), as unit-id bits */
static unsigned long long heroesStanding(int* count) {
    BattleWork* wp = _battleWorkPointer;
    unsigned long long bits = 0;
    int i, n = 0;
    for (i = 0; wp != NULL && i < BATTLE_UNIT_MAX; i++) {
        if (isHero(wp->units[i])) {
            bits |= 1ull << i;
            n++;
        }
    }
    *count = n;
    return bits;
}

/* phase 3's condition: every hero standing Superguarded once (or as many Superguards as twice
 * their number, from whoever the fury picked on) */
static int furyStopped(void) {
    int n;
    const unsigned long long heroes = heroesStanding(&n);
    return n > 0 && ((sGuarded & heroes) == heroes || sGuardTotal >= 2 * n);
}

static int gateOpen(void) {
    if (sSt.v2) {
        return 1; /* (Showdown: no gates; a big hit carries into the next act) */
    }
    switch (sSt.phase) {
        case 1: return 1;
        case 2: return sShellBroken;
        case 3: return sStaggered;
        default: return 1;
    }
}

static void setPhase(int phase) {
    sSt.phase = phase;
    sGuarded = 0;
    sGuardTotal = 0;
    sStaggered = 0;
    sShellBroken = 0;
    sSt.shellHits = 0;
    if (sSt.v2) {
        if (phase >= 1 && phase <= PORT_RAID_ACTS) {
            sActFrames[phase] = sSt.frames;
        }
        printf("[raid] act %d at turn %d\n", phase, sSt.turns);
        if (phase >= 2 && _battleWorkPointer != NULL && sBattleOn) {
            BattleAudienceSoundCheer(120, 60); /* (the curtain's beat: the crowd as an act begins) */
        }
    } else {
        printf("[raid] phase %d at turn %d\n", phase, sSt.turns);
    }
    fflush(stdout);
    if (phase >= 2 && getenv("TTYD_RAID_SHOTS") != NULL) {
        /* tests: a named capture as a phase begins ("raid_phaseN") and 15 s on ("raid_phaseN_end"): the marks
           a review clip of that phase's start begins and ends at (testpass.py "clip": "@raid_phaseN" ..) */
        char name[32];
        snprintf(name, sizeof(name), "raid_phase%d", phase);
        portShotRequest(name);
        snprintf(name, sizeof(name), "raid_phase%d_end", phase);
        portShotRequestIn(name, 900);
    }
}

/* the phase moves on once the boss is at its line and the phase's condition is met */
static void advance(int hp, int maxHp) {
    while (sSt.phase < phasesNow() && gateOpen() && hp <= lineOf(sSt.phase, maxHp)) {
        setPhase(sSt.phase + 1);
    }
}

/* Btl_UnitSetup(wp), before: this battle is the raid's */
static int unitSetupPre(BOOL* result, BattleWork** wpp) {
    (void)result;
    (void)wpp;
    sBattleOn = sSt.active && gp != NULL && strcmp(gp->currentMapName, kBosses[sSt.boss].map) == 0;
    sBossUnit = -1;
    if (sBattleOn) {
        portModeHoldBlackAfterBattle(); /* (the boss's dark room showed, its status bar on it, on the way back) */
        sFights++;
        sSt.inFight = 1;
        sSt.frames = 0;
        sCueTurn = -1;
        sDuoCounted = 0;
        sOvationTurn = -10;
        sRestlessSaid = 0;
        sStyleBase[0] = sStyleBase[1] = sStyleBase[2] = 0; /* (battlex's counts start again with the battle) */
        sSt.applause = 0;
        sSt.ovation = 0;
        sSt.ovations = 0;
        sSt.stylish = 0;
        sSt.superguards = 0;
        sSt.restless = 0;
        sSt.cue = PORT_RAID_CUE_NONE;
        setPhase(1);
    }
    return 0;
}

/* BtlUnit_Entry(setup), after: the boss at the raid's HP */
static void entryPost(BattleUnit** result, BattleUnitSetup* setup) {
    BattleUnit* unit = *result;
    int hp;
    (void)setup;
    if (!sBattleOn || unit == NULL || unit->alliance != 1 || (int)unit->initialKind != kBosses[sSt.boss].unit ||
        sBossUnit >= 0) {
        return;
    }
    hp = sSt.v2 ? portRaidHpV2(sSt.boss, sSt.players) : portRaidHp(sSt.boss, sSt.players);
    hp = hp > 999 ? 999 : hp;
    unit->baseMaxHp = (s16)hp;
    unit->maxHp = (s16)hp;
    unit->currentHp = (s16)hp;
    sBossUnit = unit->unitId;
    /* Goombella's Tattle of the raid version (the Lab tattles_plus): its HP here, the week's borrowed attacks */
    portTattlesPlusRaid((int)unit->currentKind, sSt.boss, hp, sSt.borrowA, sSt.borrowB);
}

/* the weapon's status from a borrowed attack (the larger chance wins) */
static void borrowStatus(BattleWeapon* w, const RaidBorrow* b) {
    u8* chance = NULL;
    s8* time = NULL;
    s8* strength = NULL;
    s8 sign = 1;
    switch (b->status) {
        case STATUS_SLEEP: chance = &w->sleepChance; time = &w->sleepTime; break;
        case STATUS_STOP: chance = &w->stopChance; time = &w->stopTime; break;
        case STATUS_DIZZY: chance = &w->dizzyChance; time = &w->dizzyTime; break;
        case STATUS_POISON: chance = &w->poisonChance; time = &w->poisonTime; strength = &w->poisonStrength; break;
        case STATUS_CONFUSE: chance = &w->confuseChance; time = &w->confuseTime; break;
        case STATUS_BURN: chance = &w->burnChance; time = &w->burnTime; break;
        case STATUS_FREEZE: chance = &w->freezeChance; time = &w->freezeTime; break;
        case STATUS_TINY:
            chance = &w->sizeChangeChance; time = &w->sizeChangeTime; strength = &w->sizeChangeStrength; sign = -1;
            break;
        default: return;
    }
    if (*chance >= (u8)b->chance) {
        return;
    }
    *chance = (u8)b->chance;
    *time = (s8)b->turns;
    if (strength != NULL) {
        *strength = (s8)(sign * (b->strength > 0 ? b->strength : 1));
    }
}

#define COPIES 8
static BattleWeapon sCopies[COPIES];
static int sCopyNext;

/* BattleCheckDamage(attacker, target, part, weapon, flags), before: a Superguard seen; the boss's
 * side's attack on Mario's as its phase has it */
static int checkDamagePre(s32* result, BattleUnit** attacker, BattleUnit** target, BattleUnitPart** part,
                          BattleWeapon** weapon, s32* flags) {
    BattleWeapon* w;
    const RaidBorrow* borrows[2] = {NULL, NULL};
    int k, pierce = 0;
    (void)result;
    (void)part;
    (void)flags;
    if (!sBattleOn || *attacker == NULL || *target == NULL || *weapon == NULL || (*attacker)->alliance != 1 ||
        (*target)->alliance != 0) {
        return 0;
    }
    if (sSt.v2) {
        /* Showdown: the turn's cue is real. Its borrowed attack (status, strength, piercing) or piercing goes on
           a copy of the weapon; its strength is added in damagePost. A guard stops a status (the game's rule) */
        const int cue = sSt.ovation && sOvationTurn == sSt.turns ? PORT_RAID_CUE_NONE : sSt.cue;
        if (cue == PORT_RAID_CUE_BORROW_A || cue == PORT_RAID_CUE_COMBO) {
            borrows[0] = &kBorrows[sSt.borrowA];
        }
        if (cue == PORT_RAID_CUE_BORROW_B || cue == PORT_RAID_CUE_COMBO) {
            borrows[1] = &kBorrows[sSt.borrowB];
        }
        pierce = cue == PORT_RAID_CUE_PIERCE;
    } else {
        /* the Superguard BattleCheckDamage is about to see (its own test) */
        if (sSt.phase == 3 && !sStaggered && !((*weapon)->special & SPECIAL_UNGUARDABLE) &&
            BtlUnit_GetACPossibility(*target) &&
            (BattleActionCommandGetDefenceResult() == 5 ||
             portModeRunRaidGuard(BattleActionCommandGetDefenceResult()))) {
            if (isHero(*target) && (*target)->unitId >= 0 && (*target)->unitId < BATTLE_UNIT_MAX) {
                sGuarded |= 1ull << (*target)->unitId;
            }
            sGuardTotal++;
            if (furyStopped()) {
                const BattleUnit* boss = bossUnit();
                sStaggered = 1;
                printf("[raid] the fury stopped: staggered\n");
                fflush(stdout);
                if (boss != NULL) {
                    advance(boss->currentHp, boss->maxHp);
                }
            }
        }
        if (sSt.phase == 2 || sSt.phase == 4) {
            borrows[0] = &kBorrows[sSt.borrowA];
        }
        if (sSt.phase == 4) {
            borrows[1] = &kBorrows[sSt.borrowB];
        }
        pierce = sSt.phase == 3;
    }
    for (k = 0; k < 2; k++) {
        pierce |= borrows[k] != NULL && borrows[k]->pierce;
    }
    if ((*weapon)->hpDamageFn == NULL || (!pierce && borrows[0] == NULL && borrows[1] == NULL)) {
        return 0;
    }
    w = &sCopies[sCopyNext];
    sCopyNext = (sCopyNext + 1) % COPIES;
    *w = **weapon;
    if (pierce) {
        w->special |= SPECIAL_PIERCES_DEFENSE;
    }
    for (k = 0; k < 2; k++) {
        if (borrows[k] != NULL && borrows[k]->status >= 0) {
            borrowStatus(w, borrows[k]);
        }
    }
    *weapon = w;
    return 0;
}

/* Showdown's damage: the boss's side's hits with the act's strength, the cue's and the final curtain's (half in
 * a standing ovation's turn, 1 less when it is winded); the heroes' on the boss 1.5x while the ovation lasts and
 * double for a duo move in the finale. No line holds a hit back: a big one carries into the next act. */
static const int kActAttack[PORT_RAID_ACTS] = {1, 1, 2};

static void damageV2(s32* result, BattleUnit* attacker, BattleUnit* target) {
    int damage = *result;
    if (attacker->alliance == 1 && target->alliance == 0) {
        const int cue = sSt.ovation && sOvationTurn == sSt.turns ? PORT_RAID_CUE_NONE : sSt.cue;
        int k;
        damage += kActAttack[(sSt.phase < 1 ? 1 : sSt.phase > PORT_RAID_ACTS ? PORT_RAID_ACTS : sSt.phase) - 1];
        damage += cue == PORT_RAID_CUE_HEAVY ? 2 : 0;
        damage -= cue == PORT_RAID_CUE_WINDED ? 1 : 0;
        for (k = 0; k < 2; k++) {
            const int b = k == 0 ? sSt.borrowA : sSt.borrowB;
            const int on = k == 0 ? cue == PORT_RAID_CUE_BORROW_A || cue == PORT_RAID_CUE_COMBO
                                  : cue == PORT_RAID_CUE_BORROW_B || cue == PORT_RAID_CUE_COMBO;
            damage += on ? kBorrows[b].attack : 0;
        }
        damage += sSt.restless;
        if (sSt.ovation && sOvationTurn == sSt.turns) {
            damage = (damage + 1) / 2; /* (dazed by the ovation: its attacks this turn at half) */
        }
        *result = damage < 1 ? 1 : damage;
        return;
    }
    if (attacker->alliance == 0 && target->unitId == sBossUnit && sBossUnit >= 0) {
        const int duo = portDuoActive();
        if (duo && !sDuoCounted) {
            sDuoCounted = 1; /* (a duo move's first hit: the crowd's +4, once a move) */
            sSt.applause += 4;
        }
        if (duo && sSt.phase >= PORT_RAID_ACTS) {
            damage *= 2;
        }
        if (sSt.ovation) {
            damage = (damage * 3 + 1) / 2;
        }
        *result = damage;
        advance(target->currentHp - damage, target->maxHp);
    }
}

/* BattleCalculateDamage(...), after: the damage as the phase has it */
static void damagePost(s32* result, BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part,
                       BattleWeapon* weapon, u32* resultFlags, u32 flags) {
    int damage = *result;
    (void)part;
    (void)weapon;
    (void)resultFlags;
    (void)flags;
    if (!sBattleOn || damage <= 0 || attacker == NULL || target == NULL) {
        return;
    }
    if (sSt.v2) {
        damageV2(result, attacker, target);
        return;
    }
    if (attacker->alliance == 1 && target->alliance == 0) {
        int add = kPhaseAttack[sSt.phase - 1], k;
        const int borrow[2] = {sSt.phase == 2 || sSt.phase == 4 ? sSt.borrowA : -1, sSt.phase == 4 ? sSt.borrowB : -1};
        for (k = 0; k < 2; k++) {
            add += borrow[k] >= 0 ? kBorrows[borrow[k]].attack : 0;
        }
        *result = damage + add;
        return;
    }
    if (attacker->alliance == 0 && target->unitId == sBossUnit && sBossUnit >= 0) {
        const int duo = portDuoActive();
        const int line = lineOf(sSt.phase, target->maxHp);
        switch (sSt.phase) {
            case 2:
                if (!sShellBroken) {
                    if (duo) {
                        sShellBroken = 1; /* a duo move breaks the shell: its hit lands whole */
                        printf("[raid] the shell broken by a duo move\n");
                    } else {
                        damage = 1;
                        if (!portDuoEnabled() && ++sSt.shellHits >= SHELL_HITS) {
                            sShellBroken = 1; /* no duo moves in this fight: worn through */
                        }
                    }
                }
                break;
            case 3:
                damage = sStaggered ? (damage * 3 + 1) / 2 : (damage + 1) / 2;
                break;
            case 4:
                damage = duo ? damage * 2 : damage;
                break;
        }
        /* never past the phase's line: the next phase always comes */
        if (sSt.phase < PORT_RAID_PHASES && target->currentHp - damage < line) {
            damage = target->currentHp > line ? target->currentHp - line : 0;
        }
        *result = damage;
        advance(target->currentHp - damage, target->maxHp);
    }
}

/* --- each frame ------------------------------------------------------------------------ */

static void snapshot(void) {
    const BattleUnit* boss = bossUnit();
    BattleWork* wp = _battleWorkPointer;
    int n = 0;
    if (boss != NULL) {
        sSt.hp = boss->currentHp;
        sSt.maxHp = boss->maxHp;
        sSt.line = lineOf(sSt.phase, boss->maxHp);
    }
    sSt.gateOpen = gateOpen();
    if (sSt.phase == 3 && sBattleOn) {
        const unsigned long long heroes = heroesStanding(&n);
        unsigned long long g = sGuarded & heroes;
        sSt.guardsNeeded = n;
        sSt.guards = 0;
        while (g != 0) {
            sSt.guards += (int)(g & 1ull);
            g >>= 1;
        }
    }
    if (wp != NULL && sBattleOn) {
        sSt.turns = wp->turnCount;
    }
}

/* Showdown, each frame of its battle: the turn's cue, the applause meter from what the game counts (Stylish moves,
 * Superguards, guards; duo moves in damageV2), the standing ovation when it fills, the final curtain. All from the
 * game's own state and the week: every game of a session alike. */
static void frameV2(void) {
    BattleWork* wp = _battleWorkPointer;
    int counts[3] = {0, 0, 0};
    int turn;
    if (wp == NULL || !sBattleOn) {
        return;
    }
    turn = wp->turnCount;
    if (!portDuoActive()) {
        sDuoCounted = 0;
    }
    portBattlexStyleCounts(&counts[0], &counts[1], &counts[2]);
    if (counts[0] > sStyleBase[0] || counts[1] > sStyleBase[1] || counts[2] > sStyleBase[2]) {
        sSt.applause += 2 * (counts[0] - sStyleBase[0]) + 3 * (counts[1] - sStyleBase[1]) +
                        (counts[2] - sStyleBase[2]);
        sSt.stylish += counts[0] - sStyleBase[0];
        sSt.superguards += counts[1] - sStyleBase[1];
    }
    sStyleBase[0] = counts[0];
    sStyleBase[1] = counts[1];
    sStyleBase[2] = counts[2];
    if (turn != sCueTurn && turn >= 1) {
        sCueTurn = turn;
        sSt.cue = rollCue(sSt.week, sSt.phase, turn);
        sSt.restless = turn >= V2_RESTLESS_FROM ? turn - V2_RESTLESS_FROM + 1 : 0;
        sSt.restless = sSt.restless > V2_RESTLESS_MAX ? V2_RESTLESS_MAX : sSt.restless;
        if (turn > sSt.par && !sRestlessSaid) {
            sRestlessSaid = 1;
            BattleAudienceSoundBooing(); /* (past par: the crowd grows restless) */
        }
        printf("[raid] turn %d: cue %d, applause %d/%d\n", turn, sSt.cue, sSt.applause, sSt.applauseNeed);
        fflush(stdout);
    }
    sSt.ovation = turn <= sOvationTurn + 1;
    if (!sSt.ovation && sSt.applause >= sSt.applauseNeed) {
        /* a standing ovation: the boss dazed for this turn and the next, a Star Power bar, and a Life Shroom
           thrown on stage (the lent pouch's: it revives the next hero who falls, by the game's own rule) */
        sOvationTurn = turn;
        sSt.ovation = 1;
        sSt.ovations++;
        sSt.applause = 0;
        pouchAddAP(100);
        if (pouchCheckItem(ITEM_LIFE_SHROOM) < V2_LIFE_SHROOMS) {
            pouchGetItem(ITEM_LIFE_SHROOM);
        }
        BattleAudienceSoundCheer(180, 120);
        BattleAudienceSoundWhistle();
        printf("[raid] standing ovation %d at turn %d\n", sSt.ovations, turn);
        fflush(stdout);
    }
    if (sSt.applause > sSt.applauseNeed) {
        sSt.applause = sSt.applauseNeed; /* (full: it waits for the ovation's turns to end) */
    }
}

/* a guest, its raid on, in the field: the host's game back in the field outside the boss's room for a while
   (its raid won, lost or stopped) ends this game's too, back to the host's room. Its own end (the fight's
   script, evt_raid_battle_end) is the rule; this is for a guest whose fight never came or ended without
   that script's part (its raid on for ever held playing together off: the guest stayed in the boss's room,
   "players 1 guest 0", while the host was back in the adventure). 1 when it ended the raid */
#define HOST_AWAY_FRAMES 300
#define HOST_UNSEEN_FRAMES 3600
static int hostRaidOver(void) {
    static unsigned sNoHost;
    const SsPeer* host;
    if (sFromHost && portStateSyncPartyRole() != 2 && gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() &&
        !gp->inBattle) {
        /* a host's raid whose host is gone (the link down for good, or the room left): its end is never coming
           from there. Before, the guest's party role of 0 skipped every check here, and its raid's script started
           a fight of this game's own: a guest dropped mid-raid stood in the boss's room fighting alone after the
           host had won (cov_online_party_drop_raid_pad). Two seconds on end, not a relink's blip */
        if (++sNoHost < 120) {
            return 0;
        }
        sNoHost = 0;
        printf("[raid] the host's game is gone: this game's raid ends too\n");
        fflush(stdout);
        finish(2);
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
        sReturnPosAsked = sReturnMap[0] != '\0';
        return 1;
    }
    sNoHost = 0;
    if (portStateSyncPartyRole() != 2 || gp == NULL || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp->inBattle) {
        return 0;
    }
    host = ssPeerOf(1);
    if (!host->valid) {
        return 0;
    }
    if (strncmp(host->map, kBosses[sSt.boss].map, sizeof(host->map)) == 0) {
        sHostSeen = 1;
        sHostAway = 0;
        return 0;
    }
    if (host->seq != SEQ_GAME || host->inBattle || host->map[0] == '\0') {
        return 0;
    }
    if (++sHostAway < (sHostSeen ? HOST_AWAY_FRAMES : HOST_UNSEEN_FRAMES)) {
        return 0;
    }
    {
        static char map[sizeof(((SsPeer*)0)->map) + 1]; /* (static: seqSetSeq keeps the pointer) */
        snprintf(map, sizeof(map), "%.*s", (int)sizeof(host->map), host->map);
        printf("[raid] the host's game is back in %s, out of the boss's room: this game's raid ends too\n", map);
        fflush(stdout);
        finish(2);
        if (!ssMapNameOk(map, sizeof(map))) {
            /* (the host's word is another program's: a name not of this game's world goes where a raid ends) */
            snprintf(map, sizeof(map), "%s", sReturnMap[0] != '\0' ? sReturnMap : "gor_01");
        }
        if (strcmp(gp->currentMapName, map) != 0) {
            marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
            seqSetSeq(SEQ_MAP_CHANGE, map, NULL);
        }
    }
    return 1;
}

/* Back where the raid began (as a mode's end, modes_aurora.c returnToSpot): the map change alone left Mario at
 * the room's default entry, in gor_01 behind the plaza's gallows, back to the camera (r37 mm_raid_end) */
static void returnToSpot(void) {
    PartyEntry* party;
    int i;
    if (!sReturnPosAsked || gp == NULL || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp->inBattle || sSt.active) {
        return;
    }
    if (strcmp(gp->currentMapName, sReturnMap) != 0) {
        sReturnPosAsked = 0; /* (somewhere else: a Game Over's file loaded, the host's room) */
        return;
    }
    if (!marioChkCtrl()) {
        return;
    }
    sReturnPosAsked = 0;
    marioGetPtr()->position = sReturnPos;
    for (i = 0; i < 2; i++) {
        if ((party = partyGetPtr(i == 0 ? partyCtrlNo : 1)) != NULL) {
            party->position = sReturnPos;
        }
    }
    printf("[raid] back at %.0f %.0f %.0f in %s\n", sReturnPos.x, sReturnPos.y, sReturnPos.z, sReturnMap);
    fflush(stdout);
}

/* --- Showdown's lobbies (raid.h) -------------------------------------------------------- */

const char* portOnlineMenuName(void); /* online_prefs.cpp: the player's name online */

static PortRaidLobby sLobby;
static const char* sLobbyNote = "";

/* a lobby step's outcome after the menu closed (a search answered, the room gone): said over the game too */
static void lobbySay(const char* note) {
    sLobbyNote = note != NULL ? note : "";
    if (sLobbyNote[0] != '\0') {
        portCoopNotice(sLobbyNote);
    }
}
static unsigned sLobbyFrames;  /* the host's clock: frames since the lobby opened (or was taken on) */
static int sLobbyStartAsked;
static int sLobbyWasHost;
static unsigned sLobbyAlone;   /* frames out of any room while in a lobby: it ended */
static int sLobbyQuickWatch;
static unsigned sLobbySearch;  /* frames since the list was asked for */
static int sLobbyBoardOnly;    /* the search only fills the board (no join) */
static PortRaidBoardEntry sBoard[PORT_RAID_BOARD_MAX];
static int sBoardCount = -1;   /* -1 never asked */
static int sBoardWeek = -1;
static unsigned lobbyLimit(void);
static void leaveHub(void);

int portRaidBoardCount(void) {
    return sBoardWeek == portRaidWeek() ? sBoardCount : -1;
}

const PortRaidBoardEntry* portRaidBoardAt(int i) {
    return i >= 0 && i < sBoardCount ? &sBoard[i] : NULL;
}

/* "<CODE> <PLAYING>/<MAX> <NAME>" lines after "rooms <N>": the board (the name %-encoded by the relay) */
static void boardRead(const char* text) {
    const char* line = strchr(text, '\n');
    sBoardCount = 0;
    sBoardWeek = portRaidWeek();
    while (line != NULL && line[1] != '\0' && sBoardCount < PORT_RAID_BOARD_MAX) {
        PortRaidBoardEntry* e = &sBoard[sBoardCount];
        char name[96] = "";
        int k = 0;
        const char* c;
        line++;
        memset(e, 0, sizeof(*e));
        if (sscanf(line, "%15s %d/%d %95s", e->code, &e->players, &e->max, name) >= 3 &&
            e->players >= 0 && e->max > 0 && e->max <= 8) {
            for (c = name; *c != '\0' && k < (int)sizeof(e->name) - 1; c++) {
                unsigned char ch = (unsigned char)*c;
                if (c[0] == '%' && c[1] != '\0' && c[2] != '\0') {
                    char hex[3] = {c[1], c[2], 0};
                    ch = (unsigned char)strtol(hex, NULL, 16);
                    c += 2;
                }
                if (ch < 0x20 || ch == 0x7F || ch == '<' || ch == '>' || ch == '{' || ch == '}' || ch == '\\' ||
                    ch == '%') {
                    continue;
                }
                e->name[k++] = (char)ch;
            }
            e->name[k] = '\0';
            sBoardCount++;
        }
        line = strchr(line, '\n');
    }
}

const PortRaidLobby* portRaidLobby(void) {
    return &sLobby;
}

const char* portRaidLobbyNote(void) {
    return sLobbyNote;
}

static void lobbyTag(void) {
    char tag[12];
    snprintf(tag, sizeof(tag), "-raid%d", portRaidWeek());
    portStateSyncListTag(tag);
}

static void lobbyClear(void) {
    portStateSyncListTag("");
    portStateSyncListAs("");
    portStateSyncWatchNext(0);
    memset(&sLobby, 0, sizeof(sLobby));
    sLobbyFrames = 0;
    sLobbyStartAsked = 0;
    sLobbyAlone = 0;
}

static const char* lobbyRefusal(void) {
    if (!portRaidV2On()) {
        return "Raid lobbies are Showdown's.";
    }
    if (gp == NULL || seqGetSeq() != SEQ_GAME) {
        return "Start it in the field, with a file loaded.";
    }
    if (sLobby.state != PORT_RAID_LOBBY_OFF) {
        return "You're in a raid lobby already.";
    }
    if (portStateSyncCode()[0] != '\0' || portStateSyncLinked()) {
        return "You're in an online room: start the raid from Raid boss there, or leave the room first.";
    }
    return NULL;
}

int portRaidLobbyOpen(int listed, const char** why) {
    const char* name = portOnlineMenuName();
    sLobbyNote = "";
    if ((*why = lobbyRefusal()) != NULL) {
        return 0;
    }
    leaveHub();
    lobbyTag();
    portStateSyncListAs(listed ? (name != NULL && name[0] != '\0' ? name : "Raid") : "");
    portStateSyncWatchNext(0);
    if (!portStateSyncHost(0, 0)) {
        *why = portStateSyncNote()[0] != '\0' ? portStateSyncNote() : "The lobby couldn't open.";
        lobbyClear();
        return 0;
    }
    sLobby.state = PORT_RAID_LOBBY_OPEN;
    sLobby.host = 1;
    sLobby.listed = listed != 0;
    sLobby.players = 1;
    sLobby.secondsLeft = (int)(lobbyLimit() / 60u);
    sLobbyFrames = 0;
    sLobbyWasHost = 1;
    printf("[raid] lobby opened (%s), week %d\n", listed ? "listed" : "friends only", portRaidWeek());
    fflush(stdout);
    return 1;
}

/* a hub's link is the relay's one connection: a lobby step taken in a hub leaves it first */
static void leaveHub(void) {
    if (portHubState() != PORT_HUB_OFF) {
        printf("[raid] lobby: leaving the hub for the lobby\n");
        fflush(stdout);
        portHubLeave();
    }
}

int portRaidLobbyJoin(const char* code, int watch, const char** why) {
    sLobbyNote = "";
    if ((*why = lobbyRefusal()) != NULL) {
        return 0;
    }
    if (code == NULL || code[0] == '\0') {
        *why = "That lobby is gone: refresh the board.";
        return 0;
    }
    leaveHub();
    lobbyTag();
    printf("[raid] lobby: joining %s%s\n", code, watch ? " to watch" : "");
    fflush(stdout);
    portStateSyncWatchNext(watch != 0);
    if (!portStateSyncJoin(code)) {
        *why = portStateSyncNote()[0] != '\0' ? portStateSyncNote() : "That lobby couldn't be joined.";
        lobbyClear();
        return 0;
    }
    sLobby.state = PORT_RAID_LOBBY_OPEN;
    sLobby.host = 0;
    sLobby.listed = 1;
    sLobby.watch = watch != 0;
    sLobby.players = 1;
    sLobby.secondsLeft = -1;
    sLobbyWasHost = 0;
    return 1;
}

static int startSearch(int watch, int boardOnly, const char** why) {
    char version[48];
    sLobbyNote = "";
    if (sLobby.state == PORT_RAID_LOBBY_SEARCHING && sLobbyBoardOnly && !boardOnly) {
        lobbyClear();
    }
    if ((*why = lobbyRefusal()) != NULL) {
        return 0;
    }
    if (!boardOnly) {
        lobbyTag();
        snprintf(version, sizeof(version), "%s", portStateSyncListVersionTagged());
    } else {
        snprintf(version, sizeof(version), "sync-p%d-raid%d", PORT_SYNC_PROTOCOL, portRaidWeek());
    }
    sLobby.state = PORT_RAID_LOBBY_SEARCHING;
    sLobby.watch = watch != 0;
    sLobbyQuickWatch = watch != 0;
    sLobbyBoardOnly = boardOnly;
    sLobbySearch = 0;
    if (getenv("TTYD_SYNC_TEST_RELAY") == NULL) {
        portRaidLobbyFetch(version); /* (raid.cpp: https, off the game's thread) */
    }
    printf("[raid] lobby: looking for this week's lobbies (%s)%s\n", version,
           boardOnly ? " for the board" : watch ? " to watch" : "");
    fflush(stdout);
    return 1;
}

int portRaidLobbyQuick(int watch, const char** why) {
    return startSearch(watch, 0, why);
}

int portRaidBoardRefresh(const char** why) {
    return startSearch(0, 1, why);
}

void portRaidLobbyStartNow(void) {
    if ((sLobby.state == PORT_RAID_LOBBY_OPEN || sLobby.state == PORT_RAID_LOBBY_DONE) && sLobby.host) {
        sLobbyStartAsked = 1;
    }
}

void portRaidLobbyLeave(void) {
    if (sLobby.state == PORT_RAID_LOBBY_OFF) {
        return;
    }
    printf("[raid] lobby left\n");
    fflush(stdout);
    if (portStateSyncCode()[0] != '\0') {
        portStateSyncLeave(); /* (a host's Leave passes the room on to a player in it: succession) */
    }
    lobbyClear();
}

/* the list's first lobby with a place ("<CODE> <PLAYING>/<MAX> <NAME>" lines after "rooms <N>"): 1 and its code */
static int lobbyPick(const char* text, char* code, size_t cap) {
    const char* line = strchr(text, '\n');
    while (line != NULL && line[1] != '\0') {
        char c[24];
        int playing = 0, max = 0;
        line++;
        if (sscanf(line, "%23s %d/%d", c, &playing, &max) == 3 && playing < max) {
            snprintf(code, cap, "%s", c);
            return 1;
        }
        line = strchr(line, '\n');
    }
    return 0;
}

static void lobbySearchFrame(void) {
    static char text[2048];
    char code[24];
    int got = 0;
    const char* why = NULL;
    sLobbySearch++;
    if (getenv("TTYD_SYNC_TEST_RELAY") != NULL) {
        got = portStateSyncTestRoomList(portStateSyncListVersionTagged(), text, sizeof(text)) ? 1 : -1;
    } else {
        got = portRaidLobbyFetched(text, (int)sizeof(text));
        if (got == 0 && sLobbySearch > 20u * 60u) {
            got = -1; /* (20 s and no answer) */
        }
    }
    if (got == 0) {
        return;
    }
    sLobby.state = PORT_RAID_LOBBY_OFF;
    if (got > 0) {
        boardRead(text);
        printf("[raid] lobby: the board has %d lobby(s)\n", sBoardCount);
        fflush(stdout);
    }
    if (sLobbyBoardOnly) {
        if (got < 0) {
            lobbySay("The lobby list couldn't be reached.");
        }
        lobbyClear();
        return;
    }
    if (got > 0 && lobbyPick(text, code, sizeof(code))) {
        if (!portRaidLobbyJoin(code, sLobbyQuickWatch, &why)) {
            lobbyClear();
            lobbySay(why != NULL ? why : "That lobby couldn't be joined.");
        }
        return;
    }
    if (sLobbyQuickWatch) {
        lobbySay(got > 0 ? "No raid to watch right now." : "The lobby list couldn't be reached.");
        lobbyClear();
        return;
    }
    /* nobody's lobby open: this player's own, listed, for the next to find (alone, it plays solo) */
    printf("[raid] lobby: none open%s: opening one\n", got > 0 ? "" : " (the list couldn't be reached)");
    fflush(stdout);
    lobbyClear();
    if (!portRaidLobbyOpen(1, &why)) {
        lobbySay(why);
    } else {
        lobbySay("No lobby was open: yours is, for others to find.");
    }
}

/* each game frame: the search, the host's clock and its start, the lobby's end */
static unsigned lobbyLimit(void) {
    const char* secs = getenv("TTYD_RAID_LOBBY_SECS"); /* tests: a shorter clock */
    return (secs != NULL && atoi(secs) > 0 ? (unsigned)atoi(secs) : PORT_RAID_LOBBY_SECONDS) * 60u;
}

/* tests: $TTYD_RAID_LOBBY=<open|friends|quick|watch>:<frame>: that step, as its Start menu row does, at that
   game frame (the rows themselves: the scenarios that press them) */
static void lobbyTestFrame(void) {
    static int sDone;
    static unsigned sFrames;
    const char* spec = getenv("TTYD_RAID_LOBBY");
    const char* colon;
    const char* why = NULL;
    int ok;
    if (sDone || spec == NULL || (colon = strchr(spec, ':')) == NULL) {
        return;
    }
    if (++sFrames < (unsigned)atoi(colon + 1) || gp == NULL || seqGetSeq() != SEQ_GAME || !portPartyFieldReady()) {
        return;
    }
    sDone = 1;
    if (strncmp(spec, "open", 4) == 0 || strncmp(spec, "friends", 7) == 0) {
        ok = portRaidLobbyOpen(spec[0] == 'o', &why);
    } else {
        ok = portRaidLobbyQuick(strncmp(spec, "watch", 5) == 0, &why);
    }
    if (!ok) {
        printf("[raid] lobby test step refused: %s\n", why != NULL ? why : "?");
        fflush(stdout);
    }
}

static void lobbyFrame(void) {
    const int inRoom = portStateSyncCode()[0] != '\0';
    static int sHubWas = PORT_HUB_OFF;
    lobbyTestFrame();
    {
        /* in a hub: its raid board asked for once as the player comes in (never polled) */
        const int hub = portHubState();
        if (hub == PORT_HUB_IN && sHubWas != PORT_HUB_IN && portRaidV2On() && sLobby.state == PORT_RAID_LOBBY_OFF) {
            const char* why = NULL;
            (void)portRaidBoardRefresh(&why);
        }
        sHubWas = hub;
    }
    if (sLobby.state == PORT_RAID_LOBBY_OFF) {
        return;
    }
    if (gp == NULL || seqGetSeq() == SEQ_TITLE) {
        portRaidLobbyLeave();
        return;
    }
    if (sLobby.state == PORT_RAID_LOBBY_SEARCHING) {
        lobbySearchFrame();
        return;
    }
    sLobby.players = portStateSyncPlayersNow();
    if (sLobby.players < 1) {
        sLobby.players = 1;
    }
    snprintf(sLobby.code, sizeof(sLobby.code), "%s", portStateSyncCode());
    if (!inRoom) {
        if (++sLobbyAlone > 10u * 60u) { /* (out of the room 10 s: it ended, or this game was put out) */
            printf("[raid] lobby over: no longer in its room\n");
            fflush(stdout);
            lobbySay(portStateSyncNote()[0] != '\0' ? portStateSyncNote() : "The lobby closed.");
            lobbyClear();
        }
        return;
    }
    sLobbyAlone = 0;
    sLobby.host = ssNetIsHost();
    if (sLobby.host && !sLobbyWasHost) {
        sLobbyWasHost = 1;
        sLobbyFrames = 0; /* (the room passed to this game: its clock starts anew) */
        printf("[raid] lobby: this game took the lobby on\n");
        fflush(stdout);
    }
    if (sSt.active) {
        sLobby.state = PORT_RAID_LOBBY_PLAYING;
        sLobby.secondsLeft = -1;
        return;
    }
    if (sLobby.state == PORT_RAID_LOBBY_PLAYING) {
        sLobby.state = PORT_RAID_LOBBY_DONE; /* (its raid over: the host may start another; nobody's clock) */
        sLobbyStartAsked = 0;
    }
    if (!sLobby.host) {
        sLobby.secondsLeft = -1;
        return;
    }
    if (sLobby.state == PORT_RAID_LOBBY_OPEN) {
        const unsigned limit = lobbyLimit();
        sLobbyFrames++;
        sLobby.secondsLeft = sLobbyFrames >= limit ? 0 : (int)((limit - sLobbyFrames + 59u) / 60u);
        if (sLobby.players >= 4 || sLobbyFrames >= limit) {
            sLobbyStartAsked = 1;
        }
    } else {
        sLobby.secondsLeft = -1;
    }
    if (sLobbyStartAsked && !sAsk) {
        const char* why = NULL;
        if (portRaidRefusal() == NULL && portPartyFieldReady() && portRaidStart(&why)) {
            sLobbyStartAsked = 0;
            printf("[raid] lobby: the raid starts with %d player(s)\n", sLobby.players);
            fflush(stdout);
        }
        /* (else: tried again each frame until Mario is free in the field) */
    }
}

/* the results screen's buttons (showResultsV2): Raid again starts it again (a lobby's host: with everyone in it);
   Modes and Leave are the kit's */
static int resultsAct(unsigned action) {
    if (action == PORT_RESULTS_RETRY) {
        const char* why = NULL;
        if (sLobby.state != PORT_RAID_LOBBY_OFF) {
            portRaidLobbyStartNow();
        } else if (!portRaidStart(&why)) {
            portCoopNotice(why != NULL ? why : "Not now.");
        }
        return 1;
    }
    return 0;
}

/* after marioStMain, each frame of the game */
static void frameHook(void) {
    lobbyFrame();
    returnToSpot();
    portModeRunRaidFrame(sSt.active); /* (tests: $TTYD_MODERUN's lines for the raid, port/include/port/moderun.h) */
    if (__atomic_exchange_n(&sAskThread, 0, __ATOMIC_SEQ_CST)) {
        const char* why = NULL;
        if (!portRaidStart(&why)) {
            printf("[raid] not started: %s\n", why);
            fflush(stdout);
            __atomic_store_n(&sAskRefusal, why != NULL ? why : "Not now.", __ATOMIC_SEQ_CST);
            portCoopNotice(why != NULL ? why : "Not now."); /* (the page is closed by now: said over the game too) */
        }
    }
    /* $TTYD_RAID_TEST: a raid asked for 30 s in (tests; with TTYD_RAID_SOLO for one player) */
    static int sTest = -1;
    if (sTest < 0) {
        sTest = getenv("TTYD_RAID_TEST") != NULL;
    }
    if (sTest) {
        static int sTested;
        static unsigned sFrames;
        const char* why = NULL;
        if (!sTested && ++sFrames > 1800 && gp != NULL && seqGetSeq() == SEQ_GAME) {
            sTested = 1;
            if (!portRaidStart(&why)) {
                printf("[raid] test not started: %s\n", why);
            }
        }
    }
    if (sAsk) {
        if (gp == NULL || seqGetSeq() != SEQ_GAME || sSt.active || otherModeRuns()) {
            sAsk = 0;
        } else if (portPartyFieldReady()) {
            sAsk = 0;
            begin(-1, 0);
        }
    }
    {
        /* under sync, a guest: the host's raid is this game's too */
        int week, players;
        /* (a game still loading, changing rooms or in a battle takes it once it's free: portStateSyncRaidTake
           keeps it 20 s) */
        if (gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle &&
            portStateSyncRaidTake(&week, &players)) {
            if (week < 0 || week >= 1000000) {
                week = portRaidWeek();
            }
            if (players < 1) {
                players = 1;
            } else if (players > 4) {
                players = 4;
            }
            if (sSt.active || otherModeRuns()) {
                printf("[raid] the host started one, but this game is busy: not joined\n");
                fflush(stdout);
            } else {
                printf("[raid] the host started one: joining\n");
                begin(week, players);
                sFromHost = 1;
            }
        }
    }
    if (!sSt.active) {
        return;
    }
    {
        const int seq = seqGetSeq();
        if (seq == SEQ_GAME_OVER || seq == SEQ_TITLE) {
            finish(2);
            return;
        }
    }
    if (hostRaidOver()) {
        return;
    }
    if (gp != NULL && gp->inBattle && sBattleOn) {
        sSt.frames++;
        if (sSt.v2) {
            frameV2();
        }
    } else if (sSt.inFight && !(gp != NULL && gp->inBattle)) {
        sSt.inFight = 0;
    }
    snapshot();
}

void portRaidInit(void) {
    static int sDone;
    int i;
    if (sDone) {
        return;
    }
    sDone = 1;
    for (i = 0; i < BOSSES; i++) {
        portModsAddHostMap(kBosses[i].map, raid_map_init, kBosses[i].files);
    }
    /* Magnus 2.0's speeches are in his room's text (aji_14), not the ground's
     * ("No messages." before the fight) */
    portModsSetHostMapText("aji_r0", "aji_14");
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(0, kSlot_Btl_UnitSetup, (void*)unitSetupPre);
    portModHostAddHook(1, kSlot_BtlUnit_Entry, (void*)entryPost);
    portModHostAddHook(0, kSlot_BattleCheckDamage, (void*)checkDamagePre);
    portModHostAddHook(1, kSlot_BattleCalculateDamage, (void*)damagePost);
}
