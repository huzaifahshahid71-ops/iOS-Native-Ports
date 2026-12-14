/* Partner moves as items (port/include/port/move_items.h): the file's marks, the battle menu's moves and the Party
 * tab's rows. Which place teaches which move, and the notice when one is learned, are the randomizer's side
 * (port/archipelago/ttyd_ap.cpp's movesFrame). */
#include "port/move_items.h"
#include "port/save_words.h"
#include "port/discover.h"
#include "battle/battle.h"
#include "battle/battle_database_common.h"
#include "battle/battle_seq_command.h"
#include "battle/battle_unit.h"
#include "driver/msgdrv.h"
#include "driver/swdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>

_Static_assert(PORT_GSWF_MOVE_ITEMS_LAST - PORT_GSWF_MOVE_ITEMS_FIRST + 1 >= 1 + PORT_MOVE_ITEMS_COUNT,
               "move_items: the gate's flag and one a move");

#define FLAG_GATED PORT_GSWF_MOVE_ITEMS_FIRST
#define FLAG_MOVE(m) (PORT_GSWF_MOVE_ITEMS_FIRST + 1 + (m))

extern BattleWeapon partyWeapon_ChristineRenzokuAttack, partyWeapon_ChristineKiss, partyWeapon_NokotarouKouraGuard,
    partyWeapon_NokotarouTsuranukiKoura, partyWeapon_SandersCounterSet, partyWeapon_SandersSuperBombAttack,
    partyWeapon_YoshiEggAttack_Minimini, partyWeapon_YoshiCallGuard, partyWeapon_ClaudaPredationAttack,
    partyWeapon_ClaudaKumogakureAttack, partyWeapon_VivianMagicalPowder, partyWeapon_VivianCharmKissAttack,
    partyWeapon_ChuchurinaMadowaseAttack, partyWeapon_ChuchurinaKiss;

/* each move's weapon: the one its unit's menu adds at Super rank (techLv >= 1) or Ultra rank (>= 2), by party id */
static BattleWeapon* const kMoves[PORT_MOVE_ITEMS_COUNT] = {
    &partyWeapon_ChristineRenzokuAttack, &partyWeapon_ChristineKiss,          /* Goombella: Multibonk, Rally Wink */
    &partyWeapon_NokotarouKouraGuard,    &partyWeapon_NokotarouTsuranukiKoura, /* Koops: Shell Shield, Shell Slam */
    &partyWeapon_SandersCounterSet,      &partyWeapon_SandersSuperBombAttack,  /* Bobbery: Hold Fast, Bob-ombast */
    &partyWeapon_YoshiEggAttack_Minimini, &partyWeapon_YoshiCallGuard,         /* Yoshi: Mini-Egg, Stampede */
    &partyWeapon_ClaudaPredationAttack,  &partyWeapon_ClaudaKumogakureAttack,  /* Flurrie: Lip Lock, Dodgy Fog */
    &partyWeapon_VivianMagicalPowder,    &partyWeapon_VivianCharmKissAttack,   /* Vivian: Fiery Jinx, Infatuate */
    &partyWeapon_ChuchurinaMadowaseAttack, &partyWeapon_ChuchurinaKiss,        /* Ms. Mowz: Tease, Smooch */
};

static int playing(void) {
    return gp != NULL;
}

int portMoveItemsGated(void) {
    return playing() && swGet(FLAG_GATED) ? 1 : 0;
}

void portMoveItemsMark(void) {
    PouchData* pouch;
    int p;
    if (!playing() || swGet(FLAG_GATED)) {
        return;
    }
    swSet(FLAG_GATED);
    /* (a file with ranks already keeps the moves they gave) */
    pouch = pouchGetPtr();
    for (p = 1; p <= 7 && pouch != NULL; p++) {
        if (pouch->partyData[p].techLevel >= 1) {
            swSet(FLAG_MOVE((p - 1) * 2));
        }
        if (pouch->partyData[p].techLevel >= 2) {
            swSet(FLAG_MOVE((p - 1) * 2 + 1));
        }
    }
    printf("[moves] this file's partner moves are found as items\n");
    fflush(stdout);
}

int portMoveItemsKnown(int move) {
    return move >= 0 && move < PORT_MOVE_ITEMS_COUNT && playing() && swGet(FLAG_MOVE(move)) ? 1 : 0;
}

int portMoveItemsLearn(int move) {
    if (move < 0 || move >= PORT_MOVE_ITEMS_COUNT || !playing() || swGet(FLAG_MOVE(move))) {
        return 0;
    }
    swSet(FLAG_MOVE(move));
    portDiscoverUsed("rando_moves");
    printf("[moves] learned move %d\n", move);
    fflush(stdout);
    return 1;
}

const char* portMoveItemsName(int move) {
    return move >= 0 && move < PORT_MOVE_ITEMS_COUNT ? msgSearch(kMoves[move]->name) : "";
}

const char* portMoveItemsPartner(int move) {
    static char tag[16];
    if (move < 0 || move >= PORT_MOVE_ITEMS_COUNT) {
        return "";
    }
    if (move / 2 + 1 == 4) {
        return pouchGetYoshiName(); /* (the name he was given) */
    }
    snprintf(tag, sizeof(tag), "name_party%d", move / 2);
    return msgSearch(tag);
}

/* the move a weapon is, or -1 */
static int moveOf(const BattleWeapon* w) {
    int m;
    for (m = 0; m < PORT_MOVE_ITEMS_COUNT; m++) {
        if (kMoves[m] == w) {
            return m;
        }
    }
    return -1;
}

void portMoveItemsMenu(struct BattleCommand* cmd, void* func, void* num, int unitKind) {
    void (*make)(BattleCommand*, s32*) = (void (*)(BattleCommand*, s32*))func;
    s32* count = (s32*)num;
    PouchData* pouch = pouchGetPtr();
    const s32 from = *count;
    s32 i, out;
    int party;
    s16 rank;
    if (!portMoveItemsGated() || unitKind < UNIT_GOOMBELLA || unitKind > UNIT_MS_MOWZ || pouch == NULL) {
        make(cmd, count);
        return;
    }
    party = (int)BattleTransPartyId((BattleUnitType)unitKind);
    if (party < 1 || party > 7) {
        make(cmd, count);
        return;
    }
    /* every rank's moves made, then the ones not learned taken out */
    rank = pouch->partyData[party].techLevel;
    pouch->partyData[party].techLevel = 2;
    make(cmd, count);
    pouch->partyData[party].techLevel = rank;
    for (i = out = from; i < *count; i++) {
        const int m = moveOf(cmd->weapon[i].weapon);
        if (m >= 0 && !portMoveItemsKnown(m)) {
            continue;
        }
        if (out != i) {
            cmd->weapon[out] = cmd->weapon[i];
        }
        out++;
    }
    *count = out;
}

int portMoveItemsRows(int partyId, int count, int legend) {
    if (!portMoveItemsGated() || partyId < 1 || partyId > 7) {
        return count;
    }
    return 2 + portMoveItemsKnown((partyId - 1) * 2) + portMoveItemsKnown((partyId - 1) * 2 + 1) + (legend ? 1 : 0);
}

int portMoveItemsSlot(int partyId, int row) {
    int slot, seen = 1;
    if (!portMoveItemsGated() || partyId < 1 || partyId > 7 || row < 2) {
        return row;
    }
    for (slot = 2; slot <= 3; slot++) {
        if (portMoveItemsKnown((partyId - 1) * 2 + slot - 2) && ++seen == row) {
            return slot;
        }
    }
    return 4; /* (past the learned ones: the Legend move's row) */
}
