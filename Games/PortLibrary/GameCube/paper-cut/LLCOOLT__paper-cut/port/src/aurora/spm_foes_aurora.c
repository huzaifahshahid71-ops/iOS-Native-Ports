/* Super Paper Mario's enemies in the modes (port/include/port/spm_foes.h): which fights have them and the arming.
 * At Btl_UnitSetup, before: a fight of a battle mode (the ones Paper Mario 64's enemies join, pm64_media_aurora.c's
 * portPm64ModeNow, but the dojo's dummy and versus) or of the roguelike, picked by a draw (half of them), has each of
 * its enemy kinds that Super Paper Mario has one for armed as that enemy (port/include/port/enemy_variant.h), next to
 * whatever else is armed (Paper Mario 64's cousins, Master Quest's own: theirs win for their kinds, whichever hook
 * runs first). A kind a move brings in later (a Lakitu's Spiny, a Bill Blaster's Bullet Bill) is armed as it enters
 * (BtlUnit_Entry, before). Offline only, not in replays, with Super Paper Mario linked and "spm_foes" on. */
#include "port/spm_foes.h"
#include "port/enemy_variant.h"
#include "port/pm64_foes.h"
#include "port/rogue.h"
#include "port/discover.h"
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "battle/battle.h"
#include "battle/battle_database_common.h"
#include "battle/battle_unit.h"
#include "driver/npcdrv.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

static struct {
    int on;      /* this battle is a picked fight */
    unsigned seed;
} sBattle;

static unsigned sRand;

static unsigned nextRand(void) {
    if (sRand == 0) {
        sRand = (unsigned)time(NULL) ^ (gp != NULL ? gp->retraceCount * 2246822519u : 0x85EBCA6Bu);
        sRand = sRand != 0 ? sRand : 1;
    }
    sRand ^= sRand << 13;
    sRand ^= sRand >> 17;
    sRand ^= sRand << 5;
    return sRand;
}

/* a mode's fight now: its English name for the log, NULL none */
static const char* modeNow(void) {
    int depth;
    const int mode = portPm64ModeNow(&depth);
    if (portRogueActive()) {
        return "roguelike";
    }
    if (mode == PM64_MODE_NONE || mode == PM64_MODE_DOJO || mode == PM64_MODE_VERSUS) {
        return NULL; /* (the story, the dojo's dummy that never falls, versus' sides) */
    }
    return portPm64ModeName(mode);
}

/* kind armed already (another mode's variant, Paper Mario 64's cousin): 1 */
static int armedFor(int kind) {
    const PortEnemyVariant* armed;
    const int n = portEnemyVariantArmed(&armed);
    int k;
    for (k = 0; k < n; k++) {
        if (armed[k].baseKind == kind) {
            return 1;
        }
    }
    return 0;
}

static int armOne(int kind, int hp, const char* why) {
    PortEnemyVariant v;
    int pick;
    sBattle.seed = sBattle.seed * 1103515245u + 12345u;
    if (armedFor(kind) || (pick = portSpmFoeFor(kind, sBattle.seed >> 16)) < 0 || !portSpmFoeVariant(pick, kind, hp, &v) ||
        !portEnemyVariantAdd(&v)) {
        return 0;
    }
    printf("[spm-foes] %s for kind %d (%s): %s, %s\n", portSpmFoeEnglish(pick), kind, why, v.name,
           v.tattle[0] != '\0' ? "Tippi's Tattle from the disc" : "the host's Tattle");
    fflush(stdout);
    return 1;
}

static int unitSetupPre(BOOL* result, BattleWork** wpp) {
    BattleWork* wp = *wpp;
    const NpcBattleInfo* info = wp != NULL && wp->fbatInfo != NULL ? wp->fbatInfo->setup : NULL;
    const BattleGroupSetup* g = info != NULL ? info->groupSetup : NULL;
    const char* mode;
    int i, n = 0;
    (void)result;
    memset(&sBattle, 0, sizeof(sBattle));
    if (g == NULL || g->enemyData == NULL || gp == NULL || !portSpmFoesOn() || (mode = modeNow()) == NULL) {
        return 0;
    }
    if (!portSpmFoesPick(nextRand())) {
        printf("[spm-foes] %s fight: not picked\n", mode);
        fflush(stdout);
        return 0;
    }
    sBattle.on = 1;
    sBattle.seed = nextRand();
    for (i = 0; i < g->numEnemies; i++) {
        const BattleUnitKind* k = g->enemyData[i].unitKindParams;
        if (k != NULL && g->enemyData[i].alliance == 1) {
            n += armOne((int)k->unitType, k->maxHp, mode);
        }
    }
    printf("[spm-foes] %s fight: picked, %d kinds armed\n", mode, n);
    fflush(stdout);
    if (n > 0) {
        portDiscoverReady("spm_foes");
    }
    return 0;
}

/* a unit entering a picked fight later (a summon): its kind armed first, so it enters as Super Paper Mario's too */
static int entryPre(BattleUnit** result, BattleUnitSetup** setupp) {
    const BattleUnitSetup* setup = *setupp;
    (void)result;
    if (!sBattle.on || setup == NULL || setup->unitKindParams == NULL || setup->alliance != 1 || !portSpmFoesOn()) {
        return 0;
    }
    armOne((int)setup->unitKindParams->unitType, setup->unitKindParams->maxHp, "it came in");
    return 0;
}

void portSpmFoesInit(void) {
    portModHostAddHook(0, kSlot_Btl_UnitSetup, (void*)unitSetupPre);
    portModHostAddHook(0, kSlot_BtlUnit_Entry, (void*)entryPre);
}
