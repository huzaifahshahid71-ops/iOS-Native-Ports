/* Goombella's duo moves, choreographed (duo_team_pc.c, team_beats.h): Twin Bonk and Bonk Barrage. */
#include "duo_team.h"

#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_unit.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"

/* her poses by role (unit_party_christine.c's): the wind-up, the jump, the headbonk, the peril wobble, the hurt,
 * standing, the joy and the appeal */
const PortTeamPoses gDuoPosesGoombella = {{
    "PKR_A_2B", /* TP_CROUCH */
    "PKR_J_1A", /* TP_JUMP */
    "PKR_J_1B", /* TP_FALL */
    "PKR_D_2",  /* TP_STAGGER */
    "PKR_D_1",  /* TP_HURT */
    "PKR_S_1",  /* TP_GETUP */
    "PKR_Y_1",  /* TP_VICTORY */
    "PKR_O_1",  /* TP_FIST */
    "PKR_S_1",  /* TP_STAND */
}};

#define BONK_NEAR 46 /* Goombella's spot in front of the foe (Mario springs off her head), Mario's behind her */
#define BONK_FAR 96

/* Twin Bonk: the two line up before the foe, Goombella in front. Mario springs off her head and stomps it (A on
 * his cue as he lands: the hit-stop, his bounce back up); as he bounces she launches off the ground and headbonks
 * it right behind him (B on her cue as she lands), the second hit-stop longer and, both good, the punch-in. A miss
 * lands hard and tumbles off; the other still plays their half. Both good: the shared victory hop. */
EVT_BEGIN(duo_twin_bonk)
    CALL(baFinale, 1)
    /* the line: Goombella near the foe, Mario behind her */
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), BONK_NEAR)
    SET_VALUE(LW(7), 0)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), BONK_FAR)
    SET_VALUE(LW(7), 0)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    /* one steady camera on the foe and the pair; every rating in the slot at the top */
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, LW(3), LW(14))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 220)
    CALL(baRatingSide, 3)
    CALL(baCamNote)
    /* the springboard: she ducks, he crouches and springs onto her head */
    CALL(baPose, LW(15), TP_CROUCH)
    CALL(baSquash, LW(15), SQ_WINDUP)
    CALL(baPose, LW(14), TP_CROUCH)
    CALL(baSquash, LW(14), SQ_WINDUP)
    WAIT_FRAMES(4)
    CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(15), LW(5))
    ADD(LW(1), LW(5))
    ADD(LW(1), -6)
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(baPose, LW(14), TP_JUMP)
    CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.69921875f))
    CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 8, -1)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_KURI_ATTACK1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    /* Mario's beat: off her head onto the foe, his press as he lands */
    CALL(baArm, LW(14), 20)
    CALL(baSquash, LW(14), SQ_STRETCH)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), 20)
    CALL_CHILD(ba_stomp_in)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* his miss: he lands hard and tumbles back behind her */
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), BONK_FAR)
            SET_VALUE(LW(7), 0)
            CALL_CHILD(ba_tumble)
        END_SIBLING_EVENT
    ELSE
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
        /* his bounce: high off the foe, back behind her */
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), BONK_FAR)
            SET_VALUE(LW(7), 0)
            CALL_CHILD(ba_hop_spot)
        END_SIBLING_EVENT
    END_IF
    /* her beat: she launches as he leaves the foe, her headbonk as she lands */
    CALL(baCamNote)
    CALL(baArm, LW(15), 18)
    CALL(baPose, LW(15), TP_CROUCH)
    CALL(baSquash, LW(15), SQ_WINDUP)
    WAIT_FRAMES(3)
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(baPose, LW(15), TP_JUMP)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.69921875f))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    ADD(LW(2), 6)
    CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 15, -1)
    CALL(baPose, LW(15), TP_FALL)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    IF_INT_NOT_EQUAL(LW(10), 0)
        CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_KURI_ATTACK1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            /* both good: the finish reads apart: the punch in, the thud, a burst of dust */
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
        SET_VALUE(LW(6), BONK_NEAR)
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
    /* her bounce back off it */
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), BONK_NEAR)
    SET_VALUE(LW(7), 0)
    CALL_CHILD(ba_hop_spot)
    CALL(baWaitIdle, -1)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_cheer) /* (the shared victory hop: both where they stand) */
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()

/* Bonk Barrage (Ultra): Goombella in front, Mario behind. He hops onto her helmet; she crouches under him (her
 * headbonk's wind-up, the ponytail back) and pops up on her cue (B): the boost flings him high over the foe (a weak
 * pop: a low fling and her wobble). From the top he tucks and dives (A on his cue as he lands: his stomp, the
 * hit-stop, his bounce back behind her); as he leaves the foe she takes off, spinning onto it (her Multibonk's
 * spin), her headbonk on her cue (B), each beat sooner than the last. Her bounce off it: a Stylish press at its
 * top flips her. All good: the punch-in on her bonk and the shared victory hop. */
EVT_BEGIN(duo_bonk_barrage)
    CALL(baFinale, 1)
    /* the line: Goombella near the foe, Mario behind her */
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), BONK_NEAR)
    SET_VALUE(LW(7), 0)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), BONK_FAR)
    SET_VALUE(LW(7), 0)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    /* one steady camera on the foe and Mario (room above for his fling); every rating in the slot at the top */
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, LW(3), LW(14))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 240)
    CALL(baRatingSide, 3)
    CALL(baCamNote)
    /* the boost (her beat, no hit): he hops onto her helmet, she crouches under him and pops on her cue */
    CALL(baLead, 0, LW(8))
    ADD(LW(8), 2)
    CALL(baArm, LW(15), LW(8))
    CALL(baPose, LW(14), TP_CROUCH)
    CALL(baSquash, LW(14), SQ_WINDUP)
    WAIT_FRAMES(2)
    CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(15), LW(5))
    ADD(LW(1), LW(5))
    ADD(LW(1), -6)
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(baPose, LW(14), TP_JUMP)
    CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.69921875f))
    CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 10, -1)
    CALL(baPose, LW(14), TP_CROUCH)
    CALL(baSquash, LW(14), SQ_CROUCH)
    CALL(baPose, LW(15), TP_CROUCH)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_LANDING1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baWaitMark, LW(15), -5)
    CALL(baSquash, LW(15), SQ_WINDUP)
    CALL(baWaitMark, LW(15), -2)
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(baPose, LW(15), TP_JUMP)
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    ADD(LW(2), 5)
    IF_INT_NOT_EQUAL(LW(10), 0)
        /* a good pop: the bonk's thud, her hop under him, high; its rating */
        CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_KURI_ATTACK2"), EVT_NULLPTR, 0, EVT_NULLPTR)
        ADD(LW(1), 64)
        SET_VALUE(LW(9), LW(1))
        CALL(baBusy, LW(15), 1)
        BEGIN_SIBLING_EVENT
            CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(1.4f))
            CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 10, -1)
            CALL(baSquash, LW(15), SQ_LAND)
            CALL(baPose, LW(15), TP_STAND)
            CALL(baBusy, LW(15), 0)
        END_SIBLING_EVENT
        SET_VALUE(LW(11), LW(15))
        CALL_CHILD(ba_prize_here)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        ADD(LW(2), 5)
        SET_VALUE(LW(1), LW(9))
    ELSE
        /* a weak pop: a low fling, her wobble */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(baPose, LW(15), TP_STAGGER)
        CALL(baSquash, LW(15), SQ_WINDUP)
        ADD(LW(1), 40)
    END_IF
    /* the fling: up off her helmet to over the foe */
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(baPose, LW(14), TP_JUMP)
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.69921875f))
    CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 18, -1)
    /* Mario's beat: a hang at the top, tucked, the dive, his press as he lands */
    CALL(baCamNote)
    CALL(baLead, 1, LW(8))
    CALL(baArm, LW(14), LW(8))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_Z_11"))
    CALL(baSquash, LW(14), SQ_WINDUP)
    WAIT_FRAMES(4)
    CALL(baSquash, LW(14), SQ_STRETCH)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), LW(8))
    SUBTRACT(LW(6), 4)
    CALL_CHILD(ba_stomp_in)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* his miss: he lands hard and tumbles back behind her */
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), BONK_FAR)
            SET_VALUE(LW(7), 0)
            CALL_CHILD(ba_tumble)
        END_SIBLING_EVENT
    ELSE
        SET_VALUE(LW(11), LW(14))
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
        /* his bounce: off the foe, back behind her */
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), BONK_FAR)
            SET_VALUE(LW(7), 0)
            CALL_CHILD(ba_hop_spot)
        END_SIBLING_EVENT
    END_IF
    /* her beat: she takes off as he leaves the foe, spinning onto it (her Multibonk's spin), her press as she
     * lands; sooner again */
    CALL(baWaitIdle, LW(15))
    CALL(baCamNote)
    CALL(baLead, 2, LW(8))
    CALL(baArm, LW(15), LW(8))
    CALL(baPose, LW(15), TP_CROUCH)
    CALL(baSquash, LW(15), SQ_WINDUP)
    WAIT_FRAMES(3)
    SUBTRACT(LW(8), 3)
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(baPose, LW(15), TP_JUMP)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_SetRotateOffset, LW(15), 0, 14, 0)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.69921875f))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        ADD(LW(2), 6)
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), LW(8), -1)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    /* (the spin: a whole turn on the way up and over, done before she lands) */
    LOOP(9)
        CALL(btlevtcmd_AddRotate, LW(15), 0, 0, 40)
        WAIT_FRAMES(1)
    END_LOOP
    CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
    CALL(btlevtcmd_SetRotateOffset, LW(15), 0, 0, 0)
    CALL(baPose, LW(15), TP_FALL)
    CALL(baWaitIdle, LW(15))
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    IF_INT_NOT_EQUAL(LW(10), 0)
        CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_KURI_ATTACK1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            /* all good: the punch in, the thud, her own puff of dust */
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_punch_in)
            END_SIBLING_EVENT
            CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            CALL(evt_eff64, STRING(""), STRING("kemuri2_n64"), 2, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
        END_IF
        CALL(baFinale, 2)
    END_IF
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        SET_VALUE(LW(11), LW(15))
        SET_VALUE(LW(6), BONK_NEAR)
        SET_VALUE(LW(7), 0)
        CALL_CHILD(ba_tumble)
        CALL(baWaitIdle, -1)
        RETURN
    END_IF
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(5), 4)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        SET_VALUE(LW(5), 10)
    END_IF
    CALL_CHILD(ba_hitstop)
    /* her bounce off it, high and slow: a Stylish press at its top flips her */
    CALL(baArmStylish, LW(15), 12)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(baSquash, LW(15), SQ_STRETCH)
        CALL(baPose, LW(15), TP_JUMP)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), BONK_NEAR)
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.42f))
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 30, -1)
        CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
        CALL(btlevtcmd_SetRotateOffset, LW(15), 0, 0, 0)
        CALL(baSquash, LW(15), SQ_LAND)
        CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baWaitJudged, LW(15), LW(7))
    IF_INT_NOT_EQUAL(LW(7), 0)
        /* (the flip: her headbonk pose, a whole roll round her middle, done before she lands) */
        CALL(baPose, LW(15), TP_FALL)
        CALL(baStylish, LW(15))
        CALL(btlevtcmd_SetRotateOffset, LW(15), 0, 14, 0)
        LOOP(15)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 0, 24)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
        CALL(btlevtcmd_SetRotateOffset, LW(15), 0, 0, 0)
        CALL(baPose, LW(15), TP_JUMP)
    END_IF
    CALL(baWaitIdle, -1)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_cheer) /* (the shared victory hop: both where they stand) */
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()
