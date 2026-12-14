#ifndef PORT_TEAM_BEATS_H
#define PORT_TEAM_BEATS_H

/* The team attacks' beat engine (bros_attacks_pc.c), shared by the Bros. Attacks and the duo moves' choreography
 * (duo_team_pc.c, port/src/common/duo_moves/duo_<partner>.c). No meter, no command bar: the command lives in the
 * action. A move is a run of beats, one attacker's each (or both: a together press, a mash): the script arms the
 * beat (the frames to its moment), plays the move toward it and waits for it to be judged; the ticker (baTick, a
 * sibling the main event starts) judges each frame and draws that attacker's cue over his head as his moment comes.
 * One player: A for slot 0's beats (Mario), B for slot 1's (Luigi, or a duo move's partner); two players: each
 * their own A. The mouse's clicks and the touch controls' buttons arrive as those presses.
 *
 * Slots: 0 is Mario's, 1 the other's (Luigi; a duo move's partner). A unit argument is a battle unit id or
 * BTL_UNIT_* (BattleTransID). Results: 0 missed, 1 good, 2 just right.
 *
 * The scripts' local words, as every Bros. Attack uses them (keep them so for the shared children below):
 *   LW(3), LW(4)  the target unit and part          LW(14)  the one who picked the move   LW(15)  the other one
 *   LW(11)        the unit a child script moves      LW(12)  a second unit (a jolt, the ducker)
 *   LW(13)        the hit's weapon (ba_strike)       LW(10)  the beat's result (ba_strike: 0 a plain hit)
 *   LW(6), LW(7)  a spot's offset in front of the target and its depth (ba_ready, ba_hop_spot, ba_tumble)
 *   LW(5)         ba_hitstop's frames; LW(0)-LW(2), LW(9) scratch (the children overwrite them) */

#include "evt/evt_cmd.h"
#include "manager/evtmgr_cmd.h"

#ifdef __cplusplus
extern "C" {
#endif

/* baSquash's shapes: a landing's squash, a take-off's stretch, a wind-up's crouch, a deep crouch (balled up) */
enum { SQ_LAND, SQ_STRETCH, SQ_WINDUP, SQ_CROUCH };

/* baPose's roles: Mario's kind plays his own (M_I_Y, M_J_1B, M_J_1D, M_N_7, M_D_2, M_U_3, M_V_1, M_V_2, M_S_1); a duo
 * move's partner its table's (PortTeamPoses, NULL entries: the stage pose its kind has: standing, the appeal for the
 * victory roles, the hurt one) */
enum {
    TP_CROUCH,  /* a crouch before a spring, a duck to be vaulted */
    TP_JUMP,    /* rising */
    TP_FALL,    /* coming down onto the foe */
    TP_STAGGER, /* a missed beat's wobble */
    TP_HURT,    /* a missed landing, hard */
    TP_GETUP,   /* getting up after it */
    TP_VICTORY, /* the shared victory hop's pose */
    TP_FIST,    /* the finish's pose (a fist up) */
    TP_STAND,
    TP_ROLE_COUNT
};
typedef struct PortTeamPoses {
    const char* pose[TP_ROLE_COUNT]; /* the unit's own animation names (its unit_party_*.c scripts'), or NULL */
} PortTeamPoses;

/* duo_team_pc.c: a duo move's start in the engine (Mario's slot 0, the partner's 1) and its end (duo_pc.c's count
 * for the tests' wait_duo, the other one dimmed); duo_pc.c's own side of a duo move */
int portTeamBeatsBeginDuo(int marioId, int partnerId, int actorId, int one, const char* key,
                          const PortTeamPoses* partnerPoses);
struct BattleWeapon;
int portDuoTeamStart(struct BattleWeapon* header, int actorId); /* the move's index, or -1 */
struct BattleWeapon* portDuoTeamWeapon(int half);               /* 0 Mario's half's hit, 1 the partner's */
void portDuoTeamResult(int half, int result);                   /* that half's hit's power from its beat */
int portDuoTeamOne(void);
const char* portDuoTeamKey(void);
void portDuoTeamFinish(void);

/* --- duo_team_pc.c: the duo moves' own user functions --- */
USER_FUNC(duoHalf);   /* (half, result): the half's beat result, before its hit (ba_strike with its weapon) */
USER_FUNC(duoWeapon); /* (half, out): 0 Mario's hit's weapon, 1 the partner's (for LW(13)) */
USER_FUNC(duoPartnerFloat); /* (on): a floating partner (Flurrie) floats (1) or not (0) while she leaps */

/* --- The user functions (each one's comment in bros_attacks_pc.c says more) --- */
USER_FUNC(baTick);         /* the ticker, a sibling the main event starts */
USER_FUNC(baEnd);          /* the move over (the main event's end) */
USER_FUNC(baPose);         /* (unit, TP_*): the unit's pose for that role */
USER_FUNC(baArm);          /* (unit, frames): a timed beat, his hit landing that many frames from now */
USER_FUNC(baArmStylish);   /* (unit, frames): a Stylish beat: a press as his pose peaks, a narrower window */
USER_FUNC(baArmHold);      /* (unit, frames): a charge: hold, let go as it fills (frames from now) */
USER_FUNC(baArmMash);      /* (frames): both mash for that many frames (each press a pump: baTakePump) */
USER_FUNC(baArmTogether);  /* (frames): both attackers' timed beats on the same mark */
USER_FUNC(baWaitMark);     /* (unit, frames): until that many frames from his mark (- before it) */
USER_FUNC(baWaitJudged);   /* (unit, out result): until his beat is judged and its moment reached */
USER_FUNC(baWaitMash);     /* (out result) */
USER_FUNC(baWaitTogether); /* (out result): the lower of the two */
USER_FUNC(baWhose);        /* (beat, out unit): the picker first, then in turn */
USER_FUNC(baLead);         /* (beat, out frames): each beat sooner than the last: 24, 21, 18 (fast: 20, 16, 14) */
USER_FUNC(baLeadFault);    /* (n, out frames): 32, 27, 22, 18 (fast: 30, 24, 18, 14) */
USER_FUNC(baGoOn);         /* (count, most, target, out): the chain goes on: the last good, the foe up, beats left */
USER_FUNC(baAlive);        /* (unit, out) */
USER_FUNC(baDuo);          /* (out): a duo move runs */
USER_FUNC(baNextFoe);      /* (attacker, target in/out, part out, out found, weapon): the nearest living foe it can hit safely */
USER_FUNC(baPrize);        /* (out): the rating for the last good beat, climbing Nice..Excellent */
USER_FUNC(baGoodAny);      /* (out): any beat good */
USER_FUNC(baFinisher);     /* (out): every beat good so far (the punch-in, the shared victory) */
USER_FUNC(baArmed);        /* (unit, out): his beat armed and not judged yet */
USER_FUNC(baBusy);         /* (unit, on): he moves in a sibling of his own (baWaitIdle waits for it) */
USER_FUNC(baWaitIdle);     /* (unit or -1 both): until he isn't moving in another event */
USER_FUNC(baWaitFrame);    /* (frame of the move) */
USER_FUNC(baSpot);         /* (unit, out offset, out depth): where he stands in front of the target */
USER_FUNC(baHammerPose);   /* (0 raise, 1 hold, 2 swing, 3 slam, out): Mario's kind, by the hammer */
USER_FUNC(baStylishPose);  /* (n, out): Mario's kind's Stylish poses in turn */
USER_FUNC(baSquash);       /* (unit, SQ_*): squash and stretch, eased back over 8 frames */
USER_FUNC(baStylish);      /* (unit): "Stylish!" over him and the crowd's Star Power (after a good Stylish beat) */
USER_FUNC(baWouldCounter); /* (unit, target, part, weapon, out) */
USER_FUNC(baFreeze);       /* (unit, part, on): a hit-stop: the part's animation held */
USER_FUNC(baZoom);         /* (out): the camera's zoom for the next beat, in a step every two good beats */
USER_FUNC(baTakePump);     /* (unit, out): 1 when he has a mash press to pump for (a hop: ba_pump) */
USER_FUNC(baKeep);         /* (unit or -1): the foe the camera keeps in the picture */
USER_FUNC(baRating);       /* (prize, x, y, z): the rating sign there (baRatingSpot / baPrizeSpot place it) */
USER_FUNC(baRatingOff);    /* the last sign gone at once (a spring through it) */
USER_FUNC(baRatingFade);   /* the last sign fading */
USER_FUNC(baFinale);       /* (1: the move's last rating is its own; 2: this one is it) */
USER_FUNC(baRampSlow);     /* (on): the ratings climb a step every two */
USER_FUNC(baFrameNote);    /* (x, distance): ba_frame_cam's frame (the slot's place) */
USER_FUNC(baCamLive);      /* the slot through the live camera */
USER_FUNC(baCamNote);      /* the slot from the camera as it stands now */
USER_FUNC(baHomeInView);   /* (out): both home spots in the picture */
USER_FUNC(baRatingSide);   /* (side): 3: every rating in the fixed slot at the top of the picture */
USER_FUNC(baRatingSpot);   /* (target, part, out x, y, z): beside the foe */
USER_FUNC(baPrizeSpot);    /* (unit, out x, y, z): over that attacker */
USER_FUNC(baMashOn);       /* (on): a mash's pumps */
USER_FUNC(baWaitWalks);    /* until neither moves in a sibling */

/* --- The shared scripts (their comments in bros_attacks_pc.c; the LW conventions above) --- */
extern EvtWord ba_strike[];     /* LW(11) hits the target with LW(13), LW(10) the result; a good one: its rating */
extern EvtWord ba_strike_all[]; /* the same on every foe the weapon reaches */
extern EvtWord ba_prize_here[]; /* the last good beat's rating over LW(11) */
extern EvtWord ba_ready[];      /* LW(11) runs to LW(6) in front of the target, LW(7) deeper, and faces it */
extern EvtWord ba_hop_spot[];   /* LW(11) hops back to that spot */
extern EvtWord ba_hop_home[];   /* LW(11) hops home */
extern EvtWord ba_walk_home[];  /* LW(11) walks (or runs) home */
extern EvtWord ba_stomp_in[];   /* Mario's kind only: LW(11) stomps the target, landing LW(6) frames from now */
extern EvtWord ba_punch[];      /* the finisher's camera punch, a shake, back out (call it in a sibling) */
extern EvtWord ba_punch_in[];   /* a relative punch in from wherever the camera is, a hard shake (a sibling) */
extern EvtWord ba_miss[];       /* a missed beat's wobble on LW(11) */
extern EvtWord ba_tumble[];     /* a missed landing: LW(11) lands hard and tumbles off to his spot */
extern EvtWord ba_hitstop[];    /* LW(11) and the target held LW(5) frames, a small shake */
extern EvtWord ba_cam[];        /* the camera on LW(11) and the target, zoomed by the good beats */
extern EvtWord ba_hop_pose[];   /* LW(11)'s half of the shared victory: crouch, hop, the victory pose */
extern EvtWord ba_frame_cam[];  /* one glide to a frame from x LW(5) to x LW(6), LW(9) the nearest distance */
extern EvtWord ba_cheer[];      /* the shared victory (LW(14), LW(15)) with the camera left where it is */
extern EvtWord ba_victory[];    /* the shared victory with the camera on the pair */
extern EvtWord ba_home_cam[];   /* a frame over both and both home spots */
extern EvtWord ba_pose_end[];   /* both strike the finish pose where they landed */
extern EvtWord ba_pump[];       /* a mash press's pump: LW(11) crouches and hops where he stands */
extern EvtWord ba_step_in[];    /* LW(11) runs a stride forward of his home */
extern EvtWord ba_both_ready[]; /* both to their spots (baSpot) */

#ifdef __cplusplus
}
#endif

#endif
