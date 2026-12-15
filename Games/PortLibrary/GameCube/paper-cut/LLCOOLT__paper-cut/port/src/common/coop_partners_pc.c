/* Co-op players' own partners and levels (port/include/port/coop_partners.h, docs/PLAYERS.md "Own partners"):
 * players 2-4's level, Star Points, HP, FP and BP, their Star Points from a battle, their level-ups, and the
 * lines kept in the save file's Paper Cut block. The battle's hooks are port/src/aurora/coop_partners_aurora.c;
 * player 2's own partner in the field is second_player_pc.c's.
 *
 * Everything here follows from the game's state and the players' input on this computer (the feature is off
 * online and in replays). The state is in the save-state section (CMakeLists.txt), so a save state keeps it. */
#include "port/coop_partners.h"
#include "port/brothers.h"
#include "port/gameplus.h"
#include "port/labs.h"
#include "port/players.h"
#include "port/replay.h"
#include "port/rules.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/versus.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/seqdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "system.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void portCoopNoticeMade(const char* shown); /* second_player_pc.c: a notice over the picture, already translated */

#define PLAYERS 3 /* players 2-4 */
#define START_HP 10
#define START_FP 5
#define START_BP 3
#define LEVEL_CAP 99
#define HP_CAP 200
#define FP_CAP 200
#define BP_CAP 99

typedef struct {
    int level, sp;
    int hp, maxHp, fp, maxFp, bp;
} Stats;

static struct {
    Stats p[PLAYERS];
    /* this battle's */
    signed char unitPlayer[BATTLE_UNIT_MAX]; /* the partner unit's player (2-4) with own stats, 0 none */
    int exp[PLAYERS];                        /* Star Points each player's own level made of the foes so far */
    int joined[PLAYERS];                     /* their partner fought (stood in the partner's slot) */
    int won;                                 /* the battle is won: a player down gets up with 1 HP */
    int marioPartner;                        /* Mario's own partner (1-7, 0 none) while player 2's took the slot; -1 */
    /* the field */
    int noticeLevel[PLAYERS]; /* a level-up to tell (the level), 0 none */
    int noticeGain[PLAYERS];  /* ... what went up: 0 HP, 1 FP, 2 BP */
    int lastHp, lastFp;       /* Mario's last frame of the field (-1: not known) */
} sC = {.marioPartner = -1, .lastHp = -1, .lastFp = -1};

static char sNoticeText[160]; /* (the notice keeps the pointer) */
static int sNoticeGap;        /* frames before the next level-up notice */

static void defaults(Stats* s) {
    s->level = 1;
    s->sp = 0;
    s->hp = s->maxHp = START_HP;
    s->fp = s->maxFp = START_FP;
    s->bp = START_BP;
}

static void resetAll(void) {
    int i;
    for (i = 0; i < PLAYERS; i++) {
        defaults(&sC.p[i]);
        sC.noticeLevel[i] = 0;
    }
    sC.lastHp = sC.lastFp = -1;
}

static int sReady; /* the stats were set once (a run's first file: level 1) */

static Stats* stats(int player) {
    if (!sReady) {
        sReady = 1;
        resetAll();
    }
    return player >= 2 && player <= 4 ? &sC.p[player - 2] : NULL;
}

int portCoopOwnPartnersOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("coop_own_partners", 0, 0, 1);
    }
    /* (on one screen only: online the host's world would need each guest's stats and partner in its state, and a
       replay's recording hasn't the save's stats) */
    return sOn != NULL && *sOn && portLabOn("coop_partners") && !portStateSyncOn() && !portReplayActive() &&
           !portVersusOn();
}

int portCoopPartnersStats(int player, PortCoopStats* out) {
    const Stats* s = stats(player);
    if (s == NULL || out == NULL) {
        return 0;
    }
    out->level = s->level;
    out->starPoints = s->sp;
    out->hp = s->hp;
    out->maxHp = s->maxHp;
    out->fp = s->fp;
    out->maxFp = s->maxFp;
    out->bp = s->bp;
    return 1;
}

int portCoopPartnersBp(int player) {
    const Stats* s = stats(player);
    return s != NULL && portCoopOwnPartnersOn() ? s->bp : -1;
}

/* --- the save file's Paper Cut block --- */

static int isDefault(const Stats* s) {
    return s->level == 1 && s->sp == 0 && s->hp == START_HP && s->maxHp == START_HP && s->fp == START_FP &&
           s->maxFp == START_FP && s->bp == START_BP;
}

int portCoopPartnersSaveLines(char* out, int cap) {
    int i, n = 0;
    if (out == NULL || cap <= 0) {
        return 0;
    }
    out[0] = '\0';
    for (i = 0; i < PLAYERS; i++) {
        const Stats* s = stats(i + 2);
        char line[96];
        int len;
        if (isDefault(s)) {
            continue; /* (level 1 untouched: nothing to keep, as an old save has nothing) */
        }
        len = snprintf(line, sizeof(line), "coop.p%d=%d,%d,%d,%d,%d,%d,%d\n", i + 2, s->level, s->sp, s->hp, s->maxHp,
                       s->fp, s->maxFp, s->bp);
        if (len <= 0 || n + len >= cap) {
            break; /* (whole lines only) */
        }
        memcpy(out + n, line, (size_t)len + 1);
        n += len;
    }
    return n;
}

static int clampInt(int v, int lo, int hi) {
    return v < lo ? lo : v > hi ? hi : v;
}

void portCoopPartnersLoadBlock(const char* text) {
    const char* at;
    sReady = 1;
    resetAll();
    for (at = text; at != NULL && *at != '\0'; at = strchr(at, '\n'), at = at != NULL ? at + 1 : NULL) {
        int player, v[7];
        Stats* s;
        if (strncmp(at, "coop.p", 6) != 0 ||
            sscanf(at, "coop.p%d=%d,%d,%d,%d,%d,%d,%d", &player, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6]) != 8 ||
            (s = stats(player)) == NULL) {
            continue;
        }
        s->level = clampInt(v[0], 1, LEVEL_CAP);
        s->sp = clampInt(v[1], 0, 99);
        s->maxHp = clampInt(v[3], 1, HP_CAP);
        s->hp = clampInt(v[2], 0, s->maxHp);
        s->maxFp = clampInt(v[5], 0, FP_CAP);
        s->fp = clampInt(v[4], 0, s->maxFp);
        s->bp = clampInt(v[6], 0, BP_CAP);
        printf("[coop] player %d's own stats loaded: level %d, %d SP, HP %d/%d, FP %d/%d, BP %d\n", player, s->level,
               s->sp, s->hp, s->maxHp, s->fp, s->maxFp, s->bp);
        fflush(stdout);
    }
}

void portCoopPartnersNewFile(void) {
    sReady = 1;
    resetAll();
    printf("[coop] a new game: players 2-4 at level 1\n");
    fflush(stdout);
}

/* --- battle --- */

void portCoopPartnersBattleBegin(void) {
    memset(sC.unitPlayer, 0, sizeof(sC.unitPlayer));
    memset(sC.exp, 0, sizeof(sC.exp));
    memset(sC.joined, 0, sizeof(sC.joined));
    sC.won = 0;
    sC.marioPartner = -1;
}

void portCoopPartnersSetUnitPlayer(int unitId, int player) {
    if (unitId >= 0 && unitId < BATTLE_UNIT_MAX) {
        sC.unitPlayer[unitId] = (signed char)(player >= 2 && player <= 4 ? player : 0);
    }
}

int portCoopPartnersUnitPlayer(int unitId) {
    return unitId >= 0 && unitId < BATTLE_UNIT_MAX ? sC.unitPlayer[unitId] : 0;
}

int portCoopPartnersUnitOwn(const void* unitIn) {
    const BattleUnit* unit = (const BattleUnit*)unitIn;
    if (unit == NULL || unit->currentKind < TYPE_PARTNER_MIN || unit->currentKind >= TYPE_PARTNER_MAX ||
        !portCoopOwnPartnersOn()) {
        return 0;
    }
    return portCoopPartnersUnitPlayer((int)unit->unitId);
}

void portCoopPartnersJoined(int player) {
    if (player >= 2 && player <= 4 && !sC.joined[player - 2]) {
        sC.joined[player - 2] = 1;
        printf("[coop] player %d fights this battle with their own partner\n", player);
        fflush(stdout);
    }
}

/* BtlUnit_GetExp's formula (battle_unit.c) with the player's level in Mario's place */
static int expFor(const BattleUnit* unit, int level) {
    const BattleWork* wp = _battleWorkPointer;
    float scale;
    int foes;
    if (unit->level < level || unit->kindParams == NULL) {
        return 0;
    }
    foes = wp != NULL && wp->fbatInfo != NULL && wp->fbatInfo->setup != NULL && wp->fbatInfo->setup->groupSetup != NULL
               ? *(s32*)wp->fbatInfo->setup->groupSetup
               : 1;
    scale = foes <= 2 ? 1.0f : foes == 3 ? 1.1f : foes == 4 ? 1.3f : 1.5f;
    return (int)(scale * (float)(unit->level - level) / 2.0f) + unit->kindParams->bonusExp;
}

void portCoopPartnersEnemyExp(const void* unitIn) {
    BattleUnit* unit = (BattleUnit*)unitIn;
    int i;
    if (unit == NULL || unit->alliance != 1 || !portCoopOwnPartnersOn()) {
        return;
    }
    for (i = 0; i < PLAYERS; i++) {
        /* (the remake rules' own: a Bob-omb that blew up gives none, for anyone) */
        sC.exp[i] += portRulesExp(unit, expFor(unit, stats(i + 2)->level));
    }
}

/* a level for player: the gain HP, FP, BP in turn (the level reached says which), HP and FP filled */
static void levelUp(int player, Stats* s) {
    const int gain = (s->level - 1) % 3;
    s->level++;
    if (gain == 0) {
        s->maxHp = s->maxHp + 5 > HP_CAP ? HP_CAP : s->maxHp + 5;
    } else if (gain == 1) {
        s->maxFp = s->maxFp + 5 > FP_CAP ? FP_CAP : s->maxFp + 5;
    } else {
        s->bp = s->bp + 3 > BP_CAP ? BP_CAP : s->bp + 3;
    }
    s->hp = s->maxHp;
    s->fp = s->maxFp;
    sC.noticeLevel[player - 2] = s->level;
    sC.noticeGain[player - 2] = gain;
    printf("[coop] player %d reaches level %d: %s up (HP %d, FP %d, BP %d)\n", player, s->level,
           gain == 0 ? "HP" : gain == 1 ? "FP" : "BP", s->maxHp, s->maxFp, s->bp);
    fflush(stdout);
}

void portCoopPartnersBattleWon(void) {
    int i;
    if (!portCoopOwnPartnersOn()) {
        return;
    }
    sC.won = 1;
    for (i = 0; i < PLAYERS; i++) {
        Stats* s = stats(i + 2);
        int exp;
        if (s->hp <= 0) {
            s->hp = 1; /* (down, swapped out before the end: up again with 1 HP, as a brother is) */
        }
        if (!sC.joined[i]) {
            continue;
        }
        /* the game's way (BattleGetStockExp): at least 1, at most 100; the EXP multiplier as Mario's */
        exp = sC.exp[i] <= 0 ? 1 : sC.exp[i];
        exp = portBattleExp(exp);
        exp = exp > 100 ? 100 : exp;
        if (s->level >= LEVEL_CAP) {
            exp = 0;
        }
        s->sp += exp;
        printf("[coop] player %d wins %d Star Points (level %d, %d SP)\n", i + 2, exp, s->level, s->sp);
        fflush(stdout);
        while (s->sp >= 100 && s->level < LEVEL_CAP) {
            s->sp -= 100;
            levelUp(i + 2, s);
        }
        if (s->level >= LEVEL_CAP) {
            s->sp = 0;
        }
    }
}

void portCoopPartnersStore(int player, int hp, int fp) {
    Stats* s = stats(player);
    if (s == NULL) {
        return;
    }
    s->hp = clampInt(hp <= 0 && sC.won ? 1 : hp, 0, s->maxHp);
    s->fp = clampInt(fp, 0, s->maxFp);
    printf("[coop] player %d's own HP %d/%d, FP %d/%d kept\n", player, s->hp, s->maxHp, s->fp, s->maxFp);
    fflush(stdout);
}

int portCoopPartnersFieldPartner(void) {
    if (sC.marioPartner < 0) {
        /* (no own partner took the slot: the partner relay's free switch may have, second_player_pc.c) */
        return portCoopRelayFieldPartner();
    }
    return sC.marioPartner;
}

void portCoopPartnersSetMarioPartner(int member) {
    sC.marioPartner = member;
}

/* --- the field --- */

void portCoopPartnersFrame(void) {
    PouchData* pouch;
    int i;
    if (gp == NULL || gp->inBattle || seqGetSeq() != SEQ_GAME || (pouch = pouchGetPtr()) == NULL) {
        sC.lastHp = sC.lastFp = -1; /* (a battle's end or a load changes Mario's HP: not a fill) */
        return;
    }
    if (!portCoopOwnPartnersOn()) {
        sC.lastHp = sC.lastFp = -1;
        return;
    }
    /* Mario's HP or FP filled in the field (a Heart Block, an inn, a bed, a level-up): everyone's too */
    if (sC.lastHp >= 0 && ((pouch->currentHP >= pouch->maximumHP && sC.lastHp < pouch->maximumHP) ||
                           (pouch->currentFP >= pouch->maximumFP && sC.lastFp < pouch->maximumFP))) {
        for (i = 0; i < PLAYERS; i++) {
            Stats* s = stats(i + 2);
            s->hp = s->maxHp;
            s->fp = s->maxFp;
        }
        printf("[coop] Mario's HP or FP filled: players 2-4's own filled too\n");
        fflush(stdout);
    }
    sC.lastHp = pouch->currentHP;
    sC.lastFp = pouch->currentFP;
    if (sNoticeGap > 0) {
        sNoticeGap--; /* (the last one still up: each its own few seconds) */
        return;
    }
    for (i = 0; i < PLAYERS; i++) {
        static const char* const kText[3] = {"%dP is now level %d: HP up.", "%dP is now level %d: FP up.",
                                             "%dP is now level %d: BP up."};
        if (sC.noticeLevel[i] == 0) {
            continue;
        }
        snprintf(sNoticeText, sizeof(sNoticeText), portTrGame(kText[sC.noticeGain[i] % 3]), i + 2,
                 sC.noticeLevel[i]);
        portCoopNoticeMade(sNoticeText);
        sC.noticeLevel[i] = 0;
        sNoticeGap = 200;
        break;
    }
}
