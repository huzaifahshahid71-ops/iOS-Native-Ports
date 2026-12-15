/* An Archipelago seed's enemy and boss randomizers: the game's side
 * (port/include/port/ap_enemies.h, docs/ARCHIPELAGO.md). Written from the
 * decomp and the TTYD apworld's public tables and option texts (MIT); nothing
 * here comes from the TTYD AP mod.
 *
 * The client (port/archipelago/ap_enemies.cpp) adds every battle group of the
 * apworld's table with the units the seed gives it, then commits: each
 * changed fight gets a copy of its group with the new units, made from that
 * kind's entry in one of the table's groups (the fight's own REL's, else the
 * Pit's, else any REL's: with the RELs linked into the executable every
 * area's units, scripts and data are there, linked or not, and a unit's
 * model is loaded by its name from the disc). A kind is found by the
 * table's ids, each matched to one of its group's units: the apworld's ids
 * aren't always the units' kinds (the Shadow Queen's second fight is 0x95,
 * her unit 0x94 with unit work 1), and units a table lineup doesn't list
 * (the X-Naut crowd beside Crump) stay in their fight. A kind no group has
 * keeps the fight's own unit there. npcSetupBattleInfo gives an NPC the copy before it
 * rolls the held items, so they, the coins, the first strike's level check
 * and the battle all see the new lineup.
 *
 * Stats: an enemy takes the HP (in proportion: difficulty and level sync
 * stay), defence and attack of the unit whose place it took; a boss its HP
 * and level, Cortez a third of the HP with the nerfs on. An enemy's attack is
 * its strongest fixed-damage weapon's damage; a hit by it is scaled by the
 * replaced one's over its own. The units' kinds and weapons are never
 * written: the scaling is on the battle's units and their hits. */
#include "port/ap_enemies.h"
#include "battle/battle.h"
#include "battle/battle_database_common.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/npcdrv.h"
#include "mario/mariost.h"

#include <stddef.h>
#include <stdio.h>
#include <string.h>

typedef struct ApFight {
    BattleGroupSetup* group;           /* the game's */
    const BattleGroupSetup* statsFrom; /* whose units set the stats */
    const char* name;
    const char* rel;
    unsigned char boss;
    unsigned char count;
    unsigned char changed;
    unsigned char logged;
    unsigned char ids[PORT_AP_ENEMIES_UNITS];
    unsigned char tableCount;
    unsigned char tableIds[PORT_AP_ENEMIES_UNITS]; /* the table's own lineup */
    unsigned char slotOf[PORT_AP_ENEMIES_UNITS];   /* by table slot: the group's unit it is */
    const BattleUnitKind* was[PORT_AP_ENEMIES_UNITS]; /* by the copy's slot: the unit it replaced */
    BattleGroupSetup copy;
    BattleUnitSetup units[PORT_AP_ENEMIES_UNITS];
} ApFight;

/* (kept when cleared: an NPC of the room may still point at a copy until its fight is set up again) */
static ApFight sFights[PORT_AP_ENEMIES_FIGHTS];
static int sCount;
static int sOn;
static int sEnemyRando, sFormations, sEnemyStats, sBossRando, sBossStats, sBossNerfs;

typedef struct ApAttack {
    const BattleUnitKind* kind;
    int attack;
} ApAttack;
static ApAttack sAttacks[PORT_AP_ENEMIES_FIGHTS];
static int sAttackCount;

/* the battle's scaled enemies, by unit id */
typedef struct ApScaled {
    const BattleUnit* unit;
    int kind;
    short wasAttack, nowAttack;
    signed char defense; /* added to its defence */
} ApScaled;
static ApScaled sScaled[BATTLE_UNIT_MAX];

static const char* kindName(const BattleUnitKind* k) {
    return k != NULL && k->name != NULL ? k->name : "?";
}

void portApEnemiesClear(void) {
    sOn = 0;
    sCount = 0;
    sAttackCount = 0;
    memset(sScaled, 0, sizeof(sScaled));
}

void portApEnemiesSetOptions(int enemyRando, int formations, int statScaling, int bossRando, int bossStatScaling,
                             int bossNerfs) {
    sEnemyRando = enemyRando;
    sFormations = formations;
    sEnemyStats = statScaling != 0;
    sBossRando = bossRando;
    sBossStats = bossStatScaling != 0;
    sBossNerfs = bossNerfs != 0;
}

int portApEnemiesAddFight(BattleGroupSetup* group, const char* name, const char* rel, int boss,
                          const unsigned char* ids, int count, const BattleGroupSetup* statsFrom,
                          const unsigned char* tableIds, int tableCount) {
    ApFight* f;
    unsigned used = 0;
    int i, j;
    if (sCount >= PORT_AP_ENEMIES_FIGHTS || group == NULL || group->enemyData == NULL || group->numEnemies <= 0 ||
        group->numEnemies > PORT_AP_ENEMIES_UNITS || ids == NULL || count <= 0 || count > PORT_AP_ENEMIES_UNITS ||
        tableIds == NULL || tableCount <= 0 || tableCount > group->numEnemies) {
        return 0;
    }
    f = &sFights[sCount];
    /* each table slot's unit: one of the same kind, else the one in its place (a lineup as long as the
       group's), else the first left */
    for (i = 0; i < tableCount; i++) {
        int slot = -1;
        for (j = 0; j < group->numEnemies && slot < 0; j++) {
            const BattleUnitKind* k = group->enemyData[j].unitKindParams;
            if (!(used & (1u << j)) && k != NULL && (int)k->unitType == tableIds[i]) {
                slot = j;
            }
        }
        if (slot < 0 && tableCount == group->numEnemies && !(used & (1u << i))) {
            slot = i;
        }
        for (j = 0; j < group->numEnemies && slot < 0; j++) {
            if (!(used & (1u << j))) {
                slot = j;
            }
        }
        used |= 1u << slot;
        f->slotOf[i] = (unsigned char)slot;
    }
    sCount++;
    f->group = group;
    f->statsFrom = statsFrom != NULL && statsFrom->enemyData != NULL ? statsFrom : group;
    f->name = name != NULL ? name : "?";
    f->rel = rel != NULL ? rel : "";
    f->boss = (unsigned char)(boss != 0);
    f->count = (unsigned char)count;
    f->logged = 0;
    memcpy(f->ids, ids, (size_t)count);
    f->tableCount = (unsigned char)tableCount;
    memcpy(f->tableIds, tableIds, (size_t)tableCount);
    f->changed = count != tableCount || memcmp(ids, tableIds, (size_t)count) != 0;
    return 1;
}

void portApEnemiesAddWeapons(const void* kind, const void* const* weapons, int count) {
    int i, best = 0;
    if (kind == NULL || sAttackCount >= PORT_AP_ENEMIES_FIGHTS) {
        return;
    }
    for (i = 0; i < count; i++) {
        const BattleWeapon* w = (const BattleWeapon*)weapons[i];
        if (w != NULL && w->hpDamageFn == weaponGetPowerDefault && (int)w->hpDamageWork[0] > best &&
            w->hpDamageWork[0] < 100) {
            best = (int)w->hpDamageWork[0];
        }
    }
    sAttacks[sAttackCount].kind = (const BattleUnitKind*)kind;
    sAttacks[sAttackCount].attack = best;
    sAttackCount++;
}

/* a kind's attack: its own entry, else another REL's copy of the same kind; 0 unknown */
static int attackOf(const BattleUnitKind* k) {
    int i;
    if (k == NULL) {
        return 0;
    }
    for (i = 0; i < sAttackCount; i++) {
        if (sAttacks[i].kind == k) {
            return sAttacks[i].attack;
        }
    }
    for (i = 0; i < sAttackCount; i++) {
        if (sAttacks[i].kind->unitType == k->unitType && sAttacks[i].attack > 0) {
            return sAttacks[i].attack;
        }
    }
    return 0;
}

/* the main part's defence against a plain hit */
static int defenseOf(const BattleUnitKind* k) {
    int i;
    if (k == NULL || k->parts == NULL) {
        return 0;
    }
    for (i = 0; i < k->numParts; i++) {
        const BattleUnitKindPart* p = &k->parts[i];
        if ((p->attributes & PART_ATTR_MAIN) && p->defense != NULL) {
            return p->defense->defenses[ELEMENT_NORMAL];
        }
    }
    return k->parts[0].defense != NULL ? k->parts[0].defense->defenses[ELEMENT_NORMAL] : 0;
}

/* the group's unit a table slot of this kind is */
static const BattleUnitSetup* unitIn(const ApFight* f, int type) {
    int k;
    for (k = 0; k < f->tableCount; k++) {
        if (f->tableIds[k] == type && f->group->enemyData[f->slotOf[k]].unitKindParams != NULL) {
            return &f->group->enemyData[f->slotOf[k]];
        }
    }
    return NULL;
}

/* an entry for a unit of this kind: the fight's own REL's first, then the Pit's, then any REL's */
static const BattleUnitSetup* templateOf(int type, const char* rel) {
    const BattleUnitSetup* u;
    int pass, i;
    for (pass = 0; pass < 3; pass++) {
        for (i = 0; i < sCount; i++) {
            if ((pass == 0 && strcmp(sFights[i].rel, rel) != 0) || (pass == 1 && strcmp(sFights[i].rel, "jon") != 0)) {
                continue;
            }
            if ((u = unitIn(&sFights[i], type)) != NULL) {
                return u;
            }
        }
    }
    return NULL;
}

/* where the game puts 1-6 enemies across (x), and the depth that goes with each place */
static float slotX(int count, int i) {
    return 90.0f + ((float)i - (float)(count - 1) * 0.5f) * 40.0f;
}

static float depthAt(float x) {
    return x < 20.0f ? -20.0f : x < 60.0f ? -10.0f : x < 100.0f ? 0.0f : x < 140.0f ? 10.0f : 20.0f;
}

static void build(ApFight* f) {
    const BattleGroupSetup* g = f->group;
    const int same = f->count == g->numEnemies;
    int i, n = 0;
    if (f->count == f->tableCount && f->tableCount < g->numEnemies) {
        /* units the table's lineup doesn't list stay; its slots' units are replaced in their places */
        for (n = 0; n < g->numEnemies; n++) {
            f->units[n] = g->enemyData[n];
            f->was[n] = NULL;
        }
        for (i = 0; i < f->count; i++) {
            const int slot = f->slotOf[i];
            const BattleUnitSetup* t = templateOf(f->ids[i], f->rel);
            if (t == NULL) {
                printf("[ap] enemies: %s: no unit of kind 0x%02X to be had; its own unit stays\n", f->name, f->ids[i]);
                continue;
            }
            f->units[slot] = *t;
            f->units[slot].position.x = g->enemyData[slot].position.x;
            f->units[slot].position.z = g->enemyData[slot].position.z;
            f->was[slot] = slot < f->statsFrom->numEnemies ? f->statsFrom->enemyData[slot].unitKindParams : NULL;
        }
        f->copy = *g;
        f->copy.enemyData = f->units;
        return;
    }
    for (i = 0; i < f->count; i++) {
        const BattleUnitSetup* t = templateOf(f->ids[i], f->rel);
        BattleUnitSetup* u = &f->units[n];
        if (t == NULL) {
            /* a kind no group of the table has: the fight's own unit there */
            printf("[ap] enemies: %s: no unit of kind 0x%02X to be had; its own unit stays\n", f->name, f->ids[i]);
            if (i >= g->numEnemies) {
                continue;
            }
            t = &g->enemyData[i];
        }
        *u = *t;
        if (same) {
            u->position.x = g->enemyData[i].position.x;
            u->position.z = g->enemyData[i].position.z;
        } else {
            u->position.x = slotX(f->count, i);
            u->position.z = depthAt(u->position.x);
        }
        f->was[n] = i < f->statsFrom->numEnemies ? f->statsFrom->enemyData[i].unitKindParams : NULL;
        n++;
    }
    f->copy = *g;
    f->copy.numEnemies = n;
    f->copy.enemyData = f->units;
    if (n == 0) {
        f->changed = 0;
    }
}

int portApEnemiesCommit(void) {
    int i, changed = 0;
#ifndef PORT_RELS_STATIC
    /* RELs as modules: only the linked area's units are in memory, and the client can't find the others' */
    if (sCount > 0) {
        printf("[ap] enemies: this build loads its RELs as modules; the fights stay as they are\n");
        fflush(stdout);
    }
    sOn = 0;
    return 0;
#endif
    for (i = 0; i < sCount; i++) {
        if (sFights[i].changed) {
            build(&sFights[i]);
            changed += sFights[i].changed;
        }
    }
    printf("[ap] enemies: %d of %d fights changed (enemies %d%s, bosses %d; stats: enemies %s, bosses %s%s)\n",
           changed, sCount, sEnemyRando, sFormations == 1 ? " singular" : "", sBossRando, sEnemyStats ? "on" : "off",
           sBossStats ? "on" : "off", sBossStats && sBossNerfs ? " with the nerfs" : "");
    fflush(stdout);
    sOn = changed > 0;
    return changed;
}

/* --- in the game --- */

static void logFight(ApFight* f) {
    char line[512];
    int at, i;
    at = snprintf(line, sizeof(line), "[ap] enemies: %s %s (%s):", gp != NULL ? gp->currentMapName : "", f->name,
                  f->boss ? "boss" : "encounter");
    for (i = 0; i < f->group->numEnemies && at > 0 && at < (int)sizeof(line); i++) {
        at += snprintf(line + at, sizeof(line) - (size_t)at, "%s %s", i > 0 ? "," : "",
                       kindName(f->group->enemyData[i].unitKindParams));
    }
    if (at > 0 && at < (int)sizeof(line)) {
        at += snprintf(line + at, sizeof(line) - (size_t)at, " ->");
    }
    for (i = 0; i < f->copy.numEnemies && at > 0 && at < (int)sizeof(line); i++) {
        at += snprintf(line + at, sizeof(line) - (size_t)at, "%s %s", i > 0 ? "," : "",
                       kindName(f->units[i].unitKindParams));
    }
    printf("%s\n", line);
    fflush(stdout);
}

BattleGroupSetup* portApEnemiesGroup(BattleGroupSetup* group) {
    int i;
    if (!sOn || group == NULL) {
        return group;
    }
    for (i = 0; i < sCount; i++) {
        ApFight* f = &sFights[i];
        if (f->group == group) {
            if (!f->changed) {
                return group;
            }
            if (!f->logged) {
                f->logged = 1;
                logFight(f);
            }
            return &f->copy;
        }
    }
    return group;
}

static ApFight* fightOfCopy(const BattleGroupSetup* g) {
    const char* p = (const char*)g;
    const char* first = (const char*)&sFights[0].copy;
    int i;
    if (g == NULL || p < first || p >= (const char*)&sFights[PORT_AP_ENEMIES_FIGHTS]) {
        return NULL;
    }
    i = (int)((p - first) / (ptrdiff_t)sizeof(ApFight));
    return i >= 0 && i < sCount && &sFights[i].copy == g && sFights[i].changed ? &sFights[i] : NULL;
}

static int clampi(int v, int lo, int hi) {
    return v < lo ? lo : v > hi ? hi : v;
}

void portApEnemiesSpawn(BattleUnit* unit) {
    BattleWork* wp = _battleWorkPointer;
    const BattleGroupSetup* g;
    const BattleUnitKind* was;
    const BattleUnitKind* now;
    ApFight* f;
    int slot, hp;
    if (unit == NULL || unit->unitId < 0 || unit->unitId >= BATTLE_UNIT_MAX) {
        return;
    }
    if (unit->groupSetupId == 0) {
        memset(sScaled, 0, sizeof(sScaled)); /* a new battle's first enemy */
    }
    if (!sOn || wp == NULL || wp->fbatInfo == NULL || wp->fbatInfo->setup == NULL) {
        return;
    }
    g = wp->fbatInfo->setup->groupSetup;
    slot = unit->groupSetupId;
    if ((f = fightOfCopy(g)) == NULL || slot < 0 || slot >= f->copy.numEnemies) {
        return;
    }
    was = f->was[slot];
    now = unit->kindParams;
    if (was == NULL || now == NULL || was->unitType == now->unitType || (f->boss ? !sBossStats : !sEnemyStats)) {
        return;
    }
    /* HP: the replaced unit's, in proportion to this one's own (the difficulty and level sync kept) */
    if (now->maxHp > 0 && was->maxHp > 0) {
        hp = (unit->maxHp * was->maxHp + now->maxHp / 2) / now->maxHp;
        if (f->boss && sBossNerfs && unit->currentKind == UNIT_CORTEZ) {
            hp = (hp + 2) / 3; /* his three phases add up to the fight's */
        }
        hp = clampi(hp, 1, 9999);
        unit->maxHp = unit->baseMaxHp = unit->currentHp = (s16)hp;
    }
    if (f->boss) {
        unit->level = (u8)clampi((int)unit->level + (int)was->level - (int)now->level, 1, 99);
    } else {
        ApScaled* s = &sScaled[unit->unitId];
        s->unit = unit;
        s->kind = (int)unit->initialKind;
        s->wasAttack = (short)attackOf(was);
        s->nowAttack = (short)attackOf(now);
        s->defense = (signed char)clampi(defenseOf(was) - defenseOf(now), -99, 99);
    }
    if (f->logged < 2) {
        f->logged = 2;
        printf("[ap] enemies: %s %s takes %s's stats: HP %d, %s\n", f->name, kindName(now), kindName(was),
               (int)unit->maxHp, f->boss ? "its level" : "its defence and attack");
        fflush(stdout);
    }
}

static const ApScaled* scaledOf(const BattleUnit* unit) {
    const ApScaled* s;
    if (unit == NULL || unit->unitId < 0 || unit->unitId >= BATTLE_UNIT_MAX) {
        return NULL;
    }
    s = &sScaled[unit->unitId];
    return s->unit == unit && s->kind == (int)unit->initialKind ? s : NULL;
}

int portApEnemiesAttack(const BattleUnit* attacker, const BattleWeapon* weapon, int damage) {
    const ApScaled* s = scaledOf(attacker);
    int d;
    if (s == NULL || weapon == NULL || weapon->itemId != 0 || weapon->hpDamageFn != weaponGetPowerDefault ||
        damage <= 0 || s->wasAttack <= 0 || s->nowAttack <= 0 || s->wasAttack == s->nowAttack) {
        return damage;
    }
    d = (damage * s->wasAttack + s->nowAttack / 2) / s->nowAttack;
    return d < 1 ? 1 : d;
}

int portApEnemiesDefense(const BattleUnit* target, int defense) {
    const ApScaled* s = scaledOf(target);
    if (s == NULL || s->defense == 0) {
        return defense;
    }
    defense += s->defense;
    return defense < 0 ? 0 : defense;
}
