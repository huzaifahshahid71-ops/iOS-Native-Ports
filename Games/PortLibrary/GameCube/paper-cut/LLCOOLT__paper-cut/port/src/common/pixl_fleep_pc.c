/* Fleep, a full partner of its own (Pixls v2: the framework in
 * port/include/port/pixl.h).
 * Owned by its Pixl writer: only this file, port/assets/lang/<code>/pixl-fleep.txt and its rows change for it.
 *
 * In Super Paper Mario, Fleep makes a mystical frame and flips whatever is inside it; a flipped foe goes dizzy.
 * Here he wears Flurrie's place (rank, HP, menus) and never shows anything of hers:
 * - the field (partner button): he darts in front of Mario's face (A_1), holds a frame ahead of him (A_2) and flips
 *   what is inside: his own hidden panels (PIXL_GATE_FLIP), the paper covers Flurrie's gust would open
 *   (pixlEmitBreath: one flip clears one), and a foe, which turns over and starts the battle dizzy with Mario's
 *   first strike (pixlFirstStrike);
 * - battle: Flip, Dizzy Flip, Flipside (Super) and Turnabout (Ultra), his own scripts on his own weapons.
 * His model is the linked disc's a/FRY_mekri: Z_1 S_1 W_1 R_1 N_1 T_1 A_1 (12 f, the snap) A_2 (40 f loop, holding
 * the frame) O_1 O_2. Sounds: SPM's MEKURI ones from the linked disc, else TTYD's (pixlSfx's second name). */
#include "evt/evt_cmd.h" /* before pixl.h: declares the pixlBtl* USER_FUNCs */
#include "port/pixl.h"

#include "battle/ac/ac_timing_a.h"
#include "battle/battle.h"
#include "battle/battle_ac.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/npcdrv.h"
#include "evt/evt_audience.h"
#include "evt/evt_snd.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mario_sbr.h"
#include "party.h"
#include "system.h"
#include "version.h"

#include <stddef.h>

/* ------------------------------------------------------------------------------------------------ the field */

#define FRAME_AHEAD 60.0f /* the frame's centre ahead of Mario */
#define FRAME_UP 40.0f    /* and up from his feet */
#define FRAME_R 70.0f     /* what it reaches */
#define DART_FRAMES 12    /* Fleep darts to Mario's face (A_1: 12 frames) */
#define FLIP_AT 20        /* the frame acts */
#define CLOSE_AT 44       /* it closes */
#define END_AT 50
#define LEAD_AHEAD 26.0f /* where Fleep floats while he holds it: ahead of Mario's face */
#define LEAD_UP 36.0f

/* Mario's facing as a move direction (mot_hammer's); a co-op companion's own (pixlFieldAnchor) */
static float facing(const PixlField* f) {
    return toMovedir2(pixlFieldDir(f, 1), 0.0f);
}

/* a point dist ahead of Mario, up from his feet (a companion: ahead of its own spot) */
static void ahead(const PixlField* f, float dist, float up, float out[3]) {
    float at[3];
    pixlFieldAnchor(f, at);
    movePos(&at[0], &at[2], dist, facing(f));
    out[0] = at[0];
    out[1] = at[1] + up;
    out[2] = at[2];
}

/* a foe in the frame that a flip can turn over: an active field enemy, visible, not a scripted one */
static NpcEntry* foeInFrame(const float c[3]) {
    NpcEntry* npc = npcNearDistCheck(c[0], c[1], c[2], FRAME_R);
    const s32 need = NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY | NPC_FLAG_HAS_BATTLE_INFO;
    if (npc == NULL || (npc->flags & need) != need) {
        return NULL;
    }
    if (npc->flags & (NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_FIELD_ATTACK)) {
        return NULL;
    }
    return npc;
}

static BattleWeapon sFleepFirstStrike;

/* iwork[0]: what the flip did (bits: 1 a gate, 2 a cover, 4 a foe); iwork[1]: the frame's flash;
 * work[0..2]: the frame's centre; work[3..5]: where Fleep started */
static int fleepStart(PixlField* f) {
    MarioWork* m = f->mario;
    if (m == NULL || f->party == NULL) {
        return 0;
    }
    ahead(f, FRAME_AHEAD, FRAME_UP, f->pos);
    f->work[0] = f->pos[0];
    f->work[1] = f->pos[1];
    f->work[2] = f->pos[2];
    f->work[3] = f->party->position.x;
    f->work[4] = f->party->position.y;
    f->work[5] = f->party->position.z;
    f->iwork[0] = 0;
    f->iwork[1] = -1;
    if (f->actor == 0) {
        marioKeyOff();
        marioChgPose("M_I_Y"); /* Mario presents (his own pose: the item hold-up) */
    }
    pixlFieldAnim(f, "A_1", 0);
    pixlFieldFx(f, PIXL_FX_STRETCH);
    pixlSfx("SFX_F_MEKURI_DRAW1", "SFX_DOOR_OPEN_TURN1");
    pixlLog(PIXL_FLEEP, "flip at %.0f %.0f %.0f", f->pos[0], f->pos[1], f->pos[2]);
    return 1;
}

static int fleepFrame(PixlField* f) {
    float lead[3];
    ahead(f, LEAD_AHEAD, LEAD_UP, lead);
    if (f->frame < DART_FRAMES) {
        /* the dart: eased from where he was to just ahead of Mario's face */
        float t = (float)(f->frame + 1) / (float)DART_FRAMES;
        t = t * (2.0f - t);
        f->party->position.x = f->work[3] + (lead[0] - f->work[3]) * t;
        f->party->position.y = f->work[4] + (lead[1] - f->work[4]) * t;
        f->party->position.z = f->work[5] + (lead[2] - f->work[5]) * t;
    } else {
        f->party->position.x = lead[0];
        f->party->position.y = lead[1];
        f->party->position.z = lead[2];
    }
    f->party->displayDirection = pixlFieldDir(f, 0);

    if (f->frame == DART_FRAMES) {
        /* the frame opens */
        pixlFieldAnim(f, "A_2", 1);
        pixlFieldFx(f, PIXL_FX_TILT_FWD);
        f->iwork[1] = pixlFxModel("EFF_light", "A_1", f->work, 1.6f, facing(f));
        pixlFxModelKeep(f->iwork[1]);
        pixlSfxAt(NULL, "SFX_ITEM_KIRAKIRA_FALL1", f->work);
    }
    if (f->frame == FLIP_AT) {
        NpcEntry* foe;
        if (pixlGateHit(PIXL_GATE_FLIP, f->work, FRAME_R) > 0) {
            f->iwork[0] |= 1;
            pixlLog(PIXL_FLEEP, "flipped a gate");
        }
        /* Flurrie's paper covers: the cover peels as its own capture does; what the player sees is the frame */
        if (pixlEmitBreath(f->work, facing(f))) {
            f->iwork[0] |= 2;
            pixlLog(PIXL_FLEEP, "a cover peeled");
        }
        foe = (f->iwork[0] == 0 && f->actor == 0) ? foeInFrame(f->work) : NULL; /* (a companion's: no battle) */
        if (foe != NULL) {
            f->iwork[0] |= 4;
            pixlSfxAt("SFX_F_MEKURI_TURN1", "SFX_ENM_TOGEZO_TURN1", f->work);
            pixlLog(PIXL_FLEEP, "flipped foe %s", foe->description);
            pixlFirstStrike(foe, &sFleepFirstStrike); /* the battle cuts the ability: fleepEnd still runs */
            return PIXL_RUN;
        }
        if (f->iwork[0] != 0) {
            pixlSfxAt(NULL, "SFX_ENM_TOGEZO_TURN2", f->work);
        } else {
            pixlLog(PIXL_FLEEP, "nothing to flip");
        }
    }
    if (f->frame == CLOSE_AT) {
        if (f->iwork[1] >= 0) {
            pixlFxModelEnd(f->iwork[1]);
            f->iwork[1] = -1;
        }
        pixlFieldAnim(f, NULL, 0);
        pixlFieldFx(f, PIXL_FX_NONE);
        if (f->actor == 0) {
            marioChgPose("M_S_1");
        }
    }
    return f->frame >= END_AT ? PIXL_DONE : PIXL_RUN;
}

static void fleepEnd(PixlField* f) {
    if (f->iwork[1] >= 0) {
        pixlFxModelEnd(f->iwork[1]);
        f->iwork[1] = -1;
    }
    pixlFieldAnim(f, NULL, 0);
    pixlFieldFx(f, PIXL_FX_NONE);
    if (f->actor == 0) {
        marioKeyOn();
    }
}

/* His panels: a paper-thin ? block standing edge-on (S_2) that flips face-on (A_2) and drops what it hid; the
 * flipped block stays. Coordinates are first guesses beside objects of the room's own script (fleep.md section 3);
 * a placement row fixes them. Windows: GSW(0) (Fleep exists only once Flurrie has joined, 87). */
static const PixlGate kGates[] = {
    /* hei_00: beside the ? block at 450 60 0 */
    {"hei_00", 0, PIXL_GATE_FLIP, 0, 0, 520.0f, 60.0f, -60.0f, 30.0f, 60.0f, 0.0f, 0.0f, "MOBJ_pera_hatena_block", "S_2",
     "A_2", 1, ITEM_FIRE_FLOWER, 87, -1, NULL},
    /* nok_00: beside the Save Block at 155 60 -60 */
    {"nok_00", 1, PIXL_GATE_FLIP, 0, 0, 225.0f, 60.0f, -60.0f, 30.0f, 60.0f, 0.0f, 0.0f, "MOBJ_pera_hatena_block", "S_2",
     "A_2", 1, ITEM_HONEY_SYRUP, 87, -1, NULL},
    /* gor_01: against the square's back wall: 30 coins */
    {"gor_01", 2, PIXL_GATE_FLIP, 0, 0, 0.0f, 60.0f, -250.0f, 30.0f, 60.0f, 0.0f, 0.0f, "MOBJ_pera_hatena_block", "S_2",
     "A_2", 1, -30, 87, -1, NULL},
    /* jin_00: on the hall's ground floor (0), under the Save Block's balcony (the balcony at 200 starts the Boos'
       swarm scene, so a panel there can't be reached in a test from a story-only state) */
    {"jin_00", 3, PIXL_GATE_FLIP, 0, 0, -430.0f, 60.0f, -60.0f, 30.0f, 60.0f, 0.0f, 0.0f, "MOBJ_pera_hatena_block",
     "S_2", "A_2", 1, ITEM_ULTRA_SHROOM, 178, -1, NULL},
    /* muj_01: beside the Save Block at 100 60 -25 */
    {"muj_01", 4, PIXL_GATE_FLIP, 0, 0, 170.0f, 60.0f, -25.0f, 30.0f, 60.0f, 0.0f, 0.0f, "MOBJ_pera_hatena_block", "S_2",
     "A_2", 1, ITEM_MAPLE_SYRUP, 230, -1, NULL},
    /* bom_01: beside the field Star Piece at -180 5 450 */
    {"bom_01", 5, PIXL_GATE_FLIP, 0, 0, -120.0f, 5.0f, 450.0f, 30.0f, 60.0f, 0.0f, 0.0f, "MOBJ_pera_hatena_block", "S_2",
     "A_2", 1, ITEM_SHOOTING_STAR, 352, -1, NULL},
};

/* ------------------------------------------------------------------------------------------------ battle */

static BattleWeapon sFlip, sFlipMiss, sDizzy, sDizzyWeak, sDizzyUltra, sSide1, sSide2, sSide3, sTurn, sTurnMiss;

static BattleUnit* unitOf(EventEntry* event, EvtWord arg) {
    return BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, arg)));
}

/* fleepPickByRank(LW out, PTR normal, PTR ultra): the Ultra-rank weapon at Ultra */
static USER_FUNC(fleepPickByRank) {
    EvtWord* a = event->args;
    (void)isFirstCall;
    evtSetValue(event, a[0], pixlRank(PIXL_FLEEP) >= 2 ? evtGetValue(event, a[2]) : evtGetValue(event, a[1]));
    return EVT_RETURN_DONE;
}

/* fleepUnveil(unit): a flipped stage shows hidden foes: Invisible ends */
static USER_FUNC(fleepUnveil) {
    BattleUnit* u = unitOf(event, event->args[0]);
    (void)isFirstCall;
    if (u != NULL && BtlUnit_CheckStatus(u, STATUS_INVISIBLE)) {
        BtlUnit_SetStatus(u, STATUS_INVISIBLE, 0, 0);
        pixlLog(PIXL_FLEEP, "Flipside showed a hidden foe");
    }
    return EVT_RETURN_DONE;
}

/* fleepTurnabout(unit, all, LW out count): the foe's boosts turned inside out (all: every one; else the first);
 * the count of what turned */
static USER_FUNC(fleepTurnabout) {
    BattleUnit* u = unitOf(event, event->args[0]);
    int all = evtGetValue(event, event->args[1]);
    int n = 0;
    s8 turns = 0, strength = 0;
    (void)isFirstCall;
    if (u == NULL) {
        evtSetValue(event, event->args[2], 0);
        return EVT_RETURN_DONE;
    }
    BtlUnit_GetStatus(u, STATUS_ATTACK_UP, &turns, &strength);
    if (turns > 0 && strength > 0 && (all || n == 0)) {
        BtlUnit_SetStatus(u, STATUS_ATTACK_UP, 0, 0);
        BtlUnit_SetStatus(u, STATUS_ATTACK_DOWN, turns, (s8)-strength);
        n++;
    }
    BtlUnit_GetStatus(u, STATUS_DEFENSE_UP, &turns, &strength);
    if (turns > 0 && strength > 0 && (all || n == 0)) {
        BtlUnit_SetStatus(u, STATUS_DEFENSE_UP, 0, 0);
        BtlUnit_SetStatus(u, STATUS_DEFENSE_DOWN, turns, (s8)-strength);
        n++;
    }
    BtlUnit_GetStatus(u, STATUS_HUGE, &turns, &strength);
    if (turns > 0 && (all || n == 0)) {
        BtlUnit_SetStatus(u, STATUS_HUGE, 0, 0);
        BtlUnit_SetStatus(u, STATUS_TINY, turns, (s8)(strength > 0 ? -strength : -1));
        n++;
    }
    BtlUnit_GetStatus(u, STATUS_FAST, &turns, &strength);
    if (turns > 0 && (all || n == 0)) {
        BtlUnit_SetStatus(u, STATUS_FAST, 0, 0);
        BtlUnit_SetStatus(u, STATUS_SLOW, turns, 0);
        n++;
    }
    BtlUnit_GetStatus(u, STATUS_CHARGE, &turns, &strength);
    if (strength > 0 && (all || n == 0)) {
        BtlUnit_SetStatus(u, STATUS_CHARGE, 0, 0);
        n++;
    }
    if (BtlUnit_CheckStatus(u, STATUS_INVISIBLE) && (all || n == 0)) {
        BtlUnit_SetStatus(u, STATUS_INVISIBLE, 0, 0);
        n++;
    }
    if (BtlUnit_CheckStatus(u, STATUS_ELECTRIC) && (all || n == 0)) {
        BtlUnit_SetStatus(u, STATUS_ELECTRIC, 0, 0);
        n++;
    }
    if (BtlUnit_CheckStatus(u, STATUS_DODGY) && (all || n == 0)) {
        BtlUnit_SetStatus(u, STATUS_DODGY, 0, 0);
        n++;
    }
    pixlLog(PIXL_FLEEP, "Turnabout turned %d boost(s)%s", n, all ? " (all)" : "");
    evtSetValue(event, event->args[2], n);
    return EVT_RETURN_DONE;
}

/* the start of a move: its target(s), the weapon (LW(12)) declared at one or all, the cost paid */
#define FLEEP_BEGIN(declare)                                                                                \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                                                            \
    IF_INT_EQUAL(LW(3), -1)                                                                                 \
        GOTO(99)                                                                                            \
    END_IF                                                                                                  \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))                                          \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                                                               \
    declare                                                                                                 \
    CALL(btlevtcmd_WaitGuardMove)                                                                           \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)                                                     \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
#define FLEEP_ONE CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
#define FLEEP_ALL CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)

/* the end: home, standing, the badges' after-attack effects, the wait */
#define FLEEP_END                                                                                           \
    LABEL(90)                                                                                               \
    CALL(btlevtcmd_StopAC)                                                                                  \
    CALL(evt_btl_camera_set_mode, 0, 0)                                                                     \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                              \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)                                                            \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("W_1"), 1)                                                         \
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))                                          \
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))                                                \
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)                              \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)                                                                  \
    LABEL(99)                                                                                               \
    CALL(evt_audience_ap_recovery)                                                                          \
    CALL(btlevtcmd_InviteApInfoReport)                                                                      \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)                                                       \
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)                                                            \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                           \
    RETURN

/* to the target's front at its height (he flies: any target is in reach) */
#define FLEEP_GO_TO_TARGET                                                                                  \
    CALL(evt_btl_camera_set_mode, 0, 11)                                                                    \
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))                            \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 2)                                                              \
    CALL(evt_btl_camera_set_zoom, 0, 200)                                                                   \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)                                                         \
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))                                            \
    CALL(btlevtcmd_GetWidth, LW(3), LW(5))                                                                  \
    DIVIDE(LW(5), 2)                                                                                        \
    ADD(LW(5), 30)                                                                                          \
    CALL(btlevtcmd_FaceDirectionSub, LW(3), LW(0), LW(5))                                                   \
    ADD(LW(2), 5)                                                                                           \
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))                                                \
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)                              \
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), -1, 16, LW(0))                         \
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(0))                                               \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("S_1"), 1)

/* a timed press (the standard A timing: AC 1) */
#define FLEEP_AC_TIMED                                                                                      \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                         \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                   \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
#define FLEEP_AC_TIMED_WINDOW                                                                               \
    CALL(pixlBtlAcPress, BTL_UNIT_SELF)                                                                     \
    CALL(btlevtcmd_ResultAC)

/* the rating, when the command went well (LW(6) the prize level) */
#define FLEEP_RATING                                                                                        \
    CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))                                                       \
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))                                            \
    CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))                                             \
    CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))

/* the hit with weapon LW(12) on LW(3)/LW(4); a dodge plays the foe's avoid (LW(5) the pre-check, 1 a hit) */
#define FLEEP_HIT(flags)                                                                                    \
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))        \
    IF_INT_NOT_EQUAL(LW(5), 1)                                                                              \
        IF_INT_EQUAL(LW(5), 3)                                                                              \
            CALL(btlevtcmd_StartAvoid, LW(3), 38)                                                           \
        END_IF                                                                                              \
        IF_INT_EQUAL(LW(5), 6)                                                                              \
            CALL(btlevtcmd_StartAvoid, LW(3), 39)                                                           \
        END_IF                                                                                              \
        IF_INT_EQUAL(LW(5), 2)                                                                              \
            CALL(btlevtcmd_StartAvoid, LW(3), 40)                                                           \
        END_IF                                                                                              \
    ELSE                                                                                                    \
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | (flags), LW(9)) \
    END_IF

/* the foe's paper turns over in the frame: a whole turn about Y (LW(3) the foe) */
#define FLEEP_TURN_FOE                                                                                      \
    SET_VALUE(LW(0), 0)                                                                                     \
    LOOP(10)                                                                                                \
        ADD(LW(0), 36)                                                                                      \
        CALL(btlevtcmd_SetRotate, LW(3), 0, LW(0), 0)                                                       \
        WAIT_FRAMES(1)                                                                                      \
    END_LOOP                                                                                                \
    CALL(btlevtcmd_SetRotate, LW(3), 0, 0, 0)

/* Flip (0 FP): one foe anywhere; the frame closes on it (press A as it fits); a Nice flips a shelled foe and drops
 * a flying one, a miss is a light hit with no flip */
static EVT_BEGIN(sFlipEvt)
    FLEEP_BEGIN(FLEEP_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Flip"))
    FLEEP_GO_TO_TARGET
    FLEEP_AC_TIMED
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_DOOR_OPEN_TURN1"))
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_STRETCH)
    CALL(btlevtcmd_StartAC, 1)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_TILT_FWD)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(pixlBtlFxModel, BTL_UNIT_SELF, PTR("EFF_light"), PTR("A_1"), LW(0), LW(1), LW(2), FLOAT(1.2f))
    FLEEP_AC_TIMED_WINDOW
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ENM_TOGEZO_TURN1"))
        FLEEP_TURN_FOE
        FLEEP_HIT(DAMAGE_FLAG_AC_SUCCESS)
        IF_INT_EQUAL(LW(5), 1)
            FLEEP_RATING
        END_IF
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Flip: Nice, flipped"))
    ELSE
        SET_VALUE(LW(12), PTR(&sFlipMiss))
        FLEEP_HIT(0)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Flip: missed"))
    END_IF
    WAIT_FRAMES(20)
    FLEEP_END
EVT_END()

/* Dizzy Flip (3 FP): one foe; press the buttons as they appear (AC 10, Veil's kind) while the frame spins the foe;
 * a good command leaves it Dizzy (2 turns, 3 at Ultra), a bad one only maybe for a turn */
static EVT_BEGIN(sDizzyEvt)
    FLEEP_BEGIN(FLEEP_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Dizzy Flip"))
    FLEEP_GO_TO_TARGET
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-3)
        SET_VALUE(LW(0), 420)
        CASE_EQUAL(-2)
        SET_VALUE(LW(0), 330)
        CASE_EQUAL(-1)
        SET_VALUE(LW(0), 270)
        CASE_EQUAL(0)
        SET_VALUE(LW(0), 240)
        CASE_EQUAL(1)
        SET_VALUE(LW(0), 200)
        CASE_EQUAL(2)
        SET_VALUE(LW(0), 160)
        CASE_DEFAULT
        SET_VALUE(LW(0), 120)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, LW(0), 1, 5, -2, 5, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 10, 1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2"), 1)
    CALL(btlevtcmd_StartAC, 1)
    /* the foe spins in the frame while the buttons run */
    BEGIN_INLINE_EVENT
        SET_VALUE(LW(0), 0)
        LOOP(60)
            ADD(LW(0), 30)
            CALL(btlevtcmd_SetRotate, LW(3), 0, LW(0), 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, LW(3), 0, 0, 0)
    END_INLINE_EVENT
    CALL(btlevtcmd_ResultAC)
    WAIT_FRAMES(6)
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CALL(fleepPickByRank, LW(12), PTR(&sDizzy), PTR(&sDizzyUltra))
        CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ENM_TOGEZO_TURN2"))
        FLEEP_HIT(DAMAGE_FLAG_AC_SUCCESS)
        IF_INT_EQUAL(LW(5), 1)
            FLEEP_RATING
        END_IF
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_2"), 1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Dizzy Flip: Nice"))
        WAIT_FRAMES(24)
    ELSE
        SET_VALUE(LW(12), PTR(&sDizzyWeak))
        FLEEP_HIT(0)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Dizzy Flip: missed"))
    END_IF
    WAIT_FRAMES(16)
    FLEEP_END
EVT_END()

/* one snap of Flipside's frame (LW(15) counts the good ones; LW(6..8) where Fleep is) */
#define FLEEP_SNAP                                                                                          \
    FLEEP_AC_TIMED                                                                                          \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)                                                         \
    CALL(btlevtcmd_StartAC, 1)                                                                              \
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)                                                                    \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2"), 1)                                                         \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN)                                                            \
    FLEEP_AC_TIMED_WINDOW                                                                                   \
    CALL(btlevtcmd_GetResultAC, LW(0))                                                                      \
    IF_BITS_SET(LW(0), 2)                                                                                   \
        ADD(LW(15), 1)                                                                                      \
        CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_DOOR_OPEN_TURN1"))                                      \
        CALL(pixlBtlFxModel, BTL_UNIT_SELF, PTR("EFF_light"), PTR("A_1"), LW(6), LW(7), LW(8), FLOAT(2.5f)) \
    END_IF                                                                                                  \
    CALL(btlevtcmd_StopAC)                                                                                  \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)                                                            \
    WAIT_FRAMES(6)

/* Flipside (Super, 5 FP): every foe; three frame snaps (A in time, each); the stage turns over like a page:
 * 1 to every foe (2 with two snaps landed, and a chance of Dizzy with all three), shelled foes flipped, flying
 * ones dropped, hidden ones shown */
static EVT_BEGIN(sSideEvt)
    FLEEP_BEGIN(FLEEP_ALL)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Flipside"))
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_zoom, 0, 350)
    /* to the stage's middle, a little up */
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)
    SET_VALUE(LW(6), 0)
    SET_VALUE(LW(7), 60)
    SET_VALUE(LW(8), 0)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(6), LW(7), LW(8), 0, -1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("S_1"), 1)
    SET_VALUE(LW(15), 0)
    FLEEP_SNAP
    FLEEP_SNAP
    FLEEP_SNAP
    SWITCH(LW(15))
        CASE_LESS_OR_EQUAL(1)
        SET_VALUE(LW(12), PTR(&sSide1))
        CASE_EQUAL(2)
        SET_VALUE(LW(12), PTR(&sSide2))
        CASE_DEFAULT
        SET_VALUE(LW(12), PTR(&sSide3))
    END_SWITCH
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ENM_TOGEZO_TURN2"))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    LABEL(10)
    CALL(fleepUnveil, LW(3))
    FLEEP_TURN_FOE
    IF_INT_GREATER_OR_EQUAL(LW(15), 2)
        FLEEP_HIT(DAMAGE_FLAG_AC_SUCCESS)
    ELSE
        FLEEP_HIT(0)
    END_IF
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    IF_INT_NOT_EQUAL(LW(3), -1)
        GOTO(10)
    END_IF
    IF_INT_GREATER_OR_EQUAL(LW(15), 2)
        CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
        FLEEP_RATING
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Flipside: Nice"))
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Flipside: weak"))
    END_IF
    WAIT_FRAMES(20)
    FLEEP_END
EVT_END()

/* Turnabout (Ultra, 6 FP): one foe; hold A and let go in the gauge's top (the gauge command); a Nice turns every
 * boost it has inside out, a miss only the first and leaves it Dizzy a turn */
static EVT_BEGIN(sTurnEvt)
    FLEEP_BEGIN(FLEEP_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Turnabout"))
    FLEEP_GO_TO_TARGET
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcSetFlag, 41)
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-3)
        SET_VALUE(LW(0), 3)
        SET_VALUE(LW(1), 50)
        CASE_EQUAL(-2)
        SET_VALUE(LW(0), 4)
        SET_VALUE(LW(1), 80)
        CASE_EQUAL(-1)
        SET_VALUE(LW(0), 5)
        SET_VALUE(LW(1), 100)
        CASE_EQUAL(0)
        SET_VALUE(LW(0), 7)
        SET_VALUE(LW(1), 100)
        CASE_EQUAL(1)
        SET_VALUE(LW(0), 8)
        SET_VALUE(LW(1), 110)
        CALL(btlevtcmd_AcSetFlag, 49)
        CASE_EQUAL(2)
        SET_VALUE(LW(0), 10)
        SET_VALUE(LW(1), 120)
        CALL(btlevtcmd_AcSetFlag, 49)
        CASE_DEFAULT
        SET_VALUE(LW(0), 12)
        SET_VALUE(LW(1), 130)
        CALL(btlevtcmd_AcSetFlag, 49)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, 1, 240, 178, LW(0), LW(1), 100, 1, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetGaugeParam, 34, 68, 100, 100)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 6, 1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(btlevtcmd_StartAC, 1)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
    CALL(btlevtcmd_ResultAC)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(pixlBtlFxModel, BTL_UNIT_SELF, PTR("EFF_light"), PTR("A_1"), LW(0), LW(1), LW(2), FLOAT(1.5f))
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_ENM_TOGEZO_TURN1"))
    FLEEP_TURN_FOE
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        FLEEP_HIT(DAMAGE_FLAG_AC_SUCCESS)
        IF_INT_EQUAL(LW(5), 1)
            CALL(fleepTurnabout, LW(3), 1, LW(7))
            FLEEP_RATING
        END_IF
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_2"), 1)
        WAIT_FRAMES(24)
    ELSE
        SET_VALUE(LW(12), PTR(&sTurnMiss))
        FLEEP_HIT(0)
        IF_INT_EQUAL(LW(5), 1)
            CALL(fleepTurnabout, LW(3), 0, LW(7))
        END_IF
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    WAIT_FRAMES(16)
    FLEEP_END
EVT_END()

/* the weapons: the moves' numbers (damage by rank: weaponGetPowerFromPartyAttackLv's {miss, Nice} pairs for
 * Normal, Super, Ultra) */
#if VERSION >= VERSION_US
#define FLEEP_ICON 344
#else
#define FLEEP_ICON 336
#endif
#define FLEEP_TARGET_ONE                                                                                    \
    .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE | \
                        TARGET_CLASS_NO_SELF | TARGET_CLASS_SINGLE,                                         \
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE,                                                 \
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM
#define FLEEP_TARGET_ALL                                                                                    \
    .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE | \
                        TARGET_CLASS_NO_SELF,                                                               \
    .targetPropertyFlags = TARGET_PROP_START_OPPOSING_SIDE,                                                 \
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT | TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM
#define FLEEP_COMMON(tag, fp)                                                                               \
    .name = tag, .icon = FLEEP_ICON, .description = tag "_desc", .baseAccuracy = 100, .baseFpCost = fp,     \
    .reserved_14 = 1.0f, .stylishCommandMultiplier = 1, .reserved_19 = 1, .bingoSlotChance = 100,           \
    .reserved_1B = 50, .element = ELEMENT_NORMAL, .reserved_6F = 2, .acLevel = 3,                           \
    .counterResistFlags = COUNTER_RESIST_PREEMPTIVE_SPIKY | COUNTER_RESIST_FRONT_SPIKY | COUNTER_RESIST_TOP_SPIKY | \
                          COUNTER_RESIST_FIERY | COUNTER_RESIST_ICY | COUNTER_RESIST_POISON | COUNTER_RESIST_ELECTRIC
#define FLEEP_SPECIAL                                                                                       \
    (SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_USABLE_IF_CONFUSED | \
     SPECIAL_UNGUARDABLE)

static BattleWeapon sFlip = {
    FLEEP_COMMON("pixl_fleep_flip", 0), FLEEP_TARGET_ONE,
    .hpDamageFn = weaponGetPowerFromPartyAttackLv, .hpDamageWork = {1, 2, 1, 3, 2, 4, 0, 0},
    .damagePattern = 10, .acHelpMsg = "pixl_ac_press",
    .special = FLEEP_SPECIAL | SPECIAL_FLIPS_SHELLED | SPECIAL_GROUNDS_WINGED,
    .attackEvtScript = sFlipEvt, .stageEffectRates = {0, 0, 0, 100, 0, 5, 2, 0, 0, 0, 0, 0},
};
/* a missed Flip: a light hit, no flip (never in a menu: the script swaps it in) */
static BattleWeapon sFlipMiss = {
    FLEEP_COMMON("pixl_fleep_flip", 0), FLEEP_TARGET_ONE,
    .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {1, 0, 0, 0, 0, 0, 0, 0},
    .damagePattern = 10, .special = FLEEP_SPECIAL, .attackEvtScript = sFlipEvt,
};
static BattleWeapon sDizzy = {
    FLEEP_COMMON("pixl_fleep_dizzy", 3), FLEEP_TARGET_ONE,
    .acHelpMsg = "pixl_ac_buttons", .special = FLEEP_SPECIAL | SPECIAL_ALWAYS_HITS,
    .dizzyChance = 100, .dizzyTime = 2, .attackEvtScript = sDizzyEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 5, 2, 0, 0, 0, 0, 0},
};
static BattleWeapon sDizzyUltra = {
    FLEEP_COMMON("pixl_fleep_dizzy", 3), FLEEP_TARGET_ONE,
    .acHelpMsg = "pixl_ac_buttons", .special = FLEEP_SPECIAL | SPECIAL_ALWAYS_HITS,
    .dizzyChance = 100, .dizzyTime = 3, .attackEvtScript = sDizzyEvt,
};
static BattleWeapon sDizzyWeak = {
    FLEEP_COMMON("pixl_fleep_dizzy", 3), FLEEP_TARGET_ONE,
    .special = FLEEP_SPECIAL, .dizzyChance = 40, .dizzyTime = 1, .attackEvtScript = sDizzyEvt,
};
static BattleWeapon sSide1 = {
    FLEEP_COMMON("pixl_fleep_side", 5), FLEEP_TARGET_ALL,
    .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {1, 0, 0, 0, 0, 0, 0, 0},
    .damagePattern = 10, .acHelpMsg = "pixl_ac_press",
    .special = FLEEP_SPECIAL | SPECIAL_FLIPS_SHELLED | SPECIAL_GROUNDS_WINGED, .attackEvtScript = sSideEvt,
    .stageEffectRates = {0, 20, 20, 100, 20, 10, 2, 5, 10, 0, 0, 0},
};
static BattleWeapon sSide2 = {
    FLEEP_COMMON("pixl_fleep_side", 5), FLEEP_TARGET_ALL,
    .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {2, 0, 0, 0, 0, 0, 0, 0},
    .damagePattern = 10, .special = FLEEP_SPECIAL | SPECIAL_FLIPS_SHELLED | SPECIAL_GROUNDS_WINGED,
    .attackEvtScript = sSideEvt,
};
static BattleWeapon sSide3 = {
    FLEEP_COMMON("pixl_fleep_side", 5), FLEEP_TARGET_ALL,
    .hpDamageFn = weaponGetPowerDefault, .hpDamageWork = {2, 0, 0, 0, 0, 0, 0, 0},
    .damagePattern = 10, .special = FLEEP_SPECIAL | SPECIAL_FLIPS_SHELLED | SPECIAL_GROUNDS_WINGED,
    .dizzyChance = 50, .dizzyTime = 1, .attackEvtScript = sSideEvt,
};
static BattleWeapon sTurn = {
    FLEEP_COMMON("pixl_fleep_turn", 6), FLEEP_TARGET_ONE,
    .acHelpMsg = "pixl_ac_fill", .special = FLEEP_SPECIAL | SPECIAL_ALWAYS_HITS,
    .attackEvtScript = sTurnEvt, .stageEffectRates = {0, 0, 0, 100, 0, 5, 2, 0, 0, 0, 0, 0},
};
static BattleWeapon sTurnMiss = {
    FLEEP_COMMON("pixl_fleep_turn", 6), FLEEP_TARGET_ONE,
    .special = FLEEP_SPECIAL | SPECIAL_ALWAYS_HITS, .dizzyChance = 100, .dizzyTime = 1, .attackEvtScript = sTurnEvt,
};
/* the field flip's first strike: the foe starts Dizzy (1 turn), no damage */
static BattleWeapon sFleepFirstStrike = {
    FLEEP_COMMON("pixl_fleep_flip", 0), FLEEP_TARGET_ONE,
    .special = FLEEP_SPECIAL | SPECIAL_ALWAYS_HITS, .dizzyChance = 100, .dizzyTime = 1, .attackEvtScript = sFlipEvt,
};

/* Flurrie's kinds drawn as Fleep (over the shared alias table) */
static const PixlAnimMap kAnims[] = {
    {"S", "S_1", PIXL_FX_BOB},   {"Z", "S_1", PIXL_FX_BOB},   {"W", "W_1", 0},  {"R", "R_1", 0},
    {"F", "W_1", 0},             {"J", "W_1", 0},             {"T", "T_1", 0},  {"I", "T_1", 0},
    {"N", "N_1", PIXL_FX_SWAY},  {"A", "A_2", 0},             {"D", "S_1", PIXL_FX_FLINCH},
    {"G", "S_1", 0},             {"C", "S_1", PIXL_FX_SHAKE}, {"O", "O_2", 0},  {"U", "O_2", 0},
    {"X", "O_2", 0},             {"Y", "O_2", 0},
};

const PixlDef gPixl_fleep = {
    .which = PIXL_FLEEP,
    .name = "fleep",
    .fieldMode = PIXL_FIELD_OWN,
    .fieldStart = fleepStart,
    .fieldFrame = fleepFrame,
    .fieldEnd = fleepEnd,
    .gates = kGates,
    .gateCount = sizeof(kGates) / sizeof(kGates[0]),
    .moves = {
        {"pixl_fleep_flip", "Flip", "Flip one foe in a frame. Flips shelled foes and drops flying ones.", &sFlip},
        {"pixl_fleep_dizzy", "Dizzy Flip", "Spin a foe in the frame until it's too dizzy to act.", &sDizzy},
        {"pixl_fleep_side", "Flipside", "Flip the whole stage over. Hits every foe and shows hidden ones.", &sSide1},
        {"pixl_fleep_turn", "Turnabout", "Turn a foe's boosts inside out: its strength becomes weakness.", &sTurn},
    },
    .anims = kAnims,
    .animCount = sizeof(kAnims) / sizeof(kAnims[0]),
    .helpEn = "A Pixl who flips the very paper of the world. Whatever hides behind a sheet turns right over.",
    .fieldHelpEn = "Make a frame and flip what's inside: paper covers, hidden panels, and foes, who end up dizzy.",
    /* players 3 and 4: the frame ahead of the companion's own spot (Mario keeps his control, no pose of his); a foe
       in it isn't flipped into a battle (the first act is the partner's) */
    .companionOk = 1,
};
