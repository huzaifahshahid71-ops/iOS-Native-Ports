/* Vivian's duo moves, choreographed (duo_team_pc.c, team_beats.h): Shade Smash and Inferno Smash. Her shade: she
 * sinks into her shadow (her dive pose, a ripple on the boards), glides under the stage (below the floor, a straight
 * line: fall accel 0) and bursts up under the foe with her Shade Fist. The fire is on her half's weapon. */
#include "duo_team.h"

#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_unit.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"

/* her poses by role (unit_party_vivian.c's): the Shade Fist coming down, the peril wobble, the hurt, standing and
 * the joy (NULL: her stage pose, standing; she floats, so a rise reads without a jump pose) */
const PortTeamPoses gDuoPosesVivian = {{
    NULL,       /* TP_CROUCH */
    NULL,       /* TP_JUMP */
    "PTR_A1_2", /* TP_FALL */
    "PTR_D_2",  /* TP_STAGGER */
    "PTR_D_1",  /* TP_HURT */
    "PTR_S_1",  /* TP_GETUP */
    "PTR_Y_1",  /* TP_VICTORY */
    "PTR_Y_1",  /* TP_FIST */
    "PTR_S_1",  /* TP_STAND */
}};

#define SHADE_DEPTH 12   /* how far under the boards she glides, below her own height */
#define SHADE_HAMMER 40  /* Shade Smash: Mario's hammer spot in front of the foe */
#define SHADE_BACK 78    /* his bounce back off the slam, out of her way */
#define SHADE_RISE 6     /* where she bursts up, just in front of the foe's middle */
#define SHADE_VIV_BACK 110 /* her flip back off the foe, beside Mario */
#define INF_VIV_UP 10    /* Inferno Smash: where she bursts up under the foe */
#define INF_LAUNCH 60    /* Mario's column under the boards, where he shoots up */
#define INF_MARIO 36     /* his landing, hammer first, in front of the foe */
#define INF_FLIGHT 30    /* his flight out of the boards onto the foe (the hold's frames) */
#define INF_VIV_SPOT 92  /* where she resurfaces, behind him */

/* Shade Smash: Vivian sinks into her shadow and glides under the boards to beneath the foe while Mario runs in,
 * hammer up. Mario's beat: the hammer comes down on the foe (A as it lands: the hit-stop, he bounces back). The slam
 * rings through the boards and calls her up: she bursts out under the foe with her Shade Fist (B as it lands), the
 * finish's hit-stop longer and, both good, the punch-in. She flips back off it beside him (a Stylish press at the
 * top: her flourish and a spin). A missed slam glances off and he reels; a missed fist, she wobbles; the other still
 * plays their half. All good: the shared victory hop. */
EVT_BEGIN(duo_shade_smash)
    CALL(baFinale, 1)
    CALL(baRatingSide, 3)
    /* she sinks into her shadow where she floats, a ripple on the boards */
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PTR_A1_1"))
    CALL(baSquash, LW(15), SQ_CROUCH)
    CALL(evt_snd_sfxon, STRING("SFX_BTL_VIVIAN_ATTACK1"), 0)
    CALL(btlevtcmd_GetPos, LW(15), LW(0), EVT_NULLPTR, LW(2))
    CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    ADD(LW(1), 1)
    CALL(evt_eff, 0, STRING("ripple"), 1, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        /* down into it, then under the boards to beneath the foe */
        CALL(btlevtcmd_GetHeight, LW(15), LW(5))
        ADD(LW(5), SHADE_DEPTH)
        CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        SUBTRACT(LW(1), LW(5))
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.0f))
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 12, -1)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(6), LW(2))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), SHADE_RISE)
        ADD(LW(2), 10)
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 22, -1)
        CALL(btlevtcmd_CalculateFaceDirection, LW(15), -1, LW(3), LW(4), 16, LW(9))
        CALL(btlevtcmd_ChangeFaceDirection, LW(15), LW(9))
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    /* Mario runs in to his hammer spot */
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), SHADE_HAMMER)
    SET_VALUE(LW(7), 0)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    /* one steady camera on the foe and Mario */
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, LW(3), LW(14))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 220)
    CALL(baCamNote)
    /* Mario's beat: the hammer up, back, and down on the foe, his press as it lands */
    CALL(baHammerPose, 0, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_POWER2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baArm, LW(14), 24)
    CALL(baSquash, LW(14), SQ_WINDUP)
    CALL(baWaitMark, LW(14), -10)
    CALL(baHammerPose, 1, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baWaitMark, LW(14), -4)
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_SWING1"), 0)
    CALL(baHammerPose, 2, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(baHammerPose, 3, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* his miss: the hammer glances off (the groan, a puff), he reels and wobbles */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_D_2"))
            CALL(baSquash, LW(14), SQ_WINDUP)
            WAIT_FRAMES(12)
            CALL(baPose, LW(14), TP_STAGGER)
            CALL(baSquash, LW(14), SQ_LAND)
            WAIT_FRAMES(14)
            CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
            CALL(baBusy, LW(14), 0)
        END_SIBLING_EVENT
    ELSE
        SET_VALUE(LW(11), LW(14))
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
        /* the slam rings through the boards: he bounces back out of her way */
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), SHADE_BACK)
            SET_VALUE(LW(7), 0)
            CALL_CHILD(ba_hop_spot)
        END_SIBLING_EVENT
    END_IF
    /* her beat: the ring calls her up, a ripple under the foe, and she bursts out of the boards with her Shade Fist,
     * her press as it lands */
    CALL(baCamNote)
    CALL(baLead, 1, LW(6))
    CALL(baArm, LW(15), LW(6))
    CALL(btlevtcmd_GetPos, LW(15), LW(0), EVT_NULLPTR, LW(2))
    CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    SET_VALUE(LW(7), LW(1))
    ADD(LW(7), 1)
    CALL(evt_eff, 0, STRING("ripple"), 1, LW(0), LW(7), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    WAIT_FRAMES(3)
    SUBTRACT(LW(6), 3)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_VIVIAN_ATTACK2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PTR_A1_2"))
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(1.0f))
    CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), LW(6), -1)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    CALL(evt_snd_sfxon, STRING("SFX_BTL_VIVIAN_ATTACK4"), 0)
    IF_INT_NOT_EQUAL(LW(10), 0)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            /* both good: the punch in, the thud, a burst off the foe */
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_punch_in)
            END_SIBLING_EVENT
            CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.2f), 0, 0, 0, 0, 0, 0, 0)
        END_IF
        CALL(baFinale, 2)
    END_IF
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* her fist glances off: she wobbles where she rose */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        SET_VALUE(LW(11), LW(15))
        CALL_CHILD(ba_miss)
        CALL(baWaitIdle, -1)
        RETURN
    END_IF
    SET_VALUE(LW(5), 8)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        SET_VALUE(LW(5), 10)
    END_IF
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_hitstop)
    /* she flips back off the foe to beside him: a Stylish press at the top, her flourish and a spin */
    CALL(baArmStylish, LW(15), 14)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(baSquash, LW(15), SQ_STRETCH)
        CALL(baPose, LW(15), TP_JUMP)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), SHADE_VIV_BACK)
        ADD(LW(2), 10)
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.5f))
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 30, -1)
        CALL(baSquash, LW(15), SQ_LAND)
        CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baWaitJudged, LW(15), LW(7))
    IF_INT_NOT_EQUAL(LW(7), 0)
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PTR_O_1"))
        CALL(baStylish, LW(15))
        LOOP(12)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 0, 30)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
    END_IF
    CALL(baWaitIdle, -1)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_cheer) /* (the shared victory hop: both where they stand) */
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()

/* Inferno Smash: Vivian glides to Mario's side and pulls him down into her shadow with her; the two glide under the
 * boards to beneath the foe. Her beat: she bursts up under it with her flaming Shade Fist (B as it lands). As it
 * lands, Mario shoots up out of her shadow, hammer up, and comes down on the foe: hold A through the flight, let go
 * as he lands (the finish: the longer hit-stop and, both good, the punch-in and her fire's roar). She sinks back out
 * of his way and resurfaces behind him with a twirl (a Stylish press at the top). A missed fist: she wobbles, he
 * still flies; a missed slam: he lands hard and tumbles. All good: the shared victory hop. */
EVT_BEGIN(duo_inferno_smash)
    CALL(baFinale, 1)
    CALL(baRatingSide, 3)
    /* one fixed frame from the pair's side to past the foe: room above for his flight */
    CALL(btlevtcmd_GetPos, LW(14), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(15), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_GREATER(LW(5), LW(6))
        SET_VALUE(LW(5), LW(6))
    END_IF
    SUBTRACT(LW(5), 50)
    CALL(btlevtcmd_GetPos, LW(3), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    ADD(LW(6), 100)
    SET_VALUE(LW(9), 620)
    CALL_CHILD(ba_frame_cam)
    /* she glides to his side, facing the foe */
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PTR_A2_1"))
    CALL(btlevtcmd_GetPos, LW(14), LW(0), EVT_NULLPTR, LW(2))
    CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    ADD(LW(0), 22)
    ADD(LW(2), 6)
    CALL(btlevtcmd_CalculateFaceDirection, LW(15), -1, LW(0), LW(2), 1, LW(9))
    CALL(btlevtcmd_ChangeFaceDirection, LW(15), LW(9))
    CALL(btlevtcmd_SetMoveSpeed, LW(15), FLOAT(5.0f))
    CALL(btlevtcmd_MovePosition, LW(15), LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(btlevtcmd_CalculateFaceDirection, LW(15), -1, LW(3), LW(4), 16, LW(9))
    CALL(btlevtcmd_ChangeFaceDirection, LW(15), LW(9))
    /* her shadow opens at their feet (a ripple) and both sink into it, he a beat after her */
    CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
    ADD(LW(0), 11)
    ADD(LW(1), 1)
    CALL(evt_eff, 0, STRING("ripple"), 1, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    CALL(evt_snd_sfxon, STRING("SFX_BTL_VIVIAN_ATTACK1"), 0)
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PTR_A1_1"))
    CALL(baSquash, LW(15), SQ_CROUCH)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetHeight, LW(15), LW(5))
        ADD(LW(5), SHADE_DEPTH)
        CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        SUBTRACT(LW(1), LW(5))
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.0f))
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 14, -1)
        /* under the boards to beneath the foe */
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(6), LW(2))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), INF_VIV_UP)
        ADD(LW(2), 10)
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 24, -1)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    WAIT_FRAMES(3)
    CALL(baPose, LW(14), TP_CROUCH)
    CALL(baSquash, LW(14), SQ_CROUCH)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_VIVIAN_ATTACK3"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetHeight, LW(14), LW(5))
        ADD(LW(5), SHADE_DEPTH)
        CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(14), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        SUBTRACT(LW(1), LW(5))
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.0f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 14, -1)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(6), LW(2))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), INF_LAUNCH)
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 21, -1)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baWaitIdle, -1)
    /* her beat: a ripple under the foe, and she bursts up out of the boards with her flaming Shade Fist, her press
     * as it lands */
    CALL(baLead, 0, LW(6))
    CALL(baArm, LW(15), LW(6))
    CALL(btlevtcmd_GetPos, LW(15), LW(0), EVT_NULLPTR, LW(2))
    CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    SET_VALUE(LW(7), LW(1))
    ADD(LW(7), 1)
    CALL(evt_eff, 0, STRING("ripple"), 1, LW(0), LW(7), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    WAIT_FRAMES(4)
    SUBTRACT(LW(6), 4)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_VIVIAN_ATTACK2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PTR_A1_2"))
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(1.0f))
    CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), LW(6), -1)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    CALL(evt_snd_sfxon, STRING("SFX_BTL_VIVIAN_ATTACK4"), 0)
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* her fist glances off: the groan, she wobbles a moment */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(baPose, LW(15), TP_STAGGER)
        CALL(baSquash, LW(15), SQ_WINDUP)
        WAIT_FRAMES(10)
    ELSE
        SET_VALUE(LW(11), LW(15))
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
    END_IF
    /* the launch: Mario shoots up out of her shadow (a ripple), hammer up through the flight; his hold, let go as he
     * lands on the foe */
    CALL(baCamNote)
    CALL(baArmHold, LW(14), INF_FLIGHT)
    CALL(btlevtcmd_GetPos, LW(14), LW(0), EVT_NULLPTR, LW(2))
    CALL(btlevtcmd_GetHomePos, LW(14), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    ADD(LW(1), 1)
    CALL(evt_eff, 0, STRING("ripple"), 1, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baPose, LW(14), TP_JUMP)
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(14), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), INF_MARIO)
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.7f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), INF_FLIGHT, -1)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    /* she sinks back into her shadow out of his way and glides back under the boards */
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        WAIT_FRAMES(4)
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PTR_A1_1"))
        CALL(baSquash, LW(15), SQ_CROUCH)
        CALL(btlevtcmd_GetHeight, LW(15), LW(5))
        ADD(LW(5), SHADE_DEPTH)
        CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        SUBTRACT(LW(1), LW(5))
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.0f))
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 10, -1)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(6), LW(2))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), INF_VIV_SPOT)
        ADD(LW(2), 10)
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 14, -1)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    WAIT_FRAMES(8)
    CALL(baHammerPose, 0, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_POWER2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baWaitMark, LW(14), -10)
    CALL(baHammerPose, 1, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(baWaitIdle, LW(14)) /* (let go early: the swing comes as he lands) */
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_SWING1"), 0)
    CALL(baHammerPose, 2, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    WAIT_FRAMES(3)
    CALL(baHammerPose, 3, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
    CALL(evt_btl_camera_shake_h, 0, 3, 0, 10, 13)
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    IF_INT_NOT_EQUAL(LW(10), 0)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            /* both good: the punch in, her fire's roar, a burst off the foe */
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_punch_in)
            END_SIBLING_EVENT
            CALL(evt_snd_sfxon, STRING("SFX_BTL_VIVIAN_MAGIC1"), 0)
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.2f), 0, 0, 0, 0, 0, 0, 0)
        END_IF
        CALL(baFinale, 2)
    END_IF
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* his miss: he lands hard and tumbles */
        SET_VALUE(LW(11), LW(14))
        SET_VALUE(LW(6), INF_MARIO)
        SET_VALUE(LW(7), 0)
        CALL_CHILD(ba_tumble)
    ELSE
        SET_VALUE(LW(5), 8)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            SET_VALUE(LW(5), 10)
        END_IF
        SET_VALUE(LW(11), LW(14))
        CALL_CHILD(ba_hitstop)
    END_IF
    /* she resurfaces behind him (a ripple), a twirl at the top: a Stylish press, her flourish */
    CALL(baWaitIdle, LW(15))
    CALL(baArmStylish, LW(15), 15)
    CALL(btlevtcmd_GetPos, LW(15), LW(0), EVT_NULLPTR, LW(2))
    CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    SET_VALUE(LW(7), LW(1))
    ADD(LW(7), 1)
    CALL(evt_eff, 0, STRING("ripple"), 1, LW(0), LW(7), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_VIVIAN_ATTACK2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baPose, LW(15), TP_JUMP)
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.8f))
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 26, -1)
        CALL(baSquash, LW(15), SQ_LAND)
        CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baWaitJudged, LW(15), LW(7))
    IF_INT_NOT_EQUAL(LW(7), 0)
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PTR_O_1"))
        CALL(baStylish, LW(15))
        LOOP(12)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 30, 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
    END_IF
    CALL(baWaitIdle, -1)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_cheer) /* (the shared victory hop: both where they stand) */
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()
