/* Bobbery's duo moves, choreographed (duo_team_pc.c, team_beats.h): Blast Bounce and Mega Blast. Both are his
 * fuse and his blast, and the blast throws Mario up into the air. */
#include "duo_team.h"

#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_unit.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"

/* his poses by role (unit_party_sanders.c's): the jump, the fall, the fizzle (a dud fuse), the hurt, standing, the
 * joy and the appeal */
const PortTeamPoses gDuoPosesBobbery = {{
    NULL,  /* TP_CROUCH */
    "J_1A", /* TP_JUMP */
    "J_1B", /* TP_FALL */
    "F_1",  /* TP_STAGGER */
    "D_1",  /* TP_HURT */
    "S_1",  /* TP_GETUP */
    "Y_1",  /* TP_VICTORY */
    "O_1",  /* TP_FIST */
    "S_1",  /* TP_STAND */
}};

#define BOB_NEAR 44 /* Bobbery's spot, right in front of the foe (his blast reaches it) */
#define BOB_FAR 100 /* Mario's, behind him; where the blast throws Mario back down */
#define BOB_BACK 72 /* where his own blast hops Bobbery back to */

/* The line: Bobbery up close to the foe, Mario behind him; Bobbery lights his fuse (A_3, a puff off the fuse);
 * one steady camera on the foe and Mario, every rating in the slot at the top. Uses LW(0)-LW(2), LW(5)-LW(7),
 * LW(9), LW(11). */
static EVT_BEGIN(bob_line_up)
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), BOB_NEAR)
    SET_VALUE(LW(7), 0)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), BOB_FAR)
    SET_VALUE(LW(7), -4)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, LW(3), LW(14))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 220)
    CALL(baRatingSide, 3)
    CALL(baCamNote)
    /* the fuse lit */
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("A_3"))
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(15), LW(5))
    ADD(LW(1), LW(5))
    CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.4f), 0, 0, 0, 0, 0, 0, 0)
    WAIT_FRAMES(6)
    RETURN
EVT_END()

/* Bobbery blows up where he stands: LW(10) his beat's result (a miss: a weak pop), LW(9) 1 for Mega Blast's
 * bigger blast (two bursts, a long hard shake). Uses LW(0)-LW(2), LW(5). */
static EVT_BEGIN(bob_boom)
    CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(15), LW(5))
    DIVIDE(LW(5), 2)
    ADD(LW(1), LW(5))
    IF_INT_EQUAL(LW(10), 0)
        CALL(evt_snd_sfxon, STRING("SFX_BTL_THUNDERS_ATTACK3"), 0)
        CALL(evt_eff64, STRING(""), STRING("bomb_n64"), 0, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
        CALL(evt_btl_camera_shake_h, 0, 2, 0, 10, 13)
        RETURN
    END_IF
    IF_INT_EQUAL(LW(9), 0)
        CALL(evt_snd_sfxon, STRING("SFX_BTL_THUNDERS_ATTACK3"), 0)
        CALL(evt_eff64, STRING(""), STRING("bomb_n64"), 1, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
        CALL(evt_btl_camera_shake_h, 0, 5, 0, 10, 13)
        RETURN
    END_IF
    CALL(evt_snd_sfxon, STRING("SFX_BTL_THUNDERS_ATTACK4"), 0)
    CALL(evt_eff64, STRING(""), STRING("bomb_n64"), 1, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    ADD(LW(1), 26)
    CALL(evt_eff64, STRING(""), STRING("bomb_n64"), 0, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    CALL(evt_btl_camera_shake_h, 0, 8, 0, 20, 13)
    RETURN
EVT_END()

/* A dud: Bobbery's fuse fizzles (F_1, his "down" sound), he sags, then stands. Run in a sibling, Bobbery marked
 * busy first; it clears that. */
static EVT_BEGIN(bob_fizzle)
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("F_1"))
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_THUNDERS_DOWN1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baSquash, LW(15), SQ_CROUCH)
    WAIT_FRAMES(28)
    CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
    CALL(baBusy, LW(15), 0)
    RETURN
EVT_END()

/* The blast throws Mario: high up and back to his spot behind (LW(9) 1: Mega Blast's higher, longer arc), one
 * fixed frame from past his landing to past the foe, tall enough for the top of the arc; a Stylish press (A) as he
 * peaks flips him over. Waits for his landing. Uses LW(0)-LW(2), LW(5)-LW(7), LW(9). */
static EVT_BEGIN(bob_launch)
    SET_VALUE(LW(7), LW(9))
    CALL(btlevtcmd_GetPos, LW(14), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(3), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_GREATER(LW(5), LW(6))
        SET_VALUE(LW(0), LW(5))
        SET_VALUE(LW(5), LW(6))
        SET_VALUE(LW(6), LW(0))
    END_IF
    SUBTRACT(LW(5), 130)
    ADD(LW(6), 130)
    SET_VALUE(LW(9), 620)
    IF_INT_NOT_EQUAL(LW(7), 0)
        SET_VALUE(LW(9), 680)
    END_IF
    CALL_CHILD(ba_frame_cam)
    IF_INT_EQUAL(LW(7), 0)
        CALL(baArmStylish, LW(14), 14)
    ELSE
        CALL(baArmStylish, LW(14), 17)
    END_IF
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(baSquash, LW(14), SQ_STRETCH)
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_J_1B"))
        CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(14), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), BOB_FAR)
        ADD(LW(2), -4)
        IF_INT_EQUAL(LW(7), 0)
            CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.55f))
            CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 32, -1)
        ELSE
            CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.5f))
            CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 38, -1)
        END_IF
        CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
        CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 0, 0)
        CALL(baSquash, LW(14), SQ_LAND)
        CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baWaitJudged, LW(14), LW(6))
    IF_INT_NOT_EQUAL(LW(6), 0)
        /* the flip: a whole roll around his middle before he lands */
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_A_3A"))
        CALL(baStylish, LW(14))
        CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 14, 0)
        LOOP(18)
            CALL(btlevtcmd_AddRotate, LW(14), 0, 0, 20)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
        CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 0, 0)
    END_IF
    CALL(baWaitIdle, LW(14))
    RETURN
EVT_END()

/* Blast Bounce: Bobbery waddles up to the foe, fuse lit; Mario springs over him and stomps it (A as he lands), then
 * bounces back onto Bobbery's head, Bobbery sagging under him; the fuse runs out as Mario lands (B on Bobbery's cue,
 * sooner than Mario's): the blast hits the foe and throws Mario sky high and back behind, a Stylish flip (A) at the
 * top; Bobbery hops back from his own blast. A missed stomp tumbles Mario off (Bobbery still blows); a dud fuse is a
 * weak pop that throws Mario off hard and fizzles Bobbery. Both good: the punch-in and the shared victory hop. */
EVT_BEGIN(duo_blast_bounce)
    CALL(baFinale, 1)
    CALL_CHILD(bob_line_up)
    /* Mario's beat: over Bobbery onto the foe, his press as he lands */
    CALL(baLead, 0, LW(6))
    SET_VALUE(LW(0), LW(6))
    ADD(LW(0), 4)
    CALL(baArm, LW(14), LW(0))
    CALL(baPose, LW(14), TP_CROUCH)
    CALL(baSquash, LW(14), SQ_WINDUP)
    WAIT_FRAMES(4)
    CALL(baSquash, LW(14), SQ_STRETCH)
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_stomp_in)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baWaitJudged, LW(14), LW(10))
    SET_VALUE(LW(8), LW(10)) /* (Mario's result: 0, he isn't riding the bomb) */
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    CALL(baLead, 1, LW(12))
    IF_INT_EQUAL(LW(8), 0)
        /* his miss: he lands hard and tumbles back behind; Bobbery's fuse burns on */
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), BOB_FAR)
            SET_VALUE(LW(7), -4)
            CALL_CHILD(ba_tumble)
        END_SIBLING_EVENT
        CALL(baCamNote)
        CALL(baArm, LW(15), LW(12))
        CALL(baSquash, LW(15), SQ_WINDUP)
    ELSE
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
        /* Bobbery's beat armed as Mario takes off: his bounce back onto the bomb's head lands 4 frames before it */
        CALL(baCamNote)
        CALL(baArm, LW(15), LW(12))
        CALL(baSquash, LW(15), SQ_WINDUP)
        CALL(baSquash, LW(14), SQ_STRETCH)
        CALL(baPose, LW(14), TP_JUMP)
        CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHeight, LW(15), LW(5))
        ADD(LW(1), LW(5))
        ADD(LW(1), -4)
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.69921875f))
        SUBTRACT(LW(12), 4)
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), LW(12), -1)
        CALL(baPose, LW(14), TP_CROUCH)
        CALL(baSquash, LW(14), SQ_LAND)
        CALL(baSquash, LW(15), SQ_CROUCH)
    END_IF
    /* Bobbery's beat: the blast */
    CALL(baWaitJudged, LW(15), LW(10))
    SET_VALUE(LW(12), LW(10)) /* (Bobbery's result) */
    SET_VALUE(LW(9), 0)
    CALL_CHILD(bob_boom)
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    IF_INT_NOT_EQUAL(LW(10), 0)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_punch_in)
            END_SIBLING_EVENT
        END_IF
        CALL(baFinale, 2)
    END_IF
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_strike)
    IF_INT_NOT_EQUAL(LW(12), 0)
        SET_VALUE(LW(5), 4)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            SET_VALUE(LW(5), 10)
        END_IF
        CALL_CHILD(ba_hitstop)
    END_IF
    /* Bobbery: hopped back by his own blast, or a dud's fizzle */
    CALL(baBusy, LW(15), 1)
    IF_INT_EQUAL(LW(12), 0)
        BEGIN_SIBLING_EVENT
            CALL_CHILD(bob_fizzle)
        END_SIBLING_EVENT
    ELSE
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(15))
            SET_VALUE(LW(6), BOB_BACK)
            SET_VALUE(LW(7), 0)
            CALL_CHILD(ba_hop_spot)
        END_SIBLING_EVENT
    END_IF
    /* Mario, riding the bomb: thrown sky high (the Stylish flip), or off hard by a dud */
    IF_INT_NOT_EQUAL(LW(8), 0)
        IF_INT_EQUAL(LW(12), 0)
            CALL(baBusy, LW(14), 1)
            BEGIN_SIBLING_EVENT
                SET_VALUE(LW(11), LW(14))
                SET_VALUE(LW(6), BOB_FAR)
                SET_VALUE(LW(7), -4)
                CALL_CHILD(ba_tumble)
            END_SIBLING_EVENT
        ELSE
            SET_VALUE(LW(9), 0)
            CALL_CHILD(bob_launch)
        END_IF
    END_IF
    CALL(baWaitIdle, -1)
    /* (both hits good: the shared victory hop; the Stylish is a bonus, not a condition) */
    IF_INT_NOT_EQUAL(LW(8), 0)
        IF_INT_NOT_EQUAL(LW(12), 0)
            CALL_CHILD(ba_cheer)
        END_IF
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()

/* Mega Blast: the fuse lit, Bobbery swells as it burns down while Mario springs over him onto the foe: one mark for
 * both (A and B together, as Mario lands): Mario's stomp, the hit-stop, and Bobbery's big blast at once (two bursts,
 * a hard shake), which throws Mario off the foe higher than Blast Bounce's, a Stylish flip (A) at the top; Bobbery
 * hops back from his own blast. A missed stomp tumbles Mario off; a dud fuse pops and fizzles and Mario hops back.
 * Both good: the punch-in and the shared victory hop. */
EVT_BEGIN(duo_mega_blast)
    CALL(baFinale, 1)
    CALL_CHILD(bob_line_up)
    /* the together beat: both cues on one mark, Mario's landing */
    CALL(baArmTogether, 26)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        /* (the fuse burning down: Bobbery swells and sags, then braces) */
        LOOP(3)
            CALL(baSquash, LW(15), SQ_WINDUP)
            WAIT_FRAMES(4)
            CALL(baSquash, LW(15), SQ_STRETCH)
            WAIT_FRAMES(4)
        END_LOOP
        CALL(baSquash, LW(15), SQ_CROUCH)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baPose, LW(14), TP_CROUCH)
    CALL(baSquash, LW(14), SQ_WINDUP)
    WAIT_FRAMES(6)
    CALL(baSquash, LW(14), SQ_STRETCH)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), 20)
    CALL_CHILD(ba_stomp_in)
    CALL(baSquash, LW(14), SQ_LAND)
    /* Mario's half */
    CALL(baWaitJudged, LW(14), LW(10))
    SET_VALUE(LW(8), LW(10)) /* (Mario's result) */
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_NOT_EQUAL(LW(8), 0)
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
    END_IF
    /* Bobbery's half: the big blast */
    CALL(baWaitIdle, LW(15))
    CALL(baWaitJudged, LW(15), LW(10))
    SET_VALUE(LW(12), LW(10)) /* (Bobbery's result) */
    SET_VALUE(LW(9), 1)
    CALL_CHILD(bob_boom)
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    IF_INT_NOT_EQUAL(LW(10), 0)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_punch_in)
            END_SIBLING_EVENT
        END_IF
        CALL(baFinale, 2)
    END_IF
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_strike)
    IF_INT_NOT_EQUAL(LW(12), 0)
        SET_VALUE(LW(5), 4)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            SET_VALUE(LW(5), 10)
        END_IF
        CALL_CHILD(ba_hitstop)
    END_IF
    /* Bobbery: hopped back by his own blast, or a dud's fizzle */
    CALL(baBusy, LW(15), 1)
    IF_INT_EQUAL(LW(12), 0)
        BEGIN_SIBLING_EVENT
            CALL_CHILD(bob_fizzle)
        END_SIBLING_EVENT
    ELSE
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(15))
            SET_VALUE(LW(6), BOB_BACK)
            SET_VALUE(LW(7), 0)
            CALL_CHILD(ba_hop_spot)
        END_SIBLING_EVENT
    END_IF
    /* Mario, on the foe: a miss tumbles off; a dud lets him hop back; the blast throws him sky high */
    IF_INT_EQUAL(LW(8), 0)
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), BOB_FAR)
            SET_VALUE(LW(7), -4)
            CALL_CHILD(ba_tumble)
        END_SIBLING_EVENT
    ELSE
        IF_INT_EQUAL(LW(12), 0)
            CALL(baBusy, LW(14), 1)
            BEGIN_SIBLING_EVENT
                SET_VALUE(LW(11), LW(14))
                SET_VALUE(LW(6), BOB_FAR)
                SET_VALUE(LW(7), -4)
                CALL_CHILD(ba_hop_spot)
            END_SIBLING_EVENT
        ELSE
            SET_VALUE(LW(9), 1)
            CALL_CHILD(bob_launch)
        END_IF
    END_IF
    CALL(baWaitIdle, -1)
    IF_INT_NOT_EQUAL(LW(8), 0)
        IF_INT_NOT_EQUAL(LW(12), 0)
            CALL_CHILD(ba_cheer)
        END_IF
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()
