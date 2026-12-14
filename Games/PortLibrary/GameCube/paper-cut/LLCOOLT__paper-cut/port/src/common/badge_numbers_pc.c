/* Exact numbers in descriptions ("exact_numbers") and Badge totals ("badge_totals"): what items and badges do,
 * in numbers, read from the data the game uses at run time (port/include/port/badge_numbers.h). Display only:
 * nothing here is game state (no save state holds it), and every text it makes is Paper Cut's own. */
#include "port/badge_numbers.h"
#include "port/battlex.h"
#include "port/discover.h"
#include "port/font_ext.h"
#include "port/gameplus.h"
#include "port/port_text.h"
#include "port/rules.h"
#include "port/settings.h"
#include "port/tr.h"
#include "battle/battle_database_common.h"
#include "battle/battle_weapon_power.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "mario/mario_pouch.h"
#include "unit/unit_mario.h"

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define T(english) portTrGame(english)

/* a help box's line, in columns (a wide CJK letter two): the game's own descriptions run to about 28 */
#define HELP_COLS 30

/* ---- the switches ---- */

static int settingOn(const char* key, int** cache) {
    if (*cache == NULL) {
        *cache = portSettingsDeclare(key, 1, 0, 1);
    }
    return *cache == NULL || **cache != 0;
}

int portExactNumbersOn(void) {
    static int* sValue;
    return settingOn("exact_numbers", &sValue);
}

int portBadgeTotalsOn(void) {
    static int* sValue;
    return settingOn("badge_totals", &sValue);
}

/* ---- fragments: one number each ("Attack +1"), joined with commas ---- */

#define FRAG_MAX 24
#define FRAG_LEN 112

typedef struct Frags {
    int n;
    char s[FRAG_MAX][FRAG_LEN];
} Frags;

static void fragAdd(Frags* f, const char* fmt, ...) {
    va_list ap;
    if (fmt == NULL || f->n >= FRAG_MAX) {
        return;
    }
    va_start(ap, fmt);
    vsnprintf(f->s[f->n], FRAG_LEN, fmt, ap);
    va_end(ap);
    if (f->s[f->n][0] != '\0') {
        f->n++;
    }
}

static void fragAppend(Frags* to, const Frags* from) {
    int i;
    for (i = 0; i < from->n && to->n < FRAG_MAX; i++) {
        memcpy(to->s[to->n++], from->s[i], FRAG_LEN);
    }
}

/* a text's width in columns */
static int cols(const char* s) {
    int c = 0;
    while (*s != '\0') {
        const size_t n = portTextCharLen(s);
        c += (int)portTextCharCols(s);
        s += n;
    }
    return c;
}

static void cat(char* out, size_t size, const char* s) {
    const size_t at = strlen(out);
    if (at + 1 < size) {
        snprintf(out + at, size - at, "%s", s);
    }
}

/* the fragments after prefix (may be NULL), on lines of about width columns broken between fragments, added to
 * out (a line break first when out has text); width 0: one line */
static void packLines(char* out, size_t size, const char* prefix, const Frags* f, int width) {
    char line[512];
    int i;
    if (f->n == 0) {
        return;
    }
    line[0] = '\0';
    if (prefix != NULL && prefix[0] != '\0') {
        snprintf(line, sizeof(line), "%s ", prefix);
    }
    for (i = 0; i < f->n; i++) {
        const int fresh = i == 0;
        if (fresh && line[0] != '\0' && width > 0 && cols(line) + cols(f->s[i]) > width) {
            /* (a long prefix on a line of its own) */
            line[strlen(line) - 1] = '\0';
            if (out[0] != '\0') {
                cat(out, size, "\n");
            }
            cat(out, size, line);
            line[0] = '\0';
        }
        if (!fresh && width > 0 && cols(line) + 2 + cols(f->s[i]) > width) {
            cat(line, sizeof(line), ",");
            if (out[0] != '\0') {
                cat(out, size, "\n");
            }
            cat(out, size, line);
            snprintf(line, sizeof(line), "%s", f->s[i]);
            continue;
        }
        if (!fresh) {
            cat(line, sizeof(line), ", ");
        }
        cat(line, sizeof(line), f->s[i]);
    }
    if (out[0] != '\0') {
        cat(out, size, "\n");
    }
    cat(out, size, line);
}

/* help already says the number n (a run of digits, ASCII or the JP font's full-width ones, equal to it) */
static int says(const char* help, int n) {
    const char* p = help;
    int value = -1;
    if (help == NULL) {
        return 0;
    }
    while (1) {
        int digit = -1;
        size_t len = 1;
        if (*p >= '0' && *p <= '9') {
            digit = *p - '0';
        } else if (*p != '\0' && (len = portTextCharLen(p)) == 2 && (unsigned char)p[0] == 0x82 &&
                   (unsigned char)p[1] >= 0x4F && (unsigned char)p[1] <= 0x58) {
            digit = (unsigned char)p[1] - 0x4F; /* (Shift-JIS ０-９) */
        }
        if (digit >= 0) {
            value = (value < 0 ? 0 : value * 10) + digit;
            if (value > 100000) {
                value = 100000;
            }
        } else {
            if (value == n) {
                return 1;
            }
            value = -1;
        }
        if (*p == '\0') {
            return 0;
        }
        p += len < 1 ? 1 : len;
    }
}

/* ---- the badges: what each one's count does in battle ---- */

enum {
    FX_ATK,     /* Attack on jumps, hammers and partner moves (Power Plus, P-Up D-Down, the drains' -1) */
    FX_DEF,     /* Defense */
    FX_HP,      /* max HP */
    FX_FP,      /* max FP */
    FX_GUARD,   /* Defense on a guard (Damage Dodge) */
    FX_FPCOST,  /* FP cost down (Flower Saver; at least 1) */
    FX_PAIN,    /* damage taken times count + 1 (Double Pain) */
    FX_LAST,    /* in Danger, damage taken over count + 1 (Last Stand) */
    FX_PRETTY,  /* a 10 % miss each (Pretty Lucky) */
    FX_LUCKY,   /* 25 % each (Lucky Day) */
    FX_CLOSE,   /* in Danger, 33 % each (Close Call) */
    FX_HHP,     /* 33 % each for 1 HP a turn (Happy Heart) */
    FX_HFP,     /* the same for FP (Happy Flower) */
    FX_PITY,    /* 30 % each for 1 FP when hit (Pity Flower) */
    FX_DRAINHP, /* up to count HP back an attack (HP Drain) */
    FX_DRAINFP, /* the same for FP (FP Drain) */
    FX_JUMP,    /* jumps up, no hammer (Jumpman) */
    FX_HAMMER,  /* hammer up, no jumps (Hammerman) */
    FX_ICE,     /* fire damage taken down, fiery foes hit harder (Ice Power) */
    FX_AON,     /* Attack up on a good command, none on a miss (All or Nothing) */
    FX_RUSH,    /* in Danger, Attack +2 each (Power Rush) */
    FX_MEGA,    /* in Peril, Attack +5 each (Mega Rush) */
    FX_REFUND,  /* items used give back 70 % + 5 % each of their price (Refund) */
    FX_COINS,   /* battle coins times count + 1 (Money Money) */
    FX_COUNT
};

/* battle.c _EquipItem (the counters), battle_damage.c, battle_seq.c, battle_unit.c, battle_event_cmd.c, npcdrv.c
   (what each counter does); who 0 Mario, 1 the partner (the _P badges) */
static const struct {
    short item;
    signed char who, fx, n;
} kFx[] = {
    {ITEM_POWER_PLUS, 0, FX_ATK, 1},       {ITEM_POWER_PLUS_P, 1, FX_ATK, 1},
    {ITEM_P_UP_D_DOWN, 0, FX_ATK, 1},      {ITEM_P_UP_D_DOWN, 0, FX_DEF, -1},
    {ITEM_P_UP_D_DOWN_P, 1, FX_ATK, 1},    {ITEM_P_UP_D_DOWN_P, 1, FX_DEF, -1},
    {ITEM_P_DOWN_D_UP, 0, FX_ATK, -1},     {ITEM_P_DOWN_D_UP, 0, FX_DEF, 1},
    {ITEM_P_DOWN_D_UP_P, 1, FX_ATK, -1},   {ITEM_P_DOWN_D_UP_P, 1, FX_DEF, 1},
    {ITEM_ALL_OR_NOTHING, 0, FX_AON, 1},   {ITEM_ALL_OR_NOTHING_P, 1, FX_AON, 1},
    {ITEM_MEGA_RUSH, 0, FX_MEGA, 1},       {ITEM_MEGA_RUSH_P, 1, FX_MEGA, 1},
    {ITEM_POWER_RUSH, 0, FX_RUSH, 1},      {ITEM_POWER_RUSH_P, 1, FX_RUSH, 1},
    {ITEM_LAST_STAND, 0, FX_LAST, 1},      {ITEM_LAST_STAND_P, 1, FX_LAST, 1},
    {ITEM_DEFEND_PLUS, 0, FX_DEF, 1},      {ITEM_DEFEND_PLUS_P, 1, FX_DEF, 1},
    {ITEM_DAMAGE_DODGE, 0, FX_GUARD, 1},   {ITEM_DAMAGE_DODGE_P, 1, FX_GUARD, 1},
    {ITEM_HP_PLUS, 0, FX_HP, 5},           {ITEM_HP_PLUS_P, 1, FX_HP, 5},
    {ITEM_FP_PLUS, 0, FX_FP, 5},           {ITEM_FLOWER_SAVER, 0, FX_FPCOST, 1},
    {ITEM_FLOWER_SAVER_P, 1, FX_FPCOST, 1}, {ITEM_ICE_POWER, 0, FX_ICE, 1},
    {ITEM_DOUBLE_PAIN, 0, FX_PAIN, 1},     {ITEM_JUMPMAN, 0, FX_JUMP, 1},
    {ITEM_HAMMERMAN, 0, FX_HAMMER, 1},     {ITEM_HAPPY_HEART, 0, FX_HHP, 1},
    {ITEM_HAPPY_HEART_P, 1, FX_HHP, 1},    {ITEM_HAPPY_FLOWER, 0, FX_HFP, 1},
    {ITEM_HP_DRAIN_BADGE, 0, FX_DRAINHP, 1}, {ITEM_HP_DRAIN_BADGE, 0, FX_ATK, -1},
    {ITEM_HP_DRAIN_P, 1, FX_DRAINHP, 1},   {ITEM_HP_DRAIN_P, 1, FX_ATK, -1},
    {ITEM_FP_DRAIN, 0, FX_DRAINFP, 1},     {ITEM_FP_DRAIN, 0, FX_ATK, -1},
    {ITEM_FP_DRAIN_P, 1, FX_DRAINFP, 1},   {ITEM_FP_DRAIN_P, 1, FX_ATK, -1},
    {ITEM_CLOSE_CALL, 0, FX_CLOSE, 1},     {ITEM_CLOSE_CALL_P, 1, FX_CLOSE, 1},
    {ITEM_PRETTY_LUCKY, 0, FX_PRETTY, 1},  {ITEM_PRETTY_LUCKY_P, 1, FX_PRETTY, 1},
    {ITEM_LUCKY_DAY, 0, FX_LUCKY, 1},      {ITEM_LUCKY_DAY_P, 1, FX_LUCKY, 1},
    {ITEM_REFUND, 0, FX_REFUND, 1},        {ITEM_PITY_FLOWER, 0, FX_PITY, 1},
    {ITEM_PITY_FLOWER_P, 1, FX_PITY, 1},   {ITEM_MONEY_MONEY, 0, FX_COINS, 1},
};

typedef struct Owner {
    int v[FX_COUNT];
} Owner;

typedef struct Totals {
    Owner o[2]; /* Mario, the partner */
} Totals;

static int isGameBadge(int id) {
    return id >= BADGE_MIN && id < BADGE_MAX;
}

static int isBadge(int id) {
    return isGameBadge(id) || portItemIsBadge(id);
}

/* count of badge id (the port's: each of the game's badges it grants) into t */
static void addBadge(Totals* t, int id, int count, int depth) {
    size_t i;
    if (count <= 0 || depth > 2) {
        return;
    }
    if (!isGameBadge(id)) {
        const short* grants = NULL;
        int n, k;
        if (!portItemIsBadge(id)) {
            return;
        }
        n = portBadgeGrants(id, &grants);
        for (k = 0; k < n && grants != NULL; k++) {
            addBadge(t, grants[k], count, depth + 1);
        }
        return;
    }
    for (i = 0; i < sizeof(kFx) / sizeof(kFx[0]); i++) {
        if (kFx[i].item == id) {
            t->o[(int)kFx[i].who].v[(int)kFx[i].fx] += kFx[i].n * count;
        }
    }
}

/* Power Rush's and Mega Rush's count as the battle reads it (Balanced badges: one counts) */
static int rushStack(int count) {
    int n;
    if (count <= 1) {
        return count;
    }
    portRuleTraceHold(1); /* (a look, not a hit: no trace line) */
    n = portRulesBadgeStack(count);
    portRuleTraceHold(0);
    return n;
}

/* Charge's most (Balanced badges: +5), 0 for none */
static int chargeCap(void) {
    int n;
    portRuleTraceHold(1);
    n = portRulesChargeCap(99);
    portRuleTraceHold(0);
    return n < 99 ? n : 0;
}

static int balancedOn(void) {
    return portGameplus("balanced_badges") != 0;
}

/* the chance that at least one of the luck badges' rolls makes the hit miss, in % */
static int dodgePct(int pretty, int lucky, int close) {
    double miss = 1.0;
    int i;
    for (i = 0; i < pretty; i++) {
        miss *= 0.90;
    }
    for (i = 0; i < lucky; i++) {
        miss *= 0.75;
    }
    for (i = 0; i < close; i++) {
        miss *= 0.67;
    }
    return (int)((1.0 - miss) * 100.0 + 0.5);
}

/* an owner's numbers: cond 0 always, 1 in Danger, 2 in Peril */
static void ownerFrags(const Owner* o, int cond, Frags* f) {
    const int* v = o->v;
    if (cond == 0) {
        if (v[FX_ATK] != 0) {
            fragAdd(f, T("Attack %+d"), v[FX_ATK]);
        }
        if (v[FX_AON] != 0) {
            fragAdd(f, T("Attack %+d on a good command, none on a miss"), v[FX_AON]);
        }
        if (v[FX_JUMP] != 0) {
            fragAdd(f, T("Jumps %+d, no hammer"), v[FX_JUMP]);
        }
        if (v[FX_HAMMER] != 0) {
            fragAdd(f, T("Hammer %+d, no jumps"), v[FX_HAMMER]);
        }
        if (v[FX_DEF] != 0) {
            fragAdd(f, T("Defense %+d"), v[FX_DEF]);
        }
        if (v[FX_GUARD] != 0) {
            fragAdd(f, T("Defense %+d on a guard"), v[FX_GUARD]);
        }
        if (v[FX_HP] != 0) {
            fragAdd(f, T("Max HP %+d"), v[FX_HP]);
        }
        if (v[FX_FP] != 0) {
            fragAdd(f, T("Max FP %+d"), v[FX_FP]);
        }
        if (v[FX_FPCOST] != 0) {
            fragAdd(f, T("FP costs %+d (at least 1)"), -v[FX_FPCOST]);
        }
        if (v[FX_PAIN] != 0) {
            fragAdd(f, T("Damage taken x%d"), v[FX_PAIN] + 1);
        }
        if (v[FX_PRETTY] != 0 || v[FX_LUCKY] != 0) {
            fragAdd(f, T("Dodge %d%%"), dodgePct(v[FX_PRETTY], v[FX_LUCKY], 0));
        }
        if (v[FX_HHP] != 0) {
            fragAdd(f, T("Up to %d HP a turn, 33%% each"), v[FX_HHP]);
        }
        if (v[FX_HFP] != 0) {
            fragAdd(f, T("Up to %d FP a turn, 33%% each"), v[FX_HFP]);
        }
        if (v[FX_PITY] != 0) {
            fragAdd(f, T("Up to %d FP when hit, 30%% each"), v[FX_PITY]);
        }
        if (v[FX_DRAINHP] != 0) {
            fragAdd(f, T("Up to %d HP back per attack"), v[FX_DRAINHP]);
        }
        if (v[FX_DRAINFP] != 0) {
            fragAdd(f, T("Up to %d FP back per attack"), v[FX_DRAINFP]);
        }
        if (v[FX_ICE] != 0) {
            fragAdd(f, T("Fire damage taken %+d"), -v[FX_ICE]);
            fragAdd(f, T("Attack %+d on fiery foes"), v[FX_ICE]);
        }
        if (v[FX_REFUND] != 0) {
            fragAdd(f, T("Items used give back %d%% of their price"), 70 + 5 * v[FX_REFUND]);
        }
        if (v[FX_COINS] != 0) {
            fragAdd(f, T("Battle coins x%d"), v[FX_COINS] + 1);
        }
    } else if (cond == 1) {
        if (v[FX_RUSH] != 0) {
            fragAdd(f, T("Attack %+d"), 2 * rushStack(v[FX_RUSH]));
        }
        if (v[FX_LAST] != 0) {
            fragAdd(f, T("Damage taken /%d"), v[FX_LAST] + 1);
        }
        if (v[FX_CLOSE] != 0) {
            fragAdd(f, T("Dodge %d%%"), dodgePct(v[FX_PRETTY], v[FX_LUCKY], v[FX_CLOSE]));
        }
    } else if (v[FX_MEGA] != 0) {
        /* (Power Rush's Danger counts in Peril too: Peril's HP is under Danger's) */
        fragAdd(f, T("Attack %+d"), 5 * rushStack(v[FX_MEGA]) + 2 * rushStack(v[FX_RUSH]));
    }
}

/* the prefix of an owner's line: who 0 Mario, 1 the partner (-1: a badge's own, no name); cond as above */
static void condPrefix(int who, int cond, char* out, size_t size) {
    const int danger = unitdata_Mario.dangerHP, peril = unitdata_Mario.perilHP;
    out[0] = '\0';
    if (who < 0) {
        if (cond == 1) {
            snprintf(out, size, T("In Danger (%d HP or less):"), danger);
        } else if (cond == 2) {
            snprintf(out, size, T("In Peril (%d HP):"), peril);
        }
    } else if (who == 2) { /* (a partner badge's own: the partner's Danger, its HP its own) */
        if (cond == 1) {
            snprintf(out, size, "%s", T("In Danger:"));
        } else if (cond == 2) {
            snprintf(out, size, "%s", T("In Peril:"));
        }
    } else if (who == 0) {
        if (cond == 0) {
            snprintf(out, size, "%s", T("Mario:"));
        } else if (cond == 1) {
            snprintf(out, size, T("Mario in Danger (%d HP or less):"), danger);
        } else {
            snprintf(out, size, T("Mario in Peril (%d HP):"), peril);
        }
    } else {
        snprintf(out, size, "%s",
                 cond == 0 ? T("Partner:") : cond == 1 ? T("Partner in Danger:") : T("Partner in Peril:"));
    }
}

/* ---- the battle weapons: damage, targets, element, statuses, Charge, FP ---- */

static void statusFrag(Frags* f, const char* name, int chance, int turns) {
    char n[FRAG_LEN];
    if (chance <= 0 || name == NULL) {
        return;
    }
    snprintf(n, sizeof(n), "%s", name);
    if (turns > 0) {
        if (chance < 100) {
            fragAdd(f, T("%s (%d turns, %d%%)"), n, turns, chance);
        } else {
            fragAdd(f, T("%s (%d turns)"), n, turns);
        }
    } else if (chance < 100) {
        fragAdd(f, T("%s (%d%%)"), n, chance);
    } else {
        fragAdd(f, "%s", n);
    }
}

static void statusFrags(const BattleWeapon* w, Frags* f) {
    char name[FRAG_LEN];
    statusFrag(f, T("Sleep"), w->sleepChance, w->sleepTime);
    statusFrag(f, T("Immobile"), w->stopChance, w->stopTime);
    statusFrag(f, T("Dizzy"), w->dizzyChance, w->dizzyTime);
    if (w->poisonChance > 0) {
        snprintf(name, sizeof(name), T("Poison %d a turn"), (int)w->poisonStrength);
        statusFrag(f, name, w->poisonChance, w->poisonTime);
    }
    statusFrag(f, T("Confused"), w->confuseChance, w->confuseTime);
    statusFrag(f, T("Electric"), w->electricChance, w->electricTime);
    statusFrag(f, T("Dodgy"), w->dodgyChance, w->dodgyTime);
    statusFrag(f, T("Burn"), w->burnChance, w->burnTime);
    statusFrag(f, T("Freeze"), w->freezeChance, w->freezeTime);
    if (w->sizeChangeChance > 0 && w->sizeChangeStrength != 0) {
        statusFrag(f, w->sizeChangeStrength > 0 ? T("Huge") : T("Tiny"), w->sizeChangeChance, w->sizeChangeTime);
    }
    if (w->atkChangeChance > 0 && w->atkChangeStrength != 0) {
        snprintf(name, sizeof(name), T("Attack %+d"), (int)w->atkChangeStrength);
        statusFrag(f, name, w->atkChangeChance, w->atkChangeTime);
    }
    if (w->defChangeChance > 0 && w->defChangeStrength != 0) {
        snprintf(name, sizeof(name), T("Defense %+d"), (int)w->defChangeStrength);
        statusFrag(f, name, w->defChangeChance, w->defChangeTime);
    }
    statusFrag(f, T("Allergic"), w->allergicChance, w->allergicTime);
    statusFrag(f, T("Fast"), w->fastChance, w->fastTime);
    statusFrag(f, T("Slow"), w->slowChance, w->slowTime);
    statusFrag(f, T("Fright"), w->frightChance, 0);
    statusFrag(f, T("Gale Force"), w->galeForceChance, 0);
    statusFrag(f, T("Invisible"), w->invisibleChance, w->invisibleTime);
    if (w->paybackTime > 0) {
        statusFrag(f, T("Payback"), 100, w->paybackTime);
    }
    if (w->holdFastTime > 0) {
        statusFrag(f, T("Hold Fast"), 100, w->holdFastTime);
    }
    if (w->hpRegenTime > 0 && w->hpRegenStrength > 0) {
        snprintf(name, sizeof(name), T("HP +%d a turn"), (int)w->hpRegenStrength);
        statusFrag(f, name, 100, w->hpRegenTime);
    }
    if (w->fpRegenTime > 0 && w->fpRegenStrength > 0) {
        snprintf(name, sizeof(name), T("FP +%d a turn"), (int)w->fpRegenStrength);
        statusFrag(f, name, 100, w->fpRegenTime);
    }
    if (w->ohkoChance > 0) {
        fragAdd(f, T("KO %d%%"), (int)w->ohkoChance);
    }
}

static void weaponFrags(const BattleWeapon* w, const char* help, int badge, Frags* f) {
    Frags st;
    int damage = 0;
    const int foes = (w->targetPropertyFlags & TARGET_PROP_START_OPPOSING_SIDE) != 0;
    st.n = 0;
    if (badge && w->baseFpCost > 0 && !says(help, w->baseFpCost)) {
        fragAdd(f, T("Uses %d FP"), (int)w->baseFpCost);
    }
    if (w->hpDamageFn == weaponGetPowerDefault && (s32)w->hpDamageWork[0] > 0) {
        damage = (s32)w->hpDamageWork[0];
        fragAdd(f, T("%d damage"), damage);
    }
    statusFrags(w, &st);
    if (foes && (damage > 0 || st.n > 0)) {
        if (w->targetClassFlags & TARGET_CLASS_MULTIPLE) {
            fragAdd(f, "%s", T("all enemies"));
        } else if (w->targetClassFlags & TARGET_CLASS_SINGLE) {
            fragAdd(f, "%s", T("one enemy"));
        }
    }
    if (damage > 0) {
        switch (w->element) {
            case ELEMENT_FIRE:
                fragAdd(f, "%s", T("fire"));
                break;
            case ELEMENT_ICE:
                fragAdd(f, "%s", T("ice"));
                break;
            case ELEMENT_EXPLOSION:
                fragAdd(f, "%s", T("explosive"));
                break;
            case ELEMENT_ELECTRIC:
                fragAdd(f, "%s", T("electric"));
                break;
            default:
                break;
        }
        if (w->special & SPECIAL_PIERCES_DEFENSE) {
            fragAdd(f, "%s", T("pierces defense"));
        }
    }
    fragAppend(f, &st);
    if (w->chargeStrength > 0) {
        const int cap = chargeCap();
        if (cap > 0) {
            fragAdd(f, T("Charge %+d, at most %+d"), (int)w->chargeStrength, cap);
        } else {
            fragAdd(f, T("Charge %+d"), (int)w->chargeStrength);
        }
    }
}

/* ---- an item's or badge's numbers ---- */

/* the fragments of id's numbers; lines: the badge's conditions each a prefixed fragment */
static void itemFrags(int id, const char* help, Frags* f) {
    const ItemData* it;
    f->n = 0;
    if (id <= 0 || id >= PORT_ITEM_TABLE_SIZE) {
        return;
    }
    it = &itemDataTable[id];
    if (isBadge(id)) {
        Totals t;
        int who, cond, effects = 0, rush = 0;
        memset(&t, 0, sizeof(t));
        addBadge(&t, id, 1, 0);
        for (who = 0; who < 2; who++) {
            rush |= t.o[who].v[FX_RUSH] != 0 || t.o[who].v[FX_MEGA] != 0;
            for (cond = 0; cond < 3; cond++) {
                Frags g;
                char prefix[FRAG_LEN];
                g.n = 0;
                ownerFrags(&t.o[who], cond, &g);
                if (g.n == 0) {
                    continue;
                }
                effects = 1;
                condPrefix(who == 0 ? -1 : 2, cond, prefix, sizeof(prefix));
                if (prefix[0] != '\0') {
                    char first[FRAG_LEN];
                    snprintf(first, sizeof(first), "%s %s", prefix, g.s[0]);
                    memcpy(g.s[0], first, FRAG_LEN);
                }
                fragAppend(f, &g);
            }
        }
        if (it->battle_params != NULL) {
            weaponFrags(it->battle_params, help, 1, f);
        }
        if (effects) {
            fragAdd(f, "%s", rush && balancedOn() ? T("one counts") : T("stacks"));
        }
        return;
    }
    if (it->hp_restored > 0 && !says(help, it->hp_restored)) {
        fragAdd(f, T("HP +%d"), (int)it->hp_restored);
    }
    if (it->fp_restored > 0 && !says(help, it->fp_restored)) {
        fragAdd(f, T("FP +%d"), (int)it->fp_restored);
    }
    if (it->battle_params != NULL) {
        weaponFrags(it->battle_params, help, 0, f);
    }
}

int portItemNumbersLine(int item, const char* help, char* out, int size) {
    Frags f;
    if (out == NULL || size <= 0) {
        return 0;
    }
    out[0] = '\0';
    if (!portExactNumbersOn()) {
        return 0;
    }
    itemFrags(item, help, &f);
    packLines(out, (size_t)size, NULL, &f, 0);
    if (out[0] == '\0') {
        return 0;
    }
    portTextOwn(out);
    return 1;
}

/* ---- the descriptions' tags: which item each is ---- */

#define IDX_SIZE 2048 /* (a power of two, over twice the table's two tags an item) */

static struct {
    const char* tag;
    short id; /* -1: two items share it (none of them shown with numbers) */
} sIdx[IDX_SIZE];
static uintptr_t sIdxStamp;

static unsigned hashTag(const char* s) {
    unsigned h = 2166136261u;
    while (*s != '\0') {
        h ^= (unsigned char)*s++;
        h *= 16777619u;
    }
    return h;
}

static uintptr_t tableStamp(void) {
    uintptr_t h = 1;
    int i;
    for (i = 1; i < PORT_ITEM_TABLE_SIZE; i++) {
        h = h * 131u + (uintptr_t)itemDataTable[i].description * 7u + (uintptr_t)itemDataTable[i].menu_description;
    }
    return h | 1u;
}

static void idxPut(const char* tag, int id) {
    unsigned k;
    if (tag == NULL || tag[0] == '\0') {
        return;
    }
    k = hashTag(tag) & (IDX_SIZE - 1);
    while (sIdx[k].tag != NULL) {
        if (strcmp(sIdx[k].tag, tag) == 0) {
            if (sIdx[k].id != id) {
                sIdx[k].id = -1;
            }
            return;
        }
        k = (k + 1) & (IDX_SIZE - 1);
    }
    sIdx[k].tag = tag;
    sIdx[k].id = (short)id;
}

/* the item whose description or menu description tag is tag; 0 none, -1 shared */
static int idxFind(const char* tag) {
    static unsigned sCalls;
    unsigned k;
    /* (msgSearch asks often: the table's tags looked at again every 128 asks, a port item's filled in late) */
    if ((sCalls++ & 127u) == 0 || sIdxStamp == 0) {
        const uintptr_t stamp = tableStamp();
        if (stamp != sIdxStamp) {
            int i;
            memset(sIdx, 0, sizeof(sIdx));
            for (i = 1; i < PORT_ITEM_TABLE_SIZE; i++) {
                idxPut(itemDataTable[i].description, i);
                idxPut(itemDataTable[i].menu_description, i);
            }
            sIdxStamp = stamp;
        }
    }
    k = hashTag(tag) & (IDX_SIZE - 1);
    while (sIdx[k].tag != NULL) {
        if (strcmp(sIdx[k].tag, tag) == 0) {
            return sIdx[k].id;
        }
        k = (k + 1) & (IDX_SIZE - 1);
    }
    return 0;
}

/* ---- the texts msgSearch answers ---- */

#define BUF_SIZE 1536

static int sHold;
static char* sBuf[PORT_ITEM_TABLE_SIZE][2]; /* an item's description (0) and menu description (1) with numbers */
static unsigned sSaid[PORT_ITEM_TABLE_SIZE][2];
static char sTotals[2][1024];
static char sTotalsTag[2][40];

void portItemNumbersHold(int hold) {
    sHold += hold ? 1 : -1;
    if (sHold < 0) {
        sHold = 0;
    }
}

int portItemNumbersText(const char* text) {
    int i;
    if (text == NULL) {
        return 0;
    }
    if (text == sTotals[0] || text == sTotals[1]) {
        return 1;
    }
    for (i = 1; i < PORT_ITEM_TABLE_SIZE; i++) {
        if ((sBuf[i][0] != NULL && text == sBuf[i][0]) || (sBuf[i][1] != NULL && text == sBuf[i][1])) {
            return 1;
        }
    }
    return 0;
}

void portItemNumbersHelpTurn(const void* who, const char* text, int* scroll, int lines, int frames) {
    static const void* sWho;
    static const char* sText;
    static int sScroll, sWait;
    if (scroll == NULL || lines <= 2 || !portItemNumbersText(text)) {
        return;
    }
    if (who != sWho || text != sText || *scroll != sScroll) { /* another help, or the C-stick */
        sWho = who;
        sText = text;
        sScroll = *scroll;
        sWait = 0;
        return;
    }
    if (++sWait < frames) {
        return;
    }
    *scroll = *scroll / 2 < (lines + 1) / 2 - 1 ? *scroll + 2 : 0;
    sScroll = *scroll;
    sWait = 0;
}

/* the base text under hold: msgSearch's text for tag without this file's numbers; NULL when it has none */
static const char* baseText(const char* tag) {
    const char* base;
    int has;
    sHold++;
    has = portMsgHas(tag);
    base = has ? msgSearch(tag) : NULL;
    sHold--;
    return base;
}

static unsigned hashText(const char* s) {
    return hashTag(s);
}

int portItemNumbersForTag(const char* tag, char* out, int size) {
    const char* base;
    int id;
    if (out == NULL || size <= 0) {
        return 0;
    }
    out[0] = '\0';
    if (tag == NULL || sHold || !portExactNumbersOn() || (id = idxFind(tag)) <= 0) {
        return 0;
    }
    base = baseText(tag);
    if (base == NULL || !portItemNumbersLine(id, base, out, size)) {
        return 0;
    }
    {
        static unsigned sSaidBattle[PORT_ITEM_TABLE_SIZE];
        const unsigned h = hashText(out);
        if (h != sSaidBattle[id]) {
            sSaidBattle[id] = h;
            printf("[exact numbers] battle %s (item 0x%x): %s\n", tag, (unsigned)id, out);
            fflush(stdout);
            portDiscoverUsed("exact_numbers");
        }
    }
    return 1;
}

/* tag "pc_badge_totals_<tab>_<worn>": the tab's own help, then the totals */
static const char* totalsMsg(const char* tag) {
    static unsigned sLast[2];
    const int tab = tag[16] == '1';
    char text[1024];
    const char* base;
    unsigned h;
    if (!portBadgeTotalsOn()) {
        return NULL;
    }
    base = msgSearch(tab ? "msg_menu_badge_equip" : "msg_menu_badge_all");
    text[0] = '\0';
    portBadgeTotalsText(text, sizeof(text));
    snprintf(sTotals[tab], sizeof(sTotals[tab]), "%s%s%s", base != NULL ? base : "",
             base != NULL && base[0] != '\0' && base[strlen(base) - 1] != '\n' ? "\n" : "", text);
    h = hashText(sTotals[tab]);
    if (h != sLast[tab]) {
        char flat[1024];
        size_t i;
        sLast[tab] = h;
        snprintf(flat, sizeof(flat), "%s", text);
        for (i = 0; flat[i] != '\0'; i++) {
            flat[i] = flat[i] == '\n' ? ' ' : flat[i];
        }
        printf("[badge totals] %s: %s\n", tab ? "Equipped Badges" : "All Badges", flat);
        fflush(stdout);
        portDiscoverUsed("badge_totals");
    }
    return portTextOwn(sTotals[tab]);
}

const char* portBadgeNumbersMsg(const char* tag) {
    Frags f;
    char numbers[768];
    char text[BUF_SIZE];
    const char* base;
    const ItemData* it;
    int id, which;
    unsigned h;
    if (sHold || tag == NULL) {
        return NULL;
    }
    if (tag[0] == 'p' && strncmp(tag, "pc_badge_totals_", 16) == 0) {
        return totalsMsg(tag);
    }
    if (!portExactNumbersOn() || (id = idxFind(tag)) <= 0) {
        return NULL;
    }
    it = &itemDataTable[id];
    which = it->description != NULL && strcmp(tag, it->description) == 0 ? 0 : 1;
    base = baseText(tag);
    if (base == NULL) {
        return NULL;
    }
    itemFrags(id, base, &f);
    if (f.n == 0) {
        return NULL;
    }
    numbers[0] = '\0';
    packLines(numbers, sizeof(numbers), NULL, &f, HELP_COLS);
    snprintf(text, sizeof(text), "%s%s%s", base, base[0] != '\0' && base[strlen(base) - 1] != '\n' ? "\n" : "",
             numbers);
    if (strlen(text) + 1 >= sizeof(text)) {
        return NULL; /* (a text too long to hold: as it is) */
    }
    if (sBuf[id][which] == NULL) {
        sBuf[id][which] = (char*)malloc(BUF_SIZE);
        if (sBuf[id][which] == NULL) {
            return NULL;
        }
        sBuf[id][which][0] = '\0';
    }
    if (strcmp(sBuf[id][which], text) != 0) {
        memcpy(sBuf[id][which], text, strlen(text) + 1);
    }
    h = hashText(numbers);
    if (h != sSaid[id][which]) {
        char flat[768];
        size_t i;
        sSaid[id][which] = h;
        snprintf(flat, sizeof(flat), "%s", numbers);
        for (i = 0; flat[i] != '\0'; i++) {
            flat[i] = flat[i] == '\n' ? ' ' : flat[i];
        }
        printf("[exact numbers] %s (item 0x%x): %s\n", tag, (unsigned)id, flat);
        fflush(stdout);
        portDiscoverUsed("exact_numbers");
    }
    return portTextOwn(sBuf[id][which]);
}

/* ---- Badge totals ---- */

static unsigned wornStamp(void) {
    PouchData* p = pouchGetPtr();
    unsigned h = 2166136261u;
    int i;
    if (p == NULL) {
        return 0;
    }
    for (i = 0; i < MAX_BADGES; i++) {
        h = (h ^ (unsigned)(unsigned short)p->equippedBadges[i]) * 16777619u;
    }
    h = (h ^ (unsigned)balancedOn()) * 16777619u;
    h = (h ^ (unsigned)portTrLanguage()) * 16777619u;
    return h;
}

const char* portBadgeTotalsTag(int tab) {
    tab = tab != 0;
    if (!portBadgeTotalsOn()) {
        return tab ? "msg_menu_badge_equip" : "msg_menu_badge_all";
    }
    snprintf(sTotalsTag[tab], sizeof(sTotalsTag[tab]), "pc_badge_totals_%d_%08x", tab, wornStamp());
    return sTotalsTag[tab];
}

int portBadgeTotalsText(char* out, int size) {
    PouchData* p = pouchGetPtr();
    Totals t;
    int id, who, cond, worn = 0, any = 0;
    if (out == NULL || size <= 0) {
        return 0;
    }
    out[0] = '\0';
    memset(&t, 0, sizeof(t));
    if (p != NULL) {
        int i;
        for (i = 0; i < MAX_BADGES; i++) {
            worn += p->equippedBadges[i] != 0;
        }
    }
    for (id = BADGE_MIN; id < BADGE_MAX && worn > 0; id++) {
        /* (the port's badges worn count as the game's they grant: pouchEquipCheckBadge adds them) */
        addBadge(&t, id, pouchEquipCheckBadge(id), 0);
    }
    for (who = 0; who < 2; who++) {
        for (cond = 0; cond < 3; cond++) {
            Frags f;
            char prefix[FRAG_LEN];
            f.n = 0;
            ownerFrags(&t.o[who], cond, &f);
            if (f.n == 0) {
                continue;
            }
            any = 1;
            condPrefix(who, cond, prefix, sizeof(prefix));
            packLines(out, (size_t)size, prefix, &f, HELP_COLS);
        }
    }
    if (!any) {
        snprintf(out, (size_t)size, "%s", worn == 0 ? T("No badges worn.") : T("The badges worn add no numbers."));
    }
    portTextOwn(out);
    return any;
}
