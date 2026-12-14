/* Turn order and enemy intent (Accessibility, "battle_order"; port/include/port/battle_order.h). Reads the battle
 * and the enemies' scripts, never runs them, and draws in the game's 2D camera with the game's own font and status
 * icons (every language the game has); the game's random numbers are kept as they were around the drawing. */
#include "port/battle_order.h"
#include "port/labs.h"
#include "port/platform.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/text_scale.h"
#include "port/ui_kit.h"
#include "port/versus.h"
#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_disp.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_subset.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/dispdrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "driver/windowdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"
#include "evt/evt_sub.h"
#include "manager/evtmgr.h"
#include "manager/fontmgr.h"
#include "mario/mario_pouch.h"
#include "wide_x.h"
#include <dolphin/mtx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

s32 portStatusIconId(s32 statusType); /* battle_status_icon.c */

int* portBattleOrderSetting(void) {
    static int* sValue;
    if (sValue == NULL) {
        sValue = portSettingsFind("battle_order");
        if (sValue == NULL) {
            sValue = portSettingsDeclare("battle_order", 0, 0, 2);
        }
    }
    return sValue;
}

static int logOn(void) {
    static int sLog = -1;
    if (sLog < 0) {
        const char* v = getenv("TTYD_BATTLE_ORDER_LOG");
        sLog = v != NULL && atoi(v) != 0;
    }
    return sLog;
}

/* --- reading an attack script --- */

#define MAX_WORDS 8192 /* a script longer than this isn't read to its end: unknown */
#define MAX_SCRIPTS 24 /* the scripts it runs, itself included */
#define MAX_DEPTH 6
#define MAX_WEAPONS 4

/* the calls that draw lots: anywhere in the script, its move isn't certain */
static const void* const kChance[] = {
    (const void*)btlevtcmd_DrawLots,
    (const void*)btlevtcmd_GetRandomValue,
    (const void*)evt_sub_random,
};

/* the calls that name the weapon, and which of their arguments it is */
static const struct {
    const void* fn;
    int arg;
} kWeaponArg[] = {
    {(const void*)btlevtcmd_SamplingEnemy, 2},   {(const void*)btlevtcmd_ChoiceSamplingEnemy, 0},
    {(const void*)btlevtcmd_WeaponAftereffect, 0}, {(const void*)btlevtcmd_CheckDamage, 3},
    {(const void*)btlevtcmd_PreCheckDamage, 3},  {(const void*)btlevtcmd_PayWeaponCost, 1},
    {(const void*)btlevtcmd_ResultACDefence, 1},
};

/* Before its weapon is named, a script may call only these: the battle's state each reads is one the intent checks
 * itself (the first strike, a flip, the confused token, a held item), or they move, turn, animate, sound or set the
 * camera up. Anything else there (a unit work word, its HP, a status, a C function of the enemy's own) can choose a
 * different move: unknown. (From reading every unit's attack script: tools/port/battle_order_survey.py.) */
static const void* const kBefore[] = {
    (const void*)btlevtcmd_check_battleflag,
    (const void*)btlevtcmd_GetFirstAttackTarget,
    (const void*)btlevtcmd_GetOverTurnCount,
    (const void*)btlevtcmd_GetEnemyBelong,
    (const void*)btlevtcmd_CheckToken,
    (const void*)btlevtcmd_EnemyItemUseCheck,
    (const void*)btlevtcmd_StartWaitEvent,
    (const void*)btlevtcmd_AnimeChangePose,
    (const void*)btlevtcmd_snd_se,
    (const void*)btlevtcmd_StartAvoid,
    (const void*)btlevtcmd_GetPos,
    (const void*)evt_btl_camera_set_mode,
    (const void*)btlevtcmd_SetUnitWork,
    (const void*)btlevtcmd_GetHitPos,
    (const void*)btlevtcmd_JumpPosition,
    (const void*)btlevtcmd_WaitGuardMove,
    (const void*)evt_btl_camera_set_moveSpeedLv,
    (const void*)btlevtcmd_FaceDirectionAdd,
    (const void*)btlevtcmd_ChangeFaceDirection,
    (const void*)btlevtcmd_CalculateFaceDirection,
    (const void*)btlevtcmd_AttackDeclare,
    (const void*)btlevtcmd_MovePosition,
    (const void*)btlevtcmd_AnimeChangePoseType,
    (const void*)btlevtcmd_SetMoveSpeed,
    (const void*)btlevtcmd_ResetFaceDirection,
    (const void*)btlevtcmd_GetHomePos,
    (const void*)evt_btl_camera_set_zoom,
    (const void*)btlevtcmd_SetRotate,
    (const void*)btlevtcmd_FaceDirectionSub,
    (const void*)btlevtcmd_DivePosition,
    (const void*)btlevtcmd_SetFallAccel,
    (const void*)btlevtcmd_JumpSetting,
    (const void*)evt_eff,
    (const void*)evt_sub_intpl_get_value,
    (const void*)btlevtcmd_SetAlpha,
    (const void*)evt_btl_camera_set_homing_unit,
    (const void*)evt_sub_intpl_init,
    (const void*)btlevtcmd_SetPos,
    (const void*)btlevtcmd_AnimeSetPoseTable,
    (const void*)btlevtcmd_GetFaceDirection,
    (const void*)evt_eff64,
    (const void*)evt_snd_sfxoff,
    (const void*)evt_btl_camera_shake_h,
    (const void*)btlevtcmd_GetSelectNextEnemy,
    (const void*)btlevtcmd_SetRotateOffset,
    (const void*)btlevtcmd_GetSelectEnemy,
    (const void*)btlevtcmd_SetHomePos,
    (const void*)btlevtcmd_SetHitOffset,
    (const void*)btlevtcmd_AddRotate,
    (const void*)btlevtcmd_JumpContinue,
    (const void*)btlevtcmd_SetPartsRotate,
    (const void*)evt_btl_camera_set_homing_unitparts,
    (const void*)btlevtcmd_AttackDeclareAll,
    (const void*)btlevtcmd_snd_se_offset,
    (const void*)btlevtcmd_OnPartsAttribute,
    (const void*)btlevtcmd_OffPartsAttribute,
    (const void*)btlevtcmd_SetOverTurnCount,
    (const void*)btlevtcmd_OffStatusFlag,
    (const void*)btlevtcmd_SetPartsDefenceTable,
    (const void*)btlevtcmd_SetPartsDefenceAttrTable,
    (const void*)btlevtcmd_OnPartsCounterAttribute,
    (const void*)btlevtcmd_SetScale,
    (const void*)btlevtcmd_OffAttribute,
    (const void*)btlevtcmd_OnAttribute,
    (const void*)btlevtcmd_AnimeFlagOnOff,
    (const void*)btlevtcmd_AnimeSetMotionSpeed,
    (const void*)btlevtcmd_JumpPartsPosition,
    (const void*)evt_btl_camera_add_zoom,
    (const void*)btlevtcmd_SetPartsPos,
    (const void*)btlevtcmd_GetPartsPos,
    (const void*)btlevtcmd_MarioJumpPosition,
    (const void*)btlevtcmd_SetDispOffset,
    (const void*)btlevtcmd_SetHitCursorOffset,
    (const void*)btlevtcmd_AnimeWaitPlayComplete,
    (const void*)evt_snd_sfxon,
    (const void*)btlevtcmd_ftomsec,
    (const void*)btlevtcmd_ftof,
    (const void*)evt_sub_intpl_get_value_para,
    (const void*)btlevtcmd_JumpPartsSetting,
    (const void*)btlevtcmd_GetHeight,
    (const void*)btlevtcmd_SetKissHitOffset,
    (const void*)btlevtcmd_GetPosFloat,
    (const void*)btlevtcmd_TransStageFloorPosition,
};

#define COUNT(a) ((int)(sizeof(a) / sizeof((a)[0])))

typedef struct Walk {
    int committed; /* its weapon is named */
    int fail;
    int item; /* it may use a held item (btlevtcmd_EnemyItemUseCheck) */
    int nWeapons;
    const BattleWeapon* weapons[MAX_WEAPONS];
    const EvtWord* seen[MAX_SCRIPTS];
    int nSeen;
} Walk;

/* a word the script engine takes as it is (evtGetValue): not one of its variables or floats */
static int literal(EvtWord v) {
    return !(v > (EvtWord)EVTDAT_ADDR_MAX && v <= (EvtWord)EVTDAT_LW_MAX);
}

static int inList(const void* const* list, int n, const void* fn) {
    int i;
    for (i = 0; i < n; i++) {
        if (list[i] == fn) {
            return 1;
        }
    }
    return 0;
}

static void walk(Walk* w, const EvtWord* code, int depth);

static void call(Walk* w, const void* fn, const EvtWord* args, int n) {
    int i;
    if (inList(kChance, COUNT(kChance), fn)) {
        w->fail = 1;
        return;
    }
    if (fn == (const void*)btlevtcmd_EnemyItemUseCheck) {
        w->item = 1;
    }
    for (i = 0; i < COUNT(kWeaponArg); i++) {
        if (kWeaponArg[i].fn == fn) {
            const int at = kWeaponArg[i].arg;
            const BattleWeapon* weapon;
            int k;
            if (at >= n || !literal(args[at]) || (uintptr_t)args[at] < 0x1000) {
                w->fail = 1; /* (a weapon in a variable: which one isn't read here) */
                return;
            }
            weapon = (const BattleWeapon*)args[at];
            for (k = 0; k < w->nWeapons && w->weapons[k] != weapon; k++) {
            }
            if (k == w->nWeapons) {
                if (w->nWeapons == MAX_WEAPONS) {
                    w->fail = 1;
                    return;
                }
                w->weapons[w->nWeapons++] = weapon;
            }
            w->committed = 1;
            return;
        }
    }
    if (!w->committed && !inList(kBefore, COUNT(kBefore), fn)) {
        w->fail = 1;
    }
}

static void child(Walk* w, EvtWord v, int depth) {
    if (!literal(v)) {
        if (!w->item) {
            w->fail = 1; /* (a script in a variable that isn't a held item's) */
        }
        return;
    }
    if ((const EvtWord*)v == subsetevt_confuse_flustered) {
        return; /* (a confused one with no target: the box says "?" while it is confused) */
    }
    if ((uintptr_t)v < 0x1000) {
        w->fail = 1;
        return;
    }
    walk(w, (const EvtWord*)v, depth + 1);
}

static void walk(Walk* w, const EvtWord* code, int depth) {
    int i;
    if (w->fail) {
        return;
    }
    if (code == NULL || depth > MAX_DEPTH) {
        w->fail = 1;
        return;
    }
    for (i = 0; i < w->nSeen; i++) {
        if (w->seen[i] == code) {
            return;
        }
    }
    if (w->nSeen == MAX_SCRIPTS) {
        w->fail = 1;
        return;
    }
    w->seen[w->nSeen++] = code;
    for (i = 0; i < MAX_WORDS && !w->fail;) {
        const EvtWord head = code[i];
        const int op = (int)(head & 0xFFFF), n = (int)((head >> 16) & 0xFFFF);
        const EvtWord* a = &code[i + 1];
        if (op == OPCODE_END_SCRIPT) {
            return;
        }
        if (op == OPCODE_USER_FUNC) {
            if (n < 1) {
                w->fail = 1;
                return;
            }
            call(w, (const void*)a[0], a + 1, n - 1);
        } else if (op == OPCODE_RUN_CHILD_EVENT || op == OPCODE_RUN_EVENT || op == OPCODE_RUN_EVENT_ID ||
                   op == OPCODE_RESTART_EVENT) {
            if (n < 1) {
                w->fail = 1;
                return;
            }
            child(w, a[0], depth);
        }
        i += 1 + n;
    }
    w->fail = 1; /* (never reached its end) */
}

typedef struct Reading {
    const EvtWord* code;
    const BattleWeapon* weapon; /* its one weapon, or NULL: unknown */
    int item;
} Reading;

#define MAX_READ 32
static Reading sRead[MAX_READ];
static int sReadN;
static const BattleWork* sReadFor; /* the battle they were read in (a REL's scripts can move between battles) */

static const Reading* readScript(const EvtWord* code) {
    Walk w;
    Reading* r;
    int i;
    for (i = 0; i < sReadN; i++) {
        if (sRead[i].code == code) {
            return &sRead[i];
        }
    }
    memset(&w, 0, sizeof(w));
    walk(&w, code, 0);
    r = sReadN < MAX_READ ? &sRead[sReadN++] : &sRead[MAX_READ - 1];
    r->code = code;
    r->weapon = !w.fail && w.nWeapons == 1 ? w.weapons[0] : NULL;
    r->item = w.item;
    return r;
}

/* the enemy's next move when certain (its one weapon), else NULL */
static const BattleWeapon* intentOf(BattleWork* wp, BattleUnit* u) {
    const Reading* r;
    if (u->attackEventCode == NULL || u->flippedTurns > 0 || (u->attributeFlags & UNIT_ATTR_VEILED) ||
        BtlUnit_CheckStatus(u, STATUS_SLEEP) || BtlUnit_CheckStatus(u, STATUS_STOP) ||
        BtlUnit_CheckStatus(u, STATUS_FREEZE) || BtlUnit_CheckStatus(u, STATUS_CONFUSE) ||
        ((wp->flags & BATTLE_FLAG_ZERO_GRAVITY) && !(u->attributeFlags & UNIT_ATTR_ACTS_IN_ZERO_GRAVITY))) {
        return NULL;
    }
    r = readScript(u->attackEventCode);
    if (r->weapon == NULL || (r->item && u->heldItem != 0)) {
        return NULL;
    }
    return r->weapon;
}

/* --- the turn's order --- */

#define MAX_ROWS 12

typedef struct Row {
    s32 unitId;
    int now;   /* acting now */
    int moves; /* its moves left this turn */
} Row;

static Row sRows[MAX_ROWS];
static int sRowN;

static int canAct(BattleUnit* u) {
    return u != NULL && u->moveState != 10 && u->movesRemaining > 0 &&
           (!BtlUnit_CheckStatus(u, STATUS_INSTANT_KILL) || (u->attributeFlags & UNIT_ATTR_REVIVES_AFTER_KO));
}

static int shown(BattleUnit* u) {
    return u != NULL && (u->alliance == 0 || u->alliance == 1) && u->currentKind != UNIT_SYSTEM &&
           !(u->attributeFlags & UNIT_ATTR_HIDDEN) && u->kindParams != NULL && u->kindParams->name != NULL;
}

static void addRow(BattleWork* wp, s32 id) {
    BattleUnit* u = BattleGetUnitPtr(wp, id);
    int i;
    if (sRowN >= MAX_ROWS || !shown(u) || !canAct(u)) {
        return;
    }
    for (i = 0; i < sRowN; i++) {
        if (sRows[i].unitId == id) {
            return;
        }
    }
    sRows[sRowN].unitId = id;
    sRows[sRowN].now = 0;
    sRows[sRowN].moves = u->movesRemaining;
    sRowN++;
}

/* a later phase's queue as btlseqPhaseFirstProcess will build it, sorted as battleSortPhaseMoveTable sorts it */
static void predictPhase(BattleWork* wp, s32 phase) {
    s32 q[BATTLE_UNIT_MAX];
    int n = 0, i, j;
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        if (u == NULL) {
            continue;
        }
        if (u->moveState == 10 && !BtlUnit_CheckStatus(u, STATUS_SLOW)) {
            continue;
        }
        if (u->attackPhase == phase && !(u->attributeFlags & UNIT_ATTR_NO_TURN)) {
            q[n++] = u->unitId;
        }
    }
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            f32 x1, y1, z1, x2, y2, z2;
            BtlUnit_GetHomePos(BattleGetUnitPtr(wp, q[j]), &x1, &y1, &z1);
            BtlUnit_GetHomePos(BattleGetUnitPtr(wp, q[j + 1]), &x2, &y2, &z2);
            if (__builtin_fabsf(x1) > __builtin_fabsf(x2)) {
                const s32 t = q[j];
                q[j] = q[j + 1];
                q[j + 1] = t;
            }
        }
    }
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (BattleGetUnitPtr(wp, q[j])->movePriority < BattleGetUnitPtr(wp, q[j + 1])->movePriority) {
                const s32 t = q[j];
                q[j] = q[j + 1];
                q[j + 1] = t;
            }
        }
    }
    for (i = 0; i < n; i++) {
        addRow(wp, q[i]);
    }
}

static void buildRows(BattleWork* wp) {
    const s32 phase = BattleGetSeq(wp, SEQ_PHASE);
    s32 p;
    int i;
    sRowN = 0;
    if (phase < BATTLE_PHASE_BEFORE_PLAYER || phase > BATTLE_PHASE_AFTER_ENEMY) {
        return;
    }
    if (BattleGetSeq(wp, SEQ_MOVE) != 0x5000000) {
        /* the phase's queue as it stands: the one acting first, then the rest in the queue's order */
        BattleUnit* active = BattleGetUnitPtr(wp, wp->activeUnitId);
        if (active != NULL && (active->tokenFlags & TOKEN_FLAG_CURRENTLY_ACTING) && active->attackPhase == phase) {
            addRow(wp, wp->activeUnitId);
            if (sRowN > 0) {
                sRows[0].now = 1;
            }
        }
        for (i = 0; i < BATTLE_UNIT_MAX; i++) {
            if (wp->movePriorityQueue[i] != -1) {
                addRow(wp, wp->movePriorityQueue[i]);
            }
        }
    } else {
        predictPhase(wp, phase);
    }
    for (p = phase + 1; p <= BATTLE_PHASE_AFTER_ENEMY; p++) {
        predictPhase(wp, p);
    }
}

static int placeOf(s32 unitId) {
    int i;
    for (i = 0; i < sRowN; i++) {
        if (sRows[i].unitId == unitId) {
            return i + 1;
        }
    }
    return 0;
}

static const char* nameOf(BattleUnit* u) {
    const char* name = u->currentKind == UNIT_YOSHI ? pouchGetYoshiName() : msgSearch(u->kindParams->name);
    return name != NULL ? name : "";
}

/* --- the boxes --- */

/* the statuses a weapon can cause (or its element shows), as status types; their count (at most max) */
static int weaponStatuses(const BattleWeapon* w, int* out, int max) {
    int n = 0;
#define STATUS_IF(cond, type)                                    \
    if ((cond) && n < max && portStatusIconId(type) >= 0) { \
        out[n++] = (type);                                 \
    }
    STATUS_IF(w->element == ELEMENT_FIRE || w->burnChance > 0, STATUS_BURN)
    STATUS_IF(w->element == ELEMENT_ICE || w->freezeChance > 0, STATUS_FREEZE)
    STATUS_IF(w->element == ELEMENT_ELECTRIC || w->electricChance > 0, STATUS_ELECTRIC)
    STATUS_IF(w->poisonChance > 0, STATUS_POISON)
    STATUS_IF(w->sleepChance > 0, STATUS_SLEEP)
    STATUS_IF(w->stopChance > 0, STATUS_STOP)
    STATUS_IF(w->dizzyChance > 0, STATUS_DIZZY)
    STATUS_IF(w->confuseChance > 0, STATUS_CONFUSE)
    STATUS_IF(w->sizeChangeChance > 0 && w->sizeChangeStrength < 0, STATUS_TINY)
    STATUS_IF(w->atkChangeChance > 0 && w->atkChangeStrength < 0, STATUS_ATTACK_DOWN)
    STATUS_IF(w->defChangeChance > 0 && w->defChangeStrength < 0, STATUS_DEFENSE_DOWN)
    STATUS_IF(w->atkChangeChance > 0 && w->atkChangeStrength > 0, STATUS_ATTACK_UP)
    STATUS_IF(w->defChangeChance > 0 && w->defChangeStrength > 0, STATUS_DEFENSE_UP)
    STATUS_IF(w->chargeStrength > 0, STATUS_CHARGE)
#undef STATUS_IF
    return n;
}

/* the box's words: "ATK n" (", all" for a move on every target), "!" for a move with no power of its own, "?" */
static void intentWords(const BattleWeapon* w, char* out, size_t size) {
    if (w == NULL) {
        snprintf(out, size, "?");
    } else if (w->hpDamageFn == weaponGetPowerDefault) {
        snprintf(out, size, portTrGame((w->targetClassFlags & TARGET_CLASS_SINGLE) ? "ATK %d" : "ATK %d all"),
                 (int)w->hpDamageWork[0]);
    } else {
        snprintf(out, size, "!");
    }
}

/* the battle's labels (the kit's BATTLE window: battle_seq_command.c's see-through white) and their ink */
#define INK PORT_UI_INK
#define NOW PORT_UI_RED
#define FOE 0x802020FFu

/* (Large text and a phone's floor, port/include/port/text_scale.h: the tags and the strip grow with their letters) */
#define GROW portUiGameScaleK(0.65f, 0.9f)
#define TAG_H (24.0f * GROW) /* a unit's tag */
#define TAG_GAP 4.0f   /* kept between two tags, and a tag and the strip */
#define TAG_ROWS 4     /* the rows a tag may climb to, out of a neighbour's way */
#define NUM_SCALE (0.7f * GROW)
#define WORD_SCALE (0.65f * GROW)
#define ICON_W (22.0f * GROW)

/* the Turn order strip's rect (2D units, y up) this frame, for the tags to keep off */
static int sStripOn;
static f32 sStripX0, sStripX1, sStripTop, sStripBottom;

static void headPoint(BattleUnit* u, Vec* out) {
    Vec at;
    f32 x, y, z;
    BtlUnit_GetPos(u, &x, &y, &z);
    at.x = x;
    at.y = (u->attributeFlags & UNIT_ATTR_CEILING) ? y - (f32)u->height * u->scale.y - 6.0f
                                                    : y + (f32)u->height * u->scale.y + 6.0f;
    at.z = z;
    btlGetScreenPoint(&at, out);
}

/* A unit's tag: one battle label holding its place in the order ("3", in ink) and its intent ("ATK 2", the foe's
 * red, with the statuses the move can cause), over its head. */
typedef struct Tag {
    char num[8], words[48];
    int place, intent, n, st[3], weapon, down;
    f32 cx, y, w, numW, wordsW; /* cx: the head's x; y: the tag's top as laid out */
} Tag;

static void tagMake(BattleWork* wp, BattleUnit* u, int place, int intent, Tag* t) {
    Vec p;
    const BattleWeapon* weapon = NULL;
    memset(t, 0, sizeof(*t));
    headPoint(u, &p);
    t->down = (u->attributeFlags & UNIT_ATTR_CEILING) != 0;
    t->cx = p.x;
    t->y = t->down ? p.y - 2.0f - TAG_H : p.y + 2.0f + TAG_H; /* (its top) */
    t->place = place;
    t->intent = intent;
    snprintf(t->num, sizeof(t->num), "%d", place);
    t->numW = place > 0 ? portUiTextWidth(t->num, NUM_SCALE) : 0.0f;
    if (intent) {
        weapon = intentOf(wp, u);
        intentWords(weapon, t->words, sizeof(t->words));
        t->weapon = weapon != NULL;
        t->n = weapon != NULL ? weaponStatuses(weapon, t->st, 3) : 0;
        t->wordsW = portUiTextWidth(t->words, WORD_SCALE);
    }
    /* its room: 8 each side, the number, 8 between, the words, the icons (so its text always fits) */
    t->w = 16.0f * GROW + t->numW + (place > 0 && intent ? 8.0f * GROW : 0.0f) + t->wordsW + (f32)t->n * ICON_W;
}

static int overlaps(f32 ax0, f32 aTop, f32 aw, f32 ah, f32 bx0, f32 bTop, f32 bw, f32 bh) {
    return ax0 < bx0 + bw + TAG_GAP && bx0 < ax0 + aw + TAG_GAP && aTop - ah < bTop + TAG_GAP &&
           bTop - bh < aTop + TAG_GAP;
}

/* a tag at (x, top) would lie on the strip or on a tag already laid out */
static int clash(const Tag* tags, const f32* xs, int placed, f32 x, f32 top, f32 w) {
    int k;
    if (sStripOn && overlaps(x, top, w, TAG_H, sStripX0, sStripTop, sStripX1 - sStripX0, sStripTop - sStripBottom)) {
        return 1;
    }
    for (k = 0; k < placed; k++) {
        if (overlaps(x, top, w, TAG_H, xs[k], tags[k].y, tags[k].w, TAG_H)) {
            return 1;
        }
    }
    return 0;
}

/* Lays the tags out left to right (sorted by x): each at its unit's head, or a row up (down under a ceiling one)
 * at a time until it is clear of its neighbours and the strip; failing that, moved left of the strip; failing
 * that, the highest row. Units stand closer than a tag is wide (a row of Goombas), so neighbours take turns. */
static void tagsLayout(Tag* tags, f32* xs, int n) {
    const f32 edge = portUiHalfWidth() - 4.0f;
    int i, j, r;
    for (i = 1; i < n; i++) { /* (by x) */
        for (j = i; j > 0 && tags[j].cx < tags[j - 1].cx; j--) {
            const Tag t = tags[j];
            tags[j] = tags[j - 1];
            tags[j - 1] = t;
        }
    }
    for (i = 0; i < n; i++) {
        Tag* t = &tags[i];
        const f32 base = t->y;
        f32 x = t->cx - t->w * 0.5f;
        int done = 0;
        x = x < -edge ? -edge : x + t->w > edge ? edge - t->w : x;
        for (r = 0; r < TAG_ROWS && !done; r++) {
            const f32 top = base + (t->down ? -1.0f : 1.0f) * (TAG_H + TAG_GAP) * (f32)r;
            if (!clash(tags, xs, i, x, top, t->w)) {
                t->y = top;
                xs[i] = x;
                done = 1;
            } else if (sStripOn && x + t->w > sStripX0 - TAG_GAP && sStripX0 - TAG_GAP - t->w >= -edge &&
                       !clash(tags, xs, i, sStripX0 - TAG_GAP - t->w, top, t->w)) {
                t->y = top;
                xs[i] = sStripX0 - TAG_GAP - t->w;
                done = 1;
            }
        }
        if (!done) {
            t->y = base + (t->down ? -1.0f : 1.0f) * (TAG_H + TAG_GAP) * (f32)(TAG_ROWS - 1);
            xs[i] = x;
        }
    }
}

static void tagDisp(const Tag* t, f32 x) {
    f32 at = x + 8.0f * GROW;
    int i;
    portUiWindowKind(PORT_UI_WIN_BATTLE, x, t->y, t->w, TAG_H, PORT_UI_WHITE, 1.0f);
    if (t->place > 0) {
        portUiText(at, t->y - 2.0f * GROW, NUM_SCALE, INK, PORT_UI_LEFT, 0.0f, t->num);
        at += t->numW + (t->intent ? 8.0f * GROW : 0.0f);
    }
    if (t->intent) {
        portUiText(at, t->y - 3.0f * GROW, WORD_SCALE, t->weapon ? FOE : INK, PORT_UI_LEFT, 0.0f, t->words);
        at += t->wordsW;
        for (i = 0; i < t->n; i++) {
            Mtx m;
            PSMTXScale(m, 0.45f * GROW, 0.45f * GROW, 1.0f);
            m[0][3] = at + (f32)i * ICON_W + ICON_W * 0.5f;
            m[1][3] = t->y - TAG_H * 0.5f;
            m[2][3] = 0.0f;
            btlDispTexPlane2(m, (u32)portStatusIconId(t->st[i]), (GXColor){0xFF, 0xFF, 0xFF, 0xFF}, 0);
        }
    }
}

/* the Turn order strip: the battle's label window down the right, its title on the game's blue tab */
static void stripDisp(BattleWork* wp) {
    const f32 g = GROW, scale = 0.6f * g, rowH = 20.0f * g, tabTop = 150.0f, maxW = 220.0f * g;
    const char* title = portTrGame("Turn order");
    const f32 tabW = portUiTextWidth(title, 0.8f) + 32.0f;
    f32 w = 0.0f, x, y = tabTop - 14.0f, h;
    char line[96];
    int i;
    for (i = 0; i < sRowN; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, sRows[i].unitId);
        f32 lw;
        snprintf(line, sizeof(line), sRows[i].moves > 1 ? "%d %s x%d" : "%d %s", i + 1, nameOf(u), sRows[i].moves);
        lw = portUiTextWidth(line, scale) + 4.0f;
        if (lw > w) {
            w = lw;
        }
    }
    w = w > maxW ? maxW : w;
    w += 24.0f * g;
    w = w < tabW + 16.0f ? tabW + 16.0f : w;
    h = 18.0f * g + rowH * (f32)sRowN + 6.0f * g;
    x = WIDE_X(304.0f) - 8.0f - w;
    portUiWindowKind(PORT_UI_WIN_BATTLE, x, y, w, h, PORT_UI_WHITE, 1.0f);
    portUiTitleTab(x + w * 0.5f, tabTop, tabW, title, 0xFF);
    for (i = 0; i < sRowN; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, sRows[i].unitId);
        snprintf(line, sizeof(line), sRows[i].moves > 1 ? "%d %s x%d" : "%d %s", i + 1, nameOf(u), sRows[i].moves);
        portUiText(x + 10.0f * g + (sRows[i].now ? 0.0f : 4.0f * g), y - 18.0f * g - rowH * (f32)i, scale,
                   sRows[i].now ? NOW : (u->alliance == 1 ? FOE : INK), PORT_UI_SQUEEZE, maxW, line);
    }
    sStripOn = 1;
    sStripX0 = x;
    sStripX1 = x + w;
    sStripTop = tabTop;
    sStripBottom = y - h;
}

static void disp(CameraId camId, void* param) {
    BattleWork* wp = _battleWorkPointer;
    const int* setting = portBattleOrderSetting();
    const int intent = setting != NULL && *setting >= 2 && !portVersusOn();
    const u32 seed = portRandState();
    Tag tags[BATTLE_UNIT_MAX];
    f32 xs[BATTLE_UNIT_MAX];
    int i, n = 0;
    (void)camId;
    (void)param;
    if (wp == NULL) {
        return;
    }
    sStripOn = 0;
    if (sRowN > 0) {
        stripDisp(wp);
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        int place, foe;
        if (!shown(u) || (BtlUnit_CheckStatus(u, STATUS_INSTANT_KILL) && !(u->attributeFlags & UNIT_ATTR_REVIVES_AFTER_KO))) {
            continue;
        }
        if (u->tokenFlags & TOKEN_FLAG_CURRENTLY_ACTING) {
            continue; /* (not over one acting: the box would follow it about) */
        }
        place = placeOf(u->unitId);
        foe = intent && u->alliance == 1 && !(u->attributeFlags & UNIT_ATTR_NO_TURN);
        if (place > 0 || foe) {
            tagMake(wp, u, place, foe, &tags[n++]);
        }
    }
    tagsLayout(tags, xs, n);
    for (i = 0; i < n; i++) {
        tagDisp(&tags[i], xs[i]);
    }
    portRandSetState(seed);
}

/* the tests' log: the list, and each enemy's box, when they change (both forgotten between battles, so the next
 * battle's first list is logged even when it reads as the last one's) */
static char sLast[512];
static char sBox[BATTLE_UNIT_MAX][48];

static void logFrame(BattleWork* wp, int intent) {
    char line[512];
    size_t n;
    int i;
    n = (size_t)snprintf(line, sizeof(line), "[battle order] turn %d:", (int)wp->turnCount);
    for (i = 0; i < sRowN && n < sizeof(line); i++) {
        n += (size_t)snprintf(line + n, sizeof(line) - n, "%s %s%s", i > 0 ? "," : "",
                              nameOf(BattleGetUnitPtr(wp, sRows[i].unitId)), sRows[i].now ? " (now)" : "");
    }
    if (sRowN > 0 && strcmp(line, sLast) != 0) {
        snprintf(sLast, sizeof(sLast), "%s", line);
        printf("%s\n", line);
        fflush(stdout);
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        char words[48];
        if (!intent || !shown(u) || u->alliance != 1 || (u->attributeFlags & UNIT_ATTR_NO_TURN)) {
            sBox[i][0] = 0;
            continue;
        }
        intentWords(intentOf(wp, u), words, sizeof(words));
        if (strcmp(words, sBox[i]) != 0) {
            snprintf(sBox[i], sizeof(sBox[i]), "%s", words);
            printf("[battle order] %s: %s\n", nameOf(u), words);
            fflush(stdout);
        }
    }
}

void portBattleOrderFrame(void) {
    BattleWork* wp = _battleWorkPointer;
    const int* setting = portBattleOrderSetting();
    const int inBattle = wp != NULL && seqGetSeq() == SEQ_BATTLE;
    /* the readings are of scripts at their addresses: forgotten out of battle, as the next battle's BattleWork can be
     * allocated where this one's was while another area's scripts are loaded where these were */
    if (!inBattle || wp != sReadFor) {
        sReadFor = inBattle ? wp : NULL;
        sReadN = 0;
    }
    sRowN = 0;
    if (!inBattle) {
        if (sLast[0] != 0) {
            printf("[battle order] battle over: the list and the readings forgotten\n");
            fflush(stdout);
        }
        sLast[0] = 0;
        memset(sBox, 0, sizeof(sBox));
    }
    if (setting == NULL || *setting == 0 || !portLabOn("turn_order") || !inBattle) {
        return;
    }
    buildRows(wp);
    if (logOn()) {
        logFrame(wp, *setting >= 2 && !portVersusOn());
    }
    dispEntry(CAMERA_2D, 902.0f, 1, disp, NULL);
}
