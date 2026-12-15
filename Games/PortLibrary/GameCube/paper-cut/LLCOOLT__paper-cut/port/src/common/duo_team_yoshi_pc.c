/* Yoshi's duo moves, choreographed (duo_team_pc.c, team_beats.h): Flutter Drop and Yoshi Rush. Both are his ride:
 * Mario hops onto Yoshi's back and Yoshi carries him (the flutter jump up over the foe; the dash in), then each
 * pounds it, one taking off as the other lands. */
#include "duo_team.h"

#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_unit.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"

/* his poses by role (unit_party_yoshi.c's): the Defend crouch, the jump, the fall, the peril wobble, the hurt, the
 * get-up after his Ground Pound's crash, the victory, the appeal, standing */
const PortTeamPoses gDuoPosesYoshi = {{
    "PYS_G_1",  /* TP_CROUCH */
    "PYS_J_1A", /* TP_JUMP */
    "PYS_J_1B", /* TP_FALL */
    "PYS_D_2",  /* TP_STAGGER */
    "PYS_D_1",  /* TP_HURT */
    "PYS_A_5",  /* TP_GETUP */
    "PYS_Y_1",  /* TP_VICTORY */
    "PYS_O_1",  /* TP_FIST */
    "PYS_S_1",  /* TP_STAND */
}};

#define RIDE_SADDLE 14 /* Yoshi's back: this far below his top (Mario rides standing there) */
#define RIDE_BACK 6    /* the saddle this far behind Yoshi's middle */

/* YOSHI_MOUNT: Mario hops onto Yoshi's back where he stands (no beat: the ride's set-up); LW(12) the saddle's height
 * over Yoshi's feet after it. Uses LW(0)-LW(2), LW(5). */
#define YOSHI_MOUNT                                                                                                    \
    CALL(baPose, LW(15), TP_CROUCH)                                                                                    \
    CALL(baSquash, LW(15), SQ_WINDUP)                                                                                  \
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_I_Y"))                                                        \
    CALL(baSquash, LW(14), SQ_WINDUP)                                                                                  \
    WAIT_FRAMES(4)                                                                                                     \
    CALL(btlevtcmd_GetPos, LW(15), LW(0), LW(1), LW(2))                                                                \
    CALL(btlevtcmd_FaceDirectionSub, LW(15), LW(0), RIDE_BACK)                                                         \
    CALL(btlevtcmd_GetHeight, LW(15), LW(5))                                                                           \
    SET_VALUE(LW(12), LW(5))                                                                                           \
    ADD(LW(12), -RIDE_SADDLE)                                                                                          \
    ADD(LW(1), LW(12))                                                                                                 \
    CALL(baSquash, LW(14), SQ_STRETCH)                                                                                 \
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_J_1B"))                                                       \
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)                \
    CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.69921875f))                                                           \
    CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 12, -1)                                                  \
    CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)                                                      \
    CALL(baSquash, LW(14), SQ_LAND)                                                                                    \
    CALL(baSquash, LW(15), SQ_LAND)                                                                                    \
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_LANDING1"), EVT_NULLPTR, 0, EVT_NULLPTR)                   \
    CALL(baPose, LW(15), TP_STAND)                                                                                     \
    WAIT_FRAMES(4)

/* YOSHI_FRAME: one fixed frame from behind the pair to past the foe, tall enough for the flights over it (homing on
 * a flyer tilts up into the valance: Catapult, Piggyback). Uses LW(0)-LW(2), LW(5), LW(6), LW(9). */
#define YOSHI_FRAME                                                                                                    \
    CALL(btlevtcmd_GetPos, LW(14), LW(5), EVT_NULLPTR, EVT_NULLPTR)                                                    \
    CALL(btlevtcmd_GetPos, LW(15), LW(6), EVT_NULLPTR, EVT_NULLPTR)                                                    \
    IF_INT_GREATER(LW(5), LW(6))                                                                                       \
        SET_VALUE(LW(5), LW(6))                                                                                        \
    END_IF                                                                                                             \
    SUBTRACT(LW(5), 60)                                                                                                \
    CALL(btlevtcmd_GetPos, LW(3), LW(6), EVT_NULLPTR, EVT_NULLPTR)                                                     \
    ADD(LW(6), 118)                                                                                                    \
    SET_VALUE(LW(9), 660)                                                                                              \
    CALL_CHILD(ba_frame_cam)

#define FD_YOSHI 72  /* Flutter Drop: Yoshi's take-off spot in front of the foe */
#define FD_MARIO 110 /* Mario's, behind him */
#define FD_CLIMB 22  /* the flutter jump's first leg ends this far in front of the foe, */
#define FD_RISE 40   /* this high over its hit spot; */
#define FD_HOVER 58  /* the flutter carries them on over it, this high */
#define FD_LAUNCH 56 /* the pound flings Mario this high off Yoshi's back */
#define FD_LAND 108  /* where Mario comes down after his flip */

/* Flutter Drop: Mario hops onto Yoshi's back; Yoshi crouches and flutter-jumps them both up over the foe, legs
 * whirling. Yoshi's Ground Pound drops them onto it, Mario still aboard (B on Yoshi's cue as he lands: his hit, the
 * hit-stop); the pound's rebound flings Mario high off his back while Yoshi bounces back to his spot, and Mario
 * stomps it on the way down (A on his cue as he lands, sooner than Yoshi's: the second hit-stop longer and, both
 * good, the punch-in). His bounce off it: a Stylish press at the top flips him. A miss lands hard and tumbles off;
 * the other still plays his half. All good: the shared victory hop. */
EVT_BEGIN(duo_flutter_drop)
    CALL(baFinale, 1)
    CALL(baRatingSide, 3)
    /* the line: Yoshi in front, Mario behind him */
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), FD_YOSHI)
    SET_VALUE(LW(7), 0)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), FD_MARIO)
    SET_VALUE(LW(7), 0)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    YOSHI_FRAME
    /* the ride: Mario onto his back */
    YOSHI_MOUNT
    /* the flutter jump: both up together (the same arcs, Mario on his back): a jump, then the flutter over the foe */
    CALL(baPose, LW(15), TP_CROUCH)
    CALL(baSquash, LW(15), SQ_WINDUP)
    CALL(baSquash, LW(14), SQ_WINDUP)
    WAIT_FRAMES(4)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(6), LW(7), LW(8))
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(baPose, LW(15), TP_JUMP)
        CALL(btlevtcmd_GetPos, LW(15), EVT_NULLPTR, EVT_NULLPTR, LW(2))
        SET_VALUE(LW(0), LW(6))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), FD_CLIMB)
        SET_VALUE(LW(1), LW(7))
        ADD(LW(1), FD_RISE)
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.5f))
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 16, -1)
        CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PYS_A_3")) /* (the flutter: his legs whirling) */
        SET_VALUE(LW(0), LW(6))
        SET_VALUE(LW(1), LW(7))
        ADD(LW(1), FD_HOVER)
        CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.2f))
        CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 14, -1)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetPos, LW(14), EVT_NULLPTR, EVT_NULLPTR, LW(2))
        SET_VALUE(LW(0), LW(6))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), FD_CLIMB)
        CALL(btlevtcmd_FaceDirectionSub, LW(15), LW(0), RIDE_BACK)
        SET_VALUE(LW(1), LW(7))
        ADD(LW(1), FD_RISE)
        ADD(LW(1), LW(12))
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.5f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 16, -1)
        SET_VALUE(LW(0), LW(6))
        CALL(btlevtcmd_FaceDirectionSub, LW(15), LW(0), RIDE_BACK)
        SET_VALUE(LW(1), LW(7))
        ADD(LW(1), FD_HOVER)
        ADD(LW(1), LW(12))
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.2f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 14, -1)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    /* (the flutter's kicks) */
    WAIT_FRAMES(16)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_MOVE1L"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_FRAMES(5)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_MOVE1R"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_FRAMES(5)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_MOVE1L"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baWaitIdle, -1)
    /* Yoshi's beat: the Ground Pound, Mario aboard; a hang tucked for it, the drop, his press as he lands */
    CALL(baLead, 0, LW(8))
    CALL(baArm, LW(15), LW(8))
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PYS_A_1"))
    CALL(baSquash, LW(15), SQ_WINDUP)
    CALL(baSquash, LW(14), SQ_WINDUP)
    WAIT_FRAMES(6)
    SUBTRACT(LW(8), 6)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_FaceDirectionSub, LW(15), LW(0), RIDE_BACK)
        ADD(LW(1), LW(12))
        ADD(LW(2), 6)
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.6f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), LW(8), -1)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    ADD(LW(2), 6)
    CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.6f))
    CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), LW(8), -1)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_LANDING1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baWaitIdle, LW(14))
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    SET_VALUE(LW(11), LW(15))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* his miss: he slips off it and tumbles back to his spot */
        CALL(baBusy, LW(15), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(15))
            SET_VALUE(LW(6), FD_YOSHI)
            SET_VALUE(LW(7), 0)
            CALL_CHILD(ba_tumble)
        END_SIBLING_EVENT
    ELSE
        SET_VALUE(LW(11), LW(15))
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
        /* his rebound: back off it to his spot */
        CALL(baBusy, LW(15), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(15))
            SET_VALUE(LW(6), FD_YOSHI)
            SET_VALUE(LW(7), 0)
            CALL_CHILD(ba_hop_spot)
        END_SIBLING_EVENT
    END_IF
    /* the launch: the pound flings Mario high off his back as Yoshi leaves */
    CALL(baSquash, LW(14), SQ_STRETCH)
    CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_J_1B"))
    CALL(btlevtcmd_snd_se, LW(14), STRING("SFX_VOICE_MARIO_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_GetPos, LW(14), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, LW(14), LW(0), 8)
    ADD(LW(1), FD_LAUNCH)
    CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.8f))
    CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 12, -1)
    /* Mario's beat: the stomp from the top, his press as he lands */
    CALL(baLead, 1, LW(6))
    CALL(baArm, LW(14), LW(6))
    CALL(baSquash, LW(14), SQ_STRETCH)
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_stomp_in)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    IF_INT_NOT_EQUAL(LW(10), 0)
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
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        SET_VALUE(LW(11), LW(14))
        SET_VALUE(LW(6), FD_LAND)
        SET_VALUE(LW(7), 0)
        CALL_CHILD(ba_tumble)
        CALL(baWaitIdle, -1)
        RETURN
    END_IF
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(5), 4)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        SET_VALUE(LW(5), 10)
    END_IF
    CALL_CHILD(ba_hitstop)
    /* his bounce off it, back behind Yoshi: a Stylish press at the top flips him */
    CALL(baArmStylish, LW(14), 12)
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(baSquash, LW(14), SQ_STRETCH)
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_J_1B"))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(14), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), FD_LAND)
        CALL(btlevtcmd_GetPos, LW(15), EVT_NULLPTR, EVT_NULLPTR, LW(2))
        CALL(btlevtcmd_SetFallAccel, LW(14), FLOAT(0.42f))
        CALL(btlevtcmd_JumpPosition, LW(14), LW(0), LW(1), LW(2), 30, -1)
        CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
        CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 0, 0)
        CALL(baSquash, LW(14), SQ_LAND)
        CALL(btlevtcmd_AnimeChangePoseType, LW(14), 1, BTL_POSE_STAY)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baWaitJudged, LW(14), LW(7))
    IF_INT_NOT_EQUAL(LW(7), 0)
        CALL(btlevtcmd_AnimeChangePose, LW(14), 1, STRING("M_A_3A"))
        CALL(baStylish, LW(14))
        /* (a whole roll around his middle, done before he lands: Catapult's) */
        CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 14, 0)
        LOOP(18)
            CALL(btlevtcmd_AddRotate, LW(14), 0, 0, 20)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, LW(14), 0, 0, 0)
        CALL(btlevtcmd_SetRotateOffset, LW(14), 0, 0, 0)
    END_IF
    CALL(baWaitIdle, -1)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_cheer) /* (the shared victory hop: both where they stand) */
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()

#define RUSH_YOSHI 132 /* Yoshi Rush: Yoshi's run-up spot in front of the foe */
#define RUSH_MARIO 168 /* Mario's, behind him */
#define RUSH_UNDER 42  /* where the dash ends, before the foe */
#define RUSH_TOP 40    /* Yoshi's leap tops out this high over the foe's hit spot, then the pound */
#define RUSH_HOP 86    /* Mario's spot after his stomp (deeper: clear of Yoshi's leap) */
#define RUSH_LAND 50   /* where Yoshi comes down after his spin (nearer the front) */

/* Yoshi Rush: Mario hops onto Yoshi's back; Yoshi's legs whirl in place, revving up (B held, let go as it fills),
 * and he dashes in under the foe with Mario aboard (a weak rev: a wobble, then only a trot). At the foe Yoshi
 * crouches and flings Mario off his back onto it (A on Mario's cue as he lands: his hit); as Mario bounces clear
 * Yoshi springs and Ground Pounds it (B on his cue as he lands, sooner: the finish, the longer hit-stop and, all
 * good, the punch-in). His bounce off it: a Stylish press at the top spins him, his own spin. A miss lands hard and
 * tumbles off; the other still plays his half. All good: the shared victory hop. */
EVT_BEGIN(duo_yoshi_rush)
    CALL(baFinale, 1)
    CALL(baRatingSide, 3)
    /* the line: Yoshi a run back from the foe, Mario behind him */
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), RUSH_YOSHI)
    SET_VALUE(LW(7), 0)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), RUSH_MARIO)
    SET_VALUE(LW(7), 0)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    YOSHI_FRAME
    /* the ride: Mario onto his back */
    YOSHI_MOUNT
    /* Yoshi's rev: his legs whirl in place (his Ground Pound's run-up), B held, let go as it fills */
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PYS_R_5"))
    CALL(baArmHold, LW(15), 30)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        /* (the rev builds: his steps' patter and a shudder, until it's let go) */
        LOOP(20)
            CALL(baArmed, LW(15), LW(0))
            IF_INT_EQUAL(LW(0), 0)
                BREAK_LOOP
            END_IF
            CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_MOVE1L"), EVT_NULLPTR, 0, EVT_NULLPTR)
            CALL(baSquash, LW(15), SQ_WINDUP)
            CALL(baSquash, LW(14), SQ_WINDUP)
            WAIT_FRAMES(3)
            CALL(baArmed, LW(15), LW(0))
            IF_INT_EQUAL(LW(0), 0)
                BREAK_LOOP
            END_IF
            CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_MOVE1R"), EVT_NULLPTR, 0, EVT_NULLPTR)
            WAIT_FRAMES(3)
        END_LOOP
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(baWaitIdle, LW(15))
    SET_VALUE(LW(8), LW(10)) /* (the rev's result: the dash's speed) */
    IF_INT_EQUAL(LW(8), 0)
        /* (a weak rev: the groan, a wobble under his rider) */
        CALL(evt_snd_sfxon, STRING("SFX_BTL_ACROBAT_MISS1"), 0)
        SET_VALUE(LW(11), LW(15))
        CALL_CHILD(ba_miss)
    ELSE
        SET_VALUE(LW(11), LW(15))
        CALL_CHILD(ba_prize_here)
    END_IF
    /* the dash: in under the foe, Mario riding (the two move together: the same speed over the same run) */
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), RUSH_UNDER)
        CALL(btlevtcmd_GetPos, LW(15), EVT_NULLPTR, LW(1), LW(2))
        IF_INT_EQUAL(LW(8), 0)
            CALL(btlevtcmd_SetMoveSpeed, LW(15), FLOAT(3.0f))
        ELSE
            CALL(btlevtcmd_SetMoveSpeed, LW(15), FLOAT(9.0f))
        END_IF
        CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_RUN)
        CALL(btlevtcmd_MovePosition, LW(15), LW(0), LW(1), LW(2), 0, -1, 0)
        CALL(btlevtcmd_AnimeChangePoseType, LW(15), 1, BTL_POSE_STAY)
        CALL(baBusy, LW(15), 0)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), RUSH_UNDER)
        CALL(btlevtcmd_FaceDirectionSub, LW(15), LW(0), RIDE_BACK)
        CALL(btlevtcmd_GetPos, LW(14), EVT_NULLPTR, LW(1), LW(2))
        IF_INT_EQUAL(LW(8), 0)
            CALL(btlevtcmd_SetMoveSpeed, LW(14), FLOAT(3.0f))
        ELSE
            CALL(btlevtcmd_SetMoveSpeed, LW(14), FLOAT(9.0f))
        END_IF
        CALL(btlevtcmd_MovePosition, LW(14), LW(0), LW(1), LW(2), 0, -1, 0)
        CALL(baBusy, LW(14), 0)
    END_SIBLING_EVENT
    CALL(baWaitIdle, -1)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_LANDING1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    /* Mario's beat: Yoshi crouches and flings him off his back onto the foe, his press as he lands */
    CALL(baLead, 0, LW(6))
    CALL(baArm, LW(14), LW(6))
    CALL(baPose, LW(15), TP_CROUCH)
    CALL(baSquash, LW(15), SQ_WINDUP)
    CALL(baSquash, LW(14), SQ_STRETCH)
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_stomp_in)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        /* his miss: he lands hard and tumbles back, clear of Yoshi */
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), RUSH_HOP)
            SET_VALUE(LW(7), -8)
            CALL_CHILD(ba_tumble)
        END_SIBLING_EVENT
    ELSE
        SET_VALUE(LW(11), LW(14))
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
        /* his bounce: back off it, clear of Yoshi's leap */
        CALL(baBusy, LW(14), 1)
        BEGIN_SIBLING_EVENT
            SET_VALUE(LW(11), LW(14))
            SET_VALUE(LW(6), RUSH_HOP)
            SET_VALUE(LW(7), -8)
            CALL_CHILD(ba_hop_spot)
        END_SIBLING_EVENT
    END_IF
    /* Yoshi's beat: he springs as Mario leaves it, tops out over it and Ground Pounds it, his press as he lands */
    CALL(baLead, 1, LW(8))
    CALL(baArm, LW(15), LW(8))
    CALL(baSquash, LW(15), SQ_WINDUP)
    WAIT_FRAMES(3)
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(baPose, LW(15), TP_JUMP)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    ADD(LW(1), RUSH_TOP)
    ADD(LW(2), 6)
    CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.9f))
    CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 8, -1)
    CALL(btlevtcmd_AnimeChangePose, LW(15), 1, STRING("PYS_A_1"))
    CALL(baSquash, LW(15), SQ_STRETCH)
    SUBTRACT(LW(1), RUSH_TOP)
    CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(1.5f))
    CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 5, -1)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_LANDING1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    IF_INT_NOT_EQUAL(LW(10), 0)
        CALL(baFinisher, LW(0))
        IF_INT_NOT_EQUAL(LW(0), 0)
            /* all good: the finish reads apart: the punch in, the thud, a burst of dust */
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
        SET_VALUE(LW(11), LW(15))
        SET_VALUE(LW(6), RUSH_LAND)
        SET_VALUE(LW(7), 8)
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
    /* his bounce off it: a Stylish press at the top spins him (his own spin) */
    CALL(baArmStylish, LW(15), 12)
    CALL(baBusy, LW(15), 1)
    BEGIN_SIBLING_EVENT
        CALL(baSquash, LW(15), SQ_STRETCH)
        CALL(baPose, LW(15), TP_FALL)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHomePos, LW(15), EVT_NULLPTR, LW(1), EVT_NULLPTR)
        CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), RUSH_LAND)
        CALL(btlevtcmd_GetPos, LW(15), EVT_NULLPTR, EVT_NULLPTR, LW(2))
        ADD(LW(2), 2)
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
        CALL(baStylish, LW(15))
        /* (two turns about his middle, his Ground Pound's Stylish spin and its whoosh each turn, done before he
         * lands) */
        CALL(btlevtcmd_SetRotateOffset, LW(15), 0, 12, 0)
        CALL(evt_snd_sfxon, STRING("SFX_BTL_YOSHI_ATTACK1"), 0)
        LOOP(9)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 0, -40)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(evt_snd_sfxon, STRING("SFX_BTL_YOSHI_ATTACK1"), 0)
        LOOP(9)
            CALL(btlevtcmd_AddRotate, LW(15), 0, 0, -40)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, LW(15), 0, 0, 0)
        CALL(btlevtcmd_SetRotateOffset, LW(15), 0, 0, 0)
    END_IF
    CALL(baWaitIdle, -1)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_cheer) /* (the shared victory hop: both where they stand) */
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()
