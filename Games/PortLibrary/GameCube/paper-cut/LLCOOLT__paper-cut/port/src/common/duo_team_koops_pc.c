/* Koops's duo moves, choreographed (duo_team_pc.c, team_beats.h): Shell Stomp and Shell Quake. */
#include "duo_team.h"

#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_unit.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"

/* his poses by role (unit_party_nokotarou.c's): the guard tuck, standing for the hop, the shell, the peril wobble,
 * the hurt, standing, the joy and the appeal */
const PortTeamPoses gDuoPosesKoops = {{
    "PNK_G_1", /* TP_CROUCH */
    NULL,      /* TP_JUMP */
    "PNK_K_1", /* TP_FALL */
    "PNK_D_2", /* TP_STAGGER */
    "PNK_D_1", /* TP_HURT */
    "PNK_S_1", /* TP_GETUP */
    "PNK_Y_1", /* TP_VICTORY */
    "PNK_O_1", /* TP_FIST */
    "PNK_S_1", /* TP_STAND */
}};

#define KS_KOOPS 150    /* Shell Stomp: Koops's spot in front of the foe, Mario's behind him */
#define KS_MARIO 190
#define KS_RIDE 72      /* where the ride ends and Mario springs off */
#define KS_SHELL 10     /* the shell's slam */
#define KS_BACK 122     /* Mario's bounce back */
#define KS_KOOPS_END 70 /* the shell's ricochet */
#define KS_DEPTH 8

/* Shell Stomp: Koops pulls into his shell and spins up; Mario hops on top (B as he lands: Koops kicks off) and
 * rides the spinning shell in, springs off it and stomps the foe (A as he lands); as he bounces back over it the
 * shell shoots in and slams the foe (B as it hits), each beat sooner than the last. The shell ricochets up and
 * Koops pops out at the top (a Stylish B), flips and lands. A miss: a groan and a puff, a slow ride, a tumble; the
 * other still plays his half. All good: the punch-in and the shared victory hop. */
EVT_BEGIN(duo_shell_stomp)
    CALL(baFinale, 1)
    /* the line: Koops in front, Mario behind him */
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), KS_KOOPS)
    SET_VALUE(LW(7), KS_DEPTH)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), KS_MARIO)
    SET_VALUE(LW(7), KS_DEPTH)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    /* one steady camera on the foe and Mario; every rating in the slot at the top */
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, LW(3), LW(14))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 240)
    CALL(baRatingSide, 3)
    CALL(baCamNote)
    /* Koops pulls into his shell: a puff, a tuck and a spin up */
    CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
    CALL(evt_eff, 0, STRING("kemuri_test"), 5, LW(0), LW(1), LW(2), FLOAT(1.0f), 0, 0, 0, 0, 0, 0, 0)
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PNK_K_2"))
    CALL(baSquash, LW(15), SQ_CROUCH)
    LOOP(8)
        CALL(btlevtcmd_AddRotate, LW(15), 0, 27, 0)
        WAIT_FRAMES(1)
    END_LOOP
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PNK_K_1"))
    /* Koops's beat: Mario hops onto the spinning shell, Koops's press as he lands kicks it off */
    CALL(baLead, 0, LW(8))
    CALL(baArm, LW(15), LW(8))
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        LOOP(LW(8))
            CALL(btlevtcmd_AddRotate, LW(15), 0, 30, 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baPose, LW(14), TP_CROUCH)
    CALL(baSquash, LW(14), SQ_WINDUP)
    WAIT_FRAMES(4)
    SET_VALUE(LW(9), LW(8))
    SUBTRACT(LW(9), 4)
    CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(15), LW(5))
    DIVIDE(LW(5), 2)
    ADD(LW(1), LW(5))
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(baPose, LW(14), TP_JUMP)
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.69921875f))
    CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), LW(9), -1)
    CALL(baPose, LW(14), TP_STAND)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(baWaitIdle, LW(15))
    IF_INT_EQUAL(LW(10), 0)
        /* (no kick: the groan, a puff off the shell, and it lurches off slowly) */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
        CALL(baSquash, LW(15), SQ_WINDUP)
        SET_VALUE(LW(9), 30)
    ELSE
        SET_VALUE(LW(11), LW(15))
        CALL_CHILD(ba_prize_here)
        CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
        CALL(evt_eff, 0, STRING("kemuri_test"), 5, LW(0), LW(1), LW(2), FLOAT(1.0f), 0, 0, 0, 0, 0, 0, 0)
        SET_VALUE(LW(9), 18)
    END_IF
    /* the ride: the shell spins in with Mario on top (the same run, the same frames) */
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), KS_RIDE)
    ADD(LW(2), KS_DEPTH)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetPos, LW(14), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_MovePosition, LW(14), LW(0), LW(1), LW(2), LW(9), -1, 0)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        LOOP(LW(9))
            CALL(btlevtcmd_AddRotate, LW(15), 0, 36, 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    CALL(btlevtcmd_MovePosition, LW(15), LW(0), LW(1), LW(2), LW(9), -1, 0)
    CALL(baWaitIdle, -1)
    /* Mario's beat: off the shell onto the foe, his press as he lands */
    CALL(baLead, 1, LW(6))
    CALL(baArm, LW(14), LW(6))
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(baSquash, LW(15), SQ_LAND)
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_stomp_in)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* his miss: he lands hard and tumbles back over the shell */
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), KS_BACK)
            SET_VALUE(LW(7), 0)
            CALL_CHILD(ba_tumble)
        END_SIBLING_EVENT
    ELSE
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
        /* his bounce: back over the shell as it shoots in under him */
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), KS_BACK)
            SET_VALUE(LW(7), 0)
            CALL_CHILD(ba_hop_spot)
        END_SIBLING_EVENT
    END_IF
    /* Koops's beat: the shell shoots in and slams the foe, his press as it hits */
    CALL(baCamNote)
    CALL(baLead, 2, LW(8))
    CALL(baArm, LW(15), LW(8))
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        LOOP(LW(8))
            CALL(btlevtcmd_AddRotate, LW(15), 0, 45, 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), KS_SHELL)
    ADD(LW(2), KS_DEPTH)
    CALL(btlevtcmd_MovePosition, LW(15), LW(0), LW(1), LW(2), LW(8), -1, 0)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(baWaitIdle, LW(15))
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    IF_INT_NOT_EQUAL(LW(10), 0)
        CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_NOKO_ATTACK2"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            /* both good: the punch in, the thud, a burst of dust */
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
        /* the shell bonks off weakly: Koops tumbles out of it */
        SET_VALUE(LW(11), LW(15))
        SET_VALUE(LW(6), KS_KOOPS_END)
        SET_VALUE(LW(7), KS_DEPTH)
        CALL_CHILD(ba_tumble)
        CALL(baWaitIdle, -1)
        RETURN
    END_IF
    SET_VALUE(LW(5), 4)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        SET_VALUE(LW(5), 10)
    END_IF
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_hitstop)
    /* the ricochet: the shell flies up and back, Koops pops out at the top (a Stylish press) */
    CALL(baArmStylish, LW(15), 13)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(baSquash, LW(15), SQ_STRETCH)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), KS_KOOPS_END)
        ADD(LW(2), KS_DEPTH)
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.5f))
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 26, -1)
        CALL(baSquash, LW(15), SQ_LAND)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    LOOP(10)
        CALL(btlevtcmd_AddRotate, LW(15), 0, 40, 0)
        WAIT_FRAMES(1)
    END_LOOP
    CALL(baWaitJudged, LW(15), LW(7))
    IF_INT_NOT_EQUAL(LW(7), 0)
        CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PNK_E_3"))
        CALL(baStylish, LW(15))
        CALL(btlevtcmd_SetRotateOffset, LW(15), 0, 10, 0)
        LOOP(12)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 0, 30)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
        CALL(btlevtcmd_SetRotateOffset, LW(15), 0, 0, 0)
    ELSE
        LOOP(8)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 30, 0)
            WAIT_FRAMES(1)
        END_LOOP
    END_IF
    CALL(baWaitIdle, -1)
    /* out of the shell as he lands (his own pop-out: a turn and he stands) */
    IF_INT_EQUAL(LW(7), 0)
        CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
        LOOP(8)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 45, 0)
            WAIT_FRAMES(1)
        END_LOOP
    END_IF
    CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
    CALL(btlevtcmd_SetRotateOffset, LW(15), 0, 0, 0)
    CALL(baPose, LW(15), TP_STAND)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_cheer) /* (the shared victory hop: both where they stand) */
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()

#define KQ_MARIO 124      /* Shell Quake: Mario's spot in front of the foe, Koops's just in front of his hammer */
#define KQ_KOOPS 88
#define KQ_SWING 44       /* where Mario hammers the foe */
#define KQ_SHELL 10       /* the shell's slam */
#define KQ_KOOPS_END 140  /* the shell's ricochet back over Mario */
#define KQ_BACK 90        /* Mario's hop back off the quake */
#define KQ_DEPTH 8

/* Shell Quake: Koops pulls into his shell and spins up in front of Mario, who raises his hammer. Mario whacks the
 * shell (A as the hammer lands) and it shoots at the foe (B as it hits), ricochets back over Mario's head as he
 * runs in after it, and lands as Mario's hammer comes down on the foe (A): the quake, the dust, the shake; the
 * jolt pops Koops out of his shell and bounces Mario up off his hammer, a flip (a Stylish A). Each beat sooner than
 * the last. A miss: the hammer glances (the shell crawls off), the shell tumbles out, the hammer whiffs; the other
 * still plays his half. All good: the punch-in and the shared victory hop. */
EVT_BEGIN(duo_shell_quake)
    CALL(baFinale, 1)
    /* the line: Koops in front of Mario's hammer */
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), KQ_KOOPS)
    SET_VALUE(LW(7), KQ_DEPTH)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), KQ_MARIO)
    SET_VALUE(LW(7), 0)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, LW(3), LW(14))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 230)
    CALL(baRatingSide, 3)
    CALL(baCamNote)
    /* Koops pulls into his shell; Mario raises his hammer */
    CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
    CALL(evt_eff, 0, STRING("kemuri_test"), 5, LW(0), LW(1), LW(2), FLOAT(1.0f), 0, 0, 0, 0, 0, 0, 0)
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PNK_K_2"))
    CALL(baSquash, LW(15), SQ_CROUCH)
    CALL(baHammerPose, 0, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baSquash, LW(14), SQ_WINDUP)
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_POWER2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    LOOP(6)
        CALL(btlevtcmd_AddRotate, LW(15), 0, 27, 0)
        WAIT_FRAMES(1)
    END_LOOP
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PNK_K_1"))
    /* Mario's launch: the hammer comes down on the spinning shell, his press as it lands */
    CALL(baLead, 0, LW(8))
    CALL(baArm, LW(14), LW(8))
    SET_VALUE(LW(9), LW(8))
    SUBTRACT(LW(9), 8)
    LOOP(LW(9))
        CALL(btlevtcmd_AddRotate, LW(15), 0, 30, 0)
        WAIT_FRAMES(1)
    END_LOOP
    CALL(baHammerPose, 1, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    LOOP(6)
        CALL(btlevtcmd_AddRotate, LW(15), 0, 36, 0)
        WAIT_FRAMES(1)
    END_LOOP
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_SWING1"), 0)
    CALL(baHammerPose, 2, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    WAIT_FRAMES(2)
    CALL(baHammerPose, 3, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baSquash, LW(14), SQ_LAND)
    IF_INT_EQUAL(LW(10), 0)
        /* (the hammer glances off: the groan, a puff, the shell crawls off) */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
        CALL(baSquash, LW(15), SQ_WINDUP)
        SET_VALUE(LW(8), 24)
    ELSE
        /* the whack: both held a moment, the shell squashed flat, then off it goes */
        CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
        CALL(baSquash, LW(15), SQ_CROUCH)
        CALL(baFreeze, LW(14), 1, 1)
        CALL(baFreeze, LW(15), 1, 1)
        WAIT_FRAMES(3)
        CALL(baFreeze, LW(14), 1, 0)
        CALL(baFreeze, LW(15), 1, 0)
        SET_VALUE(LW(11), LW(14))
        CALL_CHILD(ba_prize_here)
        CALL(baLead, 1, LW(8))
    END_IF
    /* Koops's beat: the shell shoots at the foe, his press as it hits; Mario runs in after it */
    CALL(baArm, LW(15), LW(8))
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), KQ_SWING)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetPos, LW(14), EVT_NULLPTR, LW(1), LW(2))
        CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_RUN)
        CALL(btlevtcmd_MovePosition, LW(14), LW(0), LW(1), LW(2), LW(8), -1, 0)
        CALL(baHammerPose, 0, LW(5))
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        LOOP(LW(8))
            CALL(btlevtcmd_AddRotate, LW(15), 0, 45, 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), KQ_SHELL)
    ADD(LW(2), KQ_DEPTH)
    CALL(btlevtcmd_MovePosition, LW(15), LW(0), LW(1), LW(2), LW(8), -1, 0)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(baWaitIdle, LW(15))
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    IF_INT_NOT_EQUAL(LW(10), 0)
        CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_NOKO_ATTACK2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    END_IF
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_strike)
    SET_VALUE(LW(12), 0) /* (1: the shell flew back and spins where it landed) */
    IF_INT_EQUAL(LW(10), 0)
        /* the shell bonks off weakly: Koops tumbles out of it, back behind Mario */
        CALL(baBusy, LW(15), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(15))
            SET_VALUE(LW(6), KQ_KOOPS_END)
            SET_VALUE(LW(7), KQ_DEPTH)
            CALL_CHILD(ba_tumble)
        END_SIBLING_EVENT
    ELSE
        SET_VALUE(LW(5), 4)
        SET_VALUE(LW(11), LW(15))
        CALL_CHILD(ba_hitstop)
        /* the ricochet: back over Mario's head, landing as his hammer comes down */
        SET_VALUE(LW(12), 1)
        CALL(baBusy, LW(15), 1)
        BEGIN_SIBLING_EVENT
            CALL(baSquash, LW(15), SQ_STRETCH)
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
            CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), KQ_KOOPS_END)
            ADD(LW(2), KQ_DEPTH)
            CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.69921875f))
            CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 16, -1)
            CALL(baSquash, LW(15), SQ_LAND)
            CALL(baBusy, LW(15), 0)
        END_SIBLING_EVENT
    END_IF
    /* Mario's beat: the hammer on the foe, his press as it lands */
    CALL(baWaitIdle, LW(14))
    CALL(baCamNote)
    CALL(baLead, 2, LW(8))
    CALL(baArm, LW(14), LW(8))
    CALL(baHammerPose, 0, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baSquash, LW(14), SQ_WINDUP)
    CALL(baWaitMark, LW(14), -8)
    CALL(baHammerPose, 1, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_SWING1"), 0)
    CALL(baHammerPose, 2, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    WAIT_FRAMES(2)
    CALL(baHammerPose, 3, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    IF_INT_NOT_EQUAL(LW(10), 0)
        /* the quake: the thud, the shake, dust along the boards under the foe */
        CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_punch_in)
            END_SIBLING_EVENT
            CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_ULTRAQUAKE1"), 0)
        ELSE
            CALL(evt_btl_camera_shake_h, 0, 4, 0, 16, 13)
        END_IF
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(3), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        ADD(LW(0), -24)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.8f), 0, 0, 0, 0, 0, 0, 0)
        ADD(LW(0), 24)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.2f), 0, 0, 0, 0, 0, 0, 0)
        ADD(LW(0), 24)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.8f), 0, 0, 0, 0, 0, 0, 0)
        CALL(baFinale, 2)
    ELSE
        /* (the hammer whiffs: the groan, a puff off the boards) */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
        ADD(LW(0), 28)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
    END_IF
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        SET_VALUE(LW(11), LW(14))
        CALL_CHILD(ba_miss)
        CALL(baWaitIdle, -1)
        IF_INT_NOT_EQUAL(LW(12), 0)
            /* (Koops pops out of his shell where it landed) */
            CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
            LOOP(8)
                CALL(btlevtcmd_AddRotate, LW(15), 0, 45, 0)
                WAIT_FRAMES(1)
            END_LOOP
            CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
            CALL(baPose, LW(15), TP_STAND)
        END_IF
        CALL(baWaitIdle, -1)
        RETURN
    END_IF
    SET_VALUE(LW(5), 4)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        SET_VALUE(LW(5), 10)
    END_IF
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_hitstop)
    /* the jolt: the quake pops Koops out of his shell where it landed */
    CALL(baWaitIdle, LW(15))
    IF_INT_NOT_EQUAL(LW(12), 0)
        CALL(baBusy, LW(15), 1)
        BEGIN_SIBLING_EVENT
            CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
            CALL(baSquash, LW(15), SQ_STRETCH)
            CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(1.4f))
            CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 10, -1)
            CALL(baSquash, LW(15), SQ_LAND)
            LOOP(8)
                CALL(btlevtcmd_AddRotate, LW(15), 0, 45, 0)
                WAIT_FRAMES(1)
            END_LOOP
            CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
            CALL(baPose, LW(15), TP_STAND)
            CALL(baBusy, LW(15), 0)
        END_SIBLING_EVENT
    END_IF
    /* and bounces Mario up off his hammer: a flip at the top (a Stylish press), landing back a step */
    CALL(baArmStylish, LW(14), 11)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(baSquash, LW(14), SQ_STRETCH)
        CALL(baPose, LW(14), TP_JUMP)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(14), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), KQ_BACK)
        CALL(btlevtcmd_GetPos, LW(14), EVT_NULLPTR, EVT_NULLPTR, LW(2))
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.6f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 22, -1)
        CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
        CALL(baSquash, LW(14), SQ_LAND)
        CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baWaitJudged, LW(14), LW(7))
    IF_INT_NOT_EQUAL(LW(7), 0)
        CALL(baStylishPose, 0, LW(5))
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
        CALL(baStylish, LW(14))
        LOOP(10)
            CALL(btlevtcmd_AddRotate, LW(14), 0, 0, 36)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
    END_IF
    CALL(baWaitIdle, -1)
    CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
    CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_cheer)
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()
