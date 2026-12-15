/* Ms. Mowz's duo moves, choreographed (duo_team_pc.c, team_beats.h): Slap Smash and Dizzy Smash. */
#include "duo_team.h"

#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_unit.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"

/* her poses by role (unit_party_chuchurina.c's): the slap's wind-up, the Tease's spinning leap, the dizzy reel of a
 * failed Stylish, the hurt, standing, the joy and the pleased pose after her slaps */
const PortTeamPoses gDuoPosesMowz = {{
    "PCH_A1_1", /* TP_CROUCH */
    "PCH_B_1",  /* TP_JUMP */
    "PCH_B_1",  /* TP_FALL */
    "PCH_D_3",  /* TP_STAGGER */
    "PCH_D_1",  /* TP_HURT */
    "PCH_S_1",  /* TP_GETUP */
    "PCH_Y_1",  /* TP_VICTORY */
    "PCH_A1_3", /* TP_FIST */
    "PCH_S_1",  /* TP_STAND */
}};

#define SLAP_NEAR 34   /* Slap Smash: her spot in front of the foe */
#define SLAP_HIT 14    /* where her slap lands */
#define SLAP_FAR 104   /* Mario's spot, behind her */
#define SLAP_BACK 150  /* where her flip back over Mario lands */
#define SLAP_HAMMER 40 /* where Mario's charge stops, hammer down on the foe */
#define SLAP_FLIP 18   /* her flip's frames (the Stylish at its top) */

/* Slap Smash: the two line up before the foe, Ms. Mowz in front. She winds up and slaps it (B on her cue as her
 * hand lands: the hit-stop); the slap's spin flips her up and back over Mario's head, twirling (B as she tops out:
 * a Stylish, her joy pose up there). As she lands behind him Mario charges in under her, hammer raised, and brings
 * it down (A on his cue as it lands), each beat sooner than the last. Every beat good: the punch-in, the long
 * hit-stop and the shared victory hop. A missed slap glances off and she reels back dizzy; a missed hammer glances
 * off the boards; the other still plays their half. */
EVT_BEGIN(duo_slap_smash)
    CALL(baFinale, 1)
    CALL(baRatingSide, 3)
    /* the line: Ms. Mowz near the foe, Mario behind her */
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), SLAP_NEAR)
    SET_VALUE(LW(7), 0)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), SLAP_FAR)
    SET_VALUE(LW(7), -6)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    /* one fixed frame from behind her flip's landing to past the foe */
    CALL(btlevtcmd_GetPos, LW(14), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(3), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_GREATER(LW(5), LW(6))
        SET_VALUE(LW(0), LW(5))
        SET_VALUE(LW(5), LW(6))
        SET_VALUE(LW(6), LW(0))
    END_IF
    SUBTRACT(LW(5), 80)
    ADD(LW(6), 80)
    SET_VALUE(LW(9), 520)
    CALL_CHILD(ba_frame_cam)
    /* her beat: the wind-up, then a step in and the slap as her hand lands */
    CALL(baLead, 0, LW(6))
    CALL(baArm, LW(15), LW(6))
    CALL(baPose, LW(15), TP_CROUCH)
    CALL(baSquash, LW(15), SQ_WINDUP)
    CALL(baWaitMark, LW(15), -6)
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PCH_A1_2"))
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), SLAP_HIT)
    CALL(btlevtcmd_GetPos, LW(15), EVT_NULLPTR, LW(1), LW(2))
    CALL(btlevtcmd_MovePosition, LW(15), LW(0), LW(1), LW(2), 6, -1, 0)
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_CHUCHURINA_ATTACK1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* her miss: the slap glances off (the groan, a puff), she reels back behind Mario, dizzy a moment */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
        ADD(LW(1), 24)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
        CALL(baPose, LW(15), TP_HURT)
        CALL(baBusy, LW(15), 1)
        BEGIN_SIBLING_EVENT
            CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(1.2f))
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
            CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), SLAP_BACK)
            CALL(btlevtcmd_GetPos, LW(15), EVT_NULLPTR, EVT_NULLPTR, LW(2))
            ADD(LW(2), 12)
            CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), SLAP_FLIP, -1)
            CALL(baSquash, LW(15), SQ_LAND)
            CALL(baPose, LW(15), TP_STAGGER)
            WAIT_FRAMES(20)
            CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
            CALL(baBusy, LW(15), 0)
        END_SIBLING_EVENT
        WAIT_FRAMES(SLAP_FLIP)
    ELSE
        SET_VALUE(LW(11), LW(15))
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
        /* the slap's spin flips her up and back over Mario, twirling: B as she tops out is a Stylish */
        CALL(baArmStylish, LW(15), SLAP_FLIP / 2)
        CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_CHURINA_CONFUSE1_2"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(baPose, LW(15), TP_JUMP)
        CALL(baSquash, LW(15), SQ_STRETCH)
        CALL(baBusy, LW(15), 1)
        BEGIN_SIBLING_EVENT
            CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(1.2f))
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
            CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), SLAP_BACK)
            CALL(btlevtcmd_GetPos, LW(15), EVT_NULLPTR, EVT_NULLPTR, LW(2))
            ADD(LW(2), 12)
            CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), SLAP_FLIP, -1)
            CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
            CALL(baSquash, LW(15), SQ_LAND)
            CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
            CALL(baBusy, LW(15), 0)
        END_SIBLING_EVENT
        /* (her twirl: two turns over the flip, the joy pose at the top on a good press) */
        LOOP(SLAP_FLIP / 2)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 40, 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(baWaitJudged, LW(15), LW(7))
        IF_INT_NOT_EQUAL(LW(7), 0)
            CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PCH_Y_1"))
            CALL(baStylish, LW(15))
        END_IF
        LOOP(SLAP_FLIP / 2 - 1)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 45, 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(baWaitIdle, LW(15))
        CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
    END_IF
    /* Mario's beat: he charges as she lands, hammer up, and brings it down (A as it lands) */
    CALL(baLead, 2, LW(6))
    CALL(baArm, LW(14), LW(6))
    CALL(baHammerPose, 0, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_POWER2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), SLAP_HAMMER)
        CALL(btlevtcmd_GetPos, LW(14), EVT_NULLPTR, LW(1), LW(2))
        CALL(btlevtcmd_MovePosition, LW(14), LW(0), LW(1), LW(2), 9, -1, 0)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baWaitMark, LW(14), -6)
    CALL(baHammerPose, 1, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baSquash, LW(14), SQ_WINDUP)
    CALL(baWaitMark, LW(14), -3)
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_SWING1"), 0)
    CALL(baHammerPose, 2, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(baWaitIdle, LW(14))
    CALL(baHammerPose, 3, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    IF_INT_EQUAL(LW(10), 0)
        /* (the missed hammer glances off: the groan and a puff where it came down) */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetPos, LW(14), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), SLAP_HIT)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
    ELSE
        CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_punch_in)
            END_SIBLING_EVENT
        END_IF
        CALL(baFinale, 2)
    END_IF
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        SET_VALUE(LW(11), LW(14))
        CALL_CHILD(ba_miss)
    ELSE
        SET_VALUE(LW(5), 4)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            SET_VALUE(LW(5), 10)
        END_IF
        SET_VALUE(LW(11), LW(14))
        CALL_CHILD(ba_hitstop)
        WAIT_FRAMES(6)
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

#define DIZZY_HIT 14    /* Dizzy Smash: where her slap lands */
#define DIZZY_TOP 112   /* her spot, the top Mario's hammer sets spinning */
#define DIZZY_FAR 146   /* Mario's spot, a hammer's reach behind her */
#define DIZZY_BACK 78   /* where her flip off the foe lands */
#define DIZZY_HAMMER 36 /* where Mario's leap comes down, hammer first */
#define DIZZY_FLIP 18   /* her flip's frames (the Stylish at its top) */

/* Dizzy Smash: Ms. Mowz pirouettes a hammer's reach in front of Mario, who swings and sets her spinning like a top
 * (A on his cue as the hammer meets her: the launch); she whirls across to the foe and her slap comes out of the
 * spin (B as it lands: the hit-stop, the dizzy blow). The slap flips her up and back, twirling (B at the top: a
 * Stylish), and as she lands Mario leaps over her, hammer high, and slams it down on the foe (A as he lands), each
 * beat sooner than the last. Every beat good: the punch-in, a burst of dust, the long hit-stop and the shared
 * victory hop. A missed launch glances off her and she totters in dizzy (her slap still to play); a missed slap or
 * hammer as Slap Smash's. */
EVT_BEGIN(duo_dizzy_smash)
    CALL(baFinale, 1)
    CALL(baRatingSide, 3)
    /* the line: Ms. Mowz a hammer's reach in front of Mario */
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), DIZZY_TOP)
    SET_VALUE(LW(7), 0)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), DIZZY_FAR)
    SET_VALUE(LW(7), -6)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    /* one fixed frame from behind Mario to past the foe */
    CALL(btlevtcmd_GetPos, LW(14), LW(5), EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(3), LW(6), EVT_NULLPTR, EVT_NULLPTR)
    IF_INT_GREATER(LW(5), LW(6))
        SET_VALUE(LW(0), LW(5))
        SET_VALUE(LW(5), LW(6))
        SET_VALUE(LW(6), LW(0))
    END_IF
    SUBTRACT(LW(5), 60)
    ADD(LW(6), 80)
    SET_VALUE(LW(9), 540)
    CALL_CHILD(ba_frame_cam)
    /* the launch (Mario's): she starts to pirouette, he winds up and swings into her (A as it meets her) */
    CALL(baLead, 0, LW(6))
    CALL(baArm, LW(14), LW(6))
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PCH_I_1"))
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_CHURINA_CONFUSE1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        LOOP(18)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 20, 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baHammerPose, 0, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baSquash, LW(14), SQ_WINDUP)
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_POWER2"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baWaitMark, LW(14), -7)
    CALL(baHammerPose, 1, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baWaitMark, LW(14), -3)
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_SWING1"), 0)
    CALL(baHammerPose, 2, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(baHammerPose, 3, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baWaitIdle, LW(15))
    IF_INT_EQUAL(LW(10), 0)
        /* (it glances off her: the groan, a puff, she reels dizzy) */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
        ADD(LW(1), 24)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
        CALL(baPose, LW(15), TP_STAGGER)
        CALL(baSquash, LW(15), SQ_WINDUP)
    ELSE
        /* (the launch lands: a tap, both held a moment, its rating) */
        CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_CHURINA_CONFUSE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(baSquash, LW(15), SQ_CROUCH)
        CALL(baFreeze, LW(14), 1, 1)
        CALL(baFreeze, LW(15), 1, 1)
        CALL(evt_btl_camera_shake_h, 0, 2, 0, 8, 13)
        WAIT_FRAMES(3)
        CALL(baFreeze, LW(14), 1, 0)
        CALL(baFreeze, LW(15), 1, 0)
        CALL(baSquash, LW(15), SQ_STRETCH)
        SET_VALUE(LW(11), LW(14))
        CALL_CHILD(ba_prize_here)
    END_IF
    /* her beat: she whirls across to the foe and slaps out of the spin (B as her hand lands) */
    CALL(baLead, 1, LW(6))
    CALL(baArm, LW(15), LW(6))
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), DIZZY_HIT)
        CALL(btlevtcmd_GetPos, LW(15), EVT_NULLPTR, LW(1), LW(2))
        CALL(btlevtcmd_MovePosition, LW(15), LW(0), LW(1), LW(2), LW(6), -1, 0)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    IF_INT_EQUAL(LW(10), 0)
        WAIT_FRAMES(12)
    ELSE
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PCH_I_1"))
        LOOP(12)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 30, 0)
            WAIT_FRAMES(1)
        END_LOOP
    END_IF
    CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PCH_A1_2"))
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(baWaitIdle, LW(15))
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_CHUCHURINA_ATTACK1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* her miss: the slap glances off, she reels back out of Mario's way, dizzy a moment */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))
        ADD(LW(1), 24)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
        CALL(baPose, LW(15), TP_HURT)
        CALL(baBusy, LW(15), 1)
        BEGIN_SIBLING_EVENT
            CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(1.0f))
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
            CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), DIZZY_BACK)
            CALL(btlevtcmd_GetPos, LW(15), EVT_NULLPTR, EVT_NULLPTR, LW(2))
            ADD(LW(2), 14)
            CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), DIZZY_FLIP, -1)
            CALL(baSquash, LW(15), SQ_LAND)
            CALL(baPose, LW(15), TP_STAGGER)
            WAIT_FRAMES(20)
            CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
            CALL(baBusy, LW(15), 0)
        END_SIBLING_EVENT
        WAIT_FRAMES(DIZZY_FLIP)
    ELSE
        SET_VALUE(LW(11), LW(15))
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
        /* the slap flips her up and back off the foe, twirling: B as she tops out is a Stylish */
        CALL(baArmStylish, LW(15), DIZZY_FLIP / 2)
        CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_BTL_CHURINA_CONFUSE1_2"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(baPose, LW(15), TP_JUMP)
        CALL(baSquash, LW(15), SQ_STRETCH)
        CALL(baBusy, LW(15), 1)
        BEGIN_SIBLING_EVENT
            CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(1.2f))
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
            CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), DIZZY_BACK)
            CALL(btlevtcmd_GetPos, LW(15), EVT_NULLPTR, EVT_NULLPTR, LW(2))
            ADD(LW(2), 14)
            CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), DIZZY_FLIP, -1)
            CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
            CALL(baSquash, LW(15), SQ_LAND)
            CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
            CALL(baBusy, LW(15), 0)
        END_SIBLING_EVENT
        LOOP(DIZZY_FLIP / 2)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 40, 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(baWaitJudged, LW(15), LW(7))
        IF_INT_NOT_EQUAL(LW(7), 0)
            CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PCH_Y_1"))
            CALL(baStylish, LW(15))
        END_IF
        LOOP(DIZZY_FLIP / 2 - 1)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 45, 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(baWaitIdle, LW(15))
        CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
    END_IF
    /* Mario's beat: as she lands he leaps over her, hammer high, and slams it down (A as he lands) */
    CALL(baLead, 2, LW(6))
    CALL(baArm, LW(14), LW(6))
    CALL(baHammerPose, 0, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), DIZZY_HAMMER)
        CALL(btlevtcmd_GetPos, LW(14), EVT_NULLPTR, LW(1), LW(2))
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(1.8f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), LW(6), -1)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baWaitMark, LW(14), -6)
    CALL(baHammerPose, 1, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baWaitMark, LW(14), -3)
    CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_SWING1"), 0)
    CALL(baHammerPose, 2, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(baWaitIdle, LW(14))
    CALL(baHammerPose, 3, LW(5))
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, LW(5))
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    IF_INT_EQUAL(LW(10), 0)
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetPos, LW(14), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), DIZZY_HIT)
        CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(0.5f), 0, 0, 0, 0, 0, 0, 0)
    ELSE
        CALL(evt_snd_sfxon, STRING("SFX_MARIO_HAMMER_HIT_GROUND1"), 0)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            BEGIN_SIBLING_EVENT
                CALL_CHILD(ba_punch_in)
            END_SIBLING_EVENT
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            CALL(evt_eff, 0, STRING("kemuri_test"), 4, LW(0), LW(1), LW(2), FLOAT(1.2f), 0, 0, 0, 0, 0, 0, 0)
        END_IF
        CALL(baFinale, 2)
    END_IF
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        SET_VALUE(LW(11), LW(14))
        CALL_CHILD(ba_miss)
    ELSE
        SET_VALUE(LW(5), 4)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            SET_VALUE(LW(5), 10)
        END_IF
        SET_VALUE(LW(11), LW(14))
        CALL_CHILD(ba_hitstop)
        WAIT_FRAMES(6)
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
