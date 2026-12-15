/* Hayzee, Luigi's friend from chapter 4:
 * a Dayzee theater producer, a partner of Luigi's in Flurrie's slot (the
 * framework swaps him in, port/include/port/superluigi.h's PortSlFriend). He
 * walks (the slot's floating field code is swapped for the walking one while
 * he's in it) and has a battle unit and moves of his own.
 *
 * Field: Big Finish, no song menu. Tap X: Shake a Leaf. He sings, field
 * enemies nearby dance on the spot for five seconds (touch one for a first
 * strike), and a sing point in reach (PORT_SL_ABILITY_SING; value 0 any song,
 * 1 Shake a Leaf) runs its script. Hold X: the belt. He leans back and belts,
 * and the sound wave is Flurrie's gust (the game's own cloud_use on his entry:
 * blow-away pieces peel, field foes are blown, Luigi braces), with his voice
 * and notes in place of her breath.
 * Echo (SL rooms only): a point's value is 3 | phrase << 8 (four notes, two
 * bits each: A B X Y); evt_sl_hz_echo plays a phrase and has the player sing
 * it back.
 *
 * Battle: Soft Shoe (free), Lullaby (sleep on every foe, four beats of A),
 * Showstopper from Super rank (every foe hit by the audience, A mashed) and
 * Encore from Ultra (Luigi acts again, the gauge stopped in its band), his
 * own move scripts on the game's action commands; Lie Low only in the Drama
 * Slam (superluigi_slam_aurora.c). */
#include "port/superluigi.h"
#include "port/superluigi_lang.h"
#include "port/superluigi_evt.h"
#include "port/mod_host.h"
#include "port/hook_list.h"
#include "battle/battle.h"
#include "battle/battle_audience.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_disp.h"
#include "battle/battle_sub.h"
#include "evt/evt_audience.h"
#include "battle/battle_camera.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_event_subset.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "data/party_data.h"
#include "driver/animdrv.h"
#include "driver/hitdrv.h"
#include "driver/npcdrv.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "mario/mario_sbr.h"
#include "eff/n64/eff_fall_leaf_n64.h"
#include "eff/n64/eff_flower_n64.h"
#include "eff/n64/eff_kumokumo_n64.h"
#include "eff/n64/eff_onpu_n64.h"
#include "party.h"
#include "party/party_kuribo.h"
#include "party/party_cloud.h"
#include "party/party_move.h"
#include "unit/party/unit_party_clauda.h"
#include "win/win_main.h"
#include "driver/msgdrv.h"
#include "pmario_sound.h"
#include "system.h"

#include <math.h>
#include <stdio.h>
#include <string.h>


extern BattleUnitKindPart unitpartsdata_Party_Clauda[];
#include "driver/swdrv.h"
#define SLOT 5 /* Flurrie's: partyDataTbl, partyPoseTbl, pouch partyData */
#define F_ECHO 0 /* Ultra rank unlocks Echo in main game */

/* Hayzee's poses by the field pose index (partyPoseTbl's columns) */
static char* const kPoses[15] = {"Z_1", "S_1", "W_1", "R_1", "J_1A", "J_1B", "N_1", "T_1",
                                 "D_1", "D_4", "S_1", "S_1", "D_2", "W_2", "R_2"};

static PoseTableEntry kBattlePoses[] = {
    {9, "D_5"}, {2, "D_5"}, {3, "X_1"}, {4, "D_2"}, {5, "X_1"}, {1, "N_1"}, {27, "D_3"},
    {BTL_POSE_NORMAL, "S_1"}, {37, "G_2"}, {31, "G_1"}, {BTL_POSE_DAMAGE, "D_1"},
    {BTL_POSE_WALK, "W_1"}, {BTL_POSE_RUN, "R_1"}, {BTL_POSE_PERIL, "D_2"}, {BTL_POSE_DANGER, "D_2"},
    {BTL_POSE_ESCAPE_FAIL, "D_4"}, {BTL_POSE_ESCAPE_FAIL_END, "D_2"}, {BTL_POSE_TALK, "T_1"},
    {BTL_POSE_ITEM_USE, "I_1"}, {BTL_POSE_COMMAND_WAIT, "C_1"}, {BTL_POSE_APPEAL, "O_1"},
    {BTL_POSE_ZERO_GRAVITY, "J_1B"}, {49, "J_1A"}, {BTL_POSE_DEFEND, "G_1"}, {BTL_POSE_STAY_DEFAULT, "S_1"},
};

static BattleWeapon sSoftShoe, sLullaby, sEncore, sShow, sLieLow, sApplied;
/* the party menu's rows (attackLevel + 2 of them): the battle menu's moves in rank order */
static BattleWeapon* sWaza[4] = {&sSoftShoe, &sLullaby, &sShow, &sEncore};
static BattleUnitKind sKind;
static BattleUnitKindPart sParts[1];
static BattleDataEntry sData[16];

int portSlSlamBattle(void);          /* superluigi_slam_aurora.c: the Drama Slam's on (weak 0 below) */
int portSlSlamHouse(void);           /* the House, or -1 */
void portSlSlamLieLow(void);         /* Lie Low: the next attack on Luigi this turn misses */
int portSlSlamLieLowUsed(void);      /* once an act */
__attribute__((weak)) int portSlSlamBattle(void) { return 0; }
__attribute__((weak)) int portSlSlamHouse(void) { return -1; }
__attribute__((weak)) void portSlSlamLieLow(void) {}
__attribute__((weak)) int portSlSlamLieLowUsed(void) { return 1; }

const BattleWeapon* portSlHayzeeLullaby(void) {
    return &sLullaby;
}

static int rank(void) {
    return pouchGetPtr()->partyData[SLOT].attackLevel;
}

/* want, if the model has it (the Luigi pack's newer poses), else fallback */
static const char* poseOr(s32 poseId, const char* want, const char* fallback) {
    AnimationPoseData* data;
    s32 i;
    if (poseId < 0 || (data = animPoseGetAnimBaseDataPtr(poseId)) == NULL) {
        return fallback;
    }
    for (i = 0; i < data->animCount; i++) {
        if (strcmp(data->anims[i].name, want) == 0) {
            return want;
        }
    }
    return fallback;
}

/* --- the battle menu --- */

static void addMove(BattleCommand* command, s32* count, BattleWeapon* weapon) {
    command->weapon[*count].index = -1;
    command->weapon[*count].itemId = 0;
    command->weapon[*count].weapon = weapon;
    command->weapon[*count].enabled = 0;
    command->weapon[*count].icon = weapon->icon;
    command->weapon[*count].name = msgSearch(weapon->name);
    (*count)++;
}

/* unit data tag 1: Soft Shoe, Lullaby; Showstopper from Super rank, Encore from Ultra (as the party
 * menu's rows); Lie Low in the Drama Slam */
static void makeMenu(BattleCommand* command, s32* count) {
    sEncore.baseFpCost = rank() >= 2 ? 3 : 4;
    addMove(command, count, &sSoftShoe);
    addMove(command, count, &sLullaby);
    if (rank() >= 1) {
        addMove(command, count, &sShow);
    }
    if (rank() >= 2) {
        addMove(command, count, &sEncore);
    }
    if (portSlSlamBattle() && !portSlSlamLieLowUsed()) {
        addMove(command, count, &sLieLow);
    }
}

/* --- the moves' own functions --- */

/* in: the Lullaby's beats hit (0-4): the weapon applied, with that sleep chance */
static USER_FUNC(hz_lullaby_weapon) {
    s32 hits = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    sApplied = sLullaby;
    sApplied.sleepChance = (u8)(hits >= 4 ? 100 : hits * 25);
    sApplied.sleepTime = (s8)(rank() >= 1 ? 3 : 2);
    evtSetValue(event, event->args[1], (EvtWord)(AddrWord)&sApplied);
    return EVT_RETURN_DONE;
}

/* in: the mash's level (AirGauge output 0: 0-4): the Showstopper as it lands, its damage
 * 1 + 1 per 50 in the House (or the audience), +1 at the top level, +1 at Ultra rank */
static USER_FUNC(hz_show_weapon) {
    s32 level = evtGetValue(event, event->args[0]);
    s32 house = portSlSlamHouse();
    s32 crowd = house >= 0 ? house : BattleAudience_GetAudienceNum();
    s32 dmg = 1 + crowd / 50 + (level >= 4 ? 1 : 0) + (rank() >= 2 ? 1 : 0);
    (void)isFirstCall;
    if (level <= 0) {
        dmg = 1;
    }
    sApplied = sShow;
    memset(sApplied.hpDamageWork, 0, sizeof(sApplied.hpDamageWork));
    sApplied.hpDamageWork[0] = dmg;
    evtSetValue(event, event->args[1], (EvtWord)(AddrWord)&sApplied);
    printf("[superluigi] Showstopper: level %d, crowd %d, damage %d\n", (int)level, (int)crowd, (int)dmg);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* in: a unit: it acts again this turn (Goombella's Rally Wink does the same) */
static USER_FUNC(hz_encore) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* unit = BattleGetUnitPtr(wp, BattleTransID(event, evtGetValue(event, event->args[0])));
    (void)isFirstCall;
    if (unit != NULL) {
        if (unit->movesRemaining <= 0) {
            unit->movesRemaining++;
            unit->moveState = 0;
            unit->moveColorLv = 0xFF;
            if (unit->maxMovesThisTurn <= 0) {
                unit->maxMovesThisTurn = 1;
                if (BtlUnit_CheckStatus(unit, STATUS_SLOW)) {
                    unit->tokenFlags |= TOKEN_FLAG_RALLY_WINK;
                }
            }
        } else {
            BtlUnit_OnStatusFlag(unit, STATUS_FLAG_EXTRA_MOVE);
        }
    }
    return EVT_RETURN_DONE;
}

/* in: a pose name and its fallback: out: the name his battle model has (the pack's newer poses) */
static USER_FUNC(hz_pose_or) {
    BattleUnit* unit = BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, BTL_UNIT_SELF));
    BattleUnitPart* part = unit != NULL ? BtlUnit_GetPartsPtr(unit, 1) : NULL;
    const char* want = (const char*)(AddrWord)evtGetValue(event, event->args[0]);
    const char* fallback = (const char*)(AddrWord)evtGetValue(event, event->args[1]);
    (void)isFirstCall;
    evtSetValue(event, event->args[2], (EvtWord)(AddrWord)poseOr(part != NULL ? part->poseId : -1, want, fallback));
    return EVT_RETURN_DONE;
}

/* in: a foe and its part, the Lullaby's weapon: the song's sleep put on it as the game puts a weapon's statuses (its
 * chance and the foe's own resistance, the status's star stamp, its Zzz), with no hit: a lullaby doesn't hurt, so the
 * foe doesn't flinch into its hurt pose (CheckDamage ran the damage reaction, every foe a dark hurt pose under the
 * song's blue for half a second); it settles into the pose its new status gives */
static USER_FUNC(hz_lull) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* self = BattleGetUnitPtr(wp, BattleTransID(event, BTL_UNIT_SELF));
    BattleUnit* foe = BattleGetUnitPtr(wp, BattleTransID(event, evtGetValue(event, event->args[0])));
    BattleUnitPart* part = foe != NULL ? BtlUnit_GetPartsPtr(foe, evtGetValue(event, event->args[1])) : NULL;
    BattleWeapon* weapon = (BattleWeapon*)(AddrWord)evtGetValue(event, event->args[2]);
    (void)isFirstCall;
    if (self != NULL && foe != NULL && part != NULL && weapon != NULL) {
        const s32 st = BattleSetStatusDamageFromWeapon(self, foe, part, weapon, DAMAGE_FLAG_LAST_HIT);
        btlDispPoseAnime(part);
        printf("[superluigi] Lullaby: unit kind %d, status result 0x%x, asleep %d\n", (int)foe->currentKind, (int)st,
               (int)BtlUnit_CheckStatus(foe, STATUS_SLEEP));
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

static USER_FUNC(hz_lie_low) {
    (void)event;
    (void)isFirstCall;
    portSlSlamLieLow();
    return EVT_RETURN_DONE;
}

/* --- the battle unit's scripts --- */

static EVT_BEGIN(hz_wait)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

static EVT_BEGIN(hz_damage)
    SET_VALUE(LW(10), -2)
    SET_VALUE(LW(11), 1)
    CALL_CHILD(btldefaultevt_Damage)
    RETURN
EVT_END()

static EVT_BEGIN(hz_attack)
    RETURN
EVT_END()

/* he walks in from the wing, with a little hop */
static EVT_BEGIN(hz_entry)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 250)
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    WAIT_FRAMES(40)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

static EVT_BEGIN(hz_init)
    CALL(btlevtcmd_SetEventWait, BTL_UNIT_SELF, PTR(hz_wait))
    CALL(btlevtcmd_SetEventAttack, BTL_UNIT_SELF, PTR(hz_attack))
    CALL(btlevtcmd_SetEventDamage, BTL_UNIT_SELF, PTR(hz_damage))
    CALL(btlevtcmd_SetEventConfusion, BTL_UNIT_SELF, PTR(btldefaultevt_Confuse))
    CALL(btlevtcmd_SetWalkSound, BTL_UNIT_SELF, STRING("SFX_FLD_ENM_PANZI_MOVE1L"), STRING("SFX_FLD_ENM_PANZI_MOVE1R"), 0, 15, 15)
    CALL(btlevtcmd_SetRunSound, BTL_UNIT_SELF, STRING("SFX_FLD_ENM_PANZI_MOVE1L"), STRING("SFX_FLD_ENM_PANZI_MOVE1R"), 0, 8, 8)
    CALL(btlevtcmd_SetJumpSound, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_JUMP1"), STRING("SFX_PARTY_BATTLE_LANDING1"))
    CALL(btlevtcmd_SetEventEntry, BTL_UNIT_SELF, PTR(hz_entry))
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Appeal (data tag 5): a twirl and jazz leaves */
static EVT_BEGIN(hz_appeal)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("O_1"))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_snd_sfxon_3d, STRING("SFX_MARIO_APPEAL1"), LW(0), LW(1), LW(2), 0)
    ADD(LW(1), 30)
    CALL(evt_eff64, STRING(""), STRING("onpu_n64"), 2, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    WAIT_FRAMES(30)
    CALL(btlevtcmd_AudienceAppeal, BTL_UNIT_SELF)
    WAIT_FRAMES(30)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Victory (data tag 64): the bow */
static EVT_BEGIN(hz_win)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("O_2"))
    CALL(btlevtcmd_AnimeWaitPlayComplete, BTL_UNIT_SELF, 1)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("Y_1"))
    RETURN
EVT_END()

/* The notes a song sends up: LW(15) frames of them, from his head */
static EVT_BEGIN(hz_notes)
    LOOP(LW(15))
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        ADD(LW(1), 26)
        CALL(evt_eff64, STRING(""), STRING("onpu_n64"), 2, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
        WAIT_FRAMES(14)
    END_LOOP
    RETURN
EVT_END()

/* The move's end: a stylish window, the audience's share, back to his place */
static EVT_BEGIN(hz_move_end)
    CALL(btlevtcmd_ACRStart, BTL_UNIT_SELF, 0, 25, 25, 20)
    CALL(btlevtcmd_ACRGetResult, LW(6), LW(7))
    IF_INT_NOT_EQUAL(LW(6), 2)
        CALL(evt_audience_acrobat_notry)
    ELSE
        CALL(btlevtcmd_AudienceDeclareAcrobatResult, LW(12), 1, 0, 0, 0)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("O_2"))
        WAIT_MS(800)
    END_IF
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 0)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY_DEFAULT)
    RETURN
EVT_END()

/* Lullaby: a slow swaying song; A on each of four beats. Every foe it reaches
 * may fall asleep: a quarter of a chance a beat hit, all four sure. */
static EVT_BEGIN(hz_lullaby_evt)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    WAIT_FRAMES(20)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, BTL_UNIT_SELF)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    /* four signals a beat apart, A each (the game's signal timing) */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcSetParamAll, 4, 1, 40, 1, 0, 0, 2, 4)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 18, 1, 0)
    /* the stage dims as he draws a breath (A_1A); then he sways and sings */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1A"))
    SET_VALUE(LW(0), 255)
    LOOP(0)
        IF_INT_LESS(LW(0), 200)
            BREAK_LOOP
        END_IF
        CALL(evt_map_set_blend, 0, LW(0), LW(0), 255, 255)
        SUBTRACT(LW(0), 3)
        WAIT_FRAMES(1)
    END_LOOP
    WAIT_FRAMES(8)
    /* the sway between beats (A_1C; A_1 until the pack has it) */
    CALL(hz_pose_or, STRING("A_1C"), STRING("A_1"), LW(9))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, LW(9))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_PANSY_ATTACK1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    BEGIN_SIBLING_EVENT_GET_ID(LW(14))
        SET_VALUE(LW(15), 30)
        CALL_CHILD(hz_notes)
    END_SIBLING_EVENT
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_AcGetOutputParam, 0, LW(5))
    CALL(btlevtcmd_StopAC)
    DELETE_EVENT(LW(14))
    /* "sleep tight" (A_1B) as they nod off */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1B"))
    CALL(hz_lullaby_weapon, LW(5), LW(12))
    IF_INT_GREATER_OR_EQUAL(LW(5), 3)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        ADD(LW(1), 30)
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_NONE, 0, LW(6))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    /* every foe it reaches */
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    LABEL(10)
    IF_INT_EQUAL(LW(3), -1)
        GOTO(20)
    END_IF
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(6))
    IF_INT_EQUAL(LW(6), 1)
        CALL(hz_lull, LW(3), LW(4), LW(12))
    END_IF
    WAIT_MS(200)
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    GOTO(10)
    LABEL(20)
    SET_VALUE(LW(0), 200)
    LOOP(0)
        IF_INT_GREATER_OR_EQUAL(LW(0), 256)
            BREAK_LOOP
        END_IF
        CALL(evt_map_set_blend, 0, LW(0), LW(0), 255, 255)
        ADD(LW(0), 3)
        WAIT_FRAMES(1)
    END_LOOP
    CALL(evt_map_blend_off, 0)
    CALL_CHILD(hz_move_end)
    LABEL(99)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Encore: the spotlight swells on Luigi; A stops the gauge in its band, and
 * Luigi takes another bow (another move this turn) */
static EVT_BEGIN(hz_encore_evt)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, LW(3))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    /* the wind-up: a leaf flung out at Luigi (A_2A); then the cheer (A_2) while the gauge swells */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2A"))
    WAIT_FRAMES(20)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_AUDIENCE_PANSY_SINGING1"), EVT_NULLPTR, 0, LW(13))
    /* the gauge: the game's gauge timing (AC 19), A (type 1), the gauge
     * swelling and ebbing (mode 1, a swell each 40 frames): A while it's
     * over 80 lights the star. (Mode 0 was a marker running off from the
     * band's middle: only a press on the first frame could land.) */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcSetParamAll, 1, 240, 1, 80, 80, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 19, 1, 0)
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    CALL(btlevtcmd_StopAC)
    CALL(evt_snd_sfxoff, LW(13))
    IF_BITS_SET(LW(6), 2)
        /* landed: a twirl, presenting him (A_2B) */
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2B"))
        CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
        ADD(LW(1), 30)
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_SYSTEM, 0, LW(7))
        CALL(btlevtcmd_ACSuccessEffect, LW(7), LW(0), LW(1), LW(2))
        CALL(evt_eff, 0, STRING("recovery"), 6, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
        /* (the clapping's id kept: it runs seconds past the move, so it stops with the move) */
        CALL(evt_snd_sfxon_3d, STRING("SFX_AUDIENCE_CLAPPING1"), LW(0), LW(1), LW(2), LW(13))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(7))
        CALL(hz_encore, LW(3))
        WAIT_FRAMES(30)
        CALL_CHILD(hz_move_end)
        CALL(evt_snd_sfxoff, LW(13))
        GOTO(99)
    ELSE
        /* missed: the cheer goes out of him (A_2C) */
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2C"))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        WAIT_FRAMES(20)
    END_IF
    CALL_CHILD(hz_move_end)
    LABEL(99)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Soft Shoe, his free move, as every partner has one: he hops over and taps the foe with a heel;
 * A as he lands (the game's timed press, as Goombella's Headbonk) makes it count */
static EVT_BEGIN(hz_soft_evt)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
    /* up to the foe */
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 45)
    CALL(btlevtcmd_TransStageFloorPosition, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetMoveFrame, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, LW(14))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(14), -1, 0)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(6))
    /* the hop: the command's window is as he lands */
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("J_1A"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 12)
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.5f))
    /* up on J_1A, down on J_1B from the top (the jump's 20 frames: its peak at 10) */
    BEGIN_SIBLING_EVENT_GET_ID(LW(13))
        WAIT_FRAMES(10)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("J_1B"))
    END_SIBLING_EVENT
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 20, -1)
    DELETE_EVENT(LW(13))
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(7))
    CALL(btlevtcmd_StopAC)
    IF_INT_NOT_EQUAL(LW(6), 1)
        IF_INT_EQUAL(LW(6), 3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
        END_IF
        IF_INT_EQUAL(LW(6), 6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
        END_IF
        IF_INT_EQUAL(LW(6), 2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
        END_IF
        WAIT_FRAMES(20)
        GOTO(90)
    END_IF
    /* the heel (his own A_4: it played the Showstopper's finale) */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_4"))
    IF_BITS_SET(LW(7), 2)
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    ELSE
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    WAIT_FRAMES(10)
    LABEL(90)
    /* he springs off the foe and comes down on the stage floor behind it, two little hops settling him (Goombella's
       bounce-off after a Headbonk). He used to hold the heel up on the foe's head, then run home through the air */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("J_1A"))
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.69921875f))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, EVT_NULLPTR, LW(1), EVT_NULLPTR)
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 50)
    BEGIN_SIBLING_EVENT_GET_ID(LW(13))
        WAIT_FRAMES(12)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("J_1B"))
    END_SIBLING_EVENT
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 26, -1)
    DELETE_EVENT(LW(13))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_LANDING1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.5996094f))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 14)
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 10, -1)
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 6)
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 6, -1)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("S_1"))
    WAIT_FRAMES(6)
    /* back to his mark */
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.69921875f))
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL_CHILD(portSlFriendFaceTo)
    CALL(btlevtcmd_GetMoveFrame, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, LW(14))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(14), -1, 0)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL_CHILD(hz_move_end)
    LABEL(99)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Showstopper: he winds up, conducts, and the crowd sings along while A is
 * mashed; every foe takes the audience's damage */
static EVT_BEGIN(hz_show_evt)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    WAIT_FRAMES(20)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, BTL_UNIT_SELF)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 200)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3A"))
    CALL(btlevtcmd_AnimeWaitPlayComplete, BTL_UNIT_SELF, 1)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(1))
    CALL(btlevtcmd_AcSetParamAll, 1, 240, 4, 30, 55, 75, 95, LW(1))
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 14, 1, 0)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3C"))
    CALL(evt_btl_camera_set_zoom, 0, 0)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_AUDIENCE_PANSY_SINGING1"), EVT_NULLPTR, 0, LW(13))
    BEGIN_SIBLING_EVENT_GET_ID(LW(14))
        SET_VALUE(LW(15), 40)
        CALL_CHILD(hz_notes)
    END_SIBLING_EVENT
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_AcGetOutputParam, 0, LW(5))
    CALL(btlevtcmd_StopAC)
    DELETE_EVENT(LW(14))
    CALL(evt_snd_sfxoff, LW(13))
    /* the finale: head thrown back, the house roars */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3B"))
    CALL(evt_snd_sfxon, STRING("SFX_AUDIENCE_CHEER_ALLY2"), LW(13)) /* (stopped with the move: it ran on 5 s) */
    CALL(evt_btl_camera_shake_h, 0, 3, 0, 30, 13)
    CALL(hz_show_weapon, LW(5), LW(12))
    IF_INT_GREATER_OR_EQUAL(LW(5), 3)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        ADD(LW(1), 30)
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_NONE, 0, LW(6))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    LABEL(10)
    IF_INT_EQUAL(LW(3), -1)
        GOTO(20)
    END_IF
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(6))
    IF_INT_EQUAL(LW(6), 1)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(7))
    END_IF
    WAIT_FRAMES(12)
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    GOTO(10)
    LABEL(20)
    WAIT_MS(400)
    CALL_CHILD(hz_move_end)
    CALL(evt_snd_sfxoff, LW(13)) /* the house's roar ends with the move */
    LABEL(99)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Lie Low (the Drama Slam only): Hayzee cues the lights off the Grass */
static EVT_BEGIN(hz_lielow_evt)
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("T_1"))
    CALL(evt_snd_sfxon, STRING("SFX_STG6_CROSSING_OPEN1"), 0)
    CALL(evt_map_set_blend, 0, 150, 150, 170, 255)
    WAIT_MS(500)
    CALL(evt_map_blend_off, 0)
    CALL(hz_lie_low)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY_DEFAULT)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

static BattleUnitKind* hayzeeUnit(void) {
    const BattleDataEntry* d;
    int n = 0;
    /* Soft Shoe: one foe, free; Flurrie's Body Slam's numbers */
    sSoftShoe = partyWeapon_ClaudaNormalAttack;
    sSoftShoe.name = "sl_hz_soft";
    sSoftShoe.description = "sl_hz_soft_h";
    sSoftShoe.acHelpMsg = "sl_hz_soft_ac";
    sSoftShoe.attackEvtScript = hz_soft_evt;
    /* Lullaby: every foe, no damage, sleep */
    sLullaby = partyWeapon_ClaudaBreathAttack;
    sLullaby.name = "sl_hz_lullaby";
    sLullaby.description = "sl_hz_lullaby_h";
    sLullaby.acHelpMsg = "sl_hz_lullaby_ac";
    sLullaby.baseFpCost = 3;
    sLullaby.hpDamageFn = NULL;
    memset(sLullaby.hpDamageWork, 0, sizeof(sLullaby.hpDamageWork));
    sLullaby.galeForceChance = 0;
    /* (Gale Force's damage pattern 25 is the blown-away reaction: every foe spun in its hurt pose with dark blue
       afterimages for half a second as the song landed. 0: the plain reaction a sleep item's has) */
    sLullaby.damagePattern = 0;
    sLullaby.sleepChance = 100;
    sLullaby.sleepTime = 2;
    sLullaby.special = SPECIAL_UNGUARDABLE;
    sLullaby.attackEvtScript = hz_lullaby_evt;
    /* Encore: Luigi, another move */
    sEncore = partyWeapon_ClaudaKumogakureAttack;
    sEncore.name = "sl_hz_encore";
    sEncore.description = "sl_hz_encore_h";
    sEncore.acHelpMsg = "sl_hz_encore_ac";
    sEncore.baseFpCost = 4;
    sEncore.dodgyChance = 0;
    sEncore.dodgyTime = 0;
    sEncore.attackEvtScript = hz_encore_evt;
    /* Showstopper: every foe, the audience's damage */
    sShow = partyWeapon_ClaudaBreathAttack;
    sShow.name = "sl_hz_show";
    sShow.description = "sl_hz_show_h";
    sShow.acHelpMsg = "sl_hz_show_ac";
    sShow.baseFpCost = 5;
    sShow.hpDamageFn = weaponGetPowerDefault;
    memset(sShow.hpDamageWork, 0, sizeof(sShow.hpDamageWork));
    sShow.hpDamageWork[0] = 2;
    sShow.galeForceChance = 0;
    sShow.damagePattern = 0; /* (not Gale Force's blown-away reaction) */
    sShow.special = SPECIAL_PIERCES_DEFENSE | SPECIAL_UNGUARDABLE | SPECIAL_BADGE_BUFFABLE;
    sShow.attackEvtScript = hz_show_evt;
    /* Lie Low (the Drama Slam) */
    sLieLow = sEncore;
    sLieLow.name = "sl_hz_lielow_n";
    sLieLow.description = "sl_hz_lielow_h";
    sLieLow.acHelpMsg = NULL;
    sLieLow.baseFpCost = 0;
    sLieLow.attackEvtScript = hz_lielow_evt;

    sParts[0] = unitpartsdata_Party_Clauda[0];
    sParts[0].partName = "sl_name_hayzee";
    sParts[0].modelName = "c_lp_pansy";
    sParts[0].poseTable = kBattlePoses;
    for (d = unitdata_Party_Clauda.dataTable; d != NULL && d->tag != 0 && n < 15; d++) {
        sData[n] = *d;
        if (d->tag == 1) {
            sData[n].data = (void*)makeMenu;
        } else if (d->tag == 5) {
            sData[n].data = (void*)hz_appeal;
        } else if (d->tag == 64) {
            sData[n].data = (void*)hz_win;
        } else if (d->tag == 6) {
            sData[n].data = portSlFriendAudienceAttack; /* (Flurrie's, her named poses) */
        }
        n++;
    }
    sData[n].tag = 0;
    sData[n].data = NULL;
    sKind = unitdata_Party_Clauda;
    sKind.name = "sl_name_hayzee";
    sKind.parts = sParts;
    sKind.dataTable = sData;
    sKind.initEventCode = hz_init;
    sKind.attributeFlags &= ~UNIT_ATTR_FLOATING;
    sKind.height = 30;
    sKind.width = 22;
    return &sKind;
}

/* ======================================================================
 * Big Finish, in the field: tap X sings (Shake a Leaf), hold X belts (the gust)
 * ====================================================================== */

enum { SONG_SHAKE = 1, SONG_RISE = 2, SONG_ECHO = 3 };

static int sSong = SONG_SHAKE; /* the song sung last: the tap sings Shake a Leaf */
static int sDanceT;    /* frames the field's dancers have left */
static char sDancers[8][32];
static f32 sDancerScaleX[8]; /* each dancer's own scale.x, put back when the dance ends */
static int sDancerCount;
#define HZ_DANCE_FRAMES 300
#define HZ_DANCE_BEAT 20 /* a turn each beat */
#define HZ_DANCE_TURN 8  /* frames a turn takes */
static char sDanceMap[16]; /* the room they dance in */

/* out: the song sung (sing points' scripts ask) */
USER_FUNC(evt_sl_hz_song) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], sSong);
    return EVT_RETURN_DONE;
}

/* a field enemy Shake a Leaf can make dance: within r of x, z */
static int danceable(const NpcEntry* npc, float x, float z, float r) {
    return (npc->flags & NPC_FLAG_USED) && (npc->flags & NPC_FLAG_ENEMY) && !(npc->reactionFlags & NPC_STATUS_DEAD) &&
           hypotf(npc->position.x - x, npc->position.z - z) <= r;
}

static void setAnim(NpcEntry* npc, const char* anim) {
    char name[32];
    snprintf(name, sizeof(name), "%s", anim);
    snprintf(npc->currentAnim, sizeof(npc->currentAnim), "%s", name);
    animPoseSetAnim(npc->poseId, npc->currentAnim, 1);
}

static int songMatches(const PortSlPoint* p) {
    int tune = (int)(p->value & 0xFF);
    return tune == 0 || tune == sSong;
}

/* the sing point that listens (its script run). Field enemies near Hayzee dance (Shake a Leaf). He says nothing:
 * a partner talks only to Tattle */
static USER_FUNC(sing_find) {
    MarioWork* m = marioGetPtr();
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    float x = party != NULL ? party->position.x : m->position.x;
    float z = party != NULL ? party->position.z : m->position.z;
    PortSlPoint* best = NULL;
    float bestD = 1e9f;
    int i, danced = 0;
    (void)isFirstCall;
    for (i = 0; i < PORT_SL_POINTS; i++) {
        PortSlPoint* p = portSlPointGet(PORT_SL_ABILITY_SING, i);
        float d1 = hypotf(m->position.x - p->x, m->position.z - p->z);
        float d2 = hypotf(x - p->x, z - p->z);
        float d = d1 < d2 ? d1 : d2;
        if (p->on && songMatches(p) && d <= p->radius && d < bestD) {
            best = p, bestD = d;
        }
    }
    /* Shake a Leaf: the field enemies near him dance on the spot */
    if (sSong == SONG_SHAKE) {
        NpcWork* w = npcGetWorkPtr();
        sDancerCount = 0;
        for (i = 0; i < w->total && sDancerCount < 8; i++) {
            NpcEntry* npc = &w->entries[i];
            if (!danceable(npc, x, z, 220.0f)) {
                continue;
            }
            npc->reactionFlags |= NPC_STATUS_FROZEN;
            npc->flags |= NPC_FLAG_NO_FIND_EVENTS;
            if (npc->talkAnim[0]) {
                setAnim(npc, npc->talkAnim);
            }
            sDancerScaleX[sDancerCount] = npc->scale.x;
            snprintf(sDancers[sDancerCount++], sizeof(sDancers[0]), "%s", npc->description);
            danced++;
        }
        if (danced) {
            sDanceT = HZ_DANCE_FRAMES;
            snprintf(sDanceMap, sizeof(sDanceMap), "%s", gp->currentMapName);
        }
    }
    if (best != NULL) {
        portSlPointRun(PORT_SL_ABILITY_SING, best);
    }
    (void)danced;
    return EVT_RETURN_DONE;
}

/* a dancing enemy touched: Luigi strikes first (fbatHitCheck) */
static int dancing(const NpcEntry* npc) {
    int i;
    if (sDanceT <= 0 || npc == NULL) {
        return 0;
    }
    for (i = 0; i < sDancerCount; i++) {
        if (strcmp(sDancers[i], npc->description) == 0) {
            return 1;
        }
    }
    return 0;
}

static void hitCheckPost(NpcEntry** result, u32 flags, void* kindOut) {
    NpcEntry* npc = *result;
    /* (the kind is fbatHitCheck's out word, its second argument: npc->fbatHitKind is set from it by the caller only
       after this, so it read the last battle's 0 and a dancer touched was a plain encounter, no first strike) */
    u32* kind = (u32*)kindOut;
    (void)flags;
    if (npc != NULL && kind != NULL && dancing(npc) && (*kind == FBAT_HIT_CONTACT || *kind == FBAT_HIT_ENEMY_FIRST)) {
        *kind = FBAT_HIT_JUMP;
        npc->fbatHitKind = FBAT_HIT_JUMP;
        printf("[superluigi] Hayzee: a dancer touched, Luigi strikes first ('%s')\n", npc->description);
        fflush(stdout);
    }
}

/* each frame: the dancers' five seconds */
static void danceFrame(void) {
    int i;
    if (sDanceT <= 0 || gp == NULL) {
        return;
    }
    if (strncmp(sDanceMap, gp->currentMapName, sizeof(sDanceMap)) != 0) {
        /* the room changed mid-dance: its dancers are gone, and their names may be the next room's */
        sDanceT = 0;
        sDancerCount = 0;
        return;
    }
    if (--sDanceT > 0 && !gp->inBattle) {
        /* a paper twirl on each beat: the dancer turns edge-on and round to its other side over HZ_DANCE_TURN
           frames (eased), then holds a beat. It snapped from one side to the other in a frame before */
        const int t = HZ_DANCE_FRAMES - sDanceT;
        const int beat = t / HZ_DANCE_BEAT;
        const int k = t % HZ_DANCE_BEAT;
        const f32 from = (beat & 1) ? -1.0f : 1.0f;
        f32 turn = cosf(3.1415927f * (f32)(k < HZ_DANCE_TURN ? k : HZ_DANCE_TURN) / (f32)HZ_DANCE_TURN);
        if (fabsf(turn) < 0.05f) {
            turn = turn < 0.0f ? -0.05f : 0.05f; /* (never a zero-width model: edge-on, not gone) */
        }
        for (i = 0; i < sDancerCount; i++) {
            NpcEntry* npc = npcNameToPtr_NoAssert(sDancers[i]);
            if (npc != NULL) {
                npc->scale.x = sDancerScaleX[i] * from * turn;
            }
        }
        return;
    }
    for (i = 0; i < sDancerCount; i++) {
        NpcEntry* npc = npcNameToPtr_NoAssert(sDancers[i]);
        if (npc != NULL) {
            npc->reactionFlags &= ~NPC_STATUS_FROZEN;
            npc->flags &= ~NPC_FLAG_NO_FIND_EVENTS;
            npc->scale.x = sDancerScaleX[i];
            if (npc->stayAnim[0]) {
                setAnim(npc, npc->stayAnim);
            }
        }
    }
    sDanceT = 0;
    sDancerCount = 0;
}

/* --- Echo --- */

static const char* const kNoteIcon[4] = {"PAD_A", "PAD_B", "PAD_X", "PAD_Y"};
static const int kNotePitch[4] = {0, 300, 700, 1000};

/* in: the phrase (four notes, two bits each, first in the low bits): the
 * prompt shows the notes as they're sung back; out: 1 sung right, 0 wrong.
 * Each press sings its note (Hayzee), a wrong one sours. */
USER_FUNC(evt_sl_hz_echo) {
    static int pos;
    static int wait;
    int phrase = evtGetValue(event, event->args[0]);
    u32 trg;
    static const u32 kButtons[4] = {PAD_BUTTON_A, PAD_BUTTON_B, PAD_BUTTON_X, PAD_BUTTON_Y};
    int i;
    if (isFirstCall) {
        /* the prompt shows the stone's phrase, the buttons in its order (heard
         * as four pitches too: A lowest, Y highest) */
        static char text[160];
        int n;
        snprintf(text, sizeof(text), "%s", portSlTagText("sl_hz_echo_prompt", "?"));
        for (n = 0; n < 4; n++) {
            char note[40];
            snprintf(note, sizeof(note), " <icon %s 0.6 1 2 6>", kNoteIcon[(phrase >> (n * 2)) & 3]);
            strncat(text, note, sizeof(text) - strlen(text) - 1);
        }
        portSlSetMessage("sl_hz_echo_now", text);
        pos = 0;
        wait = 12;
        portSlPrompt("sl_hz_echo_now", 600000);
    }
    if (wait > 0) {
        wait--;
        return EVT_RETURN_BLOCK;
    }
    trg = keyGetButtonTrg(0);
    for (i = 0; i < 4; i++) {
        if (trg & kButtons[i]) {
            int want = (phrase >> (pos * 2)) & 3;
            s32 id;
            if (i != want) {
                id = psndSFXOn("SFX_AC_FAIL1");
                (void)id;
                portSlPrompt(NULL, 0);
                evtSetValue(event, event->args[1], 0);
                return EVT_RETURN_DONE;
            }
            id = psndSFXOn("SFX_AUDIENCE_PANSY_SINGING1");
            psndSFX_pit(id, (s16)kNotePitch[i]);
            if (++pos >= 4) {
                portSlPrompt(NULL, 0);
                evtSetValue(event, event->args[1], 1);
                return EVT_RETURN_DONE;
            }
            wait = 8;
            break;
        }
    }
    return EVT_RETURN_BLOCK;
}

/* in: the phrase: the stone plays its four notes, a beat apart */
USER_FUNC(evt_sl_hz_echo_play) {
    static int t;
    int phrase = evtGetValue(event, event->args[0]);
    if (isFirstCall) {
        t = 0;
    }
    if (t % 30 == 0 && t / 30 < 4) {
        s32 id = psndSFXOn("SFX_STAR_POINT_GET1");
        psndSFX_pit(id, (s16)kNotePitch[(phrase >> (t / 30 * 2)) & 3]);
    }
    return ++t >= 4 * 30 + 10 ? EVT_RETURN_DONE : EVT_RETURN_BLOCK;
}

/* in: the note's count: one note of his song from over his head, fanned up and out to both sides (the PM64 note's
 * type 0 rises, 1 drifts left, 2 right). Every note went right before, so most flew off past the trees, away from
 * him and from the foes he was singing to */
static USER_FUNC(hz_sing_note) {
    static const s32 kFan[4] = {0, 2, 0, 1};
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    s32 n = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (party != NULL) {
        effOnpuN64Entry(kFan[n & 3], party->position.x + party->dispOfs.x + (f32)((n & 1) ? 4 : -4),
                        party->position.y + party->dispOfs.y + 30.0f, party->position.z + party->dispOfs.z);
    }
    return EVT_RETURN_DONE;
}

/* in: a pose and its fallback: the partner set to the pose her model has (the pack's newer clips) */
static USER_FUNC(hz_pose_field) {
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    const char* want = (const char*)(AddrWord)evtGetValue(event, event->args[0]);
    const char* fallback = (const char*)(AddrWord)evtGetValue(event, event->args[1]);
    (void)isFirstCall;
    if (party != NULL) {
        partyChgPose(party, poseOr(party->paperAnimGroup, want, fallback));
    }
    return EVT_RETURN_DONE;
}

/* X tapped: Shake a Leaf. She sings; whatever listens acts */
static EVT_BEGIN(sing_evt)
    CALL(evt_mario_key_onoff, 0)
    /* she sings where she stands: a breath in (F_6), then the song (F_1), notes rising, the Dayzees' singing; her
       last note (F_2) ends at her rest */
    CALL(hz_pose_field, STRING("F_6"), STRING("F_1"))
    WAIT_FRAMES(12)
    CALL(evt_party_set_pose, 0, STRING("F_1"))
    CALL(evt_snd_sfxon, STRING("SFX_AUDIENCE_PANSY_SINGING1"), LW(13))
    SET_VALUE(LW(5), 0)
    LOOP(8)
        CALL(hz_sing_note, LW(5))
        ADD(LW(5), 1)
        WAIT_FRAMES(15)
    END_LOOP
    CALL(evt_party_set_pose, 0, STRING("F_2"))
    WAIT_FRAMES(30)
    CALL(evt_snd_sfxoff, LW(13))
    CALL(evt_party_set_pose, 0, STRING("S_1"))
    CALL(sing_find)
    CALL(evt_mario_key_onoff, 1)
    CALL(evt_sl_ability_done)
    RETURN
EVT_END()

/* the shared host-jobs layer's prompt and target check (port/src/common/host_jobs_pc.c) */
#include "port/host_jobs.h"

/* X held this long: the belt; let go sooner: the song */
#define HZ_TAP_FRAMES 10
/* the belt's voice, in place of Flurrie's breath (cloud_use's sound 0x930) */
#define HZ_BELT_SFX "SFX_ENM_PANSY_ATTACK1"

enum { HZ_IDLE, HZ_DECIDE, HZ_SING, HZ_BELT, HZ_HELD };
static int sMode;
static int sModeT;
static s32 sBeltSfx = -1;
static int sBeltStage; /* cloud_use's step the belt's pose was set for */

/* the gust's sound is his voice: Flurrie's breath swapped out the frame cloud_use starts it (cloud_use stops
 * whatever id it holds when X is let go, so his goes with it); a phrase sung out while X is held starts another */
static void beltVoice(PartyEntry* party) {
    PartyCloud* cl = (PartyCloud*)party->useStruct;
    if (cl == NULL || (u32)cl->sfxId == 0xFFFFFFFF) {
        sBeltSfx = -1;
        return;
    }
    if (cl->sfxId != sBeltSfx) {
        psndSFXOff(cl->sfxId);
        sBeltSfx = cl->sfxId = psndSFXOn_3D(HZ_BELT_SFX, &party->position);
    } else if (psndSFXChk(sBeltSfx) < 0) {
        sBeltSfx = cl->sfxId = psndSFXOn_3D(HZ_BELT_SFX, &party->position);
    }
}

/* the wave is his, never Flurrie's look: her breath cloud (cloud_use's effKumokumoN64Entry, which it moves and
 * sizes each frame) stays for her code's sake but is drawn at size 0; set after cloud_use, before the effect draws */
static void hideBreathCloud(PartyEntry* party) {
    EffectEntry* e = party->work.cloud.breathEffect;
    if (e != NULL && e->userdata != NULL) {
        EffKumokumoN64Particle* k = (EffKumokumoN64Particle*)e->userdata;
        k->scale = 0.0f;
        k->alpha = 0;
        k->a2 = 0;
    }
}

/* where she's drawn while she belts: a clear distance from Luigi, never beside or in front of him as Flurrie blows
 * ("she's singing"). Where she stood, if that's already well away and not in the gust's path; else
 * back behind Luigi, against the gust, a little toward the camera. Her song carries the wave forward past Luigi.
 * Flurrie's own spot (cloudCalcPos, then 3.3 to Luigi's side) is where cloud_use keeps her entry, for the rays and
 * npcdrv's height check: only the drawing moves */
#define HZ_BELT_CLEAR 40.0f  /* at least this far from Luigi */
#define HZ_BELT_BACK 46.0f   /* how far behind him, when she has to move */
#define HZ_BELT_TOWARD_CAMERA 8.0f
static Vec sBeltDisp;     /* the spot she's drawn at */
static Vec sBeltFrom;     /* where the hop starts */
static Vec sBeltMark;     /* where she sings from */
static int sBeltHop;      /* frames of the hop there (0: she stays where she is) */
static int sBeltT;        /* frames into the belt */
static int sBeltLastStep; /* cloud_use's step last frame (it sets Flurrie's poses on its steps) */
static const char* sBeltPose;

static void beltMark(const MarioWork* m, const Vec* from, Vec* out) {
    f32 s, c, back = HZ_BELT_BACK, dist = HZ_BELT_BACK + 12.0f;
    f32 hx, hy, hz, nx, ny, nz;
    const f32 vx = from->x - m->position.x, vz = from->z - m->position.z;
    sincosf(&s, &c, toMovedir(m->displayDirection));
    if (hypotf(vx, vz) >= HZ_BELT_CLEAR && vx * s + vz * c <= 8.0f) {
        *out = *from; /* (well away already, and not ahead of him in the gust: she sings from there) */
        out->y = m->position.y;
        return;
    }
    /* a wall close behind Luigi: she stands short of it */
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, m->position.x, m->position.y + 18.0f,
                       m->position.z, -s, 0.0f, -c) != NULL) {
        back = dist - 12.0f;
        if (back < 26.0f) {
            back = 26.0f;
        }
    }
    out->x = m->position.x - s * back;
    out->y = m->position.y;
    out->z = m->position.z - c * back + HZ_BELT_TOWARD_CAMERA;
}

static void beltPose(PartyEntry* party, const char* pose, int step) {
    if (pose != sBeltPose || step != sBeltLastStep) {
        partyChgPose(party, pose);
        sBeltPose = pose;
    }
}

/* X held: the belt. Flurrie's own Gale Force (cloud_use) on his entry, so the game's checks answer as hers do
 * (evt_cloud's blow-away pieces through cloudGetHitBreathout, field foes through cloudGetBreathPower, Luigi's
 * M_A_2A brace, script-driven gusts); his spot, poses, voice and wave on top (notes, petals and leaves carried
 * out). */
static void beltFrame(PartyEntry* party) {
    MarioWork* m = marioGetPtr();
    PartyCloud* cl;
    Vec mark;
    int step;
    if (sBeltT == 0) {
        sBeltFrom.x = party->position.x + party->dispOfs.x;
        sBeltFrom.y = party->position.y + party->dispOfs.y;
        sBeltFrom.z = party->position.z + party->dispOfs.z;
        sBeltDisp = sBeltFrom;
        sBeltLastStep = -1;
        sBeltPose = NULL;
        sBeltHop = 0;
        sBeltMark = sBeltFrom;
        if (m != NULL) {
            f32 far;
            beltMark(m, &sBeltFrom, &sBeltMark);
            far = hypotf(sBeltMark.x - sBeltFrom.x, sBeltMark.z - sBeltFrom.z);
            /* (a hop scaled to the way: 10 frames for a short one, up to 18) */
            sBeltHop = far < 4.0f ? 0 : far > 56.0f ? 18 : 10 + (int)(far / 7.0f);
        }
    }
    cloud_use(party);
    hideBreathCloud(party);
    if (!(party->flags & PARTY_FLAG_IS_BEING_USED)) {
        /* done: she stays where she was seen, on Luigi's floor, and follows from there */
        if (m != NULL && sBeltT > 0) {
            party->position.x = sBeltDisp.x;
            party->position.y = m->position.y;
            party->position.z = sBeltDisp.z;
        }
        party->dispOfs.x = party->dispOfs.y = party->dispOfs.z = 0.0f;
        sMode = HZ_IDLE;
        sBeltSfx = -1;
        sBeltStage = 0;
        sBeltT = 0;
        return;
    }
    beltVoice(party);
    step = party->useMotionId;
    if (m == NULL) {
        return;
    }
    /* the hop to her mark (eased, an arc: J_1A up, J_1B down), then: the breath in (F_5) as Flurrie draws hers, the
       belt (F_3), the wind-down (F_4) as X is let go; the pack's older poses until it has them */
    mark = sBeltMark;
    if (sBeltT < sBeltHop) {
        const f32 u = (f32)(sBeltT + 1) / (f32)sBeltHop;
        const f32 e = u * u * (3.0f - 2.0f * u);
        sBeltDisp.x = sBeltFrom.x + (mark.x - sBeltFrom.x) * e;
        sBeltDisp.z = sBeltFrom.z + (mark.z - sBeltFrom.z) * e;
        sBeltDisp.y = sBeltFrom.y + (mark.y - sBeltFrom.y) * e + (6.0f + 0.12f * (f32)sBeltHop) * sinf(3.1415927f * u);
        beltPose(party, sBeltT < sBeltHop / 2 ? "J_1A" : "J_1B", step);
        party->displayDirection = party->displayDirectionTarget = m->displayDirection;
    } else {
        sBeltDisp = mark;
        if (step == 12) {
            beltPose(party, poseOr(party->paperAnimGroup, "F_3", "A_3C"), step);
        } else if (step == 13) {
            beltPose(party, poseOr(party->paperAnimGroup, "F_4", "F_2"), step);
        } else {
            beltPose(party, poseOr(party->paperAnimGroup, "F_5", "F_1"), step == 10 || step == 11 ? 11 : step);
        }
    }
    sBeltLastStep = step == 10 || step == 11 ? 11 : step;
    sBeltStage = step;
    sBeltT++;
    party->dispOfs.x = sBeltDisp.x - party->position.x;
    party->dispOfs.y = sBeltDisp.y - party->position.y;
    party->dispOfs.z = sBeltDisp.z - party->position.z;
    if (step < 10) {
        return;
    }
    /* her wave, from where she sings: notes ride it out past Luigi to the gust's end, a third of the way further
       each beat, with petals swirled up (the game's swaying flower, type 1) between them and leaves blown off the far
       end */
    cl = (PartyCloud*)party->useStruct;
    if (step == 12 && cl != NULL && ++sModeT % 4 == 0) {
        int beat = sModeT / 4;
        f32 s, c, d, reach;
        sincosf(&s, &c, toMovedir(cl->breathDir));
        /* (from her to the gust's end: her way to Luigi along it, then its reach) */
        reach = (m->position.x - sBeltDisp.x) * s + (m->position.z - sBeltDisp.z) * c;
        reach = (reach > 0.0f ? reach : 0.0f) + cl->breathDist;
        if ((beat & 1) == 0) {
            d = reach * (f32)((beat / 2) % 3 + 1) / 3.0f;
            effOnpuN64Entry(2, sBeltDisp.x + s * d, m->position.y + 24.0f, sBeltDisp.z + c * d);
        } else {
            d = reach * ((f32)((beat / 2) % 3) + 0.5f) / 3.0f;
            effFlowerN64Entry(1, sBeltDisp.x + s * d, m->position.y + 4.0f, sBeltDisp.z + c * d, 40);
        }
        if (beat % 6 == 5) {
            d = reach;
            effFallLeafN64Entry(0, sBeltDisp.x + s * d, m->position.y + 30.0f, sBeltDisp.z + c * d, 30);
        }
    }
}

/* Hayzee's field move: tap X sings (Shake a Leaf), hold X belts (the gust). A script's gust (the game's
 * evt use, a timed one) is the belt at once. */
static void hayzeeUse(PartyEntry* party) {
    if ((party->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) || sMode == HZ_IDLE) {
        sModeT = 0;
        sBeltSfx = -1;
        sBeltStage = 0;
        sBeltT = 0;
        /* (no step of the last move's left: while the press is read he is in use on Flurrie's entry, and a stale
           11, 20 or 300 read as her gust to cloudGetBreathPower with no gust work: playtest 3's Boggly Woods crash) */
        party->useMotionId = 0;
        sMode = (party->flags & PARTY_FLAG_IS_EVT_USE) ? HZ_BELT : HZ_DECIDE;
        if (sMode == HZ_DECIDE) {
            /* the breath in, while the press tells a tap from a hold */
            party->trigFlags &= ~PARTY_TRIG_FLAG_CHG_RUN_MODE;
            partyChgMoveMode(party, 0);
            partyChgMot(party, 0);
            partyChgPose(party, "F_1");
        } else {
            party->trigFlags |= PARTY_TRIG_FLAG_CHG_RUN_MODE;
        }
    }
    switch (sMode) {
        case HZ_DECIDE:
            partyUpdateKeyData(party);
            if ((party->buttonHold & PAD_BUTTON_X) && marioKeyOffChk() == 0 && ++sModeT < HZ_TAP_FRAMES) {
                partyChkGnd(party);
                break;
            }
            sMode = (party->buttonHold & PAD_BUTTON_X) && marioKeyOffChk() == 0 ? HZ_BELT : HZ_SING;
            sModeT = 0;
            party->trigFlags |= PARTY_TRIG_FLAG_CHG_RUN_MODE;
            if (sMode == HZ_BELT && !portSlHostJobGo(PORT_SL_FRIEND_HAYZEE, party)) {
                sMode = HZ_HELD; /* (Flurrie hasn't joined: no gust spot answers, quietly; sec. 1.3a) */
            }
            if (sMode == HZ_HELD) {
                portSlFieldHeld(party);
            } else if (sMode == HZ_BELT) {
                beltFrame(party);
            } else {
                portSlFieldUse(party, sing_evt);
            }
            break;
        case HZ_SING:
            portSlFieldUse(party, sing_evt);
            if (!(party->flags & PARTY_FLAG_IS_BEING_USED)) {
                sMode = HZ_IDLE;
            }
            break;
        case HZ_BELT:
            beltFrame(party);
            break;
        case HZ_HELD:
            portSlFieldHeld(party);
            if (!(party->flags & PARTY_FLAG_IS_BEING_USED)) {
                sMode = HZ_IDLE;
            }
            break;
    }
}

/* his belt is Flurrie's gust (cloud_use on his entry): the host's job; his song, the press being read, a held belt
   are his own (host_jobs.h portFieldHostJobRunning) */
static int hayzeeHostJob(const PartyEntry* party) {
    (void)party;
    return sMode == HZ_BELT;
}

/* he leaves mid-belt: Flurrie's exit (her gust work, the sound, Luigi's stance) */
static void hayzeeExit(PartyEntry* party) {
    if (sMode == HZ_BELT && party->useStruct != NULL) {
        cloud_exit(party);
    }
    party->dispOfs.x = party->dispOfs.y = party->dispOfs.z = 0.0f;
    sMode = HZ_IDLE;
    sBeltSfx = -1;
    sBeltT = 0;
}

/* in Flurrie's slot he walks: the walking partner's field code, not her float; X is his own Big Finish (the
 * belt runs her gust itself, so the story's gusts still work) */
static void hayzeeSwapped(int on) {
    if (on) {
        partyDataTbl[SLOT].init_func = kuribo_init;
        partyDataTbl[SLOT].move_func = partyMoveWalk;
        partyDataTbl[SLOT].bye_func = kuribo_bye;
        partyDataTbl[SLOT].exit_func = hayzeeExit;
        partyDataTbl[SLOT].use_func = hayzeeUse;
        partyDataTbl[SLOT].post_func = NULL;
    }
    sMode = HZ_IDLE;
    /* (no X glyph near targets: Mario's partners show none) */
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

static const char* const kText[] = {
    "sl_name_hayzee", "Hayzee",
    "sl_hz_soft", "Soft Shoe",
    "sl_hz_soft_h", "A little footwork: hop over and\ntap one foe with a heel.",
    "sl_hz_soft_ac", "Press <icon PAD_A 0.6 1 2 6> just as he lands!",
    "sl_hz_lullaby", "Lullaby",
    "sl_hz_lullaby_h", "Sings every foe a slow, soft\nsong. Sleepy ones nod off.",
    "sl_hz_lullaby_ac", "Press <icon PAD_A 0.6 1 2 6> on each beat,\nas the signals light up!",
    "sl_hz_encore", "Encore",
    "sl_hz_encore_h", "The spotlight swings back to\nMario: he gets another move.",
    "sl_hz_encore_ac", "Press <icon PAD_A 0.6 1 2 6> when the gauge\nswells into the band!",
    "sl_hz_show", "Showstopper",
    "sl_hz_show_h", "The crowd sings along, hitting\nevery foe. More crowd, more hit.",
    "sl_hz_show_ac", "Mash <icon PAD_A 0.6 1 2 6> to get the crowd\nsinging!",
    "sl_hz_lielow_n", "Lie Low",
    "sl_hz_lielow_h", "Lights off the Grass: the next\nhit on him misses. Once an act.",
    "sl_hz_echo_prompt", "Sing it back:",
    NULL,
};

/* the rank each sWaza row comes at, as makeMenu offers them (Soft Shoe, Lullaby; Showstopper from Super, Encore from Ultra) */
static const signed char kMenuRanks[4] = {0, 0, 1, 2};

static const PortSlFriend kHayzee = {
    PORT_SL_FRIEND_HAYZEE,
    SLOT,
    "Hayzee",
    "c_lp_pansy",
    "A Dayzee theater producer.\nBelieves in you. Believes in\neveryone. Can't help it.",
    kPoses,
    hayzeeUse,
    NULL,
    "S_1",
    hayzeeUnit,
    sWaza,
    "art/icons/hayzee/hayzee_menu.png",
    "art/icons/hayzee/hayzee_hud.png",
    12,
    0,
    kText,
    hayzeeSwapped,
    .menuRanks = kMenuRanks,
    .hostJob = hayzeeHostJob,
    .walks = 1,
};

const PortSlFriend* portSlFriendHayzee(void) {
    return &kHayzee;
}

/* chapter 4's setup: the dancers' frame and their first strike */
void portSlHayzeeRegister(void) {
    portModHostAddHook(1, kSlot_fbatHitCheck, (void*)hitCheckPost);
    portModHostAddHook(1, kSlot_marioStMain, (void*)danceFrame);
}
