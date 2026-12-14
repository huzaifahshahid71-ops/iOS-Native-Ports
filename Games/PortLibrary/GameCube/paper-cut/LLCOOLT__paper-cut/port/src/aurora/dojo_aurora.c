/* The action-command dojo's battle (port/include/port/dojo.h, docs/DOJO.md):
 * a practice fight on the Glitz Pit's ring against one of the Glitz Pit's
 * own fighters, run by the game's own battle code. The map is the mode's own
 * (tou_d0: the ring's files and the Glitz Pit's REL, as the modes' maps in
 * modes_aurora.c), whose script starts the battle with an invisible stand-in
 * NPC as the area's scripts do; the battle's stage, audience and music are
 * the Pit's first match's, its one enemy a copy of the chosen fighter's unit
 * kind that never falls (dojo_pc.c fills its HP back, and lets it attack only
 * as asked) and gives no Star Points or coins.
 *
 * Mario is lent: his pouch as it was is put back when the dojo ends (Run
 * Away, the Modes tab's Leave, a Game Over or the title), so nothing done in
 * the dojo (items used, the "every move" loadout) stays. No autosave meanwhile.
 * Offline only: not during online play or a replay. */
#include "port/hud.h"
#include "port/dojo.h"
#include "port/guard_notes.h"
#include "port/tr.h"
#include "port/ui_kit.h"
/* port/include/port/gameplus.h's (not included: its PORT_LOADOUT_COUNT and modes.h's clash) */
int portGameplus(const char* key);
void portAcAssistsDojoNotice(void); /* (no assist in its battles) */
#include "port/hook_list.h"
#include "port/mod_host.h"
#include "port/moderun.h"
#include "port/modes.h"
#include "port/mods.h"
#include "port/pm64.h"
#include "port/raid.h"
#include "port/replay.h"
#include "port/results.h"
#include "port/statesync.h"
#include "port/companion.h"
#include "battle/battle.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "data/mapdata.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "evt/evt_cmd.h"
#include "evt/evt_npc.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario_party.h"
#include "data/item_data.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

#include <stdio.h>

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture */
#include <stdlib.h>
#include <string.h>

void npcSetupBattleInfo(NpcEntry* npc, NpcSetupBattleInfo* setup); /* npcdrv.c */

#define DOJO_MAP "tou_d0"
#define DOJO_FILES "tou_03" /* the Glitz Pit's ring */
#define DOJO_STAGE_SETUP 1  /* btlsetup_tou_tbl: the first match's stage, audience and music */
#define DUMMY_HP 99

/* The Glitz Pit's fighters (their unit kinds' names, btl_un_*), roughly in
 * the order the Pit's ranking meets them; the English when no game runs. */
static void portDojoReadBossNames(void); /* (a boss's attack: its names likewise) */

static const struct {
    const char* tag;
    const char* english;
} kDummies[] = {
    {"btl_un_kuriboo", "Goomba"},
    {"btl_un_hinnya", "Spinia"},
    {"btl_un_hannya", "Spania"},
    {"btl_un_togezo", "Spiny"},
    {"btl_un_nokonoko_fighter", "KP Koopa"},
    {"btl_un_patapata_fighter", "KP Paratroopa"},
    {"btl_un_sambo", "Pokey"},
    {"btl_un_honenoko", "Dull Bones"},
    {"btl_un_basabasa", "Swooper"},
    {"btl_un_bomhei", "Bob-omb"},
    {"btl_un_borodo", "Bandit"},
    {"btl_un_borodo_king", "Big Bandit"},
    {"btl_un_togedaruma", "Bristle"},
    {"btl_un_chorobon", "Fuzzy"},
    {"btl_un_green_chorobon", "Green Fuzzy"},
    {"btl_un_flower_chorobon", "Flower Fuzzy"},
    {"btl_un_crimson_togemet", "Red Spike Top"},
    {"btl_un_hyper_sinnosuke", "Hyper Bald Cleft"},
    {"btl_un_iron_sinemon", "Iron Cleft"},
    {"btl_un_hammer_bros", "Hammer Bro"},
    {"btl_un_boomerang_bros", "Boomerang Bro"},
    {"btl_un_fire_bros", "Fire Bro"},
    {"btl_un_jyugem", "Lakitu"},
    {"btl_un_kamec_red", "Red Magikoopa"},
    {"btl_un_kamec_white", "White Magikoopa"},
    {"btl_un_kamec_green", "Green Magikoopa"},
    {"btl_un_piders", "Pider"},
    {"btl_un_burst_wanwan", "Red Chomp"},
    {"btl_un_monochrome_pakkun", "Pale Piranha"},
    {"btl_un_monochrome_kurokumorn", "Dark Puff"},
    {"btl_un_ura_noko", "Shady Koopa"},
    {"btl_un_ura_pata", "Shady Paratroopa"},
    {"btl_un_togenoko_ace", "Dark Koopatrol"},
    {"btl_un_dark_keeper", "Dark Craw"},
};
#define DUMMY_COUNT ((int)(sizeof(kDummies) / sizeof(kDummies[0])))

/* the names as the game says them (UTF-8), read on the game's frame */
static char sNames[DUMMY_COUNT][48];
static int sNamesRead;

int portDojoDummyCount(void) {
    return DUMMY_COUNT;
}

const char* portDojoDummyName(int i) {
    if (i < 0 || i >= DUMMY_COUNT) {
        return "";
    }
    return sNamesRead && sNames[i][0] != '\0' ? sNames[i] : kDummies[i].english;
}

/* the partners' (by the game's party id) and the command types' names likewise */
static char sPartnerNames[8][48];
static char sTypeNames[PORT_DOJO_TYPES][48];

const char* portDojoPartnerName(int party) {
    static const char* const kEnglish[8] = {"", "Goombella", "Koops", "Bobbery", "Yoshi", "Flurrie", "Vivian", "Ms. Mowz"};
    if (party < 1 || party > 7) {
        return "";
    }
    return sPartnerNames[party][0] != '\0' ? sPartnerNames[party] : kEnglish[party];
}

const char* portDojoTypeLabel(int type) {
    return type >= 0 && type < PORT_DOJO_TYPES && sTypeNames[type][0] != '\0' ? sTypeNames[type] : NULL;
}

/* the game's text tag as UTF-8 into out (kept when it reads the same) */
static void gameName(const char* game, char* out, int size) {
    char text[48];
    text[0] = '\0';
    if (game != NULL && game[0] != '\0') {
        portCompanionUtf8(game, text, (int)sizeof(text), 0);
    }
    if (strcmp(text, out) != 0) {
        snprintf(out, (size_t)size, "%s", text);
    }
}

static const char* found(const char* tag) {
    const char* s = msgSearch(tag);
    return s != NULL && strcmp(s, tag) != 0 ? s : NULL;
}

static void readNames(void) {
    static const char* const kPartyMsg[8] = {NULL,          "name_party0", "name_party1", "name_party2",
                                             NULL,          "name_party4", "name_party5", "name_party6"};
    static const char* const kTypeMsg[PORT_DOJO_TYPES] = {"btl_cmd_act_jump", "btl_cmd_act_hammer",
                                                          "btl_cmd_act_super_action"};
    static const int kTypeParty[PORT_DOJO_TYPES] = {0, 0, 0, 1, 2, 5, 4, 6, 3, 7, 0, 0, 0};
    int i;
    if (gp == NULL || seqGetSeq() != SEQ_GAME) {
        return;
    }
    for (i = 0; i < DUMMY_COUNT; i++) {
        gameName(found(kDummies[i].tag), sNames[i], (int)sizeof(sNames[i]));
    }
    portDojoReadBossNames();
    for (i = 1; i <= 7; i++) {
        gameName(i == 4 ? pouchGetYoshiName() : found(kPartyMsg[i]), sPartnerNames[i], (int)sizeof(sPartnerNames[i]));
    }
    for (i = 0; i < PORT_DOJO_TYPES; i++) {
        if (kTypeParty[i] != 0) {
            snprintf(sTypeNames[i], sizeof(sTypeNames[i]), "%s", sPartnerNames[kTypeParty[i]]);
        } else if (kTypeMsg[i] != NULL) {
            gameName(found(kTypeMsg[i]), sTypeNames[i], (int)sizeof(sTypeNames[i]));
        }
    }
    sNamesRead = 1;
}

/* --- the state --- */

enum { DOJO_OFF, DOJO_GOING, DOJO_FIGHT };
static int sState;
static PortDojoSetup sSetup;
static char sReturnMap[16];
static PouchData sFilePouch; /* Mario as he was */
static int sStartAsked, sStopAsked; /* from the settings page's thread (__atomic) */
static PortDojoSetup sAsked;

/* --- the battle --- */

static NpcSetupBattleInfo sInfo;
static NpcBattleSelect sSelect[2];
static BattleGroupSetup sGroup;
static BattleUnitSetup sDummy;
static BattleUnitKind sDummyKind;
static PointDropData sNoDrops[1];

USER_FUNC(evt_dojo_battle);
USER_FUNC(evt_dojo_battle_end);

static EVT_BEGIN(dojo_fight_evt)
    WAIT_FRAMES(20)
    CALL(evt_npc_entry, STRING("dojo_dummy"), STRING("c_kuribo"))
    CALL(evt_npc_flag_onoff, 1, STRING("dojo_dummy"), NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_SHADOW)
    CALL(evt_npc_set_position, STRING("dojo_dummy"), 0, -1000, 0)
    CALL(evt_dojo_battle, STRING("dojo_dummy"), LW(0))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    CALL(evt_npc_battle_start, STRING("dojo_dummy"))
    CALL(evt_npc_wait_battle_end)
    CALL(evt_npc_get_battle_result, LW(0))
    CALL(evt_dojo_battle_end, LW(0))
    RETURN
EVT_END()

static EVT_BEGIN(dojo_map_init)
    SPAWN_EVENT(dojo_fight_evt)
    RETURN
EVT_END()

/* the chosen fighter's place in the Pit's lineups (the area's battle table) */
static const BattleUnitSetup* findFighter(const NpcSetupBattleInfo* tbl, const char* tag) {
    int i, k;
    for (i = 1; i < 26 && tbl[i].name != NULL; i++) {
        const NpcBattleSelect* sel = tbl[i].select;
        const BattleGroupSetup* g;
        if (sel == NULL || (g = sel[0].groupSetup) == NULL) {
            continue;
        }
        for (k = 0; k < g->numEnemies; k++) {
            const BattleUnitSetup* u = &g->enemyData[k];
            if (u->unitKindParams != NULL && u->unitKindParams->name != NULL && strcmp(u->unitKindParams->name, tag) == 0) {
                return u;
            }
        }
    }
    return NULL;
}

static void endDojo(void);

/* --- a boss's attack (ballot 2 #44; port/include/port/dojo.h) --- */

/* The story's bosses, the boss rush's order and fights (modes_aurora.c's kBosses: the same maps' files and battle
 * table entries), each on a dojo map of its area (its REL by the name's prefix), and the Tattle Log kinds whose
 * moves are its own. */
typedef struct DojoBoss {
    const char* map;
    const char* files;
    short battle;
    const char* english; /* its name with no game, or for a group the game has no one name for (a portTr key) */
    signed char ownName; /* 1-3: the first kinds' own names in the game's text, joined (0: english, translated) */
    short kinds[7];      /* BattleUnitType, 0 ends */
} DojoBoss;

static const DojoBoss kBosses[] = {
    {"gor_d1", "gor_00", 2, "Lord Crump", 1, {UNIT_LORD_CRUMP_PROLOGUE}},
    {"tik_d1", "tik_02", 3, "Blooper", 1, {UNIT_BLOOPER, UNIT_BLOOPER_LEFT_TENTACLE, UNIT_BLOOPER_RIGHT_TENTACLE}},
    {"hei_d1", "hei_10", 19, "Gold Fuzzy", 1, {UNIT_GOLD_FUZZY, UNIT_FUZZY_HORDE}},
    {"gon_d1", "gon_11", 20, "Hooktail", 1, {UNIT_HOOKTAIL}},
    {"win_d1", "win_00", 4, "The Shadow Sirens", 3, {UNIT_BELDAM_CHAPTER2, UNIT_MARILYN_CHAPTER2, UNIT_VIVIAN_CHAPTER2}},
    {"mri_d1", "mri_20", 20, "Magnus von Grapple", 1, {UNIT_MAGNUS, UNIT_X_FIST}},
    {DOJO_MAP, DOJO_FILES, 23, "Macho Grubba", 1, {UNIT_MACHO_GRUBBA}},
    {"jin_d1", "jin_04", 5, "Doopliss", 1,
     {UNIT_DOOPLISS_CHAPTER4_FIGHT1, UNIT_DOOPLISS_CHAPTER4_INVINCIBLE, UNIT_DOOPLISS_CHAPTER4_FIGHT2}},
    {"muj_d1", "muj_12", 4, "Cortez", 1,
     {UNIT_CORTEZ, UNIT_CORTEZ_BONE_PILE, UNIT_CORTEZ_SWORD, UNIT_CORTEZ_HOOK, UNIT_CORTEZ_RAPIER, UNIT_CORTEZ_SABER}},
    {"muj_d1", "muj_12", 5, "Lord Crump and the X-Nauts", 2,
     {UNIT_LORD_CRUMP_CHAPTER5, UNIT_X_NAUTS_CRUMP_FORMATION1, UNIT_X_NAUTS_CRUMP_FORMATION2,
      UNIT_X_NAUTS_CRUMP_FORMATION3}},
    {"rsh_d1", "rsh_06_a", 1, "Smorg", 1,
     {UNIT_SMORG, UNIT_SMORG_MIASMA_TENTACLE_A, UNIT_SMORG_MIASMA_TENTACLE_B, UNIT_SMORG_MIASMA_TENTACLE_C,
      UNIT_SMORG_MIASMA_CLAW}},
    {"aji_d1", "aji_00", 5, "Magnus von Grapple 2.0", 1, {UNIT_MAGNUS2_0, UNIT_X_PUNCH}},
    {"las_d1", "las_26", 14, "Gloomtail", 1, {UNIT_GLOOMTAIL}},
    {"las_d2", "las_28", 15, "Sir Grodus", 1, {UNIT_GRODUS, UNIT_GRODUS_X}},
    {"las_d2", "las_28", 13, "Bowser and Kammy", 2, {UNIT_BOWSER_CHAPTER8, UNIT_KAMMY_KOOPA}},
    {"las_d3", "las_29", 16, "The Shadow Queen", 1,
     {UNIT_SHADOW_QUEEN_PEACH, UNIT_SHADOW_QUEEN_INVINCIBLE, UNIT_SHADOW_QUEEN_DEMON,
      UNIT_SHADOW_QUEEN_LEFT_RIGHT_HAND, UNIT_SHADOW_QUEEN_DEAD_HANDS}},
};
#define BOSS_COUNT ((int)(sizeof(kBosses) / sizeof(kBosses[0])))

static char sBossNames[BOSS_COUNT][64];

/* the map the dojo's fight is on now: the boss's, or the Glitz Pit's ring */
static const char* dojoMap(void) {
    return sSetup.practice && sSetup.boss >= 0 && sSetup.boss < BOSS_COUNT ? kBosses[sSetup.boss].map : DOJO_MAP;
}

/* the bosses' names in the game's text (its Tattle Log's names for the first kinds: a group's joined, "Bowser and
 * Kammy Koopa"), or the English when the disc hasn't them */
static void portDojoReadBossNames(void) {
    int b, k;
    for (b = 0; b < BOSS_COUNT; b++) {
        char names[3][48];
        const int want = kBosses[b].ownName;
        int got = 0;
        for (k = 0; k < want && k < 3; k++) {
            const TattleEntry* t = battleGetUnitMonosiriPtr(kBosses[b].kinds[k]);
            const char* text = t != NULL && t->enemyTag != NULL ? found(t->enemyTag) : NULL;
            names[k][0] = '\0';
            if (text != NULL) {
                gameName(text, names[k], (int)sizeof(names[k]));
            }
            got += names[k][0] != '\0';
        }
        if (want == 0 || got < want) {
            snprintf(sBossNames[b], sizeof(sBossNames[b]), "%s", portTr(kBosses[b].english));
        } else if (want == 1) {
            snprintf(sBossNames[b], sizeof(sBossNames[b]), "%s", names[0]);
        } else if (want == 2) {
            snprintf(sBossNames[b], sizeof(sBossNames[b]), "%s", portTrf("%s and %s", names[0], names[1]));
        } else {
            snprintf(sBossNames[b], sizeof(sBossNames[b]), "%s", portTrf("%s, %s and %s", names[0], names[1], names[2]));
        }
    }
}

static int bossHasKind(int b, int kind) {
    int i;
    for (i = 0; i < 7 && kBosses[b].kinds[i] != 0; i++) {
        if (kBosses[b].kinds[i] == kind) {
            return 1;
        }
    }
    return 0;
}

/* the boss's moves in the notes, each once by name (as its Tattle card lists them): up to max */
#define BOSS_MOVES 24
static int bossMoves(int b, PortGuardNote* out, int max) {
    const int all = portGuardNotesAll();
    int i, j, n = 0;
    if (b < 0 || b >= BOSS_COUNT) {
        return 0;
    }
    for (i = 0; i < all && n < max; i++) {
        PortGuardNote g;
        int dup = 0;
        if (!portGuardNotesAt(i, &g) || !bossHasKind(b, g.kind)) {
            continue;
        }
        for (j = 0; j < n; j++) {
            if (out[j].signature == g.signature ||
                (out[j].english != NULL && g.english != NULL && strcmp(out[j].english, g.english) == 0)) {
                dup = 1;
                break;
            }
        }
        if (!dup) {
            out[n++] = g;
        }
    }
    return n;
}

int portDojoBossCount(void) {
    return BOSS_COUNT;
}

const char* portDojoBossName(int b) {
    if (b < 0 || b >= BOSS_COUNT) {
        return "";
    }
    return sBossNames[b][0] != '\0' ? sBossNames[b] : kBosses[b].english;
}

int portDojoBossMoveCount(int b) {
    PortGuardNote moves[BOSS_MOVES];
    return bossMoves(b, moves, BOSS_MOVES);
}

const char* portDojoBossMoveName(int b, int i) {
    static char sName[8][64];
    static int sAt;
    PortGuardNote moves[BOSS_MOVES];
    const int n = bossMoves(b, moves, BOSS_MOVES);
    char* out;
    if (i < 0 || i >= n) {
        return "";
    }
    out = sName[sAt++ & 7];
    snprintf(out, 64, "%s", portGuardNoteTitleUtf8(&moves[i]));
    return out;
}

int portDojoBossStep(int b, int dir) {
    int k;
    for (k = 0; k < BOSS_COUNT; k++) {
        const int at = ((b + (dir == 0 ? k : dir * (k + 1))) % BOSS_COUNT + BOSS_COUNT) % BOSS_COUNT;
        if (portDojoBossMoveCount(at) > 0) {
            return at;
        }
    }
    return -1;
}

/* the move practised: its weapons' signatures (the move's own, and its namesakes': a sword's front and rear
   slash are one move to the notes), its name; the boss's units' scripts searched for them */
#define TARGET_SIGS 8
static unsigned sTargetSig[TARGET_SIGS];
static int sTargetSigs;
static char sTargetName[64];
static int sBossWaiting;   /* the move's unit isn't out yet */
static int sBossPractising; /* a unit makes it now */
static unsigned sBossFrames;

int portDojoBossWaiting(void) {
    return sState == DOJO_FIGHT && sSetup.practice && sBossWaiting;
}

static void bossTarget(void) {
    PortGuardNote moves[BOSS_MOVES];
    const int n = bossMoves(sSetup.boss, moves, BOSS_MOVES);
    const int all = portGuardNotesAll();
    int i;
    sTargetSigs = 0;
    sTargetName[0] = '\0';
    if (sSetup.move < 0 || sSetup.move >= n) {
        return;
    }
    snprintf(sTargetName, sizeof(sTargetName), "%s", moves[sSetup.move].english != NULL
                                                         ? moves[sSetup.move].english : portGuardNoteTitleUtf8(&moves[sSetup.move]));
    sTargetSig[sTargetSigs++] = moves[sSetup.move].signature;
    for (i = 0; i < all && sTargetSigs < TARGET_SIGS; i++) {
        PortGuardNote g;
        if (portGuardNotesAt(i, &g) && bossHasKind(sSetup.boss, g.kind) && g.signature != sTargetSig[0] &&
            g.english != NULL && moves[sSetup.move].english != NULL && strcmp(g.english, moves[sSetup.move].english) == 0) {
            sTargetSig[sTargetSigs++] = g.signature;
        }
    }
}

static int isTarget(unsigned sig) {
    int i;
    for (i = 0; i < sTargetSigs; i++) {
        if (sTargetSig[i] == sig) {
            return 1;
        }
    }
    return 0;
}

/* --- the boss's scripts, read: which of its attack's scripts makes the move --- */

/* A script's word that is a pointer (a script, a weapon, a unit's set-up), not a number or a variable's code */
static int pointerWord(EvtWord v) {
    return v > 0x100000;
}

#define NODES_MAX 192
#define NODE_KIDS 24
typedef struct EvtNode {
    const EvtWord* evt;
    int run[NODE_KIDS];   /* scripts it runs (as a child or alongside): these can be run as the attack */
    int runs;
    int reach[NODE_KIDS]; /* scripts it only leads to (a spawned unit's attack): their moves count as its own */
    int reaches;
    unsigned sig[8];      /* the weapons it uses itself */
    int sigs;
    int has;              /* (the search's mark: it leads to the move) */
    int weapons;          /* (the moves it leads to, all told) */
} EvtNode;

static EvtNode sNodes[NODES_MAX];
static int sNodeCount;

static int nodeOf(const EvtWord* evt, int depth);

static void addSig(EvtNode* n, const BattleWeapon* w) {
    const unsigned s = portGuardNotesSignature(w);
    int i;
    for (i = 0; i < n->sigs; i++) {
        if (n->sig[i] == s) {
            return;
        }
    }
    if (n->sigs < 8) {
        n->sig[n->sigs++] = s;
    }
}

static void addKid(int* list, int* count, int kid) {
    int i;
    if (kid < 0) {
        return;
    }
    for (i = 0; i < *count; i++) {
        if (list[i] == kid) {
            return;
        }
    }
    if (*count < NODE_KIDS) {
        list[(*count)++] = kid;
    }
}

/* the node of a script, read once: its words walked as the event manager reads them (a command word, the
   count of its arguments in the upper half, then those) */
static int nodeOf(const EvtWord* evt, int depth) {
    int i, idx, pc = 0;
    if (evt == NULL || depth > 8) {
        return -1;
    }
    for (i = 0; i < sNodeCount; i++) {
        if (sNodes[i].evt == evt) {
            return i;
        }
    }
    if (sNodeCount >= NODES_MAX) {
        return -1;
    }
    idx = sNodeCount++;
    memset(&sNodes[idx], 0, sizeof(sNodes[idx]));
    sNodes[idx].evt = evt;
    while (pc < 16384) {
        const int op = (int)(evt[pc] & 0xFFFF);
        const int argc = (int)((evt[pc] >> 16) & 0xFFFF);
        const EvtWord* a = &evt[pc + 1];
        if (op == OPCODE_END_SCRIPT || argc > 64) {
            break;
        }
        if ((op == OPCODE_RUN_CHILD_EVENT || op == OPCODE_RUN_EVENT || op == OPCODE_RUN_EVENT_ID) && argc >= 1 &&
            pointerWord(a[0])) {
            const int kid = nodeOf((const EvtWord*)a[0], depth + 1);
            addKid(sNodes[idx].run, &sNodes[idx].runs, kid);
        } else if (op == OPCODE_USER_FUNC && argc >= 1) {
            const void* fn = (const void*)a[0];
            /* (the calls that take the move's weapon, and where: gen_guard_notes.py's weapons, by the game's own
               scripts) */
            int w = -1;
            if (fn == (const void*)btlevtcmd_ChoiceSamplingEnemy || fn == (const void*)btlevtcmd_WeaponAftereffect) {
                w = 1;
            } else if (fn == (const void*)btlevtcmd_PayWeaponCost || fn == (const void*)btlevtcmd_ResultACDefence) {
                w = 2;
            } else if (fn == (const void*)btlevtcmd_SamplingEnemy) {
                w = 3;
            } else if (fn == (const void*)btlevtcmd_CheckDamage) {
                w = 4;
            }
            if (w > 0 && w < argc && pointerWord(a[w])) {
                addSig(&sNodes[idx], (const BattleWeapon*)a[w]);
            }
            if (fn == (const void*)btlevtcmd_SpawnUnit && argc >= 3 && pointerWord(a[2])) {
                /* a unit it brings out: that unit's attack counts as this script's (the Shadow Queen's small
                   hands, Magnus's X-Punches) */
                const BattleUnitSetup* s = (const BattleUnitSetup*)a[2];
                if (s->unitKindParams != NULL && s->unitKindParams->initEventCode != NULL) {
                    addKid(sNodes[idx].reach, &sNodes[idx].reaches,
                           nodeOf(s->unitKindParams->initEventCode, depth + 1));
                }
            }
            if (fn == (const void*)btlevtcmd_SetEventAttack && argc >= 3 && pointerWord(a[2])) {
                addKid(sNodes[idx].reach, &sNodes[idx].reaches, nodeOf((const EvtWord*)a[2], depth + 1));
            }
        }
        pc += 1 + argc;
    }
    return idx;
}

/* marks every node that leads to the move (has), counting the moves each leads to */
static int sMark[NODES_MAX];
static void leadsTo(int idx, unsigned* seen, int* nseen, int* found) {
    EvtNode* n = &sNodes[idx];
    int i, k;
    if (sMark[idx]) {
        return;
    }
    sMark[idx] = 1;
    for (i = 0; i < n->sigs; i++) {
        for (k = 0; k < *nseen && seen[k] != n->sig[i]; k++) {
        }
        if (k == *nseen && *nseen < 64) {
            seen[(*nseen)++] = n->sig[i];
        }
        *found |= isTarget(n->sig[i]);
    }
    for (i = 0; i < n->runs; i++) {
        leadsTo(n->run[i], seen, nseen, found);
    }
    for (i = 0; i < n->reaches; i++) {
        leadsTo(n->reach[i], seen, nseen, found);
    }
}

/* the script to run as the attack from a unit's attack script root: of the scripts it runs that lead to the move
   (not the root itself), the one leading to the fewest other moves, the nearest the root of those; root itself
   when none (it makes the move itself, or at random among others it makes itself), NULL when nothing leads to it */
static const EvtWord* moveScript(const EvtWord* root, int* depthOut) {
    int queue[NODES_MAX], depth[NODES_MAX], visited[NODES_MAX];
    int head = 0, tail = 0, best = -1, bestCount = 1 << 30, bestDepth = 0, r, i;
    unsigned seen[64];
    int nseen, found;
    sNodeCount = 0;
    r = nodeOf(root, 0);
    if (r < 0) {
        return NULL;
    }
    memset(visited, 0, sizeof(visited));
    queue[tail] = r;
    depth[tail++] = 0;
    visited[r] = 1;
    while (head < tail) {
        const int at = queue[head], d = depth[head++];
        memset(sMark, 0, sizeof(sMark));
        nseen = found = 0;
        leadsTo(at, seen, &nseen, &found);
        if (!found) {
            continue; /* (nothing under it makes the move) */
        }
        if (at != r && (nseen < bestCount || (nseen == bestCount && d < bestDepth))) {
            best = at;
            bestCount = nseen;
            bestDepth = d;
        }
        for (i = 0; i < sNodes[at].runs; i++) {
            const int k = sNodes[at].run[i];
            if (!visited[k] && tail < NODES_MAX) {
                visited[k] = 1;
                queue[tail] = k;
                depth[tail++] = d + 1;
            }
        }
    }
    memset(sMark, 0, sizeof(sMark));
    nseen = found = 0;
    leadsTo(r, seen, &nseen, &found);
    if (best >= 0) {
        *depthOut = bestDepth;
        return sNodes[best].evt;
    }
    *depthOut = 0;
    return found ? root : NULL;
}

/* each boss unit's own attack script (as its init set it), and the script that makes the move from it */
#define BOSS_UNITS 16
static struct {
    BattleUnit* unit;
    EvtWord* root;
    const EvtWord* move;
} sBossUnit[BOSS_UNITS];
static const EvtWord* sMoveNow; /* the script the practice attack runs (the acting unit's) */

USER_FUNC(evt_dojo_boss_move);
static EVT_BEGIN(dojo_boss_attack_evt)
    CALL(evt_dojo_boss_move, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(LW(0))
    END_IF
    RETURN
EVT_END()

/* out: the script of the move for the unit attacking now (0 none) */
USER_FUNC(evt_dojo_boss_move) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], (EvtWord)sMoveNow);
    printf("[dojo] boss attack: %s\n", sTargetName);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

static void portDojoBossBattleFrame(BattleWork* wp) {
    int i, k;
    int present = 0;
    const int menu = (wp->flags & BATTLE_FLAG_COMMAND_INPUT) != 0;
    if (sState != DOJO_FIGHT || !sSetup.practice) {
        return;
    }
    sBossFrames++;
    /* the boss's units: each one's own attack script, read once; which of them makes the move */
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = wp->units[i];
        int slot = -1, freeSlot = -1;
        if (u == NULL || u->alliance != 1 || u->currentHp <= 0) {
            continue;
        }
        for (k = 0; k < BOSS_UNITS; k++) {
            if (sBossUnit[k].unit == u) {
                slot = k;
            } else if (sBossUnit[k].unit == NULL && freeSlot < 0) {
                freeSlot = k;
            }
        }
        if (slot < 0 && freeSlot >= 0 && u->attackEventCode != NULL && u->attackEventCode != btldefaultevt_Wait &&
            u->attackEventCode != dojo_boss_attack_evt) {
            int depth = 0;
            slot = freeSlot;
            sBossUnit[slot].unit = u;
            sBossUnit[slot].root = u->attackEventCode;
            sBossUnit[slot].move = moveScript(u->attackEventCode, &depth);
            printf("[dojo] boss unit kind %d: %s%s\n", (int)u->currentKind,
                   sBossUnit[slot].move == NULL ? "not the move's"
                   : sBossUnit[slot].move == sBossUnit[slot].root ? "the move in its own attack script"
                                                                  : "the move's script found",
                   sBossUnit[slot].move != NULL && sBossUnit[slot].move != sBossUnit[slot].root
                       ? (depth > 1 ? " (deep)" : "") : "");
            fflush(stdout);
        }
        if (slot >= 0 && sBossUnit[slot].move != NULL) {
            present = 1;
        }
    }
    if (present && !sBossPractising) {
        sBossPractising = 1;
        printf("[dojo] practising %s\n", sTargetName);
        fflush(stdout);
    }
    sBossWaiting = !present;
    if (sBossWaiting && menu && sBossFrames > 30) {
        /* (a later form's attack: the fight plays as the story's until that form is out) */
        portUiPostNotice("dojo_boss_wait", PORT_UI_AT_TOP, PORT_UI_ENGLISH,
                         "The boss can't make that attack yet: it comes later in the fight.");
    }
    /* from then: the boss's units never fall, and the move's maker attacks with it alone, as Dummy attacks says */
    for (k = 0; k < BOSS_UNITS && sBossPractising; k++) {
        BattleUnit* u = sBossUnit[k].unit;
        int found = 0;
        if (u == NULL) {
            continue; /* (an empty slot) */
        }
        for (i = 0; i < BATTLE_UNIT_MAX; i++) {
            found |= wp->units[i] == u;
        }
        if (!found) {
            sBossUnit[k].unit = NULL; /* (gone: its slot free for a later one) */
            continue;
        }
        if (u->currentHp > 0 && u->currentHp < u->maxHp) {
            u->currentHp = u->maxHp;
        }
        if (sBossUnit[k].move == NULL || (u->tokenFlags & TOKEN_FLAG_CURRENTLY_ACTING)) {
            /* (a unit that doesn't make the move rests while it's practised) */
            if (sBossUnit[k].move == NULL && !(u->tokenFlags & TOKEN_FLAG_CURRENTLY_ACTING)) {
                u->attackEventCode = btldefaultevt_Wait;
            }
            continue;
        }
        {
            const int attacks = portDojoAttacks();
            const int attack =
                attacks == PORT_DOJO_DUMMY_EVERY_TURN || (attacks == PORT_DOJO_DUMMY_ON_DEFEND && portDojoDefendChosen(wp));
            sMoveNow = sBossUnit[k].move;
            u->attackEventCode = attack ? dojo_boss_attack_evt : btldefaultevt_Wait;
        }
    }
}

/* the boss fight's set-up: its own battle (stage, units, music), with Run Away let through and nothing won */
static BattleGroupSetup sBossGroup;
static BattleUnitSetup sBossSetups[8];
static BattleUnitKind sBossFirstKind;
static int sQueenHp; /* GSW_SHADOW_QUEEN_HP, which her fight's script writes: put back after */

static int bossBattle(NpcEntry* npc) {
    const DojoBoss* b = &kBosses[sSetup.boss];
    char area[4];
    AreaData* ad;
    const NpcSetupBattleInfo* tbl;
    const NpcBattleSelect* sel;
    int i;
    snprintf(area, sizeof(area), "%.3s", b->files);
    ad = areaDataPtr(area);
    tbl = ad != NULL ? (const NpcSetupBattleInfo*)ad->btlSetupTbl : NULL;
    sel = tbl != NULL ? tbl[b->battle].select : NULL;
    if (sel == NULL || sel[0].groupSetup == NULL || sel[0].groupSetup->numEnemies <= 0 ||
        sel[0].groupSetup->numEnemies > 8) {
        return 0;
    }
    sBossGroup = *sel[0].groupSetup;
    for (i = 0; i < sBossGroup.numEnemies; i++) {
        sBossSetups[i] = sel[0].groupSetup->enemyData[i];
        sBossSetups[i].itemDropTable = NULL;
    }
    /* Run Away reads the first unit's kind's rate: a copy that always lets Mario go, worth nothing */
    if (sBossSetups[0].unitKindParams != NULL) {
        sBossFirstKind = *sBossSetups[0].unitKindParams;
        sBossFirstKind.runRate = 100;
        sBossFirstKind.level = 0;
        sBossFirstKind.bonusExp = 0;
        sBossFirstKind.bonusCoin = 0;
        sBossFirstKind.bonusCoinRate = 0;
        sBossFirstKind.baseCoin = 0;
        sBossSetups[0].unitKindParams = &sBossFirstKind;
    }
    sBossGroup.enemyData = sBossSetups;
    sBossGroup.hpDropTable = sNoDrops;
    sBossGroup.fpDropTable = sNoDrops;
    sInfo = tbl[b->battle];
    sInfo.name = "dojo";
    sInfo.fixedItem = 0;
    sInfo.swFlag = -1;
    sInfo.altSelect = NULL;
    sInfo.battleFlags = (sInfo.battleFlags & ~NPC_BATTLE_NO_ESCAPE) | NPC_BATTLE_LOSS_OK | NPC_BATTLE_NO_COINS |
                        NPC_BATTLE_NO_HEARTS | NPC_BATTLE_NO_FLOWERS | NPC_BATTLE_NO_ITEM;
    memset(sSelect, 0, sizeof(sSelect));
    sSelect[0] = sel[0];
    sSelect[0].weight = 1;
    sSelect[0].groupSetup = &sBossGroup;
    sInfo.select = sSelect;
    npcSetupBattleInfo(npc, &sInfo);
    memset(sBossUnit, 0, sizeof(sBossUnit));
    sMoveNow = NULL;
    sBossWaiting = 1;
    sBossPractising = 0;
    sBossFrames = 0;
    bossTarget();
    portDojoSetDummyKind(NULL);
    portDojoSetBossFrame(portDojoBossBattleFrame);
    printf("[dojo] boss fight: %s (%s %d), the move %s, attacks %d, partner %d, every move %d\n", b->english, area,
           b->battle, sTargetName, sSetup.attacks, sSetup.partner, sSetup.everyMove);
    fflush(stdout);
    return 1;
}

/* a dojo fight that can't be set (no stand-in, no Glitz Pit table or fighter): the dojo ends and Mario goes back.
 * (Before, the script just returned: the dojo stayed on, lending, with Mario on its exitless map, and a Leave
 * there waits for the fight's end: a softlock.) */
static void refuseFight(const char* why) {
    if (sState != DOJO_GOING) {
        return;
    }
    printf("[dojo] fight refused (%s): the dojo ends\n", why);
    fflush(stdout);
    portCoopNotice("The fight couldn't be set up here: the dojo ended.");
    __atomic_store_n(&sStopAsked, 0, __ATOMIC_SEQ_CST);
    endDojo();
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
}

/* in: the stand-in's name; out: 1 when the fight starts (its battle set up) */
USER_FUNC(evt_dojo_battle) {
    EvtWord* args = event->args;
    NpcEntry* npc = npcNameToPtr_NoAssert((const char*)evtGetValue(event, args[0]));
    AreaData* ad = areaDataPtr("tou");
    const NpcSetupBattleInfo* tbl = ad != NULL ? (const NpcSetupBattleInfo*)ad->btlSetupTbl : NULL;
    const BattleUnitSetup* fighter;
    (void)isFirstCall;
    if (sState == DOJO_GOING && npc != NULL && sSetup.practice) {
        /* a boss's attack: its own fight on its own stage */
        if (!bossBattle(npc)) {
            refuseFight("no boss battle");
            evtSetValue(event, args[1], 0);
            return EVT_RETURN_DONE;
        }
        sState = DOJO_FIGHT;
        portDojoSetRunning(1);
        portAcAssistsDojoNotice();
        evtSetValue(event, args[1], 1);
        return EVT_RETURN_DONE;
    }
    if (sState != DOJO_GOING || npc == NULL || tbl == NULL || tbl[DOJO_STAGE_SETUP].select == NULL) {
        refuseFight(npc == NULL ? "no stand-in" : "no Glitz Pit battle table");
        evtSetValue(event, args[1], 0);
        return EVT_RETURN_DONE;
    }
    fighter = findFighter(tbl, kDummies[sSetup.dummy].tag);
    if (fighter == NULL) {
        fighter = findFighter(tbl, kDummies[0].tag);
    }
    if (fighter == NULL) {
        int i;
        printf("[dojo] no fighter %s in the Glitz Pit's lineups\n", kDummies[sSetup.dummy].tag);
        for (i = 0; i < 26 && tbl[i].name != NULL; i++) {
            const NpcBattleSelect* sel = tbl[i].select;
            const BattleGroupSetup* g = sel != NULL ? sel[0].groupSetup : NULL;
            printf("[dojo]   %d: %d enemies, the first %s\n", i, g != NULL ? (int)g->numEnemies : -1,
                   g != NULL && g->numEnemies > 0 && g->enemyData[0].unitKindParams != NULL &&
                           g->enemyData[0].unitKindParams->name != NULL
                       ? g->enemyData[0].unitKindParams->name
                       : "-");
        }
        fflush(stdout);
        refuseFight("no fighter");
        evtSetValue(event, args[1], 0);
        return EVT_RETURN_DONE;
    }
    /* the dummy: the fighter's kind, but it never falls, gives nothing and lets Mario run */
    sDummyKind = *fighter->unitKindParams;
    sDummyKind.maxHp = DUMMY_HP;
    sDummyKind.level = 0;
    sDummyKind.bonusExp = 0;
    sDummyKind.bonusCoin = 0;
    sDummyKind.bonusCoinRate = 0;
    sDummyKind.baseCoin = 0;
    sDummyKind.runRate = 100;
    sDummy = *fighter;
    sDummy.unitKindParams = &sDummyKind;
    sDummy.alliance = 1;
    sDummy.attackPhase = BATTLE_PHASE_ENEMY;
    sDummy.position.x = 90.0f; /* (the lineup's first place) */
    sDummy.position.z = 0.0f;
    sDummy.itemDropTable = NULL;
    portDojoSetDummyKind(&sDummyKind);

    sInfo = tbl[DOJO_STAGE_SETUP]; /* its stage, audience and music */
    sInfo.name = "dojo";
    sInfo.fixedItem = 0;
    sInfo.swFlag = -1;
    sInfo.altSelect = NULL;
    sInfo.battleFlags =
        NPC_BATTLE_LOSS_OK | NPC_BATTLE_NO_COINS | NPC_BATTLE_NO_HEARTS | NPC_BATTLE_NO_FLOWERS | NPC_BATTLE_NO_ITEM;
    memset(&sGroup, 0, sizeof(sGroup));
    sGroup.numEnemies = 1;
    sGroup.enemyData = &sDummy;
    sGroup.noItemWeight = 1;
    sGroup.hpDropTable = sNoDrops;
    sGroup.fpDropTable = sNoDrops;
    memset(sSelect, 0, sizeof(sSelect));
    sSelect[0].weight = 1;
    sSelect[0].groupSetup = &sGroup;
    sSelect[0].stageData = tbl[DOJO_STAGE_SETUP].select[0].stageData;
    sInfo.select = sSelect;
    npcSetupBattleInfo(npc, &sInfo);
    sState = DOJO_FIGHT;
    portDojoSetRunning(1);
    printf("[dojo] fight: %s, attacks %d, partner %d, every move %d\n", kDummies[sSetup.dummy].tag, sSetup.attacks,
           sSetup.partner, sSetup.everyMove);
    fflush(stdout);
    portAcAssistsDojoNotice();
    evtSetValue(event, args[1], 1);
    return EVT_RETURN_DONE;
}

static void endDojo(void) {
    const int was = sState != DOJO_OFF;
    if (was) {
        *pouchGetPtr() = sFilePouch;
        portStatusWinSnap(); /* (the file's pouch shown as it is, never counted down from the mode's and blinked) */
        portPm64JoinHold(0);
        printf("[dojo] ended: Mario as he was\n");
        fflush(stdout);
    }
    if (was && sSetup.practice) {
        swByteSet(GSW_SHADOW_QUEEN_HP, sQueenHp); /* (her fight's script writes it) */
    }
    sState = DOJO_OFF;
    portDojoSetRunning(0);
    portDojoSetDummyKind(NULL);
    portDojoSetBossFrame(NULL);
    if (was) {
        /* (the assists the player set, theirs again: the dojo's battles only read none, portGameplus) */
        printf("[dojo] assists after it: attack %d, guard %d\n", portGameplus("ac_attack_assist"),
               portGameplus("ac_guard_assist"));
        fflush(stdout);
    }
}

/* the session's end on the results screen (port/include/port/results.h): each kind of action command's hits of
   its tries this session, and the session's battle numbers; Retry is the dojo again with the same set-up */
static PortDojoSetup sRetrySetup;
static int dojoResultsAct(unsigned action) {
    const char* why = NULL;
    if (action != PORT_RESULTS_RETRY) {
        return 0;
    }
    if (!portDojoStart(&sRetrySetup, &why)) {
        printf("[dojo] the results' retry refused: %s\n", why != NULL ? why : "?");
        fflush(stdout);
    }
    return 1;
}

static void dojoResults(void) {
    int type;
    portResultsBegin("dojo", "Action-command dojo", PORT_RESULTS_LEFT, PORT_RESULTS_NO_RECORDS);
    if (sSetup.practice) {
        char sub[160];
        snprintf(sub, sizeof(sub), "%s: %s", portDojoBossName(sSetup.boss), portTr(sTargetName));
        portResultsSubtitle(sub);
    } else {
        portResultsSubtitle(portDojoDummyName(sSetup.dummy));
    }
    for (type = 0; type < PORT_DOJO_TYPES; type++) {
        PortDojoStats st;
        char text[32];
        portDojoGetStats(type, 1, &st);
        if (st.attempts > 0) {
            snprintf(text, sizeof(text), "%d/%d", st.hits, st.attempts);
            portResultsStat(portDojoTypeName(type), text);
        }
    }
    portResultsBattleStats(NULL);
    sRetrySetup = sSetup;
    portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, dojoResultsAct);
    portResultsShow(PORT_RESULTS_IN_FIELD);
}

/* in: the battle's result (1 won: the dummy fell after all, 3 lost, 4 ran away) */
USER_FUNC(evt_dojo_battle_end) {
    const s32 result = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (sState != DOJO_FIGHT) {
        return EVT_RETURN_DONE;
    }
    if (result == 1 && !__atomic_load_n(&sStopAsked, __ATOMIC_SEQ_CST)) {
        sState = DOJO_GOING; /* (a one-hit KO, a Bob-omb's blast; a boss beaten before its move came): back */
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, dojoMap(), NULL);
        return EVT_RETURN_DONE;
    }
    __atomic_store_n(&sStopAsked, 0, __ATOMIC_SEQ_CST);
    dojoResults();
    endDojo();
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
    return EVT_RETURN_DONE;
}

/* --- the loadout --- */

static void lendEveryMove(void) {
    PouchData* p = pouchGetPtr();
    int i, b;
    for (i = 1; i <= 7; i++) {
        partyJoin((PartyId)i);
        p->partyData[i].attackLevel = 2;
        p->partyData[i].HPLevel = 2;
        p->partyData[i].techLevel = 2;
    }
    portModeLendGear(3, 3); /* (every move: the Ultra Boots and Hammer's too; they were the Super ones) */
    pouchRevisePartyParam(); /* (the partners' max HP by the lent rank) */
    for (i = 1; i <= 7; i++) {
        p->partyData[i].currentHP = p->partyData[i].maximumHP;
    }
    p->starPowersObtained = 0xFF;
    p->maximumSP = p->currentSP = 800;
    /* the jump and hammer badges (Power Jump to Ice Smash), worn as well as Mario's own: each in a free slot of the
       badge list and its parallel equip list (pouchEquipBadgeIndex pairs them slot for slot), never an owned
       badge's; their BP lent with them (max BP raised by their cost). sFilePouch puts all of it back. */
    for (b = ITEM_POWER_JUMP; b <= ITEM_ICE_SMASH; b++) {
        int worn = 0;
        int empty = -1;
        for (i = 0; i < MAX_BADGES; i++) {
            worn |= p->equippedBadges[i] == b;
            if (empty < 0 && p->badges[i] == 0 && p->equippedBadges[i] == 0) {
                empty = i;
            }
        }
        if (!worn && empty >= 0) {
            p->badges[empty] = (s16)b;
            p->equippedBadges[empty] = (s16)b;
            p->maximumBP = (s16)(p->maximumBP + itemDataTable[b].bp_cost);
        }
    }
    pouchReviseMarioParam();
}

/* --- hooks --- */

/* BattleInformationSetParty: the partner chosen comes out first */
static int setPartyPre(FieldBattleInfo** info, BattleUnitType* party) {
    (void)info;
    if (sState == DOJO_FIGHT && sSetup.partner >= 1 && sSetup.partner <= 7 &&
        (pouchGetPtr()->partyData[sSetup.partner].flags & POUCH_PARTY_FLAG_JOINED)) {
        *party = BattleTransPartyIdToUnitKind(sSetup.partner);
    }
    return 0;
}

/* BattleStoreExp: no Star Points from the dummy */
static int storeExpPre(BattleWork** wp, s32* exp) {
    (void)wp;
    (void)exp;
    return sState == DOJO_FIGHT;
}

static void startNow(void) {
    sSetup = sAsked;
    if (sSetup.dummy < 0 || sSetup.dummy >= DUMMY_COUNT) {
        sSetup.dummy = 0;
    }
    if (sSetup.practice && (sSetup.boss < 0 || sSetup.boss >= BOSS_COUNT || portDojoBossMoveCount(sSetup.boss) <= 0)) {
        sSetup.practice = 0; /* (no move of that boss seen: a fighter, as the page says) */
    }
    sQueenHp = swByteGet(GSW_SHADOW_QUEEN_HP);
    snprintf(sReturnMap, sizeof(sReturnMap), "%s", gp->currentMapName);
    sFilePouch = *pouchGetPtr();
    portRunStatsBegin(); /* the session's battle numbers, for its results screen */
    if (sSetup.everyMove) {
        portPm64JoinHold(1); /* (the lent partners aren't joins: no PM64 partner by them, Watt's mark stays) */
        lendEveryMove();
    }
    portDojoSetAttacks(sSetup.attacks);
    portDojoSessionStart();
    sState = DOJO_GOING;
    printf("[dojo] started from %s%s\n", sReturnMap, sSetup.practice ? " (a boss's attack)" : "");
    fflush(stdout);
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, dojoMap(), NULL);
}

/* After marioStMain, each frame of the game */
static void frameHook(void) {
    static unsigned sTick;
    const SequenceType seq = seqGetSeq();
    static int sEnvDone;
    portModeRunDojoFrame(); /* (tests: $TTYD_MODERUN_DOJO, port/include/port/moderun.h) */
    if ((sTick++ % 120) == 0 || !sNamesRead) {
        readNames(); /* (the game's text: its language may change) */
    }
    if (!sEnvDone && seq == SEQ_GAME && gp != NULL && !gp->inBattle && sTick > 60) {
        /* $TTYD_DOJO=dummy,attacks,partner,everyMove (tests): the dojo at the first frame in the field */
        const char* env = getenv("TTYD_DOJO");
        sEnvDone = 1;
        if (env != NULL) {
            /* (and ,practice,boss,move: a boss's attack, ballot 2 #44) */
            PortDojoSetup s = {0, PORT_DOJO_DUMMY_EVERY_TURN, 1, 1, 0, 0, 0};
            const char* why = NULL;
            sscanf(env, "%d,%d,%d,%d,%d,%d,%d", &s.dummy, &s.attacks, &s.partner, &s.everyMove, &s.practice, &s.boss,
                   &s.move);
            if (!portDojoStart(&s, &why)) {
                printf("[dojo] TTYD_DOJO: %s\n", why);
                fflush(stdout);
            }
        }
    }
    if (sState != DOJO_OFF && (seq == SEQ_GAME_OVER || seq == SEQ_TITLE)) {
        endDojo();
    }
    if (sState != DOJO_OFF && portStateSyncOn() && !__atomic_load_n(&sStopAsked, __ATOMIC_SEQ_CST)) {
        /* online play came up meanwhile: the dojo ends as a Leave does (between fights at once, in a fight at its
           end), the file's pouch back before the world is shared */
        printf("[dojo] online play linked: the dojo ends\n");
        fflush(stdout);
        __atomic_store_n(&sStopAsked, 1, __ATOMIC_SEQ_CST);
    }
    if (sState == DOJO_GOING && seq == SEQ_GAME && gp != NULL && strcmp(gp->currentMapName, dojoMap()) != 0 &&
        __atomic_load_n(&sStopAsked, __ATOMIC_SEQ_CST)) {
        __atomic_store_n(&sStopAsked, 0, __ATOMIC_SEQ_CST);
        endDojo();
    }
    if (sState == DOJO_OFF) {
        __atomic_store_n(&sStopAsked, 0, __ATOMIC_SEQ_CST);
    }
    /* (and once a menu is closed: the Start menu's page starts it too) */
    if (seq == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq() && marioStGetSystemLevel() == 0 &&
        __atomic_exchange_n(&sStartAsked, 0, __ATOMIC_SEQ_CST)) {
        if (sState == DOJO_OFF) {
            startNow();
        }
    }
    if (sState != DOJO_OFF && seq == SEQ_GAME && gp != NULL && !gp->inBattle && strcmp(gp->currentMapName, dojoMap()) == 0 &&
        __atomic_load_n(&sStopAsked, __ATOMIC_SEQ_CST)) {
        /* Leave asked for between fights: back now */
        __atomic_store_n(&sStopAsked, 0, __ATOMIC_SEQ_CST);
        endDojo();
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, sReturnMap[0] != '\0' ? sReturnMap : "gor_01", NULL);
    }
}

int portDojoActive(void) {
    return sState != DOJO_OFF;
}

int portDojoStart(const PortDojoSetup* setup, const char** why) {
    const PortModeStatus* mode = portModeStatus();
    const char* refusal;
    /* (online too, as in 0.4.1: under state sync its pouch put back at the end would write a co-op guest's
       stale copy over the shared world; the 0.5.0 move had kept only the replay's half) */
    if (portStateSyncOn() || portReplayActive()) {
        *why = "The dojo is offline only: not during online play or a replay.";
        return 0;
    }
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle) {
        *why = "Start it in the field, with a file loaded.";
        return 0;
    }
    if ((mode->mode != PORT_MODE_NONE && !mode->finished) || portRaidActive() || sState != DOJO_OFF) {
        *why = "Another mode is running: finish it first.";
        return 0;
    }
    if ((refusal = portModeStartRefusal()) != NULL) {
        *why = refusal;
        return 0;
    }
    if (setup->practice && (setup->boss < 0 || setup->boss >= BOSS_COUNT || portDojoBossMoveCount(setup->boss) <= 0)) {
        *why = "No boss's attack seen yet: the attacks of a boss you've faced, in its Guard notes, can be practised "
               "here.";
        return 0;
    }
    sAsked = *setup;
    __atomic_store_n(&sStartAsked, 1, __ATOMIC_SEQ_CST);
    return 1;
}

void portDojoStop(void) {
    __atomic_store_n(&sStopAsked, 1, __ATOMIC_SEQ_CST);
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void portDojoRegisterMaps(void) {
    int i, k;
    portModsAddHostMap(DOJO_MAP, dojo_map_init, DOJO_FILES);
    /* a boss's attack: its fight on a dojo map of its area (one map a set of files) */
    for (i = 0; i < BOSS_COUNT; i++) {
        int seen = strcmp(kBosses[i].map, DOJO_MAP) == 0;
        for (k = 0; k < i && !seen; k++) {
            seen = strcmp(kBosses[k].map, kBosses[i].map) == 0;
        }
        if (!seen) {
            portModsAddHostMap(kBosses[i].map, dojo_map_init, kBosses[i].files);
        }
    }
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
    portModHostAddHook(0, kSlot_BattleInformationSetParty, (void*)setPartyPre);
    portModHostAddHook(0, kSlot_BattleStoreExp, (void*)storeExpPre);
}
