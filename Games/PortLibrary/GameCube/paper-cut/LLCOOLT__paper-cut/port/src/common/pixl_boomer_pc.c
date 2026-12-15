/* Boomer, a full partner of its own (Pixls v2: the framework in
 * port/include/port/pixl.h). Owned by its Pixl writer: only this file,
 * port/assets/lang/<code>/pixl-boomer.txt and its rows change for it.
 *
 * Boomer IS the bomb (Super Paper Mario): the partner button sets him down at Mario's feet, his fuse burns, a second
 * press (or the fuse) blows him up, and he re-forms beside Mario. The blast does Bobbery's job honestly
 * (pixlEmitBlast: every CASE_COND_BOBBERY wall and bomb-hit block), solves his own cracked blocks (PIXL_GATE_BLAST)
 * and gives a first strike on a foe in the radius. In battle he flies, so all four of his moves reach flying foes.
 *
 * Framework calls used that were added to the Pixl framework: PixlDef.btlEnemyAttack,
 * pixlFirstStrike. */
#include <math.h>
#include <stddef.h>
#include <string.h>
#include <dolphin/pad.h>
#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/effdrv.h"
#include "driver/npcdrv.h"
#include "eff/n64/eff_bomb_n64.h"
#include "evt/evt_audience.h"
#include "evt/evt_cam.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "party.h"
#include "port/pixl.h"
#include "version.h"

/* (being added to pixl.h; the same prototype until then) */
int pixlFirstStrike(struct NpcEntry* npc, const struct BattleWeapon* w);

#define BOOMER_RADIUS 60.0f /* the blast */
#define BOOMER_FUSE 150     /* frames of fuse (A_1A's 55 count) before he blows on his own */
#define BOOMER_ARM 12       /* frames into the fuse before a second press detonates */
#define BOOMER_GONE 24      /* frames nothing is drawn after the blast */

/* the weapons, defined with the battle scripts below */
static BattleWeapon sWeaponBlast, sWeaponChain, sWeaponRemote, sWeaponBurst;
static BattleWeapon sWeaponRemoteLate, sWeaponBurst1, sWeaponBurst2, sWeaponBurst3, sWeaponFirst;

/* ------------------------------------------------------------------------------------------------ animations */

static const PixlAnimMap kAnims[] = {
    {"L_1", "A_1B", PIXL_FX_SHAKE}, /* Bobbery's lit poses (field and scenes) */
    {"L_2", "A_1C", 0},
    {"S", "S_1", PIXL_FX_BOB},
    {"W", "W_1", 0},
    {"F", "W_1", 0},
    {"J", "W_1", PIXL_FX_STRETCH},
    {"R", "R_1", 0},
    {"T", "T_1", 0},
    {"D", "O_2", PIXL_FX_FLINCH},
    {"A", "A_1B", 0},
    {"N", "N_1", PIXL_FX_SWAY},
    {"Y", "O_1", 0}, /* appeal, victory */
    {"O", "O_2", 0},
};

/* ------------------------------------------------------------------------------------------------ his own gates */

/* SPM's cracked block (MOBJ_damar_block: S_1 idle, A_1 crumbling). First-guess feet next to known item spots
 * (walkable floor); a placement row confirms them (boomer.md §3). Story window: Bobbery's place opens at
 * STORY_STG5_18_01_BOBBERY_JOINS (239). */
#define BOOMER_GATE(room, b, x, y, z, item)                                                                     \
    {room, b, PIXL_GATE_BLAST, 1, 0, x, y, z, 26.0f, 50.0f, 0.0f, 1.4f, "MOBJ_damar_block", "S_1", "A_1", 0, item, \
     239, -1, NULL}
static const PixlGate kGates[] = {
    BOOMER_GATE("gor_01", 0, 430.0f, 0.0f, 230.0f, -20 /* 20 coins */),
    BOOMER_GATE("tik_04", 1, -400.0f, 25.0f, -100.0f, 0x84 /* Fire Flower */),
    BOOMER_GATE("muj_03", 2, 215.0f, 10.0f, 70.0f, 0x96 /* Ultra Shroom */),
    BOOMER_GATE("usu_00", 3, -160.0f, 0.0f, -225.0f, 0x95 /* Super Shroom */),
    BOOMER_GATE("pik_00", 4, 420.0f, 0.0f, 40.0f, 0x9C /* Jammin' Jelly */),
    BOOMER_GATE("bom_02", 5, 150.0f, 30.0f, -150.0f, 0x81 /* Thunder Rage */),
    BOOMER_GATE("tou_01", 6, 0.0f, 30.0f, -365.0f, -30 /* 30 coins */),
    BOOMER_GATE("moo_01", 7, -260.0f, 0.0f, 60.0f, 0x8B /* POW Block */),
};

/* ------------------------------------------------------------------------------------------------ the field */

static EVT_BEGIN(sQuakeEvt)
    CALL(evt_cam_shake, 4, PTR((s32)0xF24A7A8F), PTR((s32)0xF24A7A8F), 300)
    RETURN
EVT_END()

enum { STEP_FLY, STEP_SET, STEP_FUSE, STEP_BLOW, STEP_GONE, STEP_BACK };
static int sFuseSfx; /* the fuse's sound (pixlSfx), 0 none */

/* a point d in front of Mario (behind for d < 0), on his floor; a co-op companion's: in front of its own spot */
static void boomerFront(const PixlField* f, float d, float out[3]) {
    float at[3];
    float a = pixlFieldDir(f, 0) * 3.14159265f / 180.0f;
    pixlFieldAnchor(f, at);
    out[0] = at[0] + sinf(a) * d;
    out[1] = at[1];
    out[2] = at[2] - cosf(a) * d;
}

/* the first field foe in the blast gets Boomer's first strike (one battle can start) */
static void boomerStrikeFoes(const float c[3]) {
    NpcWork* w = npcGetWorkPtr();
    const s32 want = NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY;
    int i;
    if (w == NULL || w->entries == NULL) {
        return;
    }
    for (i = 0; i < w->total; i++) {
        NpcEntry* n = &w->entries[i];
        float dx, dy, dz;
        if ((n->flags & want) != want || (n->flags & (NPC_FLAG_INTANGIBLE | NPC_FLAG_HIDDEN)) != 0) {
            continue;
        }
        dx = n->position.x - c[0];
        dy = n->position.y - c[1];
        dz = n->position.z - c[2];
        if (dx * dx + dz * dz <= BOOMER_RADIUS * BOOMER_RADIUS && dy > -40.0f && dy < 80.0f &&
            pixlFirstStrike(n, &sWeaponFirst)) {
            pixlLog(PIXL_BOOMER, "first strike on %s", n->description);
            return;
        }
    }
}

static int boomerStart(PixlField* f) {
    MarioWork* m = f->mario;
    if (m == NULL || f->party == NULL ||
        (f->actor == 0 && (m->flags & (MARIO_FLAG_IS_JUMPING | MARIO_FLAG_IS_FALLING)) != 0)) {
        return 0; /* (in the air: the buzzer) */
    }
    boomerFront(f, 24.0f, f->pos);
    f->work[0] = f->party->position.x; /* he flies from his follow spot */
    f->work[1] = f->party->position.y;
    f->work[2] = f->party->position.z;
    f->step = STEP_FLY;
    f->iwork[0] = 0; /* frames in the step */
    f->iwork[1] = 0; /* fuse frames */
    pixlFieldAnim(f, "R_1", 1);
    pixlLog(PIXL_BOOMER, "set at %.0f %.0f %.0f", f->pos[0], f->pos[1], f->pos[2]);
    return 1;
}

static void boomerHold(PixlField* f) {
    f->party->position.x = f->pos[0];
    f->party->position.y = f->pos[1];
    f->party->position.z = f->pos[2];
}

static int boomerFrame(PixlField* f) {
    struct PartyEntry* p = f->party;
    int t = f->iwork[0]++;
    switch (f->step) {
        case STEP_FLY: { /* 10 frames down to the floor in front of Mario, a small arc */
            float k = (t + 1) / 10.0f;
            if (k > 1.0f) {
                k = 1.0f;
            }
            p->position.x = f->work[0] + (f->pos[0] - f->work[0]) * k;
            p->position.z = f->work[2] + (f->pos[2] - f->work[2]) * k;
            p->position.y = f->work[1] + (f->pos[1] - f->work[1]) * k + sinf(k * 3.14159265f) * 12.0f;
            if (k >= 1.0f) {
                f->step = STEP_SET;
                f->iwork[0] = 0;
                pixlFieldAnim(f, "A_1A", 0);
                pixlFieldFx(f, PIXL_FX_SQUASH);
                pixlSfxAt("SFX_F_BOMB_SET1", "SFX_BTL_THUNDERS_ATTACK2", f->pos);
            }
            break;
        }
        case STEP_SET: /* A_1A: he lands and the fuse catches */
            boomerHold(f);
            f->iwork[1]++;
            if (pixlFieldAnimDone(f) || t >= 55) {
                f->step = STEP_FUSE;
                f->iwork[0] = 0;
                pixlFieldAnim(f, "A_1B", 0);
                sFuseSfx = pixlSfxAt("SFX_F_BOMB_FUSE1", NULL, f->pos); /* (SPM's fuse: a loop, off at the blast) */
            }
            break;
        case STEP_FUSE: {
            int pressed = (pixlPadPressed() & PAD_BUTTON_X) != 0 && t >= BOOMER_ARM;
            boomerHold(f);
            f->iwork[1]++;
            if (pixlFieldAnimDone(f)) {
                pixlFieldAnim(f, "A_1B", 0); /* the flashing again */
            }
            if (f->iwork[1] == BOOMER_FUSE - 40) {
                pixlFieldFx(f, PIXL_FX_SHAKE);
            }
            if (pressed || f->iwork[1] >= BOOMER_FUSE) {
                pixlLog(PIXL_BOOMER, "detonated (%s) at %.0f %.0f %.0f", pressed ? "pressed" : "fuse", f->pos[0],
                        f->pos[1], f->pos[2]);
                f->step = STEP_BLOW;
                f->iwork[0] = 0;
                pixlSfxStop(sFuseSfx);
                sFuseSfx = 0;
                pixlFieldFx(f, PIXL_FX_NONE);
                pixlFieldFx(f, PIXL_FX_STRETCH);
                pixlFieldAnim(f, "A_1C", 0);
            }
            break;
        }
        case STEP_BLOW: /* A_1C's 8 frames, then the blast */
            boomerHold(f);
            if (t >= 8) {
                float c[3];
                int host, gates;
                c[0] = f->pos[0];
                c[1] = f->pos[1] + 12.0f;
                c[2] = f->pos[2];
                effBombN64Entry(0, c[0], c[1], c[2]);
                evtEntryType(sQuakeEvt, 0, 0, 0);
                pixlSfxAt("SFX_F_BOMB_FIRE1", "SFX_BTL_THUNDERS_ATTACK3", c);
                host = pixlEmitBlast(c);
                gates = pixlGateHit(PIXL_GATE_BLAST, c, BOOMER_RADIUS);
                pixlLog(PIXL_BOOMER, "blast: %d host reactions, %d gates", host, gates);
                if (f->actor == 0) {
                    boomerStrikeFoes(c); /* (a co-op companion's blast starts no battle: the first act is the
                                            partner's) */
                }
                pixlFieldFx(f, PIXL_FX_NONE);
                pixlFieldFxSet(f, 0, 0, 0, 0.01f, 0.01f, 0.01f, 0, 0, 0); /* gone in the smoke */
                f->step = STEP_GONE;
                f->iwork[0] = 0;
            }
            break;
        case STEP_GONE:
            boomerHold(f);
            if (t >= BOOMER_GONE) {
                float side[3];
                boomerFront(f, -20.0f, side); /* he re-forms just behind Mario (a companion: its own spot) */
                p->position.x = side[0];
                p->position.y = side[1] + 20.0f;
                p->position.z = side[2];
                pixlFieldFxSet(f, 0, 0, 0, 1, 1, 1, 0, 0, 0);
                pixlFieldAnim(f, "M_1B", 0);
                pixlFieldFx(f, PIXL_FX_FLASH);
                f->step = STEP_BACK;
                f->iwork[0] = 0;
            }
            break;
        case STEP_BACK:
            if (pixlFieldAnimDone(f) || t >= 20) {
                pixlLog(PIXL_BOOMER, "back by Mario");
                return PIXL_DONE;
            }
            break;
    }
    return PIXL_RUN;
}

static void boomerEnd(PixlField* f) {
    pixlSfxStop(sFuseSfx);
    sFuseSfx = 0;
    pixlFieldAnim(f, NULL, 0);
    pixlFieldFxSet(f, 0, 0, 0, 1, 1, 1, 0, 0, 0);
    pixlFieldFx(f, PIXL_FX_NONE);
}

/* ------------------------------------------------------------------------------------------------ battle */

/* the start of a move: the target(s), the weapon (LW(12)), declared at one or all */
#define BOOMER_BEGIN(declare)                                                                                   \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                                                              \
    IF_INT_EQUAL(LW(3), -1)                                                                                   \
        GOTO(99)                                                                                              \
    END_IF                                                                                                    \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))                                            \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                                                                 \
    declare CALL(btlevtcmd_WaitGuardMove)                                                                     \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)                                                       \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
#define BOOMER_ONE CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
#define BOOMER_ALL CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
#define BOOMER_END                                                                                             \
    LABEL(99)                                                                                                 \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)                                                              \
    CALL(pixlBtlFxSet, BTL_UNIT_SELF, 0, 0, 0, FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f), 0, 0, 0)               \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)                                                                    \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)                                                         \
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)                                                              \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                             \
    RETURN
/* a timed press (ac_timing): set up first, then its window when the moment comes */
#define BOOMER_AC_TIMED                                                                                         \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
#define BOOMER_AC_WINDOW                                                                                        \
    CALL(pixlBtlAcPress, BTL_UNIT_SELF)                                                                       \
    CALL(btlevtcmd_ResultAC)
/* mash A to fill the gauge (Bob-ombast's kind of command and numbers, by difficulty); AcGetOutputParam 1: how
   full */
#define BOOMER_AC_MASH                                                                                          \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    PIXL_AC_MASH_GAUGE                                                                                        \
    CALL(btlevtcmd_AcSetParamAll, 1, LW(0), 178, LW(1), LW(2), 15, 46, EVT_NULLPTR)                           \
    CALL(btlevtcmd_AcSetGaugeParam, 45, 75, 100, 100)                                                         \
    CALL(btlevtcmd_AcSetFlag, 64)                                                                             \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 6, 1, 0)

/* the hit on LW(3)/LW(4) with weapon LW(12), the command's result deciding the rating: LW(5) the outcome, -1 a
   dodge */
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

/* fly (R_1) beside LW(3)'s part LW(4), a third up its height: Boomer has wings */
static EVT_BEGIN(sFlyToTargetEvt)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_TILT_FWD)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetWidth, LW(3), LW(5))
    DIVIDE(LW(5), 2)
    ADD(LW(5), 12)
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), LW(5))
    CALL(btlevtcmd_GetHeight, LW(3), LW(5))
    DIVIDE(LW(5), 3)
    ADD(LW(1), LW(5))
    ADD(LW(2), 5)
    CALL(btlevtcmd_SetMoveSoundDataWork, BTL_UNIT_SELF, STRING("SFX_BTL_THUNDERS_ATTACK1"), 0, 0, -1, -1, 0, 0)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(PIXL_FLY_SPEED))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    RETURN
EVT_END()

/* the blow at Boomer's middle: A_1C, the blast, the quake; then he is gone in the smoke */
static EVT_BEGIN(sBlowEvt)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1C"), 0)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_STRETCH)
    WAIT_FRAMES(8)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_BTL_THUNDERS_ATTACK3"))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, BTL_UNIT_SELF, LW(6))
    DIVIDE(LW(6), 2)
    ADD(LW(1), LW(6))
    CALL(evt_eff64, STRING(""), STRING("bomb_n64"), 0, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    CALL(evt_btl_camera_shake_h, 0, 3, 0, 10, 13)
    CALL(btlevtcmd_StageDispellFog)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlFxSet, BTL_UNIT_SELF, 0, 0, 0, FLOAT(0.01f), FLOAT(0.01f), FLOAT(0.01f), 0, 0, 0)
    RETURN
EVT_END()

/* he re-forms at home: M_1B and a flash */
static EVT_BEGIN(sReformEvt)
    WAIT_FRAMES(24)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_SetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(pixlBtlPlanted, BTL_UNIT_SELF, 0)
    CALL(pixlBtlFxSet, BTL_UNIT_SELF, 0, 0, 0, FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f), 0, 0, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("M_1B"), 0)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_FLASH)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)
    RETURN
EVT_END()

/* ---- Remote Blast's arm: one at a time: the planted foe (unit index, part) and Boomer's own unit */
static int sRemoteTarget = -1, sRemotePart = 0, sRemoteSelf = -1;

/* boomerRemoteArm(target, part) */
static USER_FUNC(boomerRemoteArm) {
    (void)isFirstCall;
    sRemoteTarget = BattleTransID(event, evtGetValue(event, event->args[0]));
    sRemotePart = evtGetValue(event, event->args[1]);
    sRemoteSelf = BattleTransID(event, BTL_UNIT_SELF);
    return EVT_RETURN_DONE;
}

/* boomerRemoteLeft(out target, out part): a remote still planted from before (now disarmed), else -1 */
static USER_FUNC(boomerRemoteLeft) {
    int t = -1;
    (void)isFirstCall;
    if (sRemoteTarget >= 0 && BattleGetUnitPtr(_battleWorkPointer, sRemoteTarget) != NULL) {
        t = sRemoteTarget;
    }
    evtSetValue(event, event->args[0], t);
    evtSetValue(event, event->args[1], sRemotePart);
    sRemoteTarget = -1;
    return EVT_RETURN_DONE;
}

/* a Remote Blast still planted when Boomer acts again (its foe never moved): he blows on his own first, 3, no
   cancel */
static EVT_BEGIN(sRemoteLeftEvt)
    CALL(boomerRemoteLeft, LW(7), LW(8))
    IF_INT_EQUAL(LW(7), -1)
        RETURN
    END_IF
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Remote Blast: blew on its own"))
    CALL_CHILD(sBlowEvt)
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(7), LW(8), PTR(&sWeaponRemoteLate), DAMAGE_FLAG_LAST_HIT, LW(5))
    CALL_CHILD(sReformEvt)
    RETURN
EVT_END()

/* Boomer Blast: set on one foe, the fuse burns, press A as he flashes ("press again to detonate") */
static EVT_BEGIN(sBlastEvt)
    CALL_CHILD(sRemoteLeftEvt)
    BOOMER_BEGIN(BOOMER_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Boomer Blast: start"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 200)
    BOOMER_AC_TIMED
    CALL_CHILD(sFlyToTargetEvt)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1A"), 0)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SQUASH)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_BTL_THUNDERS_ATTACK2"))
    /* (the fuse caught and burning by the ring's lead-in: the command's prompt soon after he arrives, as a
       TTYD partner's, not after the whole of A_1A and 40 frames more) */
    WAIT_FRAMES(12)
    CALL(evt_btl_camera_set_zoom, 0, 300)
    CALL(btlevtcmd_StartAC, 1)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1B"), 0)
    WAIT_FRAMES(12)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
    BOOMER_AC_WINDOW
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Boomer Blast: detonated on the flash"))
    ELSE
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Boomer Blast: the fuse ran out"))
    END_IF
    CALL_CHILD(sBlowEvt)
    CALL_CHILD(sHitEvt)
    IF_INT_EQUAL(LW(5), -1)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    ELSE
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Boomer Blast: hit"))
    END_IF
    CALL(btlevtcmd_StopAC)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL_CHILD(sReformEvt)
    BOOMER_END
EVT_END()

/* Chain Blast: he hops foe to foe; a press as he lands on each pops a blast on it */
static EVT_BEGIN(sChainEvt)
    CALL_CHILD(sRemoteLeftEvt)
    BOOMER_BEGIN(BOOMER_ALL)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Chain Blast: start"))
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    SET_VALUE(LW(10), 0)
    LABEL(10)
    BOOMER_AC_TIMED
    CALL(btlevtcmd_StartAC, 1)
    CALL_CHILD(sFlyToTargetEvt)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1A"), 0)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SQUASH)
    BOOMER_AC_WINDOW
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_GetHeight, LW(3), LW(6))
        DIVIDE(LW(6), 2)
        ADD(LW(1), LW(6))
        CALL(evt_eff64, STRING(""), STRING("bomb_n64"), 0, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
        CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_BTL_THUNDERS_ATTACK3"))
        CALL(evt_btl_camera_shake_h, 0, 2, 0, 8, 13)
        CALL_CHILD(sHitEvt)
        ADD(LW(10), 1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Chain Blast: a foe sparked and blown"))
    ELSE
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Chain Blast: a foe missed"))
    END_IF
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    IF_INT_NOT_EQUAL(LW(3), -1)
        GOTO(10)
    END_IF
    IF_INT_EQUAL(LW(10), 0)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(PIXL_FLY_SPEED))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 1)
    BOOMER_END
EVT_END()

/* Remote Blast: planted at a foe's feet; a good set-down arms him and he blows the moment that foe starts its move
   (boomerEnemyAttack: 5, the move stopped). A bad one: he blows at once for 3. */
static EVT_BEGIN(sRemoteEvt)
    CALL_CHILD(sRemoteLeftEvt)
    BOOMER_BEGIN(BOOMER_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Remote Blast: start"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    BOOMER_AC_TIMED
    CALL(btlevtcmd_StartAC, 1)
    CALL_CHILD(sFlyToTargetEvt)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetPos, LW(3), EVT_NULLPTR, LW(1), EVT_NULLPTR)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(PIXL_FLY_SPEED))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 1)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1A"), 0)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SQUASH)
    BOOMER_AC_WINDOW
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        IF_INT_GREATER_OR_EQUAL(LW(6), 0)
            CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
        END_IF
        CALL(boomerRemoteArm, LW(3), LW(4))
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Remote Blast: armed"))
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("M_1A"), 1)
        CALL(evt_btl_camera_set_mode, 0, 0)
        /* he stays planted: no blow, no home */
        CALL(pixlBtlPlanted, BTL_UNIT_SELF, 1)
        CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
        CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
        RETURN
    END_IF
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Remote Blast: blew at once"))
    CALL_CHILD(sBlowEvt)
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), PTR(&sWeaponRemoteLate), DAMAGE_FLAG_LAST_HIT, LW(6))
    IF_INT_EQUAL(LW(6), 1)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), PTR(&sWeaponRemoteLate), DAMAGE_FLAG_LAST_HIT, LW(5))
    END_IF
    CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL_CHILD(sReformEvt)
    BOOMER_END
EVT_END()

/* the detonation on the planted foe's move (entered from boomerEnemyAttack with unitId = Boomer's): LW(3)/LW(4)
   the foe */
static EVT_BEGIN(sRemoteBoomEvt)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1C"), 0)
    WAIT_FRAMES(8)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_eff64, STRING(""), STRING("bomb_n64"), 1, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_BTL_THUNDERS_ATTACK3"))
    CALL(evt_btl_camera_shake_h, 0, 4, 0, 12, 13)
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), PTR(&sWeaponRemote), DAMAGE_FLAG_LAST_HIT, LW(5))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Remote Blast: detonated on its move, the move stopped"))
    CALL(pixlBtlFxSet, BTL_UNIT_SELF, 0, 0, 0, FLOAT(0.01f), FLOAT(0.01f), FLOAT(0.01f), 0, 0, 0)
    CALL_CHILD(sReformEvt)
    RETURN
EVT_END()

/* (his planted self is the move's own unit, sRemoteSelf: the partner's or a player 3/4 fighter's) */
static int boomerEnemyAttack(BattleUnit* unit, int unitIndex) {
    BattleUnit* self;
    EventEntry* e;
    (void)unit;
    if (sRemoteTarget < 0 || unitIndex != sRemoteTarget || sRemoteSelf < 0) {
        return 0;
    }
    self = BattleGetUnitPtr(_battleWorkPointer, sRemoteSelf);
    if (self == NULL || BattleGetUnitPtr(_battleWorkPointer, sRemoteTarget) == NULL) {
        sRemoteTarget = -1;
        return 0;
    }
    e = evtEntry(sRemoteBoomEvt, 10, 0);
    if (e == NULL) {
        return 0;
    }
    e->unitId = self->unitId;
    e->lwData[3] = (EvtWord)sRemoteTarget;
    e->lwData[4] = (EvtWord)sRemotePart;
    sRemoteTarget = -1;
    return 1;
}

/* Pixl Burst: up over the middle, mash A to swell him, then every foe at once (4 / 5 / 6 by the swell) */
static EVT_BEGIN(sBurstEvt)
    CALL_CHILD(sRemoteLeftEvt)
    BOOMER_BEGIN(BOOMER_ALL)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Pixl Burst: start"))
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    SET_VALUE(LW(0), 30) /* over the stage's middle, high */
    SET_VALUE(LW(1), 70)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(PIXL_FLY_SPEED))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -2, 1)
    BOOMER_AC_MASH
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("M_1A"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
    CALL(btlevtcmd_StartAC, 1)
    /* he swells with the gauge: 1.0 .. 1.6 */
    LOOP(150)
        CALL(btlevtcmd_AcGetOutputParam, 1, LW(0))
        SET_FLOAT_VALUE(LW(1), LW(0))
        MULTIPLY_FLOAT(LW(1), FLOAT(0.006f))
        ADD_FLOAT(LW(1), FLOAT(1.0f))
        CALL(pixlBtlFxSet, BTL_UNIT_SELF, 0, 0, 0, LW(1), LW(1), LW(1), 0, 0, 0)
        WAIT_FRAMES(1)
    END_LOOP
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_AcGetOutputParam, 1, LW(10))
    CALL(btlevtcmd_StopAC)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    SET_VALUE(LW(12), PTR(&sWeaponBurst1))
    IF_INT_GREATER_OR_EQUAL(LW(10), 50)
        SET_VALUE(LW(12), PTR(&sWeaponBurst2))
    END_IF
    IF_INT_GREATER_OR_EQUAL(LW(10), 100)
        SET_VALUE(LW(12), PTR(&sWeaponBurst3))
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Pixl Burst: full swell"))
    END_IF
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1C"), 0)
    WAIT_FRAMES(8)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(evt_eff64, STRING(""), STRING("bomb_n64"), 1, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_BTL_THUNDERS_ATTACK3"))
    CALL(evt_btl_camera_shake_h, 0, 6, 0, 16, 13)
    CALL(btlevtcmd_StageDispellFog)
    CALL(pixlBtlFxSet, BTL_UNIT_SELF, 0, 0, 0, FLOAT(0.01f), FLOAT(0.01f), FLOAT(0.01f), 0, 0, 0)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    SET_VALUE(LW(11), 0)
    LABEL(20)
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(6))
    IF_INT_EQUAL(LW(6), 1)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
        ADD(LW(11), 1)
    END_IF
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    IF_INT_NOT_EQUAL(LW(3), -1)
        GOTO(20)
    END_IF
    IF_INT_GREATER(LW(11), 0)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Pixl Burst: hit"))
    END_IF
    CALL_CHILD(sReformEvt)
    BOOMER_END
EVT_END()

/* first strike (his field blast caught a foe): a blast on the front foe, no command */
static EVT_BEGIN(sFirstEvt)
    CALL(btlevtcmd_GetFirstAttackTarget, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    SET_VALUE(LW(12), PTR(&sWeaponFirst))
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("first strike"))
    CALL_CHILD(sFlyToTargetEvt)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1A"), 0)
    WAIT_FRAMES(20)
    CALL_CHILD(sBlowEvt)
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    CALL_CHILD(sReformEvt)
    BOOMER_END
EVT_END()

/* the partners' move-slot icons (the same four for every partner) */
#if VERSION >= VERSION_US
#define BOOMER_ICON(slot) (344 + (slot))
#else
#define BOOMER_ICON(slot) (336 + (slot))
#endif

/* ---- the weapons (damage by rank: hpDamageWork[rank * 2 + command went well]) */
#define BOOMER_TARGET(howMany)                                                                                  \
    .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT |                         \
                        TARGET_CLASS_NO_OWN_ALLIANCE | TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | howMany, \
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE
#define BOOMER_COMMON                                                                                           \
    .baseAccuracy = 100, .reserved_14 = 1.0f, .stylishCommandMultiplier = 1, .reserved_19 = 1,                \
    .bingoSlotChance = 100, .reserved_1B = 50, .element = ELEMENT_EXPLOSION, .acLevel = 3, .reserved_6F = 2, \
    .special = SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE |                    \
               SPECIAL_SHATTERS_FREEZE | SPECIAL_FLIPS_BOMB_FLIPPABLE | SPECIAL_UNGUARDABLE,                   \
    .counterResistFlags = COUNTER_RESIST_ALL,                                                                 \
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM,       \
    .stageEffectRates = {0, 10, 10, 100, 10, 10, 10, 5, 10, 0, 0, 0}

static BattleWeapon sWeaponBlast = {
    .name = "pixl_boomer_blast", .icon = BOOMER_ICON(0), .description = "pixl_boomer_blast_desc",
    .hpDamageFn = weaponGetPowerFromPartyAttackLv, .hpDamageWork = {2, 3, 3, 4, 4, 5, 0, 0},
    BOOMER_TARGET(TARGET_CLASS_SINGLE), .acHelpMsg = "pixl_ac_press", BOOMER_COMMON,
    .attackEvtScript = (EvtWord*)sBlastEvt,
};
static BattleWeapon sWeaponChain = {
    .name = "pixl_boomer_chain", .icon = BOOMER_ICON(1), .description = "pixl_boomer_chain_desc", .baseFpCost = 3,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv, .hpDamageWork = {1, 2, 2, 2, 2, 3, 0, 0},
    BOOMER_TARGET(TARGET_CLASS_MULTIPLE), .acHelpMsg = "pixl_ac_press", BOOMER_COMMON,
    .attackEvtScript = (EvtWord*)sChainEvt,
};
static BattleWeapon sWeaponRemote = {
    .name = "pixl_boomer_remote", .icon = BOOMER_ICON(2), .description = "pixl_boomer_remote_desc", .baseFpCost = 4,
    .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {5, 5, 5, 5, 5, 5, 0, 0},
    BOOMER_TARGET(TARGET_CLASS_SINGLE), .acHelpMsg = "pixl_ac_press", BOOMER_COMMON,
    .attackEvtScript = (EvtWord*)sRemoteEvt,
};
static BattleWeapon sWeaponBurst = {
    .name = "pixl_boomer_burst", .icon = BOOMER_ICON(3), .description = "pixl_boomer_burst_desc", .baseFpCost = 7,
    .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {4, 4, 4, 4, 4, 4, 0, 0},
    BOOMER_TARGET(TARGET_CLASS_MULTIPLE), .acHelpMsg = "pixl_ac_mash_a", BOOMER_COMMON,
    .attackEvtScript = (EvtWord*)sBurstEvt,
};
/* (the scripts' own: the remote's blow unarmed, Pixl Burst's three swells, the first strike) */
static BattleWeapon sWeaponRemoteLate = {
    .name = "pixl_boomer_remote", .description = "pixl_boomer_remote_desc", .hpDamageFn = weaponGetPowerDefault,
    .hpDamageWork = {3, 3, 3, 3, 3, 3, 0, 0}, BOOMER_TARGET(TARGET_CLASS_SINGLE), BOOMER_COMMON,
};
static BattleWeapon sWeaponBurst1 = {
    .name = "pixl_boomer_burst", .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {4, 4, 4, 4, 4, 4, 0, 0},
    BOOMER_TARGET(TARGET_CLASS_MULTIPLE), BOOMER_COMMON,
};
static BattleWeapon sWeaponBurst2 = {
    .name = "pixl_boomer_burst", .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {5, 5, 5, 5, 5, 5, 0, 0},
    BOOMER_TARGET(TARGET_CLASS_MULTIPLE), BOOMER_COMMON,
};
static BattleWeapon sWeaponBurst3 = {
    .name = "pixl_boomer_burst", .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {6, 6, 6, 6, 6, 6, 0, 0},
    BOOMER_TARGET(TARGET_CLASS_MULTIPLE), BOOMER_COMMON, .dizzyChance = 50, .dizzyTime = 1,
};
static BattleWeapon sWeaponFirst = {
    .name = "pixl_boomer_blast", .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {2, 2, 2, 2, 2, 2, 0, 0},
    .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |
                        TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE,
    .targetPropertyFlags = TARGET_PROP_FRONTMOST | TARGET_PROP_START_OPPOSING_SIDE, BOOMER_COMMON,
    .attackEvtScript = (EvtWord*)sFirstEvt,
};

/* ------------------------------------------------------------------------------------------------ the Pixl */

static void boomerInit(void) {
    pixlMsg("pixl_boomer_first", "Boomer blew up first!");
}

const PixlDef gPixl_boomer = {
    .which = PIXL_BOOMER,
    .name = "boomer",
    .fieldMode = PIXL_FIELD_OWN,
    .fieldStart = boomerStart,
    .fieldFrame = boomerFrame,
    .fieldEnd = boomerEnd,
    .gates = kGates,
    .gateCount = sizeof(kGates) / sizeof(kGates[0]),
    .moves =
        {
            {"pixl_boomer_blast", "Boomer Blast",
             "Set Boomer on an enemy and press A as he flashes to detonate. Hits flying foes too.", &sWeaponBlast},
            {"pixl_boomer_chain", "Chain Blast", "Boomer hops from enemy to enemy. Press A as he lands on each one.",
             &sWeaponChain},
            {"pixl_boomer_remote", "Remote Blast",
             "Plant Boomer by an enemy: he blows up when it moves, stopping its attack.",
             &sWeaponRemote},
            {"pixl_boomer_burst", "Pixl Burst", "Mash A to swell Boomer, then blow up every enemy at once.",
             &sWeaponBurst},
        },
    .anims = kAnims,
    .animCount = sizeof(kAnims) / sizeof(kAnims[0]),
    .helpEn = "A Pixl that's a bomb. He blows up cracked walls, rocks and foes, then pops right back.",
    .fieldHelpEn = "Set Boomer down. Press again to blow him up, or wait for the fuse.",
    .init = boomerInit,
    .btlEnemyAttack = boomerEnemyAttack,
    /* players 3 and 4: set down in front of the companion's own spot, its player's second X (or the fuse) blows it,
       it re-forms where it stood; Mario is never touched */
    .companionOk = 1,
};
