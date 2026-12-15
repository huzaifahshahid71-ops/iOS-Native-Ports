/* Torque, Luigi's friend from chapter 3:
 * a Buzzy Beetle mechanic, partner
 * of Luigi's in Koops's slot (the framework swaps him in): his field entry
 * (model, poses, ability), party-menu entry, battle unit and his own texts.
 *
 * Field: Koops's shell, done by Torque. X runs the game's own Shell Toss on his
 * entry (switches, blocks, items out of reach, a held switch, a foe struck
 * first), in his own poses: he tucks into his shell, spins out, braces while X
 * is held, and pops out again beside Luigi. Near a broken machine a Super Luigi
 * room marks (a PORT_SL_ABILITY_TUNE point, evt_sl_point) X is his Tune-up
 * instead: he gets under it with his wrench and the player taps A to fill a
 * gauge (the game's action-command gauge, drawn in the field); full, the
 * point's script runs. A point's value 1 is the big one (Big Green 01 on the
 * grid: a larger gauge against a 15-second clock that refills and goes again
 * if it runs out). A foe his shell strikes opens the battle with his own
 * first strike (tucked in, across the stage, into the foe, out again).
 * Battle: his own move scripts, with the game's action commands:
 *   Shell Slide  0 FP  tucks in, revs up, and slides along the ground through
 *                      every grounded foe, flipping shelled ones (hold the
 *                      stick left while the lights come on, let go after the
 *                      last)
 *   Wrench Work  3 FP  fixes Luigi up: 5 HP, 6 or 7 with more of the buttons
 *                      shown pressed in order
 *   Spike Guard  4 FP  (Super rank) hops in front of Luigi and braces in his
 *                      shell; A as it glints and he bristles: until
 *                      Torque's next turn, a foe that lands on Luigi from
 *                      above meets the spikes instead (the game's top-spike
 *                      counter on Luigi's body); at Ultra, Luigi's Defense +1
 * His poses (docs/LUIGI_ANIMS.md): F_1/F_2 Tune-up, F_3 tuck / F_4 braced shell
 * (field shell), A_1A-C Shell Slide, A_2A-D Wrench Work (D: one hard turn, each
 * press), A_3A-C Spike Guard (brace, braced, the jab; tools/port/friend_motions/torque.py),
 * O_1 appeal, and the partners' standard set. A pose the pack hasn't yet plays
 * the nearest one it has (ownPose). */
#include "port/superluigi.h"
#include "port/superluigi_evt.h"
#include "port/mod_host.h"
#include "port/hook_list.h"
#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_disp.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_event_subset.h"
#include "battle/battle_audience.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "battle/battle_damage.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_sub.h"
#include "driver/animdrv.h"
#include "party/party_nokonoko.h"
#include "evt/evt_audience.h"
#include "evt/evt_sub.h"
#include "eff/eff_toge_flush.h"
#include "manager/fontmgr.h"
#include "mario/mario_party.h"
#include "pmario_sound.h"
#include "data/party_data.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/msgdrv.h"
#include "evt/evt_cmd.h"
#include "icon_ids.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "system.h"
#include "unit/party/unit_party_nokotarou.h"
#include <dolphin/gx.h>
#include <dolphin/pad.h>

#include <math.h>
#include <stdio.h>
#include <string.h>

#define SLOT 2 /* Koops's: partyDataTbl, partyPoseTbl, pouch partyData */
#define MODEL "c_lp_met"

BattleWeapon* BattleGetSelectWeapon(BattleWork* wp);

#include "port/host_jobs.h" /* Koops's shell on the friend's entry (the shared host-jobs layer) */

/* 1 if the model on pose poseId has the animation `name` (the pack adds poses over time) */
static int hasAnim(s32 poseId, const char* name) {
    AnimationPoseData* d;
    int i;
    if (poseId < 0 || name == NULL) {
        return 0;
    }
    d = animPoseGetAnimBaseDataPtr(poseId);
    for (i = 0; d != NULL && i < d->animCount; i++) {
        if (!strcmp(d->anims[i].name, name)) {
            return 1;
        }
    }
    return 0;
}

/* his pose `want`, or the nearest one the pack has till it's drawn */
static const char* ownPose(s32 poseId, const char* want, const char* fallback) {
    return hasAnim(poseId, want) ? want : fallback;
}

/* field poses, partyPoseTbl's columns (docs/LUIGI_ANIMS.md, "The poses") */
static char* const kPoses[15] = {"Z_1", "S_1", "W_1", "R_1", "J_1A", "J_1B", "N_1", "T_1",
                                 "D_1", "D_4", "S_1", "S_1", "D_2", "W_2", "R_2"};

/* battle poses, as the partners' tables have them; 50 is the Shell Slide's spin */
static PoseTableEntry kBattlePoses[] = {
    {9, "D_5"}, {2, "D_5"}, {3, "X_1"}, {4, "D_2"}, {5, "X_1"}, {1, "N_1"}, {27, "D_3"},
    {BTL_POSE_NORMAL, "S_1"}, {37, "G_2"}, {31, "G_1"}, {BTL_POSE_DAMAGE, "D_1"},
    {BTL_POSE_WALK, "W_1"}, {BTL_POSE_RUN, "R_1"}, {50, "A_1B"}, {BTL_POSE_PERIL, "D_2"}, {BTL_POSE_DANGER, "D_2"},
    {BTL_POSE_ESCAPE_FAIL, "D_4"}, {BTL_POSE_ESCAPE_FAIL_END, "D_2"}, {BTL_POSE_TALK, "T_1"},
    {BTL_POSE_ITEM_USE, "I_1"}, {BTL_POSE_COMMAND_WAIT, "C_1"}, {BTL_POSE_APPEAL, "O_1"},
    {BTL_POSE_ZERO_GRAVITY, "J_1B"}, {49, "J_1A"}, {BTL_POSE_DEFEND, "G_1"}, {BTL_POSE_STAY_DEFAULT, "S_1"},
};
/* while Spike Guard is up: braced, bristling */
static PoseTableEntry kGuardPoses[] = {
    {9, "D_5"}, {2, "D_5"}, {3, "X_1"}, {4, "D_2"}, {5, "X_1"}, {1, "N_1"}, {27, "D_3"},
    {BTL_POSE_NORMAL, "A_3B"}, {37, "G_2"}, {31, "G_1"}, {BTL_POSE_DAMAGE, "D_1"},
    {BTL_POSE_WALK, "W_1"}, {BTL_POSE_RUN, "R_1"}, {50, "A_1B"}, {BTL_POSE_PERIL, "A_3B"}, {BTL_POSE_DANGER, "A_3B"},
    {BTL_POSE_ESCAPE_FAIL, "D_4"}, {BTL_POSE_ESCAPE_FAIL_END, "D_2"}, {BTL_POSE_TALK, "T_1"},
    {BTL_POSE_ITEM_USE, "I_1"}, {BTL_POSE_COMMAND_WAIT, "C_1"}, {BTL_POSE_APPEAL, "O_1"},
    {BTL_POSE_ZERO_GRAVITY, "J_1B"}, {49, "J_1A"}, {BTL_POSE_DEFEND, "G_1"}, {BTL_POSE_STAY_DEFAULT, "A_3B"},
};

static BattleWeapon sSlide, sWrench, sSpike, sFirst;
/* the party menu's rows, in rank order (Spike Guard from Super); a NULL ends them: he has three moves, not four */
static BattleWeapon* sWaza[4] = {&sSlide, &sWrench, &sSpike, NULL};
static BattleUnitKind sKind;
static BattleUnitKindPart sParts[1];
static BattleDataEntry sData[12];
static BattleUnitDefense kDefense = {{1, 1, 1, 1, 1}};

/* --- Spike Guard's state: on Luigi's body part until Torque's next turn --- */

static int sSpikeOn;

static BattleUnitPart* luigiBody(void) {
    BattleUnit* m = _battleWorkPointer != NULL ? BattleGetMarioPtr(_battleWorkPointer) : NULL;
    return m != NULL ? m->parts : NULL;
}

static BattleUnitPart* torqueBody(void) {
    BattleUnit* p = _battleWorkPointer != NULL ? BattleGetPartyPtr(_battleWorkPointer) : NULL;
    return p != NULL ? p->parts : NULL;
}

static void spikeOff(void) {
    BattleUnitPart* b;
    if (!sSpikeOn) {
        return;
    }
    sSpikeOn = 0;
    if ((b = luigiBody()) != NULL) {
        b->counterAttributes &= ~COUNTER_ATTR_TOP_SPIKY;
    }
    if ((b = torqueBody()) != NULL && b->poseTable == kGuardPoses) {
        b->poseTable = kBattlePoses;
    }
}

/* BattlePreCheckDamage: the spikes are Torque's, so they go down with him. Knocked
 * out or switched out, his next turn never came, and Luigi kept them all fight */
static int spikePreCheck(s32* result, BattleUnit** attacker, BattleUnit** target) {
    BattleUnit* t;
    (void)result, (void)attacker, (void)target;
    if (sSpikeOn) {
        t = _battleWorkPointer != NULL ? BattleGetPartyPtr(_battleWorkPointer) : NULL;
        if (t == NULL || t->currentHp <= 0 || t->currentKind != sKind.unitType) {
            spikeOff();
        }
    }
    return 0;
}

static USER_FUNC(tq_spike_on) {
    BattleUnitPart* b;
    BattleUnit* m = _battleWorkPointer != NULL ? BattleGetMarioPtr(_battleWorkPointer) : NULL;
    (void)event, (void)isFirstCall;
    if ((b = luigiBody()) != NULL) {
        b->counterAttributes |= COUNTER_ATTR_TOP_SPIKY;
        sSpikeOn = 1;
    }
    if ((b = torqueBody()) != NULL) {
        b->poseTable = kGuardPoses;
    }
    /* Ultra: he braces Luigi too */
    if (m != NULL && pouchGetPtr()->partyData[SLOT].attackLevel >= 2) {
        BtlUnit_SetStatus(m, STATUS_DEFENSE_UP, 1, 1);
    }
    return EVT_RETURN_DONE;
}

/* BattleCheckCounter (post): a foe landing on Luigi meets the spikes: Torque jabs up at it */
static void spikeCounterPost(s32* result, CounterWork* work, BattleUnit* attacker, BattleUnit* target,
                             BattleUnitPart* part, BattleWeapon* weapon, u32* flags) {
    BattleUnitPart* t;
    (void)result, (void)attacker, (void)target, (void)weapon, (void)flags;
    if (!sSpikeOn || work == NULL || work->type != DAMAGE_HIT_COUNTER_TOP_SPIKY || part == NULL ||
        part != luigiBody() || (t = torqueBody()) == NULL || t->poseTable != kGuardPoses) {
        return;
    }
    BtlUnit_SetAnim(t, ownPose(t->poseId, "A_3C", "A_3B"));
    /* the spikes flash as he jabs (the game's spike flash: his model has no spikes to show) */
    if (t->owner != NULL) {
        effTogeFlushEntry(0, t->owner->position.x, t->owner->position.y + 22.0f, t->owner->position.z + 2.0f, 24);
    }
}

/* in: a pose and the one to play till the pack has it: on Torque's body */
static USER_FUNC(tq_pose) {
    BattleUnitPart* t = torqueBody();
    const char* want = (const char*)evtGetValue(event, event->args[0]);
    const char* fallback = (const char*)evtGetValue(event, event->args[1]);
    (void)isFirstCall;
    if (t != NULL) {
        BtlUnit_SetAnim(t, ownPose(t->poseId, want, fallback));
    }
    return EVT_RETURN_DONE;
}

static s32 sWrenchRating = -1;

/* Wrench Work's sign from the buttons pressed right (in: presses, the command's own level; out: the sign's level, 0-6):
 * the command's level (its difficulty) is only the top of the ladder; every button short of all three drops it two
 * steps, so the sign follows what he healed (it always showed the top sign before) */
static USER_FUNC(tq_wrench_rate) {
    const s32 presses = evtGetValue(event, event->args[0]);
    s32 lv = evtGetValue(event, event->args[1]) - (3 - (presses > 3 ? 3 : presses)) * 2;
    (void)isFirstCall;
    lv = lv < 0 ? 0 : lv;
    sWrenchRating = lv;
    evtSetValue(event, event->args[1], lv);
    return EVT_RETURN_DONE;
}

/* out: Wrench Work's healing from the presses (LW in: presses, out: HP) */
static USER_FUNC(tq_wrench_hp) {
    const s32 presses = evtGetValue(event, event->args[0]);
    const int rank = pouchGetPtr()->partyData[SLOT].attackLevel;
    s32 hp = 5 + (presses >= 2 ? presses - 1 : 0) + (rank >= 2 ? 2 : 0);
    (void)isFirstCall;
    printf("[torque] Wrench Work: %d presses, sign level %d, heals %d\n", (int)presses, (int)sWrenchRating, (int)hp);
    sWrenchRating = -1;
    evtSetValue(event, event->args[1], hp);
    return EVT_RETURN_DONE;
}

/* in: x he hops to; out: the hop's frames, from how far it is (14 for a skip, up to 30 for an arc over Luigi) */
static USER_FUNC(tq_hop_frames) {
    BattleUnit* p = _battleWorkPointer != NULL ? BattleGetPartyPtr(_battleWorkPointer) : NULL;
    const f32 x = (f32)evtGetValue(event, event->args[0]);
    s32 frames = 30;
    (void)isFirstCall;
    if (p != NULL) {
        frames = 12 + (s32)(fabsf(x - p->position.x) * 0.18f);
        frames = frames < 14 ? 14 : frames > 30 ? 30 : frames;
    }
    evtSetValue(event, event->args[1], frames);
    return EVT_RETURN_DONE;
}

static void addMove(BattleCommand* command, s32* count, BattleWeapon* weapon) {
    command->weapon[*count].index = -1;
    command->weapon[*count].itemId = 0;
    command->weapon[*count].weapon = weapon;
    command->weapon[*count].enabled = 0;
    command->weapon[*count].icon = weapon->icon;
    command->weapon[*count].name = msgSearch(weapon->name);
    (*count)++;
}

/* Torque's battle menu (unit data tag 1), made as his turn comes: his last
 * Spike Guard ends here */
static void makeMenu(BattleCommand* command, s32* count) {
    spikeOff();
    addMove(command, count, &sSlide);
    addMove(command, count, &sWrench);
    if (pouchGetPtr()->partyData[SLOT].attackLevel >= 1) { /* Super rank, as the party menu lists it */
        addMove(command, count, &sSpike);
    }
}

/* --- his moves --- */

/* His shell's spin, as Koops's (_koura_rotate_start): he holds the tucked pose (A_1A's last frame) and the whole
 * unit turns about its axis, the speed (degrees a frame, from `start`) creeping up a degree a frame to 45, a small
 * puff of dust each full turn (he's Buzzy-sized: Koops's puffs would bury him). A sibling of the move's script (so
 * "self" is Torque), its id in `id`; DELETE_EVENT(id) and tq_unspin end it. */
#define TQ_SPIN(id, start)                                                                                           \
    BEGIN_SIBLING_EVENT_GET_ID(id)                                                                                   \
        SET_VALUE(LW(5), start)                                                                                      \
        SET_VALUE(LW(6), 0)                                                                                          \
        LOOP(0)                                                                                                      \
            IF_INT_LESS(LW(5), 45)                                                                                   \
                ADD(LW(5), 1)                                                                                        \
            END_IF                                                                                                   \
            CALL(btlevtcmd_AddRotate, BTL_UNIT_SELF, 0, LW(5), 0)                                                    \
            ADD(LW(6), LW(5))                                                                                        \
            IF_INT_GREATER_OR_EQUAL(LW(6), 360)                                                                      \
                SUBTRACT(LW(6), 360)                                                                                 \
                CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))                                           \
                CALL(evt_eff, 0, STRING("kemuri_test"), 5, LW(0), LW(1), LW(2), FLOAT(0.6f), 0, 0, 0, 0, 0, 0, 0)    \
            END_IF                                                                                                   \
            WAIT_FRAMES(1)                                                                                           \
        END_LOOP                                                                                                     \
    END_SIBLING_EVENT

/* the spin winds down and he pops out (Koops's _restore_koura_pose): three fast quarter-turns, then the pop-out (A_1C,
 * its own hop) through the last slow quarter, square to the front again */
static EVT_BEGIN(tq_unspin)
    CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)
    WAIT_FRAMES(1)
    LOOP(6)
        WAIT_FRAMES(1)
        CALL(btlevtcmd_AddRotate, BTL_UNIT_SELF, 0, 45, 0)
    END_LOOP
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1C"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    LOOP(6)
        WAIT_FRAMES(1)
        CALL(btlevtcmd_AddRotate, BTL_UNIT_SELF, 0, 15, 0)
    END_LOOP
    CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)
    RETURN
EVT_END()

/* Shell Slide: in, spin, slide through the grounded foes, out */
static EVT_BEGIN(tq_slide_evt)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
    CALL(btlevtcmd_WaitGuardMove)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, 1)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 200)
    CALL(evt_btl_camera_set_posoffset, 0, 20, 0, 0)
    WAIT_FRAMES(20)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    /* he pulls in head and legs, and the shell starts to turn, slowly at first */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1A"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_TOGENOKO_SHELL1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_FRAMES(12)
    CALL(evt_snd_sfxon, STRING("SFX_BTL_NOKO_ATTACK1"), LW(13))
    /* he revs up in place: hold the stick left while the lights come on, let go after the last (the
       hammer's command); the spin builds and dust kicks up off the shell meanwhile */
    TQ_SPIN(LW(9), 0)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcSetParamAll, 5, 15, 0, 0, 0, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 1)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 3, 1, 0)
    WAIT_FRAMES(22)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 4)
    CALL(evt_btl_camera_set_zoom, 0, 400)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(evt_snd_sfxoff, LW(13))
    CALL(evt_snd_sfxon, STRING("SFX_BTL_NOKO_ATTACK2"), 0)
    CALL(btlevtcmd_GetResultAC, LW(14))
    CALL(btlevtcmd_StopAC)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_posoffset, 0, 0, 0, 0)
    SET_VALUE(LW(10), 0)
    /* one foe after another along the ground */
    LABEL(10)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(10.0f))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_TransStageFloorPosition, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetMoveFrame, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, LW(15))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(15), 0, 0)
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(6))
    IF_INT_NOT_EQUAL(LW(6), 1)
        IF_INT_EQUAL(LW(6), 3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
        END_IF
        IF_INT_EQUAL(LW(6), 6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
        END_IF
        IF_INT_EQUAL(LW(6), 2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
        END_IF
        GOTO(20)
    END_IF
    IF_BITS_SET(LW(14), 2)
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        IF_INT_EQUAL(LW(10), 0)
            CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
            CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
        END_IF
    ELSE
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        IF_INT_EQUAL(LW(10), 0)
            CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        END_IF
    END_IF
    ADD(LW(10), 1)
    LABEL(20)
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    IF_INT_NOT_EQUAL(LW(3), -1)
        GOTO(10)
    END_IF
    /* on off the far edge of the stage, and back in from the other side to his spot, as Koops's Power Shell
       (never back on foot through the foes still reeling) */
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_TransStageFloorPosition, LW(0), LW(1), LW(2))
    SET_VALUE(LW(0), 400)
    SET_VALUE(LW(5), 0)
    CALL(btlevtcmd_FaceDirectionAdd, BTL_UNIT_SELF, LW(5), 1)
    IF_INT_LESS(LW(5), 0)
        SET_VALUE(LW(0), -400)
    END_IF
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, 0, 0)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    MULTIPLY(LW(0), -1)
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, 0, 0)
    /* home: the spin winds down and he pops out */
    DELETE_EVENT(LW(9))
    CALL_CHILD(tq_unspin)
    WAIT_FRAMES(14) /* (A_1C's hop lands) */
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)
    WAIT_FRAMES(12)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Wrench Work: to Luigi with the wrench; the buttons shown, in order */
static EVT_BEGIN(tq_wrench_evt)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, LW(3))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    /* he trots up beside Luigi, on his own side of him (in front when Torque stands first: never through Luigi),
       facing the way he goes, then turns to him */
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(5), LW(6), LW(7))
    IF_INT_GREATER(LW(5), LW(0))
        ADD(LW(0), 24)
    ELSE
        SUBTRACT(LW(0), 24)
    END_IF
    ADD(LW(2), 8)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)
    WAIT_FRAMES(4)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2A"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PEACH_MACHINE_SWITCH1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_FRAMES(18)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2B"))
    /* each button pressed right: a clank of the wrench and a jolt of Torque as he puts his back into it (the
       press count, live from the command); no sound on a timer */
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        CALL(btlevtcmd_AcGetOutputParam, 0, LW(7)) /* (a count left from an earlier command: followed down) */
        LOOP(0)
            CALL(btlevtcmd_AcGetOutputParam, 0, LW(6))
            IF_INT_LESS(LW(6), LW(7))
                SET_VALUE(LW(7), LW(6))
            END_IF
            IF_INT_GREATER(LW(6), LW(7))
                SET_VALUE(LW(7), LW(6))
                CALL(tq_pose, STRING("A_2D"), STRING("A_2B"))
                WAIT_FRAMES(7) /* (the slam of the turn) */
                CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_STG7_CRANE_BUTTON_PUSH1"), EVT_NULLPTR, 0, EVT_NULLPTR)
                WAIT_FRAMES(7)
                CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_2B"))
            END_IF
            WAIT_FRAMES(1)
        END_LOOP
    END_SIBLING_EVENT
    /* the buttons shown, in order (Vivian's Veil's command), three of them */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-2)
        SET_VALUE(LW(0), 300)
        CASE_EQUAL(-1)
        SET_VALUE(LW(0), 240)
        CASE_EQUAL(0)
        SET_VALUE(LW(0), 200)
        CASE_EQUAL(1)
        SET_VALUE(LW(0), 160)
        CASE_DEFAULT
        SET_VALUE(LW(0), 120)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, LW(0), 1, 3, -3, 3, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 2)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 10, 1, 0)
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_AcGetOutputParam, 0, LW(6))
    CALL(btlevtcmd_GetResultAC, LW(0))
    DELETE_EVENT(LW(15))
    IF_BITS_SET(LW(0), 2)
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_NONE, 0, LW(7))
        CALL(tq_wrench_rate, LW(6), LW(7))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(7), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(7))
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        SET_VALUE(LW(6), 0)
    END_IF
    CALL(btlevtcmd_StopAC)
    /* the fix: sparkles over Luigi and his HP back */
    CALL(tq_wrench_hp, LW(6), LW(5))
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    ADD(LW(1), 50)
    CALL(evt_eff, STRING(""), STRING("recovery"), 4, LW(0), LW(1), LW(2), LW(5), 0, 0, 0, 0, 0, 0, 0)
    CALL(btlevtcmd_RecoverHp, LW(3), LW(4), LW(5))
    /* (the machine's hum runs on: stopped as he walks home, the move sweep's "a sound left playing") */
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PEACH_MACHINE_OPEN1"), EVT_NULLPTR, 0, LW(13))
    IF_INT_GREATER_OR_EQUAL(LW(6), 3)
        /* every button: a twirl of the wrench */
        CALL(tq_pose, STRING("A_2C"), STRING("A_2B"))
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PEACH_MACHINE_SWITCH1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        WAIT_FRAMES(36)
    ELSE
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("Y_1"))
        WAIT_FRAMES(40)
    END_IF
    CALL(evt_snd_sfxoff, LW(13))
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL_CHILD(portSlFriendGoHome) /* (turned toward home: the caller sets his speed and pose) */
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Spike Guard: a hop in front of Luigi, he braces in his shell; A in time (as his shell glints) and the spikes
 * come up. His body language is his clips (A_3A brace, A_3B braced, A_3C the jab): nothing tilts or turns him */
static EVT_BEGIN(tq_spike_evt)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, LW(3))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    /* the hop, over and down a step in front of Luigi (clear of his feet, where a partner stands to guard him),
       facing where he hops; its length from the distance (from behind Luigi a full arc over him, from in front a
       short skip, not the same high 30 frames) */
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, LW(3), LW(0), 44)
    ADD(LW(2), 8)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("J_1A")) /* (its first frame: the crouch) */
    WAIT_FRAMES(6)
    CALL(tq_hop_frames, LW(0), LW(8))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PARTY_BATTLE_JUMP1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    CALL(btlevtcmd_MarioJumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(8), 0, 0)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_TOGENOKO_SHELL1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    /* braced toward the foes he guards Luigi from (not turned to Luigi, his back to them) */
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, 0, -1, 4, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    /* he braces: a hitch up and down into his shell, feet planted wide (A_3A), then holds braced (A_3B) */
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3A"))
    WAIT_FRAMES(20)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3B"))
    /* the command: press A in time (Fire Drive's, the window at the end), the spikes ready when it opens; the
       window's width by difficulty, as Infatuate's */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-3)
        SET_VALUE(LW(5), 40)
        CASE_EQUAL(-2)
        SET_VALUE(LW(5), 32)
        CASE_EQUAL(-1)
        SET_VALUE(LW(5), 24)
        CASE_EQUAL(0)
        SET_VALUE(LW(5), 20)
        CASE_EQUAL(1)
        SET_VALUE(LW(5), 16)
        CASE_EQUAL(2)
        SET_VALUE(LW(5), 10)
        CASE_DEFAULT
        SET_VALUE(LW(5), 6)
    END_SWITCH
    CALL(evt_sub_random, LW(1), 30)
    ADD(LW(1), 50)
    SET_VALUE(LW(2), LW(1))
    SUBTRACT(LW(2), LW(5))
    CALL(btlevtcmd_AcSetParamAll, 5, LW(1), LW(2), LW(1), EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 8)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 11, 1, 0)
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    /* the cue: as the window opens, a glint off his shell and a click (the spikes ready) */
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        LOOP(0)
            CALL(btlevtcmd_AcGetOutputParam, 2, LW(0))
            IF_INT_NOT_EQUAL(LW(0), 0)
                CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_TOGENOKO_SHELL1"), EVT_NULLPTR, 0, EVT_NULLPTR)
                CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
                ADD(LW(1), 22)
                ADD(LW(2), 2)
                CALL(evt_eff, STRING(""), STRING("toge_flush"), 4, LW(0), LW(1), LW(2), 12, 0, 0, 0, 0, 0, 0, 0)
                BREAK_LOOP
            END_IF
            WAIT_FRAMES(1)
        END_LOOP
    END_SIBLING_EVENT
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    DELETE_EVENT(LW(15))
    CALL(btlevtcmd_StopAC)
    IF_BITS_SET(LW(6), 2)
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_NONE, 0, LW(7))
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        ADD(LW(1), 20)
        CALL(btlevtcmd_ACSuccessEffect, LW(7), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(7))
        /* the spikes come up: he bucks up with the wrench thrust out of his shell (A_3C), the game's spike flash
           on it (his model has no spikes of its own to show), and back into the brace */
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3C"))
        WAIT_FRAMES(8) /* (the buck: the top of the jab) */
        CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_MARIO_STAMP_THORN1"), EVT_NULLPTR, 0, EVT_NULLPTR)
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        ADD(LW(1), 22)
        ADD(LW(2), 2)
        CALL(evt_eff, STRING(""), STRING("toge_flush"), 0, LW(0), LW(1), LW(2), 40, 0, 0, 0, 0, 0, 0, 0)
        CALL(tq_spike_on)
        WAIT_FRAMES(16)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_3B"))
        WAIT_FRAMES(30)
    ELSE
        /* he tips over: no spikes this time */
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("D_4"))
        WAIT_FRAMES(40)
    END_IF
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL_CHILD(portSlFriendGoHome) /* (turned toward home: the caller sets his speed and pose) */
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* data tags: switched in (4), victory (64), revived (67) */
static EVT_BEGIN(tq_spawn_evt)
    CALL(btlevtcmd_AnimeChangePoseFromTable, BTL_UNIT_PARTNER, 1)
    RETURN
EVT_END()

static EVT_BEGIN(tq_win_evt)
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("Y_1"))
    RETURN
EVT_END()

static EVT_BEGIN(tq_revive_evt)
    CALL(btlevtcmd_AnimeSetPoseTable, LW(10), LW(11), PTR(kBattlePoses))
    RETURN
EVT_END()

/* appeal (data tag 5): a spin of the wrench and a clank */
static EVT_BEGIN(tq_appeal_evt)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_APPEAL)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_MARIO_APPEAL1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_FRAMES(28)
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_PEACH_MACHINE_SWITCH1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    WAIT_FRAMES(30)
    CALL(btlevtcmd_AudienceAppeal, BTL_UNIT_SELF)
    WAIT_FRAMES(30)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* His field first strike (his shell caught a foe: Koops's slot's own strike, staged as Koops's): tucked in and
 * already spinning offstage, he shoots across into the foe, bounces back three times, spins down and pops out */
static EVT_BEGIN(tq_first_attack)
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 20, FLOAT(0.0f), FLOAT(0.7f))
    CALL(btlevtcmd_GetFirstAttackTarget, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    SET_VALUE(LW(12), PTR(&sFirst))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, LW(3), BTL_UNIT_NONE)
    CALL(evt_btl_camera_set_zoom, 0, 300)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 250)
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("A_1A"))
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SFX_ENM_TOGENOKO_SHELL1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    TQ_SPIN(LW(9), 45)
    WAIT_FRAMES(24)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(5), LW(2))
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(8.0f))
    CALL(evt_snd_sfxon, STRING("SFX_BTL_NOKO_ATTACK2"), 0)
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, 0, 0)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(btlevtcmd_ResultACDefence, LW(3), LW(12))
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
    /* he bounces off back toward his side, still spinning, each hop lower */
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.7f))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    SET_VALUE(LW(1), 0)
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 30)
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 18, -1)
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, FLOAT(0.6f))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 20)
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 12, -1)
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 8)
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 8, -1)
    /* the spin winds down and he pops out */
    DELETE_EVENT(LW(9))
    CALL_CHILD(tq_unspin)
    WAIT_FRAMES(14)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_RUN)
    CALL_CHILD(portSlFriendGoHome) /* (turned toward home: the caller sets his speed and pose) */
    LABEL(99)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* his first strike's weapon: Koops's (always hits the front foe, 2-5 by rank), his own script */
static void makeFirst(void) {
    sFirst = partyWeapon_NokotarouFirstAttack;
    sFirst.attackEvtScript = tq_first_attack;
}

/* the Red Shells' exhibition: upright they're Defense 4, a flip lasts only till their turn, and Luigi acts
 * first: the Hammer and the Slide turned them over and back for ever with no harm. For that bout he goes through. */
static int sSlidePierce;
void portTorqueSlidePierce(int on) {
    sSlidePierce = on;
    if (on) {
        sSlide.special |= SPECIAL_PIERCES_DEFENSE;
    } else {
        sSlide.special &= ~SPECIAL_PIERCES_DEFENSE;
    }
}

static BattleUnitKind* torqueUnit(void) {
    int n = 0;
    /* Shell Slide: every grounded foe in turn; flips shelled ones */
    sSlide = partyWeapon_NokotarouSyubibinKoura;
    sSlide.name = "sl_tq_slide";
    sSlide.description = "sl_tq_slide_h";
    /* his command is the hammer's lights (SetupAC 3), not Shell Toss's gauge: its help said "the gauge" (achelp MISMATCH) */
    sSlide.acHelpMsg = "msg_ac_hammer";
    sSlide.baseFpCost = 0;
    sSlide.hpDamageWork[0] = 1, sSlide.hpDamageWork[1] = 2;
    sSlide.hpDamageWork[2] = 1, sSlide.hpDamageWork[3] = 2; /* he joins at rank 1: the plan's base */
    sSlide.hpDamageWork[4] = 2, sSlide.hpDamageWork[5] = 3;
    sSlide.special |= SPECIAL_FLIPS_SHELLED | (sSlidePierce ? SPECIAL_PIERCES_DEFENSE : 0);
    sSlide.attackEvtScript = tq_slide_evt;
    /* Wrench Work: Luigi only */
    sWrench = partyWeapon_NokotarouKouraGuard;
    sWrench.name = "sl_tq_wrench";
    sWrench.description = "sl_tq_wrench_h";
    /* (his command is the buttons in turn, SetupAC 10: Shell Shield's help, inherited, told of its swing) */
    sWrench.acHelpMsg = "msg_ac_kagegakure";
    sWrench.baseFpCost = 3;
    sWrench.attackEvtScript = tq_wrench_evt;
    /* Spike Guard: Luigi only */
    sSpike = partyWeapon_NokotarouKouraGuard;
    sSpike.name = "sl_tq_spike";
    sSpike.description = "sl_tq_spike_h";
    sSpike.baseFpCost = 4;
    /* his command is a press in time (SetupAC 11), not the Shell Shield's swing: his own help line */
    sSpike.acHelpMsg = "sl_tq_spike_ac";
    sSpike.attackEvtScript = tq_spike_evt;
    makeFirst();

    sParts[0] = unitdata_Party_Nokotarou.parts[0];
    sParts[0].partName = "sl_name_torque";
    sParts[0].modelName = MODEL;
    sParts[0].poseTable = kBattlePoses;
    sParts[0].defense = &kDefense;
    sParts[0].attributes &= ~(PART_ATTR_SHELLED | PART_ATTR_GUARD_COVER);
    sData[n].tag = 5, sData[n++].data = tq_appeal_evt;
    sData[n].tag = 6, sData[n++].data = portSlFriendAudienceAttack;
    sData[n].tag = 4, sData[n++].data = tq_spawn_evt;
    sData[n].tag = 1, sData[n++].data = (void*)makeMenu;
    sData[n].tag = 48, sData[n++].data = btldefaultevt_Dummy;
    sData[n].tag = 64, sData[n++].data = tq_win_evt;
    sData[n].tag = 7, sData[n++].data = subset_attack_ready_jump_event;
    sData[n].tag = 67, sData[n++].data = tq_revive_evt;
    sData[n].tag = 47, sData[n++].data = btldefaultevt_avoid_counter_event;
    sData[n].tag = 0, sData[n].data = NULL;
    sKind = unitdata_Party_Nokotarou;
    sKind.name = "sl_name_torque";
    sKind.parts = sParts;
    sKind.dataTable = sData;
    return &sKind;
}

/* ======================================================================
 * Tune-up: the gauge in the field
 * ====================================================================== */

static struct {
    int on;
    float value;    /* 0-100 */
    float shown;    /* eased toward value */
    int frame;
    int big;        /* the big one: a clock */
    int framesLeft;
} sGauge;

static void gaugeDisp(CameraId cameraId, void* param) {
    CameraEntry* cam = camGetPtr(CAMERA_2D);
    const float x = 30.0f, y = sGauge.big ? 60.0f : 0.0f;
    const float width = 176.0f;
    Vec pos = {0.0f, 0.0f, 0.0f};
    (void)cameraId, (void)param;
    if (!sGauge.on) {
        return;
    }
    /* the frame, the fill (green, flashing gold once full), the A button */
    pos.x = x - 200.0f;
    pos.y = y + 25.0f;
    iconDispGx(&pos, ICON_DISP_2D, ICON_08C, 1.0f);
    btlDispGXInit2DRasta();
    GXLoadPosMtxImm(cam->view, 0);
    btlDispGXQuads2DRasta(x - 289.0f, y + 50.0f, x - 289.0f + width, y + 32.0f, 0x21, 0x21, 0x75, 0xFF);
    if (sGauge.shown > 0.5f) {
        const int full = sGauge.shown >= 99.5f;
        const u8 g = full && (sGauge.frame / 4 & 1) ? 0xFF : 0xE4;
        btlDispGXQuads2DRasta(x - 289.0f, y + 50.0f, x - 289.0f + width * sGauge.shown / 100.0f, y + 32.0f,
                              full ? 0xFF : 0x00, g, full ? 0x40 : 0x86, 0xFF);
    }
    pos.x = x - 200.0f;
    pos.y = y + 70.0f;
    iconDispGx(&pos, ICON_DISP_2D, (sGauge.frame / 7 & 1) ? ICON_064 : ICON_065, 1.0f);
    if (sGauge.big) {
        /* the pit stop's clock: seconds left */
        char buf[16];
        snprintf(buf, sizeof(buf), "%d", (sGauge.framesLeft + 59) / 60);
        FontDrawStart();
        FontDrawMessage((s32)(x - 80.0f), (s32)(y + 72.0f), buf);
    }
}

/* in: big (0, 1); blocks until the gauge is full (out: 1), the gauge drawn meanwhile.
 * Normal: about 15 taps; it drains when not tapped. Big: about 25 taps in 15 seconds,
 * and if the clock runs out it empties and starts again. */
static USER_FUNC(tq_gauge) {
    const u32 trg = keyGetButtonTrg(0);
    if (isFirstCall) {
        memset(&sGauge, 0, sizeof(sGauge));
        sGauge.on = 1;
        sGauge.big = evtGetValue(event, event->args[0]) != 0;
        sGauge.framesLeft = 15 * 60;
    }
    sGauge.frame++;
    if (trg & PAD_BUTTON_A) {
        sGauge.value += sGauge.big ? 4.5f : 7.5f;
        psndSFXOn(sGauge.frame & 1 ? "SFX_STG7_CRANE_BUTTON_PUSH1" : "SFX_PEACH_MACHINE_SWITCH1");
    } else if (sGauge.value > 0.0f) {
        sGauge.value -= 0.25f;
    }
    if (sGauge.value < 0.0f) {
        sGauge.value = 0.0f;
    }
    if (sGauge.value > 100.0f) {
        sGauge.value = 100.0f;
    }
    sGauge.shown += (sGauge.value - sGauge.shown) * 0.35f;
    if (sGauge.big && --sGauge.framesLeft <= 0) {
        sGauge.value = sGauge.shown = 0.0f;
        sGauge.framesLeft = 15 * 60;
        psndSFXOn("SFX_AC_BUTTON_PUSH1");
    }
    dispEntry(CAMERA_2D, 900.0f, 1, gaugeDisp, NULL);
    if (sGauge.value >= 100.0f) {
        sGauge.shown = 100.0f;
        sGauge.on = 0;
        evtSetValue(event, event->args[1], 1);
        return EVT_RETURN_DONE;
    }
    return EVT_RETURN_BLOCK;
}

/* out: the tune point near Luigi or Torque (LW: found, x, z, big) */
static USER_FUNC(tq_find) {
    EvtWord* a = event->args;
    MarioWork* m = marioGetPtr();
    PortSlPoint* p = portSlPointNear(PORT_SL_ABILITY_TUNE, m->position.x, m->position.z, NULL);
    (void)isFirstCall;
    if (p == NULL) {
        PartyEntry* party = partyGetPtr(marioGetPartyId());
        if (party != NULL) {
            p = portSlPointNear(PORT_SL_ABILITY_TUNE, party->position.x, party->position.z, NULL);
        }
    }
    evtSetValue(event, a[0], p != NULL ? (s32)(p - portSlPointGet(PORT_SL_ABILITY_TUNE, 0)) : -1);
    evtSetValue(event, a[1], p != NULL ? (s32)p->x : 0);
    evtSetValue(event, a[2], p != NULL ? (s32)p->z : 0);
    evtSetValue(event, a[3], p != NULL ? (s32)p->value : 0);
    return EVT_RETURN_DONE;
}

/* in: the point: its script started (LW(0) its id), and the point off */
static USER_FUNC(tq_run) {
    PortSlPoint* p = portSlPointGet(PORT_SL_ABILITY_TUNE, (int)evtGetValue(event, event->args[0]));
    (void)isFirstCall;
    printf("[torque] tune-up point %d done (%s)\n", (int)evtGetValue(event, event->args[0]),
           p != NULL && p->script != NULL ? "its script" : "no script");
    fflush(stdout);
    if (p != NULL) {
        portSlPointRun(PORT_SL_ABILITY_TUNE, p);
        p->on = 0;
    }
    return EVT_RETURN_DONE;
}

/* in: x, z: Torque scuttles there (the partner's own moves wait for a free run mode, which
 * his use holds, so his place is stepped here), blocking till he's there */
static USER_FUNC(tq_glide) {
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    const f32 tx = (f32)evtGetValue(event, event->args[0]);
    const f32 tz = (f32)evtGetValue(event, event->args[1]);
    f32 dx, dz, d;
    (void)isFirstCall;
    if (party == NULL) {
        return EVT_RETURN_DONE;
    }
    dx = tx - party->position.x;
    dz = tz - party->position.z;
    d = sqrtf(dx * dx + dz * dz);
    if (d <= 3.0f) {
        party->position.x = tx;
        party->position.z = tz;
        return EVT_RETURN_DONE;
    }
    party->position.x += dx / d * 3.0f;
    party->position.z += dz / d * 3.0f;
    return EVT_RETURN_BLOCK;
}

static EVT_BEGIN(tune_evt)
    CALL(tq_find, LW(10), LW(0), LW(2), LW(11))
    IF_INT_EQUAL(LW(10), -1)
        /* (the point went as X was pressed) a look under things with the wrench, then the line */
        CALL(evt_party_set_pose, 0, STRING("F_1"))
        CALL(evt_snd_sfxon, STRING("SFX_PEACH_MACHINE_SWITCH1"), 0)
        WAIT_MS(600)
        CALL(evt_party_set_pose, 0, STRING("S_1"))
        CALL(evt_snd_sfxon, STRING("SFX_SYS_MENU_NG1"), 0) /* (nothing to fix: no word, a partner talks only to Tattle) */
        CALL(evt_sl_ability_done)
        RETURN
    END_IF
    CALL(evt_mario_key_onoff, 0)
    /* he scuttles over and gets under it */
    CALL(evt_party_set_pose, 0, STRING("W_1"))
    CALL(tq_glide, LW(0), LW(2))
    CALL(evt_party_set_pose, 0, STRING("F_1"))
    CALL(evt_snd_sfxon, STRING("SFX_PEACH_MACHINE_MOVE1"), LW(13))
    CALL(tq_gauge, LW(11), LW(12))
    CALL(evt_snd_sfxoff, LW(13)) /* (the machine's loops stopped, as in battle) */
    /* clank: fixed */
    CALL(evt_snd_sfxon, STRING("SFX_PEACH_MACHINE_OPEN1"), LW(14))
    CALL(evt_party_set_pose, 0, STRING("F_2"))
    CALL(evt_mario_get_pos, 0, LW(3), LW(4), LW(5))
    CALL(evt_eff, 0, STRING("kemuri_test"), 0, LW(0), 10, LW(2), FLOAT(1.0f), 0, 0, 0, 0, 0, 0, 0)
    WAIT_MS(500)
    CALL(evt_snd_sfxoff, LW(14))
    CALL(evt_party_set_pose, 0, STRING("S_1"))
    CALL(evt_mario_key_onoff, 1)
    /* the field is let go first: the point's script is an ordinary event (the
     * ability's runs while the field is held, which would hold it too) */
    CALL(evt_sl_ability_done)
    WAIT_FRAMES(8)
    CALL(tq_run, LW(10))
    RETURN
EVT_END()

/* ======================================================================
 * Field: Koops's shell, in Torque's poses
 * ====================================================================== */

/* a tune point by Luigi or by Torque (his own job there; anywhere else the shell) */
static int tunePointNear(const PartyEntry* party) {
    MarioWork* m = marioGetPtr();
    return (m != NULL && portSlPointNear(PORT_SL_ABILITY_TUNE, m->position.x, m->position.z, NULL) != NULL) ||
           (party != NULL && portSlPointNear(PORT_SL_ABILITY_TUNE, party->position.x, party->position.z, NULL) != NULL);
}

static int sShellUse;  /* this use is the shell (chosen as it starts, kept to its end) */
static int sShellHeld; /* ... held: Koops hasn't joined (sec. 1.3a), no switch or far item, quietly */

static void torqueUse(PartyEntry* party) {
    if (party->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) {
        /* a script's shell (a held switch) is always Koops's job */
        sShellUse = (party->flags & PARTY_FLAG_IS_EVT_USE) || !tunePointNear(party);
        sShellHeld = sShellUse && !portSlHostJobGo(PORT_SL_FRIEND_TORQUE, party);
    }
    if (sShellHeld) {
        portSlFieldHeld(party);
        return;
    }
    if (sShellUse) {
        portHostShellUse(party);
        return;
    }
    portSlFieldUse(party, tune_evt);
}

/* his use is Koops's shell (switches, far items, foes): the host's job; his Tune-up, or the shell held, is his own */
static int torqueHostJob(const PartyEntry* party) {
    (void)party;
    return sShellUse && !sShellHeld;
}

static void torquePost(PartyEntry* party) {
    if (sShellUse) {
        nokonoko_use_post(party); /* the item the shell brought back, to Luigi */
    }
}

/* the shell's run (whoever started it: the slot's dispatch, a script's hold): his poses over Koops's,
 * a tuck sound, and him popping out of the shell at the end */
static struct {
    int on;            /* in the shell */
    int evt;           /* a script's shell: its poses are the script's after */
    int lock;          /* frames left of the pop-out, held over the follow poses */
    PartyEntry* party;
} sShell;

static int torqueIsOut(const PartyEntry* party) {
    const PortSlFriend* f = portSlFriendInSlot(SLOT);
    return party != NULL && f != NULL && f->id == PORT_SL_FRIEND_TORQUE && party->currentMemberId == SLOT;
}

static void shellUnlock(void) {
    if (sShell.lock > 0 && sShell.party != NULL) {
        sShell.party->flags2 &= ~PARTY_DISP_FLAG_POSE_LOCK;
    }
    sShell.lock = 0;
}

/* nokonoko_use (post) */
static void shellPost(PartyEntry* party) {
    if (!torqueIsOut(party)) {
        return;
    }
    if (party->flags & PARTY_FLAG_IS_BEING_USED) {
        const u32 m = party->useMotionId;
        if (!sShell.on) {
            shellUnlock();
            sShell.on = 1;
            sShell.party = party;
            psndSFXOn_3D("SFX_ENM_TOGENOKO_SHELL1", &party->position);
        }
        sShell.evt = (party->flags & PARTY_FLAG_IS_EVT_USE) != 0;
        if (m <= 1) {
            /* tucking in beside Luigi */
            partyChgPose(party, ownPose(party->paperAnimGroup, "F_3", "A_1A"));
        } else if (m == 13 || m == 20 || m == 21) {
            /* held out (X, or a script's switch): braced in the shell, the wrench out */
            partyChgPose(party, ownPose(party->paperAnimGroup, "F_4", "A_1B"));
        } else {
            partyChgPose(party, "PNK_A_1"); /* the spin (his own, portSlPoseAlias) */
        }
        return;
    }
    if (sShell.on) {
        /* back beside Luigi: he pops out */
        sShell.on = 0;
        if (!sShell.evt && hasAnim(party->paperAnimGroup, "A_1C")) {
            partyChgPose(party, "A_1C");
            party->flags2 |= PARTY_DISP_FLAG_POSE_LOCK;
            sShell.lock = 20;
            sShell.party = party;
        }
    }
}

/* marioStMain (post): the pop-out's hold ends on time, or at once if a script takes over */
static void shellFrame(void) {
    if (sShell.lock > 0 && (sShell.lock == 1 || !marioChkKey() || !torqueIsOut(sShell.party))) {
        shellUnlock();
    } else if (sShell.lock > 0) {
        sShell.lock--;
    }
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* while he's in the slot, the field first strike Koops's slot gives is his */
static EvtWord* sFirstWas;

static void swapped(int on) {
    static int hooked;
    sSpikeOn = 0;
    shellUnlock();
    sShell.on = 0;
    sShellUse = 0;
    if (!hooked) {
        hooked = 1;
        portModHostAddHook(0, kSlot_BattlePreCheckDamage, (void*)spikePreCheck);
        portModHostAddHook(1, kSlot_BattleCheckCounter, (void*)spikeCounterPost);
        portModHostAddHook(1, kSlot_nokonoko_use, (void*)shellPost);
        portModHostAddHook(1, kSlot_marioStMain, (void*)shellFrame);
    }
    if (on) {
        makeFirst();
        if (sFirstWas == NULL) {
            sFirstWas = partyWeapon_NokotarouFirstAttack.attackEvtScript;
        }
        partyWeapon_NokotarouFirstAttack.attackEvtScript = tq_first_attack;
    } else if (sFirstWas != NULL) {
        partyWeapon_NokotarouFirstAttack.attackEvtScript = sFirstWas;
        sFirstWas = NULL;
    }
}

static const char* const kText[] = {
    "sl_name_torque", "Torque",
    "sl_tq_slide", "Shell Slide",
    "sl_tq_slide_h", "Slides through every foe on the\nground. Flips shelled foes over.",
    "sl_tq_wrench", "Wrench Work",
    "sl_tq_wrench_h", "Tunes Mario up with his wrench.\nPress the buttons shown for HP.",
    "sl_tq_spike", "Spike Guard",
    "sl_tq_spike_h", "Bristles over Mario: a foe that\nlands on him meets the spikes.",
    "sl_tq_spike_ac", "Press <icon PAD_A 0.6 -20 34 -10> when Torque's\nshell glints!",
    "sl_tq_tuneup_help", "<system>\n<col 0000ffff>Tune-up</col>: stand by a broken\nmachine and press <icon PAD_X_ON 0.5 -20 35 -10>. Torque gets\nunder it with his wrench.\n<k>\n<p>\nTap <icon PAD_A 0.6 -20 34 -10> to keep him working\nuntil the gauge fills. A machine\nyou've fixed stays fixed.\n<k>",
    NULL,
};

/* the rank each sWaza row comes at, as makeMenu offers them (Shell Slide, Wrench Work; Spike Guard from Super) */
static const signed char kMenuRanks[4] = {0, 0, 1, 2};

static const PortSlFriend kTorque = {
    PORT_SL_FRIEND_TORQUE,
    SLOT,
    "Torque",
    MODEL,
    "A Buzzy Beetle mechanic.\nBuilds things. Fixes things.\nDoesn't talk about feelings.",
    kPoses,
    torqueUse,
    torquePost,
    "S_1",
    torqueUnit,
    sWaza,
    "art/icons/torque/torque_menu.png",
    "art/icons/torque/torque_hud.png",
    10,
    1,
    kText,
    swapped,
    &sFirst, /* Koops's shell striking a foe first: his own first strike opens the battle */
    .menuRanks = kMenuRanks,
    .hostJob = torqueHostJob,
};

const PortSlFriend* portSlFriendTorque(void) {
    return &kTorque;
}
