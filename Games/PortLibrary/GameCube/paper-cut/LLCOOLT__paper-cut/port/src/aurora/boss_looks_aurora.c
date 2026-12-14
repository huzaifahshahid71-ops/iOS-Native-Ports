/* The other games' bosses' moves in flight (port/include/port/boss_looks.h).
 *
 * Super Paper Mario's and Sticker Star's bosses (spm_bosses_aurora.c, ss_bosses_aurora.c) play their moves on their
 * own models' poses; a throw flies the disc's own model where it has one. Their move sweeps (spmb_sweep_*,
 * ssb_sweep_*: three stills of every move) showed what was left between the wind-up and the hit: nothing on the
 * screen for a breath, a wave, a quake or a magic shot with no model. These looks fill that gap from TTYD's own
 * effect library (its PM64 effects among them, as pm64_bosses_aurora.c's looks use: the same breath stream recoloured,
 * the shape spell's ball of magic, rubble, dust), fired once as the move lets go, each lasting about as long as
 * the move's flight. Damage, timing and rules are the moves' own; this only draws. */
#include "port/boss_looks.h"
#include "port/bossfx_check.h"

#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "eff/eff_hibashira.h"
#include "eff/n64/eff_akari_sflush_n64.h"
#include "eff/n64/eff_breath_fire_n64.h"
#include "eff/n64/eff_coin_n64.h"
#include "eff/n64/eff_explosion_n64.h"
#include "eff/n64/eff_fall_leaf_n64.h"
#include "eff/n64/eff_gareki_n64.h"
#include "eff/n64/eff_hokori_n64.h"
#include "eff/n64/eff_magic1_n64.h"
#include "eff/n64/eff_magic2_n64.h"
#include "eff/n64/eff_snow_dust_n64.h"
#include "eff/n64/eff_stardust_n64.h"

#include <stdio.h>

static const char* const kNames[BOSS_LOOK_COUNT] = {
    "none", "magic", "dark_orb", "fire", "ice_breath", "ink", "quake", "sweep", "rocks", "snow", "leaves",
    "sparkle", "dark_wave", "fire_pillar", "blast", "coins", "spells", "green_flame",
};

const char* portBossLookName(int look) {
    return look >= 0 && look < BOSS_LOOK_COUNT ? kNames[look] : "?";
}

int portBossLookArrival(int look) {
    switch (look) {
        case BOSS_LOOK_MAGIC:
        case BOSS_LOOK_DARK_ORB:
        case BOSS_LOOK_SPELLS: return 24;
        case BOSS_LOOK_FIRE: return 5; /* (Bowser's stream: in the nearest one's box 5 frames on) */
        case BOSS_LOOK_INK: return 13; /* (Gooper Blooper's: in the front one's box 12 to 14 frames on) */
        case BOSS_LOOK_ICE_BREATH: return 11; /* (Bonechill's: its frost in the target's box 11 frames on) */
        case BOSS_LOOK_ROCKS: return 29; /* (dropped from 150 over it: in the front one's box 30 frames on) */
        case BOSS_LOOK_LEAVES: return 12; /* (the lowest leaf in the front one's box 13 frames on) */
        case BOSS_LOOK_SNOW:
        case BOSS_LOOK_GREEN_FLAME: return 12;
        default: return 4;
    }
}

/* a point on a unit: `fwd` of its width in front of it (the way it faces), `up` of its height */
static void at(const BattleUnit* u, float fwd, float up, float out[3]) {
    const float face = u->faceDirection < 0 ? -1.0f : 1.0f;
    out[0] = u->position.x + face * (float)u->width * u->sizeMultiplier * fwd;
    out[1] = u->position.y + (float)u->height * u->sizeMultiplier * up;
    out[2] = u->position.z + 5.0f;
}

/* the n-th of the player's side standing (NULL past the last) */
static const BattleUnit* foe(int n) {
    int i;
    for (i = 0; _battleWorkPointer != NULL && i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = BattleGetUnitPtr(_battleWorkPointer, i);
        if (u != NULL && u->alliance == 0 && u->currentHp > 0 && !(u->attributeFlags & UNIT_ATTR_INACTIVE) &&
            n-- == 0) {
            return u;
        }
    }
    return NULL;
}

/* a breath stream (FIRE_BREATH's puffs, as pm64_bosses_aurora.c fxBreath) from a mouth to a point, in two colours
 * (NULL: its own fire) */
static void stream(const float a[3], const float b[3], float scale, int life, const int col[6]) {
    EffectEntry* e = effBreathFireN64Entry(2, 50, 1, life, a[0], a[1], a[2], b[0], b[1], b[2]);
    if (e != NULL && e->userdata != NULL) {
        EffBreathFireN64Work* w = (EffBreathFireN64Work*)e->userdata;
        int k;
        for (k = 0; col != NULL && k < 6; k++) {
            w->color[k] = col[k];
        }
        w->scale = w->initialScale = 0.04f;
        w->targetScale = scale;
        w->scaleRate = 0.025f;
    }
}

static const int kIce[6] = {220, 240, 255, 110, 180, 255};
static const int kInk[6] = {40, 30, 60, 90, 60, 120};
static const int kGreen[6] = {200, 255, 170, 40, 190, 60};

void portBossLookLand(int look, const BattleUnit* self, const BattleUnit* target) {
    int n;
    if (self == NULL || (look != BOSS_LOOK_SNOW && look != BOSS_LOOK_GREEN_FLAME)) {
        return;
    }
    portBossFxSeen(self); /* (its dust on the first one: what's seen as it lands) */
    for (n = 0;; n++) {
        const BattleUnit* u = target != NULL ? (n == 0 ? target : NULL) : foe(n);
        if (u == NULL) {
            break;
        }
        effHokoriN64Entry(2, 30, u->position.x, u->position.y, u->position.z + 5.0f);
    }
}

void portBossLook(int look, const BattleUnit* self, const BattleUnit* target) {
    float a[3], t[3];
    int n;
    if (self == NULL || look <= BOSS_LOOK_NONE || look >= BOSS_LOOK_COUNT) {
        return;
    }
    if (portBossLookArrival(look) <= 4) {
        portBossFxSeen(self); /* (put on its targets at once: what's seen on the first one now) */
    }
    printf("[bosslook] %s from kind %d\n", kNames[look], (int)self->currentKind);
    fflush(stdout);
    at(self, 0.35f, 0.6f, a);
    for (n = 0;; n++) {
        const BattleUnit* u = target != NULL ? (n == 0 ? target : NULL) : foe(n);
        if (u == NULL) {
            break;
        }
        t[0] = u->position.x;
        t[1] = u->position.y + (float)u->height * u->sizeMultiplier * 0.5f;
        t[2] = u->position.z + 5.0f;
        switch (look) {
            case BOSS_LOOK_MAGIC:
                effMagic1N64Entry(0, 24, a[0], a[1], a[2], t[0], t[1], t[2]);
                break;
            case BOSS_LOOK_DARK_ORB:
                /* (type 0, the ball that flies: type 2 stays where it starts, which the move checks caught) */
                effMagic1N64Entry(0, 24, a[0], a[1], a[2], t[0], t[1], t[2]);
                effMagic2N64Entry(1, 40, t[0], t[1], t[2], 1.0f);
                break;
            case BOSS_LOOK_FIRE:
                if (n == 0) {
                    /* (one stream over the whole side, to 40 past the farthest: as Bowser's) */
                    const BattleUnit* last = target != NULL ? target : foe(0);
                    int k;
                    for (k = 1; target == NULL && foe(k) != NULL; k++) {
                        last = foe(k);
                    }
                    t[0] = last->position.x - 40.0f;
                    stream(a, t, 1.8f, 48, NULL);
                }
                break;
            case BOSS_LOOK_ICE_BREATH:
                if (n == 0) {
                    t[0] -= 40.0f;
                    stream(a, t, 1.6f, 48, kIce);
                }
                effSnowDustN64Entry(1, 16, 60, u->position.x, t[1], t[2], 30.0f, 30.0f, 1.0f);
                break;
            case BOSS_LOOK_INK:
                stream(a, t, 1.2f, 40, kInk);
                break;
            case BOSS_LOOK_QUAKE:
            case BOSS_LOOK_SWEEP: {
                /* dust along the floor from its feet to theirs, a puff every 30 units */
                const float x0 = self->position.x, x1 = u->position.x;
                const float dx = x1 < x0 ? -30.0f : 30.0f;
                float x;
                int k = 0;
                for (x = x0 + dx; (dx < 0.0f ? x > x1 : x < x1) && k < 12; x += dx, k++) {
                    effHokoriN64Entry(look == BOSS_LOOK_QUAKE ? 2 : 1, 30, x, u->position.y, t[2]);
                }
                effHokoriN64Entry(2, 30, x1, u->position.y, t[2]);
                if (look == BOSS_LOOK_QUAKE) {
                    effGarekiN64Entry(0, x1, u->position.y + 10.0f, t[2], u->position.y);
                }
                break;
            }
            case BOSS_LOOK_ROCKS:
                effGarekiN64Entry(0, u->position.x, u->position.y + 150.0f, t[2], u->position.y);
                break;
            case BOSS_LOOK_SNOW:
                effSnowDustN64Entry(1, 24, 70, u->position.x, u->position.y + 60.0f, t[2], 40.0f, 60.0f, 1.2f);
                break;
            case BOSS_LOOK_LEAVES: {
                int k;
                for (k = 0; k < 6; k++) {
                    effFallLeafN64Entry(0, u->position.x - 30.0f + 12.0f * (float)k, u->position.y + 70.0f, t[2], 60);
                }
                break;
            }
            case BOSS_LOOK_SPARKLE:
                effStardustN64Entry(0, u->position.x, u->position.y + 40.0f, t[2], 40.0f);
                break;
            case BOSS_LOOK_DARK_WAVE:
                if (n == 0) {
                    effMagic2N64Entry(1, 40, a[0], a[1], a[2], 2.0f);
                }
                effAkariSflushN64Entry(0, 20, t[0], t[1], t[2], 1.0f);
                break;
            case BOSS_LOOK_FIRE_PILLAR:
                effHibashiraEntry(0, 1, 45, u->position.x, u->position.y, t[2], u->position.x, u->position.y, t[2],
                                  2.0f);
                break;
            case BOSS_LOOK_BLAST:
                effExplosionN64Entry(0, 30, t[0], t[1], t[2], 1.0f);
                break;
            case BOSS_LOOK_COINS: {
                int k;
                for (k = 0; k < 3; k++) {
                    /* (on its head at once: a coin's sparkle doesn't fall) */
                    effCoinN64Entry(0, 0, u->position.x - 15.0f + 15.0f * (float)k,
                                    u->position.y + (float)u->height * u->sizeMultiplier + 12.0f, t[2], 1.0f);
                }
                break;
            }
            case BOSS_LOOK_SPELLS:
                effMagic1N64Entry(0, 24, a[0], a[1], a[2], t[0], t[1], t[2]);
                break;
            case BOSS_LOOK_GREEN_FLAME: {
                /* (the stream from over its head down onto it, in green, and dust at its feet) */
                float top[3];
                top[0] = u->position.x + 6.0f;
                top[1] = u->position.y + (float)u->height * u->sizeMultiplier + 50.0f;
                top[2] = t[2];
                stream(top, t, 0.6f, 24, kGreen);
                break;
            }
            default:
                break;
        }
    }
}
