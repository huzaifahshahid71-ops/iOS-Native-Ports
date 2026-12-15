// Battle damage: computes damage, defense, status effects, counterattacks and the resulting hit events.
#include "port/pixl.h"
#if defined(TARGET_PC) && !defined(PORT_MODS)
#define PORT_HEADLESS_HOOKS 1 /* (headless: Paper Cut's own hooks on this file's functions, port/src/headless/hooks_headless.c) */
#endif
#include "port_hook.h"
#ifdef TARGET_PC
#include "port/story_test.h"
#include "port/remake_fx.h" /* the PORT_REMAKE_FX_* calls past the entry line (effdrv.h has only that) */
#endif
#ifdef TARGET_PC
#include "port/gameplus.h"
#include "port/captions.h"
#include "port/versus.h"
#include "port/toggles.h"
#include "port/battlex.h"
#include "port/enemy_variant.h"
#include "port/ap_enemies.h"
#include "port/platform.h" /* (the damage preview: the game's random numbers kept) */
#include "port/rules.h"
#include "port/bros_attacks.h"
#include "port/duo.h"
#include "port/pm64.h"
#include "port/battle_aids.h"
#include "port/battle_notes.h"
#include "port/guard_notes.h"
#include "battle/battle_weapon_power.h" /* (the damage preview: which moves an action command decides) */
#include "port/play_together.h" /* Buddy mode: a helper's character takes no damage */
#endif
#include "eff/eff_nice.h"
#include "pc_call.h"
#include "eff/n64/eff_vapor_n64.h"
#include "version.h"
#include "battle/battle_audience.h"
// this unit is size-optimised, as in the original (the object differs without it)
#pragma optimize_for_size on
// FAKE: inlining off for the whole file (FAKES.md); without it 3 functions change length, e.g. BattleCheckDamage 640 -> 866 instructions
#pragma dont_inline on
#include "battle/battle_damage.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "battle/battle_unit_event.h"
#include "battle/battle_database_common.h"
#include "eff/eff_hit.h"
#include "eff/eff_miss_star.h"
#include "eff/n64/eff_kemuri12_n64.h"
#include <string.h>
#include "battle/battle_mario.h"
#include "battle/battle_ac_help.h"
#include "battle/battle_disp.h"
#include "eff/eff_bomb.h"
#include "eff/eff_damage_star.h"
#include "eff/eff_recovery.h"
#include "eff/n64/eff_ice_n64.h"
#include "system.h"
#include "pmario_sound.h"
#include "eff/eff_fukidashi.h"
#include "battle/battle_status_effect.h"
#include "eff/eff_updown.h"
#include "battle/battle_actrecord.h"
// FAKE: battle_damage.c calls BtlUnit_GetStatus through this prototype (the types it was compiled with) instead of the one in battle/battle_unit.h; same registers, behaviour-identical.
typedef void (*BtlUnit_GetStatusS8Fn)(BattleUnit*, s8, s8*, s8*);
// FAKE: battle_damage.c calls BtlUnit_SetStatus through this prototype (the types it was compiled with) instead of the one in battle/battle_unit.h; same registers, behaviour-identical.
typedef BOOL (*BtlUnit_SetStatusS8Fn)(BattleUnit*, s8, s8, s8);

static void _getSickStatusParam(BattleUnit* unit, BattleWeapon* weapon, u32 type, s8* outTime, s8* outStrength);
static s32 BattleSetStatusDamage(u32* result, BattleUnit* unit, BattleUnitPart* part, u32 special, s32 type, s32 rate, s32 levelDiff, s8 time, s8 strength);
static u32 BattleCheckPikkyoro(BattleWeapon* weapon, u32* flags);
static s32 BattleCalculateDamage(BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part, BattleWeapon* weapon, u32* result, u32 flags);
static s32 BattleCalculateFpDamage(BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part, BattleWeapon* weapon, u32* resultFlags, u32 flags);
static s32 _checkDamageCode_EmergencyRevival(BattleUnit* unit, u32* flags);
static void __declare(s32 unitIdx, s32 partIdx, s32* outUnit, s32* outPart);

void BtlActRec_AddCount(u8* count);

#ifdef TARGET_PC
#include <stdio.h>
#include <stdlib.h>
/* tests ($TTYD_AC_LOG): each hit a guard took, and whose (an ally's move on Mario must never be: SPECIAL_UNGUARDABLE) */
static void portGuardHitLog(BattleUnit* attacker, BattleUnit* target, s32 super) {
    if (getenv("TTYD_AC_LOG") != NULL) {
        printf("[ac] hit %s: attacker kind %d (alliance %d) on kind %d\n", super ? "Superguarded" : "Guarded",
               attacker != NULL ? (int)attacker->currentKind : -1, attacker != NULL ? (int)attacker->alliance : -1,
               target != NULL ? (int)target->currentKind : -1);
        fflush(stdout);
    }
}

/* A boss's hit on everyone, its guard judged once for the party (ss_bosses_aurora.c and spm_bosses_aurora.c
 * evt_*_all): the guard's clank and its "Nice" sounded once for the hit, for the first target that guards; each
 * target still shows its own Nice. Each again on every target was the same two sounds stacked a frame apart on top
 * of the blow's own, which summed past full scale (Sticker Star Bowser's Fire Breath and Inferno: ssbaud_bowser's
 * clips). Bit 0 armed, bit 1 the Nice sounded, bit 2 the clank */
static int sGuardSoundOnce;
void portBattleGuardSoundOnce(int on) {
    sGuardSoundOnce = on ? 1 : 0;
}
/* 1: the sound (2 the Nice, 4 the clank) plays; marks it sounded for the hit on everyone */
static int portGuardSoundPlays(int bit) {
    if (!(sGuardSoundOnce & 1)) {
        return 1;
    }
    if (sGuardSoundOnce & bit) {
        return 0;
    }
    sGuardSoundOnce |= bit;
    return 1;
}
#endif

/**
 * Applies a finished hit to target: clamps damage to +-99, credits the attacker's totals,
 * spawns the damage-star popups (HP, and FP for Mario's side), plays the Attack FX,
 * guard or element damage sound, lowers HP and FP (negative damage heals),
 * may wake a sleeping target (half the time, when flag is set) and tells the audience about big hits,
 * KOs and partner downs. unitId -5 means no attacker (counter damage, hazards).
 */
void PORT_HOOKABLE(BattleDamageDirect)(s32 unitId, BattleUnit* target, BattleUnitPart* part, s32 damage, s32 fpDamage, u32 result, u32 pattern, s32 flag) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* attacker;
    Vec pos;

#if defined(TARGET_PC) && !defined(PORT_MODS) /* tests, builds without code mods (headless): the story test's hook (port/include/port/story_test.h) */
    portStoryTestDamagePre(&unitId, (void**)&target, (void**)&part, &damage, &fpDamage, &result, &pattern, &flag);
#endif
    if (unitId != -5) {
        attacker = BattleGetUnitPtr(wp, unitId);
    } else {
        attacker = NULL;
    }
    if (damage > 99) {
        damage = 99;
    } else if (damage < -99) {
        damage = -99;
    }
    if (attacker) {
        attacker->totalDamageDealt += damage;
    }
#ifdef TARGET_PC
    portBattlexHit(attacker ? attacker->alliance : -1, target->alliance, damage, (result & DAMAGE_FLAG_HEAL) != 0); /* the recap */
    portBattleLogHit(unitId, target, damage, fpDamage, result); /* Battle log (port/include/port/battle_notes.h) */
#endif
    if (part) {
        target->currentTarget = part;
    } else {
        part = target->currentTarget = BtlUnit_GetPartsPtr(target, BtlUnit_GetBodyPartsId(target));
    }
    target->damagePattern = pattern;
    if (target->attributeFlags & UNIT_ATTR_NO_KNOCKBACK_POSE) {
        if ((u32)target->damagePattern == 0x15 || (u32)target->damagePattern == 0x16 ||
            (u32)target->damagePattern == 0x17 || (u32)target->damagePattern == 0x18) {
            target->damagePattern = 0;
        }
    }
    BtlUnit_GetHitPos(target, part, &pos.x, &pos.y, &pos.z);

    if (!(result & DAMAGE_FLAG_HEAL)) {
        if (damage != 0 || fpDamage != 0) {
            f32 x, y, z;
            BtlUnit_GetHitPos(target, part, &x, &y, &z);
            switch ((u8)result) {
                case DAMAGE_HIT_FIRE:
                case DAMAGE_HIT_EXPLOSION:
                    effKemuri12N64Entry(0, 0x1e, x, y, z, 1.0f);
                    effHitEntry(1, 3, x, y, z, 1.0f);
                    break;
                case DAMAGE_HIT_ELECTRIC:
                    effHitEntry(2, 3, x, y, z, 1.0f);
                    break;
                case DAMAGE_HIT_ICE:
                    effIceN64Entry(0, x, y, z);
                    effHitEntry(3, 3, x, y, z, 1.0f);
                    break;
                default:
                    effHitEntry(0, 3, x, y, z, 1.0f);
                    break;
            }
            if (BtlUnit_GetBelong(target) == 0) {
                if (damage != 0 && !(target->attributeFlags & UNIT_ATTR_NO_DAMAGE_NUMBER)) {
                    effDamageStarEntry(0, damage, x - 8.0f, 5.0f + y, z, 10.0f, 30.0f);
                }
                if (fpDamage != 0) {
                    if (damage != 0) {
                        effDamageStarEntry(1, fpDamage, x - 8.0f, 5.0f + y, z, 10.0f, 60.0f);
                    } else {
                        effDamageStarEntry(1, fpDamage, x - 8.0f, 5.0f + y, z, 10.0f, 30.0f);
                    }
                }
            } else {
#ifdef TARGET_PC
                x += portDuoStarNudge(target->unitId); // a duo move's second half's star beside the first (0 otherwise)
                // (a Bros. Attack's stars are kept clear of the brothers, each other and the ratings as they show,
                // portBrosAttacksStarPlaced)
                if (damage != 0 && !(target->attributeFlags & UNIT_ATTR_NO_DAMAGE_NUMBER)) {
                    portBrosAttacksStarPlaced(effDamageStarEntry(0, damage, x, 10.0f + y, z, 10.0f, -30.0f));
                }
                if (fpDamage != 0) {
                    if (damage != 0) {
                        portBrosAttacksStarPlaced(effDamageStarEntry(1, fpDamage, x, 10.0f + y, z, 10.0f, -60.0f));
                    } else {
                        portBrosAttacksStarPlaced(effDamageStarEntry(1, fpDamage, x, 10.0f + y, z, 10.0f, -30.0f));
                    }
                }
#else
                if (damage != 0 && !(target->attributeFlags & UNIT_ATTR_NO_DAMAGE_NUMBER)) {
                    effDamageStarEntry(0, damage, x, 10.0f + y, z, 10.0f, -30.0f);
                }
                if (fpDamage != 0) {
                    if (damage != 0) {
                        effDamageStarEntry(1, fpDamage, x, 10.0f + y, z, 10.0f, -60.0f);
                    } else {
                        effDamageStarEntry(1, fpDamage, x, 10.0f + y, z, 10.0f, -30.0f);
                    }
                }
#endif
            }
            if (unitId != -5 && attacker && attacker->badgesEquipped.MegaRush &&
                attacker->currentHp <= attacker->kindParams->perilHP) {
                f32 x2, y2, z2;
                BtlUnit_GetHitPos(target, part, &x2, &y2, &z2);
                effFukidashiEntry(0, 0, 0, x2, y2, z2, 10.0f, 0.0f, 0x3c);
            }
        } else {
            f32 x, y, z;
            BtlUnit_GetHitPos(target, part, &x, &y, &z);
            if (pattern != 2 && pattern != 3 && pattern != 0x15 && pattern != 0x16 && pattern != 0x14 &&
                pattern != 0x13 && pattern != 0x1b && pattern != 7 && (u8)result != DAMAGE_HIT_STATUS_ONLY) {
                s32 dir = BtlUnit_GetBelong(target) == 0 ? -1 : 1;
                if (result & DAMAGE_FLAG_AC_SUCCESS) {
                    effMissStarEntry(1, 1, x, y, z, dir);
                } else {
                    effMissStarEntry(0, 1, x, y, z, dir);
                }
            }
        }
    } else {
        f32 x, y, z;
        BtlUnit_GetHitPos(target, part, &x, &y, &z);
        effRecoveryEntry(0, __fabs(damage), x, y, z);
    }

    if (!(result & DAMAGE_FLAG_HEAL) && damage > 0) {
#if VERSION <= VERSION_DEMO_JP
        s32 i = target->badgesEquipped.PityFlower;
        for (; i > 0; i--) {
            irand(100);
        }
#else
        s32 n = 0;
        s32 i = target->badgesEquipped.PityFlower;
        for (; i > 0; i--) {
            if (irand(100) < 30) {
                n++;
            }
        }
        if (n > 0) {
            f32 x, y, z;
            BtlUnit_RecoverFp(target, n);
            BtlUnit_GetPos(target, &x, &y, &z);
            y += target->sizeMultiplier * BtlUnit_GetHeight(target) + 5.0f;
            effRecoveryEntry(1, n, x, y, z);
        }
#endif
    }

    if (pattern != 0x13 && pattern != 0x1b) {
        if (result & DAMAGE_FLAG_ATTACK_FX_R) {
            psndSFXOn_3D("SFX_MARIO_HAMMER_PIKKYO_R1", &pos);
#if VERSION <= VERSION_DEMO_JP
        } else if (result & DAMAGE_FLAG_ATTACK_FX_Y) {
            psndSFXOn_3D("SFX_MARIO_HAMMER_PIKKYO_B1", &pos);
        } else if (result & DAMAGE_FLAG_ATTACK_FX_B) {
            psndSFXOn_3D("SFX_MARIO_HAMMER_PIKKYO_G1", &pos);
        } else if (result & DAMAGE_FLAG_ATTACK_FX_G) {
            psndSFXOn_3D("SFX_MARIO_HAMMER_PIKKYO_Y1", &pos);
#else
        } else if (result & DAMAGE_FLAG_ATTACK_FX_Y) {
            psndSFXOn_3D("SFX_MARIO_HAMMER_PIKKYO_Y1", &pos);
        } else if (result & DAMAGE_FLAG_ATTACK_FX_B) {
            psndSFXOn_3D("SFX_MARIO_HAMMER_PIKKYO_B1", &pos);
        } else if (result & DAMAGE_FLAG_ATTACK_FX_G) {
            psndSFXOn_3D("SFX_MARIO_HAMMER_PIKKYO_G1", &pos);
#endif
        } else if (result & DAMAGE_FLAG_ATTACK_FX_P) {
            psndSFXOn_3D("SFX_MARIO_HAMMER_PIKKYO_P1", &pos);
        } else if (BtlUnit_GetBelong(target) == 0 && (result & DAMAGE_FLAG_GUARDED)) {
#ifdef TARGET_PC
            if (portGuardSoundPlays(4))
#endif
            psndSFXOn_3D("SFX_MARIO_GUARD1", &pos);
        } else {
            if (damage > 0) {
                switch ((u8)result) {
                    case DAMAGE_HIT_FIRE:
                        psndSFXOn_3D(target->kindParams->fireDamageSfxName, &pos);
                        psndSFXOn_3D(target->kindParams->damageSfxName, &pos);
                        break;
                    case DAMAGE_HIT_ICE:
                        psndSFXOn_3D(target->kindParams->iceDamageSfxName, &pos);
                        psndSFXOn_3D(target->kindParams->damageSfxName, &pos);
                        break;
                    case DAMAGE_HIT_ELECTRIC:
                        psndSFXOn_3D(target->kindParams->explosionDamageSfxName, &pos);
                        psndSFXOn_3D(target->kindParams->damageSfxName, &pos);
                        break;
                    default:
                        psndSFXOn_3D(target->kindParams->damageSfxName, &pos);
                        break;
                }
            }
            if (fpDamage > 0 && BtlUnit_GetBelong(target) == 0) {
                psndSFXOn_3D("SFX_MARIO_DAMAGE_FP1", &pos);
            }
        }
    }

    target->hpDamageTaken = damage;
    target->totalHpDamageTaken += target->hpDamageTaken;
    target->fpDamageTaken = fpDamage;
    target->fpLost = fpDamage;
    target->totalFpDamageTaken += target->fpDamageTaken;
    if (!(target->attributeFlags & UNIT_ATTR_HP_LOCKED) && !(part->attributes & PART_ATTR_NO_HP_LOSS)) {
        target->hpGauge.prevHp = target->currentHp;
        target->currentHp -= target->hpDamageTaken;
        if (target->currentHp > target->maxHp) {
            target->currentHp = target->maxHp;
        }
        if (target->currentHp < 0) {
            target->currentHp = 0;
        }
        target->hpGauge.targetHp = target->currentHp;
        if (target->hpDamageTaken) {
            target->hpGauge.drainTimer = target->hpGauge.drainLength;
            target->hpGauge.visibleTimer = target->hpGauge.visibleLength;
        }
        if (result & DAMAGE_FLAG_LAST_HIT) {
            target->hpGauge.flags |= HP_GAUGE_FADE_OUT;
        } else {
            target->hpGauge.flags &= ~HP_GAUGE_FADE_OUT;
        }
    }
    if (target->fpDamageTaken) {
        s32 fp = BtlUnit_GetFp(target);
        s32 newFp;
        if (fp < fpDamage) {
            target->fpLost = fp;
        } else {
            target->fpLost = fpDamage;
        }
        newFp = fp - fpDamage;
        if (newFp < 0) {
            newFp = 0;
        }
        BtlUnit_SetFp(target, newFp);
        target->totalFpLost += target->fpLost;
    }
    if (damage > 0) {
        if (target->currentKind == UNIT_MARIO) {
            BtlActRec_AddCount(&wp->actRecord.marioHitsTaken);
            BtlActRec_AddPoint(&wp->actRecord.marioDamageTaken, (u8)damage);
        } else if (target->currentKind >= TYPE_PARTNER_MIN && target->currentKind < TYPE_PARTNER_MAX) {
            BtlActRec_AddCount(&wp->actRecord.partnerHitsTaken);
            BtlActRec_AddPoint(&wp->actRecord.partnerDamageTaken, (u8)damage);
        }
    }
#ifdef TARGET_PC
    if (flag && (damage > 0 || fpDamage > 0) && BtlUnit_CheckStatus(target, STATUS_SLEEP) &&
        irand(100) < portRulesWakeChance(50)) { // remake rules: sleepers harder to wake
#else
    if (flag && (damage > 0 || fpDamage > 0) && BtlUnit_CheckStatus(target, STATUS_SLEEP) && irand(100) < 50) {
#endif
        f32 x, y, z;
        target->sleepTurns = 1;
        target->sleepStrength = 100;
        BtlUnit_CheckRecoveryStatus(target, STATUS_SLEEP);
        BtlUnit_GetPos(target, &x, &y, &z);
        y += BtlUnit_GetHeight(target) / 2;
        effFukidashiEntry(0, 0, 0, x, y, z, 10.0f, 0.0f, 0x3c);
    }
    if (target->currentKind == UNIT_MARIO) {
        BattleAudience_Case_MarioBigDamage(target->hpDamageTaken);
    }
    if (target->currentHp <= 0) {
        target->currentHp = 0;
        if (result & DAMAGE_FLAG_LAST_HIT) {
            result |= DAMAGE_FLAG_KO;
            if (target->attributeFlags & UNIT_ATTR_REVIVES_AFTER_KO) {
                switch ((u8)result) {
                    case DAMAGE_HIT_FIRE:
                    case DAMAGE_HIT_EXPLOSION:
                    case DAMAGE_HIT_COUNTER_FIERY:
                    case DAMAGE_HIT_COUNTER_EXPLOSIVE:
                    case DAMAGE_HIT_COUNTER_VOLATILE_EXPLOSIVE:
                    case DAMAGE_HIT_COUNTER_HOLD_FAST:
                        result |= DAMAGE_FLAG_DEFEATED;
                        break;
                }
            } else {
                result |= DAMAGE_FLAG_DEFEATED;
                _checkDamageCode_EmergencyRevival(target, &result);
            }
            if ((u32)target->damagePattern == 0x19) {
                s32 b = 1;
                if ((result & DAMAGE_FLAG_DEFEATED) && !(result & DAMAGE_FLAG_LIFE_SHROOM) && (result & DAMAGE_FLAG_LAST_HIT) && target->vulnStatus->galeForceRate
#ifdef TARGET_PC
                    && !(portVersusOn() && portVersusPlayerUnit(target)) /* (versus: not blown away, as above) */
#endif
                ) {
                    b = 0;
                }
                if (b) {
                    target->damagePattern = 0;
                }
            }
            if (result & DAMAGE_FLAG_DEFEATED) {
                if (target->currentKind >= TYPE_PARTNER_MIN && target->currentKind < TYPE_PARTNER_MAX) {
                    BattleAudience_Case_PartyDown();
                }
                if (target->currentKind >= UNIT_GOOMBA && target->currentKind < UNIT_UNUSED_TREE) {
#ifdef TARGET_PC
                    portBattlexDefeated(target->currentKind); /* the recap, the lifetime stats */
#endif
                    BattleAudience_Case_KillEnemy(target->level);
                    BattleAudience_Case_FinalAttack();
                }
            }
        }
    } else if ((u32)target->damagePattern == 0x19) {
        target->damagePattern = 0;
    }
    target->tokenFlags |= TOKEN_FLAG_WAS_HIT;
    BattleRunHitEvent(target, result);
}

/**
 * Picks the Attack FX sound for a hammer/jump hit:
 * with several Attack FX badges equipped one is chosen at random,
 * and its DAMAGE_FLAG_ATTACK_FX_* bit is returned added to *flags. "Pikkyoro" is the squeaky toy-hammer sound.
 */
static u32 BattleCheckPikkyoro(BattleWeapon* weapon, u32* flags) {
    BattleWork* wp = _battleWorkPointer;
    s32 table[5] = {0};
    s32 count = 0;
    s32 idx = 0;
    u32 result = 0;
    u32 f;
    s32 r;

    if (flags) {
        result = *flags;
    }
    if (weapon->special & SPECIAL_ATTACK_FX) {
        f = (u32)wp->badgeEquippedFlags;
        if (f & BADGE_FLAG_ATTACK_FX_R) {
            table[0] = 1;
            idx = 0;
            count++;
        }
        if (f & BADGE_FLAG_ATTACK_FX_Y) {
            table[1] = 1;
            idx = 1;
            count++;
        }
        if (f & BADGE_FLAG_ATTACK_FX_B) {
            table[2] = 1;
            idx = 2;
            count++;
        }
        if (f & BADGE_FLAG_ATTACK_FX_G) {
            table[3] = 1;
            idx = 3;
            count++;
        }
        if (f & BADGE_FLAG_ATTACK_FX_P) {
            table[4] = 1;
            idx = 4;
            count++;
        }
    }
    if (count > 0) {
        if (count >= 2) {
            r = irand(count);
            for (idx = 4; idx > 0; idx--) {
                r -= table[idx];
                if (r < 0) {
                    break;
                }
            }
        }
        switch (idx) {
            case 0:
                result |= DAMAGE_FLAG_ATTACK_FX_R;
                break;
            case 1:
                result |= DAMAGE_FLAG_ATTACK_FX_Y;
                break;
            case 2:
                result |= DAMAGE_FLAG_ATTACK_FX_B;
                break;
            case 3:
                result |= DAMAGE_FLAG_ATTACK_FX_G;
                break;
            case 4:
                result |= DAMAGE_FLAG_ATTACK_FX_P;
                break;
        }
    }
    if (flags) {
        *flags = result;
    }
    return result;
}

/**
 * Computes the HP damage weapon deals to target's part:
 * base power from the weapon's damage function plus attacker boosts (Power Plus, P-Up D-Down, All or Nothing,
 * Mega/Power Rush, Ice Power, Charge, Huge, Attack Up, minus Tiny, Attack Down, HP/FP Drain),
 * minus the part's defence for the element plus Defend Plus, Damage Dodge, Defense Up/Down and defending,
 * then guard reduction, Double Pain and Last Stand.
 * Elements the part absorbs set DAMAGE_FLAG_HEAL and return the heal amount;
 * zero when All or Nothing missed its command.
 */
static s32 PORT_HOOKABLE(BattleCalculateDamage)(BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part, BattleWeapon* weapon, u32* result, u32 flags) {
    u32 defaultResult;
    BattleWork* wp = _battleWorkPointer;
    s32 damage;
    s32 defense;
    s32 defenseAttr;
    u8 element;
    s32 n;
    u32 isJump;
    s8 turns;
    s8 strength;
    WeaponPowerFn fn;

    if (target->tokenFlags & TOKEN_FLAG_GUARDING) {
        flags |= DAMAGE_FLAG_GUARDING;
    }
    element = weapon->element;
    if (attacker && (weapon->special & SPECIAL_FIERY_IF_BURNED) && BtlUnit_CheckStatus(attacker, STATUS_BURN)) {
        element = ELEMENT_FIRE;
    }
    defaultResult = flags | DAMAGE_HIT_NONE;
    *result = defaultResult;
    fn = weapon->hpDamageFn;
    if (fn == NULL) {
        return 0;
    }
    if (part->attributes & PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS) {
        return 0;
    }
    if (attacker && (weapon->special & SPECIAL_BADGE_BUFFABLE) && attacker->badgesEquipped.AllOrNothing &&
        !((u32)wp->actionCommands.result & 2) && !(flags & DAMAGE_FLAG_AC_SUCCESS)) {
        return 0;
    }
    damage = weapon->hpDamageWork[0];
    if (fn) {
        damage = fn(attacker, weapon, target, part);
    }
#ifdef TARGET_PC
    damage = portApEnemiesAttack(attacker, weapon, damage); /* an Archipelago seed's stat scaling (port/include/port/ap_enemies.h) */
#endif
    if (wp->majinaiState == 1 && (weapon->special & SPECIAL_STATUS_BUFFABLE)) {
        damage += 3;
    }
    if (weapon->special & SPECIAL_BADGE_BUFFABLE) {
        damage += attacker->badgesEquipped.PowerPlus;
        damage += attacker->badgesEquipped.PUpDDown;
        if (attacker->badgesEquipped.AllOrNothing) {
            if (((u32)wp->actionCommands.result & 2) || (flags & DAMAGE_FLAG_AC_SUCCESS)) {
                damage += attacker->badgesEquipped.AllOrNothing;
            } else {
                damage = 0;
                goto skip;
            }
        }
#ifdef TARGET_PC
        if (attacker->currentHp <= attacker->kindParams->perilHP && attacker->badgesEquipped.MegaRush) {
            damage += portRulesBadgeStack(attacker->badgesEquipped.MegaRush) * 5; // balanced badges: one counts
        }
#else
        if (attacker->currentHp <= attacker->kindParams->perilHP && attacker->badgesEquipped.MegaRush) {
            damage += attacker->badgesEquipped.MegaRush * 5;
        }
#endif
#if VERSION <= VERSION_DEMO_JP
        else
#endif
            if (attacker->currentHp <= attacker->kindParams->dangerHP && attacker->badgesEquipped.PowerRush) {
#ifdef TARGET_PC
            damage += portRulesBadgeStack(attacker->badgesEquipped.PowerRush) * 2; // balanced badges: one counts
#else
            damage += attacker->badgesEquipped.PowerRush * 2;
#endif
        }
        if (attacker->badgesEquipped.IcePower && (part->attributes & PART_ATTR_WEAK_TO_ICE_POWER)) {
            damage += attacker->badgesEquipped.IcePower;
        }
    }
    if (weapon->special & SPECIAL_CHARGE_BUFFABLE) {
        if (BtlUnit_CheckStatus(attacker, STATUS_CHARGE)) {
            BtlUnit_GetStatus(attacker, STATUS_CHARGE, &turns, &strength);
#ifdef TARGET_PC
            strength = (s8)portRulesChargeCap(strength); // balanced badges: Charge stacks to +5
#endif
            if ((damage += strength) < 0) {
                damage = 0;
            }
        }
        attacker->tokenFlags |= TOKEN_FLAG_CHARGE_EXPENDED;
    }
    if ((weapon->special & SPECIAL_STATUS_BUFFABLE) && BtlUnit_CheckStatus(attacker, STATUS_HUGE)) {
        BtlUnit_GetStatus(attacker, STATUS_HUGE, &turns, &strength);
        if ((damage += strength) < 0) {
            damage = 0;
        }
    }
    if ((weapon->special & SPECIAL_STATUS_BUFFABLE) && BtlUnit_CheckStatus(attacker, STATUS_ATTACK_UP)) {
        BtlUnit_GetStatus(attacker, STATUS_ATTACK_UP, &turns, &strength);
        if ((damage += strength) < 0) {
            damage = 0;
        }
    }
    isJump = (weapon->special & SPECIAL_BADGE_BUFFABLE) != 0;
    if (isJump) {
        damage -= attacker->badgesEquipped.PDownDUp;
    }
    if (isJump && attacker->badgesEquipped.HpDrain) {
        damage -= attacker->badgesEquipped.HpDrain;
    }
    if (isJump && attacker->badgesEquipped.FpDrain) {
        damage -= attacker->badgesEquipped.FpDrain;
    }
    if ((weapon->special & SPECIAL_STATUS_BUFFABLE) && BtlUnit_CheckStatus(attacker, STATUS_TINY)) {
        BtlUnit_GetStatus(attacker, STATUS_TINY, &turns, &strength);
        if ((damage += strength) < 0) {
            damage = 0;
        }
    }
    if ((weapon->special & SPECIAL_STATUS_BUFFABLE) && BtlUnit_CheckStatus(attacker, STATUS_ATTACK_DOWN)) {
        BtlUnit_GetStatus(attacker, STATUS_ATTACK_DOWN, &turns, &strength);
        if ((damage += strength) < 0) {
            damage = 0;
        }
    }
    if (damage < 0) {
        damage = 0;
    }
skip:
    defense = part->defense->defenses[element];
    defenseAttr = part->defenseAttr->defenseAttrs[element];
#ifdef TARGET_PC
    defenseAttr = portRulesDefenseAttr(target, element, defenseAttr); // remake rules: Buzzies immune to blasts
#endif
    switch (element) {
        case ELEMENT_FIRE:
            *result = flags | DAMAGE_HIT_FIRE;
            break;
        case ELEMENT_ICE:
            *result = flags | DAMAGE_HIT_ICE;
            break;
        case ELEMENT_ELECTRIC:
            *result = flags | DAMAGE_HIT_ELECTRIC;
            break;
        case ELEMENT_EXPLOSION:
            *result = flags | DAMAGE_HIT_EXPLOSION;
            break;
        case ELEMENT_NORMAL:
        default:
            *result = flags | DAMAGE_HIT_NORMAL;
            break;
    }
    if (defenseAttr != 3) {
        if (target->badgesEquipped.DefendPlus) {
            defense += target->badgesEquipped.DefendPlus;
        }
        if (target->badgesEquipped.DamageDodge && (flags & DAMAGE_FLAG_GUARDED)) {
            defense += target->badgesEquipped.DamageDodge;
        }
#if VERSION <= VERSION_DEMO_JP
        if (element == ELEMENT_FIRE && target->badgesEquipped.IcePower) {
            defense += target->badgesEquipped.IcePower;
        }
#endif
        if (BtlUnit_CheckStatusFlag(target, STATUS_FLAG_DEFENDING)) {
            defense++;
        }
        if (BtlUnit_CheckStatus(target, STATUS_DEFENSE_UP)) {
            BtlUnit_GetStatus(target, STATUS_DEFENSE_UP, &turns, &strength);
            defense += strength;
        }
        if (BtlUnit_CheckStatus(target, STATUS_DEFENSE_DOWN)) {
            BtlUnit_GetStatus(target, STATUS_DEFENSE_DOWN, &turns, &strength);
            if ((defense += strength) < 0) {
                defense = 0;
            }
        }
        if (wp->majinaiState == 2 && target->currentKind == UNIT_MARIO) {
            defense += 3;
        }
        if (part->attributes & PART_ATTR_WEAK_TO_ATTACK_FX_R) {
            if ((defense += target->work[1]) < 0) {
                defense = 0;
            }
        }
#ifdef TARGET_PC
        defense = portApEnemiesDefense(target, defense); /* an Archipelago seed's stat scaling (port/include/port/ap_enemies.h) */
#endif
        if ((weapon->special & SPECIAL_PIERCES_DEFENSE) && defense > 0) {
            defense = 0;
        }
#ifdef TARGET_PC
        if (portRulesHazardPierces(attacker)) { // remake rules: stage hazards ignore defense
            defense = 0;
        }
#endif
    }
    damage = (defenseAttr == 3) ? damage : damage - defense;
    if ((damage += target->badgesEquipped.PUpDDown) > 0) {
        if (weapon->special & SPECIAL_DIMINISHING_BY_HIT) {
            if ((damage -= target->hpDamageCount) <= 0) {
                damage = 1;
            }
        }
        if (weapon->special & SPECIAL_DIMINISHING_BY_TARGET) {
            if ((damage -= attacker->superguardedCount) <= 0) {
                damage = 1;
            }
        }
    }
    if (flags & DAMAGE_FLAG_GUARDED) {
        damage--;
    }
#if VERSION >= VERSION_JP
    if (element == ELEMENT_FIRE && target->badgesEquipped.IcePower) {
        damage -= target->badgesEquipped.IcePower;
    }
#endif
    damage -= target->badgesEquipped.PDownDUp;
    if (target->badgesEquipped.DoublePain) {
        damage *= target->badgesEquipped.DoublePain + 1;
    }
    if (target->badgesEquipped.LastStand && target->currentHp <= target->kindParams->dangerHP) {
#if VERSION <= VERSION_DEMO_JP
        n = target->badgesEquipped.LastStand;
#else
        n = target->badgesEquipped.LastStand + 1;
#endif
        damage = (damage + n - 1) / n;
    }
    switch (defenseAttr) {
        case 1:
            damage++;
            break;
        case 2:
            damage = 0;
            break;
        case 4:
            if (!(flags & DAMAGE_FLAG_PIERCE_IMMUNE)) {
                damage = 0;
            }
            break;
        case 3:
            break;
    }
    if (damage < 0) {
        damage = 0;
    }
    if (defenseAttr == 3) {
        *result |= DAMAGE_FLAG_HEAL;
        return (u32)damage * -1;
    }
#ifdef TARGET_PC
    damage = portEnemyVariantDamage(attacker, target, damage); /* an enemy variant's attack and defence */
#endif
    if (damage <= 0) {
        *result = defaultResult;
        return 0;
    }
    if (flags & DAMAGE_FLAG_LAST_HIT) {
        if ((weapon->special & SPECIAL_FORCE_RESULT_10000) || !(target->attributeFlags & UNIT_ATTR_NO_LAST_HIT_RESULT)) {
            *result |= 0x10000;
        }
    }
#ifdef TARGET_PC
    // the Gameplay tab's difficulty: an enemy's attack on Mario or a partner
    if (attacker != NULL && attacker->alliance == 1 && target->alliance == 0 && !portVersusOn()) { // (not a versus fight's Luigi)
        damage = portEnemyDamage(damage);
        damage = portLevelSyncDamage(damage, attacker->kindParams->level); // level sync (port/toggles.h)
        damage = portChallengeDamage(damage, target->currentHp); // challenge: one-hit KO
        damage = portBuddyDamage(target, damage); // Buddy mode: a helper's character takes none
    }
#endif
    return damage;
}

/**
 * Computes the FP damage weapon deals (its fpDamageFn), reduced by one when guarded;
 * zero for heals, immune parts and an All or Nothing miss.
 */
static s32 PORT_HOOKABLE(BattleCalculateFpDamage)(BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part, BattleWeapon* weapon, u32* resultFlags, u32 flags) {
    BattleWork* wp = _battleWorkPointer;
    s32 damage = 0;
    s32 reduce = 0;
    WeaponPowerFn fn;

    if (*resultFlags & DAMAGE_FLAG_HEAL) {
        return 0;
    }
    fn = weapon->fpDamageFn;
    if (fn == NULL) {
        return 0;
    }
    if (part->attributes & PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS) {
        return 0;
    }
    if (attacker && (weapon->special & SPECIAL_BADGE_BUFFABLE) && attacker->badgesEquipped.AllOrNothing &&
        !((u32)wp->actionCommands.result & 2)) {
        return 0;
    }
    if (fn) {
        damage = fn(attacker, weapon, target, part);
    }
    if (flags & DAMAGE_FLAG_GUARDED) {
        reduce = 1;
    }
    damage -= reduce;
    if (damage < 0) {
        damage = 0;
    }
    if (damage > 0 && (*resultFlags & DAMAGE_HIT_MASK) == DAMAGE_HIT_NONE) {
        *resultFlags = (*resultFlags & ~DAMAGE_HIT_MASK) | DAMAGE_HIT_NORMAL;
    }
    return damage;
}

/**
 * Returns weapon's base chance (percent) of inflicting status type (1 sleep, 2 stop, 3 dizzy, 4 poison,
 * 5 confuse, 6 electric, 7 dodgy, 8 burn, 9 freeze, ... in the order of BattleSetStatusDamageFromWeapon).
 */
static s32 _getSickStatusRate(BattleWeapon* weapon, s32 type) {
    BattleWeapon* w = weapon;
    switch (type) {
        case 1:
            return w->sleepChance;
        case 2:
            return w->stopChance;
        case 3:
            return w->dizzyChance;
        case 4:
            return w->poisonChance;
        case 5:
            return w->confuseChance;
        case 6:
            return w->electricChance;
        case 7:
            return w->dodgyChance;
        case 8:
            return w->burnChance;
        case 9:
            return w->freezeChance;
        case 10:
            if (w->sizeChangeStrength > 0) {
                return w->sizeChangeChance;
            }
            return 0;
        case 11:
            if (w->sizeChangeStrength <= 0) {
                return w->sizeChangeChance;
            }
            return 0;
        case 12:
            if (w->atkChangeStrength > 0) {
                return w->atkChangeChance;
            }
            return 0;
        case 13:
            if (w->atkChangeStrength <= 0) {
                return w->atkChangeChance;
            }
            return 0;
        case 14:
            if (w->defChangeStrength > 0) {
                return w->defChangeChance;
            }
            return 0;
        case 15:
            if (w->defChangeStrength <= 0) {
                return w->defChangeChance;
            }
            return 0;
        case 0:
            return w->allergicChance;
        case 19:
            return w->fastChance;
        case 20:
            return w->slowChance;
        case 25:
            return w->frightChance;
        case 26:
            return w->galeForceChance;
        case 27:
            return (u8)w->ohkoChance;
        case 18:
            return w->invisibleChance;
        case 23:
            return w->hpRegenTime > 0 ? 100 : 0;
        case 24:
            return w->fpRegenTime > 0 ? 100 : 0;
#if VERSION <= VERSION_DEMO_JP
        case 16:
            return w->chargeStrength > 0 ? 100 : 0;
        case 21:
            return w->paybackTime > 0 ? 100 : 0;
#else
        case 16:
            return w->chargeStrength != 0 ? 100 : 0;
        case 21:
            return w->paybackTime != 0 ? 100 : 0;
#endif
        case 22:
            return w->holdFastTime > 0 ? 100 : 0;
        case 17:
            return 0;
    }
    return 0;
}

/**
 * Returns the turns and strength weapon gives status type, from its time/strength fields.
 * Each extra copy of the badge move equipped adds 2 turns (Shrink Stomp, Sleepy Stomp, Soft Stomp, Head Rattle,
 * Ice Smash), extra unused Defend badges add strength, and extra Charge badges raise the charge.
 */
static void _getSickStatusParam(BattleUnit* unit, BattleWeapon* weapon, u32 type, s8* outTime, s8* outStrength) {
    BattleWeapon* w = weapon;
    s32 time;
    s32 strength;
    s32 badge;
    s32 n;

    switch (type) {
        case 1:
            time = strength = w->sleepTime;
            break;
        case 2:
            time = strength = w->stopTime;
            break;
        case 3:
            time = strength = w->dizzyTime;
            break;
        case 4:
            time = w->poisonTime;
            strength = w->poisonStrength;
            break;
        case 5:
            time = strength = w->confuseTime;
            break;
        case 6:
            time = strength = w->electricTime;
            break;
        case 7:
            time = strength = w->dodgyTime;
            break;
        case 8:
            time = strength = w->burnTime;
            break;
        case 9:
            time = strength = w->freezeTime;
            break;
        case 10:
            if (w->sizeChangeStrength > 0) {
                time = w->sizeChangeTime;
                strength = w->sizeChangeStrength;
            } else {
                strength = 0;
                time = 0;
            }
            break;
        case 11:
            if (w->sizeChangeStrength < 0) {
                time = w->sizeChangeTime;
                strength = w->sizeChangeStrength;
            } else {
                strength = 0;
                time = 0;
            }
            break;
        case 12:
            if (w->atkChangeStrength > 0) {
                time = w->atkChangeTime;
                strength = w->atkChangeStrength;
            } else {
                strength = 0;
                time = 0;
            }
            break;
        case 13:
            if (w->atkChangeStrength < 0) {
                time = w->atkChangeTime;
                strength = w->atkChangeStrength;
            } else {
                strength = 0;
                time = 0;
            }
            break;
        case 14:
            if (w->defChangeStrength > 0) {
                time = w->defChangeTime;
                strength = w->defChangeStrength;
            } else {
                strength = 0;
                time = 0;
            }
            break;
        case 15:
            if (w->defChangeStrength < 0) {
                time = w->defChangeTime;
                strength = w->defChangeStrength;
            } else {
                strength = 0;
                time = 0;
            }
            break;
        case 0:
            time = strength = w->allergicTime;
            break;
        case 19:
            time = strength = w->fastTime;
            break;
        case 20:
            time = strength = w->slowTime;
            break;
        case 27:
            time = strength = w->ohkoChance;
            break;
        case 18:
            time = strength = w->invisibleTime;
            break;
        case 23:
            time = w->hpRegenTime;
            strength = w->hpRegenStrength;
            break;
        case 24:
            time = w->fpRegenTime;
            strength = w->fpRegenStrength;
            break;
        case 16:
            time = w->chargeStrength;
            strength = w->chargeStrength;
            break;
        case 21:
            time = strength = w->paybackTime;
            break;
        case 22:
            time = strength = w->holdFastTime;
            break;
        default:
            strength = 0;
            time = 0;
            break;
    }

    badge = weapon->itemId;
    n = 0;
    if (badge >= 0xF0 && badge < 0x153) {
        n = pouchEquipCheckBadge(badge);
    }
    if (n > 0) {
        switch (badge) {
            case 0xF4:
                if (type == 11) {
                    time += (n - 1) * 2;
                }
                break;
            case 0xF5:
                if (type == 1) {
                    time += (n - 1) * 2;
                }
                break;
            case 0xF6:
                if (type == 15) {
                    time += (n - 1) * 2;
                }
                break;
            case 0xFB:
                if (type == 5) {
                    time += (n - 1) * 2;
                }
                break;
            case 0xFD:
                if (type == 9) {
                    time += (n - 1) * 2;
                }
                break;
            case 0x14F:
            case 0x150:
                if (type == 14 && unit->badgesEquipped.DefendUnused >= 2) {
                    strength += unit->badgesEquipped.DefendUnused - 1;
                }
                break;
        }
    }
    if (type == 16) {
        if (weapon == &badgeWeapon_Charge || weapon == &badgeWeapon_ChargeP) {
            if (unit->currentKind == UNIT_MARIO) {
                n = pouchEquipCheckBadge(ITEM_CHARGE);
            } else {
                n = pouchEquipCheckBadge(ITEM_CHARGE_P);
            }
            if (n >= 2) {
                strength += n - 1;
            }
        } else if (weapon == &badgeWeapon_SuperCharge || weapon == &badgeWeapon_SuperChargeP) {
            if (unit->currentKind == UNIT_MARIO) {
                n = pouchEquipCheckBadge(ITEM_SUPER_CHARGE);
            } else {
                n = pouchEquipCheckBadge(ITEM_SUPER_CHARGE_P);
            }
            if (n >= 2) {
                strength += (n - 1) * 2;
            }
        }
#if VERSION >= VERSION_JP
        if (strength >= 10) {
            strength = 9;
        }
#endif
    }
    *outTime = time;
    *outStrength = strength;
}

/** Returns unit's resistance rate (percent of the base chance that still lands) against status type. */
static u8 _getRegistStatus(BattleUnit* unit, s32 type) {
    BattleVulnerableStatus* v = unit->vulnStatus;
#ifdef TARGET_PC
    /* versus battles (docs/VERSUS.md): Mario's and Luigi's sides can't be frightened off or blown
     * away (Gale Force): their units would leave the fight, and its HUD and turns read them */
    if ((type == 25 || type == 26) && portVersusOn() && portVersusPlayerUnit(unit)) {
        return 0;
    }
    if (v == NULL) {
        return 100;
    }
#endif
    switch (type) {
        case 1:
            return v->sleepRate;
        case 2:
            return v->stopRate;
        case 3:
            return v->dizzyRate;
        case 4:
            return v->poisonRate;
        case 5:
            return v->confuseRate;
        case 6:
            return v->electricRate;
        case 8:
            return v->burnRate;
        case 9:
            return v->freezeRate;
        case 10:
            return v->hugeRate;
        case 11:
            return v->tinyRate;
        case 12:
            return v->attackUpRate;
        case 13:
            return v->attackDownRate;
        case 14:
            return v->defenseUpRate;
        case 15:
            return v->defenseDownRate;
        case 0:
            return v->allergicRate;
        case 27:
            return v->instaKillRate;
        case 19:
            return v->fastRate;
        case 20:
            return v->slowRate;
        case 25:
            return v->frightRate;
        case 26:
            return v->galeForceRate;
        case 7:
            return v->dodgyRate;
        case 18:
            return v->invisibleRate;
    }
    return 100;
}

#include "eff/n64/eff_stamp_n64.h"
#if defined(PORT_MODS) || defined(PORT_HEADLESS_HOOKS)
#include "port/hooks/src_battle_battle_damage.h"
#endif

#define STAMP_COL(e, r0, g0, b0, r1, g1, b1)      \
    ((EffStampN64Work*)(e)->userdata)->r = (r0);  \
    ((EffStampN64Work*)(e)->userdata)->g = (g0);  \
    ((EffStampN64Work*)(e)->userdata)->b = (b0);  \
    ((EffStampN64Work*)(e)->userdata)->r2 = (r1); \
    ((EffStampN64Work*)(e)->userdata)->g2 = (g1); \
    ((EffStampN64Work*)(e)->userdata)->b2 = (b1)

/**
 * Tries to inflict status type on unit with base chance rate (scaled by the unit's resistance and level
 * difference), for time turns at strength; on success sets the status, plays its effect and announcement,
 * and records it in *result.
 * Also handles the stat buffs (charge, attack/defence up/down, size, fast/slow, HP/FP regen) and their stacking.
 * Returns whether it took.
 */
static s32 BattleSetStatusDamage(u32* result, BattleUnit* unit, BattleUnitPart* part, u32 special, s32 type, s32 rate, s32 levelDiff, s8 time, s8 strength) {
    s32 ok;
    s32 announce;
    s32 chance;
    s32 regist;
    f32 x, y, z;
    EffectEntry* eff;
    Vec hitPos;
    s8 prevStrength;
    s8 curTurns;
    s8 curStrength;

#if VERSION <= VERSION_DEMO_JP
    BtlUnit_GetStatus(unit, STATUS_CHARGE, NULL, &prevStrength);
#else
    ok = 0;
    BtlUnit_GetStatus(unit, STATUS_CHARGE, NULL, &prevStrength);
    switch (type) {
        case 0x16:
        case 0x17:
        case 0x18:
            break;
        case 0x13:
        case 0x14:
            if (time <= 0) {
                ok = 1;
            }
            break;
        case 0:
        case 0x15:
            if (time <= 0) {
                ok = 1;
            }
            break;
        case 0xa:
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
            if (strength == 0) {
                ok = 1;
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            if (time == 0) {
                ok = 1;
            }
            break;
    }
#endif
    if (part->attributes & PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS) {
        return 0;
    }
    if (part->attributes & PART_ATTR_IMMUNE_TO_STATUS) {
        return 0;
    }
#if VERSION >= VERSION_JP
    if (BtlUnit_CheckStatus(unit, STATUS_ALLERGIC) && !ok) {
        return 0;
    }
#endif
    if (part->attributes & PART_ATTR_IMMUNE_TO_MOST_STATUS) {
        switch (type) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 8:
            case 9:
            case 0xb:
            case 0xd:
            case 0xf:
            case 0x14:
            case 0x19:
            case 0x1a:
            case 0x1b:
#if VERSION <= VERSION_DEMO_JP
                return 0;
#else
                if (!ok) {
                    return 0;
                }
                break;
#endif
        }
    }
    if (unit->badgesEquipped.FeelingFine) {
        switch (type) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 0xb:
            case 0xd:
            case 0xf:
            case 0x1b:
                return 0;
        }
    }
    if ((u32)type == 8 && unit->badgesEquipped.IcePower) {
        return 0;
    }
    chance = rate;
    if (chance <= 0) {
        return 0;
    }
    regist = _getRegistStatus(unit, type);
    if (!(special & SPECIAL_IGNORE_STATUS_VULNERABILITY) || regist == 0) {
        chance = chance * regist / 100;
        if (!(special & SPECIAL_IGNORE_STATUS_VULNERABILITY) && regist > 0) {
            chance += levelDiff;
        }
    }
    if (irand(100) >= chance) {
#ifdef TARGET_PC
        portPopupResisted(unit, type); // Enhancements battle pop-ups
        portBattleLogStatus(unit, type, time, 0); // Battle log (port/include/port/battle_notes.h)
        /* Remake effects: the status's Condition _Miss set where its landing burst would be (nothing on GameCube) */
        BtlUnit_GetPos(unit, &x, &y, &z);
        if (unit->attributeFlags & UNIT_ATTR_CEILING) {
            y -= BtlUnit_GetHeight(unit) / 2;
        } else {
            y += BtlUnit_GetHeight(unit) / 2;
        }
        PORT_REMAKE_FX_STATUS_MISS(type, x, y, 10.0f + z);
#endif
        return 0;
    }

    ok = 0;
    if ((u32)type == STATUS_FRIGHT) {
        *result |= STATUS_RESULT_FRIGHT;
    } else if ((u32)type == STATUS_GALE_FORCE) {
        *result |= STATUS_RESULT_GALE_FORCE;
    } else {
        if ((u32)type == STATUS_SLEEP) {
            *result |= STATUS_RESULT_SLEEP;
        }
        if ((u32)type == STATUS_INSTANT_KILL) {
            *result |= STATUS_RESULT_INSTANT_KILL;
        }
        ok = PCCALL(((BtlUnit_SetStatusS8Fn)BtlUnit_SetStatus)(unit, type, time, strength), BtlUnit_SetStatus(unit, type, time, strength));
    }
#ifdef TARGET_PC
    /* Battle log (port/include/port/battle_notes.h): landed (Fright and Gale Force land as the hit's result) */
    if (ok || (u32)type == STATUS_FRIGHT || (u32)type == STATUS_GALE_FORCE) {
        portBattleLogStatus(unit, type, time, 1);
    }
#endif
    switch (type) {
        case 6:
        case 7:
        case 0xa:
        case 0xc:
        case 0xe:
        case 0x10:
        case 0x12:
        case 0x13:
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
            *result |= STATUS_RESULT_OTHER;
            break;
        default:
            if (time > 0) {
                *result |= STATUS_RESULT_AILMENT;
            } else {
                *result |= STATUS_RESULT_OTHER;
            }
            break;
    }

    if (ok) {
        BtlUnit_GetPos(unit, &x, &y, &z);
        if (unit->attributeFlags & UNIT_ATTR_CEILING) {
            y -= BtlUnit_GetHeight(unit) / 2;
        } else {
            y += BtlUnit_GetHeight(unit) / 2;
        }
        PORT_REMAKE_FX_STATUS(type); /* (the stamp below is this status's Condition set in the remake) */
#if VERSION <= VERSION_DEMO_JP
        switch (type) {
            case 1:
                effStampN64Entry(0, x, y, 10.0f + z);
                break;
            case 5:
                effStampN64Entry(1, x, y, 10.0f + z);
                break;
            case 0xe:
            case 0xf:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 0, 0, 200, 0, 0, 10);
                break;
            case 0xa:
            case 0xb:
            case 0xc:
            case 0xd:
            case 0x10:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 200, 0, 0, 10, 0, 0);
                break;
            default:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 200, 200, 200, 10, 10, 10);
                break;
        }
#else
        switch (unit->currentKind) {
            case 0x17:
            case 0x84:
            case 0xab:
                x -= 300.0f;
                z += 30.0f;
                break;
#if VERSION >= VERSION_US
            case 0x95:
            case 0x96:
                z += 40.0f;
                break;
#endif
        }
        switch (type) {
            case 1:
                effStampN64Entry(0, x, y, 10.0f + z);
                break;
            case 5:
                effStampN64Entry(1, x, y, 10.0f + z);
                break;
            case 2:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 110, 110, 10, 10, 10);
                break;
            case 3:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 0, 110, 220, 10, 10, 10);
                break;
            case 4:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 0, 220, 0, 10, 10, 10);
                break;
            case 6:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 0, 10, 10, 10);
                break;
            case 0x10:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 220, 220, 220, 0);
                break;
            case 0x15:
            case 0x16:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 0, 0, 0, 220);
                break;
            case 0xa:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 220, 220, 0, 0);
                break;
            case 0xb:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 0, 0, 10, 10, 10);
                break;
            case 0xc:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 220, 220, 0, 0);
                break;
            case 0xd:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 0, 0, 10, 10, 10);
                break;
            case 0xe:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 220, 0, 0, 220);
                break;
            case 0xf:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 0, 0, 220, 10, 10, 10);
                break;
            case 0x13:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 220, 220, 110, 0);
                break;
            case 0x14:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 110, 0, 10, 10, 10);
                break;
            case 8:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 0, 220, 0, 0);
                break;
            case 9:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 220, 0, 110, 220);
                break;
            case 0:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 160, 220, 0, 10, 10, 10);
                break;
            case 0x12:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 220, 110, 110, 110);
                break;
            case 0x17:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 220, 220, 110, 110);
                break;
            case 0x18:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 220, 160, 220, 0);
                break;
            case 7:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 220, 0, 220, 0);
                break;
            case 0x1b:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 220, 220, 220, 10, 10, 10);
                break;
            default:
                eff = effStampN64Entry(2, x, y, 10.0f + z);
                STAMP_COL(eff, 200, 200, 200, 10, 10, 10);
                break;
        }
#endif
        PORT_REMAKE_FX_STATUS(-1);
        switch (type) {
            case 0xe:
            case 0xf:
                effUpdownEntry(1, x, y, 20.0f + z, strength, 0x3c);
                break;
            case 0xa:
            case 0xb:
            case 0xc:
            case 0xd:
            case 0x10:
                effUpdownEntry(0, x, y, 15.0f + z, strength, 0x3c);
                break;
        }
    } else {
        BtlUnit_GetPos(unit, &x, &y, &z);
        y += BtlUnit_GetHeight(unit) / 2;
        switch (type) {
            case 8:
                if (unit->iceEff) {
                    effSoftDelete(unit->iceEff);
                }
                break;
            case 9:
                eff = effVaporN64Entry(0, 0x3c, x, y, z, 1.0f);
                ((EffVaporN64Work*)eff->userdata)->r1 = 0xff;
                ((EffVaporN64Work*)eff->userdata)->g1 = 0xff;
                ((EffVaporN64Work*)eff->userdata)->b1 = 0xff;
                ((EffVaporN64Work*)eff->userdata)->r2 = 0xff;
                ((EffVaporN64Work*)eff->userdata)->g2 = 0xff;
                ((EffVaporN64Work*)eff->userdata)->b2 = 0xff;
                break;
        }
    }

    announce = 0;
    if (ok) {
        PCCALL(((BtlUnit_GetStatusS8Fn)BtlUnit_GetStatus)(unit, type, &curTurns, &curStrength), BtlUnit_GetStatus(unit, type, &curTurns, &curStrength));
        switch (type) {
            case 0x10:
                if (curStrength > 0) {
                    if (prevStrength != curStrength) {
                        BattleStatusChangeInfoSetAnnouce(unit, type, curStrength, 1);
                        BattleStatusChangeMsgSetAnnouce(unit, type, 1);
                        announce = 1;
                    } else {
                        BattleStatusChangeInfoSetAnnouce(unit, type, curStrength, 0);
                        BattleStatusChangeMsgSetAnnouce(unit, type, 0);
                        announce = 1;
                    }
                }
                break;
            case 4:
                if (curStrength > 0) {
                    BattleStatusChangeInfoSetAnnouce(unit, type, curStrength, 1);
                    BattleStatusChangeMsgSetAnnouce(unit, type, 1);
                    announce = 1;
                }
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 0xa:
            case 0xb:
            case 0xc:
            case 0xd:
            case 0xe:
            case 0xf:
            case 0x12:
            case 0x13:
            case 0x14:
            case 0x15:
            case 0x16:
            case 0x17:
            case 0x18:
                if (curTurns > 0) {
                    BattleStatusChangeInfoSetAnnouce(unit, type, curTurns, 1);
                    BattleStatusChangeMsgSetAnnouce(unit, type, 1);
                    announce = 1;
                }
                break;
        }
    }
    BtlUnit_GetHitPos(unit, part, &hitPos.x, &hitPos.y, &hitPos.z);
    if (announce) {
        switch (type) {
            case 1:
                psndSFXOn_3D("SFX_CONDITION_SLEEP1", &hitPos);
                break;
            case 2:
                psndSFXOn_3D("SFX_CONDITION_STOP1", &hitPos);
                break;
            case 3:
                psndSFXOn_3D("SFX_CONDITION_GURUGURU1", &hitPos);
                break;
            case 5:
                psndSFXOn_3D("SFX_CONDITION_CONFUSE1", &hitPos);
                break;
            case 4:
                psndSFXOn_3D("SFX_CONDITION_POISON1", &hitPos);
                break;
            case 7:
                psndSFXOn_3D("SFX_CONDITION_YOKEYOKE1", &hitPos);
                break;
            case 6:
                psndSFXOn_3D("SFX_CONDITION_BIRIBIRI1", &hitPos);
                break;
            case 0xa:
                psndSFXOn_3D("SFX_CONDITION_DEKADEKA1", &hitPos);
                break;
            case 0xb:
                psndSFXOn_3D("SFX_CONDITION_MINIMINI1", &hitPos);
                break;
            case 0xe:
                psndSFXOn_3D("SFX_CONDITION_KATIKATI1", &hitPos);
                break;
            case 0xf:
                psndSFXOn_3D("SFX_BTL_FUNYA1", &hitPos);
                break;
            case 0x14:
                psndSFXOn_3D("SFX_CONDITION_SLOW1", &hitPos);
                break;
            case 8:
                psndSFXOn_3D("SFX_CONDITION_FIRE1", &hitPos);
                break;
            case 9:
                psndSFXOn_3D("SFX_CONDITION_ICE1", &hitPos);
                break;
            case 0x13:
                psndSFXOn_3D("SFX_CONDITION_FAST1", &hitPos);
                break;
            case 0x17:
                psndSFXOn_3D("SFX_CONDITION_REST_HP_SLOW1", &hitPos);
                break;
            case 0x18:
                psndSFXOn_3D("SFX_CONDITION_REST_FP_SLOW1", &hitPos);
                break;
            case 0:
                psndSFXOn_3D("SFX_CONDITION_ALLERGY1", &hitPos);
                break;
            case 0xc:
                psndSFXOn_3D("SFX_CONDITION_TUYOTUYO1", &hitPos);
                break;
            case 0xd:
                psndSFXOn_3D("SFX_CONDITION_YOWAYOWA1", &hitPos);
                break;
            case 0x10:
                psndSFXOn_3D("SFX_CONDITION_CHARGE1", &hitPos);
                break;
            case 0x12:
                psndSFXOn_3D("SFX_CONDITION_TOUMEI1", &hitPos);
                break;
            case 0x15:
                psndSFXOn_3D("SFX_CONDITION_COUNTER1", &hitPos);
                break;
            case 0x16:
                psndSFXOn_3D("SFX_BTL_THUNDERS_COUNTER1", &hitPos);
                break;
        }
    }
    return 1;
}

/**
 * Rolls every status the weapon can inflict (unless DAMAGE_FLAG_NO_STATUS) against target
 * and returns the result flags of those that took.
 */
s32 PORT_HOOKABLE(BattleSetStatusDamageFromWeapon)(BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part, BattleWeapon* weapon, u32 flags) {
    s32 rate;
    u32 i;
    s32 levelDiff;
    u32 result = 0;
    s8 time;
    s8 strength;

    if (!(flags & DAMAGE_FLAG_NO_STATUS)) {
        for (i = 0; i < 28; i++) {
            _getSickStatusParam(attacker, weapon, i, &time, &strength);
            rate = (s8)_getSickStatusRate(weapon, i);
            levelDiff = 0;
            switch (i) {
                case 10:
                    if (!time && !strength) {
                        continue;
                    }
                    break;
                case 14:
                    if (!time && !strength) {
                        continue;
                    }
                    break;
                case 12:
                    if (!time && !strength) {
                        continue;
                    }
                    break;
                case 26:
                    if (rate > 0) {
                        levelDiff = attacker->level - target->level;
                    }
                    break;
            }
#ifdef TARGET_PC
            if (i == 2) { /* Stop: a turn more from a versus fight's Luigi side (portVersusStopTime) */
                time = (s8)portVersusStopTime(attacker, time);
            }
#endif
#if VERSION <= VERSION_DEMO_JP
            BattleSetStatusDamage(&result, target, part, weapon->special, i, (s8)rate, levelDiff, time, strength);
#else
            if (BattleSetStatusDamage(&result, target, part, weapon->special, i, (s8)rate, levelDiff, time, strength) && i == 18) {
                btlDispPoseAnime(part);
            }
#endif
        }
    }
    return result;
}

/**
 * Decides whether an attack connects before any damage:
 * 1 hits, 2 misses (evasive part or the accuracy roll, halved when the attacker is Dizzy or in fog),
 * 3 dodged by Pretty Lucky, Lucky Day or Close Call, 4 cannot touch the target (invisible, veiled, intangible),
 * 5 stopped by a pre-emptive spike, 6 dodged through the Dodgy status.
 */
s32 PORT_HOOKABLE(BattlePreCheckDamage)(BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part, BattleWeapon* weapon, u32 flags) {
    BattleWork* wp = _battleWorkPointer;
    s32 n;

    if (!target || !part) {
        return 1;
    }
    if (weapon->special & SPECIAL_CHARGE_BUFFABLE) {
        attacker->tokenFlags |= TOKEN_FLAG_CHARGE_EXPENDED;
    }
    if ((part->attributes & PART_ATTR_EVASIVE) && !(weapon->special & SPECIAL_HITS_EVASIVE_PARTS)) {
        return 2;
    }
    if (weapon->special & SPECIAL_ALWAYS_HITS) {
        return 1;
    }
    if (BtlUnit_CheckStatus(target, STATUS_INVISIBLE) || (target->attributeFlags & UNIT_ATTR_INTANGIBLE)) {
        return 4;
    }
    if (target->attributeFlags & UNIT_ATTR_VEILED) {
        return 4;
    }
    if ((part->counterAttributes & COUNTER_ATTR_PREEMPTIVE_FRONT_SPIKY) && !(weapon->counterResistFlags & COUNTER_RESIST_PREEMPTIVE_SPIKY) && !attacker->badgesEquipped.SpikeShield) {
        return 5;
    }
    if (part->attributes & PART_ATTR_INTANGIBLE) {
        return 4;
    }
    if (flags & DAMAGE_FLAG_ALWAYS_HIT) {
        return 1;
    }
    if (target->badgesEquipped.PrettyLucky) {
        for (n = target->badgesEquipped.PrettyLucky; n > 0; n--) {
            if (irand(100) >= 90) {
                return 3;
            }
        }
    }
    if (target->badgesEquipped.LuckyDay) {
        for (n = target->badgesEquipped.LuckyDay; n > 0; n--) {
            if (irand(100) >= 75) {
                return 3;
            }
        }
    }
    if (target->currentHp <= target->kindParams->dangerHP && target->badgesEquipped.CloseCall) {
        for (n = target->badgesEquipped.CloseCall; n > 0; n--) {
            if (irand(100) >= 67) {
                return 3;
            }
        }
    }
    if (BtlUnit_CheckStatus(target, STATUS_DODGY) && !BtlUnit_CheckStatus(target, STATUS_SLEEP) && !BtlUnit_CheckStatus(target, STATUS_STOP) && irand(100) >= 50) {
        return 6;
    }
    n = (u8)weapon->baseAccuracy;
    if (BtlUnit_CheckStatus(attacker, STATUS_DIZZY)) {
        n = n * 50 / 100;
    }
    if (wp->stageObjectWork.fogEffect) {
        n *= 0.5f;
    }
    if (irand(100) >= n) {
        return 2;
    }
    return 1;
}

/**
 * Adds DAMAGE_FLAG_LIFE_SHROOM to a KO code and returns 1 when the falling unit will be revived:
 * Mario or a partner with a Life Shroom in the pouch, or an enemy holding one.
 */
static s32 _checkDamageCode_EmergencyRevival(BattleUnit* unit, u32* flags) {
    s32 kind = unit->currentKind;
    if (kind == UNIT_MARIO) {
        if ((s32)pouchCheckItem(ITEM_LIFE_SHROOM) > 0) {
            *flags |= DAMAGE_FLAG_LIFE_SHROOM;
            return 1;
        }
        return 0;
    }
    if (kind >= UNIT_GOOMBELLA && kind < UNIT_MAX) {
        if ((s32)pouchCheckItem(ITEM_LIFE_SHROOM) > 0) {
            *flags |= DAMAGE_FLAG_LIFE_SHROOM;
            return 1;
        }
        return 0;
    }
    if (unit->heldItem == ITEM_LIFE_SHROOM) {
        *flags |= DAMAGE_FLAG_LIFE_SHROOM;
        return 1;
    }
    return 0;
}

/**
 * Resolves one hit of weapon on target's part: Superguards (with their counter),
 * contact counters (spikes, fire, ice, electric, explosions, poison, Payback, Return Postage, Hold Fast),
 * damage and status calculation, KO and Life Shroom revival,
 * then applies it through BattleDamageDirect and starts the target's hit event.
 * Returns 18 when the hit landed, 19 when it had no effect, 21 when Superguarded without a counter,
 * -1 when the attacker was countered.
 */
s32 PORT_HOOKABLE(BattleCheckDamage)(BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part, BattleWeapon* weapon, s32 flags) {
    BattleWork* wp = _battleWorkPointer;
    u32 pattern;
    s32 ret = -1;
    u32 status = 0;
    s32 damage;
    s32 fpDamage;
    EffectEntry* eff;
    CounterWork cw;
    Vec hit;
    Vec hit2;
    CounterWork* cwp;
    Vec pos;
    u32 result;
    s32 code;
    s32 code2;
    u32 r1;
#ifdef TARGET_PC
    pixlBtlDamage(attacker, target, weapon); /* (a Pixl fighting hears of contact on Mario's side: pixl.h) */
#endif
    u32 r2;
    u32 r3;
    u32 r4;
    s32 pierce;

    pierce = 0;
    cwp = &cw;
#ifdef TARGET_PC
    weapon = portEnemyVariantWeapon(attacker, weapon); /* an enemy variant's borrowed move */
#endif
    BattleInitCounterPreCheckWork(cwp);
    if (!target) {
        return 18;
    }
#ifdef TARGET_PC
    portBattleLogAttack(attacker, weapon); /* Battle log: a foe's attack's line (port/include/port/battle_notes.h) */
    portGuardNotesHit(attacker, target, part, weapon); /* the Tattle Log's Guard notes: a foe's move seen */
#endif
    if (part) {
        target->currentTarget = part;
    }
    damage = 0;
    if (!(weapon->special & SPECIAL_UNGUARDABLE) && BtlUnit_GetACPossibility(target) && BattleActionCommandGetDefenceResult() == 5) {
        BtlUnit_GetHitPos(target, part, &hit.x, &hit.y, &hit.z);
        eff = effNiceEntry(2, hit.x - 60.0f, 45.0f + hit.y, hit.z - 10.0f);
        ((NiceEffectWork*)eff->userdata)->overallScale = 0.75f;
#ifdef TARGET_PC
        NICE_WORK_GUARD((NiceEffectWork*)eff->userdata) = 1; /* (a Superguard's: the remake's guard colours) */
        portPopupGuard(target, part, 1); // Enhancements battle pop-ups
        portGuardHitLog(attacker, target, 1);
        portGuardNotesGuard(attacker, target, 2);
        portPm64Superguarded(target);
#endif
        flags |= DAMAGE_FLAG_SUPERGUARDED;
        psndSFXOn("SFX_SYSTEM_GREAT1");
#ifdef TARGET_PC
        portCaptionSfx("PORT_SUPERGUARD", NULL); /* the sound is the action commands' Great: port/include/port/captions.h */
#endif
        BattleAudience_Case_GuardGood();
        attacker->superguardedCount++;
        target->superguardCountTaken = attacker->superguardedCount;
#ifdef TARGET_PC
        portBattlexSuperguard(); /* battle grades */
        portAudienceRequestSuperguard(); /* the crowd's request for one (port/battle_aids.h) */
#endif
        switch (weapon->superguardsAllowed) {
            case 2:
                result = flags | DAMAGE_HIT_SUPERGUARDED;
                BattleDamageDirect(attacker->unitId, target, part, 0, 0, result, weapon->damagePattern, 0);
                return 21;
            case 3:
                flags |= DAMAGE_FLAG_LAST_HIT;
                result = flags | DAMAGE_HIT_SUPERGUARDED;
                BattleDamageDirect(attacker->unitId, target, part, 0, 0, result, weapon->damagePattern, 0);
                return 21;
            case 4:
                flags |= DAMAGE_FLAG_LAST_HIT;
                result = flags | DAMAGE_HIT_SUPERGUARDED;
                BattleDamageDirect(attacker->unitId, target, part, 0, 0, result, weapon->damagePattern, 0);
                if (attacker->hitEventCode) {
                    BattleRunHitEventDirect(attacker, (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_SUPERGUARD_COUNTER), attacker->hitEventCode);
                } else {
                    BattleDamageDirect(-5, attacker, NULL, 1, 0, (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_SUPERGUARD_COUNTER), 0, 1);
                }
                return -1;
            case 1:
            default:
                flags |= DAMAGE_FLAG_LAST_HIT;
                result = flags | DAMAGE_HIT_SUPERGUARDED;
                BattleDamageDirect(attacker->unitId, target, part, 0, 0, result, weapon->damagePattern, 0);
                BattleDamageDirect(-5, attacker, NULL, 1, 0, (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_SUPERGUARD_COUNTER), 0, 1);
                return -1;
        }
    }
    BattleCheckCounter(cwp, attacker, target, part, weapon, (u32*)&flags);
    while (cw.noHazard) {
        if (flags & DAMAGE_FLAG_LAST_HIT) {
            if (part->counterAttributes & COUNTER_ATTR_VOLATILE_EXPLOSIVE) {
                BattleRunHitEvent(target, (DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_KO | DAMAGE_FLAG_DEFEATED | DAMAGE_HIT_EXPLOSION));
                ret = 18;
                break;
            }
            if ((part->counterAttributes & COUNTER_ATTR_EXPLOSIVE) &&
                (weapon->element == ELEMENT_EXPLOSION || weapon->element == ELEMENT_ELECTRIC || weapon->element == ELEMENT_FIRE ||
                 ((weapon->special & SPECIAL_FIERY_IF_BURNED) && BtlUnit_CheckStatus(attacker, STATUS_BURN)))) {
                BattleRunHitEvent(target, (DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_KO | DAMAGE_FLAG_DEFEATED | DAMAGE_HIT_EXPLOSION));
                ret = 18;
                break;
            }
        }
        if (!(weapon->special & SPECIAL_UNGUARDABLE) && BtlUnit_GetACPossibility(target)) {
            if (BattleActionCommandGetDefenceResult() > 3) {
                BtlUnit_GetHitPos(target, part, &hit2.x, &hit2.y, &hit2.z);
                eff = effNiceEntry(0, hit2.x - 60.0f, 45.0f + hit2.y, hit2.z - 10.0f);
                ((NiceEffectWork*)eff->userdata)->overallScale = 0.75f;
#ifdef TARGET_PC
                NICE_WORK_GUARD((NiceEffectWork*)eff->userdata) = 1; /* (a guard's: the remake's guard colours) */
                portPopupGuard(target, part, 0); // Enhancements battle pop-ups
                portGuardHitLog(attacker, target, 0);
                portGuardNotesGuard(attacker, target, 1);
                portBattlexGuard(); /* the recap */
#endif
                flags |= DAMAGE_FLAG_GUARDED;
#ifdef TARGET_PC
                if (portGuardSoundPlays(2))
#endif
                psndSFXOn("SFX_SYSTEM_NICE1");
#ifdef TARGET_PC
                portCaptionSfx("PORT_GUARD", NULL); /* the sound is the action commands' Nice */
#endif
                BattleAudience_Case_GuardGood();
            } else {
                BattleAudience_Case_GuardBad();
            }
        }
        if ((weapon->special & SPECIAL_FLIPS_SHELLED) && (part->attributes & PART_ATTR_SHELLED)) {
            pierce = 1;
            flags |= DAMAGE_FLAG_FLIPPED;
        }
        if ((weapon->special & SPECIAL_FLIPS_BOMB_FLIPPABLE) && (part->attributes & PART_ATTR_BOMB_FLIPPABLE)) {
            pierce = 1;
            flags |= DAMAGE_FLAG_FLIPPED;
        }
        if ((weapon->special & SPECIAL_GROUNDS_WINGED) && (part->attributes & PART_ATTR_WINGED)) {
            pierce = 1;
            if (flags & DAMAGE_FLAG_LAST_HIT) {
                flags |= DAMAGE_FLAG_GROUNDED;
            }
        }
        BattleCheckPikkyoro(weapon, (u32*)&flags);
        damage = BattleCalculateDamage(attacker, target, part, weapon, &result, flags);
        fpDamage = BattleCalculateFpDamage(attacker, target, part, weapon, &result, flags);
        target->hpDamageCount++;
        if (!(flags & DAMAGE_FLAG_GUARDED)) {
            if (flags & DAMAGE_FLAG_STATUS_ANY_HIT) {
                status = BattleSetStatusDamageFromWeapon(attacker, target, part, weapon, flags);
            } else if (flags & DAMAGE_FLAG_LAST_HIT) {
                status = BattleSetStatusDamageFromWeapon(attacker, target, part, weapon, flags);
            }
        }
        if ((result & DAMAGE_HIT_MASK) == DAMAGE_HIT_NONE && pierce) {
            result = flags | DAMAGE_HIT_NORMAL;
        }
        if ((result & DAMAGE_HIT_MASK) == DAMAGE_HIT_NONE && (weapon->damagePattern == 0x13 || weapon->damagePattern == 0x1B)) {
            result = flags | DAMAGE_HIT_NORMAL;
        }
        if ((result & DAMAGE_HIT_MASK) == DAMAGE_HIT_NONE && status) {
            if (status & STATUS_RESULT_AILMENT) {
                result = flags | DAMAGE_HIT_NORMAL;
            } else {
                result = flags | DAMAGE_HIT_STATUS_ONLY;
            }
        }
        if (status & STATUS_RESULT_FRIGHT) {
            result = flags | DAMAGE_HIT_FRIGHT;
        }
        if (status & STATUS_RESULT_GALE_FORCE) {
            result = flags | DAMAGE_HIT_GALE_FORCE;
        }
        if (((u32)flags & DAMAGE_FLAG_LAST_HIT) && (status & STATUS_RESULT_INSTANT_KILL)) {
            code = (DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_KO | DAMAGE_FLAG_DEFEATED | DAMAGE_HIT_NORMAL);
            target->damagePattern = 0;
            _checkDamageCode_EmergencyRevival(target, (u32*)&code);
            BattleRunHitEvent(target, code);
            ret = 18;
            break;
        }
        if (((u32)flags & DAMAGE_FLAG_LAST_HIT) && (weapon->special & SPECIAL_SHATTERS_FREEZE) && BtlUnit_CheckStatus(target, STATUS_FREEZE) && irand(100) < 0) {
            code2 = (DAMAGE_FLAG_SHATTER | DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_KO | DAMAGE_FLAG_DEFEATED | DAMAGE_HIT_NORMAL);
            _checkDamageCode_EmergencyRevival(target, (u32*)&code2);
            BattleRunHitEvent(target, code2);
            ret = 18;
            break;
        }
        if (!status && !damage && !fpDamage && !pierce) {
            ret = 19;
            if (target->currentKind >= UNIT_GOOMBA && target->currentKind < UNIT_UNUSED_TREE && weapon->damagePattern != 0x1B) {
                BattleAudience_Case_EnemyNoDamage();
            }
        } else {
            ret = 18;
            if (target->currentKind >= UNIT_GOOMBA && target->currentKind < UNIT_UNUSED_TREE && (damage > 0 || status)) {
                BattleAudience_Case_EnemyDamage(damage);
            }
        }
        pattern = weapon->damagePattern;
        if (pattern == 0x14 && cw.msg) {
            pattern = 0;
        }
        if (pattern == 0xE || pattern == 0x10) {
            if (target->attributeFlags & UNIT_ATTR_NO_HAMMER_KNOCKBACK) {
                pattern = 0;
            }
            if (irand(100) >= target->kindParams->hammerKnockbackChance) {
                pattern = 0;
            }
            if (!(flags & DAMAGE_FLAG_AC_SUCCESS)) {
                pattern = 0;
            }
        }
        if (status & STATUS_RESULT_SLEEP) {
            BattleDamageDirect(attacker->unitId, target, part, damage, fpDamage, result, pattern, 0);
        } else {
            BattleDamageDirect(attacker->unitId, target, part, damage, fpDamage, result, pattern, 1);
        }
        break;
    }
    attacker->superguardedCount++;
    target->superguardCountTaken = attacker->superguardedCount;
    if (cw.msg) {
        if (cw.payback) {
            cw.count += damage * 50 / 100;
        }
        if (cw.holdFast) {
            cw.count += damage * 50 / 100;
        }
        if (cw.returnPostage) {
            cw.count += damage * 50 / 100;
        }
        if (cw.inflictPoison) {
            r1 = 0;
            BattleSetStatusDamage(&r1, attacker, part, 0, 4, 100, 0, 3, 1);
        }
        if (cw.inflictFreeze) {
            r2 = 0;
            BattleSetStatusDamage(&r2, attacker, part, 0, 9, 100, 0, 3, 1);
        }
        if (cw.inflictBurn) {
            r3 = 0;
            BattleSetStatusDamage(&r3, attacker, part, 0, 8, 100, 0, 3, 1);
        }
        if (cw.inflictElectric) {
            r4 = 0;
            BattleSetStatusDamage(&r4, attacker, part, 0, 6, 100, 0, 3, 1);
        }
        if (!cw.count) {
            cw.count = 1;
        }
        if (!attacker->alliance) {
            BattleAudience_Case_Countered();
        }
        if (cw.holdFast) {
            BtlUnit_GetHitPos(target, part, &pos.x, &pos.y, &pos.z);
            effBombEntry(0, pos.x, pos.y, pos.z, 1.0f);
            psndSFXOn_3D("SFX_BTL_THUNDERS_ATTACK4", &pos);
            BattleFogForceStop();
        }
        BattleActionCommandStop(wp);
        BattleAcHelpSetDispType(0);
        BattleDamageDirect(-5, attacker, NULL, cw.count, 0, cw.msg, 0, 1);
        if (cw.hitEvent) {
            target->damagePattern = 0;
            BattleRunHitEvent(target, cw.hitEvent);
        }
        return -1;
    }
    return ret;
}

/**
 * Redirects an attack on *unitIdx to its bodyguard: the first unit whose protectId names the target, that was not
 * hit or declared a guard this action, whose status lets it guard (BtlUnit_CanGuardStatus) and that has a
 * PART_ATTR_GUARD_COVER part steps in; both run their guard hit events (0x1029 on the target, 0x1038 on the guard)
 * and *unitIdx/*partIdx become the guard's.
 */
void PORT_HOOKABLE(BattleAttackDeclare)(s32* unitIdx, s32* partIdx) {
    s32 i;
    BattleUnit* unit;
    BattleUnitPart* part;
    BattleWork* wp;
    s32 j;
    s32 n;
#ifdef TARGET_PC
    sGuardSoundOnce = 0; /* (a new attack: a hit on everyone cut off before its end never holds the next's sounds) */
#endif

    i = 0;
    wp = _battleWorkPointer;
    for (; i < BATTLE_UNIT_MAX; i++) {
        if (i == *unitIdx) {
            continue;
        }
        unit = BattleGetUnitPtr(wp, i);
        if (!unit) {
            continue;
        }
        if (unit->protectId != *unitIdx) {
            continue;
        }
        if (unit->tokenFlags & TOKEN_FLAG_WAS_HIT) {
            continue;
        }
        if (unit->tokenFlags & TOKEN_FLAG_GUARD_DECLARED) {
            continue;
        }
        if (!BtlUnit_CanGuardStatus(unit)) {
            continue;
        }
        n = (u8)unit->kindParams->numParts;
        part = unit->parts;
        for (j = 0; j < n; j++) {
            if (part->attributes & PART_ATTR_GUARD_COVER) {
                break;
            }
            part = part->nextPart;
        }
        if (j < n) {
            break;
        }
    }
    if (i < BATTLE_UNIT_MAX) {
        BattleGetUnitPtr(wp, *unitIdx)->damagePattern = 0;
        BattleRunHitEvent(BattleGetUnitPtr(wp, *unitIdx), 0x1029);
        BattleGetUnitPtr(wp, *unitIdx)->tokenFlags |= TOKEN_FLAG_GUARD_DECLARED;
        wp->flags |= BATTLE_FLAG_GUARD_MOVE;
        unit->damagePattern = 0;
        BattleRunHitEvent(unit, 0x1038);
        unit->tokenFlags |= TOKEN_FLAG_GUARDING;
        *unitIdx = i;
        *partIdx = part->kindPartParams->partNum;
    }
}

/**
 * Finds the bodyguard covering unitIdx (as BattleAttackDeclare) and returns it in outUnit/outPart,
 * -1 when there is none, starting the same guard events.
 */
static void __declare(s32 unitIdx, s32 partIdx, s32* outUnit, s32* outPart) {
    s32 i;
    BattleUnit* unit;
    BattleUnitPart* part;
    BattleWork* wp;
    s32 j;
    s32 n;

    i = 0;
    wp = _battleWorkPointer;
    *outUnit = -1;
    *outPart = 0;
    for (; i < BATTLE_UNIT_MAX; i++) {
        if (i == unitIdx) {
            continue;
        }
        unit = BattleGetUnitPtr(wp, i);
        if (!unit) {
            continue;
        }
        if (unit->protectId != unitIdx) {
            continue;
        }
        if (unit->tokenFlags & TOKEN_FLAG_WAS_HIT) {
            continue;
        }
        if (unit->tokenFlags & TOKEN_FLAG_GUARD_DECLARED) {
            continue;
        }
        if (!BtlUnit_CanGuardStatus(unit)) {
            continue;
        }
        n = (u8)unit->kindParams->numParts;
        part = unit->parts;
        for (j = 0; j < n; j++) {
            if (part->attributes & PART_ATTR_GUARD_COVER) {
                break;
            }
            part = part->nextPart;
        }
        if (j < n) {
            break;
        }
    }
    if (i < BATTLE_UNIT_MAX) {
        BattleGetUnitPtr(wp, unitIdx)->damagePattern = 0;
        BattleRunHitEvent(BattleGetUnitPtr(wp, unitIdx), 0x1029);
        BattleGetUnitPtr(wp, unitIdx)->tokenFlags |= TOKEN_FLAG_GUARD_DECLARED;
        wp->flags |= BATTLE_FLAG_GUARD_MOVE;
        unit->damagePattern = 0;
        BattleRunHitEvent(unit, 0x1038);
        unit->tokenFlags |= TOKEN_FLAG_GUARDING;
        *outUnit = i;
        *outPart = part->kindPartParams->partNum;
    }
}

/**
 * For multi-target attacks: swaps every target that has a bodyguard for the guard
 * and drops duplicate entries from the target list.
 */
void PORT_HOOKABLE(BattleAttackDeclareAll)(BattleWork* wp) {
    s32 i;
    BattleWorkWeaponTargets* wt = &wp->weaponTargets;
    BattleWorkTarget* t;
    s32 j;
    s32 k;
    s32 unit;
    s32 part;
#ifdef TARGET_PC
    sGuardSoundOnce = 0; /* (a new attack: a hit on everyone cut off before its end never holds the next's sounds) */
#endif

    for (i = 0; i < wt->numTargets; i++) {
        t = &wt->targets[wt->targetIndices[i]];
        __declare(t->unitIdx, t->partIdx, &unit, &part);
        if (unit != -1) {
            for (j = 0; j < wt->numTargets; j++) {
                if (wt->targets[wt->targetIndices[j]].unitIdx == unit) {
                    for (k = j; k < wt->numTargets - 1; k++) {
                        wt->targetIndices[k] = wt->targetIndices[k + 1];
                    }
                    if (j <= i) {
                        i--;
                    }
                    wt->numTargets--;
                    break;
                }
            }
            t->unitIdx = unit;
            t->partIdx = part;
        }
    }
    wt->currentTarget = 0;
}

/** Clears a counter-check record before a hit (noHazard = 1: nothing hurts the attacker). */
void PORT_HOOKABLE(BattleInitCounterPreCheckWork)(CounterWork* work) {
    memset(work, 0, sizeof(CounterWork));
    work->noHazard = 1;
}

/**
 * Fills work with the contact hazard the attacker meets on part:
 * top or pre-emptive spikes, fire, ice, electric, explosion, poison, Payback, Hold Fast, Return Postage,
 * each unless the weapon resists it or a badge (Spike Shield, Ice Power) protects the attacker.
 * Sets the counter's damage, message, hit event and status side effects; returns 0 without an attacker.
 */
s32 PORT_HOOKABLE(BattleCheckCounter)(CounterWork* work, BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part, BattleWeapon* weapon, u32* flags) {
    if (!attacker) {
        return 0;
    }
    work->count = 0;
    if ((part->counterAttributes & COUNTER_ATTR_TOP_SPIKY) && !attacker->badgesEquipped.SpikeShield && !(weapon->counterResistFlags & COUNTER_RESIST_TOP_SPIKY)) {
        work->type = DAMAGE_HIT_COUNTER_TOP_SPIKY;
        work->msg = (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_COUNTER_TOP_SPIKY);
        work->count++;
        work->hitEvent = 0x1F;
        *flags |= DAMAGE_FLAG_LAST_HIT;
        work->noHazard = 0;
    } else if ((part->counterAttributes & COUNTER_ATTR_PREEMPTIVE_FRONT_SPIKY) && !attacker->badgesEquipped.SpikeShield && !(weapon->counterResistFlags & COUNTER_RESIST_PREEMPTIVE_SPIKY)) {
        work->type = DAMAGE_HIT_COUNTER_PREEMPTIVE_SPIKY;
        work->msg = (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_COUNTER_PREEMPTIVE_SPIKY);
        work->count++;
        work->hitEvent = 0x20;
        *flags |= DAMAGE_FLAG_LAST_HIT;
        work->noHazard = 0;
    } else if ((part->counterAttributes & COUNTER_ATTR_FRONT_SPIKY) && !attacker->badgesEquipped.SpikeShield && !(weapon->counterResistFlags & COUNTER_RESIST_FRONT_SPIKY)) {
        work->type = DAMAGE_HIT_COUNTER_FRONT_SPIKY;
        work->msg = (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_COUNTER_FRONT_SPIKY);
        work->count++;
        work->hitEvent = 0x21;
        *flags |= DAMAGE_FLAG_LAST_HIT;
        work->noHazard = 0;
    } else if (((part->counterAttributes & COUNTER_ATTR_FIERY) || (part->counterAttributes & COUNTER_ATTR_FIERY_STATUS)) && !attacker->badgesEquipped.IcePower && !(weapon->counterResistFlags & COUNTER_RESIST_FIERY)) {
        work->type = DAMAGE_HIT_COUNTER_FIERY;
        work->msg = (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_COUNTER_FIERY);
        work->count++;
        work->hitEvent = 0x22;
        *flags |= DAMAGE_FLAG_LAST_HIT;
        work->noHazard = 0;
        if (part->counterAttributes & COUNTER_ATTR_FIERY_STATUS) {
            work->inflictBurn = 1;
        }
    } else if (((part->counterAttributes & COUNTER_ATTR_ICY) || (part->counterAttributes & COUNTER_ATTR_ICY_STATUS)) && !(weapon->counterResistFlags & COUNTER_RESIST_ICY)) {
        work->type = DAMAGE_HIT_COUNTER_ICY;
        work->msg = (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_COUNTER_ICY);
        work->count++;
        work->hitEvent = 0x23;
        *flags |= DAMAGE_FLAG_LAST_HIT;
        work->noHazard = 0;
        if (part->counterAttributes & COUNTER_ATTR_ICY_STATUS) {
            work->inflictFreeze = 1;
        }
    } else if (((part->counterAttributes & COUNTER_ATTR_ELECTRIC) || (part->counterAttributes & COUNTER_ATTR_ELECTRIC_STATUS)) && !(weapon->counterResistFlags & COUNTER_RESIST_ELECTRIC) && !BtlUnit_CheckStatus(attacker, STATUS_ELECTRIC)) {
        work->type = DAMAGE_HIT_COUNTER_ELECTRIC;
        work->msg = (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_COUNTER_ELECTRIC);
        work->count++;
        work->hitEvent = 0x24;
        *flags |= DAMAGE_FLAG_LAST_HIT;
        work->noHazard = 0;
        if (part->counterAttributes & COUNTER_ATTR_ELECTRIC_STATUS) {
            work->inflictElectric = 1;
        }
    } else {
        if ((part->counterAttributes & COUNTER_ATTR_EXPLOSIVE) && !(weapon->counterResistFlags & COUNTER_RESIST_EXPLOSIVE)) {
            if (weapon->element == ELEMENT_EXPLOSION || weapon->element == ELEMENT_ELECTRIC || weapon->element == ELEMENT_FIRE ||
                ((weapon->special & SPECIAL_FIERY_IF_BURNED) && BtlUnit_CheckStatus(attacker, STATUS_BURN))) {
                work->type = DAMAGE_HIT_COUNTER_EXPLOSIVE;
                work->msg = (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_COUNTER_EXPLOSIVE);
                work->count++;
                *flags |= DAMAGE_FLAG_LAST_HIT;
            }
        }
        if ((part->counterAttributes & COUNTER_ATTR_VOLATILE_EXPLOSIVE) && !(weapon->counterResistFlags & COUNTER_RESIST_VOLATILE_EXPLOSIVE)) {
            work->type = DAMAGE_HIT_COUNTER_VOLATILE_EXPLOSIVE;
            work->msg = (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_COUNTER_VOLATILE_EXPLOSIVE);
            work->count++;
            *flags |= DAMAGE_FLAG_LAST_HIT;
        }
        if ((BtlUnit_CheckStatus(target, STATUS_ELECTRIC) || (part->counterAttributes & COUNTER_ATTR_ELECTRIC) || (part->counterAttributes & COUNTER_ATTR_ELECTRIC_STATUS)
#ifdef TARGET_PC
             || portPm64ShockingBody(attacker, target, weapon) /* Watt's electrified body: the hit lands, the toucher takes 1 */
#endif
             ) &&
            !(weapon->counterResistFlags & COUNTER_RESIST_ELECTRIC) && !BtlUnit_CheckStatus(attacker, STATUS_ELECTRIC)) {
            work->type = DAMAGE_HIT_COUNTER_ELECTRIFIED;
            work->msg = (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_COUNTER_ELECTRIFIED);
            work->count++;
            *flags |= DAMAGE_FLAG_LAST_HIT;
            if (part->counterAttributes & COUNTER_ATTR_ELECTRIC_STATUS) {
                work->inflictElectric = 1;
            }
        }
        if (BtlUnit_CheckStatus(target, STATUS_PAYBACK) && !(weapon->counterResistFlags & COUNTER_RESIST_PAYBACK)) {
            work->type = DAMAGE_HIT_COUNTER_PAYBACK;
            work->msg = (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_COUNTER_PAYBACK);
            *flags |= DAMAGE_FLAG_LAST_HIT;
            work->payback = 1;
        }
        if (((part->counterAttributes & COUNTER_ATTR_POISON) || (part->counterAttributes & COUNTER_ATTR_POISON_STATUS)) && !(weapon->counterResistFlags & COUNTER_RESIST_POISON)) {
            work->type = DAMAGE_HIT_COUNTER_POISON;
            work->msg = (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_COUNTER_POISON);
            *flags |= DAMAGE_FLAG_LAST_HIT;
            work->payback = 1;
            if (part->counterAttributes & COUNTER_ATTR_POISON_STATUS) {
                work->inflictPoison = 1;
            }
        }
        if (BtlUnit_CheckStatus(target, STATUS_HOLD_FAST) && !(weapon->counterResistFlags & COUNTER_RESIST_HOLD_FAST)) {
            work->type = DAMAGE_HIT_COUNTER_HOLD_FAST;
            work->msg = (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_COUNTER_HOLD_FAST);
            *flags |= DAMAGE_FLAG_LAST_HIT;
            work->holdFast = 1;
        }
        if (target->badgesEquipped.ReturnPostage && !(weapon->counterResistFlags & COUNTER_RESIST_PAYBACK)) {
            work->type = DAMAGE_HIT_COUNTER_PAYBACK;
            work->msg = (DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_COUNTER_PAYBACK);
            *flags |= DAMAGE_FLAG_LAST_HIT;
            work->returnPostage = 1;
        }
    }
    switch (work->type) {
        case DAMAGE_HIT_COUNTER_TOP_SPIKY:
            return 8;
        case DAMAGE_HIT_COUNTER_PREEMPTIVE_SPIKY:
            return 7;
        case DAMAGE_HIT_COUNTER_FRONT_SPIKY:
            return 9;
        case DAMAGE_HIT_COUNTER_FIERY:
            return 10;
        case DAMAGE_HIT_COUNTER_ICY:
            return 11;
        case DAMAGE_HIT_COUNTER_EXPLOSIVE:
            return 12;
        case DAMAGE_HIT_COUNTER_VOLATILE_EXPLOSIVE:
            return 13;
        case DAMAGE_HIT_COUNTER_ELECTRIFIED:
            if (1) {
                return 14;
            }
        case DAMAGE_HIT_COUNTER_POISON:
            return 15;
        case DAMAGE_HIT_COUNTER_PAYBACK:
            return 16;
        case DAMAGE_HIT_COUNTER_HOLD_FAST:
            return 17;
    }
    return 0;
}

#ifdef TARGET_PC
/* Damage preview (port/include/port/battle_aids.h): one hit's result as BattlePreCheckDamage, BattleCheckCounter and
 * BattleCalculateDamage would give it, its action command landed, and nothing changed: no random roll (a roll that
 * could make it miss reads "up to"), Charge not spent, the action command's result put back.
 * Nothing it touches stays touched: the two units, the part and the game's random numbers are put back as they were,
 * and the hooks around the two (a mod's damage event, Lua's "damage" filter, Boss Rush's and the raid's phase
 * counts, the PM64 bosses' last hit) never run: the bodies are called, not the dispatchers. A preview that left a
 * mark slowed every battle (a Lua listener, a counted hit) and would part a turn replay or an online battle from
 * the game it copies. */
#if defined(PORT_MODS) || defined(PORT_HEADLESS_HOOKS)
#define PREVIEW_COUNTER BattleCheckCounter__body
#define PREVIEW_DAMAGE BattleCalculateDamage__body
#else
#define PREVIEW_COUNTER BattleCheckCounter
#define PREVIEW_DAMAGE BattleCalculateDamage
#endif
static int previewWorkedOut(BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part, BattleWeapon* weapon,
                            int* amount, int* upTo);

int portBattleDamagePreview(BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part, BattleWeapon* weapon,
                            int* amount, int* upTo) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit keptAttacker, keptTarget;
    BattleUnitPart keptPart;
    s32 acResult;
    u32 seed;
    int kind;
    if (wp == NULL || attacker == NULL || target == NULL || part == NULL) {
        *amount = 0;
        *upTo = 0;
        return PORT_PREVIEW_NONE;
    }
    memcpy(&keptAttacker, attacker, sizeof(keptAttacker));
    memcpy(&keptTarget, target, sizeof(keptTarget));
    memcpy(&keptPart, part, sizeof(keptPart));
    acResult = wp->actionCommands.result;
    seed = portRandState();
    portRuleTraceHold(1); /* (its sums' rules are the hit's, not this look: the trace tells the hit's) */
    kind = previewWorkedOut(attacker, target, part, weapon, amount, upTo);
    portRuleTraceHold(0);
    portRandSetState(seed);
    wp->actionCommands.result = acResult;
    memcpy(part, &keptPart, sizeof(keptPart));
    memcpy(target, &keptTarget, sizeof(keptTarget));
    memcpy(attacker, &keptAttacker, sizeof(keptAttacker));
    return kind;
}

static int previewWorkedOut(BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part, BattleWeapon* weapon,
                            int* amount, int* upTo) {
    BattleWork* wp = _battleWorkPointer;
    CounterWork cw;
    u32 flags = DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS;
    u32 result = 0;
    u32 tokens;
    s32 acResult;
    s32 damage;
    WeaponPowerFn fn;

    *amount = 0;
    *upTo = 0;
    if (wp == NULL || attacker == NULL || target == NULL || part == NULL || weapon == NULL ||
        (fn = weapon->hpDamageFn) == NULL || fn == weaponGetACOutputParam) {
        return PORT_PREVIEW_NONE;
    }
    /* BattlePreCheckDamage's sure misses, in its order */
    if ((part->attributes & PART_ATTR_EVASIVE) && !(weapon->special & SPECIAL_HITS_EVASIVE_PARTS)) {
        return PORT_PREVIEW_MISS;
    }
    if (!(weapon->special & SPECIAL_ALWAYS_HITS)) {
        if (BtlUnit_CheckStatus(target, STATUS_INVISIBLE) || (target->attributeFlags & UNIT_ATTR_INTANGIBLE) ||
            (target->attributeFlags & UNIT_ATTR_VEILED)) {
            return PORT_PREVIEW_MISS;
        }
        if ((part->counterAttributes & COUNTER_ATTR_PREEMPTIVE_FRONT_SPIKY) &&
            !(weapon->counterResistFlags & COUNTER_RESIST_PREEMPTIVE_SPIKY) && !attacker->badgesEquipped.SpikeShield) {
            return PORT_PREVIEW_HURTS_BACK;
        }
        if (part->attributes & PART_ATTR_INTANGIBLE) {
            return PORT_PREVIEW_MISS;
        }
        /* its rolls: a lucky badge, Dodgy, the move's accuracy (halved Dizzy or in fog) */
        if (target->badgesEquipped.PrettyLucky || target->badgesEquipped.LuckyDay ||
            (target->badgesEquipped.CloseCall && target->currentHp <= target->kindParams->dangerHP) ||
            (BtlUnit_CheckStatus(target, STATUS_DODGY) && !BtlUnit_CheckStatus(target, STATUS_SLEEP) &&
             !BtlUnit_CheckStatus(target, STATUS_STOP)) ||
            (u8)weapon->baseAccuracy < 100 || BtlUnit_CheckStatus(attacker, STATUS_DIZZY) ||
            wp->stageObjectWork.fogEffect != NULL) {
            *upTo = 1;
        }
    }
    /* a counter that stops the hit (spikes, fire, ice, a shock): Mario is hurt, the enemy isn't */
    BattleInitCounterPreCheckWork(&cw);
    PREVIEW_COUNTER(&cw, attacker, target, part, weapon, &flags);
    if (!cw.noHazard) {
        return PORT_PREVIEW_HURTS_BACK;
    }
    /* the sum itself, its action command landed (a missed one gives less: "up to") */
    if (fn == weaponGetPowerFromMarioJumpLv || fn == weaponGetPowerFromMarioHammerLv || fn == weaponGetPowerOverlapJump1 ||
        fn == weaponGetPowerOverlapHammer1 || fn == weaponGetPowerFromPartyAttackLv ||
        ((weapon->special & SPECIAL_BADGE_BUFFABLE) && attacker->badgesEquipped.AllOrNothing)) {
        *upTo = 1;
    }
    tokens = attacker->tokenFlags;
    acResult = wp->actionCommands.result;
    wp->actionCommands.result |= 2;
    damage = PREVIEW_DAMAGE(attacker, target, part, weapon, &result, flags);
    wp->actionCommands.result = acResult;
    attacker->tokenFlags = tokens;
    if (result & DAMAGE_FLAG_HEAL) {
        *amount = damage < 0 ? -damage : damage;
        return PORT_PREVIEW_HEAL;
    }
    *amount = damage;
    return PORT_PREVIEW_DAMAGE;
}

/* Status odds (port/include/port/battle_aids.h): BattleSetStatusDamage's chance for each status that works against
 * an enemy the weapon carries, as its roll would see it once the hit lands, with nothing changed and nothing
 * rolled: the part's and the unit's immunities (Allergic, Feeling Fine, Ice Power), the move's base chance with
 * the attacker's badges, the target's vulnerability and Gale Force's level difference. */
int portBattleStatusOdds(BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part, BattleWeapon* weapon,
                         int* types, int* chances, int max) {
    /* the statuses that work against an enemy, in the order they are told */
    static const s8 kHurts[] = {1, 2, 3, 4, 5, 8, 9, 11, 13, 15, 20, 25, 26, 27};
    int n = 0;
    u32 k;
    if (attacker == NULL || target == NULL || part == NULL || weapon == NULL || max <= 0) {
        return 0;
    }
    for (k = 0; k < sizeof(kHurts) && n < max; k++) {
        const s32 type = kHurts[k];
        const s32 rate = (s8)_getSickStatusRate(weapon, type);
        s32 regist, chance, levelDiff = 0;
        s8 time, strength;
        if (rate <= 0) {
            continue;
        }
        _getSickStatusParam(attacker, weapon, (u32)type, &time, &strength);
        /* (one with no turns or no strength only takes a status away: no odds to tell) */
        if ((type >= 1 && type <= 9 && time == 0) || ((type == 11 || type == 13 || type == 15) && strength == 0) ||
            (type == 20 && time <= 0)) {
            continue;
        }
        if (type == 26) {
            levelDiff = attacker->level - target->level;
        }
        chance = rate;
        /* BattleSetStatusDamage's refusals, in its order */
        if (part->attributes & (PART_ATTR_IMMUNE_TO_DAMAGE_OR_STATUS | PART_ATTR_IMMUNE_TO_STATUS)) {
            chance = 0;
        }
#if VERSION >= VERSION_JP
        if (BtlUnit_CheckStatus(target, STATUS_ALLERGIC)) {
            chance = 0;
        }
#endif
        if ((part->attributes & PART_ATTR_IMMUNE_TO_MOST_STATUS) &&
            (type == 1 || type == 2 || type == 3 || type == 4 || type == 5 || type == 8 || type == 9 || type == 0xb ||
             type == 0xd || type == 0xf || type == 0x14 || type == 0x19 || type == 0x1a || type == 0x1b)) {
            chance = 0;
        }
        if (target->badgesEquipped.FeelingFine &&
            (type == 1 || type == 2 || type == 3 || type == 4 || type == 5 || type == 0xb || type == 0xd ||
             type == 0xf || type == 0x1b)) {
            chance = 0;
        }
        if (type == 8 && target->badgesEquipped.IcePower) {
            chance = 0;
        }
        if (chance > 0) {
            regist = _getRegistStatus(target, type);
            if (!(weapon->special & SPECIAL_IGNORE_STATUS_VULNERABILITY) || regist == 0) {
                chance = chance * regist / 100;
                if (!(weapon->special & SPECIAL_IGNORE_STATUS_VULNERABILITY) && regist > 0) {
                    chance += levelDiff;
                }
            }
        }
        types[n] = type;
        chances[n] = chance < 0 ? 0 : chance > 100 ? 100 : chance;
        n++;
    }
    return n;
}
#endif

#if defined(PORT_MODS) || defined(PORT_HEADLESS_HOOKS)
#include "port/hooks/src_battle_battle_damage.inc"
#endif
