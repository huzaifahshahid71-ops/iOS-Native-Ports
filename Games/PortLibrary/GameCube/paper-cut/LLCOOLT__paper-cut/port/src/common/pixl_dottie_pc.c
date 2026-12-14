/* Dottie, a full partner of its own (Pixls v2: the framework in
 * port/include/port/pixl.h). Owned by its Pixl writer: only this file,
 * port/assets/lang/<code>/pixl-dottie.txt and its rows change for it.
 *
 * Super Paper Mario's Dottie (FRY_mini) shrinks Mario: press to shrink, press again to grow back; tiny, foes can't
 * see him, he walks on water as long as he keeps moving, and tiny doors and pipes let him in. Here, in Ms. Mowz's
 * place:
 *
 * - Field, the partner button toggles: Dottie hops onto Mario's head (A_1), a ring of sparks, and he shrinks in
 *   Super Paper Mario's eleven bouncing "pops" (6 frames each, then a 30-frame hold) to DOTTIE_TINY; pressed again
 *   (or a talk) he grows back the same way (A_2). Tiny:
 *   PIXL_STATE_SMALL (her own tiny-door and tiny-pipe gates let him in), PIXL_STATE_UNSEEN (field foes don't notice
 *   him), Tube Mode's low body (pixlMarioSmallBody: low passages, Tube Mode's own only with the Tube Curse), and he
 *   runs on deep water while moving (her marioAttr strips HIT_ATTR_DEEP_WATER: from a shore at most DOTTIE_DROP
 *   above it, never the boat's water, and not once he has stood still for DOTTIE_SINK frames: then he sinks, the
 *   game's own fall-in and return). A jump onto a foe: a first strike, the foe shrunk. Unlike Tube Mode he walks,
 *   talks and reads.
 * - Battle: Dot Pelt, Shrink, Tiny Mario (Super), Minimize (Ultra); the numbers in dottie.md. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <dolphin/pad.h>
#include "evt/evt_cmd.h" /* (before pixl.h: the pixlBtl* USER_FUNCs) */
#include "mario/mariost.h" /* gp */
#include "port/pixl.h"
#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/hitdrv.h"
#include "driver/npcdrv.h"
#include "eff/eff_ripple.h"
#include "eff/eff_spark.h"
#include "evt/evt_audience.h"
#include "evt/evt_story.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "party.h"
#include "system.h"

#define DOTTIE_DROP 30.0f    /* the highest shore she skims from: her tiny jump gets him back up that far */
#define DOTTIE_SINK 20       /* frames standing still on the water before he sinks */
/* Mario's size while tiny. Super Paper Mario shrinks him to 0.1 (its shrink: scale = (s0 - 0.1) k + 0.1,
 * k -> 0), but its camera zooms in on him as he shrinks (the 304x240 frame scaled with k); TTYD's field camera has no
 * such zoom, so at 0.1 he would be about 4 units tall (TTYD's Mario box is 20 x 37, SPM's 20 x 39: the same units),
 * a few pixels on screen. Kept at 0.35, the size the shots were judged at; the curve below is SPM's, ending here. */
#define DOTTIE_TINY 0.35f
#define DOTTIE_POP_FRAMES 6  /* each pop of the shrink / grow (SPM: 6) */
#define DOTTIE_HOLD 30       /* the hold after the last pop before control returns (SPM: 30) */
#define DOTTIE_POPS 11
#define DOTTIE_HEAD_UP 34.0f /* Dottie on Mario's head (full size; times his scale) */

/* ------------------------------------------------------------------------------------------------ battle */

/* a press as the move lands (ac_timing_a) */
#define DOT_AC_TIMED                                                                                          \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
#define DOT_AC_TIMED_WINDOW                                                                                   \
    CALL(pixlBtlAcPress, BTL_UNIT_SELF)                                                                       \
    CALL(btlevtcmd_ResultAC)
/* hold the stick left, let go when the light comes on (the game's ac_stick_keep_left set-up) */
#define DOT_AC_HOLD_LEFT                                                                                      \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                    \
    SUBTRACT(LW(0), 3)                                                                                        \
    SWITCH(LW(0))                                                                                             \
        CASE_LESS_OR_EQUAL(-2)                                                                                \
        SET_VALUE(LW(0), 280)                                                                                 \
        SET_VALUE(LW(1), 150)                                                                                 \
        CASE_EQUAL(-1)                                                                                        \
        SET_VALUE(LW(0), 240)                                                                                 \
        SET_VALUE(LW(1), 200)                                                                                 \
        CASE_EQUAL(0)                                                                                         \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 250)                                                                                 \
        CASE_EQUAL(1)                                                                                         \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 360)                                                                                 \
        CASE_DEFAULT                                                                                          \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 600)                                                                                 \
    END_SWITCH                                                                                                \
    CALL(btlevtcmd_AcSetParamAll, 2, LW(0), 0, 1, LW(1), EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)               \
    CALL(btlevtcmd_AcSetFlag, 3)                                                                              \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 19, 1, 60)
/* mash A to fill the gauge (the game's ac_repeatedly set-up); AcGetOutputParam 1: how full (0-100) */
#define DOT_AC_MASH                                                                                           \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                    \
    SUBTRACT(LW(0), 3)                                                                                        \
    SWITCH(LW(0))                                                                                             \
        CASE_LESS_OR_EQUAL(-2)                                                                                \
        SET_VALUE(LW(0), 270)                                                                                 \
        SET_VALUE(LW(1), 18)                                                                                  \
        SET_VALUE(LW(2), 22)                                                                                  \
        CASE_EQUAL(-1)                                                                                        \
        SET_VALUE(LW(0), 255)                                                                                 \
        SET_VALUE(LW(1), 17)                                                                                  \
        SET_VALUE(LW(2), 23)                                                                                  \
        CASE_EQUAL(0)                                                                                         \
        SET_VALUE(LW(0), 225)                                                                                 \
        SET_VALUE(LW(1), 16)                                                                                  \
        SET_VALUE(LW(2), 24)                                                                                  \
        CASE_EQUAL(1)                                                                                         \
        SET_VALUE(LW(0), 210)                                                                                 \
        SET_VALUE(LW(1), 15)                                                                                  \
        SET_VALUE(LW(2), 26)                                                                                  \
        CASE_DEFAULT                                                                                          \
        SET_VALUE(LW(0), 180)                                                                                 \
        SET_VALUE(LW(1), 14)                                                                                  \
        SET_VALUE(LW(2), 28)                                                                                  \
    END_SWITCH                                                                                                \
    CALL(btlevtcmd_AcSetParamAll, 1, LW(0), 178, LW(1), LW(2), 15, 46, EVT_NULLPTR)                           \
    CALL(btlevtcmd_AcSetGaugeParam, 45, 75, 100, 100)                                                         \
    CALL(btlevtcmd_AcSetFlag, 64)                                                                             \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 6, 1, 0)

#define DOT_BEGIN(declare)                                                                                    \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                                                              \
    IF_INT_EQUAL(LW(3), -1)                                                                                   \
        GOTO(99)                                                                                              \
    END_IF                                                                                                    \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))                                            \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                                                                 \
    declare CALL(btlevtcmd_WaitGuardMove)                                                                     \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)                                                       \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
#define DOT_ONE CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
#define DOT_ALL CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
#define DOT_NONE

#define DOT_END                                                                                               \
    LABEL(99)                                                                                                 \
    CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)                                                         \
    CALL(btlevtcmd_SetScale, BTL_UNIT_SELF, FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f))                            \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)                                                                    \
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)                                      \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)                                                         \
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)                                                              \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                             \
    RETURN

#define DOT_CAM_SELF                                                                                          \
    CALL(evt_btl_camera_set_mode, 0, 7)                                                                       \
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, BTL_UNIT_SELF)                                     \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_set_zoom, 0, 250)
#define DOT_CAM_TARGET                                                                                        \
    CALL(evt_btl_camera_set_mode, 0, 11)                                                                      \
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))                              \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_set_zoom, 0, 300)
#define DOT_CAM_STAGE                                                                                         \
    CALL(evt_btl_camera_set_mode, 0, 0)                                                                       \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_set_posoffset, 0, 0, 0, 0)
#define DOT_FACE_TARGET                                                                                       \
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))                       \
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
#define DOT_HOME(speed)                                                                                       \
    DOT_CAM_STAGE                                                                                             \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("R_1"), 1)                                                        \
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(speed))                                                 \
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))                                            \
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
#define DOT_ONE_DONE                                                                                          \
    IF_INT_EQUAL(LW(15), 0)                                                                                   \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)                                                   \
    END_IF                                                                                                    \
    CALL(btlevtcmd_StopAC)                                                                                    \
    CALL(evt_audience_ap_recovery)                                                                            \
    CALL(btlevtcmd_InviteApInfoReport)

/* One hit on LW(3)/LW(4) with weapon LW(12) (see pixl_slim_pc.c's: the same rules) */
#define DOT_HIT_EVT(name, flags)                                                                              \
    static EVT_BEGIN(name)                                                                                    \
        CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), flags, LW(6))                     \
        IF_INT_NOT_EQUAL(LW(6), 1)                                                                            \
            IF_INT_EQUAL(LW(6), 3)                                                                            \
                CALL(btlevtcmd_StartAvoid, LW(3), 38)                                                         \
            END_IF                                                                                            \
            IF_INT_EQUAL(LW(6), 6)                                                                            \
                CALL(btlevtcmd_StartAvoid, LW(3), 39)                                                         \
            END_IF                                                                                            \
            IF_INT_EQUAL(LW(6), 2)                                                                            \
                CALL(btlevtcmd_StartAvoid, LW(3), 40)                                                         \
            END_IF                                                                                            \
            SET_VALUE(LW(5), -1)                                                                              \
            RETURN                                                                                            \
        END_IF                                                                                                \
        CALL(btlevtcmd_GetResultAC, LW(0))                                                                    \
        IF_BITS_SET(LW(0), 2)                                                                                 \
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), (flags) | DAMAGE_FLAG_AC_SUCCESS, LW(5)) \
            CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))                                                 \
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))                                      \
            IF_INT_GREATER_OR_EQUAL(LW(6), 0)                                                                 \
                CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))                                   \
                CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))                                        \
                ADD(LW(15), 1)                                                                                \
            END_IF                                                                                            \
        ELSE                                                                                                  \
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), flags, LW(5))                    \
        END_IF                                                                                                \
        RETURN                                                                                                \
    EVT_END()

DOT_HIT_EVT(sDotHit, 0)
DOT_HIT_EVT(sDotHitLast, DAMAGE_FLAG_LAST_HIT)

/* dottieSparkle(unit, count): a ring of TTYD's own sparks about the unit (her shrink's look) */
static USER_FUNC(dottieSparkle) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* u = wp != NULL ? BattleGetUnitPtr(wp, BattleTransID(event, evtGetValue(event, event->args[0]))) : NULL;
    const int n = evtGetValue(event, event->args[1]);
    int i;
    (void)isFirstCall;
    if (u == NULL) {
        return EVT_RETURN_DONE;
    }
    for (i = 0; i < n; i++) {
        const float a = 6.2831853f * (float)i / (float)(n > 0 ? n : 1);
        portSparkOnceEntry(0, u->position.x + 18.0f * cosf(a), u->position.y + 15.0f + 10.0f * sinf(a),
                      u->position.z + 5.0f);
    }
    return EVT_RETURN_DONE;
}

/* dottieWeapon(weapon, kind, value): weapon := a copy (one per kind) set from the action command's result:
 * kind 0 Shrink (value: done right), 1 Tiny Mario (value: done right), 2 Minimize (value: the gauge, 0-100) */
static USER_FUNC(dottieWeapon) {
    static BattleWeapon sCopy[3];
    const BattleWeapon* src = (const BattleWeapon*)evtGetValue(event, event->args[0]);
    const int kind = evtGetValue(event, event->args[1]);
    const int value = evtGetValue(event, event->args[2]);
    BattleWeapon* w;
    (void)isFirstCall;
    if (src == NULL || kind < 0 || kind > 2) {
        return EVT_RETURN_DONE;
    }
    w = &sCopy[kind];
    if (src != w) {
        memcpy(w, src, sizeof(*w));
    }
    if (kind == 0) {
        w->sizeChangeChance = (u8)(value ? 100 : 50);
        w->sizeChangeTime = (s8)(value ? 4 : 3);
        pixlLog(PIXL_DOTTIE, "shrink: %d%% for %d turns", w->sizeChangeChance, w->sizeChangeTime);
    } else if (kind == 1) {
        w->dodgyTime = (s8)(value ? 3 : 2);
        w->sizeChangeTime = w->dodgyTime;
        pixlLog(PIXL_DOTTIE, "tiny Mario: dodgy and tiny for %d turns", w->dodgyTime);
    } else {
        const int v = value < 0 ? 0 : value > 100 ? 100 : value;
        w->sizeChangeChance = (u8)(60 + v * 40 / 100);
        w->sizeChangeTime = (s8)(v >= 100 ? 3 : 2);
        pixlLog(PIXL_DOTTIE, "minimize: %d%% for %d turns", w->sizeChangeChance, w->sizeChangeTime);
    }
    evtSetValue(event, event->args[0], (EvtWord)w);
    return EVT_RETURN_DONE;
}

/* Dot Pelt (0 FP). Dottie, a speck, darts at one foe and pelts it: a press (ac_timing_a) as each peck lands keeps
 * it going, up to 3 pecks (Super 4, Ultra 5); a missed press is the last. 1 per peck. Any foe (she flies). */
static EVT_BEGIN(sDotPeltEvt)
    DOT_BEGIN(DOT_ONE)
    DOT_CAM_SELF
    DOT_FACE_TARGET
    CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Dot Pelt"))
    SET_VALUE(LW(15), 0)
    SET_VALUE(LW(10), 0)
    CALL(pixlBtlRank, LW(11))
    ADD(LW(11), 3)
    /* up to the foe's face */
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("R_1"), 1)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(6), LW(7), LW(8))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(6), 40)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 0, -1, 0)
    DOT_CAM_TARGET
    LABEL(20)
    DOT_AC_TIMED
    WAIT_FRAMES(1)
    CALL(btlevtcmd_StartAC, 1)
    /* the peck: a quick spin in and out */
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("A_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN_FAST)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(6), LW(7), LW(8))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(6), 8)
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.5f))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 12, -1)
    DOT_AC_TIMED_WINDOW
    CALL(btlevtcmd_GetResultAC, LW(9))
    ADD(LW(10), 1)
    IF_INT_GREATER_OR_EQUAL(LW(10), LW(11))
        GOTO(30)
    END_IF
    IF_BITS_SET(LW(9), 2)
    ELSE
        GOTO(30)
    END_IF
    CALL_CHILD(sDotHit)
    CALL(btlevtcmd_StopAC)
    CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Dot Pelt: a peck"))
    IF_INT_EQUAL(LW(5), -1)
        GOTO(40)
    END_IF
    /* back off a step for the next */
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(6), LW(7), LW(8))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(6), 36)
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 10, -1)
    GOTO(20)
    LABEL(30)
    CALL_CHILD(sDotHitLast)
    CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Dot Pelt: the last peck"))
    LABEL(40)
    IF_INT_EQUAL(LW(5), -1)
        CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("O_2"), 1)
        CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_FLINCH)
        WAIT_FRAMES(20)
    END_IF
    DOT_ONE_DONE
    DOT_HOME(6.0f)
    DOT_END
EVT_END()

/* Shrink (3 FP). Dottie flies over the foe and casts (A_1), a ring of sparks closing on it; the press as it closes
 * (ac_timing_a): Tiny for 4 turns, else a 50% chance of 3. A light touch (1 damage) carries it. */
static EVT_BEGIN(sShrinkEvt)
    DOT_BEGIN(DOT_ONE)
    DOT_CAM_SELF
    DOT_FACE_TARGET
    CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Shrink"))
    SET_VALUE(LW(15), 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("R_1"), 1)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(6), LW(7), LW(8))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(6), 30)
    ADD(LW(7), 30)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 0, -1, 0)
    DOT_CAM_TARGET
    DOT_AC_TIMED
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("A_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
    WAIT_FRAMES(1)
    CALL(btlevtcmd_StartAC, 1)
    CALL(dottieSparkle, LW(3), 8)
    WAIT_FRAMES(10)
    CALL(dottieSparkle, LW(3), 6)
    DOT_AC_TIMED_WINDOW
    CALL(btlevtcmd_GetResultAC, LW(9))
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_FLASH)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, STRING("SFX_F_MINI_SYUKUSYO1"), STRING("SFX_CONDITION_MINIMINI1"))
    IF_BITS_SET(LW(9), 2)
        CALL(dottieWeapon, LW(12), 0, 1)
    ELSE
        CALL(dottieWeapon, LW(12), 0, 0)
    END_IF
    CALL_CHILD(sDotHitLast)
    DOT_ONE_DONE
    DOT_HOME(5.0f)
    DOT_END
EVT_END()

/* Tiny Mario (4 FP, Super), on Mario. Dottie hops onto Mario's head (A_1) and shrinks him: hold the stick left and
 * let go at the light. Mario Tiny (his attack down) and Dodgy, foes can hardly see him: 3 turns done right, else 2. */
static EVT_BEGIN(sTinyMarioEvt)
    DOT_BEGIN(DOT_NONE)
    DOT_CAM_SELF
    CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Tiny Mario"))
    DOT_AC_HOLD_LEFT
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("W_1"), 1)
    CALL(btlevtcmd_GetPos, LW(3), LW(6), LW(7), LW(8))
    ADD(LW(7), 40)
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.5f))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 24, -1)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("A_1"), 1)
    WAIT_FRAMES(1)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(9))
    CALL(btlevtcmd_StopAC)
    CALL(dottieSparkle, LW(3), 10)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, STRING("SFX_F_MINI_SYUKUSYO1"), STRING("SFX_CONDITION_MINIMINI1"))
    IF_BITS_SET(LW(9), 2)
        CALL(dottieWeapon, LW(12), 1, 1)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_SELF, 0, LW(6))
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    ELSE
        CALL(dottieWeapon, LW(12), 1, 0)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    WAIT_FRAMES(30)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("W_1"), 1)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 24, -1)
    DOT_END
EVT_END()

/* Minimize (6 FP, Ultra). Dottie rises over the stage, spinning (A_1), and mashing A fills her power: every foe
 * takes 1 and is shrunk, the chance 60% + the gauge's share (100% full), 2 turns (3 full); A_2 to finish. */
static EVT_BEGIN(sMinimizeEvt)
    DOT_BEGIN(DOT_ALL)
    DOT_CAM_STAGE
    CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Minimize"))
    SET_VALUE(LW(15), 0)
    DOT_AC_MASH
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(6), LW(7), LW(8))
    ADD(LW(7), 50)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("A_1"), 1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(3.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 0, -1, 0)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN)
    WAIT_FRAMES(1)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_AcGetOutputParam, 1, LW(10))
    CALL(btlevtcmd_StopAC)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_FLASH)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("A_2"), 1)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, STRING("SFX_F_MINI_SYUKUSYO1"), STRING("SFX_CONDITION_MINIMINI1"))
    CALL(dottieWeapon, LW(12), 2, LW(10))
    LABEL(10)
    CALL(dottieSparkle, LW(3), 6)
    CALL_CHILD(sDotHitLast)
    WAIT_FRAMES(8)
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    IF_INT_NOT_EQUAL(LW(3), -1)
        GOTO(10)
    END_IF
    IF_INT_GREATER_OR_EQUAL(LW(10), 100)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, 0, LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), 0)
        ADD(LW(15), 1)
    END_IF
    DOT_ONE_DONE
    DOT_HOME(4.0f)
    DOT_END
EVT_END()

#define DOT_FOE_CLASS                                                                                         \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |            \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS)
#define DOT_MARIO_CLASS                                                                                       \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OPPOSING_ALLIANCE |       \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE)

static BattleWeapon sDotPelt = {
    .name = "pixl_dottie_pelt",
    .description = "pixl_dottie_pelt_desc",
    .baseAccuracy = 100,
    .reserved_14 = 1.0f,
    .stylishCommandMultiplier = 1,
    .reserved_19 = 1,
    .bingoSlotChance = 100,
    .reserved_1B = 50,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv,
    .hpDamageWork = {1, 1, 1, 1, 1, 1, 0, 0},
    .targetClassFlags = DOT_FOE_CLASS | TARGET_CLASS_SINGLE,
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE,
    .element = ELEMENT_NORMAL,
    .acLevel = 3,
    .reserved_6F = 2,
    .acHelpMsg = "pixl_ac_press",
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_USABLE_IF_CONFUSED |
               SPECIAL_UNGUARDABLE,
    .counterResistFlags = 0,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM,
    .attackEvtScript = sDotPeltEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0},
};

static BattleWeapon sShrink = {
    .name = "pixl_dottie_shrink",
    .description = "pixl_dottie_shrink_desc",
    .baseAccuracy = 100,
    .baseFpCost = 3,
    .reserved_14 = 1.0f,
    .stylishCommandMultiplier = 1,
    .reserved_19 = 1,
    .bingoSlotChance = 100,
    .reserved_1B = 50,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv,
    .hpDamageWork = {1, 1, 1, 1, 1, 1, 0, 0},
    .targetClassFlags = DOT_FOE_CLASS | TARGET_CLASS_SINGLE,
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE,
    .element = ELEMENT_NORMAL,
    .acLevel = 3,
    .reserved_6F = 2,
    .acHelpMsg = "pixl_ac_press",
    .special = SPECIAL_UNGUARDABLE,
    .counterResistFlags = COUNTER_RESIST_ALL,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM,
    .sizeChangeChance = 50,
    .sizeChangeTime = 3,
    .sizeChangeStrength = -2,
    .attackEvtScript = sShrinkEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0},
};

static BattleWeapon sTinyMario = {
    .name = "pixl_dottie_tiny",
    .description = "pixl_dottie_tiny_desc",
    .baseAccuracy = 100,
    .baseFpCost = 4,
    .reserved_14 = 1.0f,
    .stylishCommandMultiplier = 1,
    .reserved_19 = 5,
    .bingoSlotChance = 100,
    .reserved_1B = 50,
    .targetClassFlags = DOT_MARIO_CLASS,
    .targetPropertyFlags = TARGET_PROP_START_OWN_SIDE,
    .element = ELEMENT_NORMAL,
    .acLevel = 3,
    .reserved_6F = 2,
    .acHelpMsg = "pixl_ac_left_gauge",
    .special = SPECIAL_ALWAYS_HITS | SPECIAL_UNGUARDABLE,
    .counterResistFlags = COUNTER_RESIST_ALL,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM,
    .dodgyChance = 100,
    .dodgyTime = 2,
    .sizeChangeChance = 100,
    .sizeChangeTime = 2,
    .sizeChangeStrength = -2,
    .attackEvtScript = sTinyMarioEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0},
};

static BattleWeapon sMinimize = {
    .name = "pixl_dottie_minimize",
    .description = "pixl_dottie_minimize_desc",
    .baseAccuracy = 100,
    .baseFpCost = 6,
    .reserved_14 = 1.0f,
    .stylishCommandMultiplier = 1,
    .reserved_19 = 1,
    .bingoSlotChance = 100,
    .reserved_1B = 50,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv,
    .hpDamageWork = {1, 1, 1, 1, 1, 1, 0, 0},
    .targetClassFlags = DOT_FOE_CLASS | TARGET_CLASS_MULTIPLE,
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE,
    .element = ELEMENT_NORMAL,
    .acLevel = 3,
    .reserved_6F = 2,
    .acHelpMsg = "pixl_ac_mash_a",
    .special = SPECIAL_UNGUARDABLE,
    .counterResistFlags = COUNTER_RESIST_ALL,
    .targetWeightFlags = TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM,
    .sizeChangeChance = 60,
    .sizeChangeTime = 2,
    .sizeChangeStrength = -2,
    .attackEvtScript = sMinimizeEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0},
};

/* the first strike from the field (tiny Mario jumping onto a foe): a peck and the foe shrunk for 2 turns */
static BattleWeapon sPipStomp = {
    .name = "pixl_dottie_pelt",
    .description = "pixl_dottie_pelt_desc",
    .baseAccuracy = 100,
    .reserved_14 = 1.0f,
    .stylishCommandMultiplier = 1,
    .reserved_19 = 1,
    .bingoSlotChance = 100,
    .reserved_1B = 50,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv,
    .hpDamageWork = {1, 1, 1, 1, 1, 1, 0, 0},
    .targetClassFlags = DOT_FOE_CLASS | TARGET_CLASS_SINGLE,
    .targetPropertyFlags = TARGET_PROP_FRONTMOST | TARGET_PROP_START_OPPOSING_SIDE,
    .element = ELEMENT_NORMAL,
    .reserved_6F = 2,
    .special = SPECIAL_BADGE_BUFFABLE,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
    .sizeChangeChance = 100,
    .sizeChangeTime = 2,
    .sizeChangeStrength = -2,
    .attackEvtScript = sShrinkEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0},
};

/* ------------------------------------------------------------------------------------------------ the field */

enum { STEP_HOP, STEP_SHRINK, STEP_TINY, STEP_GROW };

/* SPM's pops (its shrink, rounded to 0.001): k = 1 - 0.25 (n/2 + 1) + 0.1 (n/2 + n&1), a step down and a little bounce
 * back up each; the grow is its mirror. Mario's scale is DOTTIE_TINY + (1 - DOTTIE_TINY) k. */
static const float kShrinkPops[DOTTIE_POPS] = {0.75f, 0.85f, 0.6f, 0.7f, 0.45f, 0.55f, 0.3f, 0.4f, 0.15f, 0.25f, 0.0f};
static const float kGrowPops[DOTTIE_POPS] = {0.25f, 0.15f, 0.4f, 0.3f, 0.55f, 0.45f, 0.7f, 0.6f, 0.85f, 0.75f, 1.0f};

static float popScale(float k) {
    return DOTTIE_TINY + (1.0f - DOTTIE_TINY) * k;
}

/* the room where her tiny ability is refused (none yet: the framework's water and body rules decide) */
static int dottieRefused(const MarioWork* m) {
    return m == NULL || (m->flags & (MARIO_FLAG_IS_JUMPING | MARIO_FLAG_IS_FALLING));
}

/* a ring of TTYD's own sparks round Mario */
static void dottieSparks(const MarioWork* m, float scale) {
    int i;
    for (i = 0; i < 6; i++) {
        const float a = 6.2831853f * (float)i / 6.0f;
        portSparkOnceEntry(0, m->position.x + 16.0f * cosf(a), m->position.y + 18.0f * scale + 8.0f * sinf(a),
                      m->position.z + 4.0f);
    }
}

/* Dottie on Mario's head, scaled with him */
static void dottiePlace(PixlField* f, float rate) {
    MarioWork* m = f->mario;
    PartyEntry* p = f->party;
    const float s = f->work[0];
    const float tx = m->position.x, ty = m->position.y + DOTTIE_HEAD_UP * s, tz = m->position.z + 2.0f;
    p->position.x += (tx - p->position.x) * rate;
    p->position.y += (ty - p->position.y) * rate;
    p->position.z += (tz - p->position.z) * rate;
}

static void dottieScale(PixlField* f, float s) {
    f->work[0] = s;
    pixlMarioScale(s);
    /* she shrinks with him, never past half her size (a dot on his cap) */
    {
        const float d = s < 0.5f ? 0.5f : s;
        pixlFieldFxSet(f, 0.0f, 0.0f, 0.0f, d, d, d, 0.0f, 0.0f, 0.0f);
    }
}

/* a field foe tiny Mario lands on: the first strike's target */
static NpcEntry* dottieFoeUnder(const MarioWork* m) {
    NpcWork* w = npcGetWorkPtr();
    int i;
    if (w == NULL || w->entries == NULL) {
        return NULL;
    }
    for (i = 0; i < w->total; i++) {
        NpcEntry* n = &w->entries[i];
        float dx, dz, dy;
        if ((n->flags & (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY)) !=
                (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY) ||
            (n->flags & NPC_FLAG_INTANGIBLE)) {
            continue;
        }
        dx = n->position.x - m->position.x;
        dz = n->position.z - m->position.z;
        dy = m->position.y - n->position.y;
        if (dx * dx + dz * dz < 16.0f * 16.0f && dy > 0.0f && dy < 40.0f) {
            return n;
        }
    }
    return NULL;
}

static int dottieStart(PixlField* f) {
    if (dottieRefused(f->mario) || f->party == NULL) {
        return 0;
    }
    f->step = STEP_HOP;
    f->iwork[0] = 0; /* frames in this step */
    f->iwork[1] = 0; /* the pop (0..DOTTIE_POPS; DOTTIE_POPS: the hold) */
    f->iwork[2] = 0; /* first strike sent */
    f->iwork[3] = 0; /* frames since a ripple */
    f->work[0] = 1.0f;
    pixlFieldAnim(f, "A_1", 1);
    pixlFieldFx(f, PIXL_FX_STRETCH);
    pixlLog(PIXL_DOTTIE, "hops onto Mario's head");
    return 1;
}

/* --- the water: tiny and moving, deep water is a floor (SPM: "walk on water as long as you keep moving") */
static struct {
    int on;           /* tiny now: she may skim */
    int still;        /* frames Mario hasn't moved */
    int skimming;     /* he's on the water now (for the log) */
    float lastX, lastZ;
    float shoreY;     /* the last floor he stood on out of the water */
    char shoreMap[16];
} sWater;

/* the boat's water (Pirate's Grotto's rooms, Boat Mode): never hers, as the game's puzzles there want the boat */
static int dottieBoatWater(const MarioWork* m) {
    return (gp != NULL && strncmp(gp->currentMapName, "dou_", 4) == 0) ||
           (m != NULL && m->currMotionId == MARIO_MOTION_SHIP);
}

/* PixlDef.marioAttr: the floor Mario stands on's attributes while Dottie is out (the attr kept) */
static int dottieMarioAttr(int attr, const char* hitName) {
    const MarioWork* m = marioGetPtr();
    (void)hitName;
    if (!sWater.on || m == NULL || !(attr & HIT_ATTR_DEEP_WATER) || dottieBoatWater(m)) {
        return attr;
    }
    /* standing still too long: he sinks (the game's own fall-in and return) */
    if (sWater.still >= DOTTIE_SINK) {
        if (sWater.skimming) {
            sWater.skimming = 0;
            pixlLog(PIXL_DOTTIE, "stood still on the water: Mario sinks");
        }
        return attr;
    }
    /* only from a shore her tiny jump gets him back up to */
    if (gp == NULL || strcmp(sWater.shoreMap, gp->currentMapName) != 0 || sWater.shoreY - m->position.y > DOTTIE_DROP) {
        return attr;
    }
    if (!sWater.skimming) {
        sWater.skimming = 1;
        pixlLog(PIXL_DOTTIE, "runs on the water at %.0f %.0f %.0f", m->position.x, m->position.y, m->position.z);
    }
    return attr & ~HIT_ATTR_DEEP_WATER;
}

/* each tiny frame: is he moving, and the last shore */
static void dottieWaterFrame(const MarioWork* m) {
    const float dx = m->position.x - sWater.lastX, dz = m->position.z - sWater.lastZ;
    sWater.still = dx * dx + dz * dz > 0.01f ? 0 : sWater.still + 1;
    sWater.lastX = m->position.x;
    sWater.lastZ = m->position.z;
    if (m->hitobjStandOn != NULL && !(hitGetAttr(m->hitobjStandOn) & HIT_ATTR_DEEP_WATER) &&
        !(m->flags & (MARIO_FLAG_IS_JUMPING | MARIO_FLAG_IS_FALLING))) {
        sWater.shoreY = m->position.y;
        sWater.skimming = 0;
        if (gp != NULL) {
            memcpy(sWater.shoreMap, gp->currentMapName, sizeof(sWater.shoreMap));
            sWater.shoreMap[sizeof(sWater.shoreMap) - 1] = '\0';
        }
    }
}

static void dottieWaterOn(const MarioWork* m, int on) {
    sWater.on = on;
    sWater.still = 0;
    sWater.skimming = 0;
    if (on && m != NULL) {
        sWater.lastX = m->position.x;
        sWater.lastZ = m->position.z;
        sWater.shoreY = m->position.y;
        if (gp != NULL) {
            memcpy(sWater.shoreMap, gp->currentMapName, sizeof(sWater.shoreMap));
            sWater.shoreMap[sizeof(sWater.shoreMap) - 1] = '\0';
        }
    }
}

static void dottieBeginGrow(PixlField* f, const char* why) {
    pixlStateSet(PIXL_STATE_SMALL | PIXL_STATE_UNSEEN, 0);
    dottieWaterOn(f->mario, 0);
    pixlMarioSmallBody(0);
    pixlFieldAnim(f, "A_2", 1);
    pixlSfx("SFX_F_MINI_KAKUDAI1", "SFX_CONDITION_DEKADEKA1");
    f->step = STEP_GROW;
    f->iwork[0] = 0;
    f->iwork[1] = 0;
    pixlLog(PIXL_DOTTIE, "Mario grows back (%s)", why);
}

static int dottieFrame(PixlField* f) {
    MarioWork* m = f->mario;
    const unsigned pressed = pixlPadPressed();
    f->iwork[0]++;
    switch (f->step) {
    case STEP_HOP:
        dottiePlace(f, 0.3f);
        if (f->iwork[0] >= 12) {
            pixlSfx("SFX_F_MINI_SYUKUSYO1", "SFX_CONDITION_MINIMINI1");
            dottieSparks(m, 1.0f);
            f->step = STEP_SHRINK;
            f->iwork[0] = 0;
            f->iwork[1] = 0;
        }
        break;
    case STEP_SHRINK:
        dottiePlace(f, 0.6f);
        if (f->iwork[1] < DOTTIE_POPS && f->iwork[0] >= DOTTIE_POP_FRAMES) {
            dottieScale(f, popScale(kShrinkPops[f->iwork[1]]));
            pixlFieldFx(f, PIXL_FX_SQUASH);
            f->iwork[0] = 0;
            f->iwork[1]++;
        } else if (f->iwork[1] >= DOTTIE_POPS && f->iwork[0] >= DOTTIE_HOLD) {
            pixlStateSet(PIXL_STATE_SMALL | PIXL_STATE_UNSEEN, 1);
            pixlMarioSmallBody(1);
            dottieWaterOn(m, 1);
            pixlFieldAnim(f, "S_1", 1);
            f->step = STEP_TINY;
            f->iwork[0] = 0;
            pixlLog(PIXL_DOTTIE, "Mario is tiny");
            /* (no Ms. Mowz find in her place: her line and search read as Ms. Mowz, not Dottie;
               nothing in the story needs it) */
        }
        break;
    case STEP_TINY: {
        const float mario[3] = {m->position.x, m->position.y, m->position.z};
        dottiePlace(f, 0.6f);
        dottieWaterFrame(m);
        if (f->frame > 2 && (pressed & PAD_BUTTON_X)) {
            if (sWater.skimming) {
                pixlSfx(NULL, "SFX_SYS_MENU_NG1"); /* (not on the water: he'd sink at once) */
                break;
            }
            dottieBeginGrow(f, "pressed again");
            break;
        }
        if (pixlGateHit(PIXL_GATE_SMALL, mario, 18.0f) > 0) {
            pixlLog(PIXL_DOTTIE, "into a tiny door");
        }
        /* a ripple under each few steps on the water (TTYD's own) */
        if (m->hitobjStandOn != NULL && (hitGetAttr(m->hitobjStandOn) & HIT_ATTR_DEEP_WATER) && ++f->iwork[3] >= 8) {
            f->iwork[3] = 0;
            effRippleEntry(0, m->position.x, m->position.y, m->position.z);
        }
        /* a jump onto a foe: Pip Stomp, the first strike */
        if (!f->iwork[2] && (m->flags & MARIO_FLAG_IS_FALLING)) {
            NpcEntry* foe = dottieFoeUnder(m);
            if (foe != NULL && pixlFirstStrike(foe, &sPipStomp)) {
                f->iwork[2] = 1;
                pixlLog(PIXL_DOTTIE, "a pip stomp: first strike");
            }
        }
        break;
    }
    case STEP_GROW:
        dottiePlace(f, 0.6f);
        if (f->iwork[1] < DOTTIE_POPS && f->iwork[0] >= DOTTIE_POP_FRAMES) {
            dottieScale(f, popScale(kGrowPops[f->iwork[1]]));
            pixlFieldFx(f, PIXL_FX_STRETCH);
            f->iwork[0] = 0;
            f->iwork[1]++;
        } else if (f->iwork[1] >= DOTTIE_POPS && f->iwork[0] >= DOTTIE_HOLD) {
            return PIXL_DONE;
        }
        break;
    }
    return PIXL_RUN;
}

static void dottieEnd(PixlField* f) {
    pixlStateSet(PIXL_STATE_SMALL | PIXL_STATE_UNSEEN, 0);
    dottieWaterOn(NULL, 0);
    pixlMarioSmallBody(0);
    pixlMarioScale(1.0f);
    pixlFieldFxSet(f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    pixlFieldAnim(f, NULL, 0);
    f->work[0] = 1.0f;
}

/* ------------------------------------------------------------------------------------------------ gates */

/* A tiny pipe (TTYD's own small green pipe a/MOBJ_GreenPipe_ks at 2, its file being in tenths: half Mario's height;
 * it stays once gone into. Super Paper Mario's n_dokan, once used here, is its pipe-worker NPC, not a pipe) or a tiny
 * door: full-size Mario can't get in (block: the barrier keeps him out), tiny Mario walks in and the reward pops out where it stood. The doors are
 * Super Paper Mario's paper-door card a/OFF_doorL dressed as its rooms dress it, with a door picture: TTYD's own, from
 * a room of the disc at run time ("OFF_doorL@<map>/<texture>", spm_models_pc.c tplDress; bare, the card shows a
 * developer's test picture and is refused), stood up door-shaped (stretchY: the card is 64 x 48). Each spot is on the
 * room's GameCube floor, clear of its exits, NPCs and puzzles (pixlv2_dottie_gate_<n> walks there and goes in). Gate 5
 * (muj_00) was to be out on the water, but the beach stands 65 above the sea (DOTTIE_DROP is 30): it is on the sand. */
static const PixlGate kGates[] = {
    /* Petal Meadows, the field of pipes: a tiny one at the back, just west of the west pipe */
    {"hei_13", 0, PIXL_GATE_SMALL, 1, 0, 70.0f, 0.0f, -110.0f, 14.0f, 30.0f, 0.0f, 2.0f, "ttyd:MOBJ_GreenPipe_ks", "S_1", NULL, 1,
     ITEM_MINI_MR_MINI, -1, -1, NULL},
    /* Rogueport's west side: a tiny door at the foot of the timber house on the back street, facing the street
       (Petalburg's red door picture) */
    {"gor_03", 1, PIXL_GATE_SMALL, 1, 0, 148.0f, 0.0f, -218.0f, 14.0f, 30.0f, 0.0f, 0.12f, "OFF_doorL@nok_01/nok_doa_02", "Z_1", "A_1", 1,
     -20, -1, -1, NULL, 2.6f},
    /* the Great Tree, the Puni shop: a Puni-sized door in the trunk wall right of the counter (Mario's house's
       leafy door picture) */
    {"mri_07", 2, PIXL_GATE_SMALL, 1, 0, 255.0f, 0.0f, -29.0f, 14.0f, 30.0f, 0.0f, 0.12f, "OFF_doorL@aaa_00/aaa_door", "Z_1", "A_1", 1,
     ITEM_HONEY_SYRUP, STORY_STG2_00_BOGGLY_WOODS, -1, NULL, 2.6f},
    /* the Glitz Pit's storage room: a tiny pipe tucked in the corner of the blue container stack */
    {"tou_06", 3, PIXL_GATE_SMALL, 1, 0, 124.0f, 0.0f, -74.0f, 14.0f, 30.0f, 0.0f, 2.0f, "ttyd:MOBJ_GreenPipe_ks", "S_1", NULL, 1,
     ITEM_SLOW_SHROOM, STORY_STG3_00_WELCOME_TO_GLITZVILLE, -1, NULL},
    /* Twilight Town's east side: a tiny door at the base of a villager's house, right of its fence (Creepy
       Steeple's iron-strapped door picture) */
    {"usu_01", 4, PIXL_GATE_SMALL, 1, 0, -62.0f, 0.0f, -172.0f, 14.0f, 30.0f, 0.0f, 0.12f, "OFF_doorL@jin_00/jin_tobira01", "Z_1", "A_1", 1,
     ITEM_JAMMIN_JELLY, STORY_STG4_00_WELCOME_TO_STAGE_4, -1, NULL, 2.6f},
    /* Keelhaul Key's beach: a tiny pipe on the sand by the water's edge */
    {"muj_00", 5, PIXL_GATE_SMALL, 1, 0, 1100.0f, 35.0f, -560.0f, 14.0f, 30.0f, 0.0f, 2.0f, "ttyd:MOBJ_GreenPipe_ks", "S_1", NULL, 1,
     ITEM_LIFE_SHROOM, STORY_STG5_00_LOGBOOK, -1, NULL},
};

/* ------------------------------------------------------------------------------------------------ anims, text */

/* Dottie's own anims for the host's kinds (FRY_mini: Z_1 S_1 W_1 R_1 N_1 T_1 A_1 A_2 O_1 O_2) */
static const PixlAnimMap kAnims[] = {
    {"S", "S_1", PIXL_FX_BOB},    {"W", "W_1", 0},
    {"R", "R_1", 0},              {"T", "T_1", 0},
    {"N", "N_1", PIXL_FX_SWAY},   {"D", "O_2", PIXL_FX_FLINCH},
    {"Y", "O_2", PIXL_FX_WOBBLE}, {"X", "O_2", PIXL_FX_WOBBLE},
    {"A", "A_1", 0},
};

static void dottieInit(void) {
    pixlMsg("pixl_dottie_ac_pelt", "Press A just as each peck lands to keep pecking!");
    pixlMsg("pixl_dottie_ac_shrink", "Press A just as the sparkles close in!");
    pixlMsg("pixl_dottie_ac_tiny", "Hold the Control Stick left and let go when the light comes on!");
    pixlMsg("pixl_dottie_ac_minimize", "Press A as fast as you can to fill the gauge!");
    pixlMsg("pixl_dottie_gate", "That's way too small to fit through...");
}

const PixlDef gPixl_dottie = {
    .which = PIXL_DOTTIE,
    .name = "dottie",
    .fieldMode = PIXL_FIELD_OWN,
    .fieldStart = dottieStart,
    .fieldFrame = dottieFrame,
    .fieldEnd = dottieEnd,
    .stateWhileUsing = 0, /* (set once tiny: pixlStateSet) */
    .gates = kGates,
    .gateCount = (int)(sizeof(kGates) / sizeof(kGates[0])),
    .moves = {{"pixl_dottie_pelt", "Dot Pelt", "Dottie pecks an enemy. Press A as each peck lands for more.",
               &sDotPelt},
              {"pixl_dottie_shrink", "Shrink", "Shrink an enemy to weaken its attacks. Press A as the sparkles close.",
               &sShrink},
              {"pixl_dottie_tiny", "Tiny Mario", "Shrink Mario: enemies can hardly see him, but his attacks are weaker.",
               &sTinyMario},
              {"pixl_dottie_minimize", "Minimize", "Shrink every enemy. Mash A to make it stick.", &sMinimize}},
    .anims = kAnims,
    .animCount = (int)(sizeof(kAnims) / sizeof(kAnims[0])),
    .helpEn = "Dottie, the tiny Pixl. She shrinks you: walk into tiny doors and pipes, go unseen by foes, and run on "
              "water while you keep moving.",
    .fieldHelpEn = "Shrink, and press again to grow back. Tiny, foes can't see you and you can run on water.",
    .init = dottieInit,
    .marioAttr = dottieMarioAttr,
    /* players 3 and 4: she shrinks Mario himself (his scale, his body, his states): from a companion, the buzzer */
    .companionOk = 0,
};
