/* Slim, a full partner of its own (Pixls v2: the framework in
 * port/include/port/pixl.h). Owned by its Pixl writer: only this file,
 * port/assets/lang/<code>/pixl-slim.txt and its rows change for it.
 *
 * Super Paper Mario's Slim (FRY_slit) turns Mario sideways: paper-thin, he slips through narrow gaps, and while he
 * stands still nothing can touch him. Here, in Vivian's place:
 *
 * - Field, the partner button: Slim darts in front of Mario and both turn edge-on (a 30-frame turn, as SPM's own
 *   p_slit turn takes; Mario's own TTYD model turned by pixlMarioFx, never a partner's motion). Pressed again, a
 *   jump or leaving the ground turns them back. Still for 8 frames: untouchable and unseen (PIXL_STATE_HIDDEN, and
 *   Vivian's hide checks through pixlEmitHide: the crows of usu_00/01, the parrot of jin_08, jin_10, the fire bars
 *   of las_04, las_05, las_18). Moving: paper-thin (PIXL_STATE_THIN): his own laser-curtain gates let him by.
 *   Paper Mode's own slits (HIT_ATTR_PAPER_SLIT) stay the Paper Curse's: Slim never puts Mario in MARIO_MOTION_SLIT.
 *   Walking sideways into a field foe: a first strike, Slim's Slice at one cut.
 * - Battle: Slice, Sideways, Slip Through (Super), Close Shave (Ultra); the numbers in slim.md. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <dolphin/pad.h>
#include "evt/evt_cmd.h" /* (before pixl.h: the pixlBtl* USER_FUNCs) */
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
#include "driver/npcdrv.h"
#include "eff/eff_spark.h"
#include "evt/evt_audience.h"
#include "evt/evt_story.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "party.h"

#define SLIM_TURN_FRAMES 30 /* SPM's own turn (p_slit PM_S_1A / PM_S_1C: 30 frames each way) */
#define SLIM_STILL_FRAMES 8 /* no step for this long: "stay still", untouchable */
#define SLIM_FRONT 14.0f    /* Slim in front of Mario (toward the camera) */
#define SLIM_UP 18.0f       /* at Mario's chest */

/* ------------------------------------------------------------------------------------------------ battle */

/* the action commands (TTYD's own; the same set-ups the game's partners use) */
/* a press as the move lands (ac_timing_a) */
#define SLIM_AC_TIMED                                                                                         \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
#define SLIM_AC_TIMED_WINDOW                                                                                  \
    CALL(pixlBtlAcPress, BTL_UNIT_SELF)                                                                       \
    CALL(btlevtcmd_ResultAC)
/* hold the stick left, let go when the light comes on ("hold still"; the game's ac_stick_keep_left set-up) */
#define SLIM_AC_HOLD_LEFT                                                                                     \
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

/* the start of a move: the target(s), the weapon in LW(12) */
#define SLIM_BEGIN(declare)                                                                                   \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                                                              \
    IF_INT_EQUAL(LW(3), -1)                                                                                   \
        GOTO(99)                                                                                              \
    END_IF                                                                                                    \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))                                            \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                                                                 \
    declare CALL(btlevtcmd_WaitGuardMove)                                                                     \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)                                                       \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
#define SLIM_ONE CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
#define SLIM_ALL CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
#define SLIM_NONE

/* the end: Slim straight and front-on again, his own anims back, standing, the wait */
#define SLIM_END                                                                                              \
    LABEL(99)                                                                                                 \
    CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)                                                         \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)                                                                    \
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)                                      \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)                                                         \
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)                                                              \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                             \
    RETURN

#define SLIM_CAM_SELF                                                                                         \
    CALL(evt_btl_camera_set_mode, 0, 7)                                                                       \
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, BTL_UNIT_SELF)                                     \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_set_zoom, 0, 250)
#define SLIM_CAM_TARGET                                                                                       \
    CALL(evt_btl_camera_set_mode, 0, 11)                                                                      \
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))                              \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_set_zoom, 0, 300)
#define SLIM_CAM_STAGE                                                                                        \
    CALL(evt_btl_camera_set_mode, 0, 0)                                                                       \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_set_posoffset, 0, 0, 0, 0)
#define SLIM_FACE_TARGET                                                                                      \
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))                       \
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))

/* Slim (or Mario) turning edge-on (90) or front-on (0) over 10 frames: the unit's own rotation about Y, which the
 * Pixl's stand-in draw follows (as the PM64 partners' turns) */
#define SLIM_TURN_EDGE(unit)                                                                                  \
    SET_VALUE(LW(0), 0)                                                                                       \
    LOOP(10)                                                                                                  \
        ADD(LW(0), 9)                                                                                         \
        CALL(btlevtcmd_SetRotate, unit, 0, LW(0), 0)                                                          \
        WAIT_FRAMES(1)                                                                                        \
    END_LOOP
#define SLIM_TURN_FRONT(unit)                                                                                 \
    SET_VALUE(LW(0), 90)                                                                                      \
    LOOP(10)                                                                                                  \
        SUBTRACT(LW(0), 9)                                                                                    \
        CALL(btlevtcmd_SetRotate, unit, 0, LW(0), 0)                                                          \
        WAIT_FRAMES(1)                                                                                        \
    END_LOOP

/* One cut on LW(3)/LW(4) with weapon LW(12); flags the hit's (DAMAGE_FLAG_LAST_HIT on the last), the command's
 * success added from its result. LW(5): -1 dodged, else CheckDamage's result. LW(15) counts the Nice ratings. */
#define SLIM_HIT_EVT(name, flags)                                                                             \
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

SLIM_HIT_EVT(sSlimCut, 0)
SLIM_HIT_EVT(sSlimCutLast, DAMAGE_FLAG_LAST_HIT)

/* slimCutFx(unit): a cut's flash at it: TTYD's own spark (effdrv), never a partner's prop */
static USER_FUNC(slimCutFx) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* u = wp != NULL ? BattleGetUnitPtr(wp, BattleTransID(event, evtGetValue(event, event->args[0]))) : NULL;
    (void)isFirstCall;
    if (u != NULL) {
        portSparkOnceEntry(0, u->position.x, u->position.y + 15.0f, u->position.z + 5.0f);
    }
    return EVT_RETURN_DONE;
}

/* slimGuardWeapon(weapon, turns, kind): weapon := a copy (one per kind) whose status lasts turns: kind 0 Sideways'
 * invisibility (attacks miss), 1 Close Shave's Dodgy */
static USER_FUNC(slimGuardWeapon) {
    static BattleWeapon sCopy[2];
    const BattleWeapon* src = (const BattleWeapon*)evtGetValue(event, event->args[0]);
    const int turns = evtGetValue(event, event->args[1]);
    const int kind = evtGetValue(event, event->args[2]) ? 1 : 0;
    const int t = turns < 1 ? 1 : turns > 9 ? 9 : turns;
    BattleWeapon* w = &sCopy[kind];
    (void)isFirstCall;
    if (src == NULL) {
        return EVT_RETURN_DONE;
    }
    if (src != w) {
        memcpy(w, src, sizeof(*w));
    }
    if (kind == 0) {
        w->invisibleChance = 100;
        w->invisibleTime = (s8)t;
    } else {
        w->dodgyChance = 100;
        w->dodgyTime = (s8)t;
    }
    pixlLog(PIXL_SLIM, "%s for %d turn%s", kind == 0 ? "sideways: attacks miss" : "close shave: dodgy", t,
            t == 1 ? "" : "s");
    evtSetValue(event, event->args[0], (EvtWord)w);
    return EVT_RETURN_DONE;
}

/* Slice (0 FP). Slim runs (R_1) at the front foe, turns edge-on (A_1) as he reaches it and cuts through; the press
 * as he arrives (ac_timing_a) gives a second cut on the way back. 2 per cut (Super 3, Ultra 4). */
static EVT_BEGIN(sSliceEvt)
    SLIM_BEGIN(SLIM_ONE)
    SLIM_CAM_SELF
    SLIM_FACE_TARGET
    CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Slice"))
    SET_VALUE(LW(15), 0)
    SLIM_AC_TIMED
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("R_1"), 1)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, STRING("SFX_F_SLIT_TURN1"), STRING("SFX_MARIO_CHANGE_SLIT1"))
    WAIT_FRAMES(1)
    CALL(btlevtcmd_StartAC, 1)
    /* the dash in, turning edge-on for the last stretch */
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(6), LW(7), LW(8))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(6), 25)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, EVT_NULLPTR, LW(7), EVT_NULLPTR)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(7.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 0, -1, 0)
    SLIM_CAM_TARGET
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("A_1"), 1)
    BEGIN_SIBLING_EVENT
        SLIM_TURN_EDGE(BTL_UNIT_SELF)
    END_SIBLING_EVENT
    SLIM_AC_TIMED_WINDOW
    /* through the foe */
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(6), LW(7), LW(8))
    CALL(btlevtcmd_FaceDirectionAdd, BTL_UNIT_SELF, LW(6), 30)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, EVT_NULLPTR, LW(7), EVT_NULLPTR)
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 8, -1, 0)
    CALL(slimCutFx, LW(3))
    CALL(btlevtcmd_GetResultAC, LW(9))
    IF_BITS_SET(LW(9), 2)
        CALL_CHILD(sSlimCut)
    ELSE
        CALL_CHILD(sSlimCutLast)
    END_IF
    IF_INT_EQUAL(LW(5), -1)
        /* dodged: a startled shake (O_2) */
        CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("O_2"), 1)
        CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_FLINCH)
        WAIT_FRAMES(20)
        GOTO(90)
    END_IF
    CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Slice: cut 1"))
    IF_BITS_SET(LW(9), 2)
        /* done right: back through it, the second cut */
        WAIT_FRAMES(6)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(6), LW(7), LW(8))
        CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(6), 30)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, EVT_NULLPTR, LW(7), EVT_NULLPTR)
        CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 8, -1, 0)
        CALL(slimCutFx, LW(3))
        CALL_CHILD(sSlimCutLast)
        CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Slice: cut 2"))
    END_IF
    LABEL(90)
    IF_INT_EQUAL(LW(15), 0)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    CALL(btlevtcmd_StopAC)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    /* front-on again and home */
    SLIM_TURN_FRONT(BTL_UNIT_SELF)
    SLIM_CAM_STAGE
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("R_1"), 1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    SLIM_END
EVT_END()

/* Sideways (2 FP), on Mario. Slim floats to Mario and both turn edge-on; hold the stick left until the light
 * ("hold still"). Done right: Mario and Slim invisible (attacks miss) for a turn; done badly: Slim only. */
static EVT_BEGIN(sSidewaysEvt)
    SLIM_BEGIN(SLIM_NONE)
    SLIM_CAM_SELF
    CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Sideways"))
    SLIM_AC_HOLD_LEFT
    /* to Mario's side */
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("W_1"), 1)
    CALL(btlevtcmd_GetPos, LW(3), LW(6), LW(7), LW(8))
    CALL(btlevtcmd_FaceDirectionAdd, BTL_UNIT_SELF, LW(6), 22)
    ADD(LW(8), 8)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 0, -1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("A_1"), 1)
    WAIT_FRAMES(1)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(9))
    CALL(btlevtcmd_StopAC)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, STRING("SFX_F_SLIT_TURN1"), STRING("SFX_MARIO_CHANGE_SLIT1"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_CONDITION_TOUMEI1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(slimGuardWeapon, LW(12), 1, 0)
    IF_BITS_SET(LW(9), 2)
        BEGIN_SIBLING_EVENT
            SLIM_TURN_EDGE(LW(3))
        END_SIBLING_EVENT
        SLIM_TURN_EDGE(BTL_UNIT_SELF)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_SELF, 0, LW(6))
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
        CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Sideways: Mario and Slim"))
    ELSE
        SLIM_TURN_EDGE(BTL_UNIT_SELF)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Sideways: Slim only"))
    END_IF
    /* (Slim himself: his own main part, 1) */
    CALL(pixlBtlSelfStatus, BTL_UNIT_SELF, LW(12)) /* (never a damage check on himself: port/pixl.h) */
    WAIT_FRAMES(20)
    /* both front-on again: the status itself shows they're hidden (the game's own see-through) */
    IF_BITS_SET(LW(9), 2)
        BEGIN_SIBLING_EVENT
            SLIM_TURN_FRONT(LW(3))
        END_SIBLING_EVENT
    END_IF
    SLIM_TURN_FRONT(BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("W_1"), 1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    SLIM_END
EVT_END()

/* Slip Through (3 FP, Super). Edge-on, Slim slips through every enemy on the ground, front to back: a press as he
 * reaches each (ac_timing_a) cuts it, piercing its defence; a missed press slips past harmlessly. 2 (Ultra 3). */
static EVT_BEGIN(sSlipThroughEvt)
    SLIM_BEGIN(SLIM_ALL)
    SLIM_CAM_SELF
    CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Slip Through"))
    SET_VALUE(LW(15), 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("A_1"), 1)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, STRING("SFX_F_SLIT_TURN1"), STRING("SFX_MARIO_CHANGE_SLIT1"))
    SLIM_TURN_EDGE(BTL_UNIT_SELF)
    SLIM_CAM_TARGET
    LABEL(10)
    SLIM_AC_TIMED
    WAIT_FRAMES(1)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(6), LW(7), LW(8))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(6), 20)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, EVT_NULLPTR, LW(7), EVT_NULLPTR)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(8.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 0, -1, 0)
    SLIM_AC_TIMED_WINDOW
    CALL(btlevtcmd_GetResultAC, LW(9))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(6), LW(7), LW(8))
    CALL(btlevtcmd_FaceDirectionAdd, BTL_UNIT_SELF, LW(6), 20)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, EVT_NULLPTR, LW(7), EVT_NULLPTR)
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 6, -1, 0)
    IF_BITS_SET(LW(9), 2)
        CALL(slimCutFx, LW(3))
        CALL_CHILD(sSlimCutLast)
        CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Slip Through: a cut"))
    ELSE
        CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Slip Through: slipped past"))
    END_IF
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    IF_INT_NOT_EQUAL(LW(3), -1)
        GOTO(10)
    END_IF
    IF_INT_EQUAL(LW(15), 0)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    SLIM_TURN_FRONT(BTL_UNIT_SELF)
    SLIM_CAM_STAGE
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("R_1"), 1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(7.0f))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    SLIM_END
EVT_END()

/* Close Shave (4 FP, Ultra), on Mario. Slim cheers (O_1's start) and flips in front of Mario edge-on; the press as he
 * lands (ac_timing_a) makes it 3 turns, else 2: Mario and Slim Dodgy. (Slim's counter-cut on a dodge waits for the
 * framework's pixlBtlOnDodge.) */
static EVT_BEGIN(sCloseShaveEvt)
    SLIM_BEGIN(SLIM_NONE)
    SLIM_CAM_SELF
    CALL(pixlBtlLog, BTL_UNIT_SELF, STRING("Close Shave"))
    SLIM_AC_TIMED
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("O_1"), 0)
    WAIT_FRAMES(30)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("R_1"), 1)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_GetPos, LW(3), LW(6), LW(7), LW(8))
    CALL(btlevtcmd_FaceDirectionAdd, BTL_UNIT_SELF, LW(6), 26)
    ADD(LW(8), 8)
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.6f))
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 24, -1)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("A_1"), 1)
    BEGIN_SIBLING_EVENT
        SLIM_TURN_EDGE(BTL_UNIT_SELF)
    END_SIBLING_EVENT
    SLIM_AC_TIMED_WINDOW
    CALL(btlevtcmd_GetResultAC, LW(9))
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_CONDITION_TOUMEI1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    IF_BITS_SET(LW(9), 2)
        CALL(slimGuardWeapon, LW(12), 3, 1)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_SELF, 0, LW(6))
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    ELSE
        CALL(slimGuardWeapon, LW(12), 2, 1)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    CALL(pixlBtlSelfStatus, BTL_UNIT_SELF, LW(12)) /* (never a damage check on himself: port/pixl.h) */
    WAIT_FRAMES(24)
    SLIM_TURN_FRONT(BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, STRING("W_1"), 1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    SLIM_END
EVT_END()

/* the weapons. Damage by rank: hpDamageWork pairs (normal, Super, Ultra), as the TTYD partners' */
#define SLIM_FOE_CLASS                                                                                        \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |            \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS)
#define SLIM_MARIO_CLASS                                                                                      \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OPPOSING_ALLIANCE |       \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE)

static BattleWeapon sSlice = {
    .name = "pixl_slim_slice",
    .description = "pixl_slim_slice_desc",
    .baseAccuracy = 100,
    .baseFpCost = 0,
    .reserved_14 = 1.0f,
    .stylishCommandMultiplier = 1,
    .reserved_19 = 1,
    .bingoSlotChance = 100,
    .reserved_1B = 50,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv,
    .hpDamageWork = {2, 2, 3, 3, 4, 4, 0, 0},
    .targetClassFlags = SLIM_FOE_CLASS | TARGET_CLASS_SINGLE,
    .targetPropertyFlags = TARGET_PROP_NO_FLOATING | TARGET_PROP_NO_CEILING | TARGET_PROP_FRONTMOST |
                           TARGET_PROP_START_OPPOSING_SIDE,
    .element = ELEMENT_NORMAL,
    .acLevel = 3,
    .reserved_6F = 2,
    .acHelpMsg = "pixl_ac_press",
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_USABLE_IF_CONFUSED |
               SPECIAL_UNGUARDABLE,
    .counterResistFlags = COUNTER_RESIST_TOP_SPIKY,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM,
    .attackEvtScript = sSliceEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0},
};

/* the first strike from the field (walking sideways into a foe): Slice, one cut's worth */
static BattleWeapon sSliceFirst = {
    .name = "pixl_slim_slice",
    .description = "pixl_slim_slice_desc",
    .baseAccuracy = 100,
    .reserved_14 = 1.0f,
    .stylishCommandMultiplier = 1,
    .reserved_19 = 1,
    .bingoSlotChance = 100,
    .reserved_1B = 50,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv,
    .hpDamageWork = {1, 1, 1, 1, 2, 2, 0, 0},
    .targetClassFlags = SLIM_FOE_CLASS | TARGET_CLASS_SINGLE,
    .targetPropertyFlags = TARGET_PROP_FRONTMOST | TARGET_PROP_START_OPPOSING_SIDE,
    .element = ELEMENT_NORMAL,
    .reserved_6F = 2,
    .special = SPECIAL_BADGE_BUFFABLE,
    .counterResistFlags = COUNTER_RESIST_TOP_SPIKY,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
    .attackEvtScript = sSliceEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0},
};

static BattleWeapon sSideways = {
    .name = "pixl_slim_sideways",
    .description = "pixl_slim_sideways_desc",
    .baseAccuracy = 100,
    .baseFpCost = 2,
    .reserved_14 = 1.0f,
    .stylishCommandMultiplier = 1,
    .reserved_19 = 5,
    .bingoSlotChance = 100,
    .reserved_1B = 50,
    .targetClassFlags = SLIM_MARIO_CLASS,
    .targetPropertyFlags = TARGET_PROP_START_OWN_SIDE,
    .element = ELEMENT_NORMAL,
    .acLevel = 3,
    .reserved_6F = 2,
    .acHelpMsg = "pixl_ac_left_gauge",
    .special = SPECIAL_ALWAYS_HITS | SPECIAL_UNGUARDABLE,
    .counterResistFlags = COUNTER_RESIST_ALL,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM,
    .invisibleChance = 100,
    .invisibleTime = 1,
    .attackEvtScript = sSidewaysEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0},
};

static BattleWeapon sSlipThrough = {
    .name = "pixl_slim_slip",
    .description = "pixl_slim_slip_desc",
    .baseAccuracy = 100,
    .baseFpCost = 3,
    .reserved_14 = 1.0f,
    .stylishCommandMultiplier = 1,
    .reserved_19 = 1,
    .bingoSlotChance = 100,
    .reserved_1B = 50,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv,
    .hpDamageWork = {2, 2, 2, 2, 3, 3, 0, 0},
    .targetClassFlags = SLIM_FOE_CLASS | TARGET_CLASS_MULTIPLE,
    .targetPropertyFlags = TARGET_PROP_NO_FLOATING | TARGET_PROP_NO_CEILING | TARGET_PROP_START_OPPOSING_SIDE,
    .element = ELEMENT_NORMAL,
    .acLevel = 3,
    .reserved_6F = 2,
    .acHelpMsg = "pixl_ac_press",
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_PIERCES_DEFENSE,
    .counterResistFlags = COUNTER_RESIST_TOP_SPIKY,
    .targetWeightFlags = TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM,
    .attackEvtScript = sSlipThroughEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0},
};

static BattleWeapon sCloseShave = {
    .name = "pixl_slim_shave",
    .description = "pixl_slim_shave_desc",
    .baseAccuracy = 100,
    .baseFpCost = 4,
    .reserved_14 = 1.0f,
    .stylishCommandMultiplier = 1,
    .reserved_19 = 5,
    .bingoSlotChance = 100,
    .reserved_1B = 50,
    .targetClassFlags = SLIM_MARIO_CLASS,
    .targetPropertyFlags = TARGET_PROP_START_OWN_SIDE,
    .element = ELEMENT_NORMAL,
    .acLevel = 3,
    .reserved_6F = 2,
    .acHelpMsg = "pixl_ac_press",
    .special = SPECIAL_ALWAYS_HITS | SPECIAL_UNGUARDABLE,
    .counterResistFlags = COUNTER_RESIST_ALL,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM,
    .dodgyChance = 100,
    .dodgyTime = 3,
    .attackEvtScript = sCloseShaveEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0},
};

/* ------------------------------------------------------------------------------------------------ the field */

enum { STEP_IN, STEP_TURN, STEP_HELD, STEP_BACK };

static float slimEase(float t) {
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    return 1.0f - (1.0f - t) * (1.0f - t);
}

/* Slim's place in front of Mario (toward the camera), at his chest */
static void slimPlace(PixlField* f, float rate) {
    MarioWork* m = f->mario;
    PartyEntry* p = f->party;
    const float tx = m->position.x, ty = m->position.y + SLIM_UP, tz = m->position.z + SLIM_FRONT;
    p->position.x += (tx - p->position.x) * rate;
    p->position.y += (ty - p->position.y) * rate;
    p->position.z += (tz - p->position.z) * rate;
}

/* a field foe Mario walks into while sideways and moving: the first strike's target */
static NpcEntry* slimFoeTouched(const MarioWork* m) {
    NpcWork* w = npcGetWorkPtr();
    int i;
    if (w == NULL || w->entries == NULL) {
        return NULL;
    }
    for (i = 0; i < w->total; i++) {
        NpcEntry* n = &w->entries[i];
        float dx, dz, reach;
        if ((n->flags & (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY)) !=
                (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY) ||
            (n->flags & NPC_FLAG_INTANGIBLE)) {
            continue;
        }
        dx = n->position.x - m->position.x;
        dz = n->position.z - m->position.z;
        /* a little past the field's own touch (fbatHitCheck: half of both widths), so the cut comes before the
           plain touch's battle; at 20 the touch, met on the same step, always won and no cut ever landed */
        reach = 0.5f * (m->wPlayerCollisionBox.x + n->width) + 6.0f;
        if (dx * dx + dz * dz < reach * reach && fabsf(n->position.y - m->position.y) < 30.0f) {
            return n;
        }
    }
    return NULL;
}

static void slimSetTurn(PixlField* f, float deg) {
    pixlFieldFxSet(f, 0.0f, deg, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    pixlMarioFx(deg);
    f->work[2] = deg;
}

static void slimHide(PixlField* f, int on) {
    if (f->iwork[2] == on) {
        return;
    }
    f->iwork[2] = on;
    pixlStateSet(PIXL_STATE_HIDDEN, on);
    pixlEmitHide(on);
    if (on) {
        pixlFieldFx(f, PIXL_FX_FLASH);
    }
    pixlLog(PIXL_SLIM, "sideways and %s", on ? "still: untouchable" : "moving: paper-thin");
}

static int slimStart(PixlField* f) {
    MarioWork* m = f->mario;
    if (m == NULL || f->party == NULL || (m->flags & (MARIO_FLAG_IS_JUMPING | MARIO_FLAG_IS_FALLING))) {
        return 0;
    }
    f->step = STEP_IN;
    f->iwork[0] = 0; /* frames in this step */
    f->iwork[1] = 0; /* frames still */
    f->iwork[2] = 0; /* hidden now */
    f->iwork[3] = 0; /* first strike sent */
    f->iwork[4] = 0; /* frames falling */
    f->work[0] = m->position.x;
    f->work[1] = m->position.z;
    f->work[2] = 0.0f; /* the turn now (degrees) */
    pixlFieldAnim(f, "A_1", 1);
    pixlFieldFx(f, PIXL_FX_STRETCH);
    pixlLog(PIXL_SLIM, "turns sideways");
    return 1;
}

static int slimFrame(PixlField* f) {
    MarioWork* m = f->mario;
    const unsigned pressed = pixlPadPressed();
    /* a jump ends it; a fall only once it lasts (a step down or a slope's edge flags a frame or two of falling) */
    int airborne;
    f->iwork[4] = (m->flags & MARIO_FLAG_IS_FALLING) ? f->iwork[4] + 1 : 0;
    airborne = (m->flags & MARIO_FLAG_IS_JUMPING) != 0 || f->iwork[4] >= 8;
    f->iwork[0]++;
    /* the end: pressed again (not the press that began it), a jump, or the floor gone */
    if (f->step != STEP_BACK && f->frame > 2 && ((pressed & (PAD_BUTTON_X | PAD_BUTTON_A)) || airborne)) {
        slimHide(f, 0);
        pixlStateSet(PIXL_STATE_THIN, 0);
        pixlSfx("SFX_F_SLIT_RETURN1", "SFX_MARIO_CHANGE_SLIT2");
        f->work[3] = f->work[2]; /* (the turn back starts where it is) */
        f->step = STEP_BACK;
        f->iwork[0] = 0;
        pixlLog(PIXL_SLIM, "turns back (%s)", (pressed & (PAD_BUTTON_X | PAD_BUTTON_A)) ? "pressed"
                : (m->flags & MARIO_FLAG_IS_JUMPING) ? "a jump" : "a fall");
    }
    switch (f->step) {
    case STEP_IN:
        slimPlace(f, 0.35f);
        if (f->iwork[0] >= 10) {
            pixlSfx("SFX_F_SLIT_TURN1", "SFX_MARIO_CHANGE_SLIT1");
            f->step = STEP_TURN;
            f->iwork[0] = 0;
        }
        break;
    case STEP_TURN:
        slimPlace(f, 0.5f);
        slimSetTurn(f, 90.0f * slimEase((float)f->iwork[0] / (float)SLIM_TURN_FRAMES));
        if (f->iwork[0] >= SLIM_TURN_FRAMES) {
            slimSetTurn(f, 90.0f);
            pixlStateSet(PIXL_STATE_THIN, 1);
            f->step = STEP_HELD;
            f->iwork[0] = 0;
        }
        break;
    case STEP_HELD: {
        const float dx = m->position.x - f->work[0], dz = m->position.z - f->work[1];
        const float mario[3] = {m->position.x, m->position.y, m->position.z};
        const int moved = dx * dx + dz * dz > 0.01f;
        f->work[0] = m->position.x;
        f->work[1] = m->position.z;
        slimPlace(f, 0.5f);
        f->iwork[1] = moved ? 0 : f->iwork[1] + 1;
        slimHide(f, f->iwork[1] >= SLIM_STILL_FRAMES);
        if (pixlGateHit(PIXL_GATE_THIN, mario, 20.0f) > 0) {
            pixlLog(PIXL_SLIM, "slipped through a gap");
        }
        if (moved && !f->iwork[3]) {
            NpcEntry* foe = slimFoeTouched(m);
            if (foe != NULL && pixlFirstStrike(foe, &sSliceFirst)) {
                f->iwork[3] = 1;
                pixlLog(PIXL_SLIM, "a paper cut: first strike");
            }
        }
        break;
    }
    case STEP_BACK:
        slimSetTurn(f, f->work[3] * (1.0f - slimEase((float)f->iwork[0] / (float)SLIM_TURN_FRAMES)));
        if (f->iwork[0] >= SLIM_TURN_FRAMES) {
            return PIXL_DONE;
        }
        break;
    }
    return PIXL_RUN;
}

static void slimEnd(PixlField* f) {
    pixlMarioFx(0.0f);
    pixlFieldFxSet(f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    pixlStateSet(PIXL_STATE_THIN | PIXL_STATE_HIDDEN, 0);
    pixlEmitHide(0);
    pixlFieldAnim(f, NULL, 0);
    f->iwork[2] = 0;
}

/* ------------------------------------------------------------------------------------------------ gates */

/* A laser curtain (the linked disc's MOBJ_EFF_laser: S_1 on, A_1 switching off) across a narrow gap: only a paper-thin
 * Mario slips between its beams. Each stands in a nook on the room's GameCube floor, off its paths, exits and puzzles
 * (pixlv2_slim_gate_<n> walks there and slips through); block 0: a curtain never stands in Mario's way (solving
 * needs PIXL_STATE_THIN regardless: pixlGateHit is only called sideways). */
static const PixlGate kGates[] = {
    /* sewers, the spike-floor trap room: the back corner of the chest alcove past the trap */
    {"tik_21", 0, PIXL_GATE_THIN, 0, 0, 115.0f, 0.0f, -132.0f, 22.0f, 60.0f, 0.0f, 1.0f, "MOBJ_EFF_laser", "S_1", "A_1", 0,
     ITEM_FIRE_FLOWER, -1, -1, NULL},
    /* the Great Tree's jail: the nook between the red cell and the pot, against the back wall */
    {"mri_03", 1, PIXL_GATE_THIN, 0, 0, 210.0f, 0.0f, -66.0f, 22.0f, 60.0f, 0.0f, 1.0f, "MOBJ_EFF_laser", "S_1", "A_1", 0,
     ITEM_SUPER_SHROOM, STORY_STG2_00_BOGGLY_WOODS, -1, NULL},
    /* the Glitz Pit's storage room: the gap between the back door and the container stack */
    {"tou_06", 2, PIXL_GATE_THIN, 0, 0, 65.0f, 0.0f, -135.0f, 22.0f, 60.0f, 0.0f, 1.0f, "MOBJ_EFF_laser", "S_1", "A_1", 0,
     ITEM_DIZZY_DIAL, STORY_STG3_00_WELCOME_TO_GLITZVILLE, -1, NULL},
    /* the X-Naut Fortress's locker room: the gap at the end of the locker row, against the back wall */
    {"aji_09", 3, PIXL_GATE_THIN, 0, 0, -18.0f, 0.0f, -132.0f, 22.0f, 60.0f, 0.0f, 1.0f, "MOBJ_EFF_laser", "S_1", "A_1", 0,
     ITEM_SHOOTING_STAR, STORY_STG7_00_START, -1, NULL},
    /* Rogueport's plaza: the pocket between the barrels and the east wall, under the wooden frame */
    {"gor_01", 4, PIXL_GATE_THIN, 0, 0, 340.0f, 0.0f, -45.0f, 22.0f, 60.0f, 0.0f, 1.0f, "MOBJ_EFF_laser", "S_1", "A_1", 0,
     -30, -1, -1, NULL},
};

/* ------------------------------------------------------------------------------------------------ anims, text */

/* Slim's own anims for the host's kinds (FRY_slit: Z_1 S_1 W_1 R_1 N_1 T_1 A_1 O_1 O_2); hurt and dizzy are his short
 * shake O_2 with a flinch / wobble on top */
static const PixlAnimMap kAnims[] = {
    {"S", "S_1", PIXL_FX_BOB},    {"W", "W_1", 0},
    {"R", "R_1", 0},              {"T", "T_1", 0},
    {"N", "N_1", PIXL_FX_SWAY},   {"D", "O_2", PIXL_FX_FLINCH},
    {"Y", "O_2", PIXL_FX_WOBBLE}, {"X", "O_2", PIXL_FX_WOBBLE},
    {"A", "A_1", 0},
    /* (KO: the shared table's; the KO kind letter to come, then Z_1 + PIXL_FX_KO here) */
};

static void slimInit(void) {
    pixlMsg("pixl_slim_ac_slice", "Press A just as Slim reaches the enemy!");
    pixlMsg("pixl_slim_ac_sideways", "Hold the Control Stick left and let go when the light comes on!");
    pixlMsg("pixl_slim_ac_slip", "Press A just as Slim reaches each enemy!");
    pixlMsg("pixl_slim_ac_shave", "Press A just as Slim lands in front of Mario!");
    pixlMsg("pixl_slim_gate", "Only something paper-thin could slip between those beams...");
}

const PixlDef gPixl_slim = {
    .which = PIXL_SLIM,
    .name = "slim",
    .fieldMode = PIXL_FIELD_OWN,
    .fieldStart = slimStart,
    .fieldFrame = slimFrame,
    .fieldEnd = slimEnd,
    .stateWhileUsing = PIXL_STATE_THIN,
    .gates = kGates,
    .gateCount = (int)(sizeof(kGates) / sizeof(kGates[0])),
    .moves = {{"pixl_slim_slice", "Slice", "Slice the front enemy edge-on. Press A as Slim reaches it for a second cut.",
               &sSlice},
              {"pixl_slim_sideways", "Sideways",
               "Turn yourself and Mario sideways: attacks miss until Slim's next turn.", &sSideways},
              {"pixl_slim_slip", "Slip Through", "Slip through every enemy on the ground, cutting past their defence.",
               &sSlipThrough},
              {"pixl_slim_shave", "Close Shave",
               "Slim lives for close calls: Mario and Slim dodge attacks for 3 turns.", &sCloseShave}},
    .anims = kAnims,
    .animCount = (int)(sizeof(kAnims) / sizeof(kAnims[0])),
    .helpEn = "Slim, the sideways Pixl. He turns you paper-thin: slip through narrow gaps, and stand still to let "
              "foes and traps pass you by.",
    .fieldHelpEn = "Turn sideways. Stand still to be untouchable; move to slip through thin gaps.",
    .init = slimInit,
    /* players 3 and 4: he turns Mario himself thin and hidden (his look, his states, Vivian's hide): from a
       companion, the buzzer */
    .companionOk = 0,
};
