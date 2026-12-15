/* Screamy, Luigi's friend from chapter 5:
 * a little Smorg from the white
 * ruin, a partner of Luigi's in Vivian's slot (the framework swaps him in).
 *
 * Field, one button:
 *   tap X   Shade: Vivian's own hide (vivian_use) on his entry, so fire bars,
 *           sight and the story's hide checks all see it; his look on it:
 *           he dives into the floor with an "eep", peeps while hidden,
 *           and rises with Luigi;
 *   hold X  (a second, standing still) Look: his eyes glow, the room dims,
 *           and every hidden block and buried treasure spot near Luigi
 *           sparkles where it is for 5 s (nothing opened); Super Luigi look
 *           points still run their reveal;
 *   at a gap (a float point, or one of the main game's allowed gaps)
 *           Float: Luigi hangs on and they drift across.
 * Battle: his own move scripts, with the game's action commands:
 *   Swarm  (0 FP) darts at one foe, a hit for every light answered with A
 *          (the signal command), and one more to finish;
 *   Shade  (3 FP) press the buttons shown: Luigi turns Dodgy until
 *          Screamy's next turn (Invisible at Ultra rank);
 *   Scream (4 FP, Super rank) hold A to fill the gauge (Lip Lock's graded
 *          command): every foe may be frightened off, more with each level,
 *          and a full gauge may freeze them for a turn. */
#include "port/superluigi.h"
#include "port/superluigi_evt.h"
#include "port/mod_host.h"
#include "port/hook_list.h"
#include "version.h"
#include "battle/battle.h"
#include "battle/battle_ac.h"
#include "battle/battle_attack_audience.h"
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
#include "driver/mobjdrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_audience.h"
#include "evt/evt_snd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "mario/mario_sbr.h"
#include "driver/camdrv.h"

f32 marioGetDispDir(void); /* mario_sbr.c */
#include "party.h"
#include "party/party_vivian.h"
#include "pmario_sound.h"
#include "unit/party/unit_party_vivian.h"
#include "unit/party/unit_party_clauda.h"
#include "win/win_main.h"
#include "system.h"
#include <dolphin/pad.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

USER_FUNC(evt_luigi_story_pose);
MapObjectWork* portMobjGetWork(void); /* mobjdrv.c */

/* The shared host-jobs layer (Vivian's hide on a friend's entry, a host target near a place, the X-glyph prompt) */
#include "port/host_jobs.h"

/* 1 if the model of pose poseId has an animation called name (the new poses fall back to near ones until they ship) */
static int hasAnim(s32 poseId, const char* name) {
    AnimationPoseData* d;
    s32 i;
    if (poseId < 0 || (d = animPoseGetAnimBaseDataPtr(poseId)) == NULL || d->anims == NULL) {
        return 0;
    }
    for (i = 0; i < d->animCount; i++) {
        if (strcmp(d->anims[i].name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

extern BattleWeapon ItemWeaponData_Attiike_Shisshi;
extern BattleUnitKindPart unitpartsdata_Party_Vivian[];

#define SLOT 6 /* Vivian's: partyDataTbl, partyPoseTbl, pouch partyData */

/* his poses by the field pose index (party.c's partyPoseTbl columns) */
static char* const kPoses[15] = {"Z_1", "S_1", "W_1", "R_1", "J_1A", "J_1B", "N_1", "T_1",
                                 "D_1", "D_4", "S_1", "S_1", "D_2", "W_2", "R_2"};

/* the battle poses, as the partners' tables have them (docs/LUIGI_ANIMS.md, "The poses") */
static PoseTableEntry kBattlePoses[] = {
    {9, "D_5"}, {2, "D_5"}, {3, "X_1"}, {4, "D_2"}, {5, "X_1"}, {1, "N_1"}, {27, "D_3"},
    {BTL_POSE_NORMAL, "S_1"}, {37, "G_2"}, {31, "G_1"}, {BTL_POSE_DAMAGE, "D_1"},
    {BTL_POSE_WALK, "W_1"}, {BTL_POSE_RUN, "R_1"}, {BTL_POSE_PERIL, "D_2"}, {BTL_POSE_DANGER, "D_2"},
    {BTL_POSE_ESCAPE_FAIL, "D_4"}, {BTL_POSE_ESCAPE_FAIL_END, "D_2"}, {BTL_POSE_TALK, "T_1"},
    {BTL_POSE_ITEM_USE, "I_1"}, {BTL_POSE_COMMAND_WAIT, "C_1"}, {BTL_POSE_APPEAL, "O_1"},
    {BTL_POSE_ZERO_GRAVITY, "J_1B"}, {49, "J_1A"}, {BTL_POSE_DEFEND, "G_1"}, {BTL_POSE_STAY_DEFAULT, "S_1"},
};

static BattleWeapon sSwarm, sScream, sScreamWeak, sScreamLv1, sScreamLv2, sShade, sShadeUltra;
/* the party menu's list, in rank order (Scream from Super rank), as the battle menu offers them */
static BattleWeapon* sWaza[4] = {&sSwarm, &sShade, &sScream, NULL};
static BattleUnitKind sKind;
static BattleUnitKindPart sParts[1];
static BattleUnitDefense sDefense = {{0, 0, 0, 0, 0}};
static BattleUnitDefenseAttr sDefenseAttr = {{0, 0, 0, 0, 0}};

static void addMove(BattleCommand* command, s32* count, BattleWeapon* weapon) {
    command->weapon[*count].index = -1;
    command->weapon[*count].itemId = 0;
    command->weapon[*count].weapon = weapon;
    command->weapon[*count].enabled = 0;
    command->weapon[*count].icon = weapon->icon;
    command->weapon[*count].name = msgSearch(weapon->name);
    (*count)++;
}

/* his battle menu (unit data tag 1): Swarm, Shade, and Scream from Super rank */
static void makeMenu(BattleCommand* command, s32* count) {
    addMove(command, count, &sSwarm);
    addMove(command, count, &sShade);
    if (pouchGetPtr()->partyData[SLOT].attackLevel >= 1) {
        addMove(command, count, &sScream);
    }
}

/* out: his rank (0 normal, 1 Super, 2 Ultra) */
static USER_FUNC(sc_rank) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], pouchGetPtr()->partyData[SLOT].attackLevel);
    return EVT_RETURN_DONE;
}

/* in: a weapon slot (0 Scream full gauge, 1 Scream failed, 2 Shade, 3 Shade Ultra, 4 Scream level 1, 5 Scream
 * level 2); out: its address */
/* out: the lights answered so far in the signal command (18) and 1 while it still runs. Its output param has the
 * count only once the command is over, so a hit for each light reads the command's own running count
 * (SignalTimingWork.hits, the first word of its work) */
static USER_FUNC(sc_ac_hits) {
    const BattleActions* ac = &_battleWorkPointer->actionCommands;
    (void)isFirstCall;
    evtSetValue(event, event->args[0], *(const s32*)ac->work);
    evtSetValue(event, event->args[1], ac->maincb != NULL && ac->acState < 1002);
    return EVT_RETURN_DONE;
}

static USER_FUNC(sc_weapon) {
    static BattleWeapon* const kWeapons[] = {&sScream, &sScreamWeak, &sShade, &sShadeUltra, &sScreamLv1, &sScreamLv2};
    s32 i = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (i < 0 || i >= (s32)(sizeof(kWeapons) / sizeof(kWeapons[0]))) {
        i = 1;
    }
    evtSetValue(event, event->args[1], (EvtWord)(AddrWord)kWeapons[i]);
    return EVT_RETURN_DONE;
}

/* in: a pose name and the one to play while his model hasn't it yet: his body (part 1) plays it */
static USER_FUNC(sc_pose) {
    BattleUnitPart* part = BattleGetUnitPartsPtr(BattleTransID(event, BTL_UNIT_SELF), 1);
    const char* name = (const char*)evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (part != NULL) {
        BtlUnit_SetAnim(part, hasAnim(part->poseId, name) ? name : (const char*)evtGetValue(event, event->args[1]));
    }
    return EVT_RETURN_DONE;
}

/* --- the battle unit's own events --- */

static EVT_BEGIN(sc_wait)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

static EVT_BEGIN(sc_attack)
    RETURN
EVT_END()

static EVT_BEGIN(sc_damage)
    CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)
    SET_VALUE(LW(10), -2)
    SET_VALUE(LW(11), 1)
    CALL_CHILD(btldefaultevt_Damage)
    RETURN
EVT_END()

/* he floats in from behind as the battle starts */
static EVT_BEGIN(sc_entry)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 250)
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    WAIT_FRAMES(40)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 0)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_SELF, 1)
    RETURN
EVT_END()

static EVT_BEGIN(sc_init)
    CALL(btlevtcmd_SetEventWait, BTL_UNIT_SELF, PTR(sc_wait))
    CALL(btlevtcmd_SetEventAttack, BTL_UNIT_SELF, PTR(sc_attack))
    CALL(btlevtcmd_SetEventDamage, BTL_UNIT_SELF, PTR(sc_damage))
    CALL(btlevtcmd_SetEventConfusion, BTL_UNIT_SELF, PTR(btldefaultevt_Confuse))
    CALL(btlevtcmd_SetWalkSound, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_MOVE1L"), STRING("SFX_PARTY_BATTLE_MOVE1R"), 0, 20, 20)
    CALL(btlevtcmd_SetRunSound, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_MOVE1L"), STRING("SFX_PARTY_BATTLE_MOVE1R"), 0, 11, 11)
    CALL(btlevtcmd_SetJumpSound, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_JUMP1"), STRING("SFX_PARTY_BATTLE_LANDING1"))
    CALL(btlevtcmd_SetEventEntry, BTL_UNIT_SELF, PTR(sc_entry))
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Appeal (data tag 5): a tiny scream, eyes huge */
static EVT_BEGIN(sc_appeal)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(sc_pose, STRING("O_3"), STRING("O_2")) /* (startled up at 8, with the scream) */
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_snd_sfxon_3d, STRING("SFX_MARIO_APPEAL1"), LW(0), LW(1), LW(2), 0)
    WAIT_FRAMES(8)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_AUDIENCE_PANIC_SCREAM1"), EVT_NULLPTR, 0, LW(14))
    CALL(evt_snd_sfx_pit, LW(14), 600)
    CALL(evt_snd_sfx_vol, LW(14), 110)
    WAIT_FRAMES(22)
    CALL(btlevtcmd_AudienceAppeal, BTL_UNIT_SELF)
    WAIT_FRAMES(30)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* victory (data tag 64): a happy wobble */
static EVT_BEGIN(sc_win)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("Y_1"))
    WAIT_FRAMES(56)
    RETURN
EVT_END()

/* --- Swarm: darts at one foe; the signal command (18), one A per light ---
 * Each light answered is a hit as it lands; one more hit finishes the move. */
EVT_BEGIN(sc_swarm)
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
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    /* gathering himself (a wind-up), then a glide over to the foe: in front of it at its body's height, never below
     * the floor (Vivian's Shade Fist's spot), eased in and out on a low arc. MovePosition only moved him across the
     * floor and popped him up to the foe's height as he arrived */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1A"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_SUBHANG1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    WAIT_FRAMES(12)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(6), LW(7), LW(8))
    CALL(btlevtcmd_TransStageFloorPosition, LW(6), LW(7), LW(8))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 34)
    SUBTRACT(LW(1), 20)
    IF_INT_LESS(LW(1), LW(7))
        SET_VALUE(LW(1), LW(7))
    END_IF
    ADD(LW(2), 6)
    CALL(sc_pose, STRING("A_1D"), STRING("A_1B")) /* (leaning in, feet paddling) */
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_TELESA_MOVE1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 26, 10, 11, 0, -1)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(13), LW(14), LW(9))
    /* the lights: 3, 4 from Super rank */
    CALL(sc_rank, LW(0))
    SET_VALUE(LW(7), 3)
    IF_INT_GREATER_OR_EQUAL(LW(0), 1)
        SET_VALUE(LW(7), 4)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcSetParamAll, LW(7), 1, 26, 1, 0, 0, 1, 2)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 18, 1, 0)
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    CALL(sc_pose, STRING("A_1D"), STRING("A_1B"))
    /* while it runs: a dart for each light the moment it's answered (the command's own running count; its output
     * param has them only at the end, which bunched every hit into the last frames): his dart clip (A_1B: he gapes
     * as he lunges, chomps shut on contact at its 4th frame) over an eased 4-frame lunge into the foe, the hit on
     * contact, a beat there, then his recover clip (A_1C) as he floats back, and the ready lean (A_1D) again */
    SET_VALUE(LW(10), 0)
    SET_VALUE(LW(8), 0)
    LOOP(0)
        CALL(sc_ac_hits, LW(6), LW(11))
        IF_INT_GREATER(LW(6), LW(10))
            ADD(LW(10), 1)
            CALL(btlevtcmd_GetHp, LW(3), LW(5))
            IF_INT_GREATER(LW(5), 0)
                CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1B"))
                CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_TELESA_ATTACK1"), EVT_NULLPTR, 0, EVT_NULLPTR)
                CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
                CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 14)
                CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(14), LW(9), 4, 0, 4, 0, -1)
                CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_ALWAYS_HIT, LW(5))
                IF_INT_EQUAL(LW(5), 1)
                    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_AC_SUCCESS, LW(5))
                END_IF
                WAIT_FRAMES(2)
                CALL(sc_pose, STRING("A_1C"), STRING("A_1B"))
                CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_TELESA_MOVE1"), EVT_NULLPTR, 0, EVT_NULLPTR)
                CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(13), LW(14), LW(9), 9, 4, 11, 0, -1)
                CALL(sc_pose, STRING("A_1D"), STRING("A_1B"))
            END_IF
        ELSE
            IF_INT_EQUAL(LW(11), 0)
                BREAK_LOOP
            END_IF
        END_IF
        /* (a guard: the command always ends well before this) */
        ADD(LW(8), 1)
        IF_INT_GREATER(LW(8), 900)
            BREAK_LOOP
        END_IF
        WAIT_FRAMES(1)
    END_LOOP
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    /* the finishing hit: a deeper, harder lunge, a hit-stop on contact, then the float back */
    CALL(btlevtcmd_GetHp, LW(3), LW(5))
    IF_INT_GREATER(LW(5), 0)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1B"))
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_TELESA_ATTACK1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 8)
        CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(14), LW(9), 5, 0, 5, 0, -1)
        CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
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
            CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
            GOTO(90)
        END_IF
        IF_BITS_SET(LW(6), 2)
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
            CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
        ELSE
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
            CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        END_IF
        WAIT_FRAMES(4)
    END_IF
    LABEL(90)
    CALL(btlevtcmd_StopAC)
    CALL(sc_pose, STRING("A_1C"), STRING("A_1B"))
    CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(13), LW(14), LW(9), 12, 6, 11, 0, -1)
    WAIT_MS(200)
    /* home, gliding down from the foe's height on an eased arc (with a stylish as he turns) */
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_ACRStart, BTL_UNIT_SELF, 6, 18, 18, 0)
    END_SIBLING_EVENT
    CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 30, 12, 11, 0, -1)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF) /* (home: to the foes for his Stylish) */
    CALL(btlevtcmd_ACRGetResult, LW(6), LW(7))
    IF_INT_EQUAL(LW(6), 2)
        CALL(btlevtcmd_AudienceDeclareAcrobatResult, LW(12), 1, 0, 0, 0)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("Y_1"))
        WAIT_FRAMES(40)
    END_IF
    LABEL(99)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* --- Scream: hold A while he draws himself in, filling the gauge (Lip Lock's
 * graded command, 17: holding while the button pops up drains it). Every foe may
 * be frightened off, more with each level; a full gauge may freeze them. --- */
EVT_BEGIN(sc_scream)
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
    /* the camera in on him while he draws the air in (the whole stage at once left his body language a speck); it pulls out
     * to him and the foes as he screams, so they're on screen when it hits them */
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, 1)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2A"))
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    /* the fill rate and leak, as Lip Lock's */
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-3)
            SET_VALUE(LW(0), 120)
            SET_VALUE(LW(1), 0)
        CASE_EQUAL(-2)
            SET_VALUE(LW(0), 100)
            SET_VALUE(LW(1), 0)
        CASE_EQUAL(-1)
            SET_VALUE(LW(0), 80)
            SET_VALUE(LW(1), 1)
        CASE_EQUAL(0)
            SET_VALUE(LW(0), 70)
            SET_VALUE(LW(1), 2)
        CASE_EQUAL(1)
            SET_VALUE(LW(0), 66)
            SET_VALUE(LW(1), 2)
        CASE_EQUAL(2)
            SET_VALUE(LW(0), 62)
            SET_VALUE(LW(1), 2)
        CASE_DEFAULT
            SET_VALUE(LW(0), 58)
            SET_VALUE(LW(1), 2)
    END_SWITCH
    /* three levels (a full gauge one more), level 1 a success */
    CALL(btlevtcmd_AcSetParamAll, 0, LW(0), LW(1), 3, 1, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetGaugeParam, 34, 68, 100, 100)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 17, 1, 60)
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    /* the breath held while the gauge fills (A_2A, the draw-in, has played over the setup) */
    CALL(sc_pose, STRING("A_2D"), STRING("A_2A"))
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    CALL(btlevtcmd_AcGetOutputParam, 0, LW(8))
    CALL(btlevtcmd_StopAC)
    /* the scream: by the gauge's level, or a squeak. The camera pulls out to him and the foes as it goes off */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2B"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 3)
    CALL(evt_btl_camera_set_zoom, 0, 150)
    IF_BITS_SET(LW(6), 2)
        SWITCH(LW(8))
            CASE_LESS_OR_EQUAL(1)
                CALL(sc_weapon, 4, LW(12))
            CASE_EQUAL(2)
                CALL(sc_weapon, 5, LW(12))
            CASE_DEFAULT
                CALL(sc_weapon, 0, LW(12))
        END_SWITCH
        /* (its id kept: the panic sample runs seconds past the move, so it stops with the move) */
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_AUDIENCE_PANIC_SCREAM1"), EVT_NULLPTR, 0, LW(11))
        CALL(evt_btl_camera_shake_h, 0, 4, 0, 40, 13)
        /* the flash at his mouth */
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        ADD(LW(1), 20)
        CALL(evt_eff, 0, STRING("toge_flush"), 0, LW(0), LW(1), LW(2), 60, 0, 0, 0, 0, 0, 0, 0)
    ELSE
        CALL(sc_weapon, 1, LW(12))
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_BTL_VIVIAN_MAGIC1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    END_IF
    /* every foe, as the scream reaches them (it used to land only after his recoil, a second after the scream) */
    WAIT_FRAMES(8)
    LABEL(10)
    IF_INT_EQUAL(LW(3), -1)
        GOTO(20)
    END_IF
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    SWITCH(LW(5))
        CASE_EQUAL(3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
        CASE_EQUAL(6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
        CASE_EQUAL(2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
        CASE_EQUAL(1)
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    END_SWITCH
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    GOTO(10)
    LABEL(20)
    WAIT_FRAMES(22)
    /* the scream throws him back: his recoil clip, to its end */
    CALL(sc_pose, STRING("A_2C"), STRING("A_2B"))
    WAIT_FRAMES(28)
    IF_BITS_SET(LW(6), 2)
        SUBTRACT(LW(8), 1)
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_NONE, LW(8), LW(7))
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(7), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(7))
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    WAIT_MS(800)
    IF_BITS_SET(LW(6), 2)
        CALL(evt_snd_sfxoff, LW(11)) /* the scream ends with the move */
    END_IF
    LABEL(99)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* --- Shade: he settles over Luigi; press the buttons shown (10) --- */
EVT_BEGIN(sc_shade)
    SET_VALUE(LW(3), -3)
    CALL(btlevtcmd_GetBodyId, LW(3), LW(4))
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, 1)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    /* up over Luigi on an eased arc (MovePosition only crossed the floor and popped him up 42 at the end), then he
     * turns to face the foes over him */
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    ADD(LW(1), 42)
    ADD(LW(2), 4)
    CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 28, 10, 11, 0, -1)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3"))
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-2)
            SET_VALUE(LW(0), 300)
        CASE_EQUAL(-1)
            SET_VALUE(LW(0), 240)
        CASE_EQUAL(0)
            SET_VALUE(LW(0), 200)
        CASE_EQUAL(1)
            SET_VALUE(LW(0), 160)
        CASE_DEFAULT
            SET_VALUE(LW(0), 120)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, LW(0), 1, 2, -2, 2, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 10, 1, 0)
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    CALL(btlevtcmd_StopAC)
    IF_BITS_CLEAR(LW(6), 2)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("E_1"))
        WAIT_FRAMES(40)
        GOTO(90)
    END_IF
    /* a dark cloud settles over him: Screamy lowers onto Luigi with his settle clip (A_3B: the feet swinging out
     * round him, leaning down over him, eyes closing), and the smoke blooms as he lands */
    CALL(sc_rank, LW(0))
    IF_INT_GREATER_OR_EQUAL(LW(0), 2)
        CALL(sc_weapon, 3, LW(12))
    ELSE
        CALL(sc_weapon, 2, LW(12))
    END_IF
    CALL(sc_pose, STRING("A_3B"), STRING("A_3"))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    SUBTRACT(LW(1), 10)
    CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 8, 0, 4, 0, -1)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    ADD(LW(1), 20)
    CALL(evt_eff, STRING(""), STRING("kemuri_test"), 8, LW(0), LW(1), LW(2), FLOAT(1.0f), 0, 0, 0, 0, 0, 0, 0)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PARTY_VIVIAN_SHADOW1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
    CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_NONE, 0, LW(6))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    WAIT_FRAMES(46)
    LABEL(90)
    /* home on an eased arc (the floor-only move dropped him from over Luigi's head at the end) */
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 30, 10, 11, 0, -1)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

static BattleDataEntry sData[] = {
    {5, sc_appeal},
    {6, portSlFriendAudienceAttack},
    {1, (void*)makeMenu},
    {48, btldefaultevt_Dummy},
    {64, sc_win},
    {7, subset_attack_ready_jump_event},
    {47, btldefaultevt_avoid_counter_event},
    {0, NULL},
};

static BattleUnitKind* screamyUnit(void) {
    /* Swarm: one foe, 1 a hit (Vivian's Shade Fist's targeting: reaches the air) */
    sSwarm = partyWeapon_VivianNormalAttack;
    sSwarm.name = "sl_sc_swarm";
    sSwarm.description = "sl_sc_swarm_h";
    sSwarm.acHelpMsg = "sl_sc_swarm_ac";
    sSwarm.baseFpCost = 0;
    sSwarm.hpDamageFn = weaponGetPowerFromPartyAttackLv;
    memset(sSwarm.hpDamageWork, 0, sizeof(sSwarm.hpDamageWork));
    sSwarm.hpDamageWork[0] = sSwarm.hpDamageWork[1] = sSwarm.hpDamageWork[2] = 1;
    sSwarm.hpDamageWork[3] = sSwarm.hpDamageWork[4] = sSwarm.hpDamageWork[5] = 1;
    sSwarm.special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_USABLE_IF_CONFUSED;
    sSwarm.burnChance = 0;
    sSwarm.burnTime = 0;
    sSwarm.attackEvtScript = sc_swarm;
    /* Scream: every foe; frightened (it may run), more with the gauge's level, and at a full gauge maybe frozen
     * stiff for a turn */
    sScream = ItemWeaponData_Attiike_Shisshi;
    sScream.name = "sl_sc_scream";
    sScream.description = "sl_sc_scream_h";
    sScream.acHelpMsg = "sl_sc_scream_ac";
    sScream.icon = partyWeapon_VivianMagicalPowder.icon;
    sScream.itemId = 0;
    sScream.baseFpCost = 4;
    sScream.frightChance = 60;
    sScream.stopChance = 50;
    sScream.stopTime = 1;
    sScream.attackEvtScript = sc_scream;
    sScreamLv1 = sScream;
    sScreamLv1.frightChance = 30;
    sScreamLv1.stopChance = 0;
    sScreamLv1.stopTime = 0;
    sScreamLv2 = sScreamLv1;
    sScreamLv2.frightChance = 45;
    sScreamWeak = sScreamLv1;
    sScreamWeak.frightChance = 20;
    /* Shade: Luigi, Dodgy until Screamy's next turn */
    sShade = partyWeapon_ClaudaKumogakureAttack;
    sShade.name = "sl_sc_shade";
    sShade.description = "sl_sc_shade_h";
    sShade.acHelpMsg = "sl_sc_shade_ac";
    sShade.icon = partyWeapon_VivianShadowGuard.icon;
    sShade.baseFpCost = 3;
    sShade.dodgyChance = 100;
    sShade.dodgyTime = 1;
    sShade.attackEvtScript = sc_shade;
    sShadeUltra = sShade;
    sShadeUltra.dodgyChance = 0; /* (Invisible covers it: one status, one message) */
    sShadeUltra.invisibleChance = 100;
    sShadeUltra.invisibleTime = 1;

    sParts[0] = unitpartsdata_Party_Vivian[0];
    sParts[0].partName = "sl_name_screamy";
    sParts[0].modelName = "c_lp_moa";
    sParts[0].hitBaseOffset.y = 12.0f;
    sParts[0].hitCursorBaseOffset.y = 20.0f;
    sParts[0].hitHeight = 18;
    sParts[0].defense = &sDefense;
    sParts[0].defenseAttr = &sDefenseAttr;
    sParts[0].poseTable = kBattlePoses;
    sKind = unitdata_Party_Vivian;
    sKind.name = "sl_name_screamy";
    sKind.parts = sParts;
    sKind.numParts = 1;
    sKind.initEventCode = sc_init;
    sKind.dataTable = sData;
    return &sKind;
}

/* ======================================================================
 * Float and Look
 * ====================================================================== */

/* in: a float point (0-7) and its two edges (x, y, z each) */
USER_FUNC(evt_sl_float_point) {
    EvtWord* a = event->args;
    PortSlPoint* p = portSlPointGet(PORT_SL_ABILITY_FLOAT, (int)evtGetValue(event, a[0]));
    (void)isFirstCall;
    if (p != NULL) {
        p->on = 1;
        p->used = 0;
        p->x = (f32)evtGetValue(event, a[1]);
        p->y = (f32)evtGetValue(event, a[2]);
        p->z = (f32)evtGetValue(event, a[3]);
        p->x2 = (f32)evtGetValue(event, a[4]);
        p->y2 = (f32)evtGetValue(event, a[5]);
        p->z2 = (f32)evtGetValue(event, a[6]);
        p->radius = 60.0f;
        p->script = NULL;
    }
    return EVT_RETURN_DONE;
}

/* in: a look point (0-7), where (x, y, z), how near (radius) and its reveal script (LW(0) its id) */
USER_FUNC(evt_sl_look_point) {
    EvtWord* a = event->args;
    PortSlPoint* p = portSlPointGet(PORT_SL_ABILITY_LOOK, (int)evtGetValue(event, a[0]));
    (void)isFirstCall;
    if (p != NULL) {
        p->on = 1;
        p->used = 0;
        p->x = p->x2 = (f32)evtGetValue(event, a[1]);
        p->y = p->y2 = (f32)evtGetValue(event, a[2]);
        p->z = p->z2 = (f32)evtGetValue(event, a[3]);
        p->radius = (f32)evtGetValue(event, a[4]);
        p->value = 0;
        p->script = (void*)evtGetValue(event, a[5]);
    }
    return EVT_RETURN_DONE;
}

/* Gaps in the main game's rooms where Float is allowed: the two edges. Only gaps that skip nothing the story gates
 * belong here, each added after a look at its room; none yet. */
static const struct {
    const char* map;
    s16 x, y, z, x2, y2, z2;
} kFloatGaps[] = {
    {NULL, 0, 0, 0, 0, 0, 0},
};

/* only toward the gap: facing away from the far edge, it's not a Float (a float edge is where Luigi stands most,
 * and his other moves must still work there) */
static int towardGap(const MarioWork* m, f32 tx, f32 tz) {
    const f32 yaw = camGetPtr(CAMERA_3D)->viewYaw;
    const f32 to = reviseAngle(angleABf(m->position.x, m->position.z, tx, tz) - yaw);
    const f32 face = reviseAngle(marioGetDispDir() - yaw);
    const f32 side = to < 180.0f ? to : 360.0f - to; /* about 90: across the screen; 0 or 180: into it */
    return !(side > 30.0f && side < 150.0f && (to < 180.0f) != (face < 180.0f));
}

/* the edge to float to from Luigi's place (to: x, y, z): 1, or 0 when no gap is in reach */
static int floatFind(f32 to[3]) {
    MarioWork* m = marioGetPtr();
    int end = 0;
    size_t k;
    PortSlPoint* p;
    if (m == NULL) {
        return 0;
    }
    p = portSlPointNear(PORT_SL_ABILITY_FLOAT, m->position.x, m->position.z, &end);
    if (p != NULL && towardGap(m, end ? p->x : p->x2, end ? p->z : p->z2)) {
        to[0] = end ? p->x : p->x2;
        to[1] = end ? p->y : p->y2;
        to[2] = end ? p->z : p->z2;
        return 1;
    }
    for (k = 0; k < sizeof(kFloatGaps) / sizeof(kFloatGaps[0]); k++) {
        int far;
        if (kFloatGaps[k].map == NULL || strcmp(kFloatGaps[k].map, gp->currentMapName) != 0) {
            continue;
        }
        if (hypotf(m->position.x - kFloatGaps[k].x, m->position.z - kFloatGaps[k].z) <= 60.0f) {
            far = 1;
        } else if (hypotf(m->position.x - kFloatGaps[k].x2, m->position.z - kFloatGaps[k].z2) <= 60.0f) {
            far = 0;
        } else {
            continue;
        }
        to[0] = far ? kFloatGaps[k].x2 : kFloatGaps[k].x;
        to[1] = far ? kFloatGaps[k].y2 : kFloatGaps[k].y;
        to[2] = far ? kFloatGaps[k].z2 : kFloatGaps[k].z;
        if (towardGap(m, to[0], to[2])) {
            return 1;
        }
    }
    return 0;
}

static f32 sFloatTo[3];

/* out: the edge the Float goes to (x, y, z), found as X was pressed */
static USER_FUNC(float_to) {
    EvtWord* a = event->args;
    (void)isFirstCall;
    evtSetValue(event, a[0], (s32)sFloatTo[0]);
    evtSetValue(event, a[1], (s32)sFloatTo[1]);
    evtSetValue(event, a[2], (s32)sFloatTo[2]);
    return EVT_RETURN_DONE;
}

/* --- What Look shows: hidden blocks not yet found and Ms. Mowz's buried spots not yet dug up --- */

#if VERSION >= VERSION_JP
typedef struct ChuchuTreasure {
    const char* map;
    u32 flag;
    s32 x;
    s32 y;
    s32 z;
} ChuchuTreasure;
extern ChuchuTreasure chuchu_treasure_tbl[40]; /* party_chuchu.c */
#endif

#define SPOTS 16
static Vec sSpots[SPOTS];
static int sSpotCount;

static int spotNear(const Vec* at, f32 reach, f32 x, f32 y, f32 z) {
    return at == NULL || (hypotf(at->x - x, at->z - z) <= reach && fabsf(at->y - y) <= 150.0f);
}

/* the hidden things within reach of at (NULL: the whole room) into out; how many */
static int hiddenSpots(const Vec* at, f32 reach, Vec* out, int max) {
    MapObjectWork* w = portMobjGetWork();
    int i, n = 0;
    if (gp == NULL || gp->inBattle) {
        return 0;
    }
    if (w != NULL && w->entries != NULL) {
        for (i = 0; i < w->count && n < max; i++) {
            const MapObjectEntry* o = &w->entries[i];
            if ((o->flags & MOBJ_FLAG_USED) && (o->flags & (MOBJ_FLAG_HIDDEN | MOBJ_FLAG_INVISIBLE)) &&
                spotNear(at, reach, o->position.x, o->position.y, o->position.z)) {
                out[n++] = o->position;
            }
        }
    }
#if VERSION >= VERSION_JP
    for (i = 0; i < 40 && n < max; i++) {
        const ChuchuTreasure* t = &chuchu_treasure_tbl[i];
        if (t->map != NULL && strcmp(t->map, gp->currentMapName) == 0 && evtGetValue(NULL, t->flag) == 0 &&
            spotNear(at, reach, (f32)t->x, (f32)t->y, (f32)t->z)) {
            out[n].x = (f32)t->x;
            out[n].y = (f32)t->y;
            out[n].z = (f32)t->z;
            n++;
        }
    }
#endif
    return n;
}

/* out: how many hidden things are within 200 of Luigi (kept for look_spot) */
static USER_FUNC(look_spots) {
    MarioWork* m = marioGetPtr();
    (void)isFirstCall;
    sSpotCount = m != NULL ? hiddenSpots(&m->position, 200.0f, sSpots, SPOTS) : 0;
    evtSetValue(event, event->args[0], sSpotCount);
    return EVT_RETURN_DONE;
}

/* in: a look_spots index; out: where it is (x, y, z) */
static USER_FUNC(look_spot) {
    EvtWord* a = event->args;
    s32 i = evtGetValue(event, a[0]);
    (void)isFirstCall;
    if (i < 0 || i >= sSpotCount) {
        i = 0;
    }
    evtSetValue(event, a[1], (s32)sSpots[i].x);
    evtSetValue(event, a[2], (s32)sSpots[i].y + 12);
    evtSetValue(event, a[3], (s32)sSpots[i].z);
    return EVT_RETURN_DONE;
}


static int sLooks;
static s32 sLookIds[PORT_SL_POINTS];
static int sLookCount;

/* Look: every look point within its reach of Luigi reveals; out: how many did */
static USER_FUNC(look_run) {
    MarioWork* m = marioGetPtr();
    int i, n = 0;
    (void)isFirstCall;
    sLookCount = 0;
    for (i = 0; i < PORT_SL_POINTS; i++) {
        PortSlPoint* p = portSlPointGet(PORT_SL_ABILITY_LOOK, i);
        if (p->on && hypotf(m->position.x - p->x, m->position.z - p->z) <= p->radius) {
            EventEntry* e = (EventEntry*)portSlPointRun(PORT_SL_ABILITY_LOOK, p);
            if (e != NULL) {
                sLookIds[sLookCount++] = e->eventId;
                n++;
            }
        }
    }
    evtSetValue(event, event->args[0], n);
    evtSetValue(event, event->args[1], sLooks++ % 3);
    return EVT_RETURN_DONE;
}

/* blocks until every reveal look_run started has finished. They are plain scripts, stopped until the
 * ability hands the field back, so this comes after evt_sl_ability_done */
static USER_FUNC(look_wait) {
    int i;
    (void)event;
    (void)isFirstCall;
    for (i = 0; i < sLookCount; i++) {
        if (evtCheckID(sLookIds[i])) {
            return EVT_RETURN_BLOCK;
        }
    }
    return EVT_RETURN_DONE;
}

/* Float: Screamy rises over Luigi, Luigi takes hold, and they drift across */
static EVT_BEGIN(float_evt)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_mario_get_pos, 0, LW(4), LW(5), LW(6))
    ADD(LW(5), 38)
    CALL(evt_party_set_pose, 0, STRING("F_1"))
    CALL(evt_party_jump_pos, 0, LW(4), LW(5), LW(6), 400, 0, -1000)
    CALL(evt_party_set_pose, 0, STRING("F_2"))
    CALL(evt_snd_sfxon, STRING("SFX_PARTY_BATTLE_JUMP1"), 0)
    CALL(evt_luigi_story_pose, STRING("SL_HANG"))
    CALL(evt_snd_sfxon, STRING("SFX_PARTY_BATTLE_SUBHANG1"), 0)
    BEGIN_INLINE_EVENT
        SET_VALUE(LW(7), LW(1))
        ADD(LW(7), 38)
        CALL(evt_party_jump_pos, 0, LW(0), LW(7), LW(2), 1600, 0, 40)
    END_INLINE_EVENT
    CALL(evt_mario_jump_pos, LW(0), LW(1), LW(2), 1600, 1, 40)
    CALL(evt_luigi_story_pose, 0)
    CALL(evt_party_set_pose, 0, STRING("S_1"))
    WAIT_FRAMES(10)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

/* Look: eyes wide, the room dims, the hidden shows */
static EVT_BEGIN(look_evt)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_party_set_pose, 0, STRING("F_3"))
    CALL(evt_party_get_pos, 0, LW(0), LW(1), LW(2))
    ADD(LW(1), 16)
    CALL(evt_snd_sfxon, STRING("SFX_BTL_VIVIAN_MAGIC1"), 0)
    CALL(evt_eff, STRING(""), STRING("stardust"), 2, LW(0), LW(1), LW(2), 30, 30, 30, 60, 0, 0, 0, 0)
    BEGIN_INLINE_EVENT
        CALL(evt_sub_intpl_msec_init, 0, 255, 150, 300)
        LOOP(0)
            CALL(evt_sub_intpl_msec_get_value)
            CALL(evt_map_set_blend, 0, LW(0), LW(0), LW(0), 255)
            WAIT_FRAMES(1)
            IF_INT_EQUAL(LW(1), 0)
                BREAK_LOOP
            END_IF
        END_LOOP
        WAIT_MS(5000)
        CALL(evt_sub_intpl_msec_init, 0, 150, 255, 700)
        LOOP(0)
            CALL(evt_sub_intpl_msec_get_value)
            CALL(evt_map_set_blend, 0, LW(0), LW(0), LW(0), 255)
            WAIT_FRAMES(1)
            IF_INT_EQUAL(LW(1), 0)
                BREAK_LOOP
            END_IF
        END_LOOP
        /* off, not left on at white (a room change clears it anyway: mapLoad) */
        CALL(evt_map_blend_off, 0)
    END_INLINE_EVENT
    WAIT_MS(700)
    CALL(look_run, LW(3), LW(4))
    /* every hidden block and buried spot near Luigi sparkles where it is while the room is dim */
    CALL(look_spots, LW(5))
    IF_INT_GREATER(LW(5), 0)
        CALL(evt_snd_sfxon, STRING("SFX_BTL_VIVIAN_MAGIC1"), 0)
        BEGIN_INLINE_EVENT
            LOOP(10)
                SET_VALUE(LW(6), 0)
                LOOP(LW(5))
                    CALL(look_spot, LW(6), LW(0), LW(1), LW(2))
                    CALL(evt_eff, STRING(""), STRING("stardust"), 2, LW(0), LW(1), LW(2), 14, 14, 8, 60, 0, 0, 0, 0)
                    ADD(LW(6), 1)
                END_LOOP
                WAIT_FRAMES(30)
            END_LOOP
        END_INLINE_EVENT
        ADD(LW(3), LW(5))
    END_IF
    /* (nothing found: no word, a partner talks only to Tattle) */
    WAIT_MS(900)
    CALL(evt_party_set_pose, 0, STRING("S_1"))
    RETURN
EVT_END()

/* Float, to the edge found as X was pressed */
static EVT_BEGIN(float_main)
    CALL(evt_sl_where, STRING("screamy's float"))
    CALL(float_to, LW(0), LW(1), LW(2))
    CALL_CHILD(float_evt)
    CALL(evt_sl_ability_done)
    RETURN
EVT_END()

/* Look; Luigi stays held until what it found has said its piece (look_evt's key off) */
static EVT_BEGIN(look_main)
    CALL(evt_sl_where, STRING("screamy's look"))
    CALL_CHILD(look_evt)
    CALL(evt_sl_ability_done)
    CALL(look_wait)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

/* --- X in the field: a tap hides (Shade), a held press while still Looks, a press at a gap Floats ---
 *
 * The slot's field move can reach him two ways: his own (screamyUse) or Vivian's (vivian_use, whose pre-hook comes
 * here). Either way the press starts here: Float at once at a gap; otherwise he waits to see whether X stays down.
 * Let go (or move) within a second: Vivian's own hide runs on his entry, with his poses, sounds and puffs on it
 * (shadeLook, vivian_use's post-hook). Held a second: Look. A script's hide (the lectures) is the hide at once. */

enum { SC_IDLE, SC_DECIDE, SC_HIDE, SC_LOOK, SC_FLOAT };
static int sMode;
static int sHold;
static int sHideStart; /* the hide's first frame is ours to hand over (not a new press) */

static int screamyIsOut(const PartyEntry* party) {
    const PortSlFriend* f = portSlFriendInSlot(SLOT);
    return party != NULL && f != NULL && f->id == PORT_SL_FRIEND_SCREAMY && party->currentMemberId == SLOT;
}

/* one frame of the press: 1 if it was his (the hide not run this frame), 0 to let Vivian's hide run */
static int screamyField(PartyEntry* party) {
    if ((party->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) && !sHideStart) {
        sHold = 0;
        if (party->flags & PARTY_FLAG_IS_EVT_USE) {
            sMode = SC_HIDE;
        } else if (floatFind(sFloatTo)) {
            sMode = SC_FLOAT;
        } else {
            party->trigFlags &= ~PARTY_TRIG_FLAG_CHG_RUN_MODE;
            sMode = SC_DECIDE;
        }
        printf("[superluigi] Screamy's field move: %s\n",
               sMode == SC_HIDE ? "a script's hide" : sMode == SC_FLOAT ? "Float" : "Shade or Look");
        fflush(stdout);
    }
    sHideStart = 0;
    switch (sMode) {
        case SC_DECIDE: {
            const int port = party->port >= 0 && party->port < 4 ? party->port : 0;
            const int held = (gp->button[port] & PAD_BUTTON_X) != 0;
            const int moved = abs((int)gp->stickX[port]) > 24 || abs((int)gp->stickY[port]) > 24 ||
                              (gp->buttonNew[port] & (PAD_BUTTON_A | PAD_BUTTON_B)) != 0;
            MarioWork* m = marioGetPtr();
            if (m != NULL) {
                m->baseSpeed = 0.0f;
            }
            if (!held || moved) {
                sMode = SC_HIDE;
                sHideStart = 1;
                party->trigFlags |= PARTY_TRIG_FLAG_CHG_RUN_MODE;
                return 0;
            }
            /* his eyes start to glow: keep holding for a Look */
            if (++sHold == sysMsec2Frame(300)) {
                partyChgPose(party, "F_3");
            }
            if (sHold >= sysMsec2Frame(1000)) {
                sMode = SC_LOOK;
                party->trigFlags |= PARTY_TRIG_FLAG_CHG_RUN_MODE;
                portSlFieldUse(party, look_main);
            }
            return 1;
        }
        case SC_LOOK:
            portSlFieldUse(party, look_main);
            return 1;
        case SC_FLOAT:
            portSlFieldUse(party, float_main);
            return 1;
        default:
            return 0;
    }
}

/* his own field move (the framework's pick at a float point, or every press if it picks his) */
static void screamyUse(PartyEntry* party) {
    if (!(party->flags & PARTY_FLAG_IS_BEING_USED)) {
        return;
    }
    if (!screamyField(party)) {
        portHostHideUse(party);
    }
}

/* the press reaching Vivian's own hide on his entry */
static int hidePre(PartyEntry** pp) {
    PartyEntry* party = *pp;
    if (!screamyIsOut(party) || !(party->flags & PARTY_FLAG_IS_BEING_USED)) {
        return 0;
    }
    return screamyField(party);
}

static void fieldPose(PartyEntry* party, const char* pose, const char* fallback) {
    partyChgPose(party, hasAnim(party->paperAnimGroup, pose) ? pose : fallback);
}

/* his look on Vivian's hide: her poses there are his own clips, plus his "eep" going in. He dives (F_4: a crouch,
 * a hop with an "eep", nose-first down) as Luigi sinks with him (Vivian's own fold into the floor, her shadow
 * growing under them), peeps while hidden (F_5), and rises as the dive played backwards */
static s32 sDiveSfx = -1; /* his "eep" going in (the audience's panic scream, a loop: stopped once he is under) */

static void diveSfxOff(void) {
    if (sDiveSfx != -1 && psndSFXChk(sDiveSfx) == 0) {
        psndSFXOff(sDiveSfx);
    }
    sDiveSfx = -1;
}

static void shadeLook(PartyEntry* party) {
    static u8 sLast;
    const u8 st = party->useMotionId;
    if (sMode != SC_HIDE) {
        return;
    }
    if (st == 1 && sLast != 1) {
        /* diving at Luigi's feet */
        Vec at = party->position;
        s32 id;
        fieldPose(party, "F_4", "E_1");
        at.y += 12.0f;
        diveSfxOff();
        id = psndSFXOn_3D("SFX_AUDIENCE_PANIC_SCREAM1", &at);
        psndSFX_pit(id, 600);
        sDiveSfx = id;
    } else if (st >= 4 && st <= 10 && sLast < 4) {
        /* hidden, peeping */
        diveSfxOff();
        fieldPose(party, "F_5", "F_3");
    } else if (st >= 22 && st <= 27 && sLast < 22 && (party->flags & PARTY_FLAG_IS_BEING_USED) &&
               hasAnim(party->paperAnimGroup, "F_4")) {
        /* rising: his dive, which Vivian's exit plays backwards (24 down to 0) with her sink paper, so the
         * paper rises and his body draws back up together. The exit's own pose (F_6 by the alias table) played
         * forwards with the paper ran it the wrong way: the paper sank again as Luigi rose, he vanished, and he
         * popped back in beside Luigi mid-hop when it came off */
        partyChgPose(party, "F_4");
        party->poseTime = 24; /* (the exit's first frame: the dive's end, still under the floor, as the host has it) */
        animPoseSetLocalTime(party->paperAnimGroup, 24.0f);
    }
    sLast = st;
    if (!(party->flags & PARTY_FLAG_IS_BEING_USED)) {
        diveSfxOff();
        sMode = SC_IDLE;
        sLast = 0;
    }
}

static void hidePost(PartyEntry* party) {
    if (screamyIsOut(party)) {
        shadeLook(party);
    }
}

/* his Shade is Vivian's hide (vivian_use on his entry): the host's job; the press being read, Look and Float are his
   own (host_jobs.h portFieldHostJobRunning) */
static int screamyHostJob(const PartyEntry* party) {
    (void)party;
    return sMode == SC_HIDE;
}

/* the scripts' Vivian state (vivianGetStatus) while X is only being held, or he Looks or Floats: not hiding */
static int hideStatusPre(s32* r) {
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    if (!screamyIsOut(party) || !(party->flags & PARTY_FLAG_IS_BEING_USED) || sMode == SC_HIDE || sMode == SC_IDLE) {
        return 0;
    }
    *r = 0;
    return 1;
}

/* (no X glyph near a gate or gap, and no "senses something hidden" notice: Mario's partners show neither, owner
 * 12-09. Look still works on X held, as ever) */
#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

static void screamySwapped(int on) {
    static int sDone;
    (void)on;
    sMode = SC_IDLE;
    if (!sDone) {
        sDone = 1;
        portModHostAddHook(0, kSlot_vivian_use, (void*)hidePre);
        portModHostAddHook(1, kSlot_vivian_use, (void*)hidePost);
        portModHostAddHook(0, kSlot_vivianGetStatus, (void*)hideStatusPre);
    }
}

static const char* const kText[] = {
    "sl_name_screamy", "Screamy",
    "sl_sc_swarm", "Swarm",
    "sl_sc_swarm_h", "Screamy darts at one foe, again\nand again: a hit for every light.",
    "sl_sc_swarm_ac", "Press <icon PAD_A 0.6 1 2 6> each time a light\ncomes on!",
    "sl_sc_scream", "Scream",
    "sl_sc_scream_h", "A scream so loud that foes may\nrun away, or freeze for a turn.",
    "sl_sc_scream_ac", "Hold <icon PAD_A 0.6 1 2 6> to fill the gauge, but\nlet go while the button is down!",
    "sl_sc_shade", "Shade",
    "sl_sc_shade_h", "Hides Mario in Screamy's shadow:\nfoes may miss him for a turn.",
    "sl_sc_shade_ac", "Press the buttons as they\nappear!",
    NULL,
};

/* the rank each sWaza row comes at, as makeMenu offers them (Swarm, Shade; Scream from Super) */
static const signed char kMenuRanks[4] = {0, 0, 1, 2};

static const PortSlFriend kScreamy = {
    PORT_SL_FRIEND_SCREAMY,
    SLOT,
    "Screamy",
    "c_lp_moa",
    "A little Smorg from the white\nruin. Sees what's hidden.\nStartles easily. Very easily.",
    kPoses,
    screamyUse,
    NULL,
    "S_1",
    screamyUnit,
    sWaza,
    "art/icons/screamy/screamy_menu.png",
    "art/icons/screamy/screamy_hud.png",
    15,
    0,
    kText,
    screamySwapped,
    .menuRanks = kMenuRanks,
    .hostJob = screamyHostJob,
};

const PortSlFriend* portSlFriendScreamy(void) {
    return &kScreamy;
}
