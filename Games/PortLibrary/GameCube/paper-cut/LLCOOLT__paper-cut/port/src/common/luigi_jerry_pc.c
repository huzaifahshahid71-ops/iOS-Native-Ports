/* Jerry, Luigi's friend from chapter 2:
 * Plumpbelly's champion, a Bob-omb warrior, in Bobbery's partner slot (3).
 * The framework swaps him in (port/include/port/superluigi.h's PortSlFriend);
 * nothing on the disc or in a save changes.
 *
 * Field: Blast. Luigi carries and throws him, as Mario does Bobbery: Jerry
 * hops up onto Luigi's raised hands (his lift, carry walk and throw, the poses
 * of Mario's own carry), his fuse is lit up there and, let go, he flies in an
 * arc to the spot ahead (short of a bomb wall or rock), lands fizzing for 1.5
 * seconds (the ability again sets him off at once) and goes off where he
 * landed, the blast throwing him off the top of the screen to drop back by
 * Luigi (as Bobbery's): the game's own Bobbery blast for what gives way (his own effect and
 * sound), the game's partner-bomb hit on field enemies (a first strike), and
 * every Blast point of the room within reach runs its script (a cracked wall,
 * packed ice, a fuse). Luigi too close is thrown back, unhurt.
 *
 * Battle: his own unit (on Bobbery's kind, his model and poses) and three
 * moves of his own, each its own script with the game's action commands:
 *   Lit Fuse (0 FP)   he lights his fuse (hold A and let go as the fuse
 *                     meter lights: the power gauge), walks up to one foe
 *                     and goes off on it, as Bobbery's Bomb;
 *   Big Bang (4 FP)   he swells and bursts over every foe: mash A to fill
 *                     the blast gauge before time runs out;
 *   Short Fuse (2 FP) he winds himself up and charges Luigi's next attack:
 *                     rotate the stick until the fuse catches.
 * His field first strike (the Blast catching a foe) is his own as well. */
#include "port/superluigi.h"
#include "port/superluigi_evt.h"
#include "port/coop_abilities.h"
#include "port/mod_host.h"
#include "port/hook_list.h"
#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_event_subset.h"
#include "battle/battle_party.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "data/party_data.h"
#include "driver/animdrv.h"
#include "driver/dispdrv.h"
#include "driver/hitdrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "eff/eff_bomb.h"
#include "eff/eff_kemu_test.h"
#include "eff/eff_sandars.h"
#include "eff/n64/eff_fire_spark_n64.h"
#include "evt/evt_audience.h"
#include "evt/evt_cam.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"
#include "evt/evt_sub.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_motion.h"
#include "mario/mario_party.h"
#include "mario/mario_sbr.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "party/party_move.h"
#include "pmario_sound.h"
#include "system.h"
#include "unit/party/unit_party_sanders.h"
#include "win/win_main.h"

#include <dolphin/mtx.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

BattleWeapon* BattleGetSelectWeapon(BattleWork* wp);

#define SLOT 3            /* Bobbery's: partyDataTbl, partyPoseTbl, pouch partyData */
#define FUSE_FRAMES 150   /* 2.5 s */
#define BLAST_REACH 60.0f /* the Blast points' reach around him */

/* His new animations (the pack's lit walk, swell, throw follow-through and salute); 0: the nearest older poses */
#ifndef JERRY_NEW_POSES
#define JERRY_NEW_POSES 1
#endif
#if JERRY_NEW_POSES
#define JP_LWALK "L_2"
#define JP_SWELL "A_3"
#define JP_FOLLOW "A_1C"
#define JP_APPEAL "O_2"
#else
#define JP_LWALK "L_1"
#define JP_SWELL "A_2A"
#define JP_FOLLOW "A_1B"
#define JP_APPEAL "O_1"
#endif

#include "port/host_jobs.h" /* the shared host-jobs layer */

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

static BattleWeapon sLitFuse, sBigBang, sShortFuse, sFirst;
/* the party menu's rows, in rank order (Normal: 2 rows, Super: 3): Big Bang comes with Super, as in battle */
static BattleWeapon* sWaza[4] = {&sLitFuse, &sShortFuse, &sBigBang, NULL};
static BattleUnitKind sKind;
static BattleUnitKindPart sParts[1];
static BattleDataEntry sData[16];

static int inSlot(void) {
    const PortSlFriend* f = portSlFriendInSlot(SLOT);
    return f != NULL && f->id == PORT_SL_FRIEND_JERRY;
}

/* superluigi_ch02_aurora.c: Lit Fuse on a lit Hissguard (the mid-boss's gimmick) */
__attribute__((weak)) int portSlC2LitGuard(BattleUnit* target) {
    (void)target;
    return 0;
}

/* Embers off his fuse: a few of the game's fire sparks (PM64's ember effect, as a burning unit throws) rising from the
 * fuse's tip, never the electrified status's lightning ring (eff_spark), which read as an electric shock on a
 * Bob-omb. Short-lived, so a burst left behind as he moves makes a trail. */
static void embers(float x, float y, float z, int count, float spread) {
    effFireSparkN64Entry(0, count + 1, 26, x, y, z, spread, spread * 0.6f, 1.6f, 1.0f, 1.0f);
}

/* in: x y z (his fuse's tip), count, spread */
static USER_FUNC(jerry_embers) {
    (void)isFirstCall;
    embers(evtGetFloat(event, event->args[0]), evtGetFloat(event, event->args[1]), evtGetFloat(event, event->args[2]),
           evtGetValue(event, event->args[3]), evtGetFloat(event, event->args[4]));
    return EVT_RETURN_DONE;
}

/* in: self, target unit, part: out: x y z, where a bomb stops in front of it (Bobbery's own spot,
 * unit_party_sanders.c _get_bomb_hit_position: the target's slap-hit offset, so he stands at its face and not inside
 * it, as GetHitPos left him) */
static USER_FUNC(jerry_bomb_hit_pos) {
    BattleUnit* u = BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, event->args[1])));
    f32 x = 0.0f, y = 0.0f, z = 0.0f;
    (void)isFirstCall;
    if (u != NULL) {
        BtlUnit_GetPos(u, &x, &y, &z);
        x += u->faceDirection * (u->bintaHitOffset.x * u->sizeMultiplier);
        y += u->bintaHitOffset.y * u->sizeMultiplier;
        z += u->bintaHitOffset.z * u->sizeMultiplier;
    }
    evtSetFloat(event, event->args[3], x);
    evtSetFloat(event, event->args[4], y);
    evtSetFloat(event, event->args[5], z);
    return EVT_RETURN_DONE;
}

/* A sibling's child while his fuse burns in battle: embers off the tip every few frames, until the sibling is deleted
 * (LW(8) the gap; LW(9) how many a burst) */
static EVT_BEGIN(jerry_fizz)
    LOOP(0)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHeight, BTL_UNIT_SELF, LW(3))
        ADD(LW(1), LW(3))
        CALL(jerry_embers, LW(0), LW(1), LW(2), LW(9), FLOAT(6.0f))
        WAIT_FRAMES(LW(8))
    END_LOOP
    RETURN
EVT_END()

/* ======================================================================
 * Battle
 * ====================================================================== */

static void addMove(BattleCommand* command, s32* count, BattleWeapon* weapon) {
    command->weapon[*count].index = -1;
    command->weapon[*count].itemId = 0;
    command->weapon[*count].weapon = weapon;
    command->weapon[*count].enabled = 0;
    command->weapon[*count].icon = weapon->icon;
    command->weapon[*count].name = msgSearch(weapon->name);
    (*count)++;
}

/* His battle menu (unit data tag 1): Lit Fuse and Short Fuse, and Big Bang from Super (as the party menu) */
static void makeMenu(BattleCommand* command, s32* count) {
    addMove(command, count, &sLitFuse);
    addMove(command, count, &sShortFuse);
    if (pouchGetPtr()->partyData[SLOT].attackLevel >= 1) {
        addMove(command, count, &sBigBang);
    }
}

/* in: a unit: out: 1 if it is a lit Hissguard Lit Fuse sets off on the spot */
static USER_FUNC(jerry_lit_guard) {
    BattleUnit* u = BattleGetUnitPtr(_battleWorkPointer, evtGetValue(event, event->args[0]));
    (void)isFirstCall;
    evtSetValue(event, event->args[1], u != NULL ? portSlC2LitGuard(u) : 0);
    return EVT_RETURN_DONE;
}

/* After a blast: thrown off the top of the screen, he falls back to his
 * place; A as he lands for a Stylish bounce (as Bobbery's) */
static EVT_BEGIN(jerry_blown_home)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("J_1A"))
    BEGIN_SIBLING_EVENT
        WAIT_FRAMES(30)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("J_1B"))
    END_SIBLING_EVENT
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.4f))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL_CHILD(portSlFriendFaceTo)
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 90, -1)
    END_SIBLING_EVENT
    WAIT_FRAMES(60)
    DELETE_EVENT(LW(15))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(5), LW(6), LW(7))
    CALL(btlevtcmd_GetStageSize, EVT_NULLPTR, LW(8), EVT_NULLPTR)
    ADD(LW(6), LW(8))
    DIVIDE(LW(6), 2)
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(5), LW(6), LW(7))
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.25f))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 30, -1)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF) /* (down at his place: to the foes for the bounce) */
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.7f))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 16, -1)
    END_SIBLING_EVENT
    CALL(btlevtcmd_ACRStart, BTL_UNIT_SELF, 0, 15, 15, 15)
    CALL(btlevtcmd_ACRGetResult, LW(6), LW(7))
    CALL(btlevtcmd_WaitEventEnd, LW(15))
    IF_INT_GREATER_OR_EQUAL(LW(6), 2)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("Y_1"))
        CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(0))
        CALL(btlevtcmd_AudienceDeclareAcrobatResult, LW(0), 1, 0, 0, 0)
        /* (his hops for joy are the clip's own: no squash of the unit) */
        WAIT_FRAMES(42)
    ELSE
        /* bowled over by the landing and back up onto his feet (his own clips) */
        CALL(evt_audience_acrobat_notry)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("D_3"))
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BTL_THUNDERS_DOWN1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        WAIT_FRAMES(24)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("D_4"))
        WAIT_FRAMES(24)
    END_IF
    RETURN
EVT_END()

/* Lit Fuse (Bobbery's Bomb's choreography, his own sounds): he rears back
 * with the fuse lit while the meter fills (hold A, let go as it lights), walks
 * up to the foe with it fizzing, swells, and goes off on it; the blast throws
 * him up and he falls back to his place. Explosive: a spiky foe is hit safely. */
static EVT_BEGIN(jerry_lit_fuse)
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 20, FLOAT(0.0f), FLOAT(0.69921875f))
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
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 200)
    /* the fuse meter: hold A and let go as it lights */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-2)
        SET_VALUE(LW(1), 50)
        CASE_EQUAL(-1)
        SET_VALUE(LW(1), 32)
        CASE_EQUAL(0)
        SET_VALUE(LW(1), 26)
        CASE_EQUAL(1)
        SET_VALUE(LW(1), 20)
        CASE_DEFAULT
        SET_VALUE(LW(1), 12)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, 2, 100, LW(1), 0, 100, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 15)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 15, 1, 0)
    /* the fuse catches and he sets himself, lit and planted (L_1, Bobbery's Bomb: no wind-up, no throw) */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("L_1"))
    WAIT_FRAMES(22)
    CALL(evt_snd_sfxon, STRING("SFX_ENM_BOMB_SPARK1"), 0)
    /* the fuse catches: embers off it from here to the blast (the held pose isn't a still picture) */
    BEGIN_SIBLING_EVENT_GET_ID(LW(14))
        SET_VALUE(LW(8), 8)
        SET_VALUE(LW(9), 3)
        CALL_CHILD(jerry_fizz)
    END_SIBLING_EVENT
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        LOOP(0)
            CALL(btlevtcmd_AcGetOutputParam, 0, LW(1))
            IF_INT_NOT_EQUAL(LW(1), 0)
                BREAK_LOOP
            END_IF
            WAIT_FRAMES(1)
        END_LOOP
    END_SIBLING_EVENT
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_WaitEventEnd, LW(15))
    CALL(btlevtcmd_ResultAC)
    /* off he goes, fuse fizzing, up to the foe (a spiky one that hurts first: the move still lands) */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING(JP_LWALK))
    CALL(evt_snd_sfxon, STRING("SFX_ENM_BOMB_WAIT1"), LW(13))
    /* (he stops at the foe's face, Bobbery's spot: from GetHitPos he walked half into it) */
    CALL(jerry_bomb_hit_pos, BTL_UNIT_SELF, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetStatusMg, BTL_UNIT_SELF, LW(6))
    MULTIPLY_FLOAT(LW(6), 20)
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), LW(6))
    CALL(btlevtcmd_TransStageFloorPosition, LW(0), LW(1), LW(2))
    ADD(LW(2), 5)
    CALL(btlevtcmd_SetMoveSoundDataWork, BTL_UNIT_SELF, STRING("SFX_ENM_BOMB_MOVE1"), 0, 0, -1, -1, 0, 0)
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 90, -2, 1)
    /* there: he swells, shaking, the camera in close; the fuse spits faster as it runs out */
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 300)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING(JP_SWELL))
    DELETE_EVENT(LW(14))
    BEGIN_SIBLING_EVENT_GET_ID(LW(14))
        SET_VALUE(LW(8), 4)
        SET_VALUE(LW(9), 4)
        CALL_CHILD(jerry_fizz)
    END_SIBLING_EVENT
    WAIT_FRAMES(40)
    DELETE_EVENT(LW(14))
    CALL(evt_snd_sfxoff, LW(13))
    /* the blast: his own (the enemy Bob-omb's burst, bigger on a good command) */
    CALL(evt_snd_sfxon, STRING("SFX_ENM_BOMB_ATTACK2"), 0)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, BTL_UNIT_SELF, LW(6))
    DIVIDE(LW(6), 2)
    ADD(LW(1), LW(6))
    CALL(btlevtcmd_GetResultAC, LW(6))
    IF_BITS_SET(LW(6), 2)
        CALL(evt_eff64, STRING(""), STRING("bomb_n64"), 1, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    ELSE
        CALL(evt_eff64, STRING(""), STRING("bomb_n64"), 0, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    END_IF
    CALL(evt_btl_camera_shake_h, 0, 4, 0, 10, 13)
    CALL(btlevtcmd_StageDispellFog)
    CALL(jerry_lit_guard, LW(3), LW(9))
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), 256, LW(5))
    IF_INT_NOT_EQUAL(LW(5), 1)
        IF_INT_EQUAL(LW(5), 3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
        END_IF
        IF_INT_EQUAL(LW(5), 6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
        END_IF
        IF_INT_EQUAL(LW(5), 2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
        END_IF
        GOTO(90)
    END_IF
    CALL(btlevtcmd_GetResultAC, LW(6))
    IF_BITS_SET(LW(6), 2)
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    ELSE
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    LABEL(90)
    CALL(btlevtcmd_StopAC)
    /* thrown up by his own blast, he comes down at his place (A as he lands: a Stylish bounce) */
    CALL_CHILD(jerry_blown_home)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Big Bang: he winds himself up (faster as the gauge nears full) while it is mashed, and bursts
 * where he stands: every foe is caught in it. */
static EVT_BEGIN(jerry_big_bang)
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
    /* to the middle of the stage, in front of the foes */
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    SET_VALUE(LW(0), 0)
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2A"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 200)
    /* mash A to fill the blast gauge */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-2)
        SET_VALUE(LW(0), 300)
        SET_VALUE(LW(1), 20)
        SET_VALUE(LW(2), 20)
        CASE_EQUAL(-1)
        SET_VALUE(LW(0), 255)
        SET_VALUE(LW(1), 17)
        SET_VALUE(LW(2), 23)
        CASE_EQUAL(0)
        SET_VALUE(LW(0), 225)
        SET_VALUE(LW(1), 16)
        SET_VALUE(LW(2), 24)
        CASE_DEFAULT
        SET_VALUE(LW(0), 180)
        SET_VALUE(LW(1), 14)
        SET_VALUE(LW(2), 28)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, 1, LW(0), 178, LW(1), LW(2), 15, 46, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetGaugeParam, 45, 75, 100, 100)
    CALL(btlevtcmd_AcSetFlag, 64)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 6, 1, 0)
    WAIT_FRAMES(22)
    CALL(evt_snd_sfxon, STRING("SFX_BTL_THUNDERS_ATTACK2"), LW(13))
    /* he winds himself up hard while the gauge fills (A_2A: his key cranking round, a stamp each half turn, the
       fuse spitting), the fizz climbing in pitch as it fills (Bobbery's Bob-ombast climb), embers off the fuse; his
       own clip only: no swell or wobble of the unit */
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        SET_VALUE(LW(7), 0)
        SET_VALUE(LW(8), 0)
        LOOP(0)
            CALL(btlevtcmd_AcGetOutputParam, 1, LW(0))
            /* nearly full: the second stage (A_2C: cranking twice as fast, stamping on every quarter turn), once */
            IF_INT_EQUAL(LW(8), 0)
                IF_INT_GREATER_OR_EQUAL(LW(0), 70)
                    SET_VALUE(LW(8), 1)
                    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2C"))
                END_IF
            END_IF
            MULTIPLY(LW(0), 40)
            CALL(evt_snd_sfx_pit, LW(13), LW(0))
            ADD(LW(7), 1)
            SET_VALUE(LW(0), LW(7))
            MODULO(LW(0), 5)
            IF_INT_EQUAL(LW(0), 0)
                CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
                CALL(btlevtcmd_GetHeight, BTL_UNIT_SELF, LW(6))
                ADD(LW(1), LW(6))
                CALL(jerry_embers, LW(0), LW(1), LW(2), 4, FLOAT(10.0f))
            END_IF
            WAIT_FRAMES(1)
        END_LOOP
    END_SIBLING_EVENT
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    DELETE_EVENT(LW(15))
    CALL(evt_snd_sfxoff, LW(13))
    /* the burst: he crouches to spring (A_2B) and goes off */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2B"))
    WAIT_FRAMES(4)
    CALL(evt_snd_sfxon, STRING("SFX_BTL_THUNDERS_ATTACK4"), 0)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetResultAC, LW(6))
    IF_BITS_SET(LW(6), 2)
        CALL(evt_eff, STRING(""), STRING("sandars"), 3, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    ELSE
        CALL(evt_eff, STRING(""), STRING("sandars"), 4, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    END_IF
    CALL(btlevtcmd_StageDispellFog)
    CALL(evt_btl_camera_shake_h, 0, 10, 0, 20, 13)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    /* every foe in turn */
    LABEL(10)
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(6))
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
        GOTO(50)
    END_IF
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    ELSE
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    LABEL(50)
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    IF_INT_NOT_EQUAL(LW(3), -1)
        GOTO(10)
    END_IF
    CALL(btlevtcmd_StopAC)
    CALL_CHILD(jerry_blown_home)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Short Fuse: hunkered down, he winds himself up with his key (rotate the
 * stick until the fuse catches), springs up charged and passes it to Luigi:
 * his next attack does more (a charge) */
static EVT_BEGIN(jerry_short_fuse)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 300)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3A"))
    /* rotate the stick: the game's stick-rotate command */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-1)
        SET_VALUE(LW(1), 3)
        CASE_EQUAL(0)
        SET_VALUE(LW(1), 4)
        CASE_DEFAULT
        SET_VALUE(LW(1), 5)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, 8, 150, 0, LW(1), 3, 5, 120, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 9, 1, 0)
    WAIT_FRAMES(22)
    CALL(evt_snd_sfxon, STRING("SFX_BTL_THUNDERS_ATTACK2"), LW(13))
    CALL(btlevtcmd_StartAC, 1)
    /* each turn of the key, a spark off his fuse: the command shows no count of its own */
    BEGIN_SIBLING_EVENT
        SET_VALUE(LW(8), 1)
        LOOP(0)
            CALL(btlevtcmd_GetResultAC, LW(6))
            IF_BITS_CLEAR(LW(6), 1)
                BREAK_LOOP
            END_IF
            CALL(btlevtcmd_AcGetOutputParam, 0, LW(7))
            IF_INT_GREATER(LW(7), LW(8))
                SET_VALUE(LW(8), LW(7))
                /* (embers off the fuse, not the colored stars: a fuse catching, not a reward) */
                CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
                CALL(btlevtcmd_GetHeight, BTL_UNIT_SELF, LW(9))
                ADD(LW(1), LW(9))
                CALL(jerry_embers, LW(0), LW(1), LW(2), 6, FLOAT(10.0f))
                CALL(evt_snd_sfxon, STRING("SFX_ENM_BOMB_SPARK1"), 0)
            END_IF
            WAIT_FRAMES(1)
        END_LOOP
    END_SIBLING_EVENT
    CALL(btlevtcmd_ResultAC)
    CALL(evt_snd_sfxoff, LW(13))
    CALL(btlevtcmd_StopAC)
    /* he springs up, charged */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3B"))
    CALL(evt_snd_sfxon, STRING("SFX_BTL_THUNDERS_ATTACK3"), 0)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    ADD(LW(1), 20)
    CALL(evt_eff, 0, STRING("sandars"), 5, LW(0), LW(1), LW(2), 60, 0, 0, 0, 0, 0, 0, 0)
    WAIT_FRAMES(20)
    /* and hops over to Luigi to hand the spark on (the charge lands as he lands beside him), then hops back: the
       charge reads as his, not as something that happens to Luigi on its own */
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(9), LW(10), LW(11))
    IF_INT_GREATER(LW(9), LW(0))
        ADD(LW(0), 26)
    ELSE
        SUBTRACT(LW(0), 26)
    END_IF
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.7f))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("J_1A"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    BEGIN_SIBLING_EVENT
        WAIT_FRAMES(8)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("J_1B"))
    END_SIBLING_EVENT
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 16, -1)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("S_1"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_LANDING1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, BTL_UNIT_SELF, LW(9))
    ADD(LW(1), LW(9))
    CALL(jerry_embers, LW(0), LW(1), LW(2), 10, FLOAT(16.0f))
    CALL(evt_snd_sfxon, STRING("SFX_ENM_BOMB_SPARK1"), 0)
    CALL(btlevtcmd_GetResultAC, LW(6))
    IF_BITS_SET(LW(6), 2)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    ELSE
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), PTR(&sShortFuse), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    WAIT_FRAMES(24)
    /* back to his place */
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL_CHILD(portSlFriendFaceTo)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("J_1A"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    BEGIN_SIBLING_EVENT
        WAIT_FRAMES(8)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("J_1B"))
    END_SIBLING_EVENT
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 16, -1)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_LANDING1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    WAIT_FRAMES(10)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* His field first strike (the Blast caught a foe): he runs in, fuse lit, and goes off on it */
static EVT_BEGIN(jerry_first_attack)
    CALL(btlevtcmd_GetFirstAttackTarget, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    SET_VALUE(LW(12), PTR(&sFirst))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 200)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 250)
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    WAIT_FRAMES(40)
    /* in on his lit walk (L_1 is a standing pose: it slid him across the stage), fuse spitting, to the foe's face */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING(JP_LWALK))
    BEGIN_SIBLING_EVENT_GET_ID(LW(14))
        SET_VALUE(LW(8), 6)
        SET_VALUE(LW(9), 3)
        CALL_CHILD(jerry_fizz)
    END_SIBLING_EVENT
    CALL(jerry_bomb_hit_pos, BTL_UNIT_SELF, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetStatusMg, BTL_UNIT_SELF, LW(6))
    MULTIPLY_FLOAT(LW(6), 20)
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), LW(6))
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))
    CALL(btlevtcmd_SetMoveSoundDataWork, BTL_UNIT_SELF, STRING("SFX_ENM_BOMB_MOVE1"), 0, 0, -1, -1, 0, 0)
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), 0, LW(2), 0, -2, 1)
    /* there: the last of his fuse (A_3: he sets his feet, draws himself up and the fuse burns down) */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING(JP_SWELL))
    WAIT_FRAMES(40)
    DELETE_EVENT(LW(14))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2B"))
    WAIT_FRAMES(4)
    CALL(evt_snd_sfxon, STRING("SFX_BTL_THUNDERS_ATTACK3"), 0)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    ADD(LW(1), 12)
    CALL(evt_eff64, STRING(""), STRING("bomb_n64"), 1, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    CALL(evt_btl_camera_shake_h, 0, 5, 0, 10, 13)
    CALL(btlevtcmd_StageDispellFog)
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL_CHILD(jerry_blown_home)
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

static EVT_BEGIN(jerry_wait)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

static EVT_BEGIN(jerry_damage)
    CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)
    SET_VALUE(LW(10), -2)
    SET_VALUE(LW(11), 1)
    CALL_CHILD(btldefaultevt_Damage)
    RETURN
EVT_END()

static EVT_BEGIN(jerry_attack)
    RETURN
EVT_END()

/* he marches in, fuse fizzing, to his place */
static EVT_BEGIN(jerry_entry)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 250)
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    WAIT_FRAMES(40)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL(btlevtcmd_SetMoveSoundDataWork, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_SUBMOVE1L"), STRING("SFX_PARTY_BATTLE_SUBMOVE1R"), 0, 9, 9, 0, 0)
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 0)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

static EVT_BEGIN(jerry_init)
    CALL(btlevtcmd_SetEventWait, BTL_UNIT_SELF, PTR(jerry_wait))
    CALL(btlevtcmd_SetEventAttack, BTL_UNIT_SELF, PTR(jerry_attack))
    CALL(btlevtcmd_SetEventDamage, BTL_UNIT_SELF, PTR(jerry_damage))
    CALL(btlevtcmd_SetEventConfusion, BTL_UNIT_SELF, PTR(btldefaultevt_Confuse))
    CALL(btlevtcmd_SetWalkSound, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_MOVE1L"), STRING("SFX_PARTY_BATTLE_MOVE1R"), 0, 18, 18)
    CALL(btlevtcmd_SetRunSound, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_MOVE1L"), STRING("SFX_PARTY_BATTLE_MOVE1R"), 0, 9, 9)
    CALL(btlevtcmd_SetJumpSound, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_JUMP1"), STRING("SFX_PARTY_BATTLE_LANDING1"))
    CALL(btlevtcmd_SetEventEntry, BTL_UNIT_SELF, PTR(jerry_entry))
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

static EVT_BEGIN(jerry_win)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("Y_1"))
    WAIT_FRAMES(48)
    RETURN
EVT_END()

/* his Appeal: a salute with a fuse spark (his own pose; the host's kiss is Goombella's) */
static EVT_BEGIN(jerry_appeal)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING(JP_APPEAL))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_snd_sfxon_3d, STRING("SFX_MARIO_APPEAL1"), LW(0), LW(1), LW(2), 0)
    /* a salute with a spit of embers off his fuse */
    CALL(btlevtcmd_GetHeight, BTL_UNIT_SELF, LW(3))
    ADD(LW(1), LW(3))
    CALL(jerry_embers, LW(0), LW(1), LW(2), 8, FLOAT(12.0f))
    CALL(evt_snd_sfxon, STRING("SFX_ENM_BOMB_SPARK1"), 0)
    CALL(btlevtcmd_AnimeWaitPlayComplete, BTL_UNIT_SELF, 1)
    CALL(btlevtcmd_AudienceAppeal, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

static void makeWeapons(void) {
    const short rank = pouchGetPtr()->partyData[SLOT].attackLevel;
    /* Lit Fuse: 0 FP, one foe (ground or air), explosive: 2/3 (Super and Ultra 3/4) */
    sLitFuse = partyWeapon_SandersNormalAttack;
    sLitFuse.name = "sl_je_lit";
    sLitFuse.description = "sl_je_lit_h";
    sLitFuse.acHelpMsg = "sl_je_lit_ac";
    sLitFuse.baseFpCost = 0;
    sLitFuse.hpDamageWork[0] = 2, sLitFuse.hpDamageWork[1] = 3;
    sLitFuse.hpDamageWork[2] = 3, sLitFuse.hpDamageWork[3] = 4;
    sLitFuse.hpDamageWork[4] = 3, sLitFuse.hpDamageWork[5] = 4;
    sLitFuse.targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE;
    sLitFuse.special |= SPECIAL_UNGUARDABLE;
    /* a bomb flips what a stomp can't touch: a Buzzy, a Spike Top (their defense 4 took it to 0, for ever) */
    sLitFuse.special |= SPECIAL_FLIPS_SHELLED | SPECIAL_FLIPS_BOMB_FLIPPABLE;
    sLitFuse.attackEvtScript = jerry_lit_fuse;
    /* Big Bang: 4 FP, every foe: 3/4 (Ultra 4/5) */
    sBigBang = partyWeapon_SandersSuperBombAttack;
    sBigBang.special |= SPECIAL_FLIPS_SHELLED | SPECIAL_FLIPS_BOMB_FLIPPABLE;
    sBigBang.name = "sl_je_bang";
    sBigBang.description = "sl_je_bang_h";
    sBigBang.acHelpMsg = "sl_je_bang_ac";
    sBigBang.baseFpCost = 4;
    sBigBang.hpDamageFn = weaponGetPowerFromPartyAttackLv;
    memset(sBigBang.hpDamageWork, 0, sizeof(sBigBang.hpDamageWork));
    sBigBang.hpDamageWork[0] = 3, sBigBang.hpDamageWork[1] = 4;
    sBigBang.hpDamageWork[2] = 3, sBigBang.hpDamageWork[3] = 4;
    sBigBang.hpDamageWork[4] = 4, sBigBang.hpDamageWork[5] = 5;
    sBigBang.attackEvtScript = jerry_big_bang;
    /* Short Fuse: 2 FP, Luigi only: a charge of 3 (Ultra 4), the command or not */
    memset(&sShortFuse, 0, sizeof(sShortFuse));
    sShortFuse.name = "sl_je_short";
    sShortFuse.icon = partyWeapon_SandersNormalAttack.icon;
    sShortFuse.description = "sl_je_short_h";
    sShortFuse.acHelpMsg = "sl_je_short_ac";
    sShortFuse.baseAccuracy = 100;
    sShortFuse.baseFpCost = 2;
    sShortFuse.reserved_14 = 1.0f;
    sShortFuse.stylishCommandMultiplier = 1;
    sShortFuse.reserved_19 = 1;
    sShortFuse.bingoSlotChance = 100;
    sShortFuse.reserved_1B = 50;
    sShortFuse.targetClassFlags = TARGET_CLASS_ONLY_MARIO | TARGET_CLASS_NO_OPPOSING_ALLIANCE | TARGET_CLASS_NO_SELF |
                                  TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE;
    /* (on his own side, as Shell Shield: without it the Mario-only target is looked for among the foes, battle_detect.c,
       and found nowhere: the row greyed out, never usable) */
    sShortFuse.targetPropertyFlags = TARGET_PROP_START_OWN_SIDE;
    sShortFuse.acLevel = 3;
    sShortFuse.reserved_6F = 2;
    sShortFuse.special = SPECIAL_UNGUARDABLE;
    sShortFuse.counterResistFlags = COUNTER_RESIST_ALL;
    sShortFuse.chargeStrength = rank >= 2 ? 4 : 3;
    sShortFuse.attackEvtScript = jerry_short_fuse;
    /* the field first strike */
    sFirst = partyWeapon_SandersFirstAttack;
    sFirst.hpDamageWork[0] = sFirst.hpDamageWork[1] = 3;
    sFirst.hpDamageWork[2] = sFirst.hpDamageWork[3] = 4;
    sFirst.hpDamageWork[4] = sFirst.hpDamageWork[5] = 4;
}

static BattleUnitKind* jerryUnit(void) {
    const BattleDataEntry* d;
    int n = 0;
    makeWeapons();
    sParts[0] = unitdata_Party_Sanders.parts[0];
    sParts[0].partName = "sl_name_jerry";
    sParts[0].modelName = "c_lp_bom";
    sParts[0].poseTable = kBattlePoses;
    for (d = unitdata_Party_Sanders.dataTable; d != NULL && d->tag != 0 && n < 15; d++) {
        sData[n] = *d;
        if (d->tag == 1) {
            sData[n].data = (void*)makeMenu;
        } else if (d->tag == 5) {
            sData[n].data = jerry_appeal;
        } else if (d->tag == 64) {
            sData[n].data = jerry_win;
        } else if (d->tag == 6) {
            sData[n].data = portSlFriendAudienceAttack; /* (his appeal there never hit the member: a softlock) */
        }
        n++;
    }
    sData[n].tag = 0;
    sData[n].data = NULL;
    sKind = unitdata_Party_Sanders;
    sKind.name = "sl_name_jerry";
    sKind.maxHp = 10;
    sKind.parts = sParts;
    sKind.initEventCode = jerry_init;
    sKind.dataTable = sData;
    return &sKind;
}

/* While he's in the slot, the field first strike Bobbery's slot gives is his */
static EvtWord* sFirstWas;
static void swapped(int on) {
    if (on) {
        makeWeapons();
        if (sFirstWas == NULL) {
            sFirstWas = partyWeapon_SandersFirstAttack.attackEvtScript;
        }
        partyWeapon_SandersFirstAttack.attackEvtScript = jerry_first_attack;
    } else if (sFirstWas != NULL) {
        partyWeapon_SandersFirstAttack.attackEvtScript = sFirstWas;
        sFirstWas = NULL;
    }
}

/* ======================================================================
 * Field: Blast
 * ====================================================================== */

/* Luigi carries and throws him, as Mario does Bobbery (party_bomhei.c): Jerry hops up onto Luigi's
 * raised hands (Luigi's lift, M_U_2), the fuse is lit up there and Luigi can walk with him held over his head (the
 * carry walk, M_W_7) while the button is held; let go, Luigi throws (M_C_1) and Jerry flies in an arc to the spot
 * ahead (short of a bomb wall or rock there), lands fizzing, swells and goes off where he landed. Luigi's side runs
 * on the game's own carry states (party->work.bomhei.state: 10 the lift, 20-21 carrying, 30-36 the throw, 100 free),
 * which the game's key and menu checks already read for this slot (mario_bomhei_keychk, mario_bomhei_keychk2). */
enum { JB_OFF, JB_HOP, JB_HELD, JB_FLY, JB_LIT, JB_GONE };

#define JB_HOLD_UP 44.0f   /* on Luigi's raised hands (Bobbery sits 36 up on Mario's: Luigi is taller) */
#define JB_FLY_FRAMES 22   /* the throw's flight */
#define JB_FLY_ARC 26.0f   /* how high the arc goes over the straight line */
#define JB_LAND_FUSE 90    /* the fuse left once he lands (1.5 s) */
#define JB_HOLD_MAX 300    /* held this long (5 s), Luigi throws him anyway */

extern s32 m_w_7_sync[];

static struct {
    int state;   /* JB_* */
    int frames;  /* left of the current step (the hop, the flight, the fuse, the burst) */
    int step;    /* the hop's two parts: 0 up to Luigi's back, 1 the jump up */
    s32 fizz;    /* the fizz's sound */
    int hits;    /* what the blast reached */
    int status;  /* bomheiGetStatus's answer for the scripts until the next frame (1: the blast's frame) */
    int swelled; /* the last stretch of the fuse: he swells */
    int carried; /* Luigi's carry flag is ours to drop */
    Vec lit;     /* where he landed (the blast reaches from there) */
    Vec from;    /* the throw's start (over Luigi's head) */
    Vec to;      /* where he lands */
    float vy;    /* the hop's rise */
    int held;    /* Bobbery hasn't joined: his blast opens no bomb wall (sec. 1.3a; portSlHostJobGo) */
} sBlast;

static BOOL floorFilter(HitCheckQuery* q, HitEntry* e) {
    (void)q;
    return (e->attributes & (HIT_ATTR_MOBJ | HIT_ATTR_DEEP_WATER)) == 0;
}

/* 1 and the floor's height (*fy) if there is solid floor at x, z within a step of height y */
static int floorAt(float x, float y, float z, float* fy) {
    f32 hx, hy, hz, nx, ny, nz, dist = 60.0f;
    if (hitCheckFilter(floorFilter, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, y + 30.0f, z, 0.0f, -1.0f, 0.0f) == NULL) {
        return 0;
    }
    if (fabsf(hy - y) >= 12.0f) {
        return 0;
    }
    *fy = hy;
    return 1;
}

/* a pose change that holds (the pose lock is on while he's carried and the fuse burns) */
static void setPose(PartyEntry* party, const char* pose) {
    party->flags2 &= ~PARTY_DISP_FLAG_POSE_LOCK;
    partyChgPose(party, pose);
    party->flags2 |= PARTY_DISP_FLAG_POSE_LOCK;
}

/* the way Luigi faces: 1 right, -1 left (directionView, 90 right and 270 left; displayDirection is the paper's
   turn, not a heading) */
static float aheadOf(const MarioWork* m) {
    return sinf(m->directionView * 3.14159265f / 180.0f) >= 0.0f ? 1.0f : -1.0f;
}

/* over Luigi's head, as Bobbery sits in the same carry (bomheiSetHoldPos: 36 up, bobbing with the carry walk, 6
   behind along his facing), facing his way */
static void holdPos(PartyEntry* party) {
    MarioWork* m = marioGetPtr();
    float h = JB_HOLD_UP;
    if (strcmp(m->animName, "M_W_7") == 0) {
        h += m_w_7_sync[party->work.bomhei.syncFrame % 40] / 4.0f;
    }
    party->position.x = m->position.x;
    party->position.y = m->position.y + h;
    party->position.z = m->position.z;
    movePos(&party->position.x, &party->position.z, -6.0f, toMovedirSimple(m->displayDirectionTarget));
    party->position.z += 2.0f;
    party->displayDirectionTarget = m->displayDirectionTarget;
    party->displayDirection = m->displayDirection;
}

static BOOL anyFilter(HitCheckQuery* q, HitEntry* e) {
    (void)q;
    (void)e;
    return TRUE;
}

/* where the throw lands him: toward a bomb wall or rock within 150 that isn't behind Luigi (in depth too: a wall up
 * the screen from him), short of it (22 from its middle, and 16 before a face in the way: never into the wall), else
 * up to 60 on along the way Luigi faces, the first spot with a floor under it; with none, a step ahead */
static void landingSpot(Vec* out) {
    MarioWork* m = marioGetPtr();
    const float ahead = aheadOf(m);
    static const float kAhead[] = {60.0f, 46.0f, 32.0f, 20.0f};
    float at[3], fy;
    int i;
    if (portHostTargetNear(3, (const float[3]){m->position.x, m->position.y, m->position.z}, 150.0f, at)) {
        const float dx = at[0] - m->position.x, dz = at[2] - m->position.z;
        const float dist = hypotf(dx, dz);
        if (dist > 1.0f && (dx * ahead > 0.0f || fabsf(dz) > fabsf(dx))) {
            const float ux = dx / dist, uz = dz / dist;
            f32 hx, hy, hz, nx, ny, nz, face = dist;
            float d = dist - 22.0f;
            if (hitCheckFilter(anyFilter, &hx, &hy, &hz, &face, &nx, &ny, &nz, m->position.x, m->position.y + 12.0f,
                               m->position.z, ux, 0.0f, uz) != NULL &&
                face - 16.0f < d) {
                d = face - 16.0f;
            }
            d = d < 14.0f ? 14.0f : d > 100.0f ? 100.0f : d;
            for (i = 0; i < 3; i++, d -= 6.0f) {
                const float x = m->position.x + ux * d, z = m->position.z + uz * d;
                if (d >= 8.0f && floorAt(x, m->position.y, z, &fy)) {
                    out->x = x, out->y = fy, out->z = z;
                    return;
                }
            }
        }
    }
    for (i = 0; i < 4; i++) {
        const float x = m->position.x + ahead * kAhead[i];
        if (floorAt(x, m->position.y, m->position.z, &fy)) {
            out->x = x, out->y = fy, out->z = m->position.z;
            return;
        }
    }
    out->x = m->position.x + ahead * 14.0f, out->y = m->position.y, out->z = m->position.z;
}

/* Luigi's side of the carry: the game's own (party_bomhei.c mario_controll) on his poses */
static void luigiCarry(PartyEntry* party) {
    MarioWork* m = marioGetPtr();
    switch (party->work.bomhei.state) {
        case 10:
            marioAdjustMoveDir();
            marioChgPose("M_U_2");
            m->flags |= MARIO_FLAG_IS_CARRYING_BOBBERY;
            sBlast.carried = 1;
            party->work.bomhei.state = 101;
            break;
        case 20:
            m->flags |= MARIO_FLAG_IS_CARRYING_BOBBERY;
            party->work.bomhei.state = 21;
            break;
        case 21:
            if (strcmp(m->animName, "M_W_7") == 0) {
                animPoseSetLocalTime(m->paperAnimGroupId[marioAnimeId()], party->work.bomhei.syncFrame);
                if (++party->work.bomhei.syncFrame >= 40) {
                    party->work.bomhei.syncFrame = 0;
                }
            } else {
                party->work.bomhei.syncFrame = 0;
            }
            break;
        case 30:
            marioChgMot(MARIO_MOTION_STAY);
            party->work.bomhei.state = 31;
            break;
        case 31:
            marioChgPose("M_C_1");
            m->flags &= ~MARIO_FLAG_IS_CARRYING_BOBBERY;
            sBlast.carried = 0;
            party->work.bomhei.timer = 50;
            party->work.bomhei.state = 32;
            break;
        case 32:
            if (--party->work.bomhei.timer <= 0) {
                party->work.bomhei.state = 36;
                party->work.bomhei.timer = 10;
            }
            break;
        case 36:
            animPoseSetLocalTime(m->paperAnimGroupId[marioAnimeId()], party->work.bomhei.timer);
            if (--party->work.bomhei.timer < 0) {
                marioChgMot(MARIO_MOTION_STAY);
                party->work.bomhei.state = 100;
            }
            break;
    }
}

static PartyEntry* sParty; /* the entry his ability was used on */
static PartyEntry* jerryEntry(void) {
    if (sParty == NULL || !(sParty->flags & 1)) {
        return NULL;
    }
    return sParty->currentMemberId == SLOT ? sParty : NULL;
}

/* Luigi too close: thrown back, unhurt */
static EVT_BEGIN(blast_thrown)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_mario_set_pose, STRING("M_D_2"))
    CALL(evt_mario_get_pos, 0, LW(0), LW(1), LW(2))
    ADD(LW(0), LW(3))
    CALL(evt_mario_jump_pos, LW(0), LW(1), LW(2), 400, 0, 30)
    CALL(evt_mario_set_pose, STRING("M_S_1"))
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

/* his own blast's shake (a Bob-omb's, short: the long one at a bomb rock stays the game's) */
static EVT_BEGIN(blast_shake)
    /* (Bobbery's short shake's strength, party_bomhei.c: 0.0146; 1.0 threw the camera across the room for 12 frames) */
    CALL(evt_cam_shake, 4, FLOAT(0.0146484375f), FLOAT(0.0146484375f), 200)
    RETURN
EVT_END()

/* Jerry's own blast, never Bobbery's (0x93B, effSandarsEntry): the enemy Bob-omb's burst (SFX_ENM_BOMB_ATTACK2,
   btl_e_bomb_att1), the game's bomb burst (effBombEntry: rays and confetti) a size up, grey smoke rising (effKemuTest
   19) and the last of his fuse's embers thrown off the top */
static void jerryBlastFx(PartyEntry* party) {
    float x = party->position.x, y = party->position.y, z = party->position.z;
    float h = party->height > 0.0f ? party->height : 30.0f;
    psndSFXOn_3D("SFX_ENM_BOMB_ATTACK2", &party->position);
    psndSFXOn_3D("SFX_ENM_BOMB_SPARK1", &party->position);
    effBombEntry(0, x, y + h * 0.5f, z, 1.6f);
    effKemuTestDrawCam(effKemuTestEntry(19, x, y + h * 0.3f, z, 1.4f), party->camId); /* grey smoke rising */
    embers(x, y + h, z, 12, 24.0f);
    evtEntryType(blast_shake, 0, 0, 0);
}

/* the first Blast ever: the room's own line, if it wants one (ch02's tutorial) */
__attribute__((weak)) void portSlC2BlastDone(int hits) {
    (void)hits;
}

static void goOff(PartyEntry* party) {
    MarioWork* m = marioGetPtr();
    int i;
    float dx, dz;
    if (sBlast.fizz >= 0) {
        psndSFXOff(sBlast.fizz);
        sBlast.fizz = -1;
    }
    /* blown up by his own blast (Bobbery's: off the top of the screen, then he drops back by Luigi); F_1 here was
       the landing squash, so he swelled and went flat in the middle of the burst */
    setPose(party, "J_1A");
    /* the slot's blast where he stands (party_bomhei.c) for what gives way, a bomb rock or a bomb wall in reach as
       the story needs, with Bobbery's look and sound left out: his own instead */
    sBlast.hits = !sBlast.held && portHostBlast(party, 0) ? 1 : 0;
    jerryBlastFx(party);
    if (sBlast.held) {
        psndSFXOn("SFX_SYS_MENU_NG1"); /* (held: the wall stays, quietly) */
    } else {
        sBlast.status = 1; /* (the scripts asking Bobbery's state see the blast's frame: evt_party_get_status 3) */
    }
    fbatSandersBombTriggerOn(); /* the game's partner-bomb hit: a field foe caught is a first strike */
    for (i = 0; i < PORT_SL_POINTS; i++) {
        PortSlPoint* p = portSlPointGet(PORT_SL_ABILITY_BLAST, i);
        if (p == NULL || !p->on || p->used) {
            continue;
        }
        if (hypotf(party->position.x - p->x, party->position.z - p->z) <= p->radius + BLAST_REACH * 0.5f) {
            portSlPointRun(PORT_SL_ABILITY_BLAST, p);
            sBlast.hits++;
        }
    }
    dx = m->position.x - party->position.x;
    dz = m->position.z - party->position.z;
    if (hypotf(dx, dz) < 32.0f && fabsf(m->position.y - party->position.y) < 40.0f) {
        EventEntry* e = evtEntry(blast_thrown, 0, 0);
        if (e != NULL) {
            e->lwData[3] = dx >= 0.0f ? 50 : -50;
        }
    }
    printf("[superluigi] Jerry's Blast at %.0f %.0f %.0f: %d point(s)\n", party->position.x, party->position.y,
           party->position.z, sBlast.hits);
    fflush(stdout);
    sBlast.state = JB_GONE;
    sBlast.step = 0;
    sBlast.frames = 0;
}

/* his fuse spitting embers every few frames, and crackling every so often (faster as the fuse runs down) */
static void fuseSpark(PartyEntry* party, int every) {
    if ((sBlast.frames & 3) == 0) {
        embers(party->position.x, party->position.y + party->height, party->position.z, every <= 7 ? 4 : 3, 6.0f);
    }
    if ((sBlast.frames & every) == 0) {
        psndSFXOn_3D("SFX_ENM_BOMB_SPARK1", &party->position);
    }
}

/* everything let go: Luigi's carry flag, the fizz, the pose lock (a cancel, a battle, another room or partner) */
static void blastReset(PartyEntry* party, const char* why) {
    MarioWork* m = marioGetPtr();
    if (sBlast.fizz >= 0) {
        psndSFXOff(sBlast.fizz);
        sBlast.fizz = -1;
    }
    if (sBlast.carried && m != NULL) {
        m->flags &= ~MARIO_FLAG_IS_CARRYING_BOBBERY;
        if (m->currMotionId == MARIO_MOTION_STAY || m->currMotionId == MARIO_MOTION_WALK) {
            marioChgMot(MARIO_MOTION_STAY);
        }
    }
    sBlast.carried = 0;
    if (party != NULL) {
        party->flags2 &= ~(PARTY_DISP_FLAG_POSE_LOCK | PARTY_DISP_FLAG_DIR_LOCK);
        if (sBlast.state == JB_GONE && m != NULL) {
            party->position = m->position; /* (cut short up off the screen or on his way down: back by Luigi) */
        }
    }
    if (why != NULL) {
        printf("[superluigi] Jerry's fuse out (%s)\n", why);
        fflush(stdout);
    }
    sBlast.state = JB_OFF;
}

/* each frame (marioStMain): the scripts' blast frame seen once, and a use cut short by the game (a ride, a hurt, a
   battle, the party switched) let go */
static void blastFrame(void) {
    PartyEntry* party;
    sBlast.status = 0; /* (the blast's frame seen by one pass of the scripts) */
    if (sBlast.state == JB_OFF || gp == NULL) {
        return;
    }
    party = jerryEntry();
    if (party == NULL || gp->inBattle || !(party->flags & PARTY_FLAG_IS_BEING_USED)) {
        blastReset(party, party == NULL ? "the party switched" : gp->inBattle ? "a battle" : "the use was cut short");
    }
}

/* The slot's use function while Jerry is in it, each frame of the use: the hop up, the carry, the throw, the fuse
 * where he landed and the blast; then he's handed back to following */
static void jerryUse(PartyEntry* party) {
    MarioWork* m = marioGetPtr();
    sParty = party;
    if ((party->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) || sBlast.state == JB_OFF) {
        party->trigFlags &= ~PARTY_TRIG_FLAG_CHG_RUN_MODE;
        printf("[superluigi] Jerry hops up for Luigi to carry\n");
        fflush(stdout);
        memset(&party->work.bomhei, 0, sizeof(party->work.bomhei));
        party->work.bomhei.liftSfxId = party->work.bomhei.sfxId = party->work.bomhei.sfxId2 = -1;
        party->work.bomhei.state = 100;
        party->forceMoveFrames = 0; /* (no partyStop: its wait mode ends the use) */
        sBlast.state = JB_HOP;
        sBlast.step = 0;
        sBlast.frames = 4;
        sBlast.swelled = 0;
        sBlast.hits = 0;
        sBlast.fizz = -1;
        sBlast.held = !portSlHostJobGo(PORT_SL_FRIEND_JERRY, party);
        setPose(party, "R_1");
    }
    switch (sBlast.state) {
        case JB_HOP: {
            /* (party_bomhei.c's cases 0-2: 4 frames up to Luigi's back, then a 9-frame jump onto his hands) */
            Vec tgt = m->position;
            movePos(&tgt.x, &tgt.z, -6.0f, toMovedirSimple(m->displayDirectionTarget));
            if (sBlast.step == 0) {
                party->position.x += (tgt.x - party->position.x) / sBlast.frames;
                party->position.y += (tgt.y - party->position.y) / sBlast.frames;
                party->position.z += (tgt.z - party->position.z) / sBlast.frames;
                if (--sBlast.frames > 0) {
                    break;
                }
                sBlast.step = 1;
                sBlast.frames = 9;
                sBlast.vy = 7.5f;
                setPose(party, "J_1A");
                party->work.bomhei.state = 10; /* Luigi lifts his hands */
                psndSFXOn_3D("SFX_FLD_NPC_PARTY_JUMP1", &party->position);
                break;
            }
            party->position.x += (tgt.x - party->position.x) / sBlast.frames;
            party->position.z += (tgt.z + 2.0f - party->position.z) / sBlast.frames;
            party->position.y += sBlast.vy;
            sBlast.vy -= 0.8333333f;
            if (--sBlast.frames > 0) {
                break;
            }
            /* up: the fuse is lit (the enemy Bob-omb's spark, never Bobbery's fuse loop 0x93C) */
            party->flags2 |= PARTY_DISP_FLAG_DIR_LOCK;
            setPose(party, "L_1");
            holdPos(party);
            psndSFXOn_3D("SFX_ENM_BOMB_SPARK1", &party->position);
            embers(party->position.x, party->position.y + party->height, party->position.z, 8, 12.0f);
            printf("[superluigi] Jerry's fuse lit, over Luigi's head\n");
            fflush(stdout);
            party->work.bomhei.state = 20;
            sBlast.state = JB_HELD;
            sBlast.frames = 0;
            break;
        }
        case JB_HELD:
            holdPos(party);
            fuseSpark(party, 15);
            ++sBlast.frames;
            if (!(party->flags & PARTY_FLAG_IS_EVT_USE) && (marioKeyOffChk() || m->forceMoveTimer != 0)) {
                /* a scene took Luigi: Jerry hops down, unlit */
                blastReset(party, "a scene");
                party->flags &= ~PARTY_FLAG_IS_BEING_USED;
                partyChgRunMode(party, 2);
                partyChgMoveMode(party, 0);
                partyChgMot(party, 0);
                partyChgPoseId(party, 1);
                break;
            }
            if ((party->flags & PARTY_FLAG_IS_EVT_USE) || sBlast.frames >= JB_HOLD_MAX ||
                (m->hitobjStandOn != NULL && m->airTimer == 0 && !(m->buttonHold & PAD_BUTTON_X))) {
                /* let go: Luigi throws him */
                party->flags2 &= ~PARTY_DISP_FLAG_DIR_LOCK;
                landingSpot(&sBlast.to);
                sBlast.from = party->position;
                sBlast.state = JB_FLY;
                sBlast.frames = 0;
                setPose(party, "J_1B"); /* (in the air: feet reaching for the ground, not his planted stance) */
                party->work.bomhei.state = 30;
                psndSFXOn_3D((const char*)0x939, &m->position); /* the game's carry throw */
                printf("[superluigi] Luigi throws Jerry: from %.0f %.0f %.0f to %.0f %.0f %.0f\n", sBlast.from.x,
                       sBlast.from.y, sBlast.from.z, sBlast.to.x, sBlast.to.y, sBlast.to.z);
                fflush(stdout);
            }
            break;
        case JB_FLY: {
            const float t = (float)++sBlast.frames / JB_FLY_FRAMES;
            party->position.x = sBlast.from.x + (sBlast.to.x - sBlast.from.x) * t;
            party->position.z = sBlast.from.z + (sBlast.to.z - sBlast.from.z) * t;
            party->position.y = sBlast.from.y + (sBlast.to.y - sBlast.from.y) * t + JB_FLY_ARC * 4.0f * t * (1.0f - t);
            fuseSpark(party, 7);
            if (sBlast.frames < JB_FLY_FRAMES) {
                break;
            }
            /* down: he lands and stands fizzing where he came down */
            party->position = sBlast.to;
            sBlast.lit = sBlast.to;
            psndSFXOn_3D("SFX_FLD_NPC_PARTY_LANDING1", &party->position);
            setPose(party, "L_1");
            sBlast.state = JB_LIT;
            sBlast.frames = JB_LAND_FUSE;
            break;
        }
        case JB_LIT:
            party->position = sBlast.lit;
            if (!(party->flags & PARTY_FLAG_IS_EVT_USE) && (gp->buttonNew[0] & PAD_BUTTON_X) && sBlast.frames > 24) {
                sBlast.frames = 24; /* the button again: he goes off at once (as Bobbery's) */
            }
            /* the last stretch of the fuse: he swells (as Bobbery's, about to go) */
            if (!sBlast.swelled && sBlast.frames <= 40) {
                sBlast.swelled = 1;
                setPose(party, JP_SWELL);
            }
            fuseSpark(party, sBlast.frames < 50 ? 7 : 15);
            if (--sBlast.frames <= 0) {
                goOff(party);
            }
            break;
        case JB_GONE:
            /* (party_bomhei.c 70-82) up and off the top of the screen, a moment gone, down by Luigi from on high and a
               squash as he lands */
            if (sBlast.step == 0) {
                f32 sx, sy, sz;
                party->position.x = sBlast.lit.x, party->position.z = sBlast.lit.z;
                party->position.y += 8.0f;
                marioGetScreenPos(party->position, &sx, &sy, &sz);
                if (sy <= -300.0f || ++sBlast.frames >= 60) {
                    sBlast.step = 1;
                    sBlast.frames = 30;
                }
                break;
            }
            if (sBlast.step == 1) {
                if (--sBlast.frames > 0) {
                    break;
                }
                if (!partyGetAppearPos(party, &sBlast.to)) {
                    sBlast.to = m->position;
                }
                party->position = sBlast.to;
                party->position.y += 200.0f;
                sBlast.vy = 0.0f;
                setPose(party, "J_1B");
                sBlast.step = 2;
                break;
            }
            if (sBlast.step == 2) {
                sBlast.vy = sBlast.vy - 1.0f < -6.0f ? -6.0f : sBlast.vy - 1.0f;
                party->position.x = sBlast.to.x, party->position.z = sBlast.to.z;
                party->position.y += sBlast.vy;
                if (party->position.y > sBlast.to.y) {
                    break;
                }
                party->position.y = sBlast.to.y;
                setPose(party, "F_1");
                psndSFXOn_3D("SFX_FLD_NPC_PARTY_LANDING1", &party->position);
                sBlast.step = 3;
                sBlast.frames = 30;
                break;
            }
            party->position = sBlast.to;
            if (--sBlast.frames > 0) {
                break;
            }
            party->flags2 &= ~PARTY_DISP_FLAG_POSE_LOCK;
            partyChgPoseId(party, 1);
            sBlast.state = JB_OFF;
            party->work.bomhei.state = 100;
            party->flags &= ~PARTY_FLAG_IS_BEING_USED;
            partyChgRunMode(party, 2);
            partyChgMoveMode(party, 0);
            partyChgMot(party, 0);
            partyRun(party);
            portSlC2BlastDone(sBlast.hits);
            break;
    }
    if (party->flags & PARTY_FLAG_IS_BEING_USED) {
        luigiCarry(party);
    }
}

/* 1 while his fuse is lit or he's just gone off (the scenes wait for it) */
int portSlJerryBlasting(void) {
    return sBlast.state != 0;
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* his blast at a bomb wall or rock (portHostBlast: Bobbery's own check) is the host's job, unless it is held
   (Bobbery hasn't joined); his walk before the fuse is lit is his own (host_jobs.h portFieldHostJobRunning) */
static int jerryHostJob(const PartyEntry* party) {
    (void)party;
    return sBlast.state != 0 && !sBlast.held;
}

/* the scripts' Bobbery state (evt_party_get_status 3, party_bomhei.c bomheiGetStatus) while Jerry's fuse burns (2)
   and on his blast's frame (1), as for Bobbery's own: what a scripted bomb wall waits on */
static int blastStatusPre(u8* r) {
    if (portSlFriendInSlot(SLOT) == NULL || jerryEntry() == NULL || sBlast.held) {
        return 0;
    }
    if (sBlast.status != 0) {
        *r = (u8)sBlast.status;
        return 1;
    }
    if (sBlast.state >= JB_HELD && sBlast.state <= JB_LIT) {
        *r = 2;
        return 1;
    }
    return 0;
}

static void registerOnce(void) {
    static int done;
    if (!done) {
        done = 1;
        sBlast.fizz = -1;
        portModHostAddHook(1, kSlot_marioStMain, (void*)blastFrame);
        portModHostAddHook(0, kSlot_bomheiGetStatus, (void*)blastStatusPre);
    }
}

static void jerrySwapped(int on) {
    registerOnce();
    swapped(on);
}

static const char* const kText[] = {
    "sl_name_jerry", "Jerry",
    "sl_je_menu", "Plumpbelly's champion. A Bob-omb\nof honor, fuse and very few\nregrets.",
    "sl_je_lit", "Lit Fuse",
    "sl_je_lit_h", "Walks his lit fuse up to a foe\nand goes off. Spikes or not.",
    "sl_je_lit_ac", "Hold <icon PAD_A 0.6 1 2 6> and let go when the\nfuse meter lights up!",
    "sl_je_bang", "Big Bang",
    "sl_je_bang_h", "Jerry swells up and bursts,\ncatching every foe in the blast.",
    "sl_je_bang_ac", "Press <icon PAD_A 0.6 1 2 6> as fast as you can to\nfill the blast gauge!",
    "sl_je_short", "Short Fuse",
    "sl_je_short_h", "Jerry winds himself up and\ncharges Mario's next attack.", /* (Mario: the hero played, portLuigiTextTag) */
    "sl_je_short_ac", "Rotate <icon STICK 0.6 0 12 -6> until the fuse\ncatches!",
    NULL,
};

/* the rank each sWaza row comes at, as makeMenu offers them (Lit Fuse, Short Fuse; Big Bang from Super) */
static const signed char kMenuRanks[4] = {0, 0, 1, 2};

static const PortSlFriend kJerry = {
    PORT_SL_FRIEND_JERRY,
    SLOT,
    "Jerry",
    "c_lp_bom",
    "Plumpbelly's champion. A Bob-omb\nof honor, fuse and very few\nregrets.",
    kPoses,
    jerryUse,
    NULL,
    "S_1",
    jerryUnit,
    sWaza,
    "art/icons/jerry/jerry_menu.png",
    "art/icons/jerry/jerry_hud.png",
    10,
    0,
    kText,
    jerrySwapped,
    .menuRanks = kMenuRanks,
    .hostJob = jerryHostJob,
};

const PortSlFriend* portSlFriendJerry(void) {
    return &kJerry;
}
