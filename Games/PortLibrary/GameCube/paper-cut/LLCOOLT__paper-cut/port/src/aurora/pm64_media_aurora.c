/* Paper Mario 64 enemies in the modes (port/include/port/pm64_enemy.h, docs/ROM_EXTRAS.md "In the modes"):
 * which mode's fight this is and how deep (portPm64ModeNow), whether it's picked by "pm64_enemies_mix" (decided
 * as its fight is set up, npcSetupBattleInfo: pm64_bosses_aurora.c adds the PM64 enemies with no cousin then,
 * and kept for its battle), and at Btl_UnitSetup, before, the PM64 cousins armed for the formation's kinds at the
 * mode's depth, next to anything else armed; a kind a summon brings in later is armed as it enters (BtlUnit_Entry,
 * before). Offline only, not in replays, with a linked ROM and "pm64_enemies".
 * And in the story's fights (port/include/port/pm64_foes.h, "pm64_story_enemies"): the picked field
 * enemies' fights, first. */
#include "port/pm64.h"
#include "port/pm64_enemy.h"
#include "port/pm64_media.h"
#include "port/rank_blocks.h"
#include "port/pm64_foes.h"
#include "port/modes.h"
#include "port/versus.h"
#include "port/dojo.h"
#include "port/raid.h"
#include "port/pit1000.h"
#include "port/rogue.h"
#include "port/postgame.h"
#include "port/enemy_variant.h"
#include "port/hook_list.h"
#include "port/master_quest.h"
#include "port/mod_host.h"
#include "port/replay.h"
#include "port/spm_bosses.h"
#include "port/spm_foes.h"
#include "port/ss_things.h"
#include "port/ss_bosses.h"
#include "battle/battle.h"
#include "battle/battle_database_common.h"
#include "battle/battle_unit.h"
#include "driver/npcdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

static int pm64Log(void) {
    const char* log = getenv("TTYD_PM64_LOG"); /* (tests) */
    return log != NULL && log[0] != '\0' && log[0] != '0';
}

static const char* const kModeNames[PM64_MODES] = {"none", "pit",       "tower", "raid",  "master quest",
                                                   "rush", "glitz pit", "dojo",  "versus"};

const char* portPm64ModeName(int mode) {
    return mode >= 0 && mode < PM64_MODES ? kModeNames[mode] : "?";
}

int portPm64ModeNow(int* depth) {
    int d = -1, mode = PM64_MODE_NONE;
    const PortModeStatus* st;
    if (depth != NULL) {
        *depth = -1;
    }
    if (gp == NULL || portRogueActive()) {
        return PM64_MODE_NONE; /* (the roguelike's own Paper Mario 64 floors are its own) */
    }
    st = portModeStatus();
    if (portVersusOn()) {
        /* the sides' levels (the set-up's; the ladder's Luigi grows from it) */
        const PortVersusSetup* s = portVersusSetup();
        const int level = s->side[0].level > s->side[1].level ? s->side[0].level : s->side[1].level;
        mode = PM64_MODE_VERSUS;
        d = portPm64DepthOfLevel(level);
    } else if (portDojoActive()) {
        mode = PM64_MODE_DOJO;
        d = portPm64DepthOfLevel(pouchGetPtr()->level);
    } else if (portRaidActive()) {
        mode = PM64_MODE_RAID; /* (a post-game boss for a full party) */
        d = 8;
    } else if (portTowerActive()) {
        /* floors 1-30: chapter 1 to 8 (its battles are the Pit's, deeper the higher) */
        const int floor = portTowerFloor();
        mode = PM64_MODE_TOWER;
        d = 1 + (floor < 1 ? 1 : floor > 30 ? 30 : floor) * 7 / 30;
    } else if (st->mode != PORT_MODE_NONE && !st->finished) {
        if (st->mode == PORT_MODE_ENDLESS_PIT) {
            /* the Glitz Pit's rounds, from chapter 3's league up */
            mode = PM64_MODE_GLITZ;
            d = 3 + st->step / 3;
        } else {
            /* the boss rush's steps in story order (a refight, one step of one: by Mario's level) */
            mode = PM64_MODE_RUSH;
            d = st->mode == PORT_MODE_BOSS_RUSH && st->steps > 0 ? 1 + 7 * st->step / st->steps
                                                                  : portPm64DepthOfLevel(pouchGetPtr()->level);
        }
    } else if (portPit1000Active()) {
        /* the Pit of 1000: its first 100 floors as the Pit's, chapter 1 to 8; past them every chapter's sets, at the
           deepest (their HP and attack then grow with the depth: pit1000_rules_aurora.c) */
        const int floor = portPit1000Floor();
        mode = PM64_MODE_PIT;
        d = floor > 100 ? 8 : 1 + (floor < 1 ? 1 : floor) * 7 / 100;
    } else if (strncmp(gp->currentMapName, "jon", 3) == 0) {
        /* the Pit of 100 Trials: floors 1-100, chapter 1 to 8 */
        const int floor = swByteGet(GSW_JON_FLOOR) + 1;
        mode = PM64_MODE_PIT;
        d = 1 + (floor < 1 ? 1 : floor > 100 ? 100 : floor) * 7 / 100;
    } else if (portMasterQuestOn() && portPm64FoesChapter(gp->currentMapName) >= 0) {
        mode = PM64_MODE_MQ;
        d = portPm64FoesChapter(gp->currentMapName);
    }
    if (depth != NULL) {
        *depth = d < 0 ? -1 : d > 8 ? 8 : d;
    }
    return mode;
}

/* --- which fights: decided as each is set up, kept for its battle --- */

#define DECIDED 48
static struct {
    const NpcBattleInfo* info;
    const BattleGroupSetup* group;
    signed char picked;
} sDecided[DECIDED];
static int sDecidedNext;
static unsigned sRand;

static unsigned nextRand(void) {
    if (sRand == 0) {
        sRand = (unsigned)time(NULL) ^ (gp != NULL ? gp->retraceCount * 2654435761u : 0x9E3779B9u);
        sRand = sRand != 0 ? sRand : 1;
    }
    sRand ^= sRand << 13;
    sRand ^= sRand >> 17;
    sRand ^= sRand << 5;
    return sRand;
}

int portPm64ModeFoesDecide(void) {
    return portPm64ModeFoesPick(nextRand());
}

void portPm64ModeFoesRecord(const NpcBattleInfo* info, const BattleGroupSetup* group, int picked) {
    int i, slot = -1;
    for (i = 0; i < DECIDED; i++) {
        if (sDecided[i].info == info) {
            slot = i;
        }
    }
    if (slot < 0) {
        slot = sDecidedNext;
        sDecidedNext = (sDecidedNext + 1) % DECIDED;
    }
    sDecided[slot].info = info;
    sDecided[slot].group = group;
    sDecided[slot].picked = (signed char)(picked != 0);
}

/* the decision for this fight: as it was set up (the same fight still), else now */
static int decided(const NpcBattleInfo* info, const BattleGroupSetup* group) {
    int i;
    for (i = 0; i < DECIDED; i++) {
        if (sDecided[i].info == info && sDecided[i].group == group) {
            return sDecided[i].picked;
        }
    }
    return portPm64ModeFoesDecide();
}

/* --- the battle --- */

static struct {
    int on, mode, depth;
    int story; /* (a story fight armed with its PM64 enemies: depth is its chapter) */
    unsigned seed;
} sBattle;

static int unitSetupPre(BOOL* result, BattleWork** wpp) {
    BattleWork* wp = *wpp;
    const NpcBattleInfo* info = wp != NULL && wp->fbatInfo != NULL ? wp->fbatInfo->setup : NULL;
    const BattleGroupSetup* g = info != NULL ? info->groupSetup : NULL;
    int kinds[PORT_VARIANT_ARMED_MAX], hp[PORT_VARIANT_ARMED_MAX], n = 0, i, mode, depth;
    (void)result;
    memset(&sBattle, 0, sizeof(sBattle));
    if (g != NULL && gp != NULL && portPm64Linked() != PM64_NONE && getenv("TTYD_PM64_SWAP_ALL") != NULL) {
        /* (tests, the pm64swap_* rows: every enemy of any fight with a cousin is it, the stand-ins too (Monty Mole for
           the Big Bandit, Shy Guy for the Glitz Pit's Goomba), at the map's chapter; what else was armed (a made
           battle's plain foes) put aside) */
        const int chapter = portPm64FoesChapter(gp->currentMapName);
        for (i = 0; i < g->numEnemies && n < PORT_VARIANT_ARMED_MAX; i++) {
            const BattleUnitKind* k = g->enemyData[i].unitKindParams;
            if (k != NULL && g->enemyData[i].alliance == 1) {
                kinds[n] = (int)k->unitType;
                hp[n++] = k->maxHp;
            }
        }
        portEnemyVariantArm(NULL, 0);
        i = portPm64ModeFoesArm(kinds, hp, n, chapter >= 0 ? chapter : 4, 0, 1u);
        printf("[pm64] swap test: %d cousins armed\n", i);
        fflush(stdout);
        sBattle.story = 1;
        sBattle.depth = chapter >= 0 ? chapter : 4;
        return 0;
    }
    /* the story's fights (not the play modes' own fights or versus battles) */
    if (g != NULL && gp != NULL && portPm64FoesActive() &&
        (portModeStatus()->mode == PORT_MODE_NONE || portModeStatus()->finished) && !portVersusOn() &&
        portPm64FoesArm(wp)) {
        sBattle.story = 1;
        sBattle.depth = portPm64FoesChapter(gp->currentMapName);
        return 0;
    }
    if (g == NULL || gp == NULL || !portPm64EnemiesActive() || portReplayActive()) {
        return 0;
    }
    mode = portPm64ModeNow(&depth);
    if (mode == PM64_MODE_NONE || depth < 0) {
        return 0;
    }
    if (!decided(info, g)) {
        if (pm64Log()) {
            printf("[pm64] modes: %s fight (depth %d) not picked\n", portPm64ModeName(mode), depth);
            fflush(stdout);
        }
        return 0;
    }
    sBattle.on = 1;
    sBattle.mode = mode;
    sBattle.depth = depth;
    sBattle.seed = nextRand();
    for (i = 0; i < g->numEnemies && n < PORT_VARIANT_ARMED_MAX; i++) {
        const BattleUnitKind* k = g->enemyData[i].unitKindParams;
        if (k != NULL && g->enemyData[i].alliance == 1) {
            kinds[n] = (int)k->unitType;
            hp[n++] = k->maxHp;
        }
    }
    i = portPm64ModeFoesArm(kinds, hp, n, depth, mode == PM64_MODE_DOJO, sBattle.seed);
    if (pm64Log()) {
        printf("[pm64] modes: %s fight (depth %d) picked, %d cousins armed\n", portPm64ModeName(mode), depth, i);
        fflush(stdout);
    }
    return 0;
}

/* a unit entering a picked fight later (a summon: Gold Fuzzy's horde, a Lakitu's Spiny, a Bill Blaster's Bullet
 * Bill): its kind's cousin armed first, so BtlUnit_Spawn makes it one (port/include/port/enemy_variant.h); in a
 * story fight armed with PM64 enemies too, the story's own cousin (the first that's no stand-in, as
 * portPm64FoesArm picks): a PM64 Lakitu's Spiny came in as TTYD's beside it */
static int entryPre(BattleUnit** result, BattleUnitSetup** setupp) {
    const BattleUnitSetup* setup = *setupp;
    const PortEnemyVariant* armed;
    PortEnemyVariant v;
    int kind, n, k, pick;
    (void)result;
    if ((!sBattle.on && !sBattle.story) || (sBattle.on && sBattle.mode == PM64_MODE_DOJO) || setup == NULL ||
        setup->unitKindParams == NULL ||
        setup->alliance != 1) {
        return 0;
    }
    kind = (int)setup->unitKindParams->unitType;
    n = portEnemyVariantArmed(&armed);
    for (k = 0; k < n; k++) {
        if (armed[k].baseKind == kind) {
            return 0;
        }
    }
    sBattle.seed = sBattle.seed * 1103515245u + 12345u;
    if ((pick = sBattle.story ? portPm64CousinOf(kind, 0, 0) : portPm64CousinOf(kind, 1, sBattle.seed >> 16)) < 0 ||
        !portPm64EnemyVariantAt(pick, kind, sBattle.depth, &v) || !portEnemyVariantAdd(&v)) {
        return 0;
    }
    if (pm64Log()) {
        printf("[pm64] enemies: %s for kind %d (it came in), depth %d\n", portPm64EnemyInfo(pick)->english, kind,
               sBattle.depth);
        fflush(stdout);
    }
    return 0;
}

void portPm64MediaInit(void) {
    portModHostAddHook(0, kSlot_Btl_UnitSetup, (void*)unitSetupPre);
    portModHostAddHook(0, kSlot_BtlUnit_Entry, (void*)entryPre);
    portPm64FoeUnitsInit(); /* the story's PM64 enemies with no cousin here (port/include/port/pm64_foes.h) */
    portPm64BadgesInit(); /* Paper Mario 64's badges and Rowf (port/include/port/pm64_media.h) */
    portPm64BoardInit();  /* the boss list's board beside him */
    portPm64HavenInit();  /* Star Haven, the partners' room (the Lab pm64_integration) */
    portSpmBossesInit();  /* Super Paper Mario's bosses there (port/include/port/spm_bosses.h) */
    portSpmFoesInit();    /* Super Paper Mario's enemies in the modes (port/include/port/spm_foes.h) */
    portSsThingsInit();   /* Sticker Star's Things and their collector there (port/include/port/ss_things.h) */
    portSsBossesInit();   /* Sticker Star's bosses there (port/include/port/ss_bosses.h) */
    portPm64DojoInit();   /* the PM64 dojo in Star Haven: Chan, Lee and The Master */
    portPm64StoryInit();  /* Paper Mario 64 bosses standing in Rogueport in the story */
    portPm64NpcsInit();   /* the partners about the world (after the bosses: its Tattle hook goes on to theirs) */
    portPm64TouchesInit(); /* the Star Spirits' cameo */
    portRankBlocksInit();  /* Super Blocks and Ultra Stone */
}
