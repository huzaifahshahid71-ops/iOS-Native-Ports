/* Prince Mush, the Returning Royal (port/include/port/b2_adventure.h; the setting "prince_mush", Experimental), as
 * the remake has him, made clean-room from what its players describe (no remake code or data in here).
 *
 * Who: Jolene's brother, the Glitz Pit's champion before Rawk Hawk, freed from Grubba's machine at the end of
 * chapter 3. He is drawn with the disc's own model of him (c_k_chof, the tribe キノシチョフ of the chapter's finale,
 * tou_03.c and end_00.c): with the remake look on, the remake bridge's actor row for that model brings the remake's
 * own Prince Mush and his animations from the player's remake files, as every other remake character.
 *
 * The way in: Jolene's trouble "Help wanted!" (Trouble Center job 13, the storeroom) finished; some time later
 * (LETTER_DELAY_MS of play after the job, timed from the game's own stamp, GSW_TOU_JOLENE_TROUBLE_TIME) a letter
 * from Jolene says he is training again; the next time Mario is in Rogueport, a letter from Mush himself challenges
 * him (both notices: the port can't add letters to the Mailbox SP). From then on he stands in the Glitz Pit's
 * backstage hall (tou_04) by the minor-league locker room. Talk to him, or pick him on the Exhibition matches page,
 * for an Exhibition Match in the ring (exhibition_aurora.c's arena, tou_pg on tou_03's files, the champion's stage).
 *
 * The bout (his unit takes a type the game never uses, UNIT_UNUSED_PENNINGTON, its Tattle entry ours):
 *   - Max HP 96, Attack 6, Defence 6, level 41; no status but a 5% knock-out sticks; fire, explosions and
 *     lightning do nothing.
 *   - Above half his HP he switches stance every turn: hopping (only jumps reach him: the hammer and the shell
 *     tosses can't target him) or side-stepping (jumps can't). His moves: a dashing punch and a flying dropkick (6,
 *     the kick takes 1 FP too); below three quarters of his HP he may charge (9 after one, 12 after two) and every
 *     third turn throws a five-kick combo (3 each).
 *   - At half his HP or less he takes a guard stance that blocks every hit, powers up, then throws a five-kick fury
 *     (20 each).
 *   - Superguarding any of his hits breaks the stance: for the party's next turn his Defence is 0, his elements no
 *     longer resist, and anything can target him. So in the second half, Superguarding is the only way to win.
 * Won: his prize the first time (a badge for beside the Champ's Belt, and achievement 282); rematches any time. */
#include "port/b2_adventure.h"
#include "port/side_jobs.h"
#include "side_jobs_int.h"
#include "port/achievements.h"
#include "port/discover.h"
#include "port/replay.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/world_npc_clear.h"
#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_event_subset.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "data/item_data.h"
#include "data/mapdata.h"
#include "driver/itemdrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_item.h"
#include "evt/evt_mario.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "system.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY "prince_mush"
#define MUSH "pc_mu_prince"
#define MUSH_TYPE UNIT_UNUSED_PENNINGTON
#define MUSH_MODEL "c_k_chof" /* the disc's own Prince Mush (npc_data.c's キノシチョフ) */
#define MUSH_TRIBE "\x83\x4C\x83\x6D\x83\x56\x83\x60\x83\x87\x83\x74" /* キノシチョフ */
#define HALL "tou_04"
#define CHAMPION_SETUP 22 /* btlsetup_tou_tbl's Rawk Hawk: the champion's stage */
#define PRIZE ITEM_POWER_RUSH
#define REMATCH_COINS 60
#define LETTER_DELAY_MS (30LL * 60 * 1000) /* Jolene's letter: half an hour of play after her job */

/* --- the way in -------------------------------------------------------------------------------------------------- */

/* the milliseconds of play since Jolene's job was finished (the game's own stamp: tou_05.c's evt_sub_save_playtime,
   8 bytes big-endian from GSW_TOU_JOLENE_TROUBLE_TIME) */
static long long sinceJob(void) {
    unsigned long long stamp = 0;
    int i;
    for (i = 0; i < 8; i++) {
        stamp = (stamp << 8) | (unsigned char)swByteGet(GSW_TOU_JOLENE_TROUBLE_TIME + i);
    }
    return (long long)((gp->retraceLocalTime - (long long)stamp) / (OS_TIMER_CLOCK / 1000));
}

static int allowedHere(void) {
    return portSideJobOn(KEY) && !portStateSyncOn() && !portReplayActive();
}

/* his challenge received: he stands in the hall, the Exhibition page offers him */
static int on(void) {
    return allowedHere() && swGet(GSWF_TROUBLE_13_SOLVED) && swGet(PORT_B2AF_MUSH_CHALLENGE);
}

int portPrinceMushOpen(void) {
    return gp != NULL && on();
}

/* the two letters, as notices (Mario in the field, his control his) */
static void letters(void) {
    static char sLetterMap[16];
    if (!allowedHere() || !swGet(GSWF_TROUBLE_13_SOLVED) || swGet(PORT_B2AF_MUSH_CHALLENGE) || !marioChkCtrl()) {
        return;
    }
    if (!swGet(PORT_B2AF_MUSH_LETTER)) {
        if (sinceJob() >= LETTER_DELAY_MS) {
            swSet(PORT_B2AF_MUSH_LETTER);
            snprintf(sLetterMap, sizeof(sLetterMap), "%s", gp->currentMapName);
            sjNotice(sjTr("A letter from Jolene: my brother is training again, and he won't stop talking about you. "
                          "The Glitz Pit holds Exhibition Matches now..."));
            printf("[prince mush] Jolene's letter\n");
            fflush(stdout);
        }
        return;
    }
    /* his own: the next time Mario is in Rogueport, a room after Jolene's */
    if (strncmp(gp->currentMapName, "gor_", 4) == 0 && strncmp(sLetterMap, gp->currentMapName, sizeof(sLetterMap)) != 0) {
        swSet(PORT_B2AF_MUSH_CHALLENGE);
        sjNotice(sjTr("A letter from Prince Mush: I challenge you to an Exhibition Match! Find me in the Glitz Pit, "
                      "by the minor-league locker room."));
        printf("[prince mush] his challenge\n");
        fflush(stdout);
    }
}

/* --- his battle unit -------------------------------------------------------------------------------------------- */

/* his unit work: the turn, the stance, the turns open, the charge, powered up, the second half begun */
enum { UW_TURN = 0, UW_STANCE = 1, UW_OPEN = 2, UW_CHARGE = 3, UW_POWER = 4, UW_HALF = 5, UW_COUNT = 6 };
enum { STANCE_HOP = 0, STANCE_SIDE = 1, STANCE_GUARD = 2, STANCE_OPEN = 3 };
enum { ACT_PUNCH = 0, ACT_KICK = 1, ACT_CHARGE = 2, ACT_COMBO = 3, ACT_POWER = 4, ACT_FURY = 5 };

static BattleUnitDefense sDefence = {{6, 6, 6, 6, 6}};
static BattleUnitDefense sDefenceOpen = {{0, 0, 0, 0, 0}};
/* (normal, fire, ice, explosion, electric: 2 nothing gets through) */
static BattleUnitDefenseAttr sAttr = {{0, 2, 0, 2, 2}};
static BattleUnitDefenseAttr sAttrGuard = {{2, 2, 2, 2, 2}};
static BattleUnitDefenseAttr sAttrOpen = {{0, 0, 0, 0, 0}};
/* (percent, 100 normal: sleep, stop, dizzy, poison, confuse, electric, burn, freeze, huge, tiny, attack up,
 * attack down, defence up, defence down, allergic, fright, gale force, fast, slow, dodgy, invisible, OHKO) */
static StatusVulnerability sRegist = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5};

#define STANCE_ATTRS                                                                                                   \
    (PART_ATTR_JUMPLIKE_CANNOT_TARGET | PART_ATTR_HAMMERLIKE_CANNOT_TARGET | PART_ATTR_SHELL_TOSSLIKE_CANNOT_TARGET)

/* (his model's own animations: Z_1 S_1 W_1 R_1 T_1, tools/port/anim_parity_set_npc.py) */
static PoseTableEntry sPoses[] = {
    {1, "S_1"},  {2, "S_1"},  {9, "S_1"},  {5, "S_1"},  {4, "S_1"},  {3, "S_1"},  {28, "S_1"},
    {29, "S_1"}, {30, "S_1"}, {31, "S_1"}, {39, "S_1"}, {50, "S_1"}, {51, "S_1"}, {42, "R_1"},
    {41, "W_1"}, {40, "W_1"}, {56, "S_1"}, {57, "S_1"}, {BTL_POSE_TALK, "T_1"}, {BTL_POSE_STAY_DEFAULT, "S_1"},
};

static BattleDataEntry sData[] = {
    {48, btldefaultevt_Dummy},
    {0, NULL},
};

static BattleUnitKindPart sParts[] = {
    {1, "pc_un_mush", MUSH_MODEL, {0.0f, 0.0f, 0.0f}, {0.0f, 30.0f, 0.0f}, {0.0f, 40.0f, 0.0f}, 30, 40, 255,
     &sDefence, &sAttr, PART_ATTR_MAIN | PART_ATTR_GUARD_COVER, 0, sPoses},
};

#define MUSH_TARGETS                                                                                                   \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE | TARGET_CLASS_NO_SELF | \
     TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE)

/* one target from the front; every hit can be Superguarded and the move goes on (2: no counter; the stance breaks
   after it, evt_mu_after) */
#define HIT(power, fp, fpFn)                                                                                           \
    {                                                                                                                  \
        .baseAccuracy = 100, .superguardsAllowed = 2, .reserved_14 = 1.0f, .stylishCommandMultiplier = 1,             \
        .reserved_19 = 1, .bingoSlotChance = 1, .reserved_1B = 1, .hpDamageFn = weaponGetPowerDefault,                \
        .hpDamageWork = {power, 0, 0, 0, 0, 0, 0, 0}, .fpDamageFn = fpFn, .fpDamageWork = {fp, 0, 0, 0, 0, 0, 0, 0}, \
        .targetClassFlags = MUSH_TARGETS, .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE,                      \
        .element = ELEMENT_NORMAL, .acLevel = 3, .reserved_6F = 2,                                                     \
        .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_SHATTERS_FREEZE, \
        .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_RANDOM,                                        \
        .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0},                                                    \
    }

/* the punch and the dropkick (1 FP too) at no charge, one and two; the five-kick combo and the fury */
static BattleWeapon sPunch[3] = {HIT(6, 0, NULL), HIT(9, 0, NULL), HIT(12, 0, NULL)};
static BattleWeapon sKick[3] = {HIT(6, 1, weaponGetFPPowerDefault), HIT(9, 1, weaponGetFPPowerDefault),
                                HIT(12, 1, weaponGetFPPowerDefault)};
static BattleWeapon sCombo = HIT(3, 0, NULL);
static BattleWeapon sFury = HIT(20, 0, NULL);

static BattleUnit* self(EventEntry* event) {
    const int id = BattleTransID(event, BTL_UNIT_SELF);
    return _battleWorkPointer != NULL && id >= 0 ? BattleGetUnitPtr(_battleWorkPointer, id) : NULL;
}

/* $TTYD_PRINCE_MUSH_OPEN=1 (tests: an automatic battle can't Superguard): his stance always open */
static int testOpen(void) {
    static int sRead, sOpen;
    if (!sRead) {
        const char* v = getenv("TTYD_PRINCE_MUSH_OPEN");
        sRead = 1;
        sOpen = v != NULL && atoi(v) != 0;
    }
    return sOpen;
}

static int stanceOf(const BattleUnit* u) {
    return (u->work[UW_OPEN] > 0 || testOpen()) ? STANCE_OPEN : (int)u->work[UW_STANCE];
}

/* the stance's targets and tables on his part */
static void applyStance(BattleUnit* u) {
    BattleUnitPart* p = u->parts;
    if (p == NULL) {
        return;
    }
    p->attributes &= ~STANCE_ATTRS;
    switch (stanceOf(u)) {
    case STANCE_HOP:
        p->attributes |= PART_ATTR_HAMMERLIKE_CANNOT_TARGET | PART_ATTR_SHELL_TOSSLIKE_CANNOT_TARGET;
        p->defense = &sDefence;
        p->defenseAttr = &sAttr;
        break;
    case STANCE_SIDE:
        p->attributes |= PART_ATTR_JUMPLIKE_CANNOT_TARGET;
        p->defense = &sDefence;
        p->defenseAttr = &sAttr;
        break;
    case STANCE_GUARD:
        p->defense = &sDefence;
        p->defenseAttr = &sAttrGuard;
        break;
    default:
        p->defense = &sDefenceOpen;
        p->defenseAttr = &sAttrOpen;
        break;
    }
}

/* out: his stance (STANCE_*) */
USER_FUNC(evt_mu_stance) {
    BattleUnit* u = self(event);
    (void)isFirstCall;
    evtSetValue(event, event->args[0], u == NULL ? STANCE_HOP : stanceOf(u));
    return EVT_RETURN_DONE;
}

/* his turn begins: the open turn over, the next stance, his move. out: the move (ACT_*), the charge (0..2) */
USER_FUNC(evt_mu_turn) {
    BattleUnit* u = self(event);
    int act;
    (void)isFirstCall;
    if (u == NULL) {
        evtSetValue(event, event->args[0], ACT_PUNCH);
        evtSetValue(event, event->args[1], 0);
        return EVT_RETURN_DONE;
    }
    u->work[UW_TURN]++;
    if (u->work[UW_OPEN] > 0) {
        u->work[UW_OPEN]--;
    }
    if (u->currentHp * 2 <= u->maxHp) {
        if (!u->work[UW_HALF]) {
            u->work[UW_HALF] = 1;
            printf("[prince mush] his guard stance: Superguard to break it\n");
            fflush(stdout);
        }
        u->work[UW_STANCE] = STANCE_GUARD;
        act = u->work[UW_POWER] ? ACT_FURY : ACT_POWER;
    } else {
        const int below = u->currentHp * 4 < u->maxHp * 3;
        u->work[UW_STANCE] = u->work[UW_STANCE] == STANCE_HOP ? STANCE_SIDE : STANCE_HOP;
        if (below && u->work[UW_CHARGE] < 2 && irand(3) == 0) {
            act = ACT_CHARGE;
        } else if (below && u->work[UW_CHARGE] == 0 && u->work[UW_TURN] % 3 == 0) {
            act = ACT_COMBO;
        } else {
            act = (u->work[UW_TURN] & 1) ? ACT_KICK : ACT_PUNCH;
        }
    }
    applyStance(u);
    evtSetValue(event, event->args[0], act);
    evtSetValue(event, event->args[1], (int)u->work[UW_CHARGE]);
    return EVT_RETURN_DONE;
}

/* after a move: Superguarded, the stance breaks for the party's next turn. out: 1 broken */
USER_FUNC(evt_mu_after) {
    BattleUnit* u = self(event);
    (void)isFirstCall;
    evtSetValue(event, event->args[0], 0);
    if (u == NULL || u->superguardedCount <= 0) {
        return EVT_RETURN_DONE;
    }
    u->work[UW_OPEN] = 1;
    applyStance(u);
    evtSetValue(event, event->args[0], 1);
    printf("[prince mush] superguarded: his stance broken (%d)\n", (int)u->superguardedCount);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* in: the charge (0..2), 1 powered up (0 spent) */
USER_FUNC(evt_mu_charge) {
    BattleUnit* u = self(event);
    (void)isFirstCall;
    if (u != NULL) {
        u->work[UW_CHARGE] = evtGetValue(event, event->args[0]);
        u->work[UW_POWER] = evtGetValue(event, event->args[1]);
    }
    return EVT_RETURN_DONE;
}

/* (the stance he starts in: hopping) */
USER_FUNC(evt_mu_init) {
    BattleUnit* u = self(event);
    int i;
    (void)isFirstCall;
    if (u != NULL) {
        for (i = 0; i < UW_COUNT; i++) {
            u->work[i] = 0;
        }
        u->work[UW_STANCE] = STANCE_HOP;
        applyStance(u);
    }
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(mush_damage)
    SET_VALUE(LW(10), -2)
    SET_VALUE(LW(11), 1)
    CALL_CHILD(btldefaultevt_Damage)
    RETURN
EVT_END()

/* his stance as a pose: bouncing on his toes, side-stepping, his guard up, or reeling */
static EVT_BEGIN(mush_wait)
    CALL(evt_mu_stance, LW(0))
    IF_INT_EQUAL(LW(0), STANCE_HOP)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("R_1"))
        RETURN
    END_IF
    IF_INT_EQUAL(LW(0), STANCE_SIDE)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("W_1"))
        RETURN
    END_IF
    IF_INT_EQUAL(LW(0), STANCE_GUARD)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("S_1"))
        RETURN
    END_IF
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("Z_1"))
    RETURN
EVT_END()

/* a hop in place (a stance taken) */
static EVT_BEGIN(mush_hop)
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 20, FLOAT(0.0f), FLOAT(0.7f))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 16, -1)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_FLD_NPC_LANDING1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    RETURN
EVT_END()

/* charging (LW(1) the charge so far) or powering up (LW(1) -1) */
static EVT_BEGIN(mush_charge)
    CALL(evt_btl_camera_set_mode, 0, 8)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, BTL_UNIT_SELF)
    CALL(evt_btl_camera_set_zoom, 0, 200)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("T_1"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_CHARGE1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_FRAMES(30)
    CALL_CHILD(mush_hop)
    IF_INT_EQUAL(LW(1), -1)
        CALL(evt_mu_charge, 0, 1)
    ELSE
        ADD(LW(1), 1)
        CALL(evt_mu_charge, LW(1), 0)
    END_IF
    WAIT_FRAMES(20)
    CALL(evt_btl_camera_set_mode, 0, 0)
    RETURN
EVT_END()

/* a rush at LW(3), LW(4): LW(10) hits of the weapon in LW(9), each its own guard */
static EVT_BEGIN(mush_strike)
    CALL(evt_btl_camera_set_mode, 0, 8)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, LW(3))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    CALL(btlevtcmd_WeaponAftereffect, LW(9))
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_PayWeaponCost, BTL_UNIT_SELF, LW(9))
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("R_1"))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 30)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(10.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -1, 1)
    SET_VALUE(LW(6), 0)
    LABEL(10)
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(9), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 3)
        CALL(btlevtcmd_StartAvoid, LW(3), 38)
        GOTO(90)
    END_IF
    IF_INT_EQUAL(LW(5), 6)
        CALL(btlevtcmd_StartAvoid, LW(3), 39)
        GOTO(90)
    END_IF
    IF_INT_EQUAL(LW(5), 2)
        CALL(btlevtcmd_StartAvoid, LW(3), 40)
        GOTO(90)
    END_IF
    IF_INT_NOT_EQUAL(LW(5), 1)
        GOTO(90)
    END_IF
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("W_1"))
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 10, FLOAT(0.0f), FLOAT(0.7f))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 8, -1)
    CALL(evt_btl_camera_shake_h, 0, 2, 1, 10, 0)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_KURI_ATTACK1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_ResultACDefence, LW(3), LW(9))
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(9), DAMAGE_FLAG_LAST_HIT, LW(5))
    ADD(LW(6), 1)
    IF_INT_LESS(LW(6), LW(10))
        WAIT_FRAMES(10)
        GOTO(10)
    END_IF
    LABEL(90)
    WAIT_MS(300)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("W_1"))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 0)
    RETURN
EVT_END()

/* his turn: the stance, then the move; a Superguard breaks the stance */
static EVT_BEGIN(mush_attack)
    CALL(evt_mu_turn, LW(7), LW(1))
    CALL(btlevtcmd_CheckToken, BTL_UNIT_SELF, TOKEN_FLAG_CONFUSED_ACTION, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        SET_VALUE(LW(7), ACT_PUNCH)
    END_IF
    CALL_CHILD(mush_hop)
    IF_INT_EQUAL(LW(7), ACT_CHARGE)
        CALL_CHILD(mush_charge)
        GOTO(99)
    END_IF
    IF_INT_EQUAL(LW(7), ACT_POWER)
        SET_VALUE(LW(1), -1)
        CALL_CHILD(mush_charge)
        GOTO(99)
    END_IF
    /* the weapon (by the charge) and its hits */
    SET_VALUE(LW(10), 1)
    SET_VALUE(LW(9), PTR(&sPunch[0]))
    IF_INT_EQUAL(LW(7), ACT_PUNCH)
        IF_INT_EQUAL(LW(1), 1)
            SET_VALUE(LW(9), PTR(&sPunch[1]))
        END_IF
        IF_INT_GREATER(LW(1), 1)
            SET_VALUE(LW(9), PTR(&sPunch[2]))
        END_IF
    END_IF
    IF_INT_EQUAL(LW(7), ACT_KICK)
        SET_VALUE(LW(9), PTR(&sKick[0]))
        IF_INT_EQUAL(LW(1), 1)
            SET_VALUE(LW(9), PTR(&sKick[1]))
        END_IF
        IF_INT_GREATER(LW(1), 1)
            SET_VALUE(LW(9), PTR(&sKick[2]))
        END_IF
    END_IF
    IF_INT_EQUAL(LW(7), ACT_COMBO)
        SET_VALUE(LW(9), PTR(&sCombo))
        SET_VALUE(LW(10), 5)
    END_IF
    IF_INT_EQUAL(LW(7), ACT_FURY)
        SET_VALUE(LW(9), PTR(&sFury))
        SET_VALUE(LW(10), 5)
    END_IF
    CALL(btlevtcmd_check_battleflag, LW(0), 2)
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL(btlevtcmd_GetFirstAttackTarget, LW(3), LW(4))
    ELSE
        CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
        CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(9))
        CALL(btlevtcmd_ChoiceSamplingEnemy, LW(9), LW(3), LW(4))
    END_IF
    IF_INT_EQUAL(LW(3), -1)
        CALL(btlevtcmd_CheckToken, BTL_UNIT_SELF, TOKEN_FLAG_CONFUSED_ACTION, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            CALL_CHILD(subsetevt_confuse_flustered)
            RETURN
        END_IF
        GOTO(99)
    END_IF
    CALL_CHILD(mush_strike)
    /* (the charge or the power spent by the blow) */
    CALL(evt_mu_charge, 0, 0)
    CALL(evt_mu_after, LW(0))
    IF_INT_EQUAL(LW(0), 1)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("Z_1"))
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BTL_DAMAGED_PLIABLE1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(evt_btl_camera_shake_h, 0, 3, 0, 20, 0)
        WAIT_FRAMES(40)
    END_IF
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

static EVT_BEGIN(mush_init)
    CALL(btlevtcmd_SetEventWait, BTL_UNIT_SELF, PTR(mush_wait))
    CALL(btlevtcmd_SetEventAttack, BTL_UNIT_SELF, PTR(mush_attack))
    CALL(btlevtcmd_SetEventDamage, BTL_UNIT_SELF, PTR(mush_damage))
    CALL(btlevtcmd_SetEventConfusion, BTL_UNIT_SELF, PTR(mush_attack))
    CALL(evt_mu_init)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

static BattleUnitKind sMushKind = {
    .unitType = MUSH_TYPE,
    .name = "pc_un_mush",
    .maxHp = 96,
    .dangerHP = 30,
    .perilHP = 10,
    .level = 41,
    .bonusExp = 0,
    .baseCoin = 0,
    .runRate = 0,
    .pbSoftCap = 9999,
    .width = 30,
    .height = 40,
    .hitOffset = {5, 40},
    .centerOffset = {0.0f, 20.0f, 0.0f},
    .hpGaugeOffset = {0, 0},
    .talkTogeBaseOffset = {0.0f, 40.0f, 0.0f},
    .heldItemBaseOffset = {-18.0f, 20.0f, 0.0f},
    .burnFlameOffset = {0.0f, 25.0f, 0.0f},
    .bintaHitOffset = {0.0f, 25.0f, 0.0f},
    .kissHitOffset = {0.0f, 25.0f, 0.0f},
    .cutBaseOffset = {0.0f, 20.0f, 0.0f},
    .cutWidth = 30.0f,
    .cutHeight = 40.0f,
    .turnOrder = 0,
    .turnOrderVariance = 0,
    .swallowChance = 0,
    .hammerKnockbackChance = 0,
    .itemStealParam = 30,
    .starPointDispOffset = {0.0f, 0.0f, 0.0f},
    .damageSfxName = "SFX_BTL_DAMAGED_PLIABLE1",
    .fireDamageSfxName = "SFX_BTL_DAMAGE_FIRE1",
    .iceDamageSfxName = "SFX_BTL_DAMAGE_ICE1",
    .explosionDamageSfxName = "SFX_BTL_DAMAGE_BIRIBIRI1",
    .attributeFlags = 0,
    .statusVulnerability = &sRegist,
    .numParts = 1,
    .parts = sParts,
    .initEventCode = mush_init,
    .dataTable = sData,
};

/* --- the bout (exhibition_aurora.c sets it on its stand-in in the ring) ------------------------------------------- */

static BattleGroupSetup sGroup;
static BattleUnitSetup sUnit;
static NpcBattleSelect sSelect[2];
static PointDropData sNoDrops[1];

int portPrinceMushSetup(struct NpcSetupBattleInfo* info, int* rule, int* param, int* param2) {
    AreaData* ad = areaDataPtr("tou");
    const NpcSetupBattleInfo* tbl = ad != NULL ? (const NpcSetupBattleInfo*)ad->btlSetupTbl : NULL;
    TattleEntry* tattle = battleGetUnitMonosiriPtr(MUSH_TYPE);
    if (tbl == NULL || tbl[CHAMPION_SETUP].select == NULL || tattle == NULL) {
        return 0;
    }
    /* his name and Tattle (the unused type's entry is ours) */
    tattle->enemyTag = "pc_un_mush";
    tattle->tattleBtlTag = "pc_hlp_mush";
    tattle->modelName = MUSH_MODEL;
    tattle->poseName = "S_1";
    memset(&sUnit, 0, sizeof(sUnit));
    sUnit.unitKindParams = &sMushKind;
    sUnit.alliance = 1;
    sUnit.attackPhase = BATTLE_PHASE_ENEMY;
    sUnit.position.x = 90.0f;
    memset(&sGroup, 0, sizeof(sGroup));
    sGroup.numEnemies = 1;
    sGroup.enemyData = &sUnit;
    sGroup.noItemWeight = 1;
    sGroup.hpDropTable = sNoDrops;
    sGroup.fpDropTable = sNoDrops;
    memset(sSelect, 0, sizeof(sSelect));
    sSelect[0].weight = 1;
    sSelect[0].groupSetup = &sGroup;
    sSelect[0].stageData = tbl[CHAMPION_SETUP].select[0].stageData;
    info->select = sSelect;
    info->name = "pc_mu_bout";
    /* (an Exhibition Match: no Glitz Pit condition) */
    *rule = 0;
    *param = 0;
    *param2 = 0;
    printf("[prince mush] the bout set\n");
    fflush(stdout);
    return 1;
}

static int sPrizeOwed; /* the first win's badge, to hand over in the field */

USER_FUNC(evt_mu_prize_done) {
    (void)event;
    (void)isFirstCall;
    swSet(PORT_B2AF_MUSH_PRIZE);
    sjNotice(sjTr("Prince Mush's prize: a badge for beside your Champ's Belt!"));
    printf("[prince mush] the prize handed over\n");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* the prize as the game's chests and shops give one: the item held up in the "You got ...!" window */
static EVT_BEGIN(mush_prize)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_item_entry, STRING("pc_mu_prize"), PRIZE, 0, -1000, 0, ITEM_ENTRY_FIXED, -1, 0)
    CALL(evt_item_flag_on, STRING("pc_mu_prize"), ITEM_FLAG_NO_TOUCH)
    CALL(evt_item_get_item, STRING("pc_mu_prize"))
    CALL(evt_mu_prize_done)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

void portPrinceMushResult(int result, int kept) {
    char line[300];
    (void)kept;
    printf("[prince mush] the bout: %s\n", result == 1 ? "won" : result == 4 ? "fled" : "lost");
    fflush(stdout);
    if (result != 1) {
        return;
    }
    if (swByteGet(PORT_B2A_MUSH_WINS) < 255) {
        swByteSet(PORT_B2A_MUSH_WINS, swByteGet(PORT_B2A_MUSH_WINS) + 1);
    }
    swSet(PORT_B2AF_MUSH_BEATEN);
    if (!swGet(PORT_B2AF_MUSH_PRIZE)) {
        portAchievementCounterAdd("prince_mush", 1);
        if (pouchGetHaveBadgeCnt() < MAX_BADGES) {
            /* handed over back in the field, with the game's own item get (held up, "You got ...!", its fanfare):
               portPrinceMushFrame; the prize's flag is set there, so a game closed before it keeps it owed */
            sPrizeOwed = 1;
        } else {
            swSet(PORT_B2AF_MUSH_PRIZE);
            pouchAddCoin(100);
            sjNotice(sjTr("Prince Mush's prize: your badges are full, so 100 coins instead."));
        }
        return;
    }
    pouchAddCoin(REMATCH_COINS);
    snprintf(line, sizeof(line), sjTr("Prince Mush beaten again! %d coins for the rematch."), REMATCH_COINS);
    sjNotice(line);
}

/* --- in the hall -------------------------------------------------------------------------------------------------- */

/* out: 1 the offer (the choice follows) */
USER_FUNC(evt_mu_talk) {
    char text[900];
    (void)isFirstCall;
    portDiscoverUsed(KEY);
    if (!swGet(PORT_B2AF_MUSH_BEATEN)) {
        snprintf(text, sizeof(text), "%s<p>%s",
                 sjTr("Mario! I am Prince Mush, Jolene's brother. I was this Pit's champion, before... well, you know "
                      "what Grubba did. Thanks to you I'm free, and I've been training ever since."),
                 sjTr("I want to see how I measure up. Will you face me in an Exhibition Match?"));
    } else {
        snprintf(text, sizeof(text), "%s",
                 sjTr("Back for another Exhibition Match? I've been working on my stances. Shall we?"));
    }
    sjSay("pc_mu_text", text, "<o>");
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

/* in: the row (0 yes) */
USER_FUNC(evt_mu_pick) {
    const int row = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (row == 0 && portExhibitionMushStart()) {
        sjSay("pc_mu_reply", sjTr("Splendid! To the ring, then. Don't hold back!"), "<k>");
    } else {
        sjSay("pc_mu_reply", sjTr("Whenever you're ready. I'll be right here, training."), "<k>");
    }
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(mush_talk)
    CALL(evt_mu_talk, LW(0))
    CALL(evt_msg_print, 0, STRING("pc_mu_text"), 0, STRING(MUSH))
    CALL(evt_msg_select, 0, STRING("pc_mu_yesno"))
    CALL(evt_msg_continue)
    CALL(evt_mu_pick, LW(0))
    CALL(evt_msg_print, 0, STRING("pc_mu_reply"), 0, STRING(MUSH))
    RETURN
EVT_END()

static NpcSetupInfo sMushSetup[] = {
    {MUSH, NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_TALK_ANIM, 0, NULL, NULL, mush_talk},
    {NULL},
};

static EVT_BEGIN(mush_spawn)
    CALL(evt_npc_entry, STRING(MUSH), STRING(MUSH_MODEL))
    CALL(evt_npc_set_tribe, STRING(MUSH), STRING(MUSH_TRIBE))
    CALL(evt_npc_set_position, STRING(MUSH), LW(0), LW(1), LW(2))
    CALL(evt_npc_setup, PTR(sMushSetup))
    CALL(evt_npc_set_anim, STRING(MUSH), STRING("S_1"))
    RETURN
EVT_END()

/* the hall's spots, by the minor-league locker room's door (its guard stands at -580 0 300, tou_04.c), each passing
   portWorldSpotBlocks (no door, person or wall too near) before he is set */
/* (the corridor's west leg runs north-south here: its floor is x about -600 to -525, the minor-league door's guard
   at its outer wall, the camera looking west across it. At x -440 he stood inside the arena's wall, hidden by it and
   out of Mario's reach; z 190 and up is the chair and table by the door, z 110 and less too near the arena door
   n_bero_2) */
static const int kSpots[][3] = {{-560, 0, 150}, {-560, 0, 175}, {-545, 0, 130}};

int portLobbyHosts(float* xz, int max) {
    /* (the career's clerk is world_entrances_aurora.c's "pc_we_clerk"; Prince Mush stands in the hall, tou_04) */
    static const char* const kHosts[] = {"pc_we_clerk"};
    int i, n = 0;
    if (gp == NULL || strcmp(gp->currentMapName, "tou_02") != 0) {
        return 0;
    }
    for (i = 0; i < (int)(sizeof(kHosts) / sizeof(kHosts[0])) && n < max; i++) {
        const NpcEntry* npc = npcNameToPtr_NoAssert(kHosts[i]);
        if (npc != NULL) {
            xz[n * 2] = npc->position.x;
            xz[n * 2 + 1] = npc->position.z;
            n++;
        }
    }
    return n;
}

void portPrinceMushFrame(void) {
    static char sMap[16];
    static int sAsked, sWas;
    int isOn;
    NpcEntry* npc;
    int i;
    if (gp == NULL) {
        return;
    }
    if (on()) {
        static unsigned sTick;
        if ((++sTick % 300) == 0) {
            portDiscoverReady(KEY);
        }
    }
    if (gp->inBattle || seqCheckSeq() || marioStGetSystemLevel() != 0) {
        return;
    }
    if (sPrizeOwed && seqGetSeq() == SEQ_GAME && marioChkCtrl()) {
        sPrizeOwed = 0;
        if (swGet(PORT_B2AF_MUSH_PRIZE) || evtEntry(mush_prize, 10, 0) == NULL) {
            sPrizeOwed = !swGet(PORT_B2AF_MUSH_PRIZE);
        }
        return;
    }
    letters();
    isOn = on();
    if (strncmp(sMap, gp->currentMapName, sizeof(sMap)) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        sAsked = 0;
    }
    if (strcmp(sMap, HALL) != 0) {
        return;
    }
    npc = npcNameToPtr_NoAssert(MUSH);
    if (sAsked && isOn != sWas) {
        if (!marioChkCtrl()) {
            return;
        }
        if (!isOn && npc != NULL) {
            npcDeleteGroup(npc);
            printf("[prince mush] taken away\n");
            fflush(stdout);
        }
        sAsked = 0;
    }
    if (sAsked || !marioChkCtrl()) {
        return;
    }
    sAsked = 1;
    sWas = isOn;
    if (!isOn) {
        printf("[prince mush] not in the hall: %s\n",
               !allowedHere()                    ? "switched off"
               : !swGet(GSWF_TROUBLE_13_SOLVED) ? "Jolene's trouble not done"
                                                : "no challenge yet");
        fflush(stdout);
        return;
    }
    if (npc != NULL) {
        return;
    }
    for (i = 0; i < (int)(sizeof(kSpots) / sizeof(kSpots[0])); i++) {
        char what[64];
        float dist = 0.0f;
        EventEntry* e;
        if (portWorldSpotBlocks((float)kSpots[i][0], (float)kSpots[i][1], (float)kSpots[i][2], MUSH, what, sizeof(what),
                                &dist)) {
            printf("[prince mush] spot %d %d %d: %s %.0f away\n", kSpots[i][0], kSpots[i][1], kSpots[i][2], what, dist);
            continue;
        }
        if ((e = evtEntry(mush_spawn, 10, 0)) != NULL) {
            e->lwData[0] = kSpots[i][0];
            e->lwData[1] = kSpots[i][1];
            e->lwData[2] = kSpots[i][2];
            printf("[prince mush] set in %s at %d %d %d\n", HALL, kSpots[i][0], kSpots[i][1], kSpots[i][2]);
        }
        break;
    }
    fflush(stdout);
}

const PortPgText kMushTexts[] = {
    {"pc_un_mush", "Prince Mush", 0},
    {"pc_hlp_mush",
     "That's Prince Mush, the Glitz Pit's very first champion. He fights clean, and he fights well.<p>Max HP is "
     "96, Attack is 6, and Defense is 6.<p>He changes his stance every turn: while he's hopping, only jumps reach "
     "him, and while he's side-stepping, only the hammer does.<p>Superguard his hits to knock him off balance! "
     "Once he's worn down, that's the only way through his guard.<p>Oh, and never offer him cake. Long story.<k>",
     1},
    {"pc_mu_text", "Prince Mush<k>", 1},
    {"pc_mu_reply", "Prince Mush<k>", 1},
    {"pc_mu_yesno", "Yes|No", 2},
};
const int kMushTextCount = (int)(sizeof(kMushTexts) / sizeof(kMushTexts[0]));
