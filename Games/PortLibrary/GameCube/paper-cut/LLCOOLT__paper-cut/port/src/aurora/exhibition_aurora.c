/* Glitz Pit exhibition matches, the returning champion and Nighttail
 * (port/include/port/postgame_extra.h).
 *
 * Each is a fight on a map of its own (as the boss rush's, modes_aurora.c):
 * named for its area, with one of the area's maps' files, so the map change
 * loads the area's REL and its battle table; the map's script starts the
 * battle from a hidden stand-in NPC, and after it Mario goes back to the
 * room he started from, won, lost or fled.
 *
 *   - Exhibition matches: any Glitz Pit team ranked below Mario (beaten in
 *     the story; all of them once he's the champion), Wings of Night and the
 *     Destructors too, the only way to meet those two again. The game's own
 *     setups (btlsetup_tou_tbl) with no match conditions.
 *   - The returning champion: Paper Cut's own super-boss, made of the disc's
 *     models with the Enemy maker's tools (port/include/port/enemy_variant.h):
 *     Rawk Hawk's body gilded, bigger and stronger, with a burning kick, and
 *     two Red Chomps of the Chomp Country's in his colours. After the credits.
 *   - Nighttail: a single-player super-boss from the game's own models:
 *     Gloomtail's, in night's colours, with Bonetail's sleepy breath, on
 *     Gloomtail's stage in the Palace. After the credits.
 * None of them runs online or in a replay. */
#include "port/statesync.h"
#include "port/postgame_extra.h"
#include "port/b2_adventure.h"
#include "port/enemy_variant.h"
#include "port/tattles_plus.h"
#include "port/mods.h"
#include "port/online.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/labs.h"
#include "port/results.h"
#include "port/playbill.h"
#include "port/tr.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "data/mapdata.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_npc.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "party.h"

#include <stdio.h>

void npcSetupBattleInfo(NpcEntry* npc, NpcSetupBattleInfo* setup); /* npcdrv.c */
void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture */
#include <string.h>

enum { FIGHT_NONE, FIGHT_EXHIBITION, FIGHT_CHAMPION, FIGHT_NIGHTTAIL, FIGHT_MUSH /* Prince Mush's Exhibition Match: b2_adventure.h */ };

/* The Glitz Pit's roster (tou2.c fighterDt, the player's own left out): the
 * English name, its fighter id (GSWF_TOU_FIGHTER_BELOW_BASE + id: ranked
 * below Mario) and its setup in btlsetup_tou_tbl */
static const struct {
    const char* name;
    int fighter;
    int setup;
} kTeams[] = {
    {"Rawk Hawk", 0, 22},
    {"The Koopinator", 1, 19},
    {"Chomp Country", 2, 18},
    {"Hamma, Bamma, and Flare", 3, 17},
    {"Craw-Daddy", 4, 16},
    {"The Magikoopa Masters", 5, 15},
    {"The Fuzz", 6, 14},
    {"The Shellshockers", 7, 13},
    {"The Poker Faces", 8, 12},
    {"The Tiny Spinies", 9, 11},
    {"The Armored Harriers", 10, 10},
    {"The Hand-It-Overs", 11, 9},
    {"The Bob-omb Squad", 12, 8},
    {"The Punk Rocks", 13, 7},
    {"The Mind-Bogglers", 14, 6},
    {"Spike Storm", 15, 5},
    {"The Dead Bones", 16, 4},
    {"The Pokey Triplets", 17, 3},
    {"The KP Koopas", 18, 2},
    {"The Goomba Bros.", 19, 1},
    {"Wings of Night", 21, 20},
    {"The Destructors", 22, 21},
};
#define TEAMS ((int)(sizeof(kTeams) / sizeof(kTeams[0])))
_Static_assert(TEAMS <= PORT_EXHIBITION_TEAMS, "the header's count");

#define CHAMPION_SETUP 22 /* Rawk Hawk's: his stage, his music */
#define CHOMP_SETUP 18    /* Chomp Country's Red Chomps */
#define GLOOMTAIL_SETUP 14 /* btlsetup_las_tbl's Gloomtail (modes_aurora.c's boss rush) */

static const char* const kMap[] = {NULL, "tou_pg", "tou_pg", "las_pg", "tou_pg"};
static const char* const kFiles[] = {NULL, "tou_03", "tou_03", "las_26", "tou_03"};
static const char* const kArea[] = {NULL, "tou", "tou", "las", "tou"};

static int sKind;          /* the fight going (FIGHT_*) */
static int sTeam;          /* an exhibition's team */
static char sReturn[16];   /* the room it started from */
/* where Mario stood there, put back once he's free in it again (with no entrance the room puts him at its own start:
   in the Glitz Pit's ring corridor, tou_04, that is inside the arena's walls, out of the picture; b2_prince_mush) */
static Vec sReturnPos;
static int sReturnPosAsked;
static int sAskKind, sAskTeam; /* from the settings page's thread (__atomic) */
static int sAskTier, sTier;    /* Champions' medals: the challenge asked for, and the one being fought */
static int sAskGauntlet;       /* the gauntlet asked for (__atomic) */

/* --- Champions' medals (Lab "exhibition_medals") ---
 *
 * Each team has three medals: a win (bronze), a win keeping Grubba's condition (silver: the disc's own rule sets,
 * tou.c ruleDt_1bu and ruleDt_2bu, set on the stand-in NPC and judged by the game in battle as in the story; the
 * team's own card is always the same, its row in its league's table) and Heat (gold: the condition, and the team
 * at 150% HP and one more attack, the Enemy maker's variants). A higher medal counts the lower ones. The
 * champions' gauntlet: the top five teams back to back, no rest between (HP and FP carry over), then the Golden
 * Talon after the credits; the best run kept. Medals and the best run are this player's
 * (<user>/exhibition_medals.txt), whichever file earned them. */

typedef struct Condition {
    unsigned char rule, param, param2;
} Condition;
/* (the minor league's and the major league's rule sets, as the Glitz Pit career's: glitz_career_aurora.c) */
static const Condition kMinorRules[] = {
    {18, 3, 3}, {1, 1, 1}, {3, 1, 1}, {48, 1, 1}, {5, 1, 1}, {26, 1, 1}, {32, 1, 1}, {59, 5, 5}, {6, 1, 1}, {43, 1, 1},
};
static const Condition kMajorRules[] = {
    {18, 5, 5}, {1, 1, 1}, {3, 1, 1}, {48, 1, 1}, {5, 1, 1}, {26, 1, 1},
    {32, 1, 1}, {59, 5, 5}, {6, 1, 1}, {11, 20, 20}, {43, 3, 3}, {65, 3, 3},
};
#define MINOR_RULES ((int)(sizeof(kMinorRules) / sizeof(kMinorRules[0])))
#define MAJOR_RULES ((int)(sizeof(kMajorRules) / sizeof(kMajorRules[0])))
#define GAUNTLET_TEAMS 5 /* kTeams' first five, fought from the fifth up to Rawk Hawk */

static unsigned char sMedal[PORT_EXHIBITION_TEAMS]; /* 0 none .. 3 gold */
static int sGauntletBest = -1, sGauntletLast = -1;   /* bouts won (-1: not read / none yet) */
static int sGauntlet;                                /* the gauntlet's bout being fought (0: none) */
static int sMedalsRead;

static int finished(void) {
    return gp != NULL && swByteGet(0) >= STORY_STG8_END_AFTER_THE_BATTLE;
}

static int allowed(const char** why) {
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        *why = "Start it in the field, with a file loaded.";
        return 0;
    }
    if (portStateSyncOn() || portReplayActive()) {
        *why = "Not online or in a replay.";
        return 0;
    }
    if (sKind != FIGHT_NONE) {
        *why = "A fight is already on.";
        return 0;
    }
    return 1;
}

int portExhibitionCount(void) {
    return TEAMS;
}

const char* portExhibitionName(int team) {
    return team >= 0 && team < TEAMS ? kTeams[team].name : "";
}

int portExhibitionTeamSetup(int team) {
    return team >= 0 && team < TEAMS ? kTeams[team].setup : -1;
}

int portExhibitionTeamFighter(int team) {
    return team >= 0 && team < TEAMS ? kTeams[team].fighter : -1;
}

int portExhibitionOpen(int team) {
    if (gp == NULL || team < 0 || team >= TEAMS) {
        return 0;
    }
    if (swByteGet(0) >= STORY_STG3_34_RETURN_TO_ROGUEPORT) {
        return 1; /* the champion: everyone is below him */
    }
    return kTeams[team].fighter != 0 && swGet(GSWF_TOU_FIGHTER_BELOW_BASE + kTeams[team].fighter);
}

int portExhibitionStart(int team, const char** why) {
    if (!allowed(why)) {
        return 0;
    }
    if (!portExhibitionOpen(team)) {
        *why = "Only a team ranked below Mario: beat it in the Glitz Pit first.";
        return 0;
    }
    __atomic_store_n(&sAskTeam, team, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sAskTier, 0, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sAskGauntlet, 0, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sAskKind, FIGHT_EXHIBITION, __ATOMIC_SEQ_CST);
    return 1;
}

/* --- the medals --- */

static void medalsPath(char* out, size_t size) {
    snprintf(out, size, "%s/exhibition_medals.txt", portSettingsUserPath());
}

static void medalsRead(void) {
    char path[512], line[64];
    FILE* f;
    int t, v;
    if (sMedalsRead) {
        return;
    }
    sMedalsRead = 1;
    memset(sMedal, 0, sizeof(sMedal));
    sGauntletBest = 0;
    medalsPath(path, sizeof(path));
    if ((f = portFopen(path, "r")) == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        if (sscanf(line, "t%d=%d", &t, &v) == 2 && t >= 0 && t < TEAMS) {
            sMedal[t] = (unsigned char)(v < 0 ? 0 : v > PORT_EXHIBITION_TIERS ? PORT_EXHIBITION_TIERS : v);
        } else if (sscanf(line, "gauntlet=%d", &v) == 1 && v >= 0) {
            sGauntletBest = v;
        }
    }
    fclose(f);
}

static void medalsWrite(void) {
    char path[512];
    FILE* f;
    int t;
    if (portReplayActive()) {
        return;
    }
    medalsPath(path, sizeof(path));
    if ((f = portFileWriteOpen(path, "w")) == NULL) {
        return;
    }
    for (t = 0; t < TEAMS; t++) {
        if (sMedal[t] > 0) {
            fprintf(f, "t%d=%d\n", t, sMedal[t]);
        }
    }
    fprintf(f, "gauntlet=%d\n", sGauntletBest);
    portFileWriteClose(f, path);
}

int portExhibitionMedalsOn(void) {
    return portLabOn("exhibition_medals");
}

const char* portExhibitionTierName(int tier) {
    static const char* const kNames[PORT_EXHIBITION_TIERS] = {"Exhibition", "Grubba's condition", "Heat"};
    return tier >= 0 && tier < PORT_EXHIBITION_TIERS ? kNames[tier] : "";
}

int portExhibitionMedal(int team) {
    medalsRead();
    return team >= 0 && team < TEAMS ? sMedal[team] : 0;
}

int portExhibitionMedalCount(int* total) {
    int t, n = 0;
    medalsRead();
    for (t = 0; t < TEAMS; t++) {
        n += sMedal[t];
    }
    *total = TEAMS * PORT_EXHIBITION_TIERS;
    return n;
}

/* the team's own condition: its row of its league's table (the major league: the top ten) */
static const Condition* teamCondition(int team) {
    return team < 10 ? &kMajorRules[team % MAJOR_RULES] : &kMinorRules[team % MINOR_RULES];
}

int portExhibitionStartTier(int team, int tier, const char** why) {
    if (tier < 0 || tier >= PORT_EXHIBITION_TIERS || (tier > 0 && !portExhibitionMedalsOn())) {
        tier = 0;
    }
    if (!allowed(why)) {
        return 0;
    }
    if (!portExhibitionOpen(team)) {
        *why = "Only a team ranked below Mario: beat it in the Glitz Pit first.";
        return 0;
    }
    __atomic_store_n(&sAskTeam, team, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sAskTier, tier, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sAskGauntlet, 0, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sAskKind, FIGHT_EXHIBITION, __ATOMIC_SEQ_CST);
    return 1;
}

int portExhibitionGauntletOpen(void) {
    int t;
    for (t = 0; t < GAUNTLET_TEAMS; t++) {
        if (!portExhibitionOpen(t)) {
            return 0;
        }
    }
    return 1;
}

int portExhibitionGauntletStart(const char** why) {
    if (!allowed(why)) {
        return 0;
    }
    if (!portExhibitionGauntletOpen()) {
        *why = "The top five teams must be ranked below Mario first.";
        return 0;
    }
    __atomic_store_n(&sAskTeam, GAUNTLET_TEAMS - 1, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sAskTier, 0, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sAskGauntlet, 1, __ATOMIC_SEQ_CST);
    __atomic_store_n(&sAskKind, FIGHT_EXHIBITION, __ATOMIC_SEQ_CST);
    return 1;
}

int portExhibitionGauntlet(int* best, int* last) {
    medalsRead();
    *best = sGauntletBest;
    *last = sGauntletLast;
    return sGauntlet;
}

/* Heat: every kind of the team's stronger (the Enemy maker's variants, armed for the next battle) */
static void armHeat(const BattleGroupSetup* g) {
    static PortEnemyVariant v[PORT_VARIANT_ARMED_MAX];
    int i, k, n = 0;
    for (i = 0; g != NULL && i < g->numEnemies && n < PORT_VARIANT_ARMED_MAX; i++) {
        const int kind = g->enemyData[i].unitKindParams != NULL ? g->enemyData[i].unitKindParams->unitType : -1;
        int seen = kind < 0;
        for (k = 0; k < n && !seen; k++) {
            seen = v[k].baseKind == kind;
        }
        if (seen) {
            continue;
        }
        portEnemyVariantInit(&v[n], kind);
        v[n].hpPercent = 150;
        v[n].attack = 1;
        n++;
    }
    portEnemyVariantArm(v, n);
    printf("[postgame] heat: %d kind(s) at 150%% HP, +1 attack\n", n);
    fflush(stdout);
}

int portChampionOpen(void) {
    return finished();
}

int portChampionStart(const char** why) {
    if (!allowed(why)) {
        return 0;
    }
    if (!portChampionOpen()) {
        *why = "The champion comes back once the story is over.";
        return 0;
    }
    __atomic_store_n(&sAskKind, FIGHT_CHAMPION, __ATOMIC_SEQ_CST);
    return 1;
}

int portNighttailOpen(void) {
    return finished();
}

int portNighttailStart(const char** why) {
    if (!allowed(why)) {
        return 0;
    }
    if (!portNighttailOpen()) {
        *why = "Nighttail stirs once the story is over.";
        return 0;
    }
    __atomic_store_n(&sAskKind, FIGHT_NIGHTTAIL, __ATOMIC_SEQ_CST);
    return 1;
}

/* Prince Mush's Exhibition Match (prince_mush_aurora.c: his talk in the hall, or the Exhibition matches page; on the
   game's thread): the ring once the talk or the menu is over (portExhibitionFrame) */
int portExhibitionMushStart(void) {
    const char* why = NULL;
    if (!allowed(&why)) {
        return 0;
    }
    __atomic_store_n(&sAskKind, FIGHT_MUSH, __ATOMIC_SEQ_CST);
    return 1;
}

const char* portExhibitionRunning(void) {
    switch (sKind) {
    case FIGHT_EXHIBITION: return kTeams[sTeam].name;
    case FIGHT_CHAMPION: return "The Golden Talon";
    case FIGHT_NIGHTTAIL: return "Nighttail";
    case FIGHT_MUSH: return "Prince Mush";
    default: return NULL;
    }
}

static int pgMap(void) {
    return gp != NULL && (strcmp(gp->currentMapName, "tou_pg") == 0 || strcmp(gp->currentMapName, "las_pg") == 0);
}

int portExhibitionRoom(void) {
    return sKind != FIGHT_NONE || pgMap();
}

/* --- the battles ------------------------------------------------------------ */

static NpcSetupBattleInfo sInfo;
static NpcBattleSelect sSelect[2];
static BattleGroupSetup sGroup;
static BattleUnitSetup sUnits[3];
static PortEnemyVariant sVariants[2];

/* the foes of Paper Cut's own: their names and Tattles (each its own entry on the Tattle Log's Paper Cut page,
   port/include/port/tattles_plus.h, keyed "pg <name>") */
enum { FOE_TALON, FOE_TALON_CHOMP, FOE_NIGHTTAIL, FOES };
static const char* const kFoe[FOES][2] = {
    {"The Golden Talon",
     "That's the Golden Talon, the champion who went away before Rawk Hawk ever wore the belt.<p>He's "
     "back, and he wants it all back too.<p>Max HP is three times Rawk Hawk's, and his kicks burn!<p>"
     "Take out his Chomps first, or they'll wear us down while he shows off.<k>"},
    {"Talon's Chomp",
     "One of the Golden Talon's Chomps. He had them painted to match his feathers.<p>They're tougher than "
     "the Chomp Country's, and they bite just as hard.<k>"},
    {"Nighttail",
     "Nighttail... the eldest of the three, so they say. Hooktail and Gloomtail never talked about "
     "her.<p>She breathes the dark itself, and it puts you to sleep like Bonetail's did.<p>Her HP is way "
     "past Gloomtail's. Keep your HP up, and don't nap in front of her!<k>"},
};

static void foeKey(int foe, char* out, size_t size) {
    snprintf(out, size, "pg %s", kFoe[foe][0]);
}

static void variantTexts(PortEnemyVariant* v, int foe) {
    char key[48];
    snprintf(v->name, sizeof(v->name), "%s", portPgTr(kFoe[foe][0]));
    snprintf(v->tattle, sizeof(v->tattle), "%s", portGameLayout(portPgTr(kFoe[foe][1]), 30, 3));
    foeKey(foe, key, sizeof(key));
    portTattlesPlusFoe(v->baseKind, key);
}

/* the champion's team: him at his place, a Red Chomp either side */
static int championGroup(const NpcSetupBattleInfo* tbl) {
    const BattleGroupSetup* hawk = tbl[CHAMPION_SETUP].select != NULL ? tbl[CHAMPION_SETUP].select[0].groupSetup : NULL;
    const BattleGroupSetup* chomps = tbl[CHOMP_SETUP].select != NULL ? tbl[CHOMP_SETUP].select[0].groupSetup : NULL;
    if (hawk == NULL || chomps == NULL || hawk->numEnemies < 1 || chomps->numEnemies < 1) {
        return 0;
    }
    sGroup = *hawk;
    sUnits[0] = hawk->enemyData[0];
    sUnits[1] = chomps->enemyData[0];
    sUnits[2] = chomps->enemyData[0];
    sUnits[1].position.x = 150.0f;
    sUnits[1].position.z = 30.0f;
    sUnits[2].position.x = 40.0f;
    sUnits[2].position.z = 30.0f;
    sGroup.numEnemies = 3;
    sGroup.enemyData = sUnits;
    portEnemyVariantInit(&sVariants[0], sUnits[0].unitKindParams->unitType);
    sVariants[0].hpPercent = 300;
    sVariants[0].attack = 3;
    sVariants[0].defense = 1;
    sVariants[0].color = 0xF0C850FFu;
    sVariants[0].sizePercent = 115;
    sVariants[0].move = PORT_VARIANT_MOVE_BURN;
    sVariants[0].coins = 50;
    variantTexts(&sVariants[0], FOE_TALON);
    portEnemyVariantInit(&sVariants[1], sUnits[1].unitKindParams->unitType);
    sVariants[1].hpPercent = 150;
    sVariants[1].attack = 1;
    sVariants[1].color = 0xB08A30FFu;
    sVariants[1].sizePercent = 90;
    variantTexts(&sVariants[1], FOE_TALON_CHOMP);
    portEnemyVariantArm(sVariants, 2);
    return 1;
}

static void nighttail(const NpcSetupBattleInfo* tbl) {
    const BattleGroupSetup* g = tbl[GLOOMTAIL_SETUP].select[0].groupSetup;
    portEnemyVariantInit(&sVariants[0], g->enemyData[0].unitKindParams->unitType);
    sVariants[0].hpPercent = 250;
    sVariants[0].attack = 2;
    sVariants[0].defense = 1;
    sVariants[0].color = 0x6A50A8FFu;
    sVariants[0].sizePercent = 105;
    sVariants[0].move = PORT_VARIANT_MOVE_SLEEP;
    sVariants[0].coins = 80;
    variantTexts(&sVariants[0], FOE_NIGHTTAIL);
    portEnemyVariantArm(sVariants, 1);
}

USER_FUNC(evt_pg_fight);
USER_FUNC(evt_pg_fight_end);

static EVT_BEGIN(pg_fight_evt)
    WAIT_FRAMES(20)
    CALL(evt_npc_entry, STRING("pg_foe"), STRING("c_kuribo"))
    CALL(evt_npc_flag_onoff, 1, STRING("pg_foe"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
    CALL(evt_npc_set_position, STRING("pg_foe"), 0, -1000, 0)
    CALL(evt_pg_fight, STRING("pg_foe"), LW(0), LW(1), LW(2), LW(3), LW(4))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    IF_INT_EQUAL(LW(1), 1)
        CALL(evt_npc_set_battle_rule, STRING("pg_foe"), LW(2), LW(3), LW(4))
    END_IF
    CALL(evt_npc_battle_start, STRING("pg_foe"))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_npc_get_battle_result, LW(0))
    SET_VALUE(LW(5), 0)
    IF_INT_EQUAL(LW(1), 1)
        CALL(evt_npc_get_battle_rule_keep_result, LW(5))
    END_IF
    CALL(evt_pg_fight_end, LW(0), LW(5))
    RETURN
EVT_END()

static EVT_BEGIN(pg_fight_map_init)
    SPAWN_EVENT(pg_fight_evt)
    RETURN
EVT_END()

static void goBack(void) {
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sReturn[0] != '\0' ? sReturn : "gor_01", NULL);
}

/* in: the stand-in's name; out: 1 when the battle is set */
USER_FUNC(evt_pg_fight) {
    EvtWord* args = event->args;
    NpcEntry* npc = npcNameToPtr_NoAssert((const char*)evtGetValue(event, args[0]));
    AreaData* ad;
    const NpcSetupBattleInfo* tbl;
    int setup;
    (void)isFirstCall;
    evtSetValue(event, args[1], 0);
    if (sKind == FIGHT_NONE && pgMap()) {
        /* (here with no fight: a save or state from these rooms loaded, sKind not in it. The room has no way
           out, so back to the town rather than left there for ever) */
        printf("[postgame] in %s with no fight: back\n", gp->currentMapName);
        fflush(stdout);
        goBack();
        return EVT_RETURN_DONE;
    }
    if (sKind == FIGHT_NONE || npc == NULL || strcmp(gp->currentMapName, kMap[sKind]) != 0) {
        return EVT_RETURN_DONE;
    }
    ad = areaDataPtr(kArea[sKind]);
    tbl = ad != NULL ? (const NpcSetupBattleInfo*)ad->btlSetupTbl : NULL;
    setup = sKind == FIGHT_EXHIBITION                          ? kTeams[sTeam].setup
            : sKind == FIGHT_CHAMPION || sKind == FIGHT_MUSH ? CHAMPION_SETUP
                                                             : GLOOMTAIL_SETUP;
    if (tbl == NULL || tbl[setup].select == NULL) {
        printf("[postgame] no battle %d in %s's table\n", setup, kArea[sKind]);
        fflush(stdout);
        sKind = FIGHT_NONE;
        goBack();
        return EVT_RETURN_DONE;
    }
    sInfo = tbl[setup];
    sInfo.fixedItem = 0;
    sInfo.swFlag = -1;
    sInfo.altSelect = NULL;
    sInfo.battleFlags |= NPC_BATTLE_LOSS_OK;
    if (sKind == FIGHT_CHAMPION) {
        if (!championGroup(tbl)) {
            sKind = FIGHT_NONE;
            goBack();
            return EVT_RETURN_DONE;
        }
        memset(sSelect, 0, sizeof(sSelect));
        sSelect[0].weight = 1;
        sSelect[0].groupSetup = &sGroup;
        sSelect[0].stageData = tbl[CHAMPION_SETUP].select[0].stageData;
        sInfo.select = sSelect;
    } else if (sKind == FIGHT_NIGHTTAIL) {
        nighttail(tbl);
        sInfo.bgmName = "BGM_BOSS_STG8_3RDHEAD1";
    } else if (sKind == FIGHT_MUSH) {
        int rule = 0, param = 0, param2 = 0;
        if (!portPrinceMushSetup(&sInfo, &rule, &param, &param2)) {
            sKind = FIGHT_NONE;
            goBack();
            return EVT_RETURN_DONE;
        }
        npcSetupBattleInfo(npc, &sInfo);
        printf("[postgame] Prince Mush: an Exhibition Match\n");
        fflush(stdout);
        evtSetValue(event, args[1], 1);
        evtSetValue(event, args[2], rule != 0); /* (an Exhibition Match: no condition) */
        evtSetValue(event, args[3], rule);
        evtSetValue(event, args[4], param);
        evtSetValue(event, args[5], param2);
        return EVT_RETURN_DONE;
    }
    if (sKind == FIGHT_EXHIBITION && sTier >= PORT_EXHIBITION_TIER_HEAT) {
        armHeat(tbl[setup].select[0].groupSetup);
    }
    npcSetupBattleInfo(npc, &sInfo);
    printf("[postgame] %s: battle %d\n", portExhibitionRunning(), setup);
    evtSetValue(event, args[1], 1);
    /* Champions' medals: Grubba's condition for the card and Heat (the script sets it on the stand-in) */
    evtSetValue(event, args[2], 0);
    if (sKind == FIGHT_EXHIBITION && sTier >= PORT_EXHIBITION_TIER_CARD) {
        const Condition* c = teamCondition(sTeam);
        evtSetValue(event, args[2], 1);
        evtSetValue(event, args[3], c->rule);
        evtSetValue(event, args[4], c->param);
        evtSetValue(event, args[5], c->param2);
        printf("[postgame] %s: Grubba's condition, rule %d (%d, %d)\n", portExhibitionTierName(sTier), c->rule,
               c->param, c->param2);
    }
    if (sGauntlet > 0) {
        printf("[postgame] gauntlet: bout %d\n", sGauntlet);
    }
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* the gauntlet's next bout after a win (the same room again: its script sets the next battle), 0 when it's over */
static int gauntletNext(int won) {
    if (sGauntlet <= 0) {
        return 0;
    }
    medalsRead();
    if (won) {
        sGauntletLast = sGauntlet;
        if (sGauntlet > sGauntletBest) {
            sGauntletBest = sGauntlet;
            medalsWrite();
        }
    }
    if (won && sKind == FIGHT_EXHIBITION && (sTeam > 0 || portChampionOpen())) {
        sGauntlet++;
        if (sTeam > 0) {
            sTeam--;
        } else {
            sKind = FIGHT_CHAMPION; /* (after the credits: the Golden Talon last) */
        }
        printf("[postgame] gauntlet: bout %d next, no rest\n", sGauntlet);
        fflush(stdout);
        portCoopNotice("The next champion steps into the ring!");
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, kMap[sKind], NULL);
        return 1;
    }
    printf("[postgame] gauntlet over: %d bout(s) won, the best %d\n", won ? sGauntlet : sGauntlet - 1, sGauntletBest);
    fflush(stdout);
    if (won) {
        portCoopNotice("The whole gauntlet beaten!");
        portModeGoal(PB_VERSUS, "exhibition"); /* (the Playbill: Exhibition champion) */
    }
    sGauntlet = 0;
    return 0;
}

/* the Playbill's rank for exhibitions (each device its own): teams with a medal, 1, 3, 6, 10 and all of them */
static void playbillRank(void) {
    int t, n = 0, rank;
    for (t = 0; t < TEAMS; t++) {
        n += sMedal[t] > 0;
    }
    rank = n >= TEAMS ? 5 : n >= 10 ? 4 : n >= 6 ? 3 : n >= 3 ? 2 : n >= 1 ? 1 : 0;
    if (rank > 0) {
        portModeRank(PB_VERSUS, rank);
    }
}

/* in: the result (1 won, 3 lost, 4 fled), and Grubba's condition's (6 kept) when one was set */
/* Champions' medals' results card (port/include/port/results.h): a challenge's medal, or the gauntlet's run;
   Try again or Leave. The script waits on it (sCardWait). */
static int sCardWait;
static int sCardTeam, sCardTier, sCardGauntlet;

static void medalCard(int result, int ok, int tierWon, int gauntletWon) {
    char line[96];
    const int gauntlet = gauntletWon >= 0;
    portResultsBegin(gauntlet ? "exhibition.gauntlet" : "exhibition.medals", "Exhibition matches",
                     (gauntlet ? gauntletWon > 0 : ok) ? PORT_RESULTS_WON
                     : result == 4                     ? PORT_RESULTS_LEFT
                                                       : PORT_RESULTS_LOST,
                     0);
    if (gauntlet) {
        portResultsSubtitle("Champions' gauntlet");
        portResultsStatInt("Bouts won", gauntletWon, PORT_RESULTS_HIGHER);
    } else {
        snprintf(line, sizeof(line), "%s: %s", portTr(kTeams[sCardTeam].name), portTr(portExhibitionTierName(sCardTier)));
        portResultsSubtitle(line);
        if (tierWon > 0) {
            portResultsReward(-1, tierWon == 3 ? "A gold medal!" : tierWon == 2 ? "A silver medal!" : "A bronze medal!");
        } else if (result == 1) {
            portResultsFell(NULL, "Grubba's condition was broken: no medal this time.");
        }
        snprintf(line, sizeof(line), "%d/3", portExhibitionMedal(sCardTeam));
        portResultsStat("Champions' medals", line);
    }
    portResultsRetryLabel("Try again");
    portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_LEAVE, NULL);
    portResultsShow(PORT_RESULTS_IN_FIELD);
    printf("[postgame] the results card\n");
    fflush(stdout);
}

USER_FUNC(evt_pg_fight_end) {
    const int result = evtGetValue(event, event->args[0]);
    const int kept = evtGetValue(event, event->args[1]);
    const int wasGauntlet = sGauntlet;
    int tierWon = 0;
    if (!isFirstCall && sCardWait) {
        unsigned action;
        if (portResultsUp() != 0) {
            return EVT_RETURN_BLOCK;
        }
        sCardWait = 0;
        action = portResultsLastAction(NULL);
        printf("[postgame] the card closed (%s)\n", action == PORT_RESULTS_RETRY ? "try again" : "leave");
        fflush(stdout);
        if (action == PORT_RESULTS_RETRY) {
            /* the same room again: its script sets the same challenge (or the gauntlet from its first team) */
            sKind = FIGHT_EXHIBITION;
            sTeam = sCardGauntlet ? GAUNTLET_TEAMS - 1 : sCardTeam;
            sTier = sCardGauntlet ? 0 : sCardTier;
            sGauntlet = sCardGauntlet ? 1 : 0;
            if (sGauntlet) {
                sGauntletLast = 0;
            }
            marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
            seqSetSeq(SEQ_MAP_CHANGE, kMap[sKind], NULL);
            return EVT_RETURN_DONE;
        }
        sKind = FIGHT_NONE;
        goBack();
        return EVT_RETURN_DONE;
    }
    if (sKind == FIGHT_MUSH) {
        portPrinceMushResult(result, kept);
        sKind = FIGHT_NONE;
        goBack();
        return EVT_RETURN_DONE;
    }
    if (result == 1 && sKind == FIGHT_CHAMPION) {
        swSet(PORT_GSWF_PG_CHAMPION_BEATEN);
    } else if (result == 1 && sKind == FIGHT_NIGHTTAIL) {
        swSet(PORT_GSWF_PG_NIGHTTAIL_BEATEN);
    }
    printf("[postgame] %s: %s\n", portExhibitionRunning() != NULL ? portExhibitionRunning() : "?",
           result == 1 ? "won" : result == 4 ? "fled" : "lost");
    if (result != 4) {
        portModePlayed(PB_VERSUS); /* (the Playbill: a match finished, won or not) */
    }
    if (sKind == FIGHT_EXHIBITION && portExhibitionMedalsOn() && sGauntlet == 0) {
        const int ok = result == 1 && (sTier == PORT_EXHIBITION_TIER_WIN || kept == 6);
        if (sTier >= PORT_EXHIBITION_TIER_CARD) {
            printf("[postgame] Grubba's condition %s\n", kept == 6 ? "kept" : "broken");
        }
        medalsRead();
        if (ok) {
            tierWon = sTier + 1;
        }
        if (ok && sMedal[sTeam] < sTier + 1) {
            sMedal[sTeam] = (unsigned char)(sTier + 1);
            medalsWrite();
            printf("[postgame] medal: %s, tier %d\n", kTeams[sTeam].name, sTier + 1);
        }
        playbillRank();
        sCardTeam = sTeam;
        sCardTier = sTier;
        sCardGauntlet = 0;
        fflush(stdout);
        medalCard(result, ok, tierWon, -1);
        sCardWait = 1;
        return EVT_RETURN_BLOCK;
    }
    fflush(stdout);
    if (gauntletNext(result == 1)) {
        return EVT_RETURN_DONE;
    }
    if (wasGauntlet && portExhibitionMedalsOn()) {
        sCardTeam = sTeam;
        sCardTier = 0;
        sCardGauntlet = 1;
        medalCard(result, result == 1, 0, result == 1 ? wasGauntlet : wasGauntlet - 1);
        sCardWait = 1;
        return EVT_RETURN_BLOCK;
    }
    sKind = FIGHT_NONE;
    goBack();
    return EVT_RETURN_DONE;
}

static void returnToSpot(void) {
    PartyEntry* party;
    int i;
    if (!sReturnPosAsked || sKind != FIGHT_NONE) {
        return;
    }
    if (strcmp(gp->currentMapName, sReturn) != 0) {
        if (!pgMap()) {
            sReturnPosAsked = 0; /* (somewhere else) */
        }
        return;
    }
    if (!marioChkCtrl()) {
        return;
    }
    sReturnPosAsked = 0;
    marioGetPtr()->position = sReturnPos;
    for (i = 0; i < 2; i++) {
        if ((party = partyGetPtr(i == 0 ? partyCtrlNo : 1)) != NULL) {
            party->position = sReturnPos; /* (a step to Mario's side, not inside him) */
            party->position.x -= 30.0f;
            party->position.z -= 10.0f;
        }
    }
    printf("[postgame] back where Mario stood (%.0f %.0f %.0f)\n", sReturnPos.x, sReturnPos.y, sReturnPos.z);
    fflush(stdout);
}

void portExhibitionFrame(void) {
    int kind;
    if (gp == NULL) {
        return;
    }
    if (sKind != FIGHT_NONE && (seqGetSeq() == SEQ_GAME_OVER || seqGetSeq() == SEQ_TITLE)) {
        sKind = FIGHT_NONE;
        sGauntlet = 0;
    }
    if (seqGetSeq() != SEQ_GAME || gp->inBattle || seqCheckSeq() || marioStGetSystemLevel() != 0) {
        return;
    }
    returnToSpot();
    kind = __atomic_exchange_n(&sAskKind, 0, __ATOMIC_SEQ_CST);
    if (kind == FIGHT_NONE || sKind != FIGHT_NONE) {
        return;
    }
    sKind = kind;
    sTeam = __atomic_load_n(&sAskTeam, __ATOMIC_SEQ_CST);
    sTier = kind == FIGHT_EXHIBITION ? __atomic_load_n(&sAskTier, __ATOMIC_SEQ_CST) : 0;
    sGauntlet = kind == FIGHT_EXHIBITION && __atomic_exchange_n(&sAskGauntlet, 0, __ATOMIC_SEQ_CST) ? 1 : 0;
    if (sGauntlet) {
        sGauntletLast = 0;
        printf("[postgame] gauntlet begins: %s first\n", kTeams[sTeam].name);
    } else if (sTier > 0) {
        printf("[postgame] challenge: %s, %s\n", kTeams[sTeam].name, portExhibitionTierName(sTier));
    }
    snprintf(sReturn, sizeof(sReturn), "%s", gp->currentMapName);
    sReturnPos = marioGetPtr()->position;
    sReturnPosAsked = 1;
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, kMap[kind], NULL);
}

void portExhibitionRegister(void) {
    int i;
    for (i = 0; i < FOES; i++) {
        char key[48];
        foeKey(i, key, sizeof(key));
        portTattlesPlusAddEntry(key, kFoe[i][0], kFoe[i][1], NULL);
    }
    portModsAddHostMap("tou_pg", pg_fight_map_init, "tou_03");
    portModsAddHostMap("las_pg", pg_fight_map_init, "las_26");
}
