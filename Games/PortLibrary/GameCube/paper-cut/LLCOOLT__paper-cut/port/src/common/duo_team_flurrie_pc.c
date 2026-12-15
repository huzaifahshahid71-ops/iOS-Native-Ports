/* Flurrie's duo moves, choreographed (duo_team_pc.c, team_beats.h): Cloud Crush and Gale Crush. */
#include "duo_team.h"

#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_unit.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"

/* her poses by role (unit_party_clauda.c's): the body slam's rise and crush, the peril wobble, the hurt, floating,
 * the joy and the appeal (no crouch of her own: she floats) */
const PortTeamPoses gDuoPosesFlurrie = {{
    NULL,       /* TP_CROUCH */
    "PWD_A1_1", /* TP_JUMP */
    "PWD_A1_2", /* TP_FALL */
    "PWD_D_2",  /* TP_STAGGER */
    "PWD_D_1",  /* TP_HURT */
    "PWD_S_1",  /* TP_GETUP */
    "PWD_Y_1",  /* TP_VICTORY */
    "PWD_O_1",  /* TP_FIST */
    "PWD_S_1",  /* TP_STAND */
}};

#define CLOUD_NEAR 58 /* Cloud Crush: Flurrie's spot in front of the foe, Mario's behind her */
#define CLOUD_FAR 112
#define CLOUD_OVER 22 /* her hover with him aboard: this far in front of the foe's middle, this high over it */
#define CLOUD_UP 40

/* Cloud Crush: Mario hops up onto Flurrie and she floats him up over the foe like a cloud (the carry). He springs
 * off her and stomps it (A on his cue as he lands: the hit-stop, his bounce back); as he lands she drops her whole
 * weight on it, her body slam (B on her cue as she lands), the second hit-stop longer and, all good, the punch-in.
 * She bounces back up off it and a Stylish press at the top twirls her (the crowd's Star Power). A miss lands hard
 * and tumbles off; the other still plays their half. All good: the shared victory hop. */
EVT_BEGIN(duo_cloud_crush)
    CALL(baFinale, 1)
    CALL(baRatingSide, 3)
    /* the line: Flurrie near the foe, Mario behind her */
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), CLOUD_NEAR)
    SET_VALUE(LW(7), 0)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), CLOUD_FAR)
    SET_VALUE(LW(7), 0)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    /* one fixed frame from behind Mario to past the foe, tall enough for the hover */
    CALL(btlevtcmd_GetPos, LW(14), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(3), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_GREATER(LW(5), LW(6))
        SET_VALUE(LW(0), LW(5))
        SET_VALUE(LW(5), LW(6))
        SET_VALUE(LW(6), LW(0))
    END_IF
    SUBTRACT(LW(5), 80)
    ADD(LW(6), 118)
    SET_VALUE(LW(9), 700)
    CALL_CHILD(ba_frame_cam)
    /* the hop on: she stops bobbing, he crouches and springs up onto her */
    CALL(duoPartnerFloat, 0)
    CALL(baPose, LW(14), TP_CROUCH)
    CALL(baSquash, LW(14), SQ_WINDUP)
    WAIT_FRAMES(5)
    CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(15), LW(5))
    ADD(LW(1), LW(5))
    ADD(LW(1), -8)
    ADD(LW(2), 2)
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(baPose, LW(14), TP_JUMP)
    CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.69921875f))
    CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 14, -1)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_LANDING1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_I_Y"))
    WAIT_FRAMES(4)
    /* the carry: a puff of cloud under her and she floats up over the foe, him aboard */
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PWD_A1_1"))
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_CLAUD_ATTACK1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
    CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.0f), 0, 0, 0, 0, 0, 0, 0)
    CALL(btlevtcmd_GetPos, LW(15), EVT_NULLPTR, EVT_NULLPTR, LW(9))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    SET_VALUE(LW(2), LW(9))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), CLOUD_OVER)
    ADD(LW(1), CLOUD_UP)
    CALL(btlevtcmd_GetHeight, LW(15), LW(5))
    SET_VALUE(LW(6), LW(1))
    ADD(LW(6), LW(5))
    ADD(LW(6), -8)
    SET_VALUE(LW(7), LW(2))
    ADD(LW(7), 2)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.15f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(6), LW(7), 26, -1)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.15f))
    CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 26, -1)
    CALL(baWaitIdle, LW(14))
    /* Mario's beat: off her onto the foe, his press as he lands */
    CALL(baLead, 0, LW(12))
    CALL(baArm, LW(14), LW(12))
    CALL(baSquash, LW(14), SQ_WINDUP)
    WAIT_FRAMES(4)
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(baSquash, LW(15), SQ_LAND)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), LW(12))
    ADD(LW(6), -4)
    CALL_CHILD(ba_stomp_in)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baWaitJudged, LW(14), LW(10))
    /* her beat: she drops the moment he lands, her body slam as she lands */
    CALL(baLead, 1, LW(12))
    CALL(baArm, LW(15), LW(12))
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PWD_A1_1"))
        CALL(baSquash, LW(15), SQ_STRETCH)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        ADD(LW(2), 6)
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.69921875f))
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), LW(12), -1)
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PWD_A1_2"))
        CALL(baSquash, LW(15), SQ_LAND)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    /* his hit, then his bounce back (or the tumble) out from under her */
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), CLOUD_FAR)
            SET_VALUE(LW(7), 0)
            CALL_CHILD(ba_tumble)
        END_SIBLING_EVENT
    ELSE
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), CLOUD_FAR)
            SET_VALUE(LW(7), 0)
            CALL_CHILD(ba_hop_spot)
        END_SIBLING_EVENT
    END_IF
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    IF_INT_NOT_EQUAL(LW(10), 0)
        CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_CLAUD_ATTACK2"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.0f), 0, 0, 0, 0, 0, 0, 0)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_punch_in)
            END_SIBLING_EVENT
            CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
        END_IF
        CALL(baFinale, 2)
    END_IF
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        SET_VALUE(LW(6), CLOUD_NEAR)
        SET_VALUE(LW(7), 0)
        CALL_CHILD(ba_tumble)
        CALL(baWaitIdle, -1)
        RETURN
    END_IF
    SET_VALUE(LW(5), 4)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        SET_VALUE(LW(5), 10)
    END_IF
    CALL_CHILD(ba_hitstop)
    /* her bounce back up off it: a Stylish press at the top twirls her, blowing a kiss to the crowd */
    CALL(baArmStylish, LW(15), 12)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(baWaitJudged, LW(15), LW(7))
        IF_INT_NOT_EQUAL(LW(7), 0)
            CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PWD_O_1"))
            CALL(baStylish, LW(15))
            LOOP(15)
                CALL(btlevtcmd_AddRotate, LW(15), 0, 24, 0)
                WAIT_FRAMES(1)
            END_LOOP
            CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
        END_IF
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(baPose, LW(15), TP_JUMP)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), CLOUD_NEAR)
    CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.42f))
    CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 28, -1)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(baWaitIdle, LW(15))
    CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
    CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
    CALL(baWaitIdle, -1)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_cheer) /* (the shared victory hop: both where they stand) */
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()

#define GALE_MARIO 62    /* Gale Crush: Mario's spot in front of the foe, Flurrie's behind him (her gust's reach) */
#define GALE_FLURRIE 132
#define GALE_LAND 96     /* where she bounces back to after the slam */
#define GALE_OVER 34     /* her hover before the slam: this far in front of the foe's middle, this high over it */
#define GALE_UP 84

/* Gale Crush: Mario stands before the foe, Flurrie behind him. She breathes in (a charge: hold B, let go as it
 * fills) and her gust sweeps him up spinning over the foe (a weak one only lifts him low, and she wobbles). From
 * the top he stomps it (A as he lands); as he dives she rises behind him, and the moment he lands she slams down
 * on it (B as she lands): the second hit-stop longer and, all good, the punch-in and a thud of dust. All good so
 * far: her landing's shock pops Mario up where he stands, a Stylish press at the top flips him. A miss lands hard
 * and tumbles off; the other still plays their half. All good: the shared victory hop. */
EVT_BEGIN(duo_gale_crush)
    CALL(baFinale, 1)
    CALL(baRatingSide, 3)
    /* the line: Mario near the foe, Flurrie behind him */
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), GALE_FLURRIE)
    SET_VALUE(LW(7), 4)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), GALE_MARIO)
    SET_VALUE(LW(7), -2)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    /* one fixed frame from behind Flurrie to past the foe, tall enough for the lift */
    CALL(btlevtcmd_GetPos, LW(15), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(3), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_GREATER(LW(5), LW(6))
        SET_VALUE(LW(0), LW(5))
        SET_VALUE(LW(5), LW(6))
        SET_VALUE(LW(6), LW(0))
    END_IF
    SUBTRACT(LW(5), 70)
    ADD(LW(6), 118)
    SET_VALUE(LW(9), 680)
    CALL_CHILD(ba_frame_cam)
    /* the breath: she draws it in and puffs up while it's held; Mario braces */
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PWD_A2_1"))
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_CLAUD_BREATH1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baSquash, LW(15), SQ_WINDUP)
    CALL(baArmHold, LW(15), 32)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        WAIT_FRAMES(6)
        LOOP(14)
            CALL(baArmed, LW(15), LW(0))
            IF_INT_EQUAL(LW(0), 0)
                BREAK_LOOP
            END_IF
            CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PWD_A2_2"))
            CALL(baSquash, LW(15), SQ_LAND)
            WAIT_FRAMES(3)
        END_LOOP
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baPose, LW(14), TP_CROUCH)
    CALL(baSquash, LW(14), SQ_WINDUP)
    CALL(baWaitJudged, LW(15), LW(12))
    CALL(baWaitIdle, LW(15))
    /* the gust */
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PWD_A2_3"))
    CALL(evt_snd_sfxon, STRING("SFX_BTL_CLAUD_BREATH3"), 0)
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
    IF_INT_NOT_EQUAL(LW(12), 0)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.2f), 0, 0, 0, 0, 0, 0, 0)
        SET_VALUE(LW(11), LW(15))
        CALL_CHILD(ba_prize_here)
    ELSE
        /* (a weak breath: a puff, the groan, and she wobbles) */
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(baPose, LW(15), TP_STAGGER)
        CALL(baSquash, LW(15), SQ_WINDUP)
    END_IF
    /* Mario swept up spinning over the foe */
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_A_1A"))
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_BTL_JUMP_KURURIN1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 12, 0)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        LOOP(18)
            CALL(btlevtcmd_AddRotate, LW(14), 0, 40, 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
        CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 0, 0)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 14)
    IF_INT_NOT_EQUAL(LW(12), 0)
        ADD(LW(1), 72)
    ELSE
        ADD(LW(1), 46)
    END_IF
    CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.5f))
    CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 22, -1)
    CALL(baWaitIdle, LW(14))
    /* Mario's beat: a tuck at the top, the stomp, his press as he lands; she rises behind him as he dives */
    CALL(baLead, 1, LW(12))
    CALL(baArm, LW(14), LW(12))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_Z_11"))
    CALL(baSquash, LW(14), SQ_WINDUP)
    WAIT_FRAMES(4)
    CALL(duoPartnerFloat, 0)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PWD_A1_1"))
        CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_CLAUD_ATTACK1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(baSquash, LW(15), SQ_STRETCH)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), GALE_OVER)
        ADD(LW(1), GALE_UP)
        ADD(LW(2), -4)
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.3f))
        SET_VALUE(LW(5), LW(12))
        ADD(LW(5), -4)
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), LW(5), -1)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baSquash, LW(14), SQ_STRETCH)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), LW(12))
    ADD(LW(6), -4)
    CALL_CHILD(ba_stomp_in)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baWaitJudged, LW(14), LW(10))
    /* her beat: from her hover she slams down the moment he lands, her press as she lands */
    CALL(baWaitIdle, LW(15))
    CALL(baLead, 2, LW(12))
    CALL(baArm, LW(15), LW(12))
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        ADD(LW(2), 6)
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.9f))
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), LW(12), -1)
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PWD_A1_2"))
        CALL(baSquash, LW(15), SQ_LAND)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    /* his hit, then his bounce back to his spot (or the tumble) */
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), GALE_MARIO)
            SET_VALUE(LW(7), -2)
            CALL_CHILD(ba_tumble)
        END_SIBLING_EVENT
    ELSE
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), GALE_MARIO)
            SET_VALUE(LW(7), -2)
            CALL_CHILD(ba_hop_spot)
        END_SIBLING_EVENT
    END_IF
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    IF_INT_NOT_EQUAL(LW(10), 0)
        CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_CLAUD_ATTACK2"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.0f), 0, 0, 0, 0, 0, 0, 0)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_punch_in)
            END_SIBLING_EVENT
            CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.6f), 0, 0, 0, 0, 0, 0, 0)
        END_IF
        CALL(baFinale, 2)
    END_IF
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        SET_VALUE(LW(6), GALE_LAND)
        SET_VALUE(LW(7), 4)
        CALL_CHILD(ba_tumble)
        CALL(baWaitIdle, -1)
        RETURN
    END_IF
    SET_VALUE(LW(5), 4)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        SET_VALUE(LW(5), 10)
    END_IF
    CALL_CHILD(ba_hitstop)
    /* she bounces back off it */
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        SET_VALUE(LW(11), LW(15))
        SET_VALUE(LW(6), GALE_LAND)
        SET_VALUE(LW(7), 4)
        CALL_CHILD(ba_hop_spot)
    END_SIBLING_EVENT
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        /* all good so far: her landing's shock pops Mario up where he stands, a Stylish press at the top flips him */
        CALL(baWaitIdle, LW(14))
        CALL(baArmStylish, LW(14), 12)
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            CALL(baWaitJudged, LW(14), LW(7))
            IF_INT_NOT_EQUAL(LW(7), 0)
                CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_A_3A"))
                CALL(baStylish, LW(14))
                CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 14, 0)
                LOOP(17)
                    CALL(btlevtcmd_AddRotate, LW(14), 0, 0, 20)
                    WAIT_FRAMES(1)
                END_LOOP
                CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
                CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 0, 0)
            END_IF
            CALL(baBusy, LW(14), 0)
        END_SIBLING_EVENT
        CALL(baSquash, LW(14), SQ_STRETCH)
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_J_1B"))
        CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.42f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 30, -1)
        CALL(baSquash, LW(14), SQ_LAND)
        CALL(baWaitIdle, LW(14))
        CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
        CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 0, 0)
        CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
    END_IF
    CALL(baWaitIdle, -1)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_cheer) /* (the shared victory hop: both where they stand) */
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()
