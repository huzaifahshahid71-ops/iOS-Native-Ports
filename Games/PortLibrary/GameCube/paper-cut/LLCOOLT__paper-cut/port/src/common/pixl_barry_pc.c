/* Barry, a full partner of its own (Pixls v2: the framework in
 * port/include/port/pixl.h). Owned by its Pixl writer: only this file,
 * port/assets/lang/<code>/pixl-barry.txt and its rows change for it.
 *
 * Barry is the barrier Pixl (Super Paper Mario): on the partner button his spikes ring Mario for a moment
 * (EFF_counter, his own effect); foes that touch the ring are struck first (PIXL_STATE_GUARD, the framework's),
 * shots shatter on it, and the burst does the part of Koops' job that is right next to Mario (pixlEmitShellHit) and
 * breaks his own traps (PIXL_GATE_GUARD). In battle he is spiky: TTYD's own spiky counter on his part (foes that
 * jump on or bump into him are hurt), and on Mario while Barrier holds.
 *
 * Framework calls used that were added to the Pixl framework: PixlDef.guardWeapon,
 * PixlDef.btlEnemyAttack, pixlMarioSpeed. */
#include <math.h>
#include <stddef.h>
#include <string.h>
#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/npcdrv.h"
#include "evt/evt_audience.h"
#include "evt/evt_cmd.h"
#include "evt/evt_snd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "party.h"
#include "port/pixl.h"
#include "version.h"

/* (being added to pixl.h; the same prototype until then) */
void pixlMarioSpeed(float k);

#define BARRY_GUARD 72      /* frames the ring holds */
#define BARRY_COOL 30       /* frames before the next press */
#define BARRY_FLY_BACK 10   /* frames from Mario's chest back to his place when the guard ends */
#define BARRY_BACK 28.0f    /* his place's distance from Mario (as he stood before the guard) */
#define BARRY_ARC 14.0f     /* how high the fly-back arcs over Mario's front */
#define BARRY_BURST_R 48.0f /* the burst's reach around Mario (Koops' switches beside him) */
#define BARRY_GATE_R 56.0f
#define BARRY_SHOT_R 30.0f  /* a field shot this close to Mario shatters */
#define BARRY_RING_UP 22.0f /* the ring's height on Mario */
/* guarding he is the barrier: grown round Mario, his middle on Mario's, just in front of him so Mario stands inside the
   spikes (not a ball floating over his head) and Barry's face shows on him. Super Paper Mario's Barry
   has no body fill (FRY_count: eight spike triangles, eyes and a mouth; his texture's middle is clear): behind Mario
   only the spikes showed, his face hidden by Mario ("Does Barry's face show?"). He is drawn at the party's 2x (14 high = 28): 1.8 = 50,
   Mario (about 40) inside. The look's scale pivots on his feet, so his middle (the partner's, 21 high: 10.5) is held
   down by BARRY_MID * (1 - scale); at 3.0 with no hold his middle sat 40 over Mario's head (r6 frames). No spin: a
   paper model edge-on drew a line for half the guard; he breathes instead. */
#define BARRY_WRAP 1.8f
#define BARRY_MID 10.5f
#define BARRY_FRONT 4.0f
/* his face lands on Mario's chest, not over Mario's own face (r9fix frames: at Mario's middle his eyes sat on Mario's
   like goggles); model units (drawn at the party's 2x), eased in as he grows */
#define BARRY_FACE_DOWN 6.0f
#define BARRY_RING_SCALE 2.2f /* EFF_counter round Mario: wide enough to read past his body */

static BattleWeapon sWeaponRush, sWeaponBarrier, sWeaponSpray, sWeaponCounter;
static BattleWeapon sWeaponBarrierLong, sWeaponBarrierU, sWeaponBarrierULong, sWeaponCounter2, sWeaponFirst;

/* ------------------------------------------------------------------------------------------------ animations */

static const PixlAnimMap kAnims[] = {
    {"PNK_K_1", "A_1", PIXL_FX_SPIN}, /* Koops' shell poses: never his shell; Barry spins his spikes */
    {"PNK_K_2", "A_1", PIXL_FX_SPIN},
    {"S", "S_1", PIXL_FX_BOB},
    {"W", "W_1", 0},
    {"F", "W_1", 0},
    {"J", "W_1", PIXL_FX_STRETCH},
    {"R", "R_1", 0},
    {"T", "T_1", 0},
    {"D", "O_2", PIXL_FX_FLINCH},
    {"A", "A_1", 0},
    {"K", "A_1", PIXL_FX_SPIN},
    {"N", "N_1", PIXL_FX_SWAY},
    {"Y", "O_1", 0}, /* appeal, victory */
    {"O", "O_2", 0},
};

/* ------------------------------------------------------------------------------------------------ his own gates */

/* Traps that guard a nook (block = 1 until solved): arrows across it (model NULL: the arrows are drawn by
 * barryPassive while Barry is out), or icicles over it (MOBJ_turara). The guard's burst next to it breaks it.
 * First-guess feet next to known item spots; a placement row confirms them (barry.md §3). Koops' place
 * opens at STORY_STG1_07_KOOPS_JOINS (33). */
static const PixlGate kGates[] = {
    {"gon_05", 0, PIXL_GATE_GUARD, 1, 0, -140.0f, 240.0f, -150.0f, 30.0f, 60.0f, 90.0f, 1.0f, NULL, NULL, NULL, 0,
     0x82 /* Shooting Star */, 33, -1, NULL},
    {"tik_04", 1, PIXL_GATE_GUARD, 1, 0, -330.0f, 25.0f, -100.0f, 30.0f, 60.0f, 0.0f, 1.0f, NULL, NULL, NULL, 0,
     0x10C /* Power Rush */, 33, -1, NULL},
    {"bom_03", 2, PIXL_GATE_GUARD, 1, 0, 100.0f, 5.0f, 120.0f, 30.0f, 70.0f, 0.0f, 1.2f, "MOBJ_turara", "S_1", NULL, 0,
     -20 /* 20 coins */, 33, -1, NULL},
    {"muj_01", 3, PIXL_GATE_GUARD, 1, 0, 420.0f, 0.0f, 100.0f, 30.0f, 60.0f, 270.0f, 1.0f, NULL, NULL, NULL, 0,
     0x96 /* Ultra Shroom */, 33, -1, NULL},
};

/* ------------------------------------------------------------------------------------------------ the field */

static int sCool;           /* frames until the next press */
static int sRing = -1;      /* the EFF_counter ring around Mario */
static int sArrow = -1;     /* an arrow trap's arrow in flight */
static int sArrowT;         /* its frame */
static float sArrowFrom[3], sArrowTo[3];

static void barryRingAt(const MarioWork* m, float out[3]) {
    out[0] = m->position.x;
    out[1] = m->position.y + BARRY_RING_UP;
    out[2] = m->position.z;
}

/* field shots (a foe's helper NPC: Dry Bones' bones, Bill Blasters' bullets, magic) shatter on the ring */
static void barryShatterShots(const MarioWork* m) {
    NpcWork* w = npcGetWorkPtr();
    const s32 want = NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY;
    int i;
    if (w == NULL || w->entries == NULL) {
        return;
    }
    for (i = 0; i < w->total; i++) {
        NpcEntry* n = &w->entries[i];
        float dx, dy, dz, at[3];
        if ((n->flags & want) != want || n->master == NULL || (n->flags & (NPC_FLAG_INTANGIBLE | NPC_FLAG_HIDDEN))) {
            continue;
        }
        dx = n->position.x - m->position.x;
        dy = n->position.y - m->position.y;
        dz = n->position.z - m->position.z;
        if (dx * dx + dz * dz > BARRY_SHOT_R * BARRY_SHOT_R || dy < -20.0f || dy > 60.0f) {
            continue;
        }
        n->flags |= NPC_FLAG_INTANGIBLE | NPC_FLAG_HIDDEN;
        at[0] = n->position.x;
        at[1] = n->position.y;
        at[2] = n->position.z;
        pixlFxModel("EFF_counter", "M_1", at, 0.6f, 0.0f);
        pixlSfxAt("SFX_F_COUNTER_REBOUND1", "SFX_BTL_GUARD1", at);
        pixlLog(PIXL_BARRY, "a shot shattered on the spikes (%s)", n->description);
    }
}

/* his middle held on Mario's as he grows (the look's scale pivots on his feet), his face eased down to Mario's chest */
static float wrapLift(float s) {
    return BARRY_MID * (1.0f - s) - BARRY_FACE_DOWN * (s - 1.0f) / (BARRY_WRAP - 1.0f);
}

static int barryStart(PixlField* f) {
    if (f->mario == NULL || f->party == NULL || sCool > 0) {
        return 0;
    }
    f->work[0] = f->party->position.x;
    f->work[1] = f->party->position.y;
    f->work[2] = f->party->position.z;
    /* his place beside Mario to fly back to (BARRY_BACK out, the way he stood from him) */
    {
        float dx = f->work[0] - f->mario->position.x, dz = f->work[2] - f->mario->position.z;
        const float d = sqrtf(dx * dx + dz * dz);
        if (d < 1.0f) {
            dx = -1.0f;
            dz = 0.0f;
        } else {
            dx /= d;
            dz /= d;
        }
        f->work[3] = dx * BARRY_BACK;
        f->work[4] = dz * BARRY_BACK;
    }
    f->step = 0;
    pixlFieldAnim(f, "R_1", 1);
    return 1;
}

static int barryFrame(PixlField* f) {
    struct PartyEntry* p = f->party;
    float ring[3];
    barryRingAt(f->mario, ring);
    if (f->step == 0) { /* 6 frames: he snaps onto Mario and grows round him */
        float k = (f->frame + 1) / 6.0f;
        float s;
        if (k > 1.0f) {
            k = 1.0f;
        }
        s = 1.0f + (BARRY_WRAP - 1.0f) * k;
        p->position.x = f->work[0] + (ring[0] - f->work[0]) * k;
        p->position.y = f->work[1] + (f->mario->position.y - f->work[1]) * k;
        p->position.z = f->work[2] + (ring[2] + BARRY_FRONT - f->work[2]) * k;
        pixlFieldFxSet(f, 0.0f, 0.0f, 0.0f, s, s, s, 0.0f, wrapLift(s), 0.0f);
        if (k >= 1.0f) {
            int host, gates;
            f->step = 1;
            f->iwork[0] = f->frame;
            pixlFieldAnim(f, "A_1", 1);
            pixlFxModel("EFF_counter", "M_1", ring, BARRY_RING_SCALE, 0.0f);
            sRing = pixlFxModel("EFF_counter", "M_2", ring, BARRY_RING_SCALE, 0.0f);
            pixlFxModelKeep(sRing); /* (his: held round Mario till the guard ends) */
            pixlSfxAt("SFX_F_COUNTER_TURN1", "SFX_BTL_GUARD1", ring);
            pixlMarioSpeed(0.5f);
            host = pixlEmitShellHit(ring, BARRY_BURST_R);
            if (pixlEmitShellReach()) { /* a spike flung out ahead, as far as the shell flies (whatever the ring
                                           struck: the floor's own parts answer there too) */
                host = 1;
                pixlLog(PIXL_BARRY, "a flung spike reached what Koops' shell would");
            }
            gates = pixlGateHit(PIXL_GATE_GUARD, ring, BARRY_GATE_R);
            pixlLog(PIXL_BARRY, "guard up at %.0f %.0f %.0f", ring[0], ring[1], ring[2]);
            pixlLog(PIXL_BARRY, "burst: %d host reactions, %d gates", host, gates);
        }
        return PIXL_RUN;
    }
    if (f->step == 2) {
        /* the guard down: BARRY_FLY_BACK frames from Mario's chest back to his place beside him, shrinking to his
           own size on a small arc up and over (he sat on Mario's face at his own size for half a
           second while the host walked back) */
        float k = (float)(f->frame - f->iwork[1]) / (float)BARRY_FLY_BACK;
        float s, e;
        if (k > 1.0f) {
            k = 1.0f;
        }
        e = k * k * (3.0f - 2.0f * k);
        s = BARRY_WRAP + (1.0f - BARRY_WRAP) * e;
        p->position.x = f->pos[0] + (f->mario->position.x + f->work[3] - f->pos[0]) * e;
        p->position.y = f->pos[1] + (f->mario->position.y - f->pos[1]) * e + BARRY_ARC * sinf(k * 3.14159265f);
        p->position.z = f->pos[2] + (f->mario->position.z + f->work[4] - f->pos[2]) * e;
        pixlFieldFxSet(f, 0.0f, 0.0f, 0.0f, s, s, s, 0.0f, wrapLift(s), 0.0f);
        return k >= 1.0f ? PIXL_DONE : PIXL_RUN;
    }
    /* the guard: he and the ring ride along with Mario; he breathes (his spikes in and out) */
    {
        const float s = BARRY_WRAP * (1.0f + 0.06f * sinf((float)(f->frame - f->iwork[0]) * 0.35f));
        pixlFieldFxSet(f, 0.0f, 0.0f, 0.0f, s, s, s, 0.0f, wrapLift(s), 0.0f);
    }
    p->position.x = ring[0];
    p->position.y = f->mario->position.y;
    p->position.z = ring[2] + BARRY_FRONT;
    if (sRing >= 0) {
        pixlFxModelMove(sRing, ring);
    }
    barryShatterShots(f->mario);
    if (f->frame - f->iwork[0] >= BARRY_GUARD) {
        pixlLog(PIXL_BARRY, "guard down");
        if (sRing >= 0) {
            pixlFxModelEnd(sRing);
            sRing = -1;
        }
        pixlFxModel("EFF_counter", "M_3", ring, BARRY_RING_SCALE, 0.0f);
        pixlMarioSpeed(1.0f);
        pixlFieldAnim(f, "R_1", 1);
        f->step = 2;
        f->iwork[1] = f->frame;
        f->pos[0] = p->position.x;
        f->pos[1] = p->position.y;
        f->pos[2] = p->position.z;
    }
    return PIXL_RUN;
}

static void barryEnd(PixlField* f) {
    float ring[3];
    if (sRing >= 0) {
        pixlFxModelEnd(sRing);
        sRing = -1;
    }
    if (f->mario != NULL && f->step == 1) {
        barryRingAt(f->mario, ring);
        pixlFxModel("EFF_counter", "M_3", ring, BARRY_RING_SCALE, 0.0f);
    }
    pixlMarioSpeed(1.0f);
    pixlFieldAnim(f, NULL, 0);
    pixlFieldFx(f, PIXL_FX_NONE);
    pixlFieldFxSet(f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f); /* his own size again */
    sCool = BARRY_COOL;
}

/* while he is out: the cooldown, and an arrow trap near Mario fires across its nook every 1.5 s */
static void barryPassive(PixlField* f) {
    const PixlGate* g;
    float at[3];
    if (sCool > 0) {
        sCool--;
    }
    if (sArrow >= 0) {
        float k = ++sArrowT / 30.0f;
        if (k >= 1.0f) {
            pixlFxModelEnd(sArrow);
            sArrow = -1;
        } else {
            at[0] = sArrowFrom[0] + (sArrowTo[0] - sArrowFrom[0]) * k;
            at[1] = sArrowFrom[1];
            at[2] = sArrowFrom[2] + (sArrowTo[2] - sArrowFrom[2]) * k;
            pixlFxModelMove(sArrow, at);
        }
        return;
    }
    if (f->mario == NULL || (f->frame % 90) != 0) {
        return;
    }
    at[0] = f->mario->position.x;
    at[1] = f->mario->position.y;
    at[2] = f->mario->position.z;
    g = pixlGateNear(PIXL_GATE_GUARD, at, 160.0f);
    if (g == NULL || g->model != NULL) {
        return; /* (icicles hang still) */
    }
    {
        float a = g->rotY * 3.14159265f / 180.0f, dx = sinf(a) * 60.0f, dz = -cosf(a) * 60.0f;
        sArrowFrom[0] = g->x - dx;
        sArrowFrom[1] = g->y + 25.0f;
        sArrowFrom[2] = g->z - dz;
        sArrowTo[0] = g->x + dx;
        sArrowTo[2] = g->z + dz;
        sArrowT = 0;
        sArrow = pixlFxModel("MOBJ_gw_ya", "S_1", sArrowFrom, 1.0f, g->rotY);
        pixlFxModelKeep(sArrow);
    }
}

/* ------------------------------------------------------------------------------------------------ battle */

#define BARRY_BEGIN(declare)                                                                                    \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                                                              \
    IF_INT_EQUAL(LW(3), -1)                                                                                   \
        GOTO(99)                                                                                              \
    END_IF                                                                                                    \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))                                            \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                                                                 \
    declare CALL(btlevtcmd_WaitGuardMove)                                                                     \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)                                                       \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
#define BARRY_ONE CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
#define BARRY_ALL CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
#define BARRY_END                                                                                              \
    LABEL(99)                                                                                                 \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)                                                              \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)                                                                    \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)                                                         \
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)                                                              \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                             \
    RETURN
#define BARRY_AC_TIMED                                                                                          \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
#define BARRY_AC_WINDOW                                                                                         \
    CALL(pixlBtlAcPress, BTL_UNIT_SELF)                                                                       \
    CALL(btlevtcmd_ResultAC)
/* hold A to wind him up, let go when the light comes on (the power-gauge command; Bobbery's Bomb's kind) */
#define BARRY_AC_HOLD_A                                                                                         \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    PIXL_AC_BOMB_GAUGE                                                                                        \
    CALL(btlevtcmd_AcSetParamAll, 2, LW(0), LW(1), 0, 100, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)             \
    CALL(btlevtcmd_AcSetFlag, 15)                                                                             \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 15, 1, 0)
/* press the buttons as they light (signal timing; Hold Fast's kind): AcGetOutputParam 0 how many */
#define BARRY_AC_SIGNAL                                                                                         \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcSetParamAll, 3, 0, 40, 1, 0, 1, 2, 0)                                                     \
    CALL(btlevtcmd_AcSetFlag, 8)                                                                              \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 18, 1, 0)

static EVT_BEGIN(sHitEvt)
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(6))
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
        SET_VALUE(LW(5), -1)
        RETURN
    END_IF
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        IF_INT_GREATER_OR_EQUAL(LW(6), 0)
            CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
        END_IF
    ELSE
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    END_IF
    RETURN
EVT_END()

/* the spike burst on unit LW(7): EFF_counter M_1 at its middle */
static EVT_BEGIN(sBurstOnEvt)
    CALL(btlevtcmd_GetPos, LW(7), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(7), LW(6))
    DIVIDE(LW(6), 2)
    ADD(LW(1), LW(6))
    CALL(pixlBtlFxModel, BTL_UNIT_SELF, PTR("EFF_counter"), PTR("M_1"), LW(0), LW(1), LW(2), FLOAT(1.0f))
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_BTL_GUARD1"))
    RETURN
EVT_END()

static EVT_BEGIN(sHomeEvt)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(PIXL_FLY_SPEED))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 1)
    RETURN
EVT_END()

/* Spike Rush: he rams the front foe, spikes out as he hits (press A then) */
static EVT_BEGIN(sRushEvt)
    BARRY_BEGIN(BARRY_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Spike Rush: start"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    BARRY_AC_TIMED
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_TILT_FWD)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetWidth, LW(3), LW(5))
    DIVIDE(LW(5), 2)
    ADD(LW(5), 6)
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), LW(5))
    CALL(btlevtcmd_GetHeight, LW(3), LW(5))
    DIVIDE(LW(5), 3)
    ADD(LW(1), LW(5))
    ADD(LW(2), 5)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(PIXL_FLY_SPEED))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 1)
    BARRY_AC_WINDOW
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN_FAST)
    SET_VALUE(LW(7), BTL_UNIT_SELF)
    CALL_CHILD(sBurstOnEvt)
    CALL_CHILD(sHitEvt)
    IF_INT_EQUAL(LW(5), -1)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    ELSE
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Spike Rush: hit"))
    END_IF
    CALL(btlevtcmd_StopAC)
    WAIT_FRAMES(20)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL_CHILD(sHomeEvt)
    BARRY_END
EVT_END()

static USER_FUNC(barryBarrierOn);

/* Barrier: he wraps Mario in his spikes (press A as he does): Mario takes less and, while it holds, foes that jump
   on or bump into him are hurt (TTYD's spiky counter on Mario's part: barryEnemyAttack) */
static EVT_BEGIN(sBarrierEvt)
    BARRY_BEGIN(BARRY_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Barrier: start"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_zoom, 0, 250)
    BARRY_AC_TIMED
    CALL(btlevtcmd_StartAC, 1)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(3), LW(5))
    ADD(LW(1), LW(5))
    ADD(LW(2), 5)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(PIXL_FLY_SPEED))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 1)
    BARRY_AC_WINDOW
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN_FAST)
    SET_VALUE(LW(7), LW(3))
    CALL_CHILD(sBurstOnEvt)
    /* the strength by rank, the turns by the command */
    CALL(pixlBtlRank, LW(8))
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_INT_EQUAL(LW(8), 2)
        SET_VALUE(LW(12), PTR(&sWeaponBarrierU))
        IF_BITS_SET(LW(0), 2)
            SET_VALUE(LW(12), PTR(&sWeaponBarrierULong))
        END_IF
    ELSE
        SET_VALUE(LW(12), PTR(&sWeaponBarrier))
        IF_BITS_SET(LW(0), 2)
            SET_VALUE(LW(12), PTR(&sWeaponBarrierLong))
        END_IF
    END_IF
    IF_BITS_SET(LW(0), 2)
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
        CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
        IF_INT_GREATER_OR_EQUAL(LW(6), 0)
            CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
        END_IF
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    CALL(barryBarrierOn)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Barrier: up on Mario"))
    CALL(btlevtcmd_StopAC)
    WAIT_FRAMES(30)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL_CHILD(sHomeEvt)
    BARRY_END
EVT_END()

/* Spike Spray: up at the front, hold A to wind him up and let go on the light: a spike at every foe, through
   Defense; winged foes hit fall */
static EVT_BEGIN(sSprayEvt)
    BARRY_BEGIN(BARRY_ALL)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Spike Spray: start"))
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    ADD(LW(0), 40)
    ADD(LW(1), 30)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(PIXL_FLY_SPEED))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 1)
    BARRY_AC_HOLD_A
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN)
    BEGIN_SIBLING_EVENT_GET_ID(LW(15))
        WAIT_FRAMES(40)
        CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN_FAST)
    END_SIBLING_EVENT
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    DELETE_EVENT(LW(15))
    CALL(btlevtcmd_GetResultAC, LW(9))
    SET_VALUE(LW(7), BTL_UNIT_SELF)
    CALL_CHILD(sBurstOnEvt)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    SET_VALUE(LW(11), 0)
    LABEL(20)
    /* a blade of his ring at each foe */
    SET_VALUE(LW(7), LW(3))
    CALL_CHILD(sBurstOnEvt)
    CALL_CHILD(sHitEvt)
    IF_INT_NOT_EQUAL(LW(5), -1)
        ADD(LW(11), 1)
    END_IF
    WAIT_FRAMES(6)
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    IF_INT_NOT_EQUAL(LW(3), -1)
        GOTO(20)
    END_IF
    IF_INT_GREATER(LW(11), 0)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Spike Spray: hit"))
    END_IF
    CALL(btlevtcmd_StopAC)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL_CHILD(sHomeEvt)
    BARRY_END
EVT_END()

/* Counterspin: he spins guard in front of the party; press the buttons as they light: until his next turn Mario and
   Barry take less (1, or 2 with all three) and foes that touch either are hurt */
static EVT_BEGIN(sCounterEvt)
    BARRY_BEGIN(BARRY_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Counterspin: start"))
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN)
    BARRY_AC_SIGNAL
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_AcGetOutputParam, 0, LW(9))
    CALL(btlevtcmd_StopAC)
    SET_VALUE(LW(12), PTR(&sWeaponCounter))
    IF_INT_GREATER_OR_EQUAL(LW(9), 3)
        SET_VALUE(LW(12), PTR(&sWeaponCounter2))
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Counterspin: all three"))
    END_IF
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_FLASH)
    SET_VALUE(LW(7), BTL_UNIT_SELF)
    CALL_CHILD(sBurstOnEvt)
    CALL(pixlBtlSelfStatus, BTL_UNIT_SELF, LW(12)) /* (never a damage check on himself: port/pixl.h) */
    SET_VALUE(LW(7), BTL_UNIT_MARIO)
    CALL_CHILD(sBurstOnEvt)
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, BTL_UNIT_MARIO, 1, LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    CALL(barryBarrierOn)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Counterspin: guarding"))
    WAIT_FRAMES(30)
    BARRY_END
EVT_END()

/* first strike (a foe touched the field guard): his spikes on the front foe */
static EVT_BEGIN(sFirstEvt)
    CALL(btlevtcmd_GetFirstAttackTarget, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    SET_VALUE(LW(12), PTR(&sWeaponFirst))
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("first strike"))
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN_FAST)
    SET_VALUE(LW(7), LW(3))
    CALL_CHILD(sBurstOnEvt)
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    WAIT_FRAMES(20)
    BARRY_END
EVT_END()

/* ---- the spiky counter: Barry's own part always; Mario's while Barrier / Counterspin's Defense holds on him */
static int sBarrier;      /* a Barrier was put up this battle (Mario's spikes follow his Defense-up turns) */
static int sMarioSpiked;  /* we added the counter to Mario's part */

static USER_FUNC(barryBarrierOn) {
    (void)event;
    (void)isFirstCall;
    sBarrier = 1;
    return EVT_RETURN_DONE;
}

/* self: Barry's own unit (the partner's, or a player 3/4 fighter's: pixl_battle_pc.c finds each by its unit) */
static int barryEnemyAttack(BattleUnit* self, int unitIndex) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* barry = self;
    BattleUnit* mario = BattleGetMarioPtr(wp);
    const PartsCounterAttribute_Flags spikes = COUNTER_ATTR_TOP_SPIKY | COUNTER_ATTR_FRONT_SPIKY;
    (void)unitIndex;
    if (barry == NULL) {
        return 0;
    }
    if (barry != NULL && barry->parts != NULL) {
        barry->parts[0].counterAttributes |= spikes;
    }
    if (mario != NULL && mario->parts != NULL) {
        if (sBarrier && mario->defChangeTurns > 0 && mario->defChangeStrength > 0) {
            if (!sMarioSpiked) {
                mario->parts[0].counterAttributes |= spikes;
                sMarioSpiked = 1;
                pixlLog(PIXL_BARRY, "Mario's barrier is spiky");
            }
        } else if (sMarioSpiked) {
            mario->parts[0].counterAttributes &= ~spikes;
            sMarioSpiked = 0;
            sBarrier = 0;
            pixlLog(PIXL_BARRY, "Mario's barrier is down");
        }
    }
    return 0;
}

/* the partners' move-slot icons (the same four for every partner) */
#if VERSION >= VERSION_US
#define BARRY_ICON(slot) (344 + (slot))
#else
#define BARRY_ICON(slot) (336 + (slot))
#endif

/* ---- the weapons (damage by rank: hpDamageWork[rank * 2 + command went well]) */
#define BARRY_TARGET(howMany, prop)                                                                             \
    .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT |                         \
                        TARGET_CLASS_NO_OWN_ALLIANCE | TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | howMany, \
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE | prop
#define BARRY_COMMON                                                                                            \
    .baseAccuracy = 100, .reserved_14 = 1.0f, .stylishCommandMultiplier = 1, .reserved_19 = 1,                \
    .bingoSlotChance = 100, .reserved_1B = 50, .element = ELEMENT_NORMAL, .acLevel = 3, .reserved_6F = 2,    \
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM,       \
    .stageEffectRates = {0, 0, 0, 100, 0, 0, 0, 0, 0, 0, 0, 0}
/* his spikes: spiked foes don't hurt him */
#define BARRY_SPIKY_RESIST COUNTER_RESIST_TOP_SPIKY | COUNTER_RESIST_PREEMPTIVE_SPIKY | COUNTER_RESIST_FRONT_SPIKY
#define BARRY_ON_MARIO                                                                                          \
    .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_ONLY_MARIO | TARGET_CLASS_MAIN_PARTS |   \
                        TARGET_CLASS_SINGLE,                                                                  \
    .targetPropertyFlags = TARGET_PROP_START_OWN_SIDE, .special = SPECIAL_ALWAYS_HITS | SPECIAL_UNGUARDABLE,   \
    .counterResistFlags = COUNTER_RESIST_ALL, .defChangeChance = 100

static BattleWeapon sWeaponRush = {
    .name = "pixl_barry_rush", .icon = BARRY_ICON(0), .description = "pixl_barry_rush_desc",
    .hpDamageFn = weaponGetPowerFromPartyAttackLv, .hpDamageWork = {1, 2, 2, 3, 3, 4, 0, 0},
    BARRY_TARGET(TARGET_CLASS_SINGLE, TARGET_PROP_FRONTMOST), .acHelpMsg = "pixl_ac_press", BARRY_COMMON,
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_GROUNDS_WINGED,
    .counterResistFlags = BARRY_SPIKY_RESIST, .attackEvtScript = (EvtWord*)sRushEvt,
};
/* Barrier: +1 Defense on Mario (Ultra +2), 1 turn (2 with the command) */
static BattleWeapon sWeaponBarrier = {
    .name = "pixl_barry_barrier", .icon = BARRY_ICON(1), .description = "pixl_barry_barrier_desc", .baseFpCost = 3,
    BARRY_ON_MARIO, .defChangeTime = 1, .defChangeStrength = 1, .acHelpMsg = "pixl_ac_press", BARRY_COMMON,
    .attackEvtScript = (EvtWord*)sBarrierEvt,
};
static BattleWeapon sWeaponBarrierLong = {
    .name = "pixl_barry_barrier", .description = "pixl_barry_barrier_desc", BARRY_ON_MARIO, .defChangeTime = 2,
    .defChangeStrength = 1, BARRY_COMMON,
};
static BattleWeapon sWeaponBarrierU = {
    .name = "pixl_barry_barrier", .description = "pixl_barry_barrier_desc", BARRY_ON_MARIO, .defChangeTime = 1,
    .defChangeStrength = 2, BARRY_COMMON,
};
static BattleWeapon sWeaponBarrierULong = {
    .name = "pixl_barry_barrier", .description = "pixl_barry_barrier_desc", BARRY_ON_MARIO, .defChangeTime = 2,
    .defChangeStrength = 2, BARRY_COMMON,
};
static BattleWeapon sWeaponSpray = {
    .name = "pixl_barry_spray", .icon = BARRY_ICON(2), .description = "pixl_barry_spray_desc", .baseFpCost = 5,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv, .hpDamageWork = {1, 2, 1, 2, 2, 3, 0, 0},
    BARRY_TARGET(TARGET_CLASS_MULTIPLE, 0), .acHelpMsg = "pixl_ac_hold_a", BARRY_COMMON,
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_PIERCES_DEFENSE |
               SPECIAL_GROUNDS_WINGED,
    .counterResistFlags = COUNTER_RESIST_ALL, .attackEvtScript = (EvtWord*)sSprayEvt,
};
/* Counterspin: Mario and Barry +1 Defense (+2 with all three signals) for a turn; the spiky counter on both */
#define BARRY_ON_US                                                                                             \
    .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_ONLY_SELF | TARGET_CLASS_SINGLE,         \
    .targetPropertyFlags = TARGET_PROP_START_OWN_SIDE, .special = SPECIAL_ALWAYS_HITS | SPECIAL_UNGUARDABLE,   \
    .counterResistFlags = COUNTER_RESIST_ALL, .defChangeChance = 100, .defChangeTime = 1
static BattleWeapon sWeaponCounter = {
    .name = "pixl_barry_counter", .icon = BARRY_ICON(3), .description = "pixl_barry_counter_desc", .baseFpCost = 4,
    BARRY_ON_US, .defChangeStrength = 1, .acHelpMsg = "pixl_ac_signal_a", BARRY_COMMON,
    .attackEvtScript = (EvtWord*)sCounterEvt,
};
static BattleWeapon sWeaponCounter2 = {
    .name = "pixl_barry_counter", .description = "pixl_barry_counter_desc", BARRY_ON_US, .defChangeStrength = 2,
    BARRY_COMMON,
};
static BattleWeapon sWeaponFirst = {
    .name = "pixl_barry_rush", .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {1, 1, 1, 1, 1, 1, 0, 0},
    BARRY_TARGET(TARGET_CLASS_SINGLE, TARGET_PROP_FRONTMOST), BARRY_COMMON,
    .special = SPECIAL_PIERCES_DEFENSE | SPECIAL_UNGUARDABLE, .counterResistFlags = COUNTER_RESIST_ALL,
    .attackEvtScript = (EvtWord*)sFirstEvt,
};

/* ------------------------------------------------------------------------------------------------ the Pixl */

static void barryInit(void) {
    pixlMsg("pixl_barry_first", "Barry's spikes struck first!");
    /* (his own command help: msg_ac_koura_attack/_guard are no keys of the game, "No messages." showed) */
    pixlMsg("pixl_barry_ac_rush", "Press A just as Barry hits the enemy!");
    pixlMsg("pixl_barry_ac_barrier", "Press A just as Barry wraps Mario!");
}

const PixlDef gPixl_barry = {
    .which = PIXL_BARRY,
    .name = "barry",
    .fieldMode = PIXL_FIELD_OWN,
    .fieldStart = barryStart,
    .fieldFrame = barryFrame,
    .fieldEnd = barryEnd,
    .fieldPassive = barryPassive,
    .stateWhileUsing = PIXL_STATE_GUARD,
    .gates = kGates,
    .gateCount = sizeof(kGates) / sizeof(kGates[0]),
    .moves =
        {
            {"pixl_barry_rush", "Spike Rush", "Barry rams the front enemy. Press A as he hits. Spiky foes are no problem.",
             &sWeaponRush},
            {"pixl_barry_barrier", "Barrier",
             "Spikes wrap Mario: he takes less damage, and foes that touch him get hurt.",
             &sWeaponBarrier},
            {"pixl_barry_spray", "Spike Spray",
             "Wind Barry up and let go: spikes hit every enemy through Defense.",
             &sWeaponSpray},
            {"pixl_barry_counter", "Counterspin",
             "Mario and Barry take less damage, and foes that touch them get hurt.",
             &sWeaponCounter},
        },
    .anims = kAnims,
    .animCount = sizeof(kAnims) / sizeof(kAnims[0]),
    .helpEn = "The barrier Pixl. His spikes ring Mario: foes that touch him get hurt and shots shatter.",
    .fieldHelpEn = "Put up Barry's barrier. Foes that touch it get hurt first.",
    .init = barryInit,
    .guardWeapon = &sWeaponFirst,
    .btlEnemyAttack = barryEnemyAttack,
    /* players 3 and 4: his guard is Mario's (PIXL_STATE_GUARD round him, Mario slowed): from a companion, the
       buzzer */
    .companionOk = 0,
};
