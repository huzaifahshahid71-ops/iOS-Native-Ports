/* Carrie, a full partner of its own (Pixls v2: the framework in
 * port/include/port/pixl.h).
 * Owned by its Pixl writer: only this file, port/assets/lang/<code>/pixl-carrie.txt and its rows change for it.
 *
 * In Super Paper Mario Mario rides her: she becomes a flat board under his feet and hovers him over spikes and
 * water. Here she wears Yoshi's place (PIXL_FIELD_RIDE): Yoshi's ride logic mounts Mario (so his story rides and
 * flutter gaps stay passable), and on top, each frame (the framework's post-hook right after yoshi_use):
 * - her look: A_1 (she unfolds into the board) once as Mario gets on, A_2 under him while ridden, A_3 (she folds
 *   back) as he gets off; Mario keeps his own stand and jump poses (never Yoshi's M_Y_*), his feet on her top;
 * - a calm glide: Yoshi's ride speeds x CARRIE_SPEED (the stick reads Mario's base speeds: L_getStick);
 * - hazards (PixlDef.marioAttr): spiked floors and deep water are floors she hovers him over unhurt, onto them only
 *   from at most CARRY_DROP below the last safe floor (Lakilester's rule, pm64_field_pc.c: never a floor Mario
 *   can't leave); not in the boat rooms, the floor-panel puzzle or Hooktail's spike escape;
 * - her own gates (PIXL_GATE_HAZARD): ? blocks floating out over the water, hit by Mario's jump from her back.
 * Battle: Carrie Rush, Hover Stomp, Glide Sweep (Super), Same Wavelength (Ultra): her own scripts and anims. */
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
#include "battle/battle_weapon_power.h"
#include "battle/ac/ac_timing_a.h"
#include "driver/hitdrv.h"
#include "evt/evt_audience.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"

/* ---------------------------------------------------------------- the field */

#define CARRIE_SPEED 0.85f /* times Yoshi's ride speeds: a glide, slower than Yoshi (Dashell is the fast one) */
#define CARRY_DROP 40.0f   /* onto spikes or water only from at most this below the last safe floor (Mario's jump) */
#define HOVER_MODEL 3.0f   /* she floats this far over the floor, in model units (the field draws at scale 2: 6) */
#define HAZARD_ATTR (HIT_ATTR_SPIKES | HIT_ATTR_DEEP_WATER)
#define HEAD_UP 37.0f /* Mario's height (wPlayerCollisionBox.y): his head, for the ? blocks over the water */

static struct {
    int saved;
    float walk, dash; /* Mario's own base speeds, put back at the end */
    int carried;      /* over a hazard floor now */
    char safeMap[16];
    float safeY; /* the last safe floor he stood on (this room) */
    unsigned logged;
} sC;

static int riding(const MarioWork* m) {
    return m != NULL && m->currMotionId == MARIO_MOTION_YOSHI;
}

/* rooms where her hover is off: Pirate's Grotto (Boat Mode's water), the X-Naut floor-panel puzzle (its tiles are
 * spike-tagged and the puzzle counts Mario's and Yoshi's steps), Hooktail Castle's scripted spike escape */
static int hoverOff(void) {
    const char* m = gp->currentMapName;
    return !strncmp(m, "dou_", 4) || !strncmp(m, "aji_", 4) || !strcmp(m, "gon_07");
}

/* her ride height (Mario's feet over the floor), per play-as pick's own stand: by eye, to tune from side shots */
static float seat(void) {
    switch (portPlayAs()) {
    case PORT_PLAY_AS_BOWSER:
        return 14.0f;
    case PORT_PLAY_AS_PEACH:
        return 13.0f;
    default:
        return 12.0f;
    }
}

static int carries(const MarioWork* m) {
    return riding(m) && !hoverOff() &&
           (sC.carried || (!strcmp(sC.safeMap, gp->currentMapName) && sC.safeY - m->position.y <= CARRY_DROP));
}

/* the framework's hit-attribute hook (where portPm64MarioAttr runs) while she's out: ridden, spikes and deep
 * water are floors (lava stays lava: SPM's Carrie is spikes and water) */
static int carrieMarioAttr(int attr, const char* hitName) {
    MarioWork* m = marioGetPtr();
    if (!(attr & HAZARD_ATTR) || !carries(m)) {
        return attr;
    }
    if (gp->retraceCount - sC.logged > 60) {
        pixlLog(PIXL_CARRIE, "over %s, unhurt (%s in %s)", (attr & HIT_ATTR_SPIKES) ? "spikes" : "water",
                hitName != NULL ? hitName : "?", gp->currentMapName);
        sC.logged = gp->retraceCount;
    }
    return attr & ~HAZARD_ATTR;
}

/* Mario's own pose for one Yoshi's ride asks for: standing on her, or his jump in the air */
static void ownPose(MarioWork* m, int air) {
    const char* want = air ? "M_J_1B" : "M_S_1";
    if (m->animName != NULL && !strncmp(m->animName, "M_Y_", 4) && strcmp(m->animName, want)) {
        marioChgPose(want);
    }
}

static void lastSafe(const MarioWork* m) {
    if (m != NULL && m->hitobjStandOn != NULL &&
        !(hitGetAttr(m->hitobjStandOn) & (HAZARD_ATTR | HIT_ATTR_DAMAGE_LIQUID))) {
        snprintf(sC.safeMap, sizeof(sC.safeMap), "%s", gp->currentMapName);
        sC.safeY = m->position.y;
    }
}

static int sRideSfx; /* her ride hum (pixlSfx), 0 none */

static int carrieStart(PixlField* f) {
    MarioWork* m = f->mario;
    if (m == NULL) {
        return 0;
    }
    if (!sC.saved) {
        sC.walk = m->baseWalkSpeed;
        sC.dash = m->baseDashSpeed;
        sC.saved = 1;
    }
    f->step = 0;
    pixlFieldAnim(f, "A_1", 0);
    pixlSfx(NULL, "SFX_PARTY_BATTLE_JUMP1");
    pixlSfxStop(sRideSfx);
    sRideSfx = pixlSfx("SFX_F_NORIMONO_MOVE1", NULL); /* (SPM's ride hum: a loop while he rides, off at the end) */
    pixlLog(PIXL_CARRIE, "Mario on board at %.0f %.0f %.0f", m->position.x, m->position.y, m->position.z);
    return 1;
}

static void restore(MarioWork* m) {
    if (m != NULL && sC.saved) {
        m->baseWalkSpeed = sC.walk;
        m->baseDashSpeed = sC.dash;
        m->dispOfs2.y = 0.0f;
    }
    sC.saved = 0;
}

static int carrieFrame(PixlField* f) {
    MarioWork* m = f->mario;
    PartyEntry* p = f->party;
    int air;
    int now;
    s32 attr;
    float at[3];
    if (m == NULL || p == NULL) {
        return PIXL_DONE;
    }
    if (!riding(m)) {
        /* off: she folds back (A_3), then follows again */
        if (f->step != 2) {
            f->step = 2;
            restore(m);
            pixlStateSet(PIXL_STATE_RIDE, 0);
            pixlFieldAnim(f, "A_3", 0);
            pixlFieldFxSet(f, 0, 0, 0, 1, 1, 1, 0, 0, 0);
            pixlLog(PIXL_CARRIE, "Mario off at %.0f %.0f %.0f", m->position.x, m->position.y, m->position.z);
        }
        return pixlFieldAnimDone(f) ? PIXL_DONE : PIXL_RUN;
    }
    if (f->step == 0 && pixlFieldAnimDone(f)) {
        f->step = 1;
        pixlFieldAnim(f, "A_2", 1);
    }
    pixlStateSet(PIXL_STATE_RIDE, 1);
    if (sC.saved) {
        m->baseWalkSpeed = sC.walk * CARRIE_SPEED;
        m->baseDashSpeed = sC.dash * CARRIE_SPEED;
    }
    /* Mario stands on her: his own poses, his feet on her top, no ride tilt; she hovers a little */
    air = !(p->flags & PARTY_FLAG_IS_GROUNDED);
    ownPose(m, air);
    m->mot.yoshi.rotZ = 0.0f;
    m->dispOfs2.y = seat();
    pixlFieldFxSet(f, 0, 0, 0, 1, 1, 1, 0, HOVER_MODEL, 0);
    /* hazards: carried over them, and the last safe floor */
    attr = m->hitobjStandOn != NULL ? hitGetAttr(m->hitobjStandOn) : 0;
    now = m->hitobjStandOn != NULL && (attr & HAZARD_ATTR) && carries(m);
    if (now != sC.carried) {
        pixlLog(PIXL_CARRIE, "%s at %.0f %.0f %.0f", now ? "hovering over a hazard" : "back over a floor",
                m->position.x, m->position.y, m->position.z);
    }
    sC.carried = now;
    lastSafe(m);
    /* her gates: a thorn bed crossed under her (feet), a ? block over the water hit by his jump from her (head) */
    at[0] = m->position.x;
    at[1] = m->position.y;
    at[2] = m->position.z;
    if (!air) {
        if (pixlGateHit(PIXL_GATE_HAZARD, at, 12.0f) > 0) {
            pixlLog(PIXL_CARRIE, "gate solved riding at %.0f %.0f %.0f (%s)", at[0], at[1], at[2], gp->currentMapName);
        }
    } else {
        at[1] += seat() + HEAD_UP;
        if (pixlGateHit(PIXL_GATE_HAZARD, at, 12.0f) > 0) {
            pixlSfx(NULL, "SFX_MOBJ_BLOCK_HIT1");
            pixlLog(PIXL_CARRIE, "gate solved by a jump from her at %.0f %.0f %.0f (%s)", at[0], at[1], at[2],
                    gp->currentMapName);
        }
    }
    return PIXL_RUN;
}

static void carrieEnd(PixlField* f) {
    pixlSfxStop(sRideSfx);
    sRideSfx = 0;
    restore(f->mario);
    pixlStateSet(PIXL_STATE_RIDE, 0);
    pixlFieldAnim(f, NULL, 0);
    pixlFieldFxSet(f, 0, 0, 0, 1, 1, 1, 0, 0, 0);
    sC.carried = 0;
}

/* following: the last safe floor keeps up (her S_1/W_1/R_1 come from the anim map) */
static void carriePassive(PixlField* f) {
    if (!riding(f->mario)) {
        lastSafe(f->mario);
    }
}

/* ---------------------------------------------------------------- gates (carrie.md section 4)
 * Water: SPM's ? block floating 40 over the water, at least 90 from every shore; Mario jumps into it from her back.
 * Thorn beds (win_01, usu_01) wait for dumps. Story window: from Yoshi's place (the hatch, GSW(0) 138);
 * scale 5 = a 25-unit block (2 x 2.5 x 5). */
#define WATER_BLOCK(mapName, b, x, y, z, rew)                                                                     \
    {mapName, b, PIXL_GATE_HAZARD, 0, 0, x, y, z, 20.0f, 30.0f, 0.0f, 5.0f, "MOBJ_hatena_block", "S_1", "A_1", 1, \
     rew, 138, -1, NULL}

static const PixlGate kGates[] = {
    /* Petal Meadows' stream (water -25, x -75..45): north of the bridge (z -20..40, its deck at 8), where -21 15 0
       stood in Mario's way across it */
    WATER_BLOCK("hei_01", 0, -15.0f, 15.0f, -90.0f, ITEM_SUPER_SHROOM),
    WATER_BLOCK("nok_00", 1, 0.0f, 26.0f, -60.0f, -10),                /* Petalburg's river (place from the dump) */
    WATER_BLOCK("gor_00", 2, -1.0f, 30.0f, 380.0f, ITEM_COURAGE_SHELL),   /* Rogueport harbour, by the piers */
    WATER_BLOCK("tik_02", 3, 150.0f, 20.0f, 0.0f, ITEM_FIRE_FLOWER),    /* the sewers' water */
    WATER_BLOCK("pik_01", 4, -162.0f, 50.0f, 165.0f, ITEM_LIFE_SHROOM), /* Poshley Heights' pond */
    WATER_BLOCK("muj_04", 5, 0.0f, 40.0f, -100.0f, -20),               /* Keelhaul Key's water */
};

/* ---------------------------------------------------------------- battle */

/* the move's end, every script: her own anims back, the camera home, her turn over */
#define CARRIE_END()                                       \
    LABEL(99)                                              \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)                 \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)           \
    CALL(evt_btl_camera_set_mode, 0, 0)                    \
    CALL(evt_audience_ap_recovery)                         \
    CALL(btlevtcmd_InviteApInfoReport)                     \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)      \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)          \
    RETURN

/* the start, every script: target, cost, declare (LW(3)/LW(4) the target, LW(12) the weapon) */
#define CARRIE_BEGIN(declare)                                     \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                  \
    IF_INT_EQUAL(LW(3), -1)                                       \
        GOTO(99)                                                  \
    END_IF                                                        \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12)) \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                     \
    declare                                                       \
    CALL(btlevtcmd_WaitGuardMove)                                 \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)           \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)

/* a missed hit's dodge (LW(5) the pre-check's code) */
#define CARRIE_AVOID()                              \
    IF_INT_EQUAL(LW(5), 3)                          \
        CALL(btlevtcmd_StartAvoid, LW(3), 38)       \
    END_IF                                          \
    IF_INT_EQUAL(LW(5), 6)                          \
        CALL(btlevtcmd_StartAvoid, LW(3), 39)       \
    END_IF                                          \
    IF_INT_EQUAL(LW(5), 2)                          \
        CALL(btlevtcmd_StartAvoid, LW(3), 40)       \
    END_IF

/* walk home (her run) */
#define CARRIE_HOME()                                                                          \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)                                            \
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))                             \
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))                                   \
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))         \
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))                                 \
    CALL(btlevtcmd_GetMoveFrame, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, LW(14))                \
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(14), -1, 0)

/* the timed A press at the hit (ac_timing_a, set up and started before): LW(6) its result */
#define CARRIE_TIMING()                                       \
    CALL(pixlBtlAcPress, BTL_UNIT_SELF)                       \
    CALL(btlevtcmd_ResultAC)                                  \
    CALL(btlevtcmd_GetResultAC, LW(6))

/* Carrie Rush: she runs in, unfolds into her board at the foe and slides through it (spikes don't hurt her). */
static EVT_BEGIN(sCarrieRushEvt)
    CARRIE_BEGIN(CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4)))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Carrie Rush: start"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL(btlevtcmd_GetTakeoffPosition, BTL_UNIT_SELF, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(0), LW(2), 1, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(btlevtcmd_GetMoveFrame, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, LW(14))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(14), -1, 0)
    CALL(btlevtcmd_StartAC, 1)
    /* she becomes the board and slides into it */
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_TILT_FWD)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, PTR("SE_FAIRY_MOVE_ON"), PTR("SFX_PARTY_BATTLE_JUMP1"))
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, EVT_NULLPTR, LW(1), EVT_NULLPTR)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL(btlevtcmd_GetMoveFrame, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, LW(14))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(14), -1, 0)
    IF_INT_NOT_EQUAL(LW(5), 1)
        CALL(btlevtcmd_StopAC)
        CARRIE_AVOID()
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Carrie Rush: missed"))
        GOTO(90)
    END_IF
    CARRIE_TIMING()
    IF_BITS_SET(LW(6), 2)
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Carrie Rush: hit, command nice"))
    ELSE
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Carrie Rush: hit"))
    END_IF
    LABEL(90)
    CALL(btlevtcmd_StopAC)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CARRIE_HOME()
    CARRIE_END()
EVT_END()

/* Hover Stomp: as the board she hops onto one foe and bounces; each landing a timed A press, 2/3/4 bounces by rank,
 * a miss ends them; spiked tops don't hurt her. */
static EVT_BEGIN(sCarrieStompEvt)
    CARRIE_BEGIN(CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4)))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Hover Stomp: start"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 300)
    /* (the first bounce's command set up while she unfolds: its setup frames are her A_1's, not a wait after) */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2"), 1)
    CALL(pixlBtlRank, LW(11))
    ADD(LW(11), 2)
    SET_VALUE(LW(10), 0)
    LABEL(10)
    IF_INT_GREATER_OR_EQUAL(LW(10), 1)
        CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
        CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
        CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
    END_IF
    CALL(btlevtcmd_StartAC, 1)
    IF_INT_GREATER_OR_EQUAL(LW(10), 1)
        CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_ALWAYS_HIT, LW(5))
    ELSE
        CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), 0, LW(5))
    END_IF
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_STRETCH)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 20, FLOAT(0.0f), FLOAT(0.69921875f))
    CALL(pixlBtlSfx, BTL_UNIT_SELF, PTR("SE_FAIRY_MOVE_JUMP"), PTR("SFX_PARTY_BATTLE_JUMP1"))
    CALL(btlevtcmd_MarioJumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 30, 0, 0)
    IF_INT_NOT_EQUAL(LW(5), 1)
        CALL(btlevtcmd_StopAC)
        CARRIE_AVOID()
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Hover Stomp: missed"))
        GOTO(90)
    END_IF
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SQUASH)
    CARRIE_TIMING()
    ADD(LW(10), 1)
    IF_BITS_CLEAR(LW(6), 2)
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Hover Stomp: hit, the bounces end"))
        GOTO(90)
    END_IF
    IF_INT_GREATER_OR_EQUAL(LW(10), LW(11))
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
    ELSE
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_AC_SUCCESS, LW(5))
    END_IF
    CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Hover Stomp: bounce"))
    IF_INT_LESS(LW(10), LW(11))
        CALL(btlevtcmd_StopAC)
        GOTO(10)
    END_IF
    LABEL(90)
    CALL(btlevtcmd_StopAC)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 20, FLOAT(0.0f), FLOAT(0.69921875f))
    CALL(btlevtcmd_MarioJumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 40, 0, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CARRIE_END()
EVT_END()

/* Glide Sweep (Super): she winds up (hold the stick back, let go on the mark: ac_stick_keep_left) and sweeps the
 * ground row front to back, spinning as the board. */
static EVT_BEGIN(sCarrieSweepEvt)
    CARRIE_BEGIN(CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Glide Sweep: start"))
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2"), 1)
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
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN_FAST)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, PTR("SE_FAIRY_MOVE_RUN"), PTR("SFX_BTL_YOSHI_ATTACK1"))
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    LABEL(10)
    IF_INT_EQUAL(LW(3), -1)
        GOTO(90)
    END_IF
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, EVT_NULLPTR, LW(1), EVT_NULLPTR)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(7.0f))
    CALL(btlevtcmd_GetMoveFrame, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, LW(14))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), LW(14), -1, 0)
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 1)
        IF_BITS_SET(LW(9), 2)
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
            CALL(btlevtcmd_AudienceDeclareACResult, LW(12), 0)
        ELSE
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
            CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        END_IF
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Glide Sweep: hit"))
    ELSE
        CARRIE_AVOID()
    END_IF
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    GOTO(10)
    LABEL(90)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CARRIE_HOME()
    CARRIE_END()
EVT_END()

static BattleWeapon sWeaponWaveShort; /* (defined below: the 1-turn twin a missed command uses) */

/* Same Wavelength (Ultra): the buttons shown, pressed in time ("on the same wavelength", ac_button_down): Mario and
 * Carrie Dodgy, 3 turns (1 on a miss). */
static EVT_BEGIN(sCarrieWaveEvt)
    CARRIE_BEGIN(CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4)))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Same Wavelength: start"))
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("T_1"), 1)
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
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_BOB)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, PTR("SE_FAIRY_MOVE_ON"), PTR("SFX_BTL_CLAUD_HIDE2"))
    IF_BITS_SET(LW(9), 2)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        /* (her own Dodgy set straight: a damage check on herself ran her damage event in place of this script, which
           ended here: no rating, no turn-back) */
        CALL(pixlBtlSelfStatus, BTL_UNIT_SELF, LW(12))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), 0)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Same Wavelength: both Dodgy, 3 turns"))
    ELSE
        SET_VALUE(LW(12), PTR(&sWeaponWaveShort))
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(pixlBtlSelfStatus, BTL_UNIT_SELF, LW(12))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Same Wavelength: both Dodgy, 1 turn"))
    END_IF
    WAIT_FRAMES(60)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CARRIE_END()
EVT_END()

#define FOE_SINGLE                                                                                             \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE | TARGET_CLASS_NO_SELF | \
     TARGET_CLASS_SINGLE)
#define FOE_ALL                                                                                                \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE | TARGET_CLASS_NO_SELF | \
     TARGET_CLASS_MULTIPLE)
#define BUFFS (SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE)
#define SPIKE_PROOF (COUNTER_RESIST_PREEMPTIVE_SPIKY | COUNTER_RESIST_FRONT_SPIKY | COUNTER_RESIST_TOP_SPIKY)
#define WEAPON_COMMON                                                                                          \
    .baseAccuracy = 100, .reserved_14 = 1.0f, .stylishCommandMultiplier = 1, .reserved_19 = 1,                 \
    .bingoSlotChance = 100, .reserved_1B = 50, .element = ELEMENT_NORMAL, .acLevel = 3, .reserved_6F = 2,      \
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT

static BattleWeapon sWeaponRush = {
    WEAPON_COMMON,
    .name = "pixl_carrie_rush",
    .icon = 344,
    .description = "pixl_carrie_rush_desc",
    .baseFpCost = 0,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv,
    .hpDamageWork = {2, 3, 3, 4, 4, 5, 0, 0},
    .targetClassFlags = FOE_SINGLE,
    .targetPropertyFlags =
        TARGET_PROP_NO_FLOATING | TARGET_PROP_NO_CEILING | TARGET_PROP_FRONTMOST | TARGET_PROP_START_OPPOSING_SIDE,
    .acHelpMsg = "pixl_ac_press",
    .special = BUFFS | SPECIAL_SHATTERS_FREEZE | SPECIAL_USABLE_IF_CONFUSED | SPECIAL_UNGUARDABLE,
    .counterResistFlags = SPIKE_PROOF,
    .attackEvtScript = sCarrieRushEvt,
    .stageEffectRates = {0, 10, 10, 100, 10, 10, 5, 5, 5, 5, 0, 0},
};

static BattleWeapon sWeaponStomp = {
    WEAPON_COMMON,
    .name = "pixl_carrie_stomp",
    .icon = 344,
    .description = "pixl_carrie_stomp_desc",
    .baseFpCost = 3,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv,
    .hpDamageWork = {1, 1, 1, 1, 1, 1, 0, 0},
    .targetClassFlags = FOE_SINGLE,
    .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_START_OPPOSING_SIDE,
    .acHelpMsg = "pixl_ac_press",
    .special = BUFFS | SPECIAL_DIMINISHING_BY_HIT | SPECIAL_FLIPS_SHELLED | SPECIAL_GROUNDS_WINGED |
               SPECIAL_SHATTERS_FREEZE,
    .counterResistFlags = SPIKE_PROOF,
    .attackEvtScript = sCarrieStompEvt,
    .stageEffectRates = {0, 10, 10, 100, 10, 10, 5, 5, 5, 5, 0, 0},
};

static BattleWeapon sWeaponSweep = {
    WEAPON_COMMON,
    .name = "pixl_carrie_sweep",
    .icon = 344,
    .description = "pixl_carrie_sweep_desc",
    .baseFpCost = 5,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv,
    .hpDamageWork = {2, 3, 2, 3, 3, 4, 0, 0},
    .targetClassFlags = FOE_ALL,
    .targetPropertyFlags = TARGET_PROP_NO_FLOATING | TARGET_PROP_NO_CEILING | TARGET_PROP_START_OPPOSING_SIDE,
    .acHelpMsg = "pixl_ac_left_lights",
    .special = BUFFS | SPECIAL_SHATTERS_FREEZE,
    .counterResistFlags = SPIKE_PROOF,
    .attackEvtScript = sCarrieSweepEvt,
    .stageEffectRates = {0, 10, 10, 100, 10, 10, 5, 5, 5, 5, 0, 0},
};

#define WAVE_WEAPON(turns)                                                                                      \
    {                                                                                                            \
        WEAPON_COMMON, .name = "pixl_carrie_wave", .icon = 344, .description = "pixl_carrie_wave_desc",          \
        .baseFpCost = 6,                                                                                         \
        .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT |                       \
                            TARGET_CLASS_NO_OPPOSING_ALLIANCE | TARGET_CLASS_NO_SELF | TARGET_CLASS_ONLY_MARIO | \
                            TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE,                                       \
        .targetPropertyFlags = TARGET_PROP_START_OWN_SIDE, .acHelpMsg = "pixl_ac_buttons",                     \
        .counterResistFlags = COUNTER_RESIST_ALL, .dodgyChance = 100, .dodgyTime = turns,                        \
        .special = SPECIAL_UNGUARDABLE, /* (on Mario: never guarded, as the partners' moves) */                  \
        .attackEvtScript = sCarrieWaveEvt, .stageEffectRates = {0, 0, 0, 100, 0, 0, 5, 0, 0, 0, 0, 0},          \
    }

static BattleWeapon sWeaponWave = WAVE_WEAPON(3);
static BattleWeapon sWeaponWaveShort = WAVE_WEAPON(1);

/* her own anims for the host's kinds (field and battle): idle floats, hurt shakes */
static const PixlAnimMap kAnims[] = {
    {"S", "S_1", PIXL_FX_BOB},    {"W", "W_1", 0},            {"R", "R_1", 0},
    {"T", "T_1", 0},              {"N", "N_1", PIXL_FX_SWAY}, {"D", "O_2", PIXL_FX_FLINCH},
    {"X", "O_2", PIXL_FX_WOBBLE}, {"K", "O_2", PIXL_FX_KO},   {"O", "O_1", 0},
    {"A", "A_2", 0},              {"Y", "A_2", 0},            {"J", "S_1", PIXL_FX_STRETCH},
};

static void carrieInit(void) {
    pixlMsg("pixl_carrie_tattle", "That's Carrie, a Pixl you can ride.<wait 150> She\nhovers over spikes and water"
                                  "\nlike they're nothing!<k><p>In battle she glides right over\nspiky enemies "
                                  "without a scratch.<k>");
}

const PixlDef gPixl_carrie = {
    .which = PIXL_CARRIE,
    .name = "carrie",
    .fieldMode = PIXL_FIELD_RIDE,
    .fieldStart = carrieStart,
    .fieldFrame = carrieFrame,
    .fieldEnd = carrieEnd,
    .fieldPassive = carriePassive,
    .stateWhileUsing = PIXL_STATE_RIDE,
    .gates = kGates,
    .gateCount = sizeof(kGates) / sizeof(kGates[0]),
    .moves =
        {
            {"pixl_carrie_rush", "Carrie Rush", "Glide into the front enemy. Spikes don't hurt her.", &sWeaponRush},
            {"pixl_carrie_stomp", "Hover Stomp", "Bounce on one enemy, even a spiky one, again and again.",
             &sWeaponStomp},
            {"pixl_carrie_sweep", "Glide Sweep", "Sweep every enemy on the ground with a spinning glide.",
             &sWeaponSweep},
            {"pixl_carrie_wave", "Same Wavelength", "Get in sync: you and Carrie dodge attacks for a while.",
             &sWeaponWave},
        },
    .anims = kAnims,
    .animCount = sizeof(kAnims) / sizeof(kAnims[0]),
    .helpEn = "Carrie: a Pixl you ride. Glides over spikes and water.",
    .fieldHelpEn = "Hop on Carrie to hover over spikes and water.",
    .init = carrieInit,
    .marioAttr = carrieMarioAttr, /* (a new PixlDef field) */
    /* players 3 and 4: a ride carries Mario (PIXL_FIELD_RIDE): from a companion, the baton's trade of places */
    .companionOk = 0,
};
