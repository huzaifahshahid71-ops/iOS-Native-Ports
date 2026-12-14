/* Dashell, a full partner of its own (Pixls v2: the framework in
 * port/include/port/pixl.h).
 * Owned by its Pixl writer: only this file, port/assets/lang/<code>/pixl-dashell.txt and its rows change for it.
 *
 * In Super Paper Mario he makes Mario run really fast: he flaps over Mario's head and Mario dashes. Here he wears
 * Yoshi's place (PIXL_FIELD_RIDE): Yoshi's ride logic runs underneath (his story rides and flutter gaps stay
 * passable) but nothing of a mount shows: Dashell beats his wings (A_1) over Mario's head and Mario runs on his own
 * feet, his own poses. On top, each frame (the framework's post-hook right after yoshi_use):
 * - the dash: Yoshi's ride speeds x DASH_WALK at a walk and x DASH_RUN at a full stick, the game's run dust;
 * - jumps keep the host's air speed everywhere except from a dash take-off (kTakeoffs): a jump that leaves one at
 *   dash speed keeps it (the Dash Jump) and lands on a ledge Mario's own jump never reaches, where his gate is.
 *   A free dash jump everywhere would open 120 spots (story items, puzzle skips, kpa rooms with no way back:
 *   dashell.md), so only these; each landing has a way back (the sweep's "back").
 * Battle: Dash Bonk, Afterimage Rush, Speed Up (Super), Mach Dash (Ultra): his own scripts and anims. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "evt/evt_cmd.h"
#include "battle/battle_sub.h" /* BTL_UNIT_SELF */
#include "port/pixl.h"
#include "port/luigi.h"
#include "battle/battle.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_camera.h"
#include "battle/battle_status_effect.h" /* STATUS_FAST */
#include "battle/battle_weapon_power.h"
#include "battle/ac/ac_timing_a.h"
#include "eff/eff_kemuri.h"
#include "eff/eff_spark.h"
#include "evt/evt_audience.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"

/* ---------------------------------------------------------------- the field */

#define DASH_WALK 1.25f /* times Yoshi's ride walk */
/* the dash: Super Paper Mario's, exactly twice Mario's own dash speed (its spin dash: 2 x dashSpeed). Yoshi's
 * ride already runs at 1.5 x Mario's dash (party_yoshi.c L_getStick), so 2 / 1.5 times the ride's run. */
#define DASH_RUN (2.0f / 1.5f)
/* a dash jump from a take-off (ours: SPM has none) keeps the speed the take-offs and their ledges were swept at
 * (dash_sweep.py's 1.8 x the ride's run = 2.7 x Mario's dash), so every landing stays reachable */
#define DASH_JUMP 1.8f
#define FAST_AT 1.2f    /* at a speed over Yoshi's own top speed x this, Mario is dashing (PIXL_STATE_FAST) */
#define NEAR_TAKEOFF 60.0f

/* where a dash jump keeps its speed: map, box x0 z0 x1 z1 y0 y1 (the landing is the gate below with the same index).
 * What a dash jump is, from the code: A while riding starts Yoshi's flutter (party_yoshi.c motion 20-22), whose
 * speed is 0.1 x the inertia velocity, capped at 16 (1.6 a frame, across the screen only), so DASH_JUMP never shows
 * there. The jump that keeps the dash is RUNNING OFF an edge in a box at dash speed: the ride's fall
 * (L_fall: -0.8, -1.2 ... a frame, cap -15) at 1.5 x 2.25 x DASH_JUMP = 6.075 a frame x marioGetMoveRate
 * (1 + 0.19 |cos| toward the camera), never upward. Against it: the plain ride off the same edge 3.375 x rate,
 * Mario's own jump (marioJumpData 8 / -0.84 / 0.08 / -0.02, peak 37.5) at 2.25 x rate, the flutter <= ~135.
 * A box straddles the edge: the take-off test runs on the first airborne frame, one ground step past it. */
typedef struct {
    const char* map;
    float x0, z0, x1, z1, y0, y1;
} Takeoff;
static const Takeoff kTakeoffs[] = {
    /* Rogueport Underground's first room: the east cliff of the 75 floor (x ~400, z -100..-45) over the -50 floor
     * (stairs back up at z ~0). Run right+down from 340 75 -130: the edge after 17 frames at 398 -72, the dash jump
     * lands at 513 -50 43 (164 out, 23 frames); the plain ride lands 93 out, Mario's jump 83..94 out */
    {"tik_01", 385.0f, -100.0f, 420.0f, -40.0f, 67.0f, 83.0f},
    /* (the sweep's tou_11, dou_03 and las_00 pairs are gone: none was a real jump. tou_11 is flat with its landing
     * above the box, dou_03's box and landing are joined by one floor, las_00 is flat: rewards no one could win) */
};
#define TAKEOFFS ((int)(sizeof(kTakeoffs) / sizeof(kTakeoffs[0])))

static struct {
    int saved;
    float walk, dash; /* Mario's own base speeds, put back at the end */
    int wasAir;
    int dashJump;     /* the jump now left a take-off at dash speed: its speed stays */
    int fast;
    int nearLogged;
    unsigned sparkAt;
} sD;

static int riding(const MarioWork* m) {
    return m != NULL && m->currMotionId == MARIO_MOTION_YOSHI;
}

/* Dashell's place over Mario's head (his feet 8 over it), per play-as pick: by eye, to tune from shots; in model
 * units (the field draws at scale 2) */
static float overHead(void) {
    switch (portPlayAs()) {
    case PORT_PLAY_AS_BOWSER:
        return 60.0f / 2.0f;
    case PORT_PLAY_AS_LUIGI:
        return 52.0f / 2.0f;
    case PORT_PLAY_AS_PEACH:
        return 50.0f / 2.0f;
    default:
        return 45.0f / 2.0f;
    }
}

static int takeoffAt(const MarioWork* m) {
    int i;
    for (i = 0; i < TAKEOFFS; i++) {
        const Takeoff* t = &kTakeoffs[i];
        if (!strcmp(t->map, gp->currentMapName) && m->position.x >= t->x0 && m->position.x <= t->x1 &&
            m->position.z >= t->z0 && m->position.z <= t->z1 && m->position.y >= t->y0 && m->position.y <= t->y1) {
            return i;
        }
    }
    return -1;
}

/* Mario's own pose for one Yoshi's ride asks for: in the air his jump, else his run, walk or stand */
static void ownPose(MarioWork* m, int air, float speed) {
    const char* want;
    if (m->animName == NULL || strncmp(m->animName, "M_Y_", 4)) {
        return;
    }
    want = air ? "M_J_1B" : speed > sD.walk * 1.5f ? "M_R_1" : speed > 0.01f ? "M_W_1" : "M_S_1";
    if (strcmp(m->animName, want)) {
        marioChgPose(want);
    }
}

static int dashellStart(PixlField* f) {
    MarioWork* m = f->mario;
    if (m == NULL) {
        return 0;
    }
    if (!sD.saved) {
        sD.walk = m->baseWalkSpeed;
        sD.dash = m->baseDashSpeed;
        sD.saved = 1;
    }
    sD.dashJump = 0;
    sD.wasAir = 0;
    pixlFieldAnim(f, "A_1", 1);
    pixlFieldFx(f, PIXL_FX_STRETCH);
    pixlSfx("SFX_F_SPIN_DASH1", "SFX_PARTY_BATTLE_JUMP1");
    pixlLog(PIXL_DASHELL, "dash on at %.0f %.0f %.0f", m->position.x, m->position.y, m->position.z);
    return 1;
}

static void restore(MarioWork* m) {
    if (m != NULL && sD.saved) {
        m->baseWalkSpeed = sD.walk;
        m->baseDashSpeed = sD.dash;
    }
    sD.saved = 0;
    sD.dashJump = 0;
    sD.fast = 0;
    pixlStateSet(PIXL_STATE_FAST, 0);
}

static int dashellFrame(PixlField* f) {
    MarioWork* m = f->mario;
    PartyEntry* p = f->party;
    int air;
    float speed;
    if (m == NULL || p == NULL) {
        return PIXL_DONE;
    }
    if (!riding(m)) {
        restore(m);
        pixlFieldFxSet(f, 0, 0, 0, 1, 1, 1, 0, 0, 0);
        pixlLog(PIXL_DASHELL, "dash off at %.0f %.0f %.0f", m->position.x, m->position.y, m->position.z);
        return PIXL_DONE;
    }
    air = !(p->flags & PARTY_FLAG_IS_GROUNDED);
    speed = p->moveSpeed;
    /* the take-off: a jump that leaves a take-off box at dash speed keeps it */
    if (air && !sD.wasAir) {
        const int t = takeoffAt(m);
        sD.dashJump = sD.fast && t >= 0;
        if (sD.dashJump) {
            pixlSfx(NULL, "SFX_PARTY_BATTLE_JUMP1"); /* (SPM has no dash jump: no sound of its own) */
            pixlLog(PIXL_DASHELL, "dash jump from %s take-off %d at %.0f %.0f %.0f", gp->currentMapName, t,
                    m->position.x, m->position.y, m->position.z);
        }
    }
    /* the landing: his gate there */
    if (!air && sD.wasAir && sD.dashJump) {
        float at[3];
        at[0] = m->position.x;
        at[1] = m->position.y;
        at[2] = m->position.z;
        pixlLog(PIXL_DASHELL, "landed at %.0f %.0f %.0f (%s)", at[0], at[1], at[2], gp->currentMapName);
        if (pixlGateHit(PIXL_GATE_SPEED, at, 24.0f) > 0) {
            pixlLog(PIXL_DASHELL, "gate solved at %.0f %.0f %.0f (%s)", at[0], at[1], at[2], gp->currentMapName);
        }
        sD.dashJump = 0;
    }
    /* speeds: the dash on the ground and through a dash jump; the host's cap in any other jump */
    if (sD.saved) {
        if (sD.dashJump) {
            m->baseWalkSpeed = sD.walk * DASH_WALK;
            m->baseDashSpeed = sD.dash * DASH_JUMP;
        } else if (!air) {
            m->baseWalkSpeed = sD.walk * DASH_WALK;
            m->baseDashSpeed = sD.dash * DASH_RUN;
        } else {
            m->baseWalkSpeed = sD.walk;
            m->baseDashSpeed = sD.dash;
        }
    }
    /* dashing: over Yoshi's own top speed (L_getStick: 1.5 x baseDashSpeed) */
    {
        const int fast = sD.dashJump || (!air && speed > 1.5f * sD.dash * FAST_AT);
        if (fast != sD.fast) {
            pixlStateSet(PIXL_STATE_FAST, fast);
            pixlFieldFx(f, fast ? PIXL_FX_TILT_FWD : PIXL_FX_NONE);
            sD.fast = fast;
        }
    }
    if (sD.fast && !air && (f->frame & 3) == 0) {
        effKemuriEntry(0, m->position.x, m->position.y, m->position.z, 0.0f); /* the game's run dust */
    }
    /* Mario on his own feet, his own poses, no ride tilt; Dashell over his head */
    ownPose(m, air, speed);
    m->mot.yoshi.rotZ = 0.0f;
    pixlFieldFxSet(f, 0, 0, sD.fast ? -12.0f : 0.0f, 1, 1, 1, 0, overHead(), 0);
    sD.wasAir = air;
    return PIXL_RUN;
}

static void dashellEnd(PixlField* f) {
    restore(f->mario);
    pixlFieldAnim(f, NULL, 0);
    pixlFieldFxSet(f, 0, 0, 0, 1, 1, 1, 0, 0, 0);
}

/* out with Mario: near a take-off he perks up and the edge sparks (the game's spark) */
static void dashellPassive(PixlField* f) {
    MarioWork* m = f->mario;
    int i, near = -1;
    if (m == NULL) {
        return;
    }
    for (i = 0; i < TAKEOFFS; i++) {
        const Takeoff* t = &kTakeoffs[i];
        const float cx = 0.5f * (t->x0 + t->x1), cz = 0.5f * (t->z0 + t->z1);
        if (!strcmp(t->map, gp->currentMapName) && fabsf(m->position.x - cx) < NEAR_TAKEOFF + 0.5f * (t->x1 - t->x0) &&
            fabsf(m->position.z - cz) < NEAR_TAKEOFF + 0.5f * (t->z1 - t->z0) &&
            m->position.y > t->y0 - 40.0f && m->position.y < t->y1 + 40.0f) {
            near = i;
            break;
        }
    }
    if (near < 0) {
        sD.nearLogged = 0;
        return;
    }
    if (!sD.nearLogged) {
        sD.nearLogged = 1;
        pixlFieldFx(f, PIXL_FX_STRETCH);
        pixlLog(PIXL_DASHELL, "a take-off near (%s %d)", gp->currentMapName, near);
    }
    if (gp->retraceCount - sD.sparkAt >= 20) {
        const Takeoff* t = &kTakeoffs[near];
        sD.sparkAt = gp->retraceCount;
        portSparkOnceEntry(0, 0.5f * (t->x0 + t->x1), t->y0 + 10.0f, 0.5f * (t->z0 + t->z1));
    }
}

/* ---------------------------------------------------------------- gates (dashell.md section 4): on each landing
 * ledge, SPM's glow (EFF_light; MOBJ_Arrow if it reads badly), solved by landing a dash jump there. Story window:
 * from Yoshi's place (GSW(0) 138). */
#define LEDGE(mapName, b, x, y, z, r, rew)                                                                 \
    {mapName, b, PIXL_GATE_SPEED, 0, 0, x, y, z, r, 30.0f, 0.0f, 1.0f, "EFF_light", "Z_1", "A_1", 0, rew, 138, \
     -1, NULL}

static const PixlGate kGates[] = {
    LEDGE("tik_01", 0, 513.0f, -50.0f, 45.0f, 30.0f, ITEM_DIZZY_DIAL), /* the dash jump's landing (hit 24 + 30) */
};

/* ---------------------------------------------------------------- battle */

#define DASH_END()                                    \
    LABEL(99)                                         \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)            \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)      \
    CALL(evt_btl_camera_set_mode, 0, 0)               \
    CALL(evt_audience_ap_recovery)                    \
    CALL(btlevtcmd_InviteApInfoReport)                \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF) \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)     \
    RETURN

#define DASH_BEGIN(declare)                                        \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                   \
    IF_INT_EQUAL(LW(3), -1)                                        \
        GOTO(99)                                                   \
    END_IF                                                         \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12)) \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                      \
    declare                                                        \
    CALL(btlevtcmd_WaitGuardMove)                                  \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)            \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)

#define DASH_AVOID()                          \
    IF_INT_EQUAL(LW(5), 3)                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 38) \
    END_IF                                    \
    IF_INT_EQUAL(LW(5), 6)                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 39) \
    END_IF                                    \
    IF_INT_EQUAL(LW(5), 2)                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 40) \
    END_IF

/* zip to (LW(0), LW(1), LW(2)) at speed */
#define DASH_ZIP(spd)                                                                  \
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(spd))                            \
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15)) \
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))                         \
    CALL(btlevtcmd_GetMoveFrame, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, LW(14))        \
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(14), -1, 0)

#define DASH_HOME()                                                \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)                \
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2)) \
    DASH_ZIP(8.0f)

#define DASH_TIMING()                                  \
    CALL(pixlBtlAcPress, BTL_UNIT_SELF)                \
    CALL(btlevtcmd_ResultAC)                           \
    CALL(btlevtcmd_GetResultAC, LW(6))

/* one timed pass through the target LW(3)/LW(4): LW(6) the press, the damage done; a miss of the target goes 90 */
#define DASH_PASS(lastFlag)                                                                                      \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                              \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                        \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)                                                              \
    CALL(btlevtcmd_StartAC, 1)                                                                                   \
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), lastFlag, LW(5))                          \
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))                                                 \
    DASH_ZIP(9.0f)                                                                                               \
    IF_INT_NOT_EQUAL(LW(5), 1)                                                                                   \
        CALL(btlevtcmd_StopAC)                                                                                   \
        DASH_AVOID()                                                                                             \
        GOTO(90)                                                                                                 \
    END_IF                                                                                                       \
    DASH_TIMING()                                                                                                \
    IF_BITS_SET(LW(6), 2)                                                                                        \
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), lastFlag | DAMAGE_FLAG_AC_SUCCESS, LW(5)) \
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(7))                                                        \
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))                                             \
        CALL(btlevtcmd_ACSuccessEffect, LW(7), LW(0), LW(1), LW(2))                                              \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(7))                                                   \
    ELSE                                                                                                         \
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))             \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)                                                      \
    END_IF                                                                                                       \
    CALL(btlevtcmd_StopAC)                                                                                       \
    CALL(pixlBtlSfx, BTL_UNIT_SELF, PTR("SE_FAIRY_DASH_HIT"), PTR("SFX_BTL_YOSHI_ATTACK1"))

/* Dash Bonk: two timed passes through the front foe (a missed first press ends it) */
static EVT_BEGIN(sDashBonkEvt)
    DASH_BEGIN(CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4)))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Dash Bonk: start"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_TILT_FWD)
    DASH_PASS(0)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Dash Bonk: first pass"))
    IF_BITS_CLEAR(LW(6), 2)
        GOTO(90)
    END_IF
    /* past it, turn, and back through */
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, BTL_UNIT_SELF, LW(0), 40)
    DASH_ZIP(9.0f)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN_FAST)
    WAIT_FRAMES(8)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_TILT_FWD)
    DASH_PASS(DAMAGE_FLAG_LAST_HIT)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Dash Bonk: second pass"))
    LABEL(90)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    DASH_HOME()
    DASH_END()
EVT_END()

/* Afterimage Rush: he zig-zags between the foes, a timed press on each hit; up to 3/4/5 hits by rank, a missed press
 * ends it. */
static EVT_BEGIN(sDashRushEvt)
    DASH_BEGIN(CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Afterimage Rush: start"))
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN_FAST)
    CALL(pixlBtlRank, LW(11))
    ADD(LW(11), 3)
    SET_VALUE(LW(10), 0)
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    LABEL(10)
    IF_INT_EQUAL(LW(3), -1)
        /* past the last foe: round again from the first */
        CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
        IF_INT_EQUAL(LW(3), -1)
            GOTO(90)
        END_IF
    END_IF
    ADD(LW(10), 1)
    IF_INT_GREATER_OR_EQUAL(LW(10), LW(11))
        DASH_PASS(DAMAGE_FLAG_LAST_HIT)
    ELSE
        DASH_PASS(0)
    END_IF
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Afterimage Rush: hit"))
    IF_BITS_CLEAR(LW(6), 2)
        GOTO(90)
    END_IF
    IF_INT_GREATER_OR_EQUAL(LW(10), LW(11))
        GOTO(90)
    END_IF
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    GOTO(10)
    LABEL(90)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    DASH_HOME()
    DASH_END()
EVT_END()

static BattleWeapon sWeaponSpeedShort; /* (defined below: the 1-turn twin a missed command uses) */

/* Speed Up (Super): he circles Mario, the buttons shown pressed in time (ac_button_down): Mario Fast, 2 turns
 * (1 on a miss). */
static EVT_BEGIN(sDashSpeedEvt)
    DASH_BEGIN(CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4)))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Speed Up: start"))
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    PIXL_AC_BUTTONS_TIME
    CALL(btlevtcmd_AcSetParamAll, LW(0), 1, 5, -2, 5, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 10, 1, 0)
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(9))
    CALL(btlevtcmd_StopAC)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_2"), 1)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, PTR("SE_FAIRY_DASH_ON"), PTR("SFX_BTL_CLAUD_HIDE2"))
    IF_BITS_SET(LW(9), 2)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), 0)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Speed Up: Mario Fast, 2 turns"))
    ELSE
        SET_VALUE(LW(12), PTR(&sWeaponSpeedShort))
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Speed Up: Mario Fast, 1 turn"))
    END_IF
    CALL(btlevtcmd_CheckStatus, LW(3), STATUS_FAST, LW(6))
    IF_INT_EQUAL(LW(6), 1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Speed Up: Mario is Fast now"))
    ELSE
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Speed Up: Mario NOT Fast"))
    END_IF
    WAIT_FRAMES(30)
    DASH_END()
EVT_END()

static BattleWeapon sWeaponMachSlow; /* (defined below: the same hit with Slow, for a good command) */

/* Mach Dash (Ultra): he revs up (hold the stick back, let go on the mark: ac_stick_keep_left) and tears through
 * every foe in one pass; a good command slows them. */
static EVT_BEGIN(sDashMachEvt)
    DASH_BEGIN(CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Mach Dash: start"))
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcSetParamAll, 4, 40, 0, 0, 0, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 3, 1, 0)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_GetResultAC, LW(9))
    CALL(btlevtcmd_StopAC)
    IF_BITS_SET(LW(9), 2)
        SET_VALUE(LW(12), PTR(&sWeaponMachSlow))
    END_IF
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_TILT_FWD)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, PTR("SE_FAIRY_DASH_RUN"), PTR("SFX_BTL_YOSHI_ATTACK1"))
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    LABEL(10)
    IF_INT_EQUAL(LW(3), -1)
        GOTO(90)
    END_IF
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    DASH_ZIP(12.0f)
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 1)
        IF_BITS_SET(LW(9), 2)
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
            CALL(btlevtcmd_AudienceDeclareACResult, LW(12), 0)
        ELSE
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
            CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        END_IF
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Mach Dash: hit"))
    ELSE
        DASH_AVOID()
    END_IF
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    GOTO(10)
    LABEL(90)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    DASH_HOME()
    DASH_END()
EVT_END()

#define FOE_SINGLE                                                                                                  \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE | TARGET_CLASS_NO_SELF | \
     TARGET_CLASS_SINGLE)
#define FOE_ALL                                                                                                     \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE | TARGET_CLASS_NO_SELF | \
     TARGET_CLASS_MULTIPLE)
#define BUFFS (SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE)
#define WEAPON_COMMON                                                                                     \
    .baseAccuracy = 100, .reserved_14 = 1.0f, .stylishCommandMultiplier = 1, .reserved_19 = 1,            \
    .bingoSlotChance = 100, .reserved_1B = 50, .element = ELEMENT_NORMAL, .acLevel = 3, .reserved_6F = 2, \
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT

static BattleWeapon sWeaponBonk = {
    WEAPON_COMMON,
    .name = "pixl_dashell_bonk",
    .icon = 344,
    .description = "pixl_dashell_bonk_desc",
    .baseFpCost = 0,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv,
    .hpDamageWork = {1, 1, 1, 2, 2, 2, 0, 0},
    .targetClassFlags = FOE_SINGLE,
    .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_FRONTMOST | TARGET_PROP_START_OPPOSING_SIDE,
    .acHelpMsg = "pixl_ac_press",
    .special = BUFFS | SPECIAL_DIMINISHING_BY_HIT | SPECIAL_USABLE_IF_CONFUSED | SPECIAL_UNGUARDABLE,
    .attackEvtScript = sDashBonkEvt,
    .stageEffectRates = {0, 10, 10, 100, 10, 10, 5, 5, 5, 5, 0, 0},
};

static BattleWeapon sWeaponRush = {
    WEAPON_COMMON,
    .name = "pixl_dashell_rush",
    .icon = 344,
    .description = "pixl_dashell_rush_desc",
    .baseFpCost = 3,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv,
    .hpDamageWork = {1, 1, 1, 1, 1, 1, 0, 0},
    .targetClassFlags = FOE_ALL,
    .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_START_OPPOSING_SIDE,
    .acHelpMsg = "pixl_ac_press",
    .special = BUFFS,
    .attackEvtScript = sDashRushEvt,
    .stageEffectRates = {0, 10, 10, 100, 10, 10, 5, 5, 5, 5, 0, 0},
};

#define SPEED_WEAPON(turns)                                                                                    \
    {                                                                                                           \
        WEAPON_COMMON, .name = "pixl_dashell_speed", .icon = 344, .description = "pixl_dashell_speed_desc",     \
        .baseFpCost = 4,                                                                                        \
        .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT |                      \
                            TARGET_CLASS_NO_OPPOSING_ALLIANCE | TARGET_CLASS_NO_SELF | TARGET_CLASS_ONLY_MARIO | \
                            TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE,                                      \
        .targetPropertyFlags = TARGET_PROP_START_OWN_SIDE, .acHelpMsg = "pixl_ac_buttons",                    \
        .counterResistFlags = COUNTER_RESIST_ALL, .fastChance = 100, .fastTime = turns,                         \
        .special = SPECIAL_UNGUARDABLE, /* (on Mario: never guarded, as the partners' moves) */                 \
        .attackEvtScript = sDashSpeedEvt, .stageEffectRates = {0, 0, 0, 100, 0, 0, 5, 0, 0, 0, 0, 0},          \
    }
static BattleWeapon sWeaponSpeed = SPEED_WEAPON(2);
static BattleWeapon sWeaponSpeedShort = SPEED_WEAPON(1);

#define MACH_WEAPON(slow)                                                                                        \
    {                                                                                                             \
        WEAPON_COMMON, .name = "pixl_dashell_mach", .icon = 344, .description = "pixl_dashell_mach_desc",         \
        .baseFpCost = 6, .hpDamageFn = weaponGetPowerFromPartyAttackLv, .hpDamageWork = {3, 3, 3, 3, 3, 3, 0, 0}, \
        .targetClassFlags = FOE_ALL, .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_START_OPPOSING_SIDE, \
        .acHelpMsg = "pixl_ac_left_lights", .special = BUFFS, .slowChance = (slow) ? 100 : 0, .slowTime = (slow) ? 2 : 0,  \
        .attackEvtScript = sDashMachEvt, .stageEffectRates = {0, 10, 10, 100, 10, 10, 5, 5, 5, 5, 0, 0},         \
    }
static BattleWeapon sWeaponMach = MACH_WEAPON(0);
static BattleWeapon sWeaponMachSlow = MACH_WEAPON(1);

static const PixlAnimMap kAnims[] = {
    {"S", "S_1", PIXL_FX_BOB},    {"W", "W_1", 0},            {"R", "R_1", 0},
    {"T", "T_1", 0},              {"N", "N_1", PIXL_FX_SWAY}, {"D", "O_2", PIXL_FX_FLINCH},
    {"X", "O_2", PIXL_FX_WOBBLE}, {"K", "O_2", PIXL_FX_KO},   {"O", "O_1", 0},
    {"A", "A_1", 0},              {"Y", "A_1", 0},            {"J", "R_1", PIXL_FX_STRETCH},
};

static void dashellInit(void) {
    pixlMsg("pixl_dashell_tattle", "That's Dashell.<wait 150> With him around, you\nrun super fast!<k><p>Take a "
                                   "running jump from the right\nedge and you'll clear gaps you\nnever could.<k>"
                                   "<p>In battle he's all speed: lots\nof quick hits.<k>");
}

const PixlDef gPixl_dashell = {
    .which = PIXL_DASHELL,
    .name = "dashell",
    .fieldMode = PIXL_FIELD_RIDE,
    .fieldStart = dashellStart,
    .fieldFrame = dashellFrame,
    .fieldEnd = dashellEnd,
    .fieldPassive = dashellPassive,
    .stateWhileUsing = 0, /* PIXL_STATE_FAST only while at dash speed (dashellFrame) */
    .gates = kGates,
    .gateCount = sizeof(kGates) / sizeof(kGates[0]),
    .moves =
        {
            {"pixl_dashell_bonk", "Dash Bonk", "Zip through the front enemy and back again.", &sWeaponBonk},
            {"pixl_dashell_rush", "Afterimage Rush", "Zig-zag through the enemies, hitting again and again.",
             &sWeaponRush},
            {"pixl_dashell_speed", "Speed Up", "Make Mario fast: he can act twice a turn for a while.",
             &sWeaponSpeed},
            {"pixl_dashell_mach", "Mach Dash", "Tear through every enemy at once. Slows them on a good command.",
             &sWeaponMach},
        },
    .anims = kAnims,
    .animCount = sizeof(kAnims) / sizeof(kAnims[0]),
    .helpEn = "Dashell: a Pixl that makes you run really fast.",
    .fieldHelpEn = "Dash at full speed; a dash jump clears some wide gaps.",
    .init = dashellInit,
    /* players 3 and 4: a ride carries Mario (PIXL_FIELD_RIDE): from a companion, the baton's trade of places */
    .companionOk = 0,
};
