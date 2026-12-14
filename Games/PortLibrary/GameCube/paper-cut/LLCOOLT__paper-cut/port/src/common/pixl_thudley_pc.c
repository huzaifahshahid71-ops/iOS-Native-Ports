/* Thudley, a full partner of its own (Pixls v2: the framework in
 * port/include/port/pixl.h).
 * Owned by its Pixl writer: only this file, port/assets/lang/<code>/pixl-thudley.txt and its rows change for it.
 *
 * Super Paper Mario's Thudley is the ground-pounding Pixl, an ex-wrestler: he flattens foes and pounds posts in.
 * He never slides or flies sideways: he goes up, and he comes down.
 * - the field: the partner button: he hops up over a spot in front of Mario, hangs, drops and lands with a thud:
 *   posts (SPM's MOBJ_hip_kui) and thud switches (MOBJ_zun_sui) there are his gates; he wears Bobbery's place (the
 *   spread: was Koops'), so his thud shakes down the walls Bobbery's blast would (pixlEmitBlast:
 *   the host contract); with Super Boots, floor panels as Mario's own spin jump (pixlEmitSpinJump); a field foe in
 *   the shock ring starts the battle with his First Strike.
 * - battle: Thud, Body Press, Quake Thud (Super), Stake Drive (Ultra).
 * His model (FRY_hipat) animations, read from the disc's keyframes: A_1 take-off (thins, rises), A_2 the drop loop
 * (squash flicker), A_3 the impact (flat to half height, then a tall rebound). */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "evt/evt_cmd.h" /* before pixl.h: declares the pixlBtl* USER_FUNCs */
#include "port/pixl.h"

#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/hitdrv.h"
#include "driver/npcdrv.h"
#include "eff/eff_kemuri.h"
#include "evt/evt_audience.h"
#include "evt/evt_cam.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "mario/mario.h"
#include "mario/mario_motion.h"
#include "mario/mario_pouch.h"
#include "mario/mario_sbr.h"
#include "party.h"
#include "system.h"

/* ================================================================ the field: Thud */

enum {
    TD_UP = 0, /* the hop up over the spot */
    TD_HANG,   /* a wrestler's pause at the top */
    TD_DROP,   /* down, faster and faster */
    TD_IMPACT, /* A_3 on the floor */
    TD_BACK,   /* back behind Mario */
};

#define TD_AHEAD 36.0f   /* the spot: this far in front of Mario */
#define TD_HEIGHT 70.0f  /* how high over it he goes */
#define TD_UP_FRAMES 10
#define TD_HANG_FRAMES 6
#define TD_GATE_SNAP 40.0f
#define TD_RING 90.0f    /* the shock ring: foes in it are struck first */

/* the field first strike of the thud: 2, pierces, flips a shelled foe */
static BattleWeapon sWeaponFieldThud = {
    .name = "pixl_thudley_thud",
    .description = "pixl_thudley_thud_desc",
    .baseAccuracy = 100,
    .reserved_14 = 1.0f,
    .stylishCommandMultiplier = 1,
    .reserved_19 = 1,
    .reserved_1B = 1,
    .hpDamageFn = weaponGetPowerDefault,
    .hpDamageWork = {2},
    .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |
                        TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE,
    .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_FRONTMOST |
                           TARGET_PROP_START_OPPOSING_SIDE,
    .element = ELEMENT_NORMAL,
    .damagePattern = 1,
    .reserved_6F = 2,
    .special = SPECIAL_UNGUARDABLE | SPECIAL_PIERCES_DEFENSE | SPECIAL_FLIPS_SHELLED,
    .counterResistFlags = COUNTER_RESIST_ALL,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
};

/* the game's own camera shake, as strong as its own fall (eff_fall: 0.03 bared black bands at the screen edges) */
static EVT_BEGIN(sThudShakeEvt)
    CALL(evt_cam_shake, 4, FLOAT(0.009765625f), FLOAT(0.009765625f), 300)
    RETURN
EVT_END()

static int sKeyOff; /* Mario's keys are off for the thud */

static float floorUnder(const float p[3], float fallback) {
    f32 hx, hy, hz, nx, ny, nz;
    f32 dist = 400.0f;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, p[0], p[1] + 10.0f, p[2], 0.0f, -1.0f, 0.0f) !=
        NULL) {
        return hy;
    }
    return fallback;
}

static void setPartyPos(PixlField* f, const float p[3]) {
    f->party->position.x = p[0];
    f->party->position.y = p[1];
    f->party->position.z = p[2];
}

/* the field foe on the ground nearest p within r (not one field attacks can't hit) */
static NpcEntry* npcInRing(const float p[3], float r) {
    NpcWork* wp = npcGetWorkPtr();
    NpcEntry* best = NULL;
    float bestD = r * r;
    s32 i;
    if (wp == NULL || wp->entries == NULL) {
        return NULL;
    }
    for (i = 0; i < wp->total; i++) {
        NpcEntry* n = &wp->entries[i];
        float dx, dz, d;
        if ((n->flags & (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY)) !=
            (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY)) {
            continue;
        }
        if (n->flags & (NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE | NPC_FLAG_NO_FIELD_ATTACK)) {
            continue;
        }
        if (n->position.y > p[1] + 40.0f || n->position.y < p[1] - 20.0f) { /* flying, or on another floor */
            continue;
        }
        dx = n->position.x - p[0];
        dz = n->position.z - p[2];
        d = dx * dx + dz * dz;
        if (d < bestD) {
            bestD = d;
            best = n;
        }
    }
    return best;
}

static int thudleyStart(PixlField* f) {
    float spot[3], from[3];
    const PixlGate* g;
    if (f->actor == 0 && marioChkJump()) {
        return 0; /* on the ground only: the buzzer */
    }
    /* (in front of Mario; a co-op companion's: in front of its own spot) */
    pixlFieldAnchor(f, from);
    spot[0] = from[0];
    spot[2] = from[2];
    movePos(&spot[0], &spot[2], TD_AHEAD, toMovedir(pixlFieldDir(f, 1)));
    spot[1] = from[1];
    if ((g = pixlGateNear(PIXL_GATE_POUND, spot, TD_GATE_SNAP)) != NULL) { /* a post or switch right there */
        spot[0] = g->x;
        spot[1] = g->y;
        spot[2] = g->z;
    }
    spot[1] = floorUnder(spot, from[1]);
    f->pos[0] = spot[0];
    f->pos[1] = spot[1];
    f->pos[2] = spot[2];
    f->work[0] = f->party->position.x; /* where the hop starts */
    f->work[1] = f->party->position.y;
    f->work[2] = f->party->position.z;
    f->work[3] = 2.0f; /* the drop's speed */
    f->iwork[1] = 0;
    f->step = TD_UP;
    f->party->displayDirection = pixlFieldDir(f, 1);
    if (f->actor == 0 && !sKeyOff) {
        marioKeyOff();
        sKeyOff = 1;
    }
    pixlFieldAnim(f, "A_1", 0);
    pixlFieldFx(f, PIXL_FX_STRETCH);
    pixlSfx("SE4_P_MARIO_HIPDROP_ROLL1", "SFX_PARTY_BATTLE_JUMP1");
    pixlLog(PIXL_THUDLEY, "up over %.0f %.0f %.0f%s", spot[0], spot[1], spot[2], g != NULL ? " (a gate)" : "");
    return 1;
}

static void impact(PixlField* f) {
    const float* p = f->pos;
    NpcEntry* n;
    int i, gates;
    for (i = 0; i < 8; i++) { /* the dust ring */
        const float a = (float)i * 0.785398f;
        effKemuri2Entry(0, p[0], p[1], p[2], 3.0f * sinf(a), 3.0f * cosf(a));
    }
    evtEntry(sThudShakeEvt, 0, 0);
    pixlSfxAt("SE4_P_MARIO_HIPDROP1", "SFX_BOSS_GANSU_HIPDROP1", p);
    gates = pixlGateHit(PIXL_GATE_POUND, p, 30.0f);
    if (gates > 0) {
        pixlLog(PIXL_THUDLEY, "gate pounded (%d)", gates);
    }
    if (pixlEmitBlast(p)) { /* the host contract: Bobbery's bomb walls in reach of the thud */
        pixlLog(PIXL_THUDLEY, "the thud shook a bomb wall down");
    }
    if (pixlEmitSpinJump(p, 100.0f)) { /* floor panels a spin jump reaches (the panel rules Mario's distance: 60 the full flip), Super Boots only */
        pixlLog(PIXL_THUDLEY, "floor panel (super boots)");
    }
    pixlLog(PIXL_THUDLEY, "thud at %.0f %.0f %.0f", p[0], p[1], p[2]);
    if (f->actor == 0 && (n = npcInRing(p, TD_RING)) != NULL) { /* (a co-op companion's thud starts no battle) */
        pixlLog(PIXL_THUDLEY, "%s in the ring: first strike", n->description);
        pixlFirstStrike(n, &sWeaponFieldThud);
    }
}

static int thudleyFrame(PixlField* f) {
    float at[3];
    f->iwork[1]++;
    switch (f->step) {
        case TD_UP: {
            float t = (float)f->iwork[1] / (float)TD_UP_FRAMES;
            float e;
            if (t > 1.0f) {
                t = 1.0f;
            }
            e = 1.0f - (1.0f - t) * (1.0f - t); /* ease out */
            at[0] = f->work[0] + (f->pos[0] - f->work[0]) * e;
            at[2] = f->work[2] + (f->pos[2] - f->work[2]) * e;
            at[1] = f->work[1] + (f->pos[1] + TD_HEIGHT - f->work[1]) * e;
            setPartyPos(f, at);
            if (f->iwork[1] >= TD_UP_FRAMES) {
                pixlFieldFx(f, PIXL_FX_SHAKE);
                f->step = TD_HANG;
                f->iwork[1] = 0;
            }
            break;
        }
        case TD_HANG:
            if (f->iwork[1] >= TD_HANG_FRAMES) {
                pixlFieldFx(f, PIXL_FX_NONE);
                pixlFieldAnim(f, "A_2", 1);
                f->step = TD_DROP;
                f->iwork[1] = 0;
            }
            break;
        case TD_DROP:
            at[0] = f->pos[0];
            at[2] = f->pos[2];
            at[1] = f->party->position.y - f->work[3];
            f->work[3] += 1.2f;
            if (at[1] <= f->pos[1]) {
                at[1] = f->pos[1];
                setPartyPos(f, at);
                pixlFieldAnim(f, "A_3", 0);
                pixlFieldFx(f, PIXL_FX_SQUASH);
                f->step = TD_IMPACT;
                f->iwork[1] = 0;
                impact(f); /* (a first strike ends the ability: fieldEnd runs) */
                break;
            }
            setPartyPos(f, at);
            break;
        case TD_IMPACT:
            if (f->iwork[1] >= 12) {
                pixlFieldFx(f, PIXL_FX_NONE);
                pixlFieldAnim(f, "W_1", 1);
                if (sKeyOff) {
                    marioKeyOn();
                    sKeyOff = 0;
                }
                f->work[0] = f->party->position.x;
                f->work[2] = f->party->position.z;
                f->step = TD_BACK;
                f->iwork[1] = 0;
            }
            break;
        case TD_BACK: {
            /* a heavy hop back to his follow spot behind Mario (a co-op companion: back where it stood) */
            float to[3], home[3], t = (float)f->iwork[1] / 14.0f;
            pixlFieldAnchor(f, home);
            to[0] = home[0];
            to[2] = home[2];
            if (f->actor == 0) {
                movePos(&to[0], &to[2], -24.0f, toMovedir(pixlFieldDir(f, 1)));
            }
            if (t > 1.0f) {
                t = 1.0f;
            }
            at[0] = f->work[0] + (to[0] - f->work[0]) * t;
            at[2] = f->work[2] + (to[2] - f->work[2]) * t;
            at[1] = floorUnder(at, home[1]) + 12.0f * 4.0f * t * (1.0f - t);
            setPartyPos(f, at);
            if (f->iwork[1] >= 14) {
                return PIXL_DONE;
            }
            break;
        }
        default:
            return PIXL_DONE;
    }
    return PIXL_RUN;
}

static void thudleyEnd(PixlField* f) {
    if (sKeyOff) {
        marioKeyOn();
        sKeyOff = 0;
    }
    pixlFieldFx(f, PIXL_FX_NONE);
    pixlFieldAnim(f, NULL, 0);
}

/* ================================================================ his gates: SPM's posts and thud switches
 * (first guesses from the room scripts; a placement row fixes the coordinates) */

#define TD_POST "MOBJ_hip_kui", "S_2", "M_2", 1
#define TD_SWITCH "MOBJ_zun_sui", "S_1", "A_1", 1

static const PixlGate kGates[] = {
    /* map, bit, kind, block, pad, x, y, z, r, h, rotY, scale, model, idle, solvedAnim, keepSolved, reward,
       storyMin, storyMax, solved */
    {"hei_04", 0, PIXL_GATE_POUND, 0, 0, 150.0f, 0.0f, -40.0f, 16.0f, 40.0f, 0.0f, 1.0f, TD_POST, ITEM_HONEY_SYRUP,
     STORY_STG5_18_01_BOBBERY_JOINS, -1, NULL},
    {"nok_00", 1, PIXL_GATE_POUND, 0, 0, -100.0f, 0.0f, 40.0f, 16.0f, 40.0f, 0.0f, 1.0f, TD_POST, -10,
     STORY_STG5_18_01_BOBBERY_JOINS, -1, NULL},
    {"gor_01", 2, PIXL_GATE_POUND, 0, 0, 150.0f, 0.0f, 150.0f, 18.0f, 20.0f, 0.0f, 1.0f, TD_SWITCH, -15,
     STORY_STG5_18_01_BOBBERY_JOINS, -1, NULL},
    {"gra_01", 3, PIXL_GATE_POUND, 0, 0, -100.0f, 0.0f, 0.0f, 16.0f, 40.0f, 0.0f, 1.0f, TD_POST, ITEM_SUPER_SHROOM,
     STORY_STG5_18_01_BOBBERY_JOINS, -1, NULL},
    {"muj_01", 4, PIXL_GATE_POUND, 0, 0, -60.0f, 0.0f, 120.0f, 16.0f, 40.0f, 0.0f, 1.0f, TD_POST, ITEM_COCONUT,
     STORY_STG5_18_01_BOBBERY_JOINS, -1, NULL},
    /* muj_02: on the sand by the pool (the pool, x 0..300 z < 20, was where -80 stood) */
    {"muj_02", 5, PIXL_GATE_POUND, 0, 0, 200.0f, 0.0f, 50.0f, 18.0f, 20.0f, 0.0f, 1.0f, TD_SWITCH, ITEM_COCONUT,
     STORY_STG5_18_01_BOBBERY_JOINS, -1, NULL},
    /* bom_04: on the snow above the path, west of the middle */
    {"bom_04", 6, PIXL_GATE_POUND, 0, 0, -220.0f, 5.0f, -75.0f, 16.0f, 40.0f, 0.0f, 1.0f, TD_POST, ITEM_LIFE_SHROOM,
     STORY_STG7_00_START, -1, NULL},
};

/* ================================================================ battle */

#define TD_TARGET_ONE                                                                                         \
    TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |             \
        TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE
#define TD_WEAPON_COMMON                                                                                      \
    .baseAccuracy = 100, .reserved_14 = 1.0f, .stylishCommandMultiplier = 1, .reserved_19 = 5,                \
    .bingoSlotChance = 100, .reserved_1B = 50, .hpDamageFn = weaponGetPowerFromPartyAttackLv,                 \
    .element = ELEMENT_NORMAL, .acLevel = 3, .reserved_6F = 2
#define TD_RESIST                                                                                             \
    COUNTER_RESIST_ELECTRIC | COUNTER_RESIST_ICY | COUNTER_RESIST_POISON | COUNTER_RESIST_PAYBACK |           \
        COUNTER_RESIST_HOLD_FAST
#define TD_SPECIAL SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE

/* Body Press by the gauge's level (the menu's weapon is level 1's numbers): {missed, good} x rank */
static BattleWeapon sWeaponPress2 = {
    .name = "pixl_thudley_press", .description = "pixl_thudley_press_desc", TD_WEAPON_COMMON,
    .hpDamageWork = {2, 4, 2, 5, 2, 6, 0, 0},
    .targetClassFlags = TD_TARGET_ONE,
    .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_JUMPLIKE |
                           TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 1,
    .special = TD_SPECIAL | SPECIAL_FLIPS_SHELLED,
    .counterResistFlags = TD_RESIST,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
};
static BattleWeapon sWeaponPress3 = {
    .name = "pixl_thudley_press", .description = "pixl_thudley_press_desc", TD_WEAPON_COMMON,
    .hpDamageWork = {2, 5, 2, 6, 2, 7, 0, 0},
    .targetClassFlags = TD_TARGET_ONE,
    .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_JUMPLIKE |
                           TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 1,
    .special = TD_SPECIAL | SPECIAL_FLIPS_SHELLED,
    .counterResistFlags = TD_RESIST,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
    .defChangeChance = 100, /* flattened: its defence down for a turn */
    .defChangeTime = 1,
    .defChangeStrength = -3,
};
/* Stake Drive's last thud on a good command: stuck (TTYD's Stop) for 2 turns */
static BattleWeapon sWeaponStakeLast = {
    .name = "pixl_thudley_stake", .description = "pixl_thudley_stake_desc", TD_WEAPON_COMMON,
    .hpDamageWork = {1, 2, 1, 2, 1, 2, 0, 0},
    .targetClassFlags = TD_TARGET_ONE,
    .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 1,
    .special = TD_SPECIAL | SPECIAL_PIERCES_DEFENSE,
    .counterResistFlags = TD_RESIST,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
    .stopChance = 100,
    .stopTime = 2,
};

/* the start: the target (LW(3), LW(4)), the weapon (LW(12)), declared, paid; the host's pose parked (its stay pose,
   whichever partner's place he wears) */
#define TD_BEGIN(declare)                                                                                     \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                                                              \
    IF_INT_EQUAL(LW(3), -1)                                                                                   \
        GOTO(99)                                                                                              \
    END_IF                                                                                                    \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))                                            \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                                                                 \
    declare CALL(btlevtcmd_WaitGuardMove)                                                                     \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)                                                       \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)                                                       \
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)
#define TD_ONE CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
#define TD_ALL CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)
#define TD_CAM_TARGET                                                                                         \
    CALL(evt_btl_camera_set_mode, 0, 11)                                                                      \
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))                              \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_set_zoom, 0, 250)

/* up over the target: the hop (A_1, stretch) to LW(1) + height over it, then the hang (shake); LW(0..2) := the top
   of the target (where he lands) */
#define TD_UP_OVER_TARGET(height, frames)                                                                     \
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))                                                        \
    CALL(btlevtcmd_GetHeight, LW(3), LW(6))                                                                   \
    ADD(LW(1), LW(6))                                                                                         \
    ADD(LW(2), 2)                                                                                             \
    SET_VALUE(LW(7), LW(1))                                                                                   \
    ADD(LW(7), height)                                                                                        \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)                                                           \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_STRETCH)                                                           \
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_PARTY_BATTLE_JUMP1"))                                         \
    CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(7), LW(2), frames, 0, 0, 0, -1)                     \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)                                                             \
    WAIT_FRAMES(6)                                                                                            \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)

/* the drop (A_2) onto LW(0..2) in frames */
#define TD_DROP(frames)                                                                                       \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2"), 1)                                                           \
    CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), frames, 0, 0, 0, -1)

/* the impact: A_3 flat, the dust, the shake, the sound */
#define TD_IMPACT                                                                                             \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3"), 0)                                                           \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SQUASH)                                                            \
    CALL(evt_btl_camera_shake_h, 0, 4, 0, 16, 13)                                                             \
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_BOSS_GANSU_HIPDROP1"))

#define TD_AVOID                                                                                              \
    IF_INT_EQUAL(LW(5), 3)                                                                                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 38)                                                                 \
    END_IF                                                                                                    \
    IF_INT_EQUAL(LW(5), 6)                                                                                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 39)                                                                 \
    END_IF                                                                                                    \
    IF_INT_EQUAL(LW(5), 2)                                                                                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 40)                                                                 \
    END_IF

#define TD_RATING                                                                                             \
    CALL(btlevtcmd_GetResultAC, LW(0))                                                                        \
    IF_BITS_SET(LW(0), 2)                                                                                     \
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))                                                     \
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))                                          \
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))                                           \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))                                                \
    ELSE                                                                                                      \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)                                                   \
    END_IF

/* home (a heavy hop), then the end */
#define TD_END                                                                                                \
    LABEL(90)                                                                                                 \
    CALL(btlevtcmd_StopAC)                                                                                    \
    CALL(evt_audience_ap_recovery)                                                                            \
    CALL(btlevtcmd_InviteApInfoReport)                                                                        \
    CALL(evt_btl_camera_set_mode, 0, 0)                                                                       \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)                                                              \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)                                                           \
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))                                            \
    CALL(btlevtcmd_JumpSetting, BTL_UNIT_SELF, 24, FLOAT(0.0f), FLOAT(0.7f))                                  \
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 24, -1)                                  \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3"), 0)                                                           \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SQUASH)                                                            \
    WAIT_FRAMES(12)                                                                                           \
    LABEL(99)                                                                                                 \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)                                                                    \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)                                                              \
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)                                      \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)                                                         \
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)                                                              \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                             \
    RETURN

/* the action commands (TTYD's own; every one is pad, keys, mouse and touch already) */
#define TD_AC_TIMED                                                                                           \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
#define TD_AC_TIMED_WINDOW                                                                                    \
    CALL(pixlBtlAcPress, BTL_UNIT_SELF)                                                                       \
    CALL(btlevtcmd_ResultAC)
#define TD_AC_HOLD_LEFT                                                                                       \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                    \
    SUBTRACT(LW(0), 3)                                                                                        \
    SWITCH(LW(0))                                                                                             \
        CASE_LESS_OR_EQUAL(-3)                                                                                \
        SET_VALUE(LW(0), 360)                                                                                 \
        SET_VALUE(LW(1), 100)                                                                                 \
        CASE_EQUAL(-2)                                                                                        \
        SET_VALUE(LW(0), 280)                                                                                 \
        SET_VALUE(LW(1), 150)                                                                                 \
        CASE_EQUAL(-1)                                                                                        \
        SET_VALUE(LW(0), 240)                                                                                 \
        SET_VALUE(LW(1), 200)                                                                                 \
        CASE_EQUAL(0)                                                                                         \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 250)                                                                                 \
        CASE_EQUAL(1)                                                                                         \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 360)                                                                                 \
        CASE_EQUAL(2)                                                                                         \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 600)                                                                                 \
        CASE_DEFAULT                                                                                          \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 960)                                                                                 \
    END_SWITCH                                                                                                \
    CALL(btlevtcmd_AcSetParamAll, 2, LW(0), 0, 1, LW(1), EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)               \
    CALL(btlevtcmd_AcSetFlag, 3)                                                                              \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 19, 1, 60)
#define TD_AC_MASH                                                                                            \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                    \
    SUBTRACT(LW(0), 3)                                                                                        \
    SWITCH(LW(0))                                                                                             \
        CASE_LESS_OR_EQUAL(-3)                                                                                \
        SET_VALUE(LW(0), 300)                                                                                 \
        SET_VALUE(LW(1), 20)                                                                                  \
        SET_VALUE(LW(2), 20)                                                                                  \
        CASE_EQUAL(-2)                                                                                        \
        SET_VALUE(LW(0), 270)                                                                                 \
        SET_VALUE(LW(1), 18)                                                                                  \
        SET_VALUE(LW(2), 22)                                                                                  \
        CASE_EQUAL(-1)                                                                                        \
        SET_VALUE(LW(0), 255)                                                                                 \
        SET_VALUE(LW(1), 17)                                                                                  \
        SET_VALUE(LW(2), 23)                                                                                  \
        CASE_EQUAL(0)                                                                                         \
        SET_VALUE(LW(0), 225)                                                                                 \
        SET_VALUE(LW(1), 16)                                                                                  \
        SET_VALUE(LW(2), 24)                                                                                  \
        CASE_EQUAL(1)                                                                                         \
        SET_VALUE(LW(0), 210)                                                                                 \
        SET_VALUE(LW(1), 15)                                                                                  \
        SET_VALUE(LW(2), 26)                                                                                  \
        CASE_EQUAL(2)                                                                                         \
        SET_VALUE(LW(0), 180)                                                                                 \
        SET_VALUE(LW(1), 14)                                                                                  \
        SET_VALUE(LW(2), 28)                                                                                  \
        CASE_DEFAULT                                                                                          \
        SET_VALUE(LW(0), 150)                                                                                 \
        SET_VALUE(LW(1), 13)                                                                                  \
        SET_VALUE(LW(2), 28)                                                                                  \
    END_SWITCH                                                                                                \
    CALL(btlevtcmd_AcSetParamAll, 1, LW(0), 178, LW(1), LW(2), 15, 46, EVT_NULLPTR)                           \
    CALL(btlevtcmd_AcSetGaugeParam, 45, 75, 100, 100)                                                         \
    CALL(btlevtcmd_AcSetFlag, 64)                                                                             \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 6, 1, 0)
/* press the button shown (Shade Fist's signal timing, its numbers) */
#define TD_AC_SIGNAL                                                                                          \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcSetParamAll, 1, 1, 40, 1, 2, 0, 3, 0)                                                    \
    CALL(btlevtcmd_AcSetFlag, 23)                                                                             \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 18, 1, 0)

/* --- slot 0: Thud (a drop on one foe, flying ones too (like Jump); press A as he lands; a good one pierces) */
static EVT_BEGIN(sThudEvt)
    TD_BEGIN(TD_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("thud"))
    TD_AC_TIMED
    TD_CAM_TARGET
    CALL(btlevtcmd_StartAC, 1)
    TD_UP_OVER_TARGET(80, 16)
    TD_DROP(6)
    TD_AC_TIMED_WINDOW
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 5) /* spikes on top: it hurts him, as a jump would */
        TD_IMPACT
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        GOTO(90)
    END_IF
    IF_INT_NOT_EQUAL(LW(5), 1)
        TD_AVOID
        CALL(btlevtcmd_GetHomePos, LW(3), LW(0), LW(1), LW(2)) /* (he lands on the floor beside it) */
        TD_IMPACT
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        GOTO(90)
    END_IF
    TD_IMPACT
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("thud: pierce"))
    ELSE
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    END_IF
    TD_RATING
    WAIT_FRAMES(12)
    TD_END
EVT_END()

/* --- slot 1: Body Press (mash A while he climbs; the higher, the harder; level 3 flattens it) */
static EVT_BEGIN(sBodyPressEvt)
    TD_BEGIN(TD_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("body press"))
    TD_CAM_TARGET
    TD_AC_MASH
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(3), LW(6))
    ADD(LW(1), LW(6))
    ADD(LW(2), 2)
    SET_VALUE(LW(7), LW(1))
    ADD(LW(7), 40)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_STRETCH)
    CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(7), LW(2), 14, 0, 0, 0, -1)
    CALL(btlevtcmd_StartAC, 1)
    /* he climbs with the gauge, a step at a time, shaking with effort */
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
    SET_VALUE(LW(9), 0)
    LOOP(12)
        CALL(btlevtcmd_AcGetOutputParam, 1, LW(8))
        SET_VALUE(LW(13), LW(8))
        DIVIDE(LW(13), 2) /* 0..50 more */
        ADD(LW(13), LW(7))
        CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(13), LW(2), 6, 0, 0, 0, -1)
        ADD(LW(9), 1)
        MODULO(LW(9), 3)
        IF_INT_EQUAL(LW(9), 0)
            CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
        END_IF
    END_LOOP
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_AcGetOutputParam, 1, LW(8))
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    TD_DROP(8)
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 5)
        TD_IMPACT
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        GOTO(90)
    END_IF
    IF_INT_NOT_EQUAL(LW(5), 1)
        TD_AVOID
        TD_IMPACT
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        GOTO(90)
    END_IF
    TD_IMPACT
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_CLEAR(LW(0), 2)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("press level 0"))
    ELSE
        IF_INT_GREATER_OR_EQUAL(LW(8), 100)
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), PTR(&sWeaponPress3), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
            CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("press level 3"))
        ELSE
            IF_INT_GREATER_OR_EQUAL(LW(8), 75)
                CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), PTR(&sWeaponPress2), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
                CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("press level 2"))
            ELSE
                CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
                CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("press level 1"))
            END_IF
        END_IF
    END_IF
    TD_RATING
    WAIT_FRAMES(12)
    TD_END
EVT_END()

/* --- slot 2: Quake Thud (from the top of the screen into the middle of the stage: every foe on the ground or the
   ceiling; hold the stick left and let go in the light, as he falls) */
static EVT_BEGIN(sQuakeThudEvt)
    TD_BEGIN(TD_ALL)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("quake thud"))
    CALL(evt_btl_camera_set_mode, 0, 0)
    TD_AC_HOLD_LEFT
    /* up and out of sight over the stage's middle */
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_STRETCH)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_PARTY_BATTLE_JUMP1"))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    SET_VALUE(LW(0), 0)
    SET_VALUE(LW(1), 260)
    CALL(btlevtcmd_DivePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 20, 0, 0, 0, -1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    WAIT_FRAMES(10)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    /* the fall */
    SET_VALUE(LW(1), 0)
    TD_DROP(10)
    TD_IMPACT
    CALL(evt_btl_camera_shake_h, 0, 8, 0, 30, 13)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_STG2_QUAKE1"))
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    SET_VALUE(LW(10), 0)
    LABEL(10)
    IF_INT_EQUAL(LW(3), -1)
        GOTO(20)
    END_IF
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 1)
        CALL(btlevtcmd_GetResultAC, LW(0))
        IF_BITS_SET(LW(0), 2)
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        ELSE
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
        END_IF
        ADD(LW(10), 1)
    ELSE
        TD_AVOID
    END_IF
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    GOTO(10)
    LABEL(20)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("quake hit"))
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), 0)
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    WAIT_FRAMES(20)
    TD_END
EVT_END()

/* --- slot 3: Stake Drive (three thuds in a row, the foe sinking each time; the signal command; all good: stuck) */
static EVT_BEGIN(sStakeDriveEvt)
    TD_BEGIN(TD_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("stake drive"))
    TD_CAM_TARGET
    TD_AC_SIGNAL
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 5)
        TD_UP_OVER_TARGET(60, 14)
        TD_DROP(6)
        TD_IMPACT
        CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        GOTO(90)
    END_IF
    IF_INT_NOT_EQUAL(LW(5), 1)
        TD_AVOID
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        GOTO(90)
    END_IF
    CALL(btlevtcmd_ResultAC)
    SET_VALUE(LW(11), 0)
    SET_FLOAT_VALUE(LW(9), FLOAT(1.0f))
    LABEL(30)
    ADD(LW(11), 1)
    TD_UP_OVER_TARGET(60, 12)
    TD_DROP(5)
    TD_IMPACT
    /* the foe sinks a little more each time */
    SUBTRACT_FLOAT(LW(9), FLOAT(0.15f))
    CALL(btlevtcmd_SetScale, LW(3), FLOAT(1.0f), LW(9), FLOAT(1.0f))
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_INT_LESS(LW(11), 3)
        IF_BITS_SET(LW(0), 2)
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_AC_SUCCESS, LW(5))
        ELSE
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), 0, LW(5))
        END_IF
        WAIT_FRAMES(8)
        GOTO(30)
    END_IF
    IF_BITS_SET(LW(0), 2)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), PTR(&sWeaponStakeLast), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("stake: stuck"))
    ELSE
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    END_IF
    TD_RATING
    WAIT_FRAMES(12)
    CALL(btlevtcmd_SetScale, LW(3), FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f))
    TD_END
EVT_END()

/* the menu's weapons: {missed, good} x Normal, Super, Ultra. Icon: 0 until the Pixls' move icons exist. */
static BattleWeapon sWeaponThud = {
    .name = "pixl_thudley_thud", .description = "pixl_thudley_thud_desc", TD_WEAPON_COMMON,
    .baseFpCost = 0,
    .hpDamageWork = {1, 2, 2, 3, 3, 4, 0, 0},
    .targetClassFlags = TD_TARGET_ONE,
    .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_JUMPLIKE |
                           TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 1,
    .acHelpMsg = "pixl_ac_press", /* (Headbonk's timed press) */
    .special = TD_SPECIAL | SPECIAL_PIERCES_DEFENSE | SPECIAL_FLIPS_SHELLED,
    .counterResistFlags = TD_RESIST,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
    .attackEvtScript = sThudEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 10, 5, 0, 0, 0, 0, 0},
};

static BattleWeapon sWeaponBodyPress = {
    .name = "pixl_thudley_press", .description = "pixl_thudley_press_desc", TD_WEAPON_COMMON,
    .baseFpCost = 3,
    .hpDamageWork = {1, 3, 1, 4, 1, 5, 0, 0},
    .targetClassFlags = TD_TARGET_ONE,
    .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_JUMPLIKE |
                           TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 1,
    .acHelpMsg = "pixl_ac_mash_a", /* (a mash) */
    .special = TD_SPECIAL | SPECIAL_FLIPS_SHELLED,
    .counterResistFlags = TD_RESIST,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
    .attackEvtScript = sBodyPressEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 10, 5, 0, 0, 0, 0, 0},
};

static BattleWeapon sWeaponQuakeThud = {
    .name = "pixl_thudley_quake", .description = "pixl_thudley_quake_desc", TD_WEAPON_COMMON,
    .baseFpCost = 5,
    .hpDamageWork = {1, 2, 2, 3, 2, 3, 0, 0},
    .targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |
                        TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_MULTIPLE,
    .targetPropertyFlags = TARGET_PROP_NO_FLOATING | TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 1,
    .acHelpMsg = "pixl_ac_left_gauge", /* (Shell Toss's hold-left-and-release) */
    .special = TD_SPECIAL | SPECIAL_FLIPS_SHELLED | SPECIAL_UNGUARDABLE,
    .counterResistFlags = COUNTER_RESIST_ALL,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
    .attackEvtScript = sQuakeThudEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 20, 10, 0, 0, 0, 0, 0},
};

static BattleWeapon sWeaponStakeDrive = {
    .name = "pixl_thudley_stake", .description = "pixl_thudley_stake_desc", TD_WEAPON_COMMON,
    .baseFpCost = 6,
    .hpDamageWork = {1, 2, 1, 2, 1, 2, 0, 0},
    .targetClassFlags = TD_TARGET_ONE,
    .targetPropertyFlags = TARGET_PROP_NO_CEILING | TARGET_PROP_JUMPLIKE |
                           TARGET_PROP_START_OPPOSING_SIDE,
    .damagePattern = 1,
    .acHelpMsg = "pixl_ac_signal", /* (Shade Fist's signal) */
    .special = TD_SPECIAL | SPECIAL_PIERCES_DEFENSE,
    .counterResistFlags = TD_RESIST,
    .targetWeightFlags = TARGET_WEIGHT_PREFER_FRONT,
    .attackEvtScript = sStakeDriveEvt,
    .stageEffectRates = {0, 0, 0, 100, 0, 10, 5, 0, 0, 0, 0, 0},
};

/* ================================================================ his look: the host's poses -> his animations */

/* Bobbery's place's poses by name first (unit_party_sanders.c's pose tables: his names have no prefix; the field's
   party_bomhei.c), then by kind letter */
static const PixlAnimMap kAnims[] = {
    {"D_1", "O_2", PIXL_FX_FLINCH}, /* hurt */
    {"D_2", "O_2", PIXL_FX_WOBBLE}, /* in peril / danger, poisoned */
    {"D_3", "O_2", PIXL_FX_SHAKE},
    {"D_4", "Z_1", PIXL_FX_KO},     /* stopped, frozen stiff; a failed escape */
    {"X_1", "O_2", PIXL_FX_WOBBLE}, /* dizzy, confused */
    {"N_1", "N_1", PIXL_FX_SWAY},   /* asleep */
    {"N_2", "N_1", PIXL_FX_SWAY},
    {"G_1", "A_3", 0},              /* guarding: he braces, flat */
    {"G_2", "A_3", 0},
    {"C_1", "S_1", 0},              /* waiting for a command */
    {"I_1", "T_1", 0},              /* using an item */
    {"O_1", "A_3", PIXL_FX_SQUASH}, /* appeal: a wrestler's stomp */
    {"A_3", "S_1", PIXL_FX_SHAKE},  /* Hold Fast's lit stance (pose_table_counter_sanders) */
    {"L_1", "A_1", PIXL_FX_SHAKE},  /* the field's lit fuse (party_bomhei.c): winding up */
    {"L_2", "A_1", PIXL_FX_SHAKE},
    {"S", "S_1", 0},
    {"Z", "S_1", 0},
    {"W", "W_1", 0},
    {"R", "R_1", 0},
    {"T", "T_1", 0},
    {"J", "A_1", PIXL_FX_STRETCH},      /* jumping: his take-off */
    {"F", "A_2", 0},                    /* falling: his drop */
    {"D", "O_2", PIXL_FX_FLINCH},
    {"N", "N_1", PIXL_FX_SWAY},
    {"Y", "A_3", PIXL_FX_SQUASH},       /* pleased, a win: a stomp */
    {"X", "A_3", PIXL_FX_SQUASH},       /* cheering */
    {"U", "T_1", 0},
    {"O", "O_2", 0},                    /* surprised */
    {"G", "A_3", 0},
    {"A", "A_1", 0},
};

/* the field thud's first strike plays his Thud with its own numbers (it had no script: pixlFirstStrike refused it,
   so a foe in the ring never started a battle) */
static void thudleyInit(void) {
    sWeaponFieldThud.attackEvtScript = sThudEvt;
}

const PixlDef gPixl_thudley = {
    .which = PIXL_THUDLEY,
    .name = "thudley",
    .fieldMode = PIXL_FIELD_OWN,
    .fieldStart = thudleyStart,
    .fieldFrame = thudleyFrame,
    .fieldEnd = thudleyEnd,
    .gates = kGates,
    .gateCount = sizeof(kGates) / sizeof(kGates[0]),
    .moves =
        {
            {"pixl_thudley_thud", "Thud", "Drop on an enemy. Pierces its defense.", &sWeaponThud},
            {"pixl_thudley_press", "Body Press", "Climb high and press one enemy flat.", &sWeaponBodyPress},
            {"pixl_thudley_quake", "Quake Thud", "Shake the whole stage: hits every enemy on the ground or ceiling.",
             &sWeaponQuakeThud},
            {"pixl_thudley_stake", "Stake Drive", "Pound an enemy into the floor three times; it may get stuck.",
             &sWeaponStakeDrive},
        },
    .anims = kAnims,
    .animCount = sizeof(kAnims) / sizeof(kAnims[0]),
    .helpEn = "Thudley pounds the ground: posts go in, foes go flat. A champion of girth.",
    .fieldHelpEn = "Thud the ground in front of Mario: pound posts in, strike foes first.",
    .init = thudleyInit,
    /* players 3 and 4: the thud in front of the companion's own spot (Mario keeps his control), posts, switches,
       floor panels and (the partner out in Bobbery's place) bomb walls; a foe in the ring starts no battle */
    .companionOk = 1,
};
