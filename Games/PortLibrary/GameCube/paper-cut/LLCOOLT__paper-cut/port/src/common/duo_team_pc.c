/* The duo moves' choreography (docs/DUO_MOVES.md): Mario and the partner's team attacks played the Bros. Attacks'
 * way (port/src/common/team_beats.h, bros_attacks_pc.c): no meter, no command bar; a cue over each attacker at his
 * moment, timed presses that drive the action (one launches or carries the other, the next takes off as the last
 * lands), hit-stop and squash on every hit, the camera following, a punch-in on a run all good, Nice..Excellent,
 * a Stylish flip, the shared victory hop.
 *
 * Each move's script is its partner's file's (duo_team_<partner>_pc.c), with the partner's poses by role
 * (PortTeamPoses). Its two hits are duo_pc.c's halves (duoWeapon 0 Mario's, 1 the partner's), each one's power
 * from its own beat (duoHalf before its ba_strike): the moves' damage and FP as they were.
 *
 * A move's script runs with LW(14) Mario's unit, LW(15) the partner's (whoever picked it), LW(3), LW(4) the
 * target; the main event below gets them there, runs the ticker beside it and walks both home after. A shared
 * online battle keeps duo_pc.c's own runner (each half judged on its own player's screen). */
#include "team_beats.h"
#include "duo_team.h"
#include "port/duo.h"
#include "port/statesync.h"

#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_unit.h"
#include "evt/evt_audience.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr_cmd.h"
#include <stdio.h>
#include <string.h>

/* each move's script and its partner's poses */
static const struct {
    const char* key;
    EvtWord* script;
    const PortTeamPoses* poses;
} kChoreo[] = {
    {"twin_bonk", duo_twin_bonk, &gDuoPosesGoombella},       {"bonk_barrage", duo_bonk_barrage, &gDuoPosesGoombella},
    {"shell_stomp", duo_shell_stomp, &gDuoPosesKoops},       {"shell_quake", duo_shell_quake, &gDuoPosesKoops},
    {"flutter_drop", duo_flutter_drop, &gDuoPosesYoshi},     {"yoshi_rush", duo_yoshi_rush, &gDuoPosesYoshi},
    {"cloud_crush", duo_cloud_crush, &gDuoPosesFlurrie},     {"gale_crush", duo_gale_crush, &gDuoPosesFlurrie},
    {"shade_smash", duo_shade_smash, &gDuoPosesVivian},      {"inferno_smash", duo_inferno_smash, &gDuoPosesVivian},
    {"blast_bounce", duo_blast_bounce, &gDuoPosesBobbery},   {"mega_blast", duo_mega_blast, &gDuoPosesBobbery},
    {"slap_smash", duo_slap_smash, &gDuoPosesMowz},          {"dizzy_smash", duo_dizzy_smash, &gDuoPosesMowz},
};

static int choreoOf(const char* key) {
    size_t i;
    for (i = 0; key != NULL && i < sizeof(kChoreo) / sizeof(kChoreo[0]); i++) {
        if (strcmp(kChoreo[i].key, key) == 0) {
            return (int)i;
        }
    }
    return -1;
}

/* duoTeamUse(out): 1 when this move plays as choreography (every battle: in a shared online battle each player's
 * beats are judged on their own screen and sent, bros_attacks_pc.c) */
USER_FUNC(duoTeamUse) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* actor = wp != NULL ? BattleGetUnitPtr(wp, BattleTransID(event, BTL_UNIT_SELF)) : NULL;
    (void)isFirstCall;
    evtSetValue(event, event->args[0], actor != NULL);
    return EVT_RETURN_DONE;
}

/* duoTeamBegin(header, out Mario, out partner, out script): the move on (duo_pc.c's side: the other's move, the
 * halves) and in the beat engine; script 0: none (the header isn't a duo move's) */
USER_FUNC(duoTeamBegin) {
    BattleWork* wp = _battleWorkPointer;
    EvtWord* args = event->args;
    BattleWeapon* header = (BattleWeapon*)evtGetValue(event, args[0]);
    BattleUnit* actor = BattleGetUnitPtr(wp, BattleTransID(event, BTL_UNIT_SELF));
    BattleUnit* mario = BattleGetMarioPtr(wp);
    BattleUnit* partner = BattleGetPartyPtr(wp);
    int c;
    (void)isFirstCall;
    evtSetValue(event, args[3], 0);
    if (actor == NULL || mario == NULL || partner == NULL || portDuoTeamStart(header, actor->unitId) < 0) {
        return EVT_RETURN_DONE;
    }
    c = choreoOf(portDuoTeamKey());
    if (c < 0 || !portTeamBeatsBeginDuo(mario->unitId, partner->unitId, actor->unitId, portDuoTeamOne(),
                                        kChoreo[c].key, kChoreo[c].poses)) {
        portDuoTeamFinish();
        return EVT_RETURN_DONE;
    }
    evtSetValue(event, args[1], mario->unitId);
    evtSetValue(event, args[2], partner->unitId);
    evtSetValue(event, args[3], (EvtWord)kChoreo[c].script);
    return EVT_RETURN_DONE;
}

USER_FUNC(duoHalf) {
    (void)isFirstCall;
    portDuoTeamResult((int)evtGetValue(event, event->args[0]), (int)evtGetValue(event, event->args[1]));
    return EVT_RETURN_DONE;
}

USER_FUNC(duoWeapon) {
    (void)isFirstCall;
    evtSetValue(event, event->args[1], (EvtWord)portDuoTeamWeapon((int)evtGetValue(event, event->args[0])));
    return EVT_RETURN_DONE;
}

/* duoPartnerFloat(on): Flurrie's float (UNIT_FLAG_FLOAT_ACTIVE) on or off while she leaps */
USER_FUNC(duoPartnerFloat) {
    BattleUnit* p = BattleGetPartyPtr(_battleWorkPointer);
    (void)isFirstCall;
    if (p != NULL && p->currentKind == UNIT_FLURRIE) {
        if (evtGetValue(event, event->args[0]) != 0) {
            p->flags |= UNIT_FLAG_FLOAT_ACTIVE;
        } else {
            p->flags &= ~UNIT_FLAG_FLOAT_ACTIVE;
        }
    }
    return EVT_RETURN_DONE;
}

/* Every choreographed duo move: the target, the FP, the other's move; the move's own script with the ticker beside
 * it; both home. */
EVT_BEGIN(duo_team_event)
    SET_VALUE(LW(14), BTL_UNIT_MARIO)
    SET_VALUE(LW(15), BTL_UNIT_PARTNER)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(btlevtcmd_WaitGuardMove)
    CALL(duoTeamBegin, LW(12), LW(14), LW(15), LW(8))
    IF_INT_EQUAL(LW(8), 0)
        SET_VALUE(LW(14), BTL_UNIT_MARIO)
        SET_VALUE(LW(15), BTL_UNIT_PARTNER)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF) /* (once the move is sure: no FP lost) */
    CALL(btlevtcmd_StopWaitEvent, LW(14))
    CALL(btlevtcmd_StopWaitEvent, LW(15))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, LW(14), 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    BEGIN_SIBLING_EVENT
        CALL(baTick)
    END_SIBLING_EVENT
    CALL_CHILD(LW(8))
    CALL(baWaitIdle, -1)
    CALL(duoPartnerFloat, 1)
    CALL(baRatingFade)
    CALL(baHomeInView, LW(0))
    IF_INT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_home_cam)
    END_IF
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_walk_home)
    END_SIBLING_EVENT
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_walk_home)
    CALL(baWaitIdle, -1)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    LABEL(99)
    CALL(baEnd)
    CALL(btlevtcmd_ResetFaceDirection, LW(14))
    CALL(btlevtcmd_ResetFaceDirection, LW(15))
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, LW(14))
    CALL(btlevtcmd_StartWaitEvent, LW(15))
    RETURN
EVT_END()

/* The stand-in (duo_team.h): Mario stomps the foe (A as he lands), the partner leaps onto it right after (B as it
 * lands); each beat's hit-stop, a miss's tumble, the shared victory hop on both good. */
EVT_BEGIN(duo_team_generic)
    CALL(baFinale, 1)
    CALL(baBusy, LW(15), 1)
    SET_VALUE(LW(11), LW(15))
    SET_VALUE(LW(6), 100)
    SET_VALUE(LW(7), 12)
    BEGIN_SIBLING_EVENT
        CALL_CHILD(ba_ready)
    END_SIBLING_EVENT
    CALL(baBusy, LW(14), 1)
    SET_VALUE(LW(11), LW(14))
    SET_VALUE(LW(6), 70)
    SET_VALUE(LW(7), -6)
    CALL_CHILD(ba_ready)
    CALL(baWaitIdle, -1)
    CALL(baRatingSide, 3)
    SET_VALUE(LW(11), LW(14))
    CALL_CHILD(ba_cam)
    CALL(baArm, LW(14), 22)
    CALL(baPose, LW(14), TP_CROUCH)
    CALL(baSquash, LW(14), SQ_WINDUP)
    WAIT_FRAMES(2)
    CALL(baSquash, LW(14), SQ_STRETCH)
    SET_VALUE(LW(6), 20)
    CALL_CHILD(ba_stomp_in)
    CALL(baSquash, LW(14), SQ_LAND)
    CALL(baWaitJudged, LW(14), LW(10))
    CALL(duoHalf, 0, LW(10))
    CALL(duoWeapon, 0, LW(13))
    CALL_CHILD(ba_strike)
    IF_INT_NOT_EQUAL(LW(10), 0)
        SET_VALUE(LW(5), 4)
        CALL_CHILD(ba_hitstop)
    END_IF
    CALL(baBusy, LW(14), 1)
    BEGIN_SIBLING_EVENT
        SET_VALUE(LW(11), LW(14))
        SET_VALUE(LW(6), 70)
        SET_VALUE(LW(7), -6)
        CALL_CHILD(ba_hop_spot)
    END_SIBLING_EVENT
    CALL(baArm, LW(15), 20)
    CALL(duoPartnerFloat, 0)
    CALL(baSquash, LW(15), SQ_STRETCH)
    CALL(baPose, LW(15), TP_JUMP)
    CALL(btlevtcmd_snd_se, LW(15), STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_SetFallAccel, LW(15), FLOAT(0.69921875f))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    ADD(LW(2), 6)
    CALL(btlevtcmd_JumpPosition, LW(15), LW(0), LW(1), LW(2), 20, -1)
    CALL(baPose, LW(15), TP_FALL)
    CALL(baSquash, LW(15), SQ_LAND)
    CALL(baWaitJudged, LW(15), LW(10))
    CALL(duoHalf, 1, LW(10))
    CALL(duoWeapon, 1, LW(13))
    SET_VALUE(LW(11), LW(15))
    CALL(baFinale, 2)
    CALL_CHILD(ba_strike)
    IF_INT_EQUAL(LW(10), 0)
        SET_VALUE(LW(6), 100)
        SET_VALUE(LW(7), 12)
        CALL_CHILD(ba_tumble)
    ELSE
        SET_VALUE(LW(5), 6)
        CALL_CHILD(ba_hitstop)
        SET_VALUE(LW(6), 100)
        SET_VALUE(LW(7), 12)
        CALL_CHILD(ba_hop_spot)
    END_IF
    CALL(baWaitIdle, -1)
    CALL(baFinisher, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        CALL_CHILD(ba_cheer)
    END_IF
    CALL(baWaitIdle, -1)
    RETURN
EVT_END()
