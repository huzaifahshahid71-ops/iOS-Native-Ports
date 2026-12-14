/* The Wrapped counters (port/include/port/wrapped.h): what the lifetime stats didn't count yet, in Paper Cut's
 * own save words (PORT_GSW_WRAPPED_*, port/include/port/save_words.h), so they go wherever the save goes.
 *
 * The words, from PORT_GSW_WRAPPED_FIRST (two-byte counts low byte first, each stopping at its top):
 *   +0   the Game Overs (2 bytes)
 *   +2   each partner's battles and moves, party ids 1-7 (2 bytes each): a battle over credits the partner in
 *        it then, one for the battle and one for each of its moves (the act record's)
 *   +16  each story boss's tries (1 byte each, kBosses): a battle started with the boss in it
 *   +38  the badges' halvings so far
 *   +39  the battles each of the game's badges was worn in (1 byte each, BADGE_MIN up): when one would pass
 *        255, every badge's count is halved first (and +38 counts it), so the most-worn stays the most-worn
 *
 * A count never goes back (wrapped.h): sLive keeps them as this frame has them, for the file being played (its
 * slot and name), and any word found lower is put back (a Game Over's Continue, a state loaded, a rewind). Only
 * while the file is counted (portStatsCountsFile) and never online (the save's words are state sync's). */
#include "port/wrapped.h"
#include "port/save_words.h"
#include "port/stats.h"
#include "port/statesync.h"
#include "port/replay.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/mode_lending.h"
#endif
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    W_GAME_OVERS = 0,
    W_PARTNERS = 2,
    W_BOSSES = 16,
    W_BADGE_HALVINGS = W_BOSSES + PORT_WRAPPED_BOSSES,
    W_BADGES = W_BADGE_HALVINGS + 1,
    W_SIZE = W_BADGES + BADGE_COUNT,
};
_Static_assert(W_PARTNERS + 2 * 7 == W_BOSSES, "the partners' words");
_Static_assert(PORT_GSW_WRAPPED_LAST - PORT_GSW_WRAPPED_FIRST + 1 == W_SIZE, "save_words.h's WRAPPED range");

/* the story's bosses whose tries count: the unit kinds that make a battle that boss's (the first names it) */
static const short kBosses[PORT_WRAPPED_BOSSES][2] = {
    {UNIT_LORD_CRUMP_PROLOGUE, 0},
    {UNIT_BLOOPER, 0},
    {UNIT_GOLD_FUZZY, 0},
    {UNIT_HOOKTAIL, 0},
    {UNIT_BELDAM_CHAPTER2, UNIT_MARILYN_CHAPTER2},
    {UNIT_MAGNUS, 0},
    {UNIT_MACHO_GRUBBA, 0},
    {UNIT_RAWK_HAWK, 0},
    {UNIT_BOWSER_CHAPTER3, 0},
    {UNIT_ATOMIC_BOO, 0},
    {UNIT_DOOPLISS_CHAPTER4_FIGHT1, UNIT_DOOPLISS_CHAPTER4_FIGHT2},
    {UNIT_CORTEZ, 0},
    {UNIT_LORD_CRUMP_CHAPTER5, 0},
    {UNIT_SMORG, 0},
    {UNIT_MAGNUS2_0, 0},
    {UNIT_GLOOMTAIL, 0},
    {UNIT_BELDAM_CHAPTER8, UNIT_MARILYN_CHAPTER8},
    {UNIT_DOOPLISS_CHAPTER8, 0},
    {UNIT_BOWSER_CHAPTER8, UNIT_KAMMY_KOOPA},
    {UNIT_GRODUS, 0},
    {UNIT_SHADOW_QUEEN_PEACH, 0}, /* (her first form: the second, a battle of its own, follows it every try) */
    {UNIT_BONETAIL, 0},
};

static u8 sLive[W_SIZE];
static int sLiveFor; /* sLive is this file's (its slot and name below) */
static int sSlot = -1;
static char sName[20];

static u8* words(void) {
    return gp != NULL ? &gp->gsw[PORT_GSW_WRAPPED_FIRST] : NULL;
}

/* $TTYD_WRAPPED_COUNT=1 (tests): a game booted into a map (no file loaded) counted as a file */
static int testCount(void) {
    static int sRead, sOn;
    if (!sRead) {
        sRead = 1;
        sOn = getenv("TTYD_WRAPPED_COUNT") != NULL && atoi(getenv("TTYD_WRAPPED_COUNT")) != 0;
    }
    return sOn;
}

/* counted now: this file's, and not online */
static int counting(void) {
    return gp != NULL && (portStatsCountsFile() || (testCount() && pouchGetPtr() != NULL)) &&
           !portStateSyncOn() && !portReplayActive();
}

/* a story battle of the file's own (no mode's lent loadout, map or words) */
static int filesOwn(void) {
#ifdef TTYD_BACKEND_AURORA
    return portModeLending() == 0;
#else
    return 1;
#endif
}

static unsigned get16(const u8* w, int at) {
    return (unsigned)w[at] | (unsigned)w[at + 1] << 8;
}

static void put16(u8* w, int at, unsigned v) {
    w[at] = (u8)(v & 0xFF);
    w[at + 1] = (u8)(v >> 8);
}

static void add16(u8* w, int at, unsigned n) {
    const unsigned v = get16(w, at) + n;
    put16(w, at, v > 0xFFFF ? 0xFFFF : v);
}

/* a change made: sLive has it at once (the next frame's check then finds nothing lower) */
static void changed(void) {
    const u8* w = words();
    if (w != NULL && sLiveFor) {
        memcpy(sLive, w, sizeof(sLive));
    }
}

void portWrappedFileLoaded(void) {
    char name[20];
    const int slot = gp != NULL ? (int)gp->lastSlot : -1;
    snprintf(name, sizeof(name), "%.16s", gp != NULL ? (const char*)gp->playerName : "");
    /* another file, or a new game (the story not begun): its words as the save has them */
    if (gp == NULL || slot != sSlot || strcmp(name, sName) != 0 || swByteGet(GSW_STORY_PROGRESS) == 0) {
        sLiveFor = 0;
    }
    sSlot = slot;
    snprintf(sName, sizeof(sName), "%s", name);
}

void portWrappedFrame(void) {
    u8* w = words();
    const SequenceType seq = seqGetSeq();
    int i, fixed = 0;
    if (w == NULL || (seq != SEQ_GAME && seq != SEQ_BATTLE) || !counting()) {
        return;
    }
    if (!sLiveFor) {
        memcpy(sLive, w, sizeof(sLive));
        sLiveFor = 1;
        return;
    }
    /* nothing goes back: the two-byte counts, the bosses' tries; the badges as a whole when halved since */
    for (i = W_GAME_OVERS; i < W_BOSSES; i += 2) {
        if (get16(w, i) < get16(sLive, i)) {
            put16(w, i, get16(sLive, i));
            fixed++;
        }
    }
    for (i = W_BOSSES; i < W_BADGE_HALVINGS; i++) {
        if (w[i] < sLive[i]) {
            w[i] = sLive[i];
            fixed++;
        }
    }
    if (w[W_BADGE_HALVINGS] < sLive[W_BADGE_HALVINGS]) {
        memcpy(&w[W_BADGE_HALVINGS], &sLive[W_BADGE_HALVINGS], 1 + BADGE_COUNT);
        fixed++;
    } else if (w[W_BADGE_HALVINGS] == sLive[W_BADGE_HALVINGS]) {
        for (i = W_BADGES; i < W_SIZE; i++) {
            if (w[i] < sLive[i]) {
                w[i] = sLive[i];
                fixed++;
            }
        }
    }
    if (fixed > 0) {
        printf("[wrapped] %d counts put back (the file's words were from before)\n", fixed);
        fflush(stdout);
    }
    memcpy(sLive, w, sizeof(sLive));
}

void portWrappedGameOver(void) {
    u8* w = words();
    if (w == NULL || !counting() || !filesOwn()) {
        return;
    }
    add16(w, W_GAME_OVERS, 1);
    changed();
    printf("[wrapped] Game Over %u\n", get16(w, W_GAME_OVERS));
    fflush(stdout);
}

void portWrappedBattleStart(void) {
    BattleWork* wp = _battleWorkPointer;
    u8* w = words();
    int seen[PORT_WRAPPED_BOSSES];
    int i, b;
    if (w == NULL || wp == NULL || !counting() || !filesOwn()) {
        return;
    }
    memset(seen, 0, sizeof(seen));
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        if (u == NULL || u->alliance != 1) {
            continue;
        }
        for (b = 0; b < PORT_WRAPPED_BOSSES; b++) {
            if (!seen[b] && (u->currentKind == kBosses[b][0] || (kBosses[b][1] != 0 && u->currentKind == kBosses[b][1]))) {
                seen[b] = 1;
                if (w[W_BOSSES + b] < 0xFF) {
                    w[W_BOSSES + b]++;
                }
                printf("[wrapped] boss %d tried %d times\n", b, w[W_BOSSES + b]);
                fflush(stdout);
            }
        }
    }
    changed();
}

static int partyIdOf(int kind) {
    int p;
    for (p = 1; p <= 7; p++) {
        if ((int)BattleTransPartyIdToUnitKind(p) == kind) {
            return p;
        }
    }
    return 0;
}

void portWrappedBattleOver(BattleWork* wp, int result) {
    u8* w = words();
    PouchData* pouch = pouchGetPtr();
    BattleUnit* partner;
    u8 worn[BADGE_COUNT];
    int i, p, n;
    if (w == NULL || wp == NULL || pouch == NULL || (result != 1 && result != 3 && result != 4) || !counting() ||
        !filesOwn()) {
        return;
    }
    /* the partner in it: a battle, and its moves */
    partner = BattleGetPartyPtr(wp);
    p = partner != NULL ? partyIdOf((int)partner->currentKind) : 0;
    if (p > 0) {
        add16(w, W_PARTNERS + 2 * (p - 1),
              1u + wp->actRecord.partnerAttackMoves + wp->actRecord.partnerSupportMoves);
    }
    /* the game's badges worn (each kind once) */
    memset(worn, 0, sizeof(worn));
    for (i = 0; i < MAX_BADGES; i++) {
        const int id = pouch->equippedBadges[i];
        if (id >= BADGE_MIN && id < BADGE_MAX) {
            worn[id - BADGE_MIN] = 1;
        }
    }
    for (i = 0; i < BADGE_COUNT; i++) {
        if (worn[i] && w[W_BADGES + i] == 0xFF) {
            int k;
            for (k = 0; k < BADGE_COUNT; k++) {
                w[W_BADGES + k] >>= 1;
            }
            if (w[W_BADGE_HALVINGS] < 0xFF) {
                w[W_BADGE_HALVINGS]++;
            }
            break;
        }
    }
    n = 0;
    for (i = 0; i < BADGE_COUNT; i++) {
        if (worn[i]) {
            w[W_BADGES + i]++;
            n++;
        }
    }
    changed();
    printf("[wrapped] battle over (%d): partner %d, %d badges worn\n", result, p, n);
    fflush(stdout);
}

/* tests ($TTYD_STATS_SEED, stats_pc.c): one of the file's words set as a played file has it. "game_overs", "partner<1-7>"
   (battles and moves), "boss<0-21>" (tries, kBosses' order), "badge<item id>" (battles worn). 0: not a Wrapped key */
int portWrappedTestSeed(const char* key, int value) {
    u8* w = words();
    int n;
    if (w == NULL || value < 0) {
        return 0;
    }
    if (strcmp(key, "game_overs") == 0) {
        put16(w, W_GAME_OVERS, value > 0xFFFF ? 0xFFFF : (unsigned)value);
    } else if (sscanf(key, "partner%d", &n) == 1 && n >= 1 && n <= 7) {
        put16(w, W_PARTNERS + 2 * (n - 1), value > 0xFFFF ? 0xFFFF : (unsigned)value);
    } else if (sscanf(key, "boss%d", &n) == 1 && n >= 0 && n < PORT_WRAPPED_BOSSES) {
        w[W_BOSSES + n] = (u8)(value > 0xFF ? 0xFF : value);
    } else if (sscanf(key, "badge%d", &n) == 1 && n >= BADGE_MIN && n < BADGE_MIN + BADGE_COUNT) {
        w[W_BADGES + n - BADGE_MIN] = (u8)(value > 0xFF ? 0xFF : value);
    } else {
        return 0;
    }
    changed();
    return 1;
}

/* --- the card's numbers --- */

int portWrappedGameOvers(void) {
    const u8* w = words();
    return w != NULL ? (int)get16(w, W_GAME_OVERS) : 0;
}

int portWrappedFavouritePartner(int* count) {
    const u8* w = words();
    unsigned best = 0;
    int p, who = 0;
    for (p = 1; w != NULL && p <= 7; p++) {
        const unsigned n = get16(w, W_PARTNERS + 2 * (p - 1));
        if (n > best) {
            best = n;
            who = p;
        }
    }
    if (count != NULL) {
        *count = (int)best;
    }
    return who;
}

int portWrappedTopBadge(int* battles) {
    const u8* w = words();
    int i, best = 0, who = 0;
    for (i = 0; w != NULL && i < BADGE_COUNT; i++) {
        if (w[W_BADGES + i] > best) {
            best = w[W_BADGES + i];
            who = BADGE_MIN + i;
        }
    }
    if (battles != NULL) {
        const int halvings = w != NULL ? w[W_BADGE_HALVINGS] : 0;
        *battles = halvings >= 16 ? 0x7FFFFFFF / 2 : best << halvings;
    }
    return who;
}

int portWrappedTopBoss(int* tries) {
    const u8* w = words();
    int b, best = 0, who = -1;
    for (b = 0; w != NULL && b < PORT_WRAPPED_BOSSES; b++) {
        if (w[W_BOSSES + b] > best) { /* (a tie: the earlier boss) */
            best = w[W_BOSSES + b];
            who = b;
        }
    }
    if (tries != NULL) {
        *tries = best;
    }
    return who;
}

int portWrappedBossKind(int boss) {
    return boss >= 0 && boss < PORT_WRAPPED_BOSSES ? kBosses[boss][0] : 0;
}
